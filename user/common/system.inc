; K64 native system services.
SYS_SYSTEM = 13
; RSI = xHCI controller index (0 or 1). RDX = device:vendor.
; RAX bytes low to high = init stage, online, root ports, powered,
; connected, overcurrent, HID mask (keyboard 1, pointer 2).
SYSTEM_USB_HOST_STATUS = 217
; Snapshot after PCM initialization. EAX codec vendor:device, EDX bytes
; primary pin, headphone pin, additional line pin, automatic route mask.
; R8 codec address. No widgets are queried or reset by this operation.
SYSTEM_HDA_INFO = 219
; RSI 0 query, 1 mirror PCM to DisplayPort, 2 stop mirroring.
; EAX 0 off, 1 waiting, 2 syncing, 3 on, 4 incompatible EDID, 5 codec error.
; RSI 3 read-only diagnostic. AL state as above. AH bits 0..2 indicate
; pending autostart, observed HPD, validated link config. Bits 16..30
; are the HDA codec address mask sampled during controller reset.
; RSI 5 reads the latest output fault. Low bytes are stage, SD_STS,
; SD_CTL low. A successful write clears the report.
SYSTEM_HDA_DP = 220
SYSTEM_DATE = 0
SYSTEM_PROCESSES = 1
SYSTEM_TERMINATE = 2
SYSTEM_TIME = 3                  ; HH << 16 | MM << 8 | SS, all binary
SYSTEM_WORKSPACE = 36            ; RSI = minimum bytes, RAX = private RW/NX base or error
WORKSPACE_MAX_BYTES = 0x1f0000  ; upper limit, reduced for executables larger than 64 KiB

SYSTEM_HEAP_RESIZE = 57        ; RSI bytes (0 releases), returns stable private RW/NX base
HEAP_MAX_BYTES = 1024 * 1024 * 1024

SYSTEM_POWER = 43              ; RSI = POWER_OFF or POWER_RESTART
POWER_OFF = 2
POWER_RESTART = 3

SYSTEM_SPEAKER_NOTE = 42       ; RSI = octave << 4 | semitone (1..12), RDX = 1..255 ticks

SYSTEM_MAX_PROCESSES = 11
SYSTEM_PROCESS_SIZE = 48
SYSTEM_PROCESS_DETAILS_SIZE = 56
SYSTEM_PROCESS_RUNTIME_SIZE = 64
SYSTEM_PROCESS_CYCLES = 56
SYSTEM_PROCESS_PRIVATE_KIB = 48
SYSTEM_PROCESS_PID = 0
SYSTEM_PROCESS_NAME = 8
SYSTEM_PROCESS_NAME_BYTES = 32
SYSTEM_PROCESS_THREADS = 40
SYSTEM_PROCESS_MODE = 44
SYSTEM_PROCESS_CLOSING = 3
SYSTEM_PROCESS_CONSOLE = 4

; Original 30.3, one extra root alias. RSI = UTF-8 name (1..63 bytes,
; letters, digits, '-' and '_' or non-ASCII), RDX = absolute physical
; directory path (optional encoding tag). Match ASCII case-insensitively.
; Returns 0, -4 for a name collision, -12 if already mounted, or -errno.
; Retired with its source volume. Original SearchAP supplies the key
; "kolibrios" to bind /kolibrios independently of /k. Only the explicit
; R10 selector below permits this stock name. Other collisions still fail.
DIRECTORY_BIND_SEARCHAP = 0x3033444b
SYSTEM_BIND_DIRECTORY = 186
DIRECTORY_ALIAS_MAX = 63
SYSTEM_SET_AUX_DIR = 59        ; RSI = existing physical directory, binds /k and /kolibrios
SYSTEM_FIND_AUX_DIR = 90       ; discover and bind the mounted distribution with kolibri.lbl

SYSTEM_SPEAKER_SEQUENCE = 60   ; RSI = records (ticks u8, PIT divisor u16 LE), RDX = count 1..64
SPEAKER_SEQUENCE_LIMIT = 64
SPEAKER_SEQUENCE_BOUND = 0x53455132 ; as IF_IDLE, automatically stop when the caller exits
SPEAKER_SEQUENCE_IF_IDLE = 0x53455131 ; optional R10, EBUSY when another process owns a sequence
SYSTEM_SPEAKER_CONTROL = 83    ; RSI operation. RAX remaining ticks, EBUSY for another owner.
SPEAKER_STATUS = 0
SPEAKER_STOP = 1

; AC'97 / HDA recording, exclusive to the calling process until STOP or exit.
; 48 kHz signed LE16 stereo. No device access until an explicit START.
SYSTEM_PCM_CAPTURE = 197
PCM_CAPTURE_START = 0          ; RDX = PCM_CAPTURE_MIC or PCM_CAPTURE_LINE
PCM_CAPTURE_READ = 1           ; RDX writable buffer, R10 capacity >= 4096
PCM_CAPTURE_STOP = 2           ; READ returns 4096 bytes or 0 if pending
PCM_CAPTURE_MIC = 0
PCM_CAPTURE_LINE = 4
PCM_CAPTURE_BYTES = 4096
SYSTEM_PCM_WRITE = 61          ; 48 kHz signed LE16, RSI=buffer, RDX=bytes, R10=1 or 2 channels
SYSTEM_NOTIFY = 63             ; RSI: 1..120 single-line CP866 bytes, RDX: length, R10: icon 0..11
SYSTEM_PCM_PENDING = 62        ; unconsumed buffers, ENOENT without hardware, EBUSY for other owner
                                ; RDX on success = recommended queue depth in 1024-frame blocks
SYSTEM_PCM_POSITION = 215      ; completed stereo frames in current DMA block, 0 when idle

