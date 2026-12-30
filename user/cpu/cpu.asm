; Native port of programs/system/cpu/cpu.asm. The main table keeps the
; K64 process actions. Tab expands one process into its live native slots.
use64
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24,start-APP_BASE
        dq 0

LINE_EDIT_UTF8 = 1
TEXT_UNICODE_UTF8 = 1
HTTP_UNICODE_KEYS = 1
FIELD_COLUMNS = 32
FIELD_WIDTH = FIELD_COLUMNS*8+18
RUN_X = 12+FIELD_WIDTH
include '../common/window.inc'
include '../common/screen.inc'
include '../common/clipboard.inc'
include '../common/system.inc'
include '../common/events.inc'
include '../common/process.inc'
include '../common/thread-info.inc'

SYS_PROCESS = 10
TABLE_Y = 58
ROW_H = 18
VISIBLE = 11
REFRESH_TICKS = 50
ROW_BYTES = SYSTEM_PROCESS_RUNTIME_SIZE
assert SYSTEM_MAX_PROCESSES <= VISIBLE
WORKER_TID = THREAD_INFO_SIZE
WORKER_SLOT = WORKER_TID+8
WORKER_BYTES = WORKER_SLOT+8

virtual at 0x100600000
frame           rd CLIENT_W*CLIENT_H
snapshot        rb SYSTEM_MAX_PROCESSES*ROW_BYTES
previous        rb SYSTEM_MAX_PROCESSES*ROW_BYTES
records         rb PROCESS_THREAD_LIMIT*WORKER_BYTES
info            rb THREAD_INFO_SIZE
usage           rd SYSTEM_MAX_PROCESSES
process_count   rd 1
old_count       rd 1
last_tsc        rq 1
cpus            rq 1
budget          rq 1
selected        rd 1
selected_pid    rq 1
self_pid        rq 1
pending_pid     rq 1
deadline        rq 1
message         rq 1
thread_view     rb 1
thread_count    rd 1
thread_row      rd 1
first_row       rd 1
selected_tid    rq 1
decimal_text    rb 21
include_system  rb 1
editing         rb 1
program_path    rb PROCESS_PATH_BYTES
input_len       rd 1
cursor          rd 1
first_col       rd 1
field_column    rd 1
select_all      rb 1
control_down    rb 1
name_view       rb FIELD_COLUMNS*4+1
paste_buffer    rb COMMAND_PASTE_BYTES
paste_scratch   rb COMMAND_PASTE_BYTES
end virtual

start:
        cld
        lea     rsi,[launcher]
        lea     rdi,[program_path]
        mov     ecx,launcher.end-launcher
        rep movsb
        lea     rsi,[program_path]
        call    field_from_string
        mov     edi,PROCESS_SELF
        mov     eax,SYS_PROCESS
        syscall
        mov     [self_pid],rax
.refresh:
        call    load_processes
        mov     edi,SYSTEM_UPTIME
        mov     eax,SYS_SYSTEM
        syscall
        add     rdx,REFRESH_TICKS
        mov     [deadline],rdx
.paint:
        call    paint_processes
.wait:
        ; Keep an absolute deadline so key repeat cannot starve samples.
        mov     edi,SYSTEM_UPTIME
        mov     eax,SYS_SYSTEM
        syscall
        mov     rsi,[deadline]
        sub     rsi,rdx
        jbe     .refresh
        mov     edi,EVENT_MASK or EVENT_AUX_POINTER
        mov     eax,SYS_WAIT_EVENT
        syscall
        test    eax,eax
        jz      .refresh
        test    eax,EVENT_KEY
        jz      .pointer
        call    http_read_key
        test    edx,edx
        jz      .wait
        test    edx,0x80
        jnz     .wait
        cmp     qword [pending_pid],0
        jne     .confirm
        cmp     byte [editing],0
        jne     .edit_key
        cmp     edx,0x3c               ; F2
        je      .focus
        cmp     edx,1
        je      .exit
        cmp     edx,0x0f               ; Tab
        je      .toggle
        cmp     edx,0x1c               ; Enter
        je      .open
        cmp     edx,0x11c
        je      .open
        cmp     edx,0x153              ; Delete
        je      .delete
        mov     eax,[selected]
        cmp     byte [thread_view],0
        cmovne  eax,[thread_row]
        cmp     edx,0x148
        je      .up
        cmp     edx,0x150
        je      .down
        cmp     edx,0x149
        je      .page_up
        cmp     edx,0x151
        je      .page_down
        cmp     edx,0x147
        je      .home
        cmp     edx,0x14f
        jne     .wait
        mov     eax,PROCESS_THREAD_LIMIT
        jmp     .clamp
