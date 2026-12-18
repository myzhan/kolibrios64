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
