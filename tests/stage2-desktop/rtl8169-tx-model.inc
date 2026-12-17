; The real QEMU C+ device does all DMA. Hide selected completions from the
; driver to exercise a full ring and retirement on both sides of the wrap.
rtl_desc_test:
        app_enter
        mov     ebx, 1
.fill:
        cmp     byte [net_tx_busy], 0
        jne     .fail
        call    .packet
        inc     ebx
        cmp     ebx, 33
        jb      .fill
        cmp     dword [rtl_desc_pending], -1
        jne     .fail
        cmp     byte [net_tx_busy], 1
        jne     .fail
        call    .packet                  ; no 33rd slot
        xor     ecx, ecx
.buffers:
        mov     edi, [rtl_desc_pages + rcx*4]
        lea     eax, [rcx + 1]
        cmp     byte [rdi + 2048 + 14], al
        jne     .fail
        cmp     byte [rdi + 2048 + 1513], al
        jne     .fail
        inc     ecx
        cmp     ecx, 32
        jb      .buffers
        mov     dword [rtl_desc_test_held], 0x80000005
        call    rtl_desc_reap
        cmp     dword [rtl_desc_pending], 0x80000005
        jne     .fail
        cmp     byte [net_tx_busy], 1
        jne     .fail
        mov     dword [rtl_desc_test_held], 0x80000004
        call    rtl_desc_reap
        cmp     byte [net_tx_busy], 0
        jne     .fail
        call    .packet
        inc     ebx
        call    .packet
        cmp     dword [rtl_desc_pending], 0x80000007
        jne     .fail
        cmp     byte [net_tx_busy], 1
        jne     .fail
        mov     dword [rtl_desc_test_held], 0
        call    rtl_desc_reap
        cmp     dword [rtl_desc_pending], 0
        jne     .fail
        cmp     byte [net_tx_busy], 0
        jne     .fail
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
        mov     ax, 0xb588
        stosw
        mov     al, bl
        mov     ecx, 1500
        rep stosb
        mov     ecx, 1514
        jmp     rtl_desc_send
