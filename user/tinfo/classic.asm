; programs/system/tinfo/tinfo.asm. The original path accepts a global slot.
; /PROGRAMS/TINFO.BIN retains the extended PID, TID and thread-index syntax.
use64
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24,start-APP_BASE
        dq 0

WINDOW_CLIENT_WIDTH = 457
WINDOW_CLIENT_HEIGHT = 415
include '../common/window.inc'
include '../common/events.inc'
include '../common/console.inc'
include '../common/system.inc'
include '../common/screen.inc'
include '../common/thread-info.inc'
include '../common/process.inc'

virtual at 0x100600000
frame           rd CLIENT_W*CLIENT_H
record          rb THREAD_INFO_SIZE
tid             rq 1
slot            rq 1
tracked_tid     rq 1
target_pid      rq 1
number          rb 21
address         rb 19
event_names     rb 27
blink           rb 1
slot_label      rb 5
slot_text       rb 21
end virtual

start:
        cld
        mov     rbx,rdi
        set_native_caption caption
        mov     edi,SYSTEM_SCREEN_INFO
        mov     eax,SYS_SYSTEM
        syscall
        movzx   edx,ax
        sub     edx,CLIENT_W
        shr     edx,1
        shr     eax,16
        sub     eax,CLIENT_H+24
        shr     eax,1
        shl     eax,16
        or      edx,eax
        mov     esi,CLIENT_W or (CLIENT_H shl 16)
        mov     edi,SYSTEM_WINDOW_PLACE
        xor     r10d,r10d
        mov     eax,SYS_SYSTEM
        syscall
        test    rax,rax
        js      .exit
        mov     edi,SYSTEM_WINDOW_CLOSE_EVENTS
        mov     esi,1
        mov     eax,SYS_SYSTEM
        syscall
        mov     rsi,rbx
        call    skip_space
        cmp     byte [rsi],0
        jne     .argument
        mov     edi,PROCESS_THREAD_SLOT
        mov     rsi,-1
        mov     eax,SYS_PROCESS
        syscall
        jmp     .select
.argument:
        cmp     word [rsi],'p '
        je      .by_pid
        call    read_number
        jc      .usage
        call    skip_space
        cmp     byte [rsi],0
        jne     .usage
        test    rax,rax
        jle     .usage
        ; Lifetime TIDs are tagged. Bare small numbers still mean a
        ; reusable global slot, as in the original ThreadInfo program.
        bt      rax,PROCESS_THREAD_TAG
        jnc     .select
        mov     [tracked_tid],rax
        jmp     .track
.by_pid:
        add     rsi,2
        call    skip_space
        call    read_number
        jc      .usage
        test    rax,rax
        jle     .usage
        bt      rax,PROCESS_THREAD_TAG
        jc      .usage
        mov     [target_pid],rax
        call    skip_space
        xor     eax,eax
        cmp     byte [rsi],0
        je      .lookup
        call    read_number
        jc      .usage
        cmp     rax,PROCESS_THREAD_LIMIT
        jae     .usage
        call    skip_space
        cmp     byte [rsi],0
        jne     .usage
.lookup:
        mov     rsi,[target_pid]
        mov     rdx,rax
        mov     edi,PROCESS_THREAD_LOOKUP
        mov     eax,SYS_PROCESS
        syscall
        test    rax,rax
        jle     .gone
        mov     [tracked_tid],rax
        jmp     .track
.select:
        test    rax,rax
        jle     .usage
        mov     [slot],rax
.refresh:
        cmp     qword [tracked_tid],0
        jne     .track
        mov     rsi,[slot]
        lea     r10,[record]
        mov     edi,PROCESS_SLOT_INFO
        mov     eax,SYS_PROCESS
        syscall
        test    rax,rax
        js      .usage
        mov     [tid],rdx
        jmp     .display
