; Keep a failed engine's DMA memory pinned and private to its medium.
AHCI_DMA_COMMANDS = 0
AHCI_DMA_RECEIVED = 1024
AHCI_DMA_TABLE = 1280
AHCI_DMA_BUFFER = 4096
AHCI_DMA_BYTES = 8192

AHCI_DEVICE_PORT = 0
AHCI_DEVICE_PHYS = 8
AHCI_DEVICE_LIVE = 16
AHCI_DEVICE_PHASE = 17
AHCI_DEVICE_NCQ = 18
AHCI_DEVICE_DUE = 24
AHCI_DEVICE_HBA = 32
AHCI_PRDT_LIMIT = 16                    ; blkdev/ahci.inc PRDT_MAX_ENTRIES
AHCI_DEVICE_EXTRA = 40                  ; page 0 is the existing static bounce page
AHCI_DEVICE_BYTES = AHCI_DEVICE_EXTRA + (AHCI_PRDT_LIMIT - 1) * 8
assert AHCI_DMA_TABLE + 128 + AHCI_PRDT_LIMIT * 16 <= AHCI_DMA_BUFFER
AHCI_PHASE_RESET = 1
AHCI_PHASE_LINK = 2
AHCI_PHASE_BOUND = 3
AHCI_PHASE_DEAD = 4

AHCI_HBA_ABAR = 0
AHCI_HBA_PCI = 8
AHCI_HBA_SEEN = 12
AHCI_HBA_OWNED = 16
AHCI_HBA_MEDIA = 24
AHCI_HBA_NAMES = AHCI_HBA_MEDIA + 32*4
AHCI_HBA_BYTES = AHCI_HBA_NAMES + 32*4

        align 4096
ahci_dma:           db BLK_MAX_MEDIA * AHCI_DMA_BYTES dup 0
ahci_devices:       db BLK_MAX_MEDIA * AHCI_DEVICE_BYTES dup 0
ahci_controllers:   db BLK_MAX_MEDIA * AHCI_HBA_BYTES dup 0
ahci_scan_hba:      dq 0
ahci_poll_due:      dq 0
ahci_scan_cursor:   dd 0
ahci_sata_count:    dd 0               ; sdN numbering excludes ATAPI ports
ahci_scan_pending:  dd 0
ahci_scan_deferred: dd 0               ; optical ports skipped while finding boot disk
ahci_scan_aperture: dd 0
ahci_scan_failed:   db 0
ahci_runtime_ready: db 0
