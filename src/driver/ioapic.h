#ifndef CVAR_IOAPIC_DRIVER_H
#define CVAR_IOAPIC_DRIVER_H

#include "../acpi.h"
#include "../allocator/buddy_allocator.h"
#include "../ptbl/pagetable.h"
#include "../pmio.h"
#include "../intdef.h"
#include "../datastructures/vector.h"

typedef struct{
  u64 virtualIORegSel ;
  u64 virtualIORegWin ;
  u64 virtualLocalApic ;
  u64 localApicId ;
  Vector intOverrides ;
} IoApicDriverCtx;


static const u64 LAPIC_ID_REG          = 0x0020;
static const u64 LAPIC_EOI_REG         = 0x00B0;
static const u64 LAPIC_SPURIOUS_REG    = 0x00F0;
static const u64 LAPIC_TPR_REG         = 0x0080;


void debug_dump_ioapic_pin(u8 pin);

u64 getVirtualIORegSel ();
u64 getVirtualIORegWin ();
u64 getVirtualLocalApic ();
u64 getLocalApicId ();
Vector getIntOverrides ();

void lapic_write(u32 reg_offset, u32 value) ;

u32 lapic_read(u32 reg_offset) ;

void ioapic_write(u8 offset, u32 val) ;

u32 ioapic_read(u8 offset) ;

void init_ioapic(const MADT* madt);

#endif