.track:
        ; Resolve the lifetime identifier on every sample. Reusing a
        ; worker index must never redirect an existing inspector window.
        mov     rsi,[tracked_tid]
        mov     rdx,-1
        lea     r10,[record]
        mov     edi,SYSTEM_THREAD_INFO
        mov     eax,SYS_SYSTEM
        syscall
        test    rax,rax
        jnz     .gone
        mov     [tid],rdx
        mov     rsi,rdx
        mov     edi,PROCESS_THREAD_SLOT
        mov     eax,SYS_PROCESS
        syscall
        test    rax,rax
        jle     .gone
        mov     [slot],rax
.display:
        call    paint
        mov     ebp,28
        jmp     .present
.gone:
        canvas_box 0,0,CLIENT_W,CLIENT_H,0xffffff
        canvas_text 13,13,0,unavailable
        mov     rax,[tracked_tid]
        test    rax,rax
        jz      .static
        lea     rdi,[number]
        call    format_decimal
        canvas_text 13,35,0,number
        jmp     .static
.usage:
        canvas_box 0,0,CLIENT_W,CLIENT_H,0xffffff
        canvas_text 13,13,0,usage
        canvas_text 13,35,0,usage_pid
.static:
        mov     rbp,EVENT_FOREVER
.present:
        call    present_canvas
.wait:
        mov     edi,EVENT_KEY or EVENT_WINDOW_CLOSE
        mov     rsi,rbp
        mov     eax,SYS_WAIT_EVENT
        syscall
        test    eax,eax
        jz      .refresh
        test    eax,EVENT_WINDOW_CLOSE
        jnz     .exit
        mov     eax,SYS_READ_KEY
        syscall
        cmp     edx,1
        je      .exit
        cmp     rbp,EVENT_FOREVER
        je      .wait
        mov     rax,[slot]
        cmp     edx,0x148
        je      .previous
        cmp     edx,0x150
        jne     .wait
        cmp     rax,PROCESS_THREAD_LIMIT*SYSTEM_MAX_PROCESSES
        jae     .wait
        inc     rax
        jmp     .change
.previous:
        cmp     rax,1
        jbe     .wait
        dec     rax
.change:
        mov     qword [tracked_tid],0
        jmp     .select
.exit:
        xor     edi,edi
        mov     eax,SYS_EXIT
        syscall
        ud2

include 'parse.inc'

macro column x,w
        canvas_box x-3,7,w+6,402,0xcccccc
        canvas_box x-2,8,w+4,400,0xffffff
end macro

paint:
        canvas_box 0,0,CLIENT_W,CLIENT_H,0xffffff
        column 10,110
        column 126,102
        column 234,214
        mov     r15d,10
        mov     r14d,0xeaeaea
        lea     r13,[labels]
.row:
        canvas_box 10,r15d,110,22,r14d
        canvas_box 126,r15d,102,22,r14d
        canvas_box 234,r15d,214,22,r14d
        mov     edi,13
        lea     esi,[r15d+3]
        xor     edx,edx
        mov     rcx,r13
        call    draw_text
.next:
        inc     r13
        cmp     byte [r13-1],0
        jne     .next
        xor     r14d,0xeaeaea xor 0xf4f4f4
        add     r15d,22
        cmp     r15d,406
        jb      .row
        mov     ebx,0x000fa0
        xor     byte [blink],1
        jnz     .indicator
        mov     ebx,0x0af000
