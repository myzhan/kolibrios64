; Model L1C and ALX registers independently of the driver's consumer indices.
ar_model_load:
        cmp     esi,0x204
        jne     .done
        mov     dword [rdi+0x1488],0x34125678
        mov     dword [rdi+0x148c],0x0200
.done:
        ret

ar_model_mdio:
        push    rcx
        test    eax,1 shl 30
        jnz     .done
        mov     ecx,eax
        shr     ecx,16
        and     ecx,31
        test    eax,1 shl 21
        jnz     .read
        mov     [ar_model_phy+rcx*2],ax
        jmp     .done
.read:
        mov     ax,[ar_model_phy+rcx*2]
        cmp     ecx,0x13
        jne     .done
        mov     word [ar_model_phy+38],0
.done:
        movzx   eax,ax
        mov     [rdi+0x1414],eax
        pop     rcx
        ret

ar_model_reset:
        and     dword [rdi+0x1400],not 1
        mov     word [rdi+0x15e0],0
        mov     word [rdi+0x15f6],0
        inc     dword [ar_model_resets]
        mov     dword [ar_model_tx],0
        mov     dword [ar_model_rx],0
        mov     byte [ar_model_seed],0
        mov     byte [ar_model_stall],0
        ret

ar_model_tick:
        app_enter
        cmp     dword [net_driver_kind],NET_CARD_AR81XX
        jne     .out
        cmp     byte [ar_model_error],0
        jne     .out
        lea     rbp,[ar_model_regs]
        cmp     byte [pci_msi_pending],0
        jne     .bad
        cmp     dword [rbp+0x1600],0
        jne     .bad
        cmp     dword [rbp+0x1604],0x04019600
        jne     .bad
        cmp     word [ar_model_phy+38],0
        jne     .bad
        cmp     byte [ar_model_seed],0
        jne     .link
        mov     byte [ar_model_seed],1
        cmp     word [ar_model_phy+36],0xc80
        jne     .bad
        mov     eax,[rbp+0x1400]
        and     eax,0xc80
        cmp     eax,0xc80
        jne     .bad
        cmp     dword [rbp+0x1408],0x6400c8
        jne     .bad
        cmp     dword [rbp+0x1608],20000
        jne     .bad
        cmp     dword [rbp+0x15c8],42
        jne     .bad
        cmp     dword [rbp+0x15cc],200
        jne     .bad
        cmp     word [ar_model_phy],0x9200
        jne     .bad
if AR_MODEL_MODERN
        cmp     word [ar_model_phy+18],0x200
else
        cmp     word [ar_model_phy+18],0
end if
        jne     .bad
        cmp     word [rbp+0x15e0],127
        jne     .bad
        cmp     dword [rbp+0x1560],128
        jne     .bad
        cmp     dword [rbp+0x1564],1536
        jne     .bad
        cmp     dword [rbp+0x1578],128
        jne     .bad
        cmp     dword [rbp+0x1584],128
        jne     .bad
        call    net_dma_base
        test    eax,eax
        jnz     .bad
        cmp     [rbp+0x1568],edx
        jne     .bad
        lea     eax,[rdx+2048]
        cmp     [rbp+0x1550],eax
        jne     .bad
        lea     eax,[rdx+net_tx_ring-net_rx_ring]
        cmp     [rbp+0x1580],eax
        jne     .bad
        lea     rsi,[net_rx_ring+2048]
        lea     rdi,[net_tx_ring]
        xor     ecx,ecx
.check_pages:
        mov     eax,[alx_pages+rcx*4]
        test    eax,eax
        jz      .bad
        test    eax,0xfff
        jnz     .bad
        cmp     [rsi+rcx*8],rax
        jne     .bad
        add     eax,2048
        cmp     [rdi+8],rax
        jne     .bad
        add     rdi,16
        inc     ecx
        cmp     ecx,128
        jb      .check_pages
        cmp     dword [ar_model_resets],1
        jne     .invalid
        call    ar_model_burst
        jc      .bad
        call    ar_model_rx_burst
        jc      .bad
        ; The next RFD should be slot 32. A mismatch must trigger reset.
        mov     dword [net_rx_ring+32*16],0x110000
        mov     dword [net_rx_ring+32*16+12],0x80000040
        jmp     .out
