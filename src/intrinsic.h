#ifndef CVAR_INTRINSIC_H
#define CVAR_INTRINSIC_H

#include "intdef.h"

extern u64 read_cr0(void);
extern void write_cr0(u64 value);
extern u64 read_cr4(void);
extern void write_cr4(u64 value);

void enable_sse(void){
  u64 cr0 = read_cr0();
  cr0 &= ~(1ULL << 2);
  cr0 |= (1ULL << 1);
  write_cr0(cr0);
  u64 cr4 = read_cr4();
  cr4 |= (1ULL << 9);
  cr4 |= (1ULL << 10);
  write_cr4(cr4);
}

#endif
