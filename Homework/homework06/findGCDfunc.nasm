; Filename: findGCDfunc.nasm
;     to assemble:         nasm -f macho64 findGCDfunc.nasm
;     to link using gcc:   gcc gcdFinder.c findGCDfunc.o -o gcdFinder
;     to run on macOS:     ./gcdFinder

        global  _findGCD
        default rel

        section .text
_findGCD:
        mov     rax, rdi
        mov     rcx, rsi

gcdLoop:
        cmp     rcx, 0
        je      gcdDone
        mov     rdx, 0
        div     rcx
        mov     rax, rcx
        mov     rcx, rdx
        jmp     gcdLoop

gcdDone:
        ret