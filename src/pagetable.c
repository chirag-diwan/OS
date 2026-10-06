#include "pagetable.h"
#include "buddy_allocator.h"
#include "math.h"

static PageTableCtx ctx = {
  .count = 0,
  .metadata_start = 0,
  .pd = 0,
  .pdpt = 0,
  .pt = 0,
  .pml4 = 0
};

/*Identiy map*/
u64 virtual_to_physical(u64 virt_addr){
  return virt_addr;
}

int add_child(Entry* parent , Entry* child , u64 flags){
  if(parent->count >= CVAR_KERNEL_PTE_COUNT) return -1;
  parent->entries[parent->count] = virtual_to_physical((u64)child->entries) | flags;
  parent->count ++;
  return 0;
}

int add_direct_physical_child(Entry* parent , u64 childPhysicalAddr , u64 flags){
  u64 physical_start = childPhysicalAddr & ~0xFFFULL;
  u64 offset = childPhysicalAddr & 0xFFFULL;
  if(parent->count >= CVAR_KERNEL_PTE_COUNT) return -1;
  parent->entries[parent->count] = physical_start | flags;
  parent->count ++;
  return 0;
}


/*virtual 0x00000000 - virtual 0x001FFFFF are already mapped to literal physical page*/
void cvar_init_pt_ctx(){
  ctx.metadata_start = allocate(CVAR_KERNEL_PAGE_SIZE, CVAR_KERNEL_PAGE_SIZE);
}

Entry* cvar_allocate_entry(){
  Entry* ret = ((Entry*)ctx.metadata_start + ctx.count);
  ctx.count++;

  cvar_memset((u8*)ret, sizeof(Entry), 0);

  ret->count = 0;
  ret->entries = (u64*)allocate(CVAR_KERNEL_PAGE_SIZE, CVAR_KERNEL_PAGE_SIZE);

  return ret;
}

void cvar_bootstrap_pt(){
  Entry* p4_table = cvar_allocate_entry();
  Entry* p3_table = cvar_allocate_entry();
  Entry* p2_table = cvar_allocate_entry();
  Entry* p1_table = cvar_allocate_entry();

  ctx.pml4 = p4_table;
  ctx.pdpt = p3_table;
  ctx.pd = p2_table;
  ctx.pt = p1_table;

  add_child(p4_table, p3_table, PRESENT | WRITABLE );
  add_child(p3_table, p2_table, PRESENT | WRITABLE );
  add_child(p2_table, p1_table, PRESENT | WRITABLE );


  //map the first 2 mib
  for (u64 i = 0; i < 512; i++) {
    u64 addr = i * CVAR_KERNEL_PAGE_SIZE;
    if(addr >= (u64)kernel_start && addr <= (u64)kernel_end){
      p1_table->entries[i] = addr | PRESENT | WRITABLE;
    }else{
      p1_table->entries[i] = addr | PRESENT | WRITABLE | EXECUTE_DISABLE;
    }

  }
  p1_table->count = 512;

  swap_pgtable(virtual_to_physical((u64)p4_table->entries));
}

u64 cvar_add_physical_page_base_to_pt(u64 physical_addr, u64 size , u64 pdpt_flags , u64 pd_flags , u64 pt_flags , u64 addr_flags) {
  u64 page_base = physical_addr & ~(CVAR_KERNEL_PAGE_SIZE - 1);
  u64 offset     = physical_addr &  (CVAR_KERNEL_PAGE_SIZE - 1);

  u64 new_size = size + (offset);

  u64 page_count = (u64)((new_size + CVAR_KERNEL_PAGE_SIZE - 1) / CVAR_KERNEL_PAGE_SIZE);
  u64 out;

  for (u64 i = 0; i < page_count; i++) {
    if (ctx.pdpt->count >= CVAR_KERNEL_PTE_COUNT) {
      ctx.pdpt = cvar_allocate_entry();

      add_child( ctx.pml4, ctx.pdpt, pdpt_flags);

      ctx.pd = cvar_allocate_entry();
      add_child( ctx.pdpt, ctx.pd, pd_flags);

      ctx.pt = cvar_allocate_entry();
      add_child( ctx.pd, ctx.pt, pt_flags);
    }

    else if (ctx.pd->count >= CVAR_KERNEL_PTE_COUNT) {
      ctx.pd = cvar_allocate_entry();
      add_child( ctx.pdpt, ctx.pd, pd_flags);

      ctx.pt = cvar_allocate_entry();
      add_child( ctx.pd, ctx.pt, pt_flags);
    }

    else if (ctx.pt->count >= CVAR_KERNEL_PTE_COUNT) {
      ctx.pt = cvar_allocate_entry();
      add_child( ctx.pd, ctx.pt, pt_flags);
    }

    add_direct_physical_child( ctx.pt, page_base + i * CVAR_KERNEL_PAGE_SIZE, addr_flags);

    if(i == 0){
      out = (ctx.pml4->count - 1) * (cube(CVAR_KERNEL_PTE_COUNT) * CVAR_KERNEL_PAGE_SIZE) +
        (ctx.pdpt->count - 1) * (square(CVAR_KERNEL_PTE_COUNT) * CVAR_KERNEL_PAGE_SIZE) +
        (ctx.pd->count - 1) * (CVAR_KERNEL_PTE_COUNT * CVAR_KERNEL_PAGE_SIZE) +
        (ctx.pt->count - 1) * CVAR_KERNEL_PAGE_SIZE;
    }
  }

  return out + offset;
}

u8 cvar_pagetable_ready(){
  return ctx.metadata_start != 0;
}
