; Myson MTD800, MTD803 and MTD891, adapted from drivers/ethernet/mtd80x.asm.
MTD800_PCI_ID = 0x08001516
MTD803_PCI_ID = 0x08031516
MTD891_PCI_ID = 0x08911516
MTD_TX_COUNT  = 6
MTD_TX_BUFFER = net_tx_ring + 256
if 256 + MTD_TX_COUNT * NET_FRAME_CAP > NET_Q_PAGES * 4096
        err 'MTD transmit buffers exceed DMA area'
end if
MTD_TIMEOUT   = 2 * IRQ_TICK_HZ

MTD_MAC        = 0x00
MTD_CONFIG     = 0x18
MTD_BUS        = 0x1c
MTD_TX_POLL    = 0x20
MTD_RX_POLL    = 0x24
MTD_TX_BASE    = 0x2c
MTD_RX_BASE    = 0x30
MTD_ISR        = 0x34
MTD_IMR        = 0x38
MTD_MANAGEMENT = 0x40
MTD_BMCRSR     = 0x4c

MTD_ENGINES    = 0x00040001
MTD_STOPPED    = 0x04008000
MTD_ENHANCED   = 0x02000000
MTD_DUPLEX     = 0x00100000
MTD_SPEED_10   = 0x00080000
MTD_SPEED_1000 = 0x00010000
MTD_BASE_MODE  = 0x00e00a40             ; TX store and forward, RX burst, broadcast
MTD_LINK_EVENT = 0x0000c000
MTD_DMA_ERROR  = 0x00002400            ; fatal PCI error or TX underrun
MTD_RX_STALL   = 0x00000220
MTD_OWN        = 0x80000000
MTD_RX_WHOLE   = 0x00000c00
MTD_RX_ERRORS  = 0x000000fc
MTD_TX_ERRORS  = 0x00007d00
MTD_TX_FLAGS   = 0xbc000000            ; interrupt status, first, last, CRC, padding
MTD_TX_ENHANCE = 0x42000000            ; early TX interrupt and late retry

macro mtd_read offset
        nic_port offset
        in      eax,dx
end macro

macro mtd_write offset
        nic_port offset
        out     dx,eax
end macro

; mtd80x.asm FBE | TUNF | CNTOVF | RBU | TI | RI, plus the
; receive-overflow and link-change causes handled in mtd_pump.
MTD_IRQ_EVENTS = MTD_DMA_ERROR or MTD_RX_STALL or MTD_LINK_EVENT or 0x4c
mtd_irq_masked:
        mtd_read MTD_IMR
        test    eax,eax
        ret

mtd_irq_enable:
        mov     eax,MTD_IRQ_EVENTS
        mtd_write MTD_IMR
        mtd_read MTD_IMR
        cmp     eax,MTD_IRQ_EVENTS
        ret

mtd_irq_disable:
        xor     eax,eax
        mtd_write MTD_IMR
        ret

mtd_irq_ack:
        mtd_read MTD_ISR
        cmp     eax,-1
        je      .out
        and     eax,MTD_IRQ_EVENTS
        jz      .out
        mov     [mtd_causes],eax
        mtd_write MTD_ISR
.out:
        ret

mtd_init:
        app_enter
        mov     [mtd_pci],ebx
        mov     ecx,ebx
        call    pci_cfg_read
        shr     eax,16
        mov     [mtd_model],ax
        mtd_read MTD_MAC
        mov     [net_mac],eax
        mtd_read MTD_MAC+4
        mov     [net_mac+4],ax
        test    byte [net_mac],1
        jnz     .fail
        or      ax,[net_mac]
        or      ax,[net_mac+2]
        jz      .fail
        call    net_dma_base
        test    eax,eax
        jnz     .fail
        lea     rax,[rdx+net_rx_frames-net_rx_ring+NET_RX_COUNT*NET_FRAME_CAP-1]
        shr     rax,32
        jnz     .fail
        mov     [mtd_dma],edx
        call    mtd_reset
        test    eax,eax
        jz      .fail
        cmp     word [mtd_model],MTD803_PCI_ID shr 16
        je      .start
        ; Address zero is legal, but try the usual addresses first.
        mov     ebx,1
.phy:
        mov     [mtd_phy],bl
        mov     al,1
        call    mtd_mdio_read
        cmp     eax,0xffff
        jae     .next_phy
        test    eax,eax
        jnz     .start
.next_phy:
        inc     ebx
        and     ebx,31
        cmp     ebx,1
        jne     .phy
        jmp     .fail
