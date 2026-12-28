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
DISK_INFO_PARTITIONS = 4         ; entries in the fixed 144-byte record
DISK_MAX_VOLUMES = DISK_MAX_MEDIA ; global physical volume namespace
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
DISK_TRANSPORT_NVME = 7
DISK_NVME_NSID = 52               ; u32 namespace ID
DISK_NVME_LBA_BYTES = 56          ; u32 native logical block size

; Read-only Get Log Page 02h for the entire NVMe controller. RDX disk index,
; RSI writable buffer. The little-endian counters are 128 bits each.
SYSTEM_NVME_HEALTH = 218
NVME_HEALTH_BYTES = 512
NVME_HEALTH_WARN = 0
NVME_HEALTH_KELVIN = 1
NVME_HEALTH_SPARE = 3
NVME_HEALTH_USED = 5
NVME_HEALTH_POWER_HOURS = 128
NVME_HEALTH_UNSAFE = 144
NVME_HEALTH_ERRORS = 160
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
; Additional SYSTEM_OPTICAL_TRAY operations on the selected ATAPI drive.
; TOC takes an 800-byte output buffer in R10. Returns a track count in
; 1..99, followed in the array by one lead-out entry numbered 0xaa.
; Frame positions are absolute, including the usual first 150 frames.
; PLAY takes a physical track number in R10 and an unsigned frame offset
; within that track in R8. Data tracks and out-of-range offsets fail.
; Playback controls return 0 on success, negative status on error.
OPTICAL_AUDIO_TOC = 3
OPTICAL_AUDIO_PLAY = 4
OPTICAL_AUDIO_STOP = 5
OPTICAL_AUDIO_PAUSE = 6
OPTICAL_AUDIO_RESUME = 7
OPTICAL_TRACK_FRAME = 0         ; u32 absolute start
OPTICAL_TRACK_NUMBER = 4        ; u8
OPTICAL_TRACK_CONTROL = 5       ; u8 MMC control bits, followed by 2 zero bytes
OPTICAL_TRACK_DATA = 4
OPTICAL_TRACK_BYTES = 8
OPTICAL_TOC_BYTES = 100 * OPTICAL_TRACK_BYTES
OPTICAL_FRAMES_PER_SECOND = 75

; SYSTEM_ATA_DIAG: RSI operation, RDX disk index, R10 output for reads.
; IDENTIFY returns 512 raw ATA bytes, SMART_DATA returns attributes then
; thresholds (512 bytes each). STATUS returns an ATA_HEALTH_* value.
SYSTEM_ATA_DIAG = 79
ATA_DIAG_IDENTIFY = 0
ATA_DIAG_SMART_DATA = 1
ATA_DIAG_SMART_STATUS = 2
ATA_DIAG_SMART_ENABLE = 3
ATA_DIAG_SMART_DISABLE = 4
ATA_DIAG_POWER_MODE = 5          ; returns raw CHECK POWER MODE Sector Count
; STANDBY and IDLE require the VOLUMES_SNAPSHOT generation in R10.
ATA_DIAG_STANDBY = 6             ; flush then STANDBY IMMEDIATE
ATA_DIAG_IDLE = 7                ; IDLE IMMEDIATE, no device reset
ATA_POWER_STANDBY = 0
ATA_POWER_IDLE = 0x80
ATA_POWER_ACTIVE_OR_IDLE = 0xff
ATA_HEALTH_PASSED = 0
ATA_HEALTH_FAILED = 1
ATA_HEALTH_DISABLED = 2

; RSI=0 queries the firmware RAM disk: RAX byte length, RDX write generation,
; R8 writable destination volume mask. Read: RSI output, RDX offset, R10
; length, R8 expected generation. Returns bytes or a negative error.
SYSTEM_RAMDISK_READ = 44
RAMDISK_READ_MAX = 32768
SYSTEM_RAMDISK_FLOPPY = 222  ; RSI = 1 or 2, RAX = 0 success or 1 failure

; RSI = mounted volume slot (resolve paths with VOLUMES_PATH).
; RAX = usable byte capacity, RDX = free bytes, R8 = allocation unit
; in bytes (one cluster or filesystem block), or negative errno in RAX.
; EBUSY means the kernel has more allocation data to scan.
SYSTEM_VOLUME_SPACE = 92
VOLUME_SPACE_TMP_FIRST = DISK_MAX_VOLUMES

; RSI = a path on the volume, RDX = output buffer, R10 = buffer bytes.
; Returns label byte length, excluding NUL, or a negative errno.
SYSTEM_VOLUME_LABEL = 119
VOLUME_LABEL_BYTES = 385
