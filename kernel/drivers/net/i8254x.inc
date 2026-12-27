; Intel legacy descriptors on 8254x and 82574L; advanced descriptors on 82576.
; BAR0 is at least 128 KiB. Only map the registers used by the selected model.
I8254X_VA = 0xffffc00023000000
I8254X_SLOTS = 64                       ; RDLEN/TDLEN must be multiples of 128
I8254X_BUFFER = 2048
I8254X_TX_BUFFER = I8254X_BUFFER
I8254X_STATUS_PCIX = 1 shl 13
I8254X_RX_QUEUE = 0x2800
I8254X_TX_QUEUE = 0x3800
I82542_RX_QUEUE = 0x0110
I82542_TX_QUEUE = 0x0420
I82576_RX_QUEUE = 0xc000
I82576_TX_QUEUE = 0xe000
INTEL_QUEUE_ENABLE = 1 shl 25
; These driver helpers return CF across the ordinary kernel epilogue.
macro intel_leave_status
        setc    dl
        app_leave
        bt      edx, 0
end macro
if I8254X_SLOTS * 16 > NET_Q_PAGES * MM_PAGE_SIZE
        err 'Intel descriptor rings exceed Ethernet DMA area'
end if
if I8254X_TX_BUFFER + NET_FRAME_CAP + 4 > MM_PAGE_SIZE | NET_FRAME_CAP > 2015
        err 'Intel TX staging area exceeds PCI-X descriptor limits'
end if
i8254x_init:
        app_enter
        mov     ecx, ebx
        call    pci_cfg_read
        mov     r12d, eax
        xor     r13d, r13d
        mov     ecx, r12d
        shr     ecx, 16
        cmp     r14d, NET_CARD_I8254X
        jne     .optical_variant
        call    i8254x_match_copper
        jmp     .variant
.optical_variant:
        cmp     r14d, NET_CARD_I219
        je      .wake
        cmp     r14d, NET_CARD_I218
        je      .wake
        cmp     r14d, NET_CARD_I8254X_FIBER
        jne     .bar
        call    i8254x_match_fiber
.variant:
        test    eax, eax
        jz      .fail
        mov     r13d, eax
.wake:
        call    net_pci_wake
        jc      .fail
.bar:
        lea     ecx, [rbx + 0x10]
        call    pci_cfg_read
        mov     esi, eax
        and     esi, -16
        jz      .fail
        test    esi, 0x1ffff
        jnz     .fail
        and     eax, 7
        jz      .map
        cmp     eax, 4
        jne     .fail
        lea     ecx, [rbx + 0x14]
        call    pci_cfg_read
        shl     rax, 32
        or      rsi, rax
.map:
        mov     rdi, I8254X_VA
        mov     r15d, 0x6000
        cmp     r14d, NET_CARD_I82576
        jne     .map_start
        mov     r15d, 0xf000
.map_start:
        xor     ebp, ebp
.page:
        lea     rcx, [rdi + rbp]
        lea     rdx, [rsi + rbp]
        call    vmm_map_mmio
        test    eax, eax
        jnz     .unmap
        add     ebp, 4096
        cmp     ebp, r15d
        jb      .page
        cmp     r14d, NET_CARD_I219
        je      .pch
        cmp     r14d, NET_CARD_I218
        je      .pch
        mov     dword [rdi + 0xd8], -1 ; mask interrupts before resetting firmware state
        mov     dword [rdi + 0x100], 0
        mov     dword [rdi + 0x400], 0
        cmp     r14d, NET_CARD_I82574
        je      .drain_master
        cmp     r14d, NET_CARD_I82576
        jne     .start_reset
.drain_master:
        or      dword [rdi], 1 shl 2    ; block PCIe master requests before reset
        mov     ecx, 1000000
.drain:
        test    dword [rdi + 8], 1 shl 19
        jz      .start_reset
        pause
        loop    .drain
        jmp     .unmap
.start_reset:
        cmp     r14d, NET_CARD_I8254X
        je      .conventional_reset
        cmp     r14d, NET_CARD_I82542
        je      .conventional_reset
        cmp     r14d, NET_CARD_I8254X_FIBER
        jne     .mmio_reset
.conventional_reset:
        mov     eax, [rdi]             ; flush engine disable before reset
        mov     ecx, 11932
        call    pit_poll_delay
        jc      .unmap
        test    r13d, INTEL_COPPER_IGP_EARLY
        jz      .reset_kind
        mov     ecx, 5966               ; hold the early PHY in reset for 5 ms
        call    i82541_phy_hw_reset
        jc      .unmap
