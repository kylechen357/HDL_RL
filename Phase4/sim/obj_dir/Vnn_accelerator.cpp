// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design implementation internals
// See Vnn_accelerator.h for the primary calling header

#include "Vnn_accelerator.h"
#include "Vnn_accelerator__Syms.h"

//==========

void Vnn_accelerator::eval_step() {
    VL_DEBUG_IF(VL_DBG_MSGF("+++++TOP Evaluate Vnn_accelerator::eval\n"); );
    Vnn_accelerator__Syms* __restrict vlSymsp = this->__VlSymsp;  // Setup global symbol table
    Vnn_accelerator* const __restrict vlTOPp VL_ATTR_UNUSED = vlSymsp->TOPp;
#ifdef VL_DEBUG
    // Debug assertions
    _eval_debug_assertions();
#endif  // VL_DEBUG
    // Initialize
    if (VL_UNLIKELY(!vlSymsp->__Vm_didInit)) _eval_initial_loop(vlSymsp);
    // Evaluate till stable
    int __VclockLoop = 0;
    QData __Vchange = 1;
    do {
        VL_DEBUG_IF(VL_DBG_MSGF("+ Clock loop\n"););
        _eval(vlSymsp);
        if (VL_UNLIKELY(++__VclockLoop > 100)) {
            // About to fail, so enable debug to see what's not settling.
            // Note you must run make with OPT=-DVL_DEBUG for debug prints.
            int __Vsaved_debug = Verilated::debug();
            Verilated::debug(1);
            __Vchange = _change_request(vlSymsp);
            Verilated::debug(__Vsaved_debug);
            VL_FATAL_MT("/home/kylechen/HDL_RL/phase4/sim/../rtl/nn_accelerator.v", 45, "",
                "Verilated model didn't converge\n"
                "- See DIDNOTCONVERGE in the Verilator manual");
        } else {
            __Vchange = _change_request(vlSymsp);
        }
    } while (VL_UNLIKELY(__Vchange));
}

void Vnn_accelerator::_eval_initial_loop(Vnn_accelerator__Syms* __restrict vlSymsp) {
    vlSymsp->__Vm_didInit = true;
    _eval_initial(vlSymsp);
    // Evaluate till stable
    int __VclockLoop = 0;
    QData __Vchange = 1;
    do {
        _eval_settle(vlSymsp);
        _eval(vlSymsp);
        if (VL_UNLIKELY(++__VclockLoop > 100)) {
            // About to fail, so enable debug to see what's not settling.
            // Note you must run make with OPT=-DVL_DEBUG for debug prints.
            int __Vsaved_debug = Verilated::debug();
            Verilated::debug(1);
            __Vchange = _change_request(vlSymsp);
            Verilated::debug(__Vsaved_debug);
            VL_FATAL_MT("/home/kylechen/HDL_RL/phase4/sim/../rtl/nn_accelerator.v", 45, "",
                "Verilated model didn't DC converge\n"
                "- See DIDNOTCONVERGE in the Verilator manual");
        } else {
            __Vchange = _change_request(vlSymsp);
        }
    } while (VL_UNLIKELY(__Vchange));
}

