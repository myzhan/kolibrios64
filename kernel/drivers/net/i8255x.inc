; Intel EtherExpress PRO/100. Use the original driver's EEPROM protocol and
; configuration, with a polled command unit and eight simplified receive FDs.
EEPRO_RFD_BYTES = 2048
EEPRO_RFD_COUNT = 8
if EEPRO_RFD_BYTES * EEPRO_RFD_COUNT > NET_RX_COUNT * NET_FRAME_CAP
        err 'PRO/100 receive list exceeds DMA area'
end if
eepro_pci_ids:
        dw 0x1029,0x1030,0x1031,0x1032,0x1033,0x1034,0x1038,0x1039
        dw 0x103a,0x103b,0x103c,0x103d,0x103e,0x1050,0x1051,0x1052
        dw 0x1053,0x1054,0x1055,0x1056,0x1057,0x1059,0x1064,0x1065
        dw 0x1066,0x1067,0x1068,0x1069,0x106a,0x106b,0x1091,0x1092
        dw 0x1093,0x1094,0x1095,0x10fe,0x1209,0x1229,0x2449,0x2459
        dw 0x245d,0x27dc
EEPRO_ID_COUNT = ($ - eepro_pci_ids) / 2
eepro_config:
        db 22,8,0,0,0,0x80,0x32,3,1,0,0x2e,0,0x60,0,0xf2,0x48,0,0x40,0xf2,0x80,0x3f,5

; PC-compatible port 80h I/O delay cycles. Preserve AL for the next clock edge.
eepro_delay:
        push    rax
        in      al, 0x80
        in      al, 0x80
        pop     rax
        ret
; EAX holds CS and the next DI bit. Return DO in bit 3.
eepro_clock:
        out     dx, al
        call    eepro_delay
        or      al, 1
        out     dx, al
        call    eepro_delay
        in      al, dx
        ret
eepro_read_mac:
        nic_port 14
        mov     eax, 0x4802
        out     dx, ax
        mov     esi, 0xc0000000         ; start, READ (10), zero address
        xor     ecx, ecx
.width:
        shl     esi, 1
        sbb     eax, eax
        and     eax, 4
        or      al, 2
        call    eepro_clock
        inc     ecx
        test    al, 8                   ; dummy zero follows final address bit
        jz      .found
        cmp     ecx, 12
        jb      .width
        jmp     .fail
.found:
        lea     ebx, [rcx - 3]
        cmp     ebx, 6
        jb      .fail
        cmp     ebx, 8
        ja      .fail
        xor     ebp, ebp
.word:
        xor     al, al
        out     dx, al
        call    eepro_delay
        mov     al, 2
        out     dx, al
        mov     ecx, 29
        sub     ecx, ebx
        mov     esi, ebp
        shl     esi, cl
        or      esi, 0xc0000000
        lea     ecx, [rbx + 3]
.command:
        shl     esi, 1
        sbb     eax, eax
        and     eax, 4
        or      al, 2
        call    eepro_clock
        loop    .command
        xor     esi, esi
        mov     ecx, 16
.bit:
        mov     al, 2
        call    eepro_clock
        bt      eax, 3
        adc     esi, esi
        loop    .bit
        mov     [net_mac + rbp * 2], si
        inc     ebp
        cmp     ebp, 3
        jb      .word
        xor     al, al
        out     dx, al
        mov     eax, [net_mac]
        or      ax, [net_mac + 4]
        jz      .fail
        test    byte [net_mac], 1
        jnz     .fail
        mov     eax, 1
        ret
.fail:
        xor     eax, eax
        out     dx, al
        ret

; ESI = SCB command, EDI = pointer/base. CF set if command was never issued.
eepro_command:
        nic_port 2
        mov     ecx, 100000
.wait:
        in      al, dx
        test    al, al
        jz      .ready
        pause
        loop    .wait
        stc
        ret
.ready:
        nic_port 4
        mov     eax, edi
        out     dx, eax
        nic_port 2
        mov     eax, esi
        or      ah, 1                   ; mask PCI interrupt
        sfence
        out     dx, ax
        clc
        ret

eepro_cu_start:
        mov     edi, [eepro_dma]
        add     edi, net_tx_ring - net_rx_ring
        mov     esi, 0x10
        jmp     eepro_command
eepro_config_start:
        call    eepro_cu_start
        jc      .out
        mov     ecx, 1000000
.wait:
        mov     ax, [net_tx_ring]
        test    ax, ax
        js      .done
        pause
        loop    .wait
        stc
        ret
.done:
        test    ah, 0x20
        jnz     .out
        stc
.out:
        ret
eepro_reset:
        nic_port 8
        xor     eax, eax
        out     dx, eax
        mov     ecx, 1024               ; let PORT reset complete before touching SCB
.wait:
        call    eepro_delay
        loop    .wait
        ret
