; Native Color Reference utility.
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

COLUMNS = 9
ROWS = 8
GRID_X = 32
GRID_Y = 40
CELL_W = 64
CELL_H = 25
GAP = 3

virtual at 0x100600000
frame           rd CLIENT_W * CLIENT_H
picks           rd 2
help_visible    rb 1
hex_text        rb 8
end virtual

start:
        cld
        set_native_caption caption
        mov     dword [picks], 30
        mov     dword [picks + 4], 1
.paint:
        call    paint
.wait:
        mov     edi, EVENT_MASK or EVENT_AUX_POINTER
        mov     rsi, EVENT_FOREVER
        mov     eax, SYS_WAIT_EVENT
        syscall
        test    eax, EVENT_KEY
        jz      .pointer
        mov     eax, SYS_READ_KEY
        syscall
        cmp     edx, 1
        je      .exit
        cmp     edx, 0x23
        jne     .wait
        xor     byte [help_visible], 1
        jmp     .paint
.pointer:
        mov     edi, POLL_CLIENT
        mov     eax, SYS_POLL
        syscall
        xor     ebx, ebx
        test    edx, POLL_PRESS
        jnz     .pick
        test    edx, POLL_RIGHT_PRESS
        jz      .wait
        mov     ebx, 4
.pick:
        cmp     byte [help_visible], 0
        jne     .wait
        movzx   ecx, ax
        shr     eax, 16
        sub     ecx, GRID_X
        sub     eax, GRID_Y
        cmp     ecx, COLUMNS * CELL_W
        jae     .wait
        cmp     eax, ROWS * CELL_H
        jae     .wait
        xor     edx, edx
        mov     esi, CELL_H
        div     esi
        cmp     edx, CELL_H - GAP
        jae     .wait
        imul    esi, eax, COLUMNS
        mov     eax, ecx
        mov     ecx, CELL_W
        xor     edx, edx
        div     ecx
        cmp     edx, CELL_W - GAP
        jae     .wait
        add     eax, esi
        lea     rdi, [picks]
        mov     [rdi + rbx], eax
        jmp     .paint
.exit:
        xor     edi, edi
        mov     eax, SYS_EXIT
        syscall
        ud2

paint:
        call    clear_canvas
        canvas_text 32, 12, COLOR_TITLE, caption
        canvas_text 480, 12, COLOR_MUTED, help_hint
        cmp     byte [help_visible], 0
        jne     .help
        xor     ebx, ebx
        mov     r12d, GRID_Y
.row:
        mov     r13d, GRID_X
.cell:
        mov     edi, r13d
        mov     esi, r12d
        mov     edx, CELL_W - GAP
        mov     r8d, CELL_H - GAP
        lea     rax, [palette]
        mov     ecx, [rax + rbx * 4]
        call    fill_box
        inc     ebx
        add     r13d, CELL_W
        cmp     r13d, GRID_X + COLUMNS * CELL_W
        jb      .cell
        add     r12d, CELL_H
        cmp     ebx, ROWS * COLUMNS
        jb      .row
        mov     ebx, [picks]
        mov     r12d, 252
        canvas_text 32, r12d, COLOR_MUTED, left_pick
        call    paint_pick
        mov     ebx, [picks + 4]
        mov     r12d, 280
        canvas_text 32, r12d, COLOR_MUTED, right_pick
        call    paint_pick
        jmp     present_canvas
.help:
        canvas_text 32, 65, COLOR_TEXT, help_left
        canvas_text 32, 93, COLOR_TEXT, help_right
        canvas_text 32, 132, COLOR_MUTED, help_return
        jmp     present_canvas

paint_pick:
        lea     rax, [palette]
        mov     ecx, [rax + rbx * 4]
        mov     edi, 120
        mov     esi, r12d
        mov     edx, 22
        mov     r8d, 18
        call    fill_box
        mov     byte [hex_text], '#'
        lea     rax, [palette]
        mov     eax, [rax + rbx * 4]
        shl     eax, 8
        mov     r13d, eax
        lea     rdi, [hex_text + 1]
        mov     ecx, 6
        lea     rdx, [digits]
.rgb:
        rol     r13d, 4
        mov     eax, r13d
        and     eax, 15
        mov     al, [rdx + rax]
        stosb
        loop    .rgb
        mov     byte [rdi], 0
        canvas_text 158, r12d, COLOR_TEXT, hex_text
        mov     edi, 250
        mov     esi, r12d
        mov     edx, COLOR_TEXT
        lea     rcx, [color_names]
        mov     rcx, [rcx + rbx * 8]
        jmp     draw_text

caption     db 'Color Reference'
.end:
            db 0
help_hint   db 'H Help  Esc Close', 0
left_pick   db 'Left pick', 0
right_pick  db 'Right pick', 0
help_left   db 'Left-click a swatch to set the first color.', 0
help_right  db 'Right-click a swatch to compare it with the first.', 0
help_return db 'Press H to return to the palette.', 0
digits      db '0123456789ABCDEF'

include 'palette.inc'
include '../common/canvas.inc'