.up:
        sub     eax,1
        jnc     .choose
        jmp     .wait
.down:
        inc     eax
        jmp     .choose
.page_up:
        sub     eax,VISIBLE
        jnc     .choose
.home:
        xor     eax,eax
        jmp     .choose
.page_down:
        add     eax,VISIBLE
.clamp:
        mov     ecx,[process_count]
        cmp     byte [thread_view],0
        cmovne  ecx,[thread_count]
        dec     ecx
        cmp     eax,ecx
        cmova   eax,ecx
.choose:
        xor     ebx,ebx
        jmp     .select
.delete:
        ; The kernel terminates a whole PID, never just a worker.
        cmp     byte [thread_view],0
        jne     .wait
        mov     rax,[selected_pid]
        test    rax,rax
        jz      .wait
        cmp     rax,[self_pid]
        je      .wait
        imul    ecx,[selected],ROW_BYTES
        lea     rdx,[snapshot]
        cmp     dword [rdx+rcx+SYSTEM_PROCESS_MODE],SYSTEM_PROCESS_CLOSING
        je      .wait
        mov     [pending_pid],rax
        jmp     .paint
.confirm:
        cmp     edx,1
        je      .cancel
        cmp     edx,0x1c
        jne     .wait
        mov     rsi,[pending_pid]
        mov     qword [pending_pid],0
        mov     edi,SYSTEM_TERMINATE
        mov     eax,SYS_SYSTEM
        syscall
        lea     rcx,[stop_requested]
        lea     rdx,[stop_failed]
        test    rax,rax
        cmovnz  rcx,rdx
        mov     [message],rcx
        jmp     .refresh
.cancel:
        mov     qword [pending_pid],0
        jmp     .paint
.toggle:
        cmp     qword [selected_pid],0
        je      .wait
        mov     qword [message],0
        xor     byte [thread_view],1
        jz      .paint
        mov     qword [selected_tid],0
        call    load_threads
        jmp     .paint
.edit_key:
        cmp     edx,1
        je      .blur
        cmp     edx,0x0f
        je      .blur
        cmp     dl,0x1c
        je      .run
        mov     qword [message],0
        lea     rdi,[program_path]
        mov     r9d,PROCESS_PATH_BYTES-1
        call    http_field_key
        jmp     .paint
.focus:
        cmp     byte [thread_view],0
        jne     .wait
        mov     byte [editing],1
        mov     qword [message],0
        lea     rsi,[program_path]
        call    field_from_string
        jmp     .paint
.blur:
        mov     byte [editing],0
        mov     qword [message],0
        jmp     .paint
.run:
        ; Like file_start, the whole edit box is one executable path.
        ; In particular, spaces in a filename do not begin an argument.
        lea     rsi,[program_path]
        call    start_application
        js      .run_failed
        mov     byte [editing],0
        mov     qword [message],0
        jmp     .refresh
.run_failed:
        lea     rax,[run_failed]
        jmp     .notice
.reboot:
        ; sys_reboot in the original CPU starts END, which owns the
        ; confirmation and cancellation logic. Only quit after handoff.
        lea     rsi,[end_path]
        call    start_application
        jns     .exit
        lea     rax,[end_failed]
        jmp     .notice
