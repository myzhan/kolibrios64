; Native scientific Calculator, based on the original KolibriOS utility.
use64
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24, start - APP_BASE
        dq 0

include '../common/window.inc'
include '../common/events.inc'

COLS = 7
ROWS = 5
KEY_X = 24
KEY_Y = 103
KEY_STEP_X = 85
KEY_STEP_Y = 37
KEY_W = 78
KEY_H = 32
ENTRY_MAX = 24
ERROR_DIVIDE = 1
ERROR_DOMAIN = 2
ERROR_RANGE = 3

K_ADD = 16
K_SUB = 17
K_MUL = 18
K_DIV = 19
K_EQUAL = 20
K_BACK = 21
K_DOT = 22
K_SIGN = 23
K_INT = 128
K_SIN = K_INT + 1
K_ASIN = K_INT + 2
K_INV = K_INT + 3
K_COS = K_INT + 4
K_ACOS = K_INT + 5
K_SQUARE = K_INT + 6
K_TAN = K_INT + 7
K_ATAN = K_INT + 8
K_PI = K_INT + 9
K_SQRT = K_INT + 10

virtual at 0x100600000
frame          rd CLIENT_W * CLIENT_H
current        rq 1
accumulator    rq 1
base           rd 1
entry_length   rd 1
entry          rb ENTRY_MAX + 1
value_text     rb 72
conversion     rb 64
conversion_end rb 1
mark           rb 2
typing         db 1
entry_negative db 1
has_dot        db 1
pending        db 1
error_mode     db 1
end virtual

start:
        cld
        mov     dword [base], 10
.clear:
        xor     eax, eax
        mov     [current], rax
        mov     [accumulator], rax
        mov     [typing], al
        mov     [pending], al
        mov     [error_mode], al
.paint:
        call    paint_calculator
.wait:
        mov     edi, EVENT_MASK
        mov     rsi, EVENT_FOREVER
        mov     eax, SYS_WAIT_EVENT
        syscall
        test    eax, EVENT_KEY
        jnz     .key
        mov     eax, SYS_POLL
        mov     edi, POLL_CLIENT
        syscall
        test    edx, POLL_PRESS
        jz      .wait
        movzx   ebx, ax
        shr     eax, 16
        cmp     eax, 291
        jb      .keypad
        cmp     eax, 316
        jae     .wait
        cmp     ebx, 24
        jb      .wait
        cmp     ebx, 150
        jb      .clear
        cmp     ebx, 159
        jb      .wait
        cmp     ebx, 285
        jb      .base
        jmp     .wait
.keypad:
        sub     eax, KEY_Y
        sub     ebx, KEY_X
        cmp     eax, ROWS * KEY_STEP_Y
        jae     .wait
        cmp     ebx, COLS * KEY_STEP_X
        jae     .wait
        xor     edx, edx
        mov     ecx, KEY_STEP_Y
        div     ecx
        cmp     edx, KEY_H
        jae     .wait
        imul    r12d, eax, COLS
        mov     eax, ebx
        xor     edx, edx
        mov     ecx, KEY_STEP_X
        div     ecx
        cmp     edx, KEY_W
        jae     .wait
        add     eax, r12d
        lea     rcx, [key_codes]
        movzx   eax, byte [rcx + rax]
        jmp     .apply
.key:
        mov     eax, SYS_READ_KEY
        syscall
        cmp     edx, 1
        je      .exit
        test    edx, 0x80
        jnz     .wait
        cmp     edx, 0x3c
        je      .clear
        cmp     edx, 0x3d
        je      .base
        cmp     edx, 0x0e
        je      .backspace
        cmp     edx, 0x1c
        je      .equals
        mov     cl, al
        sub     cl, '0'
        cmp     cl, 9
        jbe     .key_digit
        or      al, 0x20
        mov     ch, al
        sub     al, 'a'
        cmp     al, 5
        ja      .symbol
        movzx   eax, al
        add     eax, 10
        jmp     .digit
.key_digit:
        movzx   eax, cl
        jmp     .digit
.symbol:
        cmp     ch, '.'
        je      .dot
        cmp     ch, ','
        je      .dot
        cmp     ch, '='
        je      .equals
        lea     rdi, [operators]
        mov     al, ch
        mov     ecx, 4
        repne scasb
        jne     .wait
        mov     bl, al
        jmp     .operator