.start:
        mov     byte [net_carrier_down],1
        mov     byte [mtd_dead],0
        call    mtd_configure
        call    mtd_media
        test    eax,eax
        jnz     .out
        call    mtd_reset
.fail:
        xor     eax,eax
.out:
        app_leave
        ret

; Disable bus mastering before touching descriptors formerly owned by DMA.
mtd_reset:
        sub     rsp,40
        mov     ecx,[mtd_pci]
        add     ecx,4
        call    pci_cfg_read
        movzx   edx,ax
        and     edx,not 4
        call    pci_cfg_write
        call    pci_cfg_read
        test    al,4
        jnz     .fail
        call    mtd_irq_disable
        mov     dword [mtd_causes],0
        mtd_write MTD_CONFIG
        mov     eax,1
        mtd_write MTD_BUS
        mov     ecx,50
.settle:
        mtd_read MTD_BUS
        loop    .settle
        mov     ecx,2048
.wait:
        mtd_read MTD_CONFIG
        and     eax,MTD_STOPPED or MTD_ENGINES
        cmp     eax,MTD_STOPPED
        je      .ready
        pause
        loop    .wait
.fail:
        xor     eax,eax
        jmp     .out
.ready:
        mov     eax,1
.out:
        add     rsp,40
        ret

mtd_configure:
        app_enter
        mov     eax,[net_mac]
        mtd_write MTD_MAC
        movzx   eax,word [net_mac+4]
        mtd_write MTD_MAC+4
        mov     eax,0x10
        mov     ebx,MTD_BASE_MODE
        cmp     word [mtd_model],MTD891_PCI_ID shr 16
        jne     .bus
        or      eax,0x200
        or      ebx,MTD_ENHANCED
.bus:
        mtd_write MTD_BUS
        mtd_read MTD_ISR
        mtd_write MTD_ISR
        cld
        xor     eax,eax
        lea     rdi,[net_rx_ring]
        mov     ecx,NET_RX_COUNT*4
        rep     stosq
        lea     rdi,[net_tx_ring]
        mov     ecx,MTD_TX_COUNT*4
        rep     stosq
        mov     ebp,[mtd_dma]
        lea     rdi,[net_rx_ring]
        lea     eax,[rbp+net_rx_frames-net_rx_ring]
        lea     edx,[rbp+32]
        mov     ecx,NET_RX_COUNT
.rx:
        mov     dword [rdi],MTD_OWN
        mov     dword [rdi+4],NET_FRAME_CAP
        mov     [rdi+8],eax
        mov     [rdi+12],edx
        add     eax,NET_FRAME_CAP
        add     edx,32
        add     rdi,32
        loop    .rx
        mov     [rdi-20],ebp
        mov     eax,ebp
        mtd_write MTD_RX_BASE

        lea     r8d,[rbp+net_tx_ring-net_rx_ring]
        lea     rdi,[net_tx_ring]
        lea     eax,[rbp+MTD_TX_BUFFER-net_rx_ring]
        lea     edx,[r8+32]
        mov     ecx,MTD_TX_COUNT
.tx:
        mov     [rdi+8],eax
        mov     [rdi+12],edx
        add     eax,NET_FRAME_CAP
        add     edx,32
        add     rdi,32
        loop    .tx
        mov     [rdi-20],r8d
        mov     eax,r8d
        mtd_write MTD_TX_BASE
        mov     dword [mtd_rx_slot],0
        mov     dword [mtd_tx_slot],0
        mov     dword [mtd_tx_last],0
        mov     dword [mtd_tx_pending],0
        mov     byte [net_tx_busy],0

        mov     ecx,[mtd_pci]
        add     ecx,4
        call    pci_cfg_read
        movzx   edx,ax
        or      edx,4
        call    pci_cfg_write
        sfence
        or      ebx,MTD_ENGINES
        mov     [mtd_command],ebx
        mov     eax,ebx
        mtd_write MTD_CONFIG
        xor     eax,eax
        mtd_write MTD_RX_POLL
        app_leave
        ret

; AL = Clause 22 register. Return EAX = unsigned word or -1 (no response).
mtd_mdio_read:
        app_enter
        movzx   ebx,al
        shl     ebx,2
        movzx   eax,byte [mtd_phy]
        shl     eax,7
        or      ebx,eax
        or      ebx,0x6000
        mtd_read MTD_MANAGEMENT
        and     eax,not 15
        mov     r12d,eax
        mov     r13d,32
.preamble:
        mov     r8d,12
        call    mtd_mdio_clock
        dec     r13d
        jnz     .preamble
        mov     r13d,14
.header:
        shl     bx,1
        mov     r8d,8
        jnc     .clock
        or      r8d,4
