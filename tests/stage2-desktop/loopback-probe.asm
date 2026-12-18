; Run without a NIC or with an isolated NIC awaiting DHCP. Record the first failing stage on the test volume.
use64
org 0x100400000
        db 'K64APP01'
        dd 24,start-0x100400000
        dq 0
include '../../user/common/network.inc'
include '../../user/common/events.inc'
virtual at 0x100600000
stage   db ?
buf     rb 5000
record  rb NET_IF_SIZE * EXPECTED_INTERFACES
guard   db ?
diag    rb NET_DIAG_SIZE
endmark db ?
end virtual
macro op number
        mov     edi,number
        mov     eax,13
        syscall
end macro
macro wait_for number
        mov     edi,EVENT_STREAM_READ
        mov     esi,400
        mov     r9,r15
        if number = SYSTEM_NET_TCP_RECV
                xor     r9d,r9d
        end if
        mov     eax,SYS_WAIT_EVENT
        syscall
        cmp     rax,EVENT_STREAM_READ
        jne     report
        mov     r10,r15
        lea     rsi,[buf]
        mov     edx,4
        op      number
end macro
macro udp_ready expected
        mov     r8,r14
        mov     edi,EVENT_DGRAM_READ
        xor     esi,esi
        mov     eax,SYS_WAIT_EVENT
        syscall
        cmp     rax,expected
        jne     report
end macro
macro invalid_echo bytes, ttl, timeout
        mov     esi,0x0200007f
        mov     rdx,bytes
        mov     r8,ttl
        mov     r10,timeout
        op      SYSTEM_NET_ECHO
        cmp     rax,-1
        jne     report
end macro
snapshot:
        lea     rsi,[record]
        mov     edx,EXPECTED_INTERFACES
        op      SYSTEM_NET_INTERFACES
        cmp     rax,EXPECTED_INTERFACES
        jne     report
        cmp     byte [guard],0x5a
        jne     report
        mov     rax,qword [record+NET_INFO_RX]
        cmp     rax,qword [record+NET_INFO_TX]
        jne     report
        cmp     rax,qword [record+NET_IF_IP]
        jne     report
        cmp     rax,qword [record+NET_IF_IP+8]
        jne     report
        cmp     qword [record+NET_IF_ARP],0
        jne     report
        mov     rdx,qword [record+NET_IF_RX_BYTES]
        cmp     rdx,qword [record+NET_IF_TX_BYTES]
        jne     report
        ret
start:
        mov     byte [stage],'N'
        lea     rsi,[record]
        op      SYSTEM_NET_INFO
        test    rax,rax
        jnz     report
if EXPECTED_INTERFACES = 1
        cmp     dword [record+NET_INFO_IPV4],0
else
        op      SYSTEM_NET_DHCP_STATUS
        cmp     eax,DHCP_DISCOVER
