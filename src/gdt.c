#include "gdt.h"
#include "./allocator/buddy_allocator.h"
#include "./allocator/stub_allocator.h"
#include "intdef.h"
#include "memory.h"
#include "ptbl/pagetable.h"

static GDTR gdtr;
static GDT gdt[7];
static TSS tss;
static StubAllocator allocr;

void setup_new_gdt(){
  allocr = stub_allocr_new(false, CVAR_KERNEL_PAGE_SIZE);

  gdt[1].limit = 0xffff;
  gdt[1].access = 0x9A;
  gdt[1].flag_limit = (0xA << 4) | 0xf;

  gdt[2].limit = 0xffff;
  gdt[2].access = 0x92;
  gdt[2].flag_limit = (0xC << 4) | 0xf;

  gdt[3].limit = 0xffff;
  gdt[3].access = 0xFA;
  gdt[3].flag_limit = (0xA << 4) | 0xf;

  gdt[4].limit = 0xffff;
  gdt[4].access = 0xF2;
  gdt[4].flag_limit = (0xC << 4) | 0xf;

  u64 base = (u64)&tss;

  gdt[5].base = base & 0xffff;
  gdt[5].base_upper_low = (base >> 16) & 0xff;
  gdt[5].base_upper_up = (base >> 24) & 0xff;

  gdt[5].limit = sizeof(tss) - 1;
  gdt[5].access = 0x89;
  gdt[5].flag_limit = 0x0;

  u32 upper_base = (((u64)&tss) >> 32) & 0xffffffff;
  cvar_memcpy((u8*)&upper_base, sizeof(u32), (u8*)&gdt[6]);

  u64 ist7 = (u64)stub_allocate(&allocr, CVAR_CLEAN_STACK_SIZE);
  ist7 = cvar_add_physical_page_base_to_pt(ist7,
      CVAR_CLEAN_STACK_SIZE,
      PRESENT | WRITABLE,
      PRESENT | WRITABLE,
      PRESENT | WRITABLE,
      PRESENT | WRITABLE) + CVAR_CLEAN_STACK_SIZE;
  tss.IST7_High = (ist7 >> 32) & 0xffffffff;
  tss.IST7_Low = (ist7) & 0xffffffff;

  u64 ist6 = (u64)stub_allocate(&allocr, CVAR_CLEAN_STACK_SIZE);
  ist6 = cvar_add_physical_page_base_to_pt(ist6,
      CVAR_CLEAN_STACK_SIZE,
      PRESENT | WRITABLE,
      PRESENT | WRITABLE,
      PRESENT | WRITABLE,
      PRESENT | WRITABLE) + CVAR_CLEAN_STACK_SIZE;
  tss.IST6_High = (ist6 >> 32) & 0xffffffff;
  tss.IST6_Low = (ist6) & 0xffffffff;


  u64 ist5 = (u64)stub_allocate(&allocr, CVAR_CLEAN_STACK_SIZE);
  ist5 = cvar_add_physical_page_base_to_pt(ist5,
      CVAR_CLEAN_STACK_SIZE,
      PRESENT | WRITABLE,
      PRESENT | WRITABLE,
      PRESENT | WRITABLE,
      PRESENT | WRITABLE) + CVAR_CLEAN_STACK_SIZE;
  tss.IST5_High = (ist5 >> 32) & 0xffffffff;
  tss.IST5_Low = (ist5) & 0xffffffff;

  u64 ist4 = (u64)stub_allocate(&allocr, CVAR_CLEAN_STACK_SIZE);
  ist4 = cvar_add_physical_page_base_to_pt(ist4,
      CVAR_CLEAN_STACK_SIZE,
      PRESENT | WRITABLE,
      PRESENT | WRITABLE,
      PRESENT | WRITABLE,
      PRESENT | WRITABLE) + CVAR_CLEAN_STACK_SIZE;
  tss.IST4_High = (ist4 >> 32) & 0xffffffff;
  tss.IST4_Low = (ist4) & 0xffffffff;

  u64 ist3 = (u64)stub_allocate(&allocr, CVAR_CLEAN_STACK_SIZE);
  ist3 = cvar_add_physical_page_base_to_pt(ist3,
      CVAR_CLEAN_STACK_SIZE,
      PRESENT | WRITABLE,
      PRESENT | WRITABLE,
      PRESENT | WRITABLE,
      PRESENT | WRITABLE) + CVAR_CLEAN_STACK_SIZE;
  tss.IST3_High = (ist3 >> 32) & 0xffffffff;
  tss.IST3_Low = (ist3) & 0xffffffff;

  u64 ist2 = (u64)stub_allocate(&allocr, CVAR_CLEAN_STACK_SIZE);
  ist2 = cvar_add_physical_page_base_to_pt(ist2,
      CVAR_CLEAN_STACK_SIZE,
      PRESENT | WRITABLE,
      PRESENT | WRITABLE,
      PRESENT | WRITABLE,
      PRESENT | WRITABLE) + CVAR_CLEAN_STACK_SIZE;
  tss.IST2_High = (ist2 >> 32) & 0xffffffff;
  tss.IST2_Low = (ist2) & 0xffffffff;

  u64 ist1 = (u64)stub_allocate(&allocr, CVAR_CLEAN_STACK_SIZE);
  ist1 = cvar_add_physical_page_base_to_pt(ist1,
      CVAR_CLEAN_STACK_SIZE,
      PRESENT | WRITABLE,
      PRESENT | WRITABLE,
      PRESENT | WRITABLE,
      PRESENT | WRITABLE) + CVAR_CLEAN_STACK_SIZE;
  tss.IST1_High = (ist1 >> 32) & 0xffffffff;
  tss.IST1_Low = (ist1) & 0xffffffff;

  u64 rsp0 = (u64)stub_allocate(&allocr, CVAR_CLEAN_STACK_SIZE);
  rsp0 = cvar_add_physical_page_base_to_pt(rsp0,
      CVAR_CLEAN_STACK_SIZE,
      PRESENT | WRITABLE,
      PRESENT | WRITABLE,
      PRESENT | WRITABLE,
      PRESENT | WRITABLE) + CVAR_CLEAN_STACK_SIZE;
  tss.RSP0_High = (rsp0 >> 32) & 0xffffffff;
  tss.RSP0_Low = (rsp0) & 0xffffffff;

  gdtr.size = sizeof(gdt) - 1;
  gdtr.gdt_ptr = (u64)&gdt;

  asm volatile ("lgdt %0" : : "m"(gdtr) : "memory");
  asm volatile (
      "ltr %0"
      :
      : "r"((unsigned short)(5 << 3))
      : "memory"
      );
}

extern void jump_to_user();
