.section .text
.intel_syntax noprefix
.globl swap_pgtable
swap_pgtable:
    mov cr3, rdi
    ret
