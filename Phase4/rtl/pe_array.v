// =============================================================================
// pe_array.v — 8×8 = 64 PE MAC Array (int8 datapath)
// =============================================================================
// Instantiates N_PES mac_pe units in parallel.  All PEs share the same
// act_in (broadcast) but each receives its own weight from the flattened
// weights bus.  All 64 PEs fire simultaneously every clock cycle.
//
// This structure computes one column of the weight-activation product per
// clock.  After N_IN clock cycles (one per input neuron), each PE's
// accumulator holds the full dot product for its output neuron.
//
//   acc[j] = Σ_{i=0}^{N_IN-1} weight[j][i] * act_in[i]    (+ bias added later)
//
// Weight bus encoding (matches export_weights_hex.py column format):
//   weights[(j+1)*DATA_W - 1 : j*DATA_W]  =  weight for PE j
//   i.e., PE 0 uses bits [7:0], PE 1 uses bits [15:8], ... PE 63 uses bits[511:504]
//
// Parameters:
//   N_PES   Number of parallel PEs (must match layer width; default 64)
//   DATA_W  Bit width of int8 inputs/weights (default 8)
//   ACC_W   Bit width of int32 accumulator  (default 32)
//
// Interface:
//   clr     Synchronous clear all accumulators to 0
//   en      Enable MAC in all PEs this cycle
//   act_in  Shared activation (one column element, broadcast to all PEs)
//   weights Packed weight bus: N_PES × DATA_W bits (one weight per PE)
//   accs    Packed accumulator bus: N_PES × ACC_W bits (one acc per PE)
// =============================================================================
`timescale 1ns / 1ps

module pe_array #(
    parameter N_PES  = 64,
    parameter DATA_W = 8,
    parameter ACC_W  = 32
) (
    input  wire                           clk,
    input  wire                           rst_n,
    input  wire                           clr,
    input  wire                           en,
    input  wire signed [DATA_W-1:0]       act_in,
    input  wire [DATA_W*N_PES-1:0]        weights,   // packed, unsigned container
    output wire signed [ACC_W *N_PES-1:0] accs       // packed accumulator outputs
);

    genvar i;
    generate
        for (i = 0; i < N_PES; i = i + 1) begin : pe_gen
            mac_pe #(
                .DATA_W (DATA_W),
                .ACC_W  (ACC_W)
            ) u_pe (
                .clk    (clk),
                .rst_n  (rst_n),
                .clr    (clr),
                .en     (en),
                // Slice the correct 8-bit weight for this PE
                .weight ($signed(weights[(i+1)*DATA_W-1 -: DATA_W])),
                .act_in (act_in),
                .acc    (accs[(i+1)*ACC_W-1 -: ACC_W])
            );
        end
    endgenerate

endmodule