end if
        jne     report
        mov     byte [stage],'I'
        xor     esi,esi
        xor     edx,edx
        op      SYSTEM_NET_INTERFACES
        cmp     rax,EXPECTED_INTERFACES
        jne     report
        xor     esi,esi
        mov     edx,EXPECTED_INTERFACES
        op      SYSTEM_NET_INTERFACES
        test    rax,rax
        jns     report
        mov     byte [guard],0x5a
        call    snapshot
        or      rax,rdx
        jnz     report
        cmp     dword [record+NET_INFO_IPV4],0x0100007f
        jne     report
        cmp     dword [record+NET_INFO_DRIVER],NET_CARD_LOOPBACK
        jne     report
        cmp     dword [record+NET_IF_MASK],255
        jne     report
        cmp     dword [record+NET_IF_MTU],65535
        jne     report
        mov     byte [stage],'D'
        xor     r10d,r10d
        lea     rsi,[diag]
        mov     byte [diag],0xab
        mov     byte [endmark],0x5a
        mov     edx,NET_DIAG_SIZE-1
        op      SYSTEM_NET_DIAGNOSTICS
        test    rax,rax
        jns     report
        cmp     byte [diag],0xab
        jne     report
        mov     edx,NET_DIAG_SIZE
        mov     r10d,EXPECTED_INTERFACES
        op      SYSTEM_NET_DIAGNOSTICS
        test    rax,rax
        jns     report
        xor     r10d,r10d
        op      SYSTEM_NET_DIAGNOSTICS
        test    rax,rax
        jnz     report
        cmp     byte [endmark],0x5a
        jne     report
        lea     rdi,[diag]
        mov     ecx,NET_DIAG_SIZE/8
        repe scasq
        jne     report
        mov     byte [stage],'E'
        invalid_echo 0,128,300
        invalid_echo 65501,128,300
        invalid_echo 1,0,300
        invalid_echo 1,256,300
        invalid_echo 1,1,0
        invalid_echo 1,1,0x100000000
        mov     byte [stage],'P'
        mov     esi,0x0200007f
        op      SYSTEM_NET_PING
        test    rax,rax
        js      report
        op      SYSTEM_NET_RESULT
        cmp     rax,NET_PING_REPLY
        jne     report
        call    snapshot
        cmp     rax,2
        jne     report
        cmp     rdx,72                ; two 20 + 8 + 8 byte IP packets
        jne     report
        mov     byte [stage],'U'
        mov     esi,23000
        op      SYSTEM_NET_UDP_OPEN
        cmp     eax,23000
        jne     report
        mov     esi,23001
        op      SYSTEM_NET_DGRAM_OPEN
        test    rax,rax
        jle     report
        mov     r14,rax
        udp_ready 0
        mov     dword [buf+4996],'echo'
        lea     rsi,[buf]
        mov     edx,5000
        mov     r8d,23001
        mov     r10d,0x0200007f
        op      SYSTEM_NET_UDP_SEND
        cmp     eax,5000
        jne     report
        mov     byte [stage],'D'
        udp_ready EVENT_DGRAM_READ
        udp_ready EVENT_DGRAM_READ
        mov     dword [buf+4996],0
        mov     r9,r14
        lea     rsi,[buf]
        mov     edx,5000
        op      SYSTEM_NET_DGRAM_RECV
        cmp     eax,5000
        jne     report
        cmp     dword [buf+4996],'echo'
        jne     report
        cmp     edx,0x0100007f
        jne     report
        cmp     r8d,23000
        jne     report
        udp_ready 0
        call    snapshot
        cmp     rax,3
        jne     report
        cmp     rdx,5100              ; 72 + 5000 + UDP and IP headers
        jne     report
        mov     byte [stage],'L'
        mov     esi,23000
        mov     edx,1
        op      SYSTEM_NET_TCP_LISTEN
        test    rax,rax
        jle     report
        mov     r15,rax
        mov     byte [stage],'C'
        mov     esi,0x0200007f
        mov     edx,23000
        op      SYSTEM_NET_TCP_CONNECT
        test    rax,rax
        js      report
        mov     byte [stage],'A'
        wait_for SYSTEM_NET_TCP_ACCEPT
        test    rax,rax
        jle     report
        cmp     edx,0x0100007f
        jne     report
        mov     r15,rax
        mov     byte [stage],'S'
        mov     r9,r15
        mov     r8,r14
        mov     edi,EVENT_STREAM_READ or EVENT_STREAM_WRITE or EVENT_DGRAM_READ
        mov     esi,100
        mov     eax,SYS_WAIT_EVENT
        syscall
        cmp     rax,EVENT_STREAM_WRITE
        jne     report
        mov     dword [buf],'ping'
        lea     rsi,[buf]
        mov     edx,4
        op      SYSTEM_NET_TCP_SEND
        cmp     eax,4
        jne     report
        mov     byte [stage],'R'
        mov     dword [buf],0
        wait_for SYSTEM_NET_STREAM_RECV
        cmp     eax,4
        jne     report
        cmp     dword [buf],'ping'
        jne     report
        mov     byte [stage],'B'
        mov     dword [buf],'pong'
        lea     rsi,[buf]
        mov     edx,4
        mov     r10,r15
        op      SYSTEM_NET_STREAM_SEND
        cmp     eax,4
        jne     report
        mov     dword [buf],0
        wait_for SYSTEM_NET_TCP_RECV
        cmp     eax,4
        jne     report
        cmp     dword [buf],'pong'
        jne     report
        mov     byte [stage],'F'
        op      SYSTEM_NET_TCP_CLOSE
        wait_for SYSTEM_NET_STREAM_RECV
        test    rax,rax
        jnz     report
        call    snapshot
        cmp     rax,9
        jb      report
        cmp     rdx,5100
        jbe     report
        cmp     qword [record+NET_IF_ICMP],2
        jne     report
        cmp     qword [record+NET_IF_UDP+8],1
        jne     report
        sub     rax,3
        cmp     qword [record+NET_IF_TCP],rax
        jne     report
        cmp     qword [record+NET_IF_TCP+8],rax
        jne     report
        mov     byte [stage],'M'
        mov     esi,0x0200007f
        mov     edx,1
        mov     r8d,255
        mov     r10d,1
        op      SYSTEM_NET_ECHO
        test    rax,rax
        jnz     report
        op      SYSTEM_NET_RESULT
        cmp     eax,NET_PING_REPLY
        jne     report
        cmp     r8d,0x0200007f
        jne     report
        cmp     r9d,64
        jne     report
        ; A SYN to an unused local port must fail before the first RTO.
        mov     byte [stage],'X'
        mov     esi,0x0200007f
        mov     edx,23001
        op      SYSTEM_NET_TCP_CONNECT
        test    rax,rax
        js      report
        mov     ebp,100
