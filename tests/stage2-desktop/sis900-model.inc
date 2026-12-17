; SiS test register, DMA, Clause 22 and Microwire model.
sis_model_command:
        mov     [sis_model_regs+SIS_COMMAND],eax
        cmp     eax,SIS_RESET
        jne     .reload
        cmp     dword [sis_model_regs+SIS_IER],0
        jne     .bad_irq
        cmp     dword [sis_model_regs+SIS_IMR],0
        je      .masked
.bad_irq:
        mov     byte [sis_model_error],1
.masked:
        inc     dword [sis_model_resets]
        mov     dword [sis_model_regs+SIS_ISR],0x02000000
        mov     dword [sis_model_regs+SIS_COMMAND],0
        mov     dword [sis_model_filter],0
        mov     word [sis_model_filter+4],0
        mov     dword [sis_model_rx_slot],0
        mov     dword [sis_model_tx_slot],0
        ret
.reload:
        cmp     eax,0x400
        jne     .out
        mov     dword [sis_model_filter],0x12340002
        mov     word [sis_model_filter+4],0x7856
.out:
        ret

sis_model_filter_write:
        push    rcx
        mov     ecx,[sis_model_regs+SIS_FILTER]
        shr     ecx,16
        cmp     ecx,3
        jae     .bad
        mov     [sis_model_filter+rcx*2],ax
        pop     rcx
        ret
.bad:
        mov     byte [sis_model_error],1
        pop     rcx
        ret

sis_model_filter_read:
        mov     eax,[sis_model_regs+SIS_FILTER]
        shr     eax,16
        cmp     eax,3
        jae     .invalid
        movzx   eax,word [sis_model_filter+rax*2]
        ret
.invalid:
        mov     eax,-1
        ret

sis_model_serial_write:
        push    rcx
        push    r8
        mov     ecx,[sis_model_regs+SIS_SERIAL]
        mov     [sis_model_regs+SIS_SERIAL],eax
        cmp     eax,SIS_EE_REQUEST
        jne     .release
        mov     byte [sis_model_grant],1
        jmp     .out
.release:
        cmp     eax,SIS_EE_DONE
        jne     .eeprom
        mov     byte [sis_model_grant],0
        jmp     .out
.eeprom:
        test    al,SIS_EECS
        jz      .mdio
        cmp     byte [sis900_revision],0x91
        jne     .eeprom_clock
        cmp     byte [sis_model_grant],1
        jne     .bad
.eeprom_clock:
        test    al,SIS_EECLK
        jz      .out
        test    cl,SIS_EECLK
        jnz     .out
        cmp     dword [sis_model_ee_bits],9
        jae     .advance_eeprom
        shl     dword [sis_model_ee_header],1
        test    al,SIS_EEDI
        jz      .advance_eeprom
        or      dword [sis_model_ee_header],1
.advance_eeprom:
        inc     dword [sis_model_ee_bits]
        jmp     .out
.mdio:
        mov     dword [sis_model_ee_bits],0
        mov     dword [sis_model_ee_header],0
        mov     r8d,[sis_model_mdc_bits]
        test    al,SIS_MDC
        jz      .mdio_low
        test    cl,SIS_MDC
        jnz     .out
        cmp     r8d,32
        jae     .header
        and     eax,SIS_MDIO or SIS_MDDIR
        cmp     al,SIS_MDIO or SIS_MDDIR
        jne     .bad
        jmp     .advance_mdio
.header:
        cmp     r8d,46
        jae     .payload
        test    al,SIS_MDDIR
        jz      .bad
        shl     dword [sis_model_header],1
        test    al,SIS_MDIO
        jz      .advance_mdio
        or      dword [sis_model_header],1
        jmp     .advance_mdio
.payload:
        mov     ecx,[sis_model_header]
        shr     ecx,5
        cmp     ecx,0x0a3             ; write header addressed to PHY 3
        jne     .read
        test    al,SIS_MDDIR
        jz      .bad
        shl     dword [sis_model_word],1
        test    al,SIS_MDIO
        jz      .store_word
        or      dword [sis_model_word],1
.store_word:
        cmp     r8d,63
        jne     .advance_mdio
        mov     ecx,[sis_model_header]
        and     ecx,31
        mov     r8d,[sis_model_word]
        cmp     r8d,0x21200           ; turnaround 10 and BMCR 0x1200
        jne     .bad
        mov     [sis_model_phy+rcx*2],r8w
        jmp     .advance_mdio
.read:
        test    al,SIS_MDDIR
        jnz     .bad
.advance_mdio:
        inc     dword [sis_model_mdc_bits]
        jmp     .out
.mdio_low:
        cmp     r8d,64
        je      .reset_mdio
        cmp     r8d,48
        jne     .out
        mov     ecx,[sis_model_header]
        shr     ecx,5
        cmp     ecx,0x0c3
        je      .out
        cmp     ecx,0x0a3
        je      .out