.invalid:
        mov     dword [net_rx_ring],0x10000
        mov     dword [net_rx_ring+12],0x80200040
        mov     dword [net_rx_ring+16],0x110000
        mov     dword [net_rx_ring+28],0x80000601
        mov     dword [ar_model_rx],2
.link:
        mov     rax,[ar_model_until]
        test    rax,rax
        jz      .tx
        cmp     [irq_tick_count],rax
        jb      .tx
        mov     qword [ar_model_until],0
        mov     word [ar_model_phy+34],0x4800
        or      word [ar_model_phy+2],4
        mov     word [ar_model_phy+38],0x400
        mov     qword [alx_link_due],-1
        or      dword [rbp+0x1600],0x1000
        call    pci_msi_irq
.tx:
        cmp     byte [ar_model_stall],0
        jne     .out
        mov     eax,[ar_model_tx]
        cmp     ax,[rbp+0x15f2]
        je      .out
        shl     eax,4
        lea     r15,[net_tx_ring+rax]
        cmp     dword [r15+4],0x80000000
        jne     .bad
        mov     r13d,[r15]
        mov     rsi,[r15+8]
        call    nic_model_classify
        test    eax,eax
        js      .bad
        jz      .complete
        cmp     r13d,60
        jne     .bad
        mov     r14d,eax
        cmp     eax,1
        je      .reply
        inc     dword [ar_model_echoes]
        cmp     dword [ar_model_echoes],2
        je      .stall
        jb      .reply
        cmp     dword [ar_model_resets],3
        jb      .bad
        cmp     dword [ar_model_echoes],6
        jb      .reply
        ja      .reconnected
        and     word [ar_model_phy+2],not 4
        mov     word [ar_model_phy+38],0x800
        mov     qword [alx_link_due],-1
        or      dword [rbp+0x1600],0x1000
        mov     rax,[irq_tick_count]
        add     rax,250
        mov     [ar_model_until],rax
        jmp     .reply
.reconnected:
        test    byte [rbp+0x1480],0x20
        jnz     .bad
.reply:
        mov     eax,[ar_model_rx]
        mov     edx,eax
        shl     edx,4
        lea     r12,[net_rx_ring+rdx]
        cmp     dword [r12+12],0
        jne     .bad
        shl     edx,16
        or      edx,0x10000
        mov     [r12],edx
        mov     rdi,[net_rx_ring+2048+rax*8]
        mov     eax,r14d
        call    nic_model_reply
        add     eax,4
        or      eax,0x80000000
        mov     [r12+12],eax
        inc     dword [ar_model_rx]
        and     dword [ar_model_rx],127
.complete:
        inc     dword [ar_model_tx]
        and     dword [ar_model_tx],127
        mov     eax,[ar_model_tx]
        mov     [rbp+0x15f6],ax
        or      dword [rbp+0x1600],0x18000
        call    pci_msi_irq
        cmp     byte [pci_msi_pending],1
        jne     .bad
.out:
        app_leave
        ret
.stall:
        mov     byte [ar_model_stall],1
        jmp     .out
.bad:
        mov     byte [ar_model_error],1
        jmp     .out


; Hold CIDX while filling 127 slots, then complete 33 and force PIDX
; to wrap. A stale or corrupt consumer must not release active descriptors.
ar_model_burst:
        app_enter
        mov     r14,[net_tx_packets]
        xor     r12d,r12d
        xor     r13d,r13d
        call    .send
        mov     word [rbp+0x15f6],2
        call    alx_reap
        cmp     dword [alx_tx_clean],0
        jne     .fail
        mov     word [rbp+0x15f6],0
