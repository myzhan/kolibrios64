; Test-only Myson register and Clause 22 bus model. The external PHY is at 3.
mtd_model_mdio_write:
        push    rcx
        mov     ecx,[mtd_model_regs+MTD_MANAGEMENT]
        mov     [mtd_model_regs+MTD_MANAGEMENT],eax
        test    al,1
        jz      .low
        test    cl,1
        jnz     .out
        mov     ecx,[mtd_model_mdc_bits]
        cmp     ecx,32
        jae     .header
        test    al,8
        jz      .bad
        test    al,4
        jz      .bad
        jmp     .advance
.header:
        cmp     ecx,46
        jae     .input
        test    al,8
        jz      .bad
        shl     dword [mtd_model_header],1
        test    al,4
        jz      .advance
        or      dword [mtd_model_header],1
        jmp     .advance
.input:
        test    al,8
        jnz     .bad
.advance:
        inc     dword [mtd_model_mdc_bits]
        jmp     .out
.low:
        ; A read stops early after the second turnaround when no PHY answers.
        mov     ecx,[mtd_model_mdc_bits]
        cmp     ecx,64
        je      .reset
        cmp     ecx,48
        jne     .out
        mov     ecx,[mtd_model_header]
        shr     ecx,5
        and     ecx,31
        cmp     ecx,3
        je      .out
.reset:
        mov     dword [mtd_model_mdc_bits],0
        mov     dword [mtd_model_header],0
        jmp     .out
.bad:
        mov     byte [mtd_model_error],1
.out:
        pop     rcx
        ret

mtd_model_mdio_read:
        push    rcx
        push    r8
        or      eax,2                 ; undriven bus is high
        mov     ecx,[mtd_model_mdc_bits]
        cmp     ecx,47
        jb      .out
        cmp     ecx,64
        jae     .out
        mov     r8d,[mtd_model_header]
        shr     r8d,5
        cmp     r8d,0x0c3             ; start 01, opcode 10, PHY address 3
        jne     .out
        and     eax,not 2
        cmp     ecx,47
        je      .out
        neg     ecx
        add     ecx,63
        mov     r8d,[mtd_model_header]
        and     r8d,31
        bt      word [mtd_model_phy+r8*2],cx
        jnc     .out
        or      eax,2
.out:
        pop     r8
        pop     rcx
        ret

mtd_model_reset:
        cmp     dword [mtd_model_regs+MTD_IMR],0
        je      .masked
        mov     byte [mtd_model_error],1
.masked:
        inc     dword [mtd_model_resets]
        mov     dword [mtd_model_regs+MTD_CONFIG],MTD_STOPPED
        mov     dword [mtd_model_regs+MTD_ISR],0
        mov     dword [mtd_model_regs+MTD_MAC],0
        mov     dword [mtd_model_regs+MTD_MAC+4],0
        mov     dword [mtd_model_rx_slot],0
        mov     dword [mtd_model_tx_slot],0
        ret

mtd_model_tick:
        app_enter
        cmp     dword [net_driver_kind],NET_CARD_MTD80X
        jne     .done
        cmp     byte [mtd_model_error],0
        jne     .done
        cmp     dword [mtd_model_regs+MTD_MAC],0x12340002
        jne     .fail
        cmp     byte [pci_msi_pending],0
        jne     .fail
        cmp     dword [mtd_model_regs+MTD_ISR],0
        jne     .fail
        mov     eax,0xe66c
        cmp     word [mtd_model],0x800
        jne     .mask
        xor     eax,eax
.mask:
        cmp     [mtd_model_regs+MTD_IMR],eax
        jne     .fail
        cmp     byte [mtd_model_phase],0
        jne     .underrun
        inc     byte [mtd_model_phase]
        mov     dword [mtd_model_regs+MTD_ISR],0x400
        jmp     .done
.underrun:
        cmp     dword [mtd_model_resets],2
        jb      .fail
        ; The second echo stalls DMA while the external link stays up.
        ; Any false link loss here would expire the next ping on this pass.
        cmp     dword [mtd_model_resets],3
        jb      .seed
        cmp     dword [mtd_model_echoes],2
        jne     .seed
        cmp     byte [net_carrier_down],0
        jne     .fail
        cmp     qword [mtd_next_media],0
        je      .fail
.seed:
        cmp     byte [mtd_model_seeded],0
        jne     .link
        mov     byte [mtd_model_seeded],1
        mov     eax,[mtd_model_regs+MTD_RX_BASE]
        cmp     eax,[mtd_dma]
        jne     .fail
        lea     rsi,[net_rx_ring]
        mov     ecx,NET_RX_COUNT
        lea     edx,[rax+net_rx_frames-net_rx_ring]
.rx_setup:
        cmp     dword [rsi],MTD_OWN
        jne     .fail
        cmp     dword [rsi+4],NET_FRAME_CAP
        jne     .fail
        cmp     dword [rsi+8],edx
        jne     .fail
        add     eax,32
        cmp     ecx,1
        cmove   eax,[mtd_dma]
        cmp     dword [rsi+12],eax
        jne     .fail
        add     edx,NET_FRAME_CAP
        add     rsi,32
        loop    .rx_setup
        lea     r8d,[rax+net_tx_ring-net_rx_ring]
        mov     eax,[mtd_model_regs+MTD_TX_BASE]
        cmp     eax,r8d
        jne     .fail
        lea     edx,[rax+MTD_TX_BUFFER-net_tx_ring]
        lea     rsi,[net_tx_ring]
        mov     ecx,6
