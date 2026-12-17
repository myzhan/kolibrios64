; Native executable header and packed BGRX client for direct-color demos.
use64
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24, start - APP_BASE
        dq 0
include 'window.inc'
include 'events.inc'
include 'system.inc'
include 'screen.inc'

virtual at 0x100600000
frame rd CLIENT_W * CLIENT_H
RGB_DATA_END = $
end virtual

start:
        cld
if defined RGB_PASS_ARGUMENT
        mov     r15,rdi
end if
        mov     eax, SYS_SYSTEM
        mov     edi, SYSTEM_WINDOW_PLACE
        mov     esi, CLIENT_W or (CLIENT_H shl 16)
        mov     edx, DEMO_X or (DEMO_Y shl 16)
        xor     r10d, r10d
        syscall
        test    rax, rax
        jz      main
quit:
        mov     eax, SYS_EXIT
        syscall

include 'canvas.inc'