.pointer:
        mov     eax,SYS_POLL
        mov     edi,POLL_CLIENT
        syscall
        cmp     qword [pending_pid],0
        jne     .wait
        test    edx,POLL_PRESS or POLL_RIGHT_PRESS
        jz      .wait
        mov     ebx,edx
        movzx   ecx,ax
        shr     eax,16
        cmp     byte [thread_view],0
        jne     .table
        test    ebx,POLL_PRESS
        jz      .table
        cmp     eax,8
        jb      .wait
        cmp     eax,31
        jae     .field
        cmp     ecx,330
        jb      .wait
        cmp     ecx,475
        jae     .button
        xor     byte [include_system],1
        mov     byte [editing],0
        mov     qword [message],0
        jmp     .refresh
.button:
        cmp     ecx,487
        jb      .wait
        cmp     ecx,628
        jb      .reboot
        jmp     .wait
.field:
        cmp     eax,289
        jb      .table
        cmp     eax,314
        jae     .wait
        cmp     ecx,RUN_X
        jb      .input
        cmp     ecx,RUN_X+56
        jb      .run
        jmp     .wait
.input:
        sub     ecx,12
        jc      .wait
        cmp     ecx,FIELD_WIDTH
        jae     .wait
        cmp     byte [editing],0
        je      .focus
        shr     ecx,3
        lea     rdi,[program_path]
        call    http_field_position
        mov     [cursor],ecx
        mov     byte [select_all],0
        jmp     .paint
.table:
        sub     eax,TABLE_Y
        jc      .wait
        xor     edx,edx
        mov     ecx,ROW_H
        div     ecx
        cmp     eax,VISIBLE
        jae     .wait
        cmp     byte [thread_view],0
        je      .select
        add     eax,[first_row]
.select:
        cmp     byte [thread_view],0
        je      .process
        cmp     eax,[thread_count]
        jae     .wait
        call    select_thread
        jmp     .action
.process:
        cmp     eax,[process_count]
        jae     .wait
        mov     byte [editing],0
        mov     [selected],eax
        imul    eax,ROW_BYTES
        lea     rcx,[snapshot]
        mov     rax,[rcx+rax+SYSTEM_PROCESS_PID]
        mov     [selected_pid],rax
.action:
        mov     qword [message],0
        test    ebx,POLL_RIGHT_PRESS
        jz      .paint
.open:
        ; Pass a lifetime identifier. A freed slot can be reused while
        ; the viewer is loading, even if it was live at the last refresh.
        mov     rax,[selected_tid]
        cmp     byte [thread_view],0
        jne     .launch
        mov     rsi,[selected_pid]
        test    rsi,rsi
        jz      .wait
        mov     rdx,-1
        lea     r10,[info]
        mov     edi,SYSTEM_THREAD_INFO
        mov     eax,SYS_SYSTEM
        syscall
        test    rax,rax
        jnz     .gone
        mov     rax,rdx
.launch:
        test    rax,rax
        jz      .gone
        lea     rdi,[decimal_text]
        call    format_decimal
        lea     rsi,[tinfo_path]
        lea     rdx,[decimal_text]
        mov     edi,PROCESS_SPAWN_CHECKED
        mov     eax,SYS_PROCESS
        syscall
        mov     qword [message],0
        test    rax,rax
        jns     .paint
        lea     rax,[open_failed]
        jmp     .notice
.gone:
        lea     rax,[stop_failed]
.notice:
        mov     [message],rax
        jmp     .paint
.exit:
        xor     edi,edi
        mov     eax,SYS_EXIT
        syscall
        ud2

start_application:
        xor     edx,edx
        mov     edi,PROCESS_SPAWN_CHECKED
        mov     eax,SYS_PROCESS
        syscall
        test    rax,rax
        ret

