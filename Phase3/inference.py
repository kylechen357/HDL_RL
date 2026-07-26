"""
Phase 3 — RISC-V Linux Inference Benchmark
==========================================
Runs NumPy-based policy inference on the Nexys A7's VexRiscv CPU.
Designed to run on the board under Linux with only Python3 + NumPy available
(no PyTorch, no ONNX Runtime — they are too large for buildroot rootfs).

Transfer to board first:
    scp phase4/data/policy_int8.npz root@<board-ip>:/root/
    scp phase3/inference.py          root@<board-ip>:/root/

On the board:
    python3 /root/inference.py --weights /root/policy_int8.npz --runs 100

Outputs:
    Prints median latency ± IQR to stdout (mirroring Phase 4 protocol).
    Saves results to /root/phase3_results.json.

Measurement protocol:
    100 forward passes; time.perf_counter() wraps each call.
    Median and IQR reported (robust to OS scheduling jitter).
    Three precision modes tested: fp32 (Tanh), int8 (Tanh), int8 (ReLU hw-equiv).
"""

import argparse
import json
import time
import sys

import numpy as np


# ── Forward-pass implementations ─────────────────────────────────────────────

def forward_fp32_tanh(obs: np.ndarray, w: dict) -> int:
    """Float32 Tanh inference — matches original PPO policy exactly."""
    x = np.tanh(obs @ w["w1_fp32"].T + w["b1_fp32"])
    x = np.tanh(x   @ w["w2_fp32"].T + w["b2_fp32"])
    return int(np.argmax(x @ w["w3_fp32"].T + w["b3_fp32"]))


def forward_int8_tanh(obs: np.ndarray, w: dict) -> int:
    """
    int8 weight + fp32 activation (Tanh) — represents software quantized model.
    Dequantizes weights to float before the computation (no int arithmetic).
    """
    w_scale = float(w["w_scale"])
    w1f = w["w1"].astype(np.float32) / w_scale
    w2f = w["w2"].astype(np.float32) / w_scale
    w3f = w["w3"].astype(np.float32) / w_scale
    x = np.tanh(obs @ w1f.T + w["b1_fp32"])
    x = np.tanh(x   @ w2f.T + w["b2_fp32"])
    return int(np.argmax(x @ w3f.T + w["b3_fp32"]))


def forward_int8_relu_hw(obs: np.ndarray, w: dict) -> int:
    """
    Full int8 fixed-point inference with ReLU — exact software model of the
    phase4 RTL accelerator (nn_accelerator.v). Uses integer arithmetic only.
    """
    obs_scale = float(w["obs_scale"])
    shift     = int(w["shift"])

    obs_i8 = np.clip(np.round(obs * obs_scale), -127, 127).astype(np.int8)

    def layer(x_i8, wt, bias, relu=True):
        acc = x_i8.astype(np.int32) @ wt.T.astype(np.int32) + bias
        if relu:
            return np.clip(acc >> shift, 0, 127).astype(np.int8)
        return acc

    a1 = layer(obs_i8,  w["w1"], w["b1"], relu=True)
    a2 = layer(a1,      w["w2"], w["b2"], relu=True)
    a3 = layer(a2,      w["w3"], w["b3"], relu=False)
    return int(np.argmax(a3))


# ── Benchmark harness ─────────────────────────────────────────────────────────

def benchmark(fn, obs, n_runs: int, warmup: int = 5) -> dict:
    """
    Measure per-call latency over n_runs iterations.
    Returns median, IQR, mean, min, max (all in microseconds).
    """
    # Warmup (fills caches, JIT-like effects in NumPy)
    for _ in range(warmup):
        fn(obs)

    latencies_us = []
    for _ in range(n_runs):
        t0 = time.perf_counter()
        fn(obs)
        t1 = time.perf_counter()
        latencies_us.append((t1 - t0) * 1e6)

    lat = np.array(latencies_us)
    q25, q75 = np.percentile(lat, [25, 75])
    return {
        "median_us":  float(np.median(lat)),
        "iqr_us":     float(q75 - q25),
        "mean_us":    float(np.mean(lat)),
        "min_us":     float(np.min(lat)),
        "max_us":     float(np.max(lat)),
        "n_runs":     n_runs,
    }


# ── Power measurement (INA219 via smbus2) ─────────────────────────────────────

def read_ina219_power_mw() -> float | None:
    """
    Read instantaneous power from INA219 shunt+bus power monitor.
    Assumes default INA219 I2C address 0x40, bus 0, default config (32V, 320mA).
    Returns power in mW, or None if INA219 not available.
    """
    try:
        import smbus2
        bus = smbus2.SMBus(0)
        INA219_ADDR  = 0x40
        POWER_REG    = 0x03          # power register

        raw = bus.read_word_data(INA219_ADDR, POWER_REG)
        # INA219 power register: LSB = 20 mW (with default 0.1 Ω shunt, 400 mA range)
        power_mw = ((raw >> 8) | ((raw & 0xFF) << 8)) * 20.0
        bus.close()
        return power_mw
    except Exception as e:
        return None


