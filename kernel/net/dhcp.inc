; BOOTP/DHCP acquisition and lease maintenance for the Ethernet interface.
DHCP_PAYLOAD = 300
DHCP_FIXED = 240
DHCP_RETRIES = 3
DHCP_RETRY_MIN = 4
DHCP_RETRY_MAX = 60
DHCP_INTERVAL = 2 * EVENT_TICKS_PER_SECOND
DHCP_COOKIE = 0x63538263
DHCP_RENEW = 8
DHCP_REBIND = 9

net_dhcp_start:
        sub     rsp, 40
        mov     rax, APP_ENOTREADY
        cmp     byte [net_ready], 0
        je      .out
        mov     rax, FS_EBUSY
        movzx   ecx, byte [net_dhcp_state]
        dec     ecx
        cmp     ecx, DHCP_REQUEST - DHCP_DISCOVER
        jbe     .out
        call    net_config_quiet
        jc      .busy
        cmp     byte [net_dhcp_state], DHCP_LINK_LOCAL
        jne     .new_transaction
        call    net_config_clear
.new_transaction:
        call    net_dhcp_begin
        xor     eax, eax
        jmp     .out
.busy:
        mov     rax, FS_EBUSY
.out:
        add     rsp, 40
        ret

net_dhcp_begin:
        sub     rsp, 40
        call    net_dhcp_transaction
        mov     byte [net_dhcp_state], DHCP_DISCOVER
        mov     byte [net_dhcp_tries], DHCP_RETRIES
        add     rsp, 40
        ret

net_dhcp_transaction:
        rdtsc
        xor     eax, [irq_tick_count]
        add     eax, [net_mac]
        cmp     eax, [net_dhcp_xid]
        jne     .transaction
        inc     eax
.transaction:
        mov     [net_dhcp_xid], eax
        mov     rax, [irq_tick_count]
        mov     [net_dhcp_when], rax
        mov     [net_dhcp_started], rax
        ret

net_dhcp_tick:
        cmp     byte [net_carrier_down],0
        jne     .idle
        mov     rax, [irq_tick_count]
        movzx   ecx, byte [net_dhcp_state]
        mov     rdx, [net_dhcp_expiry]
        test    rdx, rdx
        jz      .acquire
        cmp     rax, rdx
        jae     net_dhcp_restart
        cmp     ecx, DHCP_REQUEST
        jbe     .acquire
        cmp     ecx, DHCP_REBIND
        je      .scheduled
        cmp     rax, [net_dhcp_t2]
        jae     .rebind
        cmp     ecx, DHCP_RENEW
        je      .scheduled
        cmp     rax, [net_dhcp_t1]
        jb      .idle
        sub     rsp, 40
        call    net_dhcp_transaction
        mov     eax, [net_dhcp_bound_server]
        call    net_next_hop
        mov     [net_dhcp_hop], eax
        mov     byte [net_dhcp_has_mac], 0
        mov     byte [net_dhcp_state], DHCP_RENEW
        add     rsp, 40
        jmp     .send_due
.rebind:
        cmp     ecx, DHCP_RENEW
        je      .rebind_active
        sub     rsp, 40
        call    net_dhcp_transaction
        add     rsp, 40
.rebind_active:
        mov     byte [net_dhcp_state], DHCP_REBIND
        mov     [net_dhcp_when], rax
        jmp     .send_due
.acquire:
        cmp     ecx,DHCP_TIMEOUT
        je      .retry
        cmp     ecx,DHCP_REJECTED
        je      .retry
        dec     ecx
        cmp     ecx, DHCP_REQUEST - DHCP_DISCOVER
        ja      .idle
        mov     rdx, [net_dhcp_when]
        cmp     rax, rdx
        jb      .idle
        add     rdx, DHCP_INTERVAL
        cmp     rax, rdx
        jae     .timeout
        cmp     byte [net_dhcp_tries], 0
        je      .timeout
        jmp     .send_due
.scheduled:
        cmp     rax, [net_dhcp_when]
        jb      .idle
.send_due:
        app_enter
        call    net_reap_tx
        cmp     byte [net_tx_busy], 0
        jne     .out
        cmp     byte [net_dhcp_state], DHCP_RENEW
        jb      .schedule_acquire
        jne     .schedule_rebind
        cmp     byte [net_dhcp_has_mac], 0
        jne     .schedule_renew
        mov     eax, [net_dhcp_hop]
        test    eax, eax
        jz      .out
        call    net_arp_request
        mov     rax, [irq_tick_count]
        add     rax, EVENT_TICKS_PER_SECOND
        mov     [net_dhcp_when], rax
        jmp     .out
