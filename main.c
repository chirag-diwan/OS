#include <stdint.h>
#include <stdio.h>
int main(){
  union __attribute__((packed)) access_byte{
    struct __attribute__((packed)){
      uint8_t type : 4;
      uint8_t s : 1;
      uint8_t dlp : 2;
      uint8_t present : 1;
    } ;
    uint8_t packed_val;
  }b;

  b.present = 1;
  b.s = 0;
  b.dlp = 0;
  b.type = 0x9;

  printf("0x%x\n" , (uint8_t)b.packed_val);
}