.clock:
        call    mtd_mdio_clock
        dec     r13d
        jnz     .header
        xor     r8d,r8d
        call    mtd_mdio_clock         ; release the bus at the first turnaround bit
        call    mtd_mdio_clock
        mov     ebx,-1
        test    eax,2                  ; PHY must drive the second turnaround bit low
        jnz     .idle
        xor     ebx,ebx
        mov     r13d,16
.data:
        call    mtd_mdio_clock
        shr     eax,2
        adc     ebx,ebx
        dec     r13d
        jnz     .data
.idle:
        mov     eax,r12d
        mtd_write MTD_MANAGEMENT
        mov     eax,ebx
        app_leave
        ret

; Drive R8D management bits and return the MDI sample just before rising MDC.
; Each half cycle includes port reads for PCI ordering and MDC spacing.
mtd_mdio_clock:
        mov     eax,r12d
        or      eax,r8d
        mtd_write MTD_MANAGEMENT
        mtd_read MTD_MANAGEMENT
        mtd_read MTD_MANAGEMENT
        mtd_read MTD_MANAGEMENT
        mov     r9d,eax
        mov     eax,r12d
        or      eax,r8d
        or      eax,1
        mtd_write MTD_MANAGEMENT
        mtd_read MTD_MANAGEMENT
        mtd_read MTD_MANAGEMENT
        mtd_read MTD_MANAGEMENT
        mov     eax,r9d
        ret

; EAX = 1 for a usable sample or idle link, 0 if the MAC could not stop.
mtd_media:
        sub     rsp,40
        mov     rax,[irq_tick_count]
        add     rax,IRQ_TICK_HZ
        mov     [mtd_next_media],rax
        cmp     word [mtd_model],MTD803_PCI_ID shr 16
        jne     .external
        mtd_read MTD_BMCRSR
        mtd_read MTD_BMCRSR
        test    eax,0x00040000
        jz      .down
        jmp     .up                    ; integrated PHY drives the MAC's media mode
.external:
        xor     edx,edx
        cmp     word [mtd_model],MTD891_PCI_ID shr 16
        sete    dl
        lea     rcx,[mtd_mdio_read]
        call    net_mii_media_caps
        test    eax,eax
        jz      .down
        mov     ecx,[mtd_command]
        and     ecx,not (MTD_DUPLEX or MTD_SPEED_10 or MTD_SPEED_1000)
        cmp     eax,2
        jne     .speed
        or      ecx,MTD_DUPLEX
.speed:
        cmp     edx,1000
        jne     .speed_10
        or      ecx,MTD_SPEED_1000
.speed_10:
        cmp     edx,10
        jne     .update
        or      ecx,MTD_SPEED_10
.update:
        cmp     ecx,[mtd_command]
        je      .up
        ; Finish the current DMA operation before changing MAC clock/duplex.
        mov     eax,[mtd_command]
        and     eax,not MTD_ENGINES
        mtd_write MTD_CONFIG
        mov     r8d,2048
.wait:
        mtd_read MTD_CONFIG
        and     eax,MTD_STOPPED
        cmp     eax,MTD_STOPPED
        je      .resume
        pause
        dec     r8d
        jnz     .wait
        xor     eax,eax
        jmp     .out
.resume:
        mov     [mtd_command],ecx
        mov     eax,ecx
        mtd_write MTD_CONFIG
        xor     eax,eax
        mtd_write MTD_RX_POLL
        mtd_write MTD_TX_POLL
.up:
        xor     ecx,ecx
        jmp     .carrier
.down:
        mov     ecx,1
.carrier:
        call    net_set_carrier
        mov     eax,1
.out:
        add     rsp,40
        ret

mtd_send:
        cmp     byte [net_carrier_down],0
        jne     .out
        cmp     byte [net_tx_busy],0
        jne     .out
        app_enter
        mov     eax,[mtd_tx_slot]
        imul    edi,eax,NET_FRAME_CAP
        lea     rdi,[MTD_TX_BUFFER+rdi]
        shl     eax,5
        lea     r8,[net_tx_ring+rax]
        test    dword [r8+0],MTD_OWN
        jnz     .owned
        mov     eax,ecx
        shl     eax,11
        or      eax,ecx
        or      eax,MTD_TX_FLAGS
        cmp     word [mtd_model],MTD891_PCI_ID shr 16
        jne     .control
        or      eax,MTD_TX_ENHANCE