.schedule_rebind:
        mov     rdx, [net_dhcp_expiry]
        jmp     .schedule_lease
.schedule_renew:
        mov     rdx, [net_dhcp_t2]
.schedule_lease:
        mov     rax, [irq_tick_count]
        sub     rdx, rax
        shr     rdx, 1
        mov     ecx, 60 * EVENT_TICKS_PER_SECOND
        cmp     rdx, rcx
        cmovb   rdx, rcx
        add     rax, rdx
        jmp     .frame
.schedule_acquire:
        dec     byte [net_dhcp_tries]
        mov     rax, [irq_tick_count]
        add     rax, DHCP_INTERVAL
.frame:
        mov     [net_dhcp_when], rax
        lea     rdi, [net_tx_frame]
        mov     dword [rdi], -1
        mov     word [rdi + 4], -1
        mov     r8d, -1
        cmp     byte [net_dhcp_state], DHCP_RENEW
        jne     .ipv4
        mov     eax, [net_dhcp_mac]
        mov     [rdi], eax
        mov     ax, [net_dhcp_mac + 4]
        mov     [rdi + 4], ax
        mov     r8d, [net_dhcp_bound_server]
.ipv4:
        mov     r9d, IP_UDP
        mov     ecx, IP_HEADER + UDP_HEADER + DHCP_PAYLOAD
        call    net_ipv4_out
        cmp     byte [net_dhcp_state], DHCP_RENEW
        jae     .udp
        ; DHCP acquisition originates at 0.0.0.0 even with a static fallback.
        lea     rsi, [rdi - IP_HEADER]
        mov     dword [rsi + 12], 0
        mov     word [rsi + 10], 0
        mov     ecx, IP_HEADER
        call    net_checksum
        mov     [rdi - IP_HEADER + 10], ax
.udp:
        mov     dword [rdi], 0x43004400
        mov     word [rdi + 4], (((UDP_HEADER + DHCP_PAYLOAD) and 0xff) shl 8) or ((UDP_HEADER + DHCP_PAYLOAD) shr 8)
        mov     word [rdi + 6], 0
        lea     rbx, [rdi + UDP_HEADER]
        mov     rdi, rbx
        xor     eax, eax
        mov     ecx, DHCP_PAYLOAD / 4
        cld
        rep     stosd
        mov     dword [rbx], 0x00060101
        mov     eax, [net_dhcp_xid]
        mov     [rbx + 4], eax
        mov     rax, [irq_tick_count]
        sub     rax, [net_dhcp_started]
        mov     ecx, EVENT_TICKS_PER_SECOND
        xor     edx, edx
        div     rcx
        mov     ecx, 65535
        cmp     rax, rcx
        cmova   rax, rcx
        xchg    al, ah
        mov     [rbx + 8], ax
        mov     eax, [net_mac]
        mov     [rbx + 28], eax
        mov     ax, [net_mac + 4]
        mov     [rbx + 32], ax
        mov     dword [rbx + 236], DHCP_COOKIE
        mov     word [rbx + 240], 0x0135
        mov     byte [rbx + 242], 1
        mov     word [rbx + 243], 0x0437
        mov     dword [rbx + 245], 0x33060301
        cmp     byte [net_dhcp_state], DHCP_RENEW
        jae     .renew
        mov     word [rbx + 10], 0x80
        cmp     byte [net_dhcp_state], DHCP_REQUEST
        je      .request
        mov     word [rbx + 249], 0x0433 ; request the stock infinite lease
        mov     dword [rbx + 251], -1
        mov     byte [rbx + 255], -1
        jmp     .send
.request:
        mov     byte [rbx + 242], 3
        mov     word [rbx + 249], 0x0432
        mov     eax, [net_dhcp_offer + NET_CFG_ADDRESS]
        mov     [rbx + 251], eax
        mov     word [rbx + 255], 0x0436
        mov     eax, [net_dhcp_server]
        mov     [rbx + 257], eax
        mov     byte [rbx + 261], -1
        jmp     .send
.renew:
        mov     byte [rbx + 242], 3
        mov     eax, [net_ipv4]
        mov     [rbx + 12], eax        ; ciaddr for renewal and rebinding
        mov     byte [rbx + 249], -1
