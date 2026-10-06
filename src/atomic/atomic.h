#ifndef CVAR_ATOMIC_H
#define CVAR_ATOMIC_H

#include "../intdef.h"

/*
 * ============================================================
 * ATOMIC EXCHANGE
 * ============================================================
 *
 * old = *mem_addr
 * *mem_addr = val
 * return old
 *
 * xchg with a memory operand is implicitly atomic on x86.
 */

static inline u64 atomic_exchange_64b(u64 val, void *mem_addr) {
  asm volatile(
      "xchgq %0, %1"
      : "+r"(val), "+m"(*(u64 *)mem_addr)
      :
      : "memory"
      );

  return val;   // old value
}

static inline u32 atomic_exchange_32b(u32 val, void *mem_addr) {
  asm volatile(
      "xchgl %0, %1"
      : "+r"(val), "+m"(*(u32 *)mem_addr)
      :
      : "memory"
      );

  return val;
}

static inline u16 atomic_exchange_16b(u16 val, void *mem_addr) {
  asm volatile(
      "xchgw %0, %1"
      : "+r"(val), "+m"(*(u16 *)mem_addr)
      :
      : "memory"
      );

  return val;
}

static inline u8 atomic_exchange_8b(u8 val, void *mem_addr) {
  asm volatile(
      "xchgb %0, %1"
      : "+r"(val), "+m"(*(u8 *)mem_addr)
      :
      : "memory"
      );

  return val;
}


/*
 * ============================================================
 * ATOMIC ADD
 * ============================================================
 *
 * *mem_addr += val
 *
 * Does not return the old value.
 */

static inline void atomic_add_64b(u64 val, void *mem_addr) {
  asm volatile(
      "lock addq %1, %0"
      : "+m"(*(u64 *)mem_addr)
      : "ir"(val)
      : "memory"
      );
}

static inline void atomic_add_32b(u32 val, void *mem_addr) {
  asm volatile(
      "lock addl %1, %0"
      : "+m"(*(u32 *)mem_addr)
      : "ir"(val)
      : "memory"
      );
}

static inline void atomic_add_16b(u16 val, void *mem_addr) {
  asm volatile(
      "lock addw %1, %0"
      : "+m"(*(u16 *)mem_addr)
      : "ir"(val)
      : "memory"
      );
}

static inline void atomic_add_8b(u8 val, void *mem_addr) {
  asm volatile(
      "lock addb %1, %0"
      : "+m"(*(u8 *)mem_addr)
      : "ir"(val)
      : "memory"
      );
}


/*
 * ============================================================
 * ATOMIC FETCH-ADD / EXCHANGE-ADD
 * ============================================================
 *
 * old = *mem_addr
 * *mem_addr += val
 * return old
 *
 * xadd does:
 *
 *     temp = memory
 *     register = temp
 *     memory = memory + register
 */

static inline u64 atomic_fetch_add_64b(u64 val, void *mem_addr) {
  asm volatile(
      "lock xaddq %0, %1"
      : "+r"(val), "+m"(*(u64 *)mem_addr)
      :
      : "memory"
      );

  return val;
}

static inline u32 atomic_fetch_add_32b(u32 val, void *mem_addr) {
  asm volatile(
      "lock xaddl %0, %1"
      : "+r"(val), "+m"(*(u32 *)mem_addr)
      :
      : "memory"
      );

  return val;
}

static inline u16 atomic_fetch_add_16b(u16 val, void *mem_addr) {
  asm volatile(
      "lock xaddw %0, %1"
      : "+r"(val), "+m"(*(u16 *)mem_addr)
      :
      : "memory"
      );

  return val;
}

static inline u8 atomic_fetch_add_8b(u8 val, void *mem_addr) {
  asm volatile(
      "lock xaddb %0, %1"
      : "+r"(val), "+m"(*(u8 *)mem_addr)
      :
      : "memory"
      );

  return val;
}


/*
 * ============================================================
 * ATOMIC FETCH-SUB
 * ============================================================
 *
 * old = *mem_addr
 * *mem_addr -= val
 * return old
 */

static inline u64 atomic_fetch_sub_64b(u64 val, void *mem_addr) {
  val = (u64)(-(i64)val);

  asm volatile(
      "lock xaddq %0, %1"
      : "+r"(val), "+m"(*(u64 *)mem_addr)
      :
      : "memory"
      );

  return val;
}

static inline u32 atomic_fetch_sub_32b(u32 val, void *mem_addr) {
  val = (u32)(-(i32)val);

  asm volatile(
      "lock xaddl %0, %1"
      : "+r"(val), "+m"(*(u32 *)mem_addr)
      :
      : "memory"
      );

  return val;
}

static inline u16 atomic_fetch_sub_16b(u16 val, void *mem_addr) {
  val = (u16)(-(i16)val);

  asm volatile(
      "lock xaddw %0, %1"
      : "+r"(val), "+m"(*(u16 *)mem_addr)
      :
      : "memory"
      );

  return val;
}