SYSTEM_CPU_TCTL = 64           ; RAX = AMD node 0 Tctl in millidegrees, ENOENT if unavailable
; RSI = index below SYSTEM_CPU_ONLINE's discovered count. RDX = APIC ID.
; R8 = 0 offline, 1 pending (RAX=-12, retry later), 2 sampled (RAX in
; millidegrees C or -3 for unavailable DTS). Index 0 is the BSP.
SYSTEM_CPU_DTS_INDEX = 141
SYSTEM_CPU_DTS = 65            ; RAX = Intel current core temperature in millidegrees, ENOENT if unavailable
SYSTEM_CPU_ONLINE = 84         ; RAX = logical CPUs online, RDX = logical CPUs found by the kernel
; Original 18.20, widened to qwords. RSI = destination, RDX = capacity.
; RAX = total managed pages or negative error. Heap sizes cover mapped
; storage only. The bump allocator has at most one free tail.
SYSTEM_RAM_INFO = 142
RAM_INFO_TOTAL_PAGES = 0
RAM_INFO_FREE_PAGES = 8
RAM_INFO_FAULTS = 16            ; Ring 3 #PF deliveries, including demand-zero
RAM_INFO_HEAP_BYTES = 24
RAM_INFO_HEAP_FREE = 32
RAM_INFO_BLOCKS = 40            ; allocated blocks plus available free tail
RAM_INFO_FREE_BLOCKS = 48
RAM_INFO_LARGEST_FREE = 56
RAM_INFO_LARGEST_ALLOC = 64
RAM_INFO_SIZE = 72
SYSTEM_TASK_SWITCHES = 143     ; RAX = BSP and AP thread dispatches since boot (68.0)
SYSTEM_HIGH_MEMORY = 221       ; RAX/RDX managed/free bytes backed by physical frames >= 4 GiB
SYSTEM_MEMORY = 85             ; RAX = managed physical bytes, RDX = free bytes
SYSTEM_PROCESS_DETAILS = 86    ; like SYSTEM_PROCESSES, using extended records
SYSTEM_PROCESS_RUNTIME = 91    ; records plus RDX clock, R8 total scheduler cycles, R9 online CPUs
; Original 26.10 and 26.9. RAX is elapsed nanoseconds since kernel
; entry (10 ms steps if TSC unavailable), RDX is the full 100 Hz event
; tick counter. Use its low dword for legacy centisecond arithmetic.
SYSTEM_UPTIME = 164
; Original 18.4. Last completed 100-tick sample, all values in TSC cycles.
; RAX BSP idle (HLT interval), RDX elapsed per CPU. R8 estimated idle on
; all CPUs, R9 total CPU budget. All zero until a stable interval exists.
SYSTEM_IDLE_CYCLES = 174
SYSTEM_RUNTIME_CLOCK = 113     ; same counters without walking the process list, RAX = 0
SYSTEM_TSC_FREQUENCY = 118      ; RAX = boot-calibrated TSC frequency in Hz, zero if unavailable
SYSTEM_NATIVE_ABI = 103        ; RAX = eight ASCII bytes of the native executable ABI
; Original 18.13 kernel_version layout. RSI = writable record, RDX =
; capacity. Returns status in RAX, executable ABI signature in RDX on
; success. Native ABI numbers are independent of the i386 kernel's.
SYSTEM_KERNEL_VERSION = 173
KERNEL_VERSION_RELEASE = 0     ; 4 bytes, all zero if unspecified
KERNEL_VERSION_TAG = 4         ; optional single ASCII byte
KERNEL_VERSION_MINOR = 5       ; byte
KERNEL_VERSION_MAJOR = 6       ; word
KERNEL_VERSION_COMMIT = 8      ; dword, zero if unknown
KERNEL_VERSION_RESERVED = 12   ; zero word
KERNEL_VERSION_OFFSET = 14     ; word, commits since release
KERNEL_VERSION_SIZE = 16

SYSTEM_RTC_SET = 68              ; RSI date (zero keeps), RDX time, R10 flags
RTC_KEEP_HOUR = 1
RTC_KEEP_TIME = 2                ; date only, requires nonzero RSI and zero RDX

SYSTEM_PCM_VOLUME = 80          ; RSI operation, RAX level | mute << 32, or error
PCM_VOLUME_GET = 0
PCM_VOLUME_SET = 1               ; RDX level (0..10), R10 mute (0..1)
PCM_VOLUME_UP = 2
PCM_VOLUME_DOWN = 3
PCM_VOLUME_TOGGLE = 4
PCM_VOLUME_UNMUTE = 5
PCM_VOLUME_MAX = 10
; Session mixer. RAX = left | right << 32, or signed error.
PCM_MIXER_GET = 6
PCM_MIXER_UP = 7                ; RDX = 0 left, 1 right
PCM_MIXER_DOWN = 8
PCM_MIXER_MAX = 31
; Analog CD input on SB16 and supported AC97 codecs. Independent of PCM.
PCM_CD_GET = 9                    ; RAX = actual level, negative if absent
PCM_CD_SET = 10                   ; RDX 0..31, set both channels, return as GET
SYSTEM_PCM_STOP = 81            ; discard this process's queued PCM, EBUSY for another owner

SYSTEM_MPU401 = 109            ; RSI operation. Exclusive process ownership.
MPU401_RESET = 0               ; reset the legacy port and enter UART mode
MPU401_NOTE = 1                ; RDX note, R10 velocity (0 = off), MIDI channel 16
MPU401_RELEASE = 2             ; send All Sound Off and release the port

SYSTEM_REFRESH_SCREEN = 110    ; recompose and present the entire screen

SYSTEM_TOUCHPAD_RELOAD = 140 ; [touchpad] settings, -3 without an active pad
