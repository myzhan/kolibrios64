use64
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24,start-APP_BASE
        dq 0
include '../../user/common/console.inc'
include '../../user/common/process.inc'
include '../../user/common/events.inc'
include '../../user/common/shared-memory.inc'
include '../../user/common/kobra.inc'
include '../../user/common/screen.inc'
include '../../user/common/system.inc'

virtual at 0x100600000
buffer rb 128
worker_buffer rb 128
verified rb 1
end virtual

macro request cmd*
        lea     rdx,[cmd]
        mov     r10d,cmd#_end-cmd
        call    transmit
end macro
start:
        cld
        mov     ebx,1
        test    rdi,rdi
        jz      parent
        cmp     byte [rdi],0
        jne     child
parent:
        lea     rsi,[service]
        xor     edx,edx
        mov     edi,PROCESS_SPAWN_CHECKED
        mov     eax,SYS_PROCESS
        syscall
        test    rax,rax
        jle     fail
        mov     r14,rax
        call    directory
        cmp     r14,r12
        jne     fail
        inc     ebx
        request getlist
        request joinroom
        request register
        request getlist
        call    list_reply
        cmp     dword [r13+KOBRA_GROUPS+KOBRA_GROUP_BYTES],0
        jne     fail
        request joinroom
        request joinroom
        request malformed
        request oversize
        request maximum
        call    receive
        cmp     rax,128
        jne     fail
        lea     rdi,[buffer+8]
        mov     ecx,KOBRA_MAX_PAYLOAD
        mov     al,0xa5
        repe scasb
        jne     fail
        request getlist
        call    list_reply
        cmp     dword [r13+KOBRA_GROUPS+KOBRA_GROUP_BYTES],2
        jne     fail
        inc     ebx
        lea     rsi,[probe]
        lea     rdx,[argument]
        mov     edi,PROCESS_SPAWN_CHECKED
        mov     eax,SYS_PROCESS
        syscall
        test    rax,rax
        jle     fail
        mov     r15,rax
        call    receive
        cmp     rax,9
        jne     fail
        cmp     qword [buffer],r15
        jne     fail
        cmp     byte [buffer+8],'!'
        jne     fail
        inc     ebx
        request binary
        request leaveroom
        request second
        call    receive
        cmp     rax,11
        jne     fail
        mov     edi,PROCESS_SELF
        mov     eax,SYS_PROCESS
        syscall
        cmp     qword [buffer],rax
        jne     fail
        call    binary_check
        inc     ebx
        mov     edi,PROC_WAIT_BLOCK
        mov     rsi,r15
        mov     eax,SYS_PROCESS
        syscall
        or      rax,rdx
        jnz     fail
        request register
        request getlist
        call    list_reply
        cmp     dword [r13+KOBRA_GROUPS],3
        jne     fail
        cmp     dword [r13+KOBRA_GROUPS+KOBRA_GROUP_BYTES],0
        jne     fail
        ; A process client and one of its workers share the main group.
        mov     ebx,7
        mov     edi,PROCESS_REGION_OPEN
        mov     rsi,KOBRA_THREAD_KEY
        xor     edx,edx
        mov     r10d,KOBRA_THREAD_BYTES
        mov     eax,SYS_PROCESS
        syscall
        test    rax,rax
        js      fail
        mov     r14,rax
        mov     edi,PROCESS_THREAD_LOOKUP
        mov     rsi,r12
        xor     edx,edx
        mov     eax,SYS_PROCESS
        syscall
        cmp     [r14+KOBRA_BROKER_TID],rax
        jne     fail
        mov     rdx,rax
        lea     rsi,[worker]
        mov     edi,2
        mov     eax,SYS_PROCESS
        syscall
        cmp     rax,1
        jne     fail
        call    receive
        cmp     rax,9
        jne     fail
        cmp     byte [buffer+8],'!'
        jne     fail
        mov     r15,qword [buffer]
        cmp     [r14+KOBRA_ENDPOINTS+11*8],r15
        jne     fail
        mov     edi,PROCESS_THREAD_OWNER
        mov     rsi,r15
        mov     eax,SYS_PROCESS
        syscall
        cmp     rdx,1
        jne     fail
        cmp     rax,[r13+KOBRA_PIDS+8]
        jne     fail
        inc     ebx
        ; A short receive must preserve the main thread's pending message.
        mov     edi,PROCESS_THREAD_SELF
        mov     eax,SYS_PROCESS
        syscall
        mov     rsi,rax
        lea     rdx,[binary]
        mov     r10d,3
        mov     edi,PROCESS_THREAD_SEND
        mov     eax,SYS_PROCESS
        syscall
        test    rax,rax
        jnz     fail
        mov     eax,SYS_PROCESS
        syscall
        cmp     rax,-12
        jne     fail
        mov     edi,PROCESS_THREAD_RECEIVE
        lea     rsi,[buffer]
        mov     edx,2
        mov     eax,SYS_PROCESS
        syscall
        cmp     rax,-10
        jne     fail
        request reply
        call    receive
        cmp     byte [buffer+8],'?'
        jne     fail
        mov     edi,PROCESS_THREAD_RECEIVE
        lea     rsi,[buffer]
        mov     edx,128
        mov     eax,SYS_PROCESS
        syscall
        cmp     rax,3
        jne     fail
        cmp     word [buffer],'Sr'
        jne     fail
        mov     ebp,300
