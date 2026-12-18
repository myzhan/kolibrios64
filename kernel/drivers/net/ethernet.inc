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
        jz      .eisa
        lea     r12d, [rdx + 1]
        mov     ebx, r8d
        cmp     eax, 0x10008086         ; 82542 1000BASE-SX
        je      .i82542
        cmp     eax, 0x10d38086         ; 82574L PCIe
        je      .i82574
        cmp     eax, 0x10c98086         ; 82576 PCIe copper physical function
        je      .i82576
        cmp     eax, 0x15a18086         ; Lynx Point PCH with I218-V (2)
        je      .i218
        cmp     ax, 0x8086
        jne     .other_vendor
        shr     eax, 16
        mov     ecx, eax
        call    i8254x_match_fiber
        test    eax, eax
        jnz     .intel_fiber
        call    i8254x_match_copper
        test    eax, eax
        jnz     .intel
        mov     eax, ecx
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
        cmp     ax,0x10de
        jne     .other_nic
        shr     eax,16
        lea     rdi,[nvnet_ids]
        mov     ecx,NVNET_COUNT
        repne scasw
        jne     .next
        mov     [nvnet_id],ax
        lea     r13,[nvnet_ops]
        mov     r14d,NET_CARD_FORCEDETH
        mov     r15d,0x402
        jmp     .command
.other_nic:
        cmp     ax,0x1969
        jne     .other_legacy
        shr     eax,16
        lea     rdi,[alx_ids]
        mov     ecx,ALX_COUNT
        repne scasw
        jne     .next
        mov     [alx_id],ax
        lea     r13,[alx_ops]
        mov     r14d,NET_CARD_AR81XX
        mov     r15d,0x402
        jmp     .command
.other_legacy:
        cmp     ax,0x10b7
        je      .threecom
        cmp     eax,SIS900_PCI_ID
        je      .sis
        cmp     eax,SIS7016_PCI_ID
        je      .sis
        cmp     eax,MTD800_PCI_ID
        je      .myson
        cmp     eax,MTD803_PCI_ID
        je      .myson
        cmp     eax,MTD891_PCI_ID
        je      .myson
        cmp     eax,R6040_PCI_ID
        je      .rdc
        cmp     eax,0x30431106
        je      .rhine
        cmp     eax,0x61001106
        je      .rhine
        cmp     eax,0x30651106
        je      .rhine
        cmp     eax,0x31061106
        je      .rhine
        cmp     eax,0x30531106
        je      .rhine
        cmp     eax, 0x00191011         ; DEC 21143
        je      .tulip
        cmp     eax, 0x00021011         ; DEC 21040
        je      .dc21040
        cmp     eax, 0x00141011         ; DEC 21041
        je      .dc21041
        cmp     eax, 0x00091011         ; DEC 21140
        je      .dc21140
        cmp     eax, 0x1400125b         ; ASIX AX88140
        je      .ax88140
        cmp     eax, 0x09851317         ; ADMtek AN985
        je      .an985
        cmp     eax, 0x000211ad         ; Lite-On LC82C168 PNIC
        je      .pnic
        cmp     eax, 0x051210d9         ; Macronix MX98713 and MX98713A
        je      .mx98713
        cmp     eax, 0x053110d9         ; Macronix MX98715 family
        je      .mx98715
        cmp     eax, 0x20001022         ; AMD PCnet-PCI
        je      .pcnet
        cmp     eax, 0x26251022         ; PCnet/FAST III
        je      .pcnet
        cmp     eax, 0x20011022         ; PCnet/Home
        je      .pcnet
        cmp     eax, 0x816910ec
        je      .rtl8169
        cmp     eax, 0x816710ec
        je      .rtl8169
        cmp     eax, 0x011616ec
        je      .rtl8169
        cmp     eax, 0x43001186
        je      .rtl8169
        cmp     eax, 0x816810ec
        je      .rtl8168
        cmp     eax, 0x813610ec
        je      .rtl810x
        cmp     eax, 0x813910ec
        je      .rtl
        lea     rdi,[rtl8139_oem_ids]
        mov     ecx,RTL8139_OEM_ID_COUNT
        repne scasd
        je      .rtl_legacy
        cmp     eax, 0x802910ec
        jne     .next
        lea     r13, [ne_net_ops]
        mov     r14d, NET_CARD_RTL8029
        mov     r15d, 0x401             ; port I/O, polled interrupts
        jmp     .enable
.intel:
        mov     r14d, NET_CARD_I8254X
        jmp     .intel_ops
.i82542:
        lea     ecx, [rbx + 8]
        call    pci_cfg_read
        sub     al, 2                   ; 82542 revisions 2.0 and 2.1
        cmp     al, 1
        ja      .next
        mov     r14d, NET_CARD_I82542
        jmp     .intel_ops
.intel_fiber:
        mov     r14d, NET_CARD_I8254X_FIBER
        jmp     .intel_ops
.i82574:
        mov     r14d, NET_CARD_I82574
        jmp     .intel_ops
.i82576:
        mov     r14d, NET_CARD_I82576
        jmp     .intel_ops
.i218:
        mov     r14d, NET_CARD_I218
.intel_ops:
        lea     r13, [intel_net_ops]
        mov     r15d, 0x406             ; MMIO and bus master
        cmp     r14d, NET_CARD_I8254X
        je      .intel_ports
        cmp     r14d, NET_CARD_I8254X_FIBER
        jne     .command
.intel_ports:
        or      r15d, 1                 ; PCI/PCI-X reset through the I/O window
        jmp     .command
.rhine:
        mov     [rhine_id],eax
        lea     r13,[rhine_ops]
        mov     r14d,NET_CARD_RHINE
        mov     r15d,0x401             ; DMA enabled after a verified MAC reset
        jmp     .enable
.threecom:
        shr     eax,16
        call    xl_match
        test    rax,rax
        jz      .next
        mov     ax,[rax+2]
        mov     [xl_flags],ax
        lea     r13,[xl_ops]
        mov     r14d,NET_CARD_3C59X
        test    ax,XL_VORTEX
        jz      .threecom_io
        mov     r14d,NET_CARD_3C59X_VORTEX
.threecom_io:
        mov     r15d,0x401             ; enable bus mastering after descriptor setup
        jmp     .enable
.sis:
        lea     r13,[sis900_ops]
        mov     r14d,NET_CARD_SIS900
        mov     r15d,0x401
        jmp     .enable
.myson:
        lea     r13,[mtd_ops]
        mov     r14d,NET_CARD_MTD80X
        mov     r15d,0x401
        jmp     .enable
.rdc:
        lea     r13,[r6040_ops]
        mov     r14d,NET_CARD_R6040
        mov     r15d,0x401             ; leave DMA disabled until the rings are ready
        jmp     .enable
.tulip:
        mov     r14d, NET_CARD_TULIP
        jmp     .dec_ops
.dc21040:
        mov     r14d,NET_CARD_DEC21040
        jmp     .dec_ops
.dc21041:
        mov     r14d,NET_CARD_DEC21041
        jmp     .dec_ops
.dc21140:
        mov     r14d,NET_CARD_DEC21140
        jmp     .dec_ops
.ax88140:
        mov     r14d,NET_CARD_AX88140
        jmp     .dec_ops
.an985:
        mov     r14d,NET_CARD_AN985
        jmp     .dec_ops
.pnic:
        mov     r14d,NET_CARD_PNIC
        jmp     .dec_ops
.mx98713:
        mov     r14d,NET_CARD_MX98713
        jmp     .dec_ops
.mx98715:
        mov     r14d,NET_CARD_MX98715
.dec_ops:
        lea     r13,[tulip_ops]
        mov     r15d,0x401
        jmp     .enable
.pcnet:
        lea     r13, [pcnet_ops]
        mov     r14d, NET_CARD_PCNET
        mov     r15d, 0x401
        jmp     .enable
.rtl:
        lea     ecx, [rbx + 8]
        call    pci_cfg_read
        cmp     al, 0x20               ; RTL8139C+ revision
        jne     .rtl_legacy
        lea     r13, [rtl_cp_ops]
        mov     r14d, NET_CARD_RTL8139_CP
        jmp     .rtl_desc
.rtl8169:
        lea     r13, [rtl8169_ops]
        mov     r14d, NET_CARD_RTL8169
        jmp     .rtl_desc
.rtl8168:
        lea     r13,[rtl8168_ops]
        mov     r14d,NET_CARD_RTL8168
        jmp     .rtl_pcie
.rtl810x:
        lea     r13,[rtl810x_ops]
        mov     r14d,NET_CARD_RTL810X
.rtl_pcie:
        call    rtl_desc_select_regs
        test    eax,eax
        jz      .next
        lea     r15d,[rax+0x400]       ; DMA stays disabled until ring setup
        jmp     .command
.rtl_desc:
        call    rtl_desc_select_regs
        test    eax,eax
        jz      .next
        lea     r15d,[rax+0x404]
        jmp     .command
.rtl_legacy:
        lea     r13, [rtl_net_ops]
        mov     r14d, NET_CARD_RTL8139
        mov     r15d, 0x401             ; enable DMA once the rings are ready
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
        cmp     r14d, NET_CARD_I82542
        je      .disable_mwi
        cmp     r14d,NET_CARD_PNIC
        jne     .cardbus_command
.disable_mwi:
        and     edx, not 0x10           ; 82542 reset erratum or PNIC's lack of MWI
.cardbus_command:
        cmp     r14d,NET_CARD_3C59X
        je      .threecom_command
        cmp     r14d,NET_CARD_3C59X_VORTEX
        jne     .rtl_command
.threecom_command:
        and     edx,not 6              ; keep CardBus memory decode off until BAR2 is mapped
        jmp     .enable_command
.rtl_command:
        cmp     r14d,NET_CARD_FORCEDETH
        je      .clear_bus_master
        cmp     r14d,NET_CARD_AR81XX
        je      .clear_bus_master
        cmp     r13,tulip_ops
        je      .clear_bus_master
        cmp     r13,pcnet_ops
        jne     .rtl_select
.clear_bus_master:
        and     edx,not 4
        jmp     .enable_command
.rtl_select:
        cmp     r14d,NET_CARD_RTL8168
        je      .rtl_decode
        cmp     r14d,NET_CARD_RTL810X
        je      .rtl_decode
        cmp     r14d,NET_CARD_RTL8139_CP
        je      .rtl_decode
        cmp     r14d,NET_CARD_RTL8139
        je      .rtl_decode
        cmp     r14d,NET_CARD_RTL8169
        jne     .enable_command
.rtl_decode:
        and     edx,not 7
.enable_command:
        or      edx, r15d
        call    pci_cfg_write
        call    qword [r13 + 24]
        test    eax, eax
        jnz     .bound
        cmp     r14d, NET_CARD_RTL8139_CP
        jne     .restore
        test    r15d,1
        jz      .restore               ; the 8139 legacy engine uses port I/O
        lea     r13, [rtl_net_ops]
        mov     r14d, NET_CARD_RTL8139
        call    rtl8139_init
        test    eax, eax
        jnz     .bound
.restore:
        lea     ecx, [rbx + 4]
        mov     edx, ebp
        cmp     r13,intel_net_ops
        je      .stop_dma
        cmp     r13,tulip_ops
        je      .stop_dma
        cmp     r13,pcnet_ops
        je      .stop_dma
        cmp     r14d,NET_CARD_RHINE
        je      .stop_dma
        cmp     r14d,NET_CARD_R6040
        je      .stop_dma
        cmp     r14d,NET_CARD_MTD80X
        je      .stop_dma
        cmp     r14d,NET_CARD_FORCEDETH
        je      .stop_dma
        cmp     r14d,NET_CARD_AR81XX
        je      .stop_dma
        cmp     r14d,NET_CARD_SIS900
        je      .stop_dma
        cmp     r14d,NET_CARD_3C59X
        je      .stop_dma
        cmp     r14d,NET_CARD_3C59X_VORTEX
        je      .stop_dma
        cmp     r14d,NET_CARD_RTL8168
        je      .stop_dma
        cmp     r14d,NET_CARD_RTL8139
        je      .stop_dma
        cmp     r14d,NET_CARD_RTL810X
        jne     .restore_command
.stop_dma:
        and     edx,not 4              ; do not revive firmware-owned DMA
.restore_command:
        call    pci_cfg_write
        cmp     byte [net_dma_blocked],0
        jne     .out
        jmp     .next
.eisa:
        call    vortex_eisa_probe
        test    eax,eax
        jz      .out
        lea     r13,[xl_ops]
        mov     r14d,NET_CARD_3C59X_VORTEX
.bound:
        mov     [net_ops], r13
        mov     [net_driver_kind], r14d
        mov     byte [net_ready], 1
        cmp     r13,intel_net_ops
        je      .irq
        cmp     r13,rhine_ops
        je      .irq
        cmp     r13,mtd_ops
        je      .irq
        cmp     r13,sis900_ops
        je      .irq
        cmp     r13,eepro_ops
        je      .irq
        cmp     r13,tulip_ops
        je      .irq
        cmp     r13,pcnet_ops
        je      .irq
        cmp     r13,r6040_ops
        je      .irq
        cmp     r13,alx_ops
        je      .irq
        cmp     r13,nvnet_ops
        je      .irq
        cmp     r13,rtl_net_ops
        je      .irq
        cmp     r13,rtl_cp_ops
        je      .irq
        cmp     r13,rtl8169_ops
        je      .irq
        cmp     r13,rtl8168_ops
        je      .irq
        cmp     r13,rtl810x_ops
        jne     .out
.irq:
        call    net_irq_start
.out:
        call    xhci_net_bind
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
        mov     eax, ecx
        add     [net_tx_bytes], rax
        call    net_count_tx
        mov     rax, [net_ops]
        jmp     qword [rax]
net_reap_tx:
        mov     rax, [net_ops]
        jmp     qword [rax + 8]
net_pump:
        cmp     byte [net_ready], 0
        je      net_noop
        cmp     dword [pci_msix_pending],0
        jne     net_irq_pump
        cmp     byte [pci_intx_pending],0
        jne     net_irq_pump
        cmp     byte [pci_msi_pending],0
        jne     net_irq_pump
        mov     rax, [net_ops]
        jmp     qword [rax + 16]
net_noop:
        ret

include 'link-state.inc'

; Out: EAX status, RDX physical base of the contiguous, page-aligned DMA workspace.
net_dma_base:
        sub     rsp, 104                ; 32-byte call area, 64-byte VMM result, alignment
        lea     rcx, [net_rx_ring]
        lea     rdx, [rsp + 32]
        call    mm_vmm_resolve
        mov     rdx, [rsp + 80]
        add     rsp, 104
        ret

; ECX microseconds. Runtime NIC recovery must leave PIT channel 2 to the
; speaker service. Use the calibrated TSC with an independent spin limit.
net_delay_us:
        mov     rax,[irq_tsc_hz]
        test    rax,rax
        jnz     .calibrated
        mov     eax,4000000000
.calibrated:
        imul    rax,rcx
        xor     edx,edx
        mov     ecx,1000000
        div     rcx
        mov     r8,rax
        rdtsc
        shl     rdx,32
        or      rax,rdx
        add     r8,rax
.wait:
        pause
        rdtsc
        shl     rdx,32
        or      rax,rdx
        cmp     rax,r8
        jae     .ok
        loop    .wait
        stc
        ret
.ok:
        clc
        ret

; RBX = PCI function config address. Walk the conventional PM capability.
net_pci_wake:
        sub     rsp,40
        mov     r8d,1
        call    pci_find_capability
        jc      .ok
        cmp     cl,0xf8
        ja      .fail
        add     ecx,4
        call    pci_cfg_read
        test    al,3
        jz      .ok
        mov     edx,eax
        and     edx,not 0x8103          ; D0, PME disabled, preserve W1C status
        call    pci_cfg_write
        mov     ecx,11932
        call    pit_poll_delay
        jc      .fail
