; Native port of KolibriOS CPU's process list and terminate operation.
use64
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24, start - APP_BASE
        dq 0

include '../common/window.inc'
include '../common/system.inc'

SYS_PROCESS = 10
PROCESS_SELF = 1
TABLE_Y = 58
ROW_H = 18
REFRESH_TICKS = 50

virtual at 0x100600000
frame           rd CLIENT_W * CLIENT_H
snapshot        rb SYSTEM_MAX_PROCESSES * SYSTEM_PROCESS_SIZE
process_count   rd 1
selected        rd 1
selected_pid    rq 1
self_pid        rq 1
pending_pid     rq 1
last_refresh    rq 1
message         rq 1
decimal_text    rb 21
end virtual

start:
        cld
        mov     edi, PROCESS_SELF
        mov     eax, SYS_PROCESS
        syscall
        mov     [self_pid], rax
.refresh:
        call    load_processes
.paint:
        call    paint_processes
.key:
        mov     eax, SYS_READ_KEY
        syscall
        test    edx, edx
        jz      .poll
        test    edx, 0x80
        jnz     .key
        cmp     qword [pending_pid], 0
        jne     .confirm
        cmp     edx, 1                 ; Esc
        je      .exit
        mov     eax, [selected]
        cmp     edx, 0x148             ; Up
        je      .previous
        cmp     edx, 0x150             ; Down
        je      .next
        cmp     edx, 0x153             ; Delete
        jne     .key
        mov     rax, [selected_pid]
        test    rax, rax
        jz      .key
        cmp     rax, [self_pid]
        je      .key
        mov     [pending_pid], rax
        jmp     .paint
.previous:
        sub     eax, 1
        jc      .key
        jmp     .select
.next:
        inc     eax
        jmp     .select
.confirm:
        cmp     edx, 1
        je      .cancel
        cmp     edx, 0x1c              ; Enter
        jne     .key
        mov     rsi, [pending_pid]
        mov     qword [pending_pid], 0
        mov     edi, SYSTEM_TERMINATE
        mov     eax, SYS_SYSTEM
        syscall
        lea     rcx, [stop_requested]
        lea     rdx, [stop_failed]
        test    rax, rax
        cmovnz  rcx, rdx
        mov     [message], rcx
        jmp     .refresh
.cancel:
        mov     qword [pending_pid], 0
        jmp     .paint
.poll:
        mov     eax, SYS_POLL
        mov     edi, POLL_CLIENT
        syscall
        test    edx, POLL_PRESS
        jnz     .click
        mov     rcx, r8
        sub     rcx, [last_refresh]
        cmp     rcx, REFRESH_TICKS
        jb      .key
        mov     [last_refresh], r8
        call    load_processes
        call    paint_processes
        jmp     .key
.click:
        cmp     qword [pending_pid], 0
        jne     .key
        shr     eax, 16
        sub     eax, TABLE_Y
        jc      .key
        xor     edx, edx
        mov     ecx, ROW_H
        div     ecx
.select:
        cmp     eax, [process_count]
        jae     .key
        mov     [selected], eax
        imul    eax, SYSTEM_PROCESS_SIZE
        lea     rcx, [snapshot]
        mov     rax, [rcx + rax + SYSTEM_PROCESS_PID]
        mov     [selected_pid], rax
        mov     qword [message], 0
        jmp     .paint
.exit:
        xor     edi, edi
        mov     eax, SYS_EXIT
        syscall
        ud2

load_processes:
        mov     edi, SYSTEM_PROCESSES
        lea     rsi, [snapshot]
        mov     edx, SYSTEM_MAX_PROCESSES * SYSTEM_PROCESS_SIZE
        mov     eax, SYS_SYSTEM
        syscall
        xor     ecx, ecx
        test    rax, rax
        cmovs   eax, ecx
        mov     [process_count], eax
        mov     r8, [selected_pid]
        lea     rdx, [snapshot]
.search:
        cmp     ecx, eax
        jae     .first
        cmp     r8, [rdx + SYSTEM_PROCESS_PID]
        je      .found
        inc     ecx
        add     rdx, SYSTEM_PROCESS_SIZE
        jmp     .search
.first:
        xor     ecx, ecx
        xor     r8d, r8d
        test    eax, eax
        jz      .found
        lea     rdx, [snapshot]
        mov     r8, [rdx + SYSTEM_PROCESS_PID]
.found:
        mov     [selected], ecx
        mov     [selected_pid], r8
        ret

paint_processes:
        call    clear_canvas
        canvas_text 12, 12, COLOR_TITLE, heading
        canvas_text 12, 36, COLOR_MUTED, head_pid
        canvas_text 180, 36, COLOR_MUTED, head_name
        canvas_text 450, 36, COLOR_MUTED, head_threads
        canvas_text 535, 36, COLOR_MUTED, head_state
        xor     r12d, r12d
        lea     r13, [snapshot]
        mov     r14d, TABLE_Y
.row:
        cmp     r12d, [process_count]
        jae     .footer
        cmp     r12d, [selected]
        jne     .pid
        canvas_box 0, r14d, CLIENT_W, ROW_H - 1, COLOR_SELECTED
.pid:
        mov     rax, [r13 + SYSTEM_PROCESS_PID]
        lea     rdi, [decimal_text]
        call    format_decimal
        lea     r15d, [r14d + 1]
        canvas_text 12, r15d, COLOR_TEXT, decimal_text
        mov     edi, 180
        mov     esi, r15d
        mov     edx, COLOR_TEXT
        lea     rcx, [r13 + SYSTEM_PROCESS_NAME]
        call    draw_text
        mov     eax, [r13 + SYSTEM_PROCESS_THREADS]
        lea     rdi, [decimal_text]
        call    format_decimal
        canvas_text 450, r15d, COLOR_TEXT, decimal_text
        mov     eax, [r13 + SYSTEM_PROCESS_MODE]
        lea     rcx, [state_names]
        mov     rcx, [rcx + rax * 8]
        mov     edi, 535
        mov     esi, r15d
        mov     edx, COLOR_TEXT
        call    draw_text
        add     r13, SYSTEM_PROCESS_SIZE
        add     r14d, ROW_H
        inc     r12d
        jmp     .row
.footer:
        mov     rax, [pending_pid]
        test    rax, rax
        jz      .status
        lea     rdi, [decimal_text]
        call    format_decimal
        canvas_text 12, 262, COLOR_TITLE, confirm_text
        canvas_text 132, 262, COLOR_TITLE, decimal_text
        canvas_text 12, 295, COLOR_MUTED, confirm_keys
        jmp     present_canvas
.status:
        mov     rcx, [message]
        test    rcx, rcx
        jz      .controls
        mov     edi, 12
        mov     esi, 262
        mov     edx, COLOR_TITLE
        call    draw_text
.controls:
        canvas_text 12, 295, COLOR_MUTED, controls
        jmp     present_canvas

heading         db 'Process manager', 0
head_pid        db 'PID', 0
head_name       db 'Application', 0
head_threads    db 'Threads', 0
head_state      db 'Window', 0
confirm_text    db 'Terminate PID', 0
confirm_keys    db 'ENTER Confirm  ESC Cancel', 0
controls        db 'CLICK / UP / DOWN Select  DEL Terminate  ESC Close', 0
stop_requested  db 'Termination requested.', 0
stop_failed     db 'Process is no longer available.', 0
state_names     dq state_normal, state_max, state_min, state_closing, state_console
state_normal    db 'Normal', 0
state_max       db 'Maximized', 0
state_min       db 'Minimized', 0
state_closing   db 'Closing', 0
state_console   db 'Console', 0

include '../common/canvas.inc'
