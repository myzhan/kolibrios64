; Native Debug Board for kernel diagnostics and application messages.
use64
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24, start - APP_BASE
        dq 0

WINDOW_CLIENT_WIDTH = 399
WINDOW_CLIENT_HEIGHT = 495
include '../common/window.inc'
include '../common/screen.inc'
include '../common/events.inc'
include '../common/system.inc'
include '../common/console.inc'
include '../common/debuglog.inc'

SYS_MUTATE = 11
BOARD_COLS = 80
VISIBLE_COLS = WINDOW_CLIENT_WIDTH / 6 - 4
LINE_TOP = 30
LINE_H = 10
BOARD_ROWS = 45
UPDATE_TICKS = 50

virtual at 0x100600000
frame          rd CLIENT_W * CLIENT_H
records        rb DEBUG_LOG_BYTES
export_text    rb DEBUG_LOG_RECORDS
display_text   rb DEBUG_LOG_RECORDS + 1
line_offsets   rd DEBUG_LOG_RECORDS + 1
path           rb 128
sequence       rq 1
saved_sequence rq 1
record_count   rd 1
line_count     rd 1
scroll         rd 1
first_column   rd 1
mode           db 1
message        rq 1
end virtual

start:
        cld
        lea     rsi, [default_path]
        cmp     byte [rdi], 0
        cmovne  rsi, rdi
        lea     rdi, [path]
        mov     ecx, 127
        call    copy_bounded_text
        mov     qword [sequence], -1
        mov     qword [saved_sequence], -1
        mov     byte [mode], DEBUG_APPLICATION
        mov     edi, SYSTEM_WINDOW_PLACE
        mov     esi, CLIENT_W or (CLIENT_H shl 16)
        mov     edx, (1024 - CLIENT_W) or (32 shl 16)
        xor     r10d, r10d
        mov     eax, SYS_SYSTEM
        syscall
        test    eax, eax
        jnz     .quit
        call    refresh
        call    index_lines
        call    save_if_changed
.paint:
        call    draw_board
.wait:
        mov     edi, EVENT_MASK
        mov     esi, UPDATE_TICKS
        mov     eax, SYS_WAIT_EVENT
        syscall
        test    eax, EVENT_KEY
        jnz     .key
        test    eax, EVENT_POINTER
        jnz     .pointer
        call    refresh
        test    eax, eax
        jz      .wait
        call    index_lines
        call    save_if_changed
        jmp     .paint
.pointer:
        mov     eax, SYS_POLL
        mov     edi, POLL_CLIENT
        syscall
        test    edx, POLL_PRESS
        jz      .wait
        movzx   ecx, ax
        sub     ecx, 296
        cmp     ecx, 88
        jae     .wait
        shr     eax, 16
        cmp     eax, 22
        jb      .switch
        jmp     .wait
.key:
        mov     eax, SYS_READ_KEY
        syscall
        test    edx, 0x80
        jnz     .wait
        cmp     edx, 1
        je      .exit
        cmp     edx, 0x0f
        je      .switch
        cmp     edx, 0x39
        je      .switch
        cmp     edx, 0x3c
        je      .open
        cmp     edx, 0x3e
        je      .save
        cmp     edx, 0x14d
        je      .right
        cmp     edx, 0x14b
        je      .left
        cmp     edx, 0x149
        je      .page_up
        cmp     edx, 0x151
        je      .page_down
        cmp     edx, 0x14f
        je      .tail
        jmp     .wait
.switch:
        xor     byte [mode], 1
        mov     dword [scroll], 0
        call    index_lines
        jmp     .paint
.right:
        mov     dword [first_column], BOARD_COLS - VISIBLE_COLS
        jmp     .paint
.left:
        mov     dword [first_column], 0
        jmp     .paint
.page_up:
        add     dword [scroll], BOARD_ROWS
        jmp     .paint
.page_down:
        sub     dword [scroll], BOARD_ROWS
        jnc     .paint
.tail:
        mov     dword [scroll], 0
        jmp     .paint
.save:
        call    refresh
        call    index_lines
        call    save_log
        jmp     .paint
.open:
        call    refresh
        call    index_lines
        call    save_log
        test    eax, eax
        jnz     .paint
        mov     edi, PROC_SPAWN
        lea     rsi, [tinypad_path]
        lea     rdx, [path]
        mov     eax, SYS_PROCESS
        syscall
        test    rax, rax
        jns     .paint
        lea     rax, [view_error]
        mov     [message], rax
        jmp     .paint
.exit:
        call    refresh
        call    save_if_changed
.quit:
        xor     edi, edi
        mov     eax, SYS_EXIT
        syscall
        ud2

refresh:
        mov     edi, SYSTEM_DEBUG_READ
        lea     rsi, [records]
        mov     edx, DEBUG_LOG_BYTES
        mov     r10, [sequence]
        mov     eax, SYS_SYSTEM
        syscall
        test    eax, eax
        js      .unchanged
        cmp     rdx, [sequence]
        je      .unchanged
        mov     [sequence], rdx
        mov     [record_count], eax
        mov     eax, 1
        ret
.unchanged:
        xor     eax, eax
        ret