static inline u8 atomic_fetch_sub_8b(u8 val, void *mem_addr) {
  val = (u8)(-(i8)val);

  asm volatile(
      "lock xaddb %0, %1"
      : "+r"(val), "+m"(*(u8 *)mem_addr)
      :
      : "memory"
      );

  return val;
}


/*
 * ============================================================
 * COMPARE-EXCHANGE / COMPARE-AND-SWAP
 * ============================================================
 *
 * old = *mem_addr
 *
 * if (*mem_addr == expected)
 *     *mem_addr = desired;
 *
 * return old
 *
 * The accumulator (AL/AX/EAX/RAX) contains expected.
 *
 * On failure, CMPXCHG puts the actual memory value into
 * the accumulator, so the returned value is the actual old
 * value.
 */

static inline u64 atomic_cmpxchg_64b(
    u64 expected,
    u64 desired,
    void *mem_addr) {
  asm volatile(
      "lock cmpxchgq %2, %1"
      : "+a"(expected),
      "+m"(*(u64 *)mem_addr)
      : "r"(desired)
      : "memory"
      );

  return expected;
}

static inline u32 atomic_cmpxchg_32b(
    u32 expected,
    u32 desired,
    void *mem_addr) {
  asm volatile(
      "lock cmpxchgl %2, %1"
      : "+a"(expected),
      "+m"(*(u32 *)mem_addr)
      : "r"(desired)
      : "memory"
      );

  return expected;
}

static inline u16 atomic_cmpxchg_16b(
    u16 expected,
    u16 desired,
    void *mem_addr) {
  asm volatile(
      "lock cmpxchgw %2, %1"
      : "+a"(expected),
      "+m"(*(u16 *)mem_addr)
      : "r"(desired)
      : "memory"
      );

  return expected;
}

static inline u8 atomic_cmpxchg_8b(
    u8 expected,
    u8 desired,
    void *mem_addr) {
  asm volatile(
      "lock cmpxchgb %2, %1"
      : "+a"(expected),
      "+m"(*(u8 *)mem_addr)
      : "r"(desired)
      : "memory"
      );

  return expected;
}


/*
 * ============================================================
 * COMPARE-EXCHANGE -> BOOLEAN
 * ============================================================
 *
 * return true  = exchange happened
 * return false = exchange did not happen
 */

static inline u8 atomic_compare_exchange_64b(
    u64 *mem_addr,
    u64 *expected,
    u64 desired) {
  u64 old = *expected;

  asm volatile(
      "lock cmpxchgq %3, %1"
      : "+a"(old),
      "+m"(*mem_addr)
      : "ir"(old),
      "r"(desired)
      : "memory"
      );

  if (old == *expected)
    return true;

  *expected = old;
  return false;
}

static inline u8 atomic_compare_exchange_32b(
    u32 *mem_addr,
    u32 *expected,
    u32 desired) {
  u32 old = *expected;

  asm volatile(
      "lock cmpxchgl %3, %1"
      : "+a"(old),
      "+m"(*mem_addr)
      : "ir"(old),
      "r"(desired)
      : "memory"
      );

  if (old == *expected)
    return true;

  *expected = old;
  return false;
}

static inline u8 atomic_compare_exchange_16b(
    u16 *mem_addr,
    u16 *expected,
    u16 desired) {
  u16 old = *expected;

  asm volatile(
      "lock cmpxchgw %3, %1"
      : "+a"(old),
      "+m"(*mem_addr)
      : "ir"(old),
      "r"(desired)
      : "memory"
      );

  if (old == *expected)
    return true;

  *expected = old;
  return false;
}

static inline u8 atomic_compare_exchange_8b(
    u8 *mem_addr,
    u8 *expected,
    u8 desired) {
  u8 old = *expected;

  asm volatile(
      "lock cmpxchgb %3, %1"
      : "+a"(old),
      "+m"(*mem_addr)
      : "ir"(old),
      "r"(desired)
      : "memory"
      );

  if (old == *expected)
    return true;

  *expected = old;
  return false;
}


/*
 * ============================================================
 * ATOMIC INC
 * ============================================================
 */

static inline void atomic_inc_64b(void *mem_addr) {
  asm volatile(
      "lock incq %0"
      : "+m"(*(u64 *)mem_addr)
      :
      : "memory"
      );
}

static inline void atomic_inc_32b(void *mem_addr) {
  asm volatile(
      "lock incl %0"
      : "+m"(*(u32 *)mem_addr)
      :
      : "memory"
      );
}

static inline void atomic_inc_16b(void *mem_addr) {
  asm volatile(
      "lock incw %0"
      : "+m"(*(u16 *)mem_addr)
      :
      : "memory"
      );
}

static inline void atomic_inc_8b(void *mem_addr) {
  asm volatile(
      "lock incb %0"
      : "+m"(*(u8 *)mem_addr)
      :
      : "memory"
      );
}

#endif
