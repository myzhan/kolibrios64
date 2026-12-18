; Ethernet, ARP and local IPv4 dispatch.
ETH_HEADER = 14
ETH_ARP = 0x0608
ETH_IPV4 = 0x0008
ARP_SIZE = 28
IP_HEADER = 20
IP_ICMP = 1
IP_TCP = 6
IP_UDP = 17
ICMP_HEADER = 8
IPV4_DEFAULT_TTL = 64

include 'loopback.inc'
include 'ipv4-fragments.inc'
include 'ipv4-options.inc'

; RSI frame, ECX bytes. The caller owns the RX descriptor throughout.
net_receive:
        app_enter
        mov     r12, rsi
        mov     r13d, ecx
        add     [net_rx_bytes], r13
        xor     ebx, ebx
        mov     eax, [r12]
        mov     edx, [r12 + 4]
        cmp     eax, [net_mac]
        jne     .broadcast
        cmp     dx, [net_mac + 4]
        jne     .broadcast
        cmp     word [r12+12],ETH_PPP_DISCOVERY
        je      .pppoe
        cmp     word [r12+12],ETH_PPP_SESSION
        jne     .unicast_type
.pppoe:
        call    net_pppoe_input
        jmp     .out
.unicast_type:
        cmp     word [r12 + 12], ETH_IPV4
        je      .ipv4
        jmp     .arp_type
.broadcast:
        cmp     eax, -1
        je      .all
        and     eax, 0x80ffffff
        cmp     eax, 0x005e0001         ; IPv4 group prefix 01:00:5e:0
        jne     .out
        cmp     word [r12 + 12], ETH_IPV4
        jne     .out
        mov     ebx, 2
        jmp     .ipv4
.all:
        cmp     dx, -1
        jne     .out
        mov     ebx, 1
        cmp     word [r12 + 12], ETH_IPV4
        je      .ipv4
.arp_type:
        cmp     word [r12 + 12], ETH_ARP
        jne     .out
        cmp     r13d, ETH_HEADER + ARP_SIZE
        jb      .out
        cmp     dword [r12 + 14], 0x00080100
        jne     .out
        cmp     word [r12 + 18], 0x0406
        jne     .out
        inc     qword [net_nic_stats + NET_IF_ARP - NET_IF_IP]
        call    net_ipv4ll_receive
        jc      .out
        mov     eax, [net_ipv4]
        test    eax, eax
        jz      .out
        cmp     [r12 + 38], eax
        jne     .out
        cmp     word [r12 + 20], 0x0200
        je      .arp_reply
        cmp     word [r12 + 20], 0x0100
        jne     .out
        cmp     byte [net_tx_busy], 0
        jne     .out
        call    .link_reply
        mov     word [rdi + 12], ETH_ARP
        mov     dword [rdi + 14], 0x00080100
        mov     dword [rdi + 18], 0x02000406
        mov     eax, [net_mac]
        mov     [rdi + 22], eax
        mov     ax, [net_mac + 4]
        mov     [rdi + 26], ax
        mov     eax, [net_ipv4]
        mov     [rdi + 28], eax
        mov     eax, [r12 + 22]
        mov     [rdi + 32], eax
        mov     ax, [r12 + 26]
        mov     [rdi + 36], ax
        mov     eax, [r12 + 28]
        mov     [rdi + 38], eax
        mov     ecx, ETH_HEADER + ARP_SIZE
        call    net_send
        jmp     .out
.arp_reply:
        mov     eax, [net_mac]
        cmp     [r12 + 32], eax
        jne     .out
        mov     ax, [net_mac + 4]
        cmp     [r12 + 36], ax
        jne     .out
        mov     eax, [r12 + 22]
        cmp     [r12 + 6], eax
        jne     .out
        mov     ax, [r12 + 26]
        cmp     [r12 + 10], ax
        jne     .out
        test    byte [r12 + 22], 1
        jnz     .out
        movzx   eax, word [r12 + 26]
        or      eax, [r12 + 22]
        jz      .out
        call    net_arp_learn
        call    net_dhcp_arp_reply
        call    net_udp_arp_reply
        call    net_tcp_arp_reply
        call    net_probe_arp_reply
        jmp     .out
