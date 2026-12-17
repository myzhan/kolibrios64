; Native port of KolibriOS Mousepos.
use64
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24, start - APP_BASE
        dq 0

WINDOW_CLIENT_WIDTH = 192
WINDOW_CLIENT_HEIGHT = 228
include '../common/window.inc'
include '../common/events.inc'
include '../common/system.inc'
include '../common/screen.inc'

virtual at 0x100600000
frame       rd CLIENT_W * CLIENT_H
last_screen dd 1
last_local  dd 1
last_pid    dq 1
last_slot   rd 1
last_rgb    rd 1
fixed_point rd 1
pinned      rb 1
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
        mov     edi, SYSTEM_SCREEN_INFO
        mov     eax, SYS_SYSTEM
        syscall
        movzx   r14d, ax
        shr     eax, 16
        mov     r15d, eax
        mov     eax, [fixed_point]
        cmp     byte [pinned], 0
        jne     .query
        mov     edi, SYSTEM_SCREEN_POINTER
        mov     eax, SYS_SYSTEM
        syscall
.query:
        movzx   esi, ax
        shr     eax, 16
        mov     edx, eax
        cmp     esi, r14d
        jae     .follow
        cmp     edx, r15d
        jae     .follow
        shl     eax, 16
        or      eax, esi
        mov     r12d, eax
        imul    r14d, edx
        add     r14d, esi
        mov     edi, SYSTEM_SCREEN_OWNER
        mov     eax, SYS_SYSTEM
        syscall
        mov     r13d, eax
        mov     rbx, rdx
        mov     ebp, r8d
        mov     edi, SYSTEM_SCREEN_PIXEL
        mov     esi, r14d
        mov     eax, SYS_SYSTEM
        syscall
        test    rax, rax
        js      .wait
        cmp     r12d, [last_screen]
        jne     .paint
        cmp     ebp, [last_local]
        jne     .paint
        cmp     rbx, [last_pid]
        jne     .paint
        cmp     r13d, [last_slot]
        jne     .paint
        cmp     eax, [last_rgb]
        je      .wait
.paint:
        mov     [last_screen], r12d
        mov     [last_local], ebp
        mov     [last_pid], rbx
        mov     [last_slot], r13d
        mov     [last_rgb], eax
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
        movzx   edx, dl              ; ignore E0, keep the break flag
        cmp     edx, 1
        je      .exit
        cmp     edx, 0x39
        je      .follow
        ; Inspect neighbouring pixels without moving the desktop cursor.
        mov     eax, [last_screen]
        cmp     edx, 0x4b
        je      .left
        cmp     edx, 0x4d
        je      .right
        cmp     edx, 0x48
        je      .up
        cmp     edx, 0x50
        jne     .sample
        add     eax, 1 shl 16
        jmp     .pin
.up:
        sub     eax, 1 shl 16
        jmp     .pin
.left:
        dec     ax
        jmp     .pin
.right:
        inc     ax
.pin:
        mov     [fixed_point], eax
        mov     byte [pinned], 1
        jmp     .repaint
.follow:
        mov     byte [pinned], 0
.repaint:
        mov     dword [last_rgb], -1
        jmp     .sample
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
        canvas_text 13, 151, COLOR_TEXT, slot_label
        mov     eax, [last_slot]
        mov     r12d, 151
        call    draw_number
        canvas_box 13, 175, 16, 16, [last_rgb]
        lea     rdi, [number]
        mov     al, '#'
        stosb
        mov     edx, [last_rgb]
        shl     edx, 8
        lea     rsi, [hex_digits]
        mov     ecx, 6
.digit:
        rol     edx, 4
        mov     eax, edx
        and     eax, 15
        mov     al, [rsi+rax]
        stosb
        loop    .digit
        mov     byte [rdi], 0
        canvas_text 37, 175, COLOR_TITLE, number
        cmp     byte [pinned], 0
        jne     .fixed
        canvas_text 13, 201, COLOR_MUTED, arrows
        jmp     present_canvas
.fixed:
        canvas_text 13, 201, COLOR_MUTED, follow
        jmp     present_canvas

draw_number:
        lea     rdi, [number]
        call    format_decimal
        mov     byte [number + 9], 0
        canvas_text 120, r12d, COLOR_TITLE, number
        ret

slot_label db 'Window slot:', 0
arrows     db 'Arrows: inspect pixel', 0
follow     db 'Space: follow mouse', 0
hex_digits db '0123456789ABCDEF'
screen_x   db 'Screen X:', 0
screen_y   db 'Screen Y:', 0
window_pid db 'Window PID:', 0
window_x   db 'Window X:', 0
window_y   db 'Window Y:', 0
include '../common/canvas.inc'
