"""
Phase 4 — Verilator Simulation vs NumPy Reference Verification
==============================================================
Validates that the RTL accelerator (nn_accelerator.v) produces bit-exact
results compared to a NumPy reference implementing the same int8+ReLU
forward pass.

Algorithm:
  1. Load int8 weights from phase4/data/*.hex files.
  2. Generate N_TESTS random int8 observation vectors.
  3. Run NumPy reference forward pass for each vector.
  4. Feed the same vectors into the Verilator simulation via stdin.
  5. Compare outputs: any mismatch is a bug in the RTL.

Usage (called by run_verilator.sh, or directly):
    python3 verify.py --data-dir ../data --sim-bin obj_dir/Vnn_accelerator

Exit codes:
    0  All tests passed
    1  One or more mismatches detected
    2  Simulation binary not found or crashed
"""

import argparse
import json
import os
import subprocess
import sys
import time
import numpy as np


# ── Fixed-point parameters (must match nn_accelerator.v and export_weights_hex.py)
SHIFT     = 6
OBS_SCALE = 16
N_PES     = 64


# ── Hex file loader ───────────────────────────────────────────────────────────

def load_weight_hex(path: str, n_out: int, n_in: int) -> np.ndarray:
    """
    Load a column-major weight hex file.
    Returns W of shape (n_out, n_in), dtype int8.
    Each line in the hex file is a 512-bit (128 hex char) word encoding
    64 int8 weights.  Byte 0 (LSB, rightmost 2 hex chars) = weight for PE 0.
    """
    with open(path) as f:
        lines = [l.strip() for l in f if l.strip() and not l.startswith("#")]
    assert len(lines) == n_in, f"{path}: expected {n_in} lines, got {len(lines)}"

    W = np.zeros((n_out, n_in), dtype=np.int8)
    for col, line in enumerate(lines):
        # 128 hex chars = 64 bytes; hex string is MSB-first (left=byte63, right=byte0)
        col_bytes_msb = bytes.fromhex(line)           # 64 bytes, index 0 = byte 63
        col_bytes = col_bytes_msb[::-1]               # reverse: index 0 = byte 0 (PE 0)
        for j in range(n_out):
            # Reinterpret unsigned byte as signed int8
            val = col_bytes[j]
            W[j, col] = np.int8(val if val < 128 else val - 256)
    return W


def load_bias_hex(path: str, n: int) -> np.ndarray:
    """Load int32 bias hex file. Returns array of shape (n,) dtype int32."""
    with open(path) as f:
        lines = [l.strip() for l in f if l.strip() and not l.startswith("#")]
    assert len(lines) == n, f"{path}: expected {n} lines, got {len(lines)}"
    biases = np.zeros(n, dtype=np.int32)
    for i, line in enumerate(lines):
        val = int(line, 16)
        # Convert unsigned 32-bit to signed int32
        biases[i] = np.int32(val if val < 0x80000000 else val - 0x100000000)
    return biases


# ── NumPy reference forward pass ──────────────────────────────────────────────

def numpy_forward(obs_int8: np.ndarray,
                  w1: np.ndarray, b1: np.ndarray,
                  w2: np.ndarray, b2: np.ndarray,
                  w3: np.ndarray, b3: np.ndarray) -> int:
    """
    Hardware-equivalent int8+ReLU forward pass.
    Exactly models nn_accelerator.v computation:
      acc = sum(x_int8 * w_int8) + bias_int32
      act = clip(acc >> SHIFT, 0, 127)  [ReLU + quantize]
    """
    def layer(x: np.ndarray, w: np.ndarray, b: np.ndarray, relu: bool = True):
        acc = x.astype(np.int32) @ w.T.astype(np.int32) + b     # (n_out,) int32
        if relu:
            return np.clip(acc >> SHIFT, 0, 127).astype(np.int8)
        return acc  # int32 for final layer

    a1 = layer(obs_int8, w1, b1, relu=True)
    a2 = layer(a1,       w2, b2, relu=True)
    a3 = layer(a2,       w3, b3, relu=False)
    return int(np.argmax(a3))


# ── Main ─────────────────────────────────────────────────────────────────────

