use64
include '../../user/common/console.inc'
include '../../user/common/events.inc'
include '../../user/common/process.inc'
include '../../user/common/system.inc'
include '../../user/common/thread-info.inc'

APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24, start - APP_BASE
        dq 0

virtual at 0x100600000
result rb THREAD_INFO_SIZE
queue rq 1
main_slot rq 1
worker_slot rq 1
mail rd 1
phase rd 1
end virtual

start:
        mov     ebx,1
        mov     edi,PROCESS_SELF
        mov     eax,SYS_PROCESS
        syscall
        mov     r12,rax
        mov     edi,PROCESS_THREAD_SELF
        mov     eax,SYS_PROCESS
        syscall
        mov     r15,rax
        xor     esi,esi
        mov     rdx,-1
        call    query
        test    rax,rax
        jnz     fail
        cmp     rdx,r15
        jne     fail
        cmp     qword [result+THREAD_INFO_PID],r12
        jne     fail
        cmp     dword [result+THREAD_INFO_ID],0
        jne     fail
        cmp     dword [result+THREAD_INFO_STATE],THREAD_STATE_RUNNING
        jne     fail
        cmp     qword [result+THREAD_INFO_CYCLES],0
        je      fail
        cmp     qword [result+THREAD_INFO_PRIVATE_KIB],0
        je      fail
        mov     rax,APP_BASE
        cmp     qword [result+THREAD_INFO_CODE],rax
        jne     fail
        cmp     dword [result+THREAD_INFO_WINDOW],THREAD_WINDOW_NORMAL
        jne     fail
        cmp     dword [result+THREAD_INFO_CLIENT_W],0
        je      fail
        cmp     dword [result+THREAD_INFO_CLIENT_H],0
        je      fail

        mov     ebx,2
        mov     rsi,-1
        call    slot_for
        test    rax,rax
        jle     fail
        mov     [main_slot],rax
        mov     rsi,r12
        call    slot_for
        cmp     [main_slot],rax
        jne     fail
        mov     rsi,r15
        call    slot_for
        cmp     [main_slot],rax
        jne     fail
        mov     rsi,-1
        call    by_slot
        cmp     rax,[main_slot]
        jl      fail
        cmp     rdx,r15
        jne     fail
        cmp     qword [result+THREAD_INFO_PID],r12
        jne     fail
        xor     esi,esi
        call    slot_for
        test    rax,rax
        jnz     fail
        call    by_slot
        cmp     rax,-1
        jne     fail
        mov     esi,SYSTEM_MAX_PROCESSES*PROCESS_THREAD_LIMIT+1
        call    by_slot
        cmp     rax,-1
        jne     fail
        mov     rsi,[main_slot]
        mov     r10,0x100800000-THREAD_INFO_SIZE+1
        mov     edi,PROCESS_SLOT_INFO
        mov     eax,SYS_PROCESS
        syscall
        cmp     rax,-11
        jne     fail
        mov     rsi,r12
        mov     edx,3
        call    query
        cmp     rax,-3
        jne     fail
        mov     rsi,r12
        mov     edx,PROCESS_THREAD_LIMIT
        call    query
        cmp     rax,-1
        jne     fail
        mov     rsi,r12
        xor     edx,edx
        lea     r10,[start]
        mov     edi,SYSTEM_THREAD_INFO
        mov     eax,SYS_SYSTEM
        syscall
        test    rax,rax
        jns     fail

        mov     ebx,4
        mov     rsi,-1
        call    get_priority
        test    rax,rax
        jnz     fail
        mov     edx,2
        call    set_priority
        test    rax,rax
        jnz     fail
        ; Return through the scheduler with a nonzero countdown.
        mov     edi,PROC_SLEEP
        mov     esi,1
        mov     eax,SYS_PROCESS
        syscall
        mov     rsi,r15
        call    get_priority
        cmp     rax,2
        jne     fail
        mov     edx,256
        call    set_priority
        cmp     rax,-1
        jne     fail
        xor     edx,edx
        call    set_priority
        cmp     rax,2
        jne     fail
        mov     rsi,r12                ; PID cannot identify a thread
        call    get_priority
        cmp     rax,-3
        jne     fail

        mov     ebx,3
        mov     edi,SYSTEM_HEAP_RESIZE
        mov     esi,IPC_MAX_BYTES
        mov     eax,SYS_SYSTEM
        syscall
        test    rax,rax
        js      fail
        mov     [queue],rax
        lea     rsi,[worker]
        xor     edx,edx
        mov     edi,2
        mov     eax,SYS_PROCESS
        syscall
        cmp     rax,1
        jne     fail
        mov     r13d,50
