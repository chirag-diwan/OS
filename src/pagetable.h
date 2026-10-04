#ifndef CVAR_PAGETABLE_H
#define CVAR_PAGETABLE_H

#include "math.h"
#include "types.h"
#include "memory.h"
#include "buddy_allocator.h"

#define CVAR_KERNEL_PTE_COUNT 0x200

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
u64 virtual_to_physical(u64 virt_addr);

int add_child(Entry* parent , Entry* child , u64 flags);

int add_direct_physical_child(Entry* parent , u64 childPhysicalAddr , u64 flags);

extern void swap_pgtable(u64 p4_table);

/*virtual 0x00000000 - virtual 0x001FFFFF are already mapped to literal physical page*/
void cvar_init_pt_ctx();

Entry* cvar_allocate_entry();

void cvar_bootstrap_pt();

u64 cvar_add_physical_page_base_to_pt(u64 physical_addr, u64 size) ;

u8 cvar_pagetable_ready();

#endif
