; Native frontend for the KolibriOS Shell and serial consoles.
use64
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24, start - APP_BASE
        dq 0

include '../common/window.inc'
include '../common/console.inc'
include '../common/system.inc'
include '../common/events.inc'
include '../common/screen.inc'
include '../common/serial.inc'

COLS = 80
ROWS = 25
SERIAL_H = ROWS * 16

TEXT_COLS = 74
TEXT_PITCH = TEXT_COLS + 1
DISPLAY_ROWS = 17
HISTORY_ROWS = 128
CONSOLE_CHUNK = 512

virtual at 0x100600000
frame           rd CLIENT_W * SERIAL_H
history         rb HISTORY_ROWS * TEXT_PITCH
out_buffer      rb CONSOLE_CHUNK
decimal         rb 21
tail_row        rq 1
column          rd 1
scroll_rows     rd 1
child_pid       rq 1
pending_key     db 1
finished        db 1
redraw          db 1
serial_origin   rd 1
serial_port     rd 1
serial_baud     rd 1
serial_bits     rd 1
serial_stop     rd 1
serial_parity   rd 1
serial_echo     rd 1
serial_field    rd 1
serial_status   rq 1
serial_ctrl     db 1
serial_tx       rb 3
serial_tx_size  rd 1
serial_tx_offset rd 1
cells           rw COLS * ROWS
cursor_x        rd 1
cursor_y        rd 1
csi_args        rd 8
attr            db 1
esc_state       db 1
arg_count       db 1
dirty           db 1
end virtual

start:
        cld
        mov     r12, rdi
        set_native_caption terminal_caption
        cmp     dword [r12], 'seri'
        jne     .shell
        cmp     word [r12 + 4], 'al'
        jne     .shell
        cmp     byte [r12 + 6], 0
        jne     .shell
        call    serial_session
.shell:
        call    start_shell
.main:
        call    read_output
        cmp     byte [redraw], 0
        je      .input
        call    paint_terminal
.input:
        cmp     byte [pending_key], 0
        je      .keyboard
        mov     edi, CONSOLE_WRITE
        lea     rsi, [pending_key]
        mov     edx, 1
        mov     r10d, CONSOLE_NONBLOCK
        mov     eax, SYS_CONSOLE
        syscall
        cmp     rax, CONSOLE_BUSY
        je      .park
        mov     byte [pending_key], 0
.keyboard:
        mov     eax, SYS_READ_KEY
        syscall
        test    edx, edx
        jz      .park
        test    edx, 0x80
        jnz     .main
        cmp     edx, 1
        je      .exit
        cmp     edx, 0x3c
        je      .serial
        cmp     edx, 0x149
        je      .older
        cmp     edx, 0x151
        je      .newer
        cmp     byte [finished], 0
        jne     .restart
        cmp     edx, 0x1c
        je      .enter
        cmp     edx, 0x0e
        je      .backspace
        cmp     al, 32
        jb      .main
        cmp     al, 126
        ja      .main
        jmp     .queue
.enter:
        mov     al, 10
        jmp     .queue
.backspace:
        mov     al, 8
.queue:
        mov     [pending_key], al
        mov     dword [scroll_rows], 0
        mov     byte [redraw], 1
        jmp     .main
.older:
        mov     eax, [scroll_rows]
        add     eax, DISPLAY_ROWS - 1
        mov     rdx, [tail_row]
        mov     ecx, HISTORY_ROWS - 1
        cmp     rdx, rcx
        cmovb   rcx, rdx
        sub     ecx, DISPLAY_ROWS - 1
        jbe     .main
        cmp     eax, ecx
        cmova   eax, ecx
        jmp     .scroll
.newer:
        mov     eax, [scroll_rows]
        sub     eax, DISPLAY_ROWS - 1
        jnc     .scroll
        xor     eax, eax
.scroll:
        mov     [scroll_rows], eax
        mov     byte [redraw], 1
        jmp     .main
.restart:
        cmp     edx, 0x1c
        jne     .main
        call    start_shell
        jmp     .main
.serial:
        call    serial_session
        mov     byte [redraw], 1
        jmp     .main
.park:
        mov     eax, SYS_POLL
        syscall
        jmp     .main
.exit:
        xor     edi, edi
        mov     eax, SYS_EXIT
        syscall
        ud2

start_shell:
        call    clear_history
        mov     edi, PROC_SPAWN_CONSOLE
        lea     rsi, [shell_path]
        xor     edx, edx
        mov     eax, SYS_PROCESS
        syscall
        test    rax, rax
        js      .failed
        mov     [child_pid], rax
        mov     byte [finished], 0
        ret
.failed:
        mov     byte [finished], 1
        lea     rsi, [launch_failed]
        jmp     append_string

