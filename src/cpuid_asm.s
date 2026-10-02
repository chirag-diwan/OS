.section .text
.intel_syntax noprefix
.code64

.globl get_features
get_features:
  mov eax , 1
  cpuid
  mov [rdi] , eax
  mov [rdi + 4] , ebx
  mov [rdi + 8] , ecx
  mov [rdi + 12] , edx
  ret
