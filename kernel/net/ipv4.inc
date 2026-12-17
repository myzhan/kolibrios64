; Minimal local IPv4 receive path: ARP and ICMP echo.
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

; RSI frame, ECX bytes. The caller owns the RX descriptor throughout.
net_receive:
        app_enter
        mov     r12, rsi
        mov     r13d, ecx
        xor     ebx, ebx
        mov     eax, [r12]
        mov     edx, [r12 + 4]
        cmp     eax, [net_mac]
        jne     .broadcast
        cmp     dx, [net_mac + 4]
        jne     .broadcast
        cmp     word [r12 + 12], ETH_IPV4
        je      .ipv4
        jmp     .arp_type
.broadcast:
        cmp     eax, -1
        jne     .out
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
        call    net_dhcp_arp_reply
        call    net_udp_arp_reply
        call    net_tcp_arp_reply
        cmp     byte [net_ping_phase], PING_RESOLVE
        jne     .out
        mov     eax, [net_ping_next_hop]
        cmp     [r12 + 28], eax
        jne     .out
        mov     ax, [r12 + 26]
        mov     [net_ping_mac + 4], ax
        mov     eax, [r12 + 22]
        mov     [net_ping_mac], eax
        mov     byte [net_ping_phase], PING_SEND
        jmp     .out
.ipv4:
        cmp     r13d, ETH_HEADER + IP_HEADER + ICMP_HEADER
        jb      .out
        lea     r14, [r12 + ETH_HEADER]
        cmp     byte [r14], 0x45
        jne     .out
        cmp     byte [r14 + 8], 0
        je      .out
        test    word [r14 + 6], 0xffbf   ; reserved, MF and fragment offset
        jnz     .out
        movzx   eax, word [r14 + 2]
        xchg    al, ah
        cmp     eax, IP_HEADER + ICMP_HEADER
        jb      .out
        lea     ecx, [rax + ETH_HEADER]
        cmp     ecx, r13d
        ja      .out
        mov     r15d, eax
        mov     rsi, r14
        mov     ecx, IP_HEADER
        call    net_checksum
        test    ax, ax
        jnz     .out
        ; DHCP is the only protocol admitted before a local address
        ; exists for this datagram. All other traffic stays unicast-only.
        movzx   eax, byte [net_dhcp_state]
        cmp     eax, DHCP_RENEW
        jae     .dhcp_ports
        dec     eax
        cmp     eax, DHCP_REQUEST - DHCP_DISCOVER
        ja      .local
.dhcp_ports:
        cmp     byte [r14 + 9], IP_UDP
        jne     .local
        cmp     dword [r14 + IP_HEADER], 0x44004300
        jne     .local
        mov     rsi, r14
        mov     ecx, r15d
        call    net_dhcp_receive
        jmp     .out
.local:
        test    ebx, ebx
        jnz     .out
        mov     eax, [net_ipv4]
        test    eax, eax
        jz      .out
        cmp     [r14 + 16], eax
        jne     .out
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
        cmp     byte [net_tx_busy], 0
        jne     .out
        call    .link_reply
        mov     word [rdi + 12], ETH_IPV4
        add     rdi, ETH_HEADER
        mov     rsi, r14
        mov     ecx, r15d
        rep movsb
        lea     rbx, [net_tx_frame + ETH_HEADER]
        mov     eax, [rbx + 12]
        mov     [rbx + 16], eax
        mov     eax, [net_ipv4]
        mov     [rbx + 12], eax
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
        lea     ecx, [r15 + ETH_HEADER]
        call    net_send
        jmp     .out
.echo_reply:
        cmp     byte [net_trace_ttl], 0
        jne     .out
        cmp     byte [net_ping_phase], PING_AWAIT
        jne     .out
        cmp     r15d, IP_HEADER + PING_BYTES
        jne     .out
        mov     eax, [net_ping_target]
        cmp     [r14 + 12], eax
        jne     .out
        lea     rsi, [r14 + IP_HEADER]
        cmp     word [rsi + 4], PING_IDENT_WIRE
        jne     .out
        mov     ax, [net_ping_sequence]
        xchg    al, ah
        cmp     [rsi + 6], ax
        jne     .out
        mov     rax, PING_PAYLOAD
        cmp     [rsi + ICMP_HEADER], rax
        jne     .out
        mov     rax, [irq_tick_count]
        sub     rax, [net_ping_sent]
        mov     [net_ping_elapsed], rax
        mov     byte [net_ping_phase], PING_DONE
.out:
        app_leave
        ret
.tcp:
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
        call    net_tx_source
        mov     word [rdi + 12], ETH_IPV4
        add     rdi, ETH_HEADER
        mov     word [rdi], 0x0045
        mov     eax, ecx
        xchg    al, ah
        mov     [rdi + 2], ax
        mov     dword [rdi + 4], 0x00400000
        shl     r9d, 8
        or      r9d, IPV4_DEFAULT_TTL
        mov     [rdi + 8], r9d
        mov     eax, [net_ipv4]
        mov     [rdi + 12], eax
        mov     [rdi + 16], r8d
        mov     rsi, rdi
        mov     ecx, IP_HEADER
        call    net_checksum
        mov     [rdi + 10], ax
        add     rdi, IP_HEADER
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
