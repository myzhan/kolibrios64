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
        align 8
ata_packet_exec: dq 0
ata_disc_epoch: dq 0
ata_disc_session: dd 0                  ; first logical block of the last session
        align 8
ata_ident:    db 512 dup 0
ata_device_end:
ata_sector:   db 512 dup 0
ata_dma_probe_sector: db 512 dup 0
atapi_payload: db ATAPI_BLOCK_BYTES dup 0
