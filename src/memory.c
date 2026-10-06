#include "memory.h"

void cvar_memset(u8* memory , u64 size , u8 val){
  for(u64 i = 0 ; i < size ; i++){
    memory[i] = val;
  }
}

void cvar_memcpy(u8* src , u64 size , u8* dest){
  for(u64 i = 0 ; i < size ; i++){
    dest[i] = src[i];
  }
}
