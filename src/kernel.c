#include "pagetable.h"
#include "types.h"
#include "print.h"
#include "memory.h"
#include "intrinsic.h"

#define PAGE_TBL_ENTRY_SIZE

static PrintCtx cvarPrintCtx = {0};

void kernel_main(void* magic , void* infoptr , void* p4_table){
  //enable_sse();
  
  AllocatorCtx ctx = cvar_get_allocator_ctx();
  PageTableCtx pt_ctx = cvar_get_pt_ctx(&ctx);

  cvar_bootstrap_pt(&ctx , &pt_ctx);

  multiboot_info* info = (multiboot_info*)infoptr;
  info->framebuffer_addr = cvar_add_physical_to_pt(&ctx , &pt_ctx , info->framebuffer_addr , info->framebuffer_bpp * info->framebuffer_height * info->framebuffer_width / 8);
  video_init(info);
  clear_screen((Color){.r = 0 , .g = 0 , .b = 255, .a = 0});
  
  PrintCtx printCtx = {};
  cvar_print(&printCtx, "Hello world \n" , COLOR_CYAN , COLOR_BLACK);
  cvar_print(&printCtx, "Multiline support \n" , COLOR_CYAN , COLOR_BLACK);
}
