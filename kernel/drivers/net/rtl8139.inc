; RTL8139 legacy four-transmitter interface, including PCI OEM adapters.
; The active transport owns the aligned, physically contiguous ring pages.
RTL_RX_BYTES = 8192
RTL_RX_CONFIG = 0xe78e          ; FIFO threshold, unlimited burst, no split, broadcast + group + host
RTL_RX = net_rx_ring
RTL_TX = net_tx_ring
RTL_TX_COUNT = 4
RTL_TSD_OWN = 1 shl 13
RTL_TSD_ABORT = 1 shl 30
if RTL_TX_COUNT * NET_FRAME_CAP > NET_Q_PAGES * 4096
        err 'RTL8139 transmit buffers exceed DMA storage'
end if
if RTL_RX_BYTES + 16 + NET_FRAME_CAP > NET_Q_PAGES * 4096
        err 'RTL8139 receive spill exceeds DMA storage'
end if

rtl8139_init:
        app_enter
        mov     r12d,ebx               ; PCI function, until bus mastering is restored
        lea     ecx,[rbx+4]
        call    pci_cfg_read
        movzx   edx,ax
        and     edx,not 4
        call    pci_cfg_write
        call    net_pci_wake
        jc      .fail
        call    net_dma_base
        mov     rbx, rdx
        test    eax, eax
        jnz     .fail
        lea     rax, [rbx + RTL_TX - RTL_RX + RTL_TX_COUNT * NET_FRAME_CAP - 1]
        shr     rax, 32                 ; both DMA regions must fit the device address width
        jnz     .fail
        call    rtl8139_wake
        nic_port 0x37
        mov     al, 0x10
        out     dx, al
        mov     ecx, 65536
.reset:
        in      al, dx
        test    al, 0x10
        jz      .setup
        pause
        loop    .reset
.fail:
        xor     eax, eax
        jmp     .out
.setup:
        nic_port 0x3c
        xor     eax, eax
        out     dx, ax
        mov     dx, [net_iobase]
        lea     rdi, [net_mac]
        mov     ecx, 6
.mac:
        in      al, dx
        stosb
        inc     dx
        loop    .mac
        test    byte [net_mac],1
        jnz     .fail
        mov     eax,[net_mac]
        movzx   ecx,word [net_mac+4]
        or      eax,ecx
        jz      .fail
        nic_port 0x30
        mov     eax, ebx
        out     dx, eax
        nic_port 0x20
        lea     eax, [rbx + RTL_TX - RTL_RX]
        mov     ecx, RTL_TX_COUNT
.tx_addr:
        out     dx, eax                 ; each TSAD retains its own DMA buffer
        add     eax, NET_FRAME_CAP
        add     dx, 4
        loop    .tx_addr
        nic_port 0x37
        mov     al, 0x0c
        out     dx, al
        nic_port 0x40
        mov     eax, 0x03000600
        out     dx, eax
        nic_port 0x08                  ; MAR0..7, software checks group addresses
        mov     eax, -1
        out     dx, eax
        nic_port 0x0c
        out     dx, eax
        nic_port 0x44
        mov     eax, RTL_RX_CONFIG
        out     dx, eax
        nic_port 0x4c                  ; missed-packet counter
        xor     eax,eax
        out     dx,eax
        nic_port 0x3e                  ; discard stale interrupt status
        mov     ax,-1
        out     dx,ax
        call    rtl8139_negotiate
        mov     dword [rtl_rx_offset], 0
        mov     dword [rtl_tx_slot], 0
        mov     dword [rtl_tx_pending], 0
        mov     byte [net_tx_busy], 0
        lea     ecx,[r12+4]
        call    pci_cfg_read
        movzx   edx,ax
        or      edx,4
        call    pci_cfg_write
        call    rtl8139_carrier
        mov     eax, 1
.out:
        app_leave
        ret

rtl8139_wake:
        nic_port 0x5b                  ; older chips may have a stopped clock
        mov     al,'R'
        out     dx,al
        nic_port 0x40                  ; TxConfig hardware revision bits
        in      eax,dx
        and     eax,0x7cc00000
        mov     r8d,eax
        nic_port 0x50
        mov     al,0xc0                ; unlock configuration registers
        out     dx,al
        nic_port 0x52
        in      al,dx
        cmp     r8d,0x74000000         ; original 8139/8139A power bits
        jb      .old_power
        or      al,1                   ; PMEn
        and     al,not 0x10            ; use active-high LWAKE
        out     dx,al
        nic_port 0x5a
        in      al,dx
        and     al,not 4               ; clear the legacy LWAKE pattern selector
        jmp     .store
.old_power:
        and     al,not 3               ; SLEEP and PWRDN
.store:
        out     dx,al
        nic_port 0x50
        xor     eax,eax
        out     dx,al
        ret