read_output:
        cmp     byte [finished], 0
        jne     .out
        mov     edi, CONSOLE_READ
        lea     rsi, [out_buffer]
        mov     edx, CONSOLE_CHUNK
        mov     r10d, CONSOLE_NONBLOCK
        mov     eax, SYS_CONSOLE
        syscall
        test    rax, rax
        js      .out
        jz      .eof
        mov     r12d, eax
        lea     r13, [out_buffer]
.next:
        mov     al, [r13]
        inc     r13
        call    append_byte
        dec     r12d
        jnz     .next
        ret
.eof:
        mov     edi, PROC_WAIT
        mov     rsi, [child_pid]
        mov     eax, SYS_PROCESS
        syscall
        test    rax, rax
        jnz     .out
        mov     r14, rdx
        mov     byte [finished], 1
        lea     rsi, [exit_prefix]
        call    append_string
        mov     rax, r14
        test    rax, rax
        jns     .number
        mov     al, '-'
        call    append_byte
        mov     rax, r14
        neg     rax
.number:
        lea     rdi, [decimal]
        call    format_decimal
        lea     rsi, [decimal]
        call    append_string
.out:
        ret

clear_history:
        lea     rdi, [history]
        mov     ecx, HISTORY_ROWS * TEXT_PITCH
        xor     eax, eax
        rep     stosb
        mov     [tail_row], rax
        mov     [column], eax
        mov     [scroll_rows], eax
        mov     byte [redraw], 1
        ret

append_string:
        lodsb
        test    al, al
        jz      .out
        call    append_byte
        jmp     append_string
.out:
        ret

; AL byte. Preserve the source iterator. Interpret the small shared
; control set and keep text rows independent of viewport position.
append_byte:
        mov     byte [redraw], 1
        cmp     al, 12                 ; clear screen
        je      .clear
        cmp     al, 10
        je      .line
        cmp     al, 13
        je      .return
        mov     edx, [column]
        cmp     al, 8
        je      .erase
        cmp     al, 9
        jne     .printable
        mov     al, ' '
.printable:
        cmp     al, 32
        jb      .out
        cmp     al, 126
        jbe     .place
        mov     al, '?'
.place:
        cmp     edx, TEXT_COLS
        jb      .slot
        push    rax
        call    .line
        pop     rax
        xor     edx, edx
.slot:
        call    .address
        mov     [rdi + rdx], al
        mov     byte [rdi + rdx + 1], 0
        inc     dword [column]
        ret
.erase:
        test    edx, edx
        jz      .out
        dec     edx
        mov     [column], edx
        call    .address
        mov     byte [rdi + rdx], 0
.out:
        ret
.line:
        inc     qword [tail_row]
        cmp     dword [scroll_rows], 0
        je      .reset
        cmp     dword [scroll_rows], HISTORY_ROWS - DISPLAY_ROWS
        jae     .reset
        inc     dword [scroll_rows]
.reset:
        call    .address
        mov     byte [rdi], 0
.return:
        mov     dword [column], 0
        ret
.clear:
        push    rsi
        call    clear_history
        pop     rsi
        ret
.address:
        mov     rcx, [tail_row]
        and     ecx, HISTORY_ROWS - 1
        imul    ecx, TEXT_PITCH
        lea     rdi, [history]
        add     rdi, rcx
        ret

paint_terminal:
        call    clear_canvas
        canvas_box 6, 6, 628, 282, 0x10171f
        mov     r12, [tail_row]
        mov     eax, [scroll_rows]
        sub     r12, rax
        mov     r13, r12
        sub     r12, DISPLAY_ROWS - 1
        jnc     .start
        xor     r12d, r12d
.start:
        mov     r14d, 10
.row:
        mov     eax, r12d
        and     eax, HISTORY_ROWS - 1
        imul    eax, TEXT_PITCH
        lea     rcx, [history]
        add     rcx, rax
        mov     edi, 12
        mov     esi, r14d
        mov     edx, COLOR_TEXT
        call    draw_text
        inc     r12
        add     r14d, 16
        cmp     r12, r13
        jbe     .row
        cmp     byte [finished], 0
        jne     .finished
        canvas_text 12, 298, COLOR_MUTED, help_keys
        jmp     .present
.finished:
        canvas_text 12, 298, COLOR_MUTED, restart_keys
.present:
        mov     byte [redraw], 0
        jmp     present_canvas

shell_path    db '/PROGRAMS/SHELL.BIN', 0
launch_failed db 'Could not launch Shell.', 0
exit_prefix   db 10, '[Shell exited] Status ', 0
help_keys     db 'PGUP / PGDN Scroll   F2 Serial   ESC Close', 0
restart_keys  db 'ENTER Restart Shell   PGUP / PGDN Scroll   F2 Serial   ESC Close', 0

include '../common/canvas.inc'

include 'serial-mode.inc'
include '../common/ansi-console.inc'
