#!/usr/bin/env bash
# =============================================================================
# run_verilator.sh — Build and run the Verilator simulation
# =============================================================================
# Prerequisites:
#   verilator >= 4.200   (apt-get install verilator, or build from source)
#   g++ >= 9 or clang++ >= 9
#
# Usage:
#   cd phase4/sim
#   bash run_verilator.sh          # build + run with test vectors from verify.py
#   bash run_verilator.sh --build  # build only
#   bash run_verilator.sh --clean  # remove build artifacts
#
# The script:
#   1. Runs export_weights_hex.py to ensure hex files are up-to-date.
#   2. Compiles the Verilog + C++ testbench with Verilator.
#   3. Executes the simulation, reading test vectors from verify.py stdin.
#   4. Prints pass/fail for each test case.
# =============================================================================
set -euo pipefail
SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
RTL_DIR="$SCRIPT_DIR/../rtl"
DATA_DIR="$SCRIPT_DIR/../data"
TOOLS_DIR="$SCRIPT_DIR/../tools"
BUILD_DIR="$SCRIPT_DIR/obj_dir"

# ── Parse args ───────────────────────────────────────────────────────────────
BUILD_ONLY=0
CLEAN=0
for arg in "$@"; do
    case "$arg" in
        --build) BUILD_ONLY=1 ;;
        --clean) CLEAN=1 ;;
    esac
done

if [ "$CLEAN" -eq 1 ]; then
    rm -rf "$BUILD_DIR" sim_output.txt nn_accelerator.vcd
    echo "[run_verilator] Clean done."
    exit 0
fi

# ── Step 1: Generate hex weight files if missing ─────────────────────────────
if [ ! -f "$DATA_DIR/weights_l1.hex" ]; then
    echo "[run_verilator] Generating hex weight files..."
    python3 "$TOOLS_DIR/export_weights_hex.py"
fi

# ── Step 2: Verilate + compile ───────────────────────────────────────────────
echo "[run_verilator] Compiling with Verilator..."
verilator \
    --cc \
    --exe \
    --build \
    -Wall \
    -Wno-UNUSED \
    -Wno-UNDRIVEN \
    -Wno-WIDTH \
    -GDATA_DIR="\"$DATA_DIR\"" \
    -I"$RTL_DIR" \
    "$RTL_DIR/mac_pe.v" \
    "$RTL_DIR/pe_array.v" \
    "$RTL_DIR/nn_accelerator.v" \
    "$SCRIPT_DIR/tb_verilator.cpp" \
    --Mdir "$BUILD_DIR" \
    --top-module nn_accelerator \
    -CFLAGS "-std=c++17 -O2"

echo "[run_verilator] Build complete → $BUILD_DIR/Vnn_accelerator"

if [ "$BUILD_ONLY" -eq 1 ]; then
    exit 0
fi

# ── Step 3: Run verify.py (generates test vectors + runs sim) ────────────────
echo "[run_verilator] Running verification..."
python3 "$SCRIPT_DIR/verify.py" \
    --data-dir "$DATA_DIR" \
    --sim-bin  "$BUILD_DIR/Vnn_accelerator"

echo "[run_verilator] Done."
