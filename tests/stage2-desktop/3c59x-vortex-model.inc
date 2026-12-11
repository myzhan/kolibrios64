; Emulated FIFO behavior for testing the native Vortex driver in QEMU.
VORTEX_MODEL_SPACE = 2048

vortex_model_reset:
        mov     word [xl_model_regs+VORTEX_RX_STATUS],0
        mov     word [xl_model_regs+VORTEX_TX_SPACE],VORTEX_MODEL_SPACE
        mov     byte [vortex_model_tx_queued],0
        mov     byte [vortex_model_rx_copied],0
        ret

vortex_model_discard:
        push    rax
        mov     ax,[xl_model_regs+VORTEX_RX_STATUS]
        test    ax,ax
        jle     .bad
        test    ax,XL_RX_ERROR
        jnz     .error_frame
        cmp     ax,NET_FRAME_CAP
        ja      .oversized
        cmp     byte [vortex_model_rx_copied],1
        jne     .bad
        mov     byte [vortex_model_rx_copied],0
        jmp     .pop
.error_frame:
        cmp     byte [vortex_model_rx_copied],0
        jne     .bad
        mov     word [xl_model_regs+VORTEX_RX_STATUS],NET_FRAME_CAP+1
        inc     byte [vortex_model_rx_state]
        jmp     .out
.oversized:
        cmp     byte [vortex_model_rx_copied],0
        jne     .bad
        inc     byte [vortex_model_rx_state]
.pop:
        mov     word [xl_model_regs+VORTEX_RX_STATUS],0
        jmp     .out
.bad:
        mov     byte [xl_model_error],1
.out:
        pop     rax
        ret

; The length DWORD was written immediately before the repeated port output.
vortex_model_output:
        push    rdi
        mov     eax,[xl_model_regs+VORTEX_FIFO]
        cmp     eax,60
        jb      .bad
        cmp     eax,NET_FRAME_CAP
        ja      .bad
        lea     eax,[rax+3]
        shr     eax,2
        cmp     eax,ecx
        jne     .bad
        cmp     byte [vortex_model_tx_queued],0
        jne     .bad
        lea     eax,[rcx*4+4]
        cmp     [xl_model_regs+VORTEX_TX_SPACE],ax
        jb      .bad
        sub     [xl_model_regs+VORTEX_TX_SPACE],ax
        lea     rdi,[vortex_model_tx_data]
        rep     movsd
        mov     byte [vortex_model_tx_queued],1
        pop     rdi
        ret
.bad:
        mov     byte [xl_model_error],1
        pop     rdi
        ret

vortex_model_input:
        push    rsi
        movzx   eax,word [xl_model_regs+VORTEX_RX_STATUS]
        cmp     eax,ETH_HEADER
        jb      .bad
        cmp     eax,NET_FRAME_CAP
        ja      .bad
        add     eax,3
        shr     eax,2
        cmp     eax,ecx
        jne     .bad
        lea     rsi,[vortex_model_rx_data]
        rep     movsd
        mov     byte [vortex_model_rx_copied],1
        pop     rsi
        ret
.bad:
        mov     byte [xl_model_error],1
        pop     rsi
        ret

vortex_model_tick:
        app_enter
        cmp     dword [net_driver_kind],NET_CARD_3C59X_VORTEX
        jne     .out
        cmp     byte [xl_model_error],0
        jne     .out
if XL_MODEL_EISA
        cmp     word [net_iobase],0x4000
        jne     .fail
        cmp     dword [xl_pci],0
        jne     .fail
        cmp     byte [vortex_model_latency],0
        jne     .fail
        cmp     dword [xl_model_resets],2 ; broken slot then the working slot
        jb      .fail
else
        mov     ecx,[xl_pci]
        add     ecx,4
        call    pci_cfg_read
        and     al,7
        cmp     al,1                  ; port I/O only on these MACs
        jne     .fail
        mov     ecx,[xl_pci]
        add     ecx,0x0c
        call    pci_cfg_read
        cmp     ah,248
        jae     .latency
        ; The QEMU test device can leave its latency timer read-only.
        cmp     byte [vortex_model_latency],248
        jb      .fail
.latency:
end if
        cmp     byte [xl_model_rx],1
        jne     .fail
        cmp     byte [xl_model_tx],1
        jne     .fail
        cmp     byte [xl_model_filter],5
        jne     .fail
        cmp     dword [xl_model_windows+32],0x12340002
        jne     .fail
        cmp     word [vortex_model_threshold],NET_FRAME_CAP shr 2
        jne     .fail
        cmp     dword [xl_model_regs+XL_DOWN_LIST],0
        jne     .fail
        cmp     dword [xl_model_regs+XL_UP_LIST],0
        jne     .fail
        cmp     byte [vortex_model_rx_state],0
        jne     .incomplete
        mov     byte [vortex_model_rx_state],1
        mov     word [xl_model_regs+VORTEX_RX_STATUS],0x8000 or 42
        mov     word [xl_model_regs+VORTEX_TX_SPACE],32
        jmp     .link
.incomplete:
        cmp     byte [vortex_model_rx_state],1
        jne     .check_pending
        cmp     word [xl_model_regs+VORTEX_RX_STATUS],0x8000 or 42
        jne     .fail
        cmp     byte [vortex_model_rx_copied],0
        jne     .fail
        mov     byte [vortex_model_rx_state],2
        mov     word [xl_model_regs+VORTEX_RX_STATUS],XL_RX_ERROR or 60
.check_pending:
        cmp     word [xl_model_regs+VORTEX_TX_SPACE],32
        jne     .link
        cmp     dword [vortex_tx_pending],0
        je      .link
        cmp     byte [net_tx_busy],1
        jne     .fail
        mov     byte [vortex_model_backpressure],1
        mov     word [xl_model_regs+VORTEX_TX_SPACE],VORTEX_MODEL_SPACE
.link:
        mov     rax,[xl_model_link_until]
        test    rax,rax
        jz      .tx
        cmp     [irq_tick_count],rax
        jb      .tx
        mov     qword [xl_model_link_until],0
        or      word [xl_model_phy+2],4
        mov     word [xl_model_phy+10],0x0021
        or      word [xl_model_windows+64+10],0x0800
.tx:
        cmp     byte [vortex_model_tx_queued],0
        je      .out
        cmp     byte [vortex_model_backpressure],1
        jne     .fail
        cmp     byte [vortex_model_rx_state],4
        jne     .fail
        cmp     byte [xl_model_hold],0
        je      .frame
        cmp     dword [xl_model_resets],2+XL_MODEL_EISA
        jb      .out
        mov     byte [xl_model_hold],0
.frame:
        lea     rsi,[vortex_model_tx_data]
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
        jmp     .out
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
        cmp     word [xl_model_regs+VORTEX_RX_STATUS],0
        jne     .fail
        lea     rdi,[vortex_model_rx_data]
        mov     eax,r14d
        call    nic_model_reply
        mov     [xl_model_regs+VORTEX_RX_STATUS],ax
.complete:
        mov     byte [vortex_model_tx_queued],0
        mov     word [xl_model_regs+VORTEX_TX_SPACE],VORTEX_MODEL_SPACE
        jmp     .out
.fail:
        mov     byte [xl_model_error],1
.out:
        app_leave
        ret