VL_INLINE_OPT void Vnn_accelerator::_sequent__TOP__1(Vnn_accelerator__Syms* __restrict vlSymsp) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vnn_accelerator::_sequent__TOP__1\n"); );
    Vnn_accelerator* const __restrict vlTOPp VL_ATTR_UNUSED = vlSymsp->TOPp;
    // Variables
    CData/*7:0*/ __Vdlyvval__nn_accelerator__DOT__obs_reg__v0;
    CData/*0:0*/ __Vdlyvset__nn_accelerator__DOT__obs_reg__v0;
    CData/*7:0*/ __Vdlyvval__nn_accelerator__DOT__obs_reg__v1;
    CData/*0:0*/ __Vdlyvset__nn_accelerator__DOT__obs_reg__v1;
    CData/*7:0*/ __Vdlyvval__nn_accelerator__DOT__obs_reg__v2;
    CData/*0:0*/ __Vdlyvset__nn_accelerator__DOT__obs_reg__v2;
    CData/*7:0*/ __Vdlyvval__nn_accelerator__DOT__obs_reg__v3;
    CData/*0:0*/ __Vdlyvset__nn_accelerator__DOT__obs_reg__v3;
    CData/*0:0*/ __Vdly__nn_accelerator__DOT__ctrl_start;
    CData/*3:0*/ __Vdly__nn_accelerator__DOT__state;
    CData/*6:0*/ __Vdly__nn_accelerator__DOT__col_cnt;
    CData/*7:0*/ __Vdlyvval__nn_accelerator__DOT__act_l2__v0;
    CData/*0:0*/ __Vdlyvset__nn_accelerator__DOT__act_l2__v0;
    CData/*7:0*/ __Vdlyvval__nn_accelerator__DOT__act_l2__v1;
    CData/*0:0*/ __Vdlyvset__nn_accelerator__DOT__act_l2__v1;
    CData/*7:0*/ __Vdlyvval__nn_accelerator__DOT__act_l2__v2;
    CData/*0:0*/ __Vdlyvset__nn_accelerator__DOT__act_l2__v2;
    CData/*7:0*/ __Vdlyvval__nn_accelerator__DOT__act_l2__v3;
    CData/*0:0*/ __Vdlyvset__nn_accelerator__DOT__act_l2__v3;
    CData/*7:0*/ __Vdlyvval__nn_accelerator__DOT__act_l2__v4;
    CData/*0:0*/ __Vdlyvset__nn_accelerator__DOT__act_l2__v4;
    CData/*7:0*/ __Vdlyvval__nn_accelerator__DOT__act_l2__v5;
    CData/*0:0*/ __Vdlyvset__nn_accelerator__DOT__act_l2__v5;
    CData/*7:0*/ __Vdlyvval__nn_accelerator__DOT__act_l2__v6;
    CData/*0:0*/ __Vdlyvset__nn_accelerator__DOT__act_l2__v6;
    CData/*7:0*/ __Vdlyvval__nn_accelerator__DOT__act_l2__v7;
    CData/*0:0*/ __Vdlyvset__nn_accelerator__DOT__act_l2__v7;
    CData/*7:0*/ __Vdlyvval__nn_accelerator__DOT__act_l2__v8;
    CData/*0:0*/ __Vdlyvset__nn_accelerator__DOT__act_l2__v8;
    CData/*7:0*/ __Vdlyvval__nn_accelerator__DOT__act_l2__v9;
    CData/*0:0*/ __Vdlyvset__nn_accelerator__DOT__act_l2__v9;
    CData/*7:0*/ __Vdlyvval__nn_accelerator__DOT__act_l2__v10;
    CData/*0:0*/ __Vdlyvset__nn_accelerator__DOT__act_l2__v10;
    CData/*7:0*/ __Vdlyvval__nn_accelerator__DOT__act_l2__v11;
    CData/*0:0*/ __Vdlyvset__nn_accelerator__DOT__act_l2__v11;
    CData/*7:0*/ __Vdlyvval__nn_accelerator__DOT__act_l2__v12;
    CData/*0:0*/ __Vdlyvset__nn_accelerator__DOT__act_l2__v12;
    CData/*7:0*/ __Vdlyvval__nn_accelerator__DOT__act_l2__v13;
    CData/*0:0*/ __Vdlyvset__nn_accelerator__DOT__act_l2__v13;
    CData/*7:0*/ __Vdlyvval__nn_accelerator__DOT__act_l2__v14;
    CData/*0:0*/ __Vdlyvset__nn_accelerator__DOT__act_l2__v14;
    CData/*7:0*/ __Vdlyvval__nn_accelerator__DOT__act_l2__v15;
    CData/*0:0*/ __Vdlyvset__nn_accelerator__DOT__act_l2__v15;
    CData/*7:0*/ __Vdlyvval__nn_accelerator__DOT__act_l2__v16;
    CData/*0:0*/ __Vdlyvset__nn_accelerator__DOT__act_l2__v16;
    CData/*7:0*/ __Vdlyvval__nn_accelerator__DOT__act_l2__v17;
    CData/*0:0*/ __Vdlyvset__nn_accelerator__DOT__act_l2__v17;
    CData/*7:0*/ __Vdlyvval__nn_accelerator__DOT__act_l2__v18;
    CData/*0:0*/ __Vdlyvset__nn_accelerator__DOT__act_l2__v18;
    CData/*7:0*/ __Vdlyvval__nn_accelerator__DOT__act_l2__v19;
    CData/*0:0*/ __Vdlyvset__nn_accelerator__DOT__act_l2__v19;
    CData/*7:0*/ __Vdlyvval__nn_accelerator__DOT__act_l2__v20;
    CData/*0:0*/ __Vdlyvset__nn_accelerator__DOT__act_l2__v20;
    CData/*7:0*/ __Vdlyvval__nn_accelerator__DOT__act_l2__v21;
    CData/*0:0*/ __Vdlyvset__nn_accelerator__DOT__act_l2__v21;
    CData/*7:0*/ __Vdlyvval__nn_accelerator__DOT__act_l2__v22;
    CData/*0:0*/ __Vdlyvset__nn_accelerator__DOT__act_l2__v22;
    CData/*7:0*/ __Vdlyvval__nn_accelerator__DOT__act_l2__v23;
    CData/*0:0*/ __Vdlyvset__nn_accelerator__DOT__act_l2__v23;
    CData/*7:0*/ __Vdlyvval__nn_accelerator__DOT__act_l2__v24;
    CData/*0:0*/ __Vdlyvset__nn_accelerator__DOT__act_l2__v24;
    CData/*7:0*/ __Vdlyvval__nn_accelerator__DOT__act_l2__v25;
    CData/*0:0*/ __Vdlyvset__nn_accelerator__DOT__act_l2__v25;
    CData/*7:0*/ __Vdlyvval__nn_accelerator__DOT__act_l2__v26;
    CData/*0:0*/ __Vdlyvset__nn_accelerator__DOT__act_l2__v26;
    CData/*7:0*/ __Vdlyvval__nn_accelerator__DOT__act_l2__v27;
    CData/*0:0*/ __Vdlyvset__nn_accelerator__DOT__act_l2__v27;
    CData/*7:0*/ __Vdlyvval__nn_accelerator__DOT__act_l2__v28;
    CData/*0:0*/ __Vdlyvset__nn_accelerator__DOT__act_l2__v28;
    CData/*7:0*/ __Vdlyvval__nn_accelerator__DOT__act_l2__v29;
    CData/*0:0*/ __Vdlyvset__nn_accelerator__DOT__act_l2__v29;
    CData/*7:0*/ __Vdlyvval__nn_accelerator__DOT__act_l2__v30;
    CData/*0:0*/ __Vdlyvset__nn_accelerator__DOT__act_l2__v30;
    CData/*7:0*/ __Vdlyvval__nn_accelerator__DOT__act_l2__v31;
    CData/*0:0*/ __Vdlyvset__nn_accelerator__DOT__act_l2__v31;
    CData/*7:0*/ __Vdlyvval__nn_accelerator__DOT__act_l2__v32;
    CData/*0:0*/ __Vdlyvset__nn_accelerator__DOT__act_l2__v32;
    CData/*7:0*/ __Vdlyvval__nn_accelerator__DOT__act_l2__v33;
    CData/*0:0*/ __Vdlyvset__nn_accelerator__DOT__act_l2__v33;
    CData/*7:0*/ __Vdlyvval__nn_accelerator__DOT__act_l2__v34;
    CData/*0:0*/ __Vdlyvset__nn_accelerator__DOT__act_l2__v34;
    CData/*7:0*/ __Vdlyvval__nn_accelerator__DOT__act_l2__v35;
    CData/*0:0*/ __Vdlyvset__nn_accelerator__DOT__act_l2__v35;
    CData/*7:0*/ __Vdlyvval__nn_accelerator__DOT__act_l2__v36;
    CData/*0:0*/ __Vdlyvset__nn_accelerator__DOT__act_l2__v36;
    CData/*7:0*/ __Vdlyvval__nn_accelerator__DOT__act_l2__v37;
    CData/*0:0*/ __Vdlyvset__nn_accelerator__DOT__act_l2__v37;
    CData/*7:0*/ __Vdlyvval__nn_accelerator__DOT__act_l2__v38;
    CData/*0:0*/ __Vdlyvset__nn_accelerator__DOT__act_l2__v38;
    CData/*7:0*/ __Vdlyvval__nn_accelerator__DOT__act_l2__v39;
    CData/*0:0*/ __Vdlyvset__nn_accelerator__DOT__act_l2__v39;
    CData/*7:0*/ __Vdlyvval__nn_accelerator__DOT__act_l2__v40;
    CData/*0:0*/ __Vdlyvset__nn_accelerator__DOT__act_l2__v40;
    CData/*7:0*/ __Vdlyvval__nn_accelerator__DOT__act_l2__v41;
    CData/*0:0*/ __Vdlyvset__nn_accelerator__DOT__act_l2__v41;
    CData/*7:0*/ __Vdlyvval__nn_accelerator__DOT__act_l2__v42;
    CData/*0:0*/ __Vdlyvset__nn_accelerator__DOT__act_l2__v42;
    CData/*7:0*/ __Vdlyvval__nn_accelerator__DOT__act_l2__v43;
    CData/*0:0*/ __Vdlyvset__nn_accelerator__DOT__act_l2__v43;
    CData/*7:0*/ __Vdlyvval__nn_accelerator__DOT__act_l2__v44;
    CData/*0:0*/ __Vdlyvset__nn_accelerator__DOT__act_l2__v44;
    CData/*7:0*/ __Vdlyvval__nn_accelerator__DOT__act_l2__v45;
    CData/*0:0*/ __Vdlyvset__nn_accelerator__DOT__act_l2__v45;
    CData/*7:0*/ __Vdlyvval__nn_accelerator__DOT__act_l2__v46;
    CData/*0:0*/ __Vdlyvset__nn_accelerator__DOT__act_l2__v46;
    CData/*7:0*/ __Vdlyvval__nn_accelerator__DOT__act_l2__v47;
    CData/*0:0*/ __Vdlyvset__nn_accelerator__DOT__act_l2__v47;
    CData/*7:0*/ __Vdlyvval__nn_accelerator__DOT__act_l2__v48;
    CData/*0:0*/ __Vdlyvset__nn_accelerator__DOT__act_l2__v48;
    CData/*7:0*/ __Vdlyvval__nn_accelerator__DOT__act_l2__v49;
    CData/*0:0*/ __Vdlyvset__nn_accelerator__DOT__act_l2__v49;
    CData/*7:0*/ __Vdlyvval__nn_accelerator__DOT__act_l2__v50;
    CData/*0:0*/ __Vdlyvset__nn_accelerator__DOT__act_l2__v50;
    CData/*7:0*/ __Vdlyvval__nn_accelerator__DOT__act_l2__v51;
    CData/*0:0*/ __Vdlyvset__nn_accelerator__DOT__act_l2__v51;
    CData/*7:0*/ __Vdlyvval__nn_accelerator__DOT__act_l2__v52;
    CData/*0:0*/ __Vdlyvset__nn_accelerator__DOT__act_l2__v52;
    CData/*7:0*/ __Vdlyvval__nn_accelerator__DOT__act_l2__v53;
    CData/*0:0*/ __Vdlyvset__nn_accelerator__DOT__act_l2__v53;
    CData/*7:0*/ __Vdlyvval__nn_accelerator__DOT__act_l2__v54;
    CData/*0:0*/ __Vdlyvset__nn_accelerator__DOT__act_l2__v54;
    CData/*7:0*/ __Vdlyvval__nn_accelerator__DOT__act_l2__v55;
    CData/*0:0*/ __Vdlyvset__nn_accelerator__DOT__act_l2__v55;
    CData/*7:0*/ __Vdlyvval__nn_accelerator__DOT__act_l2__v56;
    CData/*0:0*/ __Vdlyvset__nn_accelerator__DOT__act_l2__v56;
    CData/*7:0*/ __Vdlyvval__nn_accelerator__DOT__act_l2__v57;
    CData/*0:0*/ __Vdlyvset__nn_accelerator__DOT__act_l2__v57;
    CData/*7:0*/ __Vdlyvval__nn_accelerator__DOT__act_l2__v58;
    CData/*0:0*/ __Vdlyvset__nn_accelerator__DOT__act_l2__v58;
    CData/*7:0*/ __Vdlyvval__nn_accelerator__DOT__act_l2__v59;
    CData/*0:0*/ __Vdlyvset__nn_accelerator__DOT__act_l2__v59;
    CData/*7:0*/ __Vdlyvval__nn_accelerator__DOT__act_l2__v60;
    CData/*0:0*/ __Vdlyvset__nn_accelerator__DOT__act_l2__v60;
    CData/*7:0*/ __Vdlyvval__nn_accelerator__DOT__act_l2__v61;
    CData/*0:0*/ __Vdlyvset__nn_accelerator__DOT__act_l2__v61;
    CData/*7:0*/ __Vdlyvval__nn_accelerator__DOT__act_l2__v62;
    CData/*0:0*/ __Vdlyvset__nn_accelerator__DOT__act_l2__v62;
    CData/*7:0*/ __Vdlyvval__nn_accelerator__DOT__act_l2__v63;
    CData/*0:0*/ __Vdlyvset__nn_accelerator__DOT__act_l2__v63;
    CData/*7:0*/ __Vdlyvval__nn_accelerator__DOT__act_l1__v0;
    CData/*0:0*/ __Vdlyvset__nn_accelerator__DOT__act_l1__v0;
    CData/*7:0*/ __Vdlyvval__nn_accelerator__DOT__act_l1__v1;
    CData/*0:0*/ __Vdlyvset__nn_accelerator__DOT__act_l1__v1;
    CData/*7:0*/ __Vdlyvval__nn_accelerator__DOT__act_l1__v2;
    CData/*0:0*/ __Vdlyvset__nn_accelerator__DOT__act_l1__v2;
    CData/*7:0*/ __Vdlyvval__nn_accelerator__DOT__act_l1__v3;
    CData/*0:0*/ __Vdlyvset__nn_accelerator__DOT__act_l1__v3;
    CData/*7:0*/ __Vdlyvval__nn_accelerator__DOT__act_l1__v4;
    CData/*0:0*/ __Vdlyvset__nn_accelerator__DOT__act_l1__v4;
    CData/*7:0*/ __Vdlyvval__nn_accelerator__DOT__act_l1__v5;
    CData/*0:0*/ __Vdlyvset__nn_accelerator__DOT__act_l1__v5;
    CData/*7:0*/ __Vdlyvval__nn_accelerator__DOT__act_l1__v6;
    CData/*0:0*/ __Vdlyvset__nn_accelerator__DOT__act_l1__v6;
    CData/*7:0*/ __Vdlyvval__nn_accelerator__DOT__act_l1__v7;
    CData/*0:0*/ __Vdlyvset__nn_accelerator__DOT__act_l1__v7;
    CData/*7:0*/ __Vdlyvval__nn_accelerator__DOT__act_l1__v8;
    CData/*0:0*/ __Vdlyvset__nn_accelerator__DOT__act_l1__v8;
    CData/*7:0*/ __Vdlyvval__nn_accelerator__DOT__act_l1__v9;
    CData/*0:0*/ __Vdlyvset__nn_accelerator__DOT__act_l1__v9;
    CData/*7:0*/ __Vdlyvval__nn_accelerator__DOT__act_l1__v10;
    CData/*0:0*/ __Vdlyvset__nn_accelerator__DOT__act_l1__v10;
    CData/*7:0*/ __Vdlyvval__nn_accelerator__DOT__act_l1__v11;
    CData/*0:0*/ __Vdlyvset__nn_accelerator__DOT__act_l1__v11;
    CData/*7:0*/ __Vdlyvval__nn_accelerator__DOT__act_l1__v12;
    CData/*0:0*/ __Vdlyvset__nn_accelerator__DOT__act_l1__v12;
    CData/*7:0*/ __Vdlyvval__nn_accelerator__DOT__act_l1__v13;
    CData/*0:0*/ __Vdlyvset__nn_accelerator__DOT__act_l1__v13;
    CData/*7:0*/ __Vdlyvval__nn_accelerator__DOT__act_l1__v14;
    CData/*0:0*/ __Vdlyvset__nn_accelerator__DOT__act_l1__v14;
    CData/*7:0*/ __Vdlyvval__nn_accelerator__DOT__act_l1__v15;
    CData/*0:0*/ __Vdlyvset__nn_accelerator__DOT__act_l1__v15;
    CData/*7:0*/ __Vdlyvval__nn_accelerator__DOT__act_l1__v16;
    CData/*0:0*/ __Vdlyvset__nn_accelerator__DOT__act_l1__v16;
    CData/*7:0*/ __Vdlyvval__nn_accelerator__DOT__act_l1__v17;
    CData/*0:0*/ __Vdlyvset__nn_accelerator__DOT__act_l1__v17;
    CData/*7:0*/ __Vdlyvval__nn_accelerator__DOT__act_l1__v18;
    CData/*0:0*/ __Vdlyvset__nn_accelerator__DOT__act_l1__v18;
    CData/*7:0*/ __Vdlyvval__nn_accelerator__DOT__act_l1__v19;
    CData/*0:0*/ __Vdlyvset__nn_accelerator__DOT__act_l1__v19;
    CData/*7:0*/ __Vdlyvval__nn_accelerator__DOT__act_l1__v20;
    CData/*0:0*/ __Vdlyvset__nn_accelerator__DOT__act_l1__v20;
    CData/*7:0*/ __Vdlyvval__nn_accelerator__DOT__act_l1__v21;
    CData/*0:0*/ __Vdlyvset__nn_accelerator__DOT__act_l1__v21;
    CData/*7:0*/ __Vdlyvval__nn_accelerator__DOT__act_l1__v22;
    CData/*0:0*/ __Vdlyvset__nn_accelerator__DOT__act_l1__v22;
    CData/*7:0*/ __Vdlyvval__nn_accelerator__DOT__act_l1__v23;
    CData/*0:0*/ __Vdlyvset__nn_accelerator__DOT__act_l1__v23;
    CData/*7:0*/ __Vdlyvval__nn_accelerator__DOT__act_l1__v24;
    CData/*0:0*/ __Vdlyvset__nn_accelerator__DOT__act_l1__v24;
    CData/*7:0*/ __Vdlyvval__nn_accelerator__DOT__act_l1__v25;
    CData/*0:0*/ __Vdlyvset__nn_accelerator__DOT__act_l1__v25;
    CData/*7:0*/ __Vdlyvval__nn_accelerator__DOT__act_l1__v26;
    CData/*0:0*/ __Vdlyvset__nn_accelerator__DOT__act_l1__v26;
    CData/*7:0*/ __Vdlyvval__nn_accelerator__DOT__act_l1__v27;
    CData/*0:0*/ __Vdlyvset__nn_accelerator__DOT__act_l1__v27;
    CData/*7:0*/ __Vdlyvval__nn_accelerator__DOT__act_l1__v28;
    CData/*0:0*/ __Vdlyvset__nn_accelerator__DOT__act_l1__v28;
    CData/*7:0*/ __Vdlyvval__nn_accelerator__DOT__act_l1__v29;
    CData/*0:0*/ __Vdlyvset__nn_accelerator__DOT__act_l1__v29;
    CData/*7:0*/ __Vdlyvval__nn_accelerator__DOT__act_l1__v30;
    CData/*0:0*/ __Vdlyvset__nn_accelerator__DOT__act_l1__v30;
    CData/*7:0*/ __Vdlyvval__nn_accelerator__DOT__act_l1__v31;
    CData/*0:0*/ __Vdlyvset__nn_accelerator__DOT__act_l1__v31;
    CData/*7:0*/ __Vdlyvval__nn_accelerator__DOT__act_l1__v32;
    CData/*0:0*/ __Vdlyvset__nn_accelerator__DOT__act_l1__v32;
    CData/*7:0*/ __Vdlyvval__nn_accelerator__DOT__act_l1__v33;
    CData/*0:0*/ __Vdlyvset__nn_accelerator__DOT__act_l1__v33;
    CData/*7:0*/ __Vdlyvval__nn_accelerator__DOT__act_l1__v34;
    CData/*0:0*/ __Vdlyvset__nn_accelerator__DOT__act_l1__v34;
    CData/*7:0*/ __Vdlyvval__nn_accelerator__DOT__act_l1__v35;
    CData/*0:0*/ __Vdlyvset__nn_accelerator__DOT__act_l1__v35;
    CData/*7:0*/ __Vdlyvval__nn_accelerator__DOT__act_l1__v36;
    CData/*0:0*/ __Vdlyvset__nn_accelerator__DOT__act_l1__v36;
    CData/*7:0*/ __Vdlyvval__nn_accelerator__DOT__act_l1__v37;
    CData/*0:0*/ __Vdlyvset__nn_accelerator__DOT__act_l1__v37;
    CData/*7:0*/ __Vdlyvval__nn_accelerator__DOT__act_l1__v38;
    CData/*0:0*/ __Vdlyvset__nn_accelerator__DOT__act_l1__v38;
    CData/*7:0*/ __Vdlyvval__nn_accelerator__DOT__act_l1__v39;
    CData/*0:0*/ __Vdlyvset__nn_accelerator__DOT__act_l1__v39;
    CData/*7:0*/ __Vdlyvval__nn_accelerator__DOT__act_l1__v40;
    CData/*0:0*/ __Vdlyvset__nn_accelerator__DOT__act_l1__v40;
    CData/*7:0*/ __Vdlyvval__nn_accelerator__DOT__act_l1__v41;
    CData/*0:0*/ __Vdlyvset__nn_accelerator__DOT__act_l1__v41;
    CData/*7:0*/ __Vdlyvval__nn_accelerator__DOT__act_l1__v42;
    CData/*0:0*/ __Vdlyvset__nn_accelerator__DOT__act_l1__v42;
    CData/*7:0*/ __Vdlyvval__nn_accelerator__DOT__act_l1__v43;
    CData/*0:0*/ __Vdlyvset__nn_accelerator__DOT__act_l1__v43;
    CData/*7:0*/ __Vdlyvval__nn_accelerator__DOT__act_l1__v44;
    CData/*0:0*/ __Vdlyvset__nn_accelerator__DOT__act_l1__v44;
    CData/*7:0*/ __Vdlyvval__nn_accelerator__DOT__act_l1__v45;
    CData/*0:0*/ __Vdlyvset__nn_accelerator__DOT__act_l1__v45;
    CData/*7:0*/ __Vdlyvval__nn_accelerator__DOT__act_l1__v46;
    CData/*0:0*/ __Vdlyvset__nn_accelerator__DOT__act_l1__v46;
    CData/*7:0*/ __Vdlyvval__nn_accelerator__DOT__act_l1__v47;
    CData/*0:0*/ __Vdlyvset__nn_accelerator__DOT__act_l1__v47;
    CData/*7:0*/ __Vdlyvval__nn_accelerator__DOT__act_l1__v48;
    CData/*0:0*/ __Vdlyvset__nn_accelerator__DOT__act_l1__v48;
    CData/*7:0*/ __Vdlyvval__nn_accelerator__DOT__act_l1__v49;
    CData/*0:0*/ __Vdlyvset__nn_accelerator__DOT__act_l1__v49;
    CData/*7:0*/ __Vdlyvval__nn_accelerator__DOT__act_l1__v50;
    CData/*0:0*/ __Vdlyvset__nn_accelerator__DOT__act_l1__v50;
    CData/*7:0*/ __Vdlyvval__nn_accelerator__DOT__act_l1__v51;
    CData/*0:0*/ __Vdlyvset__nn_accelerator__DOT__act_l1__v51;
    CData/*7:0*/ __Vdlyvval__nn_accelerator__DOT__act_l1__v52;
    CData/*0:0*/ __Vdlyvset__nn_accelerator__DOT__act_l1__v52;
    CData/*7:0*/ __Vdlyvval__nn_accelerator__DOT__act_l1__v53;
    CData/*0:0*/ __Vdlyvset__nn_accelerator__DOT__act_l1__v53;
    CData/*7:0*/ __Vdlyvval__nn_accelerator__DOT__act_l1__v54;
    CData/*0:0*/ __Vdlyvset__nn_accelerator__DOT__act_l1__v54;
    CData/*7:0*/ __Vdlyvval__nn_accelerator__DOT__act_l1__v55;
    CData/*0:0*/ __Vdlyvset__nn_accelerator__DOT__act_l1__v55;
    CData/*7:0*/ __Vdlyvval__nn_accelerator__DOT__act_l1__v56;
    CData/*0:0*/ __Vdlyvset__nn_accelerator__DOT__act_l1__v56;
    CData/*7:0*/ __Vdlyvval__nn_accelerator__DOT__act_l1__v57;
    CData/*0:0*/ __Vdlyvset__nn_accelerator__DOT__act_l1__v57;
    CData/*7:0*/ __Vdlyvval__nn_accelerator__DOT__act_l1__v58;
    CData/*0:0*/ __Vdlyvset__nn_accelerator__DOT__act_l1__v58;
    CData/*7:0*/ __Vdlyvval__nn_accelerator__DOT__act_l1__v59;
    CData/*0:0*/ __Vdlyvset__nn_accelerator__DOT__act_l1__v59;
    CData/*7:0*/ __Vdlyvval__nn_accelerator__DOT__act_l1__v60;
    CData/*0:0*/ __Vdlyvset__nn_accelerator__DOT__act_l1__v60;
    CData/*7:0*/ __Vdlyvval__nn_accelerator__DOT__act_l1__v61;
    CData/*0:0*/ __Vdlyvset__nn_accelerator__DOT__act_l1__v61;
    CData/*7:0*/ __Vdlyvval__nn_accelerator__DOT__act_l1__v62;
    CData/*0:0*/ __Vdlyvset__nn_accelerator__DOT__act_l1__v62;
    CData/*7:0*/ __Vdlyvval__nn_accelerator__DOT__act_l1__v63;
    CData/*0:0*/ __Vdlyvset__nn_accelerator__DOT__act_l1__v63;
    IData/*31:0*/ __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__0__KET____DOT__u_pe__acc;
    IData/*31:0*/ __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__1__KET____DOT__u_pe__acc;
    IData/*31:0*/ __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__2__KET____DOT__u_pe__acc;
    IData/*31:0*/ __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__3__KET____DOT__u_pe__acc;
    IData/*31:0*/ __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__4__KET____DOT__u_pe__acc;
    IData/*31:0*/ __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__5__KET____DOT__u_pe__acc;
    IData/*31:0*/ __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__6__KET____DOT__u_pe__acc;
    IData/*31:0*/ __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__7__KET____DOT__u_pe__acc;
    IData/*31:0*/ __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__8__KET____DOT__u_pe__acc;
    IData/*31:0*/ __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__9__KET____DOT__u_pe__acc;
    IData/*31:0*/ __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__10__KET____DOT__u_pe__acc;
    IData/*31:0*/ __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__11__KET____DOT__u_pe__acc;
    IData/*31:0*/ __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__12__KET____DOT__u_pe__acc;
    IData/*31:0*/ __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__13__KET____DOT__u_pe__acc;
    IData/*31:0*/ __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__14__KET____DOT__u_pe__acc;
    IData/*31:0*/ __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__15__KET____DOT__u_pe__acc;
    IData/*31:0*/ __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__16__KET____DOT__u_pe__acc;
    IData/*31:0*/ __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__17__KET____DOT__u_pe__acc;
    IData/*31:0*/ __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__18__KET____DOT__u_pe__acc;
    IData/*31:0*/ __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__19__KET____DOT__u_pe__acc;
    IData/*31:0*/ __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__20__KET____DOT__u_pe__acc;
    IData/*31:0*/ __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__21__KET____DOT__u_pe__acc;
    IData/*31:0*/ __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__22__KET____DOT__u_pe__acc;
    IData/*31:0*/ __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__23__KET____DOT__u_pe__acc;
    IData/*31:0*/ __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__24__KET____DOT__u_pe__acc;
    IData/*31:0*/ __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__25__KET____DOT__u_pe__acc;
    IData/*31:0*/ __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__26__KET____DOT__u_pe__acc;
    IData/*31:0*/ __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__27__KET____DOT__u_pe__acc;
    IData/*31:0*/ __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__28__KET____DOT__u_pe__acc;
    IData/*31:0*/ __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__29__KET____DOT__u_pe__acc;
    IData/*31:0*/ __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__30__KET____DOT__u_pe__acc;
    IData/*31:0*/ __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__31__KET____DOT__u_pe__acc;
    IData/*31:0*/ __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__32__KET____DOT__u_pe__acc;
    IData/*31:0*/ __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__33__KET____DOT__u_pe__acc;
    IData/*31:0*/ __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__34__KET____DOT__u_pe__acc;
    IData/*31:0*/ __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__35__KET____DOT__u_pe__acc;
    IData/*31:0*/ __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__36__KET____DOT__u_pe__acc;
    IData/*31:0*/ __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__37__KET____DOT__u_pe__acc;
    IData/*31:0*/ __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__38__KET____DOT__u_pe__acc;
    IData/*31:0*/ __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__39__KET____DOT__u_pe__acc;
    IData/*31:0*/ __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__40__KET____DOT__u_pe__acc;
    IData/*31:0*/ __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__41__KET____DOT__u_pe__acc;
    IData/*31:0*/ __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__42__KET____DOT__u_pe__acc;
    IData/*31:0*/ __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__43__KET____DOT__u_pe__acc;
    IData/*31:0*/ __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__44__KET____DOT__u_pe__acc;
    IData/*31:0*/ __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__45__KET____DOT__u_pe__acc;
    IData/*31:0*/ __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__46__KET____DOT__u_pe__acc;
    IData/*31:0*/ __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__47__KET____DOT__u_pe__acc;
    IData/*31:0*/ __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__48__KET____DOT__u_pe__acc;
    IData/*31:0*/ __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__49__KET____DOT__u_pe__acc;
    IData/*31:0*/ __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__50__KET____DOT__u_pe__acc;
    IData/*31:0*/ __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__51__KET____DOT__u_pe__acc;
    IData/*31:0*/ __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__52__KET____DOT__u_pe__acc;
    IData/*31:0*/ __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__53__KET____DOT__u_pe__acc;
    IData/*31:0*/ __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__54__KET____DOT__u_pe__acc;
    IData/*31:0*/ __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__55__KET____DOT__u_pe__acc;
    IData/*31:0*/ __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__56__KET____DOT__u_pe__acc;
    IData/*31:0*/ __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__57__KET____DOT__u_pe__acc;
    IData/*31:0*/ __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__58__KET____DOT__u_pe__acc;
    IData/*31:0*/ __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__59__KET____DOT__u_pe__acc;
    IData/*31:0*/ __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__60__KET____DOT__u_pe__acc;
    IData/*31:0*/ __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__61__KET____DOT__u_pe__acc;
    IData/*31:0*/ __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__62__KET____DOT__u_pe__acc;
    IData/*31:0*/ __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__63__KET____DOT__u_pe__acc;
    // Body
    __Vdlyvset__nn_accelerator__DOT__obs_reg__v0 = 0U;
    __Vdlyvset__nn_accelerator__DOT__obs_reg__v1 = 0U;
    __Vdlyvset__nn_accelerator__DOT__obs_reg__v2 = 0U;
    __Vdlyvset__nn_accelerator__DOT__obs_reg__v3 = 0U;
    __Vdly__nn_accelerator__DOT__col_cnt = vlTOPp->nn_accelerator__DOT__col_cnt;
    __Vdly__nn_accelerator__DOT__state = vlTOPp->nn_accelerator__DOT__state;
    __Vdly__nn_accelerator__DOT__ctrl_start = vlTOPp->nn_accelerator__DOT__ctrl_start;
    __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__63__KET____DOT__u_pe__acc 
        = vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__63__KET____DOT__u_pe__acc;
    __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__62__KET____DOT__u_pe__acc 
        = vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__62__KET____DOT__u_pe__acc;
    __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__61__KET____DOT__u_pe__acc 
        = vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__61__KET____DOT__u_pe__acc;
    __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__60__KET____DOT__u_pe__acc 
        = vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__60__KET____DOT__u_pe__acc;
    __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__59__KET____DOT__u_pe__acc 
        = vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__59__KET____DOT__u_pe__acc;
    __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__58__KET____DOT__u_pe__acc 
        = vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__58__KET____DOT__u_pe__acc;
    __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__57__KET____DOT__u_pe__acc 
        = vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__57__KET____DOT__u_pe__acc;
    __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__56__KET____DOT__u_pe__acc 
        = vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__56__KET____DOT__u_pe__acc;
    __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__55__KET____DOT__u_pe__acc 
        = vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__55__KET____DOT__u_pe__acc;
    __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__54__KET____DOT__u_pe__acc 
        = vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__54__KET____DOT__u_pe__acc;
    __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__53__KET____DOT__u_pe__acc 
        = vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__53__KET____DOT__u_pe__acc;
    __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__52__KET____DOT__u_pe__acc 
        = vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__52__KET____DOT__u_pe__acc;
    __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__51__KET____DOT__u_pe__acc 
        = vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__51__KET____DOT__u_pe__acc;
    __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__50__KET____DOT__u_pe__acc 
        = vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__50__KET____DOT__u_pe__acc;
    __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__49__KET____DOT__u_pe__acc 
        = vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__49__KET____DOT__u_pe__acc;
    __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__48__KET____DOT__u_pe__acc 
        = vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__48__KET____DOT__u_pe__acc;
    __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__47__KET____DOT__u_pe__acc 
        = vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__47__KET____DOT__u_pe__acc;
    __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__46__KET____DOT__u_pe__acc 
        = vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__46__KET____DOT__u_pe__acc;
    __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__45__KET____DOT__u_pe__acc 
        = vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__45__KET____DOT__u_pe__acc;
    __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__44__KET____DOT__u_pe__acc 
        = vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__44__KET____DOT__u_pe__acc;
    __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__43__KET____DOT__u_pe__acc 
        = vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__43__KET____DOT__u_pe__acc;
    __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__42__KET____DOT__u_pe__acc 
        = vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__42__KET____DOT__u_pe__acc;
    __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__41__KET____DOT__u_pe__acc 
        = vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__41__KET____DOT__u_pe__acc;
    __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__40__KET____DOT__u_pe__acc 
        = vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__40__KET____DOT__u_pe__acc;
    __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__39__KET____DOT__u_pe__acc 
        = vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__39__KET____DOT__u_pe__acc;
    __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__38__KET____DOT__u_pe__acc 
        = vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__38__KET____DOT__u_pe__acc;
    __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__37__KET____DOT__u_pe__acc 
        = vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__37__KET____DOT__u_pe__acc;
    __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__36__KET____DOT__u_pe__acc 
        = vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__36__KET____DOT__u_pe__acc;
    __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__35__KET____DOT__u_pe__acc 
        = vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__35__KET____DOT__u_pe__acc;
    __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__34__KET____DOT__u_pe__acc 
        = vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__34__KET____DOT__u_pe__acc;
    __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__33__KET____DOT__u_pe__acc 
        = vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__33__KET____DOT__u_pe__acc;
    __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__32__KET____DOT__u_pe__acc 
        = vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__32__KET____DOT__u_pe__acc;
    __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__31__KET____DOT__u_pe__acc 
        = vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__31__KET____DOT__u_pe__acc;
    __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__30__KET____DOT__u_pe__acc 
        = vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__30__KET____DOT__u_pe__acc;
    __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__29__KET____DOT__u_pe__acc 
        = vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__29__KET____DOT__u_pe__acc;
    __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__28__KET____DOT__u_pe__acc 
        = vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__28__KET____DOT__u_pe__acc;
    __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__27__KET____DOT__u_pe__acc 
        = vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__27__KET____DOT__u_pe__acc;
    __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__26__KET____DOT__u_pe__acc 
        = vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__26__KET____DOT__u_pe__acc;
    __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__25__KET____DOT__u_pe__acc 
        = vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__25__KET____DOT__u_pe__acc;
    __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__24__KET____DOT__u_pe__acc 
        = vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__24__KET____DOT__u_pe__acc;
    __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__23__KET____DOT__u_pe__acc 
        = vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__23__KET____DOT__u_pe__acc;
    __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__22__KET____DOT__u_pe__acc 
        = vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__22__KET____DOT__u_pe__acc;
    __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__21__KET____DOT__u_pe__acc 
        = vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__21__KET____DOT__u_pe__acc;
    __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__20__KET____DOT__u_pe__acc 
        = vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__20__KET____DOT__u_pe__acc;
    __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__19__KET____DOT__u_pe__acc 
        = vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__19__KET____DOT__u_pe__acc;
    __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__18__KET____DOT__u_pe__acc 
        = vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__18__KET____DOT__u_pe__acc;
    __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__17__KET____DOT__u_pe__acc 
        = vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__17__KET____DOT__u_pe__acc;
    __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__16__KET____DOT__u_pe__acc 
        = vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__16__KET____DOT__u_pe__acc;
    __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__15__KET____DOT__u_pe__acc 
        = vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__15__KET____DOT__u_pe__acc;
    __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__14__KET____DOT__u_pe__acc 
        = vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__14__KET____DOT__u_pe__acc;
    __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__13__KET____DOT__u_pe__acc 
        = vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__13__KET____DOT__u_pe__acc;
    __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__12__KET____DOT__u_pe__acc 
        = vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__12__KET____DOT__u_pe__acc;
    __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__11__KET____DOT__u_pe__acc 
        = vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__11__KET____DOT__u_pe__acc;
    __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__10__KET____DOT__u_pe__acc 
        = vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__10__KET____DOT__u_pe__acc;
    __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__9__KET____DOT__u_pe__acc 
        = vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__9__KET____DOT__u_pe__acc;
    __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__8__KET____DOT__u_pe__acc 
        = vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__8__KET____DOT__u_pe__acc;
    __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__7__KET____DOT__u_pe__acc 
        = vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__7__KET____DOT__u_pe__acc;
    __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__6__KET____DOT__u_pe__acc 
        = vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__6__KET____DOT__u_pe__acc;
    __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__5__KET____DOT__u_pe__acc 
        = vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__5__KET____DOT__u_pe__acc;
    __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__4__KET____DOT__u_pe__acc 
        = vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__4__KET____DOT__u_pe__acc;
    __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__3__KET____DOT__u_pe__acc 
        = vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__3__KET____DOT__u_pe__acc;
    __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__2__KET____DOT__u_pe__acc 
        = vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__2__KET____DOT__u_pe__acc;
    __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__1__KET____DOT__u_pe__acc 
        = vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__1__KET____DOT__u_pe__acc;
    __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__0__KET____DOT__u_pe__acc 
        = vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__0__KET____DOT__u_pe__acc;
    __Vdlyvset__nn_accelerator__DOT__act_l1__v0 = 0U;
    __Vdlyvset__nn_accelerator__DOT__act_l1__v1 = 0U;
    __Vdlyvset__nn_accelerator__DOT__act_l1__v2 = 0U;
    __Vdlyvset__nn_accelerator__DOT__act_l1__v3 = 0U;
    __Vdlyvset__nn_accelerator__DOT__act_l1__v4 = 0U;
    __Vdlyvset__nn_accelerator__DOT__act_l1__v5 = 0U;
    __Vdlyvset__nn_accelerator__DOT__act_l1__v6 = 0U;
    __Vdlyvset__nn_accelerator__DOT__act_l1__v7 = 0U;
    __Vdlyvset__nn_accelerator__DOT__act_l1__v8 = 0U;
    __Vdlyvset__nn_accelerator__DOT__act_l1__v9 = 0U;
    __Vdlyvset__nn_accelerator__DOT__act_l1__v10 = 0U;
    __Vdlyvset__nn_accelerator__DOT__act_l1__v11 = 0U;
    __Vdlyvset__nn_accelerator__DOT__act_l1__v12 = 0U;
    __Vdlyvset__nn_accelerator__DOT__act_l1__v13 = 0U;
    __Vdlyvset__nn_accelerator__DOT__act_l1__v14 = 0U;
    __Vdlyvset__nn_accelerator__DOT__act_l1__v15 = 0U;
    __Vdlyvset__nn_accelerator__DOT__act_l1__v16 = 0U;
    __Vdlyvset__nn_accelerator__DOT__act_l1__v17 = 0U;
    __Vdlyvset__nn_accelerator__DOT__act_l1__v18 = 0U;
    __Vdlyvset__nn_accelerator__DOT__act_l1__v19 = 0U;
    __Vdlyvset__nn_accelerator__DOT__act_l1__v20 = 0U;
    __Vdlyvset__nn_accelerator__DOT__act_l1__v21 = 0U;
    __Vdlyvset__nn_accelerator__DOT__act_l1__v22 = 0U;
    __Vdlyvset__nn_accelerator__DOT__act_l1__v23 = 0U;
    __Vdlyvset__nn_accelerator__DOT__act_l1__v24 = 0U;
    __Vdlyvset__nn_accelerator__DOT__act_l1__v25 = 0U;
    __Vdlyvset__nn_accelerator__DOT__act_l1__v26 = 0U;
    __Vdlyvset__nn_accelerator__DOT__act_l1__v27 = 0U;
    __Vdlyvset__nn_accelerator__DOT__act_l1__v28 = 0U;
    __Vdlyvset__nn_accelerator__DOT__act_l1__v29 = 0U;
    __Vdlyvset__nn_accelerator__DOT__act_l1__v30 = 0U;
    __Vdlyvset__nn_accelerator__DOT__act_l1__v31 = 0U;
    __Vdlyvset__nn_accelerator__DOT__act_l1__v32 = 0U;
    __Vdlyvset__nn_accelerator__DOT__act_l1__v33 = 0U;
    __Vdlyvset__nn_accelerator__DOT__act_l1__v34 = 0U;
    __Vdlyvset__nn_accelerator__DOT__act_l1__v35 = 0U;
    __Vdlyvset__nn_accelerator__DOT__act_l1__v36 = 0U;
    __Vdlyvset__nn_accelerator__DOT__act_l1__v37 = 0U;
    __Vdlyvset__nn_accelerator__DOT__act_l1__v38 = 0U;
    __Vdlyvset__nn_accelerator__DOT__act_l1__v39 = 0U;
    __Vdlyvset__nn_accelerator__DOT__act_l1__v40 = 0U;
    __Vdlyvset__nn_accelerator__DOT__act_l1__v41 = 0U;
    __Vdlyvset__nn_accelerator__DOT__act_l1__v42 = 0U;
    __Vdlyvset__nn_accelerator__DOT__act_l1__v43 = 0U;
    __Vdlyvset__nn_accelerator__DOT__act_l1__v44 = 0U;
    __Vdlyvset__nn_accelerator__DOT__act_l1__v45 = 0U;
    __Vdlyvset__nn_accelerator__DOT__act_l1__v46 = 0U;
    __Vdlyvset__nn_accelerator__DOT__act_l1__v47 = 0U;
    __Vdlyvset__nn_accelerator__DOT__act_l1__v48 = 0U;
    __Vdlyvset__nn_accelerator__DOT__act_l1__v49 = 0U;
    __Vdlyvset__nn_accelerator__DOT__act_l1__v50 = 0U;
    __Vdlyvset__nn_accelerator__DOT__act_l1__v51 = 0U;
    __Vdlyvset__nn_accelerator__DOT__act_l1__v52 = 0U;
    __Vdlyvset__nn_accelerator__DOT__act_l1__v53 = 0U;
    __Vdlyvset__nn_accelerator__DOT__act_l1__v54 = 0U;
    __Vdlyvset__nn_accelerator__DOT__act_l1__v55 = 0U;
    __Vdlyvset__nn_accelerator__DOT__act_l1__v56 = 0U;
    __Vdlyvset__nn_accelerator__DOT__act_l1__v57 = 0U;
    __Vdlyvset__nn_accelerator__DOT__act_l1__v58 = 0U;
    __Vdlyvset__nn_accelerator__DOT__act_l1__v59 = 0U;
    __Vdlyvset__nn_accelerator__DOT__act_l1__v60 = 0U;
    __Vdlyvset__nn_accelerator__DOT__act_l1__v61 = 0U;
    __Vdlyvset__nn_accelerator__DOT__act_l1__v62 = 0U;
    __Vdlyvset__nn_accelerator__DOT__act_l1__v63 = 0U;
    __Vdlyvset__nn_accelerator__DOT__act_l2__v0 = 0U;
    __Vdlyvset__nn_accelerator__DOT__act_l2__v1 = 0U;
    __Vdlyvset__nn_accelerator__DOT__act_l2__v2 = 0U;
    __Vdlyvset__nn_accelerator__DOT__act_l2__v3 = 0U;
    __Vdlyvset__nn_accelerator__DOT__act_l2__v4 = 0U;
    __Vdlyvset__nn_accelerator__DOT__act_l2__v5 = 0U;
    __Vdlyvset__nn_accelerator__DOT__act_l2__v6 = 0U;
    __Vdlyvset__nn_accelerator__DOT__act_l2__v7 = 0U;
    __Vdlyvset__nn_accelerator__DOT__act_l2__v8 = 0U;
    __Vdlyvset__nn_accelerator__DOT__act_l2__v9 = 0U;
    __Vdlyvset__nn_accelerator__DOT__act_l2__v10 = 0U;
    __Vdlyvset__nn_accelerator__DOT__act_l2__v11 = 0U;
    __Vdlyvset__nn_accelerator__DOT__act_l2__v12 = 0U;
    __Vdlyvset__nn_accelerator__DOT__act_l2__v13 = 0U;
    __Vdlyvset__nn_accelerator__DOT__act_l2__v14 = 0U;
    __Vdlyvset__nn_accelerator__DOT__act_l2__v15 = 0U;
    __Vdlyvset__nn_accelerator__DOT__act_l2__v16 = 0U;
    __Vdlyvset__nn_accelerator__DOT__act_l2__v17 = 0U;
    __Vdlyvset__nn_accelerator__DOT__act_l2__v18 = 0U;
    __Vdlyvset__nn_accelerator__DOT__act_l2__v19 = 0U;
    __Vdlyvset__nn_accelerator__DOT__act_l2__v20 = 0U;
    __Vdlyvset__nn_accelerator__DOT__act_l2__v21 = 0U;
    __Vdlyvset__nn_accelerator__DOT__act_l2__v22 = 0U;
    __Vdlyvset__nn_accelerator__DOT__act_l2__v23 = 0U;
    __Vdlyvset__nn_accelerator__DOT__act_l2__v24 = 0U;
    __Vdlyvset__nn_accelerator__DOT__act_l2__v25 = 0U;
    __Vdlyvset__nn_accelerator__DOT__act_l2__v26 = 0U;
    __Vdlyvset__nn_accelerator__DOT__act_l2__v27 = 0U;
    __Vdlyvset__nn_accelerator__DOT__act_l2__v28 = 0U;
    __Vdlyvset__nn_accelerator__DOT__act_l2__v29 = 0U;
    __Vdlyvset__nn_accelerator__DOT__act_l2__v30 = 0U;
    __Vdlyvset__nn_accelerator__DOT__act_l2__v31 = 0U;
    __Vdlyvset__nn_accelerator__DOT__act_l2__v32 = 0U;
    __Vdlyvset__nn_accelerator__DOT__act_l2__v33 = 0U;
    __Vdlyvset__nn_accelerator__DOT__act_l2__v34 = 0U;
    __Vdlyvset__nn_accelerator__DOT__act_l2__v35 = 0U;
    __Vdlyvset__nn_accelerator__DOT__act_l2__v36 = 0U;
    __Vdlyvset__nn_accelerator__DOT__act_l2__v37 = 0U;
    __Vdlyvset__nn_accelerator__DOT__act_l2__v38 = 0U;
    __Vdlyvset__nn_accelerator__DOT__act_l2__v39 = 0U;
    __Vdlyvset__nn_accelerator__DOT__act_l2__v40 = 0U;
    __Vdlyvset__nn_accelerator__DOT__act_l2__v41 = 0U;
    __Vdlyvset__nn_accelerator__DOT__act_l2__v42 = 0U;
    __Vdlyvset__nn_accelerator__DOT__act_l2__v43 = 0U;
    __Vdlyvset__nn_accelerator__DOT__act_l2__v44 = 0U;
    __Vdlyvset__nn_accelerator__DOT__act_l2__v45 = 0U;
    __Vdlyvset__nn_accelerator__DOT__act_l2__v46 = 0U;
    __Vdlyvset__nn_accelerator__DOT__act_l2__v47 = 0U;
    __Vdlyvset__nn_accelerator__DOT__act_l2__v48 = 0U;
    __Vdlyvset__nn_accelerator__DOT__act_l2__v49 = 0U;
    __Vdlyvset__nn_accelerator__DOT__act_l2__v50 = 0U;
    __Vdlyvset__nn_accelerator__DOT__act_l2__v51 = 0U;
    __Vdlyvset__nn_accelerator__DOT__act_l2__v52 = 0U;
    __Vdlyvset__nn_accelerator__DOT__act_l2__v53 = 0U;
    __Vdlyvset__nn_accelerator__DOT__act_l2__v54 = 0U;
    __Vdlyvset__nn_accelerator__DOT__act_l2__v55 = 0U;
    __Vdlyvset__nn_accelerator__DOT__act_l2__v56 = 0U;
    __Vdlyvset__nn_accelerator__DOT__act_l2__v57 = 0U;
    __Vdlyvset__nn_accelerator__DOT__act_l2__v58 = 0U;
    __Vdlyvset__nn_accelerator__DOT__act_l2__v59 = 0U;
    __Vdlyvset__nn_accelerator__DOT__act_l2__v60 = 0U;
    __Vdlyvset__nn_accelerator__DOT__act_l2__v61 = 0U;
    __Vdlyvset__nn_accelerator__DOT__act_l2__v62 = 0U;
    __Vdlyvset__nn_accelerator__DOT__act_l2__v63 = 0U;
    if (vlTOPp->rst_n) {
        if (vlTOPp->reg_we) {
            if ((1U & (~ ((IData)(vlTOPp->reg_addr) 
                          >> 3U)))) {
                if ((1U & (~ ((IData)(vlTOPp->reg_addr) 
                              >> 2U)))) {
                    if ((2U & (IData)(vlTOPp->reg_addr))) {
                        if ((1U & (IData)(vlTOPp->reg_addr))) {
                            __Vdlyvval__nn_accelerator__DOT__obs_reg__v0 
                                = (0xffU & vlTOPp->reg_wdata);
                            __Vdlyvset__nn_accelerator__DOT__obs_reg__v0 = 1U;
                        } else {
                            __Vdlyvval__nn_accelerator__DOT__obs_reg__v1 
                                = (0xffU & vlTOPp->reg_wdata);
                            __Vdlyvset__nn_accelerator__DOT__obs_reg__v1 = 1U;
                        }
                    } else {
                        if ((1U & (IData)(vlTOPp->reg_addr))) {
                            __Vdlyvval__nn_accelerator__DOT__obs_reg__v2 
                                = (0xffU & vlTOPp->reg_wdata);
                            __Vdlyvset__nn_accelerator__DOT__obs_reg__v2 = 1U;
                        } else {
                            __Vdlyvval__nn_accelerator__DOT__obs_reg__v3 
                                = (0xffU & vlTOPp->reg_wdata);
                            __Vdlyvset__nn_accelerator__DOT__obs_reg__v3 = 1U;
                        }
                    }
                }
            }
        }
    }
    if (vlTOPp->rst_n) {
        if (vlTOPp->nn_accelerator__DOT__pe_clr) {
            __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__63__KET____DOT__u_pe__acc = 0U;
        } else {
            if (vlTOPp->nn_accelerator__DOT__pe_en) {
                __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__63__KET____DOT__u_pe__acc 
                    = (vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__63__KET____DOT__u_pe__acc 
                       + ((0xffff0000U & ((- (IData)(
                                                     (1U 
                                                      & ((IData)(vlTOPp->nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__63__KET____DOT__u_pe__DOT__product) 
                                                         >> 0xfU)))) 
                                          << 0x10U)) 
                          | (IData)(vlTOPp->nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__63__KET____DOT__u_pe__DOT__product)));
            }
        }
    } else {
        __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__63__KET____DOT__u_pe__acc = 0U;
    }
    if (vlTOPp->rst_n) {
        if (vlTOPp->nn_accelerator__DOT__pe_clr) {
            __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__62__KET____DOT__u_pe__acc = 0U;
        } else {
            if (vlTOPp->nn_accelerator__DOT__pe_en) {
                __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__62__KET____DOT__u_pe__acc 
                    = (vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__62__KET____DOT__u_pe__acc 
                       + ((0xffff0000U & ((- (IData)(
                                                     (1U 
                                                      & ((IData)(vlTOPp->nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__62__KET____DOT__u_pe__DOT__product) 
                                                         >> 0xfU)))) 
                                          << 0x10U)) 
                          | (IData)(vlTOPp->nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__62__KET____DOT__u_pe__DOT__product)));
            }
        }
    } else {
        __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__62__KET____DOT__u_pe__acc = 0U;
    }
    if (vlTOPp->rst_n) {
        if (vlTOPp->nn_accelerator__DOT__pe_clr) {
            __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__61__KET____DOT__u_pe__acc = 0U;
        } else {
            if (vlTOPp->nn_accelerator__DOT__pe_en) {
                __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__61__KET____DOT__u_pe__acc 
                    = (vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__61__KET____DOT__u_pe__acc 
                       + ((0xffff0000U & ((- (IData)(
                                                     (1U 
                                                      & ((IData)(vlTOPp->nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__61__KET____DOT__u_pe__DOT__product) 
                                                         >> 0xfU)))) 
                                          << 0x10U)) 
                          | (IData)(vlTOPp->nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__61__KET____DOT__u_pe__DOT__product)));
            }
        }
    } else {
        __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__61__KET____DOT__u_pe__acc = 0U;
    }
    if (vlTOPp->rst_n) {
        if (vlTOPp->nn_accelerator__DOT__pe_clr) {
            __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__60__KET____DOT__u_pe__acc = 0U;
        } else {
            if (vlTOPp->nn_accelerator__DOT__pe_en) {
                __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__60__KET____DOT__u_pe__acc 
                    = (vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__60__KET____DOT__u_pe__acc 
                       + ((0xffff0000U & ((- (IData)(
                                                     (1U 
                                                      & ((IData)(vlTOPp->nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__60__KET____DOT__u_pe__DOT__product) 
                                                         >> 0xfU)))) 
                                          << 0x10U)) 
                          | (IData)(vlTOPp->nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__60__KET____DOT__u_pe__DOT__product)));
            }
        }
    } else {
        __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__60__KET____DOT__u_pe__acc = 0U;
    }
    if (vlTOPp->rst_n) {
        if (vlTOPp->nn_accelerator__DOT__pe_clr) {
            __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__59__KET____DOT__u_pe__acc = 0U;
        } else {
            if (vlTOPp->nn_accelerator__DOT__pe_en) {
                __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__59__KET____DOT__u_pe__acc 
                    = (vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__59__KET____DOT__u_pe__acc 
                       + ((0xffff0000U & ((- (IData)(
                                                     (1U 
                                                      & ((IData)(vlTOPp->nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__59__KET____DOT__u_pe__DOT__product) 
                                                         >> 0xfU)))) 
                                          << 0x10U)) 
                          | (IData)(vlTOPp->nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__59__KET____DOT__u_pe__DOT__product)));
            }
        }
    } else {
        __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__59__KET____DOT__u_pe__acc = 0U;
    }
    if (vlTOPp->rst_n) {
        if (vlTOPp->nn_accelerator__DOT__pe_clr) {
            __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__58__KET____DOT__u_pe__acc = 0U;
        } else {
            if (vlTOPp->nn_accelerator__DOT__pe_en) {
                __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__58__KET____DOT__u_pe__acc 
                    = (vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__58__KET____DOT__u_pe__acc 
                       + ((0xffff0000U & ((- (IData)(
                                                     (1U 
                                                      & ((IData)(vlTOPp->nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__58__KET____DOT__u_pe__DOT__product) 
                                                         >> 0xfU)))) 
                                          << 0x10U)) 
                          | (IData)(vlTOPp->nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__58__KET____DOT__u_pe__DOT__product)));
            }
        }
    } else {
        __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__58__KET____DOT__u_pe__acc = 0U;
    }
    if (vlTOPp->rst_n) {
        if (vlTOPp->nn_accelerator__DOT__pe_clr) {
            __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__57__KET____DOT__u_pe__acc = 0U;
        } else {
            if (vlTOPp->nn_accelerator__DOT__pe_en) {
                __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__57__KET____DOT__u_pe__acc 
                    = (vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__57__KET____DOT__u_pe__acc 
                       + ((0xffff0000U & ((- (IData)(
                                                     (1U 
                                                      & ((IData)(vlTOPp->nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__57__KET____DOT__u_pe__DOT__product) 
                                                         >> 0xfU)))) 
                                          << 0x10U)) 
                          | (IData)(vlTOPp->nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__57__KET____DOT__u_pe__DOT__product)));
            }
        }
    } else {
        __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__57__KET____DOT__u_pe__acc = 0U;
    }
    if (vlTOPp->rst_n) {
        if (vlTOPp->nn_accelerator__DOT__pe_clr) {
            __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__56__KET____DOT__u_pe__acc = 0U;
        } else {
            if (vlTOPp->nn_accelerator__DOT__pe_en) {
                __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__56__KET____DOT__u_pe__acc 
                    = (vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__56__KET____DOT__u_pe__acc 
                       + ((0xffff0000U & ((- (IData)(
                                                     (1U 
                                                      & ((IData)(vlTOPp->nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__56__KET____DOT__u_pe__DOT__product) 
                                                         >> 0xfU)))) 
                                          << 0x10U)) 
                          | (IData)(vlTOPp->nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__56__KET____DOT__u_pe__DOT__product)));
            }
        }
    } else {
        __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__56__KET____DOT__u_pe__acc = 0U;
    }
    if (vlTOPp->rst_n) {
        if (vlTOPp->nn_accelerator__DOT__pe_clr) {
            __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__55__KET____DOT__u_pe__acc = 0U;
        } else {
            if (vlTOPp->nn_accelerator__DOT__pe_en) {
                __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__55__KET____DOT__u_pe__acc 
                    = (vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__55__KET____DOT__u_pe__acc 
                       + ((0xffff0000U & ((- (IData)(
                                                     (1U 
                                                      & ((IData)(vlTOPp->nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__55__KET____DOT__u_pe__DOT__product) 
                                                         >> 0xfU)))) 
                                          << 0x10U)) 
                          | (IData)(vlTOPp->nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__55__KET____DOT__u_pe__DOT__product)));
            }
        }
    } else {
        __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__55__KET____DOT__u_pe__acc = 0U;
    }
    if (vlTOPp->rst_n) {
        if (vlTOPp->nn_accelerator__DOT__pe_clr) {
            __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__54__KET____DOT__u_pe__acc = 0U;
        } else {
            if (vlTOPp->nn_accelerator__DOT__pe_en) {
                __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__54__KET____DOT__u_pe__acc 
                    = (vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__54__KET____DOT__u_pe__acc 
                       + ((0xffff0000U & ((- (IData)(
                                                     (1U 
                                                      & ((IData)(vlTOPp->nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__54__KET____DOT__u_pe__DOT__product) 
                                                         >> 0xfU)))) 
                                          << 0x10U)) 
                          | (IData)(vlTOPp->nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__54__KET____DOT__u_pe__DOT__product)));
            }
        }
    } else {
        __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__54__KET____DOT__u_pe__acc = 0U;
    }
    if (vlTOPp->rst_n) {
        if (vlTOPp->nn_accelerator__DOT__pe_clr) {
            __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__53__KET____DOT__u_pe__acc = 0U;
        } else {
            if (vlTOPp->nn_accelerator__DOT__pe_en) {
                __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__53__KET____DOT__u_pe__acc 
                    = (vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__53__KET____DOT__u_pe__acc 
                       + ((0xffff0000U & ((- (IData)(
                                                     (1U 
                                                      & ((IData)(vlTOPp->nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__53__KET____DOT__u_pe__DOT__product) 
                                                         >> 0xfU)))) 
                                          << 0x10U)) 
                          | (IData)(vlTOPp->nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__53__KET____DOT__u_pe__DOT__product)));
            }
        }
    } else {
        __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__53__KET____DOT__u_pe__acc = 0U;
    }
    if (vlTOPp->rst_n) {
        if (vlTOPp->nn_accelerator__DOT__pe_clr) {
            __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__52__KET____DOT__u_pe__acc = 0U;
        } else {
            if (vlTOPp->nn_accelerator__DOT__pe_en) {
                __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__52__KET____DOT__u_pe__acc 
                    = (vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__52__KET____DOT__u_pe__acc 
                       + ((0xffff0000U & ((- (IData)(
                                                     (1U 
                                                      & ((IData)(vlTOPp->nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__52__KET____DOT__u_pe__DOT__product) 
                                                         >> 0xfU)))) 
                                          << 0x10U)) 
                          | (IData)(vlTOPp->nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__52__KET____DOT__u_pe__DOT__product)));
            }
        }
    } else {
        __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__52__KET____DOT__u_pe__acc = 0U;
    }
    if (vlTOPp->rst_n) {
        if (vlTOPp->nn_accelerator__DOT__pe_clr) {
            __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__51__KET____DOT__u_pe__acc = 0U;
        } else {
            if (vlTOPp->nn_accelerator__DOT__pe_en) {
                __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__51__KET____DOT__u_pe__acc 
                    = (vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__51__KET____DOT__u_pe__acc 
                       + ((0xffff0000U & ((- (IData)(
                                                     (1U 
                                                      & ((IData)(vlTOPp->nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__51__KET____DOT__u_pe__DOT__product) 
                                                         >> 0xfU)))) 
                                          << 0x10U)) 
                          | (IData)(vlTOPp->nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__51__KET____DOT__u_pe__DOT__product)));
            }
        }
    } else {
        __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__51__KET____DOT__u_pe__acc = 0U;
    }
    if (vlTOPp->rst_n) {
        if (vlTOPp->nn_accelerator__DOT__pe_clr) {
            __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__50__KET____DOT__u_pe__acc = 0U;
        } else {
            if (vlTOPp->nn_accelerator__DOT__pe_en) {
                __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__50__KET____DOT__u_pe__acc 
                    = (vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__50__KET____DOT__u_pe__acc 
                       + ((0xffff0000U & ((- (IData)(
                                                     (1U 
                                                      & ((IData)(vlTOPp->nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__50__KET____DOT__u_pe__DOT__product) 
                                                         >> 0xfU)))) 
                                          << 0x10U)) 
                          | (IData)(vlTOPp->nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__50__KET____DOT__u_pe__DOT__product)));
            }
        }
    } else {
        __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__50__KET____DOT__u_pe__acc = 0U;
    }
    if (vlTOPp->rst_n) {
        if (vlTOPp->nn_accelerator__DOT__pe_clr) {
            __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__49__KET____DOT__u_pe__acc = 0U;
        } else {
            if (vlTOPp->nn_accelerator__DOT__pe_en) {
                __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__49__KET____DOT__u_pe__acc 
                    = (vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__49__KET____DOT__u_pe__acc 
                       + ((0xffff0000U & ((- (IData)(
                                                     (1U 
                                                      & ((IData)(vlTOPp->nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__49__KET____DOT__u_pe__DOT__product) 
                                                         >> 0xfU)))) 
                                          << 0x10U)) 
                          | (IData)(vlTOPp->nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__49__KET____DOT__u_pe__DOT__product)));
            }
        }
    } else {
        __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__49__KET____DOT__u_pe__acc = 0U;
    }
    if (vlTOPp->rst_n) {
        if (vlTOPp->nn_accelerator__DOT__pe_clr) {
            __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__48__KET____DOT__u_pe__acc = 0U;
        } else {
            if (vlTOPp->nn_accelerator__DOT__pe_en) {
                __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__48__KET____DOT__u_pe__acc 
                    = (vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__48__KET____DOT__u_pe__acc 
                       + ((0xffff0000U & ((- (IData)(
                                                     (1U 
                                                      & ((IData)(vlTOPp->nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__48__KET____DOT__u_pe__DOT__product) 
                                                         >> 0xfU)))) 
                                          << 0x10U)) 
                          | (IData)(vlTOPp->nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__48__KET____DOT__u_pe__DOT__product)));
            }
        }
    } else {
        __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__48__KET____DOT__u_pe__acc = 0U;
    }
    if (vlTOPp->rst_n) {
        if (vlTOPp->nn_accelerator__DOT__pe_clr) {
            __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__47__KET____DOT__u_pe__acc = 0U;
        } else {
            if (vlTOPp->nn_accelerator__DOT__pe_en) {
                __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__47__KET____DOT__u_pe__acc 
                    = (vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__47__KET____DOT__u_pe__acc 
                       + ((0xffff0000U & ((- (IData)(
                                                     (1U 
                                                      & ((IData)(vlTOPp->nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__47__KET____DOT__u_pe__DOT__product) 
                                                         >> 0xfU)))) 
                                          << 0x10U)) 
                          | (IData)(vlTOPp->nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__47__KET____DOT__u_pe__DOT__product)));
            }
        }
    } else {
        __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__47__KET____DOT__u_pe__acc = 0U;
    }
    if (vlTOPp->rst_n) {
        if (vlTOPp->nn_accelerator__DOT__pe_clr) {
            __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__46__KET____DOT__u_pe__acc = 0U;
        } else {
            if (vlTOPp->nn_accelerator__DOT__pe_en) {
                __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__46__KET____DOT__u_pe__acc 
                    = (vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__46__KET____DOT__u_pe__acc 
                       + ((0xffff0000U & ((- (IData)(
                                                     (1U 
                                                      & ((IData)(vlTOPp->nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__46__KET____DOT__u_pe__DOT__product) 
                                                         >> 0xfU)))) 
                                          << 0x10U)) 
                          | (IData)(vlTOPp->nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__46__KET____DOT__u_pe__DOT__product)));
            }
        }
    } else {
        __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__46__KET____DOT__u_pe__acc = 0U;
    }
    if (vlTOPp->rst_n) {
        if (vlTOPp->nn_accelerator__DOT__pe_clr) {
            __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__45__KET____DOT__u_pe__acc = 0U;
        } else {
            if (vlTOPp->nn_accelerator__DOT__pe_en) {
                __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__45__KET____DOT__u_pe__acc 
                    = (vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__45__KET____DOT__u_pe__acc 
                       + ((0xffff0000U & ((- (IData)(
                                                     (1U 
                                                      & ((IData)(vlTOPp->nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__45__KET____DOT__u_pe__DOT__product) 
                                                         >> 0xfU)))) 
                                          << 0x10U)) 
                          | (IData)(vlTOPp->nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__45__KET____DOT__u_pe__DOT__product)));
            }
        }
    } else {
        __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__45__KET____DOT__u_pe__acc = 0U;
    }
    if (vlTOPp->rst_n) {
        if (vlTOPp->nn_accelerator__DOT__pe_clr) {
            __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__44__KET____DOT__u_pe__acc = 0U;
        } else {
            if (vlTOPp->nn_accelerator__DOT__pe_en) {
                __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__44__KET____DOT__u_pe__acc 
                    = (vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__44__KET____DOT__u_pe__acc 
                       + ((0xffff0000U & ((- (IData)(
                                                     (1U 
                                                      & ((IData)(vlTOPp->nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__44__KET____DOT__u_pe__DOT__product) 
                                                         >> 0xfU)))) 
                                          << 0x10U)) 
                          | (IData)(vlTOPp->nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__44__KET____DOT__u_pe__DOT__product)));
            }
        }
    } else {
        __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__44__KET____DOT__u_pe__acc = 0U;
    }
    if (vlTOPp->rst_n) {
        if (vlTOPp->nn_accelerator__DOT__pe_clr) {
            __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__43__KET____DOT__u_pe__acc = 0U;
        } else {
            if (vlTOPp->nn_accelerator__DOT__pe_en) {
                __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__43__KET____DOT__u_pe__acc 
                    = (vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__43__KET____DOT__u_pe__acc 
                       + ((0xffff0000U & ((- (IData)(
                                                     (1U 
                                                      & ((IData)(vlTOPp->nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__43__KET____DOT__u_pe__DOT__product) 
                                                         >> 0xfU)))) 
                                          << 0x10U)) 
                          | (IData)(vlTOPp->nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__43__KET____DOT__u_pe__DOT__product)));
            }
        }
    } else {
        __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__43__KET____DOT__u_pe__acc = 0U;
    }
    if (vlTOPp->rst_n) {
        if (vlTOPp->nn_accelerator__DOT__pe_clr) {
            __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__42__KET____DOT__u_pe__acc = 0U;
        } else {
            if (vlTOPp->nn_accelerator__DOT__pe_en) {
                __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__42__KET____DOT__u_pe__acc 
                    = (vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__42__KET____DOT__u_pe__acc 
                       + ((0xffff0000U & ((- (IData)(
                                                     (1U 
                                                      & ((IData)(vlTOPp->nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__42__KET____DOT__u_pe__DOT__product) 
                                                         >> 0xfU)))) 
                                          << 0x10U)) 
                          | (IData)(vlTOPp->nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__42__KET____DOT__u_pe__DOT__product)));
            }
        }
    } else {
        __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__42__KET____DOT__u_pe__acc = 0U;
    }
    if (vlTOPp->rst_n) {
        if (vlTOPp->nn_accelerator__DOT__pe_clr) {
            __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__41__KET____DOT__u_pe__acc = 0U;
        } else {
            if (vlTOPp->nn_accelerator__DOT__pe_en) {
                __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__41__KET____DOT__u_pe__acc 
                    = (vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__41__KET____DOT__u_pe__acc 
                       + ((0xffff0000U & ((- (IData)(
                                                     (1U 
                                                      & ((IData)(vlTOPp->nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__41__KET____DOT__u_pe__DOT__product) 
                                                         >> 0xfU)))) 
                                          << 0x10U)) 
                          | (IData)(vlTOPp->nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__41__KET____DOT__u_pe__DOT__product)));
            }
        }
    } else {
        __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__41__KET____DOT__u_pe__acc = 0U;
    }
    if (vlTOPp->rst_n) {
        if (vlTOPp->nn_accelerator__DOT__pe_clr) {
            __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__40__KET____DOT__u_pe__acc = 0U;
        } else {
            if (vlTOPp->nn_accelerator__DOT__pe_en) {
                __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__40__KET____DOT__u_pe__acc 
                    = (vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__40__KET____DOT__u_pe__acc 
                       + ((0xffff0000U & ((- (IData)(
                                                     (1U 
                                                      & ((IData)(vlTOPp->nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__40__KET____DOT__u_pe__DOT__product) 
                                                         >> 0xfU)))) 
                                          << 0x10U)) 
                          | (IData)(vlTOPp->nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__40__KET____DOT__u_pe__DOT__product)));
            }
        }
    } else {
        __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__40__KET____DOT__u_pe__acc = 0U;
    }
    if (vlTOPp->rst_n) {
        if (vlTOPp->nn_accelerator__DOT__pe_clr) {
            __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__39__KET____DOT__u_pe__acc = 0U;
        } else {
            if (vlTOPp->nn_accelerator__DOT__pe_en) {
                __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__39__KET____DOT__u_pe__acc 
                    = (vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__39__KET____DOT__u_pe__acc 
                       + ((0xffff0000U & ((- (IData)(
                                                     (1U 
                                                      & ((IData)(vlTOPp->nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__39__KET____DOT__u_pe__DOT__product) 
                                                         >> 0xfU)))) 
                                          << 0x10U)) 
                          | (IData)(vlTOPp->nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__39__KET____DOT__u_pe__DOT__product)));
            }
        }
    } else {
        __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__39__KET____DOT__u_pe__acc = 0U;
    }
    if (vlTOPp->rst_n) {
        if (vlTOPp->nn_accelerator__DOT__pe_clr) {
            __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__38__KET____DOT__u_pe__acc = 0U;
        } else {
            if (vlTOPp->nn_accelerator__DOT__pe_en) {
                __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__38__KET____DOT__u_pe__acc 
                    = (vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__38__KET____DOT__u_pe__acc 
                       + ((0xffff0000U & ((- (IData)(
                                                     (1U 
                                                      & ((IData)(vlTOPp->nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__38__KET____DOT__u_pe__DOT__product) 
                                                         >> 0xfU)))) 
                                          << 0x10U)) 
                          | (IData)(vlTOPp->nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__38__KET____DOT__u_pe__DOT__product)));
            }
        }
    } else {
        __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__38__KET____DOT__u_pe__acc = 0U;
    }
    if (vlTOPp->rst_n) {
        if (vlTOPp->nn_accelerator__DOT__pe_clr) {
            __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__37__KET____DOT__u_pe__acc = 0U;
        } else {
            if (vlTOPp->nn_accelerator__DOT__pe_en) {
                __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__37__KET____DOT__u_pe__acc 
                    = (vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__37__KET____DOT__u_pe__acc 
                       + ((0xffff0000U & ((- (IData)(
                                                     (1U 
                                                      & ((IData)(vlTOPp->nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__37__KET____DOT__u_pe__DOT__product) 
                                                         >> 0xfU)))) 
                                          << 0x10U)) 
                          | (IData)(vlTOPp->nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__37__KET____DOT__u_pe__DOT__product)));
            }
        }
    } else {
        __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__37__KET____DOT__u_pe__acc = 0U;
    }
    if (vlTOPp->rst_n) {
        if (vlTOPp->nn_accelerator__DOT__pe_clr) {
            __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__36__KET____DOT__u_pe__acc = 0U;
        } else {
            if (vlTOPp->nn_accelerator__DOT__pe_en) {
                __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__36__KET____DOT__u_pe__acc 
                    = (vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__36__KET____DOT__u_pe__acc 
                       + ((0xffff0000U & ((- (IData)(
                                                     (1U 
                                                      & ((IData)(vlTOPp->nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__36__KET____DOT__u_pe__DOT__product) 
                                                         >> 0xfU)))) 
                                          << 0x10U)) 
                          | (IData)(vlTOPp->nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__36__KET____DOT__u_pe__DOT__product)));
            }
        }
    } else {
        __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__36__KET____DOT__u_pe__acc = 0U;
    }
    if (vlTOPp->rst_n) {
        if (vlTOPp->nn_accelerator__DOT__pe_clr) {
            __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__35__KET____DOT__u_pe__acc = 0U;
        } else {
            if (vlTOPp->nn_accelerator__DOT__pe_en) {
                __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__35__KET____DOT__u_pe__acc 
                    = (vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__35__KET____DOT__u_pe__acc 
                       + ((0xffff0000U & ((- (IData)(
                                                     (1U 
                                                      & ((IData)(vlTOPp->nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__35__KET____DOT__u_pe__DOT__product) 
                                                         >> 0xfU)))) 
                                          << 0x10U)) 
                          | (IData)(vlTOPp->nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__35__KET____DOT__u_pe__DOT__product)));
            }
        }
    } else {
        __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__35__KET____DOT__u_pe__acc = 0U;
    }
    if (vlTOPp->rst_n) {
        if (vlTOPp->nn_accelerator__DOT__pe_clr) {
            __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__34__KET____DOT__u_pe__acc = 0U;
        } else {
            if (vlTOPp->nn_accelerator__DOT__pe_en) {
                __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__34__KET____DOT__u_pe__acc 
                    = (vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__34__KET____DOT__u_pe__acc 
                       + ((0xffff0000U & ((- (IData)(
                                                     (1U 
                                                      & ((IData)(vlTOPp->nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__34__KET____DOT__u_pe__DOT__product) 
                                                         >> 0xfU)))) 
                                          << 0x10U)) 
                          | (IData)(vlTOPp->nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__34__KET____DOT__u_pe__DOT__product)));
            }
        }
    } else {
        __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__34__KET____DOT__u_pe__acc = 0U;
    }
    if (vlTOPp->rst_n) {
        if (vlTOPp->nn_accelerator__DOT__pe_clr) {
            __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__33__KET____DOT__u_pe__acc = 0U;
        } else {
            if (vlTOPp->nn_accelerator__DOT__pe_en) {
                __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__33__KET____DOT__u_pe__acc 
                    = (vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__33__KET____DOT__u_pe__acc 
                       + ((0xffff0000U & ((- (IData)(
                                                     (1U 
                                                      & ((IData)(vlTOPp->nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__33__KET____DOT__u_pe__DOT__product) 
                                                         >> 0xfU)))) 
                                          << 0x10U)) 
                          | (IData)(vlTOPp->nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__33__KET____DOT__u_pe__DOT__product)));
            }
        }
    } else {
        __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__33__KET____DOT__u_pe__acc = 0U;
    }
    if (vlTOPp->rst_n) {
        if (vlTOPp->nn_accelerator__DOT__pe_clr) {
            __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__32__KET____DOT__u_pe__acc = 0U;
        } else {
            if (vlTOPp->nn_accelerator__DOT__pe_en) {
                __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__32__KET____DOT__u_pe__acc 
                    = (vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__32__KET____DOT__u_pe__acc 
                       + ((0xffff0000U & ((- (IData)(
                                                     (1U 
                                                      & ((IData)(vlTOPp->nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__32__KET____DOT__u_pe__DOT__product) 
                                                         >> 0xfU)))) 
                                          << 0x10U)) 
                          | (IData)(vlTOPp->nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__32__KET____DOT__u_pe__DOT__product)));
            }
        }
    } else {
        __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__32__KET____DOT__u_pe__acc = 0U;
    }
    if (vlTOPp->rst_n) {
        if (vlTOPp->nn_accelerator__DOT__pe_clr) {
            __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__31__KET____DOT__u_pe__acc = 0U;
        } else {
            if (vlTOPp->nn_accelerator__DOT__pe_en) {
                __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__31__KET____DOT__u_pe__acc 
                    = (vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__31__KET____DOT__u_pe__acc 
                       + ((0xffff0000U & ((- (IData)(
                                                     (1U 
                                                      & ((IData)(vlTOPp->nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__31__KET____DOT__u_pe__DOT__product) 
                                                         >> 0xfU)))) 
                                          << 0x10U)) 
                          | (IData)(vlTOPp->nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__31__KET____DOT__u_pe__DOT__product)));
            }
        }
    } else {
        __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__31__KET____DOT__u_pe__acc = 0U;
    }
    if (vlTOPp->rst_n) {
        if (vlTOPp->nn_accelerator__DOT__pe_clr) {
            __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__30__KET____DOT__u_pe__acc = 0U;
        } else {
            if (vlTOPp->nn_accelerator__DOT__pe_en) {
                __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__30__KET____DOT__u_pe__acc 
                    = (vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__30__KET____DOT__u_pe__acc 
                       + ((0xffff0000U & ((- (IData)(
                                                     (1U 
                                                      & ((IData)(vlTOPp->nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__30__KET____DOT__u_pe__DOT__product) 
                                                         >> 0xfU)))) 
                                          << 0x10U)) 
                          | (IData)(vlTOPp->nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__30__KET____DOT__u_pe__DOT__product)));
            }
        }
    } else {
        __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__30__KET____DOT__u_pe__acc = 0U;
    }
    if (vlTOPp->rst_n) {
        if (vlTOPp->nn_accelerator__DOT__pe_clr) {
            __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__29__KET____DOT__u_pe__acc = 0U;
        } else {
            if (vlTOPp->nn_accelerator__DOT__pe_en) {
                __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__29__KET____DOT__u_pe__acc 
                    = (vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__29__KET____DOT__u_pe__acc 
                       + ((0xffff0000U & ((- (IData)(
                                                     (1U 
                                                      & ((IData)(vlTOPp->nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__29__KET____DOT__u_pe__DOT__product) 
                                                         >> 0xfU)))) 
                                          << 0x10U)) 
                          | (IData)(vlTOPp->nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__29__KET____DOT__u_pe__DOT__product)));
            }
        }
    } else {
        __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__29__KET____DOT__u_pe__acc = 0U;
    }
    if (vlTOPp->rst_n) {
        if (vlTOPp->nn_accelerator__DOT__pe_clr) {
            __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__28__KET____DOT__u_pe__acc = 0U;
        } else {
            if (vlTOPp->nn_accelerator__DOT__pe_en) {
                __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__28__KET____DOT__u_pe__acc 
                    = (vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__28__KET____DOT__u_pe__acc 
                       + ((0xffff0000U & ((- (IData)(
                                                     (1U 
                                                      & ((IData)(vlTOPp->nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__28__KET____DOT__u_pe__DOT__product) 
                                                         >> 0xfU)))) 
                                          << 0x10U)) 
                          | (IData)(vlTOPp->nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__28__KET____DOT__u_pe__DOT__product)));
            }
        }
    } else {
        __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__28__KET____DOT__u_pe__acc = 0U;
    }
    if (vlTOPp->rst_n) {
        if (vlTOPp->nn_accelerator__DOT__pe_clr) {
            __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__27__KET____DOT__u_pe__acc = 0U;
        } else {
            if (vlTOPp->nn_accelerator__DOT__pe_en) {
                __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__27__KET____DOT__u_pe__acc 
                    = (vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__27__KET____DOT__u_pe__acc 
                       + ((0xffff0000U & ((- (IData)(
                                                     (1U 
                                                      & ((IData)(vlTOPp->nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__27__KET____DOT__u_pe__DOT__product) 
                                                         >> 0xfU)))) 
                                          << 0x10U)) 
                          | (IData)(vlTOPp->nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__27__KET____DOT__u_pe__DOT__product)));
            }
        }
    } else {
        __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__27__KET____DOT__u_pe__acc = 0U;
    }
    if (vlTOPp->rst_n) {
        if (vlTOPp->nn_accelerator__DOT__pe_clr) {
            __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__26__KET____DOT__u_pe__acc = 0U;
        } else {
            if (vlTOPp->nn_accelerator__DOT__pe_en) {
                __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__26__KET____DOT__u_pe__acc 
                    = (vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__26__KET____DOT__u_pe__acc 
                       + ((0xffff0000U & ((- (IData)(
                                                     (1U 
                                                      & ((IData)(vlTOPp->nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__26__KET____DOT__u_pe__DOT__product) 
                                                         >> 0xfU)))) 
                                          << 0x10U)) 
                          | (IData)(vlTOPp->nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__26__KET____DOT__u_pe__DOT__product)));
            }
        }
    } else {
        __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__26__KET____DOT__u_pe__acc = 0U;
    }
    if (vlTOPp->rst_n) {
        if (vlTOPp->nn_accelerator__DOT__pe_clr) {
            __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__25__KET____DOT__u_pe__acc = 0U;
        } else {
            if (vlTOPp->nn_accelerator__DOT__pe_en) {
                __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__25__KET____DOT__u_pe__acc 
                    = (vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__25__KET____DOT__u_pe__acc 
                       + ((0xffff0000U & ((- (IData)(
                                                     (1U 
                                                      & ((IData)(vlTOPp->nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__25__KET____DOT__u_pe__DOT__product) 
                                                         >> 0xfU)))) 
                                          << 0x10U)) 
                          | (IData)(vlTOPp->nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__25__KET____DOT__u_pe__DOT__product)));
            }
        }
    } else {
        __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__25__KET____DOT__u_pe__acc = 0U;
    }
    if (vlTOPp->rst_n) {
        if (vlTOPp->nn_accelerator__DOT__pe_clr) {
            __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__24__KET____DOT__u_pe__acc = 0U;
        } else {
            if (vlTOPp->nn_accelerator__DOT__pe_en) {
                __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__24__KET____DOT__u_pe__acc 
                    = (vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__24__KET____DOT__u_pe__acc 
                       + ((0xffff0000U & ((- (IData)(
                                                     (1U 
                                                      & ((IData)(vlTOPp->nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__24__KET____DOT__u_pe__DOT__product) 
                                                         >> 0xfU)))) 
                                          << 0x10U)) 
                          | (IData)(vlTOPp->nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__24__KET____DOT__u_pe__DOT__product)));
            }
        }
    } else {
        __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__24__KET____DOT__u_pe__acc = 0U;
    }
    if (vlTOPp->rst_n) {
        if (vlTOPp->nn_accelerator__DOT__pe_clr) {
            __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__23__KET____DOT__u_pe__acc = 0U;
        } else {
            if (vlTOPp->nn_accelerator__DOT__pe_en) {
                __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__23__KET____DOT__u_pe__acc 
                    = (vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__23__KET____DOT__u_pe__acc 
                       + ((0xffff0000U & ((- (IData)(
                                                     (1U 
                                                      & ((IData)(vlTOPp->nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__23__KET____DOT__u_pe__DOT__product) 
                                                         >> 0xfU)))) 
                                          << 0x10U)) 
                          | (IData)(vlTOPp->nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__23__KET____DOT__u_pe__DOT__product)));
            }
        }
    } else {
        __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__23__KET____DOT__u_pe__acc = 0U;
    }
    if (vlTOPp->rst_n) {
        if (vlTOPp->nn_accelerator__DOT__pe_clr) {
            __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__22__KET____DOT__u_pe__acc = 0U;
        } else {
            if (vlTOPp->nn_accelerator__DOT__pe_en) {
                __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__22__KET____DOT__u_pe__acc 
                    = (vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__22__KET____DOT__u_pe__acc 
                       + ((0xffff0000U & ((- (IData)(
                                                     (1U 
                                                      & ((IData)(vlTOPp->nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__22__KET____DOT__u_pe__DOT__product) 
                                                         >> 0xfU)))) 
                                          << 0x10U)) 
                          | (IData)(vlTOPp->nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__22__KET____DOT__u_pe__DOT__product)));
            }
        }
    } else {
        __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__22__KET____DOT__u_pe__acc = 0U;
    }
    if (vlTOPp->rst_n) {
        if (vlTOPp->nn_accelerator__DOT__pe_clr) {
            __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__21__KET____DOT__u_pe__acc = 0U;
        } else {
            if (vlTOPp->nn_accelerator__DOT__pe_en) {
                __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__21__KET____DOT__u_pe__acc 
                    = (vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__21__KET____DOT__u_pe__acc 
                       + ((0xffff0000U & ((- (IData)(
                                                     (1U 
                                                      & ((IData)(vlTOPp->nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__21__KET____DOT__u_pe__DOT__product) 
                                                         >> 0xfU)))) 
                                          << 0x10U)) 
                          | (IData)(vlTOPp->nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__21__KET____DOT__u_pe__DOT__product)));
            }
        }
    } else {
        __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__21__KET____DOT__u_pe__acc = 0U;
    }
    if (vlTOPp->rst_n) {
        if (vlTOPp->nn_accelerator__DOT__pe_clr) {
            __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__20__KET____DOT__u_pe__acc = 0U;
        } else {
            if (vlTOPp->nn_accelerator__DOT__pe_en) {
                __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__20__KET____DOT__u_pe__acc 
                    = (vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__20__KET____DOT__u_pe__acc 
                       + ((0xffff0000U & ((- (IData)(
                                                     (1U 
                                                      & ((IData)(vlTOPp->nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__20__KET____DOT__u_pe__DOT__product) 
                                                         >> 0xfU)))) 
                                          << 0x10U)) 
                          | (IData)(vlTOPp->nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__20__KET____DOT__u_pe__DOT__product)));
            }
        }
    } else {
        __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__20__KET____DOT__u_pe__acc = 0U;
    }
    if (vlTOPp->rst_n) {
        if (vlTOPp->nn_accelerator__DOT__pe_clr) {
            __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__19__KET____DOT__u_pe__acc = 0U;
        } else {
            if (vlTOPp->nn_accelerator__DOT__pe_en) {
                __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__19__KET____DOT__u_pe__acc 
                    = (vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__19__KET____DOT__u_pe__acc 
                       + ((0xffff0000U & ((- (IData)(
                                                     (1U 
                                                      & ((IData)(vlTOPp->nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__19__KET____DOT__u_pe__DOT__product) 
                                                         >> 0xfU)))) 
                                          << 0x10U)) 
                          | (IData)(vlTOPp->nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__19__KET____DOT__u_pe__DOT__product)));
            }
        }
    } else {
        __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__19__KET____DOT__u_pe__acc = 0U;
    }
    if (vlTOPp->rst_n) {
        if (vlTOPp->nn_accelerator__DOT__pe_clr) {
            __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__18__KET____DOT__u_pe__acc = 0U;
        } else {
            if (vlTOPp->nn_accelerator__DOT__pe_en) {
                __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__18__KET____DOT__u_pe__acc 
                    = (vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__18__KET____DOT__u_pe__acc 
                       + ((0xffff0000U & ((- (IData)(
                                                     (1U 
                                                      & ((IData)(vlTOPp->nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__18__KET____DOT__u_pe__DOT__product) 
                                                         >> 0xfU)))) 
                                          << 0x10U)) 
                          | (IData)(vlTOPp->nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__18__KET____DOT__u_pe__DOT__product)));
            }
        }
    } else {
        __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__18__KET____DOT__u_pe__acc = 0U;
    }
    if (vlTOPp->rst_n) {
        if (vlTOPp->nn_accelerator__DOT__pe_clr) {
            __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__17__KET____DOT__u_pe__acc = 0U;
        } else {
            if (vlTOPp->nn_accelerator__DOT__pe_en) {
                __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__17__KET____DOT__u_pe__acc 
                    = (vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__17__KET____DOT__u_pe__acc 
                       + ((0xffff0000U & ((- (IData)(
                                                     (1U 
                                                      & ((IData)(vlTOPp->nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__17__KET____DOT__u_pe__DOT__product) 
                                                         >> 0xfU)))) 
                                          << 0x10U)) 
                          | (IData)(vlTOPp->nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__17__KET____DOT__u_pe__DOT__product)));
            }
        }
    } else {
        __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__17__KET____DOT__u_pe__acc = 0U;
    }
    if (vlTOPp->rst_n) {
        if (vlTOPp->nn_accelerator__DOT__pe_clr) {
            __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__16__KET____DOT__u_pe__acc = 0U;
        } else {
            if (vlTOPp->nn_accelerator__DOT__pe_en) {
                __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__16__KET____DOT__u_pe__acc 
                    = (vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__16__KET____DOT__u_pe__acc 
                       + ((0xffff0000U & ((- (IData)(
                                                     (1U 
                                                      & ((IData)(vlTOPp->nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__16__KET____DOT__u_pe__DOT__product) 
                                                         >> 0xfU)))) 
                                          << 0x10U)) 
                          | (IData)(vlTOPp->nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__16__KET____DOT__u_pe__DOT__product)));
            }
        }
    } else {
        __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__16__KET____DOT__u_pe__acc = 0U;
    }
    if (vlTOPp->rst_n) {
        if (vlTOPp->nn_accelerator__DOT__pe_clr) {
            __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__15__KET____DOT__u_pe__acc = 0U;
        } else {
            if (vlTOPp->nn_accelerator__DOT__pe_en) {
                __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__15__KET____DOT__u_pe__acc 
                    = (vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__15__KET____DOT__u_pe__acc 
                       + ((0xffff0000U & ((- (IData)(
                                                     (1U 
                                                      & ((IData)(vlTOPp->nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__15__KET____DOT__u_pe__DOT__product) 
                                                         >> 0xfU)))) 
                                          << 0x10U)) 
                          | (IData)(vlTOPp->nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__15__KET____DOT__u_pe__DOT__product)));
            }
        }
    } else {
        __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__15__KET____DOT__u_pe__acc = 0U;
    }
    if (vlTOPp->rst_n) {
        if (vlTOPp->nn_accelerator__DOT__pe_clr) {
            __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__14__KET____DOT__u_pe__acc = 0U;
        } else {
            if (vlTOPp->nn_accelerator__DOT__pe_en) {
                __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__14__KET____DOT__u_pe__acc 
                    = (vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__14__KET____DOT__u_pe__acc 
                       + ((0xffff0000U & ((- (IData)(
                                                     (1U 
                                                      & ((IData)(vlTOPp->nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__14__KET____DOT__u_pe__DOT__product) 
                                                         >> 0xfU)))) 
                                          << 0x10U)) 
                          | (IData)(vlTOPp->nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__14__KET____DOT__u_pe__DOT__product)));
            }
        }
    } else {
        __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__14__KET____DOT__u_pe__acc = 0U;
    }
    if (vlTOPp->rst_n) {
        if (vlTOPp->nn_accelerator__DOT__pe_clr) {
            __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__13__KET____DOT__u_pe__acc = 0U;
        } else {
            if (vlTOPp->nn_accelerator__DOT__pe_en) {
                __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__13__KET____DOT__u_pe__acc 
                    = (vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__13__KET____DOT__u_pe__acc 
                       + ((0xffff0000U & ((- (IData)(
                                                     (1U 
                                                      & ((IData)(vlTOPp->nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__13__KET____DOT__u_pe__DOT__product) 
                                                         >> 0xfU)))) 
                                          << 0x10U)) 
                          | (IData)(vlTOPp->nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__13__KET____DOT__u_pe__DOT__product)));
            }
        }
    } else {
        __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__13__KET____DOT__u_pe__acc = 0U;
    }
    if (vlTOPp->rst_n) {
        if (vlTOPp->nn_accelerator__DOT__pe_clr) {
            __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__12__KET____DOT__u_pe__acc = 0U;
        } else {
            if (vlTOPp->nn_accelerator__DOT__pe_en) {
                __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__12__KET____DOT__u_pe__acc 
                    = (vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__12__KET____DOT__u_pe__acc 
                       + ((0xffff0000U & ((- (IData)(
                                                     (1U 
                                                      & ((IData)(vlTOPp->nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__12__KET____DOT__u_pe__DOT__product) 
                                                         >> 0xfU)))) 
                                          << 0x10U)) 
                          | (IData)(vlTOPp->nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__12__KET____DOT__u_pe__DOT__product)));
            }
        }
    } else {
        __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__12__KET____DOT__u_pe__acc = 0U;
    }
    if (vlTOPp->rst_n) {
        if (vlTOPp->nn_accelerator__DOT__pe_clr) {
            __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__11__KET____DOT__u_pe__acc = 0U;
        } else {
            if (vlTOPp->nn_accelerator__DOT__pe_en) {
                __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__11__KET____DOT__u_pe__acc 
                    = (vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__11__KET____DOT__u_pe__acc 
                       + ((0xffff0000U & ((- (IData)(
                                                     (1U 
                                                      & ((IData)(vlTOPp->nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__11__KET____DOT__u_pe__DOT__product) 
                                                         >> 0xfU)))) 
                                          << 0x10U)) 
                          | (IData)(vlTOPp->nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__11__KET____DOT__u_pe__DOT__product)));
            }
        }
    } else {
        __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__11__KET____DOT__u_pe__acc = 0U;
    }
    if (vlTOPp->rst_n) {
        if (vlTOPp->nn_accelerator__DOT__pe_clr) {
            __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__10__KET____DOT__u_pe__acc = 0U;
        } else {
            if (vlTOPp->nn_accelerator__DOT__pe_en) {
                __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__10__KET____DOT__u_pe__acc 
                    = (vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__10__KET____DOT__u_pe__acc 
                       + ((0xffff0000U & ((- (IData)(
                                                     (1U 
                                                      & ((IData)(vlTOPp->nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__10__KET____DOT__u_pe__DOT__product) 
                                                         >> 0xfU)))) 
                                          << 0x10U)) 
                          | (IData)(vlTOPp->nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__10__KET____DOT__u_pe__DOT__product)));
            }
        }
    } else {
        __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__10__KET____DOT__u_pe__acc = 0U;
    }
    if (vlTOPp->rst_n) {
        if (vlTOPp->nn_accelerator__DOT__pe_clr) {
            __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__9__KET____DOT__u_pe__acc = 0U;
        } else {
            if (vlTOPp->nn_accelerator__DOT__pe_en) {
                __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__9__KET____DOT__u_pe__acc 
                    = (vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__9__KET____DOT__u_pe__acc 
                       + ((0xffff0000U & ((- (IData)(
                                                     (1U 
                                                      & ((IData)(vlTOPp->nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__9__KET____DOT__u_pe__DOT__product) 
                                                         >> 0xfU)))) 
                                          << 0x10U)) 
                          | (IData)(vlTOPp->nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__9__KET____DOT__u_pe__DOT__product)));
            }
        }
    } else {
        __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__9__KET____DOT__u_pe__acc = 0U;
    }
    if (vlTOPp->rst_n) {
        if (vlTOPp->nn_accelerator__DOT__pe_clr) {
            __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__8__KET____DOT__u_pe__acc = 0U;
        } else {
            if (vlTOPp->nn_accelerator__DOT__pe_en) {
                __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__8__KET____DOT__u_pe__acc 
                    = (vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__8__KET____DOT__u_pe__acc 
                       + ((0xffff0000U & ((- (IData)(
                                                     (1U 
                                                      & ((IData)(vlTOPp->nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__8__KET____DOT__u_pe__DOT__product) 
                                                         >> 0xfU)))) 
                                          << 0x10U)) 
                          | (IData)(vlTOPp->nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__8__KET____DOT__u_pe__DOT__product)));
            }
        }
    } else {
        __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__8__KET____DOT__u_pe__acc = 0U;
    }
    if (vlTOPp->rst_n) {
        if (vlTOPp->nn_accelerator__DOT__pe_clr) {
            __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__7__KET____DOT__u_pe__acc = 0U;
        } else {
            if (vlTOPp->nn_accelerator__DOT__pe_en) {
                __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__7__KET____DOT__u_pe__acc 
                    = (vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__7__KET____DOT__u_pe__acc 
                       + ((0xffff0000U & ((- (IData)(
                                                     (1U 
                                                      & ((IData)(vlTOPp->nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__7__KET____DOT__u_pe__DOT__product) 
                                                         >> 0xfU)))) 
                                          << 0x10U)) 
                          | (IData)(vlTOPp->nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__7__KET____DOT__u_pe__DOT__product)));
            }
        }
    } else {
        __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__7__KET____DOT__u_pe__acc = 0U;
    }
    if (vlTOPp->rst_n) {
        if (vlTOPp->nn_accelerator__DOT__pe_clr) {
            __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__6__KET____DOT__u_pe__acc = 0U;
        } else {
            if (vlTOPp->nn_accelerator__DOT__pe_en) {
                __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__6__KET____DOT__u_pe__acc 
                    = (vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__6__KET____DOT__u_pe__acc 
                       + ((0xffff0000U & ((- (IData)(
                                                     (1U 
                                                      & ((IData)(vlTOPp->nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__6__KET____DOT__u_pe__DOT__product) 
                                                         >> 0xfU)))) 
                                          << 0x10U)) 
                          | (IData)(vlTOPp->nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__6__KET____DOT__u_pe__DOT__product)));
            }
        }
    } else {
        __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__6__KET____DOT__u_pe__acc = 0U;
    }
    if (vlTOPp->rst_n) {
        if (vlTOPp->nn_accelerator__DOT__pe_clr) {
            __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__5__KET____DOT__u_pe__acc = 0U;
        } else {
            if (vlTOPp->nn_accelerator__DOT__pe_en) {
                __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__5__KET____DOT__u_pe__acc 
                    = (vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__5__KET____DOT__u_pe__acc 
                       + ((0xffff0000U & ((- (IData)(
                                                     (1U 
                                                      & ((IData)(vlTOPp->nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__5__KET____DOT__u_pe__DOT__product) 
                                                         >> 0xfU)))) 
                                          << 0x10U)) 
                          | (IData)(vlTOPp->nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__5__KET____DOT__u_pe__DOT__product)));
            }
        }
    } else {
        __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__5__KET____DOT__u_pe__acc = 0U;
    }
    if (vlTOPp->rst_n) {
        if (vlTOPp->nn_accelerator__DOT__pe_clr) {
            __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__4__KET____DOT__u_pe__acc = 0U;
        } else {
            if (vlTOPp->nn_accelerator__DOT__pe_en) {
                __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__4__KET____DOT__u_pe__acc 
                    = (vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__4__KET____DOT__u_pe__acc 
                       + ((0xffff0000U & ((- (IData)(
                                                     (1U 
                                                      & ((IData)(vlTOPp->nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__4__KET____DOT__u_pe__DOT__product) 
                                                         >> 0xfU)))) 
                                          << 0x10U)) 
                          | (IData)(vlTOPp->nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__4__KET____DOT__u_pe__DOT__product)));
            }
        }
    } else {
        __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__4__KET____DOT__u_pe__acc = 0U;
    }
    if (vlTOPp->rst_n) {
        if (vlTOPp->nn_accelerator__DOT__pe_clr) {
            __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__3__KET____DOT__u_pe__acc = 0U;
        } else {
            if (vlTOPp->nn_accelerator__DOT__pe_en) {
                __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__3__KET____DOT__u_pe__acc 
                    = (vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__3__KET____DOT__u_pe__acc 
                       + ((0xffff0000U & ((- (IData)(
                                                     (1U 
                                                      & ((IData)(vlTOPp->nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__3__KET____DOT__u_pe__DOT__product) 
                                                         >> 0xfU)))) 
                                          << 0x10U)) 
                          | (IData)(vlTOPp->nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__3__KET____DOT__u_pe__DOT__product)));
            }
        }
    } else {
        __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__3__KET____DOT__u_pe__acc = 0U;
    }
    if (vlTOPp->rst_n) {
        if (vlTOPp->nn_accelerator__DOT__pe_clr) {
            __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__2__KET____DOT__u_pe__acc = 0U;
        } else {
            if (vlTOPp->nn_accelerator__DOT__pe_en) {
                __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__2__KET____DOT__u_pe__acc 
                    = (vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__2__KET____DOT__u_pe__acc 
                       + ((0xffff0000U & ((- (IData)(
                                                     (1U 
                                                      & ((IData)(vlTOPp->nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__2__KET____DOT__u_pe__DOT__product) 
                                                         >> 0xfU)))) 
                                          << 0x10U)) 
                          | (IData)(vlTOPp->nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__2__KET____DOT__u_pe__DOT__product)));
            }
        }
    } else {
        __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__2__KET____DOT__u_pe__acc = 0U;
    }
    if (vlTOPp->rst_n) {
        if (vlTOPp->nn_accelerator__DOT__pe_clr) {
            __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__1__KET____DOT__u_pe__acc = 0U;
        } else {
            if (vlTOPp->nn_accelerator__DOT__pe_en) {
                __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__1__KET____DOT__u_pe__acc 
                    = (vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__1__KET____DOT__u_pe__acc 
                       + ((0xffff0000U & ((- (IData)(
                                                     (1U 
                                                      & ((IData)(vlTOPp->nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__1__KET____DOT__u_pe__DOT__product) 
                                                         >> 0xfU)))) 
                                          << 0x10U)) 
                          | (IData)(vlTOPp->nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__1__KET____DOT__u_pe__DOT__product)));
            }
        }
    } else {
        __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__1__KET____DOT__u_pe__acc = 0U;
    }
    if (vlTOPp->rst_n) {
        if (vlTOPp->nn_accelerator__DOT__pe_clr) {
            __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__0__KET____DOT__u_pe__acc = 0U;
        } else {
            if (vlTOPp->nn_accelerator__DOT__pe_en) {
                __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__0__KET____DOT__u_pe__acc 
                    = (vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__0__KET____DOT__u_pe__acc 
                       + ((0xffff0000U & ((- (IData)(
                                                     (1U 
                                                      & ((IData)(vlTOPp->nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__0__KET____DOT__u_pe__DOT__product) 
                                                         >> 0xfU)))) 
                                          << 0x10U)) 
                          | (IData)(vlTOPp->nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__0__KET____DOT__u_pe__DOT__product)));
            }
        }
    } else {
        __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__0__KET____DOT__u_pe__acc = 0U;
    }
    vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__63__KET____DOT__u_pe__acc 
        = __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__63__KET____DOT__u_pe__acc;
    vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__62__KET____DOT__u_pe__acc 
        = __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__62__KET____DOT__u_pe__acc;
    vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__61__KET____DOT__u_pe__acc 
        = __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__61__KET____DOT__u_pe__acc;
    vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__60__KET____DOT__u_pe__acc 
        = __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__60__KET____DOT__u_pe__acc;
    vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__59__KET____DOT__u_pe__acc 
        = __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__59__KET____DOT__u_pe__acc;
    vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__58__KET____DOT__u_pe__acc 
        = __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__58__KET____DOT__u_pe__acc;
    vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__57__KET____DOT__u_pe__acc 
        = __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__57__KET____DOT__u_pe__acc;
    vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__56__KET____DOT__u_pe__acc 
        = __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__56__KET____DOT__u_pe__acc;
    vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__55__KET____DOT__u_pe__acc 
        = __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__55__KET____DOT__u_pe__acc;
    vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__54__KET____DOT__u_pe__acc 
        = __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__54__KET____DOT__u_pe__acc;
    vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__53__KET____DOT__u_pe__acc 
        = __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__53__KET____DOT__u_pe__acc;
    vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__52__KET____DOT__u_pe__acc 
        = __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__52__KET____DOT__u_pe__acc;
    vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__51__KET____DOT__u_pe__acc 
        = __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__51__KET____DOT__u_pe__acc;
    vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__50__KET____DOT__u_pe__acc 
        = __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__50__KET____DOT__u_pe__acc;
    vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__49__KET____DOT__u_pe__acc 
        = __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__49__KET____DOT__u_pe__acc;
    vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__48__KET____DOT__u_pe__acc 
        = __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__48__KET____DOT__u_pe__acc;
    vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__47__KET____DOT__u_pe__acc 
        = __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__47__KET____DOT__u_pe__acc;
    vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__46__KET____DOT__u_pe__acc 
        = __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__46__KET____DOT__u_pe__acc;
    vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__45__KET____DOT__u_pe__acc 
        = __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__45__KET____DOT__u_pe__acc;
    vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__44__KET____DOT__u_pe__acc 
        = __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__44__KET____DOT__u_pe__acc;
    vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__43__KET____DOT__u_pe__acc 
        = __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__43__KET____DOT__u_pe__acc;
    vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__42__KET____DOT__u_pe__acc 
        = __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__42__KET____DOT__u_pe__acc;
    vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__41__KET____DOT__u_pe__acc 
        = __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__41__KET____DOT__u_pe__acc;
    vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__40__KET____DOT__u_pe__acc 
        = __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__40__KET____DOT__u_pe__acc;
    vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__39__KET____DOT__u_pe__acc 
        = __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__39__KET____DOT__u_pe__acc;
    vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__38__KET____DOT__u_pe__acc 
        = __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__38__KET____DOT__u_pe__acc;
    vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__37__KET____DOT__u_pe__acc 
        = __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__37__KET____DOT__u_pe__acc;
    vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__36__KET____DOT__u_pe__acc 
        = __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__36__KET____DOT__u_pe__acc;
    vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__35__KET____DOT__u_pe__acc 
        = __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__35__KET____DOT__u_pe__acc;
    vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__34__KET____DOT__u_pe__acc 
        = __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__34__KET____DOT__u_pe__acc;
    vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__33__KET____DOT__u_pe__acc 
        = __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__33__KET____DOT__u_pe__acc;
    vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__32__KET____DOT__u_pe__acc 
        = __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__32__KET____DOT__u_pe__acc;
    vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__31__KET____DOT__u_pe__acc 
        = __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__31__KET____DOT__u_pe__acc;
    vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__30__KET____DOT__u_pe__acc 
        = __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__30__KET____DOT__u_pe__acc;
    vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__29__KET____DOT__u_pe__acc 
        = __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__29__KET____DOT__u_pe__acc;
    vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__28__KET____DOT__u_pe__acc 
        = __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__28__KET____DOT__u_pe__acc;
    vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__27__KET____DOT__u_pe__acc 
        = __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__27__KET____DOT__u_pe__acc;
    vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__26__KET____DOT__u_pe__acc 
        = __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__26__KET____DOT__u_pe__acc;
    vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__25__KET____DOT__u_pe__acc 
        = __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__25__KET____DOT__u_pe__acc;
    vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__24__KET____DOT__u_pe__acc 
        = __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__24__KET____DOT__u_pe__acc;
    vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__23__KET____DOT__u_pe__acc 
        = __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__23__KET____DOT__u_pe__acc;
    vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__22__KET____DOT__u_pe__acc 
        = __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__22__KET____DOT__u_pe__acc;
    vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__21__KET____DOT__u_pe__acc 
        = __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__21__KET____DOT__u_pe__acc;
    vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__20__KET____DOT__u_pe__acc 
        = __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__20__KET____DOT__u_pe__acc;
    vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__19__KET____DOT__u_pe__acc 
        = __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__19__KET____DOT__u_pe__acc;
    vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__18__KET____DOT__u_pe__acc 
        = __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__18__KET____DOT__u_pe__acc;
    vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__17__KET____DOT__u_pe__acc 
        = __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__17__KET____DOT__u_pe__acc;
    vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__16__KET____DOT__u_pe__acc 
        = __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__16__KET____DOT__u_pe__acc;
    vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__15__KET____DOT__u_pe__acc 
        = __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__15__KET____DOT__u_pe__acc;
    vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__14__KET____DOT__u_pe__acc 
        = __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__14__KET____DOT__u_pe__acc;
    vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__13__KET____DOT__u_pe__acc 
        = __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__13__KET____DOT__u_pe__acc;
    vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__12__KET____DOT__u_pe__acc 
        = __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__12__KET____DOT__u_pe__acc;
    vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__11__KET____DOT__u_pe__acc 
        = __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__11__KET____DOT__u_pe__acc;
    vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__10__KET____DOT__u_pe__acc 
        = __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__10__KET____DOT__u_pe__acc;
    vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__9__KET____DOT__u_pe__acc 
        = __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__9__KET____DOT__u_pe__acc;
    vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__8__KET____DOT__u_pe__acc 
        = __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__8__KET____DOT__u_pe__acc;
    vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__7__KET____DOT__u_pe__acc 
        = __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__7__KET____DOT__u_pe__acc;
    vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__6__KET____DOT__u_pe__acc 
        = __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__6__KET____DOT__u_pe__acc;
    vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__5__KET____DOT__u_pe__acc 
        = __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__5__KET____DOT__u_pe__acc;
    vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__4__KET____DOT__u_pe__acc 
        = __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__4__KET____DOT__u_pe__acc;
    vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__3__KET____DOT__u_pe__acc 
        = __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__3__KET____DOT__u_pe__acc;
    vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__2__KET____DOT__u_pe__acc 
        = __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__2__KET____DOT__u_pe__acc;
    vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__1__KET____DOT__u_pe__acc 
        = __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__1__KET____DOT__u_pe__acc;
    vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__0__KET____DOT__u_pe__acc 
        = __Vdly__nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__0__KET____DOT__u_pe__acc;
    if (vlTOPp->rst_n) {
        vlTOPp->nn_accelerator__DOT__pe_clr = 0U;
        vlTOPp->nn_accelerator__DOT__pe_en = 0U;
        if (vlTOPp->reg_we) {
            if ((1U & (~ ((IData)(vlTOPp->reg_addr) 
                          >> 3U)))) {
                if ((4U & (IData)(vlTOPp->reg_addr))) {
                    if ((1U & (~ ((IData)(vlTOPp->reg_addr) 
                                  >> 1U)))) {
                        if ((1U & (~ (IData)(vlTOPp->reg_addr)))) {
                            if ((vlTOPp->reg_wdata 
                                 & (0U == (IData)(vlTOPp->nn_accelerator__DOT__state)))) {
                                __Vdly__nn_accelerator__DOT__ctrl_start = 1U;
                                vlTOPp->nn_accelerator__DOT__status_done = 0U;
                            }
                        }
                    }
                }
            }
        }
        if ((8U & (IData)(vlTOPp->nn_accelerator__DOT__state))) {
            if ((4U & (IData)(vlTOPp->nn_accelerator__DOT__state))) {
                __Vdly__nn_accelerator__DOT__state 
                    = ((2U & (IData)(vlTOPp->nn_accelerator__DOT__state))
                        ? ((1U & (IData)(vlTOPp->nn_accelerator__DOT__state))
                            ? 0U : 0xaU) : ((1U & (IData)(vlTOPp->nn_accelerator__DOT__state))
                                             ? 7U : 4U));
            } else {
                if ((2U & (IData)(vlTOPp->nn_accelerator__DOT__state))) {
                    if ((1U & (IData)(vlTOPp->nn_accelerator__DOT__state))) {
                        vlTOPp->nn_accelerator__DOT__status_done = 1U;
                        vlTOPp->nn_accelerator__DOT__status_busy = 0U;
                        __Vdly__nn_accelerator__DOT__state = 0U;
                    } else {
                        vlTOPp->nn_accelerator__DOT__argmax_block__DOT__s0 
                            = (vlTOPp->nn_accelerator__DOT__pe_accs[0U] 
                               + vlTOPp->nn_accelerator__DOT__b_l3
                               [0U]);
                        vlTOPp->nn_accelerator__DOT__argmax_block__DOT__s1 
                            = (vlTOPp->nn_accelerator__DOT__pe_accs[1U] 
                               + vlTOPp->nn_accelerator__DOT__b_l3
                               [1U]);
                        vlTOPp->nn_accelerator__DOT__action_out 
                            = VL_GTS_III(1,32,32, vlTOPp->nn_accelerator__DOT__argmax_block__DOT__s1, vlTOPp->nn_accelerator__DOT__argmax_block__DOT__s0);
                        __Vdly__nn_accelerator__DOT__state = 0xbU;
                    }
                } else {
                    if ((1U & (IData)(vlTOPp->nn_accelerator__DOT__state))) {
                        vlTOPp->nn_accelerator__DOT__pe_en = 1U;
                        vlTOPp->nn_accelerator__DOT__pe_act_in 
                            = vlTOPp->nn_accelerator__DOT__act_l2
                            [(0x3fU & (IData)(vlTOPp->nn_accelerator__DOT__col_cnt))];
                        vlTOPp->nn_accelerator__DOT__pe_weights[0U] 
                            = vlTOPp->nn_accelerator__DOT__w_l3_cols
                            [(0x3fU & (IData)(vlTOPp->nn_accelerator__DOT__col_cnt))][0U];
                        vlTOPp->nn_accelerator__DOT__pe_weights[1U] 
                            = vlTOPp->nn_accelerator__DOT__w_l3_cols
                            [(0x3fU & (IData)(vlTOPp->nn_accelerator__DOT__col_cnt))][1U];
                        vlTOPp->nn_accelerator__DOT__pe_weights[2U] 
                            = vlTOPp->nn_accelerator__DOT__w_l3_cols
                            [(0x3fU & (IData)(vlTOPp->nn_accelerator__DOT__col_cnt))][2U];
                        vlTOPp->nn_accelerator__DOT__pe_weights[3U] 
                            = vlTOPp->nn_accelerator__DOT__w_l3_cols
                            [(0x3fU & (IData)(vlTOPp->nn_accelerator__DOT__col_cnt))][3U];
                        vlTOPp->nn_accelerator__DOT__pe_weights[4U] 
                            = vlTOPp->nn_accelerator__DOT__w_l3_cols
                            [(0x3fU & (IData)(vlTOPp->nn_accelerator__DOT__col_cnt))][4U];
                        vlTOPp->nn_accelerator__DOT__pe_weights[5U] 
                            = vlTOPp->nn_accelerator__DOT__w_l3_cols
                            [(0x3fU & (IData)(vlTOPp->nn_accelerator__DOT__col_cnt))][5U];
                        vlTOPp->nn_accelerator__DOT__pe_weights[6U] 
                            = vlTOPp->nn_accelerator__DOT__w_l3_cols
                            [(0x3fU & (IData)(vlTOPp->nn_accelerator__DOT__col_cnt))][6U];
                        vlTOPp->nn_accelerator__DOT__pe_weights[7U] 
                            = vlTOPp->nn_accelerator__DOT__w_l3_cols
                            [(0x3fU & (IData)(vlTOPp->nn_accelerator__DOT__col_cnt))][7U];
                        vlTOPp->nn_accelerator__DOT__pe_weights[8U] 
                            = vlTOPp->nn_accelerator__DOT__w_l3_cols
                            [(0x3fU & (IData)(vlTOPp->nn_accelerator__DOT__col_cnt))][8U];
                        vlTOPp->nn_accelerator__DOT__pe_weights[9U] 
                            = vlTOPp->nn_accelerator__DOT__w_l3_cols
                            [(0x3fU & (IData)(vlTOPp->nn_accelerator__DOT__col_cnt))][9U];
                        vlTOPp->nn_accelerator__DOT__pe_weights[0xaU] 
                            = vlTOPp->nn_accelerator__DOT__w_l3_cols
                            [(0x3fU & (IData)(vlTOPp->nn_accelerator__DOT__col_cnt))][0xaU];
                        vlTOPp->nn_accelerator__DOT__pe_weights[0xbU] 
                            = vlTOPp->nn_accelerator__DOT__w_l3_cols
                            [(0x3fU & (IData)(vlTOPp->nn_accelerator__DOT__col_cnt))][0xbU];
                        vlTOPp->nn_accelerator__DOT__pe_weights[0xcU] 
                            = vlTOPp->nn_accelerator__DOT__w_l3_cols
                            [(0x3fU & (IData)(vlTOPp->nn_accelerator__DOT__col_cnt))][0xcU];
                        vlTOPp->nn_accelerator__DOT__pe_weights[0xdU] 
                            = vlTOPp->nn_accelerator__DOT__w_l3_cols
                            [(0x3fU & (IData)(vlTOPp->nn_accelerator__DOT__col_cnt))][0xdU];
                        vlTOPp->nn_accelerator__DOT__pe_weights[0xeU] 
                            = vlTOPp->nn_accelerator__DOT__w_l3_cols
                            [(0x3fU & (IData)(vlTOPp->nn_accelerator__DOT__col_cnt))][0xeU];
                        vlTOPp->nn_accelerator__DOT__pe_weights[0xfU] 
                            = vlTOPp->nn_accelerator__DOT__w_l3_cols
                            [(0x3fU & (IData)(vlTOPp->nn_accelerator__DOT__col_cnt))][0xfU];
                        if ((0x3fU == (IData)(vlTOPp->nn_accelerator__DOT__col_cnt))) {
                            __Vdly__nn_accelerator__DOT__state = 0xeU;
                            __Vdly__nn_accelerator__DOT__col_cnt = 0U;
                        } else {
                            __Vdly__nn_accelerator__DOT__col_cnt 
                                = (0x7fU & ((IData)(1U) 
                                            + (IData)(vlTOPp->nn_accelerator__DOT__col_cnt)));
                        }
                    } else {
                        __Vdly__nn_accelerator__DOT__col_cnt = 0U;
                        vlTOPp->nn_accelerator__DOT__pe_clr = 1U;
                        __Vdly__nn_accelerator__DOT__state = 9U;
                    }
                }
            }
        } else {
            if ((4U & (IData)(vlTOPp->nn_accelerator__DOT__state))) {
                if ((2U & (IData)(vlTOPp->nn_accelerator__DOT__state))) {
                    if ((1U & (IData)(vlTOPp->nn_accelerator__DOT__state))) {
                        vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__biased 
                            = (vlTOPp->nn_accelerator__DOT__pe_accs[0U] 
                               + vlTOPp->nn_accelerator__DOT__b_l2
                               [0U]);
                        vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__shifted 
                            = VL_SHIFTRS_III(32,32,32, vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__biased, 6U);
                        __Vdly__nn_accelerator__DOT__state = 8U;
                        __Vdlyvval__nn_accelerator__DOT__act_l2__v0 
                            = (VL_GTES_III(1,32,32, 0U, vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__biased)
                                ? 0U : (VL_LTS_III(1,32,32, 0x7fU, vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__shifted)
                                         ? 0x7fU : 
                                        (0xffU & vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__shifted)));
                        __Vdlyvset__nn_accelerator__DOT__act_l2__v0 = 1U;
                        vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__biased 
                            = (vlTOPp->nn_accelerator__DOT__pe_accs[1U] 
                               + vlTOPp->nn_accelerator__DOT__b_l2
                               [1U]);
                        vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__shifted 
                            = VL_SHIFTRS_III(32,32,32, vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__biased, 6U);
                        __Vdlyvval__nn_accelerator__DOT__act_l2__v1 
                            = (VL_GTES_III(1,32,32, 0U, vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__biased)
                                ? 0U : (VL_LTS_III(1,32,32, 0x7fU, vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__shifted)
                                         ? 0x7fU : 
                                        (0xffU & vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__shifted)));
                        __Vdlyvset__nn_accelerator__DOT__act_l2__v1 = 1U;
                        vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__biased 
                            = (vlTOPp->nn_accelerator__DOT__pe_accs[2U] 
                               + vlTOPp->nn_accelerator__DOT__b_l2
                               [2U]);
                        vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__shifted 
                            = VL_SHIFTRS_III(32,32,32, vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__biased, 6U);
                        __Vdlyvval__nn_accelerator__DOT__act_l2__v2 
                            = (VL_GTES_III(1,32,32, 0U, vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__biased)
                                ? 0U : (VL_LTS_III(1,32,32, 0x7fU, vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__shifted)
                                         ? 0x7fU : 
                                        (0xffU & vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__shifted)));
                        __Vdlyvset__nn_accelerator__DOT__act_l2__v2 = 1U;
                        vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__biased 
                            = (vlTOPp->nn_accelerator__DOT__pe_accs[3U] 
                               + vlTOPp->nn_accelerator__DOT__b_l2
                               [3U]);
                        vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__shifted 
                            = VL_SHIFTRS_III(32,32,32, vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__biased, 6U);
                        __Vdlyvval__nn_accelerator__DOT__act_l2__v3 
                            = (VL_GTES_III(1,32,32, 0U, vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__biased)
                                ? 0U : (VL_LTS_III(1,32,32, 0x7fU, vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__shifted)
                                         ? 0x7fU : 
                                        (0xffU & vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__shifted)));
                        __Vdlyvset__nn_accelerator__DOT__act_l2__v3 = 1U;
                        vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__biased 
                            = (vlTOPp->nn_accelerator__DOT__pe_accs[4U] 
                               + vlTOPp->nn_accelerator__DOT__b_l2
                               [4U]);
                        vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__shifted 
                            = VL_SHIFTRS_III(32,32,32, vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__biased, 6U);
                        __Vdlyvval__nn_accelerator__DOT__act_l2__v4 
                            = (VL_GTES_III(1,32,32, 0U, vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__biased)
                                ? 0U : (VL_LTS_III(1,32,32, 0x7fU, vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__shifted)
                                         ? 0x7fU : 
                                        (0xffU & vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__shifted)));
                        __Vdlyvset__nn_accelerator__DOT__act_l2__v4 = 1U;
                        vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__biased 
                            = (vlTOPp->nn_accelerator__DOT__pe_accs[5U] 
                               + vlTOPp->nn_accelerator__DOT__b_l2
                               [5U]);
                        vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__shifted 
                            = VL_SHIFTRS_III(32,32,32, vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__biased, 6U);
                        __Vdlyvval__nn_accelerator__DOT__act_l2__v5 
                            = (VL_GTES_III(1,32,32, 0U, vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__biased)
                                ? 0U : (VL_LTS_III(1,32,32, 0x7fU, vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__shifted)
                                         ? 0x7fU : 
                                        (0xffU & vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__shifted)));
                        __Vdlyvset__nn_accelerator__DOT__act_l2__v5 = 1U;
                        vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__biased 
                            = (vlTOPp->nn_accelerator__DOT__pe_accs[6U] 
                               + vlTOPp->nn_accelerator__DOT__b_l2
                               [6U]);
                        vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__shifted 
                            = VL_SHIFTRS_III(32,32,32, vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__biased, 6U);
                        __Vdlyvval__nn_accelerator__DOT__act_l2__v6 
                            = (VL_GTES_III(1,32,32, 0U, vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__biased)
                                ? 0U : (VL_LTS_III(1,32,32, 0x7fU, vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__shifted)
                                         ? 0x7fU : 
                                        (0xffU & vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__shifted)));
                        __Vdlyvset__nn_accelerator__DOT__act_l2__v6 = 1U;
                        vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__biased 
                            = (vlTOPp->nn_accelerator__DOT__pe_accs[7U] 
                               + vlTOPp->nn_accelerator__DOT__b_l2
                               [7U]);
                        vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__shifted 
                            = VL_SHIFTRS_III(32,32,32, vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__biased, 6U);
                        __Vdlyvval__nn_accelerator__DOT__act_l2__v7 
                            = (VL_GTES_III(1,32,32, 0U, vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__biased)
                                ? 0U : (VL_LTS_III(1,32,32, 0x7fU, vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__shifted)
                                         ? 0x7fU : 
                                        (0xffU & vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__shifted)));
                        __Vdlyvset__nn_accelerator__DOT__act_l2__v7 = 1U;
                        vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__biased 
                            = (vlTOPp->nn_accelerator__DOT__pe_accs[8U] 
                               + vlTOPp->nn_accelerator__DOT__b_l2
                               [8U]);
                        vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__shifted 
                            = VL_SHIFTRS_III(32,32,32, vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__biased, 6U);
                        __Vdlyvval__nn_accelerator__DOT__act_l2__v8 
                            = (VL_GTES_III(1,32,32, 0U, vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__biased)
                                ? 0U : (VL_LTS_III(1,32,32, 0x7fU, vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__shifted)
                                         ? 0x7fU : 
                                        (0xffU & vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__shifted)));
                        __Vdlyvset__nn_accelerator__DOT__act_l2__v8 = 1U;
                        vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__biased 
                            = (vlTOPp->nn_accelerator__DOT__pe_accs[9U] 
                               + vlTOPp->nn_accelerator__DOT__b_l2
                               [9U]);
                        vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__shifted 
                            = VL_SHIFTRS_III(32,32,32, vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__biased, 6U);
                        __Vdlyvval__nn_accelerator__DOT__act_l2__v9 
                            = (VL_GTES_III(1,32,32, 0U, vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__biased)
                                ? 0U : (VL_LTS_III(1,32,32, 0x7fU, vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__shifted)
                                         ? 0x7fU : 
                                        (0xffU & vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__shifted)));
                        __Vdlyvset__nn_accelerator__DOT__act_l2__v9 = 1U;
                        vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__biased 
                            = (vlTOPp->nn_accelerator__DOT__pe_accs[0xaU] 
                               + vlTOPp->nn_accelerator__DOT__b_l2
                               [0xaU]);
                        vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__shifted 
                            = VL_SHIFTRS_III(32,32,32, vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__biased, 6U);
                        __Vdlyvval__nn_accelerator__DOT__act_l2__v10 
                            = (VL_GTES_III(1,32,32, 0U, vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__biased)
                                ? 0U : (VL_LTS_III(1,32,32, 0x7fU, vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__shifted)
                                         ? 0x7fU : 
                                        (0xffU & vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__shifted)));
                        __Vdlyvset__nn_accelerator__DOT__act_l2__v10 = 1U;
                        vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__biased 
                            = (vlTOPp->nn_accelerator__DOT__pe_accs[0xbU] 
                               + vlTOPp->nn_accelerator__DOT__b_l2
                               [0xbU]);
                        vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__shifted 
                            = VL_SHIFTRS_III(32,32,32, vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__biased, 6U);
                        __Vdlyvval__nn_accelerator__DOT__act_l2__v11 
                            = (VL_GTES_III(1,32,32, 0U, vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__biased)
                                ? 0U : (VL_LTS_III(1,32,32, 0x7fU, vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__shifted)
                                         ? 0x7fU : 
                                        (0xffU & vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__shifted)));
                        __Vdlyvset__nn_accelerator__DOT__act_l2__v11 = 1U;
                        vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__biased 
                            = (vlTOPp->nn_accelerator__DOT__pe_accs[0xcU] 
                               + vlTOPp->nn_accelerator__DOT__b_l2
                               [0xcU]);
                        vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__shifted 
                            = VL_SHIFTRS_III(32,32,32, vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__biased, 6U);
                        __Vdlyvval__nn_accelerator__DOT__act_l2__v12 
                            = (VL_GTES_III(1,32,32, 0U, vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__biased)
                                ? 0U : (VL_LTS_III(1,32,32, 0x7fU, vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__shifted)
                                         ? 0x7fU : 
                                        (0xffU & vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__shifted)));
                        __Vdlyvset__nn_accelerator__DOT__act_l2__v12 = 1U;
                        vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__biased 
                            = (vlTOPp->nn_accelerator__DOT__pe_accs[0xdU] 
                               + vlTOPp->nn_accelerator__DOT__b_l2
                               [0xdU]);
                        vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__shifted 
                            = VL_SHIFTRS_III(32,32,32, vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__biased, 6U);
                        __Vdlyvval__nn_accelerator__DOT__act_l2__v13 
                            = (VL_GTES_III(1,32,32, 0U, vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__biased)
                                ? 0U : (VL_LTS_III(1,32,32, 0x7fU, vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__shifted)
                                         ? 0x7fU : 
                                        (0xffU & vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__shifted)));
                        __Vdlyvset__nn_accelerator__DOT__act_l2__v13 = 1U;
                        vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__biased 
                            = (vlTOPp->nn_accelerator__DOT__pe_accs[0xeU] 
                               + vlTOPp->nn_accelerator__DOT__b_l2
                               [0xeU]);
                        vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__shifted 
                            = VL_SHIFTRS_III(32,32,32, vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__biased, 6U);
                        __Vdlyvval__nn_accelerator__DOT__act_l2__v14 
                            = (VL_GTES_III(1,32,32, 0U, vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__biased)
                                ? 0U : (VL_LTS_III(1,32,32, 0x7fU, vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__shifted)
                                         ? 0x7fU : 
                                        (0xffU & vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__shifted)));
                        __Vdlyvset__nn_accelerator__DOT__act_l2__v14 = 1U;
                        vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__biased 
                            = (vlTOPp->nn_accelerator__DOT__pe_accs[0xfU] 
                               + vlTOPp->nn_accelerator__DOT__b_l2
                               [0xfU]);
                        vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__shifted 
                            = VL_SHIFTRS_III(32,32,32, vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__biased, 6U);
                        __Vdlyvval__nn_accelerator__DOT__act_l2__v15 
                            = (VL_GTES_III(1,32,32, 0U, vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__biased)
                                ? 0U : (VL_LTS_III(1,32,32, 0x7fU, vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__shifted)
                                         ? 0x7fU : 
                                        (0xffU & vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__shifted)));
                        __Vdlyvset__nn_accelerator__DOT__act_l2__v15 = 1U;
                        vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__biased 
                            = (vlTOPp->nn_accelerator__DOT__pe_accs[0x10U] 
                               + vlTOPp->nn_accelerator__DOT__b_l2
                               [0x10U]);
                        vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__shifted 
                            = VL_SHIFTRS_III(32,32,32, vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__biased, 6U);
                        __Vdlyvval__nn_accelerator__DOT__act_l2__v16 
                            = (VL_GTES_III(1,32,32, 0U, vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__biased)
                                ? 0U : (VL_LTS_III(1,32,32, 0x7fU, vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__shifted)
                                         ? 0x7fU : 
                                        (0xffU & vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__shifted)));
                        __Vdlyvset__nn_accelerator__DOT__act_l2__v16 = 1U;
                        vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__biased 
                            = (vlTOPp->nn_accelerator__DOT__pe_accs[0x11U] 
                               + vlTOPp->nn_accelerator__DOT__b_l2
                               [0x11U]);
                        vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__shifted 
                            = VL_SHIFTRS_III(32,32,32, vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__biased, 6U);
                        __Vdlyvval__nn_accelerator__DOT__act_l2__v17 
                            = (VL_GTES_III(1,32,32, 0U, vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__biased)
                                ? 0U : (VL_LTS_III(1,32,32, 0x7fU, vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__shifted)
                                         ? 0x7fU : 
                                        (0xffU & vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__shifted)));
                        __Vdlyvset__nn_accelerator__DOT__act_l2__v17 = 1U;
                        vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__biased 
                            = (vlTOPp->nn_accelerator__DOT__pe_accs[0x12U] 
                               + vlTOPp->nn_accelerator__DOT__b_l2
                               [0x12U]);
                        vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__shifted 
                            = VL_SHIFTRS_III(32,32,32, vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__biased, 6U);
                        __Vdlyvval__nn_accelerator__DOT__act_l2__v18 
                            = (VL_GTES_III(1,32,32, 0U, vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__biased)
                                ? 0U : (VL_LTS_III(1,32,32, 0x7fU, vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__shifted)
                                         ? 0x7fU : 
                                        (0xffU & vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__shifted)));
                        __Vdlyvset__nn_accelerator__DOT__act_l2__v18 = 1U;
                        vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__biased 
                            = (vlTOPp->nn_accelerator__DOT__pe_accs[0x13U] 
                               + vlTOPp->nn_accelerator__DOT__b_l2
                               [0x13U]);
                        vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__shifted 
                            = VL_SHIFTRS_III(32,32,32, vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__biased, 6U);
                        __Vdlyvval__nn_accelerator__DOT__act_l2__v19 
                            = (VL_GTES_III(1,32,32, 0U, vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__biased)
                                ? 0U : (VL_LTS_III(1,32,32, 0x7fU, vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__shifted)
                                         ? 0x7fU : 
                                        (0xffU & vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__shifted)));
                        __Vdlyvset__nn_accelerator__DOT__act_l2__v19 = 1U;
                        vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__biased 
                            = (vlTOPp->nn_accelerator__DOT__pe_accs[0x14U] 
                               + vlTOPp->nn_accelerator__DOT__b_l2
                               [0x14U]);
                        vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__shifted 
                            = VL_SHIFTRS_III(32,32,32, vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__biased, 6U);
                        __Vdlyvval__nn_accelerator__DOT__act_l2__v20 
                            = (VL_GTES_III(1,32,32, 0U, vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__biased)
                                ? 0U : (VL_LTS_III(1,32,32, 0x7fU, vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__shifted)
                                         ? 0x7fU : 
                                        (0xffU & vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__shifted)));
                        __Vdlyvset__nn_accelerator__DOT__act_l2__v20 = 1U;
                        vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__biased 
                            = (vlTOPp->nn_accelerator__DOT__pe_accs[0x15U] 
                               + vlTOPp->nn_accelerator__DOT__b_l2
                               [0x15U]);
                        vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__shifted 
                            = VL_SHIFTRS_III(32,32,32, vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__biased, 6U);
                        __Vdlyvval__nn_accelerator__DOT__act_l2__v21 
                            = (VL_GTES_III(1,32,32, 0U, vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__biased)
                                ? 0U : (VL_LTS_III(1,32,32, 0x7fU, vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__shifted)
                                         ? 0x7fU : 
                                        (0xffU & vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__shifted)));
                        __Vdlyvset__nn_accelerator__DOT__act_l2__v21 = 1U;
                        vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__biased 
                            = (vlTOPp->nn_accelerator__DOT__pe_accs[0x16U] 
                               + vlTOPp->nn_accelerator__DOT__b_l2
                               [0x16U]);
                        vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__shifted 
                            = VL_SHIFTRS_III(32,32,32, vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__biased, 6U);
                        __Vdlyvval__nn_accelerator__DOT__act_l2__v22 
                            = (VL_GTES_III(1,32,32, 0U, vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__biased)
                                ? 0U : (VL_LTS_III(1,32,32, 0x7fU, vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__shifted)
                                         ? 0x7fU : 
                                        (0xffU & vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__shifted)));
                        __Vdlyvset__nn_accelerator__DOT__act_l2__v22 = 1U;
                        vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__biased 
                            = (vlTOPp->nn_accelerator__DOT__pe_accs[0x17U] 
                               + vlTOPp->nn_accelerator__DOT__b_l2
                               [0x17U]);
                        vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__shifted 
                            = VL_SHIFTRS_III(32,32,32, vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__biased, 6U);
                        __Vdlyvval__nn_accelerator__DOT__act_l2__v23 
                            = (VL_GTES_III(1,32,32, 0U, vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__biased)
                                ? 0U : (VL_LTS_III(1,32,32, 0x7fU, vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__shifted)
                                         ? 0x7fU : 
                                        (0xffU & vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__shifted)));
                        __Vdlyvset__nn_accelerator__DOT__act_l2__v23 = 1U;
                        vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__biased 
                            = (vlTOPp->nn_accelerator__DOT__pe_accs[0x18U] 
                               + vlTOPp->nn_accelerator__DOT__b_l2
                               [0x18U]);
                        vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__shifted 
                            = VL_SHIFTRS_III(32,32,32, vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__biased, 6U);
                        __Vdlyvval__nn_accelerator__DOT__act_l2__v24 
                            = (VL_GTES_III(1,32,32, 0U, vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__biased)
                                ? 0U : (VL_LTS_III(1,32,32, 0x7fU, vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__shifted)
                                         ? 0x7fU : 
                                        (0xffU & vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__shifted)));
                        __Vdlyvset__nn_accelerator__DOT__act_l2__v24 = 1U;
                        vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__biased 
                            = (vlTOPp->nn_accelerator__DOT__pe_accs[0x19U] 
                               + vlTOPp->nn_accelerator__DOT__b_l2
                               [0x19U]);
                        vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__shifted 
                            = VL_SHIFTRS_III(32,32,32, vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__biased, 6U);
                        __Vdlyvval__nn_accelerator__DOT__act_l2__v25 
                            = (VL_GTES_III(1,32,32, 0U, vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__biased)
                                ? 0U : (VL_LTS_III(1,32,32, 0x7fU, vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__shifted)
                                         ? 0x7fU : 
                                        (0xffU & vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__shifted)));
                        __Vdlyvset__nn_accelerator__DOT__act_l2__v25 = 1U;
                        vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__biased 
                            = (vlTOPp->nn_accelerator__DOT__pe_accs[0x1aU] 
                               + vlTOPp->nn_accelerator__DOT__b_l2
                               [0x1aU]);
                        vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__shifted 
                            = VL_SHIFTRS_III(32,32,32, vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__biased, 6U);
                        __Vdlyvval__nn_accelerator__DOT__act_l2__v26 
                            = (VL_GTES_III(1,32,32, 0U, vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__biased)
                                ? 0U : (VL_LTS_III(1,32,32, 0x7fU, vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__shifted)
                                         ? 0x7fU : 
                                        (0xffU & vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__shifted)));
                        __Vdlyvset__nn_accelerator__DOT__act_l2__v26 = 1U;
                        vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__biased 
                            = (vlTOPp->nn_accelerator__DOT__pe_accs[0x1bU] 
                               + vlTOPp->nn_accelerator__DOT__b_l2
                               [0x1bU]);
                        vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__shifted 
                            = VL_SHIFTRS_III(32,32,32, vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__biased, 6U);
                        __Vdlyvval__nn_accelerator__DOT__act_l2__v27 
                            = (VL_GTES_III(1,32,32, 0U, vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__biased)
                                ? 0U : (VL_LTS_III(1,32,32, 0x7fU, vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__shifted)
                                         ? 0x7fU : 
                                        (0xffU & vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__shifted)));
                        __Vdlyvset__nn_accelerator__DOT__act_l2__v27 = 1U;
                        vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__biased 
                            = (vlTOPp->nn_accelerator__DOT__pe_accs[0x1cU] 
                               + vlTOPp->nn_accelerator__DOT__b_l2
                               [0x1cU]);
                        vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__shifted 
                            = VL_SHIFTRS_III(32,32,32, vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__biased, 6U);
                        __Vdlyvval__nn_accelerator__DOT__act_l2__v28 
                            = (VL_GTES_III(1,32,32, 0U, vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__biased)
                                ? 0U : (VL_LTS_III(1,32,32, 0x7fU, vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__shifted)
                                         ? 0x7fU : 
                                        (0xffU & vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__shifted)));
                        __Vdlyvset__nn_accelerator__DOT__act_l2__v28 = 1U;
                        vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__biased 
                            = (vlTOPp->nn_accelerator__DOT__pe_accs[0x1dU] 
                               + vlTOPp->nn_accelerator__DOT__b_l2
                               [0x1dU]);
                        vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__shifted 
                            = VL_SHIFTRS_III(32,32,32, vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__biased, 6U);
                        __Vdlyvval__nn_accelerator__DOT__act_l2__v29 
                            = (VL_GTES_III(1,32,32, 0U, vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__biased)
                                ? 0U : (VL_LTS_III(1,32,32, 0x7fU, vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__shifted)
                                         ? 0x7fU : 
                                        (0xffU & vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__shifted)));
                        __Vdlyvset__nn_accelerator__DOT__act_l2__v29 = 1U;
                        vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__biased 
                            = (vlTOPp->nn_accelerator__DOT__pe_accs[0x1eU] 
                               + vlTOPp->nn_accelerator__DOT__b_l2
                               [0x1eU]);
                        vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__shifted 
                            = VL_SHIFTRS_III(32,32,32, vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__biased, 6U);
                        __Vdlyvval__nn_accelerator__DOT__act_l2__v30 
                            = (VL_GTES_III(1,32,32, 0U, vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__biased)
                                ? 0U : (VL_LTS_III(1,32,32, 0x7fU, vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__shifted)
                                         ? 0x7fU : 
                                        (0xffU & vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__shifted)));
                        __Vdlyvset__nn_accelerator__DOT__act_l2__v30 = 1U;
                        vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__biased 
                            = (vlTOPp->nn_accelerator__DOT__pe_accs[0x1fU] 
                               + vlTOPp->nn_accelerator__DOT__b_l2
                               [0x1fU]);
                        vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__shifted 
                            = VL_SHIFTRS_III(32,32,32, vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__biased, 6U);
                        __Vdlyvval__nn_accelerator__DOT__act_l2__v31 
                            = (VL_GTES_III(1,32,32, 0U, vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__biased)
                                ? 0U : (VL_LTS_III(1,32,32, 0x7fU, vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__shifted)
                                         ? 0x7fU : 
                                        (0xffU & vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__shifted)));
                        __Vdlyvset__nn_accelerator__DOT__act_l2__v31 = 1U;
                        vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__biased 
                            = (vlTOPp->nn_accelerator__DOT__pe_accs[0x20U] 
                               + vlTOPp->nn_accelerator__DOT__b_l2
                               [0x20U]);
                        vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__shifted 
                            = VL_SHIFTRS_III(32,32,32, vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__biased, 6U);
                        __Vdlyvval__nn_accelerator__DOT__act_l2__v32 
                            = (VL_GTES_III(1,32,32, 0U, vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__biased)
                                ? 0U : (VL_LTS_III(1,32,32, 0x7fU, vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__shifted)
                                         ? 0x7fU : 
                                        (0xffU & vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__shifted)));
                        __Vdlyvset__nn_accelerator__DOT__act_l2__v32 = 1U;
                        vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__biased 
                            = (vlTOPp->nn_accelerator__DOT__pe_accs[0x21U] 
                               + vlTOPp->nn_accelerator__DOT__b_l2
                               [0x21U]);
                        vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__shifted 
                            = VL_SHIFTRS_III(32,32,32, vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__biased, 6U);
                        __Vdlyvval__nn_accelerator__DOT__act_l2__v33 
                            = (VL_GTES_III(1,32,32, 0U, vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__biased)
                                ? 0U : (VL_LTS_III(1,32,32, 0x7fU, vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__shifted)
                                         ? 0x7fU : 
                                        (0xffU & vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__shifted)));
                        __Vdlyvset__nn_accelerator__DOT__act_l2__v33 = 1U;
                        vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__biased 
                            = (vlTOPp->nn_accelerator__DOT__pe_accs[0x22U] 
                               + vlTOPp->nn_accelerator__DOT__b_l2
                               [0x22U]);
                        vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__shifted 
                            = VL_SHIFTRS_III(32,32,32, vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__biased, 6U);
                        __Vdlyvval__nn_accelerator__DOT__act_l2__v34 
                            = (VL_GTES_III(1,32,32, 0U, vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__biased)
                                ? 0U : (VL_LTS_III(1,32,32, 0x7fU, vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__shifted)
                                         ? 0x7fU : 
                                        (0xffU & vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__shifted)));
                        __Vdlyvset__nn_accelerator__DOT__act_l2__v34 = 1U;
                        vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__biased 
                            = (vlTOPp->nn_accelerator__DOT__pe_accs[0x23U] 
                               + vlTOPp->nn_accelerator__DOT__b_l2
                               [0x23U]);
                        vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__shifted 
                            = VL_SHIFTRS_III(32,32,32, vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__biased, 6U);
                        __Vdlyvval__nn_accelerator__DOT__act_l2__v35 
                            = (VL_GTES_III(1,32,32, 0U, vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__biased)
                                ? 0U : (VL_LTS_III(1,32,32, 0x7fU, vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__shifted)
                                         ? 0x7fU : 
                                        (0xffU & vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__shifted)));
                        __Vdlyvset__nn_accelerator__DOT__act_l2__v35 = 1U;
                        vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__biased 
                            = (vlTOPp->nn_accelerator__DOT__pe_accs[0x24U] 
                               + vlTOPp->nn_accelerator__DOT__b_l2
                               [0x24U]);
                        vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__shifted 
                            = VL_SHIFTRS_III(32,32,32, vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__biased, 6U);
                        __Vdlyvval__nn_accelerator__DOT__act_l2__v36 
                            = (VL_GTES_III(1,32,32, 0U, vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__biased)
                                ? 0U : (VL_LTS_III(1,32,32, 0x7fU, vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__shifted)
                                         ? 0x7fU : 
                                        (0xffU & vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__shifted)));
                        __Vdlyvset__nn_accelerator__DOT__act_l2__v36 = 1U;
                        vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__biased 
                            = (vlTOPp->nn_accelerator__DOT__pe_accs[0x25U] 
                               + vlTOPp->nn_accelerator__DOT__b_l2
                               [0x25U]);
                        vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__shifted 
                            = VL_SHIFTRS_III(32,32,32, vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__biased, 6U);
                        __Vdlyvval__nn_accelerator__DOT__act_l2__v37 
                            = (VL_GTES_III(1,32,32, 0U, vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__biased)
                                ? 0U : (VL_LTS_III(1,32,32, 0x7fU, vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__shifted)
                                         ? 0x7fU : 
                                        (0xffU & vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__shifted)));
                        __Vdlyvset__nn_accelerator__DOT__act_l2__v37 = 1U;
                        vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__biased 
                            = (vlTOPp->nn_accelerator__DOT__pe_accs[0x26U] 
                               + vlTOPp->nn_accelerator__DOT__b_l2
                               [0x26U]);
                        vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__shifted 
                            = VL_SHIFTRS_III(32,32,32, vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__biased, 6U);
                        __Vdlyvval__nn_accelerator__DOT__act_l2__v38 
                            = (VL_GTES_III(1,32,32, 0U, vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__biased)
                                ? 0U : (VL_LTS_III(1,32,32, 0x7fU, vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__shifted)
                                         ? 0x7fU : 
                                        (0xffU & vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__shifted)));
                        __Vdlyvset__nn_accelerator__DOT__act_l2__v38 = 1U;
                        vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__biased 
                            = (vlTOPp->nn_accelerator__DOT__pe_accs[0x27U] 
                               + vlTOPp->nn_accelerator__DOT__b_l2
                               [0x27U]);
                        vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__shifted 
                            = VL_SHIFTRS_III(32,32,32, vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__biased, 6U);
                        __Vdlyvval__nn_accelerator__DOT__act_l2__v39 
                            = (VL_GTES_III(1,32,32, 0U, vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__biased)
                                ? 0U : (VL_LTS_III(1,32,32, 0x7fU, vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__shifted)
                                         ? 0x7fU : 
                                        (0xffU & vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__shifted)));
                        __Vdlyvset__nn_accelerator__DOT__act_l2__v39 = 1U;
                        vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__biased 
                            = (vlTOPp->nn_accelerator__DOT__pe_accs[0x28U] 
                               + vlTOPp->nn_accelerator__DOT__b_l2
                               [0x28U]);
                        vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__shifted 
                            = VL_SHIFTRS_III(32,32,32, vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__biased, 6U);
                        __Vdlyvval__nn_accelerator__DOT__act_l2__v40 
                            = (VL_GTES_III(1,32,32, 0U, vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__biased)
                                ? 0U : (VL_LTS_III(1,32,32, 0x7fU, vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__shifted)
                                         ? 0x7fU : 
                                        (0xffU & vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__shifted)));
                        __Vdlyvset__nn_accelerator__DOT__act_l2__v40 = 1U;
                        vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__biased 
                            = (vlTOPp->nn_accelerator__DOT__pe_accs[0x29U] 
                               + vlTOPp->nn_accelerator__DOT__b_l2
                               [0x29U]);
                        vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__shifted 
                            = VL_SHIFTRS_III(32,32,32, vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__biased, 6U);
                        __Vdlyvval__nn_accelerator__DOT__act_l2__v41 
                            = (VL_GTES_III(1,32,32, 0U, vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__biased)
                                ? 0U : (VL_LTS_III(1,32,32, 0x7fU, vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__shifted)
                                         ? 0x7fU : 
                                        (0xffU & vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__shifted)));
                        __Vdlyvset__nn_accelerator__DOT__act_l2__v41 = 1U;
                        vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__biased 
                            = (vlTOPp->nn_accelerator__DOT__pe_accs[0x2aU] 
                               + vlTOPp->nn_accelerator__DOT__b_l2
                               [0x2aU]);
                        vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__shifted 
                            = VL_SHIFTRS_III(32,32,32, vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__biased, 6U);
                        __Vdlyvval__nn_accelerator__DOT__act_l2__v42 
                            = (VL_GTES_III(1,32,32, 0U, vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__biased)
                                ? 0U : (VL_LTS_III(1,32,32, 0x7fU, vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__shifted)
                                         ? 0x7fU : 
                                        (0xffU & vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__shifted)));
                        __Vdlyvset__nn_accelerator__DOT__act_l2__v42 = 1U;
                        vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__biased 
                            = (vlTOPp->nn_accelerator__DOT__pe_accs[0x2bU] 
                               + vlTOPp->nn_accelerator__DOT__b_l2
                               [0x2bU]);
                        vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__shifted 
                            = VL_SHIFTRS_III(32,32,32, vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__biased, 6U);
                        __Vdlyvval__nn_accelerator__DOT__act_l2__v43 
                            = (VL_GTES_III(1,32,32, 0U, vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__biased)
                                ? 0U : (VL_LTS_III(1,32,32, 0x7fU, vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__shifted)
                                         ? 0x7fU : 
                                        (0xffU & vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__shifted)));
                        __Vdlyvset__nn_accelerator__DOT__act_l2__v43 = 1U;
                        vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__biased 
                            = (vlTOPp->nn_accelerator__DOT__pe_accs[0x2cU] 
                               + vlTOPp->nn_accelerator__DOT__b_l2
                               [0x2cU]);
                        vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__shifted 
                            = VL_SHIFTRS_III(32,32,32, vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__biased, 6U);
                        __Vdlyvval__nn_accelerator__DOT__act_l2__v44 
                            = (VL_GTES_III(1,32,32, 0U, vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__biased)
                                ? 0U : (VL_LTS_III(1,32,32, 0x7fU, vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__shifted)
                                         ? 0x7fU : 
                                        (0xffU & vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__shifted)));
                        __Vdlyvset__nn_accelerator__DOT__act_l2__v44 = 1U;
                        vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__biased 
                            = (vlTOPp->nn_accelerator__DOT__pe_accs[0x2dU] 
                               + vlTOPp->nn_accelerator__DOT__b_l2
                               [0x2dU]);
                        vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__shifted 
                            = VL_SHIFTRS_III(32,32,32, vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__biased, 6U);
                        __Vdlyvval__nn_accelerator__DOT__act_l2__v45 
                            = (VL_GTES_III(1,32,32, 0U, vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__biased)
                                ? 0U : (VL_LTS_III(1,32,32, 0x7fU, vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__shifted)
                                         ? 0x7fU : 
                                        (0xffU & vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__shifted)));
                        __Vdlyvset__nn_accelerator__DOT__act_l2__v45 = 1U;
                        vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__biased 
                            = (vlTOPp->nn_accelerator__DOT__pe_accs[0x2eU] 
                               + vlTOPp->nn_accelerator__DOT__b_l2
                               [0x2eU]);
                        vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__shifted 
                            = VL_SHIFTRS_III(32,32,32, vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__biased, 6U);
                        __Vdlyvval__nn_accelerator__DOT__act_l2__v46 
                            = (VL_GTES_III(1,32,32, 0U, vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__biased)
                                ? 0U : (VL_LTS_III(1,32,32, 0x7fU, vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__shifted)
                                         ? 0x7fU : 
                                        (0xffU & vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__shifted)));
                        __Vdlyvset__nn_accelerator__DOT__act_l2__v46 = 1U;
                        vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__biased 
                            = (vlTOPp->nn_accelerator__DOT__pe_accs[0x2fU] 
                               + vlTOPp->nn_accelerator__DOT__b_l2
                               [0x2fU]);
                        vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__shifted 
                            = VL_SHIFTRS_III(32,32,32, vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__biased, 6U);
                        __Vdlyvval__nn_accelerator__DOT__act_l2__v47 
                            = (VL_GTES_III(1,32,32, 0U, vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__biased)
                                ? 0U : (VL_LTS_III(1,32,32, 0x7fU, vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__shifted)
                                         ? 0x7fU : 
                                        (0xffU & vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__shifted)));
                        __Vdlyvset__nn_accelerator__DOT__act_l2__v47 = 1U;
                        vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__biased 
                            = (vlTOPp->nn_accelerator__DOT__pe_accs[0x30U] 
                               + vlTOPp->nn_accelerator__DOT__b_l2
                               [0x30U]);
                        vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__shifted 
                            = VL_SHIFTRS_III(32,32,32, vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__biased, 6U);
                        __Vdlyvval__nn_accelerator__DOT__act_l2__v48 
                            = (VL_GTES_III(1,32,32, 0U, vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__biased)
                                ? 0U : (VL_LTS_III(1,32,32, 0x7fU, vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__shifted)
                                         ? 0x7fU : 
                                        (0xffU & vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__shifted)));
                        __Vdlyvset__nn_accelerator__DOT__act_l2__v48 = 1U;
                        vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__biased 
                            = (vlTOPp->nn_accelerator__DOT__pe_accs[0x31U] 
                               + vlTOPp->nn_accelerator__DOT__b_l2
                               [0x31U]);
                        vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__shifted 
                            = VL_SHIFTRS_III(32,32,32, vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__biased, 6U);
                        __Vdlyvval__nn_accelerator__DOT__act_l2__v49 
                            = (VL_GTES_III(1,32,32, 0U, vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__biased)
                                ? 0U : (VL_LTS_III(1,32,32, 0x7fU, vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__shifted)
                                         ? 0x7fU : 
                                        (0xffU & vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__shifted)));
                        __Vdlyvset__nn_accelerator__DOT__act_l2__v49 = 1U;
                        vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__biased 
                            = (vlTOPp->nn_accelerator__DOT__pe_accs[0x32U] 
                               + vlTOPp->nn_accelerator__DOT__b_l2
                               [0x32U]);
                        vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__shifted 
                            = VL_SHIFTRS_III(32,32,32, vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__biased, 6U);
                        __Vdlyvval__nn_accelerator__DOT__act_l2__v50 
                            = (VL_GTES_III(1,32,32, 0U, vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__biased)
                                ? 0U : (VL_LTS_III(1,32,32, 0x7fU, vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__shifted)
                                         ? 0x7fU : 
                                        (0xffU & vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__shifted)));
                        __Vdlyvset__nn_accelerator__DOT__act_l2__v50 = 1U;
                        vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__biased 
                            = (vlTOPp->nn_accelerator__DOT__pe_accs[0x33U] 
                               + vlTOPp->nn_accelerator__DOT__b_l2
                               [0x33U]);
                        vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__shifted 
                            = VL_SHIFTRS_III(32,32,32, vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__biased, 6U);
                        __Vdlyvval__nn_accelerator__DOT__act_l2__v51 
                            = (VL_GTES_III(1,32,32, 0U, vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__biased)
                                ? 0U : (VL_LTS_III(1,32,32, 0x7fU, vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__shifted)
                                         ? 0x7fU : 
                                        (0xffU & vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__shifted)));
                        __Vdlyvset__nn_accelerator__DOT__act_l2__v51 = 1U;
                        vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__biased 
                            = (vlTOPp->nn_accelerator__DOT__pe_accs[0x34U] 
                               + vlTOPp->nn_accelerator__DOT__b_l2
                               [0x34U]);
                        vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__shifted 
                            = VL_SHIFTRS_III(32,32,32, vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__biased, 6U);
                        __Vdlyvval__nn_accelerator__DOT__act_l2__v52 
                            = (VL_GTES_III(1,32,32, 0U, vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__biased)
                                ? 0U : (VL_LTS_III(1,32,32, 0x7fU, vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__shifted)
                                         ? 0x7fU : 
                                        (0xffU & vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__shifted)));
                        __Vdlyvset__nn_accelerator__DOT__act_l2__v52 = 1U;
                        vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__biased 
                            = (vlTOPp->nn_accelerator__DOT__pe_accs[0x35U] 
                               + vlTOPp->nn_accelerator__DOT__b_l2
                               [0x35U]);
                        vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__shifted 
                            = VL_SHIFTRS_III(32,32,32, vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__biased, 6U);
                        __Vdlyvval__nn_accelerator__DOT__act_l2__v53 
                            = (VL_GTES_III(1,32,32, 0U, vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__biased)
                                ? 0U : (VL_LTS_III(1,32,32, 0x7fU, vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__shifted)
                                         ? 0x7fU : 
                                        (0xffU & vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__shifted)));
                        __Vdlyvset__nn_accelerator__DOT__act_l2__v53 = 1U;
                        vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__biased 
                            = (vlTOPp->nn_accelerator__DOT__pe_accs[0x36U] 
                               + vlTOPp->nn_accelerator__DOT__b_l2
                               [0x36U]);
                        vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__shifted 
                            = VL_SHIFTRS_III(32,32,32, vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__biased, 6U);
                        __Vdlyvval__nn_accelerator__DOT__act_l2__v54 
                            = (VL_GTES_III(1,32,32, 0U, vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__biased)
                                ? 0U : (VL_LTS_III(1,32,32, 0x7fU, vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__shifted)
                                         ? 0x7fU : 
                                        (0xffU & vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__shifted)));
                        __Vdlyvset__nn_accelerator__DOT__act_l2__v54 = 1U;
                        vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__biased 
                            = (vlTOPp->nn_accelerator__DOT__pe_accs[0x37U] 
                               + vlTOPp->nn_accelerator__DOT__b_l2
                               [0x37U]);
                        vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__shifted 
                            = VL_SHIFTRS_III(32,32,32, vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__biased, 6U);
                        __Vdlyvval__nn_accelerator__DOT__act_l2__v55 
                            = (VL_GTES_III(1,32,32, 0U, vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__biased)
                                ? 0U : (VL_LTS_III(1,32,32, 0x7fU, vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__shifted)
                                         ? 0x7fU : 
                                        (0xffU & vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__shifted)));
                        __Vdlyvset__nn_accelerator__DOT__act_l2__v55 = 1U;
                        vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__biased 
                            = (vlTOPp->nn_accelerator__DOT__pe_accs[0x38U] 
                               + vlTOPp->nn_accelerator__DOT__b_l2
                               [0x38U]);
                        vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__shifted 
                            = VL_SHIFTRS_III(32,32,32, vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__biased, 6U);
                        __Vdlyvval__nn_accelerator__DOT__act_l2__v56 
                            = (VL_GTES_III(1,32,32, 0U, vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__biased)
                                ? 0U : (VL_LTS_III(1,32,32, 0x7fU, vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__shifted)
                                         ? 0x7fU : 
                                        (0xffU & vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__shifted)));
                        __Vdlyvset__nn_accelerator__DOT__act_l2__v56 = 1U;
                        vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__biased 
                            = (vlTOPp->nn_accelerator__DOT__pe_accs[0x39U] 
                               + vlTOPp->nn_accelerator__DOT__b_l2
                               [0x39U]);
                        vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__shifted 
                            = VL_SHIFTRS_III(32,32,32, vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__biased, 6U);
                        __Vdlyvval__nn_accelerator__DOT__act_l2__v57 
                            = (VL_GTES_III(1,32,32, 0U, vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__biased)
                                ? 0U : (VL_LTS_III(1,32,32, 0x7fU, vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__shifted)
                                         ? 0x7fU : 
                                        (0xffU & vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__shifted)));
                        __Vdlyvset__nn_accelerator__DOT__act_l2__v57 = 1U;
                        vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__biased 
                            = (vlTOPp->nn_accelerator__DOT__pe_accs[0x3aU] 
                               + vlTOPp->nn_accelerator__DOT__b_l2
                               [0x3aU]);
                        vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__shifted 
                            = VL_SHIFTRS_III(32,32,32, vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__biased, 6U);
                        __Vdlyvval__nn_accelerator__DOT__act_l2__v58 
                            = (VL_GTES_III(1,32,32, 0U, vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__biased)
                                ? 0U : (VL_LTS_III(1,32,32, 0x7fU, vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__shifted)
                                         ? 0x7fU : 
                                        (0xffU & vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__shifted)));
                        __Vdlyvset__nn_accelerator__DOT__act_l2__v58 = 1U;
                        vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__biased 
                            = (vlTOPp->nn_accelerator__DOT__pe_accs[0x3bU] 
                               + vlTOPp->nn_accelerator__DOT__b_l2
                               [0x3bU]);
                        vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__shifted 
                            = VL_SHIFTRS_III(32,32,32, vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__biased, 6U);
                        __Vdlyvval__nn_accelerator__DOT__act_l2__v59 
                            = (VL_GTES_III(1,32,32, 0U, vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__biased)
                                ? 0U : (VL_LTS_III(1,32,32, 0x7fU, vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__shifted)
                                         ? 0x7fU : 
                                        (0xffU & vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__shifted)));
                        __Vdlyvset__nn_accelerator__DOT__act_l2__v59 = 1U;
                        vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__biased 
                            = (vlTOPp->nn_accelerator__DOT__pe_accs[0x3cU] 
                               + vlTOPp->nn_accelerator__DOT__b_l2
                               [0x3cU]);
                        vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__shifted 
                            = VL_SHIFTRS_III(32,32,32, vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__biased, 6U);
                        __Vdlyvval__nn_accelerator__DOT__act_l2__v60 
                            = (VL_GTES_III(1,32,32, 0U, vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__biased)
                                ? 0U : (VL_LTS_III(1,32,32, 0x7fU, vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__shifted)
                                         ? 0x7fU : 
                                        (0xffU & vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__shifted)));
                        __Vdlyvset__nn_accelerator__DOT__act_l2__v60 = 1U;
                        vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__biased 
                            = (vlTOPp->nn_accelerator__DOT__pe_accs[0x3dU] 
                               + vlTOPp->nn_accelerator__DOT__b_l2
                               [0x3dU]);
                        vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__shifted 
                            = VL_SHIFTRS_III(32,32,32, vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__biased, 6U);
                        __Vdlyvval__nn_accelerator__DOT__act_l2__v61 
                            = (VL_GTES_III(1,32,32, 0U, vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__biased)
                                ? 0U : (VL_LTS_III(1,32,32, 0x7fU, vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__shifted)
                                         ? 0x7fU : 
                                        (0xffU & vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__shifted)));
                        __Vdlyvset__nn_accelerator__DOT__act_l2__v61 = 1U;
                        vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__biased 
                            = (vlTOPp->nn_accelerator__DOT__pe_accs[0x3eU] 
                               + vlTOPp->nn_accelerator__DOT__b_l2
                               [0x3eU]);
                        vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__shifted 
                            = VL_SHIFTRS_III(32,32,32, vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__biased, 6U);
                        __Vdlyvval__nn_accelerator__DOT__act_l2__v62 
                            = (VL_GTES_III(1,32,32, 0U, vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__biased)
                                ? 0U : (VL_LTS_III(1,32,32, 0x7fU, vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__shifted)
                                         ? 0x7fU : 
                                        (0xffU & vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__shifted)));
                        __Vdlyvset__nn_accelerator__DOT__act_l2__v62 = 1U;
                        vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__biased 
                            = (vlTOPp->nn_accelerator__DOT__pe_accs[0x3fU] 
                               + vlTOPp->nn_accelerator__DOT__b_l2
                               [0x3fU]);
                        vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__shifted 
                            = VL_SHIFTRS_III(32,32,32, vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__biased, 6U);
                        __Vdlyvval__nn_accelerator__DOT__act_l2__v63 
                            = (VL_GTES_III(1,32,32, 0U, vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__biased)
                                ? 0U : (VL_LTS_III(1,32,32, 0x7fU, vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__shifted)
                                         ? 0x7fU : 
                                        (0xffU & vlTOPp->nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__shifted)));
                        __Vdlyvset__nn_accelerator__DOT__act_l2__v63 = 1U;
                    } else {
                        vlTOPp->nn_accelerator__DOT__pe_en = 1U;
                        vlTOPp->nn_accelerator__DOT__pe_act_in 
                            = vlTOPp->nn_accelerator__DOT__act_l1
                            [(0x3fU & (IData)(vlTOPp->nn_accelerator__DOT__col_cnt))];
                        vlTOPp->nn_accelerator__DOT__pe_weights[0U] 
                            = vlTOPp->nn_accelerator__DOT__w_l2_cols
                            [(0x3fU & (IData)(vlTOPp->nn_accelerator__DOT__col_cnt))][0U];
                        vlTOPp->nn_accelerator__DOT__pe_weights[1U] 
                            = vlTOPp->nn_accelerator__DOT__w_l2_cols
                            [(0x3fU & (IData)(vlTOPp->nn_accelerator__DOT__col_cnt))][1U];
                        vlTOPp->nn_accelerator__DOT__pe_weights[2U] 
                            = vlTOPp->nn_accelerator__DOT__w_l2_cols
                            [(0x3fU & (IData)(vlTOPp->nn_accelerator__DOT__col_cnt))][2U];
                        vlTOPp->nn_accelerator__DOT__pe_weights[3U] 
                            = vlTOPp->nn_accelerator__DOT__w_l2_cols
                            [(0x3fU & (IData)(vlTOPp->nn_accelerator__DOT__col_cnt))][3U];
                        vlTOPp->nn_accelerator__DOT__pe_weights[4U] 
                            = vlTOPp->nn_accelerator__DOT__w_l2_cols
                            [(0x3fU & (IData)(vlTOPp->nn_accelerator__DOT__col_cnt))][4U];
                        vlTOPp->nn_accelerator__DOT__pe_weights[5U] 
                            = vlTOPp->nn_accelerator__DOT__w_l2_cols
                            [(0x3fU & (IData)(vlTOPp->nn_accelerator__DOT__col_cnt))][5U];
                        vlTOPp->nn_accelerator__DOT__pe_weights[6U] 
                            = vlTOPp->nn_accelerator__DOT__w_l2_cols
                            [(0x3fU & (IData)(vlTOPp->nn_accelerator__DOT__col_cnt))][6U];
                        vlTOPp->nn_accelerator__DOT__pe_weights[7U] 
                            = vlTOPp->nn_accelerator__DOT__w_l2_cols
                            [(0x3fU & (IData)(vlTOPp->nn_accelerator__DOT__col_cnt))][7U];
                        vlTOPp->nn_accelerator__DOT__pe_weights[8U] 
                            = vlTOPp->nn_accelerator__DOT__w_l2_cols
                            [(0x3fU & (IData)(vlTOPp->nn_accelerator__DOT__col_cnt))][8U];
                        vlTOPp->nn_accelerator__DOT__pe_weights[9U] 
                            = vlTOPp->nn_accelerator__DOT__w_l2_cols
                            [(0x3fU & (IData)(vlTOPp->nn_accelerator__DOT__col_cnt))][9U];
                        vlTOPp->nn_accelerator__DOT__pe_weights[0xaU] 
                            = vlTOPp->nn_accelerator__DOT__w_l2_cols
                            [(0x3fU & (IData)(vlTOPp->nn_accelerator__DOT__col_cnt))][0xaU];
                        vlTOPp->nn_accelerator__DOT__pe_weights[0xbU] 
                            = vlTOPp->nn_accelerator__DOT__w_l2_cols
                            [(0x3fU & (IData)(vlTOPp->nn_accelerator__DOT__col_cnt))][0xbU];
                        vlTOPp->nn_accelerator__DOT__pe_weights[0xcU] 
                            = vlTOPp->nn_accelerator__DOT__w_l2_cols
                            [(0x3fU & (IData)(vlTOPp->nn_accelerator__DOT__col_cnt))][0xcU];
                        vlTOPp->nn_accelerator__DOT__pe_weights[0xdU] 
                            = vlTOPp->nn_accelerator__DOT__w_l2_cols
                            [(0x3fU & (IData)(vlTOPp->nn_accelerator__DOT__col_cnt))][0xdU];
                        vlTOPp->nn_accelerator__DOT__pe_weights[0xeU] 
                            = vlTOPp->nn_accelerator__DOT__w_l2_cols
                            [(0x3fU & (IData)(vlTOPp->nn_accelerator__DOT__col_cnt))][0xeU];
                        vlTOPp->nn_accelerator__DOT__pe_weights[0xfU] 
                            = vlTOPp->nn_accelerator__DOT__w_l2_cols
                            [(0x3fU & (IData)(vlTOPp->nn_accelerator__DOT__col_cnt))][0xfU];
                        if ((0x3fU == (IData)(vlTOPp->nn_accelerator__DOT__col_cnt))) {
                            __Vdly__nn_accelerator__DOT__col_cnt = 0U;
                            __Vdly__nn_accelerator__DOT__state = 0xdU;
                        } else {
                            __Vdly__nn_accelerator__DOT__col_cnt 
                                = (0x7fU & ((IData)(1U) 
                                            + (IData)(vlTOPp->nn_accelerator__DOT__col_cnt)));
                        }
                    }
                } else {
                    if ((1U & (IData)(vlTOPp->nn_accelerator__DOT__state))) {
                        __Vdly__nn_accelerator__DOT__col_cnt = 0U;
                        vlTOPp->nn_accelerator__DOT__pe_clr = 1U;
                        __Vdly__nn_accelerator__DOT__state = 6U;
                    } else {
                        vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__biased 
                            = (vlTOPp->nn_accelerator__DOT__pe_accs[0U] 
                               + vlTOPp->nn_accelerator__DOT__b_l1
                               [0U]);
                        vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__shifted 
                            = VL_SHIFTRS_III(32,32,32, vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__biased, 6U);
                        __Vdly__nn_accelerator__DOT__state = 5U;
                        __Vdlyvval__nn_accelerator__DOT__act_l1__v0 
                            = (VL_GTES_III(1,32,32, 0U, vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__biased)
                                ? 0U : (VL_LTS_III(1,32,32, 0x7fU, vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__shifted)
                                         ? 0x7fU : 
                                        (0xffU & vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__shifted)));
                        __Vdlyvset__nn_accelerator__DOT__act_l1__v0 = 1U;
                        vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__biased 
                            = (vlTOPp->nn_accelerator__DOT__pe_accs[1U] 
                               + vlTOPp->nn_accelerator__DOT__b_l1
                               [1U]);
                        vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__shifted 
                            = VL_SHIFTRS_III(32,32,32, vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__biased, 6U);
                        __Vdlyvval__nn_accelerator__DOT__act_l1__v1 
                            = (VL_GTES_III(1,32,32, 0U, vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__biased)
                                ? 0U : (VL_LTS_III(1,32,32, 0x7fU, vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__shifted)
                                         ? 0x7fU : 
                                        (0xffU & vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__shifted)));
                        __Vdlyvset__nn_accelerator__DOT__act_l1__v1 = 1U;
                        vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__biased 
                            = (vlTOPp->nn_accelerator__DOT__pe_accs[2U] 
                               + vlTOPp->nn_accelerator__DOT__b_l1
                               [2U]);
                        vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__shifted 
                            = VL_SHIFTRS_III(32,32,32, vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__biased, 6U);
                        __Vdlyvval__nn_accelerator__DOT__act_l1__v2 
                            = (VL_GTES_III(1,32,32, 0U, vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__biased)
                                ? 0U : (VL_LTS_III(1,32,32, 0x7fU, vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__shifted)
                                         ? 0x7fU : 
                                        (0xffU & vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__shifted)));
                        __Vdlyvset__nn_accelerator__DOT__act_l1__v2 = 1U;
                        vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__biased 
                            = (vlTOPp->nn_accelerator__DOT__pe_accs[3U] 
                               + vlTOPp->nn_accelerator__DOT__b_l1
                               [3U]);
                        vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__shifted 
                            = VL_SHIFTRS_III(32,32,32, vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__biased, 6U);
                        __Vdlyvval__nn_accelerator__DOT__act_l1__v3 
                            = (VL_GTES_III(1,32,32, 0U, vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__biased)
                                ? 0U : (VL_LTS_III(1,32,32, 0x7fU, vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__shifted)
                                         ? 0x7fU : 
                                        (0xffU & vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__shifted)));
                        __Vdlyvset__nn_accelerator__DOT__act_l1__v3 = 1U;
                        vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__biased 
                            = (vlTOPp->nn_accelerator__DOT__pe_accs[4U] 
                               + vlTOPp->nn_accelerator__DOT__b_l1
                               [4U]);
                        vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__shifted 
                            = VL_SHIFTRS_III(32,32,32, vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__biased, 6U);
                        __Vdlyvval__nn_accelerator__DOT__act_l1__v4 
                            = (VL_GTES_III(1,32,32, 0U, vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__biased)
                                ? 0U : (VL_LTS_III(1,32,32, 0x7fU, vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__shifted)
                                         ? 0x7fU : 
                                        (0xffU & vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__shifted)));
                        __Vdlyvset__nn_accelerator__DOT__act_l1__v4 = 1U;
                        vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__biased 
                            = (vlTOPp->nn_accelerator__DOT__pe_accs[5U] 
                               + vlTOPp->nn_accelerator__DOT__b_l1
                               [5U]);
                        vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__shifted 
                            = VL_SHIFTRS_III(32,32,32, vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__biased, 6U);
                        __Vdlyvval__nn_accelerator__DOT__act_l1__v5 
                            = (VL_GTES_III(1,32,32, 0U, vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__biased)
                                ? 0U : (VL_LTS_III(1,32,32, 0x7fU, vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__shifted)
                                         ? 0x7fU : 
                                        (0xffU & vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__shifted)));
                        __Vdlyvset__nn_accelerator__DOT__act_l1__v5 = 1U;
                        vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__biased 
                            = (vlTOPp->nn_accelerator__DOT__pe_accs[6U] 
                               + vlTOPp->nn_accelerator__DOT__b_l1
                               [6U]);
                        vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__shifted 
                            = VL_SHIFTRS_III(32,32,32, vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__biased, 6U);
                        __Vdlyvval__nn_accelerator__DOT__act_l1__v6 
                            = (VL_GTES_III(1,32,32, 0U, vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__biased)
                                ? 0U : (VL_LTS_III(1,32,32, 0x7fU, vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__shifted)
                                         ? 0x7fU : 
                                        (0xffU & vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__shifted)));
                        __Vdlyvset__nn_accelerator__DOT__act_l1__v6 = 1U;
                        vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__biased 
                            = (vlTOPp->nn_accelerator__DOT__pe_accs[7U] 
                               + vlTOPp->nn_accelerator__DOT__b_l1
                               [7U]);
                        vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__shifted 
                            = VL_SHIFTRS_III(32,32,32, vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__biased, 6U);
                        __Vdlyvval__nn_accelerator__DOT__act_l1__v7 
                            = (VL_GTES_III(1,32,32, 0U, vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__biased)
                                ? 0U : (VL_LTS_III(1,32,32, 0x7fU, vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__shifted)
                                         ? 0x7fU : 
                                        (0xffU & vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__shifted)));
                        __Vdlyvset__nn_accelerator__DOT__act_l1__v7 = 1U;
                        vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__biased 
                            = (vlTOPp->nn_accelerator__DOT__pe_accs[8U] 
                               + vlTOPp->nn_accelerator__DOT__b_l1
                               [8U]);
                        vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__shifted 
                            = VL_SHIFTRS_III(32,32,32, vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__biased, 6U);
                        __Vdlyvval__nn_accelerator__DOT__act_l1__v8 
                            = (VL_GTES_III(1,32,32, 0U, vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__biased)
                                ? 0U : (VL_LTS_III(1,32,32, 0x7fU, vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__shifted)
                                         ? 0x7fU : 
                                        (0xffU & vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__shifted)));
                        __Vdlyvset__nn_accelerator__DOT__act_l1__v8 = 1U;
                        vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__biased 
                            = (vlTOPp->nn_accelerator__DOT__pe_accs[9U] 
                               + vlTOPp->nn_accelerator__DOT__b_l1
                               [9U]);
                        vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__shifted 
                            = VL_SHIFTRS_III(32,32,32, vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__biased, 6U);
                        __Vdlyvval__nn_accelerator__DOT__act_l1__v9 
                            = (VL_GTES_III(1,32,32, 0U, vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__biased)
                                ? 0U : (VL_LTS_III(1,32,32, 0x7fU, vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__shifted)
                                         ? 0x7fU : 
                                        (0xffU & vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__shifted)));
                        __Vdlyvset__nn_accelerator__DOT__act_l1__v9 = 1U;
                        vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__biased 
                            = (vlTOPp->nn_accelerator__DOT__pe_accs[0xaU] 
                               + vlTOPp->nn_accelerator__DOT__b_l1
                               [0xaU]);
                        vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__shifted 
                            = VL_SHIFTRS_III(32,32,32, vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__biased, 6U);
                        __Vdlyvval__nn_accelerator__DOT__act_l1__v10 
                            = (VL_GTES_III(1,32,32, 0U, vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__biased)
                                ? 0U : (VL_LTS_III(1,32,32, 0x7fU, vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__shifted)
                                         ? 0x7fU : 
                                        (0xffU & vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__shifted)));
                        __Vdlyvset__nn_accelerator__DOT__act_l1__v10 = 1U;
                        vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__biased 
                            = (vlTOPp->nn_accelerator__DOT__pe_accs[0xbU] 
                               + vlTOPp->nn_accelerator__DOT__b_l1
                               [0xbU]);
                        vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__shifted 
                            = VL_SHIFTRS_III(32,32,32, vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__biased, 6U);
                        __Vdlyvval__nn_accelerator__DOT__act_l1__v11 
                            = (VL_GTES_III(1,32,32, 0U, vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__biased)
                                ? 0U : (VL_LTS_III(1,32,32, 0x7fU, vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__shifted)
                                         ? 0x7fU : 
                                        (0xffU & vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__shifted)));
                        __Vdlyvset__nn_accelerator__DOT__act_l1__v11 = 1U;
                        vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__biased 
                            = (vlTOPp->nn_accelerator__DOT__pe_accs[0xcU] 
                               + vlTOPp->nn_accelerator__DOT__b_l1
                               [0xcU]);
                        vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__shifted 
                            = VL_SHIFTRS_III(32,32,32, vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__biased, 6U);
                        __Vdlyvval__nn_accelerator__DOT__act_l1__v12 
                            = (VL_GTES_III(1,32,32, 0U, vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__biased)
                                ? 0U : (VL_LTS_III(1,32,32, 0x7fU, vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__shifted)
                                         ? 0x7fU : 
                                        (0xffU & vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__shifted)));
                        __Vdlyvset__nn_accelerator__DOT__act_l1__v12 = 1U;
                        vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__biased 
                            = (vlTOPp->nn_accelerator__DOT__pe_accs[0xdU] 
                               + vlTOPp->nn_accelerator__DOT__b_l1
                               [0xdU]);
                        vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__shifted 
                            = VL_SHIFTRS_III(32,32,32, vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__biased, 6U);
                        __Vdlyvval__nn_accelerator__DOT__act_l1__v13 
                            = (VL_GTES_III(1,32,32, 0U, vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__biased)
                                ? 0U : (VL_LTS_III(1,32,32, 0x7fU, vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__shifted)
                                         ? 0x7fU : 
                                        (0xffU & vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__shifted)));
                        __Vdlyvset__nn_accelerator__DOT__act_l1__v13 = 1U;
                        vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__biased 
                            = (vlTOPp->nn_accelerator__DOT__pe_accs[0xeU] 
                               + vlTOPp->nn_accelerator__DOT__b_l1
                               [0xeU]);
                        vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__shifted 
                            = VL_SHIFTRS_III(32,32,32, vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__biased, 6U);
                        __Vdlyvval__nn_accelerator__DOT__act_l1__v14 
                            = (VL_GTES_III(1,32,32, 0U, vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__biased)
                                ? 0U : (VL_LTS_III(1,32,32, 0x7fU, vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__shifted)
                                         ? 0x7fU : 
                                        (0xffU & vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__shifted)));
                        __Vdlyvset__nn_accelerator__DOT__act_l1__v14 = 1U;
                        vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__biased 
                            = (vlTOPp->nn_accelerator__DOT__pe_accs[0xfU] 
                               + vlTOPp->nn_accelerator__DOT__b_l1
                               [0xfU]);
                        vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__shifted 
                            = VL_SHIFTRS_III(32,32,32, vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__biased, 6U);
                        __Vdlyvval__nn_accelerator__DOT__act_l1__v15 
                            = (VL_GTES_III(1,32,32, 0U, vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__biased)
                                ? 0U : (VL_LTS_III(1,32,32, 0x7fU, vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__shifted)
                                         ? 0x7fU : 
                                        (0xffU & vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__shifted)));
                        __Vdlyvset__nn_accelerator__DOT__act_l1__v15 = 1U;
                        vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__biased 
                            = (vlTOPp->nn_accelerator__DOT__pe_accs[0x10U] 
                               + vlTOPp->nn_accelerator__DOT__b_l1
                               [0x10U]);
                        vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__shifted 
                            = VL_SHIFTRS_III(32,32,32, vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__biased, 6U);
                        __Vdlyvval__nn_accelerator__DOT__act_l1__v16 
                            = (VL_GTES_III(1,32,32, 0U, vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__biased)
                                ? 0U : (VL_LTS_III(1,32,32, 0x7fU, vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__shifted)
                                         ? 0x7fU : 
                                        (0xffU & vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__shifted)));
                        __Vdlyvset__nn_accelerator__DOT__act_l1__v16 = 1U;
                        vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__biased 
                            = (vlTOPp->nn_accelerator__DOT__pe_accs[0x11U] 
                               + vlTOPp->nn_accelerator__DOT__b_l1
                               [0x11U]);
                        vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__shifted 
                            = VL_SHIFTRS_III(32,32,32, vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__biased, 6U);
                        __Vdlyvval__nn_accelerator__DOT__act_l1__v17 
                            = (VL_GTES_III(1,32,32, 0U, vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__biased)
                                ? 0U : (VL_LTS_III(1,32,32, 0x7fU, vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__shifted)
                                         ? 0x7fU : 
                                        (0xffU & vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__shifted)));
                        __Vdlyvset__nn_accelerator__DOT__act_l1__v17 = 1U;
                        vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__biased 
                            = (vlTOPp->nn_accelerator__DOT__pe_accs[0x12U] 
                               + vlTOPp->nn_accelerator__DOT__b_l1
                               [0x12U]);
                        vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__shifted 
                            = VL_SHIFTRS_III(32,32,32, vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__biased, 6U);
                        __Vdlyvval__nn_accelerator__DOT__act_l1__v18 
                            = (VL_GTES_III(1,32,32, 0U, vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__biased)
                                ? 0U : (VL_LTS_III(1,32,32, 0x7fU, vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__shifted)
                                         ? 0x7fU : 
                                        (0xffU & vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__shifted)));
                        __Vdlyvset__nn_accelerator__DOT__act_l1__v18 = 1U;
                        vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__biased 
                            = (vlTOPp->nn_accelerator__DOT__pe_accs[0x13U] 
                               + vlTOPp->nn_accelerator__DOT__b_l1
                               [0x13U]);
                        vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__shifted 
                            = VL_SHIFTRS_III(32,32,32, vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__biased, 6U);
                        __Vdlyvval__nn_accelerator__DOT__act_l1__v19 
                            = (VL_GTES_III(1,32,32, 0U, vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__biased)
                                ? 0U : (VL_LTS_III(1,32,32, 0x7fU, vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__shifted)
                                         ? 0x7fU : 
                                        (0xffU & vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__shifted)));
                        __Vdlyvset__nn_accelerator__DOT__act_l1__v19 = 1U;
                        vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__biased 
                            = (vlTOPp->nn_accelerator__DOT__pe_accs[0x14U] 
                               + vlTOPp->nn_accelerator__DOT__b_l1
                               [0x14U]);
                        vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__shifted 
                            = VL_SHIFTRS_III(32,32,32, vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__biased, 6U);
                        __Vdlyvval__nn_accelerator__DOT__act_l1__v20 
                            = (VL_GTES_III(1,32,32, 0U, vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__biased)
                                ? 0U : (VL_LTS_III(1,32,32, 0x7fU, vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__shifted)
                                         ? 0x7fU : 
                                        (0xffU & vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__shifted)));
                        __Vdlyvset__nn_accelerator__DOT__act_l1__v20 = 1U;
                        vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__biased 
                            = (vlTOPp->nn_accelerator__DOT__pe_accs[0x15U] 
                               + vlTOPp->nn_accelerator__DOT__b_l1
                               [0x15U]);
                        vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__shifted 
                            = VL_SHIFTRS_III(32,32,32, vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__biased, 6U);
                        __Vdlyvval__nn_accelerator__DOT__act_l1__v21 
                            = (VL_GTES_III(1,32,32, 0U, vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__biased)
                                ? 0U : (VL_LTS_III(1,32,32, 0x7fU, vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__shifted)
                                         ? 0x7fU : 
                                        (0xffU & vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__shifted)));
                        __Vdlyvset__nn_accelerator__DOT__act_l1__v21 = 1U;
                        vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__biased 
                            = (vlTOPp->nn_accelerator__DOT__pe_accs[0x16U] 
                               + vlTOPp->nn_accelerator__DOT__b_l1
                               [0x16U]);
                        vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__shifted 
                            = VL_SHIFTRS_III(32,32,32, vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__biased, 6U);
                        __Vdlyvval__nn_accelerator__DOT__act_l1__v22 
                            = (VL_GTES_III(1,32,32, 0U, vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__biased)
                                ? 0U : (VL_LTS_III(1,32,32, 0x7fU, vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__shifted)
                                         ? 0x7fU : 
                                        (0xffU & vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__shifted)));
                        __Vdlyvset__nn_accelerator__DOT__act_l1__v22 = 1U;
                        vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__biased 
                            = (vlTOPp->nn_accelerator__DOT__pe_accs[0x17U] 
                               + vlTOPp->nn_accelerator__DOT__b_l1
                               [0x17U]);
                        vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__shifted 
                            = VL_SHIFTRS_III(32,32,32, vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__biased, 6U);
                        __Vdlyvval__nn_accelerator__DOT__act_l1__v23 
                            = (VL_GTES_III(1,32,32, 0U, vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__biased)
                                ? 0U : (VL_LTS_III(1,32,32, 0x7fU, vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__shifted)
                                         ? 0x7fU : 
                                        (0xffU & vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__shifted)));
                        __Vdlyvset__nn_accelerator__DOT__act_l1__v23 = 1U;
                        vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__biased 
                            = (vlTOPp->nn_accelerator__DOT__pe_accs[0x18U] 
                               + vlTOPp->nn_accelerator__DOT__b_l1
                               [0x18U]);
                        vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__shifted 
                            = VL_SHIFTRS_III(32,32,32, vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__biased, 6U);
                        __Vdlyvval__nn_accelerator__DOT__act_l1__v24 
                            = (VL_GTES_III(1,32,32, 0U, vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__biased)
                                ? 0U : (VL_LTS_III(1,32,32, 0x7fU, vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__shifted)
                                         ? 0x7fU : 
                                        (0xffU & vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__shifted)));
                        __Vdlyvset__nn_accelerator__DOT__act_l1__v24 = 1U;
                        vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__biased 
                            = (vlTOPp->nn_accelerator__DOT__pe_accs[0x19U] 
                               + vlTOPp->nn_accelerator__DOT__b_l1
                               [0x19U]);
                        vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__shifted 
                            = VL_SHIFTRS_III(32,32,32, vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__biased, 6U);
                        __Vdlyvval__nn_accelerator__DOT__act_l1__v25 
                            = (VL_GTES_III(1,32,32, 0U, vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__biased)
                                ? 0U : (VL_LTS_III(1,32,32, 0x7fU, vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__shifted)
                                         ? 0x7fU : 
                                        (0xffU & vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__shifted)));
                        __Vdlyvset__nn_accelerator__DOT__act_l1__v25 = 1U;
                        vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__biased 
                            = (vlTOPp->nn_accelerator__DOT__pe_accs[0x1aU] 
                               + vlTOPp->nn_accelerator__DOT__b_l1
                               [0x1aU]);
                        vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__shifted 
                            = VL_SHIFTRS_III(32,32,32, vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__biased, 6U);
                        __Vdlyvval__nn_accelerator__DOT__act_l1__v26 
                            = (VL_GTES_III(1,32,32, 0U, vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__biased)
                                ? 0U : (VL_LTS_III(1,32,32, 0x7fU, vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__shifted)
                                         ? 0x7fU : 
                                        (0xffU & vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__shifted)));
                        __Vdlyvset__nn_accelerator__DOT__act_l1__v26 = 1U;
                        vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__biased 
                            = (vlTOPp->nn_accelerator__DOT__pe_accs[0x1bU] 
                               + vlTOPp->nn_accelerator__DOT__b_l1
                               [0x1bU]);
                        vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__shifted 
                            = VL_SHIFTRS_III(32,32,32, vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__biased, 6U);
                        __Vdlyvval__nn_accelerator__DOT__act_l1__v27 
                            = (VL_GTES_III(1,32,32, 0U, vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__biased)
                                ? 0U : (VL_LTS_III(1,32,32, 0x7fU, vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__shifted)
                                         ? 0x7fU : 
                                        (0xffU & vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__shifted)));
                        __Vdlyvset__nn_accelerator__DOT__act_l1__v27 = 1U;
                        vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__biased 
                            = (vlTOPp->nn_accelerator__DOT__pe_accs[0x1cU] 
                               + vlTOPp->nn_accelerator__DOT__b_l1
                               [0x1cU]);
                        vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__shifted 
                            = VL_SHIFTRS_III(32,32,32, vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__biased, 6U);
                        __Vdlyvval__nn_accelerator__DOT__act_l1__v28 
                            = (VL_GTES_III(1,32,32, 0U, vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__biased)
                                ? 0U : (VL_LTS_III(1,32,32, 0x7fU, vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__shifted)
                                         ? 0x7fU : 
                                        (0xffU & vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__shifted)));
                        __Vdlyvset__nn_accelerator__DOT__act_l1__v28 = 1U;
                        vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__biased 
                            = (vlTOPp->nn_accelerator__DOT__pe_accs[0x1dU] 
                               + vlTOPp->nn_accelerator__DOT__b_l1
                               [0x1dU]);
                        vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__shifted 
                            = VL_SHIFTRS_III(32,32,32, vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__biased, 6U);
                        __Vdlyvval__nn_accelerator__DOT__act_l1__v29 
                            = (VL_GTES_III(1,32,32, 0U, vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__biased)
                                ? 0U : (VL_LTS_III(1,32,32, 0x7fU, vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__shifted)
                                         ? 0x7fU : 
                                        (0xffU & vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__shifted)));
                        __Vdlyvset__nn_accelerator__DOT__act_l1__v29 = 1U;
                        vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__biased 
                            = (vlTOPp->nn_accelerator__DOT__pe_accs[0x1eU] 
                               + vlTOPp->nn_accelerator__DOT__b_l1
                               [0x1eU]);
                        vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__shifted 
                            = VL_SHIFTRS_III(32,32,32, vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__biased, 6U);
                        __Vdlyvval__nn_accelerator__DOT__act_l1__v30 
                            = (VL_GTES_III(1,32,32, 0U, vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__biased)
                                ? 0U : (VL_LTS_III(1,32,32, 0x7fU, vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__shifted)
                                         ? 0x7fU : 
                                        (0xffU & vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__shifted)));
                        __Vdlyvset__nn_accelerator__DOT__act_l1__v30 = 1U;
                        vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__biased 
                            = (vlTOPp->nn_accelerator__DOT__pe_accs[0x1fU] 
                               + vlTOPp->nn_accelerator__DOT__b_l1
                               [0x1fU]);
                        vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__shifted 
                            = VL_SHIFTRS_III(32,32,32, vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__biased, 6U);
                        __Vdlyvval__nn_accelerator__DOT__act_l1__v31 
                            = (VL_GTES_III(1,32,32, 0U, vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__biased)
                                ? 0U : (VL_LTS_III(1,32,32, 0x7fU, vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__shifted)
                                         ? 0x7fU : 
                                        (0xffU & vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__shifted)));
                        __Vdlyvset__nn_accelerator__DOT__act_l1__v31 = 1U;
                        vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__biased 
                            = (vlTOPp->nn_accelerator__DOT__pe_accs[0x20U] 
                               + vlTOPp->nn_accelerator__DOT__b_l1
                               [0x20U]);
                        vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__shifted 
                            = VL_SHIFTRS_III(32,32,32, vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__biased, 6U);
                        __Vdlyvval__nn_accelerator__DOT__act_l1__v32 
                            = (VL_GTES_III(1,32,32, 0U, vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__biased)
                                ? 0U : (VL_LTS_III(1,32,32, 0x7fU, vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__shifted)
                                         ? 0x7fU : 
                                        (0xffU & vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__shifted)));
                        __Vdlyvset__nn_accelerator__DOT__act_l1__v32 = 1U;
                        vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__biased 
                            = (vlTOPp->nn_accelerator__DOT__pe_accs[0x21U] 
                               + vlTOPp->nn_accelerator__DOT__b_l1
                               [0x21U]);
                        vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__shifted 
                            = VL_SHIFTRS_III(32,32,32, vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__biased, 6U);
                        __Vdlyvval__nn_accelerator__DOT__act_l1__v33 
                            = (VL_GTES_III(1,32,32, 0U, vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__biased)
                                ? 0U : (VL_LTS_III(1,32,32, 0x7fU, vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__shifted)
                                         ? 0x7fU : 
                                        (0xffU & vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__shifted)));
                        __Vdlyvset__nn_accelerator__DOT__act_l1__v33 = 1U;
                        vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__biased 
                            = (vlTOPp->nn_accelerator__DOT__pe_accs[0x22U] 
                               + vlTOPp->nn_accelerator__DOT__b_l1
                               [0x22U]);
                        vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__shifted 
                            = VL_SHIFTRS_III(32,32,32, vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__biased, 6U);
                        __Vdlyvval__nn_accelerator__DOT__act_l1__v34 
                            = (VL_GTES_III(1,32,32, 0U, vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__biased)
                                ? 0U : (VL_LTS_III(1,32,32, 0x7fU, vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__shifted)
                                         ? 0x7fU : 
                                        (0xffU & vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__shifted)));
                        __Vdlyvset__nn_accelerator__DOT__act_l1__v34 = 1U;
                        vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__biased 
                            = (vlTOPp->nn_accelerator__DOT__pe_accs[0x23U] 
                               + vlTOPp->nn_accelerator__DOT__b_l1
                               [0x23U]);
                        vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__shifted 
                            = VL_SHIFTRS_III(32,32,32, vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__biased, 6U);
                        __Vdlyvval__nn_accelerator__DOT__act_l1__v35 
                            = (VL_GTES_III(1,32,32, 0U, vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__biased)
                                ? 0U : (VL_LTS_III(1,32,32, 0x7fU, vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__shifted)
                                         ? 0x7fU : 
                                        (0xffU & vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__shifted)));
                        __Vdlyvset__nn_accelerator__DOT__act_l1__v35 = 1U;
                        vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__biased 
                            = (vlTOPp->nn_accelerator__DOT__pe_accs[0x24U] 
                               + vlTOPp->nn_accelerator__DOT__b_l1
                               [0x24U]);
                        vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__shifted 
                            = VL_SHIFTRS_III(32,32,32, vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__biased, 6U);
                        __Vdlyvval__nn_accelerator__DOT__act_l1__v36 
                            = (VL_GTES_III(1,32,32, 0U, vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__biased)
                                ? 0U : (VL_LTS_III(1,32,32, 0x7fU, vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__shifted)
                                         ? 0x7fU : 
                                        (0xffU & vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__shifted)));
                        __Vdlyvset__nn_accelerator__DOT__act_l1__v36 = 1U;
                        vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__biased 
                            = (vlTOPp->nn_accelerator__DOT__pe_accs[0x25U] 
                               + vlTOPp->nn_accelerator__DOT__b_l1
                               [0x25U]);
                        vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__shifted 
                            = VL_SHIFTRS_III(32,32,32, vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__biased, 6U);
                        __Vdlyvval__nn_accelerator__DOT__act_l1__v37 
                            = (VL_GTES_III(1,32,32, 0U, vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__biased)
                                ? 0U : (VL_LTS_III(1,32,32, 0x7fU, vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__shifted)
                                         ? 0x7fU : 
                                        (0xffU & vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__shifted)));
                        __Vdlyvset__nn_accelerator__DOT__act_l1__v37 = 1U;
                        vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__biased 
                            = (vlTOPp->nn_accelerator__DOT__pe_accs[0x26U] 
                               + vlTOPp->nn_accelerator__DOT__b_l1
                               [0x26U]);
                        vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__shifted 
                            = VL_SHIFTRS_III(32,32,32, vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__biased, 6U);
                        __Vdlyvval__nn_accelerator__DOT__act_l1__v38 
                            = (VL_GTES_III(1,32,32, 0U, vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__biased)
                                ? 0U : (VL_LTS_III(1,32,32, 0x7fU, vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__shifted)
                                         ? 0x7fU : 
                                        (0xffU & vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__shifted)));
                        __Vdlyvset__nn_accelerator__DOT__act_l1__v38 = 1U;
                        vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__biased 
                            = (vlTOPp->nn_accelerator__DOT__pe_accs[0x27U] 
                               + vlTOPp->nn_accelerator__DOT__b_l1
                               [0x27U]);
                        vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__shifted 
                            = VL_SHIFTRS_III(32,32,32, vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__biased, 6U);
                        __Vdlyvval__nn_accelerator__DOT__act_l1__v39 
                            = (VL_GTES_III(1,32,32, 0U, vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__biased)
                                ? 0U : (VL_LTS_III(1,32,32, 0x7fU, vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__shifted)
                                         ? 0x7fU : 
                                        (0xffU & vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__shifted)));
                        __Vdlyvset__nn_accelerator__DOT__act_l1__v39 = 1U;
                        vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__biased 
                            = (vlTOPp->nn_accelerator__DOT__pe_accs[0x28U] 
                               + vlTOPp->nn_accelerator__DOT__b_l1
                               [0x28U]);
                        vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__shifted 
                            = VL_SHIFTRS_III(32,32,32, vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__biased, 6U);
                        __Vdlyvval__nn_accelerator__DOT__act_l1__v40 
                            = (VL_GTES_III(1,32,32, 0U, vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__biased)
                                ? 0U : (VL_LTS_III(1,32,32, 0x7fU, vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__shifted)
                                         ? 0x7fU : 
                                        (0xffU & vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__shifted)));
                        __Vdlyvset__nn_accelerator__DOT__act_l1__v40 = 1U;
                        vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__biased 
                            = (vlTOPp->nn_accelerator__DOT__pe_accs[0x29U] 
                               + vlTOPp->nn_accelerator__DOT__b_l1
                               [0x29U]);
                        vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__shifted 
                            = VL_SHIFTRS_III(32,32,32, vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__biased, 6U);
                        __Vdlyvval__nn_accelerator__DOT__act_l1__v41 
                            = (VL_GTES_III(1,32,32, 0U, vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__biased)
                                ? 0U : (VL_LTS_III(1,32,32, 0x7fU, vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__shifted)
                                         ? 0x7fU : 
                                        (0xffU & vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__shifted)));
                        __Vdlyvset__nn_accelerator__DOT__act_l1__v41 = 1U;
                        vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__biased 
                            = (vlTOPp->nn_accelerator__DOT__pe_accs[0x2aU] 
                               + vlTOPp->nn_accelerator__DOT__b_l1
                               [0x2aU]);
                        vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__shifted 
                            = VL_SHIFTRS_III(32,32,32, vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__biased, 6U);
                        __Vdlyvval__nn_accelerator__DOT__act_l1__v42 
                            = (VL_GTES_III(1,32,32, 0U, vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__biased)
                                ? 0U : (VL_LTS_III(1,32,32, 0x7fU, vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__shifted)
                                         ? 0x7fU : 
                                        (0xffU & vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__shifted)));
                        __Vdlyvset__nn_accelerator__DOT__act_l1__v42 = 1U;
                        vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__biased 
                            = (vlTOPp->nn_accelerator__DOT__pe_accs[0x2bU] 
                               + vlTOPp->nn_accelerator__DOT__b_l1
                               [0x2bU]);
                        vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__shifted 
                            = VL_SHIFTRS_III(32,32,32, vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__biased, 6U);
                        __Vdlyvval__nn_accelerator__DOT__act_l1__v43 
                            = (VL_GTES_III(1,32,32, 0U, vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__biased)
                                ? 0U : (VL_LTS_III(1,32,32, 0x7fU, vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__shifted)
                                         ? 0x7fU : 
                                        (0xffU & vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__shifted)));
                        __Vdlyvset__nn_accelerator__DOT__act_l1__v43 = 1U;
                        vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__biased 
                            = (vlTOPp->nn_accelerator__DOT__pe_accs[0x2cU] 
                               + vlTOPp->nn_accelerator__DOT__b_l1
                               [0x2cU]);
                        vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__shifted 
                            = VL_SHIFTRS_III(32,32,32, vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__biased, 6U);
                        __Vdlyvval__nn_accelerator__DOT__act_l1__v44 
                            = (VL_GTES_III(1,32,32, 0U, vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__biased)
                                ? 0U : (VL_LTS_III(1,32,32, 0x7fU, vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__shifted)
                                         ? 0x7fU : 
                                        (0xffU & vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__shifted)));
                        __Vdlyvset__nn_accelerator__DOT__act_l1__v44 = 1U;
                        vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__biased 
                            = (vlTOPp->nn_accelerator__DOT__pe_accs[0x2dU] 
                               + vlTOPp->nn_accelerator__DOT__b_l1
                               [0x2dU]);
                        vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__shifted 
                            = VL_SHIFTRS_III(32,32,32, vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__biased, 6U);
                        __Vdlyvval__nn_accelerator__DOT__act_l1__v45 
                            = (VL_GTES_III(1,32,32, 0U, vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__biased)
                                ? 0U : (VL_LTS_III(1,32,32, 0x7fU, vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__shifted)
                                         ? 0x7fU : 
                                        (0xffU & vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__shifted)));
                        __Vdlyvset__nn_accelerator__DOT__act_l1__v45 = 1U;
                        vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__biased 
                            = (vlTOPp->nn_accelerator__DOT__pe_accs[0x2eU] 
                               + vlTOPp->nn_accelerator__DOT__b_l1
                               [0x2eU]);
                        vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__shifted 
                            = VL_SHIFTRS_III(32,32,32, vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__biased, 6U);
                        __Vdlyvval__nn_accelerator__DOT__act_l1__v46 
                            = (VL_GTES_III(1,32,32, 0U, vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__biased)
                                ? 0U : (VL_LTS_III(1,32,32, 0x7fU, vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__shifted)
                                         ? 0x7fU : 
                                        (0xffU & vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__shifted)));
                        __Vdlyvset__nn_accelerator__DOT__act_l1__v46 = 1U;
                        vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__biased 
                            = (vlTOPp->nn_accelerator__DOT__pe_accs[0x2fU] 
                               + vlTOPp->nn_accelerator__DOT__b_l1
                               [0x2fU]);
                        vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__shifted 
                            = VL_SHIFTRS_III(32,32,32, vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__biased, 6U);
                        __Vdlyvval__nn_accelerator__DOT__act_l1__v47 
                            = (VL_GTES_III(1,32,32, 0U, vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__biased)
                                ? 0U : (VL_LTS_III(1,32,32, 0x7fU, vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__shifted)
                                         ? 0x7fU : 
                                        (0xffU & vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__shifted)));
                        __Vdlyvset__nn_accelerator__DOT__act_l1__v47 = 1U;
                        vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__biased 
                            = (vlTOPp->nn_accelerator__DOT__pe_accs[0x30U] 
                               + vlTOPp->nn_accelerator__DOT__b_l1
                               [0x30U]);
                        vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__shifted 
                            = VL_SHIFTRS_III(32,32,32, vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__biased, 6U);
                        __Vdlyvval__nn_accelerator__DOT__act_l1__v48 
                            = (VL_GTES_III(1,32,32, 0U, vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__biased)
                                ? 0U : (VL_LTS_III(1,32,32, 0x7fU, vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__shifted)
                                         ? 0x7fU : 
                                        (0xffU & vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__shifted)));
                        __Vdlyvset__nn_accelerator__DOT__act_l1__v48 = 1U;
                        vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__biased 
                            = (vlTOPp->nn_accelerator__DOT__pe_accs[0x31U] 
                               + vlTOPp->nn_accelerator__DOT__b_l1
                               [0x31U]);
                        vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__shifted 
                            = VL_SHIFTRS_III(32,32,32, vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__biased, 6U);
                        __Vdlyvval__nn_accelerator__DOT__act_l1__v49 
                            = (VL_GTES_III(1,32,32, 0U, vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__biased)
                                ? 0U : (VL_LTS_III(1,32,32, 0x7fU, vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__shifted)
                                         ? 0x7fU : 
                                        (0xffU & vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__shifted)));
                        __Vdlyvset__nn_accelerator__DOT__act_l1__v49 = 1U;
                        vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__biased 
                            = (vlTOPp->nn_accelerator__DOT__pe_accs[0x32U] 
                               + vlTOPp->nn_accelerator__DOT__b_l1
                               [0x32U]);
                        vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__shifted 
                            = VL_SHIFTRS_III(32,32,32, vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__biased, 6U);
                        __Vdlyvval__nn_accelerator__DOT__act_l1__v50 
                            = (VL_GTES_III(1,32,32, 0U, vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__biased)
                                ? 0U : (VL_LTS_III(1,32,32, 0x7fU, vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__shifted)
                                         ? 0x7fU : 
                                        (0xffU & vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__shifted)));
                        __Vdlyvset__nn_accelerator__DOT__act_l1__v50 = 1U;
                        vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__biased 
                            = (vlTOPp->nn_accelerator__DOT__pe_accs[0x33U] 
                               + vlTOPp->nn_accelerator__DOT__b_l1
                               [0x33U]);
                        vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__shifted 
                            = VL_SHIFTRS_III(32,32,32, vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__biased, 6U);
                        __Vdlyvval__nn_accelerator__DOT__act_l1__v51 
                            = (VL_GTES_III(1,32,32, 0U, vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__biased)
                                ? 0U : (VL_LTS_III(1,32,32, 0x7fU, vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__shifted)
                                         ? 0x7fU : 
                                        (0xffU & vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__shifted)));
                        __Vdlyvset__nn_accelerator__DOT__act_l1__v51 = 1U;
                        vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__biased 
                            = (vlTOPp->nn_accelerator__DOT__pe_accs[0x34U] 
                               + vlTOPp->nn_accelerator__DOT__b_l1
                               [0x34U]);
                        vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__shifted 
                            = VL_SHIFTRS_III(32,32,32, vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__biased, 6U);
                        __Vdlyvval__nn_accelerator__DOT__act_l1__v52 
                            = (VL_GTES_III(1,32,32, 0U, vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__biased)
                                ? 0U : (VL_LTS_III(1,32,32, 0x7fU, vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__shifted)
                                         ? 0x7fU : 
                                        (0xffU & vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__shifted)));
                        __Vdlyvset__nn_accelerator__DOT__act_l1__v52 = 1U;
                        vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__biased 
                            = (vlTOPp->nn_accelerator__DOT__pe_accs[0x35U] 
                               + vlTOPp->nn_accelerator__DOT__b_l1
                               [0x35U]);
                        vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__shifted 
                            = VL_SHIFTRS_III(32,32,32, vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__biased, 6U);
                        __Vdlyvval__nn_accelerator__DOT__act_l1__v53 
                            = (VL_GTES_III(1,32,32, 0U, vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__biased)
                                ? 0U : (VL_LTS_III(1,32,32, 0x7fU, vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__shifted)
                                         ? 0x7fU : 
                                        (0xffU & vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__shifted)));
                        __Vdlyvset__nn_accelerator__DOT__act_l1__v53 = 1U;
                        vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__biased 
                            = (vlTOPp->nn_accelerator__DOT__pe_accs[0x36U] 
                               + vlTOPp->nn_accelerator__DOT__b_l1
                               [0x36U]);
                        vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__shifted 
                            = VL_SHIFTRS_III(32,32,32, vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__biased, 6U);
                        __Vdlyvval__nn_accelerator__DOT__act_l1__v54 
                            = (VL_GTES_III(1,32,32, 0U, vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__biased)
                                ? 0U : (VL_LTS_III(1,32,32, 0x7fU, vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__shifted)
                                         ? 0x7fU : 
                                        (0xffU & vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__shifted)));
                        __Vdlyvset__nn_accelerator__DOT__act_l1__v54 = 1U;
                        vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__biased 
                            = (vlTOPp->nn_accelerator__DOT__pe_accs[0x37U] 
                               + vlTOPp->nn_accelerator__DOT__b_l1
                               [0x37U]);
                        vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__shifted 
                            = VL_SHIFTRS_III(32,32,32, vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__biased, 6U);
                        __Vdlyvval__nn_accelerator__DOT__act_l1__v55 
                            = (VL_GTES_III(1,32,32, 0U, vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__biased)
                                ? 0U : (VL_LTS_III(1,32,32, 0x7fU, vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__shifted)
                                         ? 0x7fU : 
                                        (0xffU & vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__shifted)));
                        __Vdlyvset__nn_accelerator__DOT__act_l1__v55 = 1U;
                        vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__biased 
                            = (vlTOPp->nn_accelerator__DOT__pe_accs[0x38U] 
                               + vlTOPp->nn_accelerator__DOT__b_l1
                               [0x38U]);
                        vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__shifted 
                            = VL_SHIFTRS_III(32,32,32, vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__biased, 6U);
                        __Vdlyvval__nn_accelerator__DOT__act_l1__v56 
                            = (VL_GTES_III(1,32,32, 0U, vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__biased)
                                ? 0U : (VL_LTS_III(1,32,32, 0x7fU, vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__shifted)
                                         ? 0x7fU : 
                                        (0xffU & vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__shifted)));
                        __Vdlyvset__nn_accelerator__DOT__act_l1__v56 = 1U;
                        vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__biased 
                            = (vlTOPp->nn_accelerator__DOT__pe_accs[0x39U] 
                               + vlTOPp->nn_accelerator__DOT__b_l1
                               [0x39U]);
                        vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__shifted 
                            = VL_SHIFTRS_III(32,32,32, vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__biased, 6U);
                        __Vdlyvval__nn_accelerator__DOT__act_l1__v57 
                            = (VL_GTES_III(1,32,32, 0U, vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__biased)
                                ? 0U : (VL_LTS_III(1,32,32, 0x7fU, vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__shifted)
                                         ? 0x7fU : 
                                        (0xffU & vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__shifted)));
                        __Vdlyvset__nn_accelerator__DOT__act_l1__v57 = 1U;
                        vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__biased 
                            = (vlTOPp->nn_accelerator__DOT__pe_accs[0x3aU] 
                               + vlTOPp->nn_accelerator__DOT__b_l1
                               [0x3aU]);
                        vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__shifted 
                            = VL_SHIFTRS_III(32,32,32, vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__biased, 6U);
                        __Vdlyvval__nn_accelerator__DOT__act_l1__v58 
                            = (VL_GTES_III(1,32,32, 0U, vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__biased)
                                ? 0U : (VL_LTS_III(1,32,32, 0x7fU, vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__shifted)
                                         ? 0x7fU : 
                                        (0xffU & vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__shifted)));
                        __Vdlyvset__nn_accelerator__DOT__act_l1__v58 = 1U;
                        vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__biased 
                            = (vlTOPp->nn_accelerator__DOT__pe_accs[0x3bU] 
                               + vlTOPp->nn_accelerator__DOT__b_l1
                               [0x3bU]);
                        vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__shifted 
                            = VL_SHIFTRS_III(32,32,32, vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__biased, 6U);
                        __Vdlyvval__nn_accelerator__DOT__act_l1__v59 
                            = (VL_GTES_III(1,32,32, 0U, vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__biased)
                                ? 0U : (VL_LTS_III(1,32,32, 0x7fU, vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__shifted)
                                         ? 0x7fU : 
                                        (0xffU & vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__shifted)));
                        __Vdlyvset__nn_accelerator__DOT__act_l1__v59 = 1U;
                        vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__biased 
                            = (vlTOPp->nn_accelerator__DOT__pe_accs[0x3cU] 
                               + vlTOPp->nn_accelerator__DOT__b_l1
                               [0x3cU]);
                        vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__shifted 
                            = VL_SHIFTRS_III(32,32,32, vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__biased, 6U);
                        __Vdlyvval__nn_accelerator__DOT__act_l1__v60 
                            = (VL_GTES_III(1,32,32, 0U, vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__biased)
                                ? 0U : (VL_LTS_III(1,32,32, 0x7fU, vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__shifted)
                                         ? 0x7fU : 
                                        (0xffU & vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__shifted)));
                        __Vdlyvset__nn_accelerator__DOT__act_l1__v60 = 1U;
                        vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__biased 
                            = (vlTOPp->nn_accelerator__DOT__pe_accs[0x3dU] 
                               + vlTOPp->nn_accelerator__DOT__b_l1
                               [0x3dU]);
                        vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__shifted 
                            = VL_SHIFTRS_III(32,32,32, vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__biased, 6U);
                        __Vdlyvval__nn_accelerator__DOT__act_l1__v61 
                            = (VL_GTES_III(1,32,32, 0U, vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__biased)
                                ? 0U : (VL_LTS_III(1,32,32, 0x7fU, vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__shifted)
                                         ? 0x7fU : 
                                        (0xffU & vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__shifted)));
                        __Vdlyvset__nn_accelerator__DOT__act_l1__v61 = 1U;
                        vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__biased 
                            = (vlTOPp->nn_accelerator__DOT__pe_accs[0x3eU] 
                               + vlTOPp->nn_accelerator__DOT__b_l1
                               [0x3eU]);
                        vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__shifted 
                            = VL_SHIFTRS_III(32,32,32, vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__biased, 6U);
                        __Vdlyvval__nn_accelerator__DOT__act_l1__v62 
                            = (VL_GTES_III(1,32,32, 0U, vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__biased)
                                ? 0U : (VL_LTS_III(1,32,32, 0x7fU, vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__shifted)
                                         ? 0x7fU : 
                                        (0xffU & vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__shifted)));
                        __Vdlyvset__nn_accelerator__DOT__act_l1__v62 = 1U;
                        vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__biased 
                            = (vlTOPp->nn_accelerator__DOT__pe_accs[0x3fU] 
                               + vlTOPp->nn_accelerator__DOT__b_l1
                               [0x3fU]);
                        vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__shifted 
                            = VL_SHIFTRS_III(32,32,32, vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__biased, 6U);
                        __Vdlyvval__nn_accelerator__DOT__act_l1__v63 
                            = (VL_GTES_III(1,32,32, 0U, vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__biased)
                                ? 0U : (VL_LTS_III(1,32,32, 0x7fU, vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__shifted)
                                         ? 0x7fU : 
                                        (0xffU & vlTOPp->nn_accelerator__DOT__relu_l1_block__DOT__shifted)));
                        __Vdlyvset__nn_accelerator__DOT__act_l1__v63 = 1U;
                    }
                }
            } else {
                if ((2U & (IData)(vlTOPp->nn_accelerator__DOT__state))) {
                    if ((1U & (IData)(vlTOPp->nn_accelerator__DOT__state))) {
                        vlTOPp->nn_accelerator__DOT__pe_en = 1U;
                        vlTOPp->nn_accelerator__DOT__pe_act_in 
                            = vlTOPp->nn_accelerator__DOT__obs_reg
                            [(3U & (IData)(vlTOPp->nn_accelerator__DOT__col_cnt))];
                        vlTOPp->nn_accelerator__DOT__pe_weights[0U] 
                            = vlTOPp->nn_accelerator__DOT__w_l1_cols
                            [(3U & (IData)(vlTOPp->nn_accelerator__DOT__col_cnt))][0U];
                        vlTOPp->nn_accelerator__DOT__pe_weights[1U] 
                            = vlTOPp->nn_accelerator__DOT__w_l1_cols
                            [(3U & (IData)(vlTOPp->nn_accelerator__DOT__col_cnt))][1U];
                        vlTOPp->nn_accelerator__DOT__pe_weights[2U] 
                            = vlTOPp->nn_accelerator__DOT__w_l1_cols
                            [(3U & (IData)(vlTOPp->nn_accelerator__DOT__col_cnt))][2U];
                        vlTOPp->nn_accelerator__DOT__pe_weights[3U] 
                            = vlTOPp->nn_accelerator__DOT__w_l1_cols
                            [(3U & (IData)(vlTOPp->nn_accelerator__DOT__col_cnt))][3U];
                        vlTOPp->nn_accelerator__DOT__pe_weights[4U] 
                            = vlTOPp->nn_accelerator__DOT__w_l1_cols
                            [(3U & (IData)(vlTOPp->nn_accelerator__DOT__col_cnt))][4U];
                        vlTOPp->nn_accelerator__DOT__pe_weights[5U] 
                            = vlTOPp->nn_accelerator__DOT__w_l1_cols
                            [(3U & (IData)(vlTOPp->nn_accelerator__DOT__col_cnt))][5U];
                        vlTOPp->nn_accelerator__DOT__pe_weights[6U] 
                            = vlTOPp->nn_accelerator__DOT__w_l1_cols
                            [(3U & (IData)(vlTOPp->nn_accelerator__DOT__col_cnt))][6U];
                        vlTOPp->nn_accelerator__DOT__pe_weights[7U] 
                            = vlTOPp->nn_accelerator__DOT__w_l1_cols
                            [(3U & (IData)(vlTOPp->nn_accelerator__DOT__col_cnt))][7U];
                        vlTOPp->nn_accelerator__DOT__pe_weights[8U] 
                            = vlTOPp->nn_accelerator__DOT__w_l1_cols
                            [(3U & (IData)(vlTOPp->nn_accelerator__DOT__col_cnt))][8U];
                        vlTOPp->nn_accelerator__DOT__pe_weights[9U] 
                            = vlTOPp->nn_accelerator__DOT__w_l1_cols
                            [(3U & (IData)(vlTOPp->nn_accelerator__DOT__col_cnt))][9U];
                        vlTOPp->nn_accelerator__DOT__pe_weights[0xaU] 
                            = vlTOPp->nn_accelerator__DOT__w_l1_cols
                            [(3U & (IData)(vlTOPp->nn_accelerator__DOT__col_cnt))][0xaU];
                        vlTOPp->nn_accelerator__DOT__pe_weights[0xbU] 
                            = vlTOPp->nn_accelerator__DOT__w_l1_cols
                            [(3U & (IData)(vlTOPp->nn_accelerator__DOT__col_cnt))][0xbU];
                        vlTOPp->nn_accelerator__DOT__pe_weights[0xcU] 
                            = vlTOPp->nn_accelerator__DOT__w_l1_cols
                            [(3U & (IData)(vlTOPp->nn_accelerator__DOT__col_cnt))][0xcU];
                        vlTOPp->nn_accelerator__DOT__pe_weights[0xdU] 
                            = vlTOPp->nn_accelerator__DOT__w_l1_cols
                            [(3U & (IData)(vlTOPp->nn_accelerator__DOT__col_cnt))][0xdU];
                        vlTOPp->nn_accelerator__DOT__pe_weights[0xeU] 
                            = vlTOPp->nn_accelerator__DOT__w_l1_cols
                            [(3U & (IData)(vlTOPp->nn_accelerator__DOT__col_cnt))][0xeU];
                        vlTOPp->nn_accelerator__DOT__pe_weights[0xfU] 
                            = vlTOPp->nn_accelerator__DOT__w_l1_cols
                            [(3U & (IData)(vlTOPp->nn_accelerator__DOT__col_cnt))][0xfU];
                        if ((3U == (IData)(vlTOPp->nn_accelerator__DOT__col_cnt))) {
                            __Vdly__nn_accelerator__DOT__col_cnt = 0U;
                            __Vdly__nn_accelerator__DOT__state = 0xcU;
                        } else {
                            __Vdly__nn_accelerator__DOT__col_cnt 
                                = (0x7fU & ((IData)(1U) 
                                            + (IData)(vlTOPp->nn_accelerator__DOT__col_cnt)));
                        }
                    } else {
                        __Vdly__nn_accelerator__DOT__col_cnt = 0U;
                        vlTOPp->nn_accelerator__DOT__pe_clr = 1U;
                        __Vdly__nn_accelerator__DOT__state = 3U;
                    }
                } else {
                    if ((1U & (IData)(vlTOPp->nn_accelerator__DOT__state))) {
                        __Vdly__nn_accelerator__DOT__col_cnt = 0U;
                        __Vdly__nn_accelerator__DOT__state = 2U;
                    } else {
                        if (vlTOPp->nn_accelerator__DOT__ctrl_start) {
                            __Vdly__nn_accelerator__DOT__ctrl_start = 0U;
                            vlTOPp->nn_accelerator__DOT__status_busy = 1U;
                            __Vdly__nn_accelerator__DOT__state = 1U;
                        }
                    }
                }
            }
        }
    } else {
        __Vdly__nn_accelerator__DOT__col_cnt = 0U;
        __Vdly__nn_accelerator__DOT__ctrl_start = 0U;
        __Vdly__nn_accelerator__DOT__state = 0U;
        vlTOPp->nn_accelerator__DOT__status_done = 0U;
        vlTOPp->nn_accelerator__DOT__status_busy = 0U;
        vlTOPp->nn_accelerator__DOT__action_out = 0U;
        vlTOPp->nn_accelerator__DOT__pe_clr = 0U;
        vlTOPp->nn_accelerator__DOT__pe_en = 0U;
    }
    vlTOPp->nn_accelerator__DOT__state = __Vdly__nn_accelerator__DOT__state;
    vlTOPp->nn_accelerator__DOT__col_cnt = __Vdly__nn_accelerator__DOT__col_cnt;
    vlTOPp->nn_accelerator__DOT__ctrl_start = __Vdly__nn_accelerator__DOT__ctrl_start;
    if (__Vdlyvset__nn_accelerator__DOT__obs_reg__v0) {
        vlTOPp->nn_accelerator__DOT__obs_reg[3U] = __Vdlyvval__nn_accelerator__DOT__obs_reg__v0;
    }
    if (__Vdlyvset__nn_accelerator__DOT__obs_reg__v1) {
        vlTOPp->nn_accelerator__DOT__obs_reg[2U] = __Vdlyvval__nn_accelerator__DOT__obs_reg__v1;
    }
    if (__Vdlyvset__nn_accelerator__DOT__obs_reg__v2) {
        vlTOPp->nn_accelerator__DOT__obs_reg[1U] = __Vdlyvval__nn_accelerator__DOT__obs_reg__v2;
    }
    if (__Vdlyvset__nn_accelerator__DOT__obs_reg__v3) {
        vlTOPp->nn_accelerator__DOT__obs_reg[0U] = __Vdlyvval__nn_accelerator__DOT__obs_reg__v3;
    }
    if (__Vdlyvset__nn_accelerator__DOT__act_l2__v0) {
        vlTOPp->nn_accelerator__DOT__act_l2[0U] = __Vdlyvval__nn_accelerator__DOT__act_l2__v0;
    }
    if (__Vdlyvset__nn_accelerator__DOT__act_l2__v1) {
        vlTOPp->nn_accelerator__DOT__act_l2[1U] = __Vdlyvval__nn_accelerator__DOT__act_l2__v1;
    }
    if (__Vdlyvset__nn_accelerator__DOT__act_l2__v2) {
        vlTOPp->nn_accelerator__DOT__act_l2[2U] = __Vdlyvval__nn_accelerator__DOT__act_l2__v2;
    }
    if (__Vdlyvset__nn_accelerator__DOT__act_l2__v3) {
        vlTOPp->nn_accelerator__DOT__act_l2[3U] = __Vdlyvval__nn_accelerator__DOT__act_l2__v3;
    }
    if (__Vdlyvset__nn_accelerator__DOT__act_l2__v4) {
        vlTOPp->nn_accelerator__DOT__act_l2[4U] = __Vdlyvval__nn_accelerator__DOT__act_l2__v4;
    }
    if (__Vdlyvset__nn_accelerator__DOT__act_l2__v5) {
        vlTOPp->nn_accelerator__DOT__act_l2[5U] = __Vdlyvval__nn_accelerator__DOT__act_l2__v5;
    }
    if (__Vdlyvset__nn_accelerator__DOT__act_l2__v6) {
        vlTOPp->nn_accelerator__DOT__act_l2[6U] = __Vdlyvval__nn_accelerator__DOT__act_l2__v6;
    }
    if (__Vdlyvset__nn_accelerator__DOT__act_l2__v7) {
        vlTOPp->nn_accelerator__DOT__act_l2[7U] = __Vdlyvval__nn_accelerator__DOT__act_l2__v7;
    }
    if (__Vdlyvset__nn_accelerator__DOT__act_l2__v8) {
        vlTOPp->nn_accelerator__DOT__act_l2[8U] = __Vdlyvval__nn_accelerator__DOT__act_l2__v8;
    }
    if (__Vdlyvset__nn_accelerator__DOT__act_l2__v9) {
        vlTOPp->nn_accelerator__DOT__act_l2[9U] = __Vdlyvval__nn_accelerator__DOT__act_l2__v9;
    }
    if (__Vdlyvset__nn_accelerator__DOT__act_l2__v10) {
        vlTOPp->nn_accelerator__DOT__act_l2[0xaU] = __Vdlyvval__nn_accelerator__DOT__act_l2__v10;
    }
    if (__Vdlyvset__nn_accelerator__DOT__act_l2__v11) {
        vlTOPp->nn_accelerator__DOT__act_l2[0xbU] = __Vdlyvval__nn_accelerator__DOT__act_l2__v11;
    }
    if (__Vdlyvset__nn_accelerator__DOT__act_l2__v12) {
        vlTOPp->nn_accelerator__DOT__act_l2[0xcU] = __Vdlyvval__nn_accelerator__DOT__act_l2__v12;
    }
    if (__Vdlyvset__nn_accelerator__DOT__act_l2__v13) {
        vlTOPp->nn_accelerator__DOT__act_l2[0xdU] = __Vdlyvval__nn_accelerator__DOT__act_l2__v13;
    }
    if (__Vdlyvset__nn_accelerator__DOT__act_l2__v14) {
        vlTOPp->nn_accelerator__DOT__act_l2[0xeU] = __Vdlyvval__nn_accelerator__DOT__act_l2__v14;
    }
    if (__Vdlyvset__nn_accelerator__DOT__act_l2__v15) {
        vlTOPp->nn_accelerator__DOT__act_l2[0xfU] = __Vdlyvval__nn_accelerator__DOT__act_l2__v15;
    }
    if (__Vdlyvset__nn_accelerator__DOT__act_l2__v16) {
        vlTOPp->nn_accelerator__DOT__act_l2[0x10U] 
            = __Vdlyvval__nn_accelerator__DOT__act_l2__v16;
    }
    if (__Vdlyvset__nn_accelerator__DOT__act_l2__v17) {
        vlTOPp->nn_accelerator__DOT__act_l2[0x11U] 
            = __Vdlyvval__nn_accelerator__DOT__act_l2__v17;
    }
    if (__Vdlyvset__nn_accelerator__DOT__act_l2__v18) {
        vlTOPp->nn_accelerator__DOT__act_l2[0x12U] 
            = __Vdlyvval__nn_accelerator__DOT__act_l2__v18;
    }
    if (__Vdlyvset__nn_accelerator__DOT__act_l2__v19) {
        vlTOPp->nn_accelerator__DOT__act_l2[0x13U] 
            = __Vdlyvval__nn_accelerator__DOT__act_l2__v19;
    }
    if (__Vdlyvset__nn_accelerator__DOT__act_l2__v20) {
        vlTOPp->nn_accelerator__DOT__act_l2[0x14U] 
            = __Vdlyvval__nn_accelerator__DOT__act_l2__v20;
    }
    if (__Vdlyvset__nn_accelerator__DOT__act_l2__v21) {
        vlTOPp->nn_accelerator__DOT__act_l2[0x15U] 
            = __Vdlyvval__nn_accelerator__DOT__act_l2__v21;
    }
    if (__Vdlyvset__nn_accelerator__DOT__act_l2__v22) {
        vlTOPp->nn_accelerator__DOT__act_l2[0x16U] 
            = __Vdlyvval__nn_accelerator__DOT__act_l2__v22;
    }
    if (__Vdlyvset__nn_accelerator__DOT__act_l2__v23) {
        vlTOPp->nn_accelerator__DOT__act_l2[0x17U] 
            = __Vdlyvval__nn_accelerator__DOT__act_l2__v23;
    }
    if (__Vdlyvset__nn_accelerator__DOT__act_l2__v24) {
        vlTOPp->nn_accelerator__DOT__act_l2[0x18U] 
            = __Vdlyvval__nn_accelerator__DOT__act_l2__v24;
    }
    if (__Vdlyvset__nn_accelerator__DOT__act_l2__v25) {
        vlTOPp->nn_accelerator__DOT__act_l2[0x19U] 
            = __Vdlyvval__nn_accelerator__DOT__act_l2__v25;
    }
    if (__Vdlyvset__nn_accelerator__DOT__act_l2__v26) {
        vlTOPp->nn_accelerator__DOT__act_l2[0x1aU] 
            = __Vdlyvval__nn_accelerator__DOT__act_l2__v26;
    }
    if (__Vdlyvset__nn_accelerator__DOT__act_l2__v27) {
        vlTOPp->nn_accelerator__DOT__act_l2[0x1bU] 
            = __Vdlyvval__nn_accelerator__DOT__act_l2__v27;
    }
    if (__Vdlyvset__nn_accelerator__DOT__act_l2__v28) {
        vlTOPp->nn_accelerator__DOT__act_l2[0x1cU] 
            = __Vdlyvval__nn_accelerator__DOT__act_l2__v28;
    }
    if (__Vdlyvset__nn_accelerator__DOT__act_l2__v29) {
        vlTOPp->nn_accelerator__DOT__act_l2[0x1dU] 
            = __Vdlyvval__nn_accelerator__DOT__act_l2__v29;
    }
    if (__Vdlyvset__nn_accelerator__DOT__act_l2__v30) {
        vlTOPp->nn_accelerator__DOT__act_l2[0x1eU] 
            = __Vdlyvval__nn_accelerator__DOT__act_l2__v30;
    }
    if (__Vdlyvset__nn_accelerator__DOT__act_l2__v31) {
        vlTOPp->nn_accelerator__DOT__act_l2[0x1fU] 
            = __Vdlyvval__nn_accelerator__DOT__act_l2__v31;
    }
    if (__Vdlyvset__nn_accelerator__DOT__act_l2__v32) {
        vlTOPp->nn_accelerator__DOT__act_l2[0x20U] 
            = __Vdlyvval__nn_accelerator__DOT__act_l2__v32;
    }
    if (__Vdlyvset__nn_accelerator__DOT__act_l2__v33) {
        vlTOPp->nn_accelerator__DOT__act_l2[0x21U] 
            = __Vdlyvval__nn_accelerator__DOT__act_l2__v33;
    }
    if (__Vdlyvset__nn_accelerator__DOT__act_l2__v34) {
        vlTOPp->nn_accelerator__DOT__act_l2[0x22U] 
            = __Vdlyvval__nn_accelerator__DOT__act_l2__v34;
    }
    if (__Vdlyvset__nn_accelerator__DOT__act_l2__v35) {
        vlTOPp->nn_accelerator__DOT__act_l2[0x23U] 
            = __Vdlyvval__nn_accelerator__DOT__act_l2__v35;
    }
    if (__Vdlyvset__nn_accelerator__DOT__act_l2__v36) {
        vlTOPp->nn_accelerator__DOT__act_l2[0x24U] 
            = __Vdlyvval__nn_accelerator__DOT__act_l2__v36;
    }
    if (__Vdlyvset__nn_accelerator__DOT__act_l2__v37) {
        vlTOPp->nn_accelerator__DOT__act_l2[0x25U] 
            = __Vdlyvval__nn_accelerator__DOT__act_l2__v37;
    }
    if (__Vdlyvset__nn_accelerator__DOT__act_l2__v38) {
        vlTOPp->nn_accelerator__DOT__act_l2[0x26U] 
            = __Vdlyvval__nn_accelerator__DOT__act_l2__v38;
    }
    if (__Vdlyvset__nn_accelerator__DOT__act_l2__v39) {
        vlTOPp->nn_accelerator__DOT__act_l2[0x27U] 
            = __Vdlyvval__nn_accelerator__DOT__act_l2__v39;
    }
    if (__Vdlyvset__nn_accelerator__DOT__act_l2__v40) {
        vlTOPp->nn_accelerator__DOT__act_l2[0x28U] 
            = __Vdlyvval__nn_accelerator__DOT__act_l2__v40;
    }
    if (__Vdlyvset__nn_accelerator__DOT__act_l2__v41) {
        vlTOPp->nn_accelerator__DOT__act_l2[0x29U] 
            = __Vdlyvval__nn_accelerator__DOT__act_l2__v41;
    }
    if (__Vdlyvset__nn_accelerator__DOT__act_l2__v42) {
        vlTOPp->nn_accelerator__DOT__act_l2[0x2aU] 
            = __Vdlyvval__nn_accelerator__DOT__act_l2__v42;
    }
    if (__Vdlyvset__nn_accelerator__DOT__act_l2__v43) {
        vlTOPp->nn_accelerator__DOT__act_l2[0x2bU] 
            = __Vdlyvval__nn_accelerator__DOT__act_l2__v43;
    }
    if (__Vdlyvset__nn_accelerator__DOT__act_l2__v44) {
        vlTOPp->nn_accelerator__DOT__act_l2[0x2cU] 
            = __Vdlyvval__nn_accelerator__DOT__act_l2__v44;
    }
    if (__Vdlyvset__nn_accelerator__DOT__act_l2__v45) {
        vlTOPp->nn_accelerator__DOT__act_l2[0x2dU] 
            = __Vdlyvval__nn_accelerator__DOT__act_l2__v45;
    }
    if (__Vdlyvset__nn_accelerator__DOT__act_l2__v46) {
        vlTOPp->nn_accelerator__DOT__act_l2[0x2eU] 
            = __Vdlyvval__nn_accelerator__DOT__act_l2__v46;
    }
    if (__Vdlyvset__nn_accelerator__DOT__act_l2__v47) {
        vlTOPp->nn_accelerator__DOT__act_l2[0x2fU] 
            = __Vdlyvval__nn_accelerator__DOT__act_l2__v47;
    }
    if (__Vdlyvset__nn_accelerator__DOT__act_l2__v48) {
        vlTOPp->nn_accelerator__DOT__act_l2[0x30U] 
            = __Vdlyvval__nn_accelerator__DOT__act_l2__v48;
    }
    if (__Vdlyvset__nn_accelerator__DOT__act_l2__v49) {
        vlTOPp->nn_accelerator__DOT__act_l2[0x31U] 
            = __Vdlyvval__nn_accelerator__DOT__act_l2__v49;
    }
    if (__Vdlyvset__nn_accelerator__DOT__act_l2__v50) {
        vlTOPp->nn_accelerator__DOT__act_l2[0x32U] 
            = __Vdlyvval__nn_accelerator__DOT__act_l2__v50;
    }
    if (__Vdlyvset__nn_accelerator__DOT__act_l2__v51) {
        vlTOPp->nn_accelerator__DOT__act_l2[0x33U] 
            = __Vdlyvval__nn_accelerator__DOT__act_l2__v51;
    }
    if (__Vdlyvset__nn_accelerator__DOT__act_l2__v52) {
        vlTOPp->nn_accelerator__DOT__act_l2[0x34U] 
            = __Vdlyvval__nn_accelerator__DOT__act_l2__v52;
    }
    if (__Vdlyvset__nn_accelerator__DOT__act_l2__v53) {
        vlTOPp->nn_accelerator__DOT__act_l2[0x35U] 
            = __Vdlyvval__nn_accelerator__DOT__act_l2__v53;
    }
    if (__Vdlyvset__nn_accelerator__DOT__act_l2__v54) {
        vlTOPp->nn_accelerator__DOT__act_l2[0x36U] 
            = __Vdlyvval__nn_accelerator__DOT__act_l2__v54;
    }
    if (__Vdlyvset__nn_accelerator__DOT__act_l2__v55) {
        vlTOPp->nn_accelerator__DOT__act_l2[0x37U] 
            = __Vdlyvval__nn_accelerator__DOT__act_l2__v55;
    }
    if (__Vdlyvset__nn_accelerator__DOT__act_l2__v56) {
        vlTOPp->nn_accelerator__DOT__act_l2[0x38U] 
            = __Vdlyvval__nn_accelerator__DOT__act_l2__v56;
    }
    if (__Vdlyvset__nn_accelerator__DOT__act_l2__v57) {
        vlTOPp->nn_accelerator__DOT__act_l2[0x39U] 
            = __Vdlyvval__nn_accelerator__DOT__act_l2__v57;
    }
    if (__Vdlyvset__nn_accelerator__DOT__act_l2__v58) {
        vlTOPp->nn_accelerator__DOT__act_l2[0x3aU] 
            = __Vdlyvval__nn_accelerator__DOT__act_l2__v58;
    }
    if (__Vdlyvset__nn_accelerator__DOT__act_l2__v59) {
        vlTOPp->nn_accelerator__DOT__act_l2[0x3bU] 
            = __Vdlyvval__nn_accelerator__DOT__act_l2__v59;
    }
    if (__Vdlyvset__nn_accelerator__DOT__act_l2__v60) {
        vlTOPp->nn_accelerator__DOT__act_l2[0x3cU] 
            = __Vdlyvval__nn_accelerator__DOT__act_l2__v60;
    }
    if (__Vdlyvset__nn_accelerator__DOT__act_l2__v61) {
        vlTOPp->nn_accelerator__DOT__act_l2[0x3dU] 
            = __Vdlyvval__nn_accelerator__DOT__act_l2__v61;
    }
    if (__Vdlyvset__nn_accelerator__DOT__act_l2__v62) {
        vlTOPp->nn_accelerator__DOT__act_l2[0x3eU] 
            = __Vdlyvval__nn_accelerator__DOT__act_l2__v62;
    }
    if (__Vdlyvset__nn_accelerator__DOT__act_l2__v63) {
        vlTOPp->nn_accelerator__DOT__act_l2[0x3fU] 
            = __Vdlyvval__nn_accelerator__DOT__act_l2__v63;
    }
    if (__Vdlyvset__nn_accelerator__DOT__act_l1__v0) {
        vlTOPp->nn_accelerator__DOT__act_l1[0U] = __Vdlyvval__nn_accelerator__DOT__act_l1__v0;
    }
    if (__Vdlyvset__nn_accelerator__DOT__act_l1__v1) {
        vlTOPp->nn_accelerator__DOT__act_l1[1U] = __Vdlyvval__nn_accelerator__DOT__act_l1__v1;
    }
    if (__Vdlyvset__nn_accelerator__DOT__act_l1__v2) {
        vlTOPp->nn_accelerator__DOT__act_l1[2U] = __Vdlyvval__nn_accelerator__DOT__act_l1__v2;
    }
    if (__Vdlyvset__nn_accelerator__DOT__act_l1__v3) {
        vlTOPp->nn_accelerator__DOT__act_l1[3U] = __Vdlyvval__nn_accelerator__DOT__act_l1__v3;
    }
    if (__Vdlyvset__nn_accelerator__DOT__act_l1__v4) {
        vlTOPp->nn_accelerator__DOT__act_l1[4U] = __Vdlyvval__nn_accelerator__DOT__act_l1__v4;
    }
    if (__Vdlyvset__nn_accelerator__DOT__act_l1__v5) {
        vlTOPp->nn_accelerator__DOT__act_l1[5U] = __Vdlyvval__nn_accelerator__DOT__act_l1__v5;
    }
    if (__Vdlyvset__nn_accelerator__DOT__act_l1__v6) {
        vlTOPp->nn_accelerator__DOT__act_l1[6U] = __Vdlyvval__nn_accelerator__DOT__act_l1__v6;
    }
    if (__Vdlyvset__nn_accelerator__DOT__act_l1__v7) {
        vlTOPp->nn_accelerator__DOT__act_l1[7U] = __Vdlyvval__nn_accelerator__DOT__act_l1__v7;
    }
    if (__Vdlyvset__nn_accelerator__DOT__act_l1__v8) {
        vlTOPp->nn_accelerator__DOT__act_l1[8U] = __Vdlyvval__nn_accelerator__DOT__act_l1__v8;
    }
    if (__Vdlyvset__nn_accelerator__DOT__act_l1__v9) {
        vlTOPp->nn_accelerator__DOT__act_l1[9U] = __Vdlyvval__nn_accelerator__DOT__act_l1__v9;
    }
    if (__Vdlyvset__nn_accelerator__DOT__act_l1__v10) {
        vlTOPp->nn_accelerator__DOT__act_l1[0xaU] = __Vdlyvval__nn_accelerator__DOT__act_l1__v10;
    }
    if (__Vdlyvset__nn_accelerator__DOT__act_l1__v11) {
        vlTOPp->nn_accelerator__DOT__act_l1[0xbU] = __Vdlyvval__nn_accelerator__DOT__act_l1__v11;
    }
    if (__Vdlyvset__nn_accelerator__DOT__act_l1__v12) {
        vlTOPp->nn_accelerator__DOT__act_l1[0xcU] = __Vdlyvval__nn_accelerator__DOT__act_l1__v12;
    }
    if (__Vdlyvset__nn_accelerator__DOT__act_l1__v13) {
        vlTOPp->nn_accelerator__DOT__act_l1[0xdU] = __Vdlyvval__nn_accelerator__DOT__act_l1__v13;
    }
    if (__Vdlyvset__nn_accelerator__DOT__act_l1__v14) {
        vlTOPp->nn_accelerator__DOT__act_l1[0xeU] = __Vdlyvval__nn_accelerator__DOT__act_l1__v14;
    }
    if (__Vdlyvset__nn_accelerator__DOT__act_l1__v15) {
        vlTOPp->nn_accelerator__DOT__act_l1[0xfU] = __Vdlyvval__nn_accelerator__DOT__act_l1__v15;
    }
    if (__Vdlyvset__nn_accelerator__DOT__act_l1__v16) {
        vlTOPp->nn_accelerator__DOT__act_l1[0x10U] 
            = __Vdlyvval__nn_accelerator__DOT__act_l1__v16;
    }
    if (__Vdlyvset__nn_accelerator__DOT__act_l1__v17) {
        vlTOPp->nn_accelerator__DOT__act_l1[0x11U] 
            = __Vdlyvval__nn_accelerator__DOT__act_l1__v17;
    }
    if (__Vdlyvset__nn_accelerator__DOT__act_l1__v18) {
        vlTOPp->nn_accelerator__DOT__act_l1[0x12U] 
            = __Vdlyvval__nn_accelerator__DOT__act_l1__v18;
    }
    if (__Vdlyvset__nn_accelerator__DOT__act_l1__v19) {
        vlTOPp->nn_accelerator__DOT__act_l1[0x13U] 
            = __Vdlyvval__nn_accelerator__DOT__act_l1__v19;
    }
    if (__Vdlyvset__nn_accelerator__DOT__act_l1__v20) {
        vlTOPp->nn_accelerator__DOT__act_l1[0x14U] 
            = __Vdlyvval__nn_accelerator__DOT__act_l1__v20;
    }
    if (__Vdlyvset__nn_accelerator__DOT__act_l1__v21) {
        vlTOPp->nn_accelerator__DOT__act_l1[0x15U] 
            = __Vdlyvval__nn_accelerator__DOT__act_l1__v21;
    }
    if (__Vdlyvset__nn_accelerator__DOT__act_l1__v22) {
        vlTOPp->nn_accelerator__DOT__act_l1[0x16U] 
            = __Vdlyvval__nn_accelerator__DOT__act_l1__v22;
    }
    if (__Vdlyvset__nn_accelerator__DOT__act_l1__v23) {
        vlTOPp->nn_accelerator__DOT__act_l1[0x17U] 
            = __Vdlyvval__nn_accelerator__DOT__act_l1__v23;
    }
    if (__Vdlyvset__nn_accelerator__DOT__act_l1__v24) {
        vlTOPp->nn_accelerator__DOT__act_l1[0x18U] 
            = __Vdlyvval__nn_accelerator__DOT__act_l1__v24;
    }
    if (__Vdlyvset__nn_accelerator__DOT__act_l1__v25) {
        vlTOPp->nn_accelerator__DOT__act_l1[0x19U] 
            = __Vdlyvval__nn_accelerator__DOT__act_l1__v25;
    }
    if (__Vdlyvset__nn_accelerator__DOT__act_l1__v26) {
        vlTOPp->nn_accelerator__DOT__act_l1[0x1aU] 
            = __Vdlyvval__nn_accelerator__DOT__act_l1__v26;
    }
    if (__Vdlyvset__nn_accelerator__DOT__act_l1__v27) {
        vlTOPp->nn_accelerator__DOT__act_l1[0x1bU] 
            = __Vdlyvval__nn_accelerator__DOT__act_l1__v27;
    }
    if (__Vdlyvset__nn_accelerator__DOT__act_l1__v28) {
        vlTOPp->nn_accelerator__DOT__act_l1[0x1cU] 
            = __Vdlyvval__nn_accelerator__DOT__act_l1__v28;
    }
    if (__Vdlyvset__nn_accelerator__DOT__act_l1__v29) {
        vlTOPp->nn_accelerator__DOT__act_l1[0x1dU] 
            = __Vdlyvval__nn_accelerator__DOT__act_l1__v29;
    }
    if (__Vdlyvset__nn_accelerator__DOT__act_l1__v30) {
        vlTOPp->nn_accelerator__DOT__act_l1[0x1eU] 
            = __Vdlyvval__nn_accelerator__DOT__act_l1__v30;
    }
    if (__Vdlyvset__nn_accelerator__DOT__act_l1__v31) {
        vlTOPp->nn_accelerator__DOT__act_l1[0x1fU] 
            = __Vdlyvval__nn_accelerator__DOT__act_l1__v31;
    }
    if (__Vdlyvset__nn_accelerator__DOT__act_l1__v32) {
        vlTOPp->nn_accelerator__DOT__act_l1[0x20U] 
            = __Vdlyvval__nn_accelerator__DOT__act_l1__v32;
    }
    if (__Vdlyvset__nn_accelerator__DOT__act_l1__v33) {
        vlTOPp->nn_accelerator__DOT__act_l1[0x21U] 
            = __Vdlyvval__nn_accelerator__DOT__act_l1__v33;
    }
    if (__Vdlyvset__nn_accelerator__DOT__act_l1__v34) {
        vlTOPp->nn_accelerator__DOT__act_l1[0x22U] 
            = __Vdlyvval__nn_accelerator__DOT__act_l1__v34;
    }
    if (__Vdlyvset__nn_accelerator__DOT__act_l1__v35) {
        vlTOPp->nn_accelerator__DOT__act_l1[0x23U] 
            = __Vdlyvval__nn_accelerator__DOT__act_l1__v35;
    }
    if (__Vdlyvset__nn_accelerator__DOT__act_l1__v36) {
        vlTOPp->nn_accelerator__DOT__act_l1[0x24U] 
            = __Vdlyvval__nn_accelerator__DOT__act_l1__v36;
    }
    if (__Vdlyvset__nn_accelerator__DOT__act_l1__v37) {
        vlTOPp->nn_accelerator__DOT__act_l1[0x25U] 
            = __Vdlyvval__nn_accelerator__DOT__act_l1__v37;
    }
    if (__Vdlyvset__nn_accelerator__DOT__act_l1__v38) {
        vlTOPp->nn_accelerator__DOT__act_l1[0x26U] 
            = __Vdlyvval__nn_accelerator__DOT__act_l1__v38;
    }
    if (__Vdlyvset__nn_accelerator__DOT__act_l1__v39) {
        vlTOPp->nn_accelerator__DOT__act_l1[0x27U] 
            = __Vdlyvval__nn_accelerator__DOT__act_l1__v39;
    }
    if (__Vdlyvset__nn_accelerator__DOT__act_l1__v40) {
        vlTOPp->nn_accelerator__DOT__act_l1[0x28U] 
            = __Vdlyvval__nn_accelerator__DOT__act_l1__v40;
    }
    if (__Vdlyvset__nn_accelerator__DOT__act_l1__v41) {
        vlTOPp->nn_accelerator__DOT__act_l1[0x29U] 
            = __Vdlyvval__nn_accelerator__DOT__act_l1__v41;
    }
    if (__Vdlyvset__nn_accelerator__DOT__act_l1__v42) {
        vlTOPp->nn_accelerator__DOT__act_l1[0x2aU] 
            = __Vdlyvval__nn_accelerator__DOT__act_l1__v42;
    }
    if (__Vdlyvset__nn_accelerator__DOT__act_l1__v43) {
        vlTOPp->nn_accelerator__DOT__act_l1[0x2bU] 
            = __Vdlyvval__nn_accelerator__DOT__act_l1__v43;
    }
    if (__Vdlyvset__nn_accelerator__DOT__act_l1__v44) {
        vlTOPp->nn_accelerator__DOT__act_l1[0x2cU] 
            = __Vdlyvval__nn_accelerator__DOT__act_l1__v44;
    }
    if (__Vdlyvset__nn_accelerator__DOT__act_l1__v45) {
        vlTOPp->nn_accelerator__DOT__act_l1[0x2dU] 
            = __Vdlyvval__nn_accelerator__DOT__act_l1__v45;
    }
    if (__Vdlyvset__nn_accelerator__DOT__act_l1__v46) {
        vlTOPp->nn_accelerator__DOT__act_l1[0x2eU] 
            = __Vdlyvval__nn_accelerator__DOT__act_l1__v46;
    }
    if (__Vdlyvset__nn_accelerator__DOT__act_l1__v47) {
        vlTOPp->nn_accelerator__DOT__act_l1[0x2fU] 
            = __Vdlyvval__nn_accelerator__DOT__act_l1__v47;
    }
    if (__Vdlyvset__nn_accelerator__DOT__act_l1__v48) {
        vlTOPp->nn_accelerator__DOT__act_l1[0x30U] 
            = __Vdlyvval__nn_accelerator__DOT__act_l1__v48;
    }
    if (__Vdlyvset__nn_accelerator__DOT__act_l1__v49) {
        vlTOPp->nn_accelerator__DOT__act_l1[0x31U] 
            = __Vdlyvval__nn_accelerator__DOT__act_l1__v49;
    }
    if (__Vdlyvset__nn_accelerator__DOT__act_l1__v50) {
        vlTOPp->nn_accelerator__DOT__act_l1[0x32U] 
            = __Vdlyvval__nn_accelerator__DOT__act_l1__v50;
    }
    if (__Vdlyvset__nn_accelerator__DOT__act_l1__v51) {
        vlTOPp->nn_accelerator__DOT__act_l1[0x33U] 
            = __Vdlyvval__nn_accelerator__DOT__act_l1__v51;
    }
    if (__Vdlyvset__nn_accelerator__DOT__act_l1__v52) {
        vlTOPp->nn_accelerator__DOT__act_l1[0x34U] 
            = __Vdlyvval__nn_accelerator__DOT__act_l1__v52;
    }
    if (__Vdlyvset__nn_accelerator__DOT__act_l1__v53) {
        vlTOPp->nn_accelerator__DOT__act_l1[0x35U] 
            = __Vdlyvval__nn_accelerator__DOT__act_l1__v53;
    }
    if (__Vdlyvset__nn_accelerator__DOT__act_l1__v54) {
        vlTOPp->nn_accelerator__DOT__act_l1[0x36U] 
            = __Vdlyvval__nn_accelerator__DOT__act_l1__v54;
    }
    if (__Vdlyvset__nn_accelerator__DOT__act_l1__v55) {
        vlTOPp->nn_accelerator__DOT__act_l1[0x37U] 
            = __Vdlyvval__nn_accelerator__DOT__act_l1__v55;
    }
    if (__Vdlyvset__nn_accelerator__DOT__act_l1__v56) {
        vlTOPp->nn_accelerator__DOT__act_l1[0x38U] 
            = __Vdlyvval__nn_accelerator__DOT__act_l1__v56;
    }
    if (__Vdlyvset__nn_accelerator__DOT__act_l1__v57) {
        vlTOPp->nn_accelerator__DOT__act_l1[0x39U] 
            = __Vdlyvval__nn_accelerator__DOT__act_l1__v57;
    }
    if (__Vdlyvset__nn_accelerator__DOT__act_l1__v58) {
        vlTOPp->nn_accelerator__DOT__act_l1[0x3aU] 
            = __Vdlyvval__nn_accelerator__DOT__act_l1__v58;
    }
    if (__Vdlyvset__nn_accelerator__DOT__act_l1__v59) {
        vlTOPp->nn_accelerator__DOT__act_l1[0x3bU] 
            = __Vdlyvval__nn_accelerator__DOT__act_l1__v59;
    }
    if (__Vdlyvset__nn_accelerator__DOT__act_l1__v60) {
        vlTOPp->nn_accelerator__DOT__act_l1[0x3cU] 
            = __Vdlyvval__nn_accelerator__DOT__act_l1__v60;
    }
    if (__Vdlyvset__nn_accelerator__DOT__act_l1__v61) {
        vlTOPp->nn_accelerator__DOT__act_l1[0x3dU] 
            = __Vdlyvval__nn_accelerator__DOT__act_l1__v61;
    }
    if (__Vdlyvset__nn_accelerator__DOT__act_l1__v62) {
        vlTOPp->nn_accelerator__DOT__act_l1[0x3eU] 
            = __Vdlyvval__nn_accelerator__DOT__act_l1__v62;
    }
    if (__Vdlyvset__nn_accelerator__DOT__act_l1__v63) {
        vlTOPp->nn_accelerator__DOT__act_l1[0x3fU] 
            = __Vdlyvval__nn_accelerator__DOT__act_l1__v63;
    }
    vlTOPp->nn_accelerator__DOT__pe_accs[0U] = vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__0__KET____DOT__u_pe__acc;
    vlTOPp->nn_accelerator__DOT__pe_accs[1U] = vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__1__KET____DOT__u_pe__acc;
    vlTOPp->nn_accelerator__DOT__pe_accs[2U] = vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__2__KET____DOT__u_pe__acc;
    vlTOPp->nn_accelerator__DOT__pe_accs[3U] = vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__3__KET____DOT__u_pe__acc;
    vlTOPp->nn_accelerator__DOT__pe_accs[4U] = vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__4__KET____DOT__u_pe__acc;
    vlTOPp->nn_accelerator__DOT__pe_accs[5U] = vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__5__KET____DOT__u_pe__acc;
    vlTOPp->nn_accelerator__DOT__pe_accs[6U] = vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__6__KET____DOT__u_pe__acc;
    vlTOPp->nn_accelerator__DOT__pe_accs[7U] = vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__7__KET____DOT__u_pe__acc;
    vlTOPp->nn_accelerator__DOT__pe_accs[8U] = vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__8__KET____DOT__u_pe__acc;
    vlTOPp->nn_accelerator__DOT__pe_accs[9U] = vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__9__KET____DOT__u_pe__acc;
    vlTOPp->nn_accelerator__DOT__pe_accs[0xaU] = vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__10__KET____DOT__u_pe__acc;
    vlTOPp->nn_accelerator__DOT__pe_accs[0xbU] = vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__11__KET____DOT__u_pe__acc;
    vlTOPp->nn_accelerator__DOT__pe_accs[0xcU] = vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__12__KET____DOT__u_pe__acc;
    vlTOPp->nn_accelerator__DOT__pe_accs[0xdU] = vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__13__KET____DOT__u_pe__acc;
    vlTOPp->nn_accelerator__DOT__pe_accs[0xeU] = vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__14__KET____DOT__u_pe__acc;
    vlTOPp->nn_accelerator__DOT__pe_accs[0xfU] = vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__15__KET____DOT__u_pe__acc;
    vlTOPp->nn_accelerator__DOT__pe_accs[0x10U] = vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__16__KET____DOT__u_pe__acc;
    vlTOPp->nn_accelerator__DOT__pe_accs[0x11U] = vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__17__KET____DOT__u_pe__acc;
    vlTOPp->nn_accelerator__DOT__pe_accs[0x12U] = vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__18__KET____DOT__u_pe__acc;
    vlTOPp->nn_accelerator__DOT__pe_accs[0x13U] = vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__19__KET____DOT__u_pe__acc;
    vlTOPp->nn_accelerator__DOT__pe_accs[0x14U] = vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__20__KET____DOT__u_pe__acc;
    vlTOPp->nn_accelerator__DOT__pe_accs[0x15U] = vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__21__KET____DOT__u_pe__acc;
    vlTOPp->nn_accelerator__DOT__pe_accs[0x16U] = vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__22__KET____DOT__u_pe__acc;
    vlTOPp->nn_accelerator__DOT__pe_accs[0x17U] = vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__23__KET____DOT__u_pe__acc;
    vlTOPp->nn_accelerator__DOT__pe_accs[0x18U] = vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__24__KET____DOT__u_pe__acc;
    vlTOPp->nn_accelerator__DOT__pe_accs[0x19U] = vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__25__KET____DOT__u_pe__acc;
    vlTOPp->nn_accelerator__DOT__pe_accs[0x1aU] = vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__26__KET____DOT__u_pe__acc;
    vlTOPp->nn_accelerator__DOT__pe_accs[0x1bU] = vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__27__KET____DOT__u_pe__acc;
    vlTOPp->nn_accelerator__DOT__pe_accs[0x1cU] = vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__28__KET____DOT__u_pe__acc;
    vlTOPp->nn_accelerator__DOT__pe_accs[0x1dU] = vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__29__KET____DOT__u_pe__acc;
    vlTOPp->nn_accelerator__DOT__pe_accs[0x1eU] = vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__30__KET____DOT__u_pe__acc;
    vlTOPp->nn_accelerator__DOT__pe_accs[0x1fU] = vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__31__KET____DOT__u_pe__acc;
    vlTOPp->nn_accelerator__DOT__pe_accs[0x20U] = vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__32__KET____DOT__u_pe__acc;
    vlTOPp->nn_accelerator__DOT__pe_accs[0x21U] = vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__33__KET____DOT__u_pe__acc;
    vlTOPp->nn_accelerator__DOT__pe_accs[0x22U] = vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__34__KET____DOT__u_pe__acc;
    vlTOPp->nn_accelerator__DOT__pe_accs[0x23U] = vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__35__KET____DOT__u_pe__acc;
    vlTOPp->nn_accelerator__DOT__pe_accs[0x24U] = vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__36__KET____DOT__u_pe__acc;
    vlTOPp->nn_accelerator__DOT__pe_accs[0x25U] = vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__37__KET____DOT__u_pe__acc;
    vlTOPp->nn_accelerator__DOT__pe_accs[0x26U] = vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__38__KET____DOT__u_pe__acc;
    vlTOPp->nn_accelerator__DOT__pe_accs[0x27U] = vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__39__KET____DOT__u_pe__acc;
    vlTOPp->nn_accelerator__DOT__pe_accs[0x28U] = vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__40__KET____DOT__u_pe__acc;
    vlTOPp->nn_accelerator__DOT__pe_accs[0x29U] = vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__41__KET____DOT__u_pe__acc;
    vlTOPp->nn_accelerator__DOT__pe_accs[0x2aU] = vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__42__KET____DOT__u_pe__acc;
    vlTOPp->nn_accelerator__DOT__pe_accs[0x2bU] = vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__43__KET____DOT__u_pe__acc;
    vlTOPp->nn_accelerator__DOT__pe_accs[0x2cU] = vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__44__KET____DOT__u_pe__acc;
    vlTOPp->nn_accelerator__DOT__pe_accs[0x2dU] = vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__45__KET____DOT__u_pe__acc;
    vlTOPp->nn_accelerator__DOT__pe_accs[0x2eU] = vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__46__KET____DOT__u_pe__acc;
    vlTOPp->nn_accelerator__DOT__pe_accs[0x2fU] = vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__47__KET____DOT__u_pe__acc;
    vlTOPp->nn_accelerator__DOT__pe_accs[0x30U] = vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__48__KET____DOT__u_pe__acc;
    vlTOPp->nn_accelerator__DOT__pe_accs[0x31U] = vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__49__KET____DOT__u_pe__acc;
    vlTOPp->nn_accelerator__DOT__pe_accs[0x32U] = vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__50__KET____DOT__u_pe__acc;
    vlTOPp->nn_accelerator__DOT__pe_accs[0x33U] = vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__51__KET____DOT__u_pe__acc;
    vlTOPp->nn_accelerator__DOT__pe_accs[0x34U] = vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__52__KET____DOT__u_pe__acc;
    vlTOPp->nn_accelerator__DOT__pe_accs[0x35U] = vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__53__KET____DOT__u_pe__acc;
    vlTOPp->nn_accelerator__DOT__pe_accs[0x36U] = vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__54__KET____DOT__u_pe__acc;
    vlTOPp->nn_accelerator__DOT__pe_accs[0x37U] = vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__55__KET____DOT__u_pe__acc;
    vlTOPp->nn_accelerator__DOT__pe_accs[0x38U] = vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__56__KET____DOT__u_pe__acc;
    vlTOPp->nn_accelerator__DOT__pe_accs[0x39U] = vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__57__KET____DOT__u_pe__acc;
    vlTOPp->nn_accelerator__DOT__pe_accs[0x3aU] = vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__58__KET____DOT__u_pe__acc;
    vlTOPp->nn_accelerator__DOT__pe_accs[0x3bU] = vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__59__KET____DOT__u_pe__acc;
    vlTOPp->nn_accelerator__DOT__pe_accs[0x3cU] = vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__60__KET____DOT__u_pe__acc;
    vlTOPp->nn_accelerator__DOT__pe_accs[0x3dU] = vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__61__KET____DOT__u_pe__acc;
    vlTOPp->nn_accelerator__DOT__pe_accs[0x3eU] = vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__62__KET____DOT__u_pe__acc;
    vlTOPp->nn_accelerator__DOT__pe_accs[0x3fU] = vlTOPp->nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__63__KET____DOT__u_pe__acc;
    vlTOPp->nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__0__KET____DOT__u_pe__DOT__product 
        = (0xffffU & VL_MULS_III(16,16,16, (0xffffU 
                                            & VL_EXTENDS_II(16,8, 
                                                            (0xffU 
                                                             & vlTOPp->nn_accelerator__DOT__pe_weights[0U]))), 
                                 (0xffffU & VL_EXTENDS_II(16,8, (IData)(vlTOPp->nn_accelerator__DOT__pe_act_in)))));
    vlTOPp->nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__1__KET____DOT__u_pe__DOT__product 
        = (0xffffU & VL_MULS_III(16,16,16, (0xffffU 
                                            & VL_EXTENDS_II(16,8, 
                                                            (0xffU 
                                                             & ((vlTOPp->nn_accelerator__DOT__pe_weights[1U] 
                                                                 << 0x18U) 
                                                                | (vlTOPp->nn_accelerator__DOT__pe_weights[0U] 
                                                                   >> 8U))))), 
                                 (0xffffU & VL_EXTENDS_II(16,8, (IData)(vlTOPp->nn_accelerator__DOT__pe_act_in)))));
    vlTOPp->nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__2__KET____DOT__u_pe__DOT__product 
        = (0xffffU & VL_MULS_III(16,16,16, (0xffffU 
                                            & VL_EXTENDS_II(16,8, 
                                                            (0xffU 
                                                             & ((vlTOPp->nn_accelerator__DOT__pe_weights[1U] 
                                                                 << 0x10U) 
                                                                | (vlTOPp->nn_accelerator__DOT__pe_weights[0U] 
                                                                   >> 0x10U))))), 
                                 (0xffffU & VL_EXTENDS_II(16,8, (IData)(vlTOPp->nn_accelerator__DOT__pe_act_in)))));
    vlTOPp->nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__3__KET____DOT__u_pe__DOT__product 
        = (0xffffU & VL_MULS_III(16,16,16, (0xffffU 
                                            & VL_EXTENDS_II(16,8, 
                                                            (0xffU 
                                                             & ((vlTOPp->nn_accelerator__DOT__pe_weights[1U] 
                                                                 << 8U) 
                                                                | (vlTOPp->nn_accelerator__DOT__pe_weights[0U] 
                                                                   >> 0x18U))))), 
                                 (0xffffU & VL_EXTENDS_II(16,8, (IData)(vlTOPp->nn_accelerator__DOT__pe_act_in)))));
    vlTOPp->nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__4__KET____DOT__u_pe__DOT__product 
        = (0xffffU & VL_MULS_III(16,16,16, (0xffffU 
                                            & VL_EXTENDS_II(16,8, 
                                                            (0xffU 
                                                             & vlTOPp->nn_accelerator__DOT__pe_weights[1U]))), 
                                 (0xffffU & VL_EXTENDS_II(16,8, (IData)(vlTOPp->nn_accelerator__DOT__pe_act_in)))));
    vlTOPp->nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__5__KET____DOT__u_pe__DOT__product 
        = (0xffffU & VL_MULS_III(16,16,16, (0xffffU 
                                            & VL_EXTENDS_II(16,8, 
                                                            (0xffU 
                                                             & ((vlTOPp->nn_accelerator__DOT__pe_weights[2U] 
                                                                 << 0x18U) 
                                                                | (vlTOPp->nn_accelerator__DOT__pe_weights[1U] 
                                                                   >> 8U))))), 
                                 (0xffffU & VL_EXTENDS_II(16,8, (IData)(vlTOPp->nn_accelerator__DOT__pe_act_in)))));
    vlTOPp->nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__6__KET____DOT__u_pe__DOT__product 
        = (0xffffU & VL_MULS_III(16,16,16, (0xffffU 
                                            & VL_EXTENDS_II(16,8, 
                                                            (0xffU 
                                                             & ((vlTOPp->nn_accelerator__DOT__pe_weights[2U] 
                                                                 << 0x10U) 
                                                                | (vlTOPp->nn_accelerator__DOT__pe_weights[1U] 
                                                                   >> 0x10U))))), 
                                 (0xffffU & VL_EXTENDS_II(16,8, (IData)(vlTOPp->nn_accelerator__DOT__pe_act_in)))));
    vlTOPp->nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__7__KET____DOT__u_pe__DOT__product 
        = (0xffffU & VL_MULS_III(16,16,16, (0xffffU 
                                            & VL_EXTENDS_II(16,8, 
                                                            (0xffU 
                                                             & ((vlTOPp->nn_accelerator__DOT__pe_weights[2U] 
                                                                 << 8U) 
                                                                | (vlTOPp->nn_accelerator__DOT__pe_weights[1U] 
                                                                   >> 0x18U))))), 
                                 (0xffffU & VL_EXTENDS_II(16,8, (IData)(vlTOPp->nn_accelerator__DOT__pe_act_in)))));
    vlTOPp->nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__8__KET____DOT__u_pe__DOT__product 
        = (0xffffU & VL_MULS_III(16,16,16, (0xffffU 
                                            & VL_EXTENDS_II(16,8, 
                                                            (0xffU 
                                                             & vlTOPp->nn_accelerator__DOT__pe_weights[2U]))), 
                                 (0xffffU & VL_EXTENDS_II(16,8, (IData)(vlTOPp->nn_accelerator__DOT__pe_act_in)))));
    vlTOPp->nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__9__KET____DOT__u_pe__DOT__product 
        = (0xffffU & VL_MULS_III(16,16,16, (0xffffU 
                                            & VL_EXTENDS_II(16,8, 
                                                            (0xffU 
                                                             & ((vlTOPp->nn_accelerator__DOT__pe_weights[3U] 
                                                                 << 0x18U) 
                                                                | (vlTOPp->nn_accelerator__DOT__pe_weights[2U] 
                                                                   >> 8U))))), 
                                 (0xffffU & VL_EXTENDS_II(16,8, (IData)(vlTOPp->nn_accelerator__DOT__pe_act_in)))));
    vlTOPp->nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__10__KET____DOT__u_pe__DOT__product 
        = (0xffffU & VL_MULS_III(16,16,16, (0xffffU 
                                            & VL_EXTENDS_II(16,8, 
                                                            (0xffU 
                                                             & ((vlTOPp->nn_accelerator__DOT__pe_weights[3U] 
                                                                 << 0x10U) 
                                                                | (vlTOPp->nn_accelerator__DOT__pe_weights[2U] 
                                                                   >> 0x10U))))), 
                                 (0xffffU & VL_EXTENDS_II(16,8, (IData)(vlTOPp->nn_accelerator__DOT__pe_act_in)))));
    vlTOPp->nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__11__KET____DOT__u_pe__DOT__product 
        = (0xffffU & VL_MULS_III(16,16,16, (0xffffU 
                                            & VL_EXTENDS_II(16,8, 
                                                            (0xffU 
                                                             & ((vlTOPp->nn_accelerator__DOT__pe_weights[3U] 
                                                                 << 8U) 
                                                                | (vlTOPp->nn_accelerator__DOT__pe_weights[2U] 
                                                                   >> 0x18U))))), 
                                 (0xffffU & VL_EXTENDS_II(16,8, (IData)(vlTOPp->nn_accelerator__DOT__pe_act_in)))));
    vlTOPp->nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__12__KET____DOT__u_pe__DOT__product 
        = (0xffffU & VL_MULS_III(16,16,16, (0xffffU 
                                            & VL_EXTENDS_II(16,8, 
                                                            (0xffU 
                                                             & vlTOPp->nn_accelerator__DOT__pe_weights[3U]))), 
                                 (0xffffU & VL_EXTENDS_II(16,8, (IData)(vlTOPp->nn_accelerator__DOT__pe_act_in)))));
    vlTOPp->nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__13__KET____DOT__u_pe__DOT__product 
        = (0xffffU & VL_MULS_III(16,16,16, (0xffffU 
                                            & VL_EXTENDS_II(16,8, 
                                                            (0xffU 
                                                             & ((vlTOPp->nn_accelerator__DOT__pe_weights[4U] 
                                                                 << 0x18U) 
                                                                | (vlTOPp->nn_accelerator__DOT__pe_weights[3U] 
                                                                   >> 8U))))), 
                                 (0xffffU & VL_EXTENDS_II(16,8, (IData)(vlTOPp->nn_accelerator__DOT__pe_act_in)))));
    vlTOPp->nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__14__KET____DOT__u_pe__DOT__product 
        = (0xffffU & VL_MULS_III(16,16,16, (0xffffU 
                                            & VL_EXTENDS_II(16,8, 
                                                            (0xffU 
                                                             & ((vlTOPp->nn_accelerator__DOT__pe_weights[4U] 
                                                                 << 0x10U) 
                                                                | (vlTOPp->nn_accelerator__DOT__pe_weights[3U] 
                                                                   >> 0x10U))))), 
                                 (0xffffU & VL_EXTENDS_II(16,8, (IData)(vlTOPp->nn_accelerator__DOT__pe_act_in)))));
    vlTOPp->nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__15__KET____DOT__u_pe__DOT__product 
        = (0xffffU & VL_MULS_III(16,16,16, (0xffffU 
                                            & VL_EXTENDS_II(16,8, 
                                                            (0xffU 
                                                             & ((vlTOPp->nn_accelerator__DOT__pe_weights[4U] 
                                                                 << 8U) 
                                                                | (vlTOPp->nn_accelerator__DOT__pe_weights[3U] 
                                                                   >> 0x18U))))), 
                                 (0xffffU & VL_EXTENDS_II(16,8, (IData)(vlTOPp->nn_accelerator__DOT__pe_act_in)))));
    vlTOPp->nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__16__KET____DOT__u_pe__DOT__product 
        = (0xffffU & VL_MULS_III(16,16,16, (0xffffU 
                                            & VL_EXTENDS_II(16,8, 
                                                            (0xffU 
                                                             & vlTOPp->nn_accelerator__DOT__pe_weights[4U]))), 
                                 (0xffffU & VL_EXTENDS_II(16,8, (IData)(vlTOPp->nn_accelerator__DOT__pe_act_in)))));
    vlTOPp->nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__17__KET____DOT__u_pe__DOT__product 
        = (0xffffU & VL_MULS_III(16,16,16, (0xffffU 
                                            & VL_EXTENDS_II(16,8, 
                                                            (0xffU 
                                                             & ((vlTOPp->nn_accelerator__DOT__pe_weights[5U] 
                                                                 << 0x18U) 
                                                                | (vlTOPp->nn_accelerator__DOT__pe_weights[4U] 
                                                                   >> 8U))))), 
                                 (0xffffU & VL_EXTENDS_II(16,8, (IData)(vlTOPp->nn_accelerator__DOT__pe_act_in)))));
    vlTOPp->nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__18__KET____DOT__u_pe__DOT__product 
        = (0xffffU & VL_MULS_III(16,16,16, (0xffffU 
                                            & VL_EXTENDS_II(16,8, 
                                                            (0xffU 
                                                             & ((vlTOPp->nn_accelerator__DOT__pe_weights[5U] 
                                                                 << 0x10U) 
                                                                | (vlTOPp->nn_accelerator__DOT__pe_weights[4U] 
                                                                   >> 0x10U))))), 
                                 (0xffffU & VL_EXTENDS_II(16,8, (IData)(vlTOPp->nn_accelerator__DOT__pe_act_in)))));
    vlTOPp->nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__19__KET____DOT__u_pe__DOT__product 
        = (0xffffU & VL_MULS_III(16,16,16, (0xffffU 
                                            & VL_EXTENDS_II(16,8, 
                                                            (0xffU 
                                                             & ((vlTOPp->nn_accelerator__DOT__pe_weights[5U] 
                                                                 << 8U) 
                                                                | (vlTOPp->nn_accelerator__DOT__pe_weights[4U] 
                                                                   >> 0x18U))))), 
                                 (0xffffU & VL_EXTENDS_II(16,8, (IData)(vlTOPp->nn_accelerator__DOT__pe_act_in)))));
    vlTOPp->nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__20__KET____DOT__u_pe__DOT__product 
        = (0xffffU & VL_MULS_III(16,16,16, (0xffffU 
                                            & VL_EXTENDS_II(16,8, 
                                                            (0xffU 
                                                             & vlTOPp->nn_accelerator__DOT__pe_weights[5U]))), 
                                 (0xffffU & VL_EXTENDS_II(16,8, (IData)(vlTOPp->nn_accelerator__DOT__pe_act_in)))));
    vlTOPp->nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__21__KET____DOT__u_pe__DOT__product 
        = (0xffffU & VL_MULS_III(16,16,16, (0xffffU 
                                            & VL_EXTENDS_II(16,8, 
                                                            (0xffU 
                                                             & ((vlTOPp->nn_accelerator__DOT__pe_weights[6U] 
                                                                 << 0x18U) 
                                                                | (vlTOPp->nn_accelerator__DOT__pe_weights[5U] 
                                                                   >> 8U))))), 
                                 (0xffffU & VL_EXTENDS_II(16,8, (IData)(vlTOPp->nn_accelerator__DOT__pe_act_in)))));
    vlTOPp->nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__22__KET____DOT__u_pe__DOT__product 
        = (0xffffU & VL_MULS_III(16,16,16, (0xffffU 
                                            & VL_EXTENDS_II(16,8, 
                                                            (0xffU 
                                                             & ((vlTOPp->nn_accelerator__DOT__pe_weights[6U] 
                                                                 << 0x10U) 
                                                                | (vlTOPp->nn_accelerator__DOT__pe_weights[5U] 
                                                                   >> 0x10U))))), 
                                 (0xffffU & VL_EXTENDS_II(16,8, (IData)(vlTOPp->nn_accelerator__DOT__pe_act_in)))));
    vlTOPp->nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__23__KET____DOT__u_pe__DOT__product 
        = (0xffffU & VL_MULS_III(16,16,16, (0xffffU 
                                            & VL_EXTENDS_II(16,8, 
                                                            (0xffU 
                                                             & ((vlTOPp->nn_accelerator__DOT__pe_weights[6U] 
                                                                 << 8U) 
                                                                | (vlTOPp->nn_accelerator__DOT__pe_weights[5U] 
                                                                   >> 0x18U))))), 
                                 (0xffffU & VL_EXTENDS_II(16,8, (IData)(vlTOPp->nn_accelerator__DOT__pe_act_in)))));
    vlTOPp->nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__24__KET____DOT__u_pe__DOT__product 
        = (0xffffU & VL_MULS_III(16,16,16, (0xffffU 
                                            & VL_EXTENDS_II(16,8, 
                                                            (0xffU 
                                                             & vlTOPp->nn_accelerator__DOT__pe_weights[6U]))), 
                                 (0xffffU & VL_EXTENDS_II(16,8, (IData)(vlTOPp->nn_accelerator__DOT__pe_act_in)))));
    vlTOPp->nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__25__KET____DOT__u_pe__DOT__product 
        = (0xffffU & VL_MULS_III(16,16,16, (0xffffU 
                                            & VL_EXTENDS_II(16,8, 
                                                            (0xffU 
                                                             & ((vlTOPp->nn_accelerator__DOT__pe_weights[7U] 
                                                                 << 0x18U) 
                                                                | (vlTOPp->nn_accelerator__DOT__pe_weights[6U] 
                                                                   >> 8U))))), 
                                 (0xffffU & VL_EXTENDS_II(16,8, (IData)(vlTOPp->nn_accelerator__DOT__pe_act_in)))));
    vlTOPp->nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__26__KET____DOT__u_pe__DOT__product 
        = (0xffffU & VL_MULS_III(16,16,16, (0xffffU 
                                            & VL_EXTENDS_II(16,8, 
                                                            (0xffU 
                                                             & ((vlTOPp->nn_accelerator__DOT__pe_weights[7U] 
                                                                 << 0x10U) 
                                                                | (vlTOPp->nn_accelerator__DOT__pe_weights[6U] 
                                                                   >> 0x10U))))), 
                                 (0xffffU & VL_EXTENDS_II(16,8, (IData)(vlTOPp->nn_accelerator__DOT__pe_act_in)))));
    vlTOPp->nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__27__KET____DOT__u_pe__DOT__product 
        = (0xffffU & VL_MULS_III(16,16,16, (0xffffU 
                                            & VL_EXTENDS_II(16,8, 
                                                            (0xffU 
                                                             & ((vlTOPp->nn_accelerator__DOT__pe_weights[7U] 
                                                                 << 8U) 
                                                                | (vlTOPp->nn_accelerator__DOT__pe_weights[6U] 
                                                                   >> 0x18U))))), 
                                 (0xffffU & VL_EXTENDS_II(16,8, (IData)(vlTOPp->nn_accelerator__DOT__pe_act_in)))));
    vlTOPp->nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__28__KET____DOT__u_pe__DOT__product 
        = (0xffffU & VL_MULS_III(16,16,16, (0xffffU 
                                            & VL_EXTENDS_II(16,8, 
                                                            (0xffU 
                                                             & vlTOPp->nn_accelerator__DOT__pe_weights[7U]))), 
                                 (0xffffU & VL_EXTENDS_II(16,8, (IData)(vlTOPp->nn_accelerator__DOT__pe_act_in)))));
    vlTOPp->nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__29__KET____DOT__u_pe__DOT__product 
        = (0xffffU & VL_MULS_III(16,16,16, (0xffffU 
                                            & VL_EXTENDS_II(16,8, 
                                                            (0xffU 
                                                             & ((vlTOPp->nn_accelerator__DOT__pe_weights[8U] 
                                                                 << 0x18U) 
                                                                | (vlTOPp->nn_accelerator__DOT__pe_weights[7U] 
                                                                   >> 8U))))), 
                                 (0xffffU & VL_EXTENDS_II(16,8, (IData)(vlTOPp->nn_accelerator__DOT__pe_act_in)))));
    vlTOPp->nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__30__KET____DOT__u_pe__DOT__product 
        = (0xffffU & VL_MULS_III(16,16,16, (0xffffU 
                                            & VL_EXTENDS_II(16,8, 
                                                            (0xffU 
                                                             & ((vlTOPp->nn_accelerator__DOT__pe_weights[8U] 
                                                                 << 0x10U) 
                                                                | (vlTOPp->nn_accelerator__DOT__pe_weights[7U] 
                                                                   >> 0x10U))))), 
                                 (0xffffU & VL_EXTENDS_II(16,8, (IData)(vlTOPp->nn_accelerator__DOT__pe_act_in)))));
    vlTOPp->nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__31__KET____DOT__u_pe__DOT__product 
        = (0xffffU & VL_MULS_III(16,16,16, (0xffffU 
                                            & VL_EXTENDS_II(16,8, 
                                                            (0xffU 
                                                             & ((vlTOPp->nn_accelerator__DOT__pe_weights[8U] 
                                                                 << 8U) 
                                                                | (vlTOPp->nn_accelerator__DOT__pe_weights[7U] 
                                                                   >> 0x18U))))), 
                                 (0xffffU & VL_EXTENDS_II(16,8, (IData)(vlTOPp->nn_accelerator__DOT__pe_act_in)))));
    vlTOPp->nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__32__KET____DOT__u_pe__DOT__product 
        = (0xffffU & VL_MULS_III(16,16,16, (0xffffU 
                                            & VL_EXTENDS_II(16,8, 
                                                            (0xffU 
                                                             & vlTOPp->nn_accelerator__DOT__pe_weights[8U]))), 
                                 (0xffffU & VL_EXTENDS_II(16,8, (IData)(vlTOPp->nn_accelerator__DOT__pe_act_in)))));
    vlTOPp->nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__33__KET____DOT__u_pe__DOT__product 
        = (0xffffU & VL_MULS_III(16,16,16, (0xffffU 
                                            & VL_EXTENDS_II(16,8, 
                                                            (0xffU 
                                                             & ((vlTOPp->nn_accelerator__DOT__pe_weights[9U] 
                                                                 << 0x18U) 
                                                                | (vlTOPp->nn_accelerator__DOT__pe_weights[8U] 
                                                                   >> 8U))))), 
                                 (0xffffU & VL_EXTENDS_II(16,8, (IData)(vlTOPp->nn_accelerator__DOT__pe_act_in)))));
    vlTOPp->nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__34__KET____DOT__u_pe__DOT__product 
        = (0xffffU & VL_MULS_III(16,16,16, (0xffffU 
                                            & VL_EXTENDS_II(16,8, 
                                                            (0xffU 
                                                             & ((vlTOPp->nn_accelerator__DOT__pe_weights[9U] 
                                                                 << 0x10U) 
                                                                | (vlTOPp->nn_accelerator__DOT__pe_weights[8U] 
                                                                   >> 0x10U))))), 
                                 (0xffffU & VL_EXTENDS_II(16,8, (IData)(vlTOPp->nn_accelerator__DOT__pe_act_in)))));
    vlTOPp->nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__35__KET____DOT__u_pe__DOT__product 
        = (0xffffU & VL_MULS_III(16,16,16, (0xffffU 
                                            & VL_EXTENDS_II(16,8, 
                                                            (0xffU 
                                                             & ((vlTOPp->nn_accelerator__DOT__pe_weights[9U] 
                                                                 << 8U) 
                                                                | (vlTOPp->nn_accelerator__DOT__pe_weights[8U] 
                                                                   >> 0x18U))))), 
                                 (0xffffU & VL_EXTENDS_II(16,8, (IData)(vlTOPp->nn_accelerator__DOT__pe_act_in)))));
    vlTOPp->nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__36__KET____DOT__u_pe__DOT__product 
        = (0xffffU & VL_MULS_III(16,16,16, (0xffffU 
                                            & VL_EXTENDS_II(16,8, 
                                                            (0xffU 
                                                             & vlTOPp->nn_accelerator__DOT__pe_weights[9U]))), 
                                 (0xffffU & VL_EXTENDS_II(16,8, (IData)(vlTOPp->nn_accelerator__DOT__pe_act_in)))));
    vlTOPp->nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__37__KET____DOT__u_pe__DOT__product 
        = (0xffffU & VL_MULS_III(16,16,16, (0xffffU 
                                            & VL_EXTENDS_II(16,8, 
                                                            (0xffU 
                                                             & ((vlTOPp->nn_accelerator__DOT__pe_weights[0xaU] 
                                                                 << 0x18U) 
                                                                | (vlTOPp->nn_accelerator__DOT__pe_weights[9U] 
                                                                   >> 8U))))), 
                                 (0xffffU & VL_EXTENDS_II(16,8, (IData)(vlTOPp->nn_accelerator__DOT__pe_act_in)))));
    vlTOPp->nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__38__KET____DOT__u_pe__DOT__product 
        = (0xffffU & VL_MULS_III(16,16,16, (0xffffU 
                                            & VL_EXTENDS_II(16,8, 
                                                            (0xffU 
                                                             & ((vlTOPp->nn_accelerator__DOT__pe_weights[0xaU] 
                                                                 << 0x10U) 
                                                                | (vlTOPp->nn_accelerator__DOT__pe_weights[9U] 
                                                                   >> 0x10U))))), 
                                 (0xffffU & VL_EXTENDS_II(16,8, (IData)(vlTOPp->nn_accelerator__DOT__pe_act_in)))));
    vlTOPp->nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__39__KET____DOT__u_pe__DOT__product 
        = (0xffffU & VL_MULS_III(16,16,16, (0xffffU 
                                            & VL_EXTENDS_II(16,8, 
                                                            (0xffU 
                                                             & ((vlTOPp->nn_accelerator__DOT__pe_weights[0xaU] 
                                                                 << 8U) 
                                                                | (vlTOPp->nn_accelerator__DOT__pe_weights[9U] 
                                                                   >> 0x18U))))), 
                                 (0xffffU & VL_EXTENDS_II(16,8, (IData)(vlTOPp->nn_accelerator__DOT__pe_act_in)))));
    vlTOPp->nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__40__KET____DOT__u_pe__DOT__product 
        = (0xffffU & VL_MULS_III(16,16,16, (0xffffU 
                                            & VL_EXTENDS_II(16,8, 
                                                            (0xffU 
                                                             & vlTOPp->nn_accelerator__DOT__pe_weights[0xaU]))), 
                                 (0xffffU & VL_EXTENDS_II(16,8, (IData)(vlTOPp->nn_accelerator__DOT__pe_act_in)))));
    vlTOPp->nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__41__KET____DOT__u_pe__DOT__product 
        = (0xffffU & VL_MULS_III(16,16,16, (0xffffU 
                                            & VL_EXTENDS_II(16,8, 
                                                            (0xffU 
                                                             & ((vlTOPp->nn_accelerator__DOT__pe_weights[0xbU] 
                                                                 << 0x18U) 
                                                                | (vlTOPp->nn_accelerator__DOT__pe_weights[0xaU] 
                                                                   >> 8U))))), 
                                 (0xffffU & VL_EXTENDS_II(16,8, (IData)(vlTOPp->nn_accelerator__DOT__pe_act_in)))));
    vlTOPp->nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__42__KET____DOT__u_pe__DOT__product 
        = (0xffffU & VL_MULS_III(16,16,16, (0xffffU 
                                            & VL_EXTENDS_II(16,8, 
                                                            (0xffU 
                                                             & ((vlTOPp->nn_accelerator__DOT__pe_weights[0xbU] 
                                                                 << 0x10U) 
                                                                | (vlTOPp->nn_accelerator__DOT__pe_weights[0xaU] 
                                                                   >> 0x10U))))), 
                                 (0xffffU & VL_EXTENDS_II(16,8, (IData)(vlTOPp->nn_accelerator__DOT__pe_act_in)))));
    vlTOPp->nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__43__KET____DOT__u_pe__DOT__product 
        = (0xffffU & VL_MULS_III(16,16,16, (0xffffU 
                                            & VL_EXTENDS_II(16,8, 
                                                            (0xffU 
                                                             & ((vlTOPp->nn_accelerator__DOT__pe_weights[0xbU] 
                                                                 << 8U) 
                                                                | (vlTOPp->nn_accelerator__DOT__pe_weights[0xaU] 
                                                                   >> 0x18U))))), 
                                 (0xffffU & VL_EXTENDS_II(16,8, (IData)(vlTOPp->nn_accelerator__DOT__pe_act_in)))));
    vlTOPp->nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__44__KET____DOT__u_pe__DOT__product 
        = (0xffffU & VL_MULS_III(16,16,16, (0xffffU 
                                            & VL_EXTENDS_II(16,8, 
                                                            (0xffU 
                                                             & vlTOPp->nn_accelerator__DOT__pe_weights[0xbU]))), 
                                 (0xffffU & VL_EXTENDS_II(16,8, (IData)(vlTOPp->nn_accelerator__DOT__pe_act_in)))));
    vlTOPp->nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__45__KET____DOT__u_pe__DOT__product 
        = (0xffffU & VL_MULS_III(16,16,16, (0xffffU 
                                            & VL_EXTENDS_II(16,8, 
                                                            (0xffU 
                                                             & ((vlTOPp->nn_accelerator__DOT__pe_weights[0xcU] 
                                                                 << 0x18U) 
                                                                | (vlTOPp->nn_accelerator__DOT__pe_weights[0xbU] 
                                                                   >> 8U))))), 
                                 (0xffffU & VL_EXTENDS_II(16,8, (IData)(vlTOPp->nn_accelerator__DOT__pe_act_in)))));
    vlTOPp->nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__46__KET____DOT__u_pe__DOT__product 
        = (0xffffU & VL_MULS_III(16,16,16, (0xffffU 
                                            & VL_EXTENDS_II(16,8, 
                                                            (0xffU 
                                                             & ((vlTOPp->nn_accelerator__DOT__pe_weights[0xcU] 
                                                                 << 0x10U) 
                                                                | (vlTOPp->nn_accelerator__DOT__pe_weights[0xbU] 
                                                                   >> 0x10U))))), 
                                 (0xffffU & VL_EXTENDS_II(16,8, (IData)(vlTOPp->nn_accelerator__DOT__pe_act_in)))));
    vlTOPp->nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__47__KET____DOT__u_pe__DOT__product 
        = (0xffffU & VL_MULS_III(16,16,16, (0xffffU 
                                            & VL_EXTENDS_II(16,8, 
                                                            (0xffU 
                                                             & ((vlTOPp->nn_accelerator__DOT__pe_weights[0xcU] 
                                                                 << 8U) 
                                                                | (vlTOPp->nn_accelerator__DOT__pe_weights[0xbU] 
                                                                   >> 0x18U))))), 
                                 (0xffffU & VL_EXTENDS_II(16,8, (IData)(vlTOPp->nn_accelerator__DOT__pe_act_in)))));
    vlTOPp->nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__48__KET____DOT__u_pe__DOT__product 
        = (0xffffU & VL_MULS_III(16,16,16, (0xffffU 
                                            & VL_EXTENDS_II(16,8, 
                                                            (0xffU 
                                                             & vlTOPp->nn_accelerator__DOT__pe_weights[0xcU]))), 
                                 (0xffffU & VL_EXTENDS_II(16,8, (IData)(vlTOPp->nn_accelerator__DOT__pe_act_in)))));
    vlTOPp->nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__49__KET____DOT__u_pe__DOT__product 
        = (0xffffU & VL_MULS_III(16,16,16, (0xffffU 
                                            & VL_EXTENDS_II(16,8, 
                                                            (0xffU 
                                                             & ((vlTOPp->nn_accelerator__DOT__pe_weights[0xdU] 
                                                                 << 0x18U) 
                                                                | (vlTOPp->nn_accelerator__DOT__pe_weights[0xcU] 
                                                                   >> 8U))))), 
                                 (0xffffU & VL_EXTENDS_II(16,8, (IData)(vlTOPp->nn_accelerator__DOT__pe_act_in)))));
    vlTOPp->nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__50__KET____DOT__u_pe__DOT__product 
        = (0xffffU & VL_MULS_III(16,16,16, (0xffffU 
                                            & VL_EXTENDS_II(16,8, 
                                                            (0xffU 
                                                             & ((vlTOPp->nn_accelerator__DOT__pe_weights[0xdU] 
                                                                 << 0x10U) 
                                                                | (vlTOPp->nn_accelerator__DOT__pe_weights[0xcU] 
                                                                   >> 0x10U))))), 
                                 (0xffffU & VL_EXTENDS_II(16,8, (IData)(vlTOPp->nn_accelerator__DOT__pe_act_in)))));
    vlTOPp->nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__51__KET____DOT__u_pe__DOT__product 
        = (0xffffU & VL_MULS_III(16,16,16, (0xffffU 
                                            & VL_EXTENDS_II(16,8, 
                                                            (0xffU 
                                                             & ((vlTOPp->nn_accelerator__DOT__pe_weights[0xdU] 
                                                                 << 8U) 
                                                                | (vlTOPp->nn_accelerator__DOT__pe_weights[0xcU] 
                                                                   >> 0x18U))))), 
                                 (0xffffU & VL_EXTENDS_II(16,8, (IData)(vlTOPp->nn_accelerator__DOT__pe_act_in)))));
    vlTOPp->nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__52__KET____DOT__u_pe__DOT__product 
        = (0xffffU & VL_MULS_III(16,16,16, (0xffffU 
                                            & VL_EXTENDS_II(16,8, 
                                                            (0xffU 
                                                             & vlTOPp->nn_accelerator__DOT__pe_weights[0xdU]))), 
                                 (0xffffU & VL_EXTENDS_II(16,8, (IData)(vlTOPp->nn_accelerator__DOT__pe_act_in)))));
    vlTOPp->nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__53__KET____DOT__u_pe__DOT__product 
        = (0xffffU & VL_MULS_III(16,16,16, (0xffffU 
                                            & VL_EXTENDS_II(16,8, 
                                                            (0xffU 
                                                             & ((vlTOPp->nn_accelerator__DOT__pe_weights[0xeU] 
                                                                 << 0x18U) 
                                                                | (vlTOPp->nn_accelerator__DOT__pe_weights[0xdU] 
                                                                   >> 8U))))), 
                                 (0xffffU & VL_EXTENDS_II(16,8, (IData)(vlTOPp->nn_accelerator__DOT__pe_act_in)))));
    vlTOPp->nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__54__KET____DOT__u_pe__DOT__product 
        = (0xffffU & VL_MULS_III(16,16,16, (0xffffU 
                                            & VL_EXTENDS_II(16,8, 
                                                            (0xffU 
                                                             & ((vlTOPp->nn_accelerator__DOT__pe_weights[0xeU] 
                                                                 << 0x10U) 
                                                                | (vlTOPp->nn_accelerator__DOT__pe_weights[0xdU] 
                                                                   >> 0x10U))))), 
                                 (0xffffU & VL_EXTENDS_II(16,8, (IData)(vlTOPp->nn_accelerator__DOT__pe_act_in)))));
    vlTOPp->nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__55__KET____DOT__u_pe__DOT__product 
        = (0xffffU & VL_MULS_III(16,16,16, (0xffffU 
                                            & VL_EXTENDS_II(16,8, 
                                                            (0xffU 
                                                             & ((vlTOPp->nn_accelerator__DOT__pe_weights[0xeU] 
                                                                 << 8U) 
                                                                | (vlTOPp->nn_accelerator__DOT__pe_weights[0xdU] 
                                                                   >> 0x18U))))), 
                                 (0xffffU & VL_EXTENDS_II(16,8, (IData)(vlTOPp->nn_accelerator__DOT__pe_act_in)))));
    vlTOPp->nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__56__KET____DOT__u_pe__DOT__product 
        = (0xffffU & VL_MULS_III(16,16,16, (0xffffU 
                                            & VL_EXTENDS_II(16,8, 
                                                            (0xffU 
                                                             & vlTOPp->nn_accelerator__DOT__pe_weights[0xeU]))), 
                                 (0xffffU & VL_EXTENDS_II(16,8, (IData)(vlTOPp->nn_accelerator__DOT__pe_act_in)))));
    vlTOPp->nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__57__KET____DOT__u_pe__DOT__product 
        = (0xffffU & VL_MULS_III(16,16,16, (0xffffU 
                                            & VL_EXTENDS_II(16,8, 
                                                            (0xffU 
                                                             & ((vlTOPp->nn_accelerator__DOT__pe_weights[0xfU] 
                                                                 << 0x18U) 
                                                                | (vlTOPp->nn_accelerator__DOT__pe_weights[0xeU] 
                                                                   >> 8U))))), 
                                 (0xffffU & VL_EXTENDS_II(16,8, (IData)(vlTOPp->nn_accelerator__DOT__pe_act_in)))));
    vlTOPp->nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__58__KET____DOT__u_pe__DOT__product 
        = (0xffffU & VL_MULS_III(16,16,16, (0xffffU 
                                            & VL_EXTENDS_II(16,8, 
                                                            (0xffU 
                                                             & ((vlTOPp->nn_accelerator__DOT__pe_weights[0xfU] 
                                                                 << 0x10U) 
                                                                | (vlTOPp->nn_accelerator__DOT__pe_weights[0xeU] 
                                                                   >> 0x10U))))), 
                                 (0xffffU & VL_EXTENDS_II(16,8, (IData)(vlTOPp->nn_accelerator__DOT__pe_act_in)))));
    vlTOPp->nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__59__KET____DOT__u_pe__DOT__product 
        = (0xffffU & VL_MULS_III(16,16,16, (0xffffU 
                                            & VL_EXTENDS_II(16,8, 
                                                            (0xffU 
                                                             & ((vlTOPp->nn_accelerator__DOT__pe_weights[0xfU] 
                                                                 << 8U) 
                                                                | (vlTOPp->nn_accelerator__DOT__pe_weights[0xeU] 
                                                                   >> 0x18U))))), 
                                 (0xffffU & VL_EXTENDS_II(16,8, (IData)(vlTOPp->nn_accelerator__DOT__pe_act_in)))));
    vlTOPp->nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__60__KET____DOT__u_pe__DOT__product 
        = (0xffffU & VL_MULS_III(16,16,16, (0xffffU 
                                            & VL_EXTENDS_II(16,8, 
                                                            (0xffU 
                                                             & vlTOPp->nn_accelerator__DOT__pe_weights[0xfU]))), 
                                 (0xffffU & VL_EXTENDS_II(16,8, (IData)(vlTOPp->nn_accelerator__DOT__pe_act_in)))));
    vlTOPp->nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__61__KET____DOT__u_pe__DOT__product 
        = (0xffffU & VL_MULS_III(16,16,16, (0xffffU 
                                            & VL_EXTENDS_II(16,8, 
                                                            (0xffU 
                                                             & (vlTOPp->nn_accelerator__DOT__pe_weights[0xfU] 
                                                                >> 8U)))), 
                                 (0xffffU & VL_EXTENDS_II(16,8, (IData)(vlTOPp->nn_accelerator__DOT__pe_act_in)))));
    vlTOPp->nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__62__KET____DOT__u_pe__DOT__product 
        = (0xffffU & VL_MULS_III(16,16,16, (0xffffU 
                                            & VL_EXTENDS_II(16,8, 
                                                            (0xffU 
                                                             & (vlTOPp->nn_accelerator__DOT__pe_weights[0xfU] 
                                                                >> 0x10U)))), 
                                 (0xffffU & VL_EXTENDS_II(16,8, (IData)(vlTOPp->nn_accelerator__DOT__pe_act_in)))));
    vlTOPp->nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__63__KET____DOT__u_pe__DOT__product 
        = (0xffffU & VL_MULS_III(16,16,16, (0xffffU 
                                            & VL_EXTENDS_II(16,8, 
                                                            (0xffU 
                                                             & (vlTOPp->nn_accelerator__DOT__pe_weights[0xfU] 
                                                                >> 0x18U)))), 
                                 (0xffffU & VL_EXTENDS_II(16,8, (IData)(vlTOPp->nn_accelerator__DOT__pe_act_in)))));
}

