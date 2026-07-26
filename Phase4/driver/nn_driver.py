"""
Phase 4 — Linux Userspace Driver for nn_accelerator (MMIO via mmio.so)
=======================================================================
Communicates with the FPGA nn_accelerator peripheral from Linux running
on the VexRiscv RISC-V core.

WHY mmio.so instead of Python mmap:
  Python's mmap.write() / struct.pack_into generate byte-by-byte store (sb)
  instructions. The LiteX CSR bus treats a byte write as a 32-bit broadcast
  (the single byte is replicated to all 4 bytes of the register word), so the
  value is always corrupted. Using a C volatile uint32_t * pointer forces a
  single word-wide sw instruction, which is correct.

Prerequisites (on the RISC-V board):
  1. The LiteX SoC built with nn_accelerator mapped at MMIO_BASE.
  2. mmio.so cross-compiled from mmio.c and placed in the same directory
     as this file (or at the path in the MMIO_LIB env variable).
  3. Linux running with /dev/mem accessible (CONFIG_STRICT_DEVMEM=n).
  4. Run as root.

Cross-compile mmio.so on the host:
  CROSS=phase3/buildroot-2024.02/output/host/bin/riscv32-buildroot-linux-gnu-gcc
  $CROSS -shared -fPIC -O2 -o phase4/driver/mmio.so phase4/driver/mmio.c

Deploy to SD card:
  sudo mount /dev/sdb2 /tmp/mnt
  sudo cp phase4/driver/mmio.so /tmp/mnt/root/
  sudo cp phase4/driver/nn_driver.py /tmp/mnt/root/
  sudo cp phase4/driver/measure.py   /tmp/mnt/root/
  sudo umount /tmp/mnt

MMIO register map (offsets from base_addr, 32-bit word-addressed):
  +0x00  obs[0]   write: int8 observation[0]
  +0x04  obs[1]   write: int8 observation[1]
  +0x08  obs[2]   write: int8 observation[2]
  +0x0C  obs[3]   write: int8 observation[3]
  +0x10  control  write: bit 0 = start trigger
  +0x14  status   read:  bit 0 = done
  +0x18  action   read:  bit 0 = argmax result (0 or 1)
"""

import ctypes
import os
import time

DEFAULT_BASE_ADDR = int(os.environ.get("NN_MMIO_BASE", "0xf0000000"), 16)
DEFAULT_OBS_SCALE = 16.0

# mmio.so is expected next to this file, or set MMIO_LIB env variable
_DEFAULT_LIB = os.path.join(os.path.dirname(os.path.abspath(__file__)), "mmio.so")


