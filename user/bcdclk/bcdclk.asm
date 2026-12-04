; Native KolibriOS binary-coded decimal clock.
use64
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24, clock_start - APP_BASE
        dq 0

include '../common/window.inc'
include '../common/system.inc'
include '../common/events.inc'
include '../common/clock.inc'

LED_OFF = 0x263b4c
LED_ON = 0xff5465

virtual at 0x100600000
frame           rd CLIENT_W * CLIENT_H
digit_text      rb 2
bcd_digits      rb 6
end virtual

paint_clock:
        lea     rdi, [bcd_digits]
        mov     ebx, eax
        mov     r9d, 16
.split:
        mov     eax, ebx
        mov     ecx, r9d
        shr     eax, cl
        and     eax, 0xff
        xor     edx, edx
        mov     ecx, 10
        div     ecx
        stosb
        mov     eax, edx
        stosb
        sub     r9d, 8
        jns     .split

        call    clear_canvas
        canvas_text 24, 18, COLOR_TITLE, heading
        canvas_text 101, 60, COLOR_MUTED, hours_label
        canvas_text 281, 60, COLOR_MUTED, minutes_label
        canvas_text 461, 60, COLOR_MUTED, seconds_label
        canvas_text 45, 101, COLOR_MUTED, eight
        canvas_text 45, 137, COLOR_MUTED, four
        canvas_text 45, 173, COLOR_MUTED, two
        canvas_text 45, 209, COLOR_MUTED, one
        xor     r12d, r12d
.digit:
        lea     rax, [bcd_digits]
        movzx   ebx, byte [rax + r12]
        mov     r13d, r12d
        shr     r13d, 1
        imul    r13d, 180
        mov     eax, r12d
        and     eax, 1
        imul    eax, 48
        lea     r13d, [r13 + rax + 90]
        mov     r14d, 8
        mov     r15d, 92
.led:
        mov     ecx, LED_OFF
        mov     eax, LED_ON
        test    ebx, r14d
        cmovnz  ecx, eax
        canvas_box r13d, r15d, 36, 30, ecx
        add     r15d, 36
        shr     r14d, 1
        jnz     .led
        add     bl, '0'
        mov     [digit_text], bl
        add     r13d, 14
        canvas_text r13d, 248, COLOR_TEXT, digit_text
        inc     r12d
        cmp     r12d, 6
        jb      .digit
        jmp     present_canvas

heading       db 'Binary clock', 0
hours_label   db 'Hours', 0
minutes_label db 'Minutes', 0
seconds_label db 'Seconds', 0
eight db '8', 0
four  db '4', 0
two   db '2', 0
one   db '1', 0
include '../common/canvas.inc'
