#include "vector.h"


Vector vector_new(){
  Vector v;

  v.data = (u8*)allocate(CVAR_KERNEL_PAGE_SIZE, CVAR_KERNEL_PAGE_SIZE);
  v.size = 0;
  v.capacity = CVAR_KERNEL_PAGE_SIZE;

  return v;
}

Vector vector_move(Vector* old){
  Vector v;

  v.data = old->data;
  v.size = old->size;
  v.capacity = old->capacity;

  old->data = NULL;
  old->size = 0;
  old->capacity = 0;

  return v;
}

void vector_expand_internal(Vector* v){
  u8* temp = (u8*)allocate(v->capacity * 2, CVAR_KERNEL_PAGE_SIZE);
  cvar_memcpy(v->data, v->size, temp);

  deallocate(v->data, v->capacity);

  v->data = temp;
  v->capacity *= 2;
}

void vector_push_internal(Vector* v , void * value , u64 size){
  if(v->size + size > v->capacity) vector_expand_internal(v);
  cvar_memcpy((u8*)value, size, (v->data + v->size));
  v->size += size;
}

void vector_delete(Vector* v){
  deallocate(v->data, v->capacity);
}
