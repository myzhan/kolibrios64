; NVIDIA nForce Ethernet. Native port of drivers/ethernet/forcedeth.asm
; Copyright 2008 shurf, KolibriOS team 2004-2024. GPL-2.0.
; Only one interface can bind. Reuse the first page of the Intel MMIO window.
NVNET_BASE = I8254X_VA
NVNET_TX_COUNT = 4               ; forcedeth.asm TX_RING
NVNET_TX_TIMEOUT = 6*IRQ_TICK_HZ
NVNET_BUFFER = net_tx_ring + 256
if 256 + NVNET_TX_COUNT*NET_FRAME_CAP > NET_Q_PAGES*4096
        err 'nForce transmit buffers exceed DMA area'
end if
NVNET_OWN = 0x80000000
NVNET_ERROR = 0x40000000
NVNET_V2 = 0x2500
; FORCEDETH entries in programs/network/netcfg/drivers.inc.
nvnet_ids:
        dw 0x01c3,0x0066,0x00d6,0x0086,0x008c,0x00e6,0x00df,0x0056
        dw 0x0057,0x0037,0x0038,0x0268,0x0269,0x0372,0x0373
        dw 0x03e5,0x03e6,0x03ee,0x03ef,0x0450,0x0451,0x0452,0x0453
        dw 0x054c,0x054d,0x054e,0x054f,0x07dc,0x07dd,0x07de,0x07df
        dw 0x0760,0x0761,0x0762,0x0763,0x0ab0,0x0ab1,0x0ab2,0x0ab3
        dw 0x0d7d
NVNET_COUNT = ($-nvnet_ids)/2

nvnet_init:
        app_enter
        mov     [nvnet_pci],ebx
        call    net_pci_wake
        jc      .fail
        mov     ecx,0x10
        mov     edx,0x10
        mov     r8d,4096
        call    pci_find_memory_bar
        test    rdx,rdx
        jz      .fail
        mov     rcx,NVNET_BASE
        call    vmm_map_mmio
        test    eax,eax
        jnz     .fail
        mov     rdi,NVNET_BASE
        mov     dword [rdi+4],0
        mov     dword [rdi+0x200],0
        mov     dword [nvnet_desc],NVNET_V2
        mov     dword [nvnet_rx_valid],0x20000000
        mov     dword [nvnet_tx_flags],0xa0800000
        mov     dword [nvnet_len_mask],0x3fff
        movzx   eax,word [nvnet_id]
        cmp     ax,0x01c3
        je      .v1
        cmp     ax,0x0066
        je      .v1
        cmp     ax,0x00d6
        jne     .power
.v1:
        mov     dword [nvnet_desc],0
        mov     dword [nvnet_rx_valid],0x10000
        mov     dword [nvnet_tx_flags],0x81010000
        mov     dword [nvnet_len_mask],0xffff
        cmp     ax,0x01c3
        jne     .mac
        mov     dword [nvnet_tx_flags],0x80010000
        jmp     .mac
.power:
        cmp     ax,0x0268
        jb      .mac
        and     dword [rdi+0x600],not 0xf11
        cmp     ax,0x0269
        ja      .mac
        lea     ecx,[rbx+8]
        call    pci_cfg_read
        cmp     al,0xa3
        jb      .mac
        or      dword [rdi+0x600],1
.mac:
        ; forcedeth.asm read_mac: 03e5 and newer present the factory
        ; address in wire order. Validate the decoded first octet on both.
        mov     eax,[rdi+0xa8]
        mov     ecx,[rdi+0xac]
        cmp     word [nvnet_id],0x03e5
        jb      .reversed
        mov     [net_mac],eax
        mov     [net_mac+4],cx
        jmp     .validate
.reversed:
        bswap   eax
        xchg    cl,ch
        mov     [net_mac],cx
        mov     [net_mac+2],eax
.validate:
        test    byte [net_mac],1
        jnz     .unmap
        movzx   ecx,word [net_mac+4]
        or      ecx,[net_mac]
        jz      .unmap
        or      dword [rdi+0x26c],0x8000
        mov     ecx,11932
        call    pit_poll_delay
        jc      .unmap
        or      dword [rdi+0x26c],0x100
        mov     dword [rdi+0x18c],0x105
        call    nvnet_phy_init
        test    eax,eax
        jz      .unmap
        call    net_dma_base
        test    eax,eax
        jnz     .unmap
        lea     rax,[rdx+net_rx_frames-net_rx_ring+NET_RX_COUNT*NET_FRAME_CAP-1]
        shr     rax,32
        jnz     .unmap
        mov     [nvnet_dma],edx
        mov     byte [nvnet_dead],0
        call    nvnet_restart
        test    eax,eax
        jnz     .out
.unmap:
        mov     rcx,NVNET_BASE
        call    vmm_unmap_page
.fail:
        xor     eax,eax
.out:
        app_leave
        ret

; AL = register, DX = data for a write. All waits are bounded.
nvnet_mdio_write:
        movzx   eax,al
        or      eax,0x400
        jmp     nvnet_mdio
nvnet_mdio_read:
        movzx   eax,al
nvnet_mdio:
        mov     r10,NVNET_BASE
        mov     ecx,20000
.idle:
        test    dword [r10+0x190],0x8000
        jz      .issue
        pause
        loop    .idle
        jmp     .error
.issue:
        mov     dword [r10+0x180],15
        movzx   ecx,byte [nvnet_phy]
        shl     ecx,5
        or      eax,ecx
        test    eax,0x400
        jz      .command
        movzx   edx,dx
        mov     [r10+0x194],edx
.command:
        mov     [r10+0x190],eax
        mov     ecx,20000
.wait:
        test    dword [r10+0x190],0x8000
        jz      .data
        pause
        loop    .wait
.error:
        mov     eax,-1
        ret
.data:
        test    byte [r10+0x180],1
        jnz     .error
        mov     eax,[r10+0x194]
        movzx   eax,ax
        ret

nvnet_phy_init:
        app_enter
        mov     ebx,1
.scan:
        mov     [nvnet_phy],bl
        mov     al,2
        call    nvnet_mdio_read
        dec     eax
        cmp     eax,0xfffe
        jae     .next
        lea     esi,[rax+1]
        mov     al,3
        call    nvnet_mdio_read
        cmp     eax,0xffff
        jb      .found
.next:
        inc     ebx
        and     ebx,31
        cmp     ebx,1
        jne     .scan
        jmp     .fail
.found:
        and     esi,0x3ff
        shl     esi,6
        shr     eax,10
        or      eax,esi
        mov     [nvnet_oui],eax
        xor     eax,eax
        mov     edx,0x8000
        call    nvnet_mdio_write
        test    eax,eax
        js      .fail
        mov     ebx,500
.reset:
        mov     ecx,1194
        call    pit_poll_delay
        jc      .fail
        xor     eax,eax
        call    nvnet_mdio_read
        test    ax,0x8000
        jz      .advertise
        dec     ebx
        jnz     .reset
        jmp     .fail
.advertise:
        mov     al,4
        call    nvnet_mdio_read
        cmp     eax,0xffff
        jae     .fail
        or      eax,0xde1
        mov     edx,eax
        mov     al,4
        call    nvnet_mdio_write
        test    eax,eax
        js      .fail
        mov     byte [nvnet_gigabit],0
        mov     al,1
        call    nvnet_mdio_read
        cmp     eax,0xffff
        jae     .fail
        test    ax,0x100
        jz      .cicada
        mov     al,9
        call    nvnet_mdio_read
        cmp     eax,0xffff
        jae     .fail
        and     eax,not 0x300
        test    dword [rdi+0xc0],0x10000000
        jz      .gig
        or      eax,0x200
        mov     byte [nvnet_gigabit],1
.gig:
        mov     edx,eax
        mov     al,9
        call    nvnet_mdio_write
        test    eax,eax
        js      .fail
.cicada:
        cmp     dword [nvnet_oui],0x03f1
        jne     .restart
        test    dword [rdi+0xc0],0x10000000
        jz      .revision
        mov     al,0x17
        call    nvnet_mdio_read
        cmp     eax,0xffff
        jae     .fail
        and     eax,0x1ff
        or      eax,0x1200
        mov     edx,eax
        mov     al,0x17
        call    nvnet_mdio_write
        test    eax,eax
        js      .fail
        mov     al,0x1c
        call    nvnet_mdio_read
        cmp     eax,0xffff
        jae     .fail
        or      eax,4
        mov     edx,eax
        mov     al,0x1c
        call    nvnet_mdio_write
        test    eax,eax
        js      .fail
.revision:
        mov     al,0x16
        call    nvnet_mdio_read
        cmp     eax,0xffff
        jae     .fail
        or      eax,0x2000
        mov     edx,eax
        mov     al,0x16
        call    nvnet_mdio_write
        test    eax,eax
        js      .fail
.restart:
        mov     edx,0x1200
        xor     eax,eax
        call    nvnet_mdio_write
        test    eax,eax
        js      .fail
        mov     eax,1
        jmp     .out
.fail:
        xor     eax,eax
.out:
        app_leave
        ret

; Quiesce both engines and turn off PCI mastering before recycling any slot.
nvnet_restart:
        app_enter
        mov     rdi,NVNET_BASE
        mov     ebx,[nvnet_pci]
        mov     dword [rdi+4],0
        mov     dword [rdi+0x84],0
        mov     dword [rdi+0x94],0
        mov     eax,[rdi+0x98]
        lea     ecx,[rbx+4]
        call    pci_cfg_read
        movzx   edx,ax
        and     edx,not 4
        call    pci_cfg_write
        call    pci_cfg_read
        test    al,4
        jnz     .blocked
        mov     esi,[nvnet_desc]
        mov     eax,esi
        or      eax,0x14
        mov     [rdi+0x144],eax
        mov     eax,[rdi+0x144]
        cmp     word [nvnet_id],0x0268
        jb      .delay
        mov     dword [rdi+0x3c],0xf3
        mov     eax,[rdi+0x3c]
        mov     ecx,65
        call    net_delay_us
        jc      .fail
        mov     dword [rdi+0x3c],0
        mov     eax,[rdi+0x3c]
.delay:
        mov     ecx,65
        call    net_delay_us
        jc      .fail
        mov     eax,esi
        or      eax,4
        mov     [rdi+0x144],eax
        mov     ecx,20000
.idle:
        mov     eax,[rdi+0x88]
        or      eax,[rdi+0x98]
        test    al,1
        jz      .rings
        pause
        loop    .idle
        jmp     .fail
.rings:
        mov     ebp,[nvnet_dma]
        lea     edx,[rbp+net_rx_frames-net_rx_ring]
        lea     r8,[net_rx_ring]
        mov     ecx,NET_RX_COUNT
.rx:
        mov     [r8],edx
        mov     dword [r8+4],NVNET_OWN or NET_FRAME_CAP
        add     edx,NET_FRAME_CAP
        add     r8,8
        loop    .rx
        lea     r8,[net_tx_ring]
        lea     edx,[rbp+NVNET_BUFFER-net_rx_ring]
        mov     ecx,NVNET_TX_COUNT
.tx:
        mov     [r8],edx
        mov     dword [r8+4],0
        add     edx,NET_FRAME_CAP
        add     r8,8
        loop    .tx
        mov     dword [nvnet_rx],0
        mov     dword [nvnet_tx],0
        mov     dword [nvnet_tx_last],0
        mov     dword [nvnet_tx_pending],0
        mov     byte [net_tx_busy],0
        sfence
        mov     dword [rdi+0x188],0
        mov     dword [rdi+0x10c],0
        mov     dword [rdi+8],0
        mov     [rdi+0x104],ebp
        lea     eax,[rbp+net_tx_ring-net_rx_ring]
        mov     [rdi+0x100],eax
        mov     dword [rdi+0x108],((NET_RX_COUNT-1) shl 16) or (NVNET_TX_COUNT-1)
        mov     dword [rdi+0x110],0x103e8
        mov     dword [rdi+0x13c],0x200010
        mov     [rdi+0x144],esi
        mov     eax,[rdi+0x144]         ; drain posted descriptor-mode write
        or      esi,2
        mov     [rdi+0x144],esi
        ; Some revisions never report setup complete. Like the 32-bit
        ; driver, allow a bounded settling period before programming MII.
        mov     r12d,500
.setup:
        test    dword [rdi+0x130],0x80000000
        jnz     .settled
        mov     ecx,100
        call    net_delay_us
        jc      .fail
        dec     r12d
        jnz     .setup
.settled:
        mov     dword [rdi+0x184],0
        mov     dword [rdi+0x180],15
        mov     dword [rdi+0x80],0x3b0f3e
        mov     eax,[rdi+0x88]
        mov     [rdi+0x88],eax
        mov     eax,[rdi+0x98]
        mov     [rdi+0x98],eax
        mov     dword [rdi+0x90],NET_FRAME_CAP
        rdtsc
        and     eax,255
        or      eax,0x7f00
        mov     [rdi+0x9c],eax
        mov     dword [rdi+0xa0],0x16070f
        mov     dword [rdi+0xa4],0x16
        mov     dword [rdi+0x0c],970
        mov     dword [rdi+8],3
        movzx   eax,byte [nvnet_phy]
        shl     eax,24
        or      eax,0x140000
        mov     [rdi+0x188],eax
        mov     dword [rdi+0x18c],0x105
        mov     dword [rdi+0x184],8
        mov     dword [rdi+0x200],0x7770
        mov     dword [rdi],0x1ff
        mov     eax,[net_mac]
        mov     [rdi+0xa8],eax
        movzx   eax,word [net_mac+4]
        mov     [rdi+0xac],eax
        mov     dword [rdi+0xb0],1
        mov     dword [rdi+0xb4],0
        mov     dword [rdi+0xb8],0
        mov     dword [rdi+0xbc],0
        mov     dword [rdi+0x8c],0x7f0028
        lea     ecx,[rbx+4]
        call    pci_cfg_read
        movzx   edx,ax
        or      edx,4
        call    pci_cfg_write
        call    pci_cfg_read
        test    al,4
        jz      .fail
        mov     dword [nvnet_media_mode],-1     ; reset invalidates the cached mode
        call    nvnet_media
        ; Initial bind runs with interrupts off. On a watchdog restart,
        ; restore the existing PCI route only after all slots are valid.
        cmp     dword [pci_intx_index],0
        jne     .rearm
        cmp     dword [pci_msi_function],0
        je      .start
.rearm:
        mov     rdx,rdi
        call    nvnet_irq_enable
        je      .start
        call    net_irq_stop
        mov     rdi,NVNET_BASE
.start:
        mov     dword [rdi+0x84],1
        mov     dword [rdi+0x94],1
        mov     eax,1
        jmp     .out
.blocked:
        mov     byte [net_dma_blocked],1
.fail:
        mov     byte [nvnet_dead],1
        mov     byte [net_tx_busy],0
        mov     ecx,1
        call    net_set_carrier
        xor     eax,eax
.out:
        app_leave
        ret

nvnet_media:
        app_enter
        mov     rdi,NVNET_BASE
        mov     rax,[irq_tick_count]
        add     rax,IRQ_TICK_HZ
        mov     [nvnet_link_due],rax
        lea     rcx,[nvnet_mdio_read]
        movzx   edx,byte [nvnet_gigabit]
        call    net_mii_media_caps
        ; forcedeth.asm update_linkspeed / set_speed. With carrier down,
        ; program 10 half-duplex while keeping the network stack offline.
        xor     r12d,r12d
        test    eax,eax
        jnz     .mode
        inc     r12d
        mov     eax,1
        mov     edx,10
.mode:
        lea     r8d,[rdx*4+rax]        ; Mbps and MII duplex code
        cmp     [nvnet_media_mode],r8d
        je      .carrier
        mov     ecx,[rdi+0xc0]
        and     ecx,not 0x103
        mov     esi,0x3b0f3c
        cmp     eax,2
        je      .speed
        or      ecx,0x100
        or      esi,2
.speed:
        mov     eax,0x103e8
        mov     ebx,0x7400
        cmp     edx,100
        jb      .apply
        mov     eax,0x10064
        mov     ebx,0x2d00
        cmp     edx,1000
        jae     .gig
        or      ecx,1
        jmp     .apply
.gig:
        or      ecx,2
        mov     eax,0x10032
        mov     ebx,0x7f00
.apply:
        cmp     byte [nvnet_gigabit],0
        je      .interface
        mov     edx,[rdi+0x9c]
        and     edx,not 0x3ff00
        or      edx,ebx
        mov     [rdi+0x9c],edx
.interface:
        mov     [rdi+0xc0],ecx
        mov     [rdi+0x80],esi
        mov     edx,[rdi]              ; pci_push before and after LinkSpeed
        mov     [rdi+0x110],eax
        mov     edx,[rdi]
        mov     [nvnet_media_mode],r8d
.carrier:
        mov     ecx,r12d
        call    net_set_carrier
        app_leave
        ret

nvnet_send:
        cmp     byte [net_carrier_down],0
        jne     .out
        cmp     byte [nvnet_dead],0
        jne     .out
        cmp     byte [net_tx_busy],0
        jne     .out
        app_enter
        mov     eax,[nvnet_tx]
        lea     r8,[net_tx_ring+rax*8]
        test    dword [r8+4],NVNET_OWN
        jnz     .owned
        mov     edx,ecx
        dec     edx                     ; TX encodes the last byte index
        or      edx,[nvnet_tx_flags]
        lea     rsi,[net_tx_frame]
        imul    edi,eax,NET_FRAME_CAP
        lea     rdi,[NVNET_BUFFER+rdi]
        cld
        rep     movsb
        sfence
        mov     [r8+4],edx
        sfence
        nic_tx_submit nvnet_tx, nvnet_tx_pending, NVNET_TX_COUNT, nvnet_due, NVNET_TX_TIMEOUT
        mov     rdi,NVNET_BASE
        mov     eax,[nvnet_desc]
        or      eax,1
        mov     [rdi+0x144],eax
.owned:
        app_leave
.out:
        ret

; Original last_tx loop. Both descriptor formats use the same ownership
; and summary error bits. An errored completion still frees its buffer.
nvnet_reap:
        cmp     dword [nvnet_tx_pending],0
        je      .out
        mov     eax,[nvnet_tx_last]
        lea     rdx,[net_tx_ring]
        mov     eax,[rdx+rax*8+4]
        test    eax,NVNET_OWN
        jnz     .out
        lfence
        test    eax,NVNET_ERROR
        jnz     .next
        inc     qword [net_tx_packets]
.next:
        nic_tx_retire nvnet_tx_last, nvnet_tx_pending, NVNET_TX_COUNT, nvnet_due, NVNET_TX_TIMEOUT
        jmp     nvnet_reap
.out:
        ret

nvnet_pump:
        app_enter
        cmp     byte [nvnet_dead],0
        jne     .out
        call    nvnet_reap
        mov     rax,[irq_tick_count]
        cmp     dword [nvnet_tx_pending],0
        je      .media
        cmp     rax,[nvnet_due]
        jb      .media
        call    nvnet_restart
        jmp     .out
.media:
        cmp     rax,[nvnet_link_due]
        jb      .rx
        call    nvnet_media
.rx:
        mov     ebx,NET_RX_COUNT
.next:
        mov     r12d,[nvnet_rx]
        lea     r13,[net_rx_ring]
        lea     r13,[r13+r12*8]
        mov     ecx,[r13+4]
        test    ecx,NVNET_OWN
        jnz     .out
        lfence
        test    ecx,NVNET_ERROR
        jnz     .release
        test    ecx,[nvnet_rx_valid]
        jz      .release
        and     ecx,[nvnet_len_mask]
        cmp     ecx,14
        jb      .release
        cmp     ecx,NET_FRAME_CAP
        ja      .release
        imul    eax,r12d,NET_FRAME_CAP
        lea     rsi,[net_rx_frames+rax]
        inc     qword [net_rx_packets]
        call    net_receive
.release:
        sfence
        mov     dword [r13+4],NVNET_OWN or NET_FRAME_CAP
        inc     r12d
        and     r12d,NET_RX_COUNT-1
        mov     [nvnet_rx],r12d
        dec     ebx
        jnz     .next
.out:
        app_leave
        ret
