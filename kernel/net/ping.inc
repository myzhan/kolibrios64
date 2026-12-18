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
        cmp     eax, SYSTEM_NET_ARP
        jne     .check_diagnostics
        call    net_arp_control
        jmp     .out
.check_diagnostics:
        cmp     eax, SYSTEM_NET_DIAGNOSTICS
        jne     .check_interfaces
        call    net_diagnostics
        jmp     .out
.check_interfaces:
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
        cmp     qword [rbp + task_probe_next], 0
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
        mov     dword [rbp + task_ping_length], PING_BYTES
        mov     dword [rbp + task_ping_timeout], PING_TICKS
        mov     byte [rbp + task_ping_ttl], 0
        cmp     qword [r12 + CPU_FRAME_RDI], SYSTEM_NET_ECHO
        jne     .legacy
        mov     rcx, [r12 + CPU_FRAME_RDX]
        dec     rcx
        cmp     rcx, 65499
        ja      .invalid
        add     ecx, ICMP_HEADER + 1
        mov     [rbp + task_ping_length], ecx
        mov     rcx, [r12 + CPU_FRAME_R10]
        dec     rcx
        mov     r8d, 0xfffffffe
        cmp     rcx, r8
        ja      .invalid
        inc     ecx
        mov     [rbp + task_ping_timeout], ecx
        mov     rcx, [r12 + CPU_FRAME_R8]
        dec     rcx
        cmp     rcx, 254
        ja      .invalid
        inc     cl
        mov     [rbp + task_ping_ttl], cl
        jmp     .request
.legacy:
        cmp     qword [r12 + CPU_FRAME_RDI], SYSTEM_NET_TRACE
        jne     .request
        mov     rdx, [r12 + CPU_FRAME_RDX]
        lea     rcx, [rdx - 1]
        cmp     rcx, 254
        ja      .invalid
.request:
        call    net_probe_link
        mov     [rbp + task_ping_target], eax
        mov     [rbp + task_trace_ttl], dl
        mov     [rbp + task_trace_peer], eax
        mov     byte [rbp + task_trace_code], 0
        mov     byte [rbp + task_trace_result], NET_PING_REPLY
        xor     edx, edx
        mov     [rbp + task_ping_elapsed], rdx
        call    net_local_route
        jc      .instant
        call    net_next_hop
        test    eax, eax
        jz      .no_route
        mov     [rbp + task_ping_next_hop], eax
        mov     rax, [irq_tick_count]
        mov     [rbp + task_ping_next_try], rax
        mov     ecx, [rbp + task_ping_timeout]
        add     rax, rcx
        mov     [rbp + task_ping_deadline], rax
        mov     byte [rbp + task_ping_phase], PING_RESOLVE
        jmp     .ok
.instant:
        cmp     byte [rbp + task_trace_ttl], 0
        jne     .local_trace
        mov     rax, [irq_tick_count]
        mov     [rbp + task_ping_sent], rax
        mov     [rbp + task_ping_deadline], rax
        mov     byte [rbp + task_ping_phase], PING_AWAIT
        lea     rdi, [net_loop_frame]
        mov     r8d, [rbp + task_ping_target]
        call    net_build_echo
        mov     ecx, [rbp + task_ping_length]
        add     ecx, IP_HEADER
        call    net_receive.loopback
        jmp     .ok
.local_trace:
        mov     byte [rbp + task_ping_phase], PING_DONE
        jmp     .ok
.result:
        xor     eax, eax
        cmp     qword [rbp + task_probe_next], 0
        je      .out
        mov     eax, NET_PING_PENDING
        cmp     byte [rbp + task_ping_phase], PING_DONE
        jb      .out
        mov     eax, NET_PING_REPLY
        cmp     byte [rbp + task_ping_phase], PING_DONE
        je      .received
        mov     eax, NET_PING_TIMEOUT
        xor     edx, edx
        jmp     .trace_fields
.received:
        movzx   eax, byte [rbp + task_trace_result]
        mov     edx, [rbp + task_trace_peer]
