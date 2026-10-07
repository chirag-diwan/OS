#include "acpi.h"
#include "allocator/buddy_allocator.h"
#include "cpuid.h"
#include "driver/ioapic.h"
#include "driver/keyboard.h"
#include "gdt.h"
#include "interrupts/interrupts.h"
#include "multiboot.h"
#include "ptbl/pagetable.h"
#include "datastructures/ring_buffer.h"
#include "intdef.h"
#include "print.h"

void kernel_main(void* magic , void* infoptr , void* p4_table){
  multiboot_info* info = (multiboot_info*)infoptr;

  u64 base_addr = 0;
  u64 size = 0;
  get_available_memory_map(info, &base_addr, &size);

  if(size == 0) return;

  init_buddy_allocr((void*)base_addr, size);
  get_arena_base_capacity(&base_addr, &size);

  FeatureRegs regs;
  get_features(&regs);

  //Allow NXE
  u64 val = rdmsr(0xC0000080);
  val |= (1ull << 11);
  wrmsr(0xC0000080, val);

  cvar_init_pt_ctx();
  cvar_bootstrap_pt();

  setup_new_gdt();
  idt_init();

  info->framebuffer_addr = cvar_add_physical_page_base_to_pt(
      info->framebuffer_addr ,
      info->framebuffer_bpp * info->framebuffer_height * info->framebuffer_width / 8 ,
      PRESENT | WRITABLE ,
      PRESENT | WRITABLE ,
      PRESENT | WRITABLE ,
      PRESENT | WRITABLE | WRITE_THROUGH | EXECUTE_DISABLE
      );
  video_init(info);
  clear_screen(COLOR_GRAY);


  RSDP_t* rsdp = search_rsdp_signature();
  if(rsdp->revision != 0){
    cvar_print("RSDP Revision not supported\n" , NULL);
    return;
  }

  const RSDT* rsdt = (RSDT*)cvar_add_physical_page_base_to_pt(
      (u64)rsdp->rsdt_address,
      CVAR_KERNEL_PAGE_SIZE,
      PRESENT | EXECUTE_DISABLE | WRITABLE,
      PRESENT | EXECUTE_DISABLE | WRITABLE,
      PRESENT | EXECUTE_DISABLE | WRITABLE ,
      PRESENT | EXECUTE_DISABLE);

  u64 madt_addr = (u64)find_table(rsdt , 4 , "APIC");
  MADT* madt = (MADT*)madt_addr;

  init_ioapic(madt);

  init_keyboard(getLocalApicId(), getVirtualLocalApic(), getVirtualIORegSel(), getVirtualIORegWin(), getIntOverrides());

  enable_keyboard_interrupt();

  enable_interrupts();

  RingBuffer* scCodeBuf = getScanCodeBuffer();

  while(true){
    u8 sc = ringbuffer_read_8b(scCodeBuf);
    if (sc && !(sc & 0x80)) {
      print_char(keymap[sc], COLOR_WHITE, COLOR_BLACK);
    }
  }
}
