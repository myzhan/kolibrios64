; SiS 900/7016 Fast Ethernet, adapted from drivers/ethernet/sis900.asm.
SIS900_PCI_ID  = 0x09001039
SIS7016_PCI_ID = 0x70161039
SIS_TX_COUNT   = 4
SIS_TX_BUFFER  = net_tx_ring + 256
if 256 + SIS_TX_COUNT * NET_FRAME_CAP > NET_Q_PAGES * 4096
        err 'SIS transmit buffers exceed DMA area'
end if
SIS_TX_TIMEOUT = 2 * IRQ_TICK_HZ

SIS_COMMAND     = 0x00
SIS_CONFIG      = 0x04
SIS_SERIAL      = 0x08
SIS_ISR         = 0x10
SIS_IMR         = 0x14
SIS_IER         = 0x18
SIS_TX_BASE     = 0x20
SIS_TX_CONFIG   = 0x24
SIS_RX_BASE     = 0x30
SIS_RX_CONFIG   = 0x34
SIS_FILTER      = 0x48
SIS_FILTER_DATA = 0x4c

SIS_SOFTWARE_MII = 0x200
SIS_TX_ENABLE    = 1
SIS_RX_ENABLE    = 4
SIS_STOP         = 0x00a
SIS_RESET        = 0x130
SIS_RESET_DONE   = 0x03000000
SIS_DMA_ERROR    = 0x00f08400           ; PCI errors, bus error or TX underrun
SIS_RX_STALL     = 0x00010030
SIS_EDB_DMA      = 0x2000
SIS_RANDOM_BACKOFF = 0x400
SIS_FILTER_CONFIG  = 0xc0000000         ; own unicast and broadcast

SIS_OWN       = 0x80000000
SIS_OK        = 0x08000000
SIS_RX_ERRORS = 0x467c0000             ; fragments, abort, overrun and bad frames
SIS_TX_ERRORS = 0x06300000
SIS_LENGTH    = 0x0fff

SIS_MDC       = 0x40
SIS_MDDIR     = 0x20
SIS_MDIO      = 0x10
SIS_EECS      = 8
SIS_EECLK     = 4
SIS_EEDO      = 2
SIS_EEDI      = 1
SIS_EE_REQUEST = 0x400
SIS_EE_DONE    = 0x200
SIS_EE_GRANTED = 0x100

macro sis900_read offset
        nic_port offset
        in      eax,dx
end macro

macro sis900_write offset
        nic_port offset
        out     dx,eax
end macro

; sis900.asm IE = RxOK | TxOK. Also wake the existing RX restart
; and DMA recovery paths. ISR is read-to-clear, so transfer its snapshot
; to the pump without reading it a second time.
SIS_IRQ_EVENTS = 0x41 or SIS_RX_STALL or SIS_DMA_ERROR
sis900_irq_masked:
        sis900_read SIS_IER
        test    eax,eax
        jnz     .out
        sis900_read SIS_IMR
        test    eax,eax
.out:
        ret

sis900_irq_enable:
        mov     eax,SIS_IRQ_EVENTS
        sis900_write SIS_IMR
        sis900_read SIS_IMR
        cmp     eax,SIS_IRQ_EVENTS
        jne     .out
        mov     eax,1
        sis900_write SIS_IER
        sis900_read SIS_IER
        cmp     eax,1
.out:
        ret

sis900_irq_disable:
        xor     eax,eax
        sis900_write SIS_IER
        sis900_write SIS_IMR
        ret

sis900_irq_ack:
        sis900_read SIS_ISR
        cmp     eax,-1
        je      .out
        and     eax,SIS_IRQ_EVENTS
        mov     [sis900_causes],eax
.out:
        ret

sis900_init:
        app_enter
        mov     [sis900_pci],ebx
        call    net_pci_wake
        jc      .fail
        lea     ecx,[rbx+8]
        call    pci_cfg_read
        mov     [sis900_revision],al
        call    sis900_reset
        test    eax,eax
        jz      .fail
        call    sis900_read_mac
        test    eax,eax
        jz      .fail
        call    sis900_find_phy
        test    eax,eax
        jz      .fail
        call    net_dma_base
        test    eax,eax
        jnz     .fail
        lea     rax,[rdx+net_rx_frames-net_rx_ring+NET_RX_COUNT*NET_FRAME_CAP-1]
        shr     rax,32
        jnz     .fail
        mov     [sis900_dma],edx
        mov     byte [sis900_dead],0
        mov     byte [net_carrier_down],1
        call    sis900_configure
        call    sis900_media
        mov     eax,1
        jmp     .out
