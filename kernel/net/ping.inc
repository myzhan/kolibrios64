PING_RESOLVE = 1
PING_SEND = 2
PING_AWAIT = 3
PING_DONE = 4
PING_EXPIRED = 5
PING_IDENT_WIRE = 0x644b
PING_PAYLOAD = 'K64PING!'
PING_BYTES = ICMP_HEADER + 8
PING_TICKS = 3 * EVENT_TICKS_PER_SECOND

app_h_network:
        app_enter
        mov     r12, rcx
        mov     rbp, [app_task_running]
        mov     rax, [r12 + CPU_FRAME_RDI]
        cmp     eax, SYSTEM_NET_INFO
        je      .info
        cmp     eax, SYSTEM_NET_RESULT
        je      .result
        cmp     byte [net_ready], 0
        je      .not_ready
        cmp     byte [net_carrier_down],0
        jne     .not_ready
        cmp     qword [net_ping_owner], 0
        jne     .busy
        mov     rax, [r12 + CPU_FRAME_RSI]
        mov     edx, eax
        cmp     rax, rdx
        jne     .invalid
        test    al, al
        jz      .invalid
        cmp     al, 224
        jae     .invalid
        mov     [net_ping_owner], rbp
        mov     [net_ping_target], eax
        xor     edx, edx
        mov     [net_ping_elapsed], rdx
        cmp     eax, [net_ipv4]
        je      .instant
        call    net_next_hop
        test    eax, eax
        jz      .no_route
        mov     [net_ping_next_hop], eax
        inc     word [net_ping_sequence]
        mov     rax, [irq_tick_count]
        mov     [net_ping_next_try], rax
        add     rax, PING_TICKS
        mov     [net_ping_deadline], rax
        mov     byte [net_ping_phase], PING_RESOLVE
        jmp     .ok
.instant:
        mov     byte [net_ping_phase], PING_DONE
        jmp     .ok
.result:
        xor     eax, eax
        cmp     rbp, [net_ping_owner]
        jne     .out
        mov     eax, NET_PING_PENDING
        cmp     byte [net_ping_phase], PING_DONE
        jb      .out
        mov     eax, NET_PING_REPLY
        cmp     byte [net_ping_phase], PING_DONE
        je      .elapsed
        mov     eax, NET_PING_TIMEOUT
.elapsed:
        mov     rdx, [net_ping_elapsed]
        mov     [r12 + CPU_FRAME_RDX], rdx
        call    net_ping_release
        jmp     .out
.info:
        mov     rcx, [r12 + CPU_FRAME_RSI]
        mov     edx, NET_INFO_SIZE
        mov     r8d, 1
        call    fsys_check_range
        test    eax, eax
        jnz     .signed
        lea     rdi, [net_info]
        movzx   eax, byte [net_ready]
        movzx   edx, byte [net_carrier_down]
        shl     edx,1
        or      eax,edx
        mov     [rdi + NET_INFO_FLAGS], rax
        mov     eax, [net_mac]
        mov     [rdi + NET_INFO_MAC], eax
        mov     ax, [net_mac + 4]
        mov     [rdi + NET_INFO_MAC + 4], ax
        mov     eax, [net_ipv4]
        mov     [rdi + NET_INFO_IPV4], eax
        mov     eax, [net_driver_kind]
        mov     [rdi + NET_INFO_DRIVER], eax
        mov     rax, [net_rx_packets]
        mov     [rdi + NET_INFO_RX], rax
        mov     rax, [net_tx_packets]
        mov     [rdi + NET_INFO_TX], rax
        mov     rcx, [r12 + CPU_FRAME_RSI]
        mov     rdx, rdi
        mov     r8d, NET_INFO_SIZE
        call    fsys_copy_to_user
.signed:
        cdqe
        jmp     .out
.ok:
        xor     eax, eax
        jmp     .out
.invalid:
        mov     rax, APP_EINVAL
        jmp     .out
.no_route:
        call    net_ping_release
.not_ready:
        mov     rax, APP_ENOTREADY
        jmp     .out
.busy:
        mov     rax, FS_EBUSY
.out:
        app_leave
        ret

; RBP current or exiting app. No registers are changed.
net_ping_release:
        cmp     rbp, [net_ping_owner]
        jne     .out
        mov     qword [net_ping_owner], 0
        mov     byte [net_ping_phase], 0
.out:
        ret

net_ping_tick:
        movzx   eax, byte [net_ping_phase]
        test    eax, eax
        jz      .skip
        cmp     eax, PING_DONE
        jae     .skip
        app_enter
        mov     r12d, eax
        mov     r13, [irq_tick_count]
        cmp     r13, [net_ping_deadline]
        jae     .expired
        cmp     byte [net_ready], 0
        je      .expired
        cmp     byte [net_carrier_down],0
        jne     .expired
        call    net_reap_tx
        cmp     byte [net_tx_busy], 0
        jne     .out
        cmp     r12d, PING_RESOLVE
        je      .arp
        cmp     r12d, PING_SEND
        je      .echo
        jmp     .out
.expired:
        mov     byte [net_ping_phase], PING_EXPIRED
        jmp     .out
.arp:
        cmp     r13, [net_ping_next_try]
        jb      .out
        add     r13, EVENT_TICKS_PER_SECOND / 2
        mov     [net_ping_next_try], r13
        mov     eax, [net_ping_next_hop]
        call    net_arp_request
        jmp     .out
.echo:
        lea     rdi, [net_tx_frame]
        mov     eax, [net_ping_mac]
        mov     [rdi], eax
        mov     ax, [net_ping_mac + 4]
        mov     [rdi + 4], ax
        mov     r8d, [net_ping_target]
        mov     r9d, IP_ICMP
        mov     ecx, IP_HEADER + PING_BYTES
        call    net_ipv4_out
        mov     rbx, rdi
        mov     dword [rbx], 8
        mov     word [rbx + 4], PING_IDENT_WIRE
        mov     ax, [net_ping_sequence]
        xchg    al, ah
        mov     [rbx + 6], ax
        mov     rax, PING_PAYLOAD
        mov     [rbx + ICMP_HEADER], rax
        mov     rsi, rbx
        mov     ecx, PING_BYTES
        call    net_checksum
        mov     [rbx + 2], ax
        mov     [net_ping_sent], r13
        mov     byte [net_ping_phase], PING_AWAIT
        mov     ecx, ETH_HEADER + IP_HEADER + PING_BYTES
        call    net_send
.out:
        app_leave
.skip:
        ret
