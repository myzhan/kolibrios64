; Native Thread Info. Usage: tinfo [pid [thread] | tid | s slot].
use64
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24, start - APP_BASE
        dq 0

include '../common/window.inc'
include '../common/events.inc'
include '../common/console.inc'
include '../common/system.inc'
include '../common/screen.inc'
include '../common/thread-info.inc'

virtual at 0x100600000
frame      rd CLIENT_W * CLIENT_H
record     rb THREAD_INFO_SIZE
lifetime_id rq 1
global_slot rq 1
slot_target rq 1
target_pid dq 1
target_tid dq 1
number     rb 21
end virtual

start:
        cld
        mov     rbx,rdi
        lea     rsi,[title]
        mov     edx,title_bytes
        mov     edi,SYSTEM_WINDOW_TITLE
        mov     eax,SYS_SYSTEM
        syscall
        mov     rsi,rbx
        mov     qword [target_pid],0
        mov     qword [target_tid],-1
        call    skip_space
        cmp     byte [rsi],0
        je      .refresh
        cmp     word [rsi],'s '
        jne     .identifier
        add     rsi,2
        call    skip_space
        call    read_number
        jc      .usage
        test    rax,rax
        jle     .usage
        mov     [slot_target],rax
        call    skip_space
        cmp     byte [rsi],0
        jne     .usage
        jmp     .refresh
.identifier:
        call    read_number
        jc      .usage
        mov     [target_pid],rax
        call    skip_space
        cmp     byte [rsi],0
        je      .refresh
        call    read_number
        jc      .usage
        cmp     rax,-1
        je      .usage
        mov     [target_tid],rax
        call    skip_space
        cmp     byte [rsi],0
        jne     .usage
.refresh:
        mov     rsi,[slot_target]
        test    rsi,rsi
        jz      .by_id
        lea     r10,[record]
        mov     edi,PROCESS_SLOT_INFO
        mov     eax,SYS_PROCESS
        syscall
        test    rax,rax
        js      .missing
        test    rdx,rdx
        jz      .missing
        mov     [global_slot],rsi
        mov     [lifetime_id],rdx
        jmp     .display
.by_id:
        mov     rsi,[target_pid]
        mov     rdx,[target_tid]
        lea     r10,[record]
        mov     edi,SYSTEM_THREAD_INFO
        mov     eax,SYS_SYSTEM
        syscall
        test    eax,eax
        jnz     .missing
        mov     [lifetime_id],rdx
        mov     rsi,rdx
        mov     edi,PROCESS_THREAD_SLOT
        mov     eax,SYS_PROCESS
        syscall
        test    rax,rax
        jle     .missing
        mov     [global_slot],rax
.display:
        call    clear_canvas
        canvas_text 16, 16, COLOR_TITLE, title
        canvas_text 16, 48, COLOR_MUTED, name_label
        canvas_text 128, 48, COLOR_TEXT, record+THREAD_INFO_NAME
        canvas_text 16, 72, COLOR_MUTED, state_label
        mov     eax,dword [record+THREAD_INFO_STATE]
        lea     rcx,[states]
        mov     rcx,[rcx+rax*8]
        mov     edi,128
        mov     esi,72
        mov     edx,COLOR_TEXT
        call    draw_text
        canvas_text 16, 96, COLOR_MUTED, window_label
        mov     eax,dword [record+THREAD_INFO_WINDOW]
        lea     rcx,[windows]
        mov     rcx,[rcx+rax*8]
        mov     edi,128
        mov     esi,96
        mov     edx,COLOR_TEXT
        call    draw_text
        canvas_text 16, 120, COLOR_MUTED, key_label
        canvas_text 128, 120, COLOR_TEXT, key_mode
        lea     r13,[thread_metrics]
        mov     r14d,16
        mov     r15d,144
        call    paint_metrics
        lea     r13,[priority_metric]
        mov     r14d,332
        mov     r15d,16
        call    paint_metrics
        lea     r13,[window_metrics]
        mov     r14d,332
        mov     r15d,72
        call    paint_metrics
        jmp     .present
.usage:
        lea     rbx,[usage]
        mov     rbp,EVENT_FOREVER
        jmp     .error
.missing:
        lea     rbx,[missing]
        mov     ebp,28
.error:
        call    clear_canvas
        canvas_text 16, 16, COLOR_TITLE, title
        mov     rcx,rbx
        mov     edi,16
        mov     esi,48
        mov     edx,COLOR_TEXT
        call    draw_text
        call    present_canvas
        jmp     .wait
.present:
        call    present_canvas
        mov     ebp,28
.wait:
        mov     rsi,rbp
        mov     edi,EVENT_KEY
        mov     eax,SYS_WAIT_EVENT
        syscall
        test    eax,EVENT_KEY
        jz      .refresh
        mov     eax,SYS_READ_KEY
        syscall
        cmp     edx,1
        je      .exit
        jmp     .wait