.apply:
        cmp     eax, K_ADD
        jb      .digit
        cmp     eax, K_DIV
        jbe     .button_operator
        cmp     eax, K_EQUAL
        je      .equals
        cmp     eax, K_BACK
        je      .backspace
        cmp     eax, K_DOT
        je      .dot
        cmp     eax, K_SIGN
        je      .sign
        cmp     byte [error_mode], 0
        jne     .wait
        call    apply_unary
        jmp     .paint
.button_operator:
        lea     rcx, [operators]
        mov     bl, [rcx + rax - K_ADD]
.operator:
        cmp     byte [error_mode], 0
        jne     .wait
        call    apply_pending
        jc      .paint
        mov     [pending], bl
        jmp     .paint
.equals:
        cmp     byte [error_mode], 0
        jne     .wait
        call    apply_pending
        mov     byte [pending], 0
        jmp     .paint
.digit:
        cmp     eax, [base]
        jae     .wait
        lea     rcx, [digits]
        mov     al, [rcx + rax]
        jmp     .append
.dot:
        cmp     dword [base], 10
        jne     .wait
        cmp     byte [typing], 0
        je      .new_dot
        cmp     byte [has_dot], 0
        jne     .wait
.new_dot:
        mov     al, '.'
.append:
        mov     bl, al
        cmp     byte [typing], 0
        je      .new_entry
        cmp     byte [error_mode], 0
        je      .put
.new_entry:
        cmp     byte [error_mode], 0
        je      .reset_entry
        mov     byte [pending], 0
        mov     byte [error_mode], 0
.reset_entry:
        mov     dword [entry_length], 0
        mov     byte [entry_negative], 0
        mov     byte [has_dot], 0
        mov     byte [typing], 1
.put:
        mov     ecx, [entry_length]
        cmp     ecx, ENTRY_MAX
        jae     .wait
        lea     rdi, [entry]
        cmp     bl, '.'
        jne     .write
        mov     byte [has_dot], 1
        test    ecx, ecx
        jnz     .write
        mov     byte [rdi], '0'
        inc     ecx
.write:
        mov     [rdi + rcx], bl
        inc     ecx
        mov     byte [rdi + rcx], 0
        mov     [entry_length], ecx
        call    parse_entry
        jmp     .paint
.backspace:
        cmp     byte [typing], 0
        je      .wait
        mov     ecx, [entry_length]
        test    ecx, ecx
        jz      .wait
        dec     ecx
        lea     rdi, [entry]
        cmp     byte [rdi + rcx], '.'
        jne     .remove
        mov     byte [has_dot], 0
.remove:
        mov     byte [rdi + rcx], 0
        mov     [entry_length], ecx
        call    parse_entry
        jmp     .paint
.sign:
        cmp     byte [error_mode], 0
        jne     .wait
        xor     byte [entry_negative], 1
        btc     qword [current], 63
        jmp     .paint
.base:
        mov     byte [typing], 0
        mov     eax, [base]
        cmp     eax, 10
        jne     .to_binary
        mov     eax, 16
        jmp     .set_base
.to_binary:
        cmp     eax, 16
        mov     eax, 2
        mov     ecx, 10
        cmovne  eax, ecx
.set_base:
        mov     [base], eax
        jmp     .paint
.exit:
        xor     edi, edi
        mov     eax, SYS_EXIT
        syscall
        ud2

paint_calculator:
        cmp     byte [typing], 0
        je      .format
        cmp     dword [entry_length], 0
        jne     .canvas
.format:
        cmp     byte [error_mode], 0
        jne     .canvas
        call    format_value
.canvas:
        call    clear_canvas
        canvas_text 24, 15, COLOR_TITLE, heading
        mov     eax, [base]
        lea     rcx, [decimal_mode]
        cmp     eax, 10
        je      .mode
        lea     rcx, [hex_mode]
        cmp     eax, 16
        je      .mode
        lea     rcx, [binary_mode]
