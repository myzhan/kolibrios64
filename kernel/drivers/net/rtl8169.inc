include 'rtl-registers.inc'

; RTL8169/8110, RTL8168/8111, RTL810x and RTL8139C+ use 16-byte descriptors.
RTL_DESC_COUNT = 32             ; RTL8169.asm NUM_RX_DESC / NUM_TX_DESC
RTL_DESC_BUFFER = 2048
RTL_DESC_OWN = 1 shl 31
RTL_DESC_EOR = 1 shl 30
RTL_DESC_FS = 1 shl 29
RTL_DESC_LS = 1 shl 28
RTL_DESC_RX_ERROR = (1 shl 21) or (1 shl 19) or (1 shl 18)

if RTL_DESC_COUNT > 32 | RTL_DESC_COUNT * 16 > NET_Q_PAGES * 4096 | RTL_DESC_BUFFER + NET_FRAME_CAP > MM_PAGE_SIZE
        err 'Realtek descriptors exceed the completion bitmap or DMA area'
end if

rtl8169_init:
        mov     ecx, 0x38               ; original RTL8169 transmit poll
        xor     edx,edx
        jmp     rtl_desc_init
rtl_cp_init:
        mov     ecx, 0xd9               ; RTL8139C+ transmit poll
        xor     edx,edx
        jmp     rtl_desc_init
rtl8168_init:
        mov     ecx,0x38
        mov     edx,RTL_PCIE_GIGABIT
        jmp     rtl_desc_init
rtl810x_init:
        mov     ecx,0x38
        mov     edx,RTL_PCIE_FAST
rtl_desc_init:
        app_enter
        mov     ebp, ecx
        mov     r13d,edx
        mov     r15d,ebx
        xor     r12d,r12d
        test    r13d,r13d
        jz      .reset_chip
        lea     ecx,[r15+4]
        call    pci_cfg_read
        movzx   edx,ax
        and     edx,not 4              ; stop any previous owner's DMA
        call    pci_cfg_write
        call    net_pci_wake
        jc      .fail
.reset_chip:
        rtl_reg 0x3c
        xor     eax, eax
        rtl_write ax
        rtl_reg 0x37
        mov     al, 0x10
        rtl_write al
        mov     ecx, 65536
.reset:
        rtl_read al
        test    al, 0x10
        jz      .identify
        pause
        loop    .reset
        jmp     .fail
.identify:
        cmp     ebp,0xd9
        je      .mac
        rtl_reg 0x40
        rtl_read eax
        test    r13d,r13d
        jnz     .pcie_version
        and     eax,0xfc800000
        lea     rdi,[rtl8169_versions]
        mov     ecx,RTL8169_VERSION_COUNT
        cld
        repne scasd
        jne     .fail
        mov     r12d,RTL8169_VERSION_COUNT
        sub     r12d,ecx               ; 1–6 in original driver order
        jmp     .mac
.pcie_version:
        call    rtl_pcie_identify
        test    eax,eax
        jz      .fail
        mov     r12d,eax
.mac:
        rtl_reg 0
        rtl_read eax
        mov     [net_mac], eax
        add     rdx,4
        rtl_read ax
        mov     [net_mac + 4], ax
        mov     eax, [net_mac]
        movzx   ecx, word [net_mac + 4]
        or      eax,ecx
        jz      .fail
        test    byte [net_mac], 1
        jnz     .fail
        cmp     ebp, 0xd9
        je      .dma
        test    r13d,r13d
        jnz     .pcie_phy
        mov     ecx,r12d
        call    rtl8169_configure_phy
        jc      .fail
        jmp     .dma
.pcie_phy:
        call    rtl_pcie_phy
        jc      .fail
.dma:
        call    net_dma_base
        test    eax, eax
        jnz     .fail
        mov     rbx, rdx
        ; One identity-mapped page per slot. Keep RX in the first 2 KiB
        ; and the corresponding TX payload separate in the second half.
        xor     r14d, r14d
.allocate:
        call    pmm_alloc_page
        test    eax, eax
        jnz     .free
        mov     [rtl_desc_pages + r14*4], edx
        inc     r14d
        cmp     r14d, RTL_DESC_COUNT
        jb      .allocate
        lea     rdi, [net_rx_ring]
        lea     rsi, [net_tx_ring]
        xor     ecx, ecx
.pair:
        mov     eax, [rtl_desc_pages + rcx*4]
        mov     dword [rdi], RTL_DESC_OWN or RTL_DESC_BUFFER
        mov     dword [rdi + 4], 0
        mov     [rdi + 8], rax
        add     eax, RTL_DESC_BUFFER
        mov     qword [rsi], 0
        mov     [rsi + 8], rax
        add     rdi, 16
        add     rsi, 16
        inc     ecx
        cmp     ecx, RTL_DESC_COUNT
        jb      .pair
        or      dword [rdi - 16], RTL_DESC_EOR
        or      dword [rsi - 16], RTL_DESC_EOR
        mov     dword [rtl_desc_tx_slot], 0
        mov     dword [rtl_desc_pending], 0
        mov     byte [net_tx_busy], 0
        mov     [rtl_desc_poll], bp
        mov     dword [rtl_desc_rx_slot], 0
        sfence
        rtl_reg 0x50
        mov     al, 0xc0                ; unlock configuration
        rtl_write al
        rtl_reg 0xe0
        mov     ax, 3                   ; C+ RX and TX enables
        cmp     ebp, 0xd9
        je      .set_cp
        mov     ax, 8                   ; RTL8169 PCI multiple-read/write
        cmp     r12d,2
        jb      .set_cp
        cmp     r12d,3
        ja      .set_cp
        or      ax,1 shl 14             ; analog PLL on RTL8169S/8110S
