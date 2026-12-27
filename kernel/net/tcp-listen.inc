; Native TCP listener operations use the same table and handle namespace
; as outbound streams. A pending child is private to its listener until accept.
; R11 is a validated listener handle. Return the oldest completed child
; in RSI without consuming it. Shared by ACCEPT and the readiness check.
tcp_oldest_pending:
        mov     r13,[net_tcp_sockets]
        xor     esi,esi
        mov     rdx,-1
.pending:
        test    r13,r13
        jz      .result
        cmp     [r13+tcp_parent],r11
        jne     .next_pending
        cmp     byte [r13+tcp_state],TCP_CONNECTED
        jne     .next_pending
        cmp     [r13+tcp_handle],rdx
        jae     .next_pending
        mov     rsi,r13
        mov     rdx,[r13+tcp_handle]   ; oldest completed handshake
.next_pending:
        mov     r13,[r13+tcp_next]
        jmp     .pending
.result:
        ret

app_h_tcp_listen:
        app_enter
        mov     r12, rcx
        mov     rbp, [app_task_running]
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
        mov     eax,TCP_MAX_BACKLOG
        cmp     r14,rax
        cmova   r14,rax
        mov     r13,[net_tcp_sockets]
.bind:
        test    r13,r13
        jz      .allocate
        cmp     [r13+tcp_local_port],bx
        je      .again
        mov     r13,[r13+tcp_next]
        jmp     .bind
.allocate:
        call    tcp_init_slot
        test    r13,r13
        jz      .nomem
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
        call    tcp_oldest_pending
        test    rsi,rsi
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
.out:
        app_leave
        ret

; A verified IPv4/TCP segment with no matching established tuple.
; RBP points at its IPv4 header, R12 at TCP, R15 at payload.
tcp_receive_listener:
        app_enter
        test    byte [r12 + 13], TCP_RST
        jnz     .out
        test    byte [r12 + 13], TCP_SYN or TCP_ACK
        jz      .out
        cmp     word [r12 + 2], 0
        je      .out
        cmp     word [r12], 0
        je      .out
        mov     eax, [rbp + 12]
        test    al, al
        jz      .out
        cmp     al, 224
        jae     .out
        lea     rdx, [net_loop_frame + ETH_HEADER]
        cmp     rbp, rdx
        je      .local
        cmp     eax, [net_ipv4]
        je      .out
        test    byte [rbp - ETH_HEADER + 6], 1
        jnz     .out
        call    net_broadcast_route
        jc      .out
.local:
        test    byte [r12 + 13], TCP_ACK
        jnz     .reject
        test    byte [r12 + 13], TCP_FIN
        jnz     .out
        mov     ax, [r12 + 2]
        mov     r13,[net_tcp_sockets]
.find:
        test    r13,r13
        jz      .reject
        cmp     byte [r13+tcp_state],TCP_LISTEN
        jne     .advance
        cmp     [r13+tcp_local_port],ax
        je      .found
.advance:
        mov     r13,[r13+tcp_next]
        jmp     .find
.found:
        mov     eax,[r13+tcp_local_ip]
        test    eax,eax
        jz      .wildcard
        cmp     eax,[rbp+16]
        jne     .reject
.wildcard:
        mov     rbx,r13
        mov     rdx,[rbx+tcp_handle]
        movzx   r8d,byte [rbx+tcp_backlog]
        test    r8d,r8d
        jz      .out
        mov     r13,[net_tcp_sockets]
.capacity:
        cmp     r13,rbx
        je      .allocate
        cmp     [r13+tcp_parent],rdx
        jne     .advance_slot
        dec     r8d
        jz      .out
.advance_slot:
        mov     r13,[r13+tcp_next]
        jmp     .capacity
.allocate:
        call    tcp_init_slot
        test    r13,r13
        jz      .out
        call    tcp_parse_options
        jnc     .valid
        call    tcp_free
        jmp     .out
.valid:
        mov     al,[rbx+tcp_ttl]
        mov     [r13+tcp_ttl],al
        mov     rax, [rbx + tcp_owner]
        mov     [r13 + tcp_owner], rax
        mov     rax, [rbx + tcp_handle]
        mov     [r13 + tcp_parent], rax
        mov     eax, [rbp + 12]
        mov     [r13 + tcp_remote], eax
        mov     eax, [rbp + 16]
        mov     [r13 + tcp_local_ip], eax
        lea     rax, [net_loop_frame + ETH_HEADER]
        cmp     rbp, rax
        sete    byte [r13 + tcp_loop]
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
        movzx   eax, word [r12 + 14]
        xchg    al, ah
        mov     [r13 + tcp_window], eax
        call    tcp_pending_deadline
        mov     byte [r13 + tcp_state], TCP_SYN_RECV
        jmp     .out
.reject:
        call    tcp_queue_reset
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
        app_enter
        mov     rbx,r13
        mov     r14,[net_tcp_sockets]
.next:
        cmp     r14,rbx
        je      .listener
        mov     r13,r14
        mov     r14,[r13+tcp_next]
        mov     rax,[rbx+tcp_handle]
        cmp     [r13+tcp_parent],rax
        jne     .next
        call    tcp_free
        jmp     .next
.listener:
        mov     r13,rbx
        call    tcp_free
        app_leave
        ret