VL_INLINE_OPT void Vnn_accelerator::_combo__TOP__4(Vnn_accelerator__Syms* __restrict vlSymsp) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vnn_accelerator::_combo__TOP__4\n"); );
    Vnn_accelerator* const __restrict vlTOPp VL_ATTR_UNUSED = vlSymsp->TOPp;
    // Body
    vlTOPp->reg_rdata = ((8U & (IData)(vlTOPp->reg_addr))
                          ? 0xdeadbeefU : ((4U & (IData)(vlTOPp->reg_addr))
                                            ? ((2U 
                                                & (IData)(vlTOPp->reg_addr))
                                                ? (
                                                   (1U 
                                                    & (IData)(vlTOPp->reg_addr))
                                                    ? 0xdeadbeefU
                                                    : (IData)(vlTOPp->nn_accelerator__DOT__action_out))
                                                : (
                                                   (1U 
                                                    & (IData)(vlTOPp->reg_addr))
                                                    ? 
                                                   (((IData)(vlTOPp->nn_accelerator__DOT__status_busy) 
                                                     << 1U) 
                                                    | (IData)(vlTOPp->nn_accelerator__DOT__status_done))
                                                    : (IData)(vlTOPp->nn_accelerator__DOT__ctrl_start)))
                                            : ((2U 
                                                & (IData)(vlTOPp->reg_addr))
                                                ? (
                                                   (1U 
                                                    & (IData)(vlTOPp->reg_addr))
                                                    ? 
                                                   ((0xffffff00U 
                                                     & ((- (IData)(
                                                                   (1U 
                                                                    & (vlTOPp->nn_accelerator__DOT__obs_reg
                                                                       [3U] 
                                                                       >> 7U)))) 
                                                        << 8U)) 
                                                    | vlTOPp->nn_accelerator__DOT__obs_reg
                                                    [3U])
                                                    : 
                                                   ((0xffffff00U 
                                                     & ((- (IData)(
                                                                   (1U 
                                                                    & (vlTOPp->nn_accelerator__DOT__obs_reg
                                                                       [2U] 
                                                                       >> 7U)))) 
                                                        << 8U)) 
                                                    | vlTOPp->nn_accelerator__DOT__obs_reg
                                                    [2U]))
                                                : (
                                                   (1U 
                                                    & (IData)(vlTOPp->reg_addr))
                                                    ? 
                                                   ((0xffffff00U 
                                                     & ((- (IData)(
                                                                   (1U 
                                                                    & (vlTOPp->nn_accelerator__DOT__obs_reg
                                                                       [1U] 
                                                                       >> 7U)))) 
                                                        << 8U)) 
                                                    | vlTOPp->nn_accelerator__DOT__obs_reg
                                                    [1U])
                                                    : 
                                                   ((0xffffff00U 
                                                     & ((- (IData)(
                                                                   (1U 
                                                                    & (vlTOPp->nn_accelerator__DOT__obs_reg
                                                                       [0U] 
                                                                       >> 7U)))) 
                                                        << 8U)) 
                                                    | vlTOPp->nn_accelerator__DOT__obs_reg
                                                    [0U])))));
}

