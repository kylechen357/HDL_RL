// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design implementation internals
// See Vnn_accelerator.h for the primary calling header

#include "Vnn_accelerator.h"
#include "Vnn_accelerator__Syms.h"

//==========

VL_CTOR_IMP(Vnn_accelerator) {
    Vnn_accelerator__Syms* __restrict vlSymsp = __VlSymsp = new Vnn_accelerator__Syms(this, name());
    Vnn_accelerator* const __restrict vlTOPp VL_ATTR_UNUSED = vlSymsp->TOPp;
    // Reset internal values
    
    // Reset structure values
    _ctor_var_reset();
}

void Vnn_accelerator::__Vconfigure(Vnn_accelerator__Syms* vlSymsp, bool first) {
    if (false && first) {}  // Prevent unused
    this->__VlSymsp = vlSymsp;
    if (false && this->__VlSymsp) {}  // Prevent unused
    Verilated::timeunit(-9);
    Verilated::timeprecision(-12);
}

Vnn_accelerator::~Vnn_accelerator() {
    VL_DO_CLEAR(delete __VlSymsp, __VlSymsp = NULL);
}

void Vnn_accelerator::_initial__TOP__2(Vnn_accelerator__Syms* __restrict vlSymsp) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vnn_accelerator::_initial__TOP__2\n"); );
    Vnn_accelerator* const __restrict vlTOPp VL_ATTR_UNUSED = vlSymsp->TOPp;
    // Variables
    WData/*447:0*/ __Vtemp4[14];
    WData/*447:0*/ __Vtemp5[14];
    WData/*447:0*/ __Vtemp6[14];
    WData/*415:0*/ __Vtemp7[13];
    WData/*415:0*/ __Vtemp8[13];
    WData/*415:0*/ __Vtemp9[13];
    // Body
    __Vtemp4[0U] = 0x2e686578U;
    __Vtemp4[1U] = 0x735f6c31U;
    __Vtemp4[2U] = 0x69676874U;
    __Vtemp4[3U] = 0x612f7765U;
    __Vtemp4[4U] = 0x2f646174U;
    __Vtemp4[5U] = 0x6d2f2e2eU;
    __Vtemp4[6U] = 0x342f7369U;
    __Vtemp4[7U] = 0x68617365U;
    __Vtemp4[8U] = 0x524c2f70U;
    __Vtemp4[9U] = 0x48444c5fU;
    __Vtemp4[0xaU] = 0x68656e2fU;
    __Vtemp4[0xbU] = 0x796c6563U;
    __Vtemp4[0xcU] = 0x6d652f6bU;
    __Vtemp4[0xdU] = 0x2f686fU;
    VL_READMEM_N(true, 512, 4, 0, VL_CVT_PACK_STR_NW(14, __Vtemp4)
                 , vlTOPp->nn_accelerator__DOT__w_l1_cols
                 , 0, ~0ULL);
    __Vtemp5[0U] = 0x2e686578U;
    __Vtemp5[1U] = 0x735f6c32U;
    __Vtemp5[2U] = 0x69676874U;
    __Vtemp5[3U] = 0x612f7765U;
    __Vtemp5[4U] = 0x2f646174U;
    __Vtemp5[5U] = 0x6d2f2e2eU;
    __Vtemp5[6U] = 0x342f7369U;
    __Vtemp5[7U] = 0x68617365U;
    __Vtemp5[8U] = 0x524c2f70U;
    __Vtemp5[9U] = 0x48444c5fU;
    __Vtemp5[0xaU] = 0x68656e2fU;
    __Vtemp5[0xbU] = 0x796c6563U;
    __Vtemp5[0xcU] = 0x6d652f6bU;
    __Vtemp5[0xdU] = 0x2f686fU;
    VL_READMEM_N(true, 512, 64, 0, VL_CVT_PACK_STR_NW(14, __Vtemp5)
                 , vlTOPp->nn_accelerator__DOT__w_l2_cols
                 , 0, ~0ULL);
    __Vtemp6[0U] = 0x2e686578U;
    __Vtemp6[1U] = 0x735f6c33U;
    __Vtemp6[2U] = 0x69676874U;
    __Vtemp6[3U] = 0x612f7765U;
    __Vtemp6[4U] = 0x2f646174U;
    __Vtemp6[5U] = 0x6d2f2e2eU;
    __Vtemp6[6U] = 0x342f7369U;
    __Vtemp6[7U] = 0x68617365U;
    __Vtemp6[8U] = 0x524c2f70U;
    __Vtemp6[9U] = 0x48444c5fU;
    __Vtemp6[0xaU] = 0x68656e2fU;
    __Vtemp6[0xbU] = 0x796c6563U;
    __Vtemp6[0xcU] = 0x6d652f6bU;
    __Vtemp6[0xdU] = 0x2f686fU;
    VL_READMEM_N(true, 512, 64, 0, VL_CVT_PACK_STR_NW(14, __Vtemp6)
                 , vlTOPp->nn_accelerator__DOT__w_l3_cols
                 , 0, ~0ULL);
    __Vtemp7[0U] = 0x2e686578U;
    __Vtemp7[1U] = 0x735f6c31U;
    __Vtemp7[2U] = 0x2f626961U;
    __Vtemp7[3U] = 0x64617461U;
    __Vtemp7[4U] = 0x2f2e2e2fU;
    __Vtemp7[5U] = 0x2f73696dU;
    __Vtemp7[6U] = 0x61736534U;
    __Vtemp7[7U] = 0x4c2f7068U;
    __Vtemp7[8U] = 0x444c5f52U;
    __Vtemp7[9U] = 0x656e2f48U;
    __Vtemp7[0xaU] = 0x6c656368U;
    __Vtemp7[0xbU] = 0x652f6b79U;
    __Vtemp7[0xcU] = 0x2f686f6dU;
    VL_READMEM_N(true, 32, 64, 0, VL_CVT_PACK_STR_NW(13, __Vtemp7)
                 , vlTOPp->nn_accelerator__DOT__b_l1
                 , 0, ~0ULL);
    __Vtemp8[0U] = 0x2e686578U;
    __Vtemp8[1U] = 0x735f6c32U;
    __Vtemp8[2U] = 0x2f626961U;
    __Vtemp8[3U] = 0x64617461U;
    __Vtemp8[4U] = 0x2f2e2e2fU;
    __Vtemp8[5U] = 0x2f73696dU;
    __Vtemp8[6U] = 0x61736534U;
    __Vtemp8[7U] = 0x4c2f7068U;
    __Vtemp8[8U] = 0x444c5f52U;
    __Vtemp8[9U] = 0x656e2f48U;
    __Vtemp8[0xaU] = 0x6c656368U;
    __Vtemp8[0xbU] = 0x652f6b79U;
    __Vtemp8[0xcU] = 0x2f686f6dU;
    VL_READMEM_N(true, 32, 64, 0, VL_CVT_PACK_STR_NW(13, __Vtemp8)
                 , vlTOPp->nn_accelerator__DOT__b_l2
                 , 0, ~0ULL);
    __Vtemp9[0U] = 0x2e686578U;
    __Vtemp9[1U] = 0x735f6c33U;
    __Vtemp9[2U] = 0x2f626961U;
    __Vtemp9[3U] = 0x64617461U;
    __Vtemp9[4U] = 0x2f2e2e2fU;
    __Vtemp9[5U] = 0x2f73696dU;
    __Vtemp9[6U] = 0x61736534U;
    __Vtemp9[7U] = 0x4c2f7068U;
    __Vtemp9[8U] = 0x444c5f52U;
    __Vtemp9[9U] = 0x656e2f48U;
    __Vtemp9[0xaU] = 0x6c656368U;
    __Vtemp9[0xbU] = 0x652f6b79U;
    __Vtemp9[0xcU] = 0x2f686f6dU;
    VL_READMEM_N(true, 32, 2, 0, VL_CVT_PACK_STR_NW(13, __Vtemp9)
                 , vlTOPp->nn_accelerator__DOT__b_l3
                 , 0, ~0ULL);
}

void Vnn_accelerator::_settle__TOP__3(Vnn_accelerator__Syms* __restrict vlSymsp) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vnn_accelerator::_settle__TOP__3\n"); );
    Vnn_accelerator* const __restrict vlTOPp VL_ATTR_UNUSED = vlSymsp->TOPp;
    // Body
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

void Vnn_accelerator::_eval_initial(Vnn_accelerator__Syms* __restrict vlSymsp) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vnn_accelerator::_eval_initial\n"); );
    Vnn_accelerator* const __restrict vlTOPp VL_ATTR_UNUSED = vlSymsp->TOPp;
    // Body
    vlTOPp->__Vclklast__TOP__clk = vlTOPp->clk;
    vlTOPp->_initial__TOP__2(vlSymsp);
}

void Vnn_accelerator::final() {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vnn_accelerator::final\n"); );
    // Variables
    Vnn_accelerator__Syms* __restrict vlSymsp = this->__VlSymsp;
    Vnn_accelerator* const __restrict vlTOPp VL_ATTR_UNUSED = vlSymsp->TOPp;
}

void Vnn_accelerator::_eval_settle(Vnn_accelerator__Syms* __restrict vlSymsp) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vnn_accelerator::_eval_settle\n"); );
    Vnn_accelerator* const __restrict vlTOPp VL_ATTR_UNUSED = vlSymsp->TOPp;
    // Body
    vlTOPp->_settle__TOP__3(vlSymsp);
}