; ECX IPv4 bytes in the private loopback frame. Only internal callers
; can enter here. The Ethernet path cannot select it by packet contents.
.loopback:
        app_enter
        lea     r12, [net_loop_frame]
        mov     r13d, ecx
        inc     qword [net_loop_packets]
        add     [net_loop_bytes], r13
        add     r13d, ETH_HEADER
        xor     ebx, ebx
.ipv4:
        cmp     r13d, ETH_HEADER + IP_HEADER + 1
        jb      .out
        lea     r14, [r12 + ETH_HEADER]
        movzx   edx, byte [r14]
        sub     edx, 0x45
        cmp     edx, 10                 ; version 4 and 5..15 words
        ja      .out
        shl     edx, 2
        cmp     byte [r14 + 8], 0
        je      .out
        test    byte [r14 + 6], 0x80     ; reserved
        jnz     .out
        movzx   eax, word [r14 + 2]
        xchg    al, ah
        lea     ecx, [rdx + IP_HEADER]
        cmp     eax, ecx
        jbe     .out
        lea     ecx, [rax + ETH_HEADER]
        cmp     ecx, r13d
        ja      .out
        mov     r15d, eax
        mov     r13d, edx               ; wire option bytes for reassembly
        mov     rsi, r14
        lea     ecx, [r13 + IP_HEADER]
        call    net_checksum
        test    ax, ax
        jnz     .out
        test    r13d, r13d
        jz      .base_header
        cmp     r12, net_loop_frame     ; loopback always emits IHL 5
        je      .out
        call    net_ipv4_options
        jc      .out
        lea     r12, [net_frag_rx]
        lea     r14, [r12 + ETH_HEADER]
        sub     r15d, r13d
.base_header:
        cmp     r12, net_loop_frame
        je      .protocol
        inc     qword [net_nic_stats]
        cmp     byte [r14 + 12], 224    ; group addresses cannot be sources
        jae     .out
        cmp     byte [r14 + 12], 127     ; loopback never arrives over Ethernet
        je      .out
        mov     eax, [net_ipv4]
        test    eax, eax
        jz      .check_target
        cmp     eax, [r14 + 12]          ; local peers never arrive by NIC
        je      .out
.check_target:
        cmp     ebx, 2
        jne     .unicast
        cmp     byte [r14 + 9], IP_UDP
        jne     .out
        mov     eax, [r14 + 16]
        call    net_multicast_mac
        jnc     .out
        cmp     [r12], eax
        jne     .out
        shr     rax, 32
        cmp     [r12 + 4], ax
        jne     .out
.unicast:
        cmp     byte [r14 + 16], 127
        je      .out
        test    word [r14 + 6], 0xff3f   ; MF or fragment offset
        jz      .transport
        call    net_accept_destination
        jnc     .out
        call    net_frag_receive
        test    rax, rax
        jz      .out
        mov     r12, rax
        lea     r14, [r12 + ETH_HEADER]
        movzx   eax, word [r14 + 2]
        xchg    al, ah
        mov     r15d, eax
        lea     r13d, [r15 + ETH_HEADER]
.transport:
        cmp     r15d, IP_HEADER + ICMP_HEADER
        jb      .out
        ; DHCP is the only protocol admitted before a local address
        ; exists for this datagram.
        movzx   eax, byte [net_dhcp_state]
        cmp     eax, DHCP_RENEW
        jae     .dhcp_ports
        dec     eax
        cmp     eax, DHCP_REQUEST - DHCP_DISCOVER
        ja      .local
