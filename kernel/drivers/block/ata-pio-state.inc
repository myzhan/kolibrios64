        align 8
ata_capacity: dq 0
ata_pci:      dd 0
ata_legacy_index: dd 0                 ; hdN position, or sdN discovery index
ata_io:       dw 0
ata_control:  dw 0
ata_drive:    db 0
ata_lba48:    db 0
ata_flush:    db 0
ata_dma_port: dw 0                      ; zero selects PIO for this drive
ata_dma_phys: dd 0                      ; PRD and bounce pages are pinned
ata_packet_words: db 0
ata_packet_features: db 0
ata_packet_failed: db 0
ata_event_disabled: db 0               ; unsupported GET EVENT, per drive
ata_disc_lock: db 0                    ; per-drive PREVENT/ALLOW state
        align 8
ata_packet_exec: dq 0
ata_disc_epoch: dq 0
ata_disc_session: dd 0                  ; first logical block of the last session
ata_read_single: db 0                  ; optical drive rejected a multi-block CDB
ata_block_shift: db 0                  ; log2(512-byte sectors per optical block)
ata_block_ratio: db 0                  ; 1, 2, 4 or 8 from READ CAPACITY
ata_spinup: db 0                       ; allow spindle start on next data transfer
        align 8
ata_ident:    db 512 dup 0
ata_cached_block: dq -1                 ; optical LBA, saved with this medium
ata_device_end:
atapi_event_due: dq ATAPI_EVENT_PERIOD
ata_poll_hz:  dq 0
ata_sector:   db 512 dup 0
ata_dma_probe_sector: db 512 dup 0
atapi_payload: db ATAPI_BLOCK_BYTES dup 0
; Keep cached data out of the state copied on each volume switch.
atapi_cached_data: db BLK_MAX_MEDIA * ATAPI_MAX_BLOCK dup 0