.ok:
        clc
        jmp     .out
.fail:
        stc
.out:
        lea     rsp,[rsp+40]
        ret

align 8
net_no_ops:      dq net_noop, net_noop, net_noop
virtio_net_ops:  dq virtio_net_send, virtio_net_reap, virtio_net_pump
rtl_cp_ops:      dq rtl_desc_send, rtl_desc_reap, rtl_desc_pump, rtl_cp_init
rtl8169_ops:     dq rtl_desc_send, rtl_desc_reap, rtl_desc_pump, rtl8169_init
rtl8168_ops:     dq rtl_desc_send, rtl_desc_reap, rtl_pcie_pump, rtl8168_init
rtl810x_ops:     dq rtl_desc_send, rtl_desc_reap, rtl_pcie_pump, rtl810x_init
rtl_net_ops:     dq rtl8139_send, rtl8139_reap, rtl8139_pump, rtl8139_init
alx_ops:         dq alx_send, alx_reap, alx_pump, alx_init
nvnet_ops:       dq nvnet_send, nvnet_reap, nvnet_pump, nvnet_init
sis900_ops:      dq sis900_send, sis900_reap, sis900_pump, sis900_init
xl_ops:          dq xl_send, xl_reap, xl_pump, xl_init
mtd_ops:         dq mtd_send, mtd_reap, mtd_pump, mtd_init
r6040_ops:       dq r6040_send, r6040_reap, r6040_pump, r6040_init
rhine_ops:       dq rhine_send, rhine_reap, rhine_pump, rhine_init
tulip_ops:       dq tulip_send, tulip_reap, tulip_pump, tulip_init
pcnet_ops:       dq pcnet_send, pcnet_reap, pcnet_pump, pcnet_init
intel_net_ops:   dq i8254x_send, i8254x_reap, i8254x_pump, i8254x_init
eepro_ops:       dq eepro_send, eepro_reap, eepro_pump, eepro_init
ne_net_ops:      dq ne8029_send, ne8029_reap, ne8029_pump, ne8029_init

include 'tx-linked.inc'

macro nic_port offset
        mov     dx, [net_iobase]
        add     dx, offset
end macro

; Retire the old interface state and activate a hot-plugged adapter only
; after all xHCI transfers for this desktop pass have been dispatched.
net_usb_refresh:
        app_enter
        cmp     byte [usb_net_reset_network],0
        je      .activate
        mov     byte [usb_net_reset_network],0
        call    net_probe_expire_all
        mov     byte [net_dhcp_state],DHCP_IDLE
        mov     qword [net_dhcp_expiry],0
        mov     qword [net_dhcp_t1],0
        mov     qword [net_dhcp_t2],0
        mov     byte [net_dhcp_auto],0
        mov     byte [net_dhcp_dns_fixed],0
        call    net_pppoe_reset
        call    net_udp_release_all
        call    net_tcp_release_all
        call    tcp_time_wait_clear
        call    net_config_clear
.activate:
        xor     eax,eax
        xchg    al,[net_carrier_recovered]
        test    al,al
        jz      .bind
        cmp     byte [net_carrier_down],0
        jne     .bind
        call    net_neighbors_clear
        movzx   eax,byte [net_dhcp_state]
        sub     eax,DHCP_DISCOVER
        cmp     eax,DHCP_REQUEST-DHCP_DISCOVER
        ja      .bind
        call    net_dhcp_begin
.bind:
        cmp     byte [net_ready],0
        jne     .out
        call    xhci_net_bind
        cmp     byte [net_ready],0
        je      .out
        ; Match the boot defaults when the settings file lacks a field.
        mov     dword [net_ipv4],0x0f02000a
        mov     dword [net_mask],0x00ffffff
        mov     dword [net_gateway],0x0202000a
        mov     dword [net_dns],0x0302000a
        call    net_configure_boot
.out:
        app_leave
        ret
