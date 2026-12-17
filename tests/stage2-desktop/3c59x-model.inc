; Register windows, EEPROM, Clause 22 and descriptor engine for EtherLink XL.
xl_model_command:
        push    rcx
        movzx   ecx,ax
        shr     ecx,11
        cmp     ecx,1
        je      .window
        test    ecx,ecx
        jnz     .other
        inc     dword [xl_model_resets]
        mov     word [xl_model_status],0
        mov     dword [xl_model_regs+XL_DOWN_LIST],0
        mov     dword [xl_model_regs+XL_UP_LIST],0
        mov     word [xl_model_windows+32+0x0c],0x4010
        mov     word [xl_model_windows],0
        mov     dword [xl_model_rx_slot],0
        mov     byte [xl_model_rx],0
        mov     byte [xl_model_tx],0
if XL_MODEL_VORTEX
        call    vortex_model_reset
end if
        jmp     .out
.window:
        movzx   ecx,al
        and     ecx,7
        shl     ecx,4
        mov     [xl_model_window],ecx
        jmp     .out
.other:
        cmp     ax,0x3002             ; DnStall
        jne     .unstall
        inc     dword [xl_model_stalls]
        cmp     byte [xl_model_drain],0
        je      .out
        mov     dword [xl_model_regs+XL_DOWN_LIST],0
        mov     byte [xl_model_drain],0
        jmp     .out
.unstall:
        cmp     ax,0x3003             ; DnUnStall
        jne     .rest
        inc     dword [xl_model_unstalls]
        jmp     .out
.rest:
if XL_MODEL_VORTEX
        cmp     ax,VORTEX_RX_DISCARD
        jne     .threshold
        call    vortex_model_discard
        jmp     .out
.threshold:
        cmp     ecx,VORTEX_TX_THRESHOLD shr 11
        jne     .tx_reset
        and     ax,0x07ff
        mov     [vortex_model_threshold],ax
        jmp     .out
.tx_reset:
end if
        cmp     ax,XL_TX_RESET or 0x0108
        jne     .rx
        inc     dword [xl_model_collisions]
.rx:
        cmp     ax,XL_RX_ENABLE
        jne     .tx
        mov     byte [xl_model_rx],1
.tx:
        cmp     ax,XL_TX_ENABLE
        jne     .filter
        mov     byte [xl_model_tx],1
.filter:
        cmp     ecx,16
        jne     .ack
        mov     [xl_model_filter],al
.ack:
        cmp     ecx,13
        jne     .out
        and     ax,0x07ff
        not     ax
        and     [xl_model_status],ax
.out:
        pop     rcx
        ret

xl_model_mdio_write:
        push    rcx
        test    al,al
        jz      .released
        test    al,1
        jz      .out
        test    al,4
        jz      .advance
        cmp     byte [xl_model_mdio_data],0
        je      .header
        mov     byte [xl_model_mdio_data],0
        mov     dword [xl_model_mdio_header],0
        mov     byte [xl_model_mdio_pos],0
.header:
        inc     byte [xl_model_mdio_clocks]
        xor     ecx,ecx
        test    al,2
        setnz   cl
        shl     dword [xl_model_mdio_header],1
        or      [xl_model_mdio_header],ecx
        jmp     .out
; Decode the last 32 bits when the MAC releases MDIO. A read command
; leaves the turnaround clocks to the PHY and drives fewer bits.
.released:
        xor     ecx,ecx
        xchg    cl,[xl_model_mdio_clocks]
        test    ecx,ecx
        jz      .out
        test    byte [xl_flags],XL_EXTRA_SYNC
        jz      .normal
        sub     ecx,32
.normal:
        cmp     ecx,47
        je      .out
        cmp     ecx,64
        jne     .bad
        mov     byte [xl_model_mdio_data],1
        mov     ecx,[xl_model_mdio_header]
if XL_MODEL_ANAR
        cmp     byte [xl_model_mdio_writes],0
        jne     .restart
        cmp     ecx,0x5c120000 or XL_MODEL_ANAR ; PHY 24, reg 4, TA 10
        jne     .bad
        mov     [xl_model_phy+8],cx
        inc     byte [xl_model_mdio_writes]
        jmp     .out
.restart:
        cmp     byte [xl_model_mdio_writes],1
        jne     .bad
        cmp     ecx,0x5c021200              ; PHY 24, reg 0, enable + restart
        jne     .bad
        mov     word [xl_model_phy],0x1000
        or      word [xl_model_phy+2],0x24
        inc     byte [xl_model_mdio_writes]
        jmp     .out
end if
.bad:
        mov     byte [xl_model_error],1
        jmp     .out
.advance:
        mov     byte [xl_model_mdio_data],1
        inc     byte [xl_model_mdio_pos]
.out:
        pop     rcx
        ret

