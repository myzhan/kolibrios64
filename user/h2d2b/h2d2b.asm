; Native port of h2d2b by Alexei Ershov, IgorA and Leency.
use64
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24, start - APP_BASE
        dq 0

include '../common/window.inc'
include '../common/events.inc'
include '../common/system.inc'
include '../common/clipboard.inc'
include '../common/screen.inc'
include '../common/pointer-config.inc'

INPUT_MAX = 66                   ; sign + 64 binary digits + suffix
INPUT_X = 32
INPUT_Y = 174
DOUBLE_CLICK_SLOP = 4
SHIFT_MASK = 3
CTRL_MASK = 12
BUTTON_X = 24
BUTTON_Y = 212
BUTTON_STEP = 120
BUTTON_W = 106
BUTTON_H = 28

virtual at 0x100600000
frame           rd CLIENT_W * CLIENT_H
number          rq 1
last_click_tick rq 1
last_click_xy   rd 1
input_length    rd 1
cursor          rd 1
selection       rd 1
modifiers       dd 0
dragging        rb 1
overwrite       rb 1
typed_byte      rb 1
paste_buffer    rb INPUT_MAX
invalid_input   db 1
input_text      rb INPUT_MAX + 1
bin_text        rb 65
unsigned_text   rb 21
signed_text     rb 22
hex_text        rb 17
end virtual

start:
        cld
.paint:
        call    paint_converter
.wait:
        mov     edi, EVENT_MASK or EVENT_FOCUS_LOST
        mov     rsi, EVENT_FOREVER
        cmp     byte [dragging], 0
        je      .sleep
        ; The pointer may be released without another motion event.
        or      edi, EVENT_POINTER_MOVE
        mov     esi, 1
.sleep:
        mov     eax, SYS_WAIT_EVENT
        syscall
        test    eax, EVENT_FOCUS_LOST
        jz      .focused
        mov     dword [modifiers], 0
        mov     byte [dragging], 0
        mov     dword [last_click_xy], 0
.focused:
        test    eax, EVENT_KEY
        jnz     .key
        test    eax, EVENT_POINTER
        jz      .drag
        mov     edi, POLL_CLIENT
        mov     eax, SYS_POLL
        syscall
        test    edx, POLL_PRESS
        jz      .wait
        mov     byte [dragging], 0
        mov     ebx, [last_click_xy]
        mov     dword [last_click_xy], 0
        mov     ebp, eax
        movzx   ecx, ax
        shr     eax, 16
        cmp     eax, INPUT_Y - 8
        jb      .wait
        cmp     eax, INPUT_Y + 24
        jb      .edit_click
        sub     eax, BUTTON_Y
        cmp     eax, BUTTON_H
        jae     .wait
        sub     ecx, BUTTON_X
        cmp     ecx, 5 * BUTTON_STEP
        jae     .wait
        mov     eax, ecx
        xor     edx, edx
        mov     ecx, BUTTON_STEP
        div     ecx
        cmp     edx, BUTTON_W
        jae     .wait
        cmp     eax, 3
        jb      .shift
        je      .convert
        jmp     .clear
.edit_click:
        cmp     ecx, INPUT_X - 8
        jb      .wait
        cmp     ecx, INPUT_X - 8 + 592
        jae     .wait
        mov     byte [dragging], 1
        test    dword [modifiers], SHIFT_MASK
        jnz     .anchor
        ; Use the queued press position and tick, even if the user has
        ; released the button before the event reaches this window.
        mov     r9, r8
        sub     r9, [last_click_tick]
        mov     [last_click_tick], r8
        mov     [last_click_xy], ebp
        movzx   edx, bx
        sub     edx, ecx
        add     edx, DOUBLE_CLICK_SLOP
        cmp     edx, DOUBLE_CLICK_SLOP * 2
        ja      .anchor
        shr     ebx, 16
        sub     ebx, eax
        add     ebx, DOUBLE_CLICK_SLOP
        cmp     ebx, DOUBLE_CLICK_SLOP * 2
        ja      .anchor
        mov     edi, SYSTEM_POINTER_CONFIG
        mov     esi, POINTER_DOUBLE_CLICK
        mov     rdx, -1
        mov     eax, SYS_SYSTEM
        syscall
        movzx   ecx, bp
        cmp     r9, rax
        ja      .anchor
        mov     dword [last_click_xy], 0
        mov     byte [dragging], 0
        jmp     .select_all
.anchor:
        call    .mouse_index
        jmp     .position
