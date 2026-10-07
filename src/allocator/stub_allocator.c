#include "stub_allocator.h"
#include "buddy_allocator.h"

void stub_expand(StubAllocator* allocr){
  u8* temp = allocate(allocr->capacity * 2, CVAR_KERNEL_PAGE_SIZE);
  cvar_memcpy(allocr->data , allocr->capacity , temp);
  deallocate(allocr->data , allocr->capacity);
  allocr->data = temp;
  allocr->capacity *= 2;
}

StubAllocator stub_allocr_new(u8 expandable , u64 initial_capacity){
  StubAllocator allocr;
  u64 rounded = (initial_capacity + CVAR_KERNEL_PAGE_SIZE - 1) & ~(CVAR_KERNEL_PAGE_SIZE - 1);
  allocr.data = allocate(rounded, CVAR_KERNEL_PAGE_SIZE);
  allocr.capacity = rounded;
  allocr.size = 0;
  allocr.expandable = expandable;
  return allocr;
}


void* stub_allocate(StubAllocator* allocr , u64 size){
  if(allocr->size + size > allocr->capacity){
    if(allocr->expandable) stub_expand(allocr);
    else return NULL;
  }

  u8* temp = (allocr->data + allocr->size);
  allocr->size += size;

  return temp;
}

void stub_allocr_delete(StubAllocator* allocr){
  deallocate(allocr->data, allocr->capacity);
  cvar_memset((u8*)allocr, sizeof(StubAllocator), 0);
}