xl_model_mdio_read:
        push    rcx
        mov     eax,[xl_model_mdio_header]
        and     eax,0x7fff
        mov     ecx,eax
        and     eax,0x7fe0
        cmp     eax,0x5b00            ; 15-bit READ at internal PHY address 24
        jne     .missing
        and     ecx,31
        movzx   eax,word [xl_model_phy+rcx*2]
        shl     eax,1
        or      eax,0x40001
        movzx   ecx,byte [xl_model_mdio_pos]
        cmp     ecx,19
        jae     .missing
        neg     ecx
        add     ecx,18
        shr     eax,cl
        and     eax,1
        add     eax,eax
        pop     rcx
        ret
.missing:
        mov     eax,2
        pop     rcx
        ret

xl_model_eeprom:
        push    rcx
        movzx   ecx,ax
        sub     ecx,XL_MODEL_EEPROM
        cmp     ecx,16
        ja      .bad
        mov     ax,[xl_model_words+rcx*2]
if XL_MODEL_EISA
        cmp     word [net_iobase],0x3000
        jne     .store
        xor     eax,eax                ; enabled card with an invalid MAC
.store:
end if
        mov     [xl_model_windows+12],ax
        mov     word [xl_model_windows+10],0
        pop     rcx
        ret
.bad:
        mov     word [xl_model_windows+10],0x8000
        pop     rcx
        ret

xl_model_words:
        dw 0,0,0,0,0,0,0,0,0,0,0x0200,0x3412,0x5678,0x8000,0,0,0x20

xl_model_tick:
        app_enter
        cmp     dword [net_driver_kind],NET_CARD_3C59X
        jne     .out
        cmp     byte [xl_model_error],0
        jne     .out
if XL_MODEL_ANAR
        cmp     byte [xl_model_mdio_writes],2
        jne     .fail
end if
        mov     ecx,[xl_pci]
        add     ecx,4
        call    pci_cfg_read
        test    al,4
        jz      .fail
if XL_MODEL_CARD_BUS
        test    al,2
        jz      .fail
        cmp     qword [xl_cb_regs],0
        je      .fail
        cmp     dword [xl_model_acks],0
        je      .fail
        mov     ax,[xl_model_windows+32+0x0c]
        and     ax,0x4010
        cmp     ax,XL_MODEL_POWER
        jne     .fail
    if XL_MODEL_XCVR
        test    word [xl_model_windows],0x0800
        jz      .fail
    end if
    if XL_MODEL_BACKED
        mov     rdx,[xl_cb_regs]
        cmp     dword [rdx+4],0x8000
        jne     .fail
    end if
else
        cmp     qword [xl_cb_regs],0
        jne     .fail
        test    al,2
        jnz     .fail
end if
        cmp     byte [xl_model_rx],1
        jne     .fail
        cmp     byte [xl_model_tx],1
        jne     .fail
        cmp     byte [xl_model_filter],5
        jne     .fail
        cmp     dword [xl_model_windows+32],0x12340002
        jne     .fail
        cmp     word [xl_model_windows+36],0x7856
        jne     .fail
        mov     eax,[xl_model_regs+XL_UP_LIST]
        cmp     eax,[xl_dma]
        jne     .fail
        cmp     byte [xl_model_seeded],0
        jne     .link
        mov     byte [xl_model_seeded],1
        mov     ecx,32
        lea     rsi,[net_rx_ring]
        lea     rdi,[xl_pages]
.ring:
        mov     edx,[rdi]
        test    edx,edx
        jz      .fail
        test    edx,4095
        jnz     .fail
        add     eax,16
        cmp     ecx,1
        cmove   eax,[xl_dma]
        cmp     [rsi],eax
        jne     .fail
        cmp     [rsi+8],edx
        jne     .fail
        cmp     dword [rsi+12],XL_LAST_FRAG or NET_FRAME_CAP
        jne     .fail
        add     rsi,16
        add     rdi,4
        loop    .ring
        call    xl_model_burst
        jc      .fail
        mov     dword [net_rx_ring+4],XL_RX_DONE or XL_RX_ERROR or 60
        mov     dword [net_rx_ring+16+4],XL_RX_DONE or (NET_FRAME_CAP+1)
        mov     dword [xl_model_rx_slot],2
if XL_MODEL_COLLISION
        mov     byte [xl_model_regs+XL_TX_STATUS],0x88
end if
.link:
        mov     rax,[xl_model_link_until]
        test    rax,rax
        jz      .download
        cmp     [irq_tick_count],rax
        jb      .download
        mov     qword [xl_model_link_until],0
        or      word [xl_model_phy+2],4
        mov     word [xl_model_phy+10],0x0021
        or      word [xl_model_windows+64+10],0x0800
.download:
        mov     eax,[xl_model_regs+XL_DOWN_LIST]
        test    eax,eax
        jz      .out
        sub     eax,[xl_dma]
        sub     eax,net_tx_ring-net_rx_ring
        cmp     eax,16*16
        jae     .fail
        test    al,15
        jnz     .fail
        lea     r15,[net_tx_ring+rax]
        cmp     dword [r15],0
        jne     .fail
        cmp     dword [r15+4],0x80000000 or 60
        jne     .fail
        cmp     dword [r15+12],XL_LAST_FRAG or 60
        jne     .fail
        shr     eax,4
        mov     esi,[xl_pages+rax*4]
        add     esi,2048
        cmp     [r15+8],esi
        jne     .fail
        cmp     byte [xl_model_hold],0
        je      .frame
        cmp     dword [xl_model_resets],2
        jb      .out
        mov     byte [xl_model_hold],0
