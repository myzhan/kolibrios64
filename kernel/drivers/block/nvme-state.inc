; Controller slots are never recycled. A timed out command can DMA only
; into the pages reserved for its own controller, never caller memory.
align 4096
nvme_dma:       db BLK_MAX_MEDIA * NVME_DMA_BYTES dup 0
nvme_hosts:     db BLK_MAX_MEDIA * NVME_HOST_SIZE dup 0
nvme_media:     db BLK_MAX_MEDIA * NVME_MEDIA_SIZE dup 0
nvme_scanning:  dq 0
nvme_cursor:    dd 0
nvme_slots:     dd 0
