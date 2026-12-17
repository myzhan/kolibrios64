; Model the NVENET management bus and descriptor engine independently of
; the driver's ring pointers. PCI decoding, mapping and DMA layout are real.
nv_model_mdio:
        push    rcx
        push    rdx
        mov     dword [r10+0x180],0
        mov     ecx,eax
        and     ecx,31
        mov     edx,eax
        and     edx,0x3e0
        cmp     edx,3 shl 5
        jne     .absent
        test    eax,0x400
        jnz     .write
        movzx   edx,word [nv_model_phy+rcx*2]
        mov     [r10+0x194],edx
        jmp     .done
.write:
        mov     edx,[r10+0x194]
        test    ecx,ecx
        jnz     .save
        and     edx,not 0x8000
.save:
        mov     word [nv_model_phy+rcx*2],dx
        jmp     .done
.absent:
        mov     dword [r10+0x180],1
.done:
        pop     rdx
        pop     rcx
        ret

nv_model_reset:
        cmp     dword [rdi+4],0
        je      .masked
        mov     byte [nv_model_error],1
.masked:
        inc     dword [nv_model_resets]
        mov     dword [nv_model_tx],0
        mov     dword [nv_model_rx],0
        mov     byte [nv_model_seed],0
        ret

nv_model_tick:
        app_enter
        cmp     dword [net_driver_kind],NET_CARD_FORCEDETH
        jne     .out
        cmp     byte [nv_model_error],0
        jne     .out
        lea     rbp,[nv_model_regs]
if NV_MODEL_IRQ
        cmp     dword [rbp+4],0x19f
        jne     .bad
        cmp     byte [pci_msi_pending],0
        jne     .bad
        test    dword [rbp],0x19f
        jnz     .bad
else
        cmp     dword [rbp+4],0
        jne     .bad
end if
        cmp     byte [nv_model_seed],0
        jne     .link
        mov     byte [nv_model_seed],1
        ; One LinkSpeed commit per reset, even if negotiation is unchanged.
        ; Additional steady-state polls must leave the MAC untouched.
        call    nvnet_media
        mov     eax,[nv_model_resets]
        cmp     [nv_model_changes],eax
        jne     .bad
        cmp     dword [rbp+0x108],0x000f0003
        jne     .bad
        cmp     dword [rbp+0xa8],0x12340002
        jne     .bad
        cmp     dword [rbp+0xac],0x7856
        jne     .bad
        cmp     dword [rbp+0x84],1
        jne     .bad
        cmp     dword [rbp+0x94],1
        jne     .bad
        cmp     dword [rbp+0x188],0x03140000
        jne     .bad
        cmp     word [nv_model_phy],0x1200
        jne     .bad
if NV_MODEL_V2
        cmp     dword [rbp+0x600],NV_MODEL_POWER
        jne     .bad
end if
if NV_MODEL_GIGABIT
        cmp     word [nv_model_phy+18],0x200
        jne     .bad
        cmp     word [nv_model_phy+46],0x1200
        jne     .bad
        cmp     word [nv_model_phy+56],4
        jne     .bad
        cmp     word [nv_model_phy+44],0x2000
        jne     .bad
        cmp     dword [rbp+0x110],0x10032
else
        cmp     word [nv_model_phy+18],0
        jne     .bad
        cmp     dword [rbp+0x110],0x10064
end if
        jne     .bad
        call    net_dma_base
        test    eax,eax
        jnz     .bad
        cmp     [rbp+0x104],edx
        jne     .bad
        lea     eax,[rdx+net_tx_ring-net_rx_ring]
        cmp     [rbp+0x100],eax
        jne     .bad
        add     eax,256
        lea     rsi,[net_tx_ring]
        mov     ecx,4
.tx_check:
        cmp     [rsi],eax
        jne     .bad
        add     eax,1536
        add     rsi,8
        loop    .tx_check
        add     edx,net_rx_frames-net_rx_ring
        lea     rsi,[net_rx_ring]
        mov     ecx,16
.rx_check:
        cmp     [rsi],edx
        jne     .bad
        cmp     dword [rsi+4],0x80000600
        jne     .bad
        add     edx,1536
        add     rsi,8
        loop    .rx_check
        cmp     dword [nv_model_resets],1
        jne     .invalid_rx
        mov     r14,[net_tx_packets]
        call    nic_linked_burst
        jc      .bad
        add     r14,6
        cmp     [net_tx_packets],r14
        jne     .bad
        ; Drop one frame and finish the next. Both must be reclaimed,
        ; but only the second should be reflected in the TX counter.
        mov     ecx,60
        call    nvnet_send
        mov     ecx,60
        call    nvnet_send
        cmp     dword [net_tx_ring+20],NV_MODEL_TX_FLAGS or 59
        jne     .bad
        cmp     dword [net_tx_ring+28],NV_MODEL_TX_FLAGS or 59
        jne     .bad
        mov     dword [net_tx_ring+20],0x40000000
        mov     dword [net_tx_ring+28],0
        call    nvnet_reap
        inc     r14
        cmp     [net_tx_packets],r14
        jne     .bad
        cmp     dword [nvnet_tx_pending],0
        jne     .bad
        and     byte [rbp+0x144],0xfe
.invalid_rx:
        mov     dword [net_rx_ring+4],NV_MODEL_VALID or 0x40000040
        mov     dword [net_rx_ring+12],NV_MODEL_VALID or 1537
        mov     dword [net_rx_ring+20],64
        mov     dword [nv_model_rx],3
.link:
        mov     rax,[nv_model_until]
        test    rax,rax
        jz      .tx
        cmp     [irq_tick_count],rax
        jb      .tx
        cmp     byte [net_carrier_down],1
        jne     .bad
        cmp     dword [rbp+0x110],0x103e8
        jne     .bad
        cmp     dword [rbp+0x80],0x3b0f3e
        jne     .bad
        mov     eax,[rbp+0xc0]
        and     eax,0x103
        cmp     eax,0x100
        jne     .bad
if NV_MODEL_GIGABIT
        mov     eax,[rbp+0x9c]
        and     eax,0x3ff00
        cmp     eax,0x7400
        jne     .bad
end if
        mov     qword [nv_model_until],0
        mov     word [nv_model_phy+20],0
        mov     word [nv_model_phy+10],0x81
        or      word [nv_model_phy+2],4
.tx:
        test    byte [rbp+0x144],1
        jz      .out
        and     byte [rbp+0x144],0xfe
        mov     eax,[nv_model_tx]
        lea     r15,[net_tx_ring+rax*8]
        mov     eax,[r15+4]
        mov     r13d,eax
        and     r13d,0x3fff
        inc     r13d
        and     eax,not 0x3fff
        cmp     eax,NV_MODEL_TX_FLAGS
        jne     .bad
        mov     esi,[r15]
        sub     esi,[nvnet_dma]
        lea     rsi,[net_rx_ring+rsi]
        call    nic_model_classify
        test    eax,eax
        js      .bad
        jz      .complete
        cmp     r13d,60
        jne     .bad
        mov     r14d,eax
        cmp     eax,1
        je      .reply
        inc     dword [nv_model_echoes]
        cmp     dword [nv_model_echoes],2
        je      .out                    ; simulate a wedged TX engine
        jb      .reply
        cmp     dword [nv_model_resets],2
        jb      .bad
        cmp     dword [nv_model_echoes],6
        jb      .reply
        ja      .reconnected
        and     word [nv_model_phy+2],not 4
        mov     rax,[irq_tick_count]
        add     rax,250
        mov     [nv_model_until],rax
        jmp     .reply
.reconnected:
        mov     eax,[nv_model_resets]
        add     eax,2                   ; down to 10 half, then 100 half
        cmp     [nv_model_changes],eax
        jne     .bad
if NV_MODEL_GIGABIT
        mov     eax,[rbp+0x9c]
        and     eax,0x3ff00
        cmp     eax,0x2d00
        jne     .bad
end if
        cmp     dword [rbp+0x110],0x10064
        jne     .bad
        test    byte [rbp+0x80],2
        jz      .bad
.reply:
        mov     eax,[nv_model_rx]
        lea     r12,[net_rx_ring+rax*8]
        cmp     dword [r12+4],0x80000600
        jne     .bad
        imul    eax,eax,1536
        lea     rdi,[net_rx_frames+rax]
        mov     eax,r14d
        call    nic_model_reply
        or      eax,NV_MODEL_VALID
        mov     [r12+4],eax
        inc     dword [nv_model_rx]
        and     dword [nv_model_rx],15
.complete:
        mov     dword [r15+4],0
        inc     dword [nv_model_tx]
        and     dword [nv_model_tx],3
if NV_MODEL_IRQ
        or      dword [rbp],0x12       ; RX plus TX_OK
        call    pci_msi_irq
        cmp     byte [pci_msi_pending],1
        jne     .bad
end if
.out:
        app_leave
        ret
.bad:
        mov     byte [nv_model_error],1
        jmp     .out

; nForce stores the DMA pointer in word zero and encodes length minus one.
linked_burst 4, 8, 4, 0, nvnet_dma, nvnet_tx_pending, nvnet_send, nvnet_reap, 0, 1513
