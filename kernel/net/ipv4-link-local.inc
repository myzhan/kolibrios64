; RFC 3927 address selection for NETWORK.INI ip_type=auto.
IPV4LL_PREFIX = 0xfea9
IPV4LL_PROBE_COUNT = 3
IPV4LL_ANNOUNCE_COUNT = 2
IPV4LL_ANNOUNCE_DELAY = 2 * EVENT_TICKS_PER_SECOND
IPV4LL_MAX_CONFLICTS = 10
IPV4LL_RATE_LIMIT = 60 * EVENT_TICKS_PER_SECOND

net_ipv4ll_tick:
        mov     al, [net_dhcp_state]
        cmp     al, DHCP_LINK_PROBE
        je      .due
        cmp     al, DHCP_LINK_LOCAL
        je      .announcing
        cmp     byte [net_dhcp_auto], 0
        je      .idle
        cmp     al, DHCP_TIMEOUT
        je      .begin
        cmp     al, DHCP_REJECTED
        jne     .idle
.begin:
        cmp     dword [net_ipv4], 0
        jne     .idle
        mov     byte [net_ipv4ll_conflicts], 0
        jmp     net_ipv4ll_select
.announcing:
        cmp     byte [net_ipv4ll_announce], 0
        je      .idle
.due:
        mov     rax, [irq_tick_count]
        cmp     rax, [net_ipv4ll_when]
        jb      .idle
        app_enter
        call    net_reap_tx
        cmp     byte [net_tx_busy], 0
        jne     .out
        cmp     byte [net_dhcp_state], DHCP_LINK_LOCAL
        je      .announce
        cmp     byte [net_ipv4ll_probes], 0
        je      .claim
        xor     edx, edx
        mov     eax, [net_ipv4ll_addr]
        call    net_arp_request_from
        dec     byte [net_ipv4ll_probes]
        mov     ecx, IPV4LL_ANNOUNCE_DELAY
        jz      .schedule
        mov     ecx, EVENT_TICKS_PER_SECOND + 1
        call    net_ipv4ll_random
        lea     ecx, [rdx + EVENT_TICKS_PER_SECOND]
        jmp     .schedule
.claim:
        mov     eax, [net_ipv4ll_addr]
        mov     [net_ipv4], eax
        mov     dword [net_mask], 0xffff
        mov     byte [net_dhcp_state], DHCP_LINK_LOCAL
.announce:
        mov     eax, [net_ipv4ll_addr]
        call    net_arp_request
        dec     byte [net_ipv4ll_announce]
        mov     ecx, IPV4LL_ANNOUNCE_DELAY
.schedule:
        add     rcx, [irq_tick_count]
        mov     [net_ipv4ll_when], rcx
.out:
        app_leave
.idle:
        ret

net_ipv4ll_select:
        sub     rsp, 40
.choose:
        mov     ecx, 254 * 256
        call    net_ipv4ll_random
        add     edx, 256
        xchg    dl, dh
        shl     edx, 16
        or      edx, IPV4LL_PREFIX
        cmp     edx, [net_ipv4ll_addr]
        je      .choose
        mov     [net_ipv4ll_addr], edx
        mov     byte [net_ipv4ll_probes], IPV4LL_PROBE_COUNT
        mov     byte [net_ipv4ll_announce], IPV4LL_ANNOUNCE_COUNT
        mov     byte [net_dhcp_state], DHCP_LINK_PROBE
        mov     ecx, EVENT_TICKS_PER_SECOND + 1
        call    net_ipv4ll_random
        cmp     byte [net_ipv4ll_conflicts], IPV4LL_MAX_CONFLICTS
        jb      .schedule
        mov     edx, IPV4LL_RATE_LIMIT
.schedule:
        add     rdx, [irq_tick_count]
        mov     [net_ipv4ll_when], rdx
        add     rsp, 40
        ret