.poll:
        mov     esi,2
        mov     edi,PROC_SLEEP
        mov     eax,SYS_PROCESS
        syscall
        mov     rsi,r12
        mov     edx,1
        call    query
        test    rax,rax
        jnz     fail
        cmp     dword [result+THREAD_INFO_STATE],THREAD_STATE_EVENT
        je      .waiting
        dec     r13d
        jnz     .poll
        jmp     fail
.waiting:
        cmp     rdx,r15
        je      fail
        mov     r14,rdx
        mov     rsi,r14
        call    slot_for
        cmp     rax,[worker_slot]
        jne     fail
        cmp     rax,[main_slot]
        je      fail
        mov     rsi,rax
        call    by_slot
        cmp     rax,rsi
        jl      fail
        cmp     rdx,r14
        jne     fail
        cmp     dword [result+THREAD_INFO_ID],1
        jne     fail
        cmp     dword [result+THREAD_INFO_EVENTS],EVENT_IPC
        jne     fail
        mov     ebx,5
        mov     rsi,r14
        mov     edx,255
        call    set_priority
        test    rax,rax
        jnz     fail
        call    get_priority
        cmp     rax,255
        jne     fail
        mov     rdx,-1
        call    query
        test    rax,rax
        jnz     fail
        cmp     dword [result+THREAD_INFO_PRIORITY],255
        jne     fail
        cmp     rdx,r14
        jne     fail
        cmp     qword [result+THREAD_INFO_PID],r12
        jne     fail
        cmp     dword [result+THREAD_INFO_ID],1
        jne     fail
        cmp     dword [result+THREAD_INFO_EVENTS],EVENT_IPC
        jne     fail
        cmp     qword [result+THREAD_INFO_CYCLES],0
        je      fail

        mov     ebx,6
        call    register_queue           ; cannot reset another receiver
        cmp     rax,-12
        jne     fail
        mov     rsi,r14
        xor     edx,edx
        call    set_priority
        cmp     rax,255
        jne     fail
        ; Fill both legacy mailboxes before waking the IPC-only waiter.
        mov     edi,6
        mov     rsi,r12
        call    deliver
        test    rax,rax
        jnz     fail
        mov     edi,PROCESS_THREAD_SEND
        mov     rsi,r14
        call    deliver
        test    rax,rax
        jnz     fail
        mov     edi,PROCESS_IPC_SEND
        call    deliver
        test    rax,rax
        jnz     fail
        mov     r13d,100
.await_exit:
        call    pause_thread
        mov     rsi,r14
        mov     edi,PROCESS_THREAD_OWNER
        mov     eax,SYS_PROCESS
        syscall
        cmp     rax,-3
        je      .reuse
        dec     r13d
        jnz     .await_exit
        jmp     fail
.reuse:
        mov     rsi,r14
        call    slot_for
        test    rax,rax
        jnz     fail
        mov     rsi,[worker_slot]
        call    by_slot
        test    rax,rax
        jle     fail
        test    rdx,rdx
        jnz     fail
        cmp     dword [result+THREAD_INFO_STATE],THREAD_STATE_FREE
        jne     fail
        mov     dword [result+THREAD_INFO_STATE],0
        lea     rdi,[result]
        mov     ecx,THREAD_INFO_SIZE/8
        xor     eax,eax
        repe scasq
        jne     fail
        cmp     dword [phase],1
        jne     fail
        mov     ebx,8
        mov     edi,2
        lea     rsi,[replacement]
        mov     rdx,r14
        mov     eax,SYS_PROCESS
        syscall
        cmp     rax,1
        jne     fail
        mov     r13d,100
.await_reuse:
        call    pause_thread
        cmp     dword [phase],2
        je      .pass
        dec     r13d
        jnz     .await_reuse
        jmp     fail