; Collect the visible 80-byte prefix of each line. Offsets make paging
; independent of the number of bytes in each line.
index_lines:
        lea     rsi, [records]
        lea     rdi, [display_text]
        lea     r8, [line_offsets]
        mov     dword [r8], 0
        mov     ecx, [record_count]
        xor     edx, edx                 ; row index
        xor     r9d, r9d                 ; column
.next_record:
        test    ecx, ecx
        jz      .done
        dec     ecx
        lodsw
        cmp     al, [mode]
        jne     .next_record
        mov     al, ah
        cmp     al, 13
        je      .next_record
        cmp     al, 10
        je      .new_line
        test    al, al
        jnz     .column
        mov     al, ' '
.column:
        cmp     r9d, BOARD_COLS
        jb      .append
        ; The original cursor stops in column 80 until a newline.
        mov     [rdi - 1], al
        jmp     .next_record
.append:
        stosb
        inc     r9d
        jmp     .next_record
.new_line:
        call    .line_end
        jmp     .next_record
.done:
        mov     byte [rdi], 0
        test    r9d, r9d
        jz      .count
        inc     edx
.count:
        mov     [line_count], edx
        ret
.line_end:
        xor     eax, eax
        stosb
        inc     edx
        lea     rax, [display_text]
        neg     rax
        add     rax, rdi
        mov     [r8 + rdx * 4], eax
        xor     r9d, r9d
        ret

save_if_changed:
        mov     rax, [sequence]
        cmp     rax, [saved_sequence]
        jne     save_log
        ret

save_log:
        lea     rsi, [records + 1]
        lea     rdi, [export_text]
        mov     ecx, [record_count]
        test    ecx, ecx
        jz      .write
.byte:
        mov     al, [rsi]
        stosb
        add     rsi, 2
        dec     ecx
        jnz     .byte
.write:
        xor     edi, edi                 ; replace or create
        lea     rsi, [path]
        lea     rdx, [export_text]
        mov     r10d, [record_count]
        mov     eax, SYS_MUTATE
        syscall
        lea     rcx, [save_error]
        test    eax, eax
        jnz     .status
        mov     rdx, [sequence]
        mov     [saved_sequence], rdx
        lea     rcx, [save_ok]
.status:
        mov     [message], rcx
        ret

draw_board:
        canvas_box 0, 0, CLIENT_W, CLIENT_H, 0xffffff
        canvas_box 296, 2, 88, 20, COLOR_SELECTED
        lea     rcx, [kernel_label]
        lea     rax, [app_label]
        cmp     byte [mode], DEBUG_APPLICATION
        cmove   rcx, rax
        mov     edi, 300
        mov     esi, 4
        mov     edx, COLOR_TITLE
        call    draw_text
        mov     eax, [line_count]
        xor     ecx, ecx
        sub     eax, BOARD_ROWS
        cmovl   eax, ecx
        mov     edx, [scroll]
        cmp     edx, eax
        cmova   edx, eax
        mov     [scroll], edx
        sub     eax, edx
        mov     r12d, eax
        mov     r13d, LINE_TOP
.line:
        cmp     r12d, [line_count]
        jae     .footer
        lea     rax, [line_offsets]
        mov     ecx, [rax + r12 * 4]
        lea     rax, [display_text]
        add     rcx, rax
        mov     esi, r13d
        call    draw_log_line
        inc     r12d
        add     r13d, LINE_H
        cmp     r13d, LINE_TOP + BOARD_ROWS * LINE_H
        jb      .line
.footer:
        mov     edi, 12
        mov     esi, 479
        mov     edx, 0x4b5563
        mov     rcx, [message]
        test    rcx, rcx
        jz      present_canvas
        call    draw_text
        jmp     present_canvas

; RCX points to at most 80 CP866 bytes, ESI is the client row.
draw_log_line:
        imul    esi, STRIDE
        lea     rdi, [frame + 15 * 4]
        add     rdi, rsi
        lea     r9, [board_font]
        mov     edx, [first_column]
.skip:
        test    edx, edx
        jz      .visible
        cmp     byte [rcx], 0
        je      .done
        inc     rcx
        dec     edx
        jmp     .skip
.visible:
        mov     r11d, VISIBLE_COLS
.glyph:
        movzx   eax, byte [rcx]
        inc     rcx
        test    eax, eax
        jz      .done
        imul    eax, 9
        lea     rsi, [r9 + rax]
        mov     r8, rdi
        mov     r10d, 9
.row:
        lodsb
        xor     edx, edx
.pixel:
        shr     al, 1
        jnc     .next
        mov     dword [r8 + rdx * 4], 0
.next:
        inc     edx
        cmp     edx, 6
        jb      .pixel
        add     r8, STRIDE
        dec     r10d
        jnz     .row
        add     rdi, 6 * 4
        dec     r11d
        jnz     .glyph
.done:
        ret

board_font file '../charsets/fonts/cp866-6x9.raw'
kernel_label db 'Kernel', 0
app_label    db 'User', 0
default_path db '/BOARDLOG.TXT', 0
tinypad_path db '/PROGRAMS/TINYPAD.BIN', 0
save_ok      db 'Log saved.', 0
save_error   db 'Could not save log.', 0
view_error   db 'Could not open log in Tinypad.', 0

include '../common/fileio.inc'
include '../common/canvas.inc'
