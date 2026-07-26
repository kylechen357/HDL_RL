"""
Phase 3 — INA219 Power Monitor (RISC-V Linux, Pmod I2C)
=========================================================
Measures board power consumption via an INA219 current sensor connected
to the Nexys A7's Pmod JA header using Linux I2C (smbus2).

Hardware wiring (INA219 → Nexys A7 Pmod JA):
    INA219 SDA  → JA pin 2 (SDA / Pmod I2C)
    INA219 SCL  → JA pin 4 (SCL / Pmod I2C)
    INA219 VCC  → JA pin 6 (3.3 V)
    INA219 GND  → JA pin 5 (GND)
    INA219 IN+/IN-: in series with the 5 V USB power rail

Pre-requisites on the RISC-V board:
    pip3 install smbus2
    i2cdetect -y 0      ← should show device at 0x40

Usage:
    python3 power_monitor.py --duration 10    # 10-second log
    python3 power_monitor.py --cmd "python3 inference.py"   # wrap a command

Saves results to power_log.json.
"""

import argparse
import json
import os
import subprocess
import sys
import threading
import time

try:
    import smbus2
    HAS_SMBUS = True
except ImportError:
    HAS_SMBUS = False
    print("[WARN] smbus2 not installed — running in stub mode (returns 0.0 mW).")


# ── INA219 Driver ─────────────────────────────────────────────────────────────

class INA219:
    """
    Minimal INA219 driver over Linux I2C via smbus2.

    Default configuration (matches power-on reset values):
        Bus voltage range : 32 V
        Shunt resistance  : 0.1 Ω (typical breakout board)
        Full-scale current: 3.2 A (PGA = /8)
        Power LSB         : 20 mW
        Current LSB       : 0.1 mA (with calibration register = 4096)
    """

    REG_CONFIG      = 0x00
    REG_SHUNT_V     = 0x01   # µV / 10 per LSB = 10 µV LSB
    REG_BUS_V       = 0x02   # mV / 4 per LSB (bits [15:3])
    REG_POWER       = 0x03   # 20 mW per LSB
    REG_CURRENT     = 0x04   # 0.1 mA per LSB (requires calibration)
    REG_CALIBRATION = 0x05

    CONFIG_RESET    = 0x399F  # 32V, gain /8, 12-bit, continuous shunt+bus
    CALIBRATION_VAL = 0x1000  # gives current LSB = 0.1 mA for 0.1 Ω shunt

    def __init__(self, bus_id: int = 0, address: int = 0x40):
        if not HAS_SMBUS:
            self._stub = True
            return
        self._stub = False
        self._bus  = smbus2.SMBus(bus_id)
        self._addr = address
        self._write_reg(self.REG_CONFIG,      self.CONFIG_RESET)
        self._write_reg(self.REG_CALIBRATION, self.CALIBRATION_VAL)

    def _write_reg(self, reg: int, value: int):
        hi = (value >> 8) & 0xFF
        lo = value & 0xFF
        self._bus.write_i2c_block_data(self._addr, reg, [hi, lo])

    def _read_reg(self, reg: int) -> int:
        raw = self._bus.read_i2c_block_data(self._addr, reg, 2)
        return (raw[0] << 8) | raw[1]

    def bus_voltage_mv(self) -> float:
        if self._stub:
            return 5000.0
        raw = self._read_reg(self.REG_BUS_V)
        return ((raw >> 3) & 0x1FFF) * 4.0   # mV

    def shunt_voltage_uv(self) -> float:
        if self._stub:
            return 0.0
        raw = self._read_reg(self.REG_SHUNT_V)
        if raw > 0x7FFF:
            raw -= 0x10000
        return raw * 10.0   # µV

    def current_ma(self) -> float:
        if self._stub:
            return 0.0
        raw = self._read_reg(self.REG_CURRENT)
        if raw > 0x7FFF:
            raw -= 0x10000
        return raw * 0.1   # mA (with CALIBRATION_VAL = 0x1000)

    def power_mw(self) -> float:
        """Direct power register reading (most accurate)."""
        if self._stub:
            return 0.0
        raw = self._read_reg(self.REG_POWER)
        return raw * 20.0   # mW

    def read_all(self) -> dict:
        vbus_mv  = self.bus_voltage_mv()
        i_ma     = self.current_ma()
        p_mw_reg = self.power_mw()
        return {
            "bus_mv":          vbus_mv,
            "current_ma":      i_ma,
            "power_mw_reg":    p_mw_reg,
            "power_mw_calc":   vbus_mv * i_ma / 1000.0,   # V*A = W → mW
        }

    def close(self):
        if not self._stub:
            self._bus.close()


