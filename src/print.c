#include "print.h"
#include "font.h"
#include "types.h"

static PrintCtx ctx = {};

void video_init(multiboot_info *mbi)
{
  ctx.address =
    (u32 *)mbi->framebuffer_addr;

  ctx.pitch  = mbi->framebuffer_pitch;
  ctx.width  = mbi->framebuffer_width;
  ctx.height = mbi->framebuffer_height;
  ctx.bpp    = (u32)(mbi->framebuffer_bpp / 8);
  ctx.init = true;
}

static inline void put_pixel(u32 x, u32 y, Color color)
{
  if (x >= ctx.width || y >= ctx.height)
    return;

  u8 *pixel = (u8 *)(ctx.address) + y * ctx.pitch + x * ctx.bpp;

  if(ctx.bpp == 2){
    u16 out =  ((color.r & 0x1F) << 11) | ((color.g & 0x3F) << 5) | (color.b & 0x1F);
    *(u16*)pixel = out;
  }else if (ctx.bpp == 3) {
    pixel[0] = color.b;
    pixel[1] = color.g;
    pixel[2] = color.r;
  }else if (ctx.bpp == 4) {
    pixel[0] = color.b;
    pixel[1] = color.g;
    pixel[2] = color.r;
    pixel[3] = color.a;
  }
}

void clear_screen(Color color)
{
  for (u32 y = 0; y < ctx.height; y++) {
    for (u32 x = 0; x < ctx.width; x++) {
      put_pixel(x, y, color);
    }
  }
}

void print_char(char c, Color fgcolor, Color bgcolor)
{
  static const u32 height = CVAR_FONT_HEIGHT * FONT_SIZE;
  static const u32 width  = 8 * FONT_SIZE;

  const u8* out = font8x16[c];

  for (u32 j = 0; j < height; j++) {
    for (u32 k = 0; k < width; k++) {
      if (out[j / FONT_SIZE] & (0x80 >> (k / FONT_SIZE))) {
        put_pixel(ctx.x + k, ctx.y + j, fgcolor);
      } else {
        put_pixel(ctx.x + k, ctx.y + j, bgcolor);
      }
    }
  }

  ctx.x += width;

  if (ctx.x >= ctx.width) {
    ctx.x = 0;
    ctx.y += height;
  }

  if (ctx.y >= ctx.height)
    ctx.y = 0;
}

void cvar_print(const char *msg, Color fgcolor, Color bgcolor)
{
  if (!msg)
    return;

  u32 i = 0;

  while (msg[i] != '\0') {
    if (msg[i] == '\n') {
      ctx.x = 0;
      ctx.y += CVAR_FONT_HEIGHT * FONT_SIZE;

      if (ctx.y >= ctx.height)
        ctx.y = 0;

      i++;
      continue;
    }

    print_char(msg[i], fgcolor, bgcolor);
    i++;
  }
}

void cvar_print_u64(u64 value, Color fgcolor, Color bgcolor)
{
  char buf[21];
  u32 pos = 0;

  if (value == 0) {
    buf[pos++] = '0';
  } else {
    char reverse[20];
    i32 rpos = 0;

    while (value > 0) {
      reverse[rpos++] = '0' + (value % 10);
      value /= 10;
    }

    while (rpos > 0)
      buf[pos++] = reverse[--rpos];
  }

  buf[pos] = '\0';

  cvar_print(buf, fgcolor, bgcolor);
}

void cvar_print_hex(u64 value, Color fgcolor, Color bgcolor)
{
  static const char hex[] = "0123456789abcdef";

  char buf[17];

  buf[16] = '\0';

  for (i32 i = 15; i >= 0; i--) {
    buf[i] = hex[value & 0xF];
    value >>= 4;
  }

  cvar_print(buf, fgcolor, bgcolor);
}
