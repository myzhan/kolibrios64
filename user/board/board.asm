; Native Debug Board for kernel diagnostics and application messages.
use64
include '../common/process.inc'
include '../common/tmpdisk.inc'
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24, start - APP_BASE
        dq PROCESS_IMAGE_LONG_ARGUMENTS

if defined CONSOLE_BOARD
WINDOW_CLIENT_WIDTH = 656
WINDOW_CLIENT_HEIGHT = 568
TEXT_CP866 = 1
else
WINDOW_CLIENT_WIDTH = 399
WINDOW_CLIENT_HEIGHT = 495
end if
include '../common/window.inc'
include '../common/screen.inc'
include '../common/events.inc'
include '../common/system.inc'
include '../common/console.inc'
include '../common/debuglog.inc'

SYS_MUTATE = 11
BOARD_COLS = 80
if defined CONSOLE_BOARD
include '../common/file-write.inc'
VISIBLE_COLS = BOARD_COLS
LINE_TOP = 32
LINE_H = 16
BOARD_ROWS = 32
BOARD_BOTH = 2
MODE_X = 432
MODE_W = 216
BOARD_X = (1024 - CLIENT_W) / 2
BOARD_Y = 64
else
VISIBLE_COLS = WINDOW_CLIENT_WIDTH / 6 - 4
LINE_TOP = 30
LINE_H = 10
BOARD_ROWS = 45
MODE_X = 296
MODE_W = 88
BOARD_X = 1024 - CLIENT_W
BOARD_Y = 32
end if
UPDATE_TICKS = 50

virtual at 0x100600000
frame          rd CLIENT_W * CLIENT_H
records        rb DEBUG_LOG_BYTES
export_text    rb DEBUG_LOG_RECORDS
if defined CONSOLE_BOARD
display_text   rb DEBUG_LOG_RECORDS * 2 + 1
else
display_text   rb DEBUG_LOG_RECORDS + 1
end if
line_offsets   rd DEBUG_LOG_RECORDS + 1
if defined CONSOLE_BOARD
line_source    rb DEBUG_LOG_RECORDS + 1
line_prefix    rd DEBUG_LOG_RECORDS + 1
save_status    rb 48
end if
path           rb PROCESS_PATH_BYTES
legacy_editor  rb 1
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
        jne     .argument
        push    rdi
        mov     edi, SYSTEM_TMPDISK
        mov     esi, TMPDISK_LIST
        mov     eax, SYS_SYSTEM
        syscall
        pop     rdi
        test    al, 1
        lea     rsi, [default_path]
        lea     rax, [temporary_path]
        cmovne  rsi, rax
        jmp     .copy_path
.argument:
        mov     rsi, rdi
.copy_path:
        lea     rdi, [path]
        mov     ecx, PROCESS_PATH_BYTES - 1
        call    copy_bounded_text
        mov     qword [sequence], -1
        mov     qword [saved_sequence], -1
if defined CONSOLE_BOARD
        mov     byte [mode], BOARD_BOTH
else
        mov     byte [mode], DEBUG_APPLICATION
        ; The existing desktop shortcut BOARD.BIN opens TinyPad. The
        ; upstream /SYS/DEVELOP/BOARD command opens /SYS/DEVELOP/CEDIT.
        mov     edi, PROCESS_EXEC_PATH
        lea     rsi, [records]
        mov     edx, PROCESS_PATH_BYTES
        mov     eax, SYS_PROCESS
        syscall
        cmp     rax, 4
        jl      .title
        lea     rcx, [records]
        mov     eax, [rcx + rax - 4]
        or      eax, 0x20202000
        cmp     eax, '.bin'
        sete    [legacy_editor]
.title:
end if
        mov     edi, SYSTEM_WINDOW_TITLE
        lea     rsi, [caption]
        mov     edx, caption_end - caption
        mov     eax, SYS_SYSTEM
        syscall
        call    already_open
        jc      .quit
        mov     edi, SYSTEM_WINDOW_CLOSE_EVENTS
        mov     esi, 1
        mov     eax, SYS_SYSTEM
        syscall
        mov     edi, SYSTEM_WINDOW_PLACE
        mov     esi, CLIENT_W or (CLIENT_H shl 16)
        mov     edx, BOARD_X or (BOARD_Y shl 16)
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
        mov     edi, EVENT_MASK or EVENT_SCROLL or EVENT_WINDOW_CLOSE
        mov     esi, UPDATE_TICKS
        mov     eax, SYS_WAIT_EVENT
        syscall
        test    eax, EVENT_WINDOW_CLOSE
        jnz     .exit
        test    eax, EVENT_SCROLL
        jnz     .wheel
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
        sub     ecx, MODE_X
        cmp     ecx, MODE_W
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
        cmp     edx, 0x148
        je      .up
        cmp     edx, 0x150
        je      .down
        cmp     edx, 0x147
        je      .head