.trace_fields:
        cmp     byte [rbp + task_ping_ttl], 0
        jne     .peer
        cmp     byte [rbp + task_trace_ttl], 0
        je      .elapsed
.peer:
        mov     [r12 + CPU_FRAME_R8], rdx
        movzx   edx, byte [rbp + task_trace_code]
        mov     [r12 + CPU_FRAME_R9], rdx
.elapsed:
        mov     rdx, [rbp + task_ping_elapsed]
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

include 'probe-list.inc'

; Service each process once. Only one frame can use the driver TX slot,
; but timeouts and loopback results remain independent of driver state.
net_ping_tick:
        cmp     qword [net_probe_head], 0
        je      .idle
        app_enter
        mov     rbp, [net_probe_head]
        mov     r14, rbp
.next:
        call    net_probe_tick
        mov     rbp, [rbp + task_probe_next]
        cmp     rbp, r14
        jne     .next
        app_leave
.idle:
        ret

net_probe_tick:
        movzx   eax, byte [rbp + task_ping_phase]
        cmp     eax, PING_DONE
        jae     .skip
        app_enter
        mov     r12d, eax
        mov     r13, [irq_tick_count]
        cmp     r13, [rbp + task_ping_deadline]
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
        mov     byte [rbp + task_ping_phase], PING_EXPIRED
        jmp     .out
.arp:
        cmp     r13, [rbp + task_ping_next_try]
        jb      .out
        ; A cache hit sends immediately. Keep R13 at the actual send time.
        lea     rax, [r13 + EVENT_TICKS_PER_SECOND / 2]
        mov     [rbp + task_ping_next_try], rax
        mov     eax, [rbp + task_ping_next_hop]
        lea     rdi, [rbp + task_ping_mac]
        call    net_arp_lookup
        jnc     .request
        mov     byte [rbp + task_ping_phase], PING_SEND
        jmp     .echo
.request:
        call    net_arp_request
        jmp     .rotate
.echo:
        lea     rdi, [net_tx_frame]
        cmp     dword [rbp + task_ping_length], IP_FRAG_CHUNK
        jbe     .destination
        cmp     dword [net_frag_left], 0
        jne     .out
        lea     rdi, [net_frag_tx]
.destination:
        mov     eax, dword [rbp + task_ping_mac]
        mov     [rdi], eax
        mov     ax, word [rbp + task_ping_mac + 4]
        mov     [rdi + 4], ax
        mov     r8d, [rbp + task_ping_target]
        cmp     byte [rbp + task_trace_ttl], 0
        jne     .trace
        mov     edx, [net_ipv4]
        call    net_build_echo
        mov     r15d, [rbp + task_ping_length]
        lea     ecx, [r15 + ETH_HEADER + IP_HEADER]
        cmp     r15d, IP_FRAG_CHUNK
        jbe     .send
        mov     [rbp + task_ping_sent], r13
        mov     byte [rbp + task_ping_phase], PING_AWAIT
        call    net_frag_start
        jmp     .rotate
.trace:
        mov     r9d, IP_UDP
        mov     ecx, IP_HEADER + TRACE_BYTES
        call    net_ipv4_out
        mov     rbx, rdi
        lea     rsi, [rbx - IP_HEADER]
        mov     al, [rbp + task_trace_ttl]
        mov     [rsi + 8], al
        mov     ax, [rbp + task_ping_sequence]
        xchg    al, ah
        mov     [rsi + 4], ax          ; unique IP ID, also quoted by ICMP
        mov     word [rsi + 10], 0
        mov     ecx, IP_HEADER
        call    net_checksum
        mov     [rbx - IP_HEADER + 10], ax
        mov     ax, [rbp + task_ping_sequence]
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
        mov     [rbp + task_trace_header], rax
        mov     ecx, ETH_HEADER + IP_HEADER + TRACE_BYTES
.send:
        mov     [rbp + task_ping_sent], r13
        mov     byte [rbp + task_ping_phase], PING_AWAIT
        call    net_send
