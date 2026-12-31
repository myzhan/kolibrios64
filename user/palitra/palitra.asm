; Native port of KolibriOS Palitra v0.8.
use64
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24, start - APP_BASE
        dq 0

WINDOW_CLIENT_WIDTH = 380
WINDOW_CLIENT_HEIGHT = 301
include '../common/window.inc'
include '../common/system.inc'
include '../common/events.inc'
include '../common/screen.inc'

PALETTE_X = 130
PALETTE_Y = 12
QUADRANT_STEP = 100
CELL_STEP = 12
CELL_SIZE = 11
SLIDER_Y = 61
SLIDER_X = 14
SLIDER_STEP = 25
PICK_SIDE = 15
PICK_ROWS = 13
PICK_CELL = 13
PAPER = 0xDDD7CF
INSET = 0xF2EFEC
EDGE = 0x8E897F
FRAME_COLOR = 0x222222

EFFECT_GRADIENT = 0
EFFECT_NOISY = 1
EFFECT_CHECKERS = 2
EFFECT_SILKY = 3

virtual at 0x100600000
frame         rd CLIENT_W * CLIENT_H
tile          rd BACKGROUND_TILE_MAX * BACKGROUND_TILE_MAX
colors        rd 2
scheme        rd 1
drag_channel  rd 1
drag_color    rd 1
right_down    db 1
picking       db 1
effect_error  db 1
recipe        rb 20             ; mode, two eight-digit hex values, NUL
press_token   rq 1
sample_point  rd 1
sample        rd PICK_SIDE * PICK_SIDE
hex_value     rb 9
number        rb 4
bg_settings_base = $
end virtual
include '../common/background-settings.inc'

start:
        cld
        mov     dword [colors + 4], 0xffffff
        mov     dword [drag_channel], -1
        mov     rsi, rdi
        movzx   ebx, byte [rsi]
        test    ebx, ebx
        jz      .window
        inc     rsi
        call    parse_color
        jc      .mode
        mov     [colors], eax
        call    parse_color
        jc      .mode
        mov     [colors + 4], eax
.mode:
        or      bl, 0x20
        cmp     bl, 'h'
        je      .hidden_gradient
        cmp     bl, 'b'
        je      .hidden_noise
        ; The stock save_eskin_ini also emits C and S for checkers and silk.
        cmp     bl, 'c'
        je      .hidden_checkers
        cmp     bl, 's'
        je      .hidden_silk
.window:
        mov     edi, SYSTEM_WINDOW_PLACE
        mov     esi, CLIENT_W or (CLIENT_H shl 16)
        mov     edx, 250 or (190 shl 16)
        mov     r10d, WINDOW_TOPMOST
        mov     eax, SYS_SYSTEM
        syscall
        test    eax, eax
        jnz     .exit
        cmp     bl, 'd'
        jne     .paint
        mov     edi, SYSTEM_WINDOW_TITLE
        lea     rsi, [dialog_title]
        mov     edx, dialog_title_end - dialog_title
        mov     eax, SYS_SYSTEM
        syscall
.paint:
        call    paint_palette
.wait:
        mov     edi, EVENT_MASK
        mov     esi, 3
        mov     eax, SYS_WAIT_EVENT
        syscall
        test    eax, EVENT_KEY
        jz      .pointer
        mov     eax, SYS_READ_KEY
        syscall
        cmp     edx, 1
        jne     .pointer
        cmp     byte [picking], 0
        je      .exit_ok
        mov     byte [picking], 0
        jmp     .paint
.pointer:
        cmp     byte [picking], 0
        jne     .pick_screen
        mov     edi, POLL_CLIENT
        mov     eax, SYS_POLL
        syscall
        test    edx, 3
        jz      .released
        movzx   r12d, ax
        shr     eax, 16
        mov     r13d, eax
        test    edx, POLL_PRESS
        jnz     .left_press
        test    edx, 2
        jz      .left_hold
        cmp     byte [right_down], 0
        jne     .drag
        mov     byte [right_down], 1
        mov     r14d, 1
        jmp     .press
.left_press:
        xor     r14d, r14d
