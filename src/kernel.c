#include "acpi.h"
#include "buddy_allocator.h"
#include "cpuid.h"
#include "interrupts.h"
#include "multiboot.h"
#include "pagetable.h"
#include "types.h"
#include "print.h"

void kernel_main(void* magic , void* infoptr , void* p4_table){
  //enable_sse();

  multiboot_info* info = (multiboot_info*)infoptr;

  u64 base_addr = 0;
  u64 size = 0;
  get_available_memory_map(info, &base_addr, &size);

  if(size == 0) return;

  init_buddy_allocr((void*)base_addr, size);
  get_arena_base_capacity(&base_addr, &size);

  FeatureRegs regs;
  get_features(&regs);

  cvar_init_pt_ctx();
  cvar_bootstrap_pt();

  RSDP_t* rsdp = search_rsdp_signature();

  if(rsdp->revision != 0){
    cvar_print("RSDP Revision not supported\n" , NULL);
    return;
  }

  RSDT* rsdt = (RSDT*)cvar_add_physical_page_base_to_pt((u64)rsdp->rsdt_address, CVAR_KERNEL_PAGE_SIZE);
  u64 madt_addr = (u64)find_table(rsdt , 4 , "APIC");

  u64 virtualIORegSel;
  u64 virtualIORegWin;
  parse_madt(madt_addr, &virtualIORegSel, &virtualIORegWin);


  idt_init();

  info->framebuffer_addr = cvar_add_physical_page_base_to_pt(info->framebuffer_addr , info->framebuffer_bpp * info->framebuffer_height * info->framebuffer_width / 8);

  video_init(info);

  enable_interrupts();

  clear_screen((Color){.r = 0 , .g = 0 , .b = 255, .a = 255});

  cvar_print("VirtualIORegSelect : %x\n" , virtualIORegSel);
  cvar_print("VirtualIORegWindow : %x\n" , virtualIORegWin);
}