.refused:
        mov     edi,4
        mov     esi,1
        mov     eax,10
        syscall
        dec     ebp
        jz      report
        op      SYSTEM_NET_TCP_STATUS
        test    rax,rax
        jz      .refused
        cmp     rax,-7
        jne     report
        op      SYSTEM_NET_TCP_CLOSE
        test    rax,rax
        jnz     report
        ; Keep the original counter checks above independent of peer filtering.
        mov     byte [stage],'C'
        xor     r9d,r9d
        mov     r10d,0x0100007f
        mov     r8d,23001
        op      SYSTEM_NET_DGRAM_CONNECT
        test    rax,rax
        jnz     report
        mov     r8d,65536
        op      SYSTEM_NET_DGRAM_CONNECT
        test    rax,rax
        jns     report
        mov     r8d,23002
        call    .transmit
        test    rax,rax
        jns     report
        ; Same peer port but wrong address, then right address and wrong port.
        mov     r10d,0x0200007f
        mov     r8d,23000
        call    .filtered
        mov     r10d,0x0100007f
        mov     r8d,23002
        call    .filtered
        mov     byte [stage],'R'
        mov     r9,r14
        mov     r10d,0x0100007f
        mov     r8d,23000
        op      SYSTEM_NET_DGRAM_CONNECT
        test    rax,rax
        jnz     report
        call    .connected_send
        mov     r9,r14
        xor     r10d,r10d
        xor     r8d,r8d
        op      SYSTEM_NET_DGRAM_CONNECT
        cmp     rax,NET_UDP_AGAIN       ; reconnect cannot orphan queued data
        jne     report
        mov     r9,r14
        lea     rsi,[buf]
        mov     edx,4
        op      SYSTEM_NET_DGRAM_RECV
        cmp     eax,4
        jne     report
        cmp     r8d,23000
        jne     report
        mov     r9,r14
        xor     r10d,r10d
        xor     r8d,r8d
        op      SYSTEM_NET_DGRAM_CONNECT
        test    rax,rax
        jnz     report
        call    .connected_send
        mov     r9,r14
        op      SYSTEM_NET_DGRAM_PEEK
        cmp     rax,4
        jne     report
        mov     rsi,r14
        op      SYSTEM_NET_DGRAM_CLOSE
        test    rax,rax
        jnz     report
        mov     r8,r14
        mov     edi,EVENT_DGRAM_READ
        xor     esi,esi
        mov     eax,SYS_WAIT_EVENT
        syscall
        test    rax,rax
        jns     report
        mov     byte [stage],'+'
        jmp     report
.filtered:
        mov     r9,r14
        op      SYSTEM_NET_DGRAM_CONNECT
        test    rax,rax
        jnz     report
        call    .connected_send
        mov     r9,r14
        op      SYSTEM_NET_DGRAM_PEEK
        test    rax,rax
        jnz     report
        ret
.connected_send:
        xor     r10d,r10d
        xor     r8d,r8d
        call    .transmit
        cmp     rax,4
        jne     report
        ret
.transmit:
        lea     rsi,[buf]
        mov     edx,4
        op      SYSTEM_NET_UDP_SEND
        ret
report:
        xor     edi,edi
        lea     rsi,[marker]
        lea     rdx,[stage]
        mov     r10d,1
        mov     eax,11
        syscall
        xor     edi,edi
        xor     eax,eax
        syscall
marker db '/LOOP.TXT',0