.press:
        mov     dword [drag_channel], -1
        call    select_at_point
        test    eax, eax
        jnz     .paint
        jmp     .wait
.left_hold:
        mov     byte [right_down], 0
.drag:
        cmp     dword [drag_channel], 0
        jl      .wait
        call    update_slider
        test    eax, eax
        jnz     .paint
        jmp     .wait
.released:
        mov     byte [right_down], 0
        mov     dword [drag_channel], -1
        jmp     .wait

.pick_screen:
        ; Drain the client's click latch before inspecting global button edges.
        mov     edi, POLL_CLIENT
        mov     eax, SYS_POLL
        syscall
        mov     edi, SYSTEM_SCREEN_PICK
        lea     rsi, [sample]
        mov     rdx, [press_token]
        mov     r10d, PICK_SIDE
        mov     eax, SYS_SYSTEM
        syscall
        cmp     eax, PICK_SIDE * PICK_SIDE * 4
        jne     .wait
        mov     rax, [press_token]
        mov     [press_token], rdx
        cmp     rax, -1
        je      .pick_moved
        cmp     rax, rdx
        jne     .pick_complete
        cmp     r8d, [sample_point]
        je      .wait
.pick_moved:
        mov     [sample_point], r8d
        jmp     .paint
.pick_complete:
        mov     eax, [sample + (PICK_SIDE * PICK_SIDE / 2) * 4]
        and     eax, 0xffffff
        movzx   ecx, byte [picking]
        lea     rdi, [colors]
        mov     [rdi + rcx*4 - 4], eax
        mov     byte [picking], 0
        jmp     .paint
.hidden_gradient:
        mov     eax, EFFECT_GRADIENT
        jmp     .hidden
.hidden_noise:
        mov     eax, EFFECT_NOISY
        jmp     .hidden
.hidden_checkers:
        mov     eax, EFFECT_CHECKERS
        jmp     .hidden
.hidden_silk:
        mov     eax, EFFECT_SILKY
.hidden:
        call    apply_effect
        jmp     .exit
.exit_ok:
        xor     eax, eax
.exit:
        mov     edi, eax
        mov     eax, SYS_EXIT
        syscall
        ud2

; RSI scans a single optional 1-8 digit hexadecimal argument.
parse_color:
        xor     eax, eax
        xor     ecx, ecx
.skip:
        cmp     byte [rsi], ' '
        jne     .digit
        inc     rsi
        jmp     .skip
.digit:
        movzx   edx, byte [rsi]
        test    edx, edx
        jz      .done
        cmp     edx, ' '
        je      .done
        sub     edx, '0'
        cmp     edx, 9
        jbe     .append
        movzx   edx, byte [rsi]
        or      edx, 0x20
        sub     edx, 'a'
        cmp     edx, 5
        ja      .bad
        add     edx, 10
.append:
        cmp     ecx, 8
        jae     .bad
        shl     eax, 4
        or      eax, edx
        inc     rsi
        inc     ecx
        jmp     .digit
.done:
        test    ecx, ecx
        jz      .bad
        clc
        ret
.bad:
        stc
        ret

; R12D/R13D coordinates and R14D color slot. EAX = repaint flag.
select_at_point:
        lea     eax, [r12 - SLIDER_X]
        cmp     eax, 4 * SLIDER_STEP
        jae     .palette
        lea     ecx, [r13 - SLIDER_Y]
        cmp     ecx, 128
        jae     .swap
        xor     edx, edx
        mov     ecx, SLIDER_STEP
        div     ecx
        cmp     edx, 22
        jae     .none
        mov     [drag_channel], eax
        mov     [drag_color], r14d
        jmp     update_slider
.swap:
        test    r14d, r14d
        jnz     .none
        lea     eax, [r12 - 14]
        cmp     eax, 22
        jae     .none
        lea     eax, [r13 - 16]
        cmp     eax, 23
        jae     .none
        mov     eax, [colors]
        xchg    eax, [colors + 4]
        mov     [colors], eax
        jmp     .changed