.drag:
        cmp     byte [dragging], 0
        je      .wait
        ; Signed coordinates remain available past the client edges. Map
        ; the displayed client back to canvas pixels in a maximized window.
        mov     edi, SYSTEM_POINTER_CLIENT
        mov     eax, SYS_SYSTEM
        syscall
        test    rax, rax
        js      .release
        test    edx, 1
        jz      .release
        sar     eax, 16
        imul    eax, CLIENT_W
        cdq
        movzx   ecx, r8w
        idiv    ecx
        mov     ecx, eax
        call    .mouse_index
        cmp     eax, [cursor]
        je      .wait
        mov     dword [last_click_xy], 0
        jmp     .move_cursor
.release:
        mov     byte [dragging], 0
        jmp     .wait
.mouse_index:
        lea     eax, [rcx - INPUT_X + 4]
        cmp     ecx, INPUT_X - 4
        jge     .clamp
        xor     eax, eax
.clamp:
        shr     eax, 3
        cmp     eax, [input_length]
        cmova   eax, [input_length]
        ret
.key:
        mov     eax, SYS_READ_KEY
        syscall
        mov     ecx, edx
        and     ecx, 0x17f
        cmp     ecx, 0x2a
        je      .left_shift
        cmp     ecx, 0x36
        je      .right_shift
        cmp     ecx, 0x1d
        je      .left_ctrl
        cmp     ecx, 0x11d
        je      .right_ctrl
        test    edx, 0x80
        jnz     .wait
        mov     dword [last_click_xy], 0
        mov     byte [dragging], 0
        cmp     edx, 1
        je      .exit
        test    dword [modifiers], CTRL_MASK
        jnz     .shortcut
        cmp     edx, 0x1c               ; Enter
        je      .convert
        cmp     edx, 0x11c              ; keypad Enter
        je      .convert
        cmp     edx, 0x147
        je      .home
        cmp     edx, 0x14f
        je      .end
        cmp     edx, 0x14b
        je      .left
        cmp     edx, 0x14d
        je      .right
        cmp     edx, 0x153
        je      .delete
        cmp     edx, 0x152
        je      .insert
        cmp     edx, 0x0e
        je      .backspace
        call    match_input_byte
        jc      .wait
        mov     [typed_byte], al
        cmp     byte [overwrite], 0
        je      .write
        mov     eax, [cursor]
        cmp     eax, [selection]
        jne     .write
        cmp     eax, [input_length]
        jae     .write
        inc     dword [selection]
.write:
        lea     rsi, [typed_byte]
        mov     edi, 1
        call    replace_selection
        jmp     .paint
.insert:
        xor     byte [overwrite], 1
        jmp     .paint
.left_shift:
        mov     ecx, 0
        jmp     .modifier
.right_shift:
        mov     ecx, 1
        jmp     .modifier
.left_ctrl:
        mov     ecx, 2
        jmp     .modifier
.right_ctrl:
        mov     ecx, 3
.modifier:
        test    edx, 0x80
        jnz     .modifier_up
        bts     [modifiers], ecx
        jmp     .wait
.modifier_up:
        btr     [modifiers], ecx
        jmp     .wait
.shortcut:
        cmp     edx, 0x1e               ; Ctrl+A
        je      .select_all
        cmp     edx, 0x2f               ; Ctrl+V
        je      .paste
        cmp     edx, 0x2e               ; Ctrl+C
        je      .copy
        cmp     edx, 0x2d               ; Ctrl+X
        jne     .wait
.copy:
        mov     ebx, edx
        call    selection_range
        sub     edx, ecx
        jz      .wait
        lea     rsi, [input_text]
        add     rsi, rcx
        mov     edi, SYSTEM_CLIP_PUSH
        mov     r10d, CLIPBOARD_TEXT
        mov     eax, SYS_SYSTEM
        syscall
        test    eax, eax
        jnz     .wait
        cmp     ebx, 0x2d
        jne     .wait
        jmp     .erase
.paste:
        mov     edi, SYSTEM_CLIP_COUNT
        mov     eax, SYS_SYSTEM
        syscall
        test    eax, eax
        jle     .wait
        lea     esi, [rax - 1]
        lea     rdx, [paste_buffer]
        mov     r10d, INPUT_MAX
        mov     edi, SYSTEM_CLIP_READ
        mov     eax, SYS_SYSTEM
        syscall
        test    eax, eax
        jle     .wait
        cmp     edx, CLIPBOARD_TEXT
        jne     .wait
        mov     edi, eax
        xor     ecx, ecx
        lea     rsi, [paste_buffer]
.validate:
        mov     al, [rsi + rcx]
        call    match_input_byte
        jc      .wait
        mov     [rsi + rcx], al
        inc     ecx
        cmp     ecx, edi
        jb      .validate
        call    replace_selection
        jmp     .paint
.select_all:
        mov     dword [selection], 0
        mov     eax, [input_length]
        jmp     .move_cursor
.home:
        xor     eax, eax
        jmp     .position
.end:
        mov     eax, [input_length]
        jmp     .position
