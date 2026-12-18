; DEC Tulip, adapted from the original dec21x4x driver.
; These controllers use 32-bit DMA descriptors even in long mode.
; Share the full frame arena. A 12-packet UDP burst can arrive before
; the next pump, including the sentinel on the second socket.
TULIP_RX_COUNT = NET_RX_COUNT
TULIP_RX_BYTES = NET_FRAME_CAP
if (TULIP_RX_COUNT and (TULIP_RX_COUNT-1)) | (TULIP_RX_BYTES and 3)
        err 'Tulip ring must wrap by mask and use dword-aligned frames'
end if
if TULIP_RX_BYTES - 4 < 1518 | TULIP_RX_BYTES - 4 > 2047
        err 'Tulip descriptor length must fit an Ethernet frame with FCS and the 11-bit size field'
end if
TULIP_TX_COUNT = 4               ; dec21x4x.asm TX_RING_SIZE
TULIP_TX_BUFFER = net_tx_ring + 256
if TULIP_TX_COUNT * 16 > 256 | 256 + TULIP_TX_COUNT * NET_FRAME_CAP > NET_Q_PAGES * 4096
        err 'Tulip transmit buffers overlap or exceed the Ethernet DMA area'
end if
TULIP_SROM_READ = (1 shl 11) or (1 shl 14)
TULIP_MODE = 0x022e0000             ; MII, store-and-forward, half duplex
TULIP_21040_TP = 0x00420000
TULIP_21041_TP = 0x80020000
TULIP_MII_CSR9 = 0
TULIP_MII_COMET = 1
TULIP_MII_PNIC = 2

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

; dec21x4x.asm chiplist CSR7 for DC21x4x / MX9871x. Use this subset
; on clones too: PNIC link pass/fail bits belong to its NWay state machine.
TULIP_IRQ_EVENTS = 0x0001ebef
TULIP_IRQ_CAUSES = TULIP_IRQ_EVENTS and 0x7fff
tulip_irq_masked:
        tulip_read 7
        test    eax,0x1ffff
        ret

tulip_irq_enable:
        tulip_write 7,TULIP_IRQ_EVENTS
        tulip_read 7
        and     eax,0x1ffff
        cmp     eax,TULIP_IRQ_EVENTS
        ret

tulip_irq_disable:
        tulip_write 7,0
        ret

tulip_irq_ack:
        ; Sample once. W1C only observed causes and summary bits before
        ; draining DMA, so later completions remain asserted.
        tulip_read 5
        cmp     eax,-1
        je      .out
        and     eax,TULIP_IRQ_EVENTS
        test    eax,TULIP_IRQ_CAUSES
        jz      .out
        tulip_write 5,eax
.out:
        ret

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
        cmp     r14d,NET_CARD_AN985
        jne     .stop
        call    tulip_an985_mac         ; firmware or EEPROM loaded the address
.stop:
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
        mov     byte [tulip_mii_bus],TULIP_MII_CSR9
        mov     byte [tulip_mx_mode],0
        mov     word [tulip_gep_mask],0
        mov     word [tulip_gep_invert],0
        mov     qword [tulip_media_due],0
        mov     byte [tulip_nway_phase],0
        mov     word [tulip_nway_advert],0
        lea     rdi,[tulip_nway_leaves]
        xor     eax,eax
        mov     ecx,7
        rep stosq
        cmp     r14d,NET_CARD_AN985
        jne     .check_pnic
        mov     byte [tulip_mii_bus],TULIP_MII_COMET
        jmp     .check_mac
.check_pnic:
        cmp     r14d,NET_CARD_PNIC
        jne     .check_rom
        mov     byte [tulip_mii_bus],TULIP_MII_PNIC
        call    tulip_pnic_mac
        jc      .fail
        jmp     .check_mac
.check_rom:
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
        je      .media_no_subsystem
        cmp     r14d,NET_CARD_AX88140
        je      .media_no_subsystem
        cmp     r14d,NET_CARD_AN985
        je      .media_no_subsystem
        cmp     r14d,NET_CARD_PNIC
        je      .media_no_subsystem
        cmp     r14d,NET_CARD_MX98713
        je      .macronix
        cmp     r14d,NET_CARD_MX98715
        je      .macronix
        cmp     r14d,NET_CARD_TULIP
        jne     .dma
        lea     ecx,[r12+0x2c]
        call    pci_cfg_read
        mov     ecx,eax               ; subsystem vendor and device ID
        jmp     .media
