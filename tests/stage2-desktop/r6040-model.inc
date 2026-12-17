; Test-only R6040 register file. PCI and both native descriptor rings are real.

r6040_model_mdio:
        push    rax
        push    rcx
        movzx   ecx,ah
        and     ecx,31
        shl     ecx,5
        and     al,31
        or      cl,al
        test    ah,0x20
        jz      .write
        mov     ax,[r6040_model_bank+rcx*2]
        mov     [r6040_model_regs+R6040_MII_READ],ax
        jmp     .idle
.write:
        mov     ax,word [r6040_model_regs+R6040_MII_WRITE]
        cmp     ecx,30*32+17
        jne     .commit
        cmp     byte [r6040_model_hang],0
        jne     .out                     ; stuck MDIO write
        cmp     word [r6040_model_bank+2*(29*32+31)],0x175c
        jne     .bad
        cmp     byte [r6040_model_phase],0
        jne     .second
        cmp     ax,0x6123
        jne     .bad
        or      ax,0x10                  ; require a fresh read for phase two
        jmp     .next
.second:
        cmp     ax,0x4133
        jne     .bad
.next:
        inc     byte [r6040_model_phase]
.commit:
        mov     [r6040_model_bank+rcx*2],ax
.idle:
        mov     word [r6040_model_regs+R6040_MDIO],0
.out:
        pop     rcx
        pop     rax
        ret
.bad:
        mov     byte [r6040_model_error],1
        jmp     .idle

; Run the same native probe with an IP175C switch, a stuck write,
; a direct forced PHY, then leave the main run on autonegotiation.
r6040_model_probe:
        app_enter
        mov     word [r6040_model_bank+4],0x0243
        mov     word [r6040_model_bank+38],0xffff
        mov     word [r6040_model_bank+2*(30*32+17)],0x2123
        mov     byte [r6040_model_hang],1
        call    r6040_detect_phy
        test    eax,eax
        jnz     .bad
        cmp     byte [r6040_phy],3
        jne     .bad
        cmp     byte [r6040_switch],0
        jne     .bad
        cmp     word [r6040_model_bank+38],0xffff
        jne     .bad
        mov     byte [r6040_model_hang],0
        mov     word [r6040_model_bank+2*(29*32+31)],0
        call    r6040_detect_phy
        test    eax,eax
        jz      .bad
        cmp     byte [r6040_phy],3
        jne     .bad
        cmp     byte [r6040_switch],1
        jne     .bad
        cmp     byte [r6040_model_phase],2
        jne     .bad
        cmp     word [r6040_model_bank+38],0
        jne     .bad
        cmp     word [r6040_model_bank+60],0x01f0
        jne     .bad
        cmp     word [r6040_model_phy+8],0x0401
        jne     .bad
        mov     word [r6040_model_bank+4],0xffff
        mov     word [r6040_model_bank+2*(29*32+31)],0
        mov     word [r6040_model_phy],0x2d00
        call    r6040_detect_phy
        test    eax,eax
        jz      .bad
        cmp     word [r6040_model_phy],0x2100
        jne     .bad
        cmp     word [r6040_model_phy+8],0x0401
        jne     .bad
        mov     word [r6040_model_phy],0x1000
        app_leave
        clc
        ret
.bad:
        app_leave
        stc
        ret

r6040_model_reset:
        cmp     word [r6040_model_regs+R6040_IMR],0
        je      .masked
        mov     byte [r6040_model_error],1
.masked:
        inc     dword [r6040_model_resets]
        mov     word [r6040_model_regs+R6040_MDC],0x30
        mov     word [r6040_model_regs+R6040_ISR],0
        mov     word [r6040_model_regs+R6040_CTRL],0
        mov     dword [r6040_model_rx_slot],0
        mov     dword [r6040_model_tx_slot],0
        mov     byte [r6040_model_demand],0
        ret

r6040_model_tick:
        app_enter
        cmp     dword [net_driver_kind],NET_CARD_R6040
        jne     .done
        cmp     byte [r6040_model_error],0
        jne     .done
        cmp     byte [pci_msi_pending],0
        jne     .fail
        cmp     word [r6040_model_regs+R6040_ISR],0
        jne     .fail
        cmp     qword [r6040_reset_due],0
        je      .active
        cmp     word [r6040_model_regs+R6040_IMR],0
        jne     .fail
        jmp     .done
