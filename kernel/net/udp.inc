; UDP over IPv4, RFC 768. Socket state lives in the kernel and uses the
; process lifetime. A socket buffers one outgoing and one incoming datagram.
UDP_SOCKETS = 8
UDP_HEADER = 8
UDP_PSEUDO = 12
UDP_RESOLVE = 1
UDP_SEND = 2
UDP_DEADLINE = 3 * EVENT_TICKS_PER_SECOND

virtual at 0
        udp_owner      dq ?
        udp_deadline   dq ?
        udp_retry      dq ?
        udp_cache_end  dq ?
        udp_port       dw ?
        udp_tx_state   db ?
        udp_tx_error   db ?
        udp_rx_full    db ?
        udp_next_mac   rb 6
        align 4
        udp_remote     dd ?
        udp_next_ip    dd ?
        udp_rx_ipv4    dd ?
        udp_remote_port dw ?
        udp_tx_length  dw ?
        udp_rx_port    dw ?
        udp_rx_length  dw ?
        udp_tx_data    rb NET_UDP_PAYLOAD
        udp_rx_data    rb NET_UDP_PAYLOAD
        align 8
        UDP_SOCKET_SIZE = $
end virtual

app_h_udp:
        app_enter
        mov     r12, rcx
        mov     rbp, [app_task_running]
        mov     r15, [r12 + CPU_FRAME_RDI]
        call    net_udp_lookup
        mov     r13, rax
        cmp     r15d, SYSTEM_NET_UDP_OPEN
        je      .open
        test    r13, r13
        jz      .missing
        cmp     r15d, SYSTEM_NET_UDP_CLOSE
        je      .close
        cmp     r15d, SYSTEM_NET_UDP_RECV
        je      .receive
        cmp     byte [net_ready], 0
        je      .unreachable
        cmp     byte [r13 + udp_tx_state], 0
        jne     .busy
        mov     r14, [r12 + CPU_FRAME_RDX]
        cmp     r14, NET_UDP_PAYLOAD
        ja      .invalid
        mov     r15, [r12 + CPU_FRAME_R10]
        mov     eax, r15d
        cmp     rax, r15
        jne     .invalid
        cmp     al, 224
        jae     .invalid
        test    al, al
        jz      .invalid
        mov     rbx, [r12 + CPU_FRAME_R8]
        lea     rax, [rbx - 1]
        cmp     rax, 65534
        ja      .invalid
        mov     rcx, [r12 + CPU_FRAME_RSI]
        mov     rdx, r14
        xor     r8d, r8d
        call    fsys_check_range
        test    eax, eax
        jnz     .signed
        mov     rcx, [r12 + CPU_FRAME_RSI]
        lea     rdx, [r13 + udp_tx_data]
        mov     r8, r14
        call    app_copy_from_user
        test    eax, eax
        jnz     .signed
        mov     [r13 + udp_remote], r15d
        mov     eax, r15d
        call    net_next_hop
        test    eax, eax
        jz      .unreachable
        cmp     [r13 + udp_next_ip], eax
        je      .same_hop
        mov     [r13 + udp_next_ip], eax
        mov     qword [r13 + udp_cache_end], 0
.same_hop:
        mov     [r13 + udp_remote_port], bx
        mov     [r13 + udp_tx_length], r14w
        mov     rax, [irq_tick_count]
        mov     [r13 + udp_retry], rax
        lea     rdx, [rax + UDP_DEADLINE]
        mov     [r13 + udp_deadline], rdx
        mov     byte [r13 + udp_tx_error], 0
        mov     ecx, UDP_RESOLVE
        mov     edx, UDP_SEND
        cmp     rax, [r13 + udp_cache_end]
        cmovb   ecx, edx
        mov     [r13 + udp_tx_state], cl
        mov     rax, r14
        jmp     .out
.open:
        cmp     byte [net_ready], 0
        je      .unreachable
        test    r13, r13
        jnz     .busy
        mov     rbx, [r12 + CPU_FRAME_RSI]
        cmp     rbx, 65535
        ja      .invalid
        lea     r13, [net_udp_sockets]
        mov     ecx, UDP_SOCKETS
.find_free:
        cmp     qword [r13 + udp_owner], 0
        je      .choose_port
        add     r13, UDP_SOCKET_SIZE
        dec     ecx
        jnz     .find_free
        mov     rax, APP_ENOMEM
        jmp     .out
.choose_port:
        test    ebx, ebx
        jz      .ephemeral
        call    .port_used
        jc      .busy
        jmp     .publish
