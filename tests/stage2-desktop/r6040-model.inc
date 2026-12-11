; Test-only R6040 register file. PCI and both native descriptor rings are real.

r6040_model_mdio:
        push    rax
        push    rcx
        movzx   ecx,al
        and     ecx,31
        test    ah,0x20
        jz      .write
        mov     ax,0xffff
        cmp     byte [r6040_model_regs+R6040_MDIO+1],0x23
        jne     .result
        mov     ax,[r6040_model_phy+rcx*2]
.result:
        mov     [r6040_model_regs+R6040_MII_READ],ax
        jmp     .idle
.write:
        cmp     ah,0x43
        jne     .idle
        mov     ax,word [r6040_model_regs+R6040_MII_WRITE]
        mov     [r6040_model_phy+rcx*2],ax
.idle:
        mov     word [r6040_model_regs+R6040_MDIO],0
        pop     rcx
        pop     rax
        ret

r6040_model_reset:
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
        cmp     byte [r6040_model_seeded],0
        jne     .link
        mov     byte [r6040_model_seeded],1
        cmp     word [r6040_model_regs+R6040_MDC],0x40
        jne     .fail
        cmp     word [r6040_model_regs+R6040_IMR],0
        jne     .fail
        movzx   eax,word [r6040_model_regs+R6040_RX_HI]
        shl     eax,16
        mov     ax,word [r6040_model_regs+R6040_RX_LO]
        cmp     eax,[r6040_dma]
        jne     .fail
        lea     rsi,[net_rx_ring]
        mov     ecx,16
        lea     edx,[rax+net_rx_frames-net_rx_ring]
.rx_setup:
        cmp     dword [rsi],0x8000
        jne     .fail
        cmp     dword [rsi+4],edx
        jne     .fail
        add     eax,32
        cmp     ecx,1
        jne     .rx_next
        mov     eax,[r6040_dma]
.rx_next:
        cmp     dword [rsi+8],eax
        jne     .fail
        add     edx,1536
        add     rsi,32
        loop    .rx_setup
        lea     r8d,[rax+net_tx_ring-net_rx_ring]
        movzx   eax,word [r6040_model_regs+R6040_TX_HI]
        shl     eax,16
        mov     ax,word [r6040_model_regs+R6040_TX_LO]
        cmp     eax,r8d
        jne     .fail
        lea     edx,[rax+256]
        lea     rsi,[net_tx_ring]
        mov     ecx,4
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
        add     rsi,32
        loop    .tx_setup

        mov     dword [net_rx_ring],(64 shl 16) or 0x0840
        mov     dword [net_rx_ring+32],(1537 shl 16) or 0x4000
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
        or      word [r6040_model_regs+R6040_ISR],R6040_LINK_CHANGE
        mov     qword [r6040_model_link_until],0
.tx:
        xor     eax,eax
        xchg    al,[r6040_model_demand]
        test    al,al
        jz      .done
        mov     eax,[r6040_model_tx_slot]
        shl     eax,5
        lea     r15,[net_tx_ring+rax]
        cmp     word [r15],0x8000
        jne     .fail
        movzx   r13d,word [r15+2]
        cmp     r13d,60
        jb      .fail
        cmp     r13d,1536
        ja      .fail
        lea     rsi,[R6040_TX_BUFFER]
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
        lea     r12,[net_rx_ring+rax]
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
        and     dword [r6040_model_tx_slot],3
        or      word [r6040_model_regs+R6040_ISR],0x10
.done:
        app_leave
        ret
.fail:
        mov     byte [r6040_model_error],1
        jmp     .done
