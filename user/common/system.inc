; K64 native system services.
SYS_SYSTEM = 13
SYSTEM_DATE = 0
SYSTEM_PROCESSES = 1
SYSTEM_TERMINATE = 2
SYSTEM_TIME = 3                  ; HH << 16 | MM << 8 | SS, all binary
SYSTEM_WORKSPACE = 36            ; RSI = minimum bytes, RAX = private RW/NX base or error
WORKSPACE_MAX_BYTES = 0x1f0000  ; upper limit, reduced for executables larger than 64 KiB

SYSTEM_HEAP_RESIZE = 57        ; RSI bytes (0 releases), returns stable private RW/NX base
HEAP_MAX_BYTES = 64 * 1024 * 1024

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

SYSTEM_SET_AUX_DIR = 59        ; RSI = existing physical directory, binds /k and /kolibrios
SYSTEM_FIND_AUX_DIR = 90       ; discover and bind the mounted distribution with kolibri.lbl

SYSTEM_SPEAKER_SEQUENCE = 60   ; RSI = records (ticks u8, PIT divisor u16 LE), RDX = count 1..32
SPEAKER_SEQUENCE_IF_IDLE = 0x53455131 ; optional R10, EBUSY when another process owns a sequence
SYSTEM_SPEAKER_CONTROL = 83    ; RSI operation. RAX remaining ticks, EBUSY for another owner.
SPEAKER_STATUS = 0
SPEAKER_STOP = 1

SYSTEM_PCM_WRITE = 61          ; 48 kHz signed LE16, RSI=buffer, RDX=bytes, R10=1 or 2 channels
SYSTEM_NOTIFY = 63             ; RSI: 1..120 single-line CP866 bytes, RDX: length, R10: icon 0..11
SYSTEM_PCM_PENDING = 62        ; unconsumed buffers, ENOENT without hardware, EBUSY for other owner

SYSTEM_CPU_TCTL = 64           ; RAX = AMD node 0 Tctl in millidegrees, ENOENT if unavailable
SYSTEM_CPU_DTS = 65            ; RAX = Intel current core temperature in millidegrees, ENOENT if unavailable
SYSTEM_CPU_ONLINE = 84         ; RAX = logical CPUs online, RDX = logical CPUs found by the kernel
SYSTEM_MEMORY = 85             ; RAX = managed physical bytes, RDX = free bytes
SYSTEM_PROCESS_DETAILS = 86    ; like SYSTEM_PROCESSES, using extended records
SYSTEM_PROCESS_RUNTIME = 91    ; records plus RDX clock, R8 total scheduler cycles, R9 online CPUs
SYSTEM_NATIVE_ABI = 103        ; RAX = eight ASCII bytes of the native executable ABI

SYSTEM_RTC_SET = 68              ; RSI date (zero keeps), RDX time, R10 flags
RTC_KEEP_HOUR = 1

SYSTEM_PCM_VOLUME = 80          ; RSI operation, RAX level | mute << 32, or error
PCM_VOLUME_GET = 0
PCM_VOLUME_SET = 1               ; RDX level (0..10), R10 mute (0..1)
PCM_VOLUME_UP = 2
PCM_VOLUME_DOWN = 3
PCM_VOLUME_TOGGLE = 4
PCM_VOLUME_UNMUTE = 5
PCM_VOLUME_MAX = 10
SYSTEM_PCM_STOP = 81            ; discard this process's queued PCM, EBUSY for another owner
