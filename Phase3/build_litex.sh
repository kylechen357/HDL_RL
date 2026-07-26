#!/usr/bin/env bash
# =============================================================================
# Phase 3 — Build LiteX SoC + Linux image for Digilent Nexys A7 (nexys4ddr)
#
# Requirements:
#   - Python ≥ 3.8 with litex + litex-boards installed
#   - Vivado 2024.1 installed at /home/kylechen/Xilinx/Vivado/2024.1/
#   - USB-JTAG cable connected (for --load)
#   - RISC-V cross toolchain: sudo apt install gcc-riscv64-unknown-elf
#   - Java + SBT (for VexRiscv netlist generation):
#       sudo apt install default-jdk
#       echo "deb https://repo.scala-sbt.org/scalasbt/debian all main" | sudo tee /etc/apt/sources.list.d/sbt.list
#       curl -sL "https://keyserver.ubuntu.com/pks/lookup?op=get&search=0x2EE0EA64E40A89B84B2DF73499E82A75642AC823" | sudo apt-key add -
#       sudo apt update && sudo apt install sbt
# =============================================================================
set -euo pipefail

IMAGES_DIR="$(dirname "$(realpath "$0")")/images/nexys4ddr"
SCRIPT_DIR="$(dirname "$(realpath "$0")")"
VIVADO_SETTINGS="/home/kylechen/Xilinx/Vivado/2024.1/settings64.sh"

# Source Vivado
if [ -f "$VIVADO_SETTINGS" ]; then
    source "$VIVADO_SETTINGS"
    echo "Vivado 2024.1 sourced."
else
    echo "ERROR: Vivado not found at $VIVADO_SETTINGS"
    exit 1
fi

# ── Step 1: Install LiteX Python packages ────────────────────────────────────
echo "[1/6] Installing LiteX Python packages via litex_setup.py..."
python3 "$SCRIPT_DIR/litex_setup.py" --init --install --user
echo "[1/6] Done."

# ── Step 2: Build VexRiscv Linux SoC + Linux image ───────────────────────────
echo "[2/6] Cloning linux-on-litex-vexriscv..."
if [ ! -d "$SCRIPT_DIR/linux-on-litex-vexriscv" ]; then
    git clone https://github.com/litex-hub/linux-on-litex-vexriscv \
        "$SCRIPT_DIR/linux-on-litex-vexriscv"
fi
cd "$SCRIPT_DIR/linux-on-litex-vexriscv"

echo "[2/6] Building nexys4ddr SoC + Linux image (Vivado synthesis ~30 min)..."
./make.py --board=nexys4ddr --build
cd "$SCRIPT_DIR"

# Copy images to expected location
mkdir -p "$IMAGES_DIR"
cp "$SCRIPT_DIR/linux-on-litex-vexriscv/images/"* "$IMAGES_DIR/"
cp "$SCRIPT_DIR/linux-on-litex-vexriscv/build/nexys4ddr/gateware/nexys4ddr.bit" \
   "$IMAGES_DIR/"
echo "[2/6] Done — images at $IMAGES_DIR"

# ── Step 3: Load bitstream onto the board ────────────────────────────────────
echo "[3/6] Loading bitstream onto Nexys A7 (board must be USB-connected)..."
cd "$SCRIPT_DIR/linux-on-litex-vexriscv"
./make.py --board=nexys4ddr --load
cd "$SCRIPT_DIR"
echo "[3/6] Done — FPGA programmed."

# ── Step 4: Boot Linux over UART ─────────────────────────────────────────────
echo "[4/6] Booting Linux via lxterm..."
echo "      (Press Ctrl-C to stop after login appears, then use SSH/scp)"
echo ""
# Detect UART port
UART_PORT="${UART_PORT:-/dev/ttyUSB1}"
if [ ! -e "$UART_PORT" ]; then
    echo "  UART port $UART_PORT not found. Try: ls /dev/ttyUSB*"
    echo "  Set UART_PORT env var and re-run step 4 manually:"
    echo "    litex_term --speed 115200 --images=$IMAGES_DIR/boot.json \$UART_PORT"
    echo ""
else
    litex_term --speed 115200 --images="$IMAGES_DIR/boot.json" "$UART_PORT"
fi

# ── Step 5: Transfer inference files to board ─────────────────────────────────
echo "[5/6] Transfer files to board via scp (after board has an IP)."
echo "      On the board, run: ip addr   — to find its IP address."
echo ""
echo "      From this host:"
echo "        scp $SCRIPT_DIR/inference_pure.py          root@<board-ip>:/root/"
echo "        scp $SCRIPT_DIR/../phase4/data/policy_int8.npz  root@<board-ip>:/root/"
echo ""

# ── Step 6: Run inference on the board ───────────────────────────────────────
echo "[6/6] On the board shell, run:"
echo "        python3 /root/inference_pure.py --weights /root/policy_int8.npz --runs 100"
echo ""
echo "      Results saved to: /root/phase3_results.json"
echo ""
echo "Done."