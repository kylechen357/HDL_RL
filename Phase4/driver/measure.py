"""
Phase 4 — Hardware Accelerator Latency & Power Benchmark
=========================================================
Measures inference latency and board power consumption when using the
nn_accelerator FPGA peripheral from the RISC-V Linux host.

Measurement protocol (identical to Phase 3 for fair comparison):
  - 5 warmup runs (fills TLB entries, warms up I-cache)
  - 100 timed runs: time.perf_counter() wrapping write-poll-read
  - Power sampled at 100 Hz via INA219 (smbus2) during inference loop
  - Report: median ± IQR (robust to OS scheduling jitter)

Run on the RISC-V board:
    python3 measure.py --base 0xf0000000 --runs 100

Results are saved to phase4_results.json for the paper latency/power table.
"""

import argparse
import json
import os
import sys
import threading
import time
# Local imports (assume same directory)
sys.path.insert(0, os.path.dirname(__file__))
from nn_driver import NNAcceleratorDriver, DEFAULT_BASE_ADDR, DEFAULT_OBS_SCALE


# ── Pure-Python statistics helpers ───────────────────────────────────────────

def _mean(lst):
    return sum(lst) / len(lst)

def _std(lst):
    m = _mean(lst)
    return (sum((x - m) ** 2 for x in lst) / len(lst)) ** 0.5

def _median(lst):
    s = sorted(lst)
    n = len(s)
    return s[n // 2] if n % 2 else (s[n // 2 - 1] + s[n // 2]) / 2.0

def _percentile(lst, p):
    s = sorted(lst)
    idx = (len(s) - 1) * p / 100.0
    lo, hi = int(idx), min(int(idx) + 1, len(s) - 1)
    return s[lo] + (s[hi] - s[lo]) * (idx - lo)


# ── INA219 power sampler (same as phase3/power_monitor.py) ───────────────────

def _sample_ina219_mw(bus_id=0, addr=0x40) -> float | None:
    try:
        import smbus2
        bus = smbus2.SMBus(bus_id)
        raw = bus.read_i2c_block_data(addr, 0x03, 2)
        power_mw = ((raw[0] << 8) | raw[1]) * 20.0
        bus.close()
        return power_mw
    except Exception:
        return None


class AsyncPowerSampler:
    """Background thread that reads INA219 at ~100 Hz."""
    def __init__(self, rate_hz=100):
        self._period = 1.0 / rate_hz
        self._samples = []
        self._stop = threading.Event()
        self._thread = threading.Thread(target=self._run, daemon=True)

    def _run(self):
        while not self._stop.is_set():
            t0 = time.perf_counter()
            p = _sample_ina219_mw()
            if p is not None:
                self._samples.append(p)
            rem = self._period - (time.perf_counter() - t0)
            if rem > 0:
                time.sleep(rem)

    def start(self):
        self._samples.clear()
        self._stop.clear()
        self._thread.start()

    def stop(self) -> dict:
        self._stop.set()
        self._thread.join(timeout=2.0)
        if not self._samples:
            return {"mean_mw": None, "n_samples": 0}
        s = self._samples
        return {
            "mean_mw":   _mean(s),
            "std_mw":    _std(s),
            "median_mw": _median(s),
            "min_mw":    min(s),
            "max_mw":    max(s),
            "n_samples": len(s),
        }


# ── Benchmark harness ─────────────────────────────────────────────────────────

def benchmark_hw(drv: NNAcceleratorDriver,
                 obs_int8,
                 n_runs: int,
                 warmup: int = 5) -> dict:
    """
    Time the full MMIO round-trip: obs write → trigger → poll done → read action.
    Returns latency statistics in microseconds.
    """
    # Warmup (fills TLB / D-cache)
    for _ in range(warmup):
        drv.infer(obs_int8)

    latencies_us = []
    for _ in range(n_runs):
        t0 = time.perf_counter()
        drv.infer(obs_int8)
        t1 = time.perf_counter()
        latencies_us.append((t1 - t0) * 1e6)

    lat = latencies_us
    q25, q75 = _percentile(lat, 25), _percentile(lat, 75)
    return {
        "median_us": _median(lat),
        "iqr_us":    q75 - q25,
        "mean_us":   _mean(lat),
        "min_us":    min(lat),
        "max_us":    max(lat),
        "p95_us":    _percentile(lat, 95),
        "n_runs":    n_runs,
    }



# ── Main ─────────────────────────────────────────────────────────────────────

def main():
    ap = argparse.ArgumentParser(description="Phase 4 FPGA accelerator latency benchmark")
    ap.add_argument("--base",  type=lambda x: int(x, 0), default=DEFAULT_BASE_ADDR,
                    help="MMIO base address of nn_accelerator (default: 0xf0000000)")
    ap.add_argument("--scale", type=float, default=DEFAULT_OBS_SCALE,
                    help="Observation quantization scale (default: 16.0)")
    ap.add_argument("--runs",  type=int, default=100,
                    help="Number of timed inference calls")
    ap.add_argument("--power", action="store_true",
                    help="Sample INA219 power during benchmark (requires smbus2)")
    ap.add_argument("--out",   default="/root/phase4_results.json",
                    help="Output JSON path")
    args = ap.parse_args()

    print(f"[Phase 4] FPGA nn_accelerator benchmark")
    print(f"          Base:  0x{args.base:08X}")
    print(f"          Scale: {args.scale}")
    print(f"          Runs:  {args.runs}\n")

    obs_float = [0.05, 0.05, 0.05, 0.05]

    with NNAcceleratorDriver(base_addr=args.base, obs_scale=args.scale) as drv:
        obs_int8 = drv.quantize_obs(obs_float)
        print(f"  obs_float = {obs_float}")
        print(f"  obs_int8  = {obs_int8}")
        action = drv.infer(obs_int8)
        print(f"  action    = {action}")
        print()

        power_sampler = None
        if args.power:
            power_sampler = AsyncPowerSampler(rate_hz=100)
            power_sampler.start()

        print(f"  Benchmarking {args.runs} runs ...")
        lat = benchmark_hw(drv, obs_int8, args.runs)

        power = None
        if power_sampler:
            power = power_sampler.stop()

    print(f"  Median: {lat['median_us']:.2f} µs  "
          f"IQR: ±{lat['iqr_us']/2:.2f} µs  "
          f"(min={lat['min_us']:.2f}, max={lat['max_us']:.2f}, "
          f"p95={lat['p95_us']:.2f})")
    if power and power.get("mean_mw"):
        print(f"  Power:  {power['mean_mw']:.1f} mW  "
              f"(n={power['n_samples']} samples)")

    results = {
        "latency": lat,
        "meta": {
            "platform":   "FPGA nn_accelerator (100 MHz)",
            "base_addr":  f"0x{args.base:08X}",
            "obs_sample": obs_float,
            "obs_int8":   obs_int8,
            "action":     action,
            "n_runs":     args.runs,
        },
    }
    if power:
        results["power"] = power

    with open(args.out, "w") as f:
        json.dump(results, f, indent=2)
    print(f"\n[OK] Results → {args.out}")


if __name__ == "__main__":
    main()