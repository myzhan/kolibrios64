; Runs once in a private machine without a NIC. Use short TCP segments
; so draining the real parser must reject exactly the dequeued entries.
network_input_probe:
        cmp     qword [net_tcp_missed], 0
        jne     .idle
        app_enter
        lea     r12, [net_loop_frame]
        mov     r15d, IP_HEADER + 12
        mov     r14d, 51
.fill:
        mov     [r12 + ETH_HEADER + IP_HEADER], r14d
        call    tcp_input_enqueue
        dec     r14d
        jnz     .fill
        cmp     qword [net_tcp_queued], 50
        jne     .bad
        cmp     qword [net_tcp_missed], 1
        jne     .bad
        call    tcp_input_drain
        cmp     qword [net_tcp_queued], 34
        jne     .bad
        cmp     qword [net_tcp_dropped], 16
        jne     .bad
        cmp     dword [net_frag_rx + ETH_HEADER + IP_HEADER], 36
        jne     .bad
        ; Reuse a wrapped slot with the maximum legal TCP payload.
        mov     r15d, 65535
        mov     byte [r12 + ETH_HEADER + 65534], 0x5a
        call    tcp_input_enqueue
        mov     byte [r12 + ETH_HEADER + 65534], 0
        call    tcp_input_drain
        call    tcp_input_drain
        call    tcp_input_drain
        cmp     qword [net_tcp_queued], 0
        jne     .bad
        cmp     qword [net_tcp_dropped], 51
        jne     .bad
        cmp     byte [net_frag_rx + ETH_HEADER + 65534], 0x5a
        jne     .bad
        call    tcp_input_enqueue
        call    net_neighbors_clear
        cmp     qword [net_tcp_queued], 0
        jne     .bad
        lea     rdi, [net_tcp_input]
        mov     edx, TCP_INPUT_LIMIT
.free:
        xor     eax, eax
        mov     ecx, IP_PAGE_COUNT
        repe scasq
        jne     .bad
        add     rdi, TCP_INPUT_SIZE - IP_PAGE_COUNT * 8
        dec     edx
        jnz     .free
        ; Mark the first pending slot as the oldest and fill the table.
        mov     ebx, 1
