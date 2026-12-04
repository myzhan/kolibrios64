; Native port of the KolibriOS screen ruler by rgimad and ConLenov.
use64
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24, start - APP_BASE
        dq 0

WINDOW_CLIENT_WIDTH = 360
WINDOW_CLIENT_HEIGHT = 44
include '../common/window.inc'
include '../common/events.inc'
include '../common/system.inc'
include '../common/screen.inc'

virtual at 0x100600000
frame rd CLIENT_W * CLIENT_H
end virtual

start:
        cld
        mov     edi, SYSTEM_WINDOW_PLACE
        mov     esi, CLIENT_W or (CLIENT_H shl 16)
        mov     edx, 10 or (40 shl 16)
        xor     r10d, r10d
        mov     eax, SYS_SYSTEM
        syscall
        test    eax, eax
        jnz     .exit
        canvas_box 0, 0, CLIENT_W, CLIENT_H, 0xFEF977
        mov     r12d, 5
.marks:
        canvas_box r12d, 0, 1, 31, 0
        lea     r13d, [r12 + 5]
        canvas_box r13d, 0, 1, 21, 0
        add     r12d, 10
        cmp     r12d, 345
        jb      .marks
        canvas_box 345, 0, 1, 31, 0
        call    present_canvas
.wait:
        mov     edi, EVENT_KEY
        mov     rsi, EVENT_FOREVER
        mov     eax, SYS_WAIT_EVENT
        syscall
        mov     eax, SYS_READ_KEY
        syscall
        cmp     edx, 1
        jne     .wait
.exit:
        xor     edi, edi
        mov     eax, SYS_EXIT
        syscall
        ud2

include '../common/canvas.inc'
