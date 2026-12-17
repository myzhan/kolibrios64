; RDC R6040 Fast Ethernet, adapted from drivers/ethernet/R6040.asm.
; The controller requires aligned 32-byte records and 32-bit DMA addresses.
R6040_PCI_ID = 0x604017f3
; R6040.asm TX_RING_SIZE. Reserve the two virtqueue pagesets for frame
; copies and put both aligned descriptor lists after the common DMA area.
R6040_TX_COUNT = 16
R6040_TX_BUFFER = net_rx_ring
if R6040_TX_COUNT * NET_FRAME_CAP > 2 * NET_Q_PAGES * 4096
        err 'R6040 transmit frames exceed DMA area'
end if
R6040_TIMEOUT = 6 * IRQ_TICK_HZ
R6040_CTRL = 0x00
R6040_RESET = 0x04
R6040_BUS = 0x08
R6040_TX_COALESCE = 0x0c
R6040_RX_COALESCE = 0x10
R6040_TX_POLL = 0x14
R6040_RX_SIZE = 0x18
R6040_LAST_STATUS = 0x1c
R6040_MDIO = 0x20
R6040_MII_READ = 0x24
R6040_MII_WRITE = 0x28
R6040_TX_LO = 0x2c
R6040_TX_HI = 0x30
R6040_RX_LO = 0x34
R6040_RX_HI = 0x38
R6040_ISR = 0x3c
R6040_IMR = 0x40
R6040_EVENT_IMR = 0x48
R6040_MAC = 0x68
R6040_PHY_MONITOR = 0x88
R6040_STATE_MACHINE = 0xac
R6040_MDC = 0xb6
R6040_ENGINES = 0x1002
R6040_FULL_DUPLEX = 0x8000
R6040_OWN = 0x8000
R6040_RX_OK = 0x4000
R6040_RX_ERR = 0x0fc0
R6040_TX_ERR = 0x6200
R6040_TX_UNDERRUN = 0x0200
R6040_LINK_CHANGE = 0x0200

macro r6040_read offset
        nic_port offset
        in      ax,dx
end macro

macro r6040_write offset
        nic_port offset
        out     dx,ax
end macro

; R6040.asm RX_FINISH | RX_NO_DESC | RX_FIFO_FULL | TX_FINISH.
; Include LINK_CHANGED so duplex changes do not wait for periodic polling.
R6040_IRQ_EVENTS = 0x17 or R6040_LINK_CHANGE
r6040_irq_masked:
        r6040_read R6040_IMR
        test    ax,ax
        ret

r6040_irq_enable:
        mov     ax,R6040_IRQ_EVENTS
        r6040_write R6040_IMR
        r6040_read R6040_IMR
        cmp     ax,R6040_IRQ_EVENTS
        ret

r6040_irq_disable:
        xor     eax,eax
        r6040_write R6040_IMR
        ret

r6040_irq_ack:
        ; MISR clears on read. Preserve the link event for the media poll.
        r6040_read R6040_ISR
        cmp     ax,0xffff
        je      .out
        test    ax,R6040_LINK_CHANGE
        jz      .out
        mov     qword [r6040_next_media],0
.out:
        ret

r6040_init:
        app_enter
        mov     [r6040_pci],ebx
        r6040_read R6040_MAC
        mov     [net_mac],ax
        r6040_read R6040_MAC+2
        mov     [net_mac+2],ax
        r6040_read R6040_MAC+4
        mov     [net_mac+4],ax
        test    byte [net_mac],1
        jnz     .local_mac
        or      ax,[net_mac]
        or      ax,[net_mac+2]
        jnz     .reset
.local_mac:
        ; Some firmware leaves the station filter uninitialized.
        rdtsc
        shl     eax,8
        or      al,2                  ; unicast, locally administered
        mov     [net_mac],eax
        xor     edx,ebx
        mov     [net_mac+4],dx
