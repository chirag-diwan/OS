#ifndef CVAR_PRINT_H
#define CVAR_PRINT_H

#include "font.h"
#include "types.h"
#include "string.h"

#define Mode640x400_8    0x0100 /* 256 */
#define Mode640x480_8    0x0101 /* 256 */
#define Mode800x600_4    0x0102 /* 16 */
#define Mode800x600_8    0x0103 /* 256 */
#define Mode320x200_15   0x010D /* 32k */
#define Mode320x200_16   0x010E /* 64k */
#define Mode320x200_24   0x010F /* 16m */
#define Mode320x200_32   0x010F /* 16m */
#define Mode640x480_15   0x0110 /* 32k */
#define Mode640x480_16   0x0111 /* 64k */
#define Mode640x480_24   0x0112 /* 16m */
#define Mode640x480_32   0x0112 /* 16m */
#define Mode800x600_15   0x0113 /* 32k */
#define Mode800x600_16   0x0114 /* 64k */
#define Mode800x600_24   0x0115 /* 16m */
#define Mode800x600_32   0x0115 /* 16m */
#define Mode1024x768_15  0x0116 /* 32k */
#define Mode1024x768_16  0x0117 /* 64k */
#define Mode1024x768_24  0x0118 /* 16m */
#define Mode1024x768_32  0x0118 /* 16m */

typedef struct {
  u8 a;
  u8 r;
  u8 g;
  u8 b;
} Color;

#define VIDEO_WIDTH  1024
#define VIDEO_HEIGHT 768
#define VIDEO_BPP    32

typedef struct {
  u32 *address;
  u32 pitch;
  u32 width;
  u32 height;
  u32 bpp;
} Framebuffer;

static Framebuffer framebuffer;

static void video_init(multiboot_info *mbi)
{
  framebuffer.address =
    (u32 *)mbi->framebuffer_addr;

  framebuffer.pitch  = mbi->framebuffer_pitch;
  framebuffer.width  = mbi->framebuffer_width;
  framebuffer.height = mbi->framebuffer_height;
  framebuffer.bpp    = mbi->framebuffer_bpp;
}

static inline void put_pixel(u32 x, u32 y, Color color)
{
  if (x >= framebuffer.width || y >= framebuffer.height)
    return;

  u8 *pixel = (u8 *)(0x00200000) + y * framebuffer.pitch + x * (u32)(framebuffer.bpp / 8);

  if(framebuffer.bpp == 16){
    u16 out =  ((color.r & 0x1F) << 11) | ((color.g & 0x3F) << 5) | (color.b & 0x1F);
    *(u16*)pixel = out;
  }else if (framebuffer.bpp == 24) {
    pixel[0] = color.b;
    pixel[1] = color.g;
    pixel[2] = color.r;
  }else if (framebuffer.bpp == 32) {
    pixel[0] = color.a;
    pixel[1] = color.b;
    pixel[2] = color.g;
    pixel[3] = color.r;
  }
}

static void clear_screen(Color color)
{
  for (u32 y = 0; y < framebuffer.height; y++) {
    for (u32 x = 0; x < framebuffer.width; x++) {
      put_pixel(x, y, color);
    }
  }
}

typedef struct{
  u32 x;
  u32 y;
} PrintCtx;

static void cvar_print(PrintCtx* ctx , const char* msg){
  Color fontcolor = {
    .r = 255,
    .g = 255,
    .b = 255,
  };

  u8 out[CVAR_FONT_HEIGHT];
  u64 msg_size = cvar_strlen(msg);

#define FONT_SIZE 2
#define FONT_FRACTION 1/FONT_SIZE

  for(u64 i = 0 ; i < msg_size  ; i++){
    if(msg[i] == '\n') {
      ctx->x = 0;
      ctx->y += CVAR_FONT_HEIGHT * FONT_SIZE;

      continue;
    }

    GetFontFor(msg[i], out);

    for(u32 j = 0 ; j < CVAR_FONT_HEIGHT * FONT_SIZE; j++){
      for(i32 k = 0; k < 8 * FONT_SIZE ; k++){
        if((out[(u32)j * FONT_FRACTION] << (u32)k * FONT_FRACTION) & 0x80){
          put_pixel(ctx->x + k, ctx->y + j, fontcolor);
        }
      }
    }

    ctx->x += 8 * FONT_SIZE;

    if(ctx->x > framebuffer.width) ctx->x = 0;
    if(ctx->y > framebuffer.height) ctx->y = 0;
  }
}

#endif

