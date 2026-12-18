; network/tcp_input.inc .respond_seg_reset. A closed port has no socket.
; Store only the TCP header prefix used by tcp_send_segment, as for
; TIME_WAIT. Never retain an RX frame or recursively enter loopback RX.
tcp_queue_reset:
        mov     eax, [net_tcp_reset_count]
        cmp     eax, TCP_INPUT_LIMIT
        jae     .out
        add     eax, [net_tcp_reset_head]
        cmp     eax, TCP_INPUT_LIMIT
        jb      .slot
        sub     eax, TCP_INPUT_LIMIT
.slot:
        imul    eax, TCP_TIME_WAIT_SIZE
        lea     r13, [net_tcp_resets + rax]
        lea     rax, [net_loop_frame + ETH_HEADER]
        cmp     rbp, rax
        sete    byte [r13 + tcp_loop]
        mov     byte [r13+tcp_ttl],IPV4_DEFAULT_TTL
        mov     eax, [rbp + 12]
        mov     [r13 + tcp_remote], eax
        mov     eax, [rbp + 16]
        mov     [r13 + tcp_local_ip], eax
        mov     eax, [r12]
        rol     eax, 16
        mov     dword [r13 + tcp_local_port], eax
        mov     eax, [rbp - ETH_HEADER + 6]
        mov     dword [r13 + tcp_mac], eax
        mov     ax, [rbp - ETH_HEADER + 10]
        mov     word [r13 + tcp_mac + 4], ax
        mov     byte [r13 + tcp_state], TCP_RST
        mov     dword [r13 + tcp_rcv], 0
        mov     eax, [r12 + 8]
        bswap   eax
        test    byte [r12 + 13], TCP_ACK
        jnz     .publish
        ; An unacknowledged SYN consumes one sequence number plus data.
        mov     eax, [r12 + 4]
        bswap   eax
        lea     eax, [rax + r14 + 1]
        mov     [r13 + tcp_rcv], eax
        or      byte [r13 + tcp_state], TCP_ACK
        xor     eax, eax
.publish:
        mov     [r13 + tcp_nxt], eax
        inc     dword [net_tcp_reset_count]
.out:
        ret

; Even a continuous stream of rejected connections must leave transmit
; opportunities for active sockets. CF means this tick sent a reset.
tcp_reset_tick:
        xor     eax, eax
        xchg    al, [net_tcp_reset_yield]
        test    al, al
        jnz     .idle
        cmp     dword [net_tcp_reset_count], 0
        je      .idle
        imul    eax, [net_tcp_reset_head], TCP_TIME_WAIT_SIZE
        lea     r13, [net_tcp_resets + rax]
        call    tcp_tx_blocked
        jc      .idle
        mov     eax, [net_tcp_reset_head]
        inc     eax
        cmp     eax, TCP_INPUT_LIMIT
        jb      .advance
        xor     eax, eax
.advance:
        mov     [net_tcp_reset_head], eax
        dec     dword [net_tcp_reset_count]
        mov     byte [net_tcp_reset_yield], 1
        movzx   ebx, byte [r13 + tcp_state]
        mov     r10d, [r13 + tcp_nxt]
        xor     r15d, r15d
        call    tcp_send_segment
        stc
        ret
.idle:
        clc
        ret
