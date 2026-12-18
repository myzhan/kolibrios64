; The peer sends each burst before its delimiter on a second endpoint.
use64
org 0x100400000
        db 'K64APP01'
        dd 24,start-0x100400000
        dq 0
include '../../user/common/network.inc'
virtual at 0x100600000
payload rd (NET_UDP_MAX + 1) / 4
records rb NET_IF_SIZE * NET_IF_CAPACITY
diag rb NET_DIAG_SIZE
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
        mov     r14d,19
        mov     r9,r15
        mov     esi,255
        system_op SYSTEM_NET_DGRAM_TTL
        cmp     rax,255
        jne     fail
        xor     r9d,r9d
        mov     esi,256
        system_op SYSTEM_NET_DGRAM_TTL
        test    rax,rax
        jns     fail
        xor     esi,esi
        system_op SYSTEM_NET_DGRAM_TTL
        cmp     rax,NET_SOCKET_TTL
        jne     fail
        mov     byte [records],0x5a
        lea     rsi,[records]
        mov     edx,1
        system_op SYSTEM_NET_INTERFACES
        cmp     rax,-10
        jne     fail
        cmp     byte [records],0x5a
        jne     fail
        mov     esi,6302000ah
        mov     r10d,NET_ARP_SET
        xor     r8d,r8d
        mov     rdx,060504030201h       ; multicast MAC must be rejected
        system_op SYSTEM_NET_ARP
        test    rax,rax
        jns     fail
        mov     rdx,060504030202h
        system_op SYSTEM_NET_ARP
        test    rax,rax
        jnz     fail
        mov     r10d,1
        lea     rsi,[diag]
        mov     edx,NET_DIAG_SIZE
        system_op SYSTEM_NET_DIAGNOSTICS
        test    rax,rax
        jnz     fail
        cmp     qword [diag+NET_DIAG_COUNT],1
        jne     fail
        cmp     dword [diag+NET_DIAG_TABLE+NET_ARP_IP],6302000ah
        jne     fail
        cmp     dword [diag+NET_DIAG_TABLE+NET_ARP_TTL],-1
        jne     fail
        mov     rax,01060504030202h
        cmp     qword [diag+NET_DIAG_TABLE+NET_ARP_MAC],rax
        jne     fail
        mov     esi,6302000ah
        mov     r10d,NET_ARP_REMOVE
        system_op SYSTEM_NET_ARP
        test    rax,rax
        jnz     fail
        system_op SYSTEM_NET_ARP
        cmp     rax,-3
        jne     fail
        ; Some PHYs are still negotiating when the desktop starts.
        ; Wait for carrier before the first wire operation, at most 5 s.
        mov     ebp,500
.link:
        lea     rsi,[records]
        mov     edx,NET_IF_CAPACITY
        system_op SYSTEM_NET_INTERFACES
        cmp     eax,2
        jne     fail
        test    byte [records+NET_IF_SIZE+NET_INFO_FLAGS],NET_FLAG_LINK_DOWN
        jz      .announce
        mov     edi,4
        mov     esi,1
        mov     eax,10
        syscall
        dec     ebp
        jnz     .link
        jmp     fail
.announce:
        mov     r10d,NET_ARP_ANNOUNCE
        system_op SYSTEM_NET_ARP
        test    rax,rax
        jnz     fail
        mov     r14d,20
        mov     r10d,0f02000ah          ; assigned unicast address
        mov     r12d,r10d
        call    destination
        mov     r10d,0100007fh
        mov     r12d,r10d
        call    destination
        mov     r12d,0202000ah
        mov     r10d,0ffffffffh
        call    destination
        xor     r9d,r9d
        mov     esi,37
        system_op SYSTEM_NET_DGRAM_TTL
        cmp     rax,37
        jne     fail
        mov     r10d,0ff02000ah
        call    destination
        mov     r10d,05634abefh          ; 239.171.52.86 -> 01:00:5e:2b:34:56
        call    destination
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
        lea     rsi,[records]
        mov     edx,NET_IF_CAPACITY
        system_op SYSTEM_NET_INTERFACES
        cmp     eax,2
        jne     fail
        cmp     qword [records+NET_INFO_RX],2
        jne     fail
        cmp     qword [records+NET_IF_TX_BYTES],64
        jne     fail
        cmp     dword [records+NET_IF_SIZE+NET_INFO_IPV4],0f02000ah
        jne     fail
        cmp     qword [records+NET_IF_SIZE+NET_IF_RX_BYTES],0
        je      fail
        cmp     qword [records+NET_IF_SIZE+NET_IF_TX_BYTES],0
        je      fail
        cmp     qword [records+NET_IF_UDP],2
        jne     fail
        cmp     qword [records+NET_IF_SIZE+NET_IF_UDP],0
        je      fail
        cmp     qword [records+NET_IF_SIZE+NET_IF_UDP+8],0
        je      fail
        mov     r14d,99
        call    signal
.large:
        mov     edi,4
        mov     esi,1
        mov     eax,10
        syscall
        xor     r9d,r9d
        system_op SYSTEM_NET_DGRAM_PEEK
        test    rax,rax
        jz      .large
        cmp     rax,NET_UDP_MAX
        jne     fail
        lea     rsi,[payload]
        mov     edx,NET_UDP_MAX-1
        system_op SYSTEM_NET_UDP_RECV
        cmp     rax,-10
        jne     fail
        cmp     dword [payload],99
        jne     fail
        lea     rsi,[payload]
        mov     edx,NET_UDP_MAX
        system_op SYSTEM_NET_UDP_RECV
        cmp     rax,NET_UDP_MAX
        jne     fail
        cmp     edx,0202000ah
        jne     fail
        cmp     r8d,41001
        jne     fail
        mov     edx,NET_UDP_MAX+1
        call    echo
        cmp     rax,-1
        jne     fail
        mov     edx,NET_UDP_MAX
        call    echo
        cmp     rax,NET_UDP_MAX
        jne     fail
        jmp     done
echo:
        lea     rsi,[payload]
        mov     r10d,0202000ah
        mov     r8d,41001
        system_op SYSTEM_NET_UDP_SEND
        ret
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
; The host echoes both broadcasts and injects invalid addresses before
; each valid reply. A local route must work without transmitting at all.
destination:
        mov     [payload],r14d
        lea     rsi,[payload]
        mov     edx,4
        mov     r8d,54321
        system_op SYSTEM_NET_UDP_SEND
        cmp     eax,4
        jne     fail
.wait:
        mov     edi,4
        mov     esi,1
        mov     eax,10
        syscall
        call    receive
        cmp     rax,NET_UDP_AGAIN
        je      .wait
        cmp     rax,4
        jne     fail
        cmp     edx,r12d
        jne     fail
        cmp     [payload],r14d
        jne     fail
        inc     r14d
        ret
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
