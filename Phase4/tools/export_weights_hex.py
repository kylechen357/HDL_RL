"""
Phase 4 — Export int8 Weights to Verilog $readmemh() Hex Files
===============================================================
Reads policy_int8.npz (produced by phase3/export_weights_npz.py) and
writes six .hex files consumed by nn_accelerator.v at synthesis/sim time.

Memory layout in hardware:
  w_l1_cols [0:3]    — reg [511:0]: 4 columns × 64 int8 weights
  w_l2_cols [0:63]   — reg [511:0]: 64 columns × 64 int8 weights
  w_l3_cols [0:63]   — reg [511:0]: 64 columns × 64 int8 (only [0:1] used)
  b_l1      [0:63]   — reg [31:0]:  64 int32 biases for layer 1
  b_l2      [0:63]   — reg [31:0]:  64 int32 biases for layer 2
  b_l3      [0:1]    — reg [31:0]:   2 int32 biases for action head

Each hex file line corresponds to one memory word:
  weights*.hex → 128 hex chars per line (512 bits = 64 bytes)
  bias*.hex    →   8 hex chars per line  (32 bits = 4 bytes)

Byte ordering within each 512-bit word:
  bits[7:0]   = weight for output neuron 0 (j=0)
  bits[15:8]  = weight for output neuron 1 (j=1)
  ...
  bits[511:504] = weight for output neuron 63 (j=63)
  (little-endian neuron ordering matches pe_array.v slice syntax)

Outputs (in phase4/data/):
  weights_l1.hex   bias_l1.hex
  weights_l2.hex   bias_l2.hex
  weights_l3.hex   bias_l3.hex
  quant_params.json
"""

import json
import os
import sys
import numpy as np

NPZ_PATH   = "../../phase4/data/policy_int8.npz"
OUT_DIR    = "../../phase4/data"

# Fallback: re-derive from checkpoint if npz missing
CHECKPOINT = "../../ppo_cartpole.zip"

# Hardware quantisation parameters (must match nn_accelerator.v)
OBS_SCALE  = 16
W_SCALE    = 64
ACT_SCALE  = 16
SHIFT      = 6     # log2(OBS_SCALE * W_SCALE / ACT_SCALE) = log2(1024/16) = 6
BIAS_SCALE = OBS_SCALE * W_SCALE  # = 1024


def load_weights_from_npz(path: str) -> dict:
    d = dict(np.load(path, allow_pickle=False))
    return {
        "w1": d["w1"].astype(np.int8),   # (64, 4)
        "b1": d["b1"].astype(np.int32),  # (64,)
        "w2": d["w2"].astype(np.int8),   # (64, 64)
        "b2": d["b2"].astype(np.int32),  # (64,)
        "w3": d["w3"].astype(np.int8),   # (2, 64)
        "b3": d["b3"].astype(np.int32),  # (2,)
    }


def load_weights_from_checkpoint(path: str) -> dict:
    """Fallback: quantize directly from checkpoint."""
    import zipfile, io, torch
    z   = zipfile.ZipFile(path)
    buf = io.BytesIO(z.read("policy.pth"))
    sd  = torch.load(buf, map_location="cpu", weights_only=False)

    def qi8(t):
        arr = t.numpy().astype(np.float32)
        return np.clip(np.round(arr * W_SCALE), -127, 127).astype(np.int8)

    def qi32_bias(t):
        arr = t.numpy().astype(np.float32)
        return np.round(arr * BIAS_SCALE).astype(np.int32)

    return {
        "w1": qi8(sd["mlp_extractor.policy_net.0.weight"]),  # (64,4)
        "b1": qi32_bias(sd["mlp_extractor.policy_net.0.bias"]),
        "w2": qi8(sd["mlp_extractor.policy_net.2.weight"]),  # (64,64)
        "b2": qi32_bias(sd["mlp_extractor.policy_net.2.bias"]),
        "w3": qi8(sd["action_net.weight"]),                   # (2,64)
        "b3": qi32_bias(sd["action_net.bias"]),
    }


def weights_to_column_hex(W: np.ndarray, n_pes: int = 64) -> list[str]:
    """
    Convert weight matrix W (n_out × n_in) to a list of hex strings, one per
    input column.  Each string is 128 hex chars (512 bits = 64 int8 values).

    The j-th byte in each string corresponds to PE j's weight for that column.
    Rows beyond W.shape[0] are zero-padded (e.g. layer 3 with only 2 outputs).
    """
    n_out, n_in = W.shape
    hex_lines = []
    for col in range(n_in):
        # Build 64-byte column vector (zero-pad if n_out < 64)
        col_bytes = np.zeros(n_pes, dtype=np.uint8)
        for j in range(n_out):
            col_bytes[j] = W[j, col].view(np.uint8)  # signed → unsigned bit-reinterpret
        # Verilog $readmemh: MSB of the word is at the highest byte index
        # pe_array.v assigns: weights[(j+1)*8-1 -: 8] ← byte j of word
        # So byte 0 = bits[7:0], byte 63 = bits[511:504]
        # In $readmemh, the hex string is written MSB-first (left = high bits)
        # i.e., hex[0:2] = byte 63, hex[126:128] = byte 0
        col_word = col_bytes[::-1]  # reverse so col_word[0] = byte 63 (MSB)
        hex_lines.append(col_word.tobytes().hex())
    return hex_lines


def bias_to_hex(b: np.ndarray) -> list[str]:
    """Convert int32 bias array to list of 8-char hex strings."""
    lines = []
    for val in b:
        uint = int(val) & 0xFFFFFFFF
        lines.append(f"{uint:08x}")
    return lines


def write_hex_file(path: str, lines: list[str]):
    with open(path, "w") as f:
        for line in lines:
            f.write(line + "\n")
    print(f"  Written: {path}  ({len(lines)} lines)")