.reset_kind:
        test    r13d, INTEL_COPPER_82543
        jnz     .mmio_reset
        test    r13d, INTEL_COPPER_82547
        jnz     .fifo_partition
        test    r13d, INTEL_DEVICE_SHADOW_RESET
        jnz     .shadow_reset
        test    r13d, INTEL_DEVICE_NVM_GRANT
        jnz     .io_reset
        cmp     r14d, NET_CARD_I8254X
        je      .io_reset
        cmp     r12d, 0x10098086
        jne     .mmio_reset
.io_reset:
        call    i8254x_io_reset
        jc      .unmap
        jmp     .wait_reset
.shadow_reset:
        mov     eax, [rdi]
        or      eax, 1 shl 26
        mov     [rdi + 4], eax         ; CTRL_DUP
        jmp     .wait_reset
.fifo_partition:
        mov     dword [rdi + 0x1000], I82547_RX_KIB ; PBA takes effect at MAC reset
.mmio_reset:
        or      dword [rdi], 1 shl 26
.wait_reset:
        mov     ecx, 1000000
.reset:
        test    dword [rdi], 1 shl 26
        jz      .mac
        pause
        loop    .reset
        jmp     .unmap
.mac:
        cmp     r14d, NET_CARD_I8254X
        jne     .fiber_mac
        call    i8254x_init_copper
        jc      .unmap
        jmp     .dma
.fiber_mac:
        cmp     r14d, NET_CARD_I82542
        je      .early_fiber
        cmp     r14d, NET_CARD_I8254X_FIBER
        jne     .mask_interrupts
.early_fiber:
        call    i8254x_init_fiber
        jc      .unmap
        jmp     .dma
.mask_interrupts:
        mov     dword [rdi + 0xd8], -1
        mov     eax, [rdi + 0xc0]      ; clear pending interrupt causes
        cmp     r14d, NET_CARD_I82576
        jne     .wait_address
        mov     dword [rdi + 0x1528], -1 ; mask extended interrupt causes
        mov     eax, [rdi + 0x1580]
.wait_address:
        mov     ecx, 1000000
.address:
        mov     eax, [rdi + 0x5404]
        test    eax, eax                ; RAH0.AV after EEPROM reload
        js      .mac_ready
        pause
        loop    .address
        jmp     .unmap
.mac_ready:
        movzx   edx, ax
        mov     eax, [rdi + 0x5400]
        test    al, 1                 ; reject multicast and broadcast station addresses
        jnz     .unmap
        mov     ecx, eax
        or      ecx, edx
        jz      .unmap
        mov     word [net_mac + 4], dx
        mov     dword [net_mac], eax
        mov     eax, [rdi]
        and     eax, not ((1 shl 2) or (1 shl 3) or (1 shl 7) or (1 shl 30) or (1 shl 31))
        or      eax, 0x60              ; SLU and ASDE, keep PHY auto-negotiation
        mov     [rdi], eax
        cmp     r14d, NET_CARD_I82576
        jne     .dma
        ; Restart copper negotiation after resetting the MAC and PHY.
        mov     eax, 0x08200000         ; MDIC read, PHY 1, basic control register 0
        call    i8254x_mdic
        jc      .unmap
        and     eax, 0x73ff             ; preserve speed/duplex, release reset, isolation and power down
        or      eax, 0x04201200         ; MDIC write, enable and restart negotiation
        call    i8254x_mdic
        jc      .unmap
        jmp     .dma
.pch:
        call    i218_init
        jc      .unmap
.dma:
        call    net_dma_base
        mov     rbx, rdx
        test    eax, eax
        jnz     .unmap
        ; drivers/ethernet/i8254x.asm uses 64 descriptors in each ring.
        ; A page per slot holds a 2 KiB RX buffer and a separate TX buffer.
        ; Only the descriptor rings themselves need contiguous addresses.
        xor     r15d, r15d
.allocate:
        call    pmm_alloc_page
        test    eax, eax
        jnz     .free_pages
        mov     [intel_pages + r15*4], edx
        inc     r15d
        cmp     r15d, I8254X_SLOTS
        jb      .allocate
        lea     r10, [rdi + I8254X_RX_QUEUE]
        lea     r11, [rdi + I8254X_TX_QUEUE]
        cmp     r14d, NET_CARD_I82542
        jne     .advanced_ring
        lea     r10, [rdi + I82542_RX_QUEUE]
        lea     r11, [rdi + I82542_TX_QUEUE]
        jmp     .set_ring_base
