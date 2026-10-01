#include "interrupts.h"
#include "pagetable.h"
#include "types.h"
#include "print.h"
#include "memory.h"

#define PAGE_TBL_ENTRY_SIZE

static PrintCtx cvarPrintCtx = {0};

void kernel_main(void* magic , void* infoptr , void* p4_table){
  //enable_sse();
  idt_init();
  cvar_init_allocator_ctx();
  cvar_init_pt_ctx();
  cvar_bootstrap_pt();

  multiboot_info* info = (multiboot_info*)infoptr;
  info->framebuffer_addr = cvar_add_physical_to_pt(info->framebuffer_addr , info->framebuffer_bpp * info->framebuffer_height * info->framebuffer_width / 8);
  video_init(info);
  clear_screen((Color){.r = 0 , .g = 0 , .b = 255, .a = 0});

  PrintCtx printCtx = {};


  cvar_print("Hello world %n\n" , COLOR_CYAN , COLOR_BLACK);
}
