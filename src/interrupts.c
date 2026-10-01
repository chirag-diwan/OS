#include "interrupts.h"
#include "pagetable.h"
#include "print.h"
#include "types.h"

__attribute__((aligned(16))) idt_entry_t idt[256];

static u8 pageTablemade;

void exception_handler(void* stackframe) {
  u8 pt_ready = cvar_pagetable_ready();
  if(pt_ready){
    interrupt_frame* frame = ((interrupt_frame*)stackframe);
    cvar_print("Exception occured \n Error Code: %n \n RIP: %x \n", COLOR_RED, COLOR_BLACK , frame->error_code , frame->rip); cvar_print("\n", COLOR_RED, COLOR_BLACK);
  }
}

void idt_set_descriptor(u8 vector, ISR isr, u8 flags) {
  idt_entry_t* descriptor = &idt[vector];

  descriptor->isr_low        = (u64)isr & 0xFFFF;
  descriptor->kernel_cs      = 0x08;
  descriptor->ist            = 0;
  descriptor->attributes     = flags;
  descriptor->isr_mid        = ((u64)isr >> 16) & 0xFFFF;
  descriptor->isr_high       = ((u64)isr >> 32) & 0xFFFFFFFF;
  descriptor->reserved       = 0;
}

void idt_init() {
  for (u8 vector = 0; vector < 32; vector++) {
    idt_set_descriptor(vector, isr_stub_table[vector], 0x8E);
  }
}