.populate:
        mov     eax, ebx
        call    net_arp_lookup
        jc      .bad
        inc     ebx
        cmp     ebx, 21
        jb      .populate
        mov     rax, [irq_tick_count]
        add     rax, IRQ_TICK_HZ * 5
        mov     [net_arp_entries + ARP_UNTIL], rax
        mov     eax, 21
        call    net_arp_lookup
        jc      .bad
        mov     eax, 1
        call    net_arp_find
        jc      .bad
        mov     eax, 21
        call    net_arp_find
        jnc     .bad
        mov     dword [r12 + 28], 21
        mov     dword [r12 + 22], 0x02030406
        call    net_arp_learn
        mov     eax, 21
        lea     rdi, [r12 + 64]
        call    net_arp_lookup
        jnc     .bad
        cmp     dword [rdi], 0x02030406
        jne     .bad
        mov     rax, [irq_tick_count]
        mov     [rdx + ARP_UNTIL], rax
        mov     eax, 21
        call    net_arp_find
        jc      .bad
        ; Known RTT samples independent of QEMU host scheduling.
        lea     r13, [net_frag_rx]
        mov     rdi, r13
        xor     eax, eax
        mov     ecx, TCP_SOCKET_SIZE / 8
        rep stosq
        mov     byte [r13 + tcp_state], TCP_CONNECTED
        mov     dword [r13 + tcp_window], 1024
        mov     ebp, 100
        xor     ecx, ecx
        call    tcp_arm_timer
        cmp     qword [r13 + tcp_next_try], 400
        jne     .bad
        cmp     qword [r13 + tcp_sample], 101
        jne     .bad
        inc     dword [r13 + tcp_nxt]
        mov     ecx, 1
        call    tcp_arm_timer
        cmp     qword [r13 + tcp_next_try], 700
        jne     .bad
        call    tcp_ack_sample
        cmp     dword [r13 + tcp_srtt], 0    ; retransmission, ambiguous ACK
        jne     .bad
        mov     r8d, 100
        call    tcp_update_rtt
        mov     r8d, 60
        call    tcp_update_rtt
        cmp     dword [r13 + tcp_srtt], 760
        jne     .bad
        cmp     dword [r13 + tcp_rttvar], 190
        jne     .bad
        mov     r8d, 135
        call    tcp_update_rtt
        cmp     dword [r13 + tcp_srtt], 800
        jne     .bad
        cmp     dword [r13 + tcp_rttvar], 183
        jne     .bad
        xor     ecx, ecx
        call    tcp_arm_timer
        cmp     qword [r13 + tcp_next_try], 383
        jne     .bad
        cmp     qword [r13 + tcp_sample], 0  ; partial ACK suffix
        jne     .bad
        mov     ecx, TCP_MAX_RETRIES
        call    tcp_arm_timer
        cmp     qword [r13 + tcp_next_try], 100 + TCP_RTO_MAX
        jne     .bad
        mov     dword [r13 + tcp_window], 0
        mov     dword [r13 + tcp_tx_len], 1
        xor     ecx, ecx
        call    tcp_arm_timer
        cmp     qword [r13 + tcp_next_try], 100 + TCP_PERSIST_MIN
        jne     .bad
        mov     ecx, TCP_MAX_RETRIES
        call    tcp_arm_timer
        cmp     qword [r13 + tcp_next_try], 100 + TCP_PERSIST_MAX
        jne     .bad
        ; Four segments span the sequence wrap. Stop at cwnd even
        ; though both the peer and the application allow more bytes.
        mov     dword [r13 + tcp_una], -16
        mov     dword [r13 + tcp_nxt], -16
        mov     dword [r13 + tcp_window], 5000
        mov     dword [r13 + tcp_tx_len], 8000
        mov     dword [r13 + tcp_cwnd], 4000
        mov     word [r13 + tcp_mss], 1000
        call    tcp_retry_now
        mov     ebx, 4
.flight:
        call    tcp_select_data
        jc      .bad
        cmp     r15d, 1000
        jne     .bad
        dec     ebx
        jnz     .flight
        call    tcp_select_data
        jc      .bad
        test    r15d, r15d
        jnz     .bad
        cmp     dword [r13 + tcp_nxt], 3984
        jne     .bad
        lea     r12, [net_loop_frame]
        mov     byte [r12 + 13], TCP_ACK
        mov     word [r12 + 14], 0x8813   ; 5000 network order
        xor     r11d, r11d
        xor     r14d, r14d
        mov     edx, -16
        call    tcp_duplicate_ack
        call    tcp_duplicate_ack
        call    tcp_duplicate_ack
        call    tcp_select_data
        jc      .bad
        cmp     r10d, -16
        jne     .bad
        cmp     dword [r13 + tcp_ssthresh], 2000
        jne     .bad
        cmp     dword [r13 + tcp_cwnd], 5000
        jne     .bad
        mov     edx, -16
        call    tcp_duplicate_ack
        cmp     dword [r13 + tcp_cwnd], 6000
        jne     .bad
        mov     dword [r13 + tcp_una], 984
        mov     eax, 1000
        call    tcp_tx_advance
        cmp     dword [r13 + tcp_cwnd], 3000
        jne     .bad
        cmp     dword [r13 + tcp_tx_head], 1000
        jne     .bad
        mov     rbp, [r13 + tcp_next_try]
        call    tcp_select_data
        jc      .bad
        cmp     dword [r13 + tcp_cwnd], 1000
        jne     .bad
        cmp     r10d, 984
        jne     .bad
        cmp     dword [r13 + tcp_nxt], 3984
        jne     .bad
        lea     rsi, [.pass]
        jmp     .report
.bad:
        mov     qword [net_tcp_missed], -1
        lea     rsi, [.fail]
.report:
        call    com1_puts
        app_leave
.idle:
        ret
.pass db 'K64-NET-INPUT-OK',13,10,0
.fail db 'K64-NET-INPUT-FAIL',13,10,0