.palette:
        lea     eax, [r12 - (PALETTE_X + 1)]
        cmp     eax, 2 * QUADRANT_STEP
        jae     .side
        lea     eax, [r13 - (PALETTE_Y + 1)]
        cmp     eax, 2 * QUADRANT_STEP
        jae     .effects
        call    find_swatch
        jc      .none
        call    swatch_color
        lea     rdi, [colors]
        mov     [rdi + r14*4], eax
        jmp     .changed
.side:
        lea     eax, [r12 - 340]
        cmp     eax, 22
        jae     .none
        lea     eax, [r13 - 13]
        cmp     eax, 22
        jb      .next_scheme
        lea     eax, [r13 - 49]
        cmp     eax, 22
        jae     .none
        ; The same left/right slot choice as the color grid. Confirm the
        ; screen sample with a left press, or cancel either slot with Esc.
        inc     r14d
        mov     [picking], r14b
        mov     qword [press_token], -1
        jmp     .changed
.next_scheme:
        test    r14d, r14d
        jnz     .none
        inc     dword [scheme]
        cmp     dword [scheme], 6
        jb      .changed
        mov     dword [scheme], 0
        jmp     .changed
.effects:
        test    r14d, r14d
        jnz     .none
        lea     eax, [r12 - PALETTE_X]
        cmp     eax, 197
        jae     .none
        xor     edx, edx
        mov     ecx, 101
        div     ecx
        cmp     edx, 95
        jae     .none
        mov     ebx, eax
        lea     eax, [r13 - 234]
        cmp     eax, 54
        jae     .none
        xor     edx, edx
        mov     ecx, 30
        div     ecx
        cmp     edx, 24
        jae     .none
        lea     eax, [rbx + rax*2]
        lea     rsi, [effect_codes]
        mov     dl, [rsi + rax]
        mov     [recipe], dl
        call    apply_effect
        test    eax,eax
        js      .effect_status
        call    save_recipe
.effect_status:
        test    eax, eax
        sets    [effect_error]
.changed:
        mov     eax, 1
        ret
.none:
        xor     eax, eax
        ret

; Translate a swatch location to the original column-major sequence index.
find_swatch:
        lea     eax, [r12 - (PALETTE_X + 1)]
        xor     edx, edx
        mov     ecx, QUADRANT_STEP
        div     ecx
        shl     eax, 6
        mov     r8d, eax
        mov     eax, edx
        call    swatch_axis
        jc      .bad
        lea     r8d, [r8 + rax*8]
        lea     eax, [r13 - (PALETTE_Y + 1)]
        xor     edx, edx
        mov     ecx, QUADRANT_STEP
        div     ecx
        shl     eax, 7
        add     r8d, eax
        mov     eax, edx
        call    swatch_axis
        jc      .bad
        add     eax, r8d
        clc
        ret
.bad:
        stc
        ret

swatch_axis:
        xor     edx, edx
        mov     ecx, CELL_STEP
        div     ecx
        cmp     eax, 8
        jae     .bad
        cmp     edx, CELL_SIZE
        jae     .bad
        clc
        ret
.bad:
        stc
        ret

; EAX = palette index. Return the low 24 bits of the original color sequence.
swatch_color:
        mov     ecx, [scheme]
        imul    ecx, 12
        lea     rdx, [scheme_steps]
        add     rdx, rcx
        mov     ecx, eax
        imul    eax, [rdx]
        mov     esi, ecx
        shr     esi, 3
        imul    esi, [rdx + 4]
        shr     ecx, 6
        imul    ecx, [rdx + 8]
        add     eax, esi
        add     eax, ecx
        not     eax
        and     eax, 0xffffff
        ret

update_slider:
        mov     ecx, [drag_channel]
        lea     rax, [channel_offsets]
        movzx   ecx, byte [rax + rcx]
        mov     eax, SLIDER_Y * 2 + 255
        lea     edx, [r13 + r13]
        sub     eax, edx
        mov     edx, 0
        cmovs   eax, edx
        mov     edx, 255
        cmp     eax, edx
        cmova   eax, edx
        mov     edx, [drag_color]
        lea     rdi, [colors]
        lea     rdi, [rdi + rdx*4]
        cmp     [rdi + rcx], al
        je      .unchanged
        mov     [rdi + rcx], al
        mov     eax, 1
        ret
