; A freestanding Linux x86-64 executable, with no interpreter or libc.
; The K64 loader must reject it before transferring control to entry.
format ELF64 executable 3
entry start
segment readable executable
start:
        mov     edi,17
        mov     eax,60
        syscall
