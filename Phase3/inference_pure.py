"""
Phase 3 — RISC-V Linux Inference Benchmark (pure Python, no numpy)
==================================================================
Identical to inference.py but replaces NumPy with stdlib only.
Runs on the Nexys A7 VexRiscv under buildroot Linux.

On the board:
    python3 /root/inference_pure.py --weights /root/policy_int8.npz --runs 100
"""

import argparse
import array
import io
import json
import math
import statistics
import struct
import sys
import time
import zipfile


# ── Minimal NPZ/NPY loader ────────────────────────────────────────────────────

def _parse_npy(data: bytes):
    """
    Parse a single .npy v1/v2 file.
    Returns (shape, dtype_char, flat_list).
    dtype_char: 'f' = float32, 'b' = int8, 'i' = int32, 'q' = int64, 'd' = float64
    """
    if data[:6] != b'\x93NUMPY':
        raise ValueError("Not a .npy file")
    major = data[6]
    if major == 1:
        hdr_len = struct.unpack_from('<H', data, 8)[0]
        hdr_start = 10
    else:
        hdr_len = struct.unpack_from('<I', data, 8)[0]
        hdr_start = 12
    hdr = data[hdr_start:hdr_start + hdr_len].decode('latin1').strip().rstrip(',').strip()
    # Parse Python dict literal: {'descr': '...', 'fortran_order': ..., 'shape': (...)}
    import ast
    meta = ast.literal_eval(hdr)
    shape = tuple(meta['shape'])
    descr = meta['descr']  # e.g. '<f4', '|i1', '<i4'
    fortran = meta.get('fortran_order', False)

    raw = data[hdr_start + hdr_len:]

    # Map descr to struct format
    _map = {
        'f4': 'f', 'f8': 'd',
        'i1': 'b', 'u1': 'B',
        'i2': 'h', 'u2': 'H',
        'i4': 'i', 'u4': 'I',
        'i8': 'q', 'u8': 'Q',
    }
    endian = descr[0]  # '<' or '>' or '|'
    type_code = descr[1:]
    fmt = _map.get(type_code)
    if fmt is None:
        raise ValueError(f"Unsupported dtype: {descr}")

    n = 1
    for s in shape:
        n *= s
    if n == 0:
        return shape, fmt, []

    prefix = '<' if endian in ('<', '|') else '>'
    vals = list(struct.unpack_from(f'{prefix}{n}{fmt}', raw))
    return shape, fmt, vals


def load_npz(path: str) -> dict:
    """Load a .npz file, return dict of name → (shape, dtype_char, flat_list)."""
    result = {}
    with zipfile.ZipFile(path, 'r') as zf:
        for name in zf.namelist():
            key = name[:-4] if name.endswith('.npy') else name
            result[key] = _parse_npy(zf.read(name))
    return result


def scalar(arr):
    """Extract a Python scalar from a 0-d or 1-element array tuple."""
    shape, fmt, vals = arr
    return vals[0]


def as1d(arr):
    """Return flat list of values."""
    return arr[2]


def as2d(arr):
    """Return list-of-rows (shape[0] x shape[1])."""
    shape, _, vals = arr
    rows, cols = shape
    return [vals[r * cols:(r + 1) * cols] for r in range(rows)]


# ── Math primitives ───────────────────────────────────────────────────────────

def matvec(mat2d, vec):
    """Matrix-vector multiply: (R x C) @ (C,) → (R,)."""
    return [sum(mat2d[r][c] * vec[c] for c in range(len(vec)))
            for r in range(len(mat2d))]


def addvec(a, b):
    return [x + y for x, y in zip(a, b)]


def tanh_vec(x):
    return [math.tanh(v) for v in x]


def relu_vec(x):
    return [max(0.0, v) for v in x]


def argmax(x):
    best_i, best_v = 0, x[0]
    for i, v in enumerate(x[1:], 1):
        if v > best_v:
            best_v, best_i = v, i
    return best_i


def clip_int(x, lo, hi):
    return [max(lo, min(hi, int(round(v)))) for v in x]


def rshift_clip_relu_i8(x, shift):
    return [max(0, min(127, int(v) >> shift)) for v in x]


# ── Forward-pass implementations ─────────────────────────────────────────────

def forward_fp32_tanh(obs, w):
    """Float32 Tanh inference."""
    x = tanh_vec(addvec(matvec(as2d(w["w1_fp32"]), obs), as1d(w["b1_fp32"])))
    x = tanh_vec(addvec(matvec(as2d(w["w2_fp32"]), x),   as1d(w["b2_fp32"])))
    return argmax(addvec(matvec(as2d(w["w3_fp32"]), x),   as1d(w["b3_fp32"])))


