#include "static_vector.h"

StaticVector static_vector_new(){
  StaticVector v;

  v.data = (u8*)allocate(CVAR_KERNEL_PAGE_SIZE, CVAR_KERNEL_PAGE_SIZE);
  v.size = 0;
  v.capacity = CVAR_KERNEL_PAGE_SIZE;

  return v;
}

StaticVector static_vector_move(StaticVector* old){
  StaticVector v;

  v.data = old->data;
  v.size = old->size;
  v.capacity = old->capacity;

  old->data = NULL;
  old->size = 0;
  old->capacity = 0;

  return v;
}

void static_vector_push_internal(StaticVector* v , void * value , u64 size){
  if(v->size + size > v->capacity) return;
  cvar_memcpy((u8*)value, size, (v->data + v->size));
  v->size += size;
}

void static_vector_delete(StaticVector* v){
  deallocate(v->data, v->capacity);
}
