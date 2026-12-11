; VirtIO 1.x PCI block transport. The request driver continues to use
; its split queue and per-medium DMA pages.
VIRTIO_BLK_PCI_MODERN = 0x1042
VIRTIO_BLK_MMIO_VA = 0xffffc00026000000
VIRTIO_BLK_MMIO_BYTES = 3 * MM_PAGE_SIZE
VIRTIO_BLK_F_RO = 1 shl 5
VIRTIO_BLK_CONFIG_RETRIES = 32

blk_modern_init:
        blk_enter
        mov     ebx, [blk_pci_addr]
        imul    r12d, [blk_active_medium], VIRTIO_BLK_MMIO_BYTES
        mov     rax, VIRTIO_BLK_MMIO_VA
        add     r12, rax

        lea     ecx, [rbx + 4]
        call    pci_cfg_read
        movzx   edx, ax
        or      edx, 0x406             ; memory enable, bus master, INTx disable
        call    pci_cfg_write
        call    pci_cfg_read
        and     eax, 0x406
        cmp     eax, 0x406
        jne     .bad

        mov     ecx, VIRTIO_PCI_CAP_COMMON
        mov     edx, ebx
        call    virtio_pci_capability
        test    eax, eax
        jnz     .bad
        cmp     r8d, VIRTIO_PCI_COMMON_BYTES
        jb      .bad
        test    dl, 3
        jnz     .bad
        mov     rcx, r12
        mov     r8d, VIRTIO_PCI_COMMON_BYTES
        call    virtio_pci_map_registers
        test    eax, eax
        jnz     .bad
        mov     [blk_modern_common], rdx
        mov     r13, rdx
        mov     rcx, r13
        mov     edx, BLK_POLL_MAX
        call    virtio_pci_reset
        test    eax, eax
        jnz     .bad

        mov     rdi, [blk_virtio_ring_va]
        mov     ecx, VIRTIO_BLK_DMA_BYTES / 8
        xor     eax, eax
        rep     stosq

        mov     byte [r13 + VIRTIO_PCI_DEVICE_STATUS], BLK_STATUS_ACK
        mov     byte [r13 + VIRTIO_PCI_DEVICE_STATUS], BLK_STATUS_ACK or BLK_STATUS_DRIVER
        mov     dword [r13 + VIRTIO_PCI_DEVICE_FEATURE_SELECT], 1
        test    dword [r13 + VIRTIO_PCI_DEVICE_FEATURE], 1   ; VERSION_1
        jz      .bad
        mov     dword [r13 + VIRTIO_PCI_DRIVER_FEATURE_SELECT], 1
        mov     dword [r13 + VIRTIO_PCI_DRIVER_FEATURE], 1
        mov     dword [r13 + VIRTIO_PCI_DEVICE_FEATURE_SELECT], 0
        mov     eax, [r13 + VIRTIO_PCI_DEVICE_FEATURE]
        and     eax,VIRTIO_BLK_F_RO or VIRTIO_BLK_F_FLUSH
        mov     [blk_readonly],al
        mov     [blk_virtio_features],eax
        mov     dword [r13 + VIRTIO_PCI_DRIVER_FEATURE_SELECT], 0
        mov     [r13 + VIRTIO_PCI_DRIVER_FEATURE], eax
        mov     byte [r13 + VIRTIO_PCI_DEVICE_STATUS], BLK_STATUS_ACK or BLK_STATUS_DRIVER or VIRTIO_PCI_STATUS_FEATURES_OK
        test    byte [r13 + VIRTIO_PCI_DEVICE_STATUS], VIRTIO_PCI_STATUS_FEATURES_OK
        jz      .bad

        mov     word [r13 + VIRTIO_PCI_QUEUE_SELECT], BLK_QUEUE_SEL
        movzx   eax, word [r13 + VIRTIO_PCI_QUEUE_ENTRIES]
        cmp     eax, 4
        jb      .bad
        mov     ecx, BLK_QNUM_MAX
        cmp     eax, ecx
        cmova   eax, ecx
        lea     ecx, [rax - 1]
        test    eax, ecx
        jnz     .bad
        mov     [blk_qnum], rax
        mov     [r13 + VIRTIO_PCI_QUEUE_ENTRIES], ax

        lea     rcx, [r12 + MM_PAGE_SIZE]
        mov     edx, ebx
        movzx   r8d, word [r13 + VIRTIO_PCI_QUEUE_NOTIFY_OFF]
        call    virtio_pci_map_notify
        test    eax, eax
        jnz     .bad
        mov     [blk_modern_notify], rdx

        mov     ecx, VIRTIO_PCI_CAP_DEVICE
        mov     edx, ebx
        call    virtio_pci_capability
        test    eax, eax
        jnz     .bad
        cmp     r8d, 8
        jb      .bad
        test    dl, 3
        jnz     .bad
        lea     rcx, [r12 + 2 * MM_PAGE_SIZE]
        mov     r8d, 8
        call    virtio_pci_map_registers
        test    eax, eax
        jnz     .bad
        mov     [blk_modern_config], rdx
        mov     ecx, VIRTIO_BLK_CONFIG_RETRIES
