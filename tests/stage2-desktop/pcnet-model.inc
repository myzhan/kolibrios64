; QEMU models the PCI port widths, DMA engine and physical link signal.
; Model only registers that the earlier 79C970A MAC does not implement.
pcnet_fixture_read:
        cmp     ecx,32
        je      .mii_control
        cmp     ecx,34
        je      .mii_data
        cmp     ecx,49
        je      .home_phy
        jmp     pcnet_fixture_read_port
.mii_control:
        movzx   eax,word [fixture_pcnet_phy_control]
        ret
.home_phy:
        movzx   eax,word [fixture_pcnet_home_phy]
        ret
.mii_data:
        movzx   edx,word [fixture_pcnet_mii_address]
        mov     eax,0xffff
        cmp     edx,7 shl 5
        jb      .out
        cmp     edx,(7 shl 5) + 31
        ja      .out
        and     edx,31
        cmp     edx,1
        je      .link
        cmp     edx,4
        je      .advert
        cmp     edx,5
        je      .advert
        movzx   eax,word [fixture_pcnet_bmcr]
        ret
.link:
        mov     ecx,4
        call    pcnet_fixture_read_port
        shr     eax,13
        and     eax,4
        or      eax,0x7829
        ret
.advert:
        mov     eax,0x01e1
.out:
        ret

pcnet_fixture_write:
        cmp     ecx,25
        je      .sram_size
        cmp     ecx,26
        je      .sram_split
        cmp     ecx,32
        je      .mii_control
        cmp     ecx,33
        je      .mii_address
        cmp     ecx,34
        je      .mii_data
        cmp     ecx,49
        je      .home_phy
        jmp     pcnet_fixture_write_port
.sram_size:
        mov     [fixture_pcnet_sram_size],al
        ret
.sram_split:
        mov     [fixture_pcnet_sram_split],al
        ret
.mii_control:
        mov     [fixture_pcnet_phy_control],ax
        cmp     byte [fixture_pcnet_mii_step],0
        jne     .resume
        cmp     ax,0x0480
        jne     .invalid
        mov     byte [fixture_pcnet_mii_step],1
        ret
.resume:
        cmp     byte [fixture_pcnet_mii_step],1
        jne     .invalid
        cmp     ax,0x0420
        jne     .invalid
        mov     byte [fixture_pcnet_mii_step],2
        ret
.invalid:
        mov     byte [fixture_pcnet_mii_step],0xff
        ret
.mii_address:
        mov     [fixture_pcnet_mii_address],ax
        ret
.mii_data:
        cmp     word [fixture_pcnet_mii_address],7 shl 5
        jne     .invalid
        mov     [fixture_pcnet_bmcr],ax
        ret
.home_phy:
        mov     [fixture_pcnet_home_phy],ax
        ret

pcnet_fixture_ready:
        cmp     word [PCNET_INIT_BLOCK],0x180
        jne     .fail
if PCNET_FIXTURE_HOME
        cmp     byte [pcnet_dwio],1
        jne     .fail
        cmp     word [fixture_pcnet_home_phy],0x0400
        jne     .fail
else
        cmp     byte [fixture_pcnet_mii_step],2
        jne     .fail
        cmp     byte [fixture_pcnet_sram_size],0x17
        jne     .fail
        cmp     byte [fixture_pcnet_sram_split],0x0c
        jne     .fail
        cmp     word [fixture_pcnet_bmcr],0x1200
        jne     .fail
        mov     ecx,9
        call    pcnet_fixture_read_port
        test    ax,1
        jz      .fail
end if
        clc
        ret
.fail:
        stc
        ret

; Issue a full ring without a software reap. QEMU still consumes each
; descriptor through the actual PCnet PCI bus master and socket backend.
pcnet_fixture_burst:
        app_enter
        cmp     word [PCNET_INIT_BLOCK + 2], 0x5050
        jne     .fail
        cmp     byte [fixture_pcnet_retry], 2
        jne     .fail
        mov     dword [pcnet_tx_slot], -32
        mov     dword [pcnet_tx_last], -32
        mov     r12, [net_tx_packets]
        mov     ebx, 1
.fill:
        call    .packet
        inc     ebx
        cmp     ebx, 33
        jb      .fill
        cmp     dword [pcnet_tx_slot], 0
        jne     .fail
        cmp     byte [net_tx_busy], 1
        jne     .fail
        call    .packet                  ; full ring, must reject packet 33
        add     r12, 32
        cmp     r12, [net_tx_packets]
        jne     .fail
        xor     ecx, ecx
.verify:
        mov     esi, [pcnet_pages + rcx*4]
        mov     eax, ecx
        shl     eax, 4
        cmp     [net_rx_ring + rax], esi
        jne     .fail
        add     esi, PCNET_TX_OFFSET
        cmp     [net_tx_ring + rax], esi
        jne     .fail
        inc     ecx
        cmp     [rsi + 14], cl
        jne     .fail
        cmp     [rsi + 1513], cl
        jne     .fail
        cmp     ecx, 32
        jb      .verify
        call    pcnet_reap
        cmp     byte [net_tx_busy], 0
        jne     .fail
        cmp     dword [pcnet_tx_last], 0
        jne     .fail
        ; PCI INTx remains masked until bind. Test physical CSR0 via
        ; QEMU's WIO/DWIO ports, even if firmware offers no PCI route.
        call    pcnet_irq_masked
        jne     .fail
        call    pcnet_irq_enable
        jne     .fail
        call    pcnet_irq_ack
        test    ax,0x0200
        jz      .fail
        call    .packet                  ; wrap to slot 0
        call    pcnet_irq_masked
        jz      .fail
        call    pcnet_irq_ack
        test    ax,0x0200
        jz      .fail
        call    pcnet_irq_masked
        jz      .fail
        test    ax,0x0200
        jnz     .fail
        call    pcnet_irq_disable
        call    pcnet_irq_masked
        jnz     .fail
        call    pcnet_reap
        cmp     dword [pcnet_tx_last], 1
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
        jmp     pcnet_send
