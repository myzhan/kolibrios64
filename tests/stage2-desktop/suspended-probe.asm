; Child process supervision, using only native 64-bit entry points.
use64
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24,start-APP_BASE
        dq 0
include '../../user/common/process.inc'
include '../../user/common/thread-info.inc'
include '../../user/common/system.inc'
include '../../user/common/events.inc'

virtual at 0x100600000
info    rb THREAD_INFO_SIZE
pid     rq 1
stage   rb 1
result  rq 1
context_buffer rq CHILD_CONTEXT_BYTES/8
child_bytes rb CHILD_READ_BYTES
targets rb CHILD_TARGET_BYTES
end virtual

macro launch mode,arg
        lea     rsi,[program]
        lea     rdx,[arg]
        mov     edi,mode
        mov     eax,10
        syscall
        test    rax,rax
        jle     fail
        mov     r14,rax
        mov     r15,rdx
end macro

macro control op,expected
        mov     rsi,r14
        mov     edx,op
        mov     edi,PROCESS_CHILD_CONTROL
        mov     eax,10
        syscall
        cmp     rax,expected
        jne     fail
end macro

macro read_context expected, idx:0, buffer:context_buffer
        mov     rsi,r14
        mov     rdx,idx
        mov     r10,buffer
        mov     edi,PROCESS_CHILD_CONTEXT
        mov     eax,10
        syscall
        cmp     rax,expected
        jne     fail
end macro

macro read_child address, expected, buffer:child_bytes
        mov     rsi,r14
        mov     rdx,address
        mov     r10,buffer
        mov     edi,PROCESS_CHILD_READ
        mov     eax,10
        syscall
        cmp     rax,expected
        jne     fail
end macro

macro write_reg index, value, expected, idx:0
        mov     rsi,r14
        mov     rdx,idx
        mov     r10,index
        mov     r8,value
        mov     edi,PROCESS_CHILD_SET_REGISTER
        mov     eax,10
        syscall
        cmp     rax,expected
        jne     fail
end macro

macro step_child count, expected, idx:0, op:PROCESS_CHILD_STEP
        mov     rsi,r14
        mov     rdx,idx
        mov     r10,count
        mov     edi,op
        mov     eax,10
        syscall
        cmp     rax,expected
        jne     fail
end macro

start:
        cmp     byte [rdi],'c'
