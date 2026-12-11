;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
;;                                                              ;;
;; Copyright (C) KolibriOS team 2025-2025. All rights reserved. ;;
;; Distributed under terms of the GNU General Public License v2 ;;
;;                                                              ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
;;

; ------------------------------------------------------------------
; legacy PIO access, leaves over the measured BAR0 base
; in  ecx = register offset        out eax = value (read, zero extended)
;     edx = value (write)
; clobbers rax, rdx only; rcx and every other register survive
; ------------------------------------------------------------------

blk_pio_in32:
        mov     dx, [blk_iobase]
        add     dx, cx
        in      eax, dx
        ret

blk_pio_in16:
        mov     dx, [blk_iobase]
        add     dx, cx
        xor     eax, eax
        in      ax, dx
        ret

blk_pio_in8:
        mov     dx, [blk_iobase]
        add     dx, cx
        xor     eax, eax
        in      al, dx
        ret

blk_pio_out32:
        mov     eax, edx
        mov     dx, [blk_iobase]
        add     dx, cx
        out     dx, eax
        ret

blk_pio_out16:
        mov     eax, edx
        mov     dx, [blk_iobase]
        add     dx, cx
        out     dx, ax
        ret

blk_pio_out8:
        mov     eax, edx
        mov     dx, [blk_iobase]
        add     dx, cx
        out     dx, al
        ret

include '../bus/pci-config.inc'

; ------------------------------------------------------------------
; find the transitional virtio-blk function and enable its PIO BAR
; out
; eax = BLK_OK, BLK_ENOENT (no device) or BLK_EIO (BAR/command fault)
; evidence: blk_pci_addr, blk_iobase
; ------------------------------------------------------------------

blk_pci_scan:
        blk_enter
        cld
if defined K64_RUNTIME
        mov     r12d, [blk_virtio_next_bdf]
else
        xor     r12d, r12d
end if
.loop:
        mov     ecx, r12d
        call    pci_next_function
        test    eax, eax
        jz      .absent
        lea     r12d, [rdx + 1]
if defined K64_RUNTIME
        mov     [blk_virtio_next_bdf], r12d
end if
        mov     ebx, r8d
        mov     edx, eax
        and     edx, 0xFFFF
        cmp     edx, BLK_PCI_VENDOR
        jne     .next
        shr     eax, 16
if defined K64_RUNTIME
        cmp     eax, VIRTIO_BLK_PCI_MODERN
        je      .modern
end if
        cmp     eax, BLK_PCI_DEVICE
        jne     .next

        ; the subsystem id separates blk from the other legacy devices
        lea     ecx, [rbx + BLK_PCI_REG_SUBSYS]
        call    pci_cfg_read
        mov     edx, eax
        and     edx, 0xFFFF
        cmp     edx, BLK_PCI_SUBVENDOR
        jne     .next
        shr     eax, 16
        cmp     eax, BLK_PCI_SUBDEVICE
        jne     .next

        ; legacy revision 0 only, modern-only devices are refused
        lea     ecx, [rbx + BLK_PCI_REG_REVISION]
        call    pci_cfg_read
        and     eax, 0xFF
        cmp     eax, BLK_PCI_REVISION
        jne     .next

        ; BAR0 must be a non empty PIO BAR
        lea     ecx, [rbx + BLK_PCI_REG_BAR0]
        call    pci_cfg_read
        test    eax, BLK_PCI_BAR_IO
if defined K64_RUNTIME
        jz      .modern
        and     eax, not 3
        jz      .modern
        cmp     eax, 0xffe0            ; entire fixed legacy I/O register span
        ja      .modern
        mov     r13d, eax
else
        jz      .next
        and     eax, BLK_PCI_BAR_MASK
        jz      .next
        mov     [blk_iobase], rax
        mov     [blk_pci_addr], rbx
end if

        ; enable IO space and bus master, then read the command back;
        ; the firmware may leave other command bits set (e.g. memory
        ; space), so the read back is masked to exactly the two bits
        ; this driver requires
        lea     ecx, [rbx + BLK_PCI_REG_COMMAND]
        call    pci_cfg_read
        and     eax, 0xFFFF
        or      eax, BLK_PCI_CMD_IO or BLK_PCI_CMD_MASTER
        lea     ecx, [rbx + BLK_PCI_REG_COMMAND]
        mov     edx, eax
        call    pci_cfg_write
        lea     ecx, [rbx + BLK_PCI_REG_COMMAND]
        call    pci_cfg_read
        and     eax, BLK_PCI_CMD_IO or BLK_PCI_CMD_MASTER
        cmp     eax, BLK_PCI_CMD_IO or BLK_PCI_CMD_MASTER
if defined K64_RUNTIME
        jne     .modern
        mov     [blk_iobase], r13
        mov     [blk_pci_addr], rbx
else
        jne     .eio
end if

        xor     eax, eax
        blk_leave
        ret
if defined K64_RUNTIME
.modern:
        mov     [blk_pci_addr], rbx
        xor     eax, eax
        blk_leave
        ret
end if
.next:
        jmp     .loop
