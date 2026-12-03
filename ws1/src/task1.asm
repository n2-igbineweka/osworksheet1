%include "asm_io.inc"

segment .data
    num1 dd 12
    num2 dd 30
    msg  db "Sum of two integers: ", 0

segment .bss

segment .text
    global asm_main

asm_main:
    enter 0, 0
    pusha

    mov eax, [num1]
    add eax, [num2]

    mov ebx, eax
    mov eax, msg
    call print_string
    mov eax, ebx
    call print_int
    call print_nl

    popa
    mov eax, 0
    leave
    ret