void Vnn_accelerator::_eval(Vnn_accelerator__Syms* __restrict vlSymsp) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vnn_accelerator::_eval\n"); );
    Vnn_accelerator* const __restrict vlTOPp VL_ATTR_UNUSED = vlSymsp->TOPp;
    // Body
    if (((IData)(vlTOPp->clk) & (~ (IData)(vlTOPp->__Vclklast__TOP__clk)))) {
        vlTOPp->_sequent__TOP__1(vlSymsp);
    }
    vlTOPp->_combo__TOP__4(vlSymsp);
    // Final
    vlTOPp->__Vclklast__TOP__clk = vlTOPp->clk;
}

VL_INLINE_OPT QData Vnn_accelerator::_change_request(Vnn_accelerator__Syms* __restrict vlSymsp) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vnn_accelerator::_change_request\n"); );
    Vnn_accelerator* const __restrict vlTOPp VL_ATTR_UNUSED = vlSymsp->TOPp;
    // Body
    return (vlTOPp->_change_request_1(vlSymsp));
}

VL_INLINE_OPT QData Vnn_accelerator::_change_request_1(Vnn_accelerator__Syms* __restrict vlSymsp) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vnn_accelerator::_change_request_1\n"); );
    Vnn_accelerator* const __restrict vlTOPp VL_ATTR_UNUSED = vlSymsp->TOPp;
    // Body
    // Change detection
    QData __req = false;  // Logically a bool
    return __req;
}

#ifdef VL_DEBUG
void Vnn_accelerator::_eval_debug_assertions() {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vnn_accelerator::_eval_debug_assertions\n"); );
    // Body
    if (VL_UNLIKELY((clk & 0xfeU))) {
        Verilated::overWidthError("clk");}
    if (VL_UNLIKELY((rst_n & 0xfeU))) {
        Verilated::overWidthError("rst_n");}
    if (VL_UNLIKELY((reg_addr & 0xf0U))) {
        Verilated::overWidthError("reg_addr");}
    if (VL_UNLIKELY((reg_we & 0xfeU))) {
        Verilated::overWidthError("reg_we");}
}
#endif  // VL_DEBUG
