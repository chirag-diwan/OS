#include "multiboot.h"

multiboot_mmap_struct* get_memory_maps(multiboot_info* mb_info){
  if(mb_info->flags & (1 << 6)){
    return (multiboot_mmap_struct*)(u64)mb_info->mmap_addr;
  }
  return NULL;
}

void get_available_memory_map(multiboot_info* info , u64* base_out , u64* size_out){
  *base_out = 0;
  *size_out = 0;

  multiboot_mmap_struct* maps = get_memory_maps(info);
  if(maps == NULL){
    return;
  }

  for(u32 i = 0 ; i < info->mmap_length ; i += maps->size + sizeof(maps->size)){
    if(maps->type == TYPE_AVAILABLE_RAM){
      if((u64)maps->base_addr <= *base_out){
        *base_out = (u64)maps->base_addr;
      }
      *size_out += (u64)maps->length;
    }
    maps = (multiboot_mmap_struct*)((u8*)maps + maps->size + sizeof(maps->size));
  }
}
