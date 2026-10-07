#ifndef CVAR_PROCESS_H
#define CVAR_PROCESS_H

#include "ptbl/pagetable.h"
typedef struct{
  void* stack;
  PageTable* pt;
}ProcessExecCtx;

#endif