class NNAcceleratorDriver:
    """
    Thin wrapper around the nn_accelerator MMIO interface.
    Uses mmio.so (C library) for correct 32-bit register writes.
    """

    REG_OBS0    = 0x00
    REG_OBS1    = 0x04
    REG_OBS2    = 0x08
    REG_OBS3    = 0x0C
    REG_CONTROL = 0x10
    REG_STATUS  = 0x14
    REG_ACTION  = 0x18

    def __init__(self, base_addr=DEFAULT_BASE_ADDR,
                 obs_scale=DEFAULT_OBS_SCALE,
                 timeout_us=1000.0,
                 lib_path=None):
        self._base_addr  = base_addr
        self._obs_scale  = obs_scale
        self._timeout_us = timeout_us

        path = lib_path or os.environ.get("MMIO_LIB", _DEFAULT_LIB)
        if not os.path.exists(path):
            raise FileNotFoundError(
                f"mmio.so not found at: {path}\n"
                "Cross-compile it first:\n"
                "  CROSS=phase3/buildroot-2024.02/output/host/bin/"
                "riscv32-buildroot-linux-gnu-gcc\n"
                "  $CROSS -shared -fPIC -O2 -o phase4/driver/mmio.so "
                "phase4/driver/mmio.c"
            )

        self._lib = ctypes.CDLL(path)
        self._lib.mmio_open.restype  = ctypes.c_int
        self._lib.mmio_open.argtypes = [ctypes.c_uint32]
        self._lib.mmio_rd.restype    = ctypes.c_uint32
        self._lib.mmio_rd.argtypes   = [ctypes.c_uint32]
        self._lib.mmio_wr.restype    = None
        self._lib.mmio_wr.argtypes   = [ctypes.c_uint32, ctypes.c_uint32]
        self._lib.mmio_close.restype = None
        self._lib.mmio_bench.restype  = ctypes.c_uint32
        self._lib.mmio_bench.argtypes = [
            ctypes.c_int32, ctypes.c_int32, ctypes.c_int32, ctypes.c_int32,
            ctypes.c_int,
        ]

        rc = self._lib.mmio_open(base_addr)
        if rc != 0:
            raise OSError(
                f"mmio_open(0x{base_addr:08X}) failed. "
                "Check /dev/mem permissions (run as root?)."
            )

    def _write32(self, offset, value):
        self._lib.mmio_wr(offset, int(value) & 0xFFFFFFFF)

    def _read32(self, offset):
        return int(self._lib.mmio_rd(offset))

    def quantize_obs(self, obs_float):
        """Convert float CartPole observation to int8 list using obs_scale."""
        return [max(-127, min(127, int(round(float(v) * self._obs_scale))))
                for v in obs_float]

    def infer(self, obs_int8):
        """
        Run one inference on the hardware accelerator.
        obs_int8: list of 4 int8 values.
        Returns action (0 or 1).
        """
        if len(obs_int8) != 4:
            raise ValueError(f"Expected 4 observations, got {len(obs_int8)}")

        self._write32(self.REG_OBS0, int(obs_int8[0]) & 0xFF)
        self._write32(self.REG_OBS1, int(obs_int8[1]) & 0xFF)
        self._write32(self.REG_OBS2, int(obs_int8[2]) & 0xFF)
        self._write32(self.REG_OBS3, int(obs_int8[3]) & 0xFF)
        self._write32(self.REG_CONTROL, 0x1)

        deadline = time.perf_counter() + self._timeout_us * 1e-6
        while True:
            status = self._read32(self.REG_STATUS)
            if status & 0x1:
                break
            if time.perf_counter() > deadline:
                raise TimeoutError(
                    f"nn_accelerator did not complete within {self._timeout_us} µs. "
                    f"Last status: 0x{status:08X}"
                )

        return int(self._read32(self.REG_ACTION) & 0x1)

    def infer_float(self, obs_float):
        """Convenience: quantize then infer."""
        return self.infer(self.quantize_obs(obs_float))

    def bench_c(self, obs_int8, n_runs=1000):
        """
        C-level latency benchmark using clock_gettime — no Python overhead per sample.
        Returns average nanoseconds per inference.
        """
        return int(self._lib.mmio_bench(
            obs_int8[0], obs_int8[1], obs_int8[2], obs_int8[3], n_runs
        ))

    def dump_registers(self):
        print(f"[NNDriver] Base = 0x{self._base_addr:08X}")
        for name, off in [
            ("obs[0]",  self.REG_OBS0),
            ("obs[1]",  self.REG_OBS1),
            ("obs[2]",  self.REG_OBS2),
            ("obs[3]",  self.REG_OBS3),
            ("control", self.REG_CONTROL),
            ("status",  self.REG_STATUS),
            ("action",  self.REG_ACTION),
        ]:
            print(f"  {name:<10} [+0x{off:02X}] = 0x{self._read32(off):08X}")

    def close(self):
        if hasattr(self, "_lib"):
            self._lib.mmio_close()

    def __enter__(self):
        return self

    def __exit__(self, *_):
        self.close()


# ── Standalone sanity test ────────────────────────────────────────────────────

if __name__ == "__main__":
    import argparse
    ap = argparse.ArgumentParser(description="nn_accelerator MMIO sanity test")
    ap.add_argument("--base",  type=lambda x: int(x, 0), default=DEFAULT_BASE_ADDR)
    ap.add_argument("--scale", type=float, default=DEFAULT_OBS_SCALE)
    ap.add_argument("--obs",   type=float, nargs=4, default=[0.05, 0.05, 0.05, 0.05])
    args = ap.parse_args()

    print(f"[NNDriver] Testing accelerator at 0x{args.base:08X}")
    with NNAcceleratorDriver(base_addr=args.base, obs_scale=args.scale) as drv:
        drv.dump_registers()
        obs_i8 = drv.quantize_obs(args.obs)
        print(f"  obs_float = {args.obs}")
        print(f"  obs_int8  = {obs_i8}")
        action = drv.infer(obs_i8)
        print(f"  action    = {action}")
        ns = drv.bench_c(obs_i8, n_runs=1000)
        print(f"  C-bench   = {ns} ns = {ns/1000:.2f} µs per inference")
