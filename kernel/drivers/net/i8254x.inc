; Intel legacy descriptors on 8254x and 82574L; advanced descriptors on 82576.
; BAR0 is at least 128 KiB. Only map the registers used by the selected model.
I8254X_VA = 0xffffc00023000000
I8254X_SLOTS = 8                        ; RDLEN/TDLEN must be multiples of 128
I8254X_BUFFER = 2048
I8254X_RX_QUEUE = 0x2800
I8254X_TX_QUEUE = 0x3800
I82576_RX_QUEUE = 0xc000
I82576_TX_QUEUE = 0xe000
INTEL_QUEUE_ENABLE = 1 shl 25
if I8254X_SLOTS * I8254X_BUFFER > NET_RX_COUNT * NET_FRAME_CAP
        err 'Intel RX buffers exceed Ethernet DMA area'
end if
i8254x_init:
        app_enter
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
        mov     dword [rdi + 0xd8], -1 ; mask interrupts before resetting firmware state
        mov     dword [rdi + 0x100], 0
        mov     dword [rdi + 0x400], 0
        cmp     r14d, NET_CARD_I8254X
        je      .start_reset
        or      dword [rdi], 1 shl 2    ; block PCIe master requests before reset
        mov     ecx, 1000000
.drain:
        test    dword [rdi + 8], 1 shl 19
        jz      .start_reset
        pause
        loop    .drain
        jmp     .unmap
.start_reset:
        or      dword [rdi], 1 shl 26
        mov     ecx, 1000000
.reset:
        test    dword [rdi], 1 shl 26
        jz      .mac
        pause
        loop    .reset
        jmp     .unmap
.mac:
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
        call    i82576_mdic
        jc      .unmap
        and     eax, 0x73ff             ; preserve speed/duplex, release reset, isolation and power down
        or      eax, 0x04201200         ; MDIC write, enable and restart negotiation
        call    i82576_mdic
        jc      .unmap
.dma:
        call    net_dma_base
        mov     rbx, rdx
        test    eax, eax
        jnz     .unmap
        lea     r10, [rdi + I8254X_RX_QUEUE]
        lea     r11, [rdi + I8254X_TX_QUEUE]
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
        lea     rax, [rbx + net_rx_frames - net_rx_ring]
        mov     [intel_rx_dma], rax
        lea     rdx, [net_rx_ring]
        lea     r8, [net_tx_ring]
        lea     r9, [rbx + net_tx_ring + 256 - net_rx_ring]
        mov     ecx, I8254X_SLOTS
.descriptor:
        mov     [rdx], rax
        mov     qword [rdx + 8], 0
        mov     [r8], r9
        mov     qword [r8 + 8], 0
        add     rax, I8254X_BUFFER
        add     rdx, 16
        add     r8, 16
        loop    .descriptor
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
        jmp     .unmap
.publish_tail:
        mov     dword [rdi + 0x410], 0x0060200a
        mov     dword [rdi + 0x400], 0x010400fa
        mov     dword [r10 + 0x18], I8254X_SLOTS - 1
        mov     dword [r11 + 0x18], 0
        mov     dword [rdi + 0x100], 0x04008002 ; strip FCS, accept broadcast, enable RX
        mov     eax, 1
        jmp     .out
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
i82576_mdic:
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
        app_enter
        mov     ebx, ecx
        lea     rsi, [net_tx_frame]
        lea     rdi, [net_tx_ring + 256]
        rep movsb
        mov     edx, [intel_tx_slot]
        mov     eax, edx
        shl     eax, 4
        lea     rdi, [net_tx_ring + rax]
        xor     r8d, r8d
        mov     rax, I8254X_VA + I8254X_TX_QUEUE
        cmp     dword [net_driver_kind], NET_CARD_I82576
        jne     .legacy
        mov     r8d, ebx
        shl     r8d, 14                ; advanced PAYLEN, no checksum or segmentation
        or      ebx, 0x20300000         ; DEXT and data descriptor type
        mov     rax, I8254X_VA + I82576_TX_QUEUE
.legacy:
        or      ebx, 0x0b000000         ; report status, insert FCS, end of packet
        mov     [rdi + 8], ebx
        mov     [rdi + 12], r8d
        inc     edx
        and     edx, I8254X_SLOTS - 1
        sfence
        mov     [rax + 0x18], edx
        mov     byte [net_tx_busy], 1
        inc     qword [net_tx_packets]
        app_leave
        ret

i8254x_reap:
        cmp     byte [net_tx_busy], 0
        je      .out
        mov     eax, [intel_tx_slot]
        shl     eax, 4
        test    byte [net_tx_ring + rax + 12], 1
        jz      .out
        inc     dword [intel_tx_slot]
        and     dword [intel_tx_slot], I8254X_SLOTS - 1
        mov     byte [net_tx_busy], 0
.out:
        ret

i8254x_pump:
        app_enter
        mov     ebx, I8254X_SLOTS
        xor     r14d, r14d
        cmp     dword [net_driver_kind], NET_CARD_I82576
        sete    r14b
        mov     r15, I8254X_VA + I8254X_RX_QUEUE
        test    r14d, r14d
        jz      .next
        mov     r15, I8254X_VA + I82576_RX_QUEUE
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
        cmp     ecx, 14
        jb      .release
        cmp     ecx, NET_FRAME_CAP
        ja      .release
        imul    eax, r12d, I8254X_BUFFER
        lea     rsi, [net_rx_frames + rax]
        inc     qword [net_rx_packets]
        call    net_receive
.release:
        test    r14d, r14d
        jz      .clear_status
        mov     eax, r12d              ; advanced writeback overwrites the buffer address
        imul    eax, I8254X_BUFFER
        add     rax, [intel_rx_dma]
        mov     [r13], rax
.clear_status:
        mov     qword [r13 + 8], 0
        sfence
        mov     [r15 + 0x18], r12d
        inc     r12d
        and     r12d, I8254X_SLOTS - 1
        mov     [intel_rx_slot], r12d
        dec     ebx
        jnz     .next
.out:
        app_leave
        ret
