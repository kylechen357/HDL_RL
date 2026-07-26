// =============================================================================
// tb_verilator.cpp — Verilator C++ Testbench for nn_accelerator
// =============================================================================
// Drives the Verilated DUT through the MMIO register interface.
// Reads test vectors from stdin (one per line: obs0 obs1 obs2 obs3),
// runs inference, and prints results to stdout for comparison by verify.py.
//
// Input format (stdin):
//   N_TESTS (int)
//   obs0 obs1 obs2 obs3 (signed int8, space-separated, one line per test)
//
// Output format (stdout):
//   test_idx action cycles_taken
//
// Build: see run_verilator.sh
// =============================================================================
#include "Vnn_accelerator.h"
#include "verilated.h"
#include <cstdio>
#include <cstdint>
#include <cstring>

// ── Simulation helpers ────────────────────────────────────────────────────────

static Vnn_accelerator* dut;
static uint64_t sim_time = 0;

static void clock_edge(int half_cycles = 1) {
    for (int i = 0; i < half_cycles; i++) {
        dut->clk = !dut->clk;
        dut->eval();
        sim_time++;
    }
}

static void rising_edge() {
    // Ensure we end on a rising edge
    if (dut->clk == 0) clock_edge(1);   // go high
    else { clock_edge(1); clock_edge(1); }  // fall then rise
}

// ── Register interface helpers ────────────────────────────────────────────────

static void write_reg(uint8_t addr, uint32_t data) {
    // Setup before rising edge
    dut->reg_addr  = addr;
    dut->reg_we    = 1;
    dut->reg_wdata = data;
    clock_edge(2);  // full cycle
    dut->reg_we    = 0;
    dut->eval();
}

static uint32_t read_reg(uint8_t addr) {
    dut->reg_addr = addr;
    dut->reg_we   = 0;
    dut->eval();
    clock_edge(2);  // full cycle to let combinatorial read settle
    return dut->reg_rdata;
}

// ── Main ─────────────────────────────────────────────────────────────────────

int main(int argc, char** argv) {
    Verilated::commandArgs(argc, argv);

    dut = new Vnn_accelerator;

    // Reset sequence
    dut->clk    = 0;
    dut->rst_n  = 0;
    dut->reg_we = 0;
    dut->reg_addr  = 0;
    dut->reg_wdata = 0;
    dut->eval();
    clock_edge(20);   // 10 full cycles in reset
    dut->rst_n = 1;
    dut->eval();
    clock_edge(10);   // 5 cycles post-reset stabilisation

    // Read number of test cases
    int n_tests;
    if (scanf("%d", &n_tests) != 1) {
        fprintf(stderr, "[VER] ERROR: could not read n_tests from stdin\n");
        delete dut;
        return 1;
    }

    printf("# verilator output: test_idx action cycles\n");
    fflush(stdout);

    for (int t = 0; t < n_tests; t++) {
        int o0, o1, o2, o3;
        if (scanf("%d %d %d %d", &o0, &o1, &o2, &o3) != 4) {
            fprintf(stderr, "[VER] ERROR: bad input for test %d\n", t);
            break;
        }

        // Write int8 observations (sign-extended to 32 bits)
        write_reg(0, (uint32_t)(int32_t)(int8_t)o0);
        write_reg(1, (uint32_t)(int32_t)(int8_t)o1);
        write_reg(2, (uint32_t)(int32_t)(int8_t)o2);
        write_reg(3, (uint32_t)(int32_t)(int8_t)o3);

        // Trigger inference
        write_reg(4, 1);

        // Poll status register (bit 0 = done)
        int timeout   = 5000;
        int cycles    = 0;
        uint32_t stat = 0;
        while (timeout-- > 0) {
            stat = read_reg(5);
            cycles++;
            if (stat & 0x1) break;
        }

        if (!(stat & 0x1)) {
            fprintf(stderr, "[VER] ERROR: test %d timed out after %d cycles\n", t, cycles);
            printf("%d TIMEOUT %d\n", t, cycles);
            continue;
        }

        // Read action
        uint32_t action = read_reg(6) & 0x1;
        printf("%d %u %d\n", t, action, cycles);
        fflush(stdout);

        // Brief pause between tests
        clock_edge(10);
    }

    delete dut;
    return 0;
}
