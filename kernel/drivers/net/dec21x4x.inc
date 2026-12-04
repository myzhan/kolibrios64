; DEC 21143 Tulip, adapted from the original dec21x4x driver.
; The 21143 uses 32-bit DMA descriptors even in long mode.
TULIP_RX_COUNT = 8
TULIP_RX_BYTES = 2048
TULIP_TX_BUFFER = net_tx_ring + 256
TULIP_SROM_READ = (1 shl 11) or (1 shl 14)
TULIP_MODE = 0x022e0000             ; MII, store-and-forward, half duplex

if TULIP_RX_COUNT * TULIP_RX_BYTES > NET_RX_COUNT * NET_FRAME_CAP
        err 'Tulip RX buffers exceed Ethernet DMA area'
end if
macro tulip_write csr, value
        nic_port csr * 8
        mov     eax, value
        out     dx, eax
end macro

tulip_init:
        app_enter
        lea     ecx, [rbx + 0x40]      ; PCI driver area, clear sleep and snooze
        call    pci_cfg_read
        test    eax, 0xc0000000
        jz      .awake
        and     eax, 0x3fffffff
        mov     edx, eax
        call    pci_cfg_write
.awake:
        tulip_write 7, 0
        tulip_write 6, 0
        tulip_write 0, 1
        mov     ecx, 100000
.reset:
        in      eax, dx
        test    al, 1
        jz      .mac
        pause
        loop    .reset
        jmp     .fail
.mac:
        lea     rdi, [net_mac]
        mov     ebx, 10               ; SROM station address begins at byte 20
.word:
        mov     esi, ebx
        call    tulip_srom_read
        stosw
        inc     ebx
        cmp     ebx, 13
        jb      .word
        test    byte [net_mac], 1
        jnz     .fail
        mov     eax, [net_mac]
        or      ax, [net_mac + 4]
        jz      .fail
        call    net_dma_base
        test    eax, eax
        jnz     .fail
        lea     rax, [rdx + net_rx_frames - net_rx_ring + TULIP_RX_COUNT * TULIP_RX_BYTES - 1]
        shr     rax, 32
        jnz     .fail
        mov     ebp, edx
        lea     eax, [rbp + net_rx_frames - net_rx_ring]
        lea     rdi, [net_rx_ring]
        mov     ecx, TULIP_RX_COUNT
.rx:
        mov     dword [rdi], 0x80000000 ; OWN
        mov     dword [rdi + 4], TULIP_RX_BYTES - 4
        mov     [rdi + 8], eax
        mov     dword [rdi + 12], 0
        add     eax, TULIP_RX_BYTES
        add     rdi, 16
        loop    .rx
        or      dword [rdi - 12], 1 shl 25 ; end of receive ring
        lea     ebx, [rbp + net_tx_ring - net_rx_ring]
        lea     eax, [rbp + TULIP_TX_BUFFER - net_rx_ring]
        mov     [net_tx_ring + 8], eax
        mov     dword [net_tx_ring + 12], 0
        ; Sixteen perfect-filter entries, each MAC word stored twice.
        lea     rdi, [TULIP_TX_BUFFER]
        mov     ecx, 15
.filter:
        lea     rsi, [net_mac]
        call    tulip_filter_address
        loop    .filter
        mov     eax, -1
        stosd
        stosd
        stosd
        mov     dword [net_tx_ring + 4], (1 shl 27) or (1 shl 25) or 192
        mov     dword [net_tx_ring], 0x80000000
        sfence
        tulip_write 0, 0x00004800     ; burst length 8, cache alignment 32 bytes
        tulip_write 7, 0
        tulip_write 3, ebp
        tulip_write 4, ebx
        tulip_write 6, TULIP_MODE or (1 shl 13)
        tulip_write 1, 1
        mov     ecx, 100000
.filter_wait:
        test    byte [net_tx_ring + 3], 0x80
        jz      .start_rx
        pause
        loop    .filter_wait
        tulip_write 0, 1              ; stop DMA before releasing the workspace
        jmp     .fail
.start_rx:
        tulip_write 5, 0x1ffff
        tulip_write 6, TULIP_MODE or (1 shl 13) or 2
        mov     eax, 1
        jmp     .out
.fail:
        xor     eax, eax
.out:
        app_leave
        ret

tulip_filter_address:
        lodsw
        stosw
        stosw
        lodsw
        stosw
        stosw
        lodsw
        stosw
        stosw
        ret

; ESI = 6-bit SROM word address, return AX.
tulip_srom_read:
        nic_port 9 * 8
        mov     eax, TULIP_SROM_READ
        out     dx, eax
        or      esi, 6 shl 6
        mov     ecx, 1 shl 8
.command:
        mov     eax, TULIP_SROM_READ or 1
        test    esi, ecx
        jz      .clock
        or      al, 4
.clock:
        call    tulip_srom_clock
        shr     ecx, 1
        jnz     .command
        xor     esi, esi
        mov     ecx, 16
.data:
        mov     eax, TULIP_SROM_READ or 1
        call    tulip_srom_clock
        bt      eax, 3
        adc     esi, esi
        loop    .data
        mov     eax, TULIP_SROM_READ
        out     dx, eax
        mov     eax, esi
        ret
tulip_srom_clock:
        out     dx, eax
        mov     r8d, eax
        in      eax, dx
        lea     eax, [r8 + 2]
        out     dx, eax
        in      eax, dx
        ret

tulip_send:
        app_enter
        mov     eax, ecx
        lea     rsi, [net_tx_frame]
        lea     rdi, [TULIP_TX_BUFFER]
        rep movsb
        or      eax, (1 shl 30) or (1 shl 29) or (1 shl 25) ; last, first, end of ring
        mov     [net_tx_ring + 4], eax
        sfence
        mov     dword [net_tx_ring], 0x80000000
        sfence
        tulip_write 1, 1
        mov     byte [net_tx_busy], 1
        inc     qword [net_tx_packets]
        app_leave
        ret

tulip_reap:
        test    byte [net_tx_ring + 3], 0x80
        jnz     .out
        mov     byte [net_tx_busy], 0
.out:
        ret

tulip_pump:
        app_enter
        mov     ebx, TULIP_RX_COUNT
.next:
        call    tulip_reap
        mov     r12d, [tulip_rx_slot]
        mov     eax, r12d
        shl     eax, 4
        lea     r13, [net_rx_ring + rax]
        mov     eax, [r13]
        test    eax, eax
        js      .out
        lfence
        mov     ecx, eax
        and     eax, 0x8300            ; error summary, first and last flags
        cmp     eax, 0x0300
        jne     .release
        shr     ecx, 16
        and     ecx, 0x3fff
        sub     ecx, 4                 ; remove FCS
        cmp     ecx, 14
        jb      .release
        cmp     ecx, NET_FRAME_CAP
        ja      .release
        imul    eax, r12d, TULIP_RX_BYTES
        lea     rsi, [net_rx_frames + rax]
        inc     qword [net_rx_packets]
        call    net_receive
.release:
        mov     dword [r13], 0x80000000
        inc     r12d
        and     r12d, TULIP_RX_COUNT - 1
        mov     [tulip_rx_slot], r12d
        dec     ebx
        jnz     .next
.out:
        cmp     ebx, TULIP_RX_COUNT
        je      .done
        sfence
        tulip_write 5, 0x1ffff
        tulip_write 2, 1
.done:
        app_leave
        ret
