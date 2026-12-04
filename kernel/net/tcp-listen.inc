; Native TCP listener operations use the same table and handle namespace
; as outbound streams. A pending child is private to its listener until accept.
app_h_tcp_listen:
        app_enter
        mov     r12, rcx
        mov     rbp, [app_task_running]
        cmp     byte [net_ready], 0
        je      .unreachable
        cmp     qword [r12 + CPU_FRAME_RDI], SYSTEM_NET_TCP_ACCEPT
        je      .accept

        mov     rax, [r12 + CPU_FRAME_RSI]
        dec     rax
        cmp     rax, 65534
        ja      .invalid
        inc     eax
        xchg    al, ah
        mov     ebx, eax
        mov     r14, [r12 + CPU_FRAME_RDX]
        lea     rax, [r14 - 1]
        cmp     rax, TCP_SOCKETS - 2    ; reserve a slot for the listener itself
        ja      .invalid
        lea     r13, [net_tcp_sockets]
        xor     esi, esi
        mov     ecx, TCP_SOCKETS
.bind:
        cmp     byte [r13 + tcp_state], TCP_FREE
        jne     .port
        test    rsi, rsi
        cmovz   rsi, r13
        jmp     .next
.port:
        cmp     [r13 + tcp_local_port], bx
        je      .again
.next:
        add     r13, TCP_SOCKET_SIZE
        loop    .bind
        test    rsi, rsi
        jz      .nomem
        mov     r13, rsi
        call    tcp_init_slot
        mov     [r13 + tcp_owner], rbp
        mov     [r13 + tcp_local_port], bx
        mov     [r13 + tcp_backlog], r14b
        mov     byte [r13 + tcp_state], TCP_LISTEN
        call    tcp_assign_handle
        jmp     .out
.accept:
        mov     r11, [r12 + CPU_FRAME_R10]
        test    r11, r11
        jz      .invalid
        call    net_tcp_lookup
        test    r13, r13
        jz      .missing
        cmp     byte [r13 + tcp_state], TCP_LISTEN
        jne     .invalid
        lea     r13, [net_tcp_sockets]
        xor     esi, esi
        mov     rdx, -1
        mov     ecx, TCP_SOCKETS
.pending:
        cmp     [r13 + tcp_parent], r11
        jne     .next_pending
        cmp     byte [r13 + tcp_state], TCP_CONNECTED
        jne     .next_pending
        cmp     [r13 + tcp_handle], rdx
        jae     .next_pending
        mov     rsi, r13
        mov     rdx, [r13 + tcp_handle]
.next_pending:
        add     r13, TCP_SOCKET_SIZE
        loop    .pending
        test    rsi, rsi
        jz      .again
        mov     qword [rsi + tcp_parent], 0
        mov     eax, [rsi + tcp_remote]
        mov     [r12 + CPU_FRAME_RDX], rax
        movzx   eax, word [rsi + tcp_remote_port]
        xchg    al, ah
        mov     [r12 + CPU_FRAME_R8], rax
        mov     rax, [rsi + tcp_handle]
        jmp     .out
.invalid:
        mov     rax, APP_EINVAL
        jmp     .out
.missing:
        mov     rax, APP_ENOENT
        jmp     .out
.again:
        mov     rax, FS_EBUSY
        jmp     .out
.nomem:
        mov     rax, APP_ENOMEM
        jmp     .out
.unreachable:
        mov     rax, APP_ENOTREADY
.out:
        app_leave
        ret

; A verified IPv4/TCP segment with no matching established tuple.
; RBP points at its IPv4 header, R12 at TCP, R15 at payload.
tcp_receive_listener:
        app_enter
        mov     al, [r12 + 13]
        and     al, TCP_SYN or TCP_ACK or TCP_FIN or TCP_RST
        cmp     al, TCP_SYN
        jne     .out
        cmp     word [r12], 0
        je      .out
        mov     eax, [rbp + 12]
        test    al, al
        jz      .out
        cmp     al, 224
        jae     .out
        cmp     eax, [net_ipv4]
        je      .out
        test    byte [rbp - ETH_HEADER + 6], 1
        jnz     .out
        mov     ax, [r12 + 2]
        lea     r13, [net_tcp_sockets]
        mov     ecx, TCP_SOCKETS
.find:
        cmp     byte [r13 + tcp_state], TCP_LISTEN
        jne     .advance
        cmp     [r13 + tcp_local_port], ax
        je      .found
.advance:
        add     r13, TCP_SOCKET_SIZE
        loop    .find
        jmp     .out

.found:
        mov     rbx, r13
        mov     rdx, [rbx + tcp_handle]
        movzx   r8d, byte [rbx + tcp_backlog]
        lea     r13, [net_tcp_sockets]
        xor     esi, esi
        mov     ecx, TCP_SOCKETS
.capacity:
        cmp     byte [r13 + tcp_state], TCP_FREE
        jne     .queued
        test    rsi, rsi
        cmovz   rsi, r13
        jmp     .advance_slot
.queued:
        cmp     [r13 + tcp_parent], rdx
        jne     .advance_slot
        dec     r8d
        jz      .out
.advance_slot:
        add     r13, TCP_SOCKET_SIZE
        loop    .capacity
        test    rsi, rsi
        jz      .out
        mov     r13, rsi
        call    tcp_init_slot
        call    tcp_read_mss
        jc      .out
        mov     rax, [rbx + tcp_owner]
        mov     [r13 + tcp_owner], rax
        mov     rax, [rbx + tcp_handle]
        mov     [r13 + tcp_parent], rax
        mov     eax, [rbp + 12]
        mov     [r13 + tcp_remote], eax
        mov     ax, [r12 + 2]
        mov     [r13 + tcp_local_port], ax
        mov     ax, [r12]
        mov     [r13 + tcp_remote_port], ax
        mov     eax, [rbp - ETH_HEADER + 6]
        mov     dword [r13 + tcp_mac], eax
        mov     ax, [rbp - ETH_HEADER + 10]
        mov     word [r13 + tcp_mac + 4], ax
        mov     eax, [r12 + 4]
        bswap   eax
        inc     eax
        mov     [r13 + tcp_rcv], eax
        mov     ax, [r12 + 14]
        xchg    al, ah
        mov     [r13 + tcp_window], ax
        call    tcp_pending_deadline
        mov     byte [r13 + tcp_state], TCP_SYN_RECV
.out:
        app_leave
        ret

tcp_pending_deadline:
        mov     rax, [irq_tick_count]
        add     rax, 30 * EVENT_TICKS_PER_SECOND
        mov     [r13 + tcp_linger], rax
        ret

; R13 = listener. Accepted streams hold no parent reference.
tcp_listener_close:
        mov     rdx, [r13 + tcp_handle]
        lea     rax, [net_tcp_sockets]
        mov     ecx, TCP_SOCKETS
.next:
        cmp     [rax + tcp_parent], rdx
        jne     .advance
        mov     byte [rax + tcp_state], TCP_FREE
        mov     qword [rax + tcp_owner], 0
        mov     qword [rax + tcp_parent], 0
.advance:
        add     rax, TCP_SOCKET_SIZE
        loop    .next
        jmp     tcp_free