.exit:
        xor     edi,edi
        xor     eax,eax
        syscall
        ud2

skip_space:
        cmp     byte [rsi],' '
        je      .advance
        cmp     byte [rsi],9
        jne     .done
.advance:
        inc     rsi
        jmp     skip_space
.done:
        ret

; Parse a nonempty unsigned decimal token at RSI, with overflow checking.
read_number:
        movzx   ecx,byte [rsi]
        sub     ecx,'0'
        cmp     ecx,9
        ja      .invalid
        xor     eax,eax
        mov     r8d,10
.digit:
        mul     r8
        test    rdx,rdx
        jnz     .invalid
        add     rax,rcx
        jc      .invalid
        inc     rsi
        movzx   ecx,byte [rsi]
        sub     ecx,'0'
        cmp     ecx,9
        jbe     .digit
        cmp     byte [rsi],0
        je      .done
        cmp     byte [rsi],' '
        je      .done
        cmp     byte [rsi],9
        jne     .invalid
.done:
        clc
        ret
.invalid:
        stc
        ret

; R13 points to rows, R14D/R15D to their first label.
paint_metrics:
        mov     rcx,[r13]
        test    rcx,rcx
        jz      .done
        mov     edi,r14d
        mov     esi,r15d
        mov     edx,COLOR_MUTED
        call    draw_text
        movsxd  rcx,dword [r13+8]
        lea     rdx,[record]
        mov     eax,[rdx+rcx]
        test    dword [r13+12],1
        jz      .format
        mov     rax,[rdx+rcx]
.format:
        lea     rcx,[absent]
        cmp     dword [r13+8],THREAD_INFO_ORDER
        jne     .decimal
        cmp     eax,-1
        je      .value
.decimal:
        lea     rdi,[number]
        call    format_decimal
        lea     rcx,[number]
.value:
        lea     edi,[r14d+112]
        mov     esi,r15d
        mov     edx,COLOR_TEXT
        call    draw_text
        add     r13,16
        add     r15d,24
        jmp     paint_metrics
.done:
        ret

include '../common/canvas.inc'

title       db 'Thread Info',0
title_bytes = $-title-1
usage       db 'Usage: tinfo [pid [thread] | tid | s slot]',0
tid_label   db 'Thread ID',0
missing     db 'Thread unavailable.',0
absent      db '-',0
name_label  db 'Name',0
state_label db 'Thread state',0
window_label db 'Window state',0
key_label   db 'Keyboard',0
key_mode    db 'Scan + text',0
events      db 'Event mask',0
cycles      db 'CPU ticks',0
memory      db 'Private KiB',0
code        db 'Code address',0
identifier  db 'PID',0
thread      db 'Thread index',0
stack_pos   db 'Window order',0
window_x    db 'Window X',0
window_y    db 'Window Y',0
window_w    db 'Window width',0
window_h    db 'Window height',0
client_x    db 'Client X',0
client_y    db 'Client Y',0
client_w    db 'Client width',0
client_h    db 'Client height',0
ready       db 'Ready',0
running     db 'Running',0
sleeping    db 'Sleeping',0
link_wait   db 'Link wait',0
event_wait  db 'Event wait',0
futex_wait  db 'Futex wait',0
pipe_wait   db 'Pipe wait',0
closing     db 'Closing',0
normal      db 'Normal',0
maximized   db 'Maximized',0
minimized   db 'Minimized',0
no_window   db 'No window',0
suspended db 'Suspended',0
shaded db 'Shaded',0
states dq ready,running,sleeping,link_wait,event_wait,futex_wait,pipe_wait,closing,suspended
windows dq normal,maximized,minimized,no_window,shaded

macro row label*, offset*, wide:0
        dq label
        dd offset,wide
end macro

thread_metrics:
        row identifier,THREAD_INFO_PID,1
        row thread,THREAD_INFO_ID
        row events,THREAD_INFO_EVENTS
        row cycles,THREAD_INFO_CYCLES,1
        row memory,THREAD_INFO_PRIVATE_KIB,1
        row code,THREAD_INFO_CODE,1
        row tid_label,THREAD_INFO_SIZE,1
        dq 0
priority_label db 'Priority',0
slot_label db 'Global slot',0
priority_metric:
        row priority_label,THREAD_INFO_PRIORITY
        row slot_label,global_slot-record,1
        dq 0
window_metrics:
        row stack_pos,THREAD_INFO_ORDER
        row window_x,THREAD_INFO_X
        row window_y,THREAD_INFO_Y
        row window_w,THREAD_INFO_W
        row window_h,THREAD_INFO_H
        row client_x,THREAD_INFO_CLIENT_X
        row client_y,THREAD_INFO_CLIENT_Y
        row client_w,THREAD_INFO_CLIENT_W
        row client_h,THREAD_INFO_CLIENT_H
        dq 0
