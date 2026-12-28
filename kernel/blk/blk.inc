;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
;;                                                              ;;
;; Copyright (C) KolibriOS team 2025-2025. All rights reserved. ;;
;; Distributed under terms of the GNU General Public License v2 ;;
;;                                                              ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
;;

; Public block dispatch and the production backend's assembly placement.
blk_code_start:

include '../drivers/block/virtio-blk-init.inc'

; ------------------------------------------------------------------
; the public read seam, a leaf dispatcher
; in
; rcx = start LBA, rdx = caller buffer (kernel VA), r8 = sector count
; out
; eax = BLK_OK or a negative status
; a future initramfs ramdisk replaces blk_backend with its own routine
; implementing exactly this ABI; 0 means no backend is armed
; ------------------------------------------------------------------

blk_read:
        mov     rax, [blk_backend]
        test    rax, rax
        jz      .notready
        jmp     rax
.notready:
        mov     eax, BLK_ENOTREADY
        ret

include '../drivers/block/virtio-blk-io.inc'
if defined K64_RUNTIME
include '../drivers/bus/virtio-pci.inc'
include '../drivers/block/virtio-blk-modern.inc'

blk_write:
        ; Count attempts as partial writes can also invalidate cached FAT links.
        mov     eax,[blk_active_medium]
        cmp     eax,BLK_MEDIA_SLOTS
        jae     .notready
        inc     qword [blk_write_serial+rax*8]
        mov     rax, [blk_write_backend]
        test    rax, rax
        jz      .notready
        jmp     rax
.notready:
        mov     eax, BLK_ENOTREADY
        ret

; Return nonzero when the active backend can make completed writes durable.
blk_can_flush:
        xor     eax,eax
        cmp     qword [blk_ready],0
        je      .out
        cmp     byte [blk_readonly],0
        jne     .out
        mov     rdx,[blk_write_backend]
        lea     rcx,[blk_virtio_write]
        cmp     rdx,rcx
        je      .virtio
        lea     rcx,[blk_usb_write]
        cmp     rdx,rcx
        je      .usb
        lea     rcx,[nvme_write]
        cmp     rdx,rcx
        je      .synchronous
        lea     rcx,[ata_write]
        cmp     rdx,rcx
        je      .ata
        lea     rcx,[ahci_write]
        cmp     rdx,rcx
        jne     .out
.ata:
        ; Both ATA write paths issue FLUSH CACHE before returning.
        cmp     byte [ata_flush],0
        setne   al
        ret
.usb:
        ; Writable BOT LUNs have passed a synchronous cache flush probe.
.synchronous:
        mov     eax,1
        ret
.virtio:
        test    dword [blk_virtio_features],VIRTIO_BLK_F_FLUSH
        setnz   al
.out:
        ret

blk_flush:
        sub     rsp,40
        call    blk_can_flush
        add     rsp,40
        test    eax,eax
        jz      .unsupported
        xor     eax,eax
        lea     rcx,[blk_virtio_write]
        cmp     [blk_write_backend],rcx
        je      blk_virtio_flush
        lea     rcx,[blk_usb_write]
        cmp     [blk_write_backend],rcx
        je      blk_usb_flush
        lea     rcx,[nvme_write]
        cmp     [blk_write_backend],rcx
        je      nvme_flush
        ret
.unsupported:
        mov     eax,BLK_ENOTSUP
        ret

include '../drivers/block/ata-clock.inc'
include '../drivers/block/ata-identify.inc'
include '../drivers/block/ata-pio.inc'
include '../drivers/block/ata-dma.inc'
include '../drivers/block/ata-smart.inc'
include '../drivers/block/ata-power.inc'
include '../drivers/block/atapi.inc'
include '../drivers/block/atapi-pio.inc'
include '../drivers/block/ahci.inc'
include '../drivers/block/sdhci.inc'
include '../drivers/block/nvme.inc'
include '../drivers/block/ramdisk.inc'
include '../drivers/block/fdc.inc'
include '../drivers/block/tmpdisk.inc'
include '../drivers/block/image.inc'
end if

