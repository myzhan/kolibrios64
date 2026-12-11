; DEC Tulip, adapted from the original dec21x4x driver.
; These controllers use 32-bit DMA descriptors even in long mode.
TULIP_RX_COUNT = 8
TULIP_RX_BYTES = 2048
TULIP_TX_BUFFER = net_tx_ring + 256
TULIP_SROM_READ = (1 shl 11) or (1 shl 14)
TULIP_MODE = 0x022e0000             ; MII, store-and-forward, half duplex
TULIP_21040_TP = 0x00420000
TULIP_21041_TP = 0x80020000

macro tulip_read csr
        nic_port csr * 8
        in      eax,dx
end macro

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
        mov     r12d,ebx
        call    net_pci_wake
        jc      .fail
        cmp     r14d,NET_CARD_TULIP
        jne     .awake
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
        mov     ecx,12                 ; 10 us, covering the CSR reset hold time
        call    pit_poll_delay
        jc      .fail
        mov     ecx, 100000
.reset:
        tulip_read 0
        test    al, 1
        jz      .mac
        pause
        loop    .reset
        jmp     .fail
.mac:
        mov     r15d,TULIP_MODE
        mov     byte [tulip_link_mask],0
        mov     byte [tulip_link_invert],0
        mov     byte [tulip_phy],0xff
        mov     byte [tulip_mdio_shifted],0
        mov     word [tulip_gep_mask],0
        mov     word [tulip_gep_invert],0
        mov     qword [tulip_media_due],0
        mov     byte [tulip_nway_phase],0
        mov     word [tulip_nway_advert],0
        lea     rdi,[tulip_nway_leaves]
        xor     eax,eax
        mov     ecx,7
        rep stosq
        cmp     r14d,NET_CARD_DEC21040
        je      .prom
        cmp     r14d,NET_CARD_DEC21041
        jne     .srom
        tulip_read 9
        test    eax,0x8000             ; 21041 may expose the 21040 compatibility interface
        jnz     .prom
        mov     r15d,TULIP_21041_TP
        mov     byte [tulip_link_mask],4
.srom:
        call    tulip_srom_mac
        jmp     .check_mac
.prom:
        call    tulip_prom_mac
        jc      .fail
        mov     r15d,TULIP_21040_TP
        mov     byte [tulip_link_mask],2
.check_mac:
        test    byte [net_mac], 1
        jnz     .fail
        mov     eax, [net_mac]
        movzx   ecx,word [net_mac+4]
        or      eax,ecx
        jz      .fail
        cmp     r14d,NET_CARD_DEC21140
        je      .media21140
        cmp     r14d,NET_CARD_TULIP
        jne     .dma
        lea     ecx,[r12+0x2c]
        call    pci_cfg_read
        mov     ecx,eax               ; subsystem vendor and device ID
        jmp     .media
.media21140:
        xor     ecx,ecx
.media:
        call    tulip_configure_media
        test    eax,eax
        jz      .fail
        mov     r15d,eax
.dma:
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
        call    tulip_select_media
        lea     ecx,[r12+4]
        call    pci_cfg_read
        movzx   edx,ax
        or      edx,4                 ; ring and setup frame now belong to this driver
        call    pci_cfg_write
        mov     r8d,r15d
        or      r8d,1 shl 13
        tulip_write 6,r8d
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
        or      r8d,2
        tulip_write 6,r8d
        cmp     byte [tulip_nway_phase],0
        je      .sample_carrier
        call    tulip_nway_trigger
.sample_carrier:
        call    tulip_carrier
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

tulip_select_media:
        cmp     r14d,NET_CARD_DEC21140
        je      .out                  ; configured from SROM before DMA setup
        cmp     r14d,NET_CARD_TULIP
        je      .out
        cmp     r15d,TULIP_MODE
        je      .out
        tulip_write 13,0              ; disable the SIA during configuration
        cmp     r15d,TULIP_21040_TP
        jne     .sia21041
        tulip_write 11,0x6969
        tulip_write 13,4              ; 10BASE-T
        ret
