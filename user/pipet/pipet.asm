; Native port of Pipet by Leency and Burer.
use64
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24, start - APP_BASE
        dq 0

WINDOW_CLIENT_WIDTH = 221
WINDOW_CLIENT_HEIGHT = 112
include '../common/window.inc'
include '../common/events.inc'
include '../common/system.inc'
include '../common/screen.inc'
include '../common/clipboard.inc'

SIDE = 7
CELL = 12
GRID_X = 118
GRID_Y = 14
CENTER = SIDE * SIDE / 2
PANEL = 0xDDD7CF
BORDER = 0x8E897F
WHITE = 0xFFFFFF

virtual at 0x100600000
frame        rd CLIENT_W * CLIENT_H
pixels       rd SIDE * SIDE
sample       rd SIDE * SIDE
press_token  rq 1
copy_until   rq 1
selected     rd 1
tracking     db 1
copied       db 1
hex_text     rb 7
rgb_text     rb 12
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
.arm:
        mov     dword [selected], CENTER
        mov     qword [press_token], -1
        mov     byte [tracking], 1
        mov     byte [copied], 0
        call    paint
.sample:
        cmp     byte [tracking], 0
        je      .wait
        mov     edi, SYSTEM_SCREEN_PICK
        lea     rsi, [sample]
        mov     rdx, [press_token]
        mov     r10d, SIDE
        mov     eax, SYS_SYSTEM
        syscall
        cmp     eax, SIDE * SIDE * 4
        jne     .wait
        mov     rax, [press_token]
        mov     [press_token], rdx
        cmp     rax, -1
        je      .compare
        cmp     rax, rdx
        je      .compare
        mov     byte [tracking], 0
        jmp     .repaint_sample
.compare:
        lea     rsi, [sample]
        lea     rdi, [pixels]
        mov     ecx, SIDE * SIDE
        repe cmpsd
        je      .wait
.repaint_sample:
        lea     rsi, [sample]
        lea     rdi, [pixels]
        mov     ecx, SIDE * SIDE
        rep movsd
        call    paint
.wait:
        mov     edi, EVENT_MASK
        mov     rsi, EVENT_FOREVER
        cmp     byte [tracking], 0
        jne     .timed
        cmp     byte [copied], 0
        je      .wait_event
.timed:
        mov     esi, 2
.wait_event:
        mov     eax, SYS_WAIT_EVENT
        syscall
        mov     r15, rdx
        test    eax, EVENT_POINTER
        jnz     .click
        test    eax, EVENT_KEY
        jnz     .key
        cmp     byte [copied], 0
        je      .sample
        cmp     rdx, [copy_until]
        jb      .sample
        mov     byte [copied], 0
        call    paint
        jmp     .sample
.key:
        mov     eax, SYS_READ_KEY
        syscall
        cmp     edx, 1
        je      .exit
        cmp     edx, 0x19              ; P
        je      .arm
        cmp     edx, 0x2e              ; C
        je      .hex
        cmp     edx, 0x13              ; R
        je      .rgb
        jmp     .sample
.click:
        mov     edi, POLL_CLIENT
        mov     eax, SYS_POLL
        syscall
        test    edx, POLL_PRESS
        jz      .sample
        movzx   ebx, ax
        shr     eax, 16
        lea     ecx, [rax - GRID_Y]
        cmp     ecx, SIDE * CELL
        jae     .controls
        lea     ecx, [rbx - GRID_X]
        cmp     ecx, SIDE * CELL
        jae     .controls
        sub     eax, GRID_Y
        xor     edx, edx
        mov     ecx, CELL
        div     ecx
        imul    r12d, eax, SIDE
        lea     eax, [rbx - GRID_X]
        xor     edx, edx
        div     ecx
        add     eax, r12d
        mov     [selected], eax
        mov     byte [tracking], 0
        mov     byte [copied], 0
        call    paint
        jmp     .wait
.controls:
        sub     ebx, 8
        cmp     ebx, 100
        jae     .sample
        lea     ecx, [rax - 12]
        cmp     ecx, 24
        jae     .copy_buttons
        cmp     ebx, 24
        jb      .arm
        jmp     .sample
.copy_buttons:
        lea     ecx, [rax - 44]
        cmp     ecx, 24
        jb      .hex
        sub     eax, 76
        cmp     eax, 24
        jb      .rgb
        jmp     .sample
.hex:
        mov     ebx, 1
        lea     rsi, [hex_text]
        mov     edx, 6
        jmp     .copy
