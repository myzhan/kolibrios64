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
include '../../user/common/system.inc'
include '../../user/common/screen.inc'

virtual at 0x100600000
buffer rb 128
end virtual

macro request cmd*
        lea     rdx,[cmd]
        mov     r10d,cmd#_end-cmd
        call    transmit
end macro

start:
        cld
        mov     ebx,1
        cmp     byte [rdi],0
        jne     child
        lea     rsi,[service]
        xor     edx,edx
        mov     edi,PROCESS_SPAWN_CHECKED
        mov     eax,SYS_PROCESS
        syscall
        test    rax,rax
        jle     fail
        mov     r12,rax
        mov     ebp,250
.ready:
        call    mapping
        test    rax,rax
        js      .retry
        cmp     [rax+KOBRA_PIDS],r12
        je      .subscribe
.retry:
        call    delay
        jmp     .ready
.subscribe:
        request register
        request subscribe
        request getlist
        call    receive
        cmp     rax,11
        jne     fail
        mov     ebx,2
        lea     rsi,[launch]
        lea     rdx,[args]
        call    run
        test    rdx,rdx
        jz      .loaded
        lea     ebx,[rdx+10]
        jmp     fail
.loaded:
        mov     ebx,3
        call    receive
        cmp     rax,20
        jne     fail
        cmp     qword [buffer],r15
        jne     fail
        cmp     dword [buffer+8],1
        jne     fail
        mov     r14,qword [buffer+12]
        call    verify_child
        cmp     rdx,r14
        jne     fail
        mov     ebx,4
        lea     rsi,[launch]
        lea     rdx,[bad]
        call    run
        cmp     rdx,1
        jne     fail
        lea     rsi,[launch]
        lea     rdx,[invalid]
        call    run
        cmp     rdx,2
        jne     fail
        mov     ebx,5
        lea     rsi,[quiet]
        lea     rdx,[absolute]
        call    run
        test    rdx,rdx
        jnz     fail
        call    verify_child
        mov     edi,EVENT_MESSAGE
        mov     esi,25
        mov     eax,SYS_WAIT_EVENT
        syscall
        test    rax,rax
        jnz     fail
        xor     ebx,ebx
fail:
        mov     edi,ebx
        xor     eax,eax
        syscall
run:
        mov     edi,PROCESS_SPAWN_IDENTIFIED
        mov     eax,SYS_PROCESS
        syscall
        test    rax,rax
        jle     fail
        mov     r15,rdx
        mov     rsi,rax
        mov     edi,PROC_WAIT_BLOCK
        mov     eax,SYS_PROCESS
        syscall
        test    rax,rax
        jnz     fail
        ret
child:
        lea     rsi,[expected]
        mov     ecx,expected_end-expected
        repe cmpsb
        jne     fail
        mov     edi,SYSTEM_WINDOW_VISIBLE
        xor     esi,esi
        mov     eax,SYS_SYSTEM
        syscall
        call    mapping
        test    rax,rax
        js      fail
        mov     rsi,[rax+KOBRA_PIDS+8]
        xor     edx,edx
        mov     edi,PROCESS_THREAD_LOOKUP
        mov     eax,SYS_PROCESS
        syscall
        mov     rsi,rax
        lea     rdx,[expected]
        mov     r10d,expected_end-expected
        mov     edi,PROCESS_THREAD_SEND
        mov     eax,SYS_PROCESS
        syscall
        mov     ebx,eax
        jmp     fail
mapping:
        mov     edi,PROCESS_REGION_OPEN
        mov     rsi,KOBRA_KEY
        xor     edx,edx
        mov     r10d,KOBRA_SIZE
        mov     eax,SYS_PROCESS
        syscall
        ret
verify_child:
        mov     edi,EVENT_THREAD_MESSAGE
        mov     esi,100
        mov     eax,SYS_WAIT_EVENT
        syscall
        cmp     eax,EVENT_THREAD_MESSAGE
        jne     fail
        lea     rsi,[buffer]
        mov     edx,128
        mov     edi,PROCESS_THREAD_RECEIVE
        mov     eax,SYS_PROCESS
        syscall
        cmp     rax,expected_end-expected
        jne     fail
        lea     rdi,[buffer]
        lea     rsi,[expected]
        mov     ecx,expected_end-expected
        repe cmpsb
        jne     fail
        ret
receive:
        mov     edi,EVENT_MESSAGE
        mov     esi,200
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
transmit:
        mov     ebp,250
.retry:
        mov     edi,6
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
launch db '/PROGRAMS/LAUNCH.BIN',0
quiet db '/QUIET/LAUNCH.BIN',0
args db '   "quick child"    alpha "two words"  tail',0
absolute db '"/LOCAL/quick child.bin" alpha "two words"  tail',0
expected db 'alpha "two words"  tail',0
expected_end:
bad db 'nonexistent.bin',0
invalid db '"unterminated',0
register db 'R'
register_end:
subscribe db 'Jlaunch_reactive',0
subscribe_end:
getlist db 'G'
getlist_end:
