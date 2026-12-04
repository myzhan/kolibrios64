; Native port of the KolibriOS Screen magnifier.
use64
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24, start - APP_BASE
        dq 0

include '../common/window.inc'
include '../common/events.inc'
include '../common/system.inc'
include '../common/screen.inc'

SAMPLE_W = 40
SAMPLE_H = 30
ZOOM = 8
ZOOM_X = (CLIENT_W - SAMPLE_W * ZOOM) / 2
ZOOM_Y = 54
SAMPLE_BYTES = SAMPLE_W * SAMPLE_H * 4

virtual at 0x100600000
frame           rd CLIENT_W * CLIENT_H
sample          rd SAMPLE_W * SAMPLE_H
previous        rd SAMPLE_W * SAMPLE_H
right_bound     rd 1
bottom_bound    rd 1
has_sample      db 1
end virtual

start:
        cld
        mov     edi, SYSTEM_SCREEN_INFO
        mov     eax, SYS_SYSTEM
        syscall
        movzx   edx, ax
        sub     edx, SAMPLE_W
        mov     [right_bound], edx
        shr     eax, 16
        sub     eax, SAMPLE_H
        mov     [bottom_bound], eax
        call    clear_canvas
        canvas_text 24, 18, COLOR_TITLE, heading
        canvas_text 24, 302, COLOR_MUTED, hint
        call    present_canvas
.track:
        mov     edi, SYSTEM_SCREEN_POINTER
        mov     eax, SYS_SYSTEM
        syscall
        test    edx, 1                 ; hold left button to keep the current sample
        jnz     .wait
        movzx   ecx, ax
        shr     eax, 16
        xor     edx, edx
        sub     ecx, SAMPLE_W / 2
        cmovs   ecx, edx
        cmp     ecx, [right_bound]
        cmova   ecx, [right_bound]
        sub     eax, SAMPLE_H / 2
        cmovs   eax, edx
        cmp     eax, [bottom_bound]
        cmova   eax, [bottom_bound]
        shl     eax, 16
        or      eax, ecx
        mov     edx, eax
        lea     rsi, [sample]
        mov     r10d, SAMPLE_W or (SAMPLE_H shl 16)
        mov     edi, SYSTEM_SCREEN_READ
        mov     eax, SYS_SYSTEM
        syscall
        cmp     eax, SAMPLE_BYTES
        jne     .wait
        cmp     byte [has_sample], 0
        je      .repaint
        lea     rsi, [sample]
        lea     rdi, [previous]
        mov     ecx, SAMPLE_BYTES / 4
        repe cmpsd
        je      .wait
.repaint:
        lea     rsi, [sample]
        lea     rdi, [previous]
        mov     ecx, SAMPLE_BYTES / 4
        rep movsd
        mov     byte [has_sample], 1
        call    draw_sample
.wait:
        mov     edi, EVENT_KEY
        mov     esi, 5
        mov     eax, SYS_WAIT_EVENT
        syscall
        test    eax, EVENT_KEY
        jz      .track
        mov     eax, SYS_READ_KEY
        syscall
        cmp     edx, 1
        jne     .track
        xor     edi, edi
        mov     eax, SYS_EXIT
        syscall
        ud2

draw_sample:
        lea     r12, [sample]
        mov     r13d, ZOOM_Y
.row:
        mov     r14d, ZOOM_X
.pixel:
        mov     ecx, [r12]
        canvas_box r14d, r13d, ZOOM - 1, ZOOM - 1, ecx
        add     r12, 4
        add     r14d, ZOOM
        cmp     r14d, ZOOM_X + SAMPLE_W * ZOOM
        jb      .pixel
        add     r13d, ZOOM
        cmp     r13d, ZOOM_Y + SAMPLE_H * ZOOM
        jb      .row
        jmp     present_canvas

heading db 'Screen magnifier', 0
hint    db 'Hold the left mouse button to freeze the sample.', 0
include '../common/canvas.inc'
