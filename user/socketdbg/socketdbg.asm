; Native port of hidnplayr's programs/network/socketdbg (GPL-2.0).
use64
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24,start-APP_BASE
        dq 0
WINDOW_CLIENT_WIDTH = 524
WINDOW_CLIENT_HEIGHT = 416
include '../common/window.inc'
include '../common/events.inc'
include '../common/system.inc'
include '../common/screen.inc'
include '../common/network.inc'
include '../common/process.inc'
include '../common/console.inc'

PAGE_ROWS = 23
virtual at 0x100600000
frame rd CLIENT_W*CLIENT_H
records dq ?
capacity dq ?
page_start dd ?
line rb 80
assert $ < 0x1007ef000
end virtual

start:
        cld
        set_native_caption caption
        mov     edi,SYSTEM_WINDOW_PLACE
        mov     esi,CLIENT_W or (CLIENT_H shl 16)
        mov     edx,250 or (96 shl 16)
        xor     r10d,r10d
        mov     eax,SYS_SYSTEM
        syscall
        test    rax,rax
        jnz     exit
        mov     edi,SYSTEM_WINDOW_CLOSE_EVENTS
        mov     esi,1
        mov     eax,SYS_SYSTEM
        syscall
.refresh:
        mov     edi,SYSTEM_SOCKET_SNAPSHOT
        xor     esi,esi
        xor     edx,edx
        mov     eax,SYS_SYSTEM
        syscall
        test    rax,rax
        jle     .result
        imul    rdx,rax,SOCKET_RECORD_SIZE
        cmp     rdx,[capacity]
        jbe     .fetch
        lea     r14,[rdx+4095]
        and     r14,-4096
        mov     rsi,[records]
        mov     rdx,r14
        mov     edi,PROCESS_BLOCK_RESIZE
        mov     eax,SYS_PROCESS
        syscall
        test    rax,rax
        js      .result
        mov     [records],rax
        mov     [capacity],r14
.fetch:
        mov     rsi,[records]
        mov     rdx,[capacity]
        mov     edi,SYSTEM_SOCKET_SNAPSHOT
        mov     eax,SYS_SYSTEM
        syscall
        cmp     rax,-10            ; another process opened more sockets
        je      .refresh
.result:
        mov     r12,rax
        xor     r15d,r15d
        call    clear_canvas
        test    r12,r12
        js      .error
        jz      .empty
        mov     eax,[page_start]
        cmp     eax,r12d
        jb      .page
        xor     eax,eax
        mov     [page_start],eax
.page:
        mov     r15d,r12d
        sub     r12d,eax
        imul    eax,SOCKET_RECORD_SIZE
        mov     r13,[records]
        add     r13,rax
        mov     eax,PAGE_ROWS
        cmp     r12d,eax
        cmova   r12d,eax
        mov     r14d,12
.row:
        lea     rdi,[line]
        mov     eax,'Sock'
        stosd
        mov     eax,'et='
        stosd
        dec     rdi
        mov     eax,[r13+SOCKET_RECORD_NUMBER]
        call    append_number
        mov     eax,' PID'
        stosd
        mov     al,'='
        stosb
        mov     rax,[r13+SOCKET_RECORD_PID]
        call    append_number
        mov     eax,' sta'
        stosd
        mov     eax,'te='
        stosd
        dec     rdi
        movzx   eax,byte [r13+SOCKET_RECORD_STATE]
        call    append_number
        mov     eax,' UDP'
        cmp     byte [r13+SOCKET_RECORD_PROTOCOL],17
        je      .protocol
        mov     eax,' TCP'
.protocol:
        stosd
        mov     al,' '
        stosb
        movzx   eax,word [r13+SOCKET_RECORD_PORT]
        call    format_decimal
        canvas_text 12,r14d,COLOR_TEXT,line
        add     r13,SOCKET_RECORD_SIZE
        add     r14d,16
        dec     r12d
        jnz     .row
        cmp     r15d,PAGE_ROWS
        jbe     .present
        lea     rdi,[line]
        mov     eax,[page_start]
        inc     eax
        call    append_number
        mov     al,'/'
        stosb
        mov     eax,r15d
        call    format_decimal
        canvas_text 12,388,COLOR_MUTED,line
        canvas_text 174,388,COLOR_MUTED,keys
        jmp     .present
.empty:
        canvas_text 12,12,COLOR_MUTED,empty_msg
        jmp     .present
.error:
        canvas_text 12,12,COLOR_TITLE,error_msg
.present:
        call    present_canvas
        mov     edi,EVENT_KEY or EVENT_WINDOW_CLOSE
        mov     esi,EVENT_TICKS_PER_SECOND/2
        mov     eax,SYS_WAIT_EVENT
        syscall
        test    eax,EVENT_WINDOW_CLOSE
        jnz     exit
        test    eax,EVENT_KEY
        jz      .refresh
        mov     eax,SYS_READ_KEY
        syscall
        cmp     dl,1
        je      exit
        cmp     dl,47h
        je      .home
        cmp     dl,4fh
        je      .end
        cmp     dl,49h
        je      .prev
        cmp     dl,51h
        jne     .refresh
        mov     eax,[page_start]
        add     eax,PAGE_ROWS
        cmp     eax,r15d
        jae     .refresh
        jmp     .go
.end:
        mov     eax,r15d
        test    eax,eax
        jz      .home
        dec     eax
        xor     edx,edx
        mov     ecx,PAGE_ROWS
        div     ecx
        imul    eax,PAGE_ROWS
        jmp     .go
.prev:
        mov     eax,[page_start]
        sub     eax,PAGE_ROWS
        jnc     .go
.home:
        xor     eax,eax
.go:
        mov     [page_start],eax
        jmp     .refresh
exit:
        xor     edi,edi
        mov     eax,SYS_EXIT
        syscall
append_number:
        call    format_decimal
        dec     rdi
        ret
caption db 'Socket debugger',0
.end:
keys db 'PgUp/PgDn    Home/End',0
empty_msg db 'No open sockets',0
error_msg db 'Socket snapshot unavailable',0
include '../common/canvas.inc'
