#ifndef CVAR_PORTS_H
#define CVAR_PORTS_H

#include "intdef.h"

static inline u8 inb(u16 port) {
    u8 ret;
    asm volatile("inb %%dx, %%al" : "=a"(ret) : "d"(port));
    return ret;
}

static inline void outb(u16 port, u8 value) {
    asm volatile("outb %%al, %%dx" : : "a"(value), "d"(port));
}

#endif
