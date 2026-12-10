Filename: findGCDfunc.nasm
;     to assemble:         nasm -f macho64 findGCD.nasm
;     to link using gcc:   gcc driver.c findGCD.o -o findGCD
;     to run on macOS:     ./findGCD

        global  _findGCD
        default rel

        section .text
_findGCD:
        mov     rax, rdi
        mov     rcx, rsi

gcdLoop:
        test    rcx, rcx
        jz      gcdDone
        xor     rdx, rdx
        div     rcx
        mov     rax, rcx
        mov     rcx, rdx
        jmp     gcdLoop

gcdDone:
        ret