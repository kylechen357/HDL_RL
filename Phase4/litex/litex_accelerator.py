"""
Phase 4 — LiteX SoC Integration: nn_accelerator Peripheral
===========================================================
Wraps the Verilog nn_accelerator as a LiteX module that:
  • Plugs into the Wishbone interconnect of the VexRiscv SoC.
  • Exposes seven 32-bit CSR registers (obs[0:3], control, status, action).
  • Gets assigned an automatic address in the SoC address map.
  • Generates csr.csv / csr.json at build time so the driver can find
    the MMIO base address without hard-coding it.

Integration into a LiteX SoC target (e.g., digilent_nexys4ddr.py):
    from litex_accelerator import NNAcceleratorPeripheral

    class BaseSoC(SoCCore):
        def __init__(self, ...):
            super().__init__(...)
            # ... existing peripherals ...
            self.submodules.nn_accel = NNAcceleratorPeripheral(
                platform=platform,
                data_dir="/path/to/phase4/data"   # hex files embedded at synth
            )
            self.add_csr("nn_accel")

    # After SoC instantiation, the MMIO address appears in:
    #   build/nexys4ddr/csr.csv  →  nn_accel_obs0, nn_accel_control, ...
    # Use in driver:
    #   BASE = soc.csr_map["nn_accel"]

Usage requirements:
    pip install litex migen litex-boards
"""

import os
from migen import *
from litex.soc.interconnect.csr import AutoCSR, CSRStorage, CSRStatus, CSRField
from litex.soc.integration.soc import SoCRegion


class NNAcceleratorPeripheral(Module, AutoCSR):
    """
    LiteX wrapper for the nn_accelerator Verilog RTL.

    The Verilog Instance uses LiteX's ``Instance`` primitive which Migen
    converts to a Verilog ``module instantiation`` during SoC build.
    Weight hex files are embedded at synthesis time via the ``DATA_DIR``
    parameter passed to the RTL module.
    """

    def __init__(self, platform, data_dir: str = "./data"):
        # ── CSR registers (LiteX automatically maps these to Wishbone) ────────
        self._obs0    = CSRStorage(8,  name="obs0",    description="int8 obs[0]")
        self._obs1    = CSRStorage(8,  name="obs1",    description="int8 obs[1]")
        self._obs2    = CSRStorage(8,  name="obs2",    description="int8 obs[2]")
        self._obs3    = CSRStorage(8,  name="obs3",    description="int8 obs[3]")
        self._control = CSRStorage(1,  name="control", description="Write 1 to start")
        self._status  = CSRStatus(2,   name="status",
                                  description="bit0=done, bit1=busy")
        self._action  = CSRStatus(1,   name="action",  description="Argmax output")

        # ── Internal wires bridging CSR ↔ RTL ─────────────────────────────────
        reg_addr  = Signal(4)
        reg_we    = Signal()
        reg_wdata = Signal(32)
        reg_rdata = Signal(32)
        o_done    = Signal()
        o_busy    = Signal()
        o_action  = Signal()

        # Priority-encoded combinatorial write mux.
        # CSRStorage.re is high for exactly one cycle when the CPU writes.
        # When no write is pending, reg_we=0 (idle).
        self.comb += [
            If(self._obs0.re,
                reg_we.eq(1), reg_addr.eq(0),
                reg_wdata.eq(Cat(self._obs0.storage, Signal(24)))
            ).Elif(self._obs1.re,
                reg_we.eq(1), reg_addr.eq(1),
                reg_wdata.eq(Cat(self._obs1.storage, Signal(24)))
            ).Elif(self._obs2.re,
                reg_we.eq(1), reg_addr.eq(2),
                reg_wdata.eq(Cat(self._obs2.storage, Signal(24)))
            ).Elif(self._obs3.re,
                reg_we.eq(1), reg_addr.eq(3),
                reg_wdata.eq(Cat(self._obs3.storage, Signal(24)))
            ).Elif(self._control.re,
                reg_we.eq(1), reg_addr.eq(4),
                reg_wdata.eq(Cat(self._control.storage, Signal(31)))
            ).Else(
                reg_we.eq(0), reg_addr.eq(0), reg_wdata.eq(0)
            )
        ]

        # Route direct RTL outputs to CSR status registers
        self.comb += [
            self._status.status[0].eq(o_done),
            self._status.status[1].eq(o_busy),
            self._action.status.eq(o_action),
        ]

        # ── RTL Instance ──────────────────────────────────────────────────────
        # Verilog files must be added to the platform's sources.
        _rtl_dir = os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "rtl")
        platform.add_source(os.path.join(_rtl_dir, "mac_pe.v"))
        platform.add_source(os.path.join(_rtl_dir, "pe_array.v"))
        platform.add_source(os.path.join(_rtl_dir, "nn_accelerator.v"))

        self.specials += Instance(
            "nn_accelerator",
            # Parameters
            p_SHIFT    = 6,
            p_DATA_DIR = data_dir,
            # Clock/reset
            i_clk      = ClockSignal("sys"),
            i_rst_n    = ~ResetSignal("sys"),
            # Register interface
            i_reg_addr  = reg_addr,
            i_reg_we    = reg_we,
            i_reg_wdata = reg_wdata,
            o_reg_rdata = reg_rdata,
            # Direct status/action outputs
            o_o_done    = o_done,
            o_o_busy    = o_busy,
            o_o_action  = o_action,
        )


# ── Helper: read MMIO base from LiteX-generated csr.json ─────────────────────

def get_mmio_base(csr_json_path: str, peripheral_name: str = "nn_accel") -> int:
    """
    Parse the LiteX csr.json build artifact to find the MMIO base address.
    Call this on the host or board after a successful SoC build.

    Example:
        base = get_mmio_base("build/nexys4ddr/csr.json")
        print(f"Accelerator at 0x{base:08X}")
    """
    import json
    with open(csr_json_path) as f:
        csr = json.load(f)
    # LiteX names registers as "<peripheral>_<register>"
    key = f"{peripheral_name}_obs0"
    if key not in csr:
        raise KeyError(f"'{key}' not found in {csr_json_path}. "
                       f"Available: {list(csr.keys())[:10]}")
    return int(csr[key]["addr"], 16)


# ── Standalone: print address map after build ─────────────────────────────────

if __name__ == "__main__":
    import argparse, json
    parser = argparse.ArgumentParser(
        description="Print nn_accelerator MMIO addresses from LiteX build")
    parser.add_argument("csr_json", help="Path to build/nexys4ddr/csr.json")
    parser.add_argument("--peripheral", default="nn_accel")
    args = parser.parse_args()

    with open(args.csr_json) as f:
        csr = json.load(f)

    prefix = args.peripheral + "_"
    print(f"\nnn_accelerator MMIO register map:")
    print(f"  {'Register':<20} {'Address'}")
    print(f"  {'-'*35}")
    for key, val in sorted(csr.items()):
        if key.startswith(prefix):
            print(f"  {key[len(prefix):]:<20} 0x{int(val['addr'], 16):08X}")

    try:
        base = get_mmio_base(args.csr_json, args.peripheral)
        print(f"\n  Driver command:")
        print(f"  python3 measure.py --base 0x{base:08X}")
    except KeyError as e:
        print(f"\n  [WARN] {e}")
