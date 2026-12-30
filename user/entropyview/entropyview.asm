; Native port of rgimad's KolibriOS EntropyView.
use64
include '../common/process.inc'
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24, start - APP_BASE
        dq PROCESS_IMAGE_LONG_ARGUMENTS

include '../common/window.inc'
include '../common/events.inc'
include '../common/system.inc'
include '../common/notify.inc'
TEXT_UNICODE_UTF8 = 1

SYS_OPEN = 4
SYS_READ = 5
SYS_CLOSE = 6
PATH_MAX = PROCESS_PATH_BYTES - 1
PATH_COLUMNS = (CLIENT_W - 36) / 8
READ_SIZE = 4096
HIST_X = 64
HIST_Y = 280
HIST_MAX_HEIGHT = HIST_Y - 80

virtual at 0x100600000
frame       rd CLIENT_W * CLIENT_H
histogram   rq 256
pending     rq 256
input_data  rb READ_SIZE
path        rb PATH_MAX + 1
request     rb PATH_MAX + 1
number      rb 21
path_len    dd 0
height      dd 0
total       dq 0
message     dq 0
editing     db 0
end virtual

start:
        cld
        mov     rsi, rdi
        lea     rdi, [request]
        mov     ecx, PATH_MAX
        cmp     byte [rsi], '"'
        jne     .copy_arg
        inc     rsi
        mov     ah, '"'
        jmp     .copy_char
.copy_arg:
        xor     ah, ah
.copy_char:
        lodsb
        test    al, al
        jz      .end_arg
        cmp     al, ah
        je      .end_quote
        dec     ecx
        js      .usage
        stosb
        jmp     .copy_char
.end_quote:
        cmp     byte [rsi], 0
        jne     .usage
        jmp     .open_arg
.end_arg:
        test    ah, ah
        jnz     .usage
.open_arg:
        mov     byte [rdi], 0
        cmp     byte [request], 0
        je      .usage
        call    open_histogram
        cmp     qword [message], 0
        je      .paint
        lea     rsi, [file_notice]
        jmp     .notify
.usage:
        lea     rsi, [usage_notice]
.notify:
        ; Match the original shell notifications without spawning @notify.
        mov     edi, SYSTEM_NOTICE_POST
        mov     eax, SYS_SYSTEM
        syscall
        mov     edi, 1
        jmp     .quit
.paint:
        call    paint_histogram
.wait:
        mov     edi, EVENT_MASK
        mov     rsi, EVENT_FOREVER
        mov     eax, SYS_WAIT_EVENT
        syscall
        test    eax, EVENT_KEY
        jz      .poll
        mov     eax, SYS_READ_KEY
        syscall
        test    edx, 0x80
        jnz     .wait
        cmp     byte [editing], 0
        jne     .edit
        cmp     edx, 1
        je      .exit
        cmp     edx, 0x3d               ; F3
        jne     .wait
        mov     byte [editing], 1
        mov     dword [path_len], 0
        mov     byte [request], 0
        jmp     .paint
.poll:
        mov     edi, POLL_CLIENT
        mov     eax, SYS_POLL
        syscall
        jmp     .wait
.edit:
        cmp     edx, 1
        je      .cancel
        cmp     edx, 0x1c
        je      .open
        mov     ecx, [path_len]
        lea     rdi, [request]
        cmp     edx, 0x0e
        je      .erase
        cmp     ecx, PATH_MAX
        jae     .wait
        cmp     al, 32
        jb      .wait
        cmp     al, 126
        ja      .wait
        mov     [rdi + rcx], al
        inc     ecx
        jmp     .changed
.erase:
        test    ecx, ecx
        jz      .wait
        dec     ecx
.changed:
        mov     byte [rdi + rcx], 0
        mov     [path_len], ecx
        jmp     .paint
.open:
        call    open_histogram
.cancel:
        mov     byte [editing], 0
        jmp     .paint
.exit:
        xor     edi, edi
.quit:
        mov     eax, SYS_EXIT
        syscall
        ud2

; Commit the paths and counts only after a complete read.
open_histogram:
        lea     rdi, [request]
        xor     esi, esi
        mov     eax, SYS_OPEN
        syscall
        test    rax, rax
        js      .error
        mov     r12d, eax
        xor     r13d, r13d
        lea     r14, [pending]
        mov     rdi, r14
        xor     eax, eax
        mov     ecx, 256
        rep stosq