.indicator:
        canvas_box 451,4,3,3,ebx
        mov     eax,dword [record+THREAD_INFO_STATE]
        lea     rcx,[states]
        mov     rcx,[rcx+rax*8]
        mov     edi,237
        mov     esi,35
        xor     edx,edx
        call    draw_text
        mov     eax,dword [record+THREAD_INFO_STATE]
        mov     esi,35
        call    numeric
        mov     dword [slot_label],'Slot'
        mov     byte [slot_label+4],32
        mov     rax,[slot]
        lea     rdi,[slot_text]
        call    format_decimal
        canvas_text 237,13,0,slot_label
        canvas_text 237,387,0,slot_keys
        cmp     qword [tid],0
        je      .done
        ; The original name field holds twelve characters.
        mov     byte [record+THREAD_INFO_NAME+12],0
        canvas_text 129,13,0,record+THREAD_INFO_NAME
        mov     eax,dword [record+THREAD_INFO_WINDOW]
        lea     rcx,[windows]
        mov     rcx,[rcx+rax*8]
        mov     edi,237
        mov     esi,57
        xor     edx,edx
        call    draw_text
        call    decode_events
        canvas_text 237,79,0,event_names
        ; K64 delivers a scan code and translated character together.
        canvas_text 237,101,0,keyboard
        mov     rax,1000000000000
        cmp     qword [record+THREAD_INFO_CYCLES],rax
        jae     .wide_ticks
        canvas_text 237,123,0,ticks
.wide_ticks:
        mov     rax,qword [record+THREAD_INFO_CYCLES]
        mov     esi,123
        call    numeric
        mov     rax,qword [record+THREAD_INFO_PRIVATE_KIB]
        shl     rax,10
        mov     esi,145
        call    numeric
        mov     rax,1000000000000
        shr     rax,10
        cmp     qword [record+THREAD_INFO_PRIVATE_KIB],rax
        jae     .wide_bytes
        canvas_text 237,145,0,bytes
.wide_bytes:
        ; Show both the owning PID and the worker's lifetime ID. Keep
        ; all 16 hexadecimal address digits for native images above 4 GiB.
        canvas_text 129,189,0,tid_label
        mov     rax,[tid]
        mov     esi,189
        call    numeric
        canvas_text 237,211,0,pid_label
        mov     rax,qword [record+THREAD_INFO_PID]
        lea     rdi,[number]
        call    format_decimal
        canvas_text 277,211,0,number
        canvas_text 237,233,0,priority_label
        mov     eax,dword [record+THREAD_INFO_PRIORITY]
        lea     rdi,[number]
        call    format_decimal
        canvas_text 317,233,0,number
        canvas_text 237,255,0,index_label
        mov     eax,dword [record+THREAD_INFO_ID]
        lea     rdi,[number]
        call    format_decimal
        canvas_text 317,255,0,number
        mov     rax,qword [record+THREAD_INFO_CODE]
        lea     rdi,[address]
        mov     word [rdi],'0x'
        mov     ecx,16
        lea     r8,[hex_digits]
.digit:
        mov     edx,eax
        and     edx,15
        mov     dl,[r8+rdx]
        mov     [rdi+rcx+1],dl
        shr     rax,4
        loop    .digit
        mov     byte [rdi+18],0
        canvas_text 237,167,0,address
        ; Current native image bases also fit in the decimal column.
        mov     rax,qword [record+THREAD_INFO_CODE]
        mov     rdx,1000000000000
        cmp     rax,rdx
        jae     .wide_address
        mov     esi,167
        call    numeric
.wide_address:
        lea     r13,[metrics]
.metric:
        movzx   esi,byte [r13]
        test    esi,esi
        jz      .done
        imul    esi,22
        add     esi,13
        movzx   ecx,byte [r13+1]
        lea     rdx,[record]
        mov     eax,[rdx+rcx]
        cmp     ecx,THREAD_INFO_ORDER
        jne     .format
        cmp     eax,-1
        jne     .format
        canvas_text 129,211,0,absent
        jmp     .advance
.format:
        call    numeric
.advance:
        add     r13,2
        jmp     .metric
.done:
        ret

; Put a full 64-bit value in the wider third column when it won't fit.
numeric:
        push    rsi
        lea     rdi,[number]
        call    format_decimal
        pop     rsi
        lea     rcx,[number]
        sub     rdi,rcx
        cmp     edi,13
        mov     edi,129
        jbe     .draw
        mov     edi,237
.draw:
        xor     edx,edx
        jmp     draw_text

decode_events:
        lea     rsi,[event_keys]
        lea     rdi,[event_names]
        mov     ecx,26
