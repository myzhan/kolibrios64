; Test-only MAC and PHY behind the Rhine driver's I/O macros.
; PCI discovery, guest DMA addressing and the IPv4 stack are real.

rhine_model_cmdhi:
        test    al,RHINE_RESET
        jz      .demand
        inc     dword [rhine_model_resets]
        mov     dword [rhine_model_slot],0
        mov     byte [rhine_model_demand],0
        cmp     byte [rhine_revision],0x40
        jae     .out                   ; new MACs require force reset in this fixture
        mov     byte [rhine_model_regs+RHINE_CMD_HI],0
        ret
.demand:
        test    al,RHINE_TX_DEMAND
        jz      .out
        mov     byte [rhine_model_demand],1
.out:
        ret

rhine_model_mdio:
        push    rax
        push    rcx
        movzx   ecx,byte [rhine_model_regs+RHINE_MII_REG]
        and     ecx,31
        test    al,0x40
        jz      .write
        mov     ax,0xffff
        cmp     byte [rhine_model_regs+RHINE_PHY],RHINE_MODEL_PHY
        jne     .result
        mov     ax,[rhine_model_phy+rcx*2]
.result:
        mov     [rhine_model_regs+RHINE_MII_DATA],ax
        jmp     .idle
.write:
        test    al,0x20
        jz      .idle
        mov     ax,[rhine_model_regs+RHINE_MII_DATA]
        mov     [rhine_model_phy+rcx*2],ax
.idle:
        mov     byte [rhine_model_regs+RHINE_MII_CMD],0
        pop     rcx
        pop     rax
        ret

rhine_model_tick:
        app_enter
        cmp     dword [net_driver_kind],NET_CARD_RHINE
        jne     .done
        cmp     byte [rhine_model_error],0
        jne     .done
        cmp     byte [rhine_model_seeded],0
        jne     .link
        mov     byte [rhine_model_seeded],1
        mov     eax,dword [rhine_model_regs+RHINE_RX_PTR]
        cmp     eax,[rhine_dma]
        jne     .fail
        lea     rsi,[net_rx_ring]
        mov     ecx,16
        lea     edx,[rax+net_rx_frames-net_rx_ring]
.rx_setup:
        cmp     dword [rsi],RHINE_OWN
        jne     .fail
        cmp     dword [rsi+4],1536
        jne     .fail
        cmp     [rsi+8],edx
        jne     .fail
        add     eax,16
        cmp     ecx,1
        jne     .next_address
        mov     eax,[rhine_dma]
.next_address:
        cmp     [rsi+12],eax
        jne     .fail
        add     edx,1536
        add     rsi,16
        loop    .rx_setup
        lea     eax,[rax+net_tx_ring-net_rx_ring]
        cmp     dword [rhine_model_regs+RHINE_TX_PTR],eax
        jne     .fail
        cmp     dword [net_tx_ring+12],eax
        jne     .fail
        lea     eax,[rax+256]
        cmp     dword [net_tx_ring+8],eax
        jne     .fail
        ; Fragmented RX and an impossible length, followed by RX starvation.
        mov     dword [net_rx_ring],(64 shl 16) or 0x0200
        mov     dword [net_rx_ring+16],(1537 shl 16) or 0x0300
        mov     dword [rhine_model_slot],2
        or      word [rhine_model_regs+RHINE_ISR],0x20
.link:
        mov     rax,[rhine_model_link_until]
        test    rax,rax
        jz      .tx
        cmp     [irq_tick_count],rax
        jb      .tx
        or      word [rhine_model_phy+2],4
        mov     qword [rhine_model_link_until],0
.tx:
        xor     eax,eax
        xchg    al,[rhine_model_demand]
        test    al,al
        jz      .done
        cmp     dword [net_tx_ring],RHINE_OWN
        jne     .fail
        mov     eax,dword [net_tx_ring+4]
        mov     r13d,eax
        and     eax,not 0x7ff
        cmp     eax,0x00e08000
        jne     .fail
        and     r13d,0x7ff
        cmp     r13d,60
        jb      .fail
        cmp     r13d,1536
        ja      .fail
        lea     rsi,[RHINE_TX_BUFFER]
        call    nic_model_classify
        test    eax,eax
        js      .fail
        jz      .complete
        cmp     r13d,60
        jne     .fail
        mov     r14d,eax
        cmp     eax,1
        je      .arp
        inc     dword [rhine_model_echoes]
        cmp     dword [rhine_model_echoes],2
        je      .done                  ; wedge TX until the watchdog resets the MAC
        cmp     dword [rhine_model_echoes],3
        jne     .link_drop
        cmp     dword [rhine_model_resets],2
        jb      .fail
.link_drop:
        cmp     dword [rhine_model_echoes],6
        jne     .reply
        and     word [rhine_model_phy+2],not 4
        mov     rax,[irq_tick_count]
        add     rax,250
        mov     [rhine_model_link_until],rax
        jmp     .reply
.arp:
        cmp     byte [rhine_model_rx_kicked],1
        jne     .fail
.reply:
        call    .rx_buffer
        test    rdi,rdi
        jz      .fail
        mov     eax,r14d
        call    nic_model_reply
        add     eax,4
        shl     eax,16
        or      eax,0x8300
        mov     [r12],eax
        or      word [rhine_model_regs+RHINE_ISR],1
        inc     dword [rhine_model_slot]
        and     dword [rhine_model_slot],15
.complete:
        mov     dword [net_tx_ring],0
        or      word [rhine_model_regs+RHINE_ISR],2
.done:
        app_leave
        ret
.rx_buffer:
        mov     eax,[rhine_model_slot]
        mov     edx,eax
        shl     eax,4
        lea     r12,[net_rx_ring+rax]
        xor     edi,edi
        cmp     dword [r12],RHINE_OWN
        jne     .out
        imul    eax,edx,1536
        lea     rdi,[net_rx_frames+rax]
.out:
        ret
.fail:
        mov     byte [rhine_model_error],1
        jmp     .done