.left:
        mov     eax, [cursor]
        test    eax, eax
        jz      .position
        dec     eax
        jmp     .position
.right:
        mov     eax, [cursor]
        cmp     eax, [input_length]
        jae     .position
        inc     eax
.position:
        test    dword [modifiers], SHIFT_MASK
        jnz     .move_cursor
        mov     [selection], eax
.move_cursor:
        mov     [cursor], eax
        jmp     .paint
.backspace:
        mov     eax, [cursor]
        cmp     eax, [selection]
        jne     .erase
        test    eax, eax
        jz      .wait
        dec     dword [cursor]
        jmp     .erase
.delete:
        mov     eax, [cursor]
        cmp     eax, [selection]
        jne     .erase
        cmp     eax, [input_length]
        jae     .wait
        inc     dword [selection]
        jmp     .erase
.clear:
        mov     dword [selection], 0
        mov     eax, [input_length]
        mov     [cursor], eax
.erase:
        xor     edi, edi
        call    replace_selection
        jmp     .paint
.convert:
        call    parse_number
        setc    [invalid_input]
        jc      .paint
        mov     [number], rax
        jmp     .paint
.shift:
        mov     rcx, [number]
        cmp     eax, 1
        jb      .shift_left
        je      .shift_right
        sar     rcx, 1
        jmp     .shifted
.shift_left:
        shl     rcx, 1
        jmp     .shifted
.shift_right:
        shr     rcx, 1
.shifted:
        mov     [number], rcx
        mov     byte [invalid_input], 0
        jmp     .paint
.exit:
        xor     edi, edi
        mov     eax, SYS_EXIT
        syscall
        ud2

; Normalize a character accepted by the edit box. CF marks other bytes.
match_input_byte:
        cmp     al, '-'
        je      .valid
        cmp     al, '+'
        je      .valid
        cmp     al, '0'
        jb      .invalid
        cmp     al, '9'
        jbe     .valid
        and     al, 0xDF
        cmp     al, 'A'
        jb      .invalid
        cmp     al, 'F'
        jbe     .valid
        cmp     al, 'H'
        jne     .invalid
.valid:
        clc
        ret
.invalid:
        stc
        ret

; ECX/EDX delimit the selected range, independently of drag direction.
selection_range:
        mov     ecx, [cursor]
        mov     edx, [selection]
        mov     eax, ecx
        cmp     ecx, edx
        cmova   ecx, edx
        cmova   edx, eax
        ret

; RSI replacement, EDI length. Keep the complete input if it will not fit.
replace_selection:
        call    selection_range
        mov     r8d, ecx
        lea     r9d, [rcx + rdi]
        mov     r10d, [input_length]
        mov     eax, r10d
        sub     eax, edx
        add     eax, r9d
        cmp     eax, INPUT_MAX
        ja      .out
        mov     [input_length], eax
        mov     [cursor], r9d
        mov     [selection], r9d
        mov     byte [invalid_input], 0
        mov     r11d, edi
        lea     rdi, [input_text]
        cmp     r9d, edx
        je      .replacement
        jb      .shrink
.grow:
        mov     cl, [rdi + r10]
        mov     [rdi + rax], cl
        cmp     r10d, edx
        je      .replacement
        dec     eax
        dec     r10d
        jmp     .grow
.shrink:
        mov     al, [rdi + rdx]
        mov     [rdi + r9], al
        inc     edx
        inc     r9d
        cmp     edx, r10d
        jbe     .shrink
.replacement:
        mov     ecx, r11d
        add     rdi, r8
        rep     movsb
.out:
        ret

; Read an optional sign and B/D/H suffix. CF marks malformed or overflowing input.
parse_number:
        lea     rsi, [input_text]
        mov     ecx, [input_length]
        test    ecx, ecx
        jz      .invalid
        xor     r8d, r8d
        cmp     byte [rsi], '-'
        sete    r8b
        je      .consume_sign
        cmp     byte [rsi], '+'
        jne     .base
.consume_sign:
        inc     rsi
        dec     ecx
        jz      .invalid
.base:
        mov     edi, 10
        mov     dl, [rsi + rcx - 1]
        cmp     dl, 'D'
        je      .suffix
        mov     edi, 16
        cmp     dl, 'H'
        je      .suffix
        mov     edi, 2
        cmp     dl, 'B'
        je      .suffix
        mov     edi, 10
        jmp     .digits
.suffix:
        dec     ecx
        jz      .invalid
.digits:
        xor     eax, eax
.next:
        movzx   r9d, byte [rsi]
        sub     r9d, '0'
        cmp     r9d, 9
        jbe     .bounded
        ; ASCII punctuation between 9 and A is invalid.
        cmp     r9d, 'A' - '0'
        jb      .invalid
        sub     r9d, 'A' - '0' - 10
