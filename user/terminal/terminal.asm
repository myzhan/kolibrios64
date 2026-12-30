; Native frontend for the KolibriOS Shell and serial consoles.
use64
include '../common/process.inc'
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24, start - APP_BASE
        dq PROCESS_IMAGE_LONG_ARGUMENTS

include '../common/window.inc'
include '../common/console.inc'
include '../common/keyboard-layout.inc'
include '../common/system.inc'
include '../common/events.inc'
include '../common/screen.inc'
include '../common/serial.inc'
include '../common/clipboard.inc'
TEXT_UNICODE_UTF8 = 1
TEXT_CELL_ATTRIBUTES = 1
include '../common/cjk16.inc'
CJK16_HEAP = 1

COLS = 80
ROWS = 25
SERIAL_BAR_Y = ROWS * 16
SERIAL_H = SERIAL_BAR_Y + 24

TEXT_COLS = CONSOLE_TEXT_COLUMNS
TEXT_PITCH = TEXT_COLS*4
WIDE_TAIL = 0xff                  ; impossible UTF-8 lead byte
DISPLAY_ROWS = 17
HISTORY_ROWS = 512
CONSOLE_CHUNK = 512
SYS_STAT = 8

virtual at 0x100600000
frame           rd CLIENT_W * SERIAL_H
history         rb HISTORY_ROWS * TEXT_PITCH
history_styles  rq HISTORY_ROWS * TEXT_COLS
wrapped_rows    rb HISTORY_ROWS
text_row        rb TEXT_PITCH+1
align 8
text_aa_state   rq 2
cjk16_data      rq 1
cjk16_state     rb 1
shell_fg        rd 1
shell_bg        rd 1
shell_bold      db 1
shell_inverse   db 1
shell_escape    db 1
shell_osc_size  db 1
shell_osc       rb WINDOW_TITLE_MAX+2
shell_sgr_index db 1
shell_sgr       rd 16
utf8_bytes      rb 4
utf8_needed     db 1
utf8_count      db 1
paste_buffer    rb COMMAND_PASTE_BYTES
paste_scratch   rb COMMAND_PASTE_BYTES
paste_offset    rd 1
paste_size      rd 1
shell_control   db 1
out_buffer      rb CONSOLE_CHUNK
decimal         rb 21
tail_row        rq 1
write_row       rq 1
cursor_height   db 1
key_mode        db 1
literal_output  db 1
exit_mode       db 1
column          rd 1
scroll_rows     rd 1
child_pid       rq 1
shell_argument  rq 1
program_mode    db 1
close_success   db 1
pass_escape     db 1
edit_keys       db 1
line_edit       db 1
program_path    rb PROCESS_ARGUMENT_BYTES
pending_key     dw 1
finished        db 1
redraw          db 1
serial_origin   rd 1
serial_port     rd 1
serial_baud     rd 1
serial_bits     rd 1
serial_stop     rd 1
serial_parity   rd 1
serial_echo     rd 1
serial_flow     rd 1
serial_latency  rd 2          ; COM5 and COM7, zero keeps the bridge timer
serial_field    rd 1
serial_status   rq 1
serial_count    rd 1
serial_total    rd 1
serial_handle   rd 1
serial_conf     rb SP_CONF_BYTES
serial_bytes    rd 1
serial_list     rb SERIAL_ACM_PORT2 * SERIAL_ENTRY_BYTES
serial_poll_due rq 1
serial_wait_ticks rd 1
serial_inputs   rd 1
serial_outputs  rd 1
serial_auto     rd 1
serial_line_error db 1
serial_ctrl     db 1
serial_closing  db 1
serial_break_on db 1
SERIAL_TX_CAPACITY = 256
serial_tx       rb SERIAL_TX_CAPACITY
serial_tx_size  rd 1
cells           rw COLS * ROWS
cursor_x        rd 1
cursor_y        rd 1
csi_args        rd 8
attr            db 1
esc_state       db 1
arg_count       db 1
dirty           db 1
assert $ <= 0x1007ef000
end virtual

start:
        cld
        mov     r12, rdi
        ; Keep the optional bitmap font outside the fixed history arena.
        ; Physical pages are only needed when a CJK glyph is requested.
        mov     edi,PROCESS_BLOCK_RESERVE
        mov     esi,CJK16_BYTES
        mov     eax,SYS_PROCESS
        syscall
        test    rax,rax
        jle     .no_font
        mov     [cjk16_data],rax
        jmp     .caption
.no_font:
        mov     byte [cjk16_state],2