.sia21041:
        tulip_write 14,0x7f3f
        tulip_write 15,8
        tulip_write 13,0xef05         ; 10BASE-T
.out:
        ret

tulip_carrier:
        cmp     byte [tulip_phy],0xff
        jne     tulip_mii_carrier
        cmp     byte [tulip_nway_phase],0
        jne     tulip_nway_poll
tulip_fixed_carrier:
        movzx   ecx,word [tulip_gep_mask]
        test    ecx,ecx
        jnz     .gep
        movzx   ecx,byte [tulip_link_mask]
        test    ecx,ecx
        jz      .out
        tulip_read 12
        xor     al,[tulip_link_invert]
.sample:
        test    eax,ecx
        setnz   cl
        jmp     net_set_carrier
.out:
        ret
.gep:
        tulip_read 15
        shr     eax,16
        xor     ax,[tulip_gep_invert]
        jmp     .sample

; The 21040 exposes each PROM byte once CSR9 bit 31 says it is ready.
tulip_prom_mac:
        tulip_write 9,0
        lea     rdi,[net_mac]
        mov     r9d,6
.byte:
        mov     ecx,100000
.poll:
        tulip_read 9
        test    eax,eax
        jns     .store
        pause
        loop    .poll
        stc
        ret
.store:
        stosb
        dec     r9d
        jnz     .byte
        clc
        ret

tulip_srom_mac:
        mov     esi,0xff
        mov     ecx,8
        call    tulip_srom_read
        ; A 6-bit device has driven the dummy zero by this clock.
        bt      eax,18
        sbb     ebp,ebp
        and     ebp,2
        add     ebp,6
        lea     rdi,[tulip_srom_header]
        mov     r13d,13
        cmp     r14d,NET_CARD_DEC21140
        je      .full_rom
        cmp     r14d,NET_CARD_TULIP
        jne     .read
.full_rom:
        mov     ecx,ebp
        mov     r13d,1
        shl     r13d,cl
        lea     eax,[r13*2]
        mov     [tulip_rom_size],ax
        lea     rdi,[tulip_rom]
.read:
        xor     ebx,ebx
.word:
        mov     esi,ebx
        mov     ecx,ebp
        call    tulip_srom_read
        stosw
        inc     ebx
        cmp     ebx,r13d
        jb      .word
        lea     rsi,[r13*2]
        neg     rsi
        add     rsi,rdi
        lea     rdx,[rsi+20]
        mov     rax,[rsi]
        cmp     rax,[rsi+16]
        cmove   rdx,rsi                ; older EEPROM layout repeats the station address
        mov     eax,[rdx]
        mov     [net_mac],eax
        mov     ax,[rdx+4]
        mov     [net_mac+4],ax
        ret

; ESI = word address, ECX = address width. Return sampled bits in EAX.
tulip_srom_read:
        nic_port 9 * 8
        mov     eax, TULIP_SROM_READ
        out     dx, eax
        mov     r8d,6
        shl     r8d,cl
        or      esi,r8d
        mov     r9d,4
        shl     r9d,cl
        xor     r10d,r10d
.command:
        mov     eax, TULIP_SROM_READ or 1
        test    esi, r9d
        jz      .clock
        or      al, 4
.clock:
        call    tulip_srom_clock
        bt      eax,3
        adc     r10d,r10d
        shr     r9d,1
        jnz     .command
        mov     ecx, 16
.data:
        mov     eax, TULIP_SROM_READ or 1
        call    tulip_srom_clock
        bt      eax, 3
        adc     r10d,r10d
        loop    .data
        mov     eax, TULIP_SROM_READ
        out     dx, eax
        mov     eax,r10d
        ret
tulip_srom_clock:
        out     dx, eax
        mov     r8d, eax
        in      eax, dx
        lea     eax, [r8 + 2]
        out     dx, eax
        in      eax, dx
        ret

include 'tulip-media.inc'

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
        call    tulip_carrier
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
