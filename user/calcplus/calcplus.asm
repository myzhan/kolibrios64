; Native Calculator+ integer expression editor.
use64
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24, start - APP_BASE
        dq 0

include '../common/window.inc'
include '../common/events.inc'

INPUT_MAX = 72
HISTORY = 8
ENTRY_SIZE = 96
ENTRY_RESULT = 74
KEY_X = 352
KEY_Y = 109
KEY_STEP_X = 53
KEY_STEP_Y = 36
KEY_W = 48
KEY_H = 31
HISTORY_Y = 133

virtual at 0x100600000
frame          rd CLIENT_W * CLIENT_H
expression     rb INPUT_MAX + 2
result         rb 22
history_line   rb 26
typed          rb 2
history        rb HISTORY * ENTRY_SIZE
input_length   rd 1
cursor         rd 1
history_head   rd 1
history_used   rd 1
history_cursor rd 1
eval_error     db 1
end virtual

start:
        cld
        mov     dword [history_cursor], -1
        mov     byte [result], '0'
.paint:
        call    paint_calculator
.wait:
        mov     edi, EVENT_MASK
        mov     rsi, EVENT_FOREVER
        mov     eax, SYS_WAIT_EVENT
        syscall
        test    eax, EVENT_KEY
        jnz     .key
        mov     edi, POLL_CLIENT
        mov     eax, SYS_POLL
        syscall
        test    edx, POLL_PRESS
        jz      .wait
        movzx   ebx, ax
        shr     eax, 16
        cmp     eax, 37
        jb      .wait
        cmp     eax, 71
        jb      .input_click
        cmp     ebx, 336
        jb      .history_click
        sub     ebx, KEY_X
        cmp     ebx, 5 * KEY_STEP_X
        jae     .wait
        sub     eax, KEY_Y
        cmp     eax, 5 * KEY_STEP_Y
        jae     .wait
        xor     edx, edx
        mov     ecx, KEY_STEP_Y
        div     ecx
        cmp     edx, KEY_H
        jae     .wait
        imul    r12d, eax, 5
        mov     eax, ebx
        xor     edx, edx
        mov     ecx, KEY_STEP_X
        div     ecx
        cmp     edx, KEY_W
        jae     .wait
        add     eax, r12d
        lea     rsi, [buttons]
        mov     rsi, [rsi + rax * 8]
        cmp     byte [rsi], '='
        je      .evaluate
        cmp     byte [rsi], '<'
        je      .backspace
        jmp     .insert
.input_click:
        sub     ebx, 24
        jnc     .mouse_column
        xor     ebx, ebx
.mouse_column:
        shr     ebx, 3
        cmp     ebx, [input_length]
        cmova   ebx, [input_length]
        mov     [cursor], ebx
        jmp     .paint
.history_click:
        sub     eax, HISTORY_Y
        cmp     eax, HISTORY * 20
        jae     .wait
        xor     edx, edx
        mov     ecx, 20
        div     ecx
        cmp     eax, [history_used]
        jae     .wait
        jmp     .recall
.key:
        mov     eax, SYS_READ_KEY
        syscall
        cmp     edx, 1
        je      .exit
        test    edx, 0x80
        jnz     .wait
        cmp     edx, 0x3c
        je      .clear
        cmp     edx, 0x0e
        je      .backspace
        cmp     edx, 0x153
        je      .delete
        cmp     edx, 0x14b
        je      .left
        cmp     edx, 0x14d
        je      .right
        cmp     edx, 0x148
        je      .older
        cmp     edx, 0x150
        je      .newer
        cmp     edx, 0x147
        je      .home
        cmp     edx, 0x14f
        je      .end
        cmp     edx, 0x1c
        je      .evaluate
        cmp     al, '='
        je      .evaluate
        cmp     al, 'A'
        jb      .allowed
        cmp     al, 'Z'
        ja      .allowed
        or      al, 0x20