.caption:
        set_native_caption terminal_caption
        ; A bare /SYS/TERMINAL opens the original serial setup. Commands
        ; and explicit --exec modes must work through either install path.
        cmp     byte [r12],0
        jne     .arguments
        ; Use the command scratch area before parse_program fills it.
        mov     edi,PROCESS_EXEC_PATH
        lea     rsi,[program_path]
        mov     edx,PROCESS_PATH_BYTES
        mov     eax,SYS_PROCESS
        syscall
        cmp     rax,13
        jl      .arguments
        lea     rsi,[program_path]
        lea     rsi,[rsi+rax-13]
        lea     rdi,[serial_path]
        mov     ecx,13
.path:
        lodsb
        or      al,0x20
        scasb
        jne     .arguments
        loop    .path
        call    serial_session
        jmp     .exit
.arguments:
        cmp     dword [r12], '--sh'
        jne     .exec
        cmp     word [r12+4], 'el'
        jne     .shell
        cmp     byte [r12+6], 'l'
        jne     .shell
        cmp     byte [r12+7],0
        je      .interactive
        cmp     byte [r12+7],' '
        jne     .shell
        add     r12,8
        jmp     .shell
.exec:
        cmp     dword [r12], '--ex'
        jne     .serial_arg
        cmp     word [r12+4], 'ec'
        jne     .serial_arg
        ; --exec! closes this terminal only after a successful child exit.
        ; --exec+ also forwards Escape to interactive console children.
        ; --exec= forwards line editing keys and closes on normal exit.
        cmp     word [r12+6], '= '
        jne     .check_escape
        mov     byte [edit_keys],1
        mov     byte [pass_escape],1
        jmp     .close_on_success
.check_escape:
        cmp     word [r12+6], '+ '
        jne     .check_close
        mov     byte [pass_escape],1
        jmp     .close_on_success
.check_close:
        cmp     word [r12+6], '! '
        jne     .exec_normal
.close_on_success:
        mov     byte [close_success],1
        inc     r12
.exec_normal:
        cmp     byte [r12+6], ' '
        jne     .serial_arg
        call    parse_program
        jmp     .shell
.serial_arg:
        cmp     dword [r12], 'seri'
        jne     .shell
        cmp     word [r12 + 4], 'al'
        jne     .shell
        cmp     byte [r12 + 6], 0
        jne     .shell
        call    serial_session
.interactive:
        xor     r12d,r12d
.shell:
        mov     [shell_argument],r12
        call    start_shell
.main:
        call    read_output
        call    shell_report
        cmp     byte [redraw], 0
        je      .input
        call    paint_terminal
.input:
        cmp     word [pending_key], 0
        je      .paste_input
        mov     edi, CONSOLE_WRITE_KEY
        movzx   esi, word [pending_key]
        mov     r10d, CONSOLE_NONBLOCK
        mov     eax, SYS_CONSOLE
        syscall
        cmp     rax, CONSOLE_BUSY
        je      .park
        mov     word [pending_key],0
.paste_input:
        mov     eax,[paste_offset]
        cmp     eax,[paste_size]
        jae     .keyboard
        call    send_paste
        jmp     .park
.keyboard:
        mov     edi,SYSTEM_READ_KEY_EVENT
        mov     eax,SYS_SYSTEM
        syscall
        test    edx,edx
        jz      .park
        test    r9b,INPUT_ACTIVITY_CTRL
        setnz   [shell_control]
.key_press:
        test    dl,0x80
        jnz     .main
        cmp     byte [key_mode],0
        je      .normal_key
        ; An attached conio reader owns function and navigation keys.
        ; Preserve the ordinary terminal shortcuts for byte-stream clients.
        cmp     dl,1
        je      .escape_key
        cmp     dl,0x0f
        je      .tab_key
        cmp     dl,0x1c
        je      .enter
        cmp     dl,0x0e
        je      .backspace
        cmp     dl,0x3b
        jb      .character
        cmp     dl,0x44
        jbe     .extended_key
        cmp     dl,0x57
        je      .extended_key
        cmp     dl,0x58
        je      .extended_key
        cmp     edx,0x147
        jb      .character
        cmp     edx,0x153
        jbe     .extended_key
.character:
        cmp     byte [shell_control],0
        je      .text
        cmp     dl,0x2f
        je      .paste_key
        or      al,32
        cmp     al,'a'
        jb      .main
        cmp     al,'z'
        ja      .main
        sub     al,96
        jmp     .queue
.extended_key:
        xor     eax,eax
        jmp     .queue
.tab_key:
        mov     al,9
        jmp     .queue
.normal_key:
        cmp     edx, 1
        jne     .function
        cmp     byte [line_edit],2
        je      .clear_input
        cmp     byte [pass_escape],0
        je      .exit
        cmp     byte [finished],0
        jne     .exit