if ~ defined CONSOLE_BOARD
        cmp     edx, 0x14d
        je      .right
        cmp     edx, 0x14b
        je      .left
end if
        cmp     edx, 0x149
        je      .page_up
        cmp     edx, 0x151
        je      .page_down
        cmp     edx, 0x14f
        je      .tail
        jmp     .wait
.switch:
if defined CONSOLE_BOARD
        movzx   eax, byte [mode]
        lea     rcx, [next_mode]
        mov     al, [rcx + rax]
        mov     [mode], al
else
        xor     byte [mode], 1
end if
.mode_changed:
        mov     dword [scroll], 0
        call    index_lines
        jmp     .paint
.up:
        mov     eax, 1
        jmp     .scroll
.down:
        mov     rax, -1
        jmp     .scroll
.wheel:
        mov     edi, SYSTEM_POINTER_SCROLL
        mov     eax, SYS_SYSTEM
        syscall
        imul    rax, 3
.scroll:
        movsxd  rdx, dword [scroll]
        add     rax, rdx
        js      .tail
        mov     [scroll], eax
        jmp     .paint
.head:
        mov     eax, [line_count]
        mov     [scroll], eax
        jmp     .paint
if ~ defined CONSOLE_BOARD
.right:
        mov     dword [first_column], BOARD_COLS - VISIBLE_COLS
        jmp     .paint
.left:
        mov     dword [first_column], 0
        jmp     .paint
end if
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
if defined CONSOLE_BOARD
        call    save_if_changed
else
        call    save_log
end if
        jmp     .paint
.open:
        call    refresh
        call    index_lines
if defined CONSOLE_BOARD
        call    save_if_changed
else
        call    save_log
end if
        test    eax, eax
        jnz     .paint
        lea     rsi, [editor_path]
if ~ defined CONSOLE_BOARD
        cmp     byte [legacy_editor], 0
        je      .launch_editor
        lea     rsi, [tinypad_path]
.launch_editor:
end if
        mov     edi, PROCESS_SPAWN_CHECKED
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

; Prefer the already running instance with the lowest PID.
already_open:
        mov     edi, PROCESS_SELF
        mov     eax, SYS_PROCESS
        syscall
        mov     r12, rax
        mov     edi, SYSTEM_PROCESSES
        lea     rsi, [records]
        mov     edx, SYSTEM_MAX_PROCESSES * SYSTEM_PROCESS_SIZE
        mov     eax, SYS_SYSTEM
        syscall
        test    eax, eax
        jle     .new
        mov     r8d, eax
        lea     r9, [records]
.record:
        cmp     qword [r9 + SYSTEM_PROCESS_PID], r12
        jae     .next
        cmp     dword [r9 + SYSTEM_PROCESS_MODE], SYSTEM_PROCESS_CLOSING
        je      .next
        ; Menu launches carry the configured task name. Run and other
        ; tools use the executable basename, independent of window title.
        lea     rsi, [r9 + SYSTEM_PROCESS_NAME]
        lea     rdi, [caption]
        mov     ecx, caption_end - caption + 1
        repe    cmpsb
        je      .old
        lea     rsi, [r9 + SYSTEM_PROCESS_NAME]
        lea     rdi, [program_name]
        mov     ecx, program_end - program_name
.name:
        lodsb
        or      al, 0x20
        scasb
        jne     .next
        loop    .name
        cmp     byte [rsi], 0
        je      .old
        mov     eax, [rsi]
        or      eax, 0x20202000
        cmp     eax, '.bin'
        jne     .next
        cmp     byte [rsi+4], 0
        je      .old
.next:
        add     r9, SYSTEM_PROCESS_SIZE
        dec     r8d
        jnz     .record
.new:
        clc
        ret
.old:
        stc
        ret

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
        call    classify_lines
        mov     eax, 1
        ret
.unchanged:
        xor     eax, eax
        ret

