%include "asm_io.inc"

segment .data
    prompt_msg db "Enter a number: ", 0
    out_msg    db "You entered: ", 0

segment .bss

segment .text
    global asm_main

asm_main:
    enter 0, 0
    pusha

    mov eax, prompt_msg
    call print_string
    call read_int
    mov ebx, eax

    mov eax, out_msg
    call print_string
    mov eax, ebx
    call print_int
    call print_nl

    popa
    mov eax, 0
    leave
    ret