; EDX is a random tick delay or address index in [0, ECX).
net_ipv4ll_random:
        rdtsc
        xor     eax, edx
        xor     eax, [net_mac]
        xor     eax, [irq_tick_count]
        xor     edx, edx
        div     ecx
        ret

; R12 = validated ARP frame. Carry indicates a consumed conflict.
net_ipv4ll_receive:
        cmp     word [r12 + 20], 0x0100
        je      .sender
        cmp     word [r12 + 20], 0x0200
        jne     .pass
.sender:
        mov     eax, [r12 + 22]
        cmp     eax, [r12 + 6]
        jne     .pass
        movzx   edx, word [r12 + 26]
        cmp     dx, [r12 + 10]
        jne     .pass
        cmp     eax, [net_mac]
        jne     .check
        cmp     dx, [net_mac + 4]
        je      .pass
.check:
        ; A peer advertising our configured IPv4 address is a conflict
        ; even outside link-local mode. An ARP query alone is not.
        test    byte [r12+22],1
        jnz     .pass
        movzx   edx,dx
        or      edx,eax
        jz      .pass
        movzx   ecx,byte [net_dhcp_state]
        sub     ecx,DHCP_LINK_PROBE
        cmp     ecx,DHCP_LINK_LOCAL-DHCP_LINK_PROBE
        jbe     .link_local
        mov     eax,[net_ipv4]
        test    eax,eax
        jz      .pass
        cmp     [r12+28],eax
        jne     .pass
        inc     word [net_conflicts]
        stc
        ret
.link_local:
        mov     eax, [net_ipv4ll_addr]
        cmp     [r12 + 28], eax
        je      .conflict
        test    ecx, ecx
        jnz     .pass
        cmp     word [r12 + 20], 0x0100
        jne     .pass
        cmp     dword [r12 + 28], 0
        jne     .pass
        cmp     [r12 + 38], eax
        jne     .pass
.conflict:
        inc     word [net_conflicts]
        sub     rsp, 40
        cmp     byte [net_ipv4ll_conflicts], IPV4LL_MAX_CONFLICTS
        jae     .reselect
        inc     byte [net_ipv4ll_conflicts]
.reselect:
        cmp     byte [net_dhcp_state], DHCP_LINK_LOCAL
        jne     .probe
        call    net_config_clear
        call    net_ipv4ll_reset_flows
.probe:
        call    net_ipv4ll_select
        add     rsp, 40
        stc
        ret
.pass:
        clc
        ret

; Relinquishing a local address invalidates in-flight traffic. Passive
; listeners and UDP port bindings can still receive on the next address.
net_ipv4ll_reset_flows:
        app_enter
        cmp     byte [net_ping_phase], PING_DONE
        jae     .udp
        cmp     qword [net_ping_owner], 0
        je      .udp
        mov     byte [net_ping_phase], PING_EXPIRED
.udp:
        mov     rdx,[net_udp_sockets]
.datagram:
        test    rdx,rdx
        jz      .streams
        cmp     byte [rdx + udp_tx_state], 0
        je      .clear_udp
        mov     byte [rdx + udp_tx_error], 1
.clear_udp:
        mov     r13, rdx
        call    net_udp_free_large
        mov     rdx, r13
        mov     byte [rdx + udp_tx_state], 0
        mov     byte [rdx + udp_rx_count], 0
        mov     byte [rdx + udp_rx_head], 0
        mov     qword [rdx + udp_cache_end], 0
        mov     rdx,[rdx+udp_next]
        jmp     .datagram
.streams:
        mov     r14,[net_tcp_sockets]
.stream:
        test    r14,r14
        jz      .streams_done
        mov     r13,r14
        mov     r14,[r13+tcp_next]
        cmp     byte [r13+tcp_state],TCP_LISTEN
        je      .stream
        call    tcp_fail
        jmp     .stream
.streams_done:
        call    tcp_time_wait_clear
        app_leave
        ret
