// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Primary design header
//
// This header should be included by all source files instantiating the design.
// The class here is then constructed to instantiate the design.
// See the Verilator manual for examples.

#ifndef _VNN_ACCELERATOR_H_
#define _VNN_ACCELERATOR_H_  // guard

#include "verilated_heavy.h"

//==========

class Vnn_accelerator__Syms;

//----------

VL_MODULE(Vnn_accelerator) {
  public:
    
    // PORTS
    // The application code writes and reads these signals to
    // propagate new values into/out from the Verilated model.
    VL_IN8(clk,0,0);
    VL_IN8(rst_n,0,0);
    VL_IN8(reg_addr,3,0);
    VL_IN8(reg_we,0,0);
    VL_IN(reg_wdata,31,0);
    VL_OUT(reg_rdata,31,0);
    
    // LOCAL SIGNALS
    // Internals; generally not touched by application code
    // Anonymous structures to workaround compiler member-count bugs
    struct {
        CData/*0:0*/ nn_accelerator__DOT__ctrl_start;
        CData/*0:0*/ nn_accelerator__DOT__status_done;
        CData/*0:0*/ nn_accelerator__DOT__status_busy;
        CData/*0:0*/ nn_accelerator__DOT__action_out;
        CData/*0:0*/ nn_accelerator__DOT__pe_clr;
        CData/*0:0*/ nn_accelerator__DOT__pe_en;
        CData/*7:0*/ nn_accelerator__DOT__pe_act_in;
        CData/*3:0*/ nn_accelerator__DOT__state;
        CData/*6:0*/ nn_accelerator__DOT__col_cnt;
        SData/*15:0*/ nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__0__KET____DOT__u_pe__DOT__product;
        SData/*15:0*/ nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__1__KET____DOT__u_pe__DOT__product;
        SData/*15:0*/ nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__2__KET____DOT__u_pe__DOT__product;
        SData/*15:0*/ nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__3__KET____DOT__u_pe__DOT__product;
        SData/*15:0*/ nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__4__KET____DOT__u_pe__DOT__product;
        SData/*15:0*/ nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__5__KET____DOT__u_pe__DOT__product;
        SData/*15:0*/ nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__6__KET____DOT__u_pe__DOT__product;
        SData/*15:0*/ nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__7__KET____DOT__u_pe__DOT__product;
        SData/*15:0*/ nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__8__KET____DOT__u_pe__DOT__product;
        SData/*15:0*/ nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__9__KET____DOT__u_pe__DOT__product;
        SData/*15:0*/ nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__10__KET____DOT__u_pe__DOT__product;
        SData/*15:0*/ nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__11__KET____DOT__u_pe__DOT__product;
        SData/*15:0*/ nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__12__KET____DOT__u_pe__DOT__product;
        SData/*15:0*/ nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__13__KET____DOT__u_pe__DOT__product;
        SData/*15:0*/ nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__14__KET____DOT__u_pe__DOT__product;
        SData/*15:0*/ nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__15__KET____DOT__u_pe__DOT__product;
        SData/*15:0*/ nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__16__KET____DOT__u_pe__DOT__product;
        SData/*15:0*/ nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__17__KET____DOT__u_pe__DOT__product;
        SData/*15:0*/ nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__18__KET____DOT__u_pe__DOT__product;
        SData/*15:0*/ nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__19__KET____DOT__u_pe__DOT__product;
        SData/*15:0*/ nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__20__KET____DOT__u_pe__DOT__product;
        SData/*15:0*/ nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__21__KET____DOT__u_pe__DOT__product;
        SData/*15:0*/ nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__22__KET____DOT__u_pe__DOT__product;
        SData/*15:0*/ nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__23__KET____DOT__u_pe__DOT__product;
        SData/*15:0*/ nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__24__KET____DOT__u_pe__DOT__product;
        SData/*15:0*/ nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__25__KET____DOT__u_pe__DOT__product;
        SData/*15:0*/ nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__26__KET____DOT__u_pe__DOT__product;
        SData/*15:0*/ nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__27__KET____DOT__u_pe__DOT__product;
        SData/*15:0*/ nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__28__KET____DOT__u_pe__DOT__product;
        SData/*15:0*/ nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__29__KET____DOT__u_pe__DOT__product;
        SData/*15:0*/ nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__30__KET____DOT__u_pe__DOT__product;
        SData/*15:0*/ nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__31__KET____DOT__u_pe__DOT__product;
        SData/*15:0*/ nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__32__KET____DOT__u_pe__DOT__product;
        SData/*15:0*/ nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__33__KET____DOT__u_pe__DOT__product;
        SData/*15:0*/ nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__34__KET____DOT__u_pe__DOT__product;
        SData/*15:0*/ nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__35__KET____DOT__u_pe__DOT__product;
        SData/*15:0*/ nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__36__KET____DOT__u_pe__DOT__product;
        SData/*15:0*/ nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__37__KET____DOT__u_pe__DOT__product;
        SData/*15:0*/ nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__38__KET____DOT__u_pe__DOT__product;
        SData/*15:0*/ nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__39__KET____DOT__u_pe__DOT__product;
        SData/*15:0*/ nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__40__KET____DOT__u_pe__DOT__product;
        SData/*15:0*/ nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__41__KET____DOT__u_pe__DOT__product;
        SData/*15:0*/ nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__42__KET____DOT__u_pe__DOT__product;
        SData/*15:0*/ nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__43__KET____DOT__u_pe__DOT__product;
        SData/*15:0*/ nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__44__KET____DOT__u_pe__DOT__product;
        SData/*15:0*/ nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__45__KET____DOT__u_pe__DOT__product;
        SData/*15:0*/ nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__46__KET____DOT__u_pe__DOT__product;
        SData/*15:0*/ nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__47__KET____DOT__u_pe__DOT__product;
        SData/*15:0*/ nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__48__KET____DOT__u_pe__DOT__product;
        SData/*15:0*/ nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__49__KET____DOT__u_pe__DOT__product;
        SData/*15:0*/ nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__50__KET____DOT__u_pe__DOT__product;
        SData/*15:0*/ nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__51__KET____DOT__u_pe__DOT__product;
        SData/*15:0*/ nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__52__KET____DOT__u_pe__DOT__product;
        SData/*15:0*/ nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__53__KET____DOT__u_pe__DOT__product;
        SData/*15:0*/ nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__54__KET____DOT__u_pe__DOT__product;
    };
    struct {
        SData/*15:0*/ nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__55__KET____DOT__u_pe__DOT__product;
        SData/*15:0*/ nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__56__KET____DOT__u_pe__DOT__product;
        SData/*15:0*/ nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__57__KET____DOT__u_pe__DOT__product;
        SData/*15:0*/ nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__58__KET____DOT__u_pe__DOT__product;
        SData/*15:0*/ nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__59__KET____DOT__u_pe__DOT__product;
        SData/*15:0*/ nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__60__KET____DOT__u_pe__DOT__product;
        SData/*15:0*/ nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__61__KET____DOT__u_pe__DOT__product;
        SData/*15:0*/ nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__62__KET____DOT__u_pe__DOT__product;
        SData/*15:0*/ nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__63__KET____DOT__u_pe__DOT__product;
        WData/*511:0*/ nn_accelerator__DOT__pe_weights[16];
        WData/*2047:0*/ nn_accelerator__DOT__pe_accs[64];
        IData/*31:0*/ nn_accelerator__DOT__relu_l1_block__DOT__biased;
        IData/*31:0*/ nn_accelerator__DOT__relu_l1_block__DOT__shifted;
        IData/*31:0*/ nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__biased;
        IData/*31:0*/ nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__shifted;
        IData/*31:0*/ nn_accelerator__DOT__argmax_block__DOT__s0;
        IData/*31:0*/ nn_accelerator__DOT__argmax_block__DOT__s1;
        WData/*511:0*/ nn_accelerator__DOT__w_l1_cols[4][16];
        WData/*511:0*/ nn_accelerator__DOT__w_l2_cols[64][16];
        WData/*511:0*/ nn_accelerator__DOT__w_l3_cols[64][16];
        IData/*31:0*/ nn_accelerator__DOT__b_l1[64];
        IData/*31:0*/ nn_accelerator__DOT__b_l2[64];
        IData/*31:0*/ nn_accelerator__DOT__b_l3[2];
        CData/*7:0*/ nn_accelerator__DOT__obs_reg[4];
        CData/*7:0*/ nn_accelerator__DOT__act_l1[64];
        CData/*7:0*/ nn_accelerator__DOT__act_l2[64];
    };
    
    // LOCAL VARIABLES
    // Internals; generally not touched by application code
    // Anonymous structures to workaround compiler member-count bugs
    struct {
        CData/*0:0*/ __Vclklast__TOP__clk;
        IData/*31:0*/ nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__0__KET____DOT__u_pe__acc;
        IData/*31:0*/ nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__1__KET____DOT__u_pe__acc;
        IData/*31:0*/ nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__2__KET____DOT__u_pe__acc;
        IData/*31:0*/ nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__3__KET____DOT__u_pe__acc;
        IData/*31:0*/ nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__4__KET____DOT__u_pe__acc;
        IData/*31:0*/ nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__5__KET____DOT__u_pe__acc;
        IData/*31:0*/ nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__6__KET____DOT__u_pe__acc;
        IData/*31:0*/ nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__7__KET____DOT__u_pe__acc;
        IData/*31:0*/ nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__8__KET____DOT__u_pe__acc;
        IData/*31:0*/ nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__9__KET____DOT__u_pe__acc;
        IData/*31:0*/ nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__10__KET____DOT__u_pe__acc;
        IData/*31:0*/ nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__11__KET____DOT__u_pe__acc;
        IData/*31:0*/ nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__12__KET____DOT__u_pe__acc;
        IData/*31:0*/ nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__13__KET____DOT__u_pe__acc;
        IData/*31:0*/ nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__14__KET____DOT__u_pe__acc;
        IData/*31:0*/ nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__15__KET____DOT__u_pe__acc;
        IData/*31:0*/ nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__16__KET____DOT__u_pe__acc;
        IData/*31:0*/ nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__17__KET____DOT__u_pe__acc;
        IData/*31:0*/ nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__18__KET____DOT__u_pe__acc;
        IData/*31:0*/ nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__19__KET____DOT__u_pe__acc;
        IData/*31:0*/ nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__20__KET____DOT__u_pe__acc;
        IData/*31:0*/ nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__21__KET____DOT__u_pe__acc;
        IData/*31:0*/ nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__22__KET____DOT__u_pe__acc;
        IData/*31:0*/ nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__23__KET____DOT__u_pe__acc;
        IData/*31:0*/ nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__24__KET____DOT__u_pe__acc;
        IData/*31:0*/ nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__25__KET____DOT__u_pe__acc;
        IData/*31:0*/ nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__26__KET____DOT__u_pe__acc;
        IData/*31:0*/ nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__27__KET____DOT__u_pe__acc;
        IData/*31:0*/ nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__28__KET____DOT__u_pe__acc;
        IData/*31:0*/ nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__29__KET____DOT__u_pe__acc;
        IData/*31:0*/ nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__30__KET____DOT__u_pe__acc;
        IData/*31:0*/ nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__31__KET____DOT__u_pe__acc;
        IData/*31:0*/ nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__32__KET____DOT__u_pe__acc;
        IData/*31:0*/ nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__33__KET____DOT__u_pe__acc;
        IData/*31:0*/ nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__34__KET____DOT__u_pe__acc;
        IData/*31:0*/ nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__35__KET____DOT__u_pe__acc;
        IData/*31:0*/ nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__36__KET____DOT__u_pe__acc;
        IData/*31:0*/ nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__37__KET____DOT__u_pe__acc;
        IData/*31:0*/ nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__38__KET____DOT__u_pe__acc;
        IData/*31:0*/ nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__39__KET____DOT__u_pe__acc;
        IData/*31:0*/ nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__40__KET____DOT__u_pe__acc;
        IData/*31:0*/ nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__41__KET____DOT__u_pe__acc;
        IData/*31:0*/ nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__42__KET____DOT__u_pe__acc;
        IData/*31:0*/ nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__43__KET____DOT__u_pe__acc;
        IData/*31:0*/ nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__44__KET____DOT__u_pe__acc;
        IData/*31:0*/ nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__45__KET____DOT__u_pe__acc;
        IData/*31:0*/ nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__46__KET____DOT__u_pe__acc;
        IData/*31:0*/ nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__47__KET____DOT__u_pe__acc;
        IData/*31:0*/ nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__48__KET____DOT__u_pe__acc;
        IData/*31:0*/ nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__49__KET____DOT__u_pe__acc;
        IData/*31:0*/ nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__50__KET____DOT__u_pe__acc;
        IData/*31:0*/ nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__51__KET____DOT__u_pe__acc;
        IData/*31:0*/ nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__52__KET____DOT__u_pe__acc;
        IData/*31:0*/ nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__53__KET____DOT__u_pe__acc;
        IData/*31:0*/ nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__54__KET____DOT__u_pe__acc;
        IData/*31:0*/ nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__55__KET____DOT__u_pe__acc;
        IData/*31:0*/ nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__56__KET____DOT__u_pe__acc;
        IData/*31:0*/ nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__57__KET____DOT__u_pe__acc;
        IData/*31:0*/ nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__58__KET____DOT__u_pe__acc;
        IData/*31:0*/ nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__59__KET____DOT__u_pe__acc;
        IData/*31:0*/ nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__60__KET____DOT__u_pe__acc;
        IData/*31:0*/ nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__61__KET____DOT__u_pe__acc;
        IData/*31:0*/ nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__62__KET____DOT__u_pe__acc;
    };
    struct {
        IData/*31:0*/ nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__63__KET____DOT__u_pe__acc;
    };
    
    // INTERNAL VARIABLES
    // Internals; generally not touched by application code
    Vnn_accelerator__Syms* __VlSymsp;  // Symbol table
    
    // CONSTRUCTORS
  private:
    VL_UNCOPYABLE(Vnn_accelerator);  ///< Copying not allowed
  public:
    /// Construct the model; called by application code
    /// The special name  may be used to make a wrapper with a
    /// single model invisible with respect to DPI scope names.
    Vnn_accelerator(const char* name = "TOP");
    /// Destroy the model; called (often implicitly) by application code
    ~Vnn_accelerator();
    
    // API METHODS
    /// Evaluate the model.  Application must call when inputs change.
    void eval() { eval_step(); }
    /// Evaluate when calling multiple units/models per time step.
    void eval_step();
    /// Evaluate at end of a timestep for tracing, when using eval_step().
    /// Application must call after all eval() and before time changes.
    void eval_end_step() {}
    /// Simulation complete, run final blocks.  Application must call on completion.
    void final();
    
    // INTERNAL METHODS
  private:
    static void _eval_initial_loop(Vnn_accelerator__Syms* __restrict vlSymsp);
  public:
    void __Vconfigure(Vnn_accelerator__Syms* symsp, bool first);
  private:
    static QData _change_request(Vnn_accelerator__Syms* __restrict vlSymsp);
    static QData _change_request_1(Vnn_accelerator__Syms* __restrict vlSymsp);
  public:
    static void _combo__TOP__4(Vnn_accelerator__Syms* __restrict vlSymsp);
  private:
    void _ctor_var_reset() VL_ATTR_COLD;
  public:
    static void _eval(Vnn_accelerator__Syms* __restrict vlSymsp);
  private:
#ifdef VL_DEBUG
    void _eval_debug_assertions();
#endif  // VL_DEBUG
  public:
    static void _eval_initial(Vnn_accelerator__Syms* __restrict vlSymsp) VL_ATTR_COLD;
    static void _eval_settle(Vnn_accelerator__Syms* __restrict vlSymsp) VL_ATTR_COLD;
    static void _initial__TOP__2(Vnn_accelerator__Syms* __restrict vlSymsp) VL_ATTR_COLD;
    static void _sequent__TOP__1(Vnn_accelerator__Syms* __restrict vlSymsp);
    static void _settle__TOP__3(Vnn_accelerator__Syms* __restrict vlSymsp) VL_ATTR_COLD;
} VL_ATTR_ALIGNED(VL_CACHE_LINE_BYTES);

//----------


#endif  // guard
