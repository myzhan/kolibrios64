; VIA Rhine I/II/III, adapted from KolibriOS drivers/ethernet/rhine.asm.
; The MAC uses four-dword linked descriptors and 32-bit DMA addresses.
RHINE_RX_COUNT = NET_RX_COUNT
RHINE_BUFFER = NET_FRAME_CAP
RHINE_TX_BUFFER = net_tx_ring + 256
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
        mov     ecx,ebx
        call    pci_cfg_read
        cmp     eax,0x30651106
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
        lea     rax,[rdx+net_rx_frames-net_rx_ring+RHINE_RX_COUNT*RHINE_BUFFER-1]
        shr     rax,32
        jnz     .fail
        mov     [rhine_dma],edx
        mov     byte [rhine_dead],0
        mov     byte [net_carrier_down],1
        call    rhine_configure
        call    rhine_start_phy
        call    rhine_media
        mov     eax,1
        jmp     .out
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
        lea     eax,[rbp+net_rx_frames-net_rx_ring]
        lea     edx,[rbp+16]
        mov     ecx,RHINE_RX_COUNT
.rx:
        mov     dword [rdi],RHINE_OWN
        mov     dword [rdi+4],RHINE_BUFFER
        mov     [rdi+8],eax
        mov     [rdi+12],edx
        add     eax,RHINE_BUFFER
        add     edx,16
        add     rdi,16
        loop    .rx
        mov     [rdi-4],ebp
        mov     dword [net_tx_ring],0
        mov     dword [net_tx_ring+4],RHINE_TX_FLAGS
        lea     eax,[rbp+RHINE_TX_BUFFER-net_rx_ring]
        mov     [net_tx_ring+8],eax
        lea     eax,[rbp+net_tx_ring-net_rx_ring]
        mov     [net_tx_ring+12],eax
        rhine_write RHINE_TX_PTR,eax
        mov     eax,ebp
        rhine_write RHINE_RX_PTR,eax
        mov     dword [rhine_rx_slot],0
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
        add     rsp,40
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
        app_enter
        mov     eax,ecx
        lea     rsi,[net_tx_frame]
        lea     rdi,[RHINE_TX_BUFFER]
        cld
        rep     movsb
        or      eax,RHINE_TX_FLAGS
        mov     [net_tx_ring+4],eax
        sfence
        mov     dword [net_tx_ring],RHINE_OWN
        sfence
        mov     rax,[irq_tick_count]
        add     rax,RHINE_TIMEOUT
        mov     [rhine_tx_due],rax
        mov     byte [net_tx_busy],1
        mov     al,[rhine_command]
        or      al,RHINE_TX_DEMAND
        rhine_write RHINE_CMD_HI,al
        app_leave
.out:
        ret

rhine_reap:
        cmp     byte [net_tx_busy],0
        je      .out
        mov     eax,[net_tx_ring]
        test    eax,eax
        js      .out
        test    ax,0x8000
        jnz     .out                   ; pump will reset the stopped engine
        mov     byte [net_tx_busy],0
        inc     qword [net_tx_packets]
.out:
        ret

rhine_pump:
        app_enter
        cmp     byte [rhine_dead],0
        jne     .done
        call    rhine_reap
        xor     eax,eax
        rhine_read RHINE_ISR,ax
        mov     r14d,eax
        rhine_write RHINE_ISR,ax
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
        cmp     byte [net_tx_busy],0
        je      .media
        mov     eax,[net_tx_ring]
        test    eax,eax
        js      .deadline
        test    ax,0x8000
        jnz     .restart
.deadline:
        mov     rax,[irq_tick_count]
        cmp     rax,[rhine_tx_due]
        jae     .restart
.media:
        mov     rax,[irq_tick_count]
        cmp     rax,[rhine_next_media]
        jb      .rx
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
        imul    eax,r12d,RHINE_BUFFER
        lea     rsi,[net_rx_frames+rax]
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
        jmp     .done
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
.done:
        app_leave
        ret
