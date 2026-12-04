; Native port of the KolibriOS system uptime display.
use64
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24, start - APP_BASE
        dq 0

include '../common/window.inc'
include '../common/events.inc'

virtual at 0x100600000
frame           rd CLIENT_W * CLIENT_H
last_second     rq 1
time_text       rb 32
end virtual

start:
        cld
        mov     qword [last_second], -1
        mov     eax, SYS_WAIT_EVENT
        xor     edi, edi
        xor     esi, esi
        syscall
.update:
        mov     rax, rdx
        xor     edx, edx
        mov     ecx, EVENT_TICKS_PER_SECOND
        div     rcx
        sub     ecx, edx
        mov     ebx, ecx
        cmp     rax, [last_second]
        je      .wait
        mov     [last_second], rax
        call    format_time
        call    paint_timer
.wait:
        mov     eax, SYS_WAIT_EVENT
        mov     edi, EVENT_KEY
        mov     esi, ebx
        syscall
        test    eax, EVENT_KEY
        jz      .update
        mov     eax, SYS_READ_KEY
        syscall
        cmp     edx, 1
        jne     .sample
        xor     edi, edi
        mov     eax, SYS_EXIT
        syscall
        ud2
.sample:
        mov     eax, SYS_WAIT_EVENT
        xor     edi, edi
        xor     esi, esi
        syscall
        jmp     .update

; RAX = total seconds. Hours are unbounded and padded to two digits.
format_time:
        xor     edx, edx
        mov     ecx, 60
        div     rcx
        mov     r12d, edx
        xor     edx, edx
        div     rcx
        mov     r13d, edx
        lea     rdi, [time_text]
        cmp     rax, 10
        jae     .hours
        mov     byte [rdi], '0'
        inc     rdi
.hours:
        call    format_decimal
        dec     rdi
        mov     al, ':'
        stosb
        mov     eax, r13d
        call    .pair
        mov     al, ':'
        stosb
        mov     eax, r12d
        call    .pair
        mov     byte [rdi], 0
        ret
.pair:
        xor     edx, edx
        mov     ecx, 10
        div     ecx
        add     al, '0'
        stosb
        mov     al, dl
        add     al, '0'
        stosb
        ret

paint_timer:
        call    clear_canvas
        canvas_text 24, 20, COLOR_TITLE, label_uptime
        canvas_box 24, 50, 592, 54, COLOR_PANEL
        canvas_text 42, 69, COLOR_TEXT, time_text
        jmp     present_canvas

label_uptime db 'System uptime', 0
include '../common/canvas.inc'
