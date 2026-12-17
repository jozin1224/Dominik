bits 32

MBALIGN  equ  1 << 0
MEMINFO  equ  1 << 1
VIDINFO  equ  1 << 2
FLAGS    equ  MBALIGN | MEMINFO | VIDINFO
MAGIC    equ  0x1BADB002
CHECKSUM equ -(MAGIC + FLAGS)

section .multiboot
align 4
    dd MAGIC
    dd FLAGS
    dd CHECKSUM
    dd 0, 0, 0, 0, 0    
    dd 0                
    dd 640
    dd 400      
    dd 32     

section .bss
align 16
stack_bottom:
    resb 16384          
stack_top:

section .text
global _start
extern kmain

_start:
    mov esp, stack_top  

    push ebx            
    push eax            
    call kmain

.hang:
    cli
    hlt
    jmp .hang
