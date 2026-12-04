; Keep a failed engine's DMA memory pinned and private to its medium.
AHCI_DMA_COMMANDS = 0
AHCI_DMA_RECEIVED = 1024
AHCI_DMA_TABLE = 1280
AHCI_DMA_BUFFER = 4096
AHCI_DMA_BYTES = 8192

AHCI_DEVICE_PORT = 0
AHCI_DEVICE_PHYS = 8
AHCI_DEVICE_LIVE = 16
AHCI_DEVICE_BYTES = 24

        align 4096
ahci_dma:           db BLK_MAX_MEDIA * AHCI_DMA_BYTES dup 0
ahci_devices:       db BLK_MAX_MEDIA * AHCI_DEVICE_BYTES dup 0
ahci_scan_abar:     dq 0
ahci_scan_pci:      dd 0
ahci_scan_cursor:   dd 0
ahci_scan_pending:  dd 0
ahci_scan_deferred: dd 0               ; optical ports skipped while finding boot disk
ahci_scan_aperture: dd 0
ahci_scan_command:  dw 0
ahci_scan_two_pages: db 0
ahci_scan_keep:     db 0
ahci_scan_failed:   db 0