.absent:
if defined K64_RUNTIME
        mov     dword [blk_virtio_next_bdf], PCI_BDF_LIMIT
end if
        mov     eax, BLK_ENOENT
        blk_leave
        ret
.eio:
        mov     eax, BLK_EIO
        blk_leave
        ret

; ------------------------------------------------------------------
; bring up the device on the frozen legacy sequence
; in
; rcx = physical address of K64BOOTINFO, identity mapped
; out
; eax = BLK_OK or a negative status; on success blk_backend is armed
; every PIO write is verified by an exact read back
; ------------------------------------------------------------------

blk_init:
        blk_enter
        cld
        cli
        test    rcx, rcx
        jz      .einval
        mov     rax, BLK_PHYS_LIMIT
        cmp     rcx, rax
        jae     .einval

        ; guest physical addresses of the three DMA blocks: the data
        ; region sits in the kernel image, so phys = VA - kernel base
        ; + BootInfo.kernel_phys_start, all inside the identity domain
        mov     r13, [rcx + BLK_BOOTINFO_KERNEL_PHYS_START]
        mov     r14, BLK_PHYS_LIMIT
if defined K64_RUNTIME
        mov     qword [blk_iobase], 0
        mov     qword [blk_modern_common], 0
        mov     qword [blk_modern_notify], 0
        mov     qword [blk_modern_config], 0
        imul    r12d, [blk_active_medium], VIRTIO_BLK_DMA_BYTES
        lea     rax, [blk_vring + r12]
        mov     [blk_virtio_ring_va], rax
        ; Check the entire DMA region before giving any page to the device.
        sub     rax, BLK_KERNEL_BASE
        add     rax, r13
        lea     rdx, [rax + VIRTIO_BLK_DMA_BYTES]
        cmp     rdx, r14
        ja      .bad_dma
        mov     [blk_vring_phys], rax
        lea     rdx, [rax + VIRTIO_BLK_DMA_BOUNCE]
        mov     [blk_dma_phys], rdx
        lea     rdx, [rax + VIRTIO_BLK_DMA_REQ]
        mov     [blk_req_phys], rdx
else
        mov     rax, blk_vring
        sub     rax, BLK_KERNEL_BASE
        add     rax, r13
        cmp     rax, r14
        jae     .fail_eio
        mov     [blk_vring_phys], rax
        mov     rax, blk_dma
        sub     rax, BLK_KERNEL_BASE
        add     rax, r13
        cmp     rax, r14
        jae     .fail_eio
        mov     [blk_dma_phys], rax
        mov     rax, blk_req
        sub     rax, BLK_KERNEL_BASE
        add     rax, r13
        cmp     rax, r14
        jae     .fail_eio
        mov     [blk_req_phys], rax
end if

        call    blk_pci_scan
        test    eax, eax
        jnz     .fail
if defined K64_RUNTIME
        cmp     qword [blk_iobase], 0
        jne     .legacy
        call    blk_modern_init
        test    eax, eax
        jnz     .fail
        jmp     .ready
.legacy:
end if

        ; reset: status 0, read back
        mov     ecx, BLK_PIO_STATUS
        xor     edx, edx
        call    blk_pio_out8
        mov     ecx, BLK_PIO_STATUS
        call    blk_pio_in8
        test    eax, eax
        jnz     .fail_eio
if defined K64_RUNTIME
        ; A previous probe may have used this slot before rejecting its disk.
        ; The queue must be empty before the new controller can see it.
        mov     rdi, [blk_virtio_ring_va]
        mov     ecx, VIRTIO_BLK_DMA_BYTES / 8
        xor     eax, eax
        rep     stosq
end if

        ; ACKNOWLEDGE
        mov     ecx, BLK_PIO_STATUS
        mov     edx, BLK_STATUS_ACK
        call    blk_pio_out8
        mov     ecx, BLK_PIO_STATUS
        call    blk_pio_in8
        cmp     eax, BLK_STATUS_ACK
        jne     .fail_eio

        ; ACKNOWLEDGE | DRIVER
        mov     ecx, BLK_PIO_STATUS
        mov     edx, BLK_STATUS_ACK or BLK_STATUS_DRIVER
        call    blk_pio_out8
        mov     ecx, BLK_PIO_STATUS
        call    blk_pio_in8
        cmp     eax, BLK_STATUS_ACK or BLK_STATUS_DRIVER
        jne     .fail_eio

        ; Diagnostics retain the original queue feature mask.
        xor     edx,edx
if defined K64_RUNTIME
        mov     ecx,BLK_PIO_HOST_FEATURES
        call    blk_pio_in32
        and     eax,(1 shl 5) or VIRTIO_BLK_F_FLUSH
        mov     [blk_readonly],al
        mov     [blk_virtio_features],eax
        mov     edx,eax
end if
        mov     ecx,BLK_PIO_GUEST_FEATURES
        call    blk_pio_out32
        mov     ecx,BLK_PIO_GUEST_FEATURES
        call    blk_pio_in32
if defined K64_RUNTIME
        cmp     eax,[blk_virtio_features]
else
        test    eax,eax
