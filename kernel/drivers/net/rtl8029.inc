; RTL8029AS (PCI NE2000), adapted from drivers/ethernet/RTL8029.asm.
; Probe the board RAM by remote DMA, first as words then as bytes.
NE16_TX_PAGE = 0x40
NE8_TX_PAGE = 0x20
NE_TX_PAGES = 6
ne_probe_pattern db 'RTL8029',0,0x55,0xaa,0x5a,0xa5,0xff,0
NE_PROBE_BYTES = $ - ne_probe_pattern

macro ne_set reg, value
        nic_port reg
        mov     al, value
        out     dx, al
end macro

ne8029_init:
        app_enter
        mov     byte [ne_word_mode], 1
.try_mode:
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
        jmp     .fail
.setup:
        ne_set  0, 0x21
        nic_port 14
        mov     al, [ne_word_mode]
        or      al, 0x48                ; FIFO threshold, normal loopback select
        out     dx, al
        ne_set  10, 0
        ne_set  11, 0
        ne_set  12, 0x20                ; RX monitor during configuration
        ne_set  13, 2                   ; internal TX loopback
        ne_set  15, 0
        ne_set  7, 0xff
        mov     bl, NE16_TX_PAGE
        mov     bh, NE16_TX_PAGE + 0x40
        cmp     byte [ne_word_mode], 0
        jne     .probe
        mov     bl, NE8_TX_PAGE
        mov     bh, NE8_TX_PAGE + 0x20
.probe:
        mov     [ne_tx_page], bl
        mov     [ne_rx_end], bh
        ne_set  1, bl
        ne_set  2, bh
        movzx   ebx, bl
        shl     ebx, 8
        lea     rsi, [ne_probe_pattern]
        mov     ecx, NE_PROBE_BYTES
        call    ne_write
        jc      .retry
        lea     rdi, [net_rx_frames]
        mov     ecx, NE_PROBE_BYTES
        call    ne_read
        jc      .retry
        lea     rsi, [ne_probe_pattern]
        lea     rdi, [net_rx_frames]
        mov     ecx, NE_PROBE_BYTES
        repe cmpsb
        jne     .retry
        ne_set  0, 0x21
        ne_set  4, [ne_tx_page]
        add     al, NE_TX_PAGES
        mov     [ne_rx_first], al
        inc     al
        mov     [ne_next_page], al
        ne_set  1, [ne_rx_first]
        ne_set  3, [ne_rx_first]
        xor     ebx, ebx
        mov     ecx, 12
        lea     rdi, [net_rx_frames]
        call    ne_read
        jc      .retry
        lea     rsi, [net_rx_frames]
        lea     rdi, [net_mac]
        ne_set  0, 0x61                 ; page 1, STOP
        nic_port 1
        movzx   r8d, byte [ne_word_mode]
        mov     ecx, 6
.mac:
        lodsb
        add     rsi, r8                 ; word-mode PROM duplicates each octet
        stosb
        out     dx, al
        inc     dx
        loop    .mac
        ne_set  7, [ne_next_page]
        nic_port 8                      ; page 1 MAR0..7
        mov     ecx, 8
        mov     al, 0xff
.group:
        out     dx, al
        inc     dx
        loop    .group
        ne_set  0, 0x22                 ; page 0, START
        ne_set  7, 0xff
        ne_set  13, 0
        ne_set  12, 0x0c                ; station, broadcast and multicast
        mov     eax, 1
.out:
        app_leave
        ret

.retry:
        cmp     byte [ne_word_mode], 0
        je      .fail
        mov     byte [ne_word_mode], 0
        jmp     .try_mode
.fail:
        ne_set  0, 0x21
        xor     eax, eax
        jmp     .out

; BX on-card byte address, ECX byte count. Only word mode needs padding.
ne_dma_setup:
        cmp     byte [ne_word_mode], 0
        je      .setup
        inc     ecx
        and     ecx, -2
.setup:
        ne_set  0, 0x22
        ne_set  7, 0x40
        ne_set  10, cl
        ne_set  11, ch
        ne_set  8, bl
        ne_set  9, bh
        ret

; RDI destination has space for the rounded count. CF indicates timeout.
ne_read:
        call    ne_dma_setup
        ne_set  0, 0x0a
        nic_port 0x10
        cmp     byte [ne_word_mode], 0
        je      .bytes
        shr     ecx, 1
        rep insw
        jmp     ne_dma_wait
.bytes:
        rep insb
        jmp     ne_dma_wait

ne_write:
        call    ne_dma_setup
        ne_set  0, 0x12
        nic_port 0x10
        cmp     byte [ne_word_mode], 0
        je      .bytes
        shr     ecx, 1
        rep outsw
        jmp     ne_dma_wait
.bytes:
        rep outsb

; Both reads and writes must complete before another remote DMA command.
ne_dma_wait:
        nic_port 7
        mov     ecx, 65536
.poll:
        in      al, dx
        test    al, 0x40
        jnz     .done
        pause
        loop    .poll
        ne_set  0, 0x22
        stc
        ret
.done:
        clc
        ret

ne8029_send:
        app_enter
        mov     r12d, ecx
        movzx   ebx, byte [ne_tx_page]
        shl     ebx, 8
        lea     rsi, [net_tx_frame]
        call    ne_write
        jc      .out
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
.recover:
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
        cmp     r14b, [ne_rx_first]
        jb      .out
        cmp     r14b, [ne_rx_end]
        jae     .out
        movzx   ebx, byte [ne_next_page]
        cmp     ebx, r14d
        je      .ack
        shl     ebx, 8
        lea     rdi, [net_rx_headers]
        mov     ecx, 4
        call    ne_read
        jc      .recover
        movzx   r12d, byte [net_rx_headers + 1]
        movzx   r13d, word [net_rx_headers + 2]
        cmp     r12b, [ne_rx_first]
        jb      .resync
        cmp     r12b, [ne_rx_end]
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
        movzx   ecx, byte [ne_rx_end]
        shl     ecx, 8
        sub     ecx, ebx
        lea     rdi, [net_rx_frames]
        cmp     ecx, r13d
        jae     .whole
        mov     ebp, ecx                ; end of card RAM is word aligned
        call    ne_read
        jc      .recover
        movzx   ebx, byte [ne_rx_first]
        shl     ebx, 8
        mov     ecx, r13d
        sub     ecx, ebp
        jmp     .copy
.whole:
        mov     ecx, r13d
.copy:
        call    ne_read
        jc      .recover
        lea     rsi, [net_rx_frames]
        mov     ecx, r13d
        inc     qword [net_rx_packets]
        call    net_receive
.release:
        mov     [ne_next_page], r12b
        cmp     r12b, [ne_rx_first]
        jne     .boundary
        movzx   r12d, byte [ne_rx_end]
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