.active:
        cmp     word [r6040_model_regs+R6040_IMR],0x217
        jne     .fail
        cmp     byte [r6040_model_seeded],0
        jne     .link
        mov     byte [r6040_model_seeded],1
        cmp     word [r6040_model_bank+2*(29*32+31)],0
        jne     .fail
        cmp     byte [r6040_switch],0
        jne     .fail
        cmp     word [r6040_model_phy+8],0x05e1
        jne     .fail
        cmp     word [r6040_model_phy],0x1200
        jne     .fail
        cmp     word [r6040_model_regs+R6040_MDC],0x40
        jne     .fail
        movzx   eax,word [r6040_model_regs+R6040_RX_HI]
        shl     eax,16
        mov     ax,word [r6040_model_regs+R6040_RX_LO]
        mov     r8d,[r6040_dma]
        add     r8d,r6040_rx_ring-net_rx_ring
        cmp     eax,r8d
        jne     .fail
        lea     rsi,[r6040_rx_ring]
        mov     ecx,16
        lea     edx,[rax+net_rx_frames-r6040_rx_ring]
.rx_setup:
        cmp     dword [rsi],0x8000
        jne     .fail
        cmp     dword [rsi+4],edx
        jne     .fail
        add     eax,32
        cmp     ecx,1
        jne     .rx_next
        mov     eax,r8d
.rx_next:
        cmp     dword [rsi+8],eax
        jne     .fail
        add     edx,1536
        add     rsi,32
        loop    .rx_setup
        lea     r8d,[rax+r6040_tx_ring-r6040_rx_ring]
        movzx   eax,word [r6040_model_regs+R6040_TX_HI]
        shl     eax,16
        mov     ax,word [r6040_model_regs+R6040_TX_LO]
        cmp     eax,r8d
        jne     .fail
        mov     edx,[r6040_dma]
        lea     rsi,[r6040_tx_ring]
        mov     ecx,16
.tx_setup:
        cmp     dword [rsi],0
        jne     .fail
        cmp     dword [rsi+4],edx
        jne     .fail
        add     eax,32
        cmp     ecx,1
        cmove   eax,r8d
        cmp     dword [rsi+8],eax
        jne     .fail
        add     edx,1536
        add     rsi,32
        loop    .tx_setup
        call    r6040_model_burst
        jc      .fail

        mov     dword [r6040_rx_ring],(64 shl 16) or 0x0840
        mov     dword [r6040_rx_ring+32],(1537 shl 16) or 0x4000
        mov     dword [r6040_model_rx_slot],2
        or      word [r6040_model_regs+R6040_ISR],1
.link:
        mov     rax,[r6040_model_link_until]
        test    rax,rax
        jz      .tx
        cmp     [irq_tick_count],rax
        jb      .tx
        ; A reconnected 100BASE-TX half-duplex partner clears the full bit.
        mov     word [r6040_model_phy+10],0x0081
        or      word [r6040_model_phy+2],4
        mov     qword [r6040_next_media],-1 ; force link check through IRQ
        or      word [r6040_model_regs+R6040_ISR],R6040_LINK_CHANGE
        mov     qword [r6040_model_link_until],0
.tx:
        xor     eax,eax
        xchg    al,[r6040_model_demand]
        test    al,al
        jz      .done
        mov     eax,[r6040_model_tx_slot]
        shl     eax,5
        lea     r15,[r6040_tx_ring+rax]
        cmp     word [r15],0x8000
        jne     .fail
        movzx   r13d,word [r15+2]
        cmp     r13d,60
        jb      .fail
        cmp     r13d,1536
        ja      .fail
        mov     esi,[r15+4]
        sub     esi,[r6040_dma]
        lea     rsi,[net_rx_ring+rsi]
        call    nic_model_classify
        test    eax,eax
        js      .fail
        jz      .complete
        mov     r14d,eax
        cmp     r13d,60
        jne     .fail
        cmp     eax,1
        je      .reply
        inc     dword [r6040_model_echoes]
        cmp     dword [r6040_model_echoes],2
        je      .done                  ; leave the descriptor owned until reset
        cmp     dword [r6040_model_echoes],3
        jne     .link_drop
        cmp     dword [r6040_model_resets],2
        jb      .fail