.capacity:
        mov     r14b, [r13 + VIRTIO_PCI_CONFIG_GENERATION]
        mov     eax, [rdx]
        mov     r8d, [rdx + 4]
        cmp     r14b, [r13 + VIRTIO_PCI_CONFIG_GENERATION]
        je      .have_capacity
        pause
        dec     ecx
        jnz     .capacity
        jmp     .bad
.have_capacity:
        shl     r8, 32
        or      rax, r8
        jz      .bad
        mov     [blk_capacity], rax

        mov     r10, [blk_qnum]
        call    virtio_pci_ring_offsets
        mov     rax, [blk_vring_phys]
        mov     [r13 + VIRTIO_PCI_QUEUE_DESC], eax
        mov     dword [r13 + VIRTIO_PCI_QUEUE_DESC + 4], 0
        lea     edx, [rax + r10]
        mov     [r13 + VIRTIO_PCI_QUEUE_AVAIL], edx
        mov     dword [r13 + VIRTIO_PCI_QUEUE_AVAIL + 4], 0
        lea     edx, [rax + r11]
        mov     [r13 + VIRTIO_PCI_QUEUE_USED], edx
        mov     dword [r13 + VIRTIO_PCI_QUEUE_USED + 4], 0
        mov     rax, [blk_virtio_ring_va]
        mov     word [rax + r10], BLK_AVAIL_F_NOINT
        sfence
        mov     word [r13 + VIRTIO_PCI_QUEUE_ENABLE], 1
        cmp     word [r13 + VIRTIO_PCI_QUEUE_ENABLE], 1
        jne     .bad
        mov     eax, BLK_STATUS_ACK or BLK_STATUS_DRIVER or VIRTIO_PCI_STATUS_FEATURES_OK or BLK_STATUS_DRIVER_OK
        mov     [r13 + VIRTIO_PCI_DEVICE_STATUS], al
        cmp     [r13 + VIRTIO_PCI_DEVICE_STATUS], al
        jne     .bad
        xor     eax, eax
        jmp     .out
.bad:
        mov     eax, BLK_EIO
.out:
        blk_leave
        ret

; Reset before tearing down the mappings and allowing DMA slot reuse.
blk_modern_release:
        blk_enter
        mov     rcx, [blk_modern_common]
        mov     edx, BLK_POLL_MAX
        call    virtio_pci_reset
        test    eax, eax
        jnz     .out
        lea     rbx, [blk_modern_common]
        mov     r12d, 3
.next:
        mov     rcx, [rbx]
        test    rcx, rcx
        jz      .advance
        and     rcx, -MM_PAGE_SIZE
        call    vmm_unmap_page
        test    eax, eax
        jnz     .out
        mov     qword [rbx], 0
.advance:
        add     rbx, 8
        dec     r12d
        jnz     .next
        xor     eax, eax
.out:
        blk_leave
        ret
