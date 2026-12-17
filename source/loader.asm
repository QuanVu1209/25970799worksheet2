global loader
extern kmain

MAGIC_NUMBER equ 0x1BADB002
FLAGS equ 0
CHECKSUM equ -MAGIC_NUMBER

section .text
align 4

dd MAGIC_NUMBER
dd FLAGS
dd CHECKSUM

loader:
    mov esp, stack_top
    call kmain
    mov ebx, eax

.loop:
    jmp .loop

section .bss
align 16
stack_bottom:
    resb 16384
stack_top:
