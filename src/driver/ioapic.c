#include "ioapic.h"

static IoApicDriverCtx ctx;

void debug_dump_ioapic_pin(u8 pin) {
  u8 reg_low = 0x10 + (pin * 2);
  u8 reg_high = 0x10 + (pin * 2) + 1;

  u32 low_val = ioapic_read(reg_low);
  u32 high_val = ioapic_read(reg_high);

  cvar_print("IOAPIC Pin %u -> High: %x | Low: %x\n", pin, high_val, low_val);
}

u64 getVirtualIORegSel (){
  return ctx.virtualIORegSel;
}

u64 getVirtualIORegWin (){
  return ctx.virtualIORegWin;
}

u64 getVirtualLocalApic (){
  return ctx.virtualLocalApic;
}

u64 getLocalApicId (){
  return ctx.localApicId;
}

Vector getIntOverrides (){
  return ctx.intOverrides;
}

void lapic_write(u32 reg_offset, u32 value) {
  volatile u32* reg = (volatile u32*)(ctx.virtualLocalApic + reg_offset);
  *reg = value;
}

u32 lapic_read(u32 reg_offset) {
  volatile u32* reg = (volatile u32*)(ctx.virtualLocalApic + reg_offset);
  return *reg;
}

void ioapic_write(u8 offset, u32 val) {
  *(u32*)ctx.virtualIORegSel = offset;
  *(u32*)ctx.virtualIORegWin = val;
}

u32 ioapic_read(u8 offset) {
  *(u32*)ctx.virtualIORegSel = offset;
  return *(u32*)ctx.virtualIORegWin;
}

void init_ioapic(const MADT* madt){
  cvar_print("ctx : %x\n , kernel_start : %x\n , kernel_end : %x\n" , (u64)&ctx, (u64)kernel_start , (u64)kernel_end);
  //while(true){
  //}
  outb(0xFF, 0x21); // Mask all IRQs 0-7
  outb(0xFF, 0xA1); // Mask all IRQs 8-15 (Slave PIC)

  outb(0x22, 0x70); //IMCR select
  outb(0x23, 0x01); //IMCR int pass through APIC

  ctx.virtualLocalApic = cvar_add_physical_page_base_to_pt(madt->localAPICAddress, CVAR_KERNEL_PAGE_SIZE,
      PRESENT | WRITABLE,
      PRESENT | WRITABLE,
      PRESENT | WRITABLE,
      PRESENT | WRITABLE | CACHE_DISABLE | EXECUTE_DISABLE );

  u64 physicalIORegSel = NULL;
  u64 physicalIORegWin = NULL;
  u64 physicalLocalApicOverride = NULL;
  u64 localApicId = NULL;
  Vector intOverrides = vector_new();

  parse_madt(madt , &localApicId , &physicalIORegSel , &physicalIORegWin , &physicalLocalApicOverride , &intOverrides);

  ctx.localApicId = localApicId;
  ctx.virtualIORegSel = cvar_add_physical_page_base_to_pt(physicalIORegSel,
      CVAR_KERNEL_PAGE_SIZE,
      PRESENT | WRITABLE,
      PRESENT | WRITABLE,
      PRESENT | WRITABLE,
      PRESENT | WRITABLE | CACHE_DISABLE | EXECUTE_DISABLE);
  ctx.virtualIORegWin = cvar_add_physical_page_base_to_pt(physicalIORegWin,
      CVAR_KERNEL_PAGE_SIZE,
      PRESENT | WRITABLE,
      PRESENT | WRITABLE,
      PRESENT | WRITABLE,
      PRESENT | WRITABLE | CACHE_DISABLE | EXECUTE_DISABLE);
  if(physicalLocalApicOverride){
    ctx.virtualLocalApic = cvar_add_physical_page_base_to_pt(physicalLocalApicOverride,
        CVAR_KERNEL_PAGE_SIZE,
        PRESENT | WRITABLE,
        PRESENT | WRITABLE,
        PRESENT | WRITABLE,
        PRESENT | WRITABLE | CACHE_DISABLE | EXECUTE_DISABLE);
  }
  ctx.intOverrides = vector_move(&intOverrides);
}
