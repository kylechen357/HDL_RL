// =============================================================================
// mac_pe.v — Single Multiply-Accumulate Processing Element (int8 datapath)
// =============================================================================
// Implements one MAC unit for the RL policy accelerator.
// One PE computes one output neuron of a fully-connected layer.
//
// Each clock cycle (when en=1):
//   acc <= acc + $signed(weight) * $signed(act_in)   [int8 × int8 → int32]
//
// Signed int8 × int8 = signed int16; accumulated into signed int32.
// The int32 accumulator prevents overflow across max 64 input terms:
//   max term : 127 × 127 = 16129
//   64 terms : 64 × 16129 = 1,032,256 << 2^31 (int32 safe)
//
// Parameters:
//   DATA_W  Width of input operands (default 8 for int8)
//   ACC_W   Width of accumulator   (default 32 for int32)
//
// Ports:
//   clk     Clock (rising edge)
//   rst_n   Active-low synchronous reset
//   clr     Synchronous clear: loads acc with 0 on next rising edge
//   en      Enable: perform MAC when high (ignored when clr is high)
//   weight  Signed weight (DATA_W bits)
//   act_in  Signed activation input (DATA_W bits)
//   acc     Signed accumulator output (ACC_W bits)
// =============================================================================
`timescale 1ns / 1ps

module mac_pe #(
    parameter DATA_W = 8,
    parameter ACC_W  = 32
) (
    input  wire                      clk,
    input  wire                      rst_n,
    input  wire                      clr,
    input  wire                      en,
    input  wire signed [DATA_W-1:0]  weight,
    input  wire signed [DATA_W-1:0]  act_in,
    output reg  signed [ACC_W -1:0]  acc
);

    // Intermediate product: (2*DATA_W)-bit signed
    wire signed [2*DATA_W-1:0] product;
    assign product = weight * act_in;

    always @(posedge clk) begin
        if (!rst_n) begin
            acc <= {ACC_W{1'b0}};
        end else if (clr) begin
            acc <= {ACC_W{1'b0}};
        end else if (en) begin
            acc <= acc + {{(ACC_W - 2*DATA_W){product[2*DATA_W-1]}}, product};
        end
    end

endmodule
