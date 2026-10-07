#ifndef CVAR_STATIC_VECTOR_H
#define CVAR_STATIC_VECTOR_H

#include "../allocator/buddy_allocator.h"
#include "../intdef.h"
#include "../memory.h"
typedef struct{
  u8* data;
  u64 size;
  u64 capacity;
}StaticVector;

StaticVector static_vector_new();
StaticVector static_vector_move(StaticVector* old);

#define vector_push(v , val) vector_push_internal((v) , &(val) , sizeof(val))
void static_vector_push_internal(StaticVector* v , void * value , u64 size);

void static_vector_delete(StaticVector* v);

#define vector_at(v, i, t) (((t *)(v)->data)[i])

#define for_each_in_vec(t, var, v) \
  for (t *var = (t *)(v)->data; \
       var < (t *)(v)->data + (v)->size / sizeof(t); \
       var++)

#endif
