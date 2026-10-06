#ifndef CVAR_STRINGS_H
#define CVAR_STRINGS_H

#include "intdef.h"

/* Compares two NULL TERMINATED STRINGS */
int cvar_strcmp(const char* s1, const char* s2) ;

/* Compares `size` bytes of `s1` to `size` bytes of s2*/
int cvar_strcmp_n(const char* s1 , u64 size , const char* s2);


/*Returns length of a null terminated string*/
u64 cvar_strlen(const char* str);
#endif