.dhcp_ports:
        cmp     ebx, 2
        je      .local
        cmp     byte [r14 + 9], IP_UDP
        jne     .local
        cmp     dword [r14 + IP_HEADER], 0x44004300
        jne     .local
        mov     rsi, r14
        mov     ecx, r15d
        inc     qword [net_nic_stats + NET_IF_UDP - NET_IF_IP]
        call    net_dhcp_receive
        jmp     .out
.local:
        call    net_accept_destination
        jnc     .out
.protocol:
        ; Count one dispatch per reassembled transport datagram.
        movzx   eax, byte [r14 + 9]
        call    net_protocol_offset
        test    eax, eax
        jz      .out
        cmp     r12, net_loop_frame
        jne     .nic_stats
        inc     qword [net_loop_stats]
        inc     qword [net_loop_stats + 8]
        inc     qword [net_loop_stats + rax]
        inc     qword [net_loop_stats + rax + 8]
        jmp     .dispatch
.nic_stats:
        inc     qword [net_nic_stats + rax]
.dispatch:
        cmp     byte [r14 + 9], IP_TCP
        je      .tcp
        cmp     byte [r14 + 9], IP_UDP
        je      .udp
        cmp     byte [r14 + 9], IP_ICMP
        jne     .out
        lea     rsi, [r14 + IP_HEADER]
        lea     ecx, [r15 - IP_HEADER]
        call    net_checksum
        test    ax, ax
        jnz     .out
        cmp     word [r14 + IP_HEADER], 0
        je      .echo_reply
        cmp     word [r14 + IP_HEADER], 8
        jne     .trace_error
        cmp     r12, net_loop_frame
        je      .local_echo
        cmp     byte [net_tx_busy], 0
        jne     .out
        cmp     r15d, 1500
        jbe     .short_echo
        cmp     dword [net_frag_left], 0
        jne     .out
        lea     rdi, [net_frag_tx]
        call    .link_to
        jmp     .echo_header
.short_echo:
        call    .link_reply
.echo_header:
        mov     word [rdi + 12], ETH_IPV4
        add     rdi, ETH_HEADER
        mov     rsi, r14
        mov     ecx, r15d
        mov     rbx, rdi
        rep movsb
        jmp     .reply
.local_echo:
        mov     rbx, r14
.reply:
        mov     eax, [rbx + 12]
        mov     edx, [rbx + 16]
        mov     [rbx + 16], eax
        mov     [rbx + 12], edx
        mov     byte [rbx + 8], IPV4_DEFAULT_TTL
        mov     word [rbx + 10], 0
        mov     rsi, rbx
        mov     ecx, IP_HEADER
        call    net_checksum
        mov     [rbx + 10], ax
        add     rbx, IP_HEADER
        mov     byte [rbx], 0
        mov     word [rbx + 2], 0
        mov     rsi, rbx
        lea     ecx, [r15 - IP_HEADER]
        call    net_checksum
        mov     [rbx + 2], ax
        cmp     r12, net_loop_frame
        jne     .wire_echo
        mov     ecx, r15d
        call    .loopback               ; echo reply cannot recurse again
        jmp     .out
.wire_echo:
        cmp     r15d, 1500
        jbe     .single_echo
        sub     r15d, IP_HEADER
        call    net_frag_start
        jmp     .out
.single_echo:
        lea     ecx, [r15 + ETH_HEADER]
        call    net_send
        jmp     .out
.echo_reply:
        lea     rsi, [r14 + IP_HEADER]
        cmp     word [rsi + 4], PING_IDENT_WIRE
        jne     .out
        mov     ax, [rsi + 6]
        xchg    al, ah
        call    net_probe_find
        test    rbp, rbp
        jz      .out
        cmp     byte [rbp + task_trace_ttl], 0
        jne     .out
        cmp     byte [rbp + task_ping_phase], PING_AWAIT
        jne     .out
        lea     ecx, [r15 - IP_HEADER]
        cmp     ecx, [rbp + task_ping_length]
        jne     .out
        mov     eax, [rbp + task_ping_target]
        cmp     [r14 + 12], eax
        jne     .out
        cmp     byte [rbp + task_ping_ttl], 0
        jne     .verify_data
        mov     rax, PING_PAYLOAD
        cmp     [rsi + ICMP_HEADER], rax
        jne     .out
        jmp     .reply_ok