.set_cp:
        rtl_write ax
        test    r13d,r13d
        jnz     .coalesce
        cmp     r12d,5
        jb      .coalesce
        mov     ecx,0x000fff00
        mov     eax,0x00ffff00
        cmp     r12d,6
        cmove   ecx,eax
        rtl_reg 0x53
        rtl_read al
        test    al,1                    ; Config2.PCI_Clock_66MHz
        jz      .write_magic
        or      ecx,0xff
.write_magic:
        rtl_reg 0x7c
        mov     eax,ecx
        rtl_write eax
.coalesce:
        rtl_reg 0xe2
        xor     eax, eax
        rtl_write ax
        rtl_reg 0xe4
        mov     eax, ebx
        rtl_write eax
        add     rdx,4
        mov     rax, rbx
        shr     rax, 32
        rtl_write eax
        rtl_reg 0x20
        lea     rax, [rbx + net_tx_ring - net_rx_ring]
        rtl_write eax
        add     rdx,4
        shr     rax, 32
        rtl_write eax
        rtl_reg 0xda
        mov     ax, RTL_DESC_BUFFER
        rtl_write ax
        rtl_reg 0xec
        mov     al, 0x3f                ; early transmit threshold
        rtl_write al
        test    r13d,r13d
        jz      .enable_queues
        cmp     r12d,40
        jb      .enable_bus_master
        rtl_reg 0xf0
        rtl_read eax
        and     eax,not (1 shl 19)    ; release RXDV gating on OCP revisions
        rtl_write eax
.enable_bus_master:
        lea     ecx,[r15+4]
        call    pci_cfg_read
        movzx   edx,ax
        or      edx,4
        call    pci_cfg_write
.enable_queues:
        rtl_reg 0x37
        mov     al, 0x0c
        rtl_write al
        rtl_reg 0x40
        mov     eax, 0x03000700         ; interframe gap, transmit DMA burst
        rtl_write eax
        rtl_reg 0x08                   ; MAR0..7 as in RTL8169.asm
        mov     eax, -1
        rtl_write eax
        rtl_reg 0x0c
        rtl_write eax
        rtl_reg 0x44
        mov     eax, 0x0000e70e         ; physical match, broadcast, multicast, RX DMA burst
        rtl_write eax
        rtl_reg 0x50
        xor     eax, eax
        rtl_write al
        test    r13d,r13d
        jz      .ready
        call    rtl_pcie_carrier
.ready:
        mov     eax, 1
        jmp     .out
.free:
        test    r14d, r14d
        jz      .fail
        dec     r14d
        xor     ecx, ecx
        xchg    ecx, [rtl_desc_pages + r14*4]
        call    pmm_free_page
        jmp     .free
.fail:
        cmp     qword [rtl_desc_regs],0
        jns     .clear_regs
        mov     rcx,RTL_MMIO_VA
        call    vmm_unmap_page
.clear_regs:
        mov     qword [rtl_desc_regs],0
        xor     eax, eax
.out:
        app_leave
        ret

include 'rtl8169-phy.inc'
include 'rtl8168-pcie.inc'

rtl_desc_send:
        app_enter
        mov     ebx, [rtl_desc_tx_slot]
        bt      [rtl_desc_pending], ebx
        jc      .out
        mov     eax, ebx
        shl     eax, 4
        lea     r8, [net_tx_ring + rax]
        test    dword [r8], RTL_DESC_OWN
        jnz     .out
        mov     eax, ecx
        lea     rsi, [net_tx_frame]
        mov     edi, [rtl_desc_pages + rbx*4]
        add     edi, RTL_DESC_BUFFER
        cld
        rep movsb
        or      eax, RTL_DESC_OWN or RTL_DESC_FS or RTL_DESC_LS
        cmp     ebx, RTL_DESC_COUNT - 1
        jne     .publish
        or      eax, RTL_DESC_EOR
.publish:
        mov     dword [r8 + 4], 0
        bts     [rtl_desc_pending], ebx
        sfence
        mov     [r8], eax
        sfence
        inc     ebx
        and     ebx, RTL_DESC_COUNT - 1
        mov     [rtl_desc_tx_slot], ebx
        bt      [rtl_desc_pending], ebx
        setc    byte [net_tx_busy]
        movzx   edx,word [rtl_desc_poll]
        add     rdx,[rtl_desc_regs]
        mov     al, 0x40                ; normal-priority queue
        rtl_write al
        inc     qword [net_tx_packets]
.out:
        app_leave
        ret

; RTL8169.asm .txloop. Pending bits replace the old software buffer
; pointers. Reclaim every completed slot, even if an earlier one is busy.
rtl_desc_reap:
        mov     edx, [rtl_desc_pending]
        test    edx, edx
        jz      .out
.next:
        bsf     r8d, edx
        btr     edx, r8d
        mov     eax, r8d
        shl     eax, 4
        test    byte [net_tx_ring + rax + 3], 0x80
        jnz     .owned
        lfence
        btr     [rtl_desc_pending], r8d
.owned:
        test    edx, edx
        jnz     .next
        mov     eax, [rtl_desc_tx_slot]
        bt      [rtl_desc_pending], eax
        setc    byte [net_tx_busy]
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
        mov     esi, [rtl_desc_pages + r12*4]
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
        cmp     dword [pci_intx_index],0
        jne     .done
        cmp     dword [pci_msi_function],0
        jne     .done
        rtl_reg 0x3e
        mov     ax, 0xffff
        rtl_write ax
.done:
        app_leave
        ret
