.section .text
.intel_syntax noprefix
.globl read_cr0 
read_cr0:
    mov rax , cr0
    ret

.globl write_cr0 
write_cr0:
    mov cr0 , rax 
    ret

.globl read_cr4 
read_cr4:
    mov rax , cr4
    ret

.globl write_cr4 
write_cr4:
    mov cr4 , rax 
    ret