.link_drop:
        cmp     dword [r6040_model_echoes],6
        ja      .half_duplex
        test    word [r6040_model_regs+R6040_CTRL],R6040_FULL_DUPLEX
        jz      .fail
        cmp     dword [r6040_model_echoes],6
        jne     .reply
        and     word [r6040_model_phy+2],not 4
        mov     qword [r6040_next_media],-1 ; force link check through IRQ
        or      word [r6040_model_regs+R6040_ISR],R6040_LINK_CHANGE
        mov     rax,[irq_tick_count]
        add     rax,250
        mov     [r6040_model_link_until],rax
        jmp     .reply
.half_duplex:
        test    word [r6040_model_regs+R6040_CTRL],R6040_FULL_DUPLEX
        jnz     .fail
.reply:
        mov     eax,[r6040_model_rx_slot]
        mov     edx,eax
        shl     eax,5
        lea     r12,[r6040_rx_ring+rax]
        cmp     word [r12],0x8000
        jne     .fail
        imul    eax,edx,1536
        lea     rdi,[net_rx_frames+rax]
        mov     eax,r14d
        call    nic_model_reply
        add     eax,4
        mov     [r12+2],ax
        mov     word [r12],0x4000
        inc     dword [r6040_model_rx_slot]
        and     dword [r6040_model_rx_slot],15
        or      word [r6040_model_regs+R6040_ISR],1
.complete:
        mov     word [r15],0
        inc     dword [r6040_model_tx_slot]
        and     dword [r6040_model_tx_slot],15
        or      word [r6040_model_regs+R6040_ISR],0x10
.done:
        mov     ax,[r6040_model_regs+R6040_ISR]
        test    ax,[r6040_model_regs+R6040_IMR]
        jz      .out
        call    pci_msi_irq
        cmp     byte [pci_msi_pending],1
        jne     .fail
.out:
        app_leave
        ret
.fail:
        mov     byte [r6040_model_error],1
        jmp     .out


; Fill all sixteen slots before completing any. Retire only five, wrap
; five new packets, then read back every byte via the device DMA pointers.
r6040_model_burst:
        app_enter
        xor     r12d,r12d
.fill:
        cmp     byte [net_tx_busy],0
        jne     .fail
        call    .send
        cmp     r12d,16
        jb      .fill
        cmp     byte [net_tx_busy],1
        jne     .fail
        call    .send                    ; must not overwrite the oldest packet
        dec     r12d
        xor     r13d,r13d
.first:
        call    .consume
        jc      .fail
        cmp     r13d,5
        jb      .first
        call    r6040_reap
        cmp     byte [net_tx_busy],0
        jne     .fail
        cmp     dword [r6040_tx_pending],11
        jne     .fail
        mov     r14,[r6040_tx_due]
.wrap:
        call    .send
        cmp     r12d,21
        jb      .wrap
        cmp     [r6040_tx_due],r14
        jne     .fail
        cmp     byte [net_tx_busy],1
        jne     .fail
.drain:
        call    .consume
        jc      .fail
        cmp     r13d,21
        jb      .drain
        call    r6040_reap
        cmp     dword [r6040_tx_pending],0
        jne     .fail
        cmp     byte [net_tx_busy],0
        jne     .fail
        mov     dword [r6040_model_tx_slot],5
        mov     byte [r6040_model_demand],0
        app_leave
        clc
        ret
.fail:
        app_leave
        stc
        ret
.send:
        sub     rsp,40
        mov     eax,r12d
        lea     rdi,[net_tx_frame]
        mov     ecx,1514
        rep     stosb
        mov     ecx,1514
        call    r6040_send
        inc     r12d
        add     rsp,40
        ret
.consume:
        mov     eax,r13d
        and     eax,15
        shl     eax,5
        lea     r8,[r6040_tx_ring+rax]
        cmp     dword [r8],(1514 shl 16) or 0x8000
        jne     .bad
        mov     edi,[r8+4]
        sub     edi,[r6040_dma]
        lea     rdi,[net_rx_ring+rdi]
        mov     eax,r13d
        mov     ecx,1514
        repe    scasb
        jne     .bad
        mov     word [r8],0
        inc     r13d
        clc
        ret
.bad:
        stc
        ret