.verify_data:
        add     rsi, ICMP_HEADER
        sub     ecx, ICMP_HEADER
        lea     rdx, [ping_pattern]
        xor     eax, eax
.verify_byte:
        mov     bl, [rdx + rax]
        cmp     [rsi], bl
        jne     .out
        inc     rsi
        inc     eax
        and     eax, 31
        dec     ecx
        jnz     .verify_byte
        mov     al, [r14 + 8]
        mov     [rbp + task_trace_code], al
.reply_ok:
        mov     rax, [irq_tick_count]
        sub     rax, [rbp + task_ping_sent]
        mov     [rbp + task_ping_elapsed], rax
        mov     byte [rbp + task_ping_phase], PING_DONE
.out:
        app_leave
        ret
.tcp:
        cmp     r12, net_loop_frame
        je      .tcp_local
        call    tcp_input_enqueue
        jmp     .out
.tcp_local:
        mov     rsi, r14
        mov     ecx, r15d
        call    net_tcp_receive
        jmp     .out
.udp:
        mov     rsi, r14
        mov     ecx, r15d
        call    net_udp_receive
        jmp     .out
.trace_error:
        cmp     byte [r14 + IP_HEADER], 11
        je      .trace
        cmp     byte [r14 + IP_HEADER], 3
        jne     .out
.trace:
        call    net_trace_receive
        jmp     .out

.link_reply:
        lea     rdi, [net_tx_frame]
.link_to:
        mov     eax, [r12 + 6]
        mov     [rdi], eax
        mov     ax, [r12 + 10]
        mov     [rdi + 4], ax
        mov     eax, [net_mac]
        mov     [rdi + 6], eax
        mov     ax, [net_mac + 4]
        mov     [rdi + 10], ax
        ret

; RSI bytes, ECX length. AX is the checksum in wire byte order.
net_checksum:
        xor     edx, edx
.word:
        cmp     ecx, 2
        jb      .tail
        movzx   eax, word [rsi]
        add     edx, eax
        add     rsi, 2
        sub     ecx, 2
        jmp     .word
.tail:
        test    ecx, ecx
        jz      .fold
        movzx   eax, byte [rsi]
        add     edx, eax
.fold:
        movzx   eax, dx
        shr     edx, 16
        add     eax, edx
        mov     edx, eax
        shr     edx, 16
        add     ax, dx
        not     ax
        ret

; EAX wire-order destination. Return a directly reachable next hop or zero.
net_next_hop:
        mov     ecx, [net_ipv4]
        test    ecx, ecx
        jz      .unavailable
        cmp     ax, IPV4LL_PREFIX
        je      .out
        cmp     cx, IPV4LL_PREFIX
        je      .out
        mov     edx, eax
        xor     edx, ecx
        test    edx, [net_mask]
        jz      .out
        mov     eax, [net_gateway]
.out:
        ret
.unavailable:
        xor     eax, eax
        ret

; EAX = IP protocol, returns offset in stats or zero for unknown.
net_protocol_offset:
        cmp     eax, IP_ICMP
        je      .icmp
        cmp     eax, IP_UDP
        je      .udp
        cmp     eax, IP_TCP
        je      .tcp
        xor     eax, eax
        ret
.icmp:
        mov     eax, NET_IF_ICMP - NET_IF_IP
        ret
.udp:
        mov     eax, NET_IF_UDP - NET_IF_IP
        ret
.tcp:
        mov     eax, NET_IF_TCP - NET_IF_IP
        ret

; RDX points to a kernel-built Ethernet frame. Count fragments at IP
; level, but only the first fragment contributes to transport totals.
net_count_tx:
        cmp     word [rdx + 12], ETH_ARP
        jne     .ip
        inc     qword [net_nic_stats + NET_IF_ARP - NET_IF_IP + 8]
        ret
