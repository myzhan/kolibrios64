PING_RESOLVE = 1
PING_SEND = 2
PING_AWAIT = 3
PING_DONE = 4
PING_EXPIRED = 5
PING_IDENT_WIRE = 0x644b
PING_PAYLOAD = 'K64PING!'
PING_BYTES = ICMP_HEADER + 8
PING_TICKS = 3 * EVENT_TICKS_PER_SECOND
TRACE_BYTES = UDP_HEADER + 5
TRACE_PORT_WIRE = 0x9a82       ; UDP port 33434, in wire order

app_h_network:
        app_enter
        mov     r12, rcx
        mov     rbp, [app_task_running]
        mov     rax, [r12 + CPU_FRAME_RDI]
        cmp     eax, SYSTEM_NET_INTERFACES
        je      .interfaces
        cmp     eax, SYSTEM_NET_INFO
        je      .info
        cmp     eax, SYSTEM_NET_RESULT
        je      .result
        cmp     byte [r12 + CPU_FRAME_RSI], 127
        je      .owner
        cmp     byte [net_ready], 0
        je      .not_ready
        cmp     byte [net_carrier_down],0
        jne     .not_ready
.owner:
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
        xor     edx, edx
        cmp     qword [r12 + CPU_FRAME_RDI], SYSTEM_NET_TRACE
        jne     .request
        mov     rdx, [r12 + CPU_FRAME_RDX]
        lea     rcx, [rdx - 1]
        cmp     rcx, 254
        ja      .invalid
.request:
        mov     [net_ping_owner], rbp
        mov     [net_ping_target], eax
        mov     [net_trace_ttl], dl
        mov     [net_trace_peer], eax
        mov     byte [net_trace_code], 0
        mov     byte [net_trace_result], NET_PING_REPLY
        xor     edx, edx
        mov     [net_ping_elapsed], rdx
        call    net_local_route
        jc      .instant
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
        cmp     byte [net_trace_ttl], 0
        jne     .local_trace
        inc     word [net_ping_sequence]
        mov     rax, [irq_tick_count]
        mov     [net_ping_sent], rax
        mov     [net_ping_deadline], rax
        mov     byte [net_ping_phase], PING_AWAIT
        lea     rdi, [net_loop_frame]
        mov     r8d, [net_ping_target]
        call    net_build_echo
        mov     ecx, IP_HEADER + PING_BYTES
        call    net_receive.loopback
        jmp     .ok
.local_trace:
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
        je      .received
        mov     eax, NET_PING_TIMEOUT
        xor     edx, edx
        jmp     .trace_fields
.received:
        movzx   eax, byte [net_trace_result]
        mov     edx, [net_trace_peer]
.trace_fields:
        cmp     byte [net_trace_ttl], 0
        je      .elapsed
        mov     [r12 + CPU_FRAME_R8], rdx
        movzx   edx, byte [net_trace_code]
        mov     [r12 + CPU_FRAME_R9], rdx
.elapsed:
        mov     rdx, [net_ping_elapsed]
        mov     [r12 + CPU_FRAME_RDX], rdx
        call    net_ping_release
        jmp     .out
.interfaces:
        call    net_interfaces
        jmp     .out
.info:
        mov     rcx, [r12 + CPU_FRAME_RSI]
        mov     edx, NET_INFO_SIZE
        mov     r8d, 1
        call    fsys_check_range
        test    eax, eax
        jnz     .signed
        lea     rdi, [net_info]
        call    net_physical_info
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
        cmp     byte [net_trace_ttl], 0
        jne     .trace
        mov     edx, [net_ipv4]
        call    net_build_echo
        mov     ecx, ETH_HEADER + IP_HEADER + PING_BYTES
        jmp     .send
