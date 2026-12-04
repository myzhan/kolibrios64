; Original PCI RTL8169 and RTL8139C+ share 16-byte DMA descriptors.
; Later RTL8111/RTL8168 and RTL8169 derivatives require their own PHY setup.
RTL_DESC_COUNT = 8
RTL_DESC_BUFFER = 2048
RTL_DESC_OWN = 1 shl 31
RTL_DESC_EOR = 1 shl 30
RTL_DESC_FS = 1 shl 29
RTL_DESC_LS = 1 shl 28
RTL_DESC_RX_ERROR = (1 shl 21) or (1 shl 19) or (1 shl 18)
RTL_DESC_TX = net_tx_ring + 256

if RTL_DESC_COUNT * RTL_DESC_BUFFER > NET_RX_COUNT * NET_FRAME_CAP
        err 'Realtek descriptor buffers exceed Ethernet DMA area'
end if

rtl8169_init:
        mov     ecx, 0x38               ; original RTL8169 transmit poll
        jmp     rtl_desc_init
rtl_cp_init:
        mov     ecx, 0xd9               ; RTL8139C+ transmit poll
rtl_desc_init:
        app_enter
        mov     ebp, ecx
        cmp     ebp, 0x38
        jne     .reset_device
        nic_port 0x40
        in      eax, dx
        test    eax, 0xfc800000         ; original RTL8169 MAC version
        jnz     .fail
.reset_device:
        nic_port 0x3c
        xor     eax, eax
        out     dx, ax
        nic_port 0x37
        mov     al, 0x10
        out     dx, al
        mov     ecx, 65536
.reset:
        in      al, dx
        test    al, 0x10
        jz      .mac
        pause
        loop    .reset
        jmp     .fail
.mac:
        mov     dx, [net_iobase]
        in      eax, dx
        mov     [net_mac], eax
        add     dx, 4
        in      ax, dx
        mov     [net_mac + 4], ax
        mov     eax, [net_mac]
        or      ax, [net_mac + 4]
        jz      .fail
        test    byte [net_mac], 1
        jnz     .fail
        cmp     ebp, 0xd9
        je      .dma
        call    rtl8169_negotiate
        jc      .fail
.dma:
        call    net_dma_base
        test    eax, eax
        jnz     .fail
        mov     rbx, rdx
        lea     rax, [rbx + net_rx_frames - net_rx_ring]
        lea     rdi, [net_rx_ring]
        mov     ecx, RTL_DESC_COUNT
.rx:
        mov     dword [rdi], RTL_DESC_OWN or RTL_DESC_BUFFER
        mov     dword [rdi + 4], 0
        mov     [rdi + 8], rax
        add     rax, RTL_DESC_BUFFER
        add     rdi, 16
        loop    .rx
        or      dword [rdi - 16], RTL_DESC_EOR
        mov     dword [net_tx_ring], RTL_DESC_EOR
        mov     dword [net_tx_ring + 4], 0
        lea     rax, [rbx + RTL_DESC_TX - net_rx_ring]
        mov     qword [net_tx_ring + 8], rax
        mov     [rtl_desc_poll], bp
        mov     dword [rtl_desc_rx_slot], 0
        sfence
        nic_port 0x50
        mov     al, 0xc0                ; unlock configuration
        out     dx, al
        nic_port 0xe0
        mov     ax, 3                   ; C+ RX and TX enables
        cmp     ebp, 0xd9
        je      .set_cp
        mov     ax, 8                   ; RTL8169 PCI multiple-read/write
