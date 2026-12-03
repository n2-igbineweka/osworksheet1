%include "asm_io.inc"

segment .data
    start_prompt db "Enter start value (1..100): ", 0
    end_prompt   db "Enter end value (1..100): ", 0
    err_msg      db "Error: invalid range. Ensure 1 <= start <= end <= 100.", 0
    res_msg      db "Sum of selected range: ", 0

segment .bss
    arr       resd 100
    start_val resd 1
    end_val   resd 1

segment .text
    global asm_main

asm_main:
    enter 0, 0
    pusha

    ; 1. Initialize arr[0..99] with values 1..100
    mov ecx, 0
init_loop:
    cmp ecx, 100
    jge init_done

    mov eax, ecx
    inc eax
    mov [arr + ecx*4], eax

    inc ecx
    jmp init_loop

init_done:
    ; 2. Ask user for start and end values
    mov eax, start_prompt
    call print_string
    call read_int
    mov [start_val], eax

    mov eax, end_prompt
    call print_string
    call read_int
    mov [end_val], eax

    ; 3. Validate 1 <= start_val <= end_val <= 100
    cmp dword [start_val], 1
    jl invalid_range

    mov eax, [end_val]
    cmp [start_val], eax
    jg invalid_range

    cmp dword [end_val], 100
    jg invalid_range

    ; 4. Sum elements from start_val to end_val (inclusive)
    ; Note: value k is stored at index (k - 1), so offset is (k - 1)*4
    mov ecx, [start_val]
    dec ecx             ; start index = start_val - 1
    mov ebx, 0          ; sum = 0

range_loop:
    cmp ecx, [end_val]
    jge range_done      ; stop once ecx >= end_val (since ecx is 0-based while end_val is 1-based)

    add ebx, [arr + ecx*4]
    inc ecx
    jmp range_loop

range_done:
    mov eax, res_msg
    call print_string
    mov eax, ebx
    call print_int
    call print_nl
    jmp done

invalid_range:
    mov eax, err_msg
    call print_string
    call print_nl

done:
    popa
    mov eax, 0
    leave
    ret