def forward_int8_tanh(obs, w):
    """int8 weights dequantized to fp32, Tanh activation."""
    ws = scalar(w["w_scale"])
    w1f = [[v / ws for v in row] for row in as2d(w["w1"])]
    w2f = [[v / ws for v in row] for row in as2d(w["w2"])]
    w3f = [[v / ws for v in row] for row in as2d(w["w3"])]
    x = tanh_vec(addvec(matvec(w1f, obs), as1d(w["b1_fp32"])))
    x = tanh_vec(addvec(matvec(w2f, x),  as1d(w["b2_fp32"])))
    return argmax(addvec(matvec(w3f, x),  as1d(w["b3_fp32"])))


def forward_int8_relu_hw(obs, w):
    """Full int8 fixed-point with ReLU — matches the RTL accelerator exactly."""
    obs_scale = scalar(w["obs_scale"])
    shift = int(scalar(w["shift"]))

    obs_i8 = clip_int([v * obs_scale for v in obs], -127, 127)

    def layer_i8(x, wt2d, bias, relu=True):
        # int32 accumulation
        acc = addvec(matvec(wt2d, x), bias)
        if relu:
            return rshift_clip_relu_i8(acc, shift)
        return acc

    a1 = layer_i8(obs_i8, as2d(w["w1"]), as1d(w["b1"]), relu=True)
    a2 = layer_i8(a1,     as2d(w["w2"]), as1d(w["b2"]), relu=True)
    a3 = layer_i8(a2,     as2d(w["w3"]), as1d(w["b3"]), relu=False)
    return argmax(a3)


# ── Benchmark harness ─────────────────────────────────────────────────────────

def percentile(data, p):
    """Linear interpolation percentile on sorted data."""
    s = sorted(data)
    n = len(s)
    idx = p / 100.0 * (n - 1)
    lo = int(idx)
    hi = min(lo + 1, n - 1)
    frac = idx - lo
    return s[lo] * (1 - frac) + s[hi] * frac


def benchmark(fn, obs, n_runs, warmup=5):
    for _ in range(warmup):
        fn(obs)

    latencies_us = []
    for _ in range(n_runs):
        t0 = time.perf_counter()
        fn(obs)
        t1 = time.perf_counter()
        latencies_us.append((t1 - t0) * 1e6)

    lat = latencies_us
    q25 = percentile(lat, 25)
    q75 = percentile(lat, 75)
    return {
        "median_us": percentile(lat, 50),
        "iqr_us":    q75 - q25,
        "mean_us":   sum(lat) / len(lat),
        "min_us":    min(lat),
        "max_us":    max(lat),
        "n_runs":    n_runs,
    }


# ── Main ─────────────────────────────────────────────────────────────────────

def main():
    parser = argparse.ArgumentParser(description="Phase 3 RISC-V inference benchmark (pure Python)")
    parser.add_argument("--weights", default="/root/policy_int8.npz")
    parser.add_argument("--runs",    type=int, default=100)
    parser.add_argument("--out",     default="/root/phase3_results.json")
    args = parser.parse_args()

    print(f"[Phase 3] RISC-V inference benchmark (pure Python)")
    print(f"          Python {sys.version}")
    print(f"          Weights: {args.weights}")
    print(f"          Runs:    {args.runs}\n")

    w = load_npz(args.weights)

    obs = [0.05, 0.05, 0.05, 0.05]  # fixed CartPole observation

    variants = {
        "fp32_tanh":    lambda o: forward_fp32_tanh(o, w),
        "int8_tanh":    lambda o: forward_int8_tanh(o, w),
        "int8_relu_hw": lambda o: forward_int8_relu_hw(o, w),
    }

    results = {}
    for label, fn in variants.items():
        print(f"  Benchmarking {label} ...")
        lat = benchmark(fn, obs, args.runs)
        results[label] = {"latency": lat}
        print(f"    Median: {lat['median_us']:.2f} µs  "
              f"IQR: ±{lat['iqr_us']/2:.2f} µs  "
              f"(min={lat['min_us']:.2f}, max={lat['max_us']:.2f})")

    actions = {k: v(obs) for k, v in variants.items()}
    print(f"\n  Action check (obs={obs}): {actions}")
    all_agree = len(set(actions.values())) == 1
    print(f"  All agree: {'YES' if all_agree else 'NO — check scale/quant params'}")

    results["meta"] = {
        "platform":     "RISC-V (VexRiscv, Nexys A7)",
        "python":       sys.version,
        "numpy":        "none (pure Python)",
        "n_runs":       args.runs,
        "obs_sample":   obs,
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