.send:
        lea     rsi, [rbx - UDP_HEADER - IP_HEADER]
        mov     ecx, UDP_HEADER + DHCP_PAYLOAD
        call    net_transport_checksum
        test    ax, ax
        jnz     .sum
        mov     ax, -1
.sum:
        mov     [rbx - 2], ax
        mov     ecx, ETH_HEADER + IP_HEADER + UDP_HEADER + DHCP_PAYLOAD
        call    net_send
.out:
        app_leave
.idle:
        ret
.retry:
        cmp     byte [net_dhcp_retry],0
        je      .idle
        cmp     rax,[net_dhcp_when]
        jb      .idle
        ; Honor a manual configuration and the socket/probe exclusion.
        sub     rsp,40
        call    net_dhcp_start
        add     rsp,40
        test    eax,eax
        jz      .idle
        mov     rax,[irq_tick_count]
        add     rax,EVENT_TICKS_PER_SECOND
        mov     [net_dhcp_when],rax
        ret
.timeout:
        mov     byte [net_dhcp_state], DHCP_TIMEOUT
net_dhcp_backoff:
        movzx   eax,byte [net_dhcp_retry]
        test    eax,eax
        jz      .done
        lea     edx,[rax+rax]
        mov     ecx,DHCP_RETRY_MAX
        cmp     edx,ecx
        cmova   edx,ecx
        mov     [net_dhcp_retry],dl
        imul    eax,EVENT_TICKS_PER_SECOND
        add     rax,[irq_tick_count]
        mov     [net_dhcp_when],rax
.done:
        ret

; R12 points to an ARP reply verified by the Ethernet receive path.
net_dhcp_arp_reply:
        cmp     byte [net_dhcp_state], DHCP_RENEW
        jne     .out
        cmp     byte [net_dhcp_has_mac], 0
        jne     .out
        mov     eax, [net_dhcp_hop]
        cmp     [r12 + 28], eax
        jne     .out
        mov     eax, [r12 + 22]
        mov     [net_dhcp_mac], eax
        mov     ax, [r12 + 26]
        mov     [net_dhcp_mac + 4], ax
        mov     byte [net_dhcp_has_mac], 1
        mov     rax, [irq_tick_count]
        mov     [net_dhcp_when], rax
.out:
        ret

; RSI = verified IPv4 header, ECX = IPv4 bytes. Ports 67 to 68 were checked.
net_dhcp_receive:
        app_enter
        sub     rsp, 16
        mov     qword [rsp + 32], 0      ; options 58 and 59 in seconds
        mov     r12, rsi
        sub     ecx, IP_HEADER
        cmp     ecx, UDP_HEADER + DHCP_FIXED + 1
        jb      .out
        cmp     ecx, UDP_HEADER + NET_UDP_PAYLOAD
        ja      .out
        movzx   eax, word [r12 + IP_HEADER + 4]
        xchg    al, ah
        cmp     ecx, eax
        jne     .out
        lea     r13, [r12 + IP_HEADER + rcx]
        cmp     word [r12 + IP_HEADER + 6], 0
        je      .payload
        call    net_transport_checksum
        test    ax, ax
        jnz     .out
.payload:
        lea     rsi, [r12 + IP_HEADER + UDP_HEADER]
        cmp     word [rsi], 0x0102
        jne     .out
        cmp     byte [rsi + 2], 6
        jne     .out
        mov     eax, [net_dhcp_xid]
        cmp     [rsi + 4], eax
        jne     .out
        mov     eax, [net_mac]
        cmp     [rsi + 28], eax
        jne     .out
        mov     ax, [net_mac + 4]
        cmp     [rsi + 32], ax
        jne     .out
        cmp     dword [rsi + 236], DHCP_COOKIE
        jne     .out
        mov     eax, [r12 + 16]
        cmp     eax, -1
        je      .destination
        cmp     byte [net_dhcp_state], DHCP_RENEW
        jae     .live_destination
        cmp     eax, [rsi + 16]
        jne     .out
        jmp     .destination
.live_destination:
        cmp     eax, [net_ipv4]
        jne     .out
