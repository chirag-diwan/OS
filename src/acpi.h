#ifndef CVAR_ACPI_H
#define CVAR_ACPI_H

#include "buddy_allocator.h"
#include "print.h"
#include "string.h"
#include "types.h"
#include "pagetable.h"

#define ACPI_SEARCH_REGION_START 0x000E0000
#define ACPI_SEARCH_REGION_END 0x000FFFFF

#define IOAPICID          0x00
#define IOAPICVER         0x01
#define IOAPICARB         0x02
#define IOAPICREDTBL(n)   (0x10 + 2 * n) // lower-32bits (add +1 for upper 32-bits)

typedef struct __attribute__ ((packed)){
  char signature[8];
  u8 checksum;
  char oemid[6];
  u8 revision;
  u32 rsdt_address;

  u32 length;
  u64 xsdt_address;
  u8 extended_checksum;
  u8 reserved[3];
} RSDP_t;

typedef struct __attribute__ ((packed)){
  char signature[4];
  u32 length;
  u8 revision;
  u8 checksum;
  char oem_id[6];
  char oemtable_id[8];
  u32 oem_revision;
  u32 creator_id;
  u32 creator_revision;
} SDT_header ;

typedef struct __attribute__ ((packed)) {
  SDT_header header;
  u32 entries[];
} RSDT;

typedef struct __attribute__ ((packed)) {
  SDT_header header;
  u32 localAPICAddress;
  u32 flags;
} MADT;

typedef enum : u8{
  PROCESSOR_LOCAL_APIC = 0,
  IO_APIC = 1,
  IO_APIC_INT_SRC_OVERRIDE = 2,
  IO_APIC_NON_MASK_INT_SRC = 3,
  LOCAL_APIC_NON_MASK_INT = 4,
  LOCAL_APIC_ADDR_OVERRIDE = 5,
  PROCESSOR_LOCAL_X2_APIC = 9
}MADTEntryType;

typedef struct __attribute__((packed)){
  u8 type;
  u8 record_len;
}MADTEntryHeader;

typedef struct __attribute__((packed)){
  MADTEntryHeader pad;
  u8 acpi_processor_id;
  u8 apic_id;
  u32 flags;
}ProcLocalAPIC;

typedef struct __attribute__((packed)){
  MADTEntryHeader pad;
  u8 io_apic_id;
  u8 reserved;
  u32 io_apic_addr;
  u32 global_sys_int_base;
}IOApic;

typedef struct __attribute__((packed)){
  MADTEntryHeader pad;
  u8 bus_src;
  u8 irq_src;
  u32 global_sys_int;
  u16 flags;
}IOApicIntSrcOverride;

typedef struct __attribute__((packed)){
  MADTEntryHeader pad;
  u8 nmi_src;
  u8 reserved;
  u16 flags;
  u32 global_sys_int;
}IOApicNonMaskIntSrc;

typedef struct __attribute__((packed)){
  MADTEntryHeader pad;
  u8 acpi_proc_id;
  u16 flags;
  u8 lint;
}LocalApicNonMaskInt;

typedef struct __attribute__((packed)){
  MADTEntryHeader pad;
  u16 reserved;
  u64 phys_addr_local_apic;
}LocalApicAddressOverride;

typedef struct __attribute__((packed)){
  MADTEntryHeader pad;
  u16 reserved;
  u32 proc_local_x2_apic_id;
  u32 flags;
  u32 acpi_id;
}ProcLocalX2APIC;

typedef union __attribute__((packed)){
  MADTEntryHeader          madtEntryHeader;
  ProcLocalAPIC            procLocalAPIC;
  IOApic                   ioApic;
  IOApicIntSrcOverride     ioApicIntSrcOverride;
  IOApicNonMaskIntSrc      ioApicNonMaskIntSrc;
  LocalApicNonMaskInt      localApicNonMaskInt;
  LocalApicAddressOverride localApicAddressOverride;
  ProcLocalX2APIC          procLocalX2APIC;
} MADTEntry;

typedef struct __attribute__((packed)){
  u8 AddressSpace;
  u8 BitWidth;
  u8 BitOffset;
  u8 AccessSize;
  u64 Address;
} GenericAddressStructure;

