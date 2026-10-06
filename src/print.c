#include "print.h"
#include "font.h"
#include "string.h"
#include "intdef.h"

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
  if(c == '\n' || c == '\r'){
    ctx.x = 0;
    ctx.y += CVAR_FONT_HEIGHT * FONT_SIZE;

    if (ctx.y >= ctx.height)
      ctx.y = 0;
    return;
  }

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

static void cvar_print_string(const char *msg, Color fgcolor, Color bgcolor)
{
  if (!msg)
    return;

  u32 i = 0;

  while (msg[i] != '\0') {
    print_char(msg[i], fgcolor, bgcolor);
    i++;
  }
}

static void cvar_print_u64(u64 value, Color fgcolor, Color bgcolor)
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

  cvar_print_string(buf ,fgcolor ,bgcolor);
}

static void cvar_print_hex(u64 value, Color fgcolor, Color bgcolor)
{
  static const char hex[] = "0123456789abcdef";

  char buf[19];

  buf[18] = '\0';
  buf[0] = '0';
  buf[1] = 'x';

  for (i32 i = 17; i >= 2; i--) {
    buf[i] = hex[value & 0xF];
    value >>= 4;
  }

  cvar_print_string(buf, fgcolor, bgcolor);
}

void cvar_print_internal(const char* format , void* args){
  if(args == NULL){
    cvar_print_string(format, COLOR_WHITE, COLOR_BLACK);
    return;
  }

  u64 format_size = cvar_strlen(format);
  u64 idx = 0;

  while(idx < format_size - 1){
    u8 current = format[idx];
    u8 next = format[idx + 1];

    if(current == '%' && next == 'x'){
      idx += 2;
      cvar_print_hex(*(u64*)args ,COLOR_WHITE , COLOR_BLACK);
      args += sizeof(u64);
    }else if(current == '%' && next == 'i'){
      idx += 2;
      //print '-' if negative and print the unsigned thing
      i64 val = *(i64*)args;
      if(val < 0){
        print_char('-', COLOR_WHITE, COLOR_BLACK);
        cvar_print_u64(-val, COLOR_WHITE, COLOR_BLACK);
      }else{
        cvar_print_u64(val, COLOR_WHITE, COLOR_BLACK);
      }
      args += sizeof(u64);
    }else if(current == '%' && next == 'u'){
      idx += 2;
      cvar_print_u64(*(u64*)args, COLOR_WHITE, COLOR_BLACK);
      args += sizeof(u64);
    }else if(current == '%' && next == 's'){
      idx += 2;
      const char* str = *(const char**)(args);
      cvar_print_string(str, COLOR_WHITE, COLOR_BLACK);
      args += sizeof(u64);
    }else{
      print_char(format[idx] , COLOR_WHITE , COLOR_BLACK);
      idx ++;
    }
  }

  if(idx < format_size){
    print_char(format[idx] , COLOR_WHITE , COLOR_BLACK);
  }
}