.ephemeral:
        movzx   ebx, word [net_udp_port_next]
        inc     word [net_udp_port_next]
        or      word [net_udp_port_next], 0xc000
        call    .port_used
        jc      .ephemeral
.publish:
        mov     rdi, r13
        mov     ecx, UDP_SOCKET_SIZE / 8
        xor     eax, eax
        rep stosq
        mov     [r13 + udp_port], bx
        mov     [r13 + udp_owner], rbp
        mov     eax, ebx
        jmp     .out
.receive:
        cmp     byte [r13 + udp_rx_full], 0
        jne     .packet
        cmp     byte [r13 + udp_tx_error], 0
        je      .busy
        mov     byte [r13 + udp_tx_error], 0
        jmp     .unreachable
.packet:
        movzx   r14d, word [r13 + udp_rx_length]
        cmp     r14, [r12 + CPU_FRAME_RDX]
        ja      .overflow
        mov     rcx, [r12 + CPU_FRAME_RSI]
        mov     rdx, r14
        mov     r8d, 1
        call    fsys_check_range
        test    eax, eax
        jnz     .signed
        mov     rcx, [r12 + CPU_FRAME_RSI]
        lea     rdx, [r13 + udp_rx_data]
        mov     r8, r14
        call    fsys_copy_to_user
        test    eax, eax
        jnz     .signed
        mov     byte [r13 + udp_rx_full], 0
        mov     edx, [r13 + udp_rx_ipv4]
        mov     [r12 + CPU_FRAME_RDX], rdx
        movzx   edx, word [r13 + udp_rx_port]
        mov     [r12 + CPU_FRAME_R8], rdx
        mov     rax, r14
        jmp     .out
.close:
        mov     qword [r13 + udp_owner], 0
        xor     eax, eax
        jmp     .out
.overflow:
        mov     eax, FS_EOVERFLOW
        jmp     .signed
.invalid:
        mov     eax, APP_EINVAL
        jmp     .signed
.missing:
        mov     eax, APP_ENOENT
        jmp     .signed
.busy:
        mov     eax, FS_EBUSY
        jmp     .signed
.unreachable:
        mov     eax, APP_ENOTREADY
.signed:
        cdqe
.out:
        app_leave
        ret

; CF set if BX is in use.
.port_used:
        lea     rax, [net_udp_sockets]
        mov     edx, UDP_SOCKETS
.port:
        cmp     qword [rax + udp_owner], 0
        je      .port_next
        cmp     [rax + udp_port], bx
        je      .taken
.port_next:
        add     rax, UDP_SOCKET_SIZE
        dec     edx
        jnz     .port
        clc
        ret
.taken:
        stc
        ret

; RBP owner, RAX socket or zero. Only volatile registers are changed.
net_udp_lookup:
        lea     rax, [net_udp_sockets]
        mov     ecx, UDP_SOCKETS
.loop:
        cmp     [rax + udp_owner], rbp
        je      .out
        add     rax, UDP_SOCKET_SIZE
        dec     ecx
        jnz     .loop
        xor     eax, eax
.out:
        ret

net_udp_release:
        call    net_udp_lookup
        test    rax, rax
        jz      .out
        mov     qword [rax + udp_owner], 0
.out:
        ret

; RSI IPv4 header and ECX IPv4 total bytes. IPv4 has already validated.
net_udp_receive:
        app_enter
        mov     r12, rsi
        sub     ecx, IP_HEADER
        cmp     ecx, UDP_HEADER
        jb      .out
        cmp     ecx, UDP_HEADER + NET_UDP_PAYLOAD
        ja      .out
        lea     r13, [r12 + IP_HEADER]
        movzx   eax, word [r13 + 4]
        xchg    al, ah
        cmp     eax, ecx
        jne     .out
        mov     r14d, eax
        cmp     word [r13 + 6], 0
        je      .dispatch
        call    net_transport_checksum
        test    ax, ax
        jnz     .out
.dispatch:
        movzx   eax, word [r13 + 2]
        xchg    al, ah
        lea     rbx, [net_udp_sockets]
        mov     r15d, UDP_SOCKETS
.find:
        cmp     qword [rbx + udp_owner], 0
        je      .next
        cmp     [rbx + udp_port], ax
        je      .deliver
.next:
        add     rbx, UDP_SOCKET_SIZE
        dec     r15d
        jnz     .find
        jmp     .out
