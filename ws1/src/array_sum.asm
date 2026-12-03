%include "asm_io.inc"

segment .data
    sum_msg db "Sum of array (1..100): ", 0

segment .bss
    arr resd 100        ; 100 32-bit integers (400 bytes total)

segment .text
    global asm_main

asm_main:
    enter 0, 0
    pusha

    ; 1. Initialize arr[0..99] with values 1..100
    mov ecx, 0          ; index i = 0
init_loop:
    cmp ecx, 100
    jge init_done

    mov eax, ecx
    inc eax             ; value = i + 1 (so 1..100)
    mov [arr + ecx*4], eax

    inc ecx
    jmp init_loop

init_done:
    ; 2. Sum all 100 elements in arr
    mov ecx, 0          ; index i = 0
    mov ebx, 0          ; running sum = 0
sum_loop:
    cmp ecx, 100
    jge sum_done

    add ebx, [arr + ecx*4]
    inc ecx
    jmp sum_loop

sum_done:
    mov eax, sum_msg
    call print_string
    mov eax, ebx
    call print_int
    call print_nl

    popa
    mov eax, 0
    leave
    ret

































































































