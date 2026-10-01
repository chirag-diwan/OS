#include "font.h"

void GetFontFor(u8 c , u8 out[CVAR_FONT_HEIGHT]){
  if(c <= 0x7F){
    for(u8 i = 0 ; i < CVAR_FONT_HEIGHT ; i++){
      out[i] = font8x16[c][i];
    }
  }
}
