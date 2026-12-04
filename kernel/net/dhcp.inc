; BOOTP/DHCP acquisition for the selected Ethernet interface.
DHCP_PAYLOAD = 300
DHCP_FIXED = 240
DHCP_RETRIES = 3
DHCP_INTERVAL = 2 * EVENT_TICKS_PER_SECOND
DHCP_COOKIE = 0x63538263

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
        mov     dword [net_dhcp_lease], 0
        mov     byte [net_dhcp_state], DHCP_DISCOVER
        mov     byte [net_dhcp_tries], DHCP_RETRIES
        xor     eax, eax
        jmp     .out
.busy:
        mov     rax, FS_EBUSY
.out:
        add     rsp, 40
        ret

net_dhcp_tick:
        movzx   eax, byte [net_dhcp_state]
        dec     eax
        cmp     eax, DHCP_REQUEST - DHCP_DISCOVER
        ja      .idle
        mov     rax, [irq_tick_count]
        mov     rdx, [net_dhcp_when]
        cmp     rax, rdx
        jb      .idle
        add     rdx, DHCP_INTERVAL
        cmp     rax, rdx
        jae     .timeout
        cmp     byte [net_dhcp_tries], 0
        je      .timeout
        app_enter
        call    net_reap_tx
        cmp     byte [net_tx_busy], 0
        jne     .out
        dec     byte [net_dhcp_tries]
        mov     rax, [irq_tick_count]
        add     rax, DHCP_INTERVAL
        mov     [net_dhcp_when], rax
        lea     rdi, [net_tx_frame]
        mov     dword [rdi], -1
        mov     word [rdi + 4], -1
        mov     r8d, -1
        mov     r9d, IP_UDP
        mov     ecx, IP_HEADER + UDP_HEADER + DHCP_PAYLOAD
        call    net_ipv4_out
        ; DHCP acquisition originates at 0.0.0.0 even with a static fallback.
        lea     rsi, [rdi - IP_HEADER]
        mov     dword [rsi + 12], 0
        mov     word [rsi + 10], 0
        mov     ecx, IP_HEADER
        call    net_checksum
        mov     [rdi - IP_HEADER + 10], ax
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
        xchg    al, ah
        mov     [rbx + 8], ax
        mov     word [rbx + 10], 0x80
        mov     eax, [net_mac]
        mov     [rbx + 28], eax
        mov     ax, [net_mac + 4]
        mov     [rbx + 32], ax
        mov     dword [rbx + 236], DHCP_COOKIE
        mov     word [rbx + 240], 0x0135
        mov     byte [rbx + 242], 1
        mov     word [rbx + 243], 0x0437
        mov     dword [rbx + 245], 0x33060301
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
.timeout:
        mov     byte [net_dhcp_state], DHCP_TIMEOUT
        ret

; RSI = verified IPv4 header, ECX = IPv4 bytes. Ports 67 to 68 were checked.
net_dhcp_receive:
        app_enter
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
        cmp     eax, [rsi + 16]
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
        cmp     byte [net_dhcp_state], DHCP_REQUEST
        jne     .options
        mov     rax, [net_dhcp_offer + NET_CFG_MASK]
        mov     [net_config_candidate + NET_CFG_MASK], rax
        mov     eax, [net_dhcp_offer + NET_CFG_DNS]
        mov     [net_config_candidate + NET_CFG_DNS], eax
        mov     ebp, [net_dhcp_lease]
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
.advance:
        mov     rsi, rdi
        jmp     .option
.complete:
        mov     eax, r15d
        call    net_config_unicast
        jc      .out
        cmp     byte [net_dhcp_state], DHCP_DISCOVER
        je      .offer
        cmp     r15d, [net_dhcp_server]
        jne     .out
        cmp     r14d, 6
        je      .rejected
        cmp     r14d, 5
        jne     .out
        mov     eax, [net_config_candidate + NET_CFG_ADDRESS]
        cmp     eax, [net_dhcp_offer + NET_CFG_ADDRESS]
        jne     .out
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
        mov     byte [net_dhcp_state], DHCP_BOUND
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
        mov     [net_dhcp_lease], ebp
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
.out:
        app_leave
        ret