after_cmp:
        je      child
        cmp     byte [rdi],'x'
        je      outsider
        cmp     byte [rdi],'p'
        je      parent
        cmp     byte [rdi],'f'
        je      forbidden

        mov     byte [stage],'A'
        lea     rsi,[invalid]
        xor     edx,edx
        mov     edi,PROCESS_SPAWN_SUSPENDED
        mov     eax,10
        syscall
        test    rax,rax
        jns     fail
        mov     byte [stage],'B'
        launch PROCESS_SPAWN_SUSPENDED,wait_arg
        call    stopped
        read_context -1,-1
        read_context -3,1
        read_context -11,0,0x1007ffff8
        read_context 0
        lea     rax,[start]
        cmp     [context_buffer],rax
        jne     fail
        mov     rax,0x100800000
        cmp     [context_buffer+8],rax
        jne     fail
        cmp     qword [context_buffer+16],0x202
        jne     fail
        cmp     [context_buffer+7*8],r14
        jne     fail
        mov     rax,0x1007ef000
        cmp     [context_buffer+8*8],rax
        jne     fail
        cmp     qword [context_buffer+17*8],0
        jne     fail
        mov     byte [stage],'I'
        read_child APP_BASE,CHILD_READ_BYTES
        mov     rax,'K64APP01'
        cmp     qword [child_bytes],rax
        jne     fail
        read_child 0x1007ef000,CHILD_READ_BYTES
        cmp     word [child_bytes],'c'
        jne     fail
        read_child 0x1007ffff8,8
        read_child 0x100800000,-11
        read_child 0xffffffff80000000,-11
        read_child 0,-11
        read_child APP_BASE,-11,APP_BASE
        read_child APP_BASE,-11,0x1007ffff8
        control 0xff,-1
        mov     byte [stage],'C'
        mov     [pid],r14
        mov     r13,r15
        launch PROCESS_SPAWN_IDENTIFIED,outsider_arg
        control CHILD_SUSPEND,-3
        call    send
        call    reap
        cmp     rdx,41
        jne     fail
        mov     r14,[pid]
        mov     r15,r13
        call    stopped

        mov     byte [stage],'R'
        write_reg 0,0xffff800000000000,-1
        write_reg 0,0x1007ef000,-1
        write_reg 1,APP_BASE+8,-1
        write_reg 1,0,-1
        write_reg 2,0x3202,-1
        write_reg 2,0x302,-1
        write_reg 2,2,-1
        write_reg 18,1,-1
        write_reg 17,1,-1,-1
        write_reg 17,1,-3,1
        write_reg 17,0xfedcba9876543210,0
        write_reg 0,start,0
        write_reg 1,0x100800000,0
        write_reg 2,0x203,0
        read_context 0
        cmp     qword [context_buffer+16],0x203
        jne     fail
        mov     byte [stage],'K'
        step_child 0x1007ef000,-1,0,PROCESS_CHILD_RUN_TO
        step_child start,0,0,PROCESS_CHILD_CHECK_TARGET
        step_child 0x1007ef000,-1,0,PROCESS_CHILD_CHECK_TARGET
        step_child 0x1007ffff8,-11,0,PROCESS_CHILD_RUN_UNTIL
        mov     dword [targets],0
        step_child targets,-1,0,PROCESS_CHILD_RUN_UNTIL
        mov     dword [targets],CHILD_TARGET_LIMIT+1
        step_child targets,-1,0,PROCESS_CHILD_RUN_UNTIL
        mov     dword [targets],CHILD_TARGET_LIMIT
        lea     rdi,[targets+8]
        mov     ecx,CHILD_TARGET_LIMIT-1
        lea     rax,[start]
        rep     stosq
        mov     rax,0x1007ef000
        mov     [rdi],rax
        step_child targets,-1,0,PROCESS_CHILD_RUN_UNTIL
        lea     rax,[after_cmp]
        mov     qword [targets+CHILD_TARGET_BYTES-8],rax
        mov     dword [targets+4],0
        step_child targets,0,0,PROCESS_CHILD_RUN_UNTIL
        ; Parent buffer changes cannot affect a trace already in progress.
        mov     qword [targets+CHILD_TARGET_BYTES-8],0
        call    .await_step
        read_context 0
        lea     rax,[after_cmp]
        cmp     [context_buffer],rax
        jne     fail
        write_reg 0,start,0
        mov     dword [targets],1
        mov     dword [targets+4],1
        step_child targets,0,0,PROCESS_CHILD_RUN_UNTIL
        call    .await_step
        read_context 0
        lea     rax,[after_cmp]
        cmp     [context_buffer],rax
        jne     fail
        write_reg 0,start,0
        step_child 0,-1
        step_child 0x100000000,-1
        step_child 1,-1,-1
        step_child 1,-3,1
        step_child 1,0
        call    .await_step
        jmp     .stepped
.await_step:
        mov     ebx,100
.stepping:
        call    sleep
        mov     rsi,r14
        mov     edi,PROCESS_CHILD_STATUS
        mov     eax,10
        syscall
        cmp     rax,CHILD_STOPPED
        je      .finished
        cmp     rax,CHILD_STEPPING
        jne     fail
        dec     ebx
        jnz     .stepping
        jmp     fail
.finished:
        ret
.stepped:
        read_context 0
        mov     rax,0xfedcba9876543210
        cmp     [context_buffer+17*8],rax
        jne     fail
        write_reg 17,0,0
        lea     rax,[after_cmp]
        cmp     [context_buffer],rax
        jne     fail
        test    dword [context_buffer+16],0x100
        jnz     fail
        mov     byte [stage],'D'
        control CHILD_RESUME,0
        write_reg 3,1,-12
        step_child targets,-12,0,PROCESS_CHILD_RUN_UNTIL
        step_child start,-12,0,PROCESS_CHILD_RUN_TO
        step_child 1,-12
        read_context -12
        read_child APP_BASE,-12
        mov     ebx,100
.poll:
        call    sleep
        call    status
        cmp     dword [info+THREAD_INFO_STATE],THREAD_STATE_EVENT
        je      .ready
        dec     ebx
        jnz     .poll
        jmp     fail
.ready:
        mov     byte [stage],'E'
        control CHILD_SUSPEND,0
        call    stopped
        read_context 0
        write_reg 3,1,-12
        lea     rax,[receive.woken]
        cmp     [context_buffer],rax
        jne     fail
        cmp     qword [context_buffer+8*8],EVENT_MESSAGE
        jne     fail
        mov     rax,0x0123456789abcdef
        cmp     [context_buffer+17*8],rax
        jne     fail
        mov     byte [stage],'J'
        read_child 0x100600ffc,CHILD_READ_BYTES
        mov     rax,0x0123456789abcdef
        cmp     qword [child_bytes],rax
        jne     fail
        mov     r13,qword [info+THREAD_INFO_CYCLES]
        call    send
        call    sleep
        call    stopped
        cmp     qword [info+THREAD_INFO_CYCLES],r13
        jne     fail
        mov     byte [stage],'F'
        control CHILD_DETACH,0
        write_reg 3,1,-3
        read_context -3
        read_child APP_BASE,-3
        control CHILD_SUSPEND,-3
        call    reap
        cmp     rdx,42
        jne     fail

        ; A run-to blocked inside WAIT_EVENT must be cancellable. Resume
        ; without TF so the child's first post-wait instruction is normal.
        mov     byte [stage],'T'
        launch PROCESS_SPAWN_SUSPENDED,wait_arg
        step_child receive.woken,0,0,PROCESS_CHILD_RUN_TO
        mov     ebx,100
