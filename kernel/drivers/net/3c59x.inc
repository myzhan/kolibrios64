; 3Com EtherLink PCI. EtherLink XL uses chained DMA and Vortex uses FIFO I/O.
XL_CMD           = 0x0e
XL_TX_STATUS     = 0x1b
XL_PACKET_STATUS = 0x20
XL_DOWN_LIST     = 0x24
XL_TX_FREE       = 0x2f
XL_UP_LIST       = 0x38

XL_SELECT        = 1 shl 11
XL_RX_ENABLE     = 4 shl 11
XL_RX_RESET      = (5 shl 11) or 4  ; preserve the PHY
XL_UP_UNSTALL    = (6 shl 11) or 1
XL_DOWN_STALL    = (6 shl 11) or 2
XL_DOWN_UNSTALL  = (6 shl 11) or 3
XL_TX_ENABLE     = 9 shl 11
XL_TX_RESET      = 11 shl 11
XL_ACK           = 13 shl 11
XL_IRQ_MASK      = 14 shl 11
XL_STATUS_MASK   = 15 shl 11
XL_RX_FILTER     = 16 shl 11
XL_RX_EARLY      = 17 shl 11
XL_STATS_DISABLE = 22 shl 11

XL_HOST_ERROR  = 2
XL_CMD_BUSY    = 0x1000
XL_RX_DONE     = 0x8000
XL_RX_ERROR    = 0x4000
XL_LAST_FRAG   = 0x80000000
; drivers/ethernet/3c59x.asm NUM_RX_DESC and NUM_TX_DESC. The upload
; buffer occupies the first half of each page, download uses the upper half.
XL_RX_COUNT    = 32
XL_TX_COUNT    = 16
XL_TX_OFFSET   = MM_PAGE_SIZE/2
XL_TX_TIMEOUT  = 2*IRQ_TICK_HZ
if XL_TX_COUNT > XL_RX_COUNT | XL_RX_COUNT*16 > NET_Q_PAGES*4096 | NET_FRAME_CAP > XL_TX_OFFSET
        err '3Com descriptors or payload exceed the DMA area'
end if
XL_EE8         = 1
XL_NWAY        = 2
XL_BOOMERANG   = 4
XL_EXTRA_SYNC  = 8
XL_EE_OFFSET   = 0x10
XL_CB_FUNCS    = 0x20
XL_LED_INVERT  = 0x40
XL_MII_INVERT  = 0x80
XL_XCVR_POWER  = 0x100
XL_COLL_RESET  = 0x200
XL_VORTEX      = 0x400
XL_EISA        = 0x800

align 4
xl_pci_ids:
        dw 0x5900,XL_VORTEX, 0x5920,XL_VORTEX, 0x5970,XL_VORTEX
        dw 0x5950,XL_VORTEX, 0x5951,XL_VORTEX, 0x5952,XL_VORTEX
        dw 0x9000,XL_BOOMERANG, 0x9001,XL_BOOMERANG
        dw 0x9004,XL_NWAY, 0x9005,0, 0x9006,0, 0x900a,0
        dw 0x9050,XL_BOOMERANG, 0x9051,XL_BOOMERANG
        dw 0x9055,XL_NWAY or XL_EXTRA_SYNC, 0x9056,XL_NWAY or XL_EXTRA_SYNC
        dw 0x9058,XL_NWAY, 0x905a,0
        dw 0x9200,XL_NWAY, 0x9210,XL_NWAY, 0x9201,XL_NWAY
        dw 0x9800,XL_NWAY, 0x9805,XL_NWAY, 0x1201,XL_NWAY, 0x1202,XL_NWAY
        dw 0x7646,XL_NWAY, 0x4500,XL_NWAY, 0x5055,XL_EE8
        dw 0x5b57,XL_BOOMERANG or XL_EE8, 0x5057,XL_BOOMERANG or XL_EE8
        dw 0x6055,XL_NWAY or XL_CB_FUNCS or XL_EE8 or XL_MII_INVERT
        dw 0x6056,XL_NWAY or XL_CB_FUNCS or XL_EE_OFFSET or XL_MII_INVERT or XL_XCVR_POWER
        dw 0x5157,XL_NWAY or XL_CB_FUNCS or XL_EE8 or XL_LED_INVERT
        dw 0x5257,XL_NWAY or XL_CB_FUNCS or XL_EE8 or XL_MII_INVERT or XL_COLL_RESET
        dw 0x6560,XL_NWAY or XL_CB_FUNCS or XL_EE8 or XL_MII_INVERT or XL_LED_INVERT
        dw 0x6562,XL_NWAY or XL_CB_FUNCS or XL_EE8 or XL_MII_INVERT or XL_LED_INVERT
        dw 0x6564,XL_NWAY or XL_CB_FUNCS or XL_EE8 or XL_MII_INVERT or XL_COLL_RESET