eepro_init:
        app_enter
        call    net_dma_base
        test    eax, eax
        jnz     .fail
        lea     rax, [rdx + net_rx_frames - net_rx_ring + EEPRO_RFD_COUNT * EEPRO_RFD_BYTES - 1]
        shr     rax, 32                 ; CU/RU offsets and DMA are 32-bit
        jnz     .fail
        mov     [eepro_dma], edx
        call    eepro_reset
        call    eepro_read_mac
        test    eax, eax
        jz      .fail
        xor     edi, edi
        mov     esi, 0x60               ; CU and RU base zero, absolute addresses
        call    eepro_command
        jc      .reset_fail
        mov     esi, 6
        call    eepro_command
        jc      .reset_fail
        mov     dword [net_tx_ring], 0x80010000 ; IA setup, end of list
        mov     dword [net_tx_ring + 4], -1
        mov     eax, [net_mac]
        mov     [net_tx_ring + 8], eax
        mov     ax, [net_mac + 4]
        mov     [net_tx_ring + 12], ax
        call    eepro_config_start
        jc      .reset_fail
        mov     dword [net_tx_ring], 0x80020000 ; configure
        lea     rsi, [eepro_config]
        lea     rdi, [net_tx_ring + 8]
        mov     ecx, 22
        rep movsb
        call    eepro_config_start
        jc      .reset_fail
        mov     eax, [eepro_dma]
        add     eax, net_rx_frames - net_rx_ring
        lea     rdi, [net_rx_frames]
        mov     ecx, EEPRO_RFD_COUNT
.rfd:
        mov     dword [rdi], 0
        add     eax, EEPRO_RFD_BYTES
        mov     [rdi + 4], eax
        mov     dword [rdi + 8], -1    ; simplified RFD, data follows status
        mov     dword [rdi + 12], NET_FRAME_CAP shl 16
        add     rdi, EEPRO_RFD_BYTES
        loop    .rfd
        mov     word [rdi - EEPRO_RFD_BYTES + 2], 0x8000
        sub     eax, EEPRO_RFD_COUNT * EEPRO_RFD_BYTES
        mov     [rdi - EEPRO_RFD_BYTES + 4], eax
        mov     dword [eepro_rx_slot], 0
        call    eepro_ru_start
        jc      .reset_fail
        mov     eax, 1
        jmp     .out
.reset_fail:
        call    eepro_reset
.fail:
        xor     eax, eax
.out:
        app_leave
        ret
eepro_ru_start:
        imul    edi, [eepro_rx_slot], EEPRO_RFD_BYTES
        add     edi, [eepro_dma]
        add     edi, net_rx_frames - net_rx_ring
        mov     esi, 1
        jmp     eepro_command

eepro_send:
        app_enter
        ; The config selects standard TCBs. A single external TBD also works
        ; on the 82557 which predates the extended transmit descriptor.
        mov     [net_tx_ring + 20], ecx
        mov     dword [net_tx_ring], 0x800c0000
        mov     dword [net_tx_ring + 4], -1
        mov     eax, [eepro_dma]
        add     eax, net_tx_ring - net_rx_ring
        lea     edx, [rax + 16]
        mov     [net_tx_ring + 8], edx
        mov     dword [net_tx_ring + 12], 0x01208000
        add     eax, 256
        mov     [net_tx_ring + 16], eax
        lea     rsi, [net_tx_frame]
        lea     rdi, [net_tx_ring + 256]
        rep movsb
        call    eepro_cu_start
        jc      .out
        mov     byte [net_tx_busy], 1
        inc     qword [net_tx_packets]
.out:
        app_leave
        ret
eepro_reap:
        test    byte [net_tx_ring + 1], 0x80
        jz      .out
        mov     byte [net_tx_busy], 0
.out:
        ret
eepro_pump:
        app_enter
        mov     ebp, EEPRO_RFD_COUNT
        mov     ebx, [eepro_rx_slot]
.next:
        call    eepro_reap
        imul    eax, ebx, EEPRO_RFD_BYTES
        lea     r12, [net_rx_frames + rax]
        mov     ax, [r12]
        test    ax, ax
        jns     .check_ru
        lfence
        test    ah, 0x20
        jz      .release
        movzx   ecx, word [r12 + 12]
        and     ecx, 0x3fff
        cmp     ecx, 14
        jb      .release
        cmp     ecx, NET_FRAME_CAP
        ja      .release
        lea     rsi, [r12 + 16]
        inc     qword [net_rx_packets]
        call    net_receive
.release:
        ; Move EL to the consumed FD before allowing the chip past the old tail.
        mov     word [r12 + 12], 0
        mov     dword [r12], 0x80000000
        sfence
        lea     eax, [rbx - 1]
        and     eax, EEPRO_RFD_COUNT - 1
        imul    eax, EEPRO_RFD_BYTES
        mov     word [net_rx_frames + rax + 2], 0
        inc     ebx
        and     ebx, EEPRO_RFD_COUNT - 1
        mov     [eepro_rx_slot], ebx
        dec     ebp
        jnz     .next
.check_ru:
        nic_port 0
        in      al, dx
        and     al, 0x3c
        cmp     al, 8                   ; RU No Resources after reaching EL
        jne     .out
        ; Only restart at the software head once all completed FDs were drained.
        imul    eax, ebx, EEPRO_RFD_BYTES
        test    byte [net_rx_frames + rax + 1], 0x80
        jnz     .out
        call    eepro_ru_start
.out:
        app_leave
        ret
