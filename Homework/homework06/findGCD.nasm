; Filename: findGCD.nasm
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
        mov     rax, 0
        call    _scanf

        mov     rax, [a]
        mov     rbx, [b]

gcdLoop:
        cmp     rbx, 0
        je      gcdDone
        mov     rdx, 0
        div     rbx
        mov     rax, rbx
        mov     rbx, rdx
        jmp     gcdLoop

gcdDone:
        lea     rdi, [outFormat]
        mov     rsi, rax
        mov     rax, 0
        call    _printf

        pop     rbx
        mov     rax, 0
        ret

        section .data
a:          dq      0
b:          dq      0
scanFormat: db      "%lu %lu", 0
outFormat:  db      "%lu", 10, 0