end if
        jnz     .fail_eio

        ; select queue 0 and measure its size: a power of two <= 256
        mov     ecx, BLK_PIO_QUEUE_SEL
        mov     edx, BLK_QUEUE_SEL
        call    blk_pio_out16
        mov     ecx, BLK_PIO_QUEUE_NUM
        call    blk_pio_in16
if defined K64_RUNTIME
        cmp     eax, 4
        jb      .fail_eio
else
        test    eax, eax
        jz      .fail_eio
end if
        cmp     eax, BLK_QNUM_MAX
        ja      .fail_eio
        mov     edx, eax
        dec     edx
        test    eax, edx
        jnz     .fail_eio
        mov     [blk_qnum], rax

        ; queue_pfn is the physical page frame number, legacy semantics
        mov     rax, [blk_vring_phys]
        shr     rax, BLK_PAGE_SHIFT
        mov     edx, eax
        mov     ecx, BLK_PIO_QUEUE_PFN
        call    blk_pio_out32
        mov     ecx, BLK_PIO_QUEUE_PFN
        call    blk_pio_in32
        mov     rdx, [blk_vring_phys]
        shr     rdx, BLK_PAGE_SHIFT
        cmp     eax, edx
        jne     .fail_eio

        ; polling driver: ask the device to keep its interrupt quiet
        mov     rax, [blk_qnum]
        shl     rax, 4                  ; avail_off = 16 * qnum
if defined K64_RUNTIME
        mov     rdx, [blk_virtio_ring_va]
else
        mov     rdx, blk_vring
end if
        mov     word [rdx + rax], BLK_AVAIL_F_NOINT

        ; capacity from the device config, two PIO dwords
        mov     ecx, BLK_PIO_CONFIG_OFF + BLK_CFG_CAPACITY
        call    blk_pio_in32
        mov     r14d, eax
        mov     ecx, BLK_PIO_CONFIG_OFF + BLK_CFG_CAPACITY + 4
        call    blk_pio_in32
        shl     rax, 32
        or      rax, r14
        test    rax, rax
        jz      .fail_eio
        mov     [blk_capacity], rax

        ; ACKNOWLEDGE | DRIVER | DRIVER_OK
        mov     ecx, BLK_PIO_STATUS
        mov     edx, BLK_STATUS_ACK or BLK_STATUS_DRIVER or BLK_STATUS_DRIVER_OK
        call    blk_pio_out8
        mov     ecx, BLK_PIO_STATUS
        call    blk_pio_in8
        cmp     eax, BLK_STATUS_ACK or BLK_STATUS_DRIVER or BLK_STATUS_DRIVER_OK
        jne     .fail_eio

.ready:
        mov     qword [blk_last_used], 0
        mov     qword [blk_test_reads], 0
        mov     rax, blk_virtio_read
        mov     [blk_backend], rax
if defined K64_RUNTIME
        lea     rax, [blk_virtio_write]
        mov     [blk_write_backend], rax
end if
        mov     qword [blk_ready], 1
        xor     eax, eax
        blk_leave
        ret

.einval:
        mov     eax, BLK_EINVAL
        blk_leave
        ret
if defined K64_RUNTIME
.bad_dma:
        mov     dword [blk_virtio_next_bdf], PCI_BDF_LIMIT
end if
.fail_eio:
        mov     eax, BLK_EIO
.fail:
        ; fail stop: mark FAILED best effort, disarm the backend seam
        mov     r15d, eax
if defined K64_RUNTIME
        mov     rax, [blk_modern_common]
        test    rax, rax
        jz      .fail_legacy
        or      byte [rax + VIRTIO_PCI_DEVICE_STATUS], BLK_STATUS_FAILED
        call    blk_virtio_discard
        jmp     .fail_disarm
.fail_legacy:
end if
        cmp     qword [blk_iobase], 0
        je      .fail_disarm
        mov     ecx, BLK_PIO_STATUS
        mov     edx, BLK_STATUS_FAILED
        call    blk_pio_out8
if defined K64_RUNTIME
        call    blk_virtio_discard
end if
.fail_disarm:
        mov     qword [blk_ready], 0
        mov     qword [blk_backend], 0
if defined K64_RUNTIME
        mov     qword [blk_write_backend], 0
end if
        mov     eax, r15d
        blk_leave
        ret

if defined K64_RUNTIME
; Release an optional device before reusing its medium's DMA workspace.
; Failure to confirm reset stops further VirtIO probes for this boot.
blk_virtio_discard:
        sub     rsp, 40
        cmp     qword [blk_modern_common], 0
        je      .legacy
        call    blk_modern_release
        jmp     .check
.legacy:
        mov     ecx, BLK_PIO_STATUS
        xor     edx, edx
        call    blk_pio_out8
        call    blk_pio_in8
.check:
        test    eax, eax
        jz      .disarm
        mov     dword [blk_virtio_next_bdf], PCI_BDF_LIMIT
.disarm:
        mov     qword [blk_ready], 0
        mov     qword [blk_backend], 0
        mov     qword [blk_write_backend], 0
        add     rsp, 40
        ret
end if