.rgb:
        mov     ebx, 2
        lea     rsi, [rgb_text]
        mov     edx, 11
.copy:
        mov     edi, SYSTEM_CLIP_PUSH
        mov     r10d, CLIPBOARD_TEXT
        mov     eax, SYS_SYSTEM
        syscall
        test    rax, rax
        js      .sample
        mov     [copied], bl
        lea     rax, [r15 + 50]
        mov     [copy_until], rax
        call    paint
        jmp     .sample
.exit:
        xor     edi, edi
        mov     eax, SYS_EXIT
        syscall
        ud2

paint:
        canvas_box 0, 0, CLIENT_W, CLIENT_H, PANEL
        canvas_box 8, 12, 24, 24, BORDER
        canvas_box 9, 13, 22, 22, WHITE
        cmp     byte [tracking], 0
        je      .icon
        canvas_box 9, 13, 22, 22, 0xC1DDFF
.icon:
        lea     rsi, [pipet_icon]
        lea     rdi, [frame + 15 * STRIDE + 11 * 4]
        mov     r8d, 18
.icon_row:
        mov     ecx, 18
.icon_pixel:
        lodsd
        test    eax, 0xff000000
        jnz     .icon_skip
        mov     [rdi], eax
.icon_skip:
        add     rdi, 4
        loop    .icon_pixel
        add     rdi, STRIDE - 18 * 4
        dec     r8d
        jnz     .icon_row
        canvas_box 40, 12, 68, 24, BORDER
        canvas_box 8, 44, 100, 24, BORDER
        canvas_box 9, 45, 98, 22, WHITE
        canvas_box 8, 76, 100, 24, BORDER
        canvas_box 9, 77, 98, 22, WHITE
        canvas_box 116, 12, 88, 88, BORDER
        lea     rbx, [pixels]
        xor     r12d, r12d
        mov     r14d, GRID_Y
.grid_row:
        mov     r13d, GRID_X
.grid_pixel:
        mov     r15d, [rbx + r12*4]
        cmp     r12d, [selected]
        je      .marked
        canvas_box r13d, r14d, CELL, CELL, r15d
        jmp     .next_pixel
.marked:
        canvas_box r13d, r14d, CELL, CELL, 0xFF0000
        lea     edi, [r13 + 2]
        lea     esi, [r14 + 2]
        canvas_box edi, esi, CELL - 4, CELL - 4, r15d
.next_pixel:
        inc     r12d
        add     r13d, CELL
        cmp     r13d, GRID_X + SIDE * CELL
        jb      .grid_pixel
        add     r14d, CELL
        cmp     r14d, GRID_Y + SIDE * CELL
        jb      .grid_row
        mov     eax, [selected]
        mov     r12d, [rbx + rax*4]
        canvas_box 42, 14, 64, 20, r12d
        call    format_color
        cmp     byte [copied], 1
        je      .hex_copied
        canvas_text 34, 48, 0, hex_text
        jmp     .rgb_line
.hex_copied:
        canvas_text 34, 48, 0, copied_text
.rgb_line:
        cmp     byte [copied], 2
        je      .rgb_copied
        canvas_text 14, 80, 0, rgb_text
        jmp     present_canvas
.rgb_copied:
        canvas_text 34, 80, 0, copied_text
        jmp     present_canvas

; R12D = 0x00RRGGBB. Produce the original six hex and three padded fields.
format_color:
        mov     eax, r12d
        lea     rdi, [hex_text + 5]
        lea     r8, [hex_digits]
        mov     ecx, 6
.hex_digit:
        mov     edx, eax
        and     edx, 15
        mov     dl, [r8 + rdx]
        mov     [rdi], dl
        dec     rdi
        shr     eax, 4
        loop    .hex_digit
        mov     r8d, r12d
        lea     rdi, [rgb_text + 10]
        mov     r9d, 3
        mov     r10d, 10
.component:
        movzx   eax, r8b
        mov     ecx, 3
.decimal_digit:
        xor     edx, edx
        div     r10d
        add     dl, '0'
        mov     [rdi], dl
        dec     rdi
        loop    .decimal_digit
        dec     r9d
        jz      .done
        mov     byte [rdi], ','
        dec     rdi
        shr     r8d, 8
        jmp     .component
.done:
        ret

hex_digits  db '0123456789ABCDEF'
copied_text db 'Copied', 0
pipet_icon  file '../../kernel/desktop/assets/classic-menu.bgrx':39 * 18 * 18 * 4, 18 * 18 * 4
include '../common/canvas.inc'