xl_pci_end:

macro xl_read size, offset
        nic_port offset
        in      size,dx
end macro

macro xl_write size, offset
        nic_port offset
        out     dx,size
end macro

macro xl_command value
        mov     ax,value
        xl_write ax, XL_CMD
end macro

; AX = PCI device. RAX = matching entry, or zero.
xl_match:
        lea     rcx,[xl_pci_ids]
.next:
        cmp     ax,[rcx]
        je      .found
        add     rcx,4
        cmp     rcx,xl_pci_end
        jb      .next
        xor     eax,eax
        ret
.found:
        mov     rax,rcx
        ret

xl_init:
        app_enter
        mov     [xl_pci],ebx
        test    word [xl_flags],XL_EISA
        jnz     .reset
        call    net_pci_wake
        jc      .fail
.reset:
        call    xl_reset
        jc      .fail
        test    word [xl_flags],XL_VORTEX
        jnz     .vortex
        xl_command XL_SELECT
        mov     cx,16
        call    xl_eeprom
        jc      .fail
        test    al,0x20               ; full bus master for EtherLink XL
        jz      .fail
        jmp     .station
.vortex:
        test    word [xl_flags],XL_EISA
        jnz     .station
        call    vortex_latency
.station:
        xl_command XL_SELECT
        mov     ebp,10
.mac:
        mov     ecx,ebp
        call    xl_eeprom
        jc      .fail
        xchg    al,ah                 ; EEPROM stores MAC words in wire order
        mov     [net_mac+(rbp-10)*2],ax
        inc     ebp
        cmp     ebp,13
        jb      .mac
        test    byte [net_mac],1
        jnz     .fail
        mov     eax,[net_mac]
        or      ax,[net_mac+4]
        test    eax,eax
        jz      .fail

        mov     cx,13
        call    xl_eeprom
        jc      .fail
        test    ax,0x8000
        setnz   [xl_fixed_full]
        test    byte [xl_flags],XL_CB_FUNCS
        jz      .dma
        call    xl_cardbus_map
        test    eax,eax
        jz      .fail
.dma:
        xor     r15d,r15d
        test    word [xl_flags],XL_VORTEX
        jnz     .configure
        call    net_dma_base
        test    eax,eax
        jnz     .fail
        lea     rax,[rdx+net_tx_ring-net_rx_ring+XL_TX_COUNT*16-1]
        shr     rax,32
        jnz     .fail
        mov     [xl_dma],edx
.allocate:
        call    pmm_alloc_page
        test    eax,eax
        jnz     .free
        mov     [xl_pages+r15*4],edx
        inc     r15d
        cmp     r15d,XL_RX_COUNT
        jb      .allocate
.configure:
        mov     byte [xl_dead],0
        mov     byte [net_carrier_down],1
        call    xl_configure
        test    eax,eax
        jz      .free
        call    xl_media
        mov     eax,1
        jmp     .out
.free:
        test    r15d,r15d
        jz      .fail
        dec     r15d
        xor     ecx,ecx
        xchg    ecx,[xl_pages+r15*4]
        call    pmm_free_page
        jmp     .free
.fail:
        call    xl_cardbus_unmap
        xor     eax,eax
.out:
        app_leave
        ret

; Stop DMA before resetting or touching the shared ring workspace.
xl_reset:
        sub     rsp,40
        test    word [xl_flags],XL_EISA
        jnz     .command
        mov     ecx,[xl_pci]
        add     ecx,4
        call    pci_cfg_read
        movzx   edx,ax
        and     edx,not 4
        call    pci_cfg_write
        call    pci_cfg_read
        test    al,4
        jnz     .fail
