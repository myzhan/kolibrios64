; Native port of the Transparent example. The compositor applies the
; original 0x4e4e4e RGB mask to the backdrop on every repaint.
WINDOW_CLIENT_WIDTH = 192
WINDOW_CLIENT_HEIGHT = 274
DEMO_X = 100
DEMO_Y = 80
include '../common/rgb-demo.inc'

main:
        set_native_caption title
        mov     edi, SYSTEM_WINDOW_COMPOSITE
        mov     esi, WINDOW_COMPOSITE_OR
        mov     eax, SYS_SYSTEM
        syscall
        test    eax, eax
        jnz     quit
        canvas_box 0, 0, CLIENT_W, CLIENT_H, 0x4e4e4e
        call    present_canvas
.wait:
        mov     eax, SYS_WAIT_EVENT
        mov     edi, EVENT_KEY
        mov     rsi, EVENT_FOREVER
        syscall
        test    eax, eax
        js      quit
        mov     eax, SYS_READ_KEY
        syscall
        cmp     edx, 1
        jne     .wait
        jmp     quit

title db 'Transparent'
.end:
