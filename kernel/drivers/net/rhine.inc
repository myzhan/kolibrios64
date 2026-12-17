; VIA Rhine I/II/III, adapted from KolibriOS drivers/ethernet/rhine.asm.
; The MAC uses four-dword linked descriptors and 32-bit DMA addresses.
; rhine.asm uses 32 entries in each chain. Pair RX and TX buffers in
; one low-memory page per slot. Only the descriptors need contiguous DMA.
RHINE_RX_COUNT = 32
RHINE_TX_COUNT = 32
RHINE_BUFFER = NET_FRAME_CAP
RHINE_TX_OFFSET = MM_PAGE_SIZE/2
if RHINE_RX_COUNT <> RHINE_TX_COUNT | RHINE_BUFFER > RHINE_TX_OFFSET | RHINE_TX_COUNT*16 > NET_Q_PAGES*4096
        err 'Rhine descriptor or frame exceeds DMA area'
end if
RHINE_TIMEOUT = 2 * IRQ_TICK_HZ
RHINE_STATION = 0x00
RHINE_RX_CFG = 0x06
RHINE_TX_CFG = 0x07
RHINE_CMD = 0x08
RHINE_CMD_HI = 0x09
RHINE_ISR = 0x0c
RHINE_IMR = 0x0e
RHINE_RX_PTR = 0x18
RHINE_TX_PTR = 0x1c
RHINE_PHY = 0x6c
RHINE_BUS = 0x6e
RHINE_MII_CMD = 0x70
RHINE_MII_REG = 0x71
RHINE_MII_DATA = 0x72
RHINE_EEPROM = 0x74
RHINE_CFG_A = 0x78
RHINE_CFG_D = 0x7b
RHINE_MISC = 0x81
RHINE_STICKY = 0x83
RHINE_ISR2 = 0x84
RHINE_WOL_CLEAR = 0xa4
RHINE_WOL_CLEAR_EXTRA = 0xa6
RHINE_PME_CLEAR = 0xa7
RHINE_WAKE_STATUS_CLEAR = 0xac
RHINE_WAKE_STATUS_EXTRA = 0xad
RHINE_RUN = 0x1a
RHINE_RX_DEMAND = 0x40
RHINE_NO_TX_POLL = 0x08
RHINE_FULL_DUPLEX = 0x04
RHINE_TX_DEMAND = 0x20
RHINE_RESET = 0x80
RHINE_OWN = 0x80000000
RHINE_TX_FLAGS = 0x00e08000
RHINE_RX_FULL = 0x0300
RHINE_RX_ERR = 0x00ff
RHINE_RX_STALLED = 0x1c20
RHINE_TX_ERR = 0x2218
RHINE_PCI_ERR = 0x0040
RHINE_TX_RACE = 0x08

macro rhine_read offset, accumulator
        nic_port offset
        in      accumulator,dx
end macro

macro rhine_write offset, accumulator
        nic_port offset
        out     dx,accumulator
end macro

; rhine.asm DEFAULT_INTR (RX done/error, empty, overflow, dropped and
; no buffer) plus TX completion, TX/PCI error and link-change interrupts.
RHINE_LINK_CHANGE = 0x4000
RHINE_IRQ_EVENTS = RHINE_RX_STALLED or 0x0007 or RHINE_TX_ERR or RHINE_PCI_ERR or RHINE_LINK_CHANGE
rhine_irq_masked:
        rhine_read RHINE_IMR,ax
        test    ax,ax
        ret

rhine_irq_enable:
        mov     ax,RHINE_IRQ_EVENTS
        rhine_write RHINE_IMR,ax
        rhine_read RHINE_IMR,ax
        cmp     ax,RHINE_IRQ_EVENTS
        ret

rhine_irq_disable:
        xor     eax,eax
        rhine_write RHINE_IMR,ax
        ret

rhine_irq_ack:
        rhine_read RHINE_ISR,ax
        cmp     ax,-1
        je      .out
        and     ax,RHINE_IRQ_EVENTS
        jz      .out
        mov     [rhine_causes],ax
        rhine_write RHINE_ISR,ax
