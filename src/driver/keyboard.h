#ifndef CVAR_KEYBOARD_DRIVER_H
#define CVAR_KEYBOARD_DRIVER_H

#include "../acpi.h"
#include "../interrupts.h"
#include "../pmio.h"
#include "../intdef.h"
#include "../print.h"
#include "../vector.h"
#include "./ioapic.h"

typedef struct {
  u64 keyboardGsi ;
  u64 vector;
} KeyboardDriverCtx;

void init_keyboard(u64 localApicId , u64 virtualLocalApic , u64 virtualIORegSel , u64 virtualIORegWin, Vector overrides);

void enable_keyboard_interrupt();

#endif
