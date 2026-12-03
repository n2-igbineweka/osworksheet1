%include "asm_io.inc"

segment .data
    name_prompt  db "Enter your name: ", 0
    count_prompt db "How many times should I welcome you (51..99)? ", 0
    err_msg      db "Error: number must be strictly greater than 50 and less than 100.", 0
    welcome_pre  db "Welcome, ", 0
    welcome_post db "!", 0

segment .bss
    name_buf resb 64
    count    resd 1

segment .text
    global asm_main

asm_main:
    enter 0, 0
    pusha

    ; 1. Ask for user's name (reads characters until newline)
    mov eax, name_prompt
    call print_string

    mov ebx, name_buf
    mov ecx, 63          ; leave 1 byte for null terminator
read_name_loop:
    cmp ecx, 0
    jle read_name_done
    call read_char
    cmp al, 10           ; '\n' (LF)
    je read_name_done
    cmp al, 13           ; '\r' (CR)
    je read_name_loop
    mov [ebx], al
    inc ebx
    dec ecx
    jmp read_name_loop

read_name_done:
    mov byte [ebx], 0    ; null-terminate string

    ; 2. Ask for count n
    mov eax, count_prompt
    call print_string
    call read_int
    mov [count], eax

    ; 3. Validate 50 < n < 100
    cmp dword [count], 50
    jle invalid_range    ; if count <= 50, error
    cmp dword [count], 100
    jge invalid_range    ; if count >= 100, error

    ; 4. Loop count times printing welcome message
    mov ecx, [count]
print_loop:
    cmp ecx, 0
    jle done

    mov eax, welcome_pre
    call print_string
    mov eax, name_buf
    call print_string
    mov eax, welcome_post
    call print_string
    call print_nl

    dec ecx
    jmp print_loop

invalid_range:
    mov eax, err_msg
    call print_string
    call print_nl

done:
    popa
    mov eax, 0
    leave
    ret