.command:
        mov     ax,0x14               ; global reset, retain the EEPROM and PHY state
        call    xl_wait_command
        jmp     .out
.fail:
        mov     byte [net_dma_blocked],1
        stc
.out:
        lea     rsp,[rsp+40]
        ret

; AX command. Wait for the controller with a hardware-timed bound.
xl_wait_command:
        sub     rsp,40
        xl_write ax, XL_CMD
        mov     dword [rsp+32],100
.wait:
        xl_read ax, XL_CMD
        cmp     ax,0xffff
        je      .failed
        test    ax,XL_CMD_BUSY
        jz      .ready
        mov     ecx,1193
        call    pit_poll_delay
        jc      .failed
        dec     dword [rsp+32]
        jnz     .wait
.failed:
        stc
        jmp     .out
.ready:
        clc
.out:
        lea     rsp,[rsp+40]
        ret

; CX word index in window 0. Early cards have a six-bit EEPROM command.
xl_eeprom:
        sub     rsp,40
        mov     ax,0x80
        test    byte [xl_flags],XL_EE_OFFSET
        jz      .wide
        add     ax,0x30
.wide:
        test    byte [xl_flags],XL_EE8
        jz      .read
        mov     ax,0x230
.read:
        add     ax,cx
        xl_write ax, 0x0a
        mov     dword [rsp+32],12
.wait:
        mov     ecx,194               ; 162 us before sampling the EEPROM
        call    pit_poll_delay
        jc      .failed
        xl_read ax, 0x0a
        test    ax,0x8000
        jz      .done
        dec     dword [rsp+32]
        jnz     .wait
.failed:
        stc
        jmp     .out
.done:
        xl_read ax, 0x0c
        clc
.out:
        lea     rsp,[rsp+40]
        ret

xl_configure:
        app_enter
        mov     ax,XL_TX_RESET
        call    xl_wait_command
        jc      .fail
        mov     ax,XL_RX_RESET
        call    xl_wait_command
        jc      .fail
        xl_command XL_IRQ_MASK
        xl_command XL_STATUS_MASK
        xl_command XL_STATS_DISABLE
        xl_command XL_ACK or 0x7ff
        xl_command XL_SELECT or 2
        xor     ecx,ecx
.station:
        mov     ax,[net_mac+rcx]
        mov     dx,[net_iobase]
        add     dx,cx
        out     dx,ax
        add     dx,6
        xor     eax,eax
        out     dx,ax
        add     ecx,2
        cmp     ecx,6
        jb      .station
        call    xl_cardbus_power
        call    xl_select_media

        mov     byte [xl_media_sampled],0
        mov     byte [net_tx_busy],0
        test    word [xl_flags],XL_VORTEX
        jnz     .fifo
        mov     ebp,[xl_dma]
        lea     rdi,[net_rx_ring]
        lea     edx,[rbp+16]
        xor     ecx,ecx
.ring:
        mov     eax,[xl_pages+rcx*4]
        mov     [rdi],edx
        mov     dword [rdi+4],0
        mov     [rdi+8],eax
        mov     dword [rdi+12],XL_LAST_FRAG or NET_FRAME_CAP
        add     edx,16
        add     rdi,16
        inc     ecx
        cmp     ecx,XL_RX_COUNT
        jb      .ring
        mov     [rdi-16],ebp
        mov     dword [xl_rx_slot],0
        mov     dword [xl_tx_slot],0
        mov     dword [xl_tx_last],0
        mov     dword [xl_tx_pending],0
        mov     byte [xl_tx_fault],0
        xor     eax,eax
        xl_write eax, XL_DOWN_LIST
        test    byte [xl_flags],XL_BOOMERANG
        jz      .enable_dma
        mov     al,NET_FRAME_CAP shr 8
        xl_write al, XL_TX_FREE
.enable_dma:
        mov     ecx,[xl_pci]
        add     ecx,4
        call    pci_cfg_read
        movzx   edx,ax
        or      edx,4
        call    pci_cfg_write
        call    pci_cfg_read
        test    al,4
        jz      .fail
        xl_command XL_RX_EARLY or (NET_FRAME_CAP shr 2)
        mov     eax,0x20
        xl_write eax, XL_PACKET_STATUS
        sfence
        mov     eax,ebp
        xl_write eax, XL_UP_LIST
        mov     r12d,XL_STATUS_MASK or 0x606
        jmp     .enable
