#ifndef CVAR_MSR_H
#define CVAR_MSR_H
  
#include "intdef.h"

static inline u64 rdmsr(u32 msr_index) {
    u32 lo, hi;
    __asm__ volatile (
        "rdmsr"
        : "=a" (lo), "=d" (hi)  // Output: EAX -> lo, EDX -> hi
        : "c" (msr_index)       // Input: ECX -> MSR index
        : "memory"
    );
    return ((u64)hi << 32) | lo;
}

static inline void wrmsr(u32 msr_index, u64 value) {
    u32 lo = (u32)value;
    u32 hi = (u32)(value >> 32);
    
    __asm__ volatile (
        "wrmsr"
        : /* no outputs */
        : "c" (msr_index), "a" (lo), "d" (hi)
        : "memory"
    );
}

#endif
