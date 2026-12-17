; Test-only MAC and PHY behind the Rhine driver's I/O macros.
; PCI discovery, guest DMA addressing and the IPv4 stack are real.

rhine_model_cmdhi:
        test    al,RHINE_RESET
        jz      .demand
        cmp     word [rhine_model_regs+RHINE_IMR],0
        je      .masked
        mov     byte [rhine_model_error],1
.masked:
        inc     dword [rhine_model_resets]
        mov     word [rhine_model_phy+0x17*2],0x8145
        mov     dword [rhine_model_slot],0
        mov     dword [rhine_model_tx_slot],0
        mov     byte [rhine_model_seeded],0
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
        cmp     byte [pci_msi_pending],0
        jne     .fail
        cmp     word [rhine_model_regs+RHINE_ISR],0
        jne     .fail
        if RHINE_MODEL_DEVICE = 0x3043
                cmp word [rhine_model_regs+RHINE_IMR],0
        else
                cmp word [rhine_model_regs+RHINE_IMR],0x7e7f
        end if
        jne     .fail
        cmp     byte [rhine_model_injected],0
        jne     .recovered
        mov     byte [rhine_model_injected],1
        if RHINE_MODEL_DEVICE = 0x3065
                ; Rhine II reports a write-back race via a separate register.
                mov byte [rhine_model_regs+RHINE_ISR2],8
        else
                or word [rhine_model_regs+RHINE_ISR],0x10
        end if
        jmp     .done
.recovered:
        cmp     dword [rhine_model_resets],2
        jb      .fail
        cmp     byte [rhine_model_regs+RHINE_ISR2],0
        jne     .fail
        ; Check both first configuration and the watchdog's reset path.
        if RHINE_MODEL_DEVICE = 0x3043
                cmp word [rhine_model_phy+0x17*2],0x8345
        else
                cmp word [rhine_model_phy+0x17*2],0x8145
        end if
        jne     .fail
        if RHINE_MODEL_DEVICE = 0x3065
                cmp dword [rhine_model_mode3],0xa5012345
        else
                cmp dword [rhine_model_mode3],0xa1012345
        end if
        jne     .fail
        cmp     word [rhine_model_phy],0x1200
        jne     .fail
        cmp     byte [rhine_model_seeded],0
        jne     .link
        mov     byte [rhine_model_seeded],1
        mov     eax,dword [rhine_model_regs+RHINE_RX_PTR]
        cmp     eax,[rhine_dma]
        jne     .fail
        lea     r8d,[rax+net_tx_ring-net_rx_ring]
        cmp     dword [rhine_model_regs+RHINE_TX_PTR],r8d
        jne     .fail
        lea     rsi,[net_rx_ring]
        lea     rdi,[net_tx_ring]
        xor     ecx,ecx
.check_pair:
        mov     edx,[rhine_pages+rcx*4]
        test    edx,edx
        jz      .fail
        test    edx,4095
        jnz     .fail
        cmp     dword [rsi],RHINE_OWN
        jne     .fail
        cmp     dword [rsi+4],1536
        jne     .fail
        cmp     [rsi+8],edx
        jne     .fail
        add     edx,2048
        cmp     dword [rdi],0
        jne     .fail
        cmp     dword [rdi+4],0x00e08000
        jne     .fail
        cmp     [rdi+8],edx
        jne     .fail
        add     eax,16
        add     r8d,16
        cmp     ecx,31
        jne     .next_address
        mov     eax,[rhine_dma]
        lea     r8d,[rax+net_tx_ring-net_rx_ring]
.next_address:
        cmp     [rsi+12],eax
        jne     .fail
        cmp     [rdi+12],r8d
        jne     .fail
        add     rsi,16
        add     rdi,16
        inc     ecx
        cmp     ecx,32
        jb      .check_pair
        cmp     dword [rhine_model_resets],2
        jne     .link
        call    nic_linked_burst
        jc      .fail
        mov     dword [rhine_model_tx_slot],2
        mov     byte [rhine_model_demand],0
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
        mov     qword [rhine_next_media],-1
        or      word [rhine_model_regs+RHINE_ISR],0x4000
        mov     qword [rhine_model_link_until],0
.tx:
        xor     eax,eax
        xchg    al,[rhine_model_demand]
        test    al,al
        jz      .done
        mov     eax,[rhine_model_tx_slot]
        shl     eax,4
        lea     r15,[net_tx_ring+rax]
        cmp     dword [r15],RHINE_OWN
        jne     .fail
        mov     eax,[r15+4]
        mov     r13d,eax
        and     eax,not 0x7ff
        cmp     eax,0x00e08000
        jne     .fail
        and     r13d,0x7ff
        cmp     r13d,60
        jb      .fail
        cmp     r13d,1536
        ja      .fail
        mov     esi,[r15+8]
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
        cmp     dword [rhine_model_resets],3
        jb      .fail
.link_drop:
        cmp     dword [rhine_model_echoes],6
        jne     .reply
        and     word [rhine_model_phy+2],not 4
        mov     qword [rhine_next_media],-1
        or      word [rhine_model_regs+RHINE_ISR],0x4000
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
        and     dword [rhine_model_slot],31
.complete:
        mov     dword [r15],0
        inc     dword [rhine_model_tx_slot]
        and     dword [rhine_model_tx_slot],31
        or      word [rhine_model_regs+RHINE_ISR],2
.done:
        mov     ax,[rhine_model_regs+RHINE_ISR]
        test    ax,[rhine_model_regs+RHINE_IMR]
        jz      .leave
        call    pci_msi_irq
        cmp     byte [pci_msi_pending],1
        jne     .fail
.leave:
        app_leave
        ret
.rx_buffer:
        mov     eax,[rhine_model_slot]
        shl     eax,4
        lea     r12,[net_rx_ring+rax]
        xor     edi,edi
        cmp     dword [r12],RHINE_OWN
        jne     .out
        mov     edi,[r12+8]
.out:
        ret
.fail:
        mov     byte [rhine_model_error],1
        jmp     .leave

linked_burst 32, 16, 0, 0, rhine_dma, rhine_tx_pending, rhine_send, rhine_reap, 8, 1514, 1
