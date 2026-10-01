#include "print.h"
#include <stdarg.h>

static Framebuffer framebuffer;

void video_init(multiboot_info *mbi)
{
  framebuffer.address =
    (u32 *)mbi->framebuffer_addr;

  framebuffer.pitch  = mbi->framebuffer_pitch;
  framebuffer.width  = mbi->framebuffer_width;
  framebuffer.height = mbi->framebuffer_height;
  framebuffer.bpp    = (u32)(mbi->framebuffer_bpp / 8);
}

static inline void put_pixel(u32 x, u32 y, Color color)
{
  if (x >= framebuffer.width || y >= framebuffer.height)
    return;

  u8 *pixel = (u8 *)(framebuffer.address) + y * framebuffer.pitch + x * framebuffer.bpp;

  if(framebuffer.bpp == 2){
    u16 out =  ((color.r & 0x1F) << 11) | ((color.g & 0x3F) << 5) | (color.b & 0x1F);
    *(u16*)pixel = out;
  }else if (framebuffer.bpp == 3) {
    pixel[0] = color.b;
    pixel[1] = color.g;
    pixel[2] = color.r;
  }else if (framebuffer.bpp == 4) {
    pixel[0] = color.b;
    pixel[1] = color.g;
    pixel[2] = color.r;
    pixel[3] = color.a;
  }
}

void clear_screen(Color color)
{
  for (u32 y = 0; y < framebuffer.height; y++) {
    for (u32 x = 0; x < framebuffer.width; x++) {
      put_pixel(x, y, color);
    }
  }
}

static PrintCtx ctx;

void cvar_print(const char *msg, Color fgcolor, Color bgcolor , ...)
{
  static u8 out[CVAR_FONT_HEIGHT];

  static u32 height = CVAR_FONT_HEIGHT * FONT_SIZE;
  static u32 width  = 8 * FONT_SIZE;

  va_list args;
  va_start(args, bgcolor);

  u64 i = 0;

  while (msg[i] != '\0') {
    if (msg[i] == '\n') {
      ctx.x = 0;
      ctx.y += height;
      i++;
      continue;
    }

    if (msg[i] == '%' && msg[i + 1] != '\0') {
      if (msg[i + 1] == 's') {
        const char *str = va_arg(args, const char *);

        if (str != 0)
          cvar_print(str, fgcolor, bgcolor);

        i += 2;
        continue;
      }

      else if (msg[i + 1] == 'n') {
        u64 value = va_arg(args, u64);

        char buf[32];
        u32 pos = 0;

        if (value == 0) {
          buf[pos++] = '0';
        } else {
          char reverse[32];
          u32 rpos = 0;

          while (value > 0) {
            reverse[rpos++] = '0' + (value % 10);
            value /= 10;
          }

          while (rpos > 0)
            buf[pos++] = reverse[--rpos];
        }

        buf[pos] = '\0';

        cvar_print(buf, fgcolor, bgcolor);

        i += 2;
        continue;
      }

      else if (msg[i + 1] == 'x') {
        u64 value = va_arg(args, u64);

        char buf[17];
        const char *hex = "0123456789abcdef";

        buf[16] = '\0';

        for (i32 j = 15; j >= 0; j--) {
          buf[j] = hex[value & 0xF];
          value >>= 4;
        }

        cvar_print(buf, fgcolor, bgcolor);

        i += 2;
        continue;
      }
    }

    GetFontFor(msg[i], out);
    for (u32 j = 0; j < height; j++) {
      for (i32 k = 0; k < width; k++) {

        if ((out[(u32)(j * FONT_FRACTION)]
              << (u32)(k * FONT_FRACTION)) & 0x80) {

          put_pixel(ctx.x + k, ctx.y + j, fgcolor);

        } else {
          put_pixel(ctx.x + k, ctx.y + j, bgcolor);
        }
      }
    }

    ctx.x += width;

    if (ctx.x > framebuffer.width)
      ctx.x = 0;

    if (ctx.y > framebuffer.height)
      ctx.y = 0;

    i++;
  }

  va_end(args);
}
