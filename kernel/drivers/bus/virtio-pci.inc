; MMIO transport shared by the VirtIO PCI drivers.
VIRTIO_PCI_CAP_COMMON = 1
VIRTIO_PCI_CAP_NOTIFY = 2
VIRTIO_PCI_CAP_DEVICE = 4
VIRTIO_PCI_DEVICE_FEATURE_SELECT = 0
VIRTIO_PCI_DEVICE_FEATURE = 4
VIRTIO_PCI_DRIVER_FEATURE_SELECT = 8
VIRTIO_PCI_DRIVER_FEATURE = 12
VIRTIO_PCI_DEVICE_STATUS = 20
VIRTIO_PCI_QUEUE_SELECT = 22
VIRTIO_PCI_QUEUE_ENTRIES = 24
VIRTIO_PCI_QUEUE_ENABLE = 28
VIRTIO_PCI_QUEUE_NOTIFY_OFF = 30
VIRTIO_PCI_QUEUE_DESC = 32
VIRTIO_PCI_QUEUE_AVAIL = 40
VIRTIO_PCI_QUEUE_USED = 48

VIRTIO_PCI_CONFIG_GENERATION = 21
VIRTIO_PCI_COMMON_BYTES = 56
VIRTIO_PCI_STATUS_FEATURES_OK = 8

; ECX = capability type, EDX = PCI configuration address.
; RDX = physical BAR region, R8D = length, R9D = PCI capability address.
virtio_pci_capability:
        app_enter
        mov     r12d, ecx
        mov     ebx, edx
        lea     ecx, [rbx + 4]
        call    pci_cfg_read
        test    eax, 1 shl 20          ; PCI status indicates a capability list
        jz      .bad
        lea     ecx, [rbx + 0x34]
        call    pci_cfg_read
        movzx   r13d, al
        mov     r14d, 48
.entry:
        and     r13d, 0xfc
        cmp     r13d, 0x40
        jb      .bad
        lea     ecx, [rbx + r13]
        call    pci_cfg_read
        mov     r15d, eax
        cmp     al, 9                  ; PCI vendor-specific capability
        jne     .next
        shr     eax, 24
        cmp     eax, r12d
        jne     .next
        mov     eax, r15d
        shr     eax, 16
        movzx   eax, al
        mov     ecx, 16
        cmp     r12d, VIRTIO_PCI_CAP_NOTIFY
        jne     .length
        mov     ecx, 20
.length:
        cmp     eax, ecx
        jb      .bad
        add     eax, r13d
        cmp     eax, 0x100
        ja      .bad
        lea     ecx, [rbx + r13 + 4]
        call    pci_cfg_read
        movzx   r12d, al
        cmp     r12d, 5
        ja      .bad
        ; Find the BAR by walking real entries, skipping 64-bit upper halves.
        mov     edi, 0x10
        xor     r14d, r14d
.bar:
        lea     ecx, [rbx + rdi]
        call    pci_cfg_read
        mov     esi, eax
        mov     edx, eax
        and     edx, 7
        cmp     r14d, r12d
        je      .chosen
        cmp     edx, 4
        jne     .advance_bar
        add     edi, 4
        inc     r14d
.advance_bar:
        add     edi, 4
        inc     r14d
        cmp     r14d, r12d
        jbe     .bar
        jmp     .bad
.chosen:
        and     esi, -16
        test    edx, edx
        jz      .base
        cmp     edx, 4
        jne     .bad
        cmp     r14d, 5
        je      .bad
        lea     ecx, [rbx + rdi + 4]
        call    pci_cfg_read
        shl     rax, 32
        or      rsi, rax
.base:
        test    rsi, rsi
        jz      .bad
        lea     ecx, [rbx + r13 + 8]
        call    pci_cfg_read
        add     rsi, rax
        jc      .bad
        lea     ecx, [rbx + r13 + 12]
        call    pci_cfg_read
        test    eax, eax
        jz      .bad
        mov     r8d, eax
        add     rax, rsi
        jc      .bad
        mov     rdx, rsi
        lea     r9d, [rbx + r13]
        xor     eax, eax
        jmp     .out
.next:
        shr     r15d, 8
        movzx   r13d, r15b
        dec     r14d
        jnz     .entry
.bad:
        mov     eax, MM_ENOTSUP
.out:
        app_leave
        ret

; RCX = reserved VA page, RDX = physical register address, R8D = bytes.
; Return the mapped register address in RDX on success.
virtio_pci_map_registers:
        app_enter
        mov     r12, rcx
        mov     r13d, edx
        and     r13d, MM_PAGE_SIZE - 1
        lea     eax, [r13d + r8d]
        cmp     eax, MM_PAGE_SIZE
        ja      .bad
        and     rdx, -MM_PAGE_SIZE
        call    vmm_map_mmio
        test    eax, eax
        jnz     .out
        lea     rdx, [r12 + r13]
        jmp     .out
.bad:
        mov     eax, MM_ENOTSUP
.out:
        app_leave
        ret

; RCX = reserved VA page, EDX = PCI config address, R8D = queue_notify_off.
virtio_pci_map_notify:
        app_enter
        mov     r12, rcx
        mov     r15d, r8d
        mov     ecx, VIRTIO_PCI_CAP_NOTIFY
        call    virtio_pci_capability
        test    eax, eax
        jnz     .out
        mov     r13, rdx
        mov     r14d, r8d
        lea     ecx, [r9 + 16]
        call    pci_cfg_read
        imul    rax, r15
        lea     rdx, [rax + 2]
        cmp     rdx, r14
        ja      .bad
        add     rax, r13
        jc      .bad
        test    al, 1
        jnz     .bad
        mov     rdx, rax
        mov     rcx, r12
        mov     r8d, 2
        call    virtio_pci_map_registers
        jmp     .out
.bad:
        mov     eax, MM_ENOTSUP
.out:
        app_leave
        ret

; R10 = number of descriptors. Return available and used offsets in
; R10/R11, using the common memory layout for both transports.
virtio_pci_ring_offsets:
        lea     r11, [r10 * 2]
        shl     r10, 4
        lea     r11, [r11 + r10 + 6 + MM_PAGE_SIZE - 1]
        and     r11, -MM_PAGE_SIZE
        ret

; RCX = mapped common config, EDX = maximum polls (nonzero). A device may take time to reset.
virtio_pci_reset:
        mov     byte [rcx + VIRTIO_PCI_DEVICE_STATUS], 0
.wait:
        cmp     byte [rcx + VIRTIO_PCI_DEVICE_STATUS], 0
        je      .done
        pause
        dec     edx
        jnz     .wait
        mov     eax, MM_EIO
        ret
.done:
        xor     eax, eax
        ret
