#include "memory.h"

static AllocatorCtx ctx;

void cvar_init_allocator_ctx(){
  ctx.size = 0;
  ctx.start  = (void*)(((u64)kernel_end + sizeof(u64) -1) & ~(sizeof(u64) - 1));
}

void* cvar_allocate(u64 size , u64 alignment ){
  void* ret = (void*)(((u64)ctx.start + ctx.size + alignment - 1) & ~(alignment - 1));
  ctx.size += size;
  return ret;
}

void cvar_memset(u8* memory , u64 size , i64 val){
  for(u64 i = 0 ; i < size ; i++){
    memory[i] = val;
  }
}