.out:
        ret

rhine_init:
        app_enter
        mov     [rhine_pci],ebx
        ; Prevent firmware-owned DMA while bringing the device out of reset.
        lea     ecx,[rbx+4]
        call    pci_cfg_read
        movzx   edx,ax
        and     edx,not 4
        call    pci_cfg_write
        lea     ecx,[rbx+8]
        call    pci_cfg_read
        mov     [rhine_revision],al
        call    rhine_wake
        jc      .fail
        call    rhine_reset
        jc      .fail
        cmp     byte [rhine_revision],0x20
        jae     .reload
        mov     ecx,5966               ; Rhine I needs 5 ms after reset
        call    pit_poll_delay
        jc      .fail
.reload:
        mov     al,0x20
        rhine_write RHINE_EEPROM,al
        mov     ecx,0x10000
.eeprom_wait:
        rhine_read RHINE_EEPROM,al
        test    al,0x20
        jz      .eeprom_ready
        pause
        loop    .eeprom_wait
        jmp     .fail
.eeprom_ready:
        cmp     byte [rhine_revision],0x40
        jb      .station
        mov     ecx,10000               ; Rhine II/III MAC settles after EEPROM reload
        call    net_delay_us
.station:
        rhine_read RHINE_STATION,eax
        test    al,1
        jnz     .fail
        mov     [net_mac],eax
        rhine_read RHINE_STATION+4,ax
        mov     [net_mac+4],ax
        or      ax,[net_mac]
        or      ax,[net_mac+2]
        jz      .fail
        rhine_read RHINE_PHY,al
        and     al,0x1f
        cmp     byte [rhine_revision],0x80
        jb      .phy_address
        mov     al,1                   ; integrated PHY on Rhine III
.phy_address:
        mov     [rhine_phy],al
        cmp     dword [rhine_id],0x30651106
        jne     .dma
        lea     ecx,[rbx+0x50]         ; VT6102 PCI MODE3 MII-enable bit
        call    pci_cfg_read
        mov     edx,eax
        or      edx,1 shl 26
        call    pci_cfg_write
.dma:
        call    net_dma_base
        test    eax,eax
        jnz     .fail
        lea     rax,[rdx+net_tx_ring-net_rx_ring+RHINE_TX_COUNT*16-1]
        shr     rax,32
        jnz     .fail
        mov     [rhine_dma],edx
        xor     r15d,r15d
.allocate:
        call    pmm_alloc_page
        test    eax,eax
        jnz     .free
        mov     [rhine_pages+r15*4],edx
        inc     r15d
        cmp     r15d,RHINE_RX_COUNT
        jb      .allocate
        mov     byte [rhine_dead],0
        mov     byte [net_carrier_down],1
        call    rhine_configure
        call    rhine_start_phy
        call    rhine_media
        mov     eax,1
        jmp     .out
.free:
        test    r15d,r15d
        jz      .fail
        dec     r15d
        xor     ecx,ecx
        xchg    ecx,[rhine_pages+r15*4]
        call    pmm_free_page
        jmp     .free
.fail:
        xor     eax,eax
.out:
        app_leave
        ret

; Wake a PCI function left in D3, then clear chip-specific WOL latches.
rhine_wake:
        sub     rsp,40
        call    net_pci_wake
        jc      .fail
        cmp     byte [rhine_revision],0x40
        jb      .ok
        rhine_read RHINE_STICKY,al
        and     al,0xfc
        rhine_write RHINE_STICKY,al
        mov     al,0x80
        rhine_write RHINE_PME_CLEAR,al
        mov     al,0xff
        rhine_write RHINE_WOL_CLEAR,al
        rhine_write RHINE_WAKE_STATUS_CLEAR,al
        cmp     byte [rhine_revision],0x83
        jb      .ok
        mov     al,3
        rhine_write RHINE_WOL_CLEAR_EXTRA,al
        rhine_write RHINE_WAKE_STATUS_EXTRA,al
.ok:
        clc
        lea     rsp,[rsp+40]
        ret
.fail:
        stc
        lea     rsp,[rsp+40]
        ret

rhine_reset:
        call    rhine_irq_disable
        mov     word [rhine_causes],0
        mov     al,RHINE_RESET
        rhine_write RHINE_CMD_HI,al
        rhine_read RHINE_CMD_HI,al
        test    al,RHINE_RESET
        jz      .done
        cmp     byte [rhine_revision],0x40
        jb      .wait
        mov     al,0x40
        rhine_write RHINE_MISC,al
.wait:
        mov     ecx,0x10000
.poll:
        rhine_read RHINE_CMD_HI,al
        test    al,RHINE_RESET
        jz      .done
        pause
        loop    .poll
        stc
        ret
.done:
        clc
        ret

rhine_configure:
        app_enter
        xor     eax,eax
        rhine_write RHINE_IMR,ax
        rhine_write RHINE_MII_CMD,al
        mov     ax,0xffff
        rhine_write RHINE_ISR,ax
        cmp     byte [rhine_revision],0x40
        jb      .registers
        rhine_read RHINE_CFG_A,al
        and     al,0xfc
        rhine_write RHINE_CFG_A,al
        cmp     byte [rhine_revision],0x80
        jae     .registers
        mov     al,RHINE_TX_RACE
        rhine_write RHINE_ISR2,al
.registers:
        ; VT3043 only. Original rhine.asm WriteMII(17h,2,1) rotates the
        ; mask by eight before ORing it into the raw port word (10 FULL).
        cmp     dword [rhine_id],0x30431106
        jne     .backoff
        mov     al,0x17
        call    rhine_mii_read
        cmp     eax,0xffff
        jae     .backoff
        or      ax,0x0200
        call    rhine_mii_write_selected
.backoff:
        rhine_read RHINE_CFG_D,al
        and     al,0xf0
        rhine_write RHINE_CFG_D,al
        mov     eax,[net_mac]
        rhine_write RHINE_STATION,eax
        mov     ax,[net_mac+4]
        rhine_write RHINE_STATION+4,ax
        mov     ax,0x0006
        rhine_write RHINE_BUS,ax
        mov     al,0x68                ; broadcast and own unicast; store-and-forward RX
        rhine_write RHINE_RX_CFG,al
        mov     al,0xe0                ; store-and-forward TX
        rhine_write RHINE_TX_CFG,al
        mov     ebp,[rhine_dma]
        lea     rdi,[net_rx_ring]
        lea     rsi,[net_tx_ring]
        lea     r8d,[rbp+net_tx_ring-net_rx_ring]
        mov     edx,ebp
        mov     r9d,r8d
        xor     ecx,ecx
.pair:
        mov     eax,[rhine_pages+rcx*4]
        add     edx,16
        mov     dword [rdi],RHINE_OWN
        mov     dword [rdi+4],RHINE_BUFFER
        mov     [rdi+8],eax
        mov     [rdi+12],edx
        add     eax,RHINE_TX_OFFSET
        add     r9d,16
        mov     dword [rsi],0
        mov     dword [rsi+4],RHINE_TX_FLAGS
        mov     [rsi+8],eax
        mov     [rsi+12],r9d
        add     rdi,16
        add     rsi,16
        inc     ecx
        cmp     ecx,RHINE_RX_COUNT
        jb      .pair
        mov     [rdi-4],ebp
        mov     [rsi-4],r8d
        mov     eax,r8d
        rhine_write RHINE_TX_PTR,eax
        mov     eax,ebp
        rhine_write RHINE_RX_PTR,eax
        mov     dword [rhine_rx_slot],0
        mov     dword [rhine_tx_slot],0
        mov     dword [rhine_tx_last],0
        mov     dword [rhine_tx_pending],0
        mov     byte [net_tx_busy],0
        mov     byte [rhine_command],RHINE_NO_TX_POLL
        mov     ecx,[rhine_pci]
        add     ecx,4
        call    pci_cfg_read
        movzx   edx,ax
        or      edx,4
        call    pci_cfg_write
        sfence
        mov     ax,(RHINE_NO_TX_POLL shl 8) or RHINE_RUN
        rhine_write RHINE_CMD,ax
        app_leave
        ret