; Check the original CPU system names, accepting lower-case paths too.
; Compact visible rows before PID selection and accounting. Keep the
; timestamp in RDX and online CPU count in R9 intact.
filter_system:
        cmp     byte [include_system],0
        jne     .done
        mov     r11d,eax
        test    eax,eax
        jz      .done
        lea     rsi,[snapshot]
        mov     rdi,rsi
        xor     eax,eax
.row:
        cmp     byte [rsi+SYSTEM_PROCESS_NAME],'@'
        je      .hide
        mov     ecx,[rsi+SYSTEM_PROCESS_NAME]
        or      ecx,0x20202020
        cmp     cx,'os'
        jne     .long
        cmp     byte [rsi+SYSTEM_PROCESS_NAME+2],0
        je      .hide
        jmp     .keep
.long:
        cmp     ecx,'icon'
        je      .check
        cmp     ecx,'idle'
        jne     .keep
.check:
        cmp     byte [rsi+SYSTEM_PROCESS_NAME+4],0
        je      .hide
.keep:
        mov     ecx,ROW_BYTES/8
        rep movsq
        inc     eax
        jmp     .next
.hide:
        add     rsi,ROW_BYTES
.next:
        dec     r11d
        jnz     .row
.done:
        ret

; SYSTEM_PROCESS_RUNTIME samples cumulative scheduled TSC cycles for each
; PID, plus the wall TSC and CPU count. Use the same SMP denominator as
; Sysmon. Products for percentages can exceed 64 bits on long uptimes.
load_processes:
        mov     edi,SYSTEM_PROCESS_RUNTIME
        lea     rsi,[snapshot]
        mov     edx,SYSTEM_MAX_PROCESSES*ROW_BYTES
        mov     eax,SYS_SYSTEM
        syscall
        cmp     rax,SYSTEM_MAX_PROCESSES
        ja      .out
        call    filter_system
        mov     [process_count],eax
        mov     qword [budget],0
        mov     rax,rdx
        sub     rax,[last_tsc]
        mov     [last_tsc],rdx
        jbe     .reset
        cmp     r9,[cpus]
        jne     .reset
        mul     r9
        test    rdx,rdx
        jnz     .reset
        mov     [budget],rax
.reset:
        mov     [cpus],r9
        xor     r12d,r12d
        lea     r13,[snapshot]
        lea     r14,[usage]
        mov     dword [selected],-1
.row:
        cmp     r12d,[process_count]
        jae     .save
        mov     r8,[r13+SYSTEM_PROCESS_PID]
        cmp     r8,[selected_pid]
        jne     .usage
        mov     [selected],r12d
.usage:
        mov     dword [r14],-1          ; no valid sample yet
        mov     r9,[budget]
        test    r9,r9
        jz      .next
        lea     rsi,[previous]
        mov     ecx,[old_count]
.lookup:
        test    ecx,ecx
        jz      .next
        cmp     r8,[rsi+SYSTEM_PROCESS_PID]
        je      .delta
        add     rsi,ROW_BYTES
        dec     ecx
        jmp     .lookup
.delta:
        mov     rax,[r13+SYSTEM_PROCESS_CYCLES]
        sub     rax,[rsi+SYSTEM_PROCESS_CYCLES]
        jc      .next
        cmp     rax,r9
        cmova   rax,r9
        mov     ecx,1000
        mul     rcx
        div     r9
        mov     [r14],eax
.next:
        add     r14,4
        add     r13,ROW_BYTES
        inc     r12d
        jmp     .row
.save:
        mov     [old_count],r12d
        imul    ecx,r12d,ROW_BYTES/8
        lea     rsi,[snapshot]
        lea     rdi,[previous]
        rep movsq
        cmp     dword [selected],-1
        jne     .keep
        ; A target may have exited while confirmation was pending.
        ; Never leave a confirmation banner above its replacement.
        cmp     qword [pending_pid],0
        je      .first
        mov     qword [pending_pid],0
        lea     rax,[stop_failed]
        mov     [message],rax
