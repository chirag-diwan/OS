#ifndef CVAR_PAGETABLE_H
#define CVAR_PAGETABLE_H

#include "math.h"
#include "types.h"
#include "memory.h"

#define CVAR_KERNEL_PTE_COUNT 0x200
#define CVAR_KERNEL_PAGE_SIZE 0x1000

#define PTE_PRESENT        (1ULL << 0)   // P: Present
#define PTE_WRITABLE       (1ULL << 1)   // R/W: Writable
#define PTE_USER            (1ULL << 2)   // U/S: User accessible
#define PTE_PWT             (1ULL << 3)   // PWT: Page-level write-through
#define PTE_PCD             (1ULL << 4)   // PCD: Page-level cache disable
#define PTE_ACCESSED        (1ULL << 5)   // A: Accessed
#define PTE_DIRTY           (1ULL << 6)   // D: Dirty
#define PTE_PAT             (1ULL << 7)   // PAT: Page Attribute Table
#define PTE_GLOBAL          (1ULL << 8)   // G: Global
#define PTE_AVAIL0          (1ULL << 9)   // Available to software
#define PTE_AVAIL1          (1ULL << 10)  // Available to software
#define PTE_AVAIL2          (1ULL << 11)  // Available to software
#define PTE_ADDR_MASK       0x000FFFFFFFFFF000ULL

struct EntryBase{
  u64* entries; // CVAR_KERNEL_PTE_SIZE
  u64 count;
};
typedef struct EntryBase Entry;


typedef struct{
  void* metadata_start;
  u64 count;
  Entry* pml4;
  Entry* pdpt;
  Entry* pd;
  Entry* pt;
} PageTableCtx;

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
  if(parent->count >= CVAR_KERNEL_PTE_COUNT) return -1;
  parent->entries[parent->count] = childPhysicalAddr | flags;
  parent->count ++;
  return 0;
}


extern void swap_pgtable(u64 p4_table);

/*virtual 0x00000000 - virtual 0x001FFFFF are already mapped to literal physical page*/
PageTableCtx cvar_get_pt_ctx(AllocatorCtx* alloc_ctx){
  PageTableCtx ctx = {};
  ctx.metadata_start = cvar_allocate(alloc_ctx, CVAR_KERNEL_PAGE_SIZE, CVAR_KERNEL_PAGE_SIZE);
  return ctx;
}

Entry* cvar_allocate_entry(AllocatorCtx* allocr_ctx , PageTableCtx* pt_ctx){
  Entry* ret = ((Entry*)pt_ctx->metadata_start + pt_ctx->count);
  pt_ctx->count++;

  cvar_memset((u8*)ret, sizeof(Entry), 0);
  
  ret->count = 0;
  ret->entries = (u64*)cvar_allocate(allocr_ctx, CVAR_KERNEL_PAGE_SIZE, CVAR_KERNEL_PAGE_SIZE);

  return ret;
}

void cvar_bootstrap_pt(AllocatorCtx* allocr_ctx , PageTableCtx* pt_ctx){
  Entry* p4_table = cvar_allocate_entry(allocr_ctx, pt_ctx);
  Entry* p3_table = cvar_allocate_entry(allocr_ctx, pt_ctx);
  Entry* p2_table = cvar_allocate_entry(allocr_ctx, pt_ctx);
  Entry* p1_table = cvar_allocate_entry(allocr_ctx, pt_ctx);

  pt_ctx->pml4 = p4_table;
  pt_ctx->pdpt = p3_table;
  pt_ctx->pd = p2_table;
  pt_ctx->pt = p1_table;

  add_child(p4_table, p3_table, PTE_PRESENT | PTE_WRITABLE);
  add_child(p3_table, p2_table, PTE_PRESENT | PTE_WRITABLE);
  add_child(p2_table, p1_table, PTE_PRESENT | PTE_WRITABLE);


  //map the first 2 mib
  for (u64 i = 0; i < 512; i++) {
    p1_table->entries[i] = (i * CVAR_KERNEL_PAGE_SIZE) | PTE_PRESENT | PTE_WRITABLE;
  }
  p1_table->count = 512;

  swap_pgtable(virtual_to_physical((u64)p4_table->entries));
}

u64 cvar_add_physical_to_pt( AllocatorCtx* alloc_ctx, PageTableCtx* ctx, u64 physical_addr, u64 size) {
  u64 page_count = (u64)((float)size / (float)CVAR_KERNEL_PAGE_SIZE + 0.5);
  u64 out;

  for (u64 i = 0; i < page_count; i++) {
    if (ctx->pdpt->count >= CVAR_KERNEL_PTE_COUNT) {
      ctx->pdpt = cvar_allocate_entry(alloc_ctx, ctx);

      add_child( ctx->pml4, ctx->pdpt, PTE_PRESENT | PTE_WRITABLE);

      ctx->pd = cvar_allocate_entry(alloc_ctx, ctx);
      add_child( ctx->pdpt, ctx->pd, PTE_PRESENT | PTE_WRITABLE);

      ctx->pt = cvar_allocate_entry(alloc_ctx, ctx);
      add_child( ctx->pd, ctx->pt, PTE_PRESENT | PTE_WRITABLE);
    }

    else if (ctx->pd->count >= CVAR_KERNEL_PTE_COUNT) {
      ctx->pd = cvar_allocate_entry(alloc_ctx, ctx);
      add_child( ctx->pdpt, ctx->pd, PTE_PRESENT | PTE_WRITABLE);

      ctx->pt = cvar_allocate_entry(alloc_ctx, ctx);
      add_child( ctx->pd, ctx->pt, PTE_PRESENT | PTE_WRITABLE);
    }

    else if (ctx->pt->count >= CVAR_KERNEL_PTE_COUNT) {
      ctx->pt = cvar_allocate_entry(alloc_ctx, ctx);
      add_child( ctx->pd, ctx->pt, PTE_PRESENT | PTE_WRITABLE);
    }

    add_direct_physical_child( ctx->pt, physical_addr + i * CVAR_KERNEL_PAGE_SIZE, PTE_PRESENT | PTE_WRITABLE);

    if(i == 0){
      out = (ctx->pml4->count - 1) * cube(CVAR_KERNEL_PTE_COUNT) * CVAR_KERNEL_PAGE_SIZE +
        (ctx->pdpt->count - 1) * square(CVAR_KERNEL_PTE_COUNT) * CVAR_KERNEL_PAGE_SIZE +
        (ctx->pd->count - 1) * CVAR_KERNEL_PTE_COUNT * CVAR_KERNEL_PAGE_SIZE +
        (ctx->pt->count - 1) * CVAR_KERNEL_PAGE_SIZE;
    }
  }

  return out;
}

#endif