.gone:
        mov     edi,PROCESS_THREAD_OWNER
        mov     rsi,r15
        mov     eax,SYS_PROCESS
        syscall
        cmp     rax,-3
        je      .reuse
        call    delay
        jmp     .gone
.reuse:
        inc     ebx
        cmp     byte [verified],1
        jne     fail
        lea     rsi,[replacement]
        mov     edi,2
        xor     edx,edx
        mov     eax,SYS_PROCESS
        syscall
        cmp     rax,1
        jne     fail
        mov     edi,PROCESS_THREAD_SEND
        mov     rsi,r15
        lea     rdx,[binary]
        mov     r10d,3
        mov     eax,SYS_PROCESS
        syscall
        cmp     rax,-3
        jne     fail
        request register
        request getlist
        call    list_reply
        cmp     qword [r14+KOBRA_ENDPOINTS+11*8],0
        jne     fail
        mov     ebp,300
.confirm:
        cmp     byte [verified],2
        je      success
        call    delay
        jmp     .confirm

worker:
        mov     ebx,10
        mov     r12,rdi
        mov     edi,PROCESS_THREAD_SELF
        mov     eax,SYS_PROCESS
        syscall
        mov     r15,rax
        request register
        request ready
        call    worker_receive
        cmp     qword [worker_buffer],r15
        jne     fail
        cmp     byte [worker_buffer+8],'!'
        jne     fail
        call    worker_receive
        cmp     byte [worker_buffer+8],'?'
        jne     fail
        mov     edi,PROCESS_SELF
        mov     eax,SYS_PROCESS
        syscall
        cmp     qword [worker_buffer],rax
        jne     fail
        ; Leave unread mail behind when this stack slot is reused.
        mov     edi,PROCESS_THREAD_SEND
        mov     rsi,r15
        lea     rdx,[binary]
        mov     r10d,3
        mov     eax,SYS_PROCESS
        syscall
        test    rax,rax
        jnz     fail
        mov     byte [verified],1
        mov     edi,3
        mov     eax,SYS_PROCESS
        syscall
        ud2
worker_receive:
        mov     edi,EVENT_THREAD_MESSAGE
        mov     esi,300
        mov     eax,SYS_WAIT_EVENT
        syscall
        cmp     eax,EVENT_THREAD_MESSAGE
        jne     fail
        mov     edi,PROCESS_THREAD_RECEIVE
        lea     rsi,[worker_buffer]
        mov     edx,128
        mov     eax,SYS_PROCESS
        syscall
        cmp     rax,9
        jne     fail
        cmp     rdx,r12
        jne     fail
        ret
