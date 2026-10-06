#include "./keyboard.h"

static KeyboardDriverCtx keyboardDriverCtx;

RingBuffer* getScanCodeBuffer(){
  return &keyboardDriverCtx.scan_codes;
}

void init_keyboard(u64 localApicId , u64 virtualLocalApic , u64 virtualIORegSel , u64 virtualIORegWin, Vector overrides){
  keyboardDriverCtx.scan_codes = ringbuffer_new();
  keyboardDriverCtx.vector = 0x21;
  keyboardDriverCtx.keyboardGsi = 1;

  for_each_in_vec(IOApicIntSrcOverride, override, &overrides){
    if (override->bus_src == 0 && override->irq_src == 1) {
      keyboardDriverCtx.keyboardGsi = override->global_sys_int;
    }
  }

  u64 apic_base_msr = rdmsr(0x1B);
  apic_base_msr |= (1ull << 11);
  wrmsr(0x1B, apic_base_msr);

  u32 sivr = lapic_read(LAPIC_SPURIOUS_REG);
  sivr |= (1 << 8);
  sivr |= 0xFF; //the vector that will be sent when ghosted
  lapic_write(LAPIC_SPURIOUS_REG, sivr);
  lapic_write(LAPIC_TPR_REG, 0x00); //Set TPR to 0 to accept all interupts
}

void enable_keyboard_interrupt(){
  u8 apic_id = getLocalApicId();
  const u8 REDTBL_LOW_OFFSET  = 0x10 + (keyboardDriverCtx.keyboardGsi * 2);
  const u8 REDTBL_HIGH_OFFSET = 0x10 + (keyboardDriverCtx.keyboardGsi * 2) + 1;

  u32 high_val = (apic_id << 24);
  u32 low_val = keyboardDriverCtx.vector;
  ioapic_write(REDTBL_HIGH_OFFSET, high_val);
  ioapic_write(REDTBL_LOW_OFFSET, low_val);
}

void keyboard_handler(){
  u8 sc = inb(0x60);
  ringbuffer_push_8b(&keyboardDriverCtx.scan_codes , sc);
  lapic_write(LAPIC_EOI_REG, 0);
}

