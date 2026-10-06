#ifndef CVAR_KEYBOARD_DRIVER_H
#define CVAR_KEYBOARD_DRIVER_H

#include "../pmio.h"
#include "../acpi.h"
#include "../msr.h"
#include "../intdef.h"
#include "../datastructures/ring_buffer.h"
#include "./ioapic.h"

typedef struct {
  u64 keyboardGsi ;
  u64 vector;
  RingBuffer scan_codes;
} KeyboardDriverCtx;

static const char keymap[128] = {
  [0x1E] = 'a',
  [0x30] = 'b',
  [0x2E] = 'c',
  [0x20] = 'd',
  [0x12] = 'e',
  [0x21] = 'f',
  [0x22] = 'g',
  [0x23] = 'h',
  [0x17] = 'i',
  [0x24] = 'j',
  [0x25] = 'k',
  [0x26] = 'l',
  [0x32] = 'm',
  [0x31] = 'n',
  [0x18] = 'o',
  [0x19] = 'p',
  [0x10] = 'q',
  [0x13] = 'r',
  [0x1F] = 's',
  [0x14] = 't',
  [0x16] = 'u',
  [0x2F] = 'v',
  [0x11] = 'w',
  [0x2D] = 'x',
  [0x15] = 'y',
  [0x2C] = 'z',
};


RingBuffer* getScanCodeBuffer();
void init_keyboard(u64 localApicId , u64 virtualLocalApic , u64 virtualIORegSel , u64 virtualIORegWin, Vector overrides);

void enable_keyboard_interrupt();

#endif
