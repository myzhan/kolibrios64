; AMD Am79C970A, PCI ID 1022:2000. WIO CSR/BCR registers, software style 2.
PCNET_SLOTS = 8
PCNET_INIT_BLOCK = net_rx_ring + 256
PCNET_RX_BYTES = 1536

macro pcnet_select index
        nic_port 0x12
        mov     ax, index
        out     dx, ax
end macro

pcnet_init:
        app_enter
        nic_port 0x18                   ; allow reset from either I/O mode
        in      eax, dx
        nic_port 0x14
        in      ax, dx
        pcnet_select 0
        nic_port 0x10
        in      ax, dx
        cmp     ax, 4                   ; reset returns to WIO and STOP
        jne     .fail
        pcnet_select 20
        nic_port 0x16
        mov     ax, 2
        out     dx, ax
        in      ax, dx
        cmp     al, 2
        jne     .fail
        pcnet_select 2                  ; auto-select medium
        nic_port 0x16
        in      ax, dx
        or      ax, 2
        out     dx, ax
        call    net_dma_base
        test    eax, eax
        jnz     .fail
        mov     rbx, rdx
        lea     rax, [rbx + net_rx_frames - net_rx_ring + PCNET_SLOTS * PCNET_RX_BYTES - 1]
        shr     rax, 32
        jnz     .fail
        lea     rdi, [PCNET_INIT_BLOCK]
        xor     eax, eax
        mov     ecx, 8
        rep stosd
        mov     word [PCNET_INIT_BLOCK + 2], 0x3030
        mov     dword [PCNET_INIT_BLOCK + 20], ebx
        lea     eax, [rbx + net_tx_ring - net_rx_ring]
        mov     dword [PCNET_INIT_BLOCK + 24], eax
        mov     dx, [net_iobase]
        lea     rdi, [net_mac]
        lea     rsi, [PCNET_INIT_BLOCK + 4]
        mov     ecx, 6
.mac:
        in      al, dx
        mov     [rsi], al
        stosb
        inc     rsi
        inc     dx
        loop    .mac
        lea     rdi, [net_rx_ring]
        lea     rsi, [net_tx_ring]
        lea     eax, [rbx + net_rx_frames - net_rx_ring]
        lea     r8d, [rbx + net_tx_ring + 256 - net_rx_ring]
        mov     ecx, PCNET_SLOTS
.rings:
        mov     [rdi], eax
        mov     dword [rdi + 4], 0x80000000 or (0xffff and -PCNET_RX_BYTES)
        mov     qword [rdi + 8], 0
        mov     [rsi], r8d
        mov     dword [rsi + 4], 0
        mov     qword [rsi + 8], 0
        add     eax, PCNET_RX_BYTES
        add     rdi, 16
        add     rsi, 16
        loop    .rings
        sfence
        add     ebx, PCNET_INIT_BLOCK - net_rx_ring
        pcnet_select 1
        nic_port 0x10
        mov     ax, bx
        out     dx, ax
        pcnet_select 2
        nic_port 0x10
        shr     ebx, 16
        mov     ax, bx
        out     dx, ax
        pcnet_select 0
        nic_port 0x10
        mov     ax, 1                   ; INIT
        out     dx, ax
        mov     ecx, 65536
.wait:
        in      ax, dx
        test    ax, 0x0100
        jnz     .start
        pause
        loop    .wait
        mov     ax, 4
        out     dx, ax
.fail:
        xor     eax, eax
        jmp     .out
.start:
        mov     ax, 0x0102              ; acknowledge IDON and start; IENA stays clear
        out     dx, ax
        mov     eax, 1
.out:
        app_leave
        ret

pcnet_send:
        app_enter
        mov     ebx, ecx
        lea     rsi, [net_tx_frame]
        lea     rdi, [net_tx_ring + 256]
        rep movsb
        mov     eax, [pcnet_tx_slot]
        shl     eax, 4
        lea     rdi, [net_tx_ring + rax]
        neg     ebx
        mov     dword [rdi + 8], 0
        mov     [rdi + 4], bx
        sfence
        mov     word [rdi + 6], 0x8300  ; OWN | STP | ENP
        sfence
        pcnet_select 0
        nic_port 0x10
        mov     ax, 8                   ; demand transmit
        out     dx, ax
        mov     byte [net_tx_busy], 1
        inc     qword [net_tx_packets]
        app_leave
        ret

pcnet_reap:
        cmp     byte [net_tx_busy], 0
        je      .out
        mov     eax, [pcnet_tx_slot]
        shl     eax, 4
        test    byte [net_tx_ring + rax + 7], 0x80
        jnz     .out
        inc     dword [pcnet_tx_slot]
        and     dword [pcnet_tx_slot], PCNET_SLOTS - 1
        mov     byte [net_tx_busy], 0
.out:
        ret

pcnet_pump:
        app_enter
        mov     ebx, PCNET_SLOTS
.next:
        call    pcnet_reap
        mov     r12d, [pcnet_rx_slot]
        mov     eax, r12d
        shl     eax, 4
        lea     r13, [net_rx_ring + rax]
        mov     ax, [r13 + 6]
        test    ax, 0x8000
        jnz     .out
        lfence
        and     ax, 0x4300
        cmp     ax, 0x0300              ; good, single descriptor
        jne     .release
        mov     ecx, [r13 + 8]
        and     ecx, 0xfff
        sub     ecx, 4                  ; MCNT includes FCS
        cmp     ecx, 14
        jb      .release
        cmp     ecx, PCNET_RX_BYTES - 4
        ja      .release
        imul    eax, r12d, PCNET_RX_BYTES
        lea     rsi, [net_rx_frames + rax]
        inc     qword [net_rx_packets]
        call    net_receive
.release:
        mov     dword [r13 + 8], 0
        sfence
        mov     word [r13 + 6], 0x8000
        inc     r12d
        and     r12d, PCNET_SLOTS - 1
        mov     [pcnet_rx_slot], r12d
        dec     ebx
        jnz     .next
.out:
        pcnet_select 0
        nic_port 0x10
        in      ax, dx
        and     ax, 0x7f00             ; acknowledge latched causes only
        out     dx, ax
        app_leave
        ret
