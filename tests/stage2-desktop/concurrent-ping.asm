; The host withholds replies until all probes have reached the wire.
; Each process validates its own result and exits with its role on error.
use64
include '../../user/common/process.inc'
include '../../user/common/console.inc'
include '../../user/common/network.inc'
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24,start-APP_BASE
        dq 0
virtual at 0x100600000
children rq 6
stage db ?
end virtual

macro net op
        mov     edi,op
        mov     eax,13
        syscall
end macro

start:
        movzx   ebx,byte [rdi]
        test    ebx,ebx
        jnz     child
        xor     r14d,r14d
        lea     r15,[children]
.spawn:
        mov     byte [stage],'S'
        lea     rsi,[program]
        lea     rdx,[roles]
        lea     rdx,[rdx+r14*2]
        mov     edi,PROCESS_SPAWN_CHECKED
        mov     eax,SYS_PROCESS
        syscall
        test    rax,rax
        jle     report
        mov     [r15+r14*8],rax
        inc     r14d
        cmp     r14d,6
        jb      .spawn
        xor     r14d,r14d
.wait:
        mov     byte [stage],'W'
        mov     rsi,[r15+r14*8]
        mov     edi,PROC_WAIT_BLOCK
        mov     eax,SYS_PROCESS
        syscall
        test    rax,rax
        jnz     report
        test    rdx,rdx
        jz      .next
        mov     [stage],dl
        jmp     report
.next:
        inc     r14d
        cmp     r14d,6
        jb      .wait
        ; An uncollected request from an exited child must not survive.
        mov     byte [stage],'L'
        mov     esi,0x0100007f
        net     SYSTEM_NET_PING
        test    rax,rax
        jnz     report
        net     SYSTEM_NET_RESULT
        cmp     eax,NET_PING_REPLY
        jne     report
        mov     byte [stage],'+'
report:
        xor     edi,edi
        lea     rsi,[marker]
        lea     rdx,[stage]
        mov     r10d,1
        mov     eax,11
        syscall
        jmp     success

child:
        net     SYSTEM_NET_RESULT
        test    rax,rax
        jnz     fail
        mov     esi,0x0202000a
        cmp     bl,'T'
        je      .trace
        cmp     bl,'P'
        je      .ping
        cmp     bl,'X'
        jne     .echo
        ; Exit with a live request to a different next hop.
        mov     esi,0x6302000a
        net     SYSTEM_NET_PING
        test    rax,rax
        jnz     fail
        jmp     success
.trace:
        mov     edx,3
        net     SYSTEM_NET_TRACE
        jmp     .started
.ping:
        net     SYSTEM_NET_PING
        jmp     .started
.echo:
        mov     edx,17
        mov     r8d,ebx
        mov     r10d,600
        cmp     bl,'D'
        jne     .begin
        mov     r10d,180
.begin:
        net     SYSTEM_NET_ECHO
.started:
        test    rax,rax
        jnz     fail
        mov     esi,0x0100007f
        net     SYSTEM_NET_PING
        cmp     rax,-12
        jne     fail
.poll:
        mov     edi,PROC_SLEEP
        mov     esi,2
        mov     eax,SYS_PROCESS
        syscall
        net     SYSTEM_NET_RESULT
        cmp     eax,NET_PING_PENDING
        je      .poll
        cmp     bl,'D'
        je      .timeout
        cmp     bl,'T'
        je      .hop
        cmp     eax,NET_PING_REPLY
        jne     fail
        cmp     bl,'P'
        je      .collected
        cmp     r8d,0x0202000a
        jne     fail
        add     r9d,10
        cmp     r9d,ebx
        jne     fail
        jmp     .collected
.timeout:
        cmp     eax,NET_PING_TIMEOUT
        jne     fail
        jmp     .collected
.hop:
        cmp     eax,NET_TRACE_HOP
        jne     fail
        cmp     r8d,0x5802000a
        jne     fail
.collected:
        net     SYSTEM_NET_RESULT
        test    rax,rax
        jnz     fail
success:
        xor     edi,edi
        jmp     exit
fail:
        mov     edi,ebx
exit:
        xor     eax,eax
        syscall
program db '/PROGRAMS/RUN.BIN',0
roles   db 'A',0,'T',0,'X',0,'B',0,'P',0,'D',0
marker  db '/PROBE.TXT',0