; AL = MII register. EAX = 16-bit value or -1. The PHY timer stays disabled.
rhine_mii_read:
        mov     r8b,al
        mov     al,[rhine_phy]
        rhine_write RHINE_PHY,al
        mov     al,r8b
        rhine_write RHINE_MII_REG,al
        mov     al,0x40
        rhine_write RHINE_MII_CMD,al
        mov     ecx,1024
.wait:
        rhine_read RHINE_MII_CMD,al
        test    al,0x40
        jz      .value
        pause
        loop    .wait
        xor     eax,eax
        rhine_write RHINE_MII_CMD,al
        mov     eax,-1
        ret
.value:
        xor     eax,eax
        rhine_read RHINE_MII_DATA,ax
        ret

rhine_start_phy:
        sub     rsp,40
        xor     eax,eax
        call    rhine_mii_read
        cmp     eax,0xffff
        jae     .done
        and     ax,not 0x0c00          ; leave power-down/isolate
        test    ax,0x1000
        jz      .write
        or      ah,2                   ; restart auto-negotiation if configured
.write:
        call    rhine_mii_write_selected
.done:
        add     rsp,40
        ret

; AX = updated raw value, PHY and register selected by rhine_mii_read.
rhine_mii_write_selected:
        rhine_write RHINE_MII_DATA,ax
        mov     al,0x20
        rhine_write RHINE_MII_CMD,al
        mov     ecx,1024
.poll:
        rhine_read RHINE_MII_CMD,al
        test    al,0x20
        jz      .done
        pause
        loop    .poll
        xor     eax,eax
        rhine_write RHINE_MII_CMD,al
.done:
        ret

rhine_media:
        app_enter
        mov     rax,[irq_tick_count]
        add     rax,IRQ_TICK_HZ
        mov     [rhine_next_media],rax
        lea     rcx,[rhine_mii_read]
        call    net_mii_media
        test    eax,eax
        jz      .down
        mov     ecx,RHINE_NO_TX_POLL or RHINE_FULL_DUPLEX
        cmp     eax,2
        mov     eax,RHINE_NO_TX_POLL
        cmove   eax,ecx
        cmp     al,[rhine_command]
        je      .active
        mov     [rhine_command],al
        rhine_write RHINE_CMD_HI,al
.active:
        xor     ecx,ecx
        jmp     .carrier
.down:
        mov     ecx,1
.carrier:
        call    net_set_carrier
        app_leave
        ret

rhine_send:
        cmp     byte [net_carrier_down],0
        jne     .out
        cmp     byte [rhine_dead],0
        jne     .out
        cmp     byte [net_tx_busy],0
        jne     .out
        app_enter
        mov     eax,[rhine_tx_slot]
        mov     edi,[rhine_pages+rax*4]
        add     edi,RHINE_TX_OFFSET
        shl     eax,4
        lea     r8,[net_tx_ring+rax]
        test    dword [r8],RHINE_OWN
        jnz     .owned
        mov     eax,ecx
        lea     rsi,[net_tx_frame]
        cld
        rep     movsb
        or      eax,RHINE_TX_FLAGS
        mov     [r8+4],eax
        sfence
        mov     dword [r8],RHINE_OWN
        sfence
        nic_tx_submit rhine_tx_slot, rhine_tx_pending, RHINE_TX_COUNT, rhine_tx_due, RHINE_TIMEOUT
        mov     al,[rhine_command]
        or      al,RHINE_TX_DEMAND
        rhine_write RHINE_CMD_HI,al
.owned:
        app_leave
.out:
        ret

rhine_reap:
        cmp     dword [rhine_tx_pending],0
        je      .out
        mov     eax,[rhine_tx_last]
        shl     eax,4
        mov     eax,[net_tx_ring+rax]
        test    eax,eax
        js      .out
        lfence
        test    ax,0x8000
        jnz     .stopped
        inc     qword [net_tx_packets]
        nic_tx_retire rhine_tx_last, rhine_tx_pending, RHINE_TX_COUNT, rhine_tx_due, RHINE_TIMEOUT
        jmp     rhine_reap