.bounded:
        cmp     r9d, edi
        jae     .invalid
        mul     rdi
        jc      .invalid
        add     rax, r9
        jc      .invalid
        inc     rsi
        dec     ecx
        jnz     .next
        test    r8d, r8d
        jz      .valid
        mov     rdx, 0x8000000000000000
        cmp     rax, rdx
        ja      .invalid
        neg     rax
.valid:
        clc
        ret
.invalid:
        stc
        ret

paint_converter:
        mov     rax, [number]
        lea     rdi, [unsigned_text]
        call    format_decimal
        mov     rax, [number]
        lea     rdi, [signed_text]
        test    rax, rax
        jns     .magnitude
        mov     byte [rdi], '-'
        inc     rdi
        neg     rax
.magnitude:
        call    format_decimal
        mov     rax, [number]
        lea     rdi, [bin_text]
        mov     ecx, 64
        mov     edx, 1
        call    format_bits
        mov     rax, [number]
        lea     rdi, [hex_text]
        mov     ecx, 16
        mov     edx, 4
        call    format_bits
        call    clear_canvas
        canvas_text 24, 18, COLOR_TITLE, label_title
        canvas_text 24, 54, COLOR_MUTED, label_binary
        canvas_text 96, 54, COLOR_TEXT, bin_text
        canvas_text 24, 78, COLOR_MUTED, label_unsigned
        canvas_text 96, 78, COLOR_TEXT, unsigned_text
        canvas_text 24, 102, COLOR_MUTED, label_signed
        canvas_text 96, 102, COLOR_TEXT, signed_text
        canvas_text 24, 126, COLOR_MUTED, label_hex
        canvas_text 96, 126, COLOR_TEXT, hex_text
        canvas_box 24, INPUT_Y - 8, 592, 32, COLOR_PANEL
        call    selection_range
        sub     edx, ecx
        jz      .caret
        lea     eax, [rcx * 8 + INPUT_X]
        shl     edx, 3
        canvas_box eax, INPUT_Y, edx, 16, COLOR_SELECTED
.caret:
        canvas_text INPUT_X, INPUT_Y, COLOR_TEXT, input_text
        mov     eax, [cursor]
        lea     eax, [rax * 8 + INPUT_X]
        canvas_box eax, INPUT_Y + 16, 7, 2, COLOR_TITLE
        cmp     byte [overwrite], 0
        je      .normal
        canvas_text 584, INPUT_Y, COLOR_TITLE, label_overwrite
.normal:
        xor     ebx, ebx
.buttons:
        imul    r12d, ebx, BUTTON_STEP
        add     r12d, BUTTON_X
        canvas_box r12d, BUTTON_Y, BUTTON_W, BUTTON_H, COLOR_SELECTED
        lea     rax, [button_labels]
        mov     rcx, [rax + rbx * 8]
        lea     edi, [r12 + 8]
        mov     esi, BUTTON_Y + 6
        mov     edx, COLOR_TEXT
        call    draw_text
        inc     ebx
        cmp     ebx, 5
        jb      .buttons
        cmp     byte [invalid_input], 0
        je      .hint
        canvas_text 24, 257, 0xFFAB9B, label_invalid
        jmp     present_canvas
.hint:
        canvas_text 24, 257, COLOR_MUTED, label_hint
        jmp     present_canvas

; Emit fixed-width two's-complement binary or hexadecimal digits.
; RAX = value, RDI = output, ECX = digit count, EDX = bits per digit.
format_bits:
        mov     r8d, ecx
        mov     ecx, edx
        mov     edx, 1
        shl     edx, cl
        dec     edx
        mov     byte [rdi + r8], 0
        lea     r9, [digits]
.next:
        mov     r10d, eax
        and     r10d, edx
        mov     r10b, [r9 + r10]
        dec     r8d
        mov     [rdi + r8], r10b
        shr     rax, cl
        test    r8d, r8d
        jnz     .next
        ret

label_title    db 'Base Converter', 0
label_binary   db 'Binary', 0
label_unsigned db 'Unsigned', 0
label_signed   db 'Signed', 0
label_hex      db 'Hex', 0
label_overwrite db 'OVR', 0
label_hint     db 'Enter or OK converts. Suffixes: B binary, D decimal, H hex.', 0
label_invalid  db 'Invalid digits or number out of 64-bit range', 0
button_shl     db 'SHL/SAL', 0
button_shr     db 'SHR', 0
button_sar     db 'SAR', 0
button_ok      db 'OK', 0
button_clear   db 'Clear', 0
digits         db '0123456789ABCDEF'
align 8
button_labels  dq button_shl, button_shr, button_sar, button_ok, button_clear
include '../common/canvas.inc'