.advanced_ring:
        cmp     r14d, NET_CARD_I82576
        jne     .set_ring_base
        lea     r10, [rdi + I82576_RX_QUEUE]
        lea     r11, [rdi + I82576_TX_QUEUE]
        mov     dword [rdi + 0x5818], 0   ; one queue, no RSS or virtualization routing
        mov     dword [r10 + 0x0c], 0x02000002 ; advanced one-buffer, 2048-byte packets
.set_ring_base:
        ; The shared DMA workspace is contiguous and owned by this driver.
        mov     [r10], ebx
        mov     rax, rbx
        shr     rax, 32
        mov     [r10 + 4], eax
        lea     rax, [rbx + net_tx_ring - net_rx_ring]
        mov     [r11], eax
        shr     rax, 32
        mov     [r11 + 4], eax
        xor     ecx, ecx
        xor     edx, edx
.descriptor:
        mov     eax, [intel_pages + rcx*4]
        mov     [net_rx_ring + rdx], rax
        mov     qword [net_rx_ring + rdx + 8], 0
        add     eax, I8254X_TX_BUFFER
        mov     [net_tx_ring + rdx], rax
        mov     qword [net_tx_ring + rdx + 8], 0
        add     edx, 16
        inc     ecx
        cmp     ecx, I8254X_SLOTS
        jb      .descriptor
        mov     dword [intel_rx_slot], 0
        mov     dword [intel_tx_slot], 0
        mov     dword [intel_tx_last], 0
        mov     byte [net_tx_busy], 0
        sfence
        mov     dword [r10 + 8], I8254X_SLOTS * 16
        mov     dword [r10 + 0x10], 0
        mov     dword [r11 + 8], I8254X_SLOTS * 16
        mov     dword [r11 + 0x10], 0
        cmp     r14d, NET_CARD_I82576
        jne     .publish_tail
        mov     dword [r10 + 0x28], INTEL_QUEUE_ENABLE or 0x00080408
        mov     dword [r11 + 0x28], INTEL_QUEUE_ENABLE or 0x00010108
        mov     ecx, 1000000
.enable_queue:
        mov     eax, [r10 + 0x28]
        and     eax, [r11 + 0x28]
        test    eax, INTEL_QUEUE_ENABLE
        jnz     .publish_tail
        pause
        loop    .enable_queue
        mov     dword [r10 + 0x28], 0
        mov     dword [r11 + 0x28], 0
        ; Leave the pages pinned if the queue never stops acknowledging
        ; ownership. Both engines are still disabled at this point.
        mov     ecx, 1000000
.disable_queue:
        mov     eax, [r10 + 0x28]
        or      eax, [r11 + 0x28]
        test    eax, INTEL_QUEUE_ENABLE
        jz      .free_pages
        pause
        loop    .disable_queue
        mov     byte [net_dma_blocked], 1
        jmp     .unmap
.publish_tail:
        mov     eax, 0x0060200a
        cmp     r14d, NET_CARD_I82542
        jne     .fiber_ipg
        mov     eax, 0x00a0080a        ; IPGT 10, IPGR1 2, IPGR2 10
        jmp     .write_ipg
.fiber_ipg:
        cmp     r14d, NET_CARD_I8254X
        jne     .optical_ipg
        sub     eax, 2                 ; copper IPGT 8
        jmp     .write_ipg
.optical_ipg:
        cmp     r14d, NET_CARD_I8254X_FIBER
        jne     .write_ipg
        dec     eax                    ; fiber IPGT 9
.write_ipg:
        mov     [rdi + 0x410], eax
        mov     eax, 0x010400fa
        test    r13d, INTEL_COPPER_82543
        jz      .write_tctl
        sub     eax, 1 shl 12           ; 82543 collision distance is 63
.write_tctl:
        mov     [rdi + 0x400], eax
        lea     rax, [r10 + 0x18]
        mov     [intel_rx_tail], rax
        mov     dword [rax], I8254X_SLOTS - 1
        lea     rax, [r11 + 0x18]
        mov     [intel_tx_tail], rax
        mov     dword [rax], 0
        mov     eax, 0x04008012        ; SECRC, BAM, MPE, EN. IPv4 filters group MACs.
        mov     byte [intel_gpio_mdio], 0
        test    r13d, INTEL_COPPER_82543
        jz      .check_fiber_fcs
        mov     byte [intel_gpio_mdio], 1
        mov     byte [net_carrier_down], 1
        mov     qword [intel_phy_due], 0
        jmp     .retain_fcs
.check_fiber_fcs:
        cmp     r14d, NET_CARD_I82542
        je      .retain_fcs
        cmp     r14d, NET_CARD_I8254X_FIBER
        jne     .enable_rx
.retain_fcs:
        btr     eax, 26                ; old fiber MACs deliver FCS to software
.enable_rx:
        mov     [rdi + 0x100], eax
        cmp     r14d, NET_CARD_I219
        je      .mark_loaded
        cmp     r14d, NET_CARD_I218
        jne     .pci_quirks
.mark_loaded:
        or      dword [rdi + 0x18], 1 shl 28 ; CTRL_EXT.DRV_LOAD
.pci_quirks:
        mov     byte [intel_pcix_82544], 0
        test    r13d, INTEL_DEVICE_82544
        jz      .fifo_guard
        test    dword [rdi + 8], I8254X_STATUS_PCIX
        setnz   byte [intel_pcix_82544]
.fifo_guard:
        mov     ecx, r13d
        and     ecx, INTEL_COPPER_82547 or INTEL_COPPER_IGP_EARLY
        cmp     ecx, INTEL_COPPER_82547 or INTEL_COPPER_IGP_EARLY
        sete    byte [intel_fifo_guard]
        mov     dword [intel_fifo_head], 0
        mov     dword [intel_fifo_pending], 0
        mov     eax, 1
        jmp     .out
.free_pages:
        test    r15d, r15d
        jz      .unmap
        dec     r15d
        xor     ecx, ecx
        xchg    ecx, [intel_pages + r15*4]
        call    pmm_free_page
        jmp     .free_pages
.unmap:
        test    ebp, ebp
        jz      .fail
        sub     ebp, 4096
        lea     rcx, [rdi + rbp]
        call    vmm_unmap_page
        jmp     .unmap
.fail:
        xor     eax, eax
.out:
        app_leave
        ret

; RDI = BAR0, EAX = MDIC command. Returns the result or CF on failure.
i8254x_mdic:
        mov     [rdi + 0x20], eax
        mov     ecx, 1000000
.poll:
        mov     eax, [rdi + 0x20]
        test    eax, 1 shl 28
        jnz     .ready
        pause
        loop    .poll
        stc
        ret
.ready:
        bt      eax, 30
        ret

i8254x_send:
        cmp     byte [net_tx_busy], 0
        jne     .out
        app_enter
        mov     ebx, ecx
        xor     edx, edx
        cmp     byte [intel_pcix_82544], 0
        je      .copy
        ; In PCI-X mode an 82544 DMA read must end in an odd DWORD.
        ; The staging base is aligned, so slide the whole frame by one
        ; DWORD when needed. A single legacy descriptor still suffices.
        mov     edx, ecx
        neg     edx                    ; ~(length - 1)
        and     edx, 4
.copy:
        mov     eax, [intel_tx_slot]
        mov     edi, [intel_pages + rax*4]
        lea     rdi, [rdi + I8254X_TX_BUFFER + rdx]
        shl     eax, 4
        mov     [net_tx_ring + rax], rdi
        lea     rsi, [net_tx_frame]
        rep movsb
        mov     ecx, ebx
        app_leave
        cmp     byte [intel_fifo_guard], 0
        jne     i82547_reserve_tx
        jmp     i8254x_publish_tx
.out:
        ret
i8254x_publish_tx:
        mov     edx, [intel_tx_slot]
        mov     eax, edx
        shl     eax, 4
        lea     r10, [net_tx_ring + rax]
        xor     r8d, r8d
        cmp     dword [net_driver_kind], NET_CARD_I82576
        jne     .legacy
        mov     r8d, ecx
        shl     r8d, 14                ; advanced PAYLEN, no checksum or segmentation
        or      ecx, 0x20300000         ; DEXT and data descriptor type
.legacy:
        or      ecx, 0x0b000000         ; report status, insert FCS, end of packet
        mov     [r10 + 8], ecx
        mov     [r10 + 12], r8d
        inc     edx
        and     edx, I8254X_SLOTS - 1
        sfence
        mov     rax, [intel_tx_tail]
        mov     [rax], edx
        mov     [intel_tx_slot], edx
        ; TDT == TDH means empty to the NIC. Keep one entry vacant so
        ; publishing a burst can never make a full queue appear empty.
        inc     edx
        and     edx, I8254X_SLOTS - 1
        cmp     edx, [intel_tx_last]
        sete    byte [net_tx_busy]
        inc     qword [net_tx_packets]
        ret

; Retire completed descriptors in order, up to (but excluding) the tail.
; A deferred 82547 frame owns the unpublished tail until FIFO recovery.
i8254x_reap:
        mov     eax, [intel_tx_last]
.next:
        cmp     eax, [intel_tx_slot]
        je      .done
        mov     edx, eax
        shl     edx, 4
        test    byte [net_tx_ring + rdx + 12], 1
        jz      .done
        inc     eax
        and     eax, I8254X_SLOTS - 1
        jmp     .next
.done:
        mov     [intel_tx_last], eax
        cmp     dword [intel_fifo_pending], 0
        jne     i82547_resume_tx
        mov     edx, [intel_tx_slot]
        inc     edx
        and     edx, I8254X_SLOTS - 1
        cmp     edx, eax
        sete    byte [net_tx_busy]
        ret

i8254x_pump:
        app_enter
        mov     ebx, I8254X_SLOTS
        xor     r14d, r14d
        cmp     dword [net_driver_kind], NET_CARD_I82576
        sete    r14b
        mov     r15, [intel_rx_tail]
        cmp     byte [intel_gpio_mdio], 0
        je      .mac_status
        call    i82543_update_link
        jmp     .next
.mac_status:
        cmp     dword [net_driver_kind], NET_CARD_I219
        jne     .read_status
        call    i219_update_link
.read_status:
        mov     rax, I8254X_VA
        test    dword [rax + 8], 2      ; STATUS.LU
        setz    cl
        call    net_set_carrier
.next:
        call    i8254x_reap
        mov     r12d, [intel_rx_slot]
        mov     eax, r12d
        shl     eax, 4
        lea     r13, [net_rx_ring + rax]
        test    r14d, r14d
        jnz     .advanced
        test    byte [r13 + 12], 1      ; DD transfers ownership to host
        jz      .out
        lfence
        movzx   eax, byte [r13 + 13]
        shl     eax, 24                ; normalize legacy error bits to 31:24
        mov     al, [r13 + 12]
        movzx   ecx, word [r13 + 8]
        jmp     .status
.advanced:
        test    byte [r13 + 8], 1
        jz      .out
        lfence
        mov     eax, [r13 + 8]
        movzx   ecx, word [r13 + 12]
.status:
        test    al, 2
        jnz     .eop
        mov     byte [intel_rx_split], 1
        jmp     .release
.eop:
        xor     edx, edx
        xchg    [intel_rx_split], dl
        test    dl, dl
        jnz     .release
        test    eax, 0x97000000         ; frame errors, ignore checksum offload flags
        jnz     .release
        cmp     byte [intel_gpio_mdio], 0
        jne     .strip_fcs
        mov     eax, [net_driver_kind]
        cmp     eax, NET_CARD_I82542
        je      .strip_fcs
        cmp     eax, NET_CARD_I8254X_FIBER
        jne     .length
.strip_fcs:
        sub     ecx, 4
        jc      .release
.length:
        cmp     ecx, 14
        jb      .release
        cmp     ecx, NET_FRAME_CAP
        ja      .release
        mov     esi, [intel_pages + r12*4]
        inc     qword [net_rx_packets]
        call    net_receive
.release:
        test    r14d, r14d
        jz      .clear_status
        mov     eax, [intel_pages + r12*4] ; advanced writeback overwrites the buffer address
        mov     [r13], rax
.clear_status:
        mov     qword [r13 + 8], 0
        sfence
        mov     [r15], r12d
        inc     r12d
        and     r12d, I8254X_SLOTS - 1
        mov     [intel_rx_slot], r12d
        dec     ebx
        jnz     .next
.out:
        app_leave
        ret

include 'i8254x-fiber.inc'
include 'i8254x-copper.inc'
include 'i82543-mdio.inc'
include 'i82541-igp.inc'
include 'i82547.inc'
include 'i218.inc'
include 'i219.inc'
include 'i8254x-nvm.inc'
