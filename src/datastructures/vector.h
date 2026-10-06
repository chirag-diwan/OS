#ifndef CVAR_VECTOR_H
#define CVAR_VECTOR_H

#include "../allocator/buddy_allocator.h"
#include "../intdef.h"
#include "../memory.h"
typedef struct{
  u8* data;
  u64 size;
  u64 capacity;
}Vector;

Vector vector_new();
Vector vector_move(Vector* old);

void vector_expand_internal(Vector* v);

#define vector_push(v , val) vector_push_internal((v) , &(val) , sizeof(val))
void vector_push_internal(Vector* v , void * value , u64 size);

void vector_delete(Vector* v);

#define vector_at(v, i, t) (((t *)(v)->data)[i])

#define for_each_in_vec(t, var, v) \
  for (t *var = (t *)(v)->data; \
       var < (t *)(v)->data + (v)->size / sizeof(t); \
       var++)

#endif