void Vnn_accelerator::_ctor_var_reset() {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vnn_accelerator::_ctor_var_reset\n"); );
    // Body
    clk = VL_RAND_RESET_I(1);
    rst_n = VL_RAND_RESET_I(1);
    reg_addr = VL_RAND_RESET_I(4);
    reg_we = VL_RAND_RESET_I(1);
    reg_wdata = VL_RAND_RESET_I(32);
    reg_rdata = VL_RAND_RESET_I(32);
    { int __Vi0=0; for (; __Vi0<4; ++__Vi0) {
            VL_RAND_RESET_W(512, nn_accelerator__DOT__w_l1_cols[__Vi0]);
    }}
    { int __Vi0=0; for (; __Vi0<64; ++__Vi0) {
            VL_RAND_RESET_W(512, nn_accelerator__DOT__w_l2_cols[__Vi0]);
    }}
    { int __Vi0=0; for (; __Vi0<64; ++__Vi0) {
            VL_RAND_RESET_W(512, nn_accelerator__DOT__w_l3_cols[__Vi0]);
    }}
    { int __Vi0=0; for (; __Vi0<64; ++__Vi0) {
            nn_accelerator__DOT__b_l1[__Vi0] = VL_RAND_RESET_I(32);
    }}
    { int __Vi0=0; for (; __Vi0<64; ++__Vi0) {
            nn_accelerator__DOT__b_l2[__Vi0] = VL_RAND_RESET_I(32);
    }}
    { int __Vi0=0; for (; __Vi0<2; ++__Vi0) {
            nn_accelerator__DOT__b_l3[__Vi0] = VL_RAND_RESET_I(32);
    }}
    { int __Vi0=0; for (; __Vi0<4; ++__Vi0) {
            nn_accelerator__DOT__obs_reg[__Vi0] = VL_RAND_RESET_I(8);
    }}
    nn_accelerator__DOT__ctrl_start = VL_RAND_RESET_I(1);
    nn_accelerator__DOT__status_done = VL_RAND_RESET_I(1);
    nn_accelerator__DOT__status_busy = VL_RAND_RESET_I(1);
    nn_accelerator__DOT__action_out = VL_RAND_RESET_I(1);
    { int __Vi0=0; for (; __Vi0<64; ++__Vi0) {
            nn_accelerator__DOT__act_l1[__Vi0] = VL_RAND_RESET_I(8);
    }}
    { int __Vi0=0; for (; __Vi0<64; ++__Vi0) {
            nn_accelerator__DOT__act_l2[__Vi0] = VL_RAND_RESET_I(8);
    }}
    nn_accelerator__DOT__pe_clr = VL_RAND_RESET_I(1);
    nn_accelerator__DOT__pe_en = VL_RAND_RESET_I(1);
    nn_accelerator__DOT__pe_act_in = VL_RAND_RESET_I(8);
    VL_RAND_RESET_W(512, nn_accelerator__DOT__pe_weights);
    VL_RAND_RESET_W(2048, nn_accelerator__DOT__pe_accs);
    nn_accelerator__DOT__state = VL_RAND_RESET_I(4);
    nn_accelerator__DOT__col_cnt = VL_RAND_RESET_I(7);
    nn_accelerator__DOT__relu_l1_block__DOT__biased = VL_RAND_RESET_I(32);
    nn_accelerator__DOT__relu_l1_block__DOT__shifted = VL_RAND_RESET_I(32);
    nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__biased = VL_RAND_RESET_I(32);
    nn_accelerator__DOT__relu_l2_block__DOT__relu_l2_inner__DOT__shifted = VL_RAND_RESET_I(32);
    nn_accelerator__DOT__argmax_block__DOT__s0 = VL_RAND_RESET_I(32);
    nn_accelerator__DOT__argmax_block__DOT__s1 = VL_RAND_RESET_I(32);
    nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__0__KET____DOT__u_pe__acc = VL_RAND_RESET_I(32);
    nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__1__KET____DOT__u_pe__acc = VL_RAND_RESET_I(32);
    nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__2__KET____DOT__u_pe__acc = VL_RAND_RESET_I(32);
    nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__3__KET____DOT__u_pe__acc = VL_RAND_RESET_I(32);
    nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__4__KET____DOT__u_pe__acc = VL_RAND_RESET_I(32);
    nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__5__KET____DOT__u_pe__acc = VL_RAND_RESET_I(32);
    nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__6__KET____DOT__u_pe__acc = VL_RAND_RESET_I(32);
    nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__7__KET____DOT__u_pe__acc = VL_RAND_RESET_I(32);
    nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__8__KET____DOT__u_pe__acc = VL_RAND_RESET_I(32);
    nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__9__KET____DOT__u_pe__acc = VL_RAND_RESET_I(32);
    nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__10__KET____DOT__u_pe__acc = VL_RAND_RESET_I(32);
    nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__11__KET____DOT__u_pe__acc = VL_RAND_RESET_I(32);
    nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__12__KET____DOT__u_pe__acc = VL_RAND_RESET_I(32);
    nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__13__KET____DOT__u_pe__acc = VL_RAND_RESET_I(32);
    nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__14__KET____DOT__u_pe__acc = VL_RAND_RESET_I(32);
    nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__15__KET____DOT__u_pe__acc = VL_RAND_RESET_I(32);
    nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__16__KET____DOT__u_pe__acc = VL_RAND_RESET_I(32);
    nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__17__KET____DOT__u_pe__acc = VL_RAND_RESET_I(32);
    nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__18__KET____DOT__u_pe__acc = VL_RAND_RESET_I(32);
    nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__19__KET____DOT__u_pe__acc = VL_RAND_RESET_I(32);
    nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__20__KET____DOT__u_pe__acc = VL_RAND_RESET_I(32);
    nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__21__KET____DOT__u_pe__acc = VL_RAND_RESET_I(32);
    nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__22__KET____DOT__u_pe__acc = VL_RAND_RESET_I(32);
    nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__23__KET____DOT__u_pe__acc = VL_RAND_RESET_I(32);
    nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__24__KET____DOT__u_pe__acc = VL_RAND_RESET_I(32);
    nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__25__KET____DOT__u_pe__acc = VL_RAND_RESET_I(32);
    nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__26__KET____DOT__u_pe__acc = VL_RAND_RESET_I(32);
    nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__27__KET____DOT__u_pe__acc = VL_RAND_RESET_I(32);
    nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__28__KET____DOT__u_pe__acc = VL_RAND_RESET_I(32);
    nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__29__KET____DOT__u_pe__acc = VL_RAND_RESET_I(32);
    nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__30__KET____DOT__u_pe__acc = VL_RAND_RESET_I(32);
    nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__31__KET____DOT__u_pe__acc = VL_RAND_RESET_I(32);
    nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__32__KET____DOT__u_pe__acc = VL_RAND_RESET_I(32);
    nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__33__KET____DOT__u_pe__acc = VL_RAND_RESET_I(32);
    nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__34__KET____DOT__u_pe__acc = VL_RAND_RESET_I(32);
    nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__35__KET____DOT__u_pe__acc = VL_RAND_RESET_I(32);
    nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__36__KET____DOT__u_pe__acc = VL_RAND_RESET_I(32);
    nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__37__KET____DOT__u_pe__acc = VL_RAND_RESET_I(32);
    nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__38__KET____DOT__u_pe__acc = VL_RAND_RESET_I(32);
    nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__39__KET____DOT__u_pe__acc = VL_RAND_RESET_I(32);
    nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__40__KET____DOT__u_pe__acc = VL_RAND_RESET_I(32);
    nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__41__KET____DOT__u_pe__acc = VL_RAND_RESET_I(32);
    nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__42__KET____DOT__u_pe__acc = VL_RAND_RESET_I(32);
    nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__43__KET____DOT__u_pe__acc = VL_RAND_RESET_I(32);
    nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__44__KET____DOT__u_pe__acc = VL_RAND_RESET_I(32);
    nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__45__KET____DOT__u_pe__acc = VL_RAND_RESET_I(32);
    nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__46__KET____DOT__u_pe__acc = VL_RAND_RESET_I(32);
    nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__47__KET____DOT__u_pe__acc = VL_RAND_RESET_I(32);
    nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__48__KET____DOT__u_pe__acc = VL_RAND_RESET_I(32);
    nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__49__KET____DOT__u_pe__acc = VL_RAND_RESET_I(32);
    nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__50__KET____DOT__u_pe__acc = VL_RAND_RESET_I(32);
    nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__51__KET____DOT__u_pe__acc = VL_RAND_RESET_I(32);
    nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__52__KET____DOT__u_pe__acc = VL_RAND_RESET_I(32);
    nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__53__KET____DOT__u_pe__acc = VL_RAND_RESET_I(32);
    nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__54__KET____DOT__u_pe__acc = VL_RAND_RESET_I(32);
    nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__55__KET____DOT__u_pe__acc = VL_RAND_RESET_I(32);
    nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__56__KET____DOT__u_pe__acc = VL_RAND_RESET_I(32);
    nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__57__KET____DOT__u_pe__acc = VL_RAND_RESET_I(32);
    nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__58__KET____DOT__u_pe__acc = VL_RAND_RESET_I(32);
    nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__59__KET____DOT__u_pe__acc = VL_RAND_RESET_I(32);
    nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__60__KET____DOT__u_pe__acc = VL_RAND_RESET_I(32);
    nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__61__KET____DOT__u_pe__acc = VL_RAND_RESET_I(32);
    nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__62__KET____DOT__u_pe__acc = VL_RAND_RESET_I(32);
    nn_accelerator__DOT__u_pe_array__DOT____Vcellout__pe_gen__BRA__63__KET____DOT__u_pe__acc = VL_RAND_RESET_I(32);
    nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__0__KET____DOT__u_pe__DOT__product = VL_RAND_RESET_I(16);
    nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__1__KET____DOT__u_pe__DOT__product = VL_RAND_RESET_I(16);
    nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__2__KET____DOT__u_pe__DOT__product = VL_RAND_RESET_I(16);
    nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__3__KET____DOT__u_pe__DOT__product = VL_RAND_RESET_I(16);
    nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__4__KET____DOT__u_pe__DOT__product = VL_RAND_RESET_I(16);
    nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__5__KET____DOT__u_pe__DOT__product = VL_RAND_RESET_I(16);
    nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__6__KET____DOT__u_pe__DOT__product = VL_RAND_RESET_I(16);
    nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__7__KET____DOT__u_pe__DOT__product = VL_RAND_RESET_I(16);
    nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__8__KET____DOT__u_pe__DOT__product = VL_RAND_RESET_I(16);
    nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__9__KET____DOT__u_pe__DOT__product = VL_RAND_RESET_I(16);
    nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__10__KET____DOT__u_pe__DOT__product = VL_RAND_RESET_I(16);
    nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__11__KET____DOT__u_pe__DOT__product = VL_RAND_RESET_I(16);
    nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__12__KET____DOT__u_pe__DOT__product = VL_RAND_RESET_I(16);
    nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__13__KET____DOT__u_pe__DOT__product = VL_RAND_RESET_I(16);
    nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__14__KET____DOT__u_pe__DOT__product = VL_RAND_RESET_I(16);
    nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__15__KET____DOT__u_pe__DOT__product = VL_RAND_RESET_I(16);
    nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__16__KET____DOT__u_pe__DOT__product = VL_RAND_RESET_I(16);
    nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__17__KET____DOT__u_pe__DOT__product = VL_RAND_RESET_I(16);
    nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__18__KET____DOT__u_pe__DOT__product = VL_RAND_RESET_I(16);
    nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__19__KET____DOT__u_pe__DOT__product = VL_RAND_RESET_I(16);
    nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__20__KET____DOT__u_pe__DOT__product = VL_RAND_RESET_I(16);
    nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__21__KET____DOT__u_pe__DOT__product = VL_RAND_RESET_I(16);
    nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__22__KET____DOT__u_pe__DOT__product = VL_RAND_RESET_I(16);
    nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__23__KET____DOT__u_pe__DOT__product = VL_RAND_RESET_I(16);
    nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__24__KET____DOT__u_pe__DOT__product = VL_RAND_RESET_I(16);
    nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__25__KET____DOT__u_pe__DOT__product = VL_RAND_RESET_I(16);
    nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__26__KET____DOT__u_pe__DOT__product = VL_RAND_RESET_I(16);
    nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__27__KET____DOT__u_pe__DOT__product = VL_RAND_RESET_I(16);
    nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__28__KET____DOT__u_pe__DOT__product = VL_RAND_RESET_I(16);
    nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__29__KET____DOT__u_pe__DOT__product = VL_RAND_RESET_I(16);
    nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__30__KET____DOT__u_pe__DOT__product = VL_RAND_RESET_I(16);
    nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__31__KET____DOT__u_pe__DOT__product = VL_RAND_RESET_I(16);
    nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__32__KET____DOT__u_pe__DOT__product = VL_RAND_RESET_I(16);
    nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__33__KET____DOT__u_pe__DOT__product = VL_RAND_RESET_I(16);
    nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__34__KET____DOT__u_pe__DOT__product = VL_RAND_RESET_I(16);
    nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__35__KET____DOT__u_pe__DOT__product = VL_RAND_RESET_I(16);
    nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__36__KET____DOT__u_pe__DOT__product = VL_RAND_RESET_I(16);
    nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__37__KET____DOT__u_pe__DOT__product = VL_RAND_RESET_I(16);
    nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__38__KET____DOT__u_pe__DOT__product = VL_RAND_RESET_I(16);
    nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__39__KET____DOT__u_pe__DOT__product = VL_RAND_RESET_I(16);
    nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__40__KET____DOT__u_pe__DOT__product = VL_RAND_RESET_I(16);
    nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__41__KET____DOT__u_pe__DOT__product = VL_RAND_RESET_I(16);
    nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__42__KET____DOT__u_pe__DOT__product = VL_RAND_RESET_I(16);
    nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__43__KET____DOT__u_pe__DOT__product = VL_RAND_RESET_I(16);
    nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__44__KET____DOT__u_pe__DOT__product = VL_RAND_RESET_I(16);
    nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__45__KET____DOT__u_pe__DOT__product = VL_RAND_RESET_I(16);
    nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__46__KET____DOT__u_pe__DOT__product = VL_RAND_RESET_I(16);
    nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__47__KET____DOT__u_pe__DOT__product = VL_RAND_RESET_I(16);
    nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__48__KET____DOT__u_pe__DOT__product = VL_RAND_RESET_I(16);
    nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__49__KET____DOT__u_pe__DOT__product = VL_RAND_RESET_I(16);
    nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__50__KET____DOT__u_pe__DOT__product = VL_RAND_RESET_I(16);
    nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__51__KET____DOT__u_pe__DOT__product = VL_RAND_RESET_I(16);
    nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__52__KET____DOT__u_pe__DOT__product = VL_RAND_RESET_I(16);
    nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__53__KET____DOT__u_pe__DOT__product = VL_RAND_RESET_I(16);
    nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__54__KET____DOT__u_pe__DOT__product = VL_RAND_RESET_I(16);
    nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__55__KET____DOT__u_pe__DOT__product = VL_RAND_RESET_I(16);
    nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__56__KET____DOT__u_pe__DOT__product = VL_RAND_RESET_I(16);
    nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__57__KET____DOT__u_pe__DOT__product = VL_RAND_RESET_I(16);
    nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__58__KET____DOT__u_pe__DOT__product = VL_RAND_RESET_I(16);
    nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__59__KET____DOT__u_pe__DOT__product = VL_RAND_RESET_I(16);
    nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__60__KET____DOT__u_pe__DOT__product = VL_RAND_RESET_I(16);
    nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__61__KET____DOT__u_pe__DOT__product = VL_RAND_RESET_I(16);
    nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__62__KET____DOT__u_pe__DOT__product = VL_RAND_RESET_I(16);
    nn_accelerator__DOT__u_pe_array__DOT__pe_gen__BRA__63__KET____DOT__u_pe__DOT__product = VL_RAND_RESET_I(16);
}
