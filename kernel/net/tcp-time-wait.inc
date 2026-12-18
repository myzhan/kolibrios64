; Retain only the header state needed to recognize and acknowledge a
; retransmitted final FIN. Expired records are reclaimed on demand.
tcp_time_wait_retire:
        mov     rdx, [irq_tick_count]
        lea     rdi, [net_tcp_time_wait]
        mov     ecx, TCP_TIME_WAIT_SLOTS
.find:
        cmp     rdx, [rdi + tcp_linger]
        jae     .save
        add     rdi, TCP_TIME_WAIT_SIZE
        loop    .find
        ret                     ; keep the live slot if the reserve is full
.save:
        mov     rsi, r13
        mov     ecx, TCP_TIME_WAIT_SIZE
        cld
        rep movsb
        mov     al, [r13 + tcp_ack_due]
        or      [net_tcp_time_wait_pending], al
        jmp     tcp_free

; AX is the candidate ephemeral port in wire order. Preserve AX.
tcp_time_wait_port:
        mov     r8, [irq_tick_count]
        lea     rdi, [net_tcp_time_wait]
        mov     ecx, TCP_TIME_WAIT_SLOTS
.find:
        cmp     ax, [rdi + tcp_local_port]
        jne     .next
        cmp     r8, [rdi + tcp_linger]
        jb      .busy
.next:
        add     rdi, TCP_TIME_WAIT_SIZE
        loop    .find
        clc
        ret
.busy:
        stc
        ret

; Receive registers match net_tcp_receive. Carry means the tuple was
; retained and must not be handed to a listener as a new connection.
tcp_time_wait_receive:
        lea     rdi, [net_tcp_time_wait]
        mov     r8, [irq_tick_count]
        mov     eax, [r12]      ; both ports, in incoming wire order
        rol     eax, 16
        mov     edx, [rbp + 12]
        mov     r9d, [rbp + 16]
        mov     ecx, TCP_TIME_WAIT_SLOTS
.find:
        cmp     eax, dword [rdi + tcp_local_port]
        jne     .next
        cmp     r9d, [rdi + tcp_local_ip]
        jne     .next
        cmp     edx, [rdi + tcp_remote]
        jne     .next
        cmp     r8, [rdi + tcp_linger]
        jb      .matched
.next:
        add     rdi, TCP_TIME_WAIT_SIZE
        loop    .find
        clc
        ret
.matched:
        mov     al, [r12 + 13]
        and     al, TCP_FIN or TCP_RST or TCP_SYN
        cmp     al, TCP_FIN
        jne     .out
        mov     eax, [r12 + 4]
        bswap   eax
        lea     eax, [rax + r14 + 1]
        cmp     eax, [rdi + tcp_rcv]
        jne     .out
        mov     r13, rdi
        mov     ebx, [r12 + 4]
        bswap   ebx
        call    tcp_check_timestamp
        jc      .out
        mov     r8, [irq_tick_count]
        add     r8, TCP_TIME_WAIT_TICKS
        mov     [r13 + tcp_linger], r8
        mov     byte [r13 + tcp_ack_due], 1
        mov     byte [net_tcp_time_wait_pending], 1
.out:
        stc
        ret

; Send one queued ACK through the normal TX path. Carry means the TCP
; pump used its transmit opportunity or the NIC was still busy.
tcp_time_wait_ack:
        cmp     byte [net_tcp_time_wait_pending], 0
        je      .none
        lea     r13, [net_tcp_time_wait]
        mov     ecx, TCP_TIME_WAIT_SLOTS
.find:
        cmp     byte [r13 + tcp_ack_due], 0
        je      .next
        mov     byte [r13 + tcp_ack_due], 0
        cmp     rbp, [r13 + tcp_linger]
        jb      .send
.next:
        add     r13, TCP_TIME_WAIT_SIZE
        loop    .find
        mov     byte [net_tcp_time_wait_pending], 0
.none:
        clc
        ret
.send:
        call    tcp_tx_blocked
        jnc     .emit
        mov     byte [r13 + tcp_ack_due], 1
        stc
        ret
.emit:
        mov     r10d, [r13 + tcp_nxt]
        mov     ebx, TCP_ACK
        xor     r15d, r15d
        call    tcp_send_segment
.busy:
        stc
        ret

tcp_time_wait_clear:
        mov     byte [net_tcp_time_wait_pending], 0
        lea     rdi, [net_tcp_time_wait]
        mov     ecx, TCP_TIME_WAIT_SLOTS * TCP_TIME_WAIT_SIZE / 8
        xor     eax, eax
        cld
        rep stosq
        ret
