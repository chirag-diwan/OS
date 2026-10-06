.extern exception_handler
.section .text
.intel_syntax noprefix

.macro isr_err_stub idx
isr_stub\idx:
  mov rdi , rsp
  call exception_handler
  iretq
.endm

.macro isr_no_err_stub idx
isr_stub\idx:
  pushq 0
  mov rdi , rsp
  call exception_handler
  pop rax
  iretq
.endm

.globl enable_interrupts
enable_interrupts:
  sti
  ret
  

isr_no_err_stub 0
isr_no_err_stub 1
isr_no_err_stub 2
isr_no_err_stub 3
isr_no_err_stub 4
isr_no_err_stub 5
isr_no_err_stub 6
isr_no_err_stub 7
isr_err_stub    8
isr_no_err_stub 9
isr_err_stub    10
isr_err_stub    11
isr_err_stub    12
isr_err_stub    13
isr_err_stub    14
isr_no_err_stub 15
isr_no_err_stub 16
isr_err_stub    17
isr_no_err_stub 18
isr_no_err_stub 19
isr_no_err_stub 20
isr_no_err_stub 21
isr_no_err_stub 22
isr_no_err_stub 23
isr_no_err_stub 24
isr_no_err_stub 25
isr_no_err_stub 26
isr_no_err_stub 27
isr_no_err_stub 28
isr_no_err_stub 29
isr_err_stub    30
isr_no_err_stub 31
isr_no_err_stub 32

.extern keyboard_handler
keyboard_stub:
    push rax
    push rcx
    push rdx
    push r8
    push r9
    push r10
    push r11

    cld 
    call keyboard_handler

    pop r11
    pop r10
    pop r9
    pop r8
    pop rdx
    pop rcx
    pop rax
    iretq

.globl isr_stub_table
isr_stub_table:
    .quad isr_stub0
    .quad isr_stub1
    .quad isr_stub2
    .quad isr_stub3
    .quad isr_stub4
    .quad isr_stub5
    .quad isr_stub6
    .quad isr_stub7
    .quad isr_stub8
    .quad isr_stub9
    .quad isr_stub10
    .quad isr_stub11
    .quad isr_stub12
    .quad isr_stub13
    .quad isr_stub14
    .quad isr_stub15
    .quad isr_stub16
    .quad isr_stub17
    .quad isr_stub18
    .quad isr_stub19
    .quad isr_stub20
    .quad isr_stub21
    .quad isr_stub22
    .quad isr_stub23
    .quad isr_stub24
    .quad isr_stub25
    .quad isr_stub26
    .quad isr_stub27
    .quad isr_stub28
    .quad isr_stub29
    .quad isr_stub30
    .quad isr_stub31
    .quad isr_stub32
    .quad keyboard_stub

.equ CVAR_IDT_MAX_DESCRIPTORS , 34

.extern idt
.globl idtr
idtr:
  .word 16 * CVAR_IDT_MAX_DESCRIPTORS - 1
  .quad idt
