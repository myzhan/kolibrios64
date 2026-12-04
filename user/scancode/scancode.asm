; Native port of KolibriOS Key SCAN-codes.
use64
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24, start - APP_BASE
        dq 0

include '../common/window.inc'
include '../common/events.inc'

HISTORY = 16
RAW_EXTENDED = 0x100
RAW_RELEASE = 0x80

virtual at 0x100600000
frame           rd CLIENT_W * CLIENT_H
history         rd HISTORY
next_slot       rd 1
used            rd 1
scan_text       rb 6
ascii_text      rb 2
end virtual

start:
        cld
.paint:
        call    paint_history
.wait:
        mov     edi, EVENT_KEY
        mov     rsi, EVENT_FOREVER
        mov     eax, SYS_WAIT_EVENT
        syscall
        mov     eax, SYS_READ_KEY
        syscall
        test    edx, edx
        jz      .wait
        cmp     edx, 1
        je      .exit
        shl     eax, 16
        or      eax, edx
        lea     rdi, [history]
        mov     ecx, [next_slot]
        mov     [rdi + rcx * 4], eax
        inc     ecx
        and     ecx, HISTORY - 1
        mov     [next_slot], ecx
        cmp     dword [used], HISTORY
        jae     .paint
        inc     dword [used]
        jmp     .paint
.exit:
        xor     edi, edi
        mov     eax, SYS_EXIT
        syscall
        ud2

paint_history:
        call    clear_canvas
        canvas_text 24, 12, COLOR_TITLE, heading
        canvas_text 24, 33, COLOR_MUTED, raw_header
        canvas_text 160, 33, COLOR_MUTED, state_header
        canvas_text 264, 33, COLOR_MUTED, key_header
        mov     ebx, [next_slot]
        sub     ebx, [used]
        and     ebx, HISTORY - 1
        xor     r12d, r12d
.row:
        cmp     r12d, [used]
        jae     .present
        lea     rax, [history]
        mov     r13d, [rax + rbx * 4]
        imul    r14d, r12d, 16
        add     r14d, 55
        lea     rdi, [scan_text]
        test    r13d, RAW_EXTENDED
        jz      .raw
        mov     word [rdi], 'E0'
        mov     byte [rdi + 2], ' '
        add     rdi, 3
.raw:
        lea     rdx, [hex_digits]
        movzx   eax, r13b
        mov     ecx, eax
        shr     eax, 4
        and     ecx, 15
        mov     al, [rdx + rax]
        mov     cl, [rdx + rcx]
        mov     [rdi], al
        mov     [rdi + 1], cl
        mov     byte [rdi + 2], 0
        canvas_text 24, r14d, COLOR_TEXT, scan_text

        mov     edi, 160
        mov     esi, r14d
        mov     edx, COLOR_TEXT
        lea     rcx, [pressed]
        lea     rax, [released]
        test    r13d, RAW_RELEASE
        cmovnz  rcx, rax
        call    draw_text
        shr     r13d, 16
        lea     eax, [r13 - 33]
        cmp     eax, 93
        ja      .next
        mov     [ascii_text], r13b
        canvas_text 264, r14d, COLOR_TEXT, ascii_text
.next:
        inc     ebx
        and     ebx, HISTORY - 1
        inc     r12d
        jmp     .row
.present:
        jmp     present_canvas

heading      db 'Key SCAN-codes', 0
raw_header   db 'Raw Set 1', 0
state_header db 'State', 0
key_header   db 'Character', 0
pressed      db 'Down', 0
released     db 'Up', 0
hex_digits   db '0123456789ABCDEF'
include '../common/canvas.inc'