.reset:
        call    r6040_reset_begin
        jc      .fail
        mov     ecx,5966              ; 5 ms from the end of the reset sequence
        call    pit_poll_delay
        jc      .fail
        call    r6040_restore_mdc
        call    r6040_detect_phy
        test    eax,eax
        jz      .fail
        call    net_dma_base
        test    eax,eax
        jnz     .fail
        lea     rax,[rdx+r6040_tx_ring-net_rx_ring+R6040_TX_COUNT*32-1]
        shr     rax,32
        jnz     .fail
        mov     [r6040_dma],edx
        mov     byte [net_carrier_down],1
        mov     byte [r6040_dead],0
        mov     qword [r6040_reset_due],0
        call    r6040_configure
        test    eax,eax
        jz      .fail
        call    r6040_media
        mov     eax,1
        jmp     .out
.fail:
        xor     eax,eax
.out:
        app_leave
        ret

r6040_reset_begin:
        sub     rsp,40
        mov     ecx,[r6040_pci]
        add     ecx,4
        call    pci_cfg_read
        movzx   edx,ax
        and     edx,not 4
        call    pci_cfg_write
        call    pci_cfg_read
        test    al,4
        jnz     .fail
        r6040_read R6040_MDC
        mov     [r6040_mdc],ax
        xor     eax,eax
        r6040_write R6040_IMR
        r6040_write R6040_CTRL
        mov     ax,1
        r6040_write R6040_RESET
        r6040_read R6040_RESET
        mov     ax,2
        r6040_write R6040_STATE_MACHINE
        xor     eax,eax
        r6040_write R6040_STATE_MACHINE
        clc
        lea     rsp,[rsp+40]
        ret
.fail:
        stc
        lea     rsp,[rsp+40]
        ret

r6040_restore_mdc:
        mov     ax,[r6040_mdc]
        test    ax,ax
        jnz     .valid
        mov     ax,0x30
.valid:
        r6040_write R6040_MDC
        ret

; AL = PHY register at the selected address, EAX = value or -1.
r6040_mdio_read:
        movzx   eax,al
        mov     ah,[r6040_phy]
        or      ah,0x20
        r6040_write R6040_MDIO
        mov     ecx,2048
.wait:
        r6040_read R6040_MDIO
        test    ah,0x20
        jz      .value
        pause
        loop    .wait
        mov     eax,-1
        ret
.value:
        xor     eax,eax
        r6040_read R6040_MII_READ
        ret

; CL = PHY register at the selected address, AX = value. CF on timeout.
r6040_mdio_write:
        r6040_write R6040_MII_WRITE
        movzx   eax,cl
        mov     ah,[r6040_phy]
        or      ah,0x40
        r6040_write R6040_MDIO
        mov     ecx,2048
.wait:
        r6040_read R6040_MDIO
        test    ah,0x40
        jz      .done
        pause
        loop    .wait
        stc
        ret
.done:
        clc
        ret

r6040_detect_phy:
        app_enter
        mov     byte [r6040_switch],0
        mov     ebx,1                  ; original MAC's usual PHY address
.scan:
        mov     [r6040_phy],bl
        mov     al,2
        call    r6040_mdio_read
        cmp     eax,0xffff
        jae     .next
        test    eax,eax
        jnz     .selected
.next:
        inc     ebx
        and     ebx,31
        cmp     ebx,1
        jne     .scan
        xor     eax,eax
        jmp     .out