if defined K64_RUNTIME
; Preserve dispatch state and the active transport's state per medium.
blk_save_medium:
        push    rax
        imul    ecx, BLK_MEDIUM_BYTES
        mov     rax, [blk_ready]
        mov     [blk_media+rcx+BLK_MEDIUM_READY], rax
        mov     rax, [blk_backend]
        mov     [blk_media+rcx+BLK_MEDIUM_READ], rax
        mov     rax, [blk_write_backend]
        mov     [blk_media+rcx+BLK_MEDIUM_WRITE], rax
        mov     rax, [blk_capacity]
        mov     [blk_media+rcx+BLK_MEDIUM_CAPACITY], rax
        mov     al, [blk_readonly]
        mov     [blk_media+rcx+BLK_MEDIUM_READONLY], al
        lea     rax, [ata_read]
        cmp     [blk_backend], rax
        je      .ata
        lea     rax, [ahci_read]
        cmp     [blk_backend], rax
        je      .ata
        lea     rax, [atapi_read]
        cmp     [blk_backend], rax
        je      .ata
        lea     rax, [blk_virtio_read]
        cmp     [blk_backend], rax
        jne     .done
        push    rsi
        push    rdi
        lea     rdi, [blk_media+rcx+BLK_MEDIUM_VIRTIO]
        lea     rsi, [blk_iobase]
        mov     ecx, (blk_virtio_state_end - blk_iobase) / 8
        jmp     .copy
.ata:
        push    rsi
        push    rdi
        lea     rdi, [blk_media+rcx+BLK_MEDIUM_ATA]
        lea     rsi, [ata_capacity]
        mov     ecx, (ata_device_end - ata_capacity) / 8
.copy:
        cld
        rep     movsq
        pop     rdi
        pop     rsi
.done:
        pop     rax
        ret

blk_select_medium:
        cmp     ecx, [blk_active_medium]
        je      .done
        push    rax
        push    rcx
        mov     ecx, [blk_active_medium]
        call    blk_save_medium
        pop     rcx
        mov     [blk_active_medium], ecx
        imul    ecx, BLK_MEDIUM_BYTES
        mov     rax, [blk_media+rcx+BLK_MEDIUM_READY]
        mov     [blk_ready], rax
        mov     rax, [blk_media+rcx+BLK_MEDIUM_READ]
        mov     [blk_backend], rax
        mov     rax, [blk_media+rcx+BLK_MEDIUM_WRITE]
        mov     [blk_write_backend], rax
        mov     rax, [blk_media+rcx+BLK_MEDIUM_CAPACITY]
        mov     [blk_capacity], rax
        mov     al, [blk_media+rcx+BLK_MEDIUM_READONLY]
        mov     [blk_readonly], al
        lea     rax, [ata_read]
        cmp     [blk_backend], rax
        je      .ata
        lea     rax, [ahci_read]
        cmp     [blk_backend], rax
        je      .ata
        lea     rax, [atapi_read]
        cmp     [blk_backend], rax
        je      .ata
        lea     rax, [blk_virtio_read]
        cmp     [blk_backend], rax
        jne     .restore
        push    rsi
        push    rdi
        lea     rsi, [blk_media+rcx+BLK_MEDIUM_VIRTIO]
        lea     rdi, [blk_iobase]
        mov     ecx, (blk_virtio_state_end - blk_iobase) / 8
        jmp     .copy
.ata:
        push    rsi
        push    rdi
        lea     rsi, [blk_media+rcx+BLK_MEDIUM_ATA]
        lea     rdi, [ata_capacity]
        mov     ecx, (ata_device_end - ata_capacity) / 8
.copy:
        cld
        rep     movsq
        pop     rdi
        pop     rsi
.restore:
        pop     rax
.done:
        ret

; A repeated IDE scan must leave registered disks alone. Compatibility
; channels can have the same ports through more than one PCI function.
blk_ata_registered:
        lea     rcx, [blk_media]
        lea     rdx, [blk_media + BLK_MAX_MEDIA * BLK_MEDIUM_BYTES]
        lea     r8, [ata_read]
.next:
        cmp     [rcx + BLK_MEDIUM_READ], r8
        je      .address
        cmp     qword [rcx + BLK_MEDIUM_READ], atapi_read
        jne     .advance
        cmp     qword [rcx + BLK_MEDIUM_ATA + ata_packet_exec - ata_capacity], atapi_pio_packet
        jne     .advance
.address:
        mov     eax, dword [ata_io]
        cmp     [rcx + BLK_MEDIUM_ATA + ata_io - ata_capacity], eax
        jne     .advance
        mov     al, [ata_drive]
        cmp     [rcx + BLK_MEDIUM_ATA + ata_drive - ata_capacity], al
        je      .found
.advance:
        add     rcx, BLK_MEDIUM_BYTES
        cmp     rcx, rdx
        jb      .next
        xor     eax, eax
        ret
.found:
        mov     eax, 1
        ret

if (ata_device_end - ata_capacity) mod 8
        err 'ATA medium state needs a whole number of qwords'
end if
end if
