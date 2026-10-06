#ifndef CVAR_BUDDY_ALLOCATOR
#define CVAR_BUDDY_ALLOCATOR

#include "../intdef.h"
#include "../memory.h"
#include "../math.h"

#define CVAR_KERNEL_PAGE_SIZE (4096ull) 

#define CVAR_ALLOCR_MIN_SIZE 0x40
#define CVAR_ALLOCR_MAX_BITMAP_LEVEL 32

#define CVAR_ALLOCR_MAX_ARENA 4

//0x0 is free
#define CVAR_ALLOCR_ALLOCATED 0x1
#define CVAR_ALLOCR_SPLIT 0x2

extern char* kernel_start[];
extern char* kernel_end[];

typedef struct{
  void* base;

  u8* bitmaps[CVAR_ALLOCR_MAX_ARENA][CVAR_ALLOCR_MAX_BITMAP_LEVEL];
  u64 bitmap_size[CVAR_ALLOCR_MAX_ARENA][CVAR_ALLOCR_MAX_BITMAP_LEVEL];
  u64 bitmap_chunk_size[CVAR_ALLOCR_MAX_ARENA][CVAR_ALLOCR_MAX_BITMAP_LEVEL];

  u64 maxorder[CVAR_ALLOCR_MAX_ARENA];

  void* arena[CVAR_ALLOCR_MAX_ARENA];
  u64 arena_size[CVAR_ALLOCR_MAX_ARENA];
  u64 arena_capacity[CVAR_ALLOCR_MAX_ARENA];
}AllocatorCtx;

void init_buddy_allocr(void* base , u64 size);
void* allocate(u64 size , u64 alignment);
void deallocate(void* ptr , u64 size);
void get_arena_base_capacity(u64* base, u64* capacity);

#endif
