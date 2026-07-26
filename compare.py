#!/usr/bin/env python3
"""
compare.py — Latency / Power / Reward comparison across all variants
=====================================================================
Reads (auto-discovered or via flags):
  phase3_results.json   RISC-V CPU variants   (Phase 3)
  rpi_results.json      Raspberry Pi 4 ARM    (optional)
  phase4_results.json   FPGA hardware run     (Phase 4, optional)
  reward.json           CartPole episodes     (optional, from eval_reward.py)

RTL simulation result (Verilator, 144 cyc / 100 MHz) is always shown.

Usage:
  python3 compare.py
  python3 compare.py --phase3 /path/to/phase3_results.json
  python3 compare.py --rpi rpi_results.json
  python3 compare.py --csv report.csv
"""

import argparse
import csv
import json
import os

SCRIPT_DIR = os.path.dirname(os.path.realpath(__file__))

RTL_SIM_LAT_US = 1.44   # 144 cycles @ 100 MHz (Verilator verified)
RTL_SIM_CYCLES = 144


def load_json(path):
    if path and os.path.exists(path):
        with open(path) as f:
            return json.load(f)
    return None


def _first_existing(*paths):
    return next((p for p in paths if p and os.path.exists(p)), None)


# ── Formatting helpers ────────────────────────────────────────────────────────

def fmt_lat(us):
    if us is None:
        return "—"
    return f"{us:.2f} µs"


def fmt_power(mw):
    return f"{mw:.0f}" if mw is not None else "—"


def fmt_reward(r):
    return f"{r:.1f}" if r is not None else "—"


def speedup_str(ref_us, us):
    if ref_us is None or us is None or us == 0:
        return "—"
    s = ref_us / us
    if s < 1.0:
        return f"{1/s:.1f}× slower"
    if s >= 1_000:
        return f"{s/1_000:.0f}k×"
    return f"{s:.0f}×"


# ── Add rows from a CPU results JSON ─────────────────────────────────────────

def _add_cpu_rows(rows, data, platform, rw):
    for v in ("fp32_tanh", "int8_tanh", "int8_relu_hw"):
        lat_us = (data.get(v) or {}).get("latency", {}).get("median_us")
        pwr_mw = (data.get(v) or {}).get("power",   {}).get("mean_mw")
        rew_v  = ((rw.get(v) or {}).get("mean_reward")) if rw else None
        rows.append(dict(variant=v, platform=platform,
                         lat_us=lat_us, power_mw=pwr_mw, reward=rew_v, note=""))


# ── Main ─────────────────────────────────────────────────────────────────────

def main():
    ap = argparse.ArgumentParser(description="Compare latency / power / reward across variants")
    ap.add_argument("--phase3", default=None, help="path to phase3_results.json (RISC-V)")
    ap.add_argument("--rpi",    default=None, help="path to rpi_results.json (Raspberry Pi 4)")
    ap.add_argument("--phase4", default=None, help="path to phase4_results.json (FPGA)")
    ap.add_argument("--reward", default=None, help="path to reward.json")
    ap.add_argument("--csv",    default=None, help="write CSV to this path")
    args = ap.parse_args()

    p3_path  = _first_existing(
        args.phase3,
        os.path.join(SCRIPT_DIR, "phase3_results.json"),
    )
    rpi_path = _first_existing(
        args.rpi,
        os.path.join(SCRIPT_DIR, "rpi_results.json"),
    )
    p4_path  = _first_existing(args.phase4, os.path.join(SCRIPT_DIR, "phase4_results.json"))
    rw_path  = _first_existing(args.reward,
                                os.path.join(SCRIPT_DIR, "reward.json"),
                                os.path.join(SCRIPT_DIR, "phase3", "reward.json"))

    p3  = load_json(p3_path)
    rpi = load_json(rpi_path)
    p4  = load_json(p4_path)
    rw  = load_json(rw_path)

    rows = []

    # ── Raspberry Pi 4 ───────────────────────────────────────────────────────
    if rpi:
        rpi_platform = (rpi.get("meta") or {}).get("platform", "Raspberry Pi 4 (ARM Cortex-A72)")
        _add_cpu_rows(rows, rpi, rpi_platform, rw)

    # ── RISC-V CPU variants ──────────────────────────────────────────────────
    if p3:
        p3_platform = (p3.get("meta") or {}).get("platform", "RISC-V VexRiscv (Nexys A7)")
        _add_cpu_rows(rows, p3, p3_platform, rw)

    # ── RTL simulation (Verilator, always present) ────────────────────────────
    rows.append(dict(variant="int8_relu_hw", platform="RTL sim (Verilator, 100 MHz)",
                     lat_us=RTL_SIM_LAT_US, power_mw=None, reward=None,
                     note=f"{RTL_SIM_CYCLES} cyc"))

    # ── Phase 4: FPGA hardware run ────────────────────────────────────────────
    if p4:
        lat_us = (p4.get("latency") or {}).get("median_us")
        pwr_mw = (p4.get("power")   or {}).get("mean_mw")
        rew_v  = ((rw.get("int8_relu_hw_fpga") or {}).get("mean_reward")) if rw else None
        rows.append(dict(variant="int8_relu_hw", platform="FPGA nn_accelerator (100 MHz)",
                         lat_us=lat_us, power_mw=pwr_mw, reward=rew_v, note=""))

    # Reference latency = int8_relu_hw on RISC-V CPU
    ref_us = next((r["lat_us"] for r in rows
                   if r["variant"] == "int8_relu_hw" and "RISC-V" in r["platform"]), None)

    # ── Print table ───────────────────────────────────────────────────────────
    W = [14, 34, 16, 10, 12]
    HDRS = ["Variant", "Platform", "Latency", "Reward", "Speedup"]
    sep = "+" + "+".join("-" * (w + 2) for w in W) + "+"

    def row_line(cols):
        return "|" + "|".join(f" {str(c):<{W[i]}} " for i, c in enumerate(cols)) + "|"

    print()
    print(sep)
    print(row_line(HDRS))
    print(sep)
    for r in rows:
        sp = speedup_str(ref_us, r["lat_us"])
        lat_str = fmt_lat(r["lat_us"])
        if r.get("note"):
            lat_str += f" ({r['note']})"
        print(row_line([
            r["variant"], r["platform"], lat_str,
            fmt_reward(r.get("reward")),
            sp,
        ]))
    print(sep)
    print()

    # ── Missing data hints ────────────────────────────────────────────────────
    missing = []
    if not p3:
        missing.append("phase3_results.json  → copy from board SD card (after running inference.py)")
    if not rpi:
        missing.append("rpi_results.json     → run inference.py on RPi with --out rpi_results.json")
    if not p4:
        missing.append("phase4_results.json  → run phase4/driver/measure.py on board")
    if not rw:
        missing.append("reward.json          → run phase3/eval_reward.py on host")
    if missing:
        print("  Missing data:")
        for m in missing:
            print(f"    [!] {m}")
        print()

    # ── CSV export ────────────────────────────────────────────────────────────
    if args.csv:
        for r in rows:
            r["speedup"] = speedup_str(ref_us, r["lat_us"])
        fields = ["variant", "platform", "lat_us", "reward", "speedup"]
        with open(args.csv, "w", newline="") as f:
            w = csv.DictWriter(f, fieldnames=fields, extrasaction="ignore")
            w.writeheader()
            w.writerows(rows)
        print(f"  Saved → {args.csv}")


if __name__ == "__main__":
    main()
