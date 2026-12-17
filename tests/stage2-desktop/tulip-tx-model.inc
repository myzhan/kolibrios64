; Drive the queue via QEMU's real Tulip DMA engine without an intervening
; software reap. Verify a full ring, rejected fifth submission and wrap.
tulip_fixture_burst:
        app_enter
        ; INTx is masked in PCI Command before bind, so exercise CSR7/5
        ; through the real emulated I/O ports independent of ACPI routing.
        call    tulip_irq_masked
        jne     .bad
        call    tulip_irq_enable
        jne     .bad
        mov     dword [tulip_tx_slot],-4
        mov     dword [tulip_tx_last],-4
        mov     r12,[net_tx_packets]
        mov     ebx,1
.fill:
        call    .packet
        inc     ebx
        cmp     ebx,5
        jb      .fill
        cmp     byte [net_tx_busy],1
        jne     .bad
        call    .packet
        add     r12,4
        cmp     r12,[net_tx_packets]
        jne     .bad
        cmp     dword [tulip_tx_slot],0
        jne     .bad
        lea     rdi,[net_tx_ring]
        mov     edx,0xe0000000 or 1514
        mov     ecx,4
.verify:
        cmp     ecx,1
        jne     .flags
        or      edx,1 shl 25
.flags:
        cmp     [rdi+4],edx
        jne     .bad
        cmp     dword [rdi+12],0
        jne     .bad
        add     rdi,16
        loop    .verify
        call    tulip_irq_ack
        test    eax,1                 ; TI from descriptor IC
        jz      .bad
        tulip_read 5
        test    eax,1
        jnz     .bad
        call    tulip_reap
        cmp     byte [net_tx_busy],0
        jne     .bad
        cmp     dword [tulip_tx_last],0
        jne     .bad
        call    .packet
        call    tulip_reap
        cmp     dword [tulip_tx_last],1
        jne     .bad
        call    tulip_irq_ack
        test    eax,1
        jz      .bad
        call    tulip_irq_disable
        call    tulip_irq_masked
        jne     .bad
        mov     eax,1
        jmp     .out
.bad:
        xor     eax,eax
.out:
        app_leave
        ret
.packet:
        lea     rdi,[net_tx_frame]
        mov     ecx,6
        mov     al,0xff
        rep stosb
        lea     rsi,[net_mac]
        mov     ecx,6
        rep movsb
        mov     ax,0xb588
        stosw
        mov     al,bl
        mov     ecx,1500
        rep stosb
        mov     ecx,1514
        jmp     tulip_send
