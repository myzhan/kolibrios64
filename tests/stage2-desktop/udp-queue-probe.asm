; The peer sends each burst before its delimiter on a second endpoint.
use64
org 0x100400000
        db 'K64APP01'
        dd 24,start-0x100400000
        dq 0
include '../../user/common/network.inc'
virtual at 0x100600000
payload rd NET_UDP_PAYLOAD/4
end virtual

macro system_op op
        mov     edi,op
        mov     eax,13
        syscall
end macro

start:
        mov     esi,54321
        system_op SYSTEM_NET_UDP_OPEN
        cmp     rax,54321
        jne     fail
        mov     esi,54322
        system_op SYSTEM_NET_DGRAM_OPEN
        test    rax,rax
        jle     fail
        mov     r15,rax
        xor     r14d,r14d
        mov     r13d,6
        call    burst
        mov     r13d,16
        call    burst
        xor     r9d,r9d
        system_op SYSTEM_NET_DGRAM_PEEK
        test    rax,rax
        jnz     fail
        call    receive
        cmp     rax,NET_UDP_AGAIN
        jne     fail
        mov     r14d,99
        call    signal
        jmp     done
fail:
        add     r14d,100
        call    signal
done:
        mov     edi,4
        mov     esi,100
        mov     eax,10
        syscall
        xor     edi,edi
        xor     eax,eax
        syscall
signal:
        mov     [payload],r14d
        lea     rsi,[payload]
        mov     edx,4
        mov     r10d,0202000ah
        mov     r8d,41000
        system_op SYSTEM_NET_UDP_SEND
        ret
burst:
        call    signal
.wait:
        mov     edi,4
        mov     esi,1
        mov     eax,10
        syscall
        mov     r9,r15
        system_op SYSTEM_NET_DGRAM_PEEK
        test    rax,rax
        jz      .wait
        cmp     rax,4
        jne     fail
        lea     rsi,[payload]
        mov     edx,4
        mov     r9,r15
        system_op SYSTEM_NET_DGRAM_RECV
        cmp     rax,NET_UDP_AGAIN
        je      .wait
        cmp     rax,4
        jne     fail
        cmp     dword [payload],777
        jne     fail
        ; A short buffer must not consume the head or modify the target.
        lea     rsi,[payload]
        mov     edx,3
        system_op SYSTEM_NET_UDP_RECV
        cmp     rax,-10
        jne     fail
        cmp     dword [payload],777
        jne     fail
.next:
        xor     r9d,r9d
        system_op SYSTEM_NET_DGRAM_PEEK
        cmp     rax,4
        jne     fail
        call    receive
        cmp     rax,4
        jne     fail
        cmp     [payload],r14d
        jne     fail
        cmp     edx,0202000ah
        jne     fail
        sub     r8d,42000
        cmp     r8d,r14d
        jne     fail
        inc     r14d
        cmp     r14d,r13d
        jb      .next
        ret
receive:
        lea     rsi,[payload]
        mov     edx,NET_UDP_PAYLOAD
        system_op SYSTEM_NET_UDP_RECV
        ret
