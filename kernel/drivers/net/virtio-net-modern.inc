; Native VirtIO 1.x PCI Ethernet, polling one RX/TX split queue pair.
NET_MMIO_COMMON_VA = 0xFFFFC00027000000
NET_MMIO_CONFIG_VA = NET_MMIO_COMMON_VA + MM_PAGE_SIZE
NET_MMIO_NOTIFY_VA = NET_MMIO_CONFIG_VA + MM_PAGE_SIZE
NET_RESET_POLLS = 0x100000
NET_CONFIG_RETRIES = 32

; ECX = PCI config address. The rings have no device ownership until
; FEATURES_OK and queue addresses have been set.
net_modern_init:
        app_enter
        mov     ebx, ecx
        lea     ecx, [rbx + 4]
        call    pci_cfg_read
        movzx   edx, ax
        or      edx, 0x406              ; memory enable, bus master, INTx disable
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
        mov     rcx, NET_MMIO_COMMON_VA
        mov     r8d, VIRTIO_PCI_COMMON_BYTES
        call    virtio_pci_map_registers
        test    eax, eax
        jnz     .bad
        mov     [net_mmio_common], rdx
        mov     r12, rdx
        mov     [net_mmio_pci], ebx
        mov     rcx, r12
        mov     edx, NET_RESET_POLLS
        call    virtio_pci_reset
        test    eax, eax
        jnz     .bad

        mov     byte [r12 + VIRTIO_PCI_DEVICE_STATUS], 1
        mov     byte [r12 + VIRTIO_PCI_DEVICE_STATUS], NET_STATUS_DRIVER
        mov     dword [r12 + VIRTIO_PCI_DEVICE_FEATURE_SELECT], 1
        test    dword [r12 + VIRTIO_PCI_DEVICE_FEATURE], 1   ; VERSION_1
        jz      .bad
        mov     dword [r12 + VIRTIO_PCI_DRIVER_FEATURE_SELECT], 1
        mov     dword [r12 + VIRTIO_PCI_DRIVER_FEATURE], 1
        mov     dword [r12 + VIRTIO_PCI_DEVICE_FEATURE_SELECT], 0
        test    dword [r12 + VIRTIO_PCI_DEVICE_FEATURE], NET_F_MAC
        jz      .bad
        mov     dword [r12 + VIRTIO_PCI_DRIVER_FEATURE_SELECT], 0
        mov     dword [r12 + VIRTIO_PCI_DRIVER_FEATURE], NET_F_MAC
        mov     byte [r12 + VIRTIO_PCI_DEVICE_STATUS], NET_STATUS_DRIVER or VIRTIO_PCI_STATUS_FEATURES_OK
        test    byte [r12 + VIRTIO_PCI_DEVICE_STATUS], VIRTIO_PCI_STATUS_FEATURES_OK
        jz      .bad

        mov     ecx, VIRTIO_PCI_CAP_DEVICE
        mov     edx, ebx
        call    virtio_pci_capability
        test    eax, eax
        jnz     .bad
        cmp     r8d, 6
        jb      .bad
        mov     rcx, NET_MMIO_CONFIG_VA
        mov     r8d, 6
        call    virtio_pci_map_registers
        test    eax, eax
        jnz     .bad
        mov     [net_mmio_config], rdx
        mov     r13d, NET_CONFIG_RETRIES
.mac:
        mov     r14b, [r12 + VIRTIO_PCI_CONFIG_GENERATION]
        xor     ecx, ecx
.mac_byte:
        mov     al, [rdx + rcx]
        mov     [net_mac + rcx], al
        inc     ecx
        cmp     ecx, 6
        jb      .mac_byte
        cmp     r14b, [r12 + VIRTIO_PCI_CONFIG_GENERATION]
        je      .ready
        dec     r13d
        jnz     .mac
        jmp     .bad
.ready:
        xor     eax, eax
        jmp     .out
.bad:
        mov     eax, MM_EIO
.out:
        app_leave
        ret

; ECX queue index, RSI ring VA. EAX count and R10/R11 avail/used VAs.
net_modern_queue:
        app_enter
        mov     r12d, ecx
        mov     r13, [net_mmio_common]
        mov     [r13 + VIRTIO_PCI_QUEUE_SELECT], cx
        movzx   eax, word [r13 + VIRTIO_PCI_QUEUE_ENTRIES]
        mov     ecx, 2
        mov     edx, NET_RX_COUNT * 2
        cmp     r12d, NET_RX
        cmove   ecx, edx
        cmp     eax, ecx
        jb      .bad
        mov     ecx, NET_Q_MAX
        cmp     eax, ecx
        cmova   eax, ecx
        lea     ecx, [rax - 1]
        test    eax, ecx
        jnz     .bad
        mov     ebp, eax
        mov     [r13 + VIRTIO_PCI_QUEUE_ENTRIES], ax
        mov     r10d, eax
        call    virtio_pci_ring_offsets
        lea     r14, [rsi + r10]
        lea     r15, [rsi + r11]
        mov     rax, rsi
        add     rax, [net_dma_delta]
        mov     [r13 + VIRTIO_PCI_QUEUE_DESC], eax
        mov     rdx, rax
        shr     rdx, 32
        mov     [r13 + VIRTIO_PCI_QUEUE_DESC + 4], edx
        lea     rdx, [rax + r10]
        mov     [r13 + VIRTIO_PCI_QUEUE_AVAIL], edx
        shr     rdx, 32
        mov     [r13 + VIRTIO_PCI_QUEUE_AVAIL + 4], edx
        lea     rdx, [rax + r11]
        mov     [r13 + VIRTIO_PCI_QUEUE_USED], edx
        shr     rdx, 32
        mov     [r13 + VIRTIO_PCI_QUEUE_USED + 4], edx

        mov     rcx, NET_MMIO_NOTIFY_VA
        mov     eax, r12d
        shl     eax, MM_PAGE_SHIFT
        add     rcx, rax
        mov     edx, [net_mmio_pci]
        movzx   r8d, word [r13 + VIRTIO_PCI_QUEUE_NOTIFY_OFF]
        call    virtio_pci_map_notify
        test    eax, eax
        jnz     .bad
        mov     [net_mmio_notify + r12 * 8], rdx
        mov     word [r14], NET_NO_INTERRUPT
        sfence
        mov     word [r13 + VIRTIO_PCI_QUEUE_ENABLE], 1
        cmp     word [r13 + VIRTIO_PCI_QUEUE_ENABLE], 1
        jne     .bad
        mov     eax, ebp
        mov     r10, r14
        mov     r11, r15
        jmp     .out
.bad:
        xor     eax, eax
.out:
        app_leave
        ret

; A reset must complete before another NIC may use the shared DMA buffer.
net_modern_release:
        app_enter
        mov     rcx, [net_mmio_common]
        mov     edx, NET_RESET_POLLS
        call    virtio_pci_reset
        test    eax, eax
        jz      .unmap
        mov     byte [net_dma_blocked], 1
        jmp     .out
.unmap:
        lea     rbx, [net_mmio_common]
        mov     r12d, 4
.next:
        mov     rcx, [rbx]
        test    rcx, rcx
        jz      .advance
        and     rcx, -MM_PAGE_SIZE
        call    vmm_unmap_page
        mov     qword [rbx], 0
.advance:
        add     rbx, 8
        dec     r12d
        jnz     .next
.out:
        app_leave
        ret