.next:
        lodsd
        test    eax,eax
        jz      .done
        test    dword [record+THREAD_INFO_EVENTS],eax
        jz      .skip
.copy:
        lodsb
        test    al,al
        jz      .next
        stosb
        loop    .copy
        jmp     .done
.skip:
        lodsb
        test    al,al
        jnz     .skip
        jmp     .next
.done:
        mov     byte [rdi],0
        ret

caption db 'ThreadInfo',0
.end:
usage db 'Usage: /sys/tinfo [slot | lifetime TID]',0
usage_pid db '       /sys/tinfo p PID [thread index]',0
unavailable db 'Thread unavailable or exited.',0
tid_label db 'TID',0
pid_label db 'PID',0
priority_label db 'Priority',0
index_label db 'Index',0
slot_keys db 'Up/Down  Change slot',0
hex_digits db '0123456789ABCDEF'
labels db 'Name',0,'Thread state',0,'Window state',0,'Event mask',0,'Keyboard mode',0
       db 'CPU usage',0,'Mem usage',0,'Mem address',0,'Identifier',0,'Win stack pos',0
       db 'X',0,'Y',0,'Size X',0,'Size Y',0,'Client X',0,'Client Y',0,'Client Size X',0,'Client Size Y',0
keyboard db 'SCAN + text',0
ticks db 'TSC ticks',0
bytes db 'bytes',0
absent db '-',0
states dq ready,running,sleeping,link_wait,event_wait,futex_wait,pipe_wait,closing,suspended,free
ready db 'ready',0
running db 'running',0
sleeping db 'sleeping',0
link_wait db 'link wait',0
event_wait db 'wait event',0
futex_wait db 'futex wait',0
pipe_wait db 'pipe wait',0
closing db 'terminating',0
suspended db 'suspended',0
free db 'slot is free',0
windows dq normal,maximized,minimized,no_window,shaded
normal db 'Normal',0
maximized db 'Max',0
minimized db 'Min',0
no_window db 'No window',0
shaded db 'RollUp',0
metrics db 2,THREAD_INFO_WINDOW,3,THREAD_INFO_EVENTS,9,THREAD_INFO_ORDER
        db 10,THREAD_INFO_X,11,THREAD_INFO_Y,12,THREAD_INFO_W,13,THREAD_INFO_H
        db 14,THREAD_INFO_CLIENT_X,15,THREAD_INFO_CLIENT_Y,16,THREAD_INFO_CLIENT_W,17,THREAD_INFO_CLIENT_H,0

macro event mask*,text*
        dd mask
        db text,0
end macro
event_keys:
        event EVENT_REDRAW,'rdrw '
        event EVENT_KEY,'key '
        event EVENT_POINTER or EVENT_AUX_POINTER or EVENT_POINTER_MOVE,'mouse '
        event EVENT_WINDOW_CLOSE,'close '
        event EVENT_BACKGROUND,'bckgr '
        event EVENT_IPC,'ipc '
        event EVENT_DGRAM_READ or EVENT_STREAM_READ or EVENT_STREAM_WRITE,'net '
        event EVENT_PIPE_READ or EVENT_PIPE_WRITE,'pipe '
        event EVENT_SCROLL or EVENT_HSCROLL,'scroll '
        event EVENT_CLIPBOARD,'clip '
        event EVENT_THREAD_MESSAGE or EVENT_MESSAGE,'msg '
        event EVENT_SIGNAL,'signal '
        event EVENT_CHILD_EXIT,'child '
        event EVENT_WINDOW_RESIZE,'size '
        event EVENT_SERIAL_RX,'serial '
        event EVENT_PCM_VOLUME,'audio '
        event EVENT_KEY_LOCKS,'locks '
        event EVENT_FOCUS_LOST,'focus '
        event EVENT_EXT_BUTTONS,'buttons '
        event EVENT_PPPOE,'pppoe '
        dd 0
include '../common/canvas.inc'