.deliver:
        cmp     byte [rbx + udp_rx_full], 0
        jne     .out
        mov     eax, [r12 + 12]
        mov     [rbx + udp_rx_ipv4], eax
        mov     ax, [r13]
        xchg    al, ah
        mov     [rbx + udp_rx_port], ax
        sub     r14d, UDP_HEADER
        mov     [rbx + udp_rx_length], r14w
        mov     ecx, r14d
        lea     rsi, [r13 + UDP_HEADER]
        lea     rdi, [rbx + udp_rx_data]
        rep movsb
        mov     byte [rbx + udp_rx_full], 1
.out:
        app_leave
        ret

; R12 received ARP frame whose target IPv4/MAC and sender MAC were validated.
net_udp_arp_reply:
        mov     r9, [irq_tick_count]
        add     r9, 30 * EVENT_TICKS_PER_SECOND
        mov     edx, [r12 + 28]
        lea     rcx, [net_udp_sockets]
        mov     r8d, UDP_SOCKETS
.next:
        cmp     qword [rcx + udp_owner], 0
        je      .advance
        cmp     byte [rcx + udp_tx_state], UDP_RESOLVE
        jne     .advance
        cmp     [rcx + udp_next_ip], edx
        jne     .advance
        mov     eax, [r12 + 22]
        mov     dword [rcx + udp_next_mac], eax
        mov     ax, [r12 + 26]
        mov     word [rcx + udp_next_mac + 4], ax
        mov     [rcx + udp_cache_end], r9
        mov     byte [rcx + udp_tx_state], UDP_SEND
.advance:
        add     rcx, UDP_SOCKET_SIZE
        dec     r8d
        jnz     .next
        ret

net_udp_tick:
        cmp     byte [net_ready], 0
        je      .skip
        app_enter
        mov     r13, [irq_tick_count]
        mov     r14d, UDP_SOCKETS
.next:
        mov     eax, [net_udp_cursor]
        inc     dword [net_udp_cursor]
        and     dword [net_udp_cursor], UDP_SOCKETS - 1
        imul    eax, UDP_SOCKET_SIZE
        lea     r12, [net_udp_sockets + rax]
        cmp     qword [r12 + udp_owner], 0
        je      .advance
        cmp     byte [r12 + udp_tx_state], 0
        je      .advance
        cmp     r13, [r12 + udp_deadline]
        jae     .expired
        call    net_reap_tx
        cmp     byte [net_tx_busy], 0
        jne     .advance
        cmp     byte [r12 + udp_tx_state], UDP_SEND
        je      .datagram
        cmp     r13, [r12 + udp_retry]
        jb      .advance
        lea     rax, [r13 + EVENT_TICKS_PER_SECOND / 2]
        mov     [r12 + udp_retry], rax
        mov     eax, [r12 + udp_next_ip]
        call    net_arp_request
        jmp     .out
.expired:
        mov     byte [r12 + udp_tx_state], 0
        mov     byte [r12 + udp_tx_error], 1
.advance:
        dec     r14d
        jnz     .next
        jmp     .out
.datagram:
        lea     rdi, [net_tx_frame]
        mov     eax, dword [r12 + udp_next_mac]
        mov     [rdi], eax
        mov     ax, word [r12 + udp_next_mac + 4]
        mov     [rdi + 4], ax
        mov     r8d, [r12 + udp_remote]
        movzx   edx, word [r12 + udp_tx_length]
        lea     r15d, [rdx + UDP_HEADER]
        lea     ecx, [r15 + IP_HEADER]
        mov     r9d, IP_UDP
        call    net_ipv4_out
        lea     rbx, [rdi + UDP_HEADER]  ; RDI points to the transport header
        mov     ax, [r12 + udp_port]
        xchg    al, ah
        mov     [rdi], ax
        mov     ax, [r12 + udp_remote_port]
        xchg    al, ah
        mov     [rdi + 2], ax
        mov     eax, r15d
        xchg    al, ah
        mov     [rdi + 4], ax
        mov     word [rdi + 6], 0
        mov     rdi, rbx
        lea     rsi, [r12 + udp_tx_data]
        movzx   ecx, word [r12 + udp_tx_length]
        rep movsb
        lea     rsi, [net_tx_frame + ETH_HEADER]
        mov     ecx, r15d
        call    net_transport_checksum
        mov     edx, 0xffff
        test    ax, ax
        cmovz   eax, edx
        mov     [rbx - 2], ax
        lea     ecx, [r15 + ETH_HEADER + IP_HEADER]
        mov     byte [r12 + udp_tx_state], 0
        call    net_send
.out:
        app_leave
.skip:
        ret