.macronix:
        call    tulip_mx_setup
.media_no_subsystem:
        xor     ecx,ecx
.media:
        call    tulip_configure_media
        test    eax,eax
        jz      .fail
        cmp     byte [tulip_mx_mode],TULIP_MX_EXTERNAL
        jne     .media_family
        cmp     byte [tulip_phy],0xff
        je      .media_mode
        or      eax,TULIP_MX_PCS or TULIP_MX_SCRAMBLER
        jmp     .media_mode
.media_family:
        cmp     r14d,NET_CARD_AX88140
        je      .asix_mode
        cmp     r14d,NET_CARD_AN985
        je      .comet_mode
        cmp     r14d,NET_CARD_PNIC
        jne     .media_mode
        cmp     byte [tulip_phy],0xff
        je      .media_mode
        tulip_write 15,1              ; PNIC external MII
        mov     eax,0x814c0000
        jmp     .media_mode
.comet_mode:
        mov     eax,0x00040000         ; COMET integrated PHY mode
        jmp     .media_mode
.asix_mode:
        mov     eax,0x100              ; AX88140 hash-only address filter
        cmp     byte [tulip_phy],0xff
        je      .media_mode
        or      eax,0x00040000
.media_mode:
        mov     r15d,eax
.dma:
        call    net_dma_base
        test    eax, eax
        jnz     .fail
        lea     rax, [rdx + net_rx_frames - net_rx_ring + TULIP_RX_COUNT * TULIP_RX_BYTES - 1]
        shr     rax, 32
        jnz     .fail
        mov     ebp, edx
        cmp     r14d,NET_CARD_PNIC
        jne     .rx_ring
        xor     eax,eax
        mov     [pnic_rx_parts],al
        lea     rdi,[net_rx_frames]
        mov     ecx,TULIP_RX_COUNT * TULIP_RX_BYTES / 4
        rep stosd
.rx_ring:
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
        lea     rdi,[net_tx_ring]
        mov     ecx,TULIP_TX_COUNT
.tx:
        mov     qword [rdi],0
        mov     [rdi+8],rax
        add     eax,NET_FRAME_CAP
        add     rdi,16
        loop    .tx
        or      dword [rdi-12],1 shl 25
        mov     dword [tulip_rx_slot],0
        mov     dword [tulip_tx_slot],0
        mov     dword [tulip_tx_last],0
        mov     byte [net_tx_busy],0
        cmp     r14d,NET_CARD_AX88140
        je      .direct_filter
        cmp     r14d,NET_CARD_AN985
        je      .direct_filter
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
        jmp     .rings_ready
.direct_filter:
        call    tulip_filter_direct
.rings_ready:
        sfence
        tulip_write 0, 0x00004800     ; burst length 8, cache alignment 32 bytes
        tulip_write 7, 0
        tulip_write 3, ebp
        tulip_write 4, ebx
        call    tulip_select_media
        lea     ecx,[r12+4]
        call    pci_cfg_read
        movzx   edx,ax
        or      edx,4                 ; ring descriptors are ready for bus mastering
        call    pci_cfg_write
        mov     r8d,r15d
        or      r8d,1 shl 13
        tulip_write 6,r8d
        cmp     r14d,NET_CARD_AX88140
        je      .start_rx
        cmp     r14d,NET_CARD_AN985
        je      .start_rx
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
        cmp     r14d,NET_CARD_TULIP
        jne     .rx_mode
        or      r8d,1 shl 7             ; CSR6_PM, retain station unicast filter
.rx_mode:
        tulip_write 6,r8d
        cmp     byte [tulip_mx_mode],TULIP_MX_INTERNAL
        jne     .dec_nway
        call    tulip_mx_trigger
        jmp     .sample_carrier
.dec_nway:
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
        cmp     byte [tulip_mx_mode],0
        jne     .out
        cmp     r14d,NET_CARD_DEC21140
        je      .out                  ; configured from SROM before DMA setup
        cmp     r14d,NET_CARD_TULIP
        je      .out
        cmp     r14d,NET_CARD_AX88140
        je      .out
        cmp     r14d,NET_CARD_AN985
        je      .out
        cmp     r14d,NET_CARD_PNIC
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
        cmp     byte [tulip_mii_bus],TULIP_MII_PNIC
        je      tulip_pnic_carrier
        cmp     byte [tulip_mx_mode],TULIP_MX_INTERNAL
        je      tulip_mx_carrier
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
        cmp     r14d,NET_CARD_AX88140
        je      .full_rom
        cmp     r14d,NET_CARD_MX98713
        je      .full_rom
        cmp     r14d,NET_CARD_MX98715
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
        cmp     r14d,NET_CARD_MX98713
        je      .mx_address
        cmp     r14d,NET_CARD_MX98715
        jne     .address
