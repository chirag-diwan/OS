#ifndef CVAR_RING_BUFFER_H
#define CVAR_RING_BUFFER_H
  
#include "../intdef.h"
#include "../allocator/buddy_allocator.h"
#include "../atomic/atomic.h"

#define READ_WRITE_MASK 0x7ff

typedef struct{
  u64 capacity;
  void* data;
  
  u64 read_head;
  u64 write_head;
}RingBuffer;

RingBuffer ringbuffer_new();

static inline void ringbuffer_push_8b(RingBuffer* buffer , u8 val){
  ((u8*)buffer->data)[buffer->write_head] = val;
  atomic_inc_64b(&buffer->write_head);
  if (buffer->write_head == buffer->capacity)
    buffer->write_head = 0;
}

static inline u8 ringbuffer_read_8b(RingBuffer* buffer){
  if(buffer->read_head == buffer->write_head) return 0;

  u8 val = ((u8*)buffer->data)[buffer->read_head];
  atomic_inc_64b(&buffer->read_head);
  if (buffer->read_head == buffer->capacity)
    buffer->read_head = 0;

  return val;
}

#endif
