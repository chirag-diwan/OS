#include "types.h"
#include "print.h"

#define PAGE_TBL_ENTRY_SIZE

static PrintCtx cvarPrintCtx = {0};

void kernel_main(void* magic , void* infoptr , void* p4_table){
  multiboot_info* info = (multiboot_info*)infoptr;


  volatile u64 framebuffer_addr = info->framebuffer_addr;
  volatile u32 framebuffer_pitch = info->framebuffer_pitch;
  volatile u32 framebuffer_width = info->framebuffer_width;
  volatile u32 framebuffer_height = info->framebuffer_height;
  volatile u8  framebuffer_bpp = info->framebuffer_bpp;
  volatile u8  framebuffer_type = info->framebuffer_type;

  volatile u16 *fb = (volatile u16 *)info->framebuffer_addr;

  video_init(info);
  //cvar_print(&cvarPrintCtx, "MSG");
  clear_screen((Color){.r = 255 , .g = 0 , .b = 0, .a = 0});

  while(true){}
}
