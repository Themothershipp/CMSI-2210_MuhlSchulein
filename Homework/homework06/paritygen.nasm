Filename: paritygen.nasm
;     to assemble:         nasm -f macho64 paritygen.nasm
;     to link using gcc:   gcc driver.c paritygen.o -o paritygen
;     to run on macOS:     ./paritygen

        global  _paritygen
        extern  _printf
        default rel

        section .text
_paritygen:
        push    rbx
        movzx   eax, dil
        mov     ecx, 0
        mov     ebx, 2

countLoop:
        cmp     eax, 0
        je      counted
        mov     edx, 0
        div     ebx
        add     ecx, edx
        jmp     countLoop

counted:
        mov     eax, ecx
        mov     edx, 0
        div     ebx

        mov     esi, 1
        sub     esi, edx
        lea     rdi, [format]
        mov     rax, 0
        call    _printf

        pop     rbx
        ret

        section .data
format: db      "%d", 10, 0