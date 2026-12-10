Filename: findGCD.nasm
;     to assemble:         nasm -f macho64 findGCD.nasm
;     to link using gcc:   gcc findGCD.o -o findGCD
;     to run on macOS:     ./findGCD

        global  _main
        extern  _scanf
        extern  _printf
        default rel

        section .text
_main:
        push    rbx

        lea     rdi, [scanFormat]
        lea     rsi, [a]
        lea     rdx, [b]
        xor     rax, rax
        call    _scanf

        mov     rax, [a]
        mov     rbx, [b]

gcdLoop:
        test    rbx, rbx
        jz      gcdDone
        xor     rdx, rdx
        div     rbx
        mov     rax, rbx
        mov     rbx, rdx
        jmp     gcdLoop

gcdDone:
        lea     rdi, [outFormat]
        mov     rsi, rax
        xor     rax, rax
        call    _printf

        pop     rbx
        xor     eax, eax
        ret

        section .data
a:          dq  0
b:          dq  0
scanFormat: db  "%lu %lu", 0
outFormat:  db  "%lu", 10, 0