align 8
sdhci_host:            dq 0
sdhci_pci:             dd 0
sdhci_medium:          dd -1
sdhci_rca:             dd 0
sdhci_adma_phys:       dd 0
sdhci_pci_command:     dw 0
sdhci_interface:       db 0
sdhci_inserted:        db 0
sdhci_online:          db 0
sdhci_adma:            db 0
sdhci_block_addressed: db 0
sdhci_card_readonly:   db 0
sdhci_dead:            db 0
align 8
sdhci_buffer:          db BLK_SECTOR_SIZE dup 0
align 8
sdhci_adma_table:      dq 0
sdhci_adma_buf:        rb SDHCI_DMA_SECTORS * BLK_SECTOR_SIZE - 1
                      db 0
sdhci_adma_end:
