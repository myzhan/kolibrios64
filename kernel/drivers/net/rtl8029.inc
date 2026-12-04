; Realtek RTL8029AS (PCI NE2000). Word-wide remote DMA transfers use
; the adapter's on-board RAM. No guest physical DMA address is required.
NE_TX_PAGE = 0x40
NE_RX_FIRST = 0x46
NE_RX_END = 0x80

macro ne_set reg, value
        nic_port reg
        mov     al, value
        out     dx, al
end macro

ne8029_init:
        app_enter
        nic_port 0x1f
        in      al, dx
        out     dx, al
        nic_port 7
        mov     ecx, 65536
.reset:
        in      al, dx
        test    al, 0x80
        jnz     .setup
        pause
        loop    .reset
        xor     eax, eax
        jmp     .out
.setup:
        ne_set  0, 0x21
        ne_set  14, 0x49                ; 16-bit transfers, normal loopback select
        ne_set  10, 0
        ne_set  11, 0
        ne_set  12, 0x20                ; RX monitor during configuration
        ne_set  13, 2                   ; internal TX loopback
        ne_set  15, 0
        ne_set  7, 0xff
        ne_set  4, NE_TX_PAGE
        ne_set  1, NE_RX_FIRST
        ne_set  2, NE_RX_END
        ne_set  3, NE_RX_FIRST
        mov     byte [ne_next_page], NE_RX_FIRST + 1
        xor     ebx, ebx
        mov     ecx, 12
        lea     rdi, [net_rx_frames]
        call    ne_read
        lea     rsi, [net_rx_frames]
        lea     rdi, [net_mac]
        ne_set  0, 0x61                 ; page 1, STOP
        nic_port 1
        mov     ecx, 6
.mac:
        lodsw                           ; PROM duplicates each byte on a 16-bit card
        stosb
        out     dx, al
        inc     dx
        loop    .mac
        ne_set  7, NE_RX_FIRST + 1
        ne_set  0, 0x22                 ; page 0, START
        ne_set  7, 0xff
        ne_set  13, 0
        ne_set  12, 4                   ; unicast and broadcast
        mov     eax, 1
.out:
        app_leave
        ret

; BX on-card byte address, ECX transfer size rounded up to whole words.
ne_dma_setup:
        ne_set  0, 0x22
        ne_set  7, 0x40
        ne_set  10, cl
        ne_set  11, ch
        ne_set  8, bl
        ne_set  9, bh
        ret

; RDI destination has space for the rounded count.
ne_read:
        inc     ecx
        and     ecx, -2
        call    ne_dma_setup
        ne_set  0, 0x0a
        nic_port 0x10
        shr     ecx, 1
        rep insw
        ret

ne8029_send:
        app_enter
        mov     r12d, ecx
        inc     ecx
        and     ecx, -2
        mov     ebx, NE_TX_PAGE shl 8
        call    ne_dma_setup
        ne_set  0, 0x12
        nic_port 0x10
        lea     rsi, [net_tx_frame]
        shr     ecx, 1
        rep outsw
        nic_port 7
        mov     ecx, 65536
.wait_dma:
        in      al, dx
        test    al, 0x40
        jnz     .transmit
        pause
        loop    .wait_dma
        ne_set  0, 0x22                 ; abort stalled remote DMA
        jmp     .out
.transmit:
        mov     ecx, r12d
        ne_set  5, cl
        ne_set  6, ch
        ne_set  0, 0x26
        mov     byte [net_tx_busy], 1
        inc     qword [net_tx_packets]
.out:
        app_leave
        ret
ne8029_reap:
        cmp     byte [net_tx_busy], 0
        je      .out
        mov     dx, [net_iobase]
        in      al, dx
        test    al, 4
        jnz     .out
        mov     byte [net_tx_busy], 0
.out:
        ret

ne8029_pump:
        app_enter
        nic_port 7
        in      al, dx
        test    al, 0x10                ; recover a stopped receiver after FIFO overrun
        jz      .drain
        call    ne8029_init
        test    eax, eax
        setnz   [net_ready]
        mov     byte [net_tx_busy], 0
        jmp     .out
.drain:
        mov     r15d, 16
.next:
        call    ne8029_reap
        ne_set  0, 0x62                 ; read page 1 CURR, return to page 0
        nic_port 7
        in      al, dx
        movzx   r14d, al
        ne_set  0, 0x22
        cmp     r14d, NE_RX_FIRST
        jb      .out
        cmp     r14d, NE_RX_END
        jae     .out
        movzx   ebx, byte [ne_next_page]
        cmp     ebx, r14d
        je      .ack
        shl     ebx, 8
        lea     rdi, [net_rx_headers]
        mov     ecx, 4
        call    ne_read
        movzx   r12d, byte [net_rx_headers + 1]
        movzx   r13d, word [net_rx_headers + 2]
        cmp     r12d, NE_RX_FIRST
        jb      .resync
        cmp     r12d, NE_RX_END
        jae     .resync
        cmp     r12b, [ne_next_page]
        je      .resync
        sub     r13d, 4                 ; received count includes the FCS
        cmp     r13d, 14
        jb      .release
        cmp     r13d, NET_FRAME_CAP
        ja      .release
        test    byte [net_rx_headers], 1
        jz      .release
        add     ebx, 4
        mov     ecx, NE_RX_END shl 8
        sub     ecx, ebx
        lea     rdi, [net_rx_frames]
        cmp     ecx, r13d
        jae     .whole
        mov     ebp, ecx                ; end of card RAM is word aligned
        call    ne_read
        mov     ebx, NE_RX_FIRST shl 8
        mov     ecx, r13d
        sub     ecx, ebp
        jmp     .copy
.whole:
        mov     ecx, r13d
.copy:
        call    ne_read
        lea     rsi, [net_rx_frames]
        mov     ecx, r13d
        inc     qword [net_rx_packets]
        call    net_receive
.release:
        mov     [ne_next_page], r12b
        cmp     r12d, NE_RX_FIRST
        jne     .boundary
        mov     r12d, NE_RX_END
.boundary:
        dec     r12d
        ne_set  3, r12b
        dec     r15d
        jnz     .next
.ack:
        ne_set  7, 0xff
.out:
        app_leave
        ret
.resync:
        mov     r12d, r14d
        jmp     .release
