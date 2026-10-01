.set ALIGN,    1<<0
.set MEMINFO,  1<<1
.set GRAPHICS, 1<<2
.set FLAGS,    ALIGN | MEMINFO | GRAPHICS
.set MAGIC,    0x1BADB002
.set CHECKSUM, -(MAGIC + FLAGS)

.section .multiboot
.align 4
.long MAGIC
.long FLAGS
.long CHECKSUM
.long 0     # offset 12: header_addr
.long 0     # offset 16: load_addr
.long 0     # offset 20: load_end_addr
.long 0     # offset 24: bss_end_addr
.long 0     # offset 28: entry_addr
.long 0
.long 1024
.long 768
.long 32

.section .bss
.align 4096
p4_table:
.skip 4096
p3_table:
.skip 4096
p2_table:
.skip 4096

stack_bottom:
.skip 16384 
stack_top:

.section .text
.intel_syntax noprefix
.code32
.global _start
.extern kernel_main
.extern idtr

_start:
  cli
  
  lea esp, [stack_top]
  
  mov edi, eax
  mov esi, ebx
  
  lea eax, [p3_table]
  or eax, 3
  mov [p4_table], eax
  
  lea eax, [p2_table]
  or eax, 3               
  mov [p3_table], eax
  
  mov eax, 0x83
  mov [p2_table], eax
  
  lea eax, [p4_table]
  mov cr3, eax
  
  mov eax, cr4
  or eax, 1 << 5
  mov cr4, eax
  
  mov ecx, 0xC0000080
  rdmsr
  or eax, 1 << 8
  wrmsr
  
  mov eax, cr0
  or eax, 1 << 31         # Set the PG (Paging) bit
  mov cr0, eax
  
  lgdt [gdt64_pointer]

  lidt idtr
  ljmp [long_mode_jump]

.code64
_start64:
  mov ax, OFFSET FLAT:gdt64_data
  mov ds, ax
  mov es, ax
  mov fs, ax
  mov gs, ax
  mov ss, ax

  mov edi, edi
  mov esi, esi
  mov rdx , p4_table

  sti
  call kernel_main

halt_loop:
  cli
  hlt
  jmp halt_loop


.section .rodata
.align 4
long_mode_jump:
  .long _start64
  .word gdt64_code

.section .rodata
.align 8
gdt64:
.quad 0x0000000000000000          # 0x00: Null descriptor
.equ gdt64_code, . - gdt64
.quad 0x0020980000000000          # 0x08: 64-bit Code descriptor
.equ gdt64_data, . - gdt64
.quad 0x0000920000000000          # 0x10: 64-bit Data descriptor

gdt64_pointer:
.word . - gdt64 - 1      
.long gdt64             