.control:
        mov     [r8+4],eax
        lea     rsi,[net_tx_frame]
        cld
        rep     movsb
        sfence
        mov     dword [r8],MTD_OWN
        sfence
        nic_tx_submit mtd_tx_slot, mtd_tx_pending, MTD_TX_COUNT, mtd_tx_due, MTD_TIMEOUT
        xor     eax,eax
        mtd_write MTD_TX_POLL
.owned:
        app_leave
.out:
        ret

mtd_reap:
        cmp     dword [mtd_tx_pending],0
        je      .out
        mtd_read MTD_ISR
        test    eax,MTD_DMA_ERROR
        jnz     .out
.next:
        mov     ecx,[mtd_tx_last]
        shl     ecx,5
        mov     eax,[net_tx_ring+rcx]
        test    eax,MTD_OWN
        jnz     .out
        lfence
        cmp     word [mtd_model],MTD891_PCI_ID shr 16
        je      .count                ; enhanced mode reports errors in the MAC
        test    eax,MTD_TX_ERRORS
        jnz     .advance
.count:
        inc     qword [net_tx_packets]
.advance:
        nic_tx_retire mtd_tx_last, mtd_tx_pending, MTD_TX_COUNT, mtd_tx_due, MTD_TIMEOUT
        cmp     dword [mtd_tx_pending],0
        jne     .next
.out:
        ret

mtd_pump:
        app_enter
        cmp     byte [mtd_dead],0
        jne     .done
        ; In IRQ mode only the interrupt acknowledgement clears causes.
        ; Preserve the snapshot until both media and RX recovery can use it.
        cmp     dword [pci_intx_index],0
        jne     .pending
        cmp     dword [pci_msi_function],0
        jne     .pending
        mtd_read MTD_ISR
        mov     ebp,eax
        mtd_write MTD_ISR
        jmp     .status
.pending:
        xor     ebp,ebp
        xchg    ebp,[mtd_causes]
.status:
        test    ebp,MTD_DMA_ERROR
        jnz     .restart
        call    mtd_reap
        cmp     dword [mtd_tx_pending],0
        je      .media
        mov     rax,[irq_tick_count]
        cmp     rax,[mtd_tx_due]
        jae     .restart
.media:
        test    ebp,MTD_LINK_EVENT
        jnz     .check_link
        mov     rax,[irq_tick_count]
        cmp     rax,[mtd_next_media]
        jb      .rx
.check_link:
        call    mtd_media
        test    eax,eax
        jz      .restart
.rx:
        mov     ebx,NET_RX_COUNT
.next:
        mov     r12d,[mtd_rx_slot]
        mov     eax,r12d
        shl     eax,5
        lea     r13,[net_rx_ring+rax]
        mov     eax,[r13]
        test    eax,MTD_OWN
        jnz     .kick_rx
        lfence
        mov     ecx,eax
        and     eax,MTD_RX_WHOLE or MTD_RX_ERRORS
        cmp     eax,MTD_RX_WHOLE
        jne     .release
        shr     ecx,16
        and     ecx,0xfff
        sub     ecx,4
        cmp     ecx,14
        jb      .release
        cmp     ecx,NET_FRAME_CAP-4
        ja      .release
        imul    eax,r12d,NET_FRAME_CAP
        lea     rsi,[net_rx_frames+rax]
        inc     qword [net_rx_packets]
        call    net_receive
.release:
        sfence
        mov     dword [r13],MTD_OWN
        inc     r12d
        and     r12d,NET_RX_COUNT-1
        mov     [mtd_rx_slot],r12d
        dec     ebx
        jnz     .next
.kick_rx:
        test    ebp,MTD_RX_STALL
        jz      .done
        sfence
        xor     eax,eax
        mtd_write MTD_RX_POLL
        jmp     .done
.restart:
        mov     ecx,1
        call    net_set_carrier
        call    mtd_reset
        test    eax,eax
        jz      .dead
        call    mtd_configure
        ; Restore the PHY result before this pass runs the protocol timers.
        ; A MAC-only reset does not imply a cable disconnect.
        call    mtd_media
        test    eax,eax
        jz      .reset_fail
        cmp     dword [pci_intx_index],0
        jne     .rearm
        cmp     dword [pci_msi_function],0
        je      .done
.rearm:
        call    mtd_irq_enable
        je      .done
        jmp     .stop_irq
.reset_fail:
        call    mtd_reset
.dead:
        mov     byte [mtd_dead],1
        mov     byte [net_tx_busy],0
        cmp     dword [pci_intx_index],0
        jne     .stop_irq
        cmp     dword [pci_msi_function],0
        je      .done
.stop_irq:
        call    net_irq_stop
.done:
        app_leave
        ret