.rotate:
        mov     rax, [rbp + task_probe_next]
        mov     [net_probe_head], rax
.out:
        app_leave
.skip:
        ret

; R14 = validated outer IPv4 header, R15D = total IPv4 length. The quote
; must identify the first fragment and quote its first eight payload bytes.
net_trace_receive:
        cmp     r15d, IP_HEADER + ICMP_HEADER + IP_HEADER + UDP_HEADER
        jb      .out
        lea     rsi, [r14 + IP_HEADER + ICMP_HEADER]
        mov     ax, [rsi + 4]
        xchg    al, ah
        call    net_probe_find
        test    rbp, rbp
        jz      .out
        mov     dl, IP_ICMP
        cmp     byte [rbp + task_ping_ttl], 0
        jne     .active
        mov     dl, IP_UDP
        cmp     byte [rbp + task_trace_ttl], 0
        je      .out
.active:
        cmp     byte [rbp + task_ping_phase], PING_AWAIT
        jne     .out
        cmp     byte [rsi], 0x45
        jne     .out
        test    word [rsi + 6], 0xff1f
        jnz     .out
        cmp     byte [rsi + 9], dl
        jne     .out
        mov     eax, [net_ipv4]
        cmp     [rsi + 12], eax
        jne     .out
        mov     eax, [rbp + task_ping_target]
        cmp     [rsi + 16], eax
        jne     .out
        mov     rax, [rbp + task_trace_header]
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
        cmp     byte [rbp + task_ping_ttl], 0
        jne     .complete
        cmp     byte [r14 + IP_HEADER + 1], 3
        jne     .complete
        cmp     eax, [rbp + task_ping_target]
        jne     .complete
        mov     edx, NET_PING_REPLY
.complete:
        mov     [rbp + task_trace_peer], eax
        mov     [rbp + task_trace_result], dl
        mov     al, [r14 + IP_HEADER + 1]
        mov     [rbp + task_trace_code], al
        mov     rax, [irq_tick_count]
        sub     rax, [rbp + task_ping_sent]
        mov     [rbp + task_ping_elapsed], rax
        mov     byte [rbp + task_ping_phase], PING_DONE
.out:
        ret

; RDI frame, EDX source, R8D destination. Shared by wire and local ping.
net_build_echo:
        mov     r9d, IP_ICMP
        mov     ecx, [rbp + task_ping_length]
        add     ecx, IP_HEADER
        call    net_ipv4_out_from
        mov     rbx, rdi
        mov     dword [rbx], 8
        mov     word [rbx + 4], PING_IDENT_WIRE
        mov     ax, [rbp + task_ping_sequence]
        xchg    al, ah
        mov     [rbx + 6], ax
        mov     dl, [rbp + task_ping_ttl]
        test    dl, dl
        jz      .legacy
        lea     rsi, [rbx - IP_HEADER]
        mov     [rsi + 4], ax
        mov     word [rsi + 6], 0
        mov     [rsi + 8], dl
        mov     word [rsi + 10], 0
        mov     ecx, IP_HEADER
        call    net_checksum
        mov     [rbx - IP_HEADER + 10], ax
        lea     rdi, [rbx + ICMP_HEADER]
        lea     rdx, [ping_pattern]
        mov     ecx, [rbp + task_ping_length]
        sub     ecx, ICMP_HEADER
        xor     eax, eax
.fill:
        mov     sil, [rdx + rax]
        mov     [rdi], sil
        inc     rdi
        inc     eax
        and     eax, 31
        dec     ecx
        jnz     .fill
        jmp     .checksum
.legacy:
        mov     rax, PING_PAYLOAD
        mov     [rbx + ICMP_HEADER], rax
.checksum:
        mov     rsi, rbx
        mov     ecx, [rbp + task_ping_length]
        call    net_checksum
        mov     [rbx + 2], ax
        mov     rax, [rbx]
        mov     [rbp + task_trace_header], rax
        ret

ping_pattern db 'abcdefghijklmnopqrstuvwxyz012345'
