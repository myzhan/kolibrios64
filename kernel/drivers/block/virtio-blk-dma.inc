; the split virtqueue: desc table, avail ring, used ring padded to the
; legacy 4096 align; 3 pages cover the worst layout at qnum 256
VIRTIO_BLK_DMA_BOUNCE = BLK_VRING_PAGES * BLK_PAGE_SIZE
VIRTIO_BLK_DMA_REQ = VIRTIO_BLK_DMA_BOUNCE + BLK_PAGE_SIZE
VIRTIO_BLK_DMA_BYTES = VIRTIO_BLK_DMA_REQ + BLK_PAGE_SIZE

        align 4096
blk_vring:              db BLK_VRING_PAGES * BLK_PAGE_SIZE dup 0

; the DMA bounce page, at most 8 sectors per request
blk_dma:                db BLK_PAGE_SIZE dup 0

; the request scratch page: 16 B header at +0, 1 B status at +16,
; both device addressed through the identity map
blk_req:                db BLK_PAGE_SIZE dup 0
if defined K64_RUNTIME
; One DMA workspace per medium, indexed from blk_vring (medium zero).
        db (BLK_MAX_MEDIA - 1) * VIRTIO_BLK_DMA_BYTES dup 0
blk_readonly:           db 0
end if