.frame:
if XL_MODEL_COLLISION
        cmp     dword [xl_model_collisions],1
        jne     .fail
end if
if XL_MODEL_CARD_BUS
        cmp     dword [xl_model_echoes],0
        je      .classify
        cmp     dword [xl_model_acks],2 ; initial acknowledge plus a polled event
        jb      .fail
.classify:
end if
        call    nic_model_classify
        test    eax,eax
        js      .fail
        jz      .complete
        mov     r14d,eax
        cmp     eax,1
        je      .reply
        inc     dword [xl_model_echoes]
        cmp     dword [xl_model_echoes],2
        jne     .flap
        mov     byte [xl_model_hold],1
        jmp     .out                  ; watchdog must detach and rebuild the rings
.flap:
        cmp     dword [xl_model_echoes],6
        ja      .after_flap
        test    word [xl_model_windows+48+6],0x20
        jz      .fail
        cmp     dword [xl_model_echoes],6
        jne     .reply
        and     word [xl_model_phy+2],not 4
        and     word [xl_model_windows+64+10],not 0x0800
        mov     rax,[irq_tick_count]
        add     rax,4*IRQ_TICK_HZ
        mov     [xl_model_link_until],rax
        jmp     .reply
.after_flap:
if XL_MODEL_MII
        test    word [xl_model_windows+48+6],0x20
        jnz     .fail
end if
.reply:
        mov     eax,[xl_model_rx_slot]
        mov     edx,eax
        shl     eax,4
        lea     r12,[net_rx_ring+rax]
        cmp     dword [r12+4],0
        jne     .fail
        mov     edi,[r12+8]
        mov     eax,r14d
        call    nic_model_reply
        or      eax,XL_RX_DONE
        mov     [r12+4],eax
        inc     dword [xl_model_rx_slot]
        and     dword [xl_model_rx_slot],31
.complete:
        mov     dword [xl_model_regs+XL_DOWN_LIST],0
        or      word [xl_model_status],0x600
        jmp     .out
.fail:
        mov     byte [xl_model_error],1
.out:
        app_leave
        ret


; Hold the download engine while the first chain grows. Follow real DPD
; links across a wrap. Finally emulate DnListPtr clearing during DnStall.
xl_model_burst:
        app_enter
        mov     r14,[net_tx_packets]
        xor     r12d,r12d
        xor     r13d,r13d
.fill:
        cmp     byte [net_tx_busy],0
        jne     .bad
        call    .send
        cmp     r12d,16
        jb      .fill
        cmp     byte [net_tx_busy],1
        jne     .bad
        call    .send
        dec     r12d
.first:
        call    .download
        jc      .bad
        cmp     r13d,4
        jb      .first
        call    xl_reap
        cmp     dword [xl_tx_pending],12
        jne     .bad
        cmp     byte [net_tx_busy],0
        jne     .bad
.wrap:
        call    .send
        cmp     r12d,20
        jb      .wrap
        cmp     byte [net_tx_busy],1
        jne     .bad
.rest:
        call    .download
        jc      .bad
        cmp     r13d,20
        jb      .rest
        cmp     dword [xl_model_regs+XL_DOWN_LIST],0
        jne     .bad
        call    xl_reap
        cmp     dword [xl_tx_pending],0
        jne     .bad
        call    .send
        mov     byte [xl_model_drain],1
        call    .send
        inc     r13d                  ; one DPD drained before DnStall completed
        call    .download
        jc      .bad
        call    xl_reap
        cmp     dword [xl_tx_pending],0
        jne     .bad
        cmp     dword [xl_model_stalls],20
        jne     .bad
        cmp     dword [xl_model_unstalls],20
        jne     .bad
        add     r14,22
        cmp     [net_tx_packets],r14
        jne     .bad
        app_leave
        clc
        ret
.bad:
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
        call    xl_send
        inc     r12d
        add     rsp,40
        ret
.download:
        mov     eax,r13d
        and     eax,15
        mov     edi,[xl_pages+rax*4]
        add     edi,2048
        shl     eax,4
        lea     rsi,[net_tx_ring+rax]
        add     eax,[xl_dma]
        add     eax,net_tx_ring-net_rx_ring
        cmp     [xl_model_regs+XL_DOWN_LIST],eax
        jne     .fail
        cmp     dword [rsi+4],0x80000000 or 1514
        jne     .fail
        cmp     [rsi+8],edi
        jne     .fail
        cmp     dword [rsi+12],XL_LAST_FRAG or 1514
        jne     .fail
        mov     eax,r13d
        mov     ecx,1514
        repe    scasb
        jne     .fail
        mov     eax,[rsi]
        mov     [xl_model_regs+XL_DOWN_LIST],eax
        inc     r13d
        clc
        ret
.fail:
        stc
        ret
