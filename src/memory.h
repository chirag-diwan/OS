#ifndef CVAR_MEMORY_H
#define CVAR_MEMORY_H

#include "intdef.h"

#define align(x , a) (((x) + (a) - 1) & ~((a) - 1))

void cvar_memset(u8* memory , u64 size , u8 val);
void cvar_memcpy(u8* src , u64 size , u8* dest);
#endif
