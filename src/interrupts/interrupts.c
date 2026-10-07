#include "interrupts.h"
#include "../print.h"
#include "../intdef.h"

__attribute__((aligned(16))) idt_entry_t idt[256];

void exception_handler(void* stackframe) {
  interrupt_frame* frame = ((interrupt_frame*)stackframe);
  cvar_print("Exception occured\nError Code : %u\nRIP : %x\n" , frame->error_code , frame->rip);
}

void idt_set_descriptor(u8 vector, ISR isr , u8 ist , u8 flags) {
  idt_entry_t* descriptor = &idt[vector];

  descriptor->isr_low        = (u64)isr & 0xFFFF;
  descriptor->kernel_cs      = 0x08;
  descriptor->ist            = ist;
  descriptor->attributes     = flags;
  descriptor->isr_mid        = ((u64)isr >> 16) & 0xFFFF;
  descriptor->isr_high       = ((u64)isr >> 32) & 0xFFFFFFFF;
  descriptor->reserved       = 0;
}

void idt_init() {
  for (u8 vector = 0; vector < 34; vector++) {
    idt_set_descriptor(vector, isr_stub_table[vector] , 0x0 , 0x8E);
  }
}