.destination:
        xor     ebx, ebx               ; option presence mask
        xor     r14d, r14d             ; message type
        xor     r15d, r15d             ; server identifier
        xor     ebp, ebp               ; lease seconds
        mov     eax, [rsi + 16]
        mov     [net_config_candidate + NET_CFG_ADDRESS], eax
        mov     qword [net_config_candidate + NET_CFG_MASK], 0
        mov     dword [net_config_candidate + NET_CFG_DNS], 0
        cmp     byte [net_dhcp_state], DHCP_RENEW
        jae     .retain_live
        cmp     byte [net_dhcp_state], DHCP_REQUEST
        jne     .options
        mov     rax, [net_dhcp_offer + NET_CFG_MASK]
        mov     [net_config_candidate + NET_CFG_MASK], rax
        mov     eax, [net_dhcp_offer + NET_CFG_DNS]
        mov     [net_config_candidate + NET_CFG_DNS], eax
        mov     ebp, [net_dhcp_offer_lease]
        jmp     .options
.retain_live:
        test    eax, eax
        jnz     .retain_options
        mov     eax, [net_ipv4]
        mov     [net_config_candidate + NET_CFG_ADDRESS], eax
.retain_options:
        mov     rax, [net_config + NET_CFG_MASK]
        mov     [net_config_candidate + NET_CFG_MASK], rax
        mov     eax, [net_dns]
        mov     [net_config_candidate + NET_CFG_DNS], eax
.options:
        add     rsi, DHCP_FIXED
.option:
        cmp     rsi, r13
        jae     .out
        movzx   eax, byte [rsi]
        inc     rsi
        test    eax, eax
        jz      .option
        cmp     eax, 255
        je      .complete
        cmp     rsi, r13
        jae     .out
        movzx   edx, byte [rsi]
        inc     rsi
        lea     rdi, [rsi + rdx]
        cmp     rdi, r13
        ja      .out
        cmp     eax, 53
        je      .type
        cmp     eax, 54
        je      .server
        cmp     eax, 51
        je      .lease
        cmp     eax, 58
        je      .timer
        cmp     eax, 59
        je      .timer
        cmp     eax, 1
        je      .mask
        cmp     eax, 3
        je      .router
        cmp     eax, 6
        jne     .advance
        mov     ecx, NET_CFG_DNS
        jmp     .list
.router:
        mov     ecx, NET_CFG_GATEWAY
.list:
        cmp     edx, 4
        jb      .out
        test    edx, 3
        jnz     .out
        jmp     .store_option
.mask:
        cmp     edx, 4
        jne     .out
        mov     ecx, NET_CFG_MASK
.store_option:
        bts     rbx, rax
        jc      .out
        mov     eax, [rsi]
        mov     [net_config_candidate + rcx], eax
        jmp     .advance
.type:
        bts     rbx, rax
        jc      .out
        cmp     edx, 1
        jne     .out
        movzx   r14d, byte [rsi]
        jmp     .advance
.server:
        bts     rbx, rax
        jc      .out
        cmp     edx, 4
        jne     .out
        mov     r15d, [rsi]
        jmp     .advance
.lease:
        bts     rbx, rax
        jc      .out
        cmp     edx, 4
        jne     .out
        mov     ebp, [rsi]
        bswap   ebp
        test    ebp, ebp
        jz      .out
        jmp     .advance
.timer:
        bts     rbx, rax
        jc      .out
        cmp     edx, 4
        jne     .out
        mov     edx, [rsi]
        bswap   edx
        mov     [rsp + 32 + (rax - 58)*4], edx
.advance:
        mov     rsi, rdi
        jmp     .option
.complete:
        mov     eax, r15d
        call    net_config_unicast
        jc      .out
        cmp     byte [net_dhcp_state], DHCP_DISCOVER
        je      .offer
        cmp     byte [net_dhcp_state], DHCP_RENEW
        jae     .live_ack
        cmp     r15d, [net_dhcp_server]
        jne     .out
        cmp     r14d, 6
        je      .rejected
        cmp     r14d, 5
        jne     .out
        mov     eax, [net_config_candidate + NET_CFG_ADDRESS]
        cmp     eax, [net_dhcp_offer + NET_CFG_ADDRESS]
        jne     .out
        jmp     .commit
.live_ack:
        mov     rax, [irq_tick_count]
        cmp     rax, [net_dhcp_expiry]
        jae     .restart
        cmp     byte [net_dhcp_state], DHCP_REBIND
        je      .any_server
        cmp     r15d, [net_dhcp_bound_server]
        jne     .out
