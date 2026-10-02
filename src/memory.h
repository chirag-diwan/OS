#ifndef CVAR_MEMORY_H
#define CVAR_MEMORY_H

#include "types.h"

#define align(x , a) (((x) + (a) - 1) & ~((a) - 1))

//extern char kernel_start[];
//extern char kernel_end[];
//
//typedef struct{
//  void* start;
//  u32 size;
//}AllocatorCtx;
//
//void cvar_init_allocator_ctx();

//void* cvar_allocate(u64 size , u64 alignment );
void cvar_memset(u8* memory , u64 size , u8 val);
#endif