replacement:
        mov     ebx,11
        mov     edi,PROCESS_THREAD_RECEIVE
        lea     rsi,[worker_buffer]
        mov     edx,128
        mov     eax,SYS_PROCESS
        syscall
        test    rax,rax
        jnz     fail
        mov     byte [verified],2
        mov     edi,3
        mov     eax,SYS_PROCESS
        syscall
        ud2
child:
        mov     edi,SYSTEM_WINDOW_VISIBLE
        xor     esi,esi
        mov     eax,SYS_SYSTEM
        syscall
        mov     ebx,6
        call    directory
        request register
        request joinroom
        request ready
        call    receive
        cmp     rax,9
        jne     fail
        cmp     byte [buffer+8],'!'
        jne     fail
        call    receive
        cmp     rax,11
        jne     fail
        mov     r15,[r13+KOBRA_PIDS+8]
        cmp     qword [buffer],r15
        jne     fail
        call    binary_check
        call    receive
        cmp     rax,9
        jne     fail
        cmp     qword [buffer],r15
        jne     fail
        cmp     byte [buffer+8],'2'
        jne     fail
success:
        xor     ebx,ebx
fail:
        mov     edi,ebx
        xor     eax,eax
        syscall

binary_check:
        cmp     word [buffer+8],0x0041
        jne     fail
        cmp     byte [buffer+10],255
        jne     fail
        ret
list_reply:
        call    receive
        cmp     rax,11
        jne     fail
        mov     rax,'kobra_li'
        cmp     qword [buffer],rax
        jne     fail
        cmp     word [buffer+8],'st'
        jne     fail
        cmp     byte [buffer+10],0
        jne     fail
        ret
receive:
        mov     edi,EVENT_MESSAGE
        mov     esi,300
        mov     eax,SYS_WAIT_EVENT
        syscall
        cmp     eax,EVENT_MESSAGE
        jne     fail
        lea     rsi,[buffer]
        mov     edx,128
        mov     edi,7
        mov     eax,SYS_PROCESS
        syscall
        cmp     rdx,r12
        jne     fail
        ret
directory:
        mov     ebp,250
.retry:
        mov     edi,PROCESS_REGION_OPEN
        mov     rsi,KOBRA_KEY
        xor     edx,edx
        mov     r10d,KOBRA_SIZE
        mov     eax,SYS_PROCESS
        syscall
        test    rax,rax
        js      .again
        mov     r13,rax
        mov     rax,[r13]
        test    rax,rax
        jz      .again
        test    al,1
        jnz     .again
        mov     r12,[r13+KOBRA_PIDS]
        cmp     rax,[r13]
        je      .done
.again:
        call    delay
        jmp     .retry
.done:
        ret
transmit:
        mov     ebp,250
.retry:
        mov     edi,6
        bt      r12,PROCESS_THREAD_TAG
        jnc     .send
        mov     edi,PROCESS_THREAD_SEND
.send:
        mov     rsi,r12
        mov     eax,SYS_PROCESS
        syscall
        test    rax,rax
        jz      .done
        cmp     rax,-12
        jne     fail
        call    delay
        jmp     .retry
.done:
        ret
delay:
        dec     ebp
        jz      fail
        mov     edi,PROC_SLEEP
        mov     esi,1
        mov     eax,SYS_PROCESS
        syscall
        ret
service db '/PROGRAMS/KOBRA.BIN',0
probe db '/KTEST.BIN',0
argument db 'child',0
register db 'R'
register_end:
joinroom db 'Jroom',0
joinroom_end:
maximum db 'Sroom',0,KOBRA_MAX_PAYLOAD dup 0xa5
maximum_end:
oversize db 'Sroom',0,(KOBRA_MAX_PAYLOAD+1) dup 0xbb
oversize_end:
malformed db 'Uroom'
malformed_end:
getlist db 'G'
getlist_end:
leaveroom db 'Uroom',0
leaveroom_end:
reply db 'Smain',0,'?'
reply_end:
ready db 'Smain',0,'!'
ready_end:
binary db 'Sroom',0,'A',0,255
binary_end:
second db 'Sroom',0,'2'
second_end:
