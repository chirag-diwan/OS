#ifndef CVAR_STRINGS_H
#define CVAR_STRINGS_H

#include "types.h"

/* Compares two NULL TERMINATED STRINGS */
int cvar_strcmp(const char* s1, const char* s2) {
  while (*s1 || *s2) {
    if (*s1 != *s2)
      return false;

    s1++;
    s2++;
  }

  return true;
}

/* Compares `size` bytes of `s1` to `size` bytes of s2*/
int cvar_strcmp_n(const char* s1 , u64 size , const char* s2){
  for(u64 i = 0 ;
      i < size;
      i++){
    if(s1[i] != s2[i]){
      return false;
    }
  }
  return true;
}


/*Returns length of a null terminated string*/
u64 cvar_strlen(const char* str){
  u64 size = 0;
  while(*str){
    size++;
    str++;
  }
  return size;
}
#endif