.any_server:
        cmp     r14d, 6
        je      .restart
        cmp     r14d, 5
        jne     .out
        test    ebp, ebp
        jz      .out
        mov     eax, [net_config_candidate + NET_CFG_ADDRESS]
        cmp     eax, [net_ipv4]
        jne     .out
.commit:
        cmp     dword [net_config_candidate + NET_CFG_MASK], 0
        je      .out
        cmp     byte [net_dhcp_dns_fixed], 0
        je      .validate_ack
        mov     eax, [net_dhcp_fixed_dns]
        mov     [net_config_candidate + NET_CFG_DNS], eax
.validate_ack:
        call    net_config_validate
        jc      .out
        call    net_config_apply
        mov     [net_dhcp_lease], ebp
        mov     [net_dhcp_bound_server], r15d
        mov     ecx, ebp
        mov     edx, [rsp + 32]
        mov     r8d, [rsp + 36]
        call    net_dhcp_set_deadlines
        mov     byte [net_dhcp_state], DHCP_BOUND
        cmp     byte [net_dhcp_retry],0
        je      .out
        mov     byte [net_dhcp_retry],DHCP_RETRY_MIN
        jmp     .out
.offer:
        cmp     r14d, 2
        jne     .out
        cmp     dword [net_config_candidate + NET_CFG_MASK], 0
        jne     .validate
        bt      rbx, 1
        jc      .out
        movzx   edx, byte [net_config_candidate + NET_CFG_ADDRESS]
        mov     eax, 255
        cmp     edx, 128
        jb      .default_mask
        mov     eax, 65535
        cmp     edx, 192
        jb      .default_mask
        mov     eax, 0xffffff
.default_mask:
        mov     [net_config_candidate + NET_CFG_MASK], eax
.validate:
        call    net_config_validate
        jc      .out
        mov     [net_dhcp_server], r15d
        mov     [net_dhcp_offer_lease], ebp
        lea     rsi, [net_config_candidate]
        lea     rdi, [net_dhcp_offer]
        mov     ecx, NET_CONFIG_SIZE / 4
        cld
        rep     movsd
        mov     byte [net_dhcp_state], DHCP_REQUEST
        mov     byte [net_dhcp_tries], DHCP_RETRIES
        mov     rax, [irq_tick_count]
        mov     [net_dhcp_when], rax
        jmp     .out
.rejected:
        mov     byte [net_dhcp_state], DHCP_REJECTED
        call    net_dhcp_backoff
        jmp     .out
.restart:
        call    net_dhcp_restart
.out:
        add     rsp, 16
        app_leave
        ret

; ECX lease, EDX T1, R8D T2 in seconds. Zero timers use the RFC defaults.
net_dhcp_set_deadlines:
        mov     qword [net_dhcp_expiry], 0
        test    ecx, ecx
        jz      .out
        cmp     ecx, -1
        je      .out
        imul    rcx, EVENT_TICKS_PER_SECOND
        mov     rax, [irq_tick_count]
        add     rax, rcx
        mov     [net_dhcp_expiry], rax
        mov     r9, rcx
        shr     r9, 1                   ; T1 = half the lease
        lea     r10, [rcx * 8]
        sub     r10, rcx
        shr     r10, 3                  ; T2 = seven eighths of the lease
        imul    rdx, EVENT_TICKS_PER_SECOND
        imul    r8, EVENT_TICKS_PER_SECOND
        test    rdx, rdx
        cmovz   rdx, r9
        test    r8, r8
        cmovz   r8, r10
        cmp     rdx, r8
        jae     .invalid
        cmp     r8, rcx
        jb      .set
.invalid:
        mov     rdx, r9
        mov     r8, r10
.set:
        mov     rax, [irq_tick_count]
        add     rdx, rax
        add     r8, rax
        mov     [net_dhcp_t1], rdx
        mov     [net_dhcp_t2], r8
.out:
        ret

; A NAK during maintenance or a lease timeout invalidates the old address.
net_dhcp_restart:
        app_enter
        mov     qword [net_dhcp_expiry], 0
        mov     dword [net_dhcp_lease], 0
        call    net_config_clear
        call    tcp_time_wait_clear
        call    net_probe_expire_all
        call    net_udp_release_all
        mov     r14,[net_tcp_sockets]
.stream:
        test    r14,r14
        jz      .streams_done
        mov     r13,r14
        mov     r14,[r13+tcp_next]
        call    tcp_fail
        jmp     .stream
.streams_done:
        call    net_dhcp_begin
        app_leave
        ret
