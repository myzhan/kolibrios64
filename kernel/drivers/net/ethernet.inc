; One active Ethernet interface. Prefer the existing VirtIO path when present.
net_init:
        app_enter
        call    virtio_net_init
        cmp     byte [net_ready], 0
        je      .legacy
        mov     qword [net_ops], virtio_net_ops
        mov     dword [net_driver_kind], NET_CARD_VIRTIO
        jmp     .out
.legacy:
        cmp     byte [net_dma_blocked], 0
        jne     .out
        xor     r12d, r12d
.next:
        mov     ecx, r12d
        call    pci_next_function
        test    eax, eax
        jz      .out
        lea     r12d, [rdx + 1]
        mov     ebx, r8d
        cmp     eax, 0x100e8086         ; 82540EM
        je      .intel
        cmp     eax, 0x100c8086         ; 82544GC copper
        je      .intel
        cmp     eax, 0x100f8086         ; 82545EM copper
        je      .intel
        cmp     eax, 0x10d38086         ; 82574L PCIe
        je      .i82574
        cmp     eax, 0x10c98086         ; 82576 PCIe copper physical function
        je      .i82576
        cmp     ax, 0x8086
        jne     .other_vendor
        shr     eax, 16
        lea     rdi, [eepro_pci_ids]
        mov     ecx, EEPRO_ID_COUNT
        repne scasw
        jne     .next
        lea     r13, [eepro_ops]
        mov     r14d, NET_CARD_I8255X
        mov     r15d, 0x405
        lea     ecx, [rbx + 0x14]      ; PRO/100 I/O window is BAR1
        jmp     .io_bar
.other_vendor:
        cmp     eax, 0x00191011         ; DEC 21143
        je      .tulip
        cmp     eax, 0x20001022         ; AMD PCnet-PCI
        je      .pcnet
        cmp     eax, 0x816910ec
        je      .rtl8169
        cmp     eax, 0x813910ec
        je      .rtl
        cmp     eax, 0x802910ec
        jne     .next
        lea     r13, [ne_net_ops]
        mov     r14d, NET_CARD_RTL8029
        mov     r15d, 0x401             ; port I/O, polled interrupts
        jmp     .enable
.intel:
        mov     r14d, NET_CARD_I8254X
        jmp     .intel_ops
.i82574:
        mov     r14d, NET_CARD_I82574
        jmp     .intel_ops
.i82576:
        mov     r14d, NET_CARD_I82576
.intel_ops:
        lea     r13, [intel_net_ops]
        mov     r15d, 0x406             ; MMIO and bus master
        jmp     .command
.tulip:
        lea     r13, [tulip_ops]
        mov     r14d, NET_CARD_TULIP
        mov     r15d, 0x405
        jmp     .enable
.pcnet:
        lea     r13, [pcnet_ops]
        mov     r14d, NET_CARD_PCNET
        mov     r15d, 0x405
        jmp     .enable
.rtl:
        lea     ecx, [rbx + 8]
        call    pci_cfg_read
        cmp     al, 0x20               ; RTL8139C+ revision
        jne     .rtl_legacy
        lea     r13, [rtl_cp_ops]
        mov     r14d, NET_CARD_RTL8139_CP
        jmp     .rtl_master
.rtl8169:
        lea     r13, [rtl8169_ops]
        mov     r14d, NET_CARD_RTL8169
        jmp     .rtl_master
.rtl_legacy:
        lea     r13, [rtl_net_ops]
        mov     r14d, NET_CARD_RTL8139
.rtl_master:
        mov     r15d, 0x405             ; also enable PCI bus mastering
.enable:
        lea     ecx, [rbx + 0x10]
.io_bar:
        call    pci_cfg_read
        test    al, 1
        jz      .next
        and     eax, -4
        jz      .next
        cmp     eax, 0xff00
        ja      .next
        mov     [net_iobase], ax
.command:
        lea     ecx, [rbx + 4]
        call    pci_cfg_read
        movzx   ebp, ax
        mov     edx, ebp
        or      edx, r15d
        call    pci_cfg_write
        call    qword [r13 + 24]
        test    eax, eax
        jnz     .bound
        cmp     r14d, NET_CARD_RTL8139_CP
        jne     .restore
        lea     r13, [rtl_net_ops]
        mov     r14d, NET_CARD_RTL8139
        call    rtl8139_init
        test    eax, eax
        jnz     .bound
.restore:
        lea     ecx, [rbx + 4]
        mov     edx, ebp
        call    pci_cfg_write
        jmp     .next
.bound:
        mov     [net_ops], r13
        mov     [net_driver_kind], r14d
        mov     byte [net_ready], 1
.out:
        app_leave
        ret

net_send:
        cmp     byte [net_tx_busy], 0
        jne     net_noop
        cmp     ecx, NET_FRAME_CAP
        ja      net_noop
        ; Pad short frames without exposing bytes from the previous packet.
        lea     rdx, [net_tx_frame]
.pad:
        cmp     ecx, 60
        jae     .send
        mov     byte [rdx + rcx], 0
        inc     ecx
        jmp     .pad
.send:
        mov     rax, [net_ops]
        jmp     qword [rax]
net_reap_tx:
        mov     rax, [net_ops]
        jmp     qword [rax + 8]
net_pump:
        cmp     byte [net_ready], 0
        je      net_noop
        mov     rax, [net_ops]
        jmp     qword [rax + 16]
net_noop:
        ret
; Out: EAX status, RDX physical base of the contiguous, page-aligned DMA workspace.
net_dma_base:
        sub     rsp, 104                ; 32-byte call area, 64-byte VMM result, alignment
        lea     rcx, [net_rx_ring]
        lea     rdx, [rsp + 32]
        call    mm_vmm_resolve
        mov     rdx, [rsp + 80]
        add     rsp, 104
        ret

align 8
net_no_ops:      dq net_noop, net_noop, net_noop
virtio_net_ops:  dq virtio_net_send, virtio_net_reap, virtio_net_pump
rtl_cp_ops:      dq rtl_desc_send, rtl_desc_reap, rtl_desc_pump, rtl_cp_init
rtl8169_ops:     dq rtl_desc_send, rtl_desc_reap, rtl_desc_pump, rtl8169_init
rtl_net_ops:     dq rtl8139_send, rtl8139_reap, rtl8139_pump, rtl8139_init
tulip_ops:       dq tulip_send, tulip_reap, tulip_pump, tulip_init
pcnet_ops:       dq pcnet_send, pcnet_reap, pcnet_pump, pcnet_init
intel_net_ops:   dq i8254x_send, i8254x_reap, i8254x_pump, i8254x_init
eepro_ops:       dq eepro_send, eepro_reap, eepro_pump, eepro_init
ne_net_ops:      dq ne8029_send, ne8029_reap, ne8029_pump, ne8029_init

macro nic_port offset
        mov     dx, [net_iobase]
        add     dx, offset
end macro