.read:
        mov     edi, r12d
        lea     rsi, [input_data]
        mov     edx, READ_SIZE
        mov     eax, SYS_READ
        syscall
        test    rax, rax
        js      .close_error
        jz      .complete
        add     r13, rax
        mov     ecx, eax
        lea     rsi, [input_data]
.byte:
        movzx   eax, byte [rsi]
        inc     rsi
        inc     qword [r14 + rax*8]
        dec     ecx
        jnz     .byte
        jmp     .read
.complete:
        call    .close
        test    eax, eax
        jnz     .error
        lea     rsi, [request]
        lea     rdi, [path]
        mov     ecx, (PATH_MAX + 1) / 8
        rep movsq
        mov     [total], r13
        mov     rsi, r14
        lea     rdi, [histogram]
        mov     ecx, 256
        rep movsq
        mov     qword [message], 0
        ret
.close_error:
        call    .close
.error:
        lea     rax, [open_error]
        mov     [message], rax
        ret
.close:
        mov     edi, r12d
        mov     eax, SYS_CLOSE
        syscall
        ret

paint_histogram:
        call    clear_canvas
        canvas_text 18, 12, COLOR_TITLE, title
        cmp     byte [path], 0
        je      .plot
        lea     rcx, [path]
        mov     esi, 34
        call    draw_path
        mov     rax, [total]
        lea     rdi, [number]
        call    format_decimal
        canvas_text HIST_X, 58, COLOR_MUTED, byte_label
        canvas_text HIST_X + 48, 58, COLOR_TEXT, number
.plot:
        canvas_box HIST_X, HIST_Y, 511, 1, 0xd05555
        xor     r12d, r12d
        lea     r14, [histogram]
.bar:
        cmp     qword [r14 + r12*8], 1
        jbe     .next
        fild    dword [scale]
        fild    qword [r14 + r12*8]
        fyl2x
        fistp   dword [height]
        mov     r13d, [height]
        mov     eax, HIST_MAX_HEIGHT
        cmp     r13d, eax
        cmova   r13d, eax
        mov     eax, HIST_Y
        sub     eax, r13d
        lea     edi, [r12*2 + HIST_X]
        mov     esi, eax
        mov     edx, 1
        mov     r8d, r13d
        mov     ecx, COLOR_TITLE
        call    fill_box
.next:
        inc     r12d
        cmp     r12d, 256
        jb      .bar
        canvas_text HIST_X, 283, COLOR_MUTED, first_byte
        canvas_text HIST_X + 496, 283, COLOR_MUTED, last_byte
        cmp     byte [editing], 0
        jne     .prompt
        mov     rcx, [message]
        lea     rax, [help]
        test    rcx, rcx
        cmovz   rcx, rax
        mov     edi, 18
        mov     esi, 302
        mov     edx, COLOR_MUTED
        call    draw_text
        jmp     present_canvas
.prompt:
        canvas_box 0, 265, CLIENT_W, 55, COLOR_BACK
        canvas_text 18, 266, COLOR_TITLE, open_path
        lea     rcx, [request]
        mov     esi, 291
        call    draw_path
        jmp     present_canvas

; Keep the basename and the current typing position visible on long paths.
draw_path:
        mov     edi, 18
        mov     edx, COLOR_TEXT
        mov     r8, rcx
.length:
        cmp     byte [r8], 0
        je      .tail
        inc     r8
        jmp     .length
.tail:
        sub     r8, PATH_COLUMNS
        cmp     rcx, r8
        jae     draw_text
        add     r8, 3
.boundary:
        mov     al, [r8]
        and     al, 0xc0
        cmp     al, 0x80
        jne     .suffix
        inc     r8
        jmp     .boundary
.suffix:
        push    r8
        push    rsi
        lea     rcx, [ellipsis]
        call    draw_text
        pop     rsi
        pop     rcx
        mov     edi, 18 + 3*8
        mov     edx, COLOR_TEXT
        jmp     draw_text

scale       dd 7
ellipsis    db '...', 0
usage_notice dd usage_text.end-usage_text, 6, NOTICE_TITLE, 0, 100
usage_text   db 'Use from shell like:', 10, 'entropyview somefile.txt'
.end:
file_notice  dd file_text.end-file_text, 2, NOTICE_TITLE, 0, 100
file_text    db 'File not found'
.end:
title       db 'EntropyView', 0
byte_label  db 'Bytes', 0
first_byte  db '00', 0
last_byte   db 'FF', 0
help        db 'F3 Open file   Esc Close', 0
open_path   db 'Enter a file path', 0
open_error  db 'Could not read the file. F3 opens another path.', 0

include '../common/canvas.inc'