.escape_key:
        mov     al,27
        jmp     .queue
.function:
        cmp     edx, 0x3c
        je      .serial
        cmp     edx, 0x149
        je      .older
        cmp     edx, 0x151
        je      .newer
        cmp     byte [finished],0
        jne     .restart
        cmp     byte [shell_control],0
        je      .ordinary
        cmp     byte [line_edit],0
        je      .check_interrupt
        cmp     dl,0x16                ; Ctrl+U clears a Shell input line
        jne     .check_interrupt
.clear_input:
        mov     al,21
        jmp     .queue
.check_interrupt:
        cmp     dl,0x2e                ; ETX also reaches a foreground Shell child
        jne     .check_eof
        mov     al,3
        jmp     .queue
.check_eof:
        ; A foreground compiler can own the Shell's input queue too.
        cmp     dl,0x20                ; Ctrl+D delimits a text input stream
        jne     .paste_key
        mov     al,4
        jmp     .queue
.paste_key:
        cmp     dl,0x2f
        jne     .main
        call    read_paste
        jmp     .main
.ordinary:
        cmp     byte [line_edit],0
        jne     .edit_key
        cmp     byte [edit_keys],0
        je      .text
.edit_key:
        mov     ecx,1
        cmp     edx,0x147              ; Home
        je      .editing
        mov     ecx,2
        cmp     edx,0x14b              ; Left
        je      .editing
        mov     ecx,5
        cmp     edx,0x14f              ; End
        je      .editing
        mov     ecx,6
        cmp     edx,0x14d              ; Right
        je      .editing
        mov     ecx,127
        cmp     edx,0x153              ; Delete
        jne     .arrow_history
.editing:
        mov     eax,ecx
        jmp     .queue
.arrow_history:
        cmp     byte [program_mode],0
        je      .text
        mov     ecx,16                  ; Up -> Ctrl-P
        cmp     edx,0x148
        je      .editing
        mov     ecx,14                  ; Down -> Ctrl-N
        cmp     edx,0x150
        je      .editing
.text:
        cmp     edx, 0x1c
        je      .enter
        cmp     edx, 0x0e
        je      .backspace
        cmp     edx,0x148
        je      .history_up
        cmp     edx,0x150
        je      .history_down
        cmp     eax,32
        jb      .main
        cmp     eax,127
        jb      .queue
        je      .main
        lea     rsi,[paste_buffer]
        call    encode_scalar
        test    ecx,ecx
        jz      .main
        mov     [paste_size],ecx
        jmp     .sequence
.enter:
        mov     al, 10
        jmp     .queue
.backspace:
        mov     al, 8
.queue:
        mov     byte [pending_key], al
        mov     byte [pending_key+1], dl
        mov     dword [scroll_rows], 0
        mov     byte [redraw], 1
        jmp     .main
