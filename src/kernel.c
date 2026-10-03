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

  idt_init();

  info->framebuffer_addr = cvar_add_physical_to_pt(info->framebuffer_addr , info->framebuffer_bpp * info->framebuffer_height * info->framebuffer_width / 8);

  video_init(info);

  enable_interrupts();


  clear_screen((Color){.r = 0 , .g = 0 , .b = 255, .a = 255});

  u8 clflush_linesize = get_clflush_linesize(regs);
  u32 cache_size = clflush_linesize * 8;

  cvar_print("Cache Size:" , COLOR_CYAN , COLOR_BLACK);
  cvar_print_u64(cache_size , COLOR_CYAN , COLOR_BLACK);
  cvar_print("\n" , COLOR_CYAN , COLOR_BLACK);

  cvar_print("Mem base addr:" , COLOR_CYAN , COLOR_BLACK);
  cvar_print_hex(base_addr, COLOR_CYAN , COLOR_BLACK);
  cvar_print("\n" , COLOR_CYAN , COLOR_BLACK);

  cvar_print("Mem size:" , COLOR_CYAN , COLOR_BLACK);
  cvar_print_u64(size , COLOR_CYAN , COLOR_BLACK);
  cvar_print("\n" , COLOR_CYAN , COLOR_BLACK);
}
