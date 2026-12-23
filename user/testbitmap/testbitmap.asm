; SDL 1.2.2 testbitmap, native K64 entry.
use64
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24,start-APP_BASE
        dq 0
start:
        cld
        lea rsi,[sdl_initial]
        lea rdi,[sdl_rw]
        mov ecx,sdl_initial_end-sdl_initial
        rep movsb
        and rsp,-16
        call demo_main
        mov edi,eax
        xor eax,eax
        syscall
include '../lib/sdl/k64.inc'
include 'core.inc'
