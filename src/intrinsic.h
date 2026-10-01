#ifndef CVAR_INTRINSIC_H
#define CVAR_INTRINSIC_H
#include <stdint.h>

static inline uint64_t read_cr0(void){
  uint64_t value;
  __asm__ volatile ("mov %%cr0, %0" : "=r"(value));
  return value;
}

static inline void write_cr0(uint64_t value){
  __asm__ volatile ("mov %0, %%cr0" :: "r"(value) : "memory");
}

static inline uint64_t read_cr4(void){
  uint64_t value;
  __asm__ volatile ("mov %%cr4, %0" : "=r"(value));
  return value;
}

static inline void write_cr4(uint64_t value){
  __asm__ volatile ("mov %0, %%cr4" :: "r"(value) : "memory");
}

void enable_sse(void){
  uint64_t cr0 = read_cr0();
  cr0 &= ~(1ULL << 2);
  cr0 |= (1ULL << 1);
  write_cr0(cr0);
  uint64_t cr4 = read_cr4();
  cr4 |= (1ULL << 9);
  cr4 |= (1ULL << 10);
  write_cr4(cr4);
}


#endif