; Original 63.1 writers also use a textual kernel prefix. Classify
; only at an actual line boundary, never at a screen wrap or mid-line.
; Each refresh supplies the whole snapshot, including prefixes split
; over several writes. Only the display tags change, not the log bytes.
classify_lines:
        lea     rsi, [records]
        mov     ecx, [record_count]
        mov     r8d, -1                 ; previous physical source
        xor     edx, edx                ; current display source
.next:
        test    ecx, ecx
        jz      .done
        dec     ecx
        lodsw
        cmp     al, r8b
        je      .tag
        mov     r8b, al
        mov     dl, al
        cmp     al, DEBUG_APPLICATION
        jne     .tag
        cmp     ah, 'K'
        jne     .tag
if defined CONSOLE_BOARD
        cmp     ecx, 2
        jb      .tag
        cmp     dword [rsi], DEBUG_APPLICATION or (':' shl 8) or (DEBUG_APPLICATION shl 16) or (' ' shl 24)
        je      .kernel                 ; K: followed by a space
        cmp     dword [rsi], DEBUG_APPLICATION or (' ' shl 8) or (DEBUG_APPLICATION shl 16) or (':' shl 24)
        jne     .tag
else
        cmp     ecx, 3
        jb      .tag
        cmp     dword [rsi], DEBUG_APPLICATION or (' ' shl 8) or (DEBUG_APPLICATION shl 16) or (':' shl 24)
        jne     .tag
        cmp     word [rsi+4], DEBUG_APPLICATION or (' ' shl 8)
        jne     .tag
end if
.kernel:
        mov     dl, DEBUG_KERNEL
.tag:
        mov     [rsi-2], dl
        cmp     ah, 10
        jne     .next
        mov     r8d, -1
        jmp     .next
.done:
        ret

; Collect lines and their offsets for paging.
index_lines:
        lea     rsi, [records]
        lea     rdi, [display_text]
        lea     r8, [line_offsets]
if defined CONSOLE_BOARD
        lea     rbx, [line_source]
        lea     r12, [line_prefix]
        xor     r14d, r14d              ; first physical row of a logical message
end if
        mov     dword [r8], 0
        mov     ecx, [record_count]
        xor     edx, edx                 ; row index
        xor     r9d, r9d                 ; column
.next_record:
        test    ecx, ecx
        jz      .done
        dec     ecx
        lodsw
if defined CONSOLE_BOARD
        movzx   r10d,al
        cmp     byte [mode], BOARD_BOTH
        je      .visible_source
end if
        cmp     al, [mode]
        jne     .next_record
.visible_source:
        mov     al, ah
        cmp     al, 13
        je      .next_record
        cmp     al, 10
        je      .new_line
        test    al, al
        jnz     .column
        mov     al, ' '
.column:
if defined CONSOLE_BOARD
        movzx   r11d, al
        test    r9d, r9d
        jz      .first
        cmp     r10b, [rbx + rdx]
        jne     .source_changed
        cmp     r9d, BOARD_COLS
        jb      .append
        call    .line_end
        jmp     .first
.source_changed:
        call    .line_end
        mov     r14d, edx
.first:
        mov     eax, [r8 + r14 * 4]
        mov     [r12 + rdx * 4], eax
        mov     [rbx + rdx], r10b
        mov     eax, r11d
else
        cmp     r9d, BOARD_COLS
        jb      .append
        ; The original cursor stops in column 80 until a newline.
        mov     [rdi - 1], al
        jmp     .next_record
end if
.append:
        stosb
        inc     r9d
        jmp     .next_record
.new_line:
        call    .line_end
if defined CONSOLE_BOARD
        mov     r14d, edx
end if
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
        xor     eax, eax
        ret

save_log:
        mov     ecx, [record_count]
        lea     rsi, [records + 1]
if defined CONSOLE_BOARD
        mov     rax, [sequence]
        sub     rax, [saved_sequence]
        cmp     rax, rcx
        cmova   rax, rcx
        sub     ecx, eax
        lea     rsi, [rsi + rcx * 2]
        mov     ecx, eax
end if
        mov     r10d, ecx
        lea     rdi, [export_text]
        test    ecx, ecx
        jz      .write
.byte:
        mov     al, [rsi]
        stosb
        add     rsi, 2
        dec     ecx
        jnz     .byte
.write:
if defined CONSOLE_BOARD
        mov     edi, MUTATE_APPEND_FILE
else
        xor     edi, edi                 ; replace or create
end if
        lea     rsi, [path]
        lea     rdx, [export_text]
        mov     eax, SYS_MUTATE
        syscall
        lea     rcx, [save_error]
        test    eax, eax
