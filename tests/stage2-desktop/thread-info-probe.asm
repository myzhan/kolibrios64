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
end virtual

start:
        mov     ebx,1
        mov     edi,PROCESS_SELF
        mov     eax,SYS_PROCESS
        syscall
        mov     r12,rax
        xor     esi,esi
        mov     rdx,-1
        call    query
        test    rax,rax
        jnz     fail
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
        mov     rsi,r12
        mov     edx,3
        call    query
        cmp     rax,-3
        jne     fail
        mov     rsi,r12
        mov     edx,4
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

        mov     ebx,3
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
        cmp     dword [result+THREAD_INFO_ID],1
        jne     fail
        cmp     dword [result+THREAD_INFO_EVENTS],EVENT_MESSAGE
        jne     fail
        cmp     qword [result+THREAD_INFO_CYCLES],0
        je      fail
        xor     ebx,ebx
fail:
        mov     edi,ebx
        xor     eax,eax
        syscall
        ud2

query:
        lea     r10,[result]
        mov     edi,SYSTEM_THREAD_INFO
        mov     eax,SYS_SYSTEM
        syscall
        ret

worker:
        mov     edi,EVENT_MESSAGE
        mov     esi,200
        mov     eax,SYS_WAIT_EVENT
        syscall
        mov     edi,3
        mov     eax,SYS_PROCESS
        syscall
        ud2