.allowed:
        lea     rdi, [allowed]
        mov     ecx, allowed_end - allowed
        repne scasb
        jne     .wait
        mov     [typed], al
        lea     rsi, [typed]
.insert:
        call    insert_text
        jmp     .paint
.backspace:
        cmp     dword [cursor], 0
        je      .wait
        dec     dword [cursor]
.delete:
        mov     eax, [cursor]
        mov     ecx, [input_length]
        sub     ecx, eax
        jbe     .wait
        lea     rdi, [expression]
        add     rdi, rax
        lea     rsi, [rdi + 1]
        rep movsb                       ; includes the NUL
        dec     dword [input_length]
        jmp     .edited
.clear:
        mov     dword [input_length], 0
        mov     dword [cursor], 0
        mov     byte [expression], 0
        jmp     .edited
.left:
        cmp     dword [cursor], 0
        je      .wait
        dec     dword [cursor]
        jmp     .paint
.right:
        mov     eax, [cursor]
        cmp     eax, [input_length]
        jae     .wait
        inc     dword [cursor]
        jmp     .paint
.home:
        mov     dword [cursor], 0
        jmp     .paint
.end:
        mov     eax, [input_length]
        mov     [cursor], eax
        jmp     .paint
.older:
        mov     eax, [history_cursor]
        inc     eax
        cmp     eax, [history_used]
        jae     .wait
        jmp     .recall
.newer:
        mov     eax, [history_cursor]
        test    eax, eax
        jle     .wait
        dec     eax
.recall:
        mov     [history_cursor], eax
        call    history_entry
        mov     rsi, rax
        lea     rdi, [expression]
        xor     ecx, ecx
.recall_char:
        lodsb
        stosb
        test    al, al
        jz      .recalled
        inc     ecx
        jmp     .recall_char
.recalled:
        mov     [input_length], ecx
        mov     [cursor], ecx
        mov     byte [eval_error], 0
        jmp     .paint
.edited:
        mov     byte [eval_error], 0
        mov     dword [history_cursor], -1
        jmp     .paint
.evaluate:
        lea     rsi, [expression]
        call    evaluate
        jc      .paint
        lea     rdi, [result]
        test    rax, rax
        jns     .format
        mov     byte [rdi], '-'
        inc     rdi
        neg     rax
.format:
        call    format_decimal
        call    push_history
        mov     dword [history_cursor], -1
        jmp     .paint
.exit:
        xor     edi, edi
        mov     eax, SYS_EXIT
        syscall
        ud2

; Insert a short NUL-terminated string at the current caret.
insert_text:
        xor     edx, edx
.length:
        cmp     byte [rsi + rdx], 0
        je      .check
        inc     edx
        jmp     .length
.check:
        mov     ecx, [input_length]
        lea     eax, [rcx + rdx]
        cmp     eax, INPUT_MAX
        ja      .out
        mov     [input_length], eax
        mov     r8d, [cursor]
        add     [cursor], edx
        lea     rdi, [expression]
.shift:
        mov     r9b, [rdi + rcx]
        mov     [rdi + rax], r9b
        cmp     ecx, r8d
        je      .copy
        dec     ecx
        dec     eax
        jmp     .shift
.copy:
        add     rdi, r8
        mov     ecx, edx
        rep movsb
        mov     byte [eval_error], 0
        mov     dword [history_cursor], -1
.out:
        ret

; EAX is the display-relative index, zero for the newest entry.
history_entry:
        mov     edx, [history_head]
        dec     edx
        sub     edx, eax
        and     edx, HISTORY - 1
        imul    edx, ENTRY_SIZE
        lea     rax, [history]
        add     rax, rdx
        ret

push_history:
        mov     eax, [history_head]
        imul    eax, ENTRY_SIZE
        lea     rdi, [history]
        add     rdi, rax
        lea     rsi, [expression]
        mov     ecx, ENTRY_RESULT
        rep movsb
        lea     rsi, [result]
        mov     ecx, ENTRY_SIZE - ENTRY_RESULT
        rep movsb
        inc     dword [history_head]
        and     dword [history_head], HISTORY - 1
        cmp     dword [history_used], HISTORY
        jae     .done
        inc     dword [history_used]
