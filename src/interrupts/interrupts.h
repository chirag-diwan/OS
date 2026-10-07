#ifndef CVAR_INTERRUPTS_H
#define CVAR_INTERRUPTS_H

#define CVAR_IDT_MAX_DESCRIPTORS 32

#include "../intdef.h"
#include "../multiboot.h"

typedef struct __attribute__((packed)) {
  u16    isr_low;      // The lower 16 bits of the ISR's address
  u16    kernel_cs;    // The GDT segment selector that the CPU will load into CS before calling the ISR
  u8	    ist;          // The IST in the TSS that the CPU will load into RSP; set to zero for now
  u8     attributes;   // Type and attributes; see the IDT page
  u16    isr_mid;      // The higher 16 bits of the lower 32 bits of the ISR's address
  u32    isr_high;     // The higher 32 bits of the ISR's address
  u32    reserved;     // Set to zero
} idt_entry_t;

typedef struct __attribute__((packed)) {
  u16	limit;
  u64	base;
} idtr_t;

typedef struct{
  u64 error_code;
  u64 rip;
  u64 cs;
  u64 rflags;
}interrupt_frame;

typedef void (*ISR)(void);

extern void enable_interrupts(void);

extern void* isr_stub_table[];

void exception_handler(void* stackframe);

void idt_set_descriptor(u8 vector, ISR isr , u8 ist , u8 flags);
void idt_init();

#endif