# ── Logging harness ───────────────────────────────────────────────────────────

class PowerLogger:
    def __init__(self, ina: INA219, sample_rate_hz: float = 100):
        self._ina         = ina
        self._period_s    = 1.0 / sample_rate_hz
        self._samples     = []
        self._stop        = threading.Event()
        self._thread      = None

    def start(self):
        self._samples.clear()
        self._stop.clear()
        self._thread = threading.Thread(target=self._loop, daemon=True)
        self._thread.start()

    def _loop(self):
        while not self._stop.is_set():
            t0 = time.perf_counter()
            try:
                self._samples.append({
                    "t":  time.time(),
                    **self._ina.read_all(),
                })
            except Exception:
                pass
            elapsed = time.perf_counter() - t0
            rem = self._period_s - elapsed
            if rem > 0:
                time.sleep(rem)

    def stop(self) -> dict:
        self._stop.set()
        if self._thread:
            self._thread.join(timeout=2.0)
        return self.stats()

    def stats(self) -> dict:
        if not self._samples:
            return {"n_samples": 0, "mean_mw": None}
        powers = [s["power_mw_reg"] for s in self._samples]
        n    = len(powers)
        mean = sum(powers) / n
        std  = (sum((x - mean) ** 2 for x in powers) / n) ** 0.5
        sp   = sorted(powers)
        med  = sp[n // 2] if n % 2 else (sp[n // 2 - 1] + sp[n // 2]) / 2.0
        return {
            "n_samples":  n,
            "mean_mw":    mean,
            "std_mw":     std,
            "median_mw":  med,
            "min_mw":     min(powers),
            "max_mw":     max(powers),
            "duration_s": self._samples[-1]["t"] - self._samples[0]["t"]
                          if n > 1 else 0.0,
        }


# ── Main ─────────────────────────────────────────────────────────────────────

def main():
    parser = argparse.ArgumentParser(description="INA219 power monitor for RISC-V board")
    parser.add_argument("--bus",      type=int,   default=0,    help="I2C bus number")
    parser.add_argument("--addr",     type=lambda x: int(x, 0), default=0x40)
    parser.add_argument("--rate",     type=float, default=100,  help="Sample rate Hz")
    parser.add_argument("--duration", type=float, default=None, help="Log for N seconds")
    parser.add_argument("--cmd",      type=str,   default=None, help="Shell command to wrap")
    parser.add_argument("--out",      default="power_log.json")
    args = parser.parse_args()

    print(f"[INA219] Bus {args.bus}, address 0x{args.addr:02X}, {args.rate:.0f} Hz")

    ina    = INA219(bus_id=args.bus, address=args.addr)
    logger = PowerLogger(ina, sample_rate_hz=args.rate)

    if args.cmd:
        print(f"[INA219] Wrapping command: {args.cmd}")
        logger.start()
        t0 = time.time()
        ret = subprocess.run(args.cmd, shell=True)
        elapsed = time.time() - t0
        stats = logger.stop()
        print(f"[INA219] Command finished in {elapsed:.2f} s, exit code {ret.returncode}")
    elif args.duration:
        print(f"[INA219] Logging for {args.duration} s ...")
        logger.start()
        time.sleep(args.duration)
        stats = logger.stop()
    else:
        # Continuous print mode
        print("[INA219] Continuous mode (Ctrl-C to stop)")
        try:
            while True:
                r = ina.read_all()
                print(f"\r  {r['bus_mv']:.0f} mV  {r['current_ma']:.1f} mA  "
                      f"{r['power_mw_reg']:.1f} mW", end="", flush=True)
                time.sleep(0.1)
        except KeyboardInterrupt:
            print()
        ina.close()
        return

    ina.close()
    if stats["n_samples"] > 0:
        print(f"\n  Mean power : {stats['mean_mw']:.1f} mW")
        print(f"  Std        : {stats['std_mw']:.1f} mW")
        print(f"  Samples    : {stats['n_samples']} over {stats['duration_s']:.2f} s")

    with open(args.out, "w") as f:
        json.dump({"power": stats, "args": vars(args)}, f, indent=2)
    print(f"  Saved → {args.out}")


if __name__ == "__main__":
    main()
