// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Symbol table internal header
//
// Internal details; most calling programs do not need this header,
// unless using verilator public meta comments.

#ifndef _VNN_ACCELERATOR__SYMS_H_
#define _VNN_ACCELERATOR__SYMS_H_  // guard

#include "verilated_heavy.h"

// INCLUDE MODULE CLASSES
#include "Vnn_accelerator.h"

// SYMS CLASS
class Vnn_accelerator__Syms : public VerilatedSyms {
  public:
    
    // LOCAL STATE
    const char* __Vm_namep;
    bool __Vm_didInit;
    
    // SUBCELL STATE
    Vnn_accelerator*               TOPp;
    
    // CREATORS
    Vnn_accelerator__Syms(Vnn_accelerator* topp, const char* namep);
    ~Vnn_accelerator__Syms() {}
    
    // METHODS
    inline const char* name() { return __Vm_namep; }
    
} VL_ATTR_ALIGNED(VL_CACHE_LINE_BYTES);

#endif  // guard