.unchanged:
        xor     eax, eax
        ret

paint_palette:
        canvas_box 0, 0, CLIENT_W, CLIENT_H, PAPER
        canvas_box 8, 12, 110, 197, EDGE
        canvas_box 9, 13, 108, 195, INSET
        canvas_box 20, 24, 15, 15, FRAME_COLOR
        mov     ecx, [colors + 4]
        canvas_box 21, 25, 13, 13, ecx
        canvas_box 15, 20, 15, 15, FRAME_COLOR
        mov     ecx, [colors]
        canvas_box 16, 21, 13, 13, ecx
        canvas_box 38, 20, 72, 19, FRAME_COLOR
        canvas_box 39, 21, 70, 17, 0xffffff
        call    format_hex
        canvas_text 42, 22, 0, hex_value
        call    draw_sliders
        cmp     byte [picking], 0
        jne     .screen
        call    draw_grid
        jmp     .buttons
.screen:
        call    draw_screen_sample
        cmp     byte [picking], 2
        je      .second
        canvas_text 342, 78, 0, primary_text
        jmp     .buttons
.second:
        canvas_text 342, 78, 0, secondary_text
.buttons:
        canvas_box 340, 13, 22, 22, EDGE
        canvas_box 341, 14, 20, 20, INSET
        canvas_text 343, 16, 0, next_text
        canvas_box 340, 49, 22, 22, EDGE
        canvas_box 341, 50, 20, 20, INSET
        canvas_text 343, 52, 0, picker_text
        canvas_box 8, 221, 362, 1, EDGE
        canvas_text 8, 239, 0, background_text
        canvas_box 130, 234, 95, 24, EDGE
        canvas_box 131, 235, 93, 22, INSET
        canvas_text 146, 238, 0, gradient_text
        canvas_box 231, 234, 95, 24, EDGE
        canvas_box 232, 235, 93, 22, INSET
        canvas_text 257, 238, 0, noise_text
        canvas_box 130, 264, 95, 24, EDGE
        canvas_box 131, 265, 93, 22, INSET
        canvas_text 146, 268, 0, checker_text
        canvas_box 231, 264, 95, 24, EDGE
        canvas_box 232, 265, 93, 22, INSET
        canvas_text 257, 268, 0, silk_text
        cmp     byte [effect_error], 0
        je      .present
        canvas_text 8, 267, 0x922222, error_text
.present:
        jmp     present_canvas

draw_sliders:
        xor     r12d, r12d
        mov     r13d, SLIDER_X
.channel:
        lea     rax, [channel_offsets]
        movzx   ecx, byte [rax + r12]
        lea     rax, [colors]
        movzx   r14d, byte [rax + rcx]
        lea     rax, [track_colors]
        mov     ecx, [rax + r12*4]
        lea     edi, [r13 + 8]
        canvas_box edi, SLIDER_Y, 6, 129, FRAME_COLOR
        lea     rax, [track_colors]
        mov     ecx, [rax + r12*4]
        lea     edi, [r13 + 9]
        canvas_box edi, SLIDER_Y + 1, 4, 127, ecx
        mov     r15d, r14d
        shr     r15d, 1
        neg     r15d
        add     r15d, SLIDER_Y + 124
        lea     edi, [r13 + 3]
        canvas_box edi, r15d, 16, 7, FRAME_COLOR
        lea     edi, [r13 + 4]
        lea     esi, [r15 + 1]
        canvas_box edi, esi, 14, 5, 0xe1e1e1
        lea     rcx, [channel_names]
        lea     rcx, [rcx + r12*2]
        lea     edi, [r13 + 8]
        mov     esi, 44
        xor     edx, edx
        call    draw_text
        mov     eax, r14d
        lea     rdi, [number]
        call    format_decimal
        lea     edi, [r13 + 2]
        canvas_text edi, 191, 0, number
        add     r13d, SLIDER_STEP
        inc     r12d
        cmp     r12d, 4
        jb      .channel
        ret