.selected:
        test    ebx,ebx
        jz      .direct                ; address zero may itself be the network PHY
        mov     byte [r6040_phy],0
        mov     al,2
        call    r6040_mdio_read
        cmp     ax,0x0243              ; original IC Plus switch path
        jne     .direct
        ; R6040.asm probe / .phy_readen. Vendor banks may alias ordinary
        ; PHY addresses on a direct connection. Only touch them on IC Plus.
        mov     byte [r6040_phy],29
        mov     cl,31
        mov     ax,0x175c
        call    r6040_mdio_write
        jc      .fail
        mov     byte [r6040_phy],30
        mov     al,17
        call    r6040_mdio_read
        cmp     eax,0xffff
        jae     .fail
        or      ax,0x4000
        mov     cl,17
        call    r6040_mdio_write
        jc      .fail
        mov     al,17
        call    r6040_mdio_read
        cmp     eax,0xffff
        jae     .fail
        and     ax,not 0x2000
        mov     cl,17
        call    r6040_mdio_write
        jc      .fail
        mov     byte [r6040_phy],0
        mov     cl,19
        xor     eax,eax
        call    r6040_mdio_write
        jc      .fail
        mov     cl,30
        mov     ax,0x01f0
        call    r6040_mdio_write
        jc      .fail
        mov     byte [r6040_switch],1
        jmp     .ok
.direct:
        mov     [r6040_phy],bl
        xor     eax,eax
        call    r6040_mdio_read
        cmp     eax,0xffff
        jae     .fail
        and     ax,not 0x0c00          ; leave forced speed and duplex intact
        test    ah,0x10
        jz      .control
        mov     r12d,eax
        mov     al,4
        call    r6040_mdio_read
        cmp     eax,0xffff
        jae     .fail
        ; PHY_CAP (10/100 half and full) without erasing pause capabilities.
        and     ax,not 0x1f
        or      ax,0x01e1
        mov     cl,4
        call    r6040_mdio_write
        jc      .fail
        mov     eax,r12d
        or      ah,2                   ; restart negotiation with new abilities
.control:
        xor     ecx,ecx
        call    r6040_mdio_write
        jc      .fail
.ok:
        mov     [r6040_phy],bl
        mov     eax,1
        jmp     .out
.fail:
        mov     [r6040_phy],bl
        xor     eax,eax
.out:
        app_leave
        ret

r6040_configure:
        app_enter
        ; A reset may clear the station filter and the previous ring addresses.
        r6040_read R6040_CTRL
        test    ax,R6040_ENGINES
        jnz     .fail
        mov     ax,[net_mac]
        r6040_write R6040_MAC
        mov     ax,[net_mac+2]
        r6040_write R6040_MAC+2
        mov     ax,[net_mac+4]
        r6040_write R6040_MAC+4
        mov     ax,0x012a
        r6040_write R6040_BUS
        mov     ax,NET_FRAME_CAP
        r6040_write R6040_RX_SIZE
        xor     eax,eax
        r6040_write R6040_IMR
        r6040_write R6040_EVENT_IMR
        r6040_write R6040_TX_COALESCE
        r6040_write R6040_RX_COALESCE
        r6040_read R6040_ISR           ; clear stale interrupt causes
        r6040_read R6040_PHY_MONITOR
        test    ax,ax
        jnz     .descriptors
        mov     ax,0x9f07
        r6040_write R6040_PHY_MONITOR
.descriptors:
        cld
        xor     eax,eax
        lea     rdi,[r6040_rx_ring]
        mov     ecx,NET_RX_COUNT*4
        rep     stosq
        lea     rdi,[r6040_tx_ring]
        mov     ecx,R6040_TX_COUNT*4
        rep     stosq

        mov     ebp,[r6040_dma]
        lea     rdi,[r6040_rx_ring]
        lea     eax,[rbp+net_rx_frames-net_rx_ring]
        lea     r8d,[rbp+r6040_rx_ring-net_rx_ring]
        lea     edx,[r8+32]
        mov     ecx,NET_RX_COUNT
