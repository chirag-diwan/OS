#ifndef CVAR_PRINT_H
#define CVAR_PRINT_H

#include "font.h"
#include "types.h"
#include "string.h"
#include "multiboot.h"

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

#define FONT_SIZE 2
#define FONT_FRACTION 0.5


typedef union __attribute__((packed)){
  u64 uint;
  i64 sint;
  const char * str;
}print_arg;

#define cvar_print(format , ...) cvar_print_internal(format , (print_arg[]){ __VA_ARGS__ })

typedef struct {
  u8 a;
  u8 r;
  u8 g;
  u8 b;
} Color;

static const Color COLOR_BLACK       = { 255,   0,   0,   0 };
static const Color COLOR_WHITE       = { 255, 255, 255, 255 };
static const Color COLOR_RED         = { 255, 255,   0,   0 };
static const Color COLOR_GREEN       = { 255,   0, 128,   0 };
static const Color COLOR_BLUE        = { 255,   0,   0, 255 };
static const Color COLOR_YELLOW      = { 255, 255, 255,   0 };
static const Color COLOR_CYAN        = { 255,   0, 255, 255 };
static const Color COLOR_MAGENTA     = { 255, 255,   0, 255 };
static const Color COLOR_ORANGE      = { 255, 255, 165,   0 };
static const Color COLOR_PURPLE      = { 255,   128,  0, 128 };
static const Color COLOR_PINK        = { 255, 255, 192, 203 };
static const Color COLOR_BROWN       = { 255, 165,  42,  42 };
static const Color COLOR_GRAY        = { 255, 128, 128, 128 };
static const Color COLOR_DARK_GRAY   = { 255,  64,  64,  64 };
static const Color COLOR_LIGHT_GRAY  = { 255, 192, 192, 192 };
static const Color COLOR_NAVY        = { 255,   0,   0, 128 };
static const Color COLOR_TEAL        = { 255,   0, 128, 128 };
static const Color COLOR_LIME        = { 255,   0, 255,  0  };
static const Color COLOR_MAROON      = { 255, 128,   0,  0  };
static const Color COLOR_OLIVE       = { 255, 128, 128,  0  };
static const Color COLOR_TRANSPARENT = {  0 ,  0 ,  0 ,  0  };


typedef struct {
  u32 *address;
  u32 pitch;
  u32 width;
  u32 height;
  u32 bpp;
  u32 x;
  u32 y;
  u8 init;
} PrintCtx;

void video_init(multiboot_info *mbi) ;
static inline void put_pixel(u32 x, u32 y, Color color) ;
void print_char(char c, Color fgcolor, Color bgcolor);
void clear_screen(Color color) ;

void cvar_print_internal(const char* format , void* args);
#endif