def numpy_forward_pass(obs_int8: np.ndarray, W: dict) -> int:
    """Hardware-equivalent int8+ReLU forward pass for verification."""
    def layer(x, w, b, relu=True):
        acc = x.astype(np.int32) @ w.T.astype(np.int32) + b
        if relu:
            return np.clip(acc >> SHIFT, 0, 127).astype(np.int8)
        return acc
    a1 = layer(obs_int8, W["w1"], W["b1"])
    a2 = layer(a1,       W["w2"], W["b2"])
    a3 = layer(a2,       W["w3"], W["b3"], relu=False)
    return int(np.argmax(a3))


def verify_hex_roundtrip(W: dict, hex_dir: str):
    """Re-load hex files and check that they decode back to the same weights."""
    def load_weight_hex(fname, n_out, n_in, n_pes=64):
        with open(os.path.join(hex_dir, fname)) as f:
            lines = f.read().splitlines()
        W_check = np.zeros((n_out, n_in), dtype=np.int8)
        for col, line in enumerate(lines):
            col_bytes = bytes.fromhex(line)[::-1]  # reverse MSB→LSB
            for j in range(n_out):
                W_check[j, col] = np.frombuffer(bytes([col_bytes[j]]), dtype=np.uint8).view(np.int8)[0]
        return W_check

    w1c = load_weight_hex("weights_l1.hex", 64, 4)
    w2c = load_weight_hex("weights_l2.hex", 64, 64)
    w3c = load_weight_hex("weights_l3.hex", 2,  64)

    ok  = (np.array_equal(w1c, W["w1"]) and
           np.array_equal(w2c, W["w2"]) and
           np.array_equal(w3c, W["w3"]))
    print(f"  Hex round-trip check: {'PASS' if ok else 'FAIL'}")
    return ok


def main():
    # Resolve all paths relative to this script's directory
    script_dir = os.path.dirname(os.path.abspath(__file__))
    out        = os.path.normpath(os.path.join(script_dir, OUT_DIR))
    npz_abs    = os.path.normpath(os.path.join(script_dir, NPZ_PATH))
    ckpt_abs   = os.path.normpath(os.path.join(script_dir, CHECKPOINT))

    os.makedirs(out, exist_ok=True)

    print("[Phase 4] Exporting int8 weights → Verilog $readmemh() hex files")

    if os.path.exists(npz_abs):
        print(f"  Loading from {npz_abs}")
        W = load_weights_from_npz(npz_abs)
    elif os.path.exists(ckpt_abs):
        print(f"  NPZ not found; quantizing from checkpoint {ckpt_abs}")
        W = load_weights_from_checkpoint(ckpt_abs)
        np.savez(npz_abs, **{k: v for k, v in W.items()})
    else:
        print(f"  ERROR: neither {npz_abs} nor {ckpt_abs} found.", file=sys.stderr)
        print("  Run: python3 phase3/export_weights_npz.py first.", file=sys.stderr)
        sys.exit(1)

    print(f"  w1: {W['w1'].shape}  w2: {W['w2'].shape}  w3: {W['w3'].shape}")

    # ── Generate hex files ────────────────────────────────────────────────────

    write_hex_file(os.path.join(out, "weights_l1.hex"),
                   weights_to_column_hex(W["w1"], n_pes=64))  # 4 lines

    write_hex_file(os.path.join(out, "weights_l2.hex"),
                   weights_to_column_hex(W["w2"], n_pes=64))  # 64 lines

    # Layer 3: shape (2, 64) — pad to 64 output rows for full PE array
    w3_padded = np.zeros((64, 64), dtype=np.int8)
    w3_padded[:2, :] = W["w3"]
    write_hex_file(os.path.join(out, "weights_l3.hex"),
                   weights_to_column_hex(w3_padded, n_pes=64))  # 64 lines

    write_hex_file(os.path.join(out, "bias_l1.hex"), bias_to_hex(W["b1"]))  # 64 lines
    write_hex_file(os.path.join(out, "bias_l2.hex"), bias_to_hex(W["b2"]))  # 64 lines
    write_hex_file(os.path.join(out, "bias_l3.hex"), bias_to_hex(W["b3"][:2]))  # 2 lines

    # ── Verify round-trip ─────────────────────────────────────────────────────
    verify_hex_roundtrip(W, out)

    # ── Test forward pass ─────────────────────────────────────────────────────
    test_obs = np.array([0.05, 0.05, 0.05, 0.05], dtype=np.float32)
    obs_i8   = np.clip(np.round(test_obs * OBS_SCALE), -127, 127).astype(np.int8)
    action   = numpy_forward_pass(obs_i8, W)
    print(f"  Test obs {test_obs.tolist()} → int8 {obs_i8.tolist()} → action {action}")

    # ── Save metadata ─────────────────────────────────────────────────────────
    params = {
        "obs_scale":  OBS_SCALE,
        "w_scale":    W_SCALE,
        "act_scale":  ACT_SCALE,
        "shift":      SHIFT,
        "bias_scale": BIAS_SCALE,
        "test_obs":   test_obs.tolist(),
        "test_obs_i8": obs_i8.tolist(),
        "test_action": action,
        "w1_shape":   list(W["w1"].shape),
        "w2_shape":   list(W["w2"].shape),
        "w3_shape":   list(W["w3"].shape),
    }
    with open(os.path.join(out, "quant_params.json"), "w") as f:
        json.dump(params, f, indent=2)
    print(f"  quant_params.json written.")

    print("\n[OK] Hex files ready in phase4/data/")
    print("     Next: cd phase4/sim && bash run_verilator.sh")


if __name__ == "__main__":
    main()
