; PCI 10ec:8139, legacy four-transmitter interface. The active transport
; has exclusive use of the driver's aligned, physically contiguous ring pages.
RTL_RX_BYTES = 8192
RTL_RX_CONFIG = 0xe78a          ; FIFO threshold, unlimited burst, no split at wrap, broadcast + host
RTL_RX = net_rx_ring
RTL_TX = net_tx_ring
if RTL_RX_BYTES + 16 + NET_FRAME_CAP > NET_Q_PAGES * 4096
        err 'RTL8139 receive spill exceeds DMA storage'
end if

rtl8139_init:
        app_enter
        call    net_dma_base
        mov     rbx, rdx
        test    eax, eax
        jnz     .fail
        lea     rax, [rbx + RTL_TX - RTL_RX + NET_FRAME_CAP - 1]
        shr     rax, 32                 ; both DMA regions must fit the device address width
        jnz     .fail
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
        nic_port 0x30
        mov     eax, ebx
        out     dx, eax
        nic_port 0x20
        lea     eax, [rbx + RTL_TX - RTL_RX]
        mov     ecx, 4
.tx_addr:
        out     dx, eax                 ; only one frame can be outstanding
        add     dx, 4
        loop    .tx_addr
        nic_port 0x37
        mov     al, 0x0c
        out     dx, al
        nic_port 0x40
        mov     eax, 0x03000600
        out     dx, eax
        nic_port 0x44
        mov     eax, RTL_RX_CONFIG
        out     dx, eax
        mov     dword [rtl_rx_offset], 0
        mov     dword [rtl_tx_slot], 0
        mov     eax, 1
.out:
        app_leave
        ret

rtl8139_send:
        app_enter
        mov     r8d, ecx
        lea     rsi, [net_tx_frame]
        lea     rdi, [RTL_TX]
        rep movsb
        sfence
        nic_port 0x10
        add     dx, word [rtl_tx_slot]
        mov     eax, r8d
        or      eax, 0x80000            ; 256-byte transmit FIFO threshold
        out     dx, eax
        mov     byte [net_tx_busy], 1
        inc     qword [net_tx_packets]
        app_leave
        ret
rtl8139_reap:
        cmp     byte [net_tx_busy], 0
        je      .out
        nic_port 0x10
        add     dx, word [rtl_tx_slot]
        in      eax, dx
        test    eax, 1 shl 13           ; descriptor ownership returned to host
        jz      .out
        test    eax, 1 shl 30           ; aborted transmission: clear abort latch
        jz      .advance
        nic_port 0x40
        in      eax, dx
        or      eax, 1
        out     dx, eax
.advance:
        add     dword [rtl_tx_slot], 4
        and     dword [rtl_tx_slot], 12
        mov     byte [net_tx_busy], 0
.out:
        ret

rtl8139_pump:
        app_enter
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