typedef struct __attribute__((packed)){
  SDT_header h;
  u32 FirmwareCtrl;
  u32 Dsdt;

  // field used in ACPI 1.0; no longer in use, for compatibility only
  u8  Reserved;

  u8  PreferredPowerManagementProfile;
  u16 SCI_Interrupt;
  u32 SMI_CommandPort;
  u8  AcpiEnable;
  u8  AcpiDisable;
  u8  S4BIOS_REQ;
  u8  PSTATE_Control;
  u32 PM1aEventBlock;
  u32 PM1bEventBlock;
  u32 PM1aControlBlock;
  u32 PM1bControlBlock;
  u32 PM2ControlBlock;
  u32 PMTimerBlock;
  u32 GPE0Block;
  u32 GPE1Block;
  u8  PM1EventLength;
  u8  PM1ControlLength;
  u8  PM2ControlLength;
  u8  PMTimerLength;
  u8  GPE0Length;
  u8  GPE1Length;
  u8  GPE1Base;
  u8  CStateControl;
  u16 WorstC2Latency;
  u16 WorstC3Latency;
  u16 FlushSize;
  u16 FlushStride;
  u8  DutyOffset;
  u8  DutyWidth;
  u8  DayAlarm;
  u8  MonthAlarm;
  u8  Century;

  // reserved in ACPI 1.0; used since ACPI 2.0+
  u16 BootArchitectureFlags;

  u8  Reserved2;
  u32 Flags;

  // 12 byte structure; see below for details
  GenericAddressStructure ResetReg;

  u8  ResetValue;
  u8  Reserved3[3];

  // 64bit pointers - Available on ACPI 2.0+
  u64                X_FirmwareControl;
  u64                X_Dsdt;

  GenericAddressStructure X_PM1aEventBlock;
  GenericAddressStructure X_PM1bEventBlock;
  GenericAddressStructure X_PM1aControlBlock;
  GenericAddressStructure X_PM1bControlBlock;
  GenericAddressStructure X_PM2ControlBlock;
  GenericAddressStructure X_PMTimerBlock;
  GenericAddressStructure X_GPE0Block;
  GenericAddressStructure X_GPE1Block;
} FADT;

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

void parse_madt(u64 madt_addr , u64* virtualIORegSel , u64* virtualIORegWin){
  MADT* madt_table = (MADT*)madt_addr;
  u8* entry_start = ((u8*)madt_table + 0x2C);
  u8* entry_end = ((u8*)madt_table + madt_table->header.length);

  for(u8* current = entry_start ; current < entry_end ;){
    MADTEntry* entry = (MADTEntry*)current;
    u8 type = entry->madtEntryHeader.type;

    switch (type) {
      case PROCESSOR_LOCAL_APIC:
        break;
      case IO_APIC:
        *virtualIORegSel = cvar_add_physical_page_base_to_pt(entry->ioApic.io_apic_addr , CVAR_KERNEL_PAGE_SIZE);
        *virtualIORegWin = (u64)((u8*)virtualIORegSel + 0x10);
        cvar_print("%u\n" , (u64)type);
        break;
      case IO_APIC_INT_SRC_OVERRIDE:
        break;
      case IO_APIC_NON_MASK_INT_SRC:
        break;
      case LOCAL_APIC_NON_MASK_INT:
        break;
      case LOCAL_APIC_ADDR_OVERRIDE:
        break;
      case PROCESSOR_LOCAL_X2_APIC:
        break;
    }
    current += entry->madtEntryHeader.record_len;
  }
}

void* find_table(RSDT* rsdt , u64 signature_size , const char * signature){
  if(!sdt_valid_header(&rsdt->header)){
    return NULL;
  }

  u32 entries = (rsdt->header.length - sizeof(rsdt->header)) / 4;
  for(u8 i = 0 ; i < entries ; i++){
    SDT_header *h = (SDT_header *)(u64)rsdt->entries[i];
    h = (SDT_header*)cvar_add_physical_page_base_to_pt((u64)h, CVAR_KERNEL_PAGE_SIZE);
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

#endif
