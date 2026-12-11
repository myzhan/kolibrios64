; SYS_SYSTEM / SYSTEM_DISK_INFO. RSI points to a writable record.
; RDX is the disk index (0 for boot, followed by discovered disks).
DISK_MAX_MEDIA = 6
SYSTEM_DISK_INFO = 29
DISK_INFO_SIZE = 144
DISK_SECTORS = 0                 ; u64, in 512-byte sectors
DISK_SECTOR_BYTES = 8            ; u32, transfer unit
DISK_TRANSPORT = 12              ; u32, DISK_TRANSPORT_VIRTIO
DISK_FLAGS = 16                  ; u32, DISK_FLAG_*
DISK_BDF = 20                    ; u32, bus << 8 | device << 3 | function
DISK_QUEUE = 24                  ; u32, descriptor capacity
DISK_VOLUME_COUNT = 28           ; u32
DISK_SERIAL = 32                 ; zero-terminated or empty
DISK_SERIAL_BYTES = 20
DISK_VOLUMES = 64
DISK_MAX_VOLUMES = 4
DISK_VOLUME_SIZE = 20
DISK_VOLUME_LBA = 0              ; u64
DISK_VOLUME_SECTORS = 8          ; u64
DISK_VOLUME_SPC = 16             ; u32
DISK_TRANSPORT_VIRTIO = 1
DISK_TRANSPORT_RAMDISK = 2
DISK_TRANSPORT_USB = 3
DISK_TRANSPORT_ATA = 4
DISK_TRANSPORT_AHCI = 5
DISK_TRANSPORT_SDHCI = 6
DISK_FLAG_READONLY = 1
DISK_FLAG_VIRTIO_MODERN = 2
DISK_FLAG_OPTICAL = 4
DISK_FLAG_ATA_DMA = 8
DISK_FLAG_SDHCI_ADMA = 16

; SYS_SYSTEM / SYSTEM_OPTICAL_TRAY. RSI operation, RDX physical disk index.
; LIST returns a mask of ATAPI disk indices, even when their trays are empty.
SYSTEM_OPTICAL_TRAY = 75
OPTICAL_TRAY_LIST = 0
OPTICAL_TRAY_EJECT = 1
OPTICAL_TRAY_LOAD = 2

; SYSTEM_ATA_DIAG: RSI operation, RDX disk index, R10 output for reads.
; IDENTIFY returns 512 raw ATA bytes, SMART_DATA returns attributes then
; thresholds (512 bytes each). STATUS returns an ATA_HEALTH_* value.
SYSTEM_ATA_DIAG = 79
ATA_DIAG_IDENTIFY = 0
ATA_DIAG_SMART_DATA = 1
ATA_DIAG_SMART_STATUS = 2
ATA_DIAG_SMART_ENABLE = 3
ATA_DIAG_SMART_DISABLE = 4
ATA_HEALTH_PASSED = 0
ATA_HEALTH_FAILED = 1
ATA_HEALTH_DISABLED = 2

; RSI=0 queries the firmware RAM disk: RAX byte length, RDX write generation,
; R8 writable destination volume mask. Read: RSI output, RDX offset, R10
; length, R8 expected generation. Returns bytes or a negative error.
SYSTEM_RAMDISK_READ = 44
RAMDISK_READ_MAX = 32768

; RSI = FAT32 volume slot (0 = boot, 4..13 = tmp0..tmp9).
; RAX = usable byte capacity, RDX = free bytes, or negative errno in RAX.
; EBUSY means the kernel has more of the FAT to scan.
SYSTEM_VOLUME_SPACE = 92
VOLUME_SPACE_TMP_FIRST = 4