.mode:
        mov     edi, 536
        mov     esi, 15
        mov     edx, COLOR_MUTED
        call    draw_text
        canvas_box 24, 43, 592, 44, COLOR_PANEL
        mov     edi, 34
        mov     esi, 57
        mov     edx, COLOR_TITLE
        movzx   eax, byte [error_mode]
        test    eax, eax
        jnz     .error
        lea     rcx, [value_text]
        cmp     byte [typing], 0
        je      .value
        cmp     dword [entry_length], 0
        je      .value
        lea     rcx, [entry]
        cmp     byte [entry_negative], 0
        je      .value
        canvas_text 34, 57, COLOR_TITLE, negative
        mov     edi, 42
        mov     esi, 57
        mov     edx, COLOR_TITLE
        lea     rcx, [entry]
        jmp     .value
.error:
        lea     rcx, [errors]
        mov     rcx, [rcx + rax * 8 - 8]
        mov     edx, 0xffab9b
.value:
        call    draw_text
        mov     al, [pending]
        mov     [mark], al
        canvas_text 595, 57, COLOR_MUTED, mark
        xor     ebx, ebx
.button:
        mov     eax, ebx
        xor     edx, edx
        mov     ecx, COLS
        div     ecx
        imul    r12d, edx, KEY_STEP_X
        add     r12d, KEY_X
        imul    r13d, eax, KEY_STEP_Y
        add     r13d, KEY_Y
        canvas_box r12d, r13d, KEY_W, KEY_H, COLOR_SELECTED
        lea     rax, [key_labels]
        mov     rcx, [rax + rbx * 8]
        lea     edi, [r12 + 8]
        lea     esi, [r13 + 8]
        mov     edx, COLOR_TEXT
        call    draw_text
        inc     ebx
        cmp     ebx, COLS * ROWS
        jb      .button
        canvas_box 24, 291, 126, 25, COLOR_SELECTED
        canvas_box 159, 291, 126, 25, COLOR_SELECTED
        canvas_text 34, 295, COLOR_TEXT, k_clear
        canvas_text 169, 295, COLOR_TEXT, k_base
        jmp     present_canvas

heading      db 'Calculator', 0
negative     db '-', 0
decimal_mode db 'DEC', 0
hex_mode     db 'HEX', 0
binary_mode  db 'BIN', 0
divide_error db 'Division by zero', 0
domain_error db 'Invalid operation', 0
range_error  db 'Result out of range', 0
digits       db '0123456789ABCDEF'
operators    db '+-*/'
k1 db '1', 0
k2 db '2', 0
k3 db '3', 0
k4 db '4', 0
k5 db '5', 0
k6 db '6', 0
k7 db '7', 0
k8 db '8', 0
k9 db '9', 0
k0 db '0', 0
ka db 'A', 0
kb db 'B', 0
kc db 'C', 0
kd db 'D', 0
ke db 'E', 0
kf db 'F', 0
k_add db '+', 0
k_sub db '-', 0
k_mul db '*', 0
k_div db '/', 0
k_equal db '=', 0
k_back db 'Bksp', 0
k_dot db '.', 0
k_sign db '+/-', 0
k_base db 'Base F3', 0
k_clear db 'Clear F2', 0
k_int db 'Int', 0
k_sin db 'Sin', 0
k_asin db 'Asin', 0
k_inv db '1/x', 0
k_cos db 'Cos', 0
k_acos db 'Acos', 0
k_square db 'x^2', 0
k_tan db 'Tan', 0
k_atan db 'Atan', 0
k_pi db 'Pi', 0
k_sqrt db 'Sqrt', 0

key_codes db 1, 2, 3, K_ADD, K_INT, K_SIN, K_ASIN
          db 4, 5, 6, K_SUB, K_INV, K_COS, K_ACOS
          db 7, 8, 9, K_DIV, K_SQUARE, K_TAN, K_ATAN
          db 0, K_DOT, K_SIGN, K_MUL, K_SQRT, K_PI, K_EQUAL
          db 10, 11, 12, 13, 14, 15, K_BACK
align 8
key_labels dq k1, k2, k3, k_add, k_int, k_sin, k_asin
           dq k4, k5, k6, k_sub, k_inv, k_cos, k_acos
           dq k7, k8, k9, k_div, k_square, k_tan, k_atan
           dq k0, k_dot, k_sign, k_mul, k_sqrt, k_pi, k_equal
           dq ka, kb, kc, kd, ke, kf, k_back
errors     dq divide_error, domain_error, range_error
include 'math.inc'
include '../common/canvas.inc'