.wait_trace:
        call    sleep
        call    status
        cmp     dword [info+THREAD_INFO_STATE],THREAD_STATE_EVENT
        je      .cancel
        dec     ebx
        jnz     .wait_trace
        jmp     fail
.cancel:
        control CHILD_SUSPEND,0
        read_context 0
        test    dword [context_buffer+16],0x100
        jnz     fail
        call    send
        control CHILD_RESUME,0
        call    reap
        cmp     rdx,42
        jne     fail
        mov     byte [stage],'G'
        launch PROCESS_SPAWN_SUSPENDED,forbidden_arg
        control CHILD_TERMINATE,0
        call    reap
        control CHILD_RESUME,-3
        mov     byte [stage],'H'
        launch PROCESS_SPAWN_IDENTIFIED,parent_arg
        call    reap
        test    rdx,rdx
        jle     fail
        mov     r14,rdx
        mov     ebx,100
.gone:
        call    sleep
        mov     rsi,r14
        xor     edx,edx
        mov     edi,PROCESS_THREAD_LOOKUP
        mov     eax,10
        syscall
        cmp     rax,-3
        je      .pass
        dec     ebx
        jnz     .gone
        jmp     fail
.pass:
        mov     byte [stage],'P'
fail:
        lea     rsi,[marker]
        jmp     report
forbidden:
        lea     rsi,[bad]
report:
        mov     [result],rax
        lea     rdx,[stage]
        mov     r10d,9
        xor     edi,edi
        mov     eax,11
        syscall
        xor     edi,edi
exit:
        xor     eax,eax
        syscall
        ud2

parent:
        launch PROCESS_SPAWN_SUSPENDED,forbidden_arg
        mov     rdi,r14
        jmp     exit
outsider:
        call    receive
        mov     r14,[pid]
        control CHILD_RESUME,-3
        step_child targets,-3,0,PROCESS_CHILD_RUN_UNTIL
        step_child start,-3,0,PROCESS_CHILD_RUN_TO
        step_child 1,-3
        write_reg 3,1,-3
        read_context -3
        read_child APP_BASE,-3
        control CHILD_TERMINATE,-3
        mov     edi,41
        jmp     exit
child:
        mov     r15,0x0123456789abcdef
        mov     rax,0x100600ffc
        mov     [rax],r15
        call    receive
        mov     edi,42
        jmp     exit
receive:
        mov     edi,EVENT_MESSAGE
        mov     rsi,EVENT_FOREVER
        mov     eax,SYS_WAIT_EVENT
        syscall
.woken:
        cmp     rax,EVENT_MESSAGE
        jne     fail
        lea     rsi,[pid]
        mov     edx,8
        mov     edi,7
        mov     eax,10
        syscall
        cmp     rax,8
        jne     fail
        ret
send:
        mov     rsi,r14
        lea     rdx,[pid]
        mov     r10d,8
        mov     edi,6
        mov     eax,10
        syscall
        test    rax,rax
        jnz     fail
        ret
sleep:
        mov     esi,3
        mov     edi,4
        mov     eax,10
        syscall
        ret
stopped:
        call    status
        cmp     dword [info+THREAD_INFO_STATE],THREAD_STATE_SUSPENDED
        jne     fail
        ret
status:
        mov     rsi,r14
        xor     edx,edx
        lea     r10,[info]
        mov     edi,SYSTEM_THREAD_INFO
        mov     eax,SYS_SYSTEM
        syscall
        test    rax,rax
        jnz     fail
        cmp     rdx,r15
        jne     fail
        ret
reap:
        mov     rsi,r14
        mov     edi,11
        mov     eax,10
        syscall
        test    rax,rax
        jnz     fail
        ret

wait_arg db 'c',0
parent_arg db 'p',0
outsider_arg db 'x',0
forbidden_arg db 'f',0
program db '/PROGRAMS/RUN.BIN',0
invalid db '/BAD.BIN',0
marker db '/STATUS.BIN',0
bad db '/RAN.BIN',0