rtl8139_negotiate:
        nic_port 0x50
        mov     al,0xc0
        out     dx,al
        nic_port 0x66                  ; advertise 10/100 half and full duplex
        in      ax,dx
        and     ax,not 0x1f
        or      ax,0x01e1
        out     dx,ax
        nic_port 0x62
        in      ax,dx
        or      ax,0x1200              ; enable and restart autonegotiation
        out     dx,ax
        nic_port 0x50
        xor     eax,eax
        out     dx,al
        ret

rtl8139_carrier:
        nic_port 0x58
        in      al,dx
        test    al,4                   ; Media Status LinkBad
        setnz   cl
        jmp     net_set_carrier

; As in RTL8139.asm transmit, submit in cyclic order. The common TX
; staging area is reusable immediately after copying into a free TSAD.
rtl8139_send:
        app_enter
        mov     r8d, [rtl_tx_slot]
        bt      [rtl_tx_pending], r8d
        jc      .out
        nic_port 0x10
        lea     edx, [rdx + r8*4]
        in      eax, dx
        test    eax, RTL_TSD_OWN
        jz      .owned
        mov     r9d, ecx
        imul    edi, r8d, NET_FRAME_CAP
        lea     rdi, [RTL_TX + rdi]
        lea     rsi, [net_tx_frame]
        rep movsb
        sfence
        mov     eax, r9d
        or      eax, 0x80000            ; 256-byte transmit FIFO threshold
        out     dx, eax
        inc     qword [net_tx_packets]
        lea     eax, [r8 + 1]
        and     eax, RTL_TX_COUNT - 1
        mov     [rtl_tx_slot], eax
.owned:
        bts     [rtl_tx_pending], r8d
.out:
        app_leave
        jmp     rtl8139_tx_status

; The interrupt handler in RTL8139.asm scans every outstanding TSD.
; Reclaim completed slots even when another transfer is still in flight.
rtl8139_reap:
        cmp     dword [rtl_tx_pending], 0
        je      .done
        mov     r8d, RTL_TX_COUNT - 1
.next:
        bt      [rtl_tx_pending], r8d
        jnc     .skip
        nic_port 0x10
        lea     edx, [rdx + r8*4]
        in      eax, dx
        test    eax, RTL_TSD_OWN
        jz      .skip
        btr     [rtl_tx_pending], r8d
        test    eax, RTL_TSD_ABORT
        jz      .skip
        nic_port 0x40
        in      eax, dx
        or      eax, 1                  ; release the controller's abort latch
        out     dx, eax
.skip:
        dec     r8d
        jns     .next
.done:
rtl8139_tx_status:
        mov     eax, [rtl_tx_slot]
        bt      [rtl_tx_pending], eax
        setc    byte [net_tx_busy]      ; block only on the next slot in sequence
        ret

rtl8139_pump:
        app_enter
        call    rtl8139_carrier
        mov     ebx, 16
.next:
        call    rtl8139_reap
        nic_port 0x37
        in      al, dx
        test    al, 1
        jnz     .ack
        mov     r12d, [rtl_rx_offset]
        lea     rsi, [RTL_RX + r12]
        mov     eax, [rsi]
        mov     ecx, eax
        shr     ecx, 16                 ; reported length includes FCS
        cmp     ecx, 0xfff0             ; unfinished hardware write
        je      .out
        cmp     ecx, 18
        jb      .resync
        cmp     ecx, NET_FRAME_CAP + 4
        ja      .resync
        lea     r12d, [r12 + rcx + 7]
        and     r12d, RTL_RX_BYTES - 4
        test    al, 1
        jz      .release
        lfence
        add     rsi, 4
        sub     ecx, 4
        inc     qword [net_rx_packets]
        call    net_receive
.release:
        mov     [rtl_rx_offset], r12d
        lea     eax, [r12 - 16]
        nic_port 0x38
        out     dx, ax
        dec     ebx
        jnz     .next
.ack:
        cmp     dword [pci_intx_index],0
        jne     .out
        cmp     dword [pci_msi_function],0
        jne     .out
        nic_port 0x3e
        in      ax, dx
        out     dx, ax
.out:
        app_leave
        ret
.resync:
        ; Discard a malformed receive record up to the hardware write cursor.
        nic_port 0x3a
        in      ax, dx
        movzx   r12d, ax
        and     r12d, RTL_RX_BYTES - 4
        jmp     .release

; PCI IDs listed under RTL8139 in the original NetConfig device table.
; Keep OEM IDs on the legacy path even when their PCI revision is 0x20.
align 4
rtl8139_oem_ids:
        dd 0x813810ec, 0x12111113, 0x13601500, 0x13604033
        dd 0x13001186, 0x13401186, 0xab0613d1, 0xa1171259
        dd 0xa11e1259, 0xab0614ea, 0xab0714ea, 0x123411db
        dd 0x91301432, 0x101202ac, 0x0106018a, 0x1211126c
        dd 0x81391743, 0x8139021b
RTL8139_OEM_ID_COUNT = ($ - rtl8139_oem_ids) / 4