.fail:
        xor     eax,eax
.out:
        app_leave
        ret

sis900_reset:
        sub     rsp,40
        mov     ecx,[sis900_pci]
        add     ecx,4
        call    pci_cfg_read
        movzx   edx,ax
        and     edx,not 4
        call    pci_cfg_write
        call    pci_cfg_read
        test    al,4
        jnz     .fail
        call    sis900_irq_disable
        mov     dword [sis900_causes],0
        sis900_write SIS_FILTER
        sis900_read SIS_ISR
        mov     eax,SIS_STOP
        sis900_write SIS_COMMAND
        mov     eax,SIS_RESET
        sis900_write SIS_COMMAND
        mov     ecx,4096
        mov     r8d,SIS_RESET_DONE
.wait:
        sis900_read SIS_ISR
        not     eax
        and     r8d,eax
        jz      .ready
        pause
        loop    .wait
.fail:
        xor     eax,eax
        jmp     .out
.ready:
        sis900_read SIS_CONFIG
        and     eax,SIS_EDB_DMA
        or      eax,8                  ; select PHY
        cmp     byte [sis900_revision],0x03
        je      .backoff
        cmp     byte [sis900_revision],0x90
        jb      .configure
.backoff:
        or      eax,SIS_RANDOM_BACKOFF
.configure:
        sis900_write SIS_CONFIG
        cmp     byte [sis900_revision],0x84
        jne     .ok
        mov     eax,SIS_SOFTWARE_MII
        sis900_write SIS_COMMAND
.ok:
        mov     eax,1
.out:
        add     rsp,40
        ret

sis900_read_mac:
        app_enter
        movzx   ebx,byte [sis900_revision]
        cmp     bl,0x91
        je      .shared_eeprom
        cmp     bl,0x82
        jb      .eeprom
        cmp     bl,0x90
        jbe     .reload
.eeprom:
        xor     eax,eax
        call    sis900_eeprom_word
        test    ax,ax
        jz      .fail
        cmp     ax,0xffff
        je      .fail
        jmp     .read_eeprom
.shared_eeprom:
        mov     eax,SIS_EE_REQUEST
        sis900_write SIS_SERIAL
        mov     ecx,4096
.wait_grant:
        sis900_read SIS_SERIAL
        test    eax,SIS_EE_GRANTED
        jnz     .read_eeprom
        pause
        loop    .wait_grant
        mov     eax,SIS_EE_DONE
        sis900_write SIS_SERIAL
        jmp     .fail
.read_eeprom:
        xor     edi,edi
.word:
        lea     eax,[rdi+8]
        call    sis900_eeprom_word
        mov     [net_mac+rdi*2],ax
        inc     edi
        cmp     edi,3
        jb      .word
        cmp     bl,0x91
        jne     .validate
        mov     eax,SIS_EE_DONE
        sis900_write SIS_SERIAL
        jmp     .validate
.reload:
        mov     eax,0x400
        sis900_write SIS_COMMAND
        sis900_read SIS_COMMAND
        xor     eax,eax
        sis900_write SIS_COMMAND
        xor     ecx,ecx
.filter_word:
        mov     eax,ecx
        shl     eax,16
        sis900_write SIS_FILTER
        sis900_read SIS_FILTER_DATA
        mov     [net_mac+rcx*2],ax
        inc     ecx
        cmp     ecx,3
        jb      .filter_word
        cmp     bl,0x84
        jne     .validate
        mov     eax,SIS_SOFTWARE_MII
        sis900_write SIS_COMMAND
.validate:
        test    byte [net_mac],1
        jnz     .fail
        mov     ax,[net_mac]
        or      ax,[net_mac+2]
        or      ax,[net_mac+4]
        jz      .fail
        mov     eax,1
        jmp     .out
.fail:
        xor     eax,eax
.out:
        app_leave
        ret