.fifo:
        mov     dword [vortex_tx_pending],0
        xl_command VORTEX_TX_THRESHOLD or (NET_FRAME_CAP shr 2)
        mov     r12d,XL_STATUS_MASK or 0x01e
.enable:
        xl_command XL_RX_FILTER or 5   ; station and broadcast
        xl_command XL_RX_ENABLE
        xl_command XL_TX_ENABLE
        xl_command r12w
        call    xl_cardbus_ack
        mov     eax,1
        jmp     .out
.fail:
        xor     eax,eax
.out:
        app_leave
        ret

xl_select_media:
        app_enter
        xl_command XL_SELECT or 3
        xl_read eax, 0
        mov     ebx,eax
        xl_read ax, 8
        mov     [xl_media_options],al
        mov     ecx,ebx
        shr     ecx,20
        and     ecx,15
        test    ebx,1 shl 24
        jz      .configured
        test    byte [xl_flags],XL_NWAY
        mov     ecx,8
        jnz     .apply
        mov     byte [xl_media_port],9  ; start at the front of the table
        call    xl_next_media
        jmp     .out
.configured:
        cmp     ecx,9
        ja      .fallback
        cmp     ecx,7
        jne     .apply
.fallback:
        xor     ecx,ecx
.apply:
        call    xl_apply_media
.out:
        app_leave
        ret

; ECX transceiver index. Preserve the FIFO allocation bits in InternalConfig.
xl_apply_media:
        sub     rsp,40
        mov     [xl_media_port],cl
        xl_command XL_SELECT or 3
        xl_read eax, 0
        and     eax,not (15 shl 20)
        mov     r8d,ecx
        shl     r8d,20
        or      eax,r8d
        xl_write eax, 0
        xl_command XL_SELECT or 4
        xl_read ax, 10
        and     ax,not 0x00c8
        or      ax,[xl_media_bits+rcx*2]
        xl_write ax, 10
        mov     eax,23 shl 11          ; StopCoax
        cmp     ecx,3
        jne     .coax
        mov     eax,2 shl 11           ; StartCoax
.coax:
        xl_write ax, XL_CMD
        mov     byte [xl_phy],-1
        test    byte [xl_mii_ports+rcx],1
        jz      .fixed
        call    xl_find_phy
        jmp     .out
.fixed:
        movzx   eax,byte [xl_fixed_full]
        call    xl_duplex
.out:
        add     rsp,40
        ret

; Try the next supported transceiver, in the original chip media order.
xl_next_media:
        movzx   r8d,byte [xl_media_port]
        mov     r9d,6
.next:
        movzx   ecx,byte [xl_media_next+r8]
        mov     r8d,ecx
        mov     al,[xl_media_mask+rcx]
        test    al,[xl_media_options]
        jnz     xl_apply_media
        dec     r9d
        jnz     .next
        xor     ecx,ecx
        jmp     xl_apply_media

xl_media_bits: dw 0x00c0,8,0x00c0,0,0x0080,0x0080,0,0,0,0
xl_media_next: db 3,4,3,1,5,6,0,4,4,4
xl_media_mask: db 8,0x20,0,0x10,2,4,0x41,0,0x41,0x41
xl_mii_ports:  db 0,0,0,0,0,0,1,0,1,1

xl_find_phy:
        app_enter
        mov     ebx,24                 ; internal PHY, notably on 3c905CX
        mov     esi,32
.scan:
        mov     [xl_phy],bl
        mov     al,1
        call    xl_mdio_read
        cmp     eax,0xffff
        je      .next
        test    eax,eax
        jnz     .found
.next:
        inc     ebx
        and     ebx,31
        dec     esi
        jnz     .scan
        mov     byte [xl_phy],-1
        jmp     .out
.found:
        ; drivers/ethernet/3c59x.asm try_phy: advertise 10/100 and restart
        ; incomplete auto-negotiation once on discovery. Preserve a working
        ; link and leave forced speed, loopback and resetting PHYs alone.
        mov     esi,eax
        and     eax,0x2d               ; complete, AN capable, link, extended
        cmp     eax,9
        jne     .out
        shr     esi,6
        and     esi,0x01e0             ; BMSR 11..14 -> ANAR 5..8
        jz      .out
        xor     eax,eax
        call    xl_mdio_read
        mov     ebx,eax
        and     eax,0xd000
        cmp     eax,0x1000
        jne     .out
        mov     al,4
        call    xl_mdio_read
        cmp     eax,0xffff
        je      .out
        mov     ecx,eax
        or      ecx,esi                ; keep pause and selector fields
        mov     al,4
        call    xl_mdio_write
        mov     ecx,ebx
        and     ecx,not 0x0c00         ; leave isolation and power-down
        or      ecx,0x1200
        xor     eax,eax
        call    xl_mdio_write          ; xl_media polls completion asynchronously
.out:
        app_leave
        ret

; AL Clause 22 register. Preamble and 15-bit read command MSB first.
xl_mdio_read:
        movzx   r8d,al
        movzx   eax,byte [xl_phy]
        shl     eax,5
        or      r8d,eax
        or      r8d,0x5800
        shl     r8d,17
        mov     r10d,15
        sub     rsp,40
        call    xl_mdio_send
        add     rsp,40
        xor     r8d,r8d
        mov     ecx,19
.data:
        xor     eax,eax
        xl_write ax, 8
        xl_read ax, 8
        shr     eax,2                  ; DATA moves to carry
        adc     r8d,r8d
        mov     ax,1
        xl_write ax, 8
        xl_read ax, 8
        dec     ecx
        jnz     .data
        xor     eax,eax
        xl_write ax, 8
        mov     eax,0xffff
        test    r8d,0x20000
        jnz     .out
        shr     r8d,1
        movzx   eax,r8w
.out:
        ret

; AL = Clause 22 register, CX = value. Drive start 01, opcode 01,
; PHY and register, turnaround 10, then all 16 data bits including bit 0.
xl_mdio_write:
        movzx   r8d,al
        shl     r8d,18
        movzx   eax,byte [xl_phy]
        shl     eax,23
        or      r8d,eax
        or      r8d,0x50020000
        movzx   ecx,cx
        or      r8d,ecx
        mov     r10d,32
        sub     rsp,40
        call    xl_mdio_send
        xor     eax,eax
        xl_write ax, 8                 ; release MDIO
        add     rsp,40
        ret

; R8D = left-aligned command, R10D = bit count. Preserve the extended
; preamble required by early XL adapters for writes as well as reads.
xl_mdio_send:
        xl_command XL_SELECT or 4
        mov     ecx,32
        test    byte [xl_flags],XL_EXTRA_SYNC
        jz      .sync
        add     ecx,32
.sync:
        mov     ax,6
        xl_write ax, 8
        xl_read ax, 8                 ; bus read provides MDIO clock spacing
        mov     ax,7
        xl_write ax, 8
        xl_read ax, 8
        dec     ecx
        jnz     .sync
        mov     ecx,r10d
.header:
        xor     eax,eax
        test    r8d,0x80000000
        setnz   al
        lea     eax,[rax*2+4]
        mov     r9d,eax
        xl_write ax, 8
        xl_read ax, 8
        lea     eax,[r9+1]
        xl_write ax, 8
        xl_read ax, 8
        shl     r8d,1
        dec     ecx
        jnz     .header
        ret

; EAX nonzero enables full duplex, leaving the remaining MAC bits intact.
xl_duplex:
        mov     r8d,eax
        xl_command XL_SELECT or 3
        xl_read ax, 6
        and     ax,not 0x20
        test    r8d,r8d
        jz      .apply
        or      ax,0x20
.apply:
        xl_write ax, 6
        ret

xl_media:
        sub     rsp,40
        mov     rax,[irq_tick_count]
        add     rax,3*IRQ_TICK_HZ       ; leave time for autonegotiation
        mov     [xl_media_due],rax
        movzx   ecx,byte [xl_media_port]
        test    byte [xl_mii_ports+rcx],1
        jz      .fixed
        cmp     byte [xl_phy],-1
        jne     .phy
        call    xl_find_phy
        cmp     byte [xl_phy],-1
        je      .down
.phy:
        lea     rcx,[xl_mdio_read]
        call    net_mii_media
        test    eax,eax
        jz      .down
        shr     eax,1
        call    xl_duplex
        jmp     .up
.fixed:
        cmp     ecx,1                 ; AUI and BNC have no link beat
        je      .up
        cmp     ecx,3
        je      .up
        xl_command XL_SELECT or 4
        xl_read ax, 10
        test    ax,0x0800
        jnz     .up
.down:
        cmp     byte [xl_media_sampled],0
        je      .down_state
        xl_command XL_SELECT or 3
        xl_read eax, 0
        test    eax,1 shl 24
        jz      .down_state
        test    byte [xl_flags],XL_NWAY
        jnz     .down_state
        call    xl_next_media
.down_state:
        mov     ecx,1
        jmp     .carrier
.up:
        xor     ecx,ecx
.carrier:
        mov     byte [xl_media_sampled],1
        call    net_set_carrier
        add     rsp,40
        ret

xl_send:
        cmp     byte [net_carrier_down],0
        jne     .out
        test    word [xl_flags],XL_VORTEX
        jnz     vortex_send
        cmp     byte [net_tx_busy],0
        jne     .out
        app_enter
        mov     ebx,[xl_tx_slot]
        mov     edi,[xl_pages+rbx*4]
        add     edi,XL_TX_OFFSET
        mov     r8d,ebx
        shl     r8d,4
        lea     r9,[net_tx_ring+r8]
        add     r8d,[xl_dma]
        add     r8d,net_tx_ring-net_rx_ring
        mov     dword [r9],0          ; DPD chain ends at a null next pointer
        mov     eax,ecx
        or      eax,0x80000000
        mov     [r9+4],eax
        mov     [r9+8],edi
        mov     eax,ecx
        or      eax,XL_LAST_FRAG
        mov     [r9+12],eax
        lea     rsi,[net_tx_frame]
        cld
        rep     movsb
        sfence
        cmp     dword [xl_tx_pending],0
        je      .first
        ; boomerang_transmit: stall before updating the previous tail.
        ; If it drained while stalling, the adapter needs a new list pointer.
        xl_command XL_DOWN_STALL
        mov     ecx,6000
.wait:
        xl_read ax, XL_CMD
        test    ax,XL_CMD_BUSY
        jz      .link
        pause
        loop    .wait
        mov     byte [xl_tx_fault],1
        mov     byte [net_tx_busy],1
        jmp     .leave
.link:
        dec     ebx
        and     ebx,XL_TX_COUNT-1
        shl     ebx,4
        mov     [net_tx_ring+rbx],r8d
        sfence
        xl_read eax, XL_DOWN_LIST
        test    eax,eax
        jnz     .unstall
        mov     eax,r8d
        xl_write eax, XL_DOWN_LIST
.unstall:
        xl_command XL_DOWN_UNSTALL
        jmp     .posted
.first:
        mov     eax,r8d
        xl_write eax, XL_DOWN_LIST
.posted:
        nic_tx_submit xl_tx_slot, xl_tx_pending, XL_TX_COUNT, xl_tx_due, XL_TX_TIMEOUT
.leave:
        app_leave
.out:
        ret

xl_reap:
        test    word [xl_flags],XL_VORTEX
        jz      .dma
        cmp     byte [net_tx_busy],0
        je      .out
        xl_read al, XL_TX_STATUS
        test    al,0x3c
        jnz     .out
        jmp     vortex_reap
.dma:
        cmp     dword [xl_tx_pending],0
        je      .out
        cmp     byte [xl_tx_fault],0
        jne     .out
        xl_read al, XL_TX_STATUS
        test    al,0x3c
        jnz     .out
        ; DnListPtr identifies the descriptor still owned by the adapter.
        ; Zero means the whole chain reached the FIFO.
        xl_read eax, XL_DOWN_LIST
        mov     ecx,[xl_tx_pending]
        test    eax,eax
        jz      .complete
        sub     eax,[xl_dma]
        sub     eax,net_tx_ring-net_rx_ring
        cmp     eax,XL_TX_COUNT*16
        jae     .invalid
        test    al,15
        jnz     .invalid
        shr     eax,4
        sub     eax,[xl_tx_last]
        and     eax,XL_TX_COUNT-1
        jz      .out
        cmp     eax,ecx
        jae     .invalid
        mov     ecx,eax
.complete:
        lfence
        add     qword [net_tx_packets],rcx
        add     [xl_tx_last],ecx
        and     dword [xl_tx_last],XL_TX_COUNT-1
        sub     [xl_tx_pending],ecx
        mov     byte [net_tx_busy],0
        mov     rax,[irq_tick_count]
        add     rax,XL_TX_TIMEOUT
        mov     [xl_tx_due],rax
.out:
        ret
.invalid:
        mov     byte [xl_tx_fault],1
        mov     byte [net_tx_busy],1
        ret

xl_pump:
        app_enter
        cmp     byte [xl_dead],0
        jne     .out
        xl_read ax, XL_CMD
        movzx   r15d,ax
        test    ax,XL_HOST_ERROR
        jnz     .recover
        mov     ebp,31
.tx_status:
        xl_read al, XL_TX_STATUS
        test    al,al
        jz      .reap
        and     al,0x3c
        jnz     .tx_error
        xor     eax,eax
        xl_write al, XL_TX_STATUS
        dec     ebp
        jnz     .tx_status
        jmp     .reap
.tx_error:
        cmp     al,8                  ; maximum collisions on affected CardBus revisions
        jne     .recover
        test    word [xl_flags],XL_COLL_RESET
        jz      .recover
        xor     eax,eax
        xl_write al, XL_TX_STATUS
        mov     ax,XL_TX_RESET or 0x0108 ; restart the interface without resetting download
        call    xl_wait_command
        jc      .recover
        xl_command XL_TX_ENABLE
.reap:
        call    xl_reap
        mov     rax,[irq_tick_count]
        test    word [xl_flags],XL_VORTEX
        jnz     .fifo_deadline
        cmp     byte [xl_tx_fault],0
        jne     .recover
        cmp     dword [xl_tx_pending],0
        jmp     .deadline
.fifo_deadline:
        cmp     byte [net_tx_busy],0
.deadline:
        je      .media
        cmp     rax,[xl_tx_due]
        jae     .recover
.media:
        cmp     rax,[xl_media_due]
        jb      .rx
        call    xl_media
.rx:
        test    word [xl_flags],XL_VORTEX
        jnz     .fifo
        xl_command XL_ACK or 0x601
        test    r15d,0x605
        jz      .receive
        call    xl_cardbus_ack
.receive:
        mov     ebx,XL_RX_COUNT
.next:
        mov     r12d,[xl_rx_slot]
        mov     eax,r12d
        shl     eax,4
        lea     r13,[net_rx_ring+rax]
        mov     ecx,[r13+4]
        test    ecx,XL_RX_DONE
        jz      .unstall
        lfence
        test    ecx,XL_RX_ERROR
        jnz     .release
        and     ecx,0x1fff
        cmp     ecx,14
        jb      .release
        cmp     ecx,NET_FRAME_CAP
        ja      .release
        mov     esi,[xl_pages+r12*4]
        inc     qword [net_rx_packets]
        call    net_receive
.release:
        sfence
        mov     dword [r13+4],0
        inc     r12d
        and     r12d,XL_RX_COUNT-1
        mov     [xl_rx_slot],r12d
        dec     ebx
        jnz     .next
.unstall:
        cmp     ebx,XL_RX_COUNT
        je      .out
        sfence
        xl_command XL_UP_UNSTALL
        jmp     .out
.fifo:
        call    vortex_receive
        test    eax,eax
        jnz     .out
.recover:
        mov     ecx,1
        call    net_set_carrier
        call    xl_reset
        jc      .dead
        call    xl_configure
        test    eax,eax
        jz      .dead
        call    xl_media
        jmp     .out
.dead:
        mov     byte [xl_dead],1
        mov     byte [net_tx_busy],0
.out:
        app_leave
        ret

include '3c59x-cardbus.inc'
include '3c59x-vortex.inc'
include '3c59x-eisa.inc'
