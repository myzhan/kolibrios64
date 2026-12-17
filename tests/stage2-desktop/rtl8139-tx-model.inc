; QEMU completes the DMA synchronously. Keep selected completion bits
; hidden from the reaper to model a busy transmitter without changing TX.
rtl_tx_probe:
        app_enter
        mov     r12, [net_tx_packets]
        mov     ebx, 1
.fill:
        call    .packet
        inc     ebx
        cmp     ebx, 5
        jb      .fill
        cmp     dword [rtl_tx_pending], 15
        jne     .fail
        cmp     byte [net_tx_busy], 1
        jne     .fail
        call    .packet                  ; fifth frame must not clobber slot 0
        add     r12, 4
        cmp     [net_tx_packets], r12
        jne     .fail
        mov     eax, 1
        lea     rsi, [RTL_TX]
.buffers:
        cmp     byte [rsi + 14], al
        jne     .fail
        cmp     byte [rsi + 1513], al
        jne     .fail
        add     rsi, NET_FRAME_CAP
        inc     eax
        cmp     eax, 5
        jb      .buffers

        mov     dword [rtl_test_held], 5  ; slots 1 and 3 complete first
        call    rtl8139_reap
        cmp     dword [rtl_tx_pending], 5
        jne     .fail
        cmp     byte [net_tx_busy], 1
        jne     .fail
        mov     dword [rtl_test_held], 4
        call    rtl8139_reap
        cmp     byte [net_tx_busy], 0
        jne     .fail
        call    .packet
        inc     ebx
        call    .packet
        cmp     dword [rtl_tx_pending], 7
        jne     .fail
        cmp     byte [net_tx_busy], 1
        jne     .fail
        mov     dword [rtl_test_held], 0
        mov     dword [rtl_test_abort], 4
        call    rtl8139_reap
        cmp     dword [rtl_tx_pending], 0
        jne     .fail
        cmp     byte [net_tx_busy], 0
        jne     .fail
        cmp     byte [rtl_test_cleared], 1
        jne     .fail
        mov     dword [rtl_test_abort], 0
        mov     eax, 1
        jmp     .out
.fail:
        xor     eax, eax
.out:
        app_leave
        ret

.packet:
        lea     rdi, [net_tx_frame]
        mov     ecx, 6
        mov     al, 0xff
        rep stosb
        lea     rsi, [net_mac]
        mov     ecx, 6
        rep movsb
        mov     ax, 0xb588               ; experimental EtherType 88b5
        stosw
        mov     al, bl
        mov     ecx, 1500
        rep stosb
        mov     ecx, 1514
        jmp     rtl8139_send
