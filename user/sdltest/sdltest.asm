; SDLTest and SDLTest_old from programs/demos/SDL.
use64
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24,start-APP_BASE
        dq 0
start:
        cld
        and rsp,-16
        call demo_main
        mov edi,eax
        xor eax,eax
        syscall
include '../lib/sdl/k64.inc'
include '../lib/sdl/audio-entry.inc'
include 'core.inc'
