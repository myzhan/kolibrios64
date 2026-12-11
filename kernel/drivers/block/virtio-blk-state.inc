blk_iobase:             dq 0    ; measured legacy PIO BAR0 base
blk_pci_addr:           dq 0    ; CF8 address of the found function
blk_qnum:               dq 0    ; measured queue size, a power of two
if ~ defined K64_RUNTIME
blk_capacity:           dq 0    ; preserve the diagnostic layout
end if
blk_vring_phys:         dq 0    ; guest physical base of the vring
blk_dma_phys:           dq 0    ; guest physical base of the bounce page
blk_req_phys:           dq 0    ; guest physical base of the request page
blk_last_used:          dq 0    ; driver side free running u16 consume idx
if defined K64_RUNTIME
blk_virtio_ring_va:     dq 0
blk_modern_common:      dq 0
blk_modern_notify:      dq 0
blk_modern_config:      dq 0
blk_virtio_features:     dq 0
blk_virtio_state_end:
blk_virtio_next_bdf:    dd 0    ; enumeration cursor, shared by all media slots
        align 8
blk_capacity:           dq 0    ; active capacity shared by all transports
end if