.history_up:
        cmp     byte [program_mode],0
        jne     .main
        mov     eax,0x00415b1b        ; ESC [ A
        jmp     .history
.history_down:
        cmp     byte [program_mode],0
        jne     .main
        mov     eax,0x00425b1b        ; ESC [ B
.history:
        mov     dword [paste_buffer],eax
        mov     dword [paste_size],3
.sequence:
        mov     dword [paste_offset],0
        mov     dword [scroll_rows],0
        mov     byte [redraw],1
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
        mov     byte [shell_control],0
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

; Interpret --exec followed by a path and the child's raw argument string.
parse_program:
        mov     byte [program_mode],1
        lea     rsi,[r12+7]
.spaces:
        cmp     byte [rsi],' '
        jne     .path
        inc     rsi
        jmp     .spaces
.path:
        lea     rdi,[program_path]
        mov     dl,' '
        cmp     byte [rsi],'"'
        jne     .copy
        inc     rsi
        mov     dl,'"'
.copy:
        lodsb
        test    al,al
        jz      .end_string
        cmp     al,dl
        je      .delimiter
        stosb
        jmp     .copy
.end_string:
        dec     rsi
        cmp     dl,'"'
        je      .invalid
        jmp     .tail
.delimiter:
        cmp     dl,' '
        jne     .tail
        dec     rsi
.tail:
        mov     byte [rdi],0
        cmp     byte [rsi],' '
        je      .skip_tail
        cmp     byte [rsi],0
        jne     .invalid
        jmp     .done
.skip_tail:
        inc     rsi
        cmp     byte [rsi],' '
        je      .skip_tail
.done:
        mov     r12,rsi
        ret
.invalid:
        mov     byte [program_path],0
        xor     r12d,r12d
        ret

start_shell:
        mov     byte [line_edit],0
        mov     dword [paste_size],0
        mov     word [pending_key],0
        mov     byte [cursor_height],2
        mov     byte [exit_mode],0
        mov     byte [key_mode],0
        call    clear_history
        cmp     byte [program_mode],0
        jne     .program
        ; PROC_SPAWN_CONSOLE starts the loader asynchronously. Check
        ; before launch so disks with only the former alias still work.
        mov     eax,SYS_STAT
        lea     rdi,[shell_path]
        lea     rsi,[out_buffer]
        syscall
        lea     rsi,[shell_path]
        lea     rdi,[legacy_shell]
        cmp     rax,-3
        cmove   rsi,rdi
        mov     rdx,[shell_argument]
        mov     qword [shell_argument],0
        jmp     .spawn
.program:
        lea     rsi,[program_path]
        mov     rdx,[shell_argument]
        cmp     byte [rsi],0
        je      .failed
.spawn:
        mov     edi, PROC_SPAWN_CONSOLE
        mov     eax,SYS_PROCESS
        syscall
        test    rax, rax
        js      .failed
        mov     [child_pid], rax
        mov     byte [finished], 0
        ret
.failed:
        mov     byte [finished], 1
        lea     rsi, [launch_failed]
        lea     rax, [program_failed]
        cmp     byte [program_mode],0
        cmovne  rsi,rax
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
        cmp     byte [program_mode],0
        je      .exit_status
        cmp     byte [exit_mode],2
        je      start.exit
.exit_status:
        test    rdx,rdx
        jnz     .show_exit
        cmp     byte [close_success],0
        jne     start.exit
.show_exit:
        mov     r14, rdx
        call    shell_restore_caption
        cmp     byte [exit_mode],1
        jne     .exit_text
        set_native_caption finished_caption
.exit_text:
        mov     byte [key_mode],0
        mov     byte [literal_output],0
        mov     byte [shell_escape],0
        mov     byte [finished], 1
        mov     byte [line_edit],0
        lea     rsi, [exit_prefix]
        lea     rax, [program_exit]
        cmp     byte [program_mode],0
        cmovne  rsi,rax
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

include '../common/encode-scalar.inc'
include 'shell-text.inc'
include 'shell-color.inc'
include 'shell-cursor.inc'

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
        imul    r8d, eax, TEXT_COLS * 8
        lea     r9, [history_styles]
        add     r8, r9
        call    shell_text_row
        mov     edi, 12
        mov     esi, r14d
        call    draw_styled_text
        inc     r12
        add     r14d, 16
        cmp     r12, r13
        jbe     .row
        cmp     byte [finished], 0
        jne     .finished
        call    shell_paint_cursor
        cmp     byte [line_edit],0
        je      .child_help
        canvas_text 12, 298, COLOR_MUTED, prompt_help
        jmp     .present
.child_help:
        cmp     byte [edit_keys],0
        je      .normal_help
        canvas_text 12, 298, COLOR_MUTED, edit_help
        jmp     .present
.normal_help:
        canvas_text 12, 298, COLOR_MUTED, help_keys
        jmp     .present
.finished:
        cmp     byte [program_mode],0
        jne     .finished_program
        canvas_text 12, 298, COLOR_MUTED, restart_keys
        jmp     .present
.finished_program:
        canvas_text 12, 298, COLOR_MUTED, program_restart_keys
.present:
        mov     byte [redraw], 0
        jmp     present_canvas

serial_path   db '/sys/terminal'
shell_path    db '/SYS/SHELL', 0
legacy_shell  db '/PROGRAMS/SHELL.BIN', 0
launch_failed db 'Could not launch Shell.', 0
finished_caption db 'Terminal [Finished]'
.end:
program_failed db 'Could not launch console program.', 0
exit_prefix   db 10, '[Shell exited] Status ', 0
program_exit  db 10, '[Program exited] Status ', 0
prompt_help   db 'Arrows / Home / End Edit   PGUP / PGDN Scroll   CTRL+V Paste   ESC Clear',0
edit_help     db 'HOME / END / Arrows Edit   CTRL+V Paste   ESC Clear   CTRL+D Exit',0
help_keys     db 'PGUP / PGDN Scroll   CTRL+V Paste   F2 Serial   ESC Close', 0
restart_keys  db 'ENTER Restart Shell   PGUP / PGDN Scroll   F2 Serial   ESC Close', 0
program_restart_keys db 'ENTER Restart Program   PGUP / PGDN Scroll   ESC Close',0

include '../common/canvas.inc'

include '../common/serial-port.inc'
include 'serial-mode.inc'
include '../common/ansi-console.inc'

include 'shell-paste.inc'
include '../common/clipboard-snapshot.inc'
include '../common/clipboard-text.inc'
include '../common/utf8.inc'
include '../common/fileio.inc'
