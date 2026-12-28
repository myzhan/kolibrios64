;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
;;                                                              ;;
;; Copyright (C) KolibriOS team 2025-2025. All rights reserved. ;;
;; Distributed under terms of the GNU General Public License v2 ;;
;;                                                              ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
;;
;; FS-v1 M1 block layer: all mutable state.
;;
;; The data block is emitted as real zero bytes in the flat image, 4 KiB
;; aligned at both ends, exactly like the other modules: "db N dup 0"
;; everywhere, never "rb", and an explicit zero tail up to the page
;; boundary so the last page stays in the file.
;;
;; The vring, the DMA bounce page and the request scratch page are page
;; aligned inside this block on purpose: the device addresses them by
;; guest physical address through the loader identity map, so they must
;; be real image bytes in low RAM, never a BSS promise. The evidence
;; buffers keep the LBA0 and LBA1123 sectors for the host gdbstub audit.
;;

        align 4096
blk_data_start:

; driver state, all zero until blk_init succeeds
blk_ready:              dq 0    ; 1 only after DRIVER_OK read back
blk_backend:            dq 0    ; the blk_read seam, 0 = disarmed
include '../drivers/block/virtio-blk-state.inc'

; test hooks and evidence, zero in a production boot:
;  - blk_test_mask: which self test legs reported a failure;
;  - blk_test_reads: completed virtio requests, the frozen final is 7;
;  - the two evidence buffers keep whole sectors for the host audit.
blk_test_mask:          dq 0
blk_test_reads:         dq 0
blk_test_lba0_buf:      db BLK_SECTOR_SIZE dup 0
blk_test_data_buf:      db BLK_SECTOR_SIZE dup 0

; self test scratch, 16 sectors so the 9 sector chunk legs fit
blk_test_scratch:       db 16 * BLK_SECTOR_SIZE dup 0

if defined K64_RUNTIME
BLK_MAX_MEDIA = 6
TMPDISK_COUNT = 10
IMAGE_DISK_COUNT = 4
IMAGE_MEDIUM_FIRST = BLK_MAX_MEDIA + TMPDISK_COUNT
BLK_MEDIA_SLOTS = IMAGE_MEDIUM_FIRST + IMAGE_DISK_COUNT
end if
include '../drivers/block/virtio-blk-dma.inc'

if defined K64_RUNTIME
include '../drivers/bus/pci-ecam-state.inc'
include '../drivers/bus/pci-topology-state.inc'
include '../drivers/block/ata-pio-state.inc'
include '../drivers/block/ata-dma-state.inc'
include '../drivers/block/ahci-state.inc'
include '../drivers/block/sdhci-state.inc'
include '../drivers/block/nvme-state.inc'
blk_write_backend:      dq 0
blk_ramdisk_base:       dq 0
blk_ramdisk_tail:       dq 7 dup 0    ; unused BootInfo chunk addresses stay zero
blk_ramdisk_bytes:      dq 0
blk_ramdisk_generation: dq 0
fdc_buffer:             dq 0
fdc_busy:               dq 0
BLK_MEDIUM_READY = 0
BLK_MEDIUM_READ = 8
BLK_MEDIUM_WRITE = 16
BLK_MEDIUM_CAPACITY = 24
BLK_MEDIUM_READONLY = 32
BLK_MEDIUM_ATA = 40
BLK_MEDIUM_VIRTIO = BLK_MEDIUM_ATA + ata_device_end - ata_capacity
BLK_MEDIUM_BYTES = BLK_MEDIUM_VIRTIO + blk_virtio_state_end - blk_iobase
blk_media:              db BLK_MEDIA_SLOTS * BLK_MEDIUM_BYTES dup 0
blk_active_medium:      dd 0
align 8
blk_write_serial:       dq BLK_MEDIA_SLOTS dup 0
tmpdisk_roots:          dq TMPDISK_COUNT dup 0
virtual at 0
        image_map      dq ?     ; three levels indexed by logical host cluster
        image_spc      dq ?     ; host sectors per cluster
        image_host_vol dq ?
        image_host_dev dq ?
        image_entry    dq ?
        image_offset   dq ?
        image_first    dq ?
        image_sectors  dq ?
        image_parts    dd ?
        image_ro       db ?
        image_name     rb FS_PATH_MAX
        align 8
        IMAGE_DISK_BYTES = $
end virtual
image_disks:            db IMAGE_DISK_COUNT * IMAGE_DISK_BYTES dup 0
end if

; tail padding, emitted as data so the file keeps every zero byte
        db (BLK_PAGE_SIZE - (($ - blk_data_start) and (BLK_PAGE_SIZE-1))) and (BLK_PAGE_SIZE-1) dup 0
blk_data_end:

if (blk_data_end - blk_data_start) mod BLK_PAGE_SIZE
        display "data block is not page aligned", 13, 10
        err
end if
if (blk_vring - blk_data_start) mod BLK_PAGE_SIZE
        display "vring is not page aligned", 13, 10
        err
end if
if (blk_dma - blk_vring) <> BLK_VRING_PAGES * BLK_PAGE_SIZE
        display "DMA page must follow the vring reservation", 13, 10
        err
end if
if (blk_req - blk_dma) <> BLK_PAGE_SIZE
        display "request page must follow the DMA page", 13, 10
        err
end if
