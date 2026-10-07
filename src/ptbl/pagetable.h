#ifndef CVAR_PAGETABLE_H
#define CVAR_PAGETABLE_H

#include "../math.h"
#include "../intdef.h"
#include "../memory.h"
#include "../allocator/buddy_allocator.h"

#define CVAR_KERNEL_PTE_COUNT (512ull) 

enum PagingFlags : u64 {
  PRESENT          = 1ull << 0,  // Entry/page is present
  WRITABLE         = 1ull << 1,  // Writes are allowed
  USER_ACCESSIBLE  = 1ull << 2,  // User-mode access is allowed
  WRITE_THROUGH    = 1ull << 3,  // Write-through caching
  CACHE_DISABLE    = 1ull << 4,  // Disable caching
  ACCESSED         = 1ull << 5,  // Entry/page has been accessed
  DIRTY            = 1ull << 6,  // Page has been written
  GLOBAL           = 1ull << 8,  // Translation is global

  PKEY_BIT_0       = 1ull << 59,
  PKEY_BIT_1       = 1ull << 60,
  PKEY_BIT_2       = 1ull << 61,
  PKEY_BIT_3       = 1ull << 62,

  EXECUTE_DISABLE  = 1ull << 63,
};


enum PDPTFlags : u64 {
  PAGE_SIZE_1GB = 1ull << 7,
};


enum PDEFlags : u64 {
  PAGE_SIZE_2MB = 1ull << 7,
};


enum PTEFlags : u64 {
  PAT = 1ull << 7,
};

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
} PageTable;

/*Identiy map*/
u64 virtual_to_physical(u64 virt_addr);

int add_child(Entry* parent , Entry* child , u64 flags);

extern void swap_pgtable(u64 p4_table);

PageTable pagetable_new();
Entry* cvar_allocate_entry(PageTable* ctx);
void cvar_bootstrap_pt();

u64 cvar_add_physical_page_base_to_pt(PageTable* ctx , u64 physical_addr, u64 size , u64 pdpt_flags , u64 pd_flags , u64 pt_flags , u64 addr_flags);

#endif
