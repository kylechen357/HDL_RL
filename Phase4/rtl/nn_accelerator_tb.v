// =============================================================================
// nn_accelerator_tb.v — Verilog Testbench (Icarus Verilog / Verilator)
// =============================================================================
// Drives the nn_accelerator with four known int8 observations, waits for
// the DONE state, and reads back the action.  Outputs are written to
// sim_output.txt for comparison against the NumPy reference in verify.py.
//
// Compile and run (Icarus):
//   iverilog -o sim.vvp \
//       -I../rtl \
//       ../rtl/mac_pe.v ../rtl/pe_array.v ../rtl/nn_accelerator.v \
//       nn_accelerator_tb.v \
//       -DDATA_DIR='"../data"'
//   vvp sim.vvp
//
// The DATA_DIR macro sets the hex file path at compile time.
// =============================================================================
`timescale 1ns / 1ps

`ifndef DATA_DIR
  `define DATA_DIR "../data"
`endif

module nn_accelerator_tb;

    // ── DUT signals ──────────────────────────────────────────────────────────
    reg        clk;
    reg        rst_n;
    reg  [3:0] reg_addr;
    reg        reg_we;
    reg  [31:0] reg_wdata;
    wire [31:0] reg_rdata;

    // ── DUT instantiation ────────────────────────────────────────────────────
    nn_accelerator #(
        .SHIFT    (6),
        .DATA_DIR (`DATA_DIR)
    ) dut (
        .clk      (clk),
        .rst_n    (rst_n),
        .reg_addr (reg_addr),
        .reg_we   (reg_we),
        .reg_wdata(reg_wdata),
        .reg_rdata(reg_rdata)
    );

    // ── Clock: 10 ns period (100 MHz) ────────────────────────────────────────
    initial clk = 0;
    always #5 clk = ~clk;

    // ── Register write task ───────────────────────────────────────────────────
    task write_reg;
        input [3:0]  addr;
        input [31:0] data;
        begin
            @(posedge clk);
            #1;
            reg_addr  = addr;
            reg_we    = 1;
            reg_wdata = data;
            @(posedge clk);
            #1;
            reg_we = 0;
        end
    endtask

    // ── Register read task ────────────────────────────────────────────────────
    task read_reg;
        input  [3:0]  addr;
        output [31:0] data;
        begin
            @(posedge clk);
            #1;
            reg_addr = addr;
            reg_we   = 0;
            @(posedge clk);
            #1;
            data = reg_rdata;
        end
    endtask

    // ── Test vectors (4 test cases) ───────────────────────────────────────────
    // Format: obs_int8 = round(obs_float * OBS_SCALE=16).clip(-127,127)
    // Test 0: obs = [ 0.05,  0.05,  0.05,  0.05] → int8 = [1, 1, 1, 1]
    // Test 1: obs = [ 1.00, -0.50,  0.20, -0.30] → int8 = [16,-8, 3,-5]
    // Test 2: obs = [-0.50,  1.00, -0.20,  0.80] → int8 = [-8,16,-3,13]
    // Test 3: obs = [ 2.00,  1.00,  0.30, -1.00] → int8 = [32,16, 5,-16]
    localparam N_TESTS = 4;
    reg signed [7:0] test_obs [0:N_TESTS-1][0:3];
    reg [31:0] results [0:N_TESTS-1];

    integer i, t, timeout;
    reg [31:0] status, action;
    integer fout;
    integer cycle_count;

    initial begin
        // Initialise test vectors
        test_obs[0][0] =  8'sd1;  test_obs[0][1] =  8'sd1;
        test_obs[0][2] =  8'sd1;  test_obs[0][3] =  8'sd1;

        test_obs[1][0] =  8'sd16; test_obs[1][1] = -8'sd8;
        test_obs[1][2] =  8'sd3;  test_obs[1][3] = -8'sd5;

        test_obs[2][0] = -8'sd8;  test_obs[2][1] =  8'sd16;
        test_obs[2][2] = -8'sd3;  test_obs[2][3] =  8'sd13;

        test_obs[3][0] =  8'sd32; test_obs[3][1] =  8'sd16;
        test_obs[3][2] =  8'sd5;  test_obs[3][3] = -8'sd16;

        // ── Reset ──────────────────────────────────────────────────────────
        rst_n    = 0;
        reg_addr = 0;
        reg_we   = 0;
        reg_wdata = 0;
        repeat (10) @(posedge clk);
        rst_n = 1;
        repeat (5)  @(posedge clk);

        $display("[TB] nn_accelerator testbench start");
        $display("[TB] DATA_DIR = %s", `DATA_DIR);

        fout = $fopen("sim_output.txt", "w");
        if (fout == 0) begin
            $display("[TB] ERROR: cannot open sim_output.txt");
            $finish;
        end
        $fdisplay(fout, "# nn_accelerator simulation output");
        $fdisplay(fout, "# columns: test_idx obs0 obs1 obs2 obs3 action cycles");

        // ── Run each test case ─────────────────────────────────────────────
        for (t = 0; t < N_TESTS; t = t + 1) begin
            $display("[TB] Test %0d: obs=[%0d,%0d,%0d,%0d]",
                     t, test_obs[t][0], test_obs[t][1],
                        test_obs[t][2], test_obs[t][3]);

            // Write observations
            write_reg(4'd0, {{24{test_obs[t][0][7]}}, test_obs[t][0]});
            write_reg(4'd1, {{24{test_obs[t][1][7]}}, test_obs[t][1]});
            write_reg(4'd2, {{24{test_obs[t][2][7]}}, test_obs[t][2]});
            write_reg(4'd3, {{24{test_obs[t][3][7]}}, test_obs[t][3]});

            // Trigger inference
            cycle_count = 0;
            write_reg(4'd4, 32'h1);

            // Poll status until done (bit 0 = done)
            timeout = 2000;
            status  = 0;
            while (timeout > 0 && !status[0]) begin
                read_reg(4'd5, status);
                cycle_count = cycle_count + 1;
                timeout = timeout - 1;
            end

            if (timeout == 0) begin
                $display("[TB] ERROR: Test %0d timed out!", t);
                $fclose(fout);
                $finish;
            end

            // Read action
            read_reg(4'd6, action);
            $display("[TB]   action=%0d  cycles=%0d", action[0], cycle_count);

            $fdisplay(fout, "%0d %0d %0d %0d %0d %0d %0d",
                      t,
                      test_obs[t][0], test_obs[t][1],
                      test_obs[t][2], test_obs[t][3],
                      action[0],
                      cycle_count);

            // Wait a few cycles before next test
            repeat(5) @(posedge clk);
        end

        $fclose(fout);
        $display("[TB] Done — results written to sim_output.txt");
        $finish;
    end

    // ── Optional: dump waveform for GTKWave ──────────────────────────────────
    initial begin
        $dumpfile("nn_accelerator.vcd");
        $dumpvars(0, nn_accelerator_tb);
    end

    // ── Timeout watchdog ──────────────────────────────────────────────────────
    initial begin
        #500000;   // 500 µs max simulation time
        $display("[TB] WATCHDOG: simulation exceeded 500 µs, aborting.");
        $finish;
    end

endmodule