def main():
    parser = argparse.ArgumentParser(description="Verify RTL vs NumPy reference")
    parser.add_argument("--data-dir", default="../data", help="Path to hex files")
    parser.add_argument("--sim-bin",  required=True,     help="Verilator sim binary")
    parser.add_argument("--n-tests",  type=int, default=64, help="Number of random tests")
    parser.add_argument("--seed",     type=int, default=42)
    parser.add_argument("--out",      default="verify_results.json")
    args = parser.parse_args()

    data_dir = args.data_dir
    print(f"[verify] Loading weights from {data_dir} ...")

    # Load weights from hex files (same bytes the RTL will see at synthesis)
    w1 = load_weight_hex(os.path.join(data_dir, "weights_l1.hex"), n_out=64, n_in=4)
    w2 = load_weight_hex(os.path.join(data_dir, "weights_l2.hex"), n_out=64, n_in=64)
    w3_full = load_weight_hex(os.path.join(data_dir, "weights_l3.hex"), n_out=64, n_in=64)
    w3 = w3_full[:2, :]   # only rows 0 and 1 are meaningful for 2-class output

    b1 = load_bias_hex(os.path.join(data_dir, "bias_l1.hex"), n=64)
    b2 = load_bias_hex(os.path.join(data_dir, "bias_l2.hex"), n=64)
    b3 = load_bias_hex(os.path.join(data_dir, "bias_l3.hex"), n=2)

    print(f"  w1: {w1.shape}  w2: {w2.shape}  w3: {w3.shape}")

    # ── Generate random int8 test vectors ─────────────────────────────────────
    rng = np.random.default_rng(args.seed)
    # Realistic CartPole observation range (pre-scaled by OBS_SCALE=16)
    # pos ±4.8 → ±76, vel ±3 → ±48, angle ±0.42 → ±6, ang_vel ±3 → ±48
    obs_bounds = np.array([76, 48, 6, 48], dtype=np.int8)
    n = args.n_tests

    # Hadamard-bounded random int8 observations (not purely random to stay in range)
    obs_raw = rng.uniform(-1, 1, size=(n, 4))
    obs_float = obs_raw * np.array([4.8, 3.0, 0.4, 3.0])
    obs_int8s = np.clip(np.round(obs_float * OBS_SCALE), -127, 127).astype(np.int8)

    # ── NumPy reference results ────────────────────────────────────────────────
    print(f"[verify] Computing NumPy reference for {n} test cases ...")
    numpy_actions = []
    for i in range(n):
        a = numpy_forward(obs_int8s[i], w1, b1, w2, b2, w3, b3)
        numpy_actions.append(a)

    # ── Prepare stdin for Verilator sim ───────────────────────────────────────
    stdin_lines = [str(n)]
    for i in range(n):
        obs = obs_int8s[i]
        stdin_lines.append(f"{int(obs[0])} {int(obs[1])} {int(obs[2])} {int(obs[3])}")
    stdin_str = "\n".join(stdin_lines) + "\n"

    # ── Run Verilator simulation ───────────────────────────────────────────────
    if not os.path.isfile(args.sim_bin):
        print(f"[verify] ERROR: sim binary not found: {args.sim_bin}")
        print("         Run: bash run_verilator.sh --build  first.")
        sys.exit(2)

    print(f"[verify] Running simulation: {args.sim_bin}")
    t0 = time.time()
    proc = subprocess.run(
        [args.sim_bin],
        input=stdin_str,
        capture_output=True,
        text=True,
        timeout=120,
    )
    sim_time = time.time() - t0

    if proc.returncode != 0:
        print(f"[verify] Simulation crashed (exit {proc.returncode})")
        print("  STDOUT:", proc.stdout[:500])
        print("  STDERR:", proc.stderr[:500])
        sys.exit(2)

    print(f"[verify] Simulation finished in {sim_time:.1f} s")

    # ── Parse simulation output ───────────────────────────────────────────────
    sim_actions = {}
    sim_cycles  = {}
    for line in proc.stdout.splitlines():
        if line.startswith("#") or not line.strip():
            continue
        parts = line.split()
        if len(parts) >= 2:
            idx = int(parts[0])
            act = int(parts[1])
            cyc = int(parts[2]) if len(parts) >= 3 else -1
            sim_actions[idx] = act
            sim_cycles[idx]  = cyc

    # ── Compare ───────────────────────────────────────────────────────────────
    print(f"\n[verify] Results ({n} tests):")
    print(f"  {'#':<4} {'obs (int8)':<22} {'NumPy':>6} {'RTL':>5} {'Match':>6} {'Cycles':>7}")
    print(f"  {'-'*55}")

    n_pass = 0
    n_fail = 0
    failures = []

    for i in range(n):
        obs    = obs_int8s[i]
        ref    = numpy_actions[i]
        rtl    = sim_actions.get(i, -1)
        cyc    = sim_cycles.get(i, -1)
        ok     = (ref == rtl)
        mark   = "PASS" if ok else "FAIL"
        if ok:
            n_pass += 1
        else:
            n_fail += 1
            failures.append({"test": i, "obs": obs.tolist(), "numpy": ref, "rtl": rtl})

        obs_str = f"[{obs[0]:4},{obs[1]:4},{obs[2]:4},{obs[3]:4}]"
        print(f"  {i:<4} {obs_str:<22} {ref:>6} {rtl:>5} {mark:>6} {cyc:>7}")

    print(f"\n  PASSED: {n_pass}/{n}  |  FAILED: {n_fail}/{n}")

    # ── Latency stats ─────────────────────────────────────────────────────────
    if sim_cycles:
        cycles_list = list(sim_cycles.values())
        print(f"\n[verify] Cycle counts: min={min(cycles_list)} "
              f"max={max(cycles_list)} mean={sum(cycles_list)/len(cycles_list):.1f}")
        print(f"         At 100 MHz: {min(cycles_list)*10:.0f} ns per inference")

    # ── Save results ──────────────────────────────────────────────────────────
    report = {
        "n_tests":    n,
        "n_pass":     n_pass,
        "n_fail":     n_fail,
        "all_pass":   (n_fail == 0),
        "sim_time_s": round(sim_time, 2),
        "failures":   failures,
        "cycles": {
            "min": int(min(sim_cycles.values())) if sim_cycles else None,
            "max": int(max(sim_cycles.values())) if sim_cycles else None,
        },
    }
    with open(args.out, "w") as f:
        json.dump(report, f, indent=2)
    print(f"\n[verify] Report → {args.out}")

    sys.exit(0 if n_fail == 0 else 1)


if __name__ == "__main__":
    main()