draw_grid:
        canvas_box PALETTE_X, PALETTE_Y, 97, 97, FRAME_COLOR
        canvas_box PALETTE_X + QUADRANT_STEP, PALETTE_Y, 97, 97, FRAME_COLOR
        canvas_box PALETTE_X, PALETTE_Y + QUADRANT_STEP, 97, 97, FRAME_COLOR
        canvas_box PALETTE_X + QUADRANT_STEP, PALETTE_Y + QUADRANT_STEP, 97, 97, FRAME_COLOR
        xor     r12d, r12d
.quadrant:
        mov     r13d, PALETTE_X + 1
        test    r12b, 1
        jz      .first_col
        add     r13d, QUADRANT_STEP
.first_col:
        xor     ebx, ebx
.column:
        mov     r14d, PALETTE_Y + 1
        test    r12b, 2
        jz      .first_row
        add     r14d, QUADRANT_STEP
.first_row:
        mov     ebp, 8
.row:
        mov     eax, r12d
        shl     eax, 6
        lea     eax, [rax + rbx*8 + 8]
        sub     eax, ebp
        call    swatch_color
        canvas_box r13d, r14d, CELL_SIZE, CELL_SIZE, eax
        add     r14d, CELL_STEP
        dec     ebp
        jnz     .row
        add     r13d, CELL_STEP
        inc     ebx
        cmp     ebx, 8
        jb      .column
        inc     r12d
        cmp     r12d, 4
        jb      .quadrant
        ret

draw_screen_sample:
        lea     rbx, [sample]
        mov     r12d, PICK_SIDE
        mov     r14d, PALETTE_Y + 14
.row:
        mov     r13d, PALETTE_X
.pixel:
        mov     r15d, [rbx + r12*4]
        cmp     r12d, PICK_SIDE * PICK_SIDE / 2
        je      .center
        canvas_box r13d, r14d, PICK_CELL, PICK_CELL, r15d
        jmp     .next
.center:
        canvas_box r13d, r14d, PICK_CELL, PICK_CELL, 0xff0000
        lea     edi, [r13 + 1]
        lea     esi, [r14 + 1]
        canvas_box edi, esi, PICK_CELL - 2, PICK_CELL - 2, r15d
.next:
        inc     r12d
        add     r13d, PICK_CELL
        cmp     r13d, PALETTE_X + PICK_SIDE * PICK_CELL
        jb      .pixel
        add     r14d, PICK_CELL
        cmp     r14d, PALETTE_Y + 14 + PICK_ROWS * PICK_CELL
        jb      .row
        ret

format_hex:
        mov     eax, [colors]
        cmp     byte [picking], 0
        je      .field
        mov     eax, [sample + (PICK_SIDE * PICK_SIDE / 2) * 4]
        and     eax, 0xffffff
.field:
        lea     rdi, [hex_value + 7]
write_hex:
        lea     r8, [hex_digits]
        mov     ecx, 8
.digit:
        mov     edx, eax
        and     edx, 15
        mov     dl, [r8 + rdx]
        mov     [rdi], dl
        dec     rdi
        shr     eax, 4
        loop    .digit
        ret

scheme_steps:
        dd 0x40, 0x4000, 0x600000
        dd 0x20, 0x2000, 0x400000
        dd 0x010101, 0, 0
        dd 0x000101, 0, 0
        dd 0x010001, 0, 0
        dd 0x010100, 0, 0
track_colors    dd 0xfa0919, 0x0add18, 0x3366ff, 0xb9b9b9
channel_offsets db 2, 1, 0, 3
channel_names   db 'R', 0, 'G', 0, 'B', 0, 'A', 0
hex_digits      db '0123456789ABCDEF'
next_text       db '>>', 0
picker_text     db 'P', 0
primary_text    db 'P1', 0
secondary_text  db 'P2', 0
background_text db 'Background', 0
gradient_text   db 'Gradient', 0
noise_text      db 'Noisy', 0
checker_text    db 'Checkers', 0
silk_text       db 'Silky', 0
error_text      db 'Fill/save failed', 0
dialog_title    db 'Hidden'
dialog_title_end:

include 'effects.inc'
include '../common/canvas.inc'