.rx:
        mov     word [rdi],R6040_OWN
        mov     [rdi+4],eax
        mov     [rdi+8],edx
        add     eax,NET_FRAME_CAP
        add     edx,32
        add     rdi,32
        loop    .rx
        mov     [rdi-24],r8d
        mov     eax,r8d
        r6040_write R6040_RX_LO
        shr     eax,16
        r6040_write R6040_RX_HI

        lea     r8d,[rbp+r6040_tx_ring-net_rx_ring]
        lea     rdi,[r6040_tx_ring]
        lea     eax,[rbp+R6040_TX_BUFFER-net_rx_ring]
        lea     edx,[r8+32]
        mov     ecx,R6040_TX_COUNT
.tx:
        mov     [rdi+4],eax
        mov     [rdi+8],edx
        add     eax,NET_FRAME_CAP
        add     edx,32
        add     rdi,32
        loop    .tx
        mov     [rdi-24],r8d
        mov     eax,r8d
        r6040_write R6040_TX_LO
        shr     eax,16
        r6040_write R6040_TX_HI
        mov     dword [r6040_rx_slot],0
        mov     dword [r6040_tx_slot],0
        mov     dword [r6040_tx_last],0
        mov     dword [r6040_tx_pending],0
        mov     byte [net_tx_busy],0
        mov     byte [r6040_tx_fault],0

        mov     ecx,[r6040_pci]
        add     ecx,4
        call    pci_cfg_read
        movzx   edx,ax
        or      edx,4
        call    pci_cfg_write
        sfence
        mov     ax,R6040_ENGINES
        mov     [r6040_command],ax
        r6040_write R6040_CTRL
        mov     eax,1
        jmp     .out
.fail:
        xor     eax,eax
.out:
        app_leave
        ret

r6040_media:
        sub     rsp,40
        mov     rax,[irq_tick_count]
        add     rax,IRQ_TICK_HZ
        mov     [r6040_next_media],rax
        lea     rcx,[r6040_mdio_read]
        call    net_mii_media
        cmp     byte [r6040_switch],0
        je      .link
        mov     eax,2                 ; fixed full-duplex MAC-to-switch link
.link:
        test    eax,eax
        jz      .down
        mov     ecx,R6040_ENGINES or R6040_FULL_DUPLEX
        cmp     eax,2
        mov     eax,R6040_ENGINES
        cmove   eax,ecx
        cmp     ax,[r6040_command]
        je      .up
        mov     [r6040_command],ax
        r6040_write R6040_CTRL
.up:
        xor     ecx,ecx
        jmp     .carrier
.down:
        mov     ecx,1
.carrier:
        call    net_set_carrier
        add     rsp,40
        ret

r6040_send:
        cmp     byte [net_carrier_down],0
        jne     .out
        cmp     byte [net_tx_busy],0
        jne     .out
        app_enter
        mov     eax,[r6040_tx_slot]
        imul    edx,eax,NET_FRAME_CAP
        shl     eax,5
        lea     r8,[r6040_tx_ring+rax]
        test    word [r8],R6040_OWN
        jnz     .owned
        mov     [r8+2],cx
        lea     rsi,[net_tx_frame]
        lea     rdi,[R6040_TX_BUFFER+rdx]
        cld
        rep     movsb
        sfence
        mov     word [r8],R6040_OWN
        sfence
        inc     dword [r6040_tx_slot]
        and     dword [r6040_tx_slot],R6040_TX_COUNT-1
        inc     dword [r6040_tx_pending]
        cmp     dword [r6040_tx_pending],R6040_TX_COUNT
        setae   byte [net_tx_busy]
        cmp     dword [r6040_tx_pending],1
        jne     .poll                   ; new sends cannot postpone a stuck head
        mov     rax,[irq_tick_count]
        add     rax,R6040_TIMEOUT
        mov     [r6040_tx_due],rax
.poll:
        mov     ax,1
        r6040_write R6040_TX_POLL
.owned:
        app_leave
.out:
        ret

; As in the original TX_FINISH loop, release in order up to the first
; MAC-owned descriptor. A full ring and an empty one have identical cursors.
r6040_reap:
        cmp     qword [r6040_reset_due],0
        jne     .out
        cmp     byte [r6040_tx_fault],0
        jne     .out
