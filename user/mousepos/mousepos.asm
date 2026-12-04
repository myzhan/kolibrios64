; Native port of KolibriOS Mousepos.
use64
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24, start - APP_BASE
        dq 0

WINDOW_CLIENT_WIDTH = 192
WINDOW_CLIENT_HEIGHT = 156
include '../common/window.inc'
include '../common/events.inc'
include '../common/system.inc'
include '../common/screen.inc'

virtual at 0x100600000
frame       rd CLIENT_W * CLIENT_H
last_screen dd 1
last_local  dd 1
last_pid    dq 1
number      rb 24
end virtual

start:
        cld
        mov     edi, SYSTEM_WINDOW_PLACE
        mov     esi, CLIENT_W or (CLIENT_H shl 16)
        mov     edx, 100 or (100 shl 16)
        mov     r10d, WINDOW_TOPMOST
        mov     eax, SYS_SYSTEM
        syscall
        test    eax, eax
        jnz     .exit
        mov     dword [last_screen], -1
.sample:
        mov     edi, SYSTEM_POINTER_WINDOW
        mov     eax, SYS_SYSTEM
        syscall
        cmp     eax, [last_screen]
        jne     .paint
        cmp     r8d, [last_local]
        jne     .paint
        cmp     rdx, [last_pid]
        je      .wait
.paint:
        mov     [last_screen], eax
        mov     [last_local], r8d
        mov     [last_pid], rdx
        call    paint
.wait:
        mov     edi, EVENT_KEY
        mov     esi, 5
        mov     eax, SYS_WAIT_EVENT
        syscall
        test    eax, EVENT_KEY
        jz      .sample
        mov     eax, SYS_READ_KEY
        syscall
        cmp     edx, 1
        jne     .sample
.exit:
        xor     edi, edi
        mov     eax, SYS_EXIT
        syscall
        ud2

paint:
        call    clear_canvas
        canvas_text 13, 13, COLOR_TEXT, screen_x
        canvas_text 13, 37, COLOR_TEXT, screen_y
        canvas_text 13, 70, COLOR_TEXT, window_pid
        canvas_text 13, 103, COLOR_TEXT, window_x
        canvas_text 13, 127, COLOR_TEXT, window_y
        canvas_box 13, 61, 166, 1, COLOR_PANEL
        canvas_box 13, 94, 166, 1, COLOR_PANEL
        movzx   eax, word [last_screen]
        mov     r12d, 13
        call    draw_number
        movzx   eax, word [last_screen + 2]
        mov     r12d, 37
        call    draw_number
        mov     rax, [last_pid]
        mov     r12d, 70
        call    draw_number
        movzx   eax, word [last_local]
        mov     r12d, 103
        call    draw_number
        movzx   eax, word [last_local + 2]
        mov     r12d, 127
        call    draw_number
        jmp     present_canvas

draw_number:
        lea     rdi, [number]
        call    format_decimal
        mov     byte [number + 9], 0
        canvas_text 120, r12d, COLOR_TITLE, number
        ret

screen_x   db 'Screen X:', 0
screen_y   db 'Screen Y:', 0
window_pid db 'Window PID:', 0
window_x   db 'Window X:', 0
window_y   db 'Window Y:', 0
include '../common/canvas.inc'