.tx_setup:
        cmp     dword [rsi],0
        jne     .fail
        cmp     dword [rsi+8],edx
        jne     .fail
        add     eax,32
        cmp     ecx,1
        cmove   eax,r8d
        cmp     dword [rsi+12],eax
        jne     .fail
        add     edx,NET_FRAME_CAP
        add     rsi,32
        loop    .tx_setup
        call    nic_linked_burst
        jc      .fail
        mov     dword [mtd_model_tx_slot],2
        mov     dword [net_rx_ring],(64 shl 16) or MTD_RX_WHOLE or 0x08
        mov     dword [net_rx_ring+32],((NET_FRAME_CAP+1) shl 16) or MTD_RX_WHOLE
        mov     dword [mtd_model_rx_slot],2
        mov     dword [mtd_model_regs+MTD_RX_POLL],-1
        or      dword [mtd_model_regs+MTD_ISR],0x220
        jmp     .done
.link:
        cmp     dword [mtd_model_regs+MTD_RX_POLL],0
        jne     .fail
        mov     rax,[mtd_model_link_until]
        test    rax,rax
        jz      .tx
        cmp     [irq_tick_count],rax
        jb      .tx
        mov     word [mtd_model_phy+10],0x0041    ; 10BASE-T full duplex after flap
        mov     word [mtd_model_phy+20],0
        or      word [mtd_model_phy+2],4
        or      dword [mtd_model_regs+MTD_BMCRSR],0x00040000
        or      dword [mtd_model_regs+MTD_ISR],MTD_LINK_EVENT
        mov     qword [mtd_model_link_until],0
.tx:
        mov     eax,[mtd_model_tx_slot]
        cmp     eax,MTD_TX_COUNT
        jae     .done
        shl     eax,5
        lea     r15,[net_tx_ring+rax]
        cmp     dword [r15],MTD_OWN
        jne     .done
        test    dword [mtd_model_regs+MTD_CONFIG],0x40000
        jz      .fail
        mov     eax,[r15+4]
        mov     r13d,eax
        and     r13d,0x7ff
        mov     ecx,r13d
        shl     ecx,11
        or      ecx,r13d
        or      ecx,MTD_TX_FLAGS
        cmp     word [mtd_model],0x0891
        jne     .control
        or      ecx,MTD_TX_ENHANCE
        cmp     dword [mtd_model_regs+MTD_BUS],0x210
        jne     .fail
.control:
        cmp     eax,ecx
        jne     .fail
        cmp     r13d,60
        jne     .fail
        mov     esi,[r15+8]
        sub     esi,[mtd_dma]
        lea     rsi,[net_rx_ring+rsi]
        call    nic_model_classify
        test    eax,eax
        js      .fail
        jz      .complete
        mov     r14d,eax
        cmp     eax,1
        je      .reply
        inc     dword [mtd_model_echoes]
        cmp     dword [mtd_model_echoes],2
        jne     .check_reset
        ; Hold the second echo until the driver's watchdog has reset the MAC.
        mov     dword [mtd_model_tx_slot],MTD_TX_COUNT
        jmp     .done
.check_reset:
        cmp     dword [mtd_model_echoes],3
        jne     .mode
        cmp     dword [mtd_model_resets],3
        jb      .fail
.mode:
        cmp     word [mtd_model],0x0803
        je      .flap
        mov     eax,[mtd_model_regs+MTD_CONFIG]
        and     eax,MTD_DUPLEX or MTD_SPEED_10 or MTD_SPEED_1000
        mov     ecx,MTD_DUPLEX
        cmp     dword [mtd_model_echoes],6
        ja      .after_flap
        cmp     word [mtd_model],0x0891
        jne     .compare
        or      ecx,MTD_SPEED_1000
        jmp     .compare
.after_flap:
        or      ecx,MTD_SPEED_10
.compare:
        cmp     eax,ecx
        jne     .fail
.flap:
        cmp     dword [mtd_model_echoes],6
        jne     .reply
        and     word [mtd_model_phy+2],not 4
        and     dword [mtd_model_regs+MTD_BMCRSR],not 0x00040000
        or      dword [mtd_model_regs+MTD_ISR],MTD_LINK_EVENT
        mov     rax,[irq_tick_count]
        add     rax,250
        mov     [mtd_model_link_until],rax
.reply:
        mov     eax,[mtd_model_rx_slot]
        mov     edx,eax
        shl     eax,5
        lea     r12,[net_rx_ring+rax]
        cmp     dword [r12],MTD_OWN
        jne     .fail
        imul    eax,edx,NET_FRAME_CAP
        lea     rdi,[net_rx_frames+rax]
        mov     eax,r14d
        call    nic_model_reply
        add     eax,4
        shl     eax,16
        or      eax,MTD_RX_WHOLE
        mov     [r12],eax
        or      dword [mtd_model_regs+MTD_ISR],4
        inc     dword [mtd_model_rx_slot]
        and     dword [mtd_model_rx_slot],NET_RX_COUNT-1
.complete:
        or      dword [mtd_model_regs+MTD_ISR],8
        mov     dword [r15],0
        inc     dword [mtd_model_tx_slot]
        cmp     dword [mtd_model_tx_slot],6
        jb      .done
        mov     dword [mtd_model_tx_slot],0
.done:
        mov     eax,[mtd_model_regs+MTD_ISR]
        test    eax,[mtd_model_regs+MTD_IMR]
        jz      .out
        call    pci_msi_irq
        cmp     byte [pci_msi_pending],1
        jne     .fail
.out:
        app_leave
        ret
.fail:
        mov     byte [mtd_model_error],1
        jmp     .out

linked_burst 6, 32, 0, 0, mtd_dma, mtd_tx_pending, mtd_send, mtd_reap