def measure_power_during(fn, obs, n_runs: int = 100) -> dict:
    """
    Sample INA219 before and during inference, return mean power over the run.
    """
    import threading

    power_samples = []
    stop_flag = threading.Event()

    def sampler():
        while not stop_flag.is_set():
            p = read_ina219_power_mw()
            if p is not None:
                power_samples.append(p)
            time.sleep(0.005)  # 5 ms between samples (~200 Hz)

    t = threading.Thread(target=sampler, daemon=True)
    t.start()

    for _ in range(n_runs):
        fn(obs)

    stop_flag.set()
    t.join(timeout=1.0)

    if not power_samples:
        return {"mean_mw": None, "n_samples": 0}

    return {
        "mean_mw":   float(np.mean(power_samples)),
        "std_mw":    float(np.std(power_samples)),
        "min_mw":    float(np.min(power_samples)),
        "max_mw":    float(np.max(power_samples)),
        "n_samples": len(power_samples),
    }


# ── Main ─────────────────────────────────────────────────────────────────────

def main():
    parser = argparse.ArgumentParser(description="Phase 3 RISC-V inference benchmark")
    parser.add_argument("--weights", default="policy_int8.npz",
                        help="Path to policy_int8.npz")
    parser.add_argument("--runs",     type=int, default=100,
                        help="Number of timed inference calls per variant")
    parser.add_argument("--power",    action="store_true",
                        help="Also measure power via INA219 (requires smbus2)")
    parser.add_argument("--out",      default="phase3_results.json",
                        help="Output JSON path")
    parser.add_argument("--platform", default="RISC-V (VexRiscv, Nexys A7)",
                        help="Platform label stored in results JSON")
    args = parser.parse_args()

    print(f"[Phase 3] RISC-V inference benchmark")
    print(f"          Python {sys.version}")
    print(f"          NumPy  {np.__version__}")
    print(f"          Weights: {args.weights}")
    print(f"          Runs:    {args.runs}\n")

    w = dict(np.load(args.weights, allow_pickle=False))

    # Fixed observation for consistent comparison (mid-range CartPole state)
    obs = np.array([0.05, 0.05, 0.05, 0.05], dtype=np.float32)

    variants = {
        "fp32_tanh":      lambda o: forward_fp32_tanh(o, w),
        "int8_tanh":      lambda o: forward_int8_tanh(o, w),
        "int8_relu_hw":   lambda o: forward_int8_relu_hw(o, w),
    }

    results = {}
    for label, fn in variants.items():
        print(f"  Benchmarking {label} ...")
        lat = benchmark(fn, obs, args.runs)
        results[label] = {"latency": lat}
        print(f"    Median: {lat['median_us']:.2f} µs  "
              f"IQR: ±{lat['iqr_us']/2:.2f} µs  "
              f"(min={lat['min_us']:.2f}, max={lat['max_us']:.2f})")

        if args.power:
            pwr = measure_power_during(fn, obs, args.runs)
            results[label]["power"] = pwr
            pw_str = f"{pwr['mean_mw']:.1f} mW" if pwr["mean_mw"] else "N/A"
            print(f"    Power: {pw_str}")

    # Verify all variants agree on the sample obs
    actions = {k: v(obs) for k, v in variants.items()}
    print(f"\n  Action check (obs={obs.tolist()}): {actions}")
    all_agree = len(set(actions.values())) == 1
    print(f"  All agree: {'YES' if all_agree else 'NO — check scale/quant params'}")

    results["meta"] = {
        "platform":     args.platform,
        "python":       sys.version,
        "numpy":        np.__version__,
        "n_runs":       args.runs,
        "obs_sample":   obs.tolist(),
        "actions":      {k: int(v) for k, v in actions.items()},
        "all_agree":    all_agree,
        "weights_file": args.weights,
    }

    with open(args.out, "w") as f:
        json.dump(results, f, indent=2)
    print(f"\n[OK] Results → {args.out}")
    print("\n  Summary table:")
    print(f"  {'Variant':<20} {'Median (µs)':<14} {'IQR (µs)'}")
    print(f"  {'-'*48}")
    for label, r in results.items():
        if "latency" in r:
            lat = r["latency"]
            print(f"  {label:<20} {lat['median_us']:<14.2f} ±{lat['iqr_us']/2:.2f}")


if __name__ == "__main__":
    main()
