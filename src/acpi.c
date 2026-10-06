#include "acpi.h"
#include "pagetable.h"
#include "pmio.h"
#include "vector.h"

const char* madt_entry_type_to_str(u8 t){
  switch(t){
    case PROCESSOR_LOCAL_APIC:
      return "PROCESSOR_LOCAL_APIC";
    case IO_APIC:
      return "IO_APIC";
    case IO_APIC_INT_SRC_OVERRIDE:
      return "IO_APIC_INT_SRC_OVERRIDE";
    case IO_APIC_NON_MASK_INT_SRC:
      return "IO_APIC_NON_MASK_INT_SRC";
    case LOCAL_APIC_NON_MASK_INT:
      return "LOCAL_APIC_NON_MASK_INT";
    case LOCAL_APIC_ADDR_OVERRIDE:
      return "LOCAL_APIC_ADDR_OVERRIDE";
    case PROCESSOR_LOCAL_X2_APIC:
      return "PROCESSOR_LOCAL_X2_APIC";
  }
  return "NOT SUPPORETED";
}

u8 checksum8(const void *data, u64 length){
  const u8 *p = (u8*)data;
  u8 sum = 0;

  for (u64 i = 0; i < length; i++)
    sum += p[i];

  return sum;
}


u8 sdt_valid_header(const SDT_header *header){
  if (!cvar_strcmp_n(header->signature, 4, "RSDT"))
    return false;

  if (header->length < sizeof(SDT_header))
    return false;

  u32 entry_bytes = header->length - sizeof(SDT_header);

  if (entry_bytes % 4 != 0)
    return false;

  if (checksum8(header , header->length) != 0)
    return false;

  if (header->revision != 1)
    return false;

  return true;
}

u8 rsdp_valid(const RSDP_t *rsdp){
  if (!cvar_strcmp_n(rsdp->signature, 8, "RSD PTR "))
    return false;

  if (checksum8(rsdp, 20) != 0)
    return false;

  if (rsdp->revision == 0)
    return true;

  if (rsdp->length < 36)
    return false;

  if (checksum8(rsdp, rsdp->length) != 0)
    return false;
  return true;
}

void parse_madt(const MADT* madtTable , u64* localApicId , u64* physicalIORegSel , u64* physicalIORegWin , u64* physicalLocalApic ,Vector* intOverrides){

  u8* entry_start = ((u8*)madtTable + 0x2C);
  u8* entry_end = ((u8*)madtTable + madtTable->header.length);

  for(u8* current = entry_start ; current < entry_end ;){

    MADTEntry* entry = (MADTEntry*)current;
    u8 type = entry->madtEntryHeader.type;
    const char* type_str = (const char*)(madt_entry_type_to_str(type));

    switch (type) {
      case PROCESSOR_LOCAL_APIC:
        *localApicId = entry->procLocalAPIC.apic_id;
        break;
      case IO_APIC:
        *physicalIORegSel = entry->ioApic.io_apic_addr ;
        *physicalIORegWin = (u64)entry->ioApic.io_apic_addr + 0x10;
        break;
      case IO_APIC_INT_SRC_OVERRIDE:
        vector_push(intOverrides, entry->ioApicIntSrcOverride);
        break;
      case IO_APIC_NON_MASK_INT_SRC:
        break;
      case LOCAL_APIC_NON_MASK_INT:
        break;
      case LOCAL_APIC_ADDR_OVERRIDE:
        *physicalLocalApic = entry->localApicAddressOverride.phys_addr_local_apic;
        break;
      case PROCESSOR_LOCAL_X2_APIC:
        break;
    }
    current += entry->madtEntryHeader.record_len;
  }

  if(physicalLocalApic == 0){
    u64 msr = rdmsr(0x1B);
    *physicalLocalApic = msr & ~0xFFFULL;
  }
  //u8 enabled = msr & (1ULL << 11);
}

void* find_table(const RSDT* rsdt , u64 signature_size , const char * signature){
  if(!sdt_valid_header(&rsdt->header)){
    return NULL;
  }

  u32 entries = (rsdt->header.length - sizeof(rsdt->header)) / 4;
  for(u8 i = 0 ; i < entries ; i++){
    SDT_header *h = (SDT_header *)(u64)rsdt->entries[i];
    h = (SDT_header*)cvar_add_physical_page_base_to_pt((u64)h, CVAR_KERNEL_PAGE_SIZE,
        PRESENT | WRITABLE ,
        PRESENT | WRITABLE ,
        PRESENT | WRITABLE ,
        PRESENT | EXECUTE_DISABLE);
    if (cvar_strcmp_n(h->signature, signature_size, signature)){
      return (void *)h;
    }
  }
  return NULL;
}

RSDP_t* search_rsdp_signature(){
  for(u64 start = ACPI_SEARCH_REGION_START ; start <= ACPI_SEARCH_REGION_END ; start += 16){
    if(cvar_strcmp_n((const char*)start, 8 , "RSD PTR ")){
      if(!rsdp_valid((RSDP_t*)start)){
        return NULL;
      }
      //Got the memory region
      return (RSDP_t*)start;
    }
  }
  return NULL;
}
