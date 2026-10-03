#include "buddy_allocator.h"
#include "memory.h"
#include "types.h"

extern char kernel_start[];
extern char kernel_end[];

static AllocatorCtx ctx;


__attribute__((always_inline))static inline u8 is_block_at_order_allocated(u64 order, u64 byte, u8 bit) {
  return ((ctx.bitmaps[order][byte] >> bit) & 0x3)  == CVAR_ALLOCR_ALLOCATED;
}


__attribute__((always_inline))static inline u8 is_block_at_order_free(u64 order, u64 byte, u8 bit) {
  return ((ctx.bitmaps[order][byte] >> bit) & 0x3)  == 0;
}

__attribute__((always_inline))static inline u8 is_block_at_order_split(u64 order , u64 byte , u8 bit){
  return ((ctx.bitmaps[order][byte] >> bit) & 0x3) == CVAR_ALLOCR_SPLIT;
}

__attribute__((always_inline))static inline u8 is_block_free(u64 byte, u8 bit) {
  return ((byte >> bit) & 0x3) == 0;
}

__attribute__((always_inline))static inline u8 is_block_split(u64 byte, u8 bit) {
  return ((byte >> bit) & 0x3) == CVAR_ALLOCR_SPLIT;
}

void init_buddy_allocr(void* base, u64 size) {
  //Leave the kernel 
  ctx.base = (u64)kernel_end > (u64)base ? kernel_end : base;

  //Reduce the size
  size -= ((u64)ctx.base - (u64)base);

  //Power of 2 
  size = 1ULL << (63 - __builtin_clzll(size));

  u64 chunk_size = size;
  u64 order = 0;
  u64 offset = 0;
  u64 entry_count = 1;

  while (chunk_size > CVAR_ALLOCR_MIN_SIZE) {
    u64 entry_byte_count = (entry_count * 2 + 7) / 8;

    ctx.bitmap_chunk_size[order] = chunk_size;
    ctx.bitmap_size[order] = entry_byte_count;
    ctx.bitmaps[order] = (u8*)ctx.base + offset;

    cvar_memset(ctx.bitmaps[order], entry_byte_count, 0);

    offset += entry_byte_count;
    chunk_size /= 2;
    entry_count *= 2;
    order++;
  }

  ctx.maxorder = order;

  u64 metadata_end = (u64)ctx.base + offset;
  u64 kernel_end_addr = (u64)kernel_end;

  u64 arena_addr = metadata_end;

  arena_addr = align(arena_addr, CVAR_KERNEL_PAGE_SIZE);

  ctx.arena = (void*)arena_addr;
  ctx.arena_capacity = size - (arena_addr - (u64)ctx.base);
  ctx.arena_size = 0;
}


static u64 cvar_allocate_recurse(u64 size , u32 current_order , u32 idx){
  u32 byte = idx / 4;
  u8 bit = 2 * (idx % 4);

  if(ctx.bitmap_chunk_size[current_order] == size){
    if(is_block_at_order_free(current_order, byte, bit)){
      //Mark the thing as allocated
      ctx.bitmaps[current_order][byte] |= ((u8)CVAR_ALLOCR_ALLOCATED << bit);
      return byte * 4 + bit / 2; 
    }
    return UINT64_MAX;
  }

  if(is_block_at_order_split(current_order, byte, bit)){

    u32 left_idx = 2 * idx;
    u32 right_idx = 2 * idx + 1;

    u64 result = UINT64_MAX;

    u32 parent_byte = byte;
    u8 parent_bit = bit;

    byte = left_idx / 4;
    bit = 2 * (left_idx % 4);

    u8 left = ctx.bitmaps[current_order + 1][byte];


    if(is_block_free(left , bit) || is_block_split(left, bit)){
      result = cvar_allocate_recurse(size, current_order + 1, left_idx);
    }

    if(result == UINT64_MAX) {
      byte = right_idx / 4;
      bit = 2 * (right_idx % 4);

      u8 right = ctx.bitmaps[current_order + 1][byte];

      if(is_block_free(right , bit) || is_block_split(right, bit)){
        result = cvar_allocate_recurse(size, current_order + 1, right_idx);
      }
    }

    if(result == UINT64_MAX){
      //Both child are allocated , mark you self full
      ctx.bitmaps[current_order][parent_byte] |= ((u8)CVAR_ALLOCR_ALLOCATED << parent_bit);
    }

    return result;

  }else if(is_block_at_order_free(current_order, byte, bit)){
    ctx.bitmaps[current_order][byte] |= ((u8)CVAR_ALLOCR_SPLIT << bit);

    u64 result = cvar_allocate_recurse(size, current_order + 1, 2 * idx);

    if(result == UINT64_MAX){
      result = cvar_allocate_recurse(size, current_order + 1, 2 * idx + 1);
    }

    return result;
  }

  return UINT64_MAX;
}

void* allocate(u64 size , u64 alignment){
  u64 alignment_base = size > alignment ? size : alignment;

  if(ctx.arena_size + alignment_base > ctx.arena_capacity){
    return NULL;
  }

  for(u8 i = 0 ; i < CVAR_ALLOCR_MAX_BITMAP_LEVEL - 1 ; i++){
    if((ctx.bitmap_chunk_size[i] >= alignment_base) && (ctx.bitmap_chunk_size[i + 1] < alignment_base)){
      u64 idx = cvar_allocate_recurse(ctx.bitmap_chunk_size[i], 0 , 0);
      if(idx == UINT64_MAX){
        return NULL;
      } else {
        ctx.arena_size += alignment_base;
        return (ctx.arena + idx * ctx.bitmap_chunk_size[i]);
      }
    }
  }

  return NULL;
}


static void cvar_deallocate_recurse(u64 current_order , u64 idx){
  if(current_order == 0){
    return;
  }

  u64 parent_idx = idx / 2;

  u32 parent_byte = parent_idx / 4;
  u32 parent_bit = parent_idx % 4;

  u64 other = idx ^ 1;

  u32 this_byte = idx / 4;
  u32 this_bit = 2 * ( idx % 4 );

  u32 other_byte = other / 4;
  u32 other_bit = 2 * (other % 4);

  ctx.bitmaps[current_order][this_byte] &= ~(0x3 << this_bit);

  u8 other_free = is_block_at_order_free(current_order, other_byte, other_bit);

  if(other_free){
    ctx.bitmaps[current_order - 1][parent_byte] &= ~(0x3 << parent_bit);
    cvar_deallocate_recurse(current_order - 1, parent_idx);
  }else{
    ctx.bitmaps[current_order - 1][parent_byte]
      &= ~(0x3 << parent_bit);

    ctx.bitmaps[current_order - 1][parent_byte]
      |= ((u8)CVAR_ALLOCR_SPLIT << parent_bit);
    return;
  }
}

void deallocate(void* ptr , u64 size){
  for(u8 i = 0 ; i < CVAR_ALLOCR_MAX_BITMAP_LEVEL - 1 ; i++){
    if((ctx.bitmap_chunk_size[i] >= size) && (ctx.bitmap_chunk_size[i + 1] < size)){
      cvar_memset(ptr, size ,00);
      u64 idx = (ptr - ctx.arena) / ctx.bitmap_chunk_size[i];
      cvar_deallocate_recurse(i, idx);
    }
  }
}

void get_arena_base_capacity(u64* base , u64* capacity){
  *base = (u64)ctx.arena;
  *capacity = (u64)ctx.arena_capacity;
}