.first:
        mov     dword [selected],0
        mov     byte [thread_view],0
        xor     eax,eax
        test    r12d,r12d
        jz      .empty
        mov     rax,qword [snapshot+SYSTEM_PROCESS_PID]
.empty:
        mov     [selected_pid],rax
.keep:
        cmp     byte [thread_view],0
        jne     load_threads
.out:
        ret

; Query every local index. Live worker IDs need not be contiguous.
load_threads:
        xor     r12d,r12d
        xor     r13d,r13d
        lea     r14,[records]
        mov     dword [thread_row],0
.next:
        mov     edi,SYSTEM_THREAD_INFO
        mov     rsi,[selected_pid]
        mov     edx,r12d
        mov     r10,r14
        mov     eax,SYS_SYSTEM
        syscall
        test    rax,rax
        jnz     .advance
        mov     [r14+WORKER_TID],rdx
        mov     rsi,rdx
        mov     edi,PROCESS_THREAD_SLOT
        mov     eax,SYS_PROCESS
        syscall
        test    rax,rax
        jle     .advance
        mov     [r14+WORKER_SLOT],rax
        mov     rax,[r14+WORKER_TID]
        cmp     rax,[selected_tid]
        jne     .append
        mov     [thread_row],r13d
.append:
        add     r14,WORKER_BYTES
        inc     r13d
.advance:
        inc     r12d
        cmp     r12d,PROCESS_THREAD_LIMIT
        jb      .next
        mov     [thread_count],r13d
        test    r13d,r13d
        jnz     .found
        mov     qword [selected_tid],0
        ret
.found:
        mov     eax,[thread_row]
select_thread:
        mov     [thread_row],eax
        xor     edx,edx
        cmp     eax,VISIBLE
        jb      .page
        mov     edx,VISIBLE
.page:
        mov     [first_row],edx
        imul    eax,WORKER_BYTES
        lea     rdx,[records]
        mov     rax,[rdx+rax+WORKER_TID]
        mov     [selected_tid],rax
        ret

macro number x,y
        lea     rdi,[decimal_text]
        call    format_decimal
        canvas_text x,y,COLOR_TEXT,decimal_text
end macro

paint_processes:
        call    clear_canvas
        canvas_text 12,12,COLOR_TITLE,heading
        canvas_text 180,12,COLOR_MUTED,online
        mov     rax,[cpus]
        number 284,12
        cmp     byte [thread_view],0
        jne     .threads
        canvas_text 12,36,COLOR_MUTED,head_pid
        canvas_text 180,36,COLOR_MUTED,head_name
        canvas_text 328,36,COLOR_MUTED,head_load
        canvas_text 388,36,COLOR_MUTED,head_mem
        canvas_text 484,36,COLOR_MUTED,head_threads
        canvas_text 554,36,COLOR_MUTED,head_state
        xor     r12d,r12d
        lea     r13,[snapshot]
        mov     r14d,TABLE_Y
.row:
        cmp     r12d,[process_count]
        jae     .footer
        cmp     r12d,[selected]
        jne     .pid
        canvas_box 0,r14d,CLIENT_W,ROW_H-1,COLOR_SELECTED
.pid:
        lea     r15d,[r14d+1]
        mov     rax,[r13+SYSTEM_PROCESS_PID]
        number 12,r15d
        mov     byte [r13+SYSTEM_PROCESS_NAME+17],0
        mov     edi,180
        mov     esi,r15d
        mov     edx,COLOR_TEXT
        lea     rcx,[r13+SYSTEM_PROCESS_NAME]
        call    draw_text
        lea     rdx,[usage]
        mov     eax,[rdx+r12*4]
        cmp     eax,-1
        je      .unknown
        xor     edx,edx
        mov     ecx,10
        div     ecx
        push    rdx
        lea     rdi,[decimal_text]
        call    format_decimal
        pop     rdx
        add     dl,'0'
        mov     byte [rdi-1],'.'
        mov     [rdi],dl
        mov     byte [rdi+1],0
        canvas_text 328,r15d,COLOR_TEXT,decimal_text
        jmp     .memory
