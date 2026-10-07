#ifndef CVAR_GDT_H
#define CVAR_GDT_H

#include "intdef.h"

#define CVAR_CLEAN_STACK_SIZE 512

typedef struct __attribute__((packed)){
  u16 limit;
  u16 base;
  u8 base_upper_low;
  u8 access;
  u8 flag_limit;
  u8 base_upper_up;
}GDT;

typedef struct __attribute__((packed)){
  u16 size;
  u64 gdt_ptr;
} GDTR;

typedef struct __attribute__((packed)){
  u32 IOPB_Reserved;
  u32 Reserved4;
  u32 Reserved3;
  u32 IST7_High;
  u32 IST7_Low ;
  u32 IST6_High;
  u32 IST6_Low;
  u32 IST5_High;
  u32 IST5_Low;
  u32 IST4_High;
  u32 IST4_Low;
  u32 IST3_High;
  u32 IST3_Low;
  u32 IST2_High;
  u32 IST2_Low;
  u32 IST1_High;
  u32 IST1_Low;
  u32 Reserved2;
  u32 Reserved1;
  u32 RSP2_High;
  u32 RSP2_Low ;
  u32 RSP1_High;
  u32 RSP1_Low ;
  u32 RSP0_High;
  u32 RSP0_Low;
  u32 Reserved0;
} TSS;

void setup_new_gdt();

#endif
