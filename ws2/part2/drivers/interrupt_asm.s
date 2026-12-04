extern interrupt_handler

%macro no_error_code_interrupt_handler 1
global interrupt_handler_%1
interrupt_handler_%1:
    push dword 0
    push dword %1
    jmp common_interrupt_handler
%endmacro

%macro error_code_interrupt_handler 1
global interrupt_handler_%1
interrupt_handler_%1:
    push dword %1
    jmp common_interrupt_handler
%endmacro

common_interrupt_handler:
    push edi
    push esi
    push ebp
    push edx
    push ecx
    push ebx
    push eax

    call interrupt_handler

    pop eax
    pop ebx
    pop ecx
    pop edx
    pop ebp
    pop esi
    pop edi

    add esp, 8
    iret

no_error_code_interrupt_handler 33
