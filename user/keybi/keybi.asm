; Native counterpart to the KolibriOS keyboard indicators by Albom and IgorA.
use64
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24, start - APP_BASE
        dq 0

WINDOW_CLIENT_WIDTH = 128
WINDOW_CLIENT_HEIGHT = 74
include '../common/window.inc'
include '../common/events.inc'
include '../common/screen.inc'
include '../common/system.inc'

virtual at 0x100600000
frame rd CLIENT_W * CLIENT_H
end virtual

start:
        cld
        set_native_caption caption
        mov     edi, SYSTEM_WINDOW_PLACE
        mov     esi, CLIENT_W or (CLIENT_H shl 16)
        mov     edx, 10 or (10 shl 16)
        xor     r10d, r10d
        mov     eax, SYS_SYSTEM
        syscall
refresh:
        mov     edi, SYSTEM_INPUT_ACTIVITY
        mov     eax, SYS_SYSTEM
        syscall
        mov     ebx, edx
        call    clear_canvas
        mov     r12d, 8
        mov     r13d, INPUT_ACTIVITY_NUM
        lea     r14, [num_label]
        call    indicator
        mov     r12d, 30
        mov     r13d, INPUT_ACTIVITY_CAPS
        lea     r14, [caps_label]
        call    indicator
        mov     r12d, 52
        mov     r13d, INPUT_ACTIVITY_SCROLL
        lea     r14, [scroll_label]
        call    indicator
        call    present_canvas
.wait:
        mov     edi, EVENT_KEY or EVENT_KEY_LOCKS
        mov     rsi, EVENT_FOREVER
        mov     eax, SYS_WAIT_EVENT
        syscall
        mov     r12d, eax
        test    eax, EVENT_KEY
        jz      .locks
        mov     eax, SYS_READ_KEY
        syscall
        cmp     edx, 1
        je      exit
.locks:
        test    r12d, EVENT_KEY_LOCKS
        jnz     refresh
        jmp     .wait

exit:
        xor     edi, edi
        mov     eax, SYS_EXIT
        syscall

indicator:
        canvas_box 8, r12d, 16, 16, COLOR_MUTED
        lea     eax, [r12 + 1]
        canvas_box 9, eax, 14, 14, COLOR_PANEL
        test    ebx, r13d
        jz      .label
        lea     eax, [r12 + 3]
        canvas_box 11, eax, 10, 10, 0x53b784
.label:
        mov     edi, 32
        mov     esi, r12d
        mov     edx, COLOR_TEXT
        mov     rcx, r14
        jmp     draw_text

include '../common/canvas.inc'

caption db 'Key indicators'
.end:
num_label db 'Num', 0
caps_label db 'Caps', 0
scroll_label db 'Scroll', 0
