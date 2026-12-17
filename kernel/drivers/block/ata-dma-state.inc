; Each medium owns a permanent data window and a separate PRD page.
; The boot image maps these pages to contiguous pinned physical RAM.
align BLK_PAGE_SIZE
ata_dma_buffers: rb BLK_MAX_MEDIA * ATA_DMA_STRIDE - 1
                 db 0