.stopped:
        mov     byte [net_tx_busy],1  ; do not enqueue more before the pump resets DMA
.out:
        ret

rhine_pump:
        app_enter
        cmp     byte [rhine_dead],0
        jne     .done
        call    rhine_reap
        xor     r14d,r14d
        cmp     dword [pci_intx_index],0
        jne     .pending
        cmp     dword [pci_msi_function],0
        jne     .pending
        rhine_read RHINE_ISR,ax
        movzx   r14d,ax
        rhine_write RHINE_ISR,ax
        jmp     .status
.pending:
        xchg    r14w,[rhine_causes]
.status:
        test    r14d,RHINE_PCI_ERR or RHINE_TX_ERR
        jnz     .restart
        cmp     byte [rhine_revision],0x40
        jb      .tx
        cmp     byte [rhine_revision],0x80
        jae     .tx
        rhine_read RHINE_ISR2,al
        test    al,RHINE_TX_RACE
        jnz     .restart
.tx:
        cmp     dword [rhine_tx_pending],0
        je      .media
        mov     eax,[rhine_tx_last]
        shl     eax,4
        mov     eax,[net_tx_ring+rax]
        test    eax,eax
        js      .deadline
        test    ax,0x8000
        jnz     .restart
.deadline:
        mov     rax,[irq_tick_count]
        cmp     rax,[rhine_tx_due]
        jae     .restart
.media:
        test    r14d,RHINE_LINK_CHANGE
        jnz     .link
        mov     rax,[irq_tick_count]
        cmp     rax,[rhine_next_media]
        jb      .rx
.link:
        call    rhine_media
.rx:
        mov     ebx,RHINE_RX_COUNT
.next:
        mov     r12d,[rhine_rx_slot]
        mov     eax,r12d
        shl     eax,4
        lea     r13,[net_rx_ring+rax]
        mov     ecx,[r13]
        test    ecx,ecx
        js      .rearm
        lfence
        mov     eax,ecx
        and     eax,RHINE_RX_FULL or RHINE_RX_ERR
        cmp     eax,RHINE_RX_FULL
        jne     .release
        shr     ecx,16
        and     ecx,0x7ff
        sub     ecx,4                  ; exclude the Ethernet FCS
        cmp     ecx,14
        jb      .release
        cmp     ecx,RHINE_BUFFER-4
        ja      .release
        mov     esi,[rhine_pages+r12*4]
        inc     qword [net_rx_packets]
        call    net_receive
.release:
        sfence
        mov     dword [r13],RHINE_OWN
        inc     r12d
        and     r12d,RHINE_RX_COUNT-1
        mov     [rhine_rx_slot],r12d
        dec     ebx
        jnz     .next
.rearm:
        test    r14d,RHINE_RX_STALLED
        jz      .done
        sfence
        mov     al,RHINE_RUN or RHINE_RX_DEMAND
        rhine_write RHINE_CMD,al
        jmp     .done
.restart:
        call    rhine_reset
        jc      .dead
        call    rhine_configure
        call    rhine_media
        cmp     dword [pci_intx_index],0
        jne     .restore
        cmp     dword [pci_msi_function],0
        je      .done
.restore:
        call    rhine_irq_enable
        je      .done
        jmp     .stop_irq
.dead:
        mov     ecx,[rhine_pci]
        add     ecx,4
        call    pci_cfg_read
        movzx   edx,ax
        and     edx,not 4
        call    pci_cfg_write
        mov     byte [rhine_dead],1
        mov     byte [net_tx_busy],0
        mov     ecx,1
        call    net_set_carrier
        cmp     dword [pci_intx_index],0
        jne     .stop_irq
        cmp     dword [pci_msi_function],0
        je      .done
.stop_irq:
        call    net_irq_stop
.done:
        app_leave
        ret
