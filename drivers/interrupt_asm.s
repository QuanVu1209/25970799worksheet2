extern interrupt_handler

global interrupt_handler_33

interrupt_handler_33:
    push dword 0
    push dword 33

    ; Push registers in reverse order so the C struct
    ; receives eax, ebx, ecx, edx, ebp, esi, edi.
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