.reset_mdio:
        mov     dword [sis_model_mdc_bits],0
        mov     dword [sis_model_header],0
        mov     dword [sis_model_word],0
        jmp     .out
.bad:
        mov     byte [sis_model_error],1
.out:
        mov     eax,[sis_model_regs+SIS_SERIAL]
        pop     r8
        pop     rcx
        ret

sis_model_serial_read:
        push    rcx
        push    r8
        mov     eax,[sis_model_regs+SIS_SERIAL]
        test    al,SIS_EECS
        jz      .mdio
        mov     ecx,[sis_model_ee_bits]
        sub     ecx,10
        cmp     ecx,16
        jae     .out
        mov     r8d,[sis_model_ee_header]
        cmp     r8d,0x180
        je      .signature
        sub     r8d,0x188
        cmp     r8d,3
        jae     .out
        movzx   r8d,word [sis_model_eeprom+r8*2]
        jmp     .eeprom_bit
.signature:
        xor     r8d,r8d
        cmp     byte [sis900_revision],0x91
        je      .eeprom_bit            ; shared EEPROM has no usable signature
        mov     r8d,0xa55a
.eeprom_bit:
        xor     ecx,15
        bt      r8d,ecx
        jnc     .out
        or      eax,SIS_EEDO
        jmp     .out
.mdio:
        cmp     byte [sis_model_grant],0
        je      .input
        or      eax,SIS_EE_GRANTED
.input:
        or      eax,SIS_MDIO
        mov     ecx,[sis_model_mdc_bits]
        cmp     ecx,47
        jb      .out
        cmp     ecx,63
        ja      .out
        mov     r8d,[sis_model_header]
        shr     r8d,5
        cmp     r8d,0x0c3
        jne     .out
        and     eax,not SIS_MDIO
        cmp     ecx,47
        je      .out
        neg     ecx
        add     ecx,63
        mov     r8d,[sis_model_header]
        and     r8d,31
        bt      word [sis_model_phy+r8*2],cx
        jnc     .out
        or      eax,SIS_MDIO
.out:
        pop     r8
        pop     rcx
        ret

sis_model_eeprom: dw 0x0002,0x1234,0x7856

sis_model_tick:
        app_enter
        cmp     dword [net_driver_kind],NET_CARD_SIS900
        jne     .done
        cmp     byte [sis_model_error],0
        jne     .done
        cmp     byte [sis_model_grant],0
        jne     .fail
        cmp     word [sis_model_phy],0x1200
        jne     .fail
        cmp     dword [sis_model_filter],0x12340002
        jne     .fail
        cmp     word [sis_model_filter+4],0x7856
        jne     .fail
        cmp     dword [sis_model_regs+SIS_FILTER],SIS_FILTER_CONFIG
        jne     .fail
        cmp     dword [sis_model_regs+SIS_ISR],0
        jne     .fail
        cmp     byte [pci_msi_pending],0
        jne     .fail
        cmp     byte [sis900_revision],3
        je      .polling
        cmp     dword [sis_model_regs+SIS_IMR],0xf18471
        jne     .fail
        cmp     dword [sis_model_regs+SIS_IER],1
        jne     .fail
        jmp     .dma
.polling:
        cmp     dword [sis_model_regs+SIS_IMR],0
        jne     .fail
        cmp     dword [sis_model_regs+SIS_IER],0
        jne     .fail
.dma:
        cmp     byte [sis_model_dma],0
        jne     .restarted
        inc     byte [sis_model_dma]
        mov     dword [sis_model_regs+SIS_ISR],0x400
        cmp     byte [sis900_revision],3
        je      .done
        ; A normal poll must not consume the read-clear interrupt snapshot.
        call    sis900_pump
        cmp     dword [sis_model_regs+SIS_ISR],0x400
        jne     .fail
        jmp     .done
.restarted:
        cmp     dword [sis_model_resets],2
        jb      .fail
        cmp     byte [sis900_revision],0x84
        jne     .seed
        test    dword [sis_model_regs+SIS_COMMAND],SIS_SOFTWARE_MII
        jz      .fail
.seed:
        cmp     byte [sis_model_seeded],0
        jne     .link
        mov     byte [sis_model_seeded],1
        mov     eax,[sis_model_regs+SIS_RX_BASE]
        cmp     eax,[sis900_dma]
        jne     .fail
        lea     rsi,[net_rx_ring]
        mov     ecx,NET_RX_COUNT
        lea     edx,[rax+net_rx_frames-net_rx_ring]
