// =============================================================================
// nn_accelerator.v — 2-hidden-layer MLP Accelerator (int8, MMIO interface)
// =============================================================================
// Implements a 3-layer fully-connected neural network with int8 datapath:
//
//   obs (4×int8) → Linear(4→64)+ReLU → Linear(64→64)+ReLU → Linear(64→2)
//                                                              → argmax → action
//
// Network matches the SB3 PPO CartPole policy (weight shapes).
// Activation: ReLU (hardware-friendly; trained model uses Tanh — see note).
//
// NOTE on Tanh vs ReLU:
//   The pretrained weights use Tanh. The hardware uses ReLU which behaves
//   identically for positive pre-activations. For full accuracy, retrain
//   with activation_fn=torch.nn.ReLU.  The Verilator sim validates RTL
//   against a NumPy ReLU reference using identical int8 weights.
//
// Fixed-point scaling (all parameters, must match export_weights_hex.py):
//   OBS_SCALE  = 16   (1 LSB = 1/16; obs_int8 = round(obs × 16))
//   W_SCALE    = 64   (1 LSB = 1/64; w_int8 = round(w × 64))
//   ACT_SCALE  = 16   (post-ReLU int8 output = relu_float × 16)
//   BIAS_SCALE = 1024 (bias_int32 = round(b × 1024))
//   SHIFT      = 6    (right-shift from int32 acc to int8 act; log2(1024/16))
//
// MMIO Register Map (32-bit word-addressed, reg_addr is word index):
//   0x0 (addr 0): obs[0]   — write only, signed byte in bits[7:0]
//   0x1 (addr 1): obs[1]
//   0x2 (addr 2): obs[2]
//   0x3 (addr 3): obs[3]
//   0x4 (addr 4): control  — write 1 to start inference; auto-cleared on done
//   0x5 (addr 5): status   — read: bit 0 = done, bit 1 = busy
//   0x6 (addr 6): action   — read: 0 or 1 (argmax output)
//
// Latency (100 MHz):
//   L1 clear (1) + L1 compute (4) + L1 relu (1) +
//   L2 clear (1) + L2 compute (64) + L2 relu (1) +
//   L3 clear (1) + L3 compute (64) + argmax (1) + done (1)
//   = 139 clock cycles = 1.39 µs at 100 MHz
//
// Resource estimate (XC7A100T):
//   64 DSP48 multipliers (one per PE), ~6K LUTs, ~8K FFs, 4 RAMB36 for w_l2
// =============================================================================
`timescale 1ns / 1ps

module nn_accelerator #(
    // Fixed-point scaling (must match export_weights_hex.py)
    parameter SHIFT      = 6,    // right-shift after accumulation
    parameter DATA_DIR   = "."   // path to hex weight files (override in sim)
) (
    input  wire        clk,
    input  wire        rst_n,

    // Simple 32-bit word-addressed register interface
    input  wire [3:0]  reg_addr,
    input  wire        reg_we,
    input  wire [31:0] reg_wdata,
    output reg  [31:0] reg_rdata,

    // Direct status/action outputs (for LiteX CSR wiring)
    output wire        o_done,
    output wire        o_busy,
    output wire        o_action
);

    // ── Network dimensions ───────────────────────────────────────────────────
    localparam L1_IN  = 4;
    localparam L1_OUT = 64;
    localparam L2_IN  = 64;
    localparam L2_OUT = 64;
    localparam L3_IN  = 64;
    localparam L3_OUT = 2;
    localparam N_PES  = 64;   // total PEs (covers max layer width)

    // ── Weight and bias memories ─────────────────────────────────────────────
    // Column-major storage: w_lX_cols[col_idx] = all N_PES weights for column col_idx
    // Byte j of word = weight connecting input col_idx to output neuron j
    reg [8*N_PES-1:0] w_l1_cols [0:L1_IN-1];    // 4 × 512-bit words
    reg [8*N_PES-1:0] w_l2_cols [0:L2_IN-1];    // 64 × 512-bit words (BRAM)
    reg [8*N_PES-1:0] w_l3_cols [0:L3_IN-1];    // 64 × 512-bit words

    reg signed [31:0] b_l1 [0:L1_OUT-1];        // int32 biases layer 1
    reg signed [31:0] b_l2 [0:L2_OUT-1];        // int32 biases layer 2
    reg signed [31:0] b_l3 [0:L3_OUT-1];        // int32 biases layer 3

    initial begin
        $readmemh({DATA_DIR, "/weights_l1.hex"}, w_l1_cols);
        $readmemh({DATA_DIR, "/weights_l2.hex"}, w_l2_cols);
        $readmemh({DATA_DIR, "/weights_l3.hex"}, w_l3_cols);
        $readmemh({DATA_DIR, "/bias_l1.hex"},    b_l1);
        $readmemh({DATA_DIR, "/bias_l2.hex"},    b_l2);
        $readmemh({DATA_DIR, "/bias_l3.hex"},    b_l3);
    end

    // ── Direct output assignments ────────────────────────────────────────────
    assign o_done   = status_done;
    assign o_busy   = status_busy;
    assign o_action = action_out;

    // ── MMIO registers ───────────────────────────────────────────────────────
    reg signed [7:0]  obs_reg [0:3];    // int8 observation inputs
    reg               ctrl_start;       // pulse: start inference
    reg               status_done;
    reg               status_busy;
    reg               action_out;       // argmax result: 0 or 1

    // ── Internal activation registers ────────────────────────────────────────
    reg signed [7:0]  act_l1 [0:L1_OUT-1];   // layer 1 post-ReLU int8 outputs
    reg signed [7:0]  act_l2 [0:L2_OUT-1];   // layer 2 post-ReLU int8 outputs

    // ── PE array signals ─────────────────────────────────────────────────────
    reg                    pe_clr;
    reg                    pe_en;
    reg  signed [7:0]      pe_act_in;
    reg  [8*N_PES-1:0]     pe_weights;
    wire signed [32*N_PES-1:0] pe_accs;

    pe_array #(
        .N_PES  (N_PES),
        .DATA_W (8),
        .ACC_W  (32)
    ) u_pe_array (
        .clk     (clk),
        .rst_n   (rst_n),
        .clr     (pe_clr),
        .en      (pe_en),
        .act_in  (pe_act_in),
        .weights (pe_weights),
        .accs    (pe_accs)
    );

    // Helper function: extract PE j's 32-bit accumulator
    `define ACC(j) pe_accs[(j+1)*32-1 -: 32]

    // ── FSM ──────────────────────────────────────────────────────────────────
    localparam S_IDLE     = 4'd0;
    localparam S_LOAD     = 4'd1;   // latch obs into obs_reg
    localparam S_CLR_L1   = 4'd2;   // clear PEs before layer 1
    localparam S_COMP_L1  = 4'd3;   // 4 cycles: accumulate layer 1
    localparam S_WAIT_L1  = 4'd12;  // 1 cycle: let last L1 product land in acc
    localparam S_RELU_L1  = 4'd4;   // 1 cycle: bias + ReLU + quantize → act_l1
    localparam S_CLR_L2   = 4'd5;
    localparam S_COMP_L2  = 4'd6;   // 64 cycles: accumulate layer 2
    localparam S_WAIT_L2  = 4'd13;  // 1 cycle: let last L2 product land in acc
    localparam S_RELU_L2  = 4'd7;
    localparam S_CLR_L3   = 4'd8;
    localparam S_COMP_L3  = 4'd9;   // 64 cycles: accumulate layer 3 (no relu)
    localparam S_WAIT_L3  = 4'd14;  // 1 cycle: let last L3 product land in acc
    localparam S_ARGMAX   = 4'd10;  // 1 cycle: compare acc[0] vs acc[1]
    localparam S_DONE     = 4'd11;

    reg [3:0]  state;
    reg [6:0]  col_cnt;    // column counter (0–63)
    integer    k;           // loop variable for generate-equivalent always loops

    // ── FSM + datapath ───────────────────────────────────────────────────────
    always @(posedge clk) begin
        if (!rst_n) begin
            state       <= S_IDLE;
            col_cnt     <= 0;
            ctrl_start  <= 0;
            status_done <= 0;
            status_busy <= 0;
            action_out  <= 0;
            pe_clr      <= 0;
            pe_en       <= 0;
        end else begin

            // ── Default PE control ──────────────────────────────────────────
            pe_clr <= 0;
            pe_en  <= 0;

            // ── MMIO write decode ───────────────────────────────────────────
            if (reg_we) begin
                case (reg_addr)
                    4'd0: obs_reg[0] <= $signed(reg_wdata[7:0]);
                    4'd1: obs_reg[1] <= $signed(reg_wdata[7:0]);
                    4'd2: obs_reg[2] <= $signed(reg_wdata[7:0]);
                    4'd3: obs_reg[3] <= $signed(reg_wdata[7:0]);
                    4'd4: begin
                        if (reg_wdata[0] && state == S_IDLE) begin
                            ctrl_start  <= 1;
                            status_done <= 0;
                        end
                    end
                    default: ;
                endcase
            end

            // ── FSM transitions ─────────────────────────────────────────────
            case (state)

                S_IDLE: begin
                    if (ctrl_start) begin
                        ctrl_start  <= 0;
                        status_busy <= 1;
                        state       <= S_LOAD;
                    end
                end

                S_LOAD: begin
                    // obs already latched via MMIO writes
                    state   <= S_CLR_L1;
                    col_cnt <= 0;
                end

                // ── Layer 1: 4 input neurons ────────────────────────────────
                S_CLR_L1: begin
                    pe_clr  <= 1;
                    state   <= S_COMP_L1;
                    col_cnt <= 0;
                end

                S_COMP_L1: begin
                    pe_en      <= 1;
                    pe_act_in  <= obs_reg[col_cnt[1:0]];
                    pe_weights <= w_l1_cols[col_cnt[1:0]];
                    if (col_cnt == L1_IN - 1) begin
                        state   <= S_WAIT_L1;
                        col_cnt <= 0;
                    end else begin
                        col_cnt <= col_cnt + 1;
                    end
                end

                S_WAIT_L1: begin
                    // pe_en=1 carried from last COMP_L1 cycle; last product
                    // accumulates into acc this clock.  Read acc next cycle.
                    state <= S_RELU_L1;
                end

                S_RELU_L1: begin
                    // Add bias, apply ReLU, quantize: act_l1[j] = clamp(relu(acc[j]+b[j]) >> SHIFT, 0, 127)
                    for (k = 0; k < L1_OUT; k = k + 1) begin
                        begin : relu_l1_block
                            reg signed [31:0] biased;
                            reg signed [31:0] shifted;
                            biased  = `ACC(k) + b_l1[k];
                            shifted = biased >>> SHIFT;
                            if (biased <= 0)
                                act_l1[k] <= 8'sh00;
                            else if (shifted > 127)
                                act_l1[k] <= 8'sh7F;
                            else
                                act_l1[k] <= shifted[7:0];
                        end
                    end
                    state <= S_CLR_L2;
                end

                // ── Layer 2: 64 input neurons ───────────────────────────────
                S_CLR_L2: begin
                    pe_clr  <= 1;
                    state   <= S_COMP_L2;
                    col_cnt <= 0;
                end

                S_COMP_L2: begin
                    pe_en      <= 1;
                    pe_act_in  <= act_l1[col_cnt];
                    pe_weights <= w_l2_cols[col_cnt];
                    if (col_cnt == L2_IN - 1) begin
                        state   <= S_WAIT_L2;
                        col_cnt <= 0;
                    end else begin
                        col_cnt <= col_cnt + 1;
                    end
                end

                S_WAIT_L2: begin
                    state <= S_RELU_L2;
                end

                S_RELU_L2: begin
                    for (k = 0; k < L2_OUT; k = k + 1) begin : relu_l2_block
                        begin : relu_l2_inner
                            reg signed [31:0] biased;
                            reg signed [31:0] shifted;
                            biased  = `ACC(k) + b_l2[k];
                            shifted = biased >>> SHIFT;
                            if (biased <= 0)
                                act_l2[k] <= 8'sh00;
                            else if (shifted > 127)
                                act_l2[k] <= 8'sh7F;
                            else
                                act_l2[k] <= shifted[7:0];
                        end
                    end
                    state <= S_CLR_L3;
                end

                // ── Layer 3: 2 outputs (no ReLU, direct argmax) ─────────────
                S_CLR_L3: begin
                    pe_clr  <= 1;
                    state   <= S_COMP_L3;
                    col_cnt <= 0;
                end

                S_COMP_L3: begin
                    pe_en      <= 1;
                    pe_act_in  <= act_l2[col_cnt];
                    pe_weights <= w_l3_cols[col_cnt];
                    if (col_cnt == L3_IN - 1) begin
                        state   <= S_WAIT_L3;
                        col_cnt <= 0;
                    end else begin
                        col_cnt <= col_cnt + 1;
                    end
                end

                S_WAIT_L3: begin
                    state <= S_ARGMAX;
                end

                S_ARGMAX: begin
                    // Compare acc[0]+b3[0] vs acc[1]+b3[1] (int32)
                    begin : argmax_block
                        reg signed [31:0] s0, s1;
                        s0 = `ACC(0) + b_l3[0];
                        s1 = `ACC(1) + b_l3[1];
                        action_out <= (s1 > s0) ? 1'b1 : 1'b0;
                    end
                    state <= S_DONE;
                end

                S_DONE: begin
                    status_done <= 1;
                    status_busy <= 0;
                    state       <= S_IDLE;   // ready for next observation
                end

                default: state <= S_IDLE;
            endcase
        end
    end

    // ── MMIO read multiplexer (combinatorial) ─────────────────────────────
    always @(*) begin
        case (reg_addr)
            4'd0:    reg_rdata = {{24{obs_reg[0][7]}}, obs_reg[0]};
            4'd1:    reg_rdata = {{24{obs_reg[1][7]}}, obs_reg[1]};
            4'd2:    reg_rdata = {{24{obs_reg[2][7]}}, obs_reg[2]};
            4'd3:    reg_rdata = {{24{obs_reg[3][7]}}, obs_reg[3]};
            4'd4:    reg_rdata = {31'b0, ctrl_start};
            4'd5:    reg_rdata = {30'b0, status_busy, status_done};
            4'd6:    reg_rdata = {31'b0, action_out};
            default: reg_rdata = 32'hDEAD_BEEF;
        endcase
    end

endmodule