.unknown:
        canvas_text 328,r15d,COLOR_MUTED,no_sample
.memory:
        mov     rax,[r13+SYSTEM_PROCESS_PRIVATE_KIB]
        number 388,r15d
        mov     eax,[r13+SYSTEM_PROCESS_THREADS]
        number 484,r15d
        mov     eax,[r13+SYSTEM_PROCESS_MODE]
        lea     rcx,[state_names]
        mov     rcx,[rcx+rax*8]
        mov     edi,554
        mov     esi,r15d
        mov     edx,COLOR_TEXT
        call    draw_text
        add     r13,ROW_BYTES
        add     r14d,ROW_H
        inc     r12d
        jmp     .row
.threads:
        canvas_text 328,12,COLOR_MUTED,thread_pid
        mov     rax,[selected_pid]
        number 428,12
        canvas_text 12,36,COLOR_MUTED,head_slot
        canvas_text 72,36,COLOR_MUTED,head_index
        canvas_text 136,36,COLOR_MUTED,head_tid
        canvas_text 312,36,COLOR_MUTED,head_priority
        canvas_text 398,36,COLOR_MUTED,head_cycles
        canvas_text 568,36,COLOR_MUTED,head_status
        mov     r12d,[first_row]
        imul    eax,r12d,WORKER_BYTES
        lea     r13,[records]
        add     r13,rax
        mov     r14d,TABLE_Y
.worker:
        cmp     r12d,[thread_count]
        jae     .footer
        cmp     r14d,TABLE_Y+VISIBLE*ROW_H
        jae     .footer
        cmp     r12d,[thread_row]
        jne     .slot
        canvas_box 0,r14d,CLIENT_W,ROW_H-1,COLOR_SELECTED
.slot:
        lea     r15d,[r14d+1]
        mov     rax,[r13+WORKER_SLOT]
        number 12,r15d
        mov     eax,[r13+THREAD_INFO_ID]
        number 72,r15d
        mov     rax,[r13+WORKER_TID]
        number 136,r15d
        mov     eax,[r13+THREAD_INFO_PRIORITY]
        number 312,r15d
        mov     rax,[r13+THREAD_INFO_CYCLES]
        number 398,r15d
        mov     eax,[r13+THREAD_INFO_STATE]
        lea     rcx,[thread_states]
        mov     rcx,[rcx+rax*8]
        mov     edi,568
        mov     esi,r15d
        mov     edx,COLOR_TEXT
        call    draw_text
        add     r13,WORKER_BYTES
        add     r14d,ROW_H
        inc     r12d
        jmp     .worker
.footer:
        mov     rax,[pending_pid]
        test    rax,rax
        jz      .status
        lea     rdi,[decimal_text]
        call    format_decimal
        canvas_text 12,262,COLOR_TITLE,confirm_text
        canvas_text 132,262,COLOR_TITLE,decimal_text
        canvas_text 12,295,COLOR_MUTED,confirm_keys
        jmp     present_canvas
.status:
        mov     rcx,[message]
        test    rcx,rcx
        jz      .details
        mov     edi,12
        mov     esi,262
        mov     edx,COLOR_TITLE
        call    draw_text
        jmp     .controls
.details:
        cmp     qword [selected_pid],0
        je      .controls
        imul    eax,[selected],ROW_BYTES
        lea     r13,[snapshot]
        add     r13,rax
        canvas_text 12,262,COLOR_MUTED,head_cycles
        mov     rax,[r13+SYSTEM_PROCESS_CYCLES]
        number 104,262
        canvas_text 300,262,COLOR_MUTED,private_bytes
        mov     rax,[r13+SYSTEM_PROCESS_PRIVATE_KIB]
        shl     rax,10
        number 428,262