.trace:
        mov     r9d, IP_UDP
        mov     ecx, IP_HEADER + TRACE_BYTES
        call    net_ipv4_out
        mov     rbx, rdi
        lea     rsi, [rbx - IP_HEADER]
        mov     al, [net_trace_ttl]
        mov     [rsi + 8], al
        mov     ax, [net_ping_sequence]
        xchg    al, ah
        mov     [rsi + 4], ax          ; unique IP ID, also quoted by ICMP
        mov     word [rsi + 10], 0
        mov     ecx, IP_HEADER
        call    net_checksum
        mov     [rbx - IP_HEADER + 10], ax
        mov     ax, [net_ping_sequence]
        and     ax, 0x3fff
        or      ax, 0x8000
        xchg    al, ah
        mov     [rbx], ax
        mov     word [rbx + 2], TRACE_PORT_WIRE
        mov     word [rbx + 4], TRACE_BYTES shl 8
        mov     word [rbx + 6], 0
        mov     dword [rbx + UDP_HEADER], 'K64T'
        mov     byte [rbx + UDP_HEADER + 4], 'R'
        lea     rsi, [rbx - IP_HEADER]
        mov     ecx, TRACE_BYTES
        call    net_transport_checksum
        test    ax, ax
        jnz     .checksum
        mov     ax, -1
.checksum:
        mov     [rbx + 6], ax
        mov     rax, [rbx]
        mov     [net_trace_header], rax
        mov     ecx, ETH_HEADER + IP_HEADER + TRACE_BYTES
.send:
        mov     [net_ping_sent], r13
        mov     byte [net_ping_phase], PING_AWAIT
        call    net_send
.out:
        app_leave
.skip:
        ret

; R14 = validated outer IPv4 header, R15D = total IPv4 length. The quote
; must describe the outstanding UDP probe, including the entire UDP header.
net_trace_receive:
        cmp     byte [net_trace_ttl], 0
        je      .out
        cmp     byte [net_ping_phase], PING_AWAIT
        jne     .out
        cmp     r15d, IP_HEADER + ICMP_HEADER + IP_HEADER + UDP_HEADER
        jb      .out
        lea     rsi, [r14 + IP_HEADER + ICMP_HEADER]
        cmp     byte [rsi], 0x45
        jne     .out
        cmp     byte [rsi + 9], IP_UDP
        jne     .out
        mov     eax, [net_ipv4]
        cmp     [rsi + 12], eax
        jne     .out
        mov     eax, [net_ping_target]
        cmp     [rsi + 16], eax
        jne     .out
        mov     ax, [net_ping_sequence]
        xchg    al, ah
        cmp     [rsi + 4], ax
        jne     .out
        mov     rax, [net_trace_header]
        cmp     [rsi + IP_HEADER], rax
        jne     .out
        mov     eax, [r14 + 12]
        test    al, al
        jz      .out
        cmp     al, 224
        jae     .out
        mov     edx, NET_TRACE_HOP
        cmp     byte [r14 + IP_HEADER], 11
        jne     .unreachable
        cmp     byte [r14 + IP_HEADER + 1], 0
        jne     .out
        jmp     .complete
.unreachable:
        mov     edx, NET_TRACE_UNREACHABLE
        cmp     byte [r14 + IP_HEADER + 1], 3
        jne     .complete
        cmp     eax, [net_ping_target]
        jne     .complete
        mov     edx, NET_PING_REPLY
.complete:
        mov     [net_trace_peer], eax
        mov     [net_trace_result], dl
        mov     al, [r14 + IP_HEADER + 1]
        mov     [net_trace_code], al
        mov     rax, [irq_tick_count]
        sub     rax, [net_ping_sent]
        mov     [net_ping_elapsed], rax
        mov     byte [net_ping_phase], PING_DONE
.out:
        ret

; RDI frame, EDX source, R8D destination. Shared by wire and local ping.
net_build_echo:
        mov     r9d, IP_ICMP
        mov     ecx, IP_HEADER + PING_BYTES
        call    net_ipv4_out_from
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
        ret