.ip:
        cmp     word [rdx + 12], ETH_IPV4
        jne     .out
        inc     qword [net_nic_stats + 8]
        test    word [rdx + ETH_HEADER + 6], 0xff1f
        jnz     .out
        movzx   eax, byte [rdx + ETH_HEADER + 9]
        call    net_protocol_offset
        test    eax, eax
        jz      .out
        inc     qword [net_nic_stats + rax + 8]
.out:
        ret

; EAX wire-order address. The TX buffer must be available.
net_arp_request:
        mov     edx, [net_ipv4]
; EAX = target and EDX = sender IPv4 (zero when probing).
net_arp_request_from:
        mov     r8d, eax
        lea     rdi, [net_tx_frame]
        mov     dword [rdi], -1
        mov     word [rdi + 4], -1
        call    net_tx_source
        mov     word [rdi + 12], ETH_ARP
        mov     dword [rdi + 14], 0x00080100
        mov     dword [rdi + 18], 0x01000406
        mov     eax, [net_mac]
        mov     [rdi + 22], eax
        mov     ax, [net_mac + 4]
        mov     [rdi + 26], ax
        mov     [rdi + 28], edx
        mov     dword [rdi + 32], 0
        mov     word [rdi + 36], 0
        mov     [rdi + 38], r8d
        mov     ecx, ETH_HEADER + ARP_SIZE
        jmp     net_send

; RDI Ethernet frame with destination MAC, R8D destination IPv4, R9D
; protocol, ECX total IPv4 bytes. Return RDI at transport header.
net_ipv4_out:
        mov     edx, [net_ipv4]
net_ipv4_out_from:
        shl     r9d,8
        or      r9d,IPV4_DEFAULT_TTL
; Socket callers provide the two header bytes in R9W (protocol:TTL).
net_ipv4_out_ttl:
        call    net_tx_source
        mov     word [rdi + 12], ETH_IPV4
        add     rdi, ETH_HEADER
        mov     word [rdi], 0x0045
        mov     eax, ecx
        xchg    al, ah
        mov     [rdi + 2], ax
        mov     dword [rdi + 4], 0x00400000
        mov     eax, r8d
        and     eax, 0xf0
        cmp     eax, 0xe0
        jne     .ttl_ready
        mov     r9b,1                    ; group traffic stays on this link
.ttl_ready:
        mov     [rdi + 8], r9d
        mov     [rdi + 12], edx
        mov     [rdi + 16], r8d
        mov     rsi, rdi
        mov     ecx, IP_HEADER
        call    net_checksum
        mov     [rdi + 10], ax
        add     rdi, IP_HEADER
        ret

; RCX socket TTL field, R12 syscall frame. Never truncate the caller's value.
net_socket_ttl:
        mov     rax,[r12+CPU_FRAME_RSI]
        cmp     rax,255
        ja      .invalid
        test    eax,eax
        jz      .read
        mov     [rcx],al
.read:
        movzx   eax,byte [rcx]
        ret
.invalid:
        mov     rax,APP_EINVAL
        ret

net_tx_source:
        mov     eax, [net_mac]
        mov     [rdi + 6], eax
        mov     ax, [net_mac + 4]
        mov     [rdi + 10], ax
        ret

; RSI IPv4 header and ECX TCP or UDP bytes. Return checksum in AX.
net_transport_checksum:
        lea     rdi, [net_transport_pseudo]
        mov     rax, [rsi + 12]
        stosq
        movzx   eax, byte [rsi + 9]
        shl     eax, 8
        stosw
        mov     eax, ecx
        xchg    al, ah
        stosw
        add     rsi, IP_HEADER
        mov     r8d, ecx
        rep movsb
        lea     rsi, [net_transport_pseudo]
        lea     ecx, [r8 + UDP_PSEUDO]
        jmp     net_checksum