.mx_address:
        call    tulip_mx_srom_address
.address:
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

include 'tulip-direct.inc'
include 'tulip-pnic.inc'
include 'tulip-macronix.inc'
include 'tulip-media.inc'

; The setup descriptor above has TER set, so hardware returns to slot 0.
; Data descriptors keep TER only on slot 3. Track cur_tx/last_tx as unsigned
; counters so a full ring never aliases the empty state.
tulip_send:
        app_enter
        mov     eax,[tulip_tx_slot]
        sub     eax,[tulip_tx_last]
        cmp     eax,TULIP_TX_COUNT
        jae     .busy
        mov     eax,[tulip_tx_slot]
        and     eax,TULIP_TX_COUNT-1
        mov     edx,eax
        shl     edx,4
        lea     rdx,[net_tx_ring+rdx]
        test    byte [rdx+3],0x80
        jnz     .busy
        imul    edi,eax,NET_FRAME_CAP
        lea     rdi,[TULIP_TX_BUFFER+rdi]
        lea     rsi,[net_tx_frame]
        mov     ebx,ecx
        rep movsb
        or      ebx,(1 shl 31) or (1 shl 30) or (1 shl 29) ; IC, LS, FS
        cmp     eax,TULIP_TX_COUNT-1
        jne     .submit
        or      ebx,1 shl 25
.submit:
        mov     [rdx+4],ebx
        sfence
        mov     dword [rdx],0x80000000
        sfence
        inc     dword [tulip_tx_slot]
        inc     qword [net_tx_packets]
        tulip_write 1, 1
        app_leave
        jmp     tulip_tx_status
.busy:
        mov     byte [net_tx_busy],1
        app_leave
        ret

tulip_reap:
        mov     eax,[tulip_tx_last]
.next:
        cmp     eax,[tulip_tx_slot]
        je      .done
        mov     edx,eax
        and     edx,TULIP_TX_COUNT-1
        shl     edx,4
        test    byte [net_tx_ring+rdx+3],0x80
        jnz     .done
        inc     eax
        jmp     .next
.done:
        mov     [tulip_tx_last],eax
tulip_tx_status:
        mov     eax,[tulip_tx_slot]
        sub     eax,[tulip_tx_last]
        cmp     eax,TULIP_TX_COUNT
        setae   byte [net_tx_busy]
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
        jne     .fragment
        cmp     byte [tulip_mii_bus],TULIP_MII_PNIC
        jne     .length
        mov     byte [pnic_rx_parts],0
.length:
        shr     ecx, 16
        and     ecx, 0x3fff
        sub     ecx, 4                 ; remove FCS
        cmp     ecx, 14
        jb      .release
        cmp     ecx, TULIP_RX_BYTES - 8 ; descriptor capacity less FCS
        ja      .release
        imul    eax, r12d, TULIP_RX_BYTES
        lea     rsi, [net_rx_frames + rax]
        inc     qword [net_rx_packets]
        call    net_receive
        jmp     .release
.fragment:
        cmp     byte [tulip_mii_bus],TULIP_MII_PNIC
        jne     .release
        imul    eax,r12d,TULIP_RX_BYTES
        lea     rsi,[net_rx_frames+rax]
        call    tulip_pnic_rx_fragment
.release:
        cmp     byte [tulip_mii_bus],TULIP_MII_PNIC
        jne     .return_rx
        imul    eax,r12d,TULIP_RX_BYTES
        lea     rdi,[net_rx_frames+rax]
        xor     eax,eax
        mov     ecx,PNIC_RX_CHUNK / 4
        rep stosd
        sfence
.return_rx:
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
        cmp     dword [pci_intx_index],0
        jne     .resume
        cmp     dword [pci_msi_function],0
        jne     .resume
        call    tulip_irq_ack
.resume:
        tulip_write 2, 1
.done:
        app_leave
        ret