.fill:
        cmp     byte [net_tx_busy],0
        jne     .fail
        call    .send
        cmp     r12d,127
        jb      .fill
        cmp     byte [net_tx_busy],1
        jne     .fail
        call    .send
        dec     r12d
        cmp     word [rbp+0x15f2],127
        jne     .fail
        mov     word [rbp+0x15f6],0xffff
        call    alx_reap
        cmp     byte [net_tx_busy],1
        jne     .fail
.first:
        call    .check
        jc      .fail
        cmp     r13d,33
        jb      .first
        mov     word [rbp+0x15f6],33
        call    alx_reap
        cmp     byte [net_tx_busy],0
        jne     .fail
        add     r14,33
        cmp     [net_tx_packets],r14
        jne     .fail
.wrap:
        call    .send
        cmp     r12d,160
        jb      .wrap
        cmp     word [rbp+0x15f2],32
        jne     .fail
        cmp     byte [net_tx_busy],1
        jne     .fail
.rest:
        call    .check
        jc      .fail
        cmp     r13d,160
        jb      .rest
        mov     word [rbp+0x15f6],32
        call    alx_reap
        add     r14,127
        cmp     [net_tx_packets],r14
        jne     .fail
        cmp     byte [net_tx_busy],0
        jne     .fail
        mov     dword [ar_model_tx],32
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
        call    alx_send
        inc     r12d
        add     rsp,40
        ret
.check:
        mov     eax,r13d
        and     eax,127
        shl     eax,4
        lea     rdx,[net_tx_ring+rax]
        cmp     dword [rdx],1514
        jne     .bad
        cmp     dword [rdx+4],0x80000000
        jne     .bad
        mov     rdi,[rdx+8]
        mov     eax,r13d
        mov     ecx,1514
        repe    scasb
        jne     .bad
        inc     r13d
        clc
        ret
.bad:
        stc
        ret


; Supply 127 pending frames, then cross the ring boundary with 33 more.
; The second batch starts at slot 127, which was initially held in reserve.
ar_model_rx_burst:
        app_enter
        mov     byte [ar_model_inject],1
        xor     r12d,r12d
        mov     r13d,127
.fill:
        mov     eax,r12d
        and     eax,127
        mov     rdi,[net_rx_ring+2048+rax*8]
        shl     eax,4
        lea     rdx,[net_rx_ring+rax]
        cmp     dword [rdx+12],0
        jne     .bad
        shl     eax,16
        or      eax,0x10000
        mov     [rdx],eax
        mov     eax,r12d
        mov     ecx,1514
        rep     stosb
        mov     dword [rdi],0x12345678   ; trailing Ethernet FCS
        mov     dword [rdx+12],0x80000000 or 1518
        inc     r12d
        cmp     r12d,r13d
        jb      .fill
        call    alx_pump
        cmp     [ar_model_count],r12d
        jne     .bad
        cmp     r12d,127
        jne     .wrap
        cmp     word [rbp+0x15e0],126
        jne     .bad
        cmp     dword [ar_model_published],1
        jne     .bad
        mov     r13d,160
        jmp     .fill
.wrap:
        cmp     word [rbp+0x15e0],31
        jne     .bad
        cmp     dword [ar_model_published],2
        jne     .bad
        mov     byte [ar_model_inject],0
        app_leave
        clc
        ret
.bad:
        app_leave
        stc
        ret

; Check what the native driver passes to the stack, then deliver the frame.
ar_model_receive:
        cmp     byte [ar_model_inject],0
        je      net_receive
        cmp     ecx,1514
        jne     .bad
        mov     eax,[ar_model_count]
        mov     rdi,rsi
        repe    scasb
        jne     .bad
        cmp     dword [rdi],0x12345678
        jne     .bad
        inc     dword [ar_model_count]
        mov     ecx,1514
        jmp     net_receive
.bad:
        mov     byte [ar_model_error],1
        ret