.done:
        ret

paint_calculator:
        call    clear_canvas
        canvas_text 20, 14, COLOR_TITLE, heading
        canvas_box 20, 37, 600, 34, COLOR_PANEL
        canvas_text 28, 46, COLOR_TEXT, expression
        mov     eax, [cursor]
        lea     eax, [rax * 8 + 28]
        canvas_box eax, 63, 6, 1, COLOR_TITLE
        movzx   eax, byte [eval_error]
        test    eax, eax
        jnz     .error
        canvas_text 28, 82, COLOR_TITLE, result
        jmp     .history
.error:
        lea     rcx, [errors]
        mov     rcx, [rcx + rax * 8 - 8]
        mov     edi, 28
        mov     esi, 82
        mov     edx, 0xffab9b
        call    draw_text
.history:
        canvas_text 20, 109, COLOR_MUTED, history_title
        xor     ebx, ebx
        mov     r13d, HISTORY_Y
.item:
        cmp     ebx, [history_used]
        jae     .keys
        mov     eax, ebx
        call    history_entry
        mov     r12, rax
        mov     rsi, rax
        lea     rdi, [history_line]
        mov     ecx, 25
        rep movsb
        canvas_text 20, r13d, COLOR_TEXT, history_line
        mov     edi, 236
        mov     esi, r13d
        mov     edx, COLOR_TITLE
        lea     rcx, [r12 + ENTRY_RESULT]
        call    draw_text
        inc     ebx
        add     r13d, 20
        jmp     .item
.keys:
        xor     ebx, ebx
.button:
        mov     eax, ebx
        xor     edx, edx
        mov     ecx, 5
        div     ecx
        imul    r12d, edx, KEY_STEP_X
        add     r12d, KEY_X
        imul    r13d, eax, KEY_STEP_Y
        add     r13d, KEY_Y
        canvas_box r12d, r13d, KEY_W, KEY_H, COLOR_SELECTED
        lea     rax, [buttons]
        mov     rcx, [rax + rbx * 8]
        lea     edi, [r12 + 7]
        lea     esi, [r13 + 7]
        mov     edx, COLOR_TEXT
        call    draw_text
        inc     ebx
        cmp     ebx, 25
        jb      .button
        jmp     present_canvas

heading       db 'Calculator+', 0
history_title db 'History (Up / Down)', 0
allowed       db '0123456789abcdefghijklmnopqrstuvwxyz ()|%^*/+-'
allowed_end:
bad_syntax    db 'Invalid expression', 0
bad_divide    db 'Division by zero', 0
bad_range     db 'Integer out of range', 0
k_left        db '(', 0
k_right       db ')', 0
k_abs         db '|', 0
k_mod         db '%', 0
k_pow         db '^', 0
k_div         db '/', 0
k_mul         db '*', 0
k_minus       db '-', 0
k_plus        db '+', 0
k_delete      db '<', 0
k_equal       db '=', 0
k_fn_abs      db 'abs(', 0
k_fn_sqr      db 'sqr(', 0
k_fn_inc      db 'inc(', 0
k_fn_dec      db 'dec(', 0
k0 db '0', 0
k1 db '1', 0
k2 db '2', 0
k3 db '3', 0
k4 db '4', 0
k5 db '5', 0
k6 db '6', 0
k7 db '7', 0
k8 db '8', 0
k9 db '9', 0
align 8
errors  dq bad_syntax, bad_divide, bad_range
buttons dq k_left, k_right, k_abs, k_mod, k_pow
        dq k7, k8, k9, k_div, k_mul
        dq k4, k5, k6, k_minus, k_plus
        dq k1, k2, k3, k_delete, k_equal
        dq k0, k_fn_abs, k_fn_sqr, k_fn_inc, k_fn_dec
include 'parser.inc'
include '../common/canvas.inc'