.next:
        cmp     dword [r6040_tx_pending],0
        je      .out
        mov     eax,[r6040_tx_last]
        shl     eax,5
        test    word [r6040_tx_ring+rax],R6040_OWN
        jnz     .out
        lfence
        r6040_read R6040_LAST_STATUS
        test    ax,R6040_TX_UNDERRUN
        jnz     .fault
        test    ax,R6040_TX_ERR
        jnz     .advance
        inc     qword [net_tx_packets]
.advance:
        inc     dword [r6040_tx_last]
        and     dword [r6040_tx_last],R6040_TX_COUNT-1
        dec     dword [r6040_tx_pending]
        mov     byte [net_tx_busy],0
        mov     rax,[irq_tick_count]
        add     rax,R6040_TIMEOUT
        mov     [r6040_tx_due],rax
        jmp     .next
.fault:
        mov     byte [r6040_tx_fault],1
        mov     byte [net_tx_busy],1
.out:
        ret

r6040_pump:
        app_enter
        cmp     byte [r6040_dead],0
        jne     .done
        mov     rax,[r6040_reset_due]
        test    rax,rax
        jnz     .complete_reset
        call    r6040_reap
        cmp     byte [r6040_tx_fault],0
        jne     .restart
        cmp     dword [r6040_tx_pending],0
        je      .media
        mov     rax,[irq_tick_count]
        cmp     rax,[r6040_tx_due]
        jae     .restart
.media:
        ; A normal poll may run before a pending PCI interrupt is dispatched.
        ; Leave its status intact so a shared line is not misclassified.
        cmp     dword [pci_intx_index],0
        jne     .timer
        cmp     dword [pci_msi_function],0
        jne     .timer
        r6040_read R6040_ISR
        test    ax,R6040_LINK_CHANGE
        jnz     .check_link
.timer:
        mov     rax,[irq_tick_count]
        cmp     rax,[r6040_next_media]
        jb      .rx
.check_link:
        call    r6040_media
.rx:
        mov     ebx,NET_RX_COUNT
.next:
        mov     r12d,[r6040_rx_slot]
        mov     eax,r12d
        shl     eax,5
        lea     r13,[r6040_rx_ring+rax]
        mov     ax,[r13]
        test    ax,R6040_OWN
        jnz     .done
        lfence
        and     ax,R6040_RX_OK or R6040_RX_ERR
        cmp     ax,R6040_RX_OK
        jne     .release
        movzx   ecx,word [r13+2]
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
        mov     word [r13+2],0
        sfence
        mov     word [r13],R6040_OWN
        inc     r12d
        and     r12d,NET_RX_COUNT-1
        mov     [r6040_rx_slot],r12d
        dec     ebx
        jnz     .next
        jmp     .done
.restart:
        mov     ecx,1
        call    net_set_carrier
        call    r6040_reset_begin
        jc      .dead
        mov     rax,[irq_tick_count]
        add     rax,2
        mov     [r6040_reset_due],rax
        jmp     .done
.complete_reset:
        cmp     [irq_tick_count],rax
        jb      .done
        mov     qword [r6040_reset_due],0
        call    r6040_restore_mdc
        call    r6040_configure
        test    eax,eax
        jz      .dead
        call    r6040_media
        cmp     dword [pci_intx_index],0
        jne     .rearm
        cmp     dword [pci_msi_function],0
        je      .done
.rearm:
        call    r6040_irq_enable
        je      .done
        call    net_irq_stop
        jmp     .done
.dead:
        cmp     dword [pci_intx_index],0
        jne     .stop
        cmp     dword [pci_msi_function],0
        je      .disabled
.stop:
        call    net_irq_stop
.disabled:
        mov     byte [r6040_dead],1
        mov     byte [net_tx_busy],0
.done:
        app_leave
        ret