.set_cp:
        out     dx, ax
        nic_port 0xe2
        xor     eax, eax
        out     dx, ax
        nic_port 0xe4
        mov     eax, ebx
        out     dx, eax
        add     dx, 4
        mov     rax, rbx
        shr     rax, 32
        out     dx, eax
        nic_port 0x20
        lea     rax, [rbx + net_tx_ring - net_rx_ring]
        out     dx, eax
        add     dx, 4
        shr     rax, 32
        out     dx, eax
        nic_port 0xda
        mov     ax, RTL_DESC_BUFFER
        out     dx, ax
        nic_port 0xec
        mov     al, 0x3f                ; early transmit threshold
        out     dx, al
        nic_port 0x37
        mov     al, 0x0c
        out     dx, al
        nic_port 0x40
        mov     eax, 0x03000700         ; interframe gap, transmit DMA burst
        out     dx, eax
        nic_port 0x44
        mov     eax, 0x0000e70a         ; physical match, broadcast, RX DMA burst
        out     dx, eax
        nic_port 0x50
        xor     eax, eax
        out     dx, al
        mov     eax, 1
        jmp     .out
.fail:
        xor     eax, eax
.out:
        app_leave
        ret

; Preserve the PHY's 10/100 advertisement. Use the original 8169 copper
; gigabit advertisement and let autonegotiation continue after binding.
rtl8169_negotiate:
        nic_port 0x6c
        in      al, dx
        test    al, 0x80                ; TBI fibre uses its existing SIA link
        jnz     .fibre
        nic_port 0x60
        mov     eax, 0x80090300         ; MII CTRL1000, advertise full and half
        call    rtl8169_phy_write
        jc      .out
        mov     eax, 0x80001200         ; BMCR: enable and restart negotiation
        jmp     rtl8169_phy_write
.fibre:
        clc
.out:
        ret
rtl8169_phy_write:
        out     dx, eax
        mov     ecx, 65536
.wait:
        in      eax, dx
        test    eax, eax
        jns     .done
        pause
        loop    .wait
        stc
        ret
.done:
        clc
        ret

rtl_desc_send:
        app_enter
        mov     ebx, ecx
        lea     rsi, [net_tx_frame]
        lea     rdi, [RTL_DESC_TX]
        rep movsb
        or      ebx, RTL_DESC_OWN or RTL_DESC_EOR or RTL_DESC_FS or RTL_DESC_LS
        mov     dword [net_tx_ring + 4], 0
        sfence
        mov     [net_tx_ring], ebx
        sfence
        mov     dx, [net_iobase]
        add     dx, [rtl_desc_poll]
        mov     al, 0x40                ; normal-priority queue
        out     dx, al
        mov     byte [net_tx_busy], 1
        inc     qword [net_tx_packets]
        app_leave
        ret

rtl_desc_reap:
        test    byte [net_tx_ring + 3], 0x80
        jnz     .out
        mov     byte [net_tx_busy], 0
.out:
        ret

rtl_desc_pump:
        app_enter
        mov     ebx, RTL_DESC_COUNT
.next:
        call    rtl_desc_reap
        mov     r12d, [rtl_desc_rx_slot]
        mov     eax, r12d
        shl     eax, 4
        lea     r13, [net_rx_ring + rax]
        mov     ecx, [r13]
        test    ecx, ecx
        js      .out
        lfence
        mov     eax, ecx
        and     eax, RTL_DESC_FS or RTL_DESC_LS or RTL_DESC_RX_ERROR
        cmp     eax, RTL_DESC_FS or RTL_DESC_LS
        jne     .release
        and     ecx, 0x1fff
        sub     ecx, 4
        cmp     ecx, 14
        jb      .release
        cmp     ecx, NET_FRAME_CAP
        ja      .release
        imul    eax, r12d, RTL_DESC_BUFFER
        lea     rsi, [net_rx_frames + rax]
        inc     qword [net_rx_packets]
        call    net_receive
.release:
        mov     eax, RTL_DESC_OWN or RTL_DESC_BUFFER
        inc     r12d
        cmp     r12d, RTL_DESC_COUNT
        jb      .rearm
        or      eax, RTL_DESC_EOR
        xor     r12d, r12d
.rearm:
        mov     dword [r13 + 4], 0
        sfence
        mov     [r13], eax
        mov     [rtl_desc_rx_slot], r12d
        dec     ebx
        jnz     .next
.out:
        nic_port 0x3e
        mov     ax, 0xffff
        out     dx, ax
        app_leave
        ret