.pass:
        xor     ebx,ebx
fail:
        mov     edi,ebx
        xor     eax,eax
        syscall
        ud2

get_priority:
        mov     edi,PROCESS_THREAD_GET_PRIORITY
        mov     eax,SYS_PROCESS
        syscall
        ret
set_priority:
        mov     edi,PROCESS_THREAD_SET_PRIORITY
        mov     eax,SYS_PROCESS
        syscall
        ret
slot_for:
        mov     edi,PROCESS_THREAD_SLOT
        mov     eax,SYS_PROCESS
        syscall
        ret
by_slot:
        lea     r10,[result]
        mov     edi,PROCESS_SLOT_INFO
        mov     eax,SYS_PROCESS
        syscall
        ret
query:
        lea     r10,[result]
        mov     edi,SYSTEM_THREAD_INFO
        mov     eax,SYS_SYSTEM
        syscall
        ret

pause_thread:
        mov     edi,PROC_SLEEP
        mov     esi,2
        mov     eax,SYS_PROCESS
        syscall
        ret
register_queue:
        mov     edi,PROCESS_IPC_REGISTER
        mov     rsi,[queue]
        mov     edx,IPC_MAX_BYTES
        mov     eax,SYS_PROCESS
        syscall
        ret
deliver:
        lea     rdx,[tag]
        mov     r10d,4
        mov     eax,SYS_PROCESS
        syscall
        ret
receive:
        lea     rsi,[mail]
        mov     edx,4
        mov     eax,SYS_PROCESS
        syscall
        ret

worker:
        mov     ebx,7
        mov     rsi,-1
        call    slot_for
        mov     [worker_slot],rax
        call    register_queue
        test    rax,rax
        jnz     fail
        mov     edi,EVENT_IPC
        mov     esi,300
        mov     eax,SYS_WAIT_EVENT
        syscall
        cmp     rax,EVENT_IPC
        jne     fail
        mov     edi,EVENT_MESSAGE or EVENT_THREAD_MESSAGE or EVENT_IPC
        xor     esi,esi
        mov     eax,SYS_WAIT_EVENT
        syscall
        cmp     rax,EVENT_MESSAGE or EVENT_THREAD_MESSAGE or EVENT_IPC
        jne     fail
        mov     edi,7
        call    receive
        cmp     rax,4
        jne     fail
        cmp     dword [mail],'ping'
        jne     fail
        mov     edi,EVENT_MESSAGE or EVENT_THREAD_MESSAGE or EVENT_IPC
        xor     esi,esi
        mov     eax,SYS_WAIT_EVENT
        syscall
        cmp     rax,EVENT_THREAD_MESSAGE or EVENT_IPC
        jne     fail
        mov     rsi,[queue]
        cmp     dword [rsi+IPC_HEADER+IPC_DATA],'ping'
        jne     fail
        ; Leave both thread mailboxes unread on exit.
        mov     dword [phase],1
        jmp     exit_thread

replacement:
        mov     ebx,9
        mov     r13,rdi
        mov     rsi,-1
        call    slot_for
        cmp     rax,[worker_slot]
        jne     fail
        mov     rsi,r13
        call    slot_for
        test    rax,rax
        jnz     fail
        mov     rsi,r13                  ; previous TID in the reused slot
        mov     edi,PROCESS_IPC_SEND
        call    deliver
        cmp     rax,-3
        jne     fail
        mov     edi,PROCESS_THREAD_SELF
        mov     eax,SYS_PROCESS
        syscall
        mov     rsi,rax
        mov     edi,PROCESS_IPC_SEND
        call    deliver
        cmp     rax,-7
        jne     fail
        mov     edi,PROCESS_THREAD_RECEIVE
        call    receive
        test    rax,rax
        jnz     fail
        call    register_queue
        test    rax,rax
        jnz     fail
        mov     edi,EVENT_IPC or EVENT_THREAD_MESSAGE
        xor     esi,esi
        mov     eax,SYS_WAIT_EVENT
        syscall
        test    rax,rax
        jnz     fail
        mov     dword [phase],2
exit_thread:
        mov     edi,3
        mov     eax,SYS_PROCESS
        syscall
        ud2
tag db 'ping'