.rx_setup:
        cmp     dword [rsi+4],NET_FRAME_CAP
        jne     .fail
        cmp     dword [rsi+8],edx
        jne     .fail
        add     eax,16
        cmp     ecx,1
        cmove   eax,[sis900_dma]
        cmp     dword [rsi],eax
        jne     .fail
        add     edx,NET_FRAME_CAP
        add     rsi,16
        loop    .rx_setup
        lea     r8d,[rax+net_tx_ring-net_rx_ring]
        mov     eax,[sis_model_regs+SIS_TX_BASE]
        cmp     eax,r8d
        jne     .fail
        lea     edx,[rax+SIS_TX_BUFFER-net_tx_ring]
        lea     rsi,[net_tx_ring]
        mov     ecx,4
.tx_setup:
        cmp     dword [rsi+4],0
        jne     .fail
        cmp     dword [rsi+8],edx
        jne     .fail
        add     eax,16
        cmp     ecx,1
        cmove   eax,r8d
        cmp     dword [rsi],eax
        jne     .fail
        add     edx,NET_FRAME_CAP
        add     rsi,16
        loop    .tx_setup
        call    nic_linked_burst
        jc      .fail
        mov     dword [sis_model_tx_slot],2
        mov     dword [net_rx_ring+4],SIS_OWN or SIS_OK or 0x80000 or 64
        mov     dword [net_rx_ring+16+4],SIS_OWN or SIS_OK or (NET_FRAME_CAP+1)
        mov     dword [sis_model_rx_slot],2
        mov     dword [sis_model_regs+SIS_ISR],0x10
.link:
        mov     rax,[sis_model_link_until]
        test    rax,rax
        jz      .tx
        cmp     [irq_tick_count],rax
        jb      .tx
        mov     word [sis_model_phy+10],0x0021   ; 10BASE-T half duplex after flap
        or      word [sis_model_phy+2],4
        mov     qword [sis_model_link_until],0
.tx:
        mov     eax,[sis_model_tx_slot]
        cmp     eax,SIS_TX_COUNT
        jae     .done
        shl     eax,4
        lea     r15,[net_tx_ring+rax]
        mov     eax,[r15+4]
        test    eax,SIS_OWN
        jz      .done
        test    dword [sis_model_regs+SIS_COMMAND],SIS_TX_ENABLE
        jz      .fail
        cmp     eax,SIS_OWN or 60
        jne     .fail
        mov     esi,[r15+8]
        sub     esi,[sis900_dma]
        lea     rsi,[net_rx_ring+rsi]
        call    nic_model_classify
        test    eax,eax
        js      .fail
        jz      .complete
        mov     r14d,eax
        cmp     eax,1
        je      .reply
        inc     dword [sis_model_echoes]
        cmp     dword [sis_model_echoes],2
        jne     .check_reset
        mov     dword [sis_model_tx_slot],SIS_TX_COUNT
        jmp     .done
.check_reset:
        cmp     dword [sis_model_echoes],3
        jne     .mode
        cmp     dword [sis_model_resets],3
        jb      .fail
.mode:
        cmp     dword [sis_model_echoes],6
        ja      .half
        cmp     dword [sis_model_regs+SIS_TX_CONFIG],0xd0001030
        jne     .fail
        cmp     dword [sis_model_regs+SIS_RX_CONFIG],0x10000020
        jne     .fail
        cmp     dword [sis_model_echoes],6
        jne     .reply
        and     word [sis_model_phy+2],not 4
        mov     rax,[irq_tick_count]
        add     rax,250
        mov     [sis_model_link_until],rax
        jmp     .reply
.half:
        cmp     dword [sis_model_regs+SIS_TX_CONFIG],0x10001010
        jne     .fail
        cmp     dword [sis_model_regs+SIS_RX_CONFIG],0x30
        jne     .fail
.reply:
        mov     eax,[sis_model_rx_slot]
        mov     edx,eax
        shl     eax,4
        lea     r12,[net_rx_ring+rax]
        cmp     dword [r12+4],NET_FRAME_CAP
        jne     .fail
        imul    eax,edx,NET_FRAME_CAP
        lea     rdi,[net_rx_frames+rax]
        mov     eax,r14d
        call    nic_model_reply
        add     eax,4
        or      eax,SIS_OWN or SIS_OK
        mov     [r12+4],eax
        or      dword [sis_model_regs+SIS_ISR],1
        inc     dword [sis_model_rx_slot]
        and     dword [sis_model_rx_slot],NET_RX_COUNT-1
.complete:
        or      dword [sis_model_regs+SIS_ISR],0x40
        mov     dword [r15+4],SIS_OK or 60
        inc     dword [sis_model_tx_slot]
        and     dword [sis_model_tx_slot],SIS_TX_COUNT-1
.done:
        mov     eax,[sis_model_regs+SIS_ISR]
        test    eax,[sis_model_regs+SIS_IMR]
        jz      .out
        call    pci_msi_irq
        cmp     byte [pci_msi_pending],1
        jne     .fail
.out:
        app_leave
        ret
.fail:
        mov     byte [sis_model_error],1
        jmp     .out

linked_burst 4, 16, 4, SIS_OK or 1514, sis900_dma, sis900_tx_pending, sis900_send, sis900_reap
