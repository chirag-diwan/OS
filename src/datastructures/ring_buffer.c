#include "ring_buffer.h"

RingBuffer ringbuffer_new(){
  RingBuffer r;

  r.capacity = CVAR_KERNEL_PAGE_SIZE;
  r.data = (void*)allocate(CVAR_KERNEL_PAGE_SIZE, CVAR_KERNEL_PAGE_SIZE);

  r.read_head = 0;
  r.write_head = 0;

  return r;
}
