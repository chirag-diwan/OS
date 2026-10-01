#ifndef CVAR_MEMORY_H
#define CVAR_MEMORY_H

#include "types.h"

extern char kernel_start[];
extern char kernel_end[];

typedef struct{
  void* start;
  u32 size;
}AllocatorCtx;

AllocatorCtx cvar_get_allocator_ctx(){
  AllocatorCtx ctx = {};
  ctx.start  = (void*)(((u64)kernel_end + sizeof(u64) -1) & ~(sizeof(u64) - 1));
  return ctx;
}

void* cvar_allocate(AllocatorCtx* ctx , u64 size , u64 alignment ){
  void* ret = (void*)(((u64)ctx->start + ctx->size + alignment - 1) & ~(alignment - 1));
  ctx->size += size;
  return ret;
}

void cvar_memset(u8* memory , u64 size , i64 val){
  for(u64 i = 0 ; i < size ; i++){
    memory[i] = val;
  }
}
#endif
