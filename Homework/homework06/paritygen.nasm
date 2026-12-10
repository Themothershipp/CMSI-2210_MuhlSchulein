Fliename: paritygen.nasm
;     to assemble:         nasm -f macho64 paritygen.nasm
;     to link using gcc:   gcc paritygen.o -o paritygen
;     to run on macOS:     ./paritygen

        global  _paritygen
        extern  _printf
        default rel

        section .text
_paritygen:
        push    rbx
        movzx   eax, dil
        xor     ecx, ecx

countLoop:
        test    eax, eax
        jz      counted
        mov     edx, eax
        and     edx, 1
        add     ecx, edx
        shr     eax, 1
        jmp     countLoop

counted:
        and     ecx, 1
        xor     ecx, 1
        mov     esi, ecx
        lea     rdi, [format]
        xor     rax, rax
        call    _printf
        pop     rbx
        ret

        section .data
format: db      "%d", 10, 0