; AL = Microwire word address, AX = EEPROM data.
sis900_eeprom_word:
        sub     rsp,40
        movzx   r10d,al
        or      r10d,0x180
        shl     r10d,23                ; 9-bit read command, most significant bit first
        xor     eax,eax
        sis900_write SIS_SERIAL
        sis900_read SIS_SERIAL
        mov     ecx,9
.command:
        xor     r8d,r8d
        shl     r10d,1
        adc     r8d,SIS_EECS
        call    sis900_eeprom_clock
        loop    .command
        mov     ecx,16
        xor     r10d,r10d
        mov     r8d,SIS_EECS
.read:
        call    sis900_eeprom_clock
        shr     eax,2
        adc     r10d,r10d
        loop    .read
        xor     eax,eax
        sis900_write SIS_SERIAL
        mov     eax,r10d
        add     rsp,40
        ret

sis900_eeprom_clock:
        mov     eax,r8d
        sis900_write SIS_SERIAL
        sis900_read SIS_SERIAL
        mov     eax,r8d
        or      eax,SIS_EECLK
        sis900_write SIS_SERIAL
        sis900_read SIS_SERIAL
        sis900_read SIS_SERIAL
        ret

; AL = MII register at the chosen address. EAX = register value or -1.
sis900_mdio_read:
        sub     rsp,40
        movzx   r10d,al
        shl     r10d,2
        movzx   eax,byte [sis900_phy]
        shl     eax,7
        or      r10d,eax
        or      r10d,0x6000
        mov     ecx,14
        call    sis900_mdio_header
        xor     r8d,r8d
        call    sis900_mdio_clock
        call    sis900_mdio_clock
        mov     r10d,-1
        test    eax,SIS_MDIO
        jnz     .idle
        xor     r10d,r10d
        mov     ecx,16
.input:
        call    sis900_mdio_clock
        shr     eax,5
        adc     r10d,r10d
        loop    .input
.idle:
        xor     eax,eax
        sis900_write SIS_SERIAL
        mov     eax,r10d
        add     rsp,40
        ret

; AL = register, R11W = value.
sis900_mdio_write:
        sub     rsp,40
        movzx   r10d,al
        shl     r10d,2
        movzx   eax,byte [sis900_phy]
        shl     eax,7
        or      r10d,eax
        or      r10d,0x5002
        mov     ecx,16
        call    sis900_mdio_header
        movzx   r10d,r11w
        shl     r10d,16
        mov     ecx,16
        call    sis900_mdio_shift
        xor     eax,eax
        sis900_write SIS_SERIAL
        add     rsp,40
        ret

; R10W = command, ECX = number of header bits to drive.
sis900_mdio_header:
        sub     rsp,40
        shl     r10d,16
        mov     r8d,SIS_MDDIR or SIS_MDIO
        mov     [rsp+32],ecx
        mov     ecx,32
.preamble:
        call    sis900_mdio_clock
        loop    .preamble
        mov     ecx,[rsp+32]
        call    sis900_mdio_shift
        add     rsp,40
        ret

sis900_mdio_shift:
        sub     rsp,40
.next:
        mov     r8d,SIS_MDDIR
        shl     r10d,1
        jnc     .output
        or      r8d,SIS_MDIO
.output:
        call    sis900_mdio_clock
        loop    .next
        add     rsp,40
        ret

sis900_mdio_clock:
        mov     eax,r8d
        sis900_write SIS_SERIAL
        sis900_read SIS_SERIAL
        sis900_read SIS_SERIAL
        mov     r9d,eax
        mov     eax,r8d
        or      eax,SIS_MDC
        sis900_write SIS_SERIAL
        sis900_read SIS_SERIAL
        sis900_read SIS_SERIAL
        mov     eax,r9d
        ret

sis900_find_phy:
        app_enter
        xor     ebx,ebx
        mov     esi,-1
.scan:
        mov     [sis900_phy],bl
        mov     al,1
        call    sis900_mdio_read
        mov     al,1
        call    sis900_mdio_read
        cmp     eax,0xffff
        jae     .next
        test    eax,eax
        jz      .next
        test    al,4
        jnz     .found                ; prefer a connected PHY
        cmp     esi,-1
        cmove   esi,ebx
.next:
        inc     ebx
        cmp     ebx,32
        jb      .scan
        mov     ebx,esi
        xor     eax,eax
        test    ebx,ebx
        js      .out
.found:
        mov     [sis900_phy],bl
        xor     eax,eax
        call    sis900_mdio_read
        cmp     eax,0xffff
        jae     .missing
        test    ax,0x0c00              ; power down or PHY isolation
        jz      .ready
        and     ax,not 0x0c00
        test    ax,0x1000
        jz      .enable
        or      ax,0x0200
.enable:
        mov     r11d,eax
        xor     eax,eax
        call    sis900_mdio_write
.ready:
        mov     eax,1
        jmp     .out
.missing:
        xor     eax,eax
.out:
        app_leave
        ret

sis900_configure:
        app_enter
        mov     ebp,[sis900_dma]
        lea     rdi,[net_rx_ring]
        lea     edx,[rbp+16]
        lea     eax,[rbp+net_rx_frames-net_rx_ring]
        mov     ecx,NET_RX_COUNT
.rx:
        mov     [rdi],edx
        mov     dword [rdi+4],NET_FRAME_CAP
        mov     [rdi+8],eax
        mov     dword [rdi+12],0
        add     edx,16
        add     eax,NET_FRAME_CAP
        add     rdi,16
        loop    .rx
        mov     [rdi-16],ebp
        mov     eax,ebp
        sis900_write SIS_RX_BASE

        lea     r8d,[rbp+net_tx_ring-net_rx_ring]
        lea     rdi,[net_tx_ring]
        lea     edx,[r8+16]
        lea     eax,[rbp+SIS_TX_BUFFER-net_rx_ring]
        mov     ecx,SIS_TX_COUNT
.tx:
        mov     [rdi],edx
        mov     dword [rdi+4],0
        mov     [rdi+8],eax
        mov     dword [rdi+12],0
        add     eax,NET_FRAME_CAP
        add     edx,16
        add     rdi,16
        loop    .tx
        mov     [rdi-16],r8d
        mov     eax,r8d
        sis900_write SIS_TX_BASE
        mov     dword [sis900_rx_slot],0
        mov     dword [sis900_tx_slot],0
        mov     dword [sis900_tx_last],0
        mov     dword [sis900_tx_pending],0
        mov     byte [net_tx_busy],0

        xor     ecx,ecx
.filter:
        mov     eax,ecx
        shl     eax,16
        sis900_write SIS_FILTER
        movzx   eax,word [net_mac+rcx*2]
        sis900_write SIS_FILTER_DATA
        inc     ecx
        cmp     ecx,3
        jb      .filter
        mov     eax,SIS_FILTER_CONFIG
        sis900_write SIS_FILTER
        mov     dword [sis900_mode],0
        xor     ecx,ecx
        mov     edx,10
        call    sis900_set_mode

        mov     ecx,[sis900_pci]
        add     ecx,4
        call    pci_cfg_read
        movzx   edx,ax
        or      edx,4
        call    pci_cfg_write
        sfence
        call    sis900_kick_rx
        app_leave
        ret

; ECX duplex (1 half, 2 full), EDX speed.
sis900_set_mode:
        mov     r8d,0x10001030
        mov     r9d,0x20
        cmp     edx,100
        je      .duplex
        mov     r8d,0x10001010
        mov     r9d,0x30
.duplex:
        cmp     ecx,2
        jne     .burst
        or      r8d,0xc0000000
        or      r9d,0x10000000
.burst:
        sis900_read SIS_CONFIG
        test    eax,SIS_EDB_DMA
        jz      .write
        or      r8d,0x00500000
        or      r9d,0x00500000
.write:
        mov     eax,r8d
        sis900_write SIS_TX_CONFIG
        mov     eax,r9d
        sis900_write SIS_RX_CONFIG
        ret

sis900_media:
        sub     rsp,40
        mov     rax,[irq_tick_count]
        add     rax,IRQ_TICK_HZ
        mov     [sis900_next_media],rax
        lea     rcx,[sis900_mdio_read]
        call    net_mii_media
        test    eax,eax
        jz      .down
        mov     ecx,eax
        shl     eax,16
        or      eax,edx
        cmp     eax,[sis900_mode]
        je      .up
        mov     [sis900_mode],eax
        call    sis900_set_mode
.up:
        xor     ecx,ecx
        jmp     .carrier
.down:
        mov     ecx,1
.carrier:
        call    net_set_carrier
        add     rsp,40
        ret

sis900_send:
        cmp     byte [net_carrier_down],0
        jne     .out
        cmp     byte [net_tx_busy],0
        jne     .out
        app_enter
        mov     eax,[sis900_tx_slot]
        imul    edi,eax,NET_FRAME_CAP
        lea     rdi,[SIS_TX_BUFFER+rdi]
        shl     eax,4
        lea     r8,[net_tx_ring+rax]
        test    dword [r8+4],SIS_OWN
        jnz     .owned
        mov     ebx,ecx
        or      ebx,SIS_OWN
        lea     rsi,[net_tx_frame]
        cld
        rep     movsb
        sfence
        mov     [r8+4],ebx
        sfence
        nic_tx_submit sis900_tx_slot, sis900_tx_pending, SIS_TX_COUNT, sis900_tx_due, SIS_TX_TIMEOUT
        sis900_read SIS_COMMAND
        and     eax,SIS_SOFTWARE_MII
        or      eax,SIS_TX_ENABLE
        sis900_write SIS_COMMAND
.owned:
        app_leave
.out:
        ret

sis900_reap:
        cmp     dword [sis900_tx_pending],0
        je      .out
.next:
        mov     eax,[sis900_tx_last]
        shl     eax,4
        mov     eax,[net_tx_ring+rax+4]
        test    eax,SIS_OWN
        jnz     .out
        lfence
        and     eax,SIS_OK or SIS_TX_ERRORS
        cmp     eax,SIS_OK
        jne     .advance
        inc     qword [net_tx_packets]
.advance:
        nic_tx_retire sis900_tx_last, sis900_tx_pending, SIS_TX_COUNT, sis900_tx_due, SIS_TX_TIMEOUT
        cmp     dword [sis900_tx_pending],0
        jne     .next
.out:
        ret

sis900_kick_rx:
        sis900_read SIS_COMMAND
        and     eax,SIS_SOFTWARE_MII
        or      eax,SIS_RX_ENABLE
        sis900_write SIS_COMMAND
        ret

sis900_pump:
        app_enter
        cmp     byte [sis900_dead],0
        jne     .done
        cmp     dword [pci_intx_index],0
        jne     .pending
        cmp     dword [pci_msi_function],0
        jne     .pending
        sis900_read SIS_ISR
        mov     ebp,eax
        jmp     .status
.pending:
        xor     ebp,ebp
        xchg    ebp,[sis900_causes]
.status:
        test    ebp,SIS_DMA_ERROR
        jnz     .restart
        call    sis900_reap
        mov     rax,[irq_tick_count]
        cmp     dword [sis900_tx_pending],0
        je      .media
        cmp     rax,[sis900_tx_due]
        jae     .restart
.media:
        cmp     rax,[sis900_next_media]
        jb      .rx
        call    sis900_media
.rx:
        mov     ebx,NET_RX_COUNT
.next:
        mov     r12d,[sis900_rx_slot]
        mov     eax,r12d
        shl     eax,4
        lea     r13,[net_rx_ring+rax]
        mov     eax,[r13+4]
        test    eax,SIS_OWN
        jz      .kick
        lfence
        mov     ecx,eax
        and     eax,SIS_OK or SIS_RX_ERRORS
        cmp     eax,SIS_OK
        jne     .release
        and     ecx,SIS_LENGTH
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
        mov     dword [r13+4],NET_FRAME_CAP
        inc     r12d
        and     r12d,NET_RX_COUNT-1
        mov     [sis900_rx_slot],r12d
        dec     ebx
        jnz     .next
.kick:
        test    ebp,SIS_RX_STALL
        jz      .done
        sfence
        call    sis900_kick_rx
        jmp     .done
.restart:
        mov     ecx,1
        call    net_set_carrier
        call    sis900_reset
        test    eax,eax
        jz      .dead
        call    sis900_configure
        call    sis900_media
        cmp     dword [pci_intx_index],0
        jne     .rearm
        cmp     dword [pci_msi_function],0
        je      .done
.rearm:
        call    sis900_irq_enable
        je      .done
        jmp     .stop_irq
.dead:
        mov     byte [sis900_dead],1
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
