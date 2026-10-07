#ifndef CVAR_STUB_ALLOCATOR_H
#define CVAR_STUB_ALLOCATOR_H

#include "../intdef.h"

typedef struct{
  u64 capacity;
  u64 size;
  u8* data;
  u8 expandable;
}StubAllocator;

StubAllocator stub_allocr_new(u8 should_expand , u64 initial_capacity);
void* stub_allocate(StubAllocator* allocr , u64 size);
void stub_allocr_delete(StubAllocator* allocr);

#endif
