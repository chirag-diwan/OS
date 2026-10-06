#include "interrupts.h"
#include "driver/ioapic.h"
#include "ports.h"
#include "print.h"
#include "intdef.h"

__attribute__((aligned(16))) idt_entry_t idt[256];

void exception_handler(void* stackframe) {
  interrupt_frame* frame = ((interrupt_frame*)stackframe);
  cvar_print("Exception occured\nError Code : %u\nRIP : %x\n" , frame->error_code , frame->rip);
}

static const char keymap[128] = {
  [0x1E] = 'a',
  [0x30] = 'b',
  [0x2E] = 'c',
  [0x20] = 'd',
  [0x12] = 'e',
  [0x21] = 'f',
  [0x22] = 'g',
  [0x23] = 'h',
  [0x17] = 'i',
  [0x24] = 'j',
  [0x25] = 'k',
  [0x26] = 'l',
  [0x32] = 'm',
  [0x31] = 'n',
  [0x18] = 'o',
  [0x19] = 'p',
  [0x10] = 'q',
  [0x13] = 'r',
  [0x1F] = 's',
  [0x14] = 't',
  [0x16] = 'u',
  [0x2F] = 'v',
  [0x11] = 'w',
  [0x2D] = 'x',
  [0x15] = 'y',
  [0x2C] = 'z',
};


void keyboard_handler(){
  u8 sc = inb(0x60);
  if (sc & 0x80) {
    sc &= 0x7F;
  } else {
    print_char(keymap[sc], COLOR_WHITE, COLOR_BLACK);
  }
  lapic_write(LAPIC_EOI_REG, 0);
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
  for (u8 vector = 0; vector < 34; vector++) {
    idt_set_descriptor(vector, isr_stub_table[vector], 0x8E);
  }
}