.controls:
        cmp     byte [thread_view],0
        jne     .thread_keys
        canvas_box 330,8,145,23,COLOR_PANEL
        canvas_text 338,12,COLOR_TEXT,show_system
        cmp     byte [include_system],0
        je      .off
        canvas_text 346,12,COLOR_TITLE,checked
.off:
        canvas_box 487,8,141,23,COLOR_PANEL
        canvas_text 505,12,COLOR_TITLE,reboot_label
        canvas_box RUN_X,289,56,25,COLOR_SELECTED
        canvas_text RUN_X+16,294,COLOR_TEXT,run_label
        lea     rdi,[program_path]
        mov     edx,FIELD_COLUMNS
        call    http_field_view
        canvas_box 12,289,FIELD_WIDTH,25,COLOR_PANEL
        cmp     byte [editing],0
        je      .inactive
        canvas_text RUN_X+68,294,COLOR_MUTED,edit_hint
        cmp     byte [select_all],0
        je      .caret
        mov     edx,[field_column]
        shl     edx,3
        jz      .caret
        canvas_box 16,294,edx,16,COLOR_SELECTED
.caret:
        mov     edi,[field_column]
        lea     edi,[rdi*8+16]
        canvas_box edi,310,6,2,COLOR_TITLE
        jmp     .path
.inactive:
        canvas_text RUN_X+68,294,COLOR_MUTED,controls
.path:
        canvas_text 16,294,COLOR_TEXT,name_view
        jmp     present_canvas
.thread_keys:
        canvas_text 12,295,COLOR_MUTED,thread_keys
        jmp     present_canvas

heading         db 'Process manager',0
online          db 'Online CPUs',0
head_pid        db 'PID',0
head_name       db 'Application',0
head_load       db 'CPU %',0
head_mem        db 'Private KiB',0
head_threads    db 'Threads',0
head_state      db 'Window',0
head_slot       db 'Slot',0
head_index      db 'Index',0
head_tid        db 'Thread ID',0
head_priority   db 'Priority',0
head_cycles     db 'TSC cycles',0
private_bytes   db 'Private bytes',0
head_status     db 'State',0
thread_pid      db 'Threads, PID',0
no_sample       db '-',0
confirm_text    db 'Terminate PID',0
confirm_keys    db 'ENTER Confirm  ESC Cancel',0
controls        db 'F2 Run TAB List ENTER Info DEL Stop',0
edit_hint       db 'ENTER Run  ESC Back',0
show_system     db '[ ] Show system',0
checked         db 'X',0
reboot_label    db 'Reboot system',0
run_label       db 'Run',0
run_failed      db 'Could not start program.',0
end_failed      db 'Could not open /SYS/END.',0
end_path        db '/SYS/END',0
launcher        db '/sys/LAUNCHER',0
.end:
thread_keys     db 'TAB Processes   PgUp / PgDn Page   ENTER / Right click Info   ESC Close',0
stop_requested  db 'Termination requested.',0
stop_failed     db 'Process is no longer available.',0
open_failed     db 'Could not open /SYS/TINFO.',0
tinfo_path      db '/SYS/TINFO',0
state_names     dq state_normal,state_max,state_min,state_closing,state_console
state_normal    db 'Normal',0
state_max       db 'Maximized',0
state_min       db 'Minimized',0
state_closing   db 'Closing',0
state_console   db 'Console',0
thread_states   dq ready,running,sleeping,link_wait,event_wait,futex_wait,pipe_wait,closing,suspended
ready           db 'Ready',0
running         db 'Running',0
sleeping        db 'Sleeping',0
link_wait       db 'Link',0
event_wait      db 'Event',0
futex_wait      db 'Futex',0
pipe_wait       db 'Pipe',0
closing         db 'Closing',0
suspended       db 'Suspended',0

include '../common/canvas.inc'
include '../common/line-edit.inc'
include '../common/http-fields.inc'
include '../common/line-paste.inc'
include '../common/clipboard-snapshot.inc'
include '../common/clipboard-text.inc'
include '../common/utf8.inc'