if defined CONSOLE_BOARD
        jnz     .write_error
else
        jnz     .status
end if
        mov     rdx, [sequence]
        mov     [saved_sequence], rdx
        lea     rcx, [save_ok]
.status:
        mov     [message], rcx
        ret
if defined CONSOLE_BOARD
.write_error:
        mov     r12, rax
        mov     rsi, rcx
        lea     rdi, [save_status]
        mov     ecx, save_error_end - save_error
        rep     movsb
        mov     rax, r12
        test    rax, rax
        jns     .code
        mov     byte [rdi], '-'
        inc     rdi
        neg     rax
.code:
        call    format_decimal
        lea     rcx, [save_status]
        mov     rax, r12
        jmp     .status
end if

draw_board:
if defined CONSOLE_BOARD
        call    clear_canvas
        canvas_text 8, 4, COLOR_TEXT, controls
        canvas_box MODE_X, 2, MODE_W, 22, COLOR_SELECTED
        movzx   eax, byte [mode]
        lea     rcx, [mode_labels]
        mov     rcx, [rcx + rax * 8]
else
        canvas_box 0, 0, CLIENT_W, CLIENT_H, 0xffffff
        canvas_box MODE_X, 2, MODE_W, 20, COLOR_SELECTED
        lea     rcx, [kernel_label]
        lea     rax, [app_label]
        cmp     byte [mode], DEBUG_APPLICATION
        cmove   rcx, rax
end if
        mov     edi, MODE_X + 4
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
if defined CONSOLE_BOARD
        call    log_line_color
        mov     edi, 8
        call    draw_text
else
        call    draw_log_line
end if
        inc     r12d
        add     r13d, LINE_H
        cmp     r13d, LINE_TOP + BOARD_ROWS * LINE_H
        jb      .line
.footer:
        mov     edi, 12
if defined CONSOLE_BOARD
        mov     esi, 550
        mov     edx, COLOR_MUTED
else
        mov     esi, 479
        mov     edx, 0x4b5563
end if
        mov     rcx, [message]
        test    rcx, rcx
        jz      present_canvas
        call    draw_text
        jmp     present_canvas

if defined CONSOLE_BOARD
; Color by the actual kernel source or by the application's severity prefix.
log_line_color:
        mov     edx, 0xffff55
        lea     r8, [line_source]
        cmp     byte [r8 + r12], DEBUG_KERNEL
        je      .done
        mov     edx, COLOR_TEXT
        ; Wrapped rows inherit their logical line's severity. Even when
        ; the first row has scrolled away, the original prefix is indexed.
        lea     r8, [line_prefix]
        mov     eax, [r8 + r12 * 4]
        lea     r8, [display_text]
        cmp     byte [r8 + rax + 1], ':'
        jne     .done
        movzx   eax, byte [r8 + rax]
        lea     r8, [severities]
.find:
        cmp     byte [r8], 0
        je      .done
        cmp     al, [r8]
        je      .match
        add     r8, 5
        jmp     .find
.match:
        mov     edx, [r8+1]
.done:
        ret

severities:
        db 'L'
        dd 0xffffff
        db 'I'
        dd 0x55ffff
        db 'W'
        dd 0xff55ff
        db 'E'
        dd 0xff5555
        db 'S'
        dd 0x55ff55
        db 0
program_name db 'dbgboard'
program_end:
caption db 'Console Board'
caption_end db 0
controls db 'Tab  Mode    F2  Open log', 0
next_mode db BOARD_BOTH, DEBUG_KERNEL, DEBUG_APPLICATION
mode_labels dq kernel_label, app_label, both_label
both_label db 'Both', 0
default_path db '/CONSOLE.LOG', 0
else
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
default_path db '/BOARDLOG.TXT', 0
program_name db 'board'
program_end:
caption db 'Debug Board'
caption_end db 0
tinypad_path db '/SYS/TINYPAD', 0
end if
temporary_path db '/tmp0/BOARDLOG.TXT', 0
editor_path db '/SYS/DEVELOP/CEDIT', 0
view_error db 'Could not open the log editor.', 0
kernel_label db 'Kernel', 0
app_label    db 'User', 0
save_ok      db 'Log saved.', 0
if defined CONSOLE_BOARD
save_error   db 'Could not save log. Error '
save_error_end:
else
save_error   db 'Could not save log.', 0
end if

include '../common/fileio.inc'
include '../common/canvas.inc'
