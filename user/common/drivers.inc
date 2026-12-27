; SYS_SYSTEM, RSI = output buffer, RDX = capacity in bytes.
; RAX = record count, or a negative error. RSI=RDX=0 queries the count.
; Records report currently bound native drivers and instance counts.
SYSTEM_DRIVER_SNAPSHOT = 104
DRIVER_RECORD_LIMIT = 40
DRIVER_RECORD_SIZE = 40
DRIVER_RECORD_CLASS = 0
DRIVER_RECORD_COUNT = 4
DRIVER_RECORD_NAME = 8           ; 32 bytes including the NUL
DRIVER_CLASS_PLATFORM = 0
DRIVER_CLASS_DISPLAY = 1
DRIVER_CLASS_INPUT = 2
DRIVER_CLASS_STORAGE = 3
DRIVER_CLASS_NETWORK = 4
DRIVER_CLASS_AUDIO = 5
DRIVER_CLASS_USB = 6
DRIVER_CLASS_SERIAL = 7

; Native driver services, SYS_SYSTEM. A handle is the lifetime PID of a
; kernel-launched Ring 3 service. Names are case-sensitive, 1..15 ASCII
; letters, digits, '-' or '_'. A negative result indicates an error.
SYSTEM_DRIVER_LOAD = 144       ; RSI name -> handle, /SYS/DRIVERS/<name>.SYS
; RSI .DLL or .SYS under /SYS/DRIVERS/ or /kolibrios/drivers/ (subdirs allowed).
; RDX optional command line (0 if absent).
SYSTEM_DRIVER_LOAD_PATH = 145  ; returns existing handle without restarting
SYSTEM_DRIVER_CONTROL = 146    ; RSI -> 6-qword IOCTL, RAX status, RDX bytes returned
SYSTEM_DRIVER_UNLOAD = 147     ; RSI handle -> 0 when stopped
SYSTEM_DRIVER_REGISTER = 148   ; RSI name, launched service main thread only
SYSTEM_DRIVER_RECEIVE = 149    ; RSI packet, RDX capacity, waits, -3 on shutdown
; Successful receive and poll return the authenticated caller TID in RDX.
SYSTEM_DRIVER_POLL = 216       ; same packet, 0 if idle, service main thread only
SYSTEM_DRIVER_REPLY = 150      ; RSI request ID, RDX status, R10 data, R8 length
DRIVER_IO_HANDLE = 0
DRIVER_IO_CODE = 8
DRIVER_IO_INPUT = 16
DRIVER_IO_INPUT_BYTES = 24
DRIVER_IO_OUTPUT = 32
DRIVER_IO_OUTPUT_BYTES = 40
DRIVER_IO_SIZE = 48
DRIVER_REQUEST_ID = 0
DRIVER_REQUEST_CODE = 8
DRIVER_REQUEST_INPUT_BYTES = 16
DRIVER_REQUEST_OUTPUT_BYTES = 24
DRIVER_REQUEST_DATA = 32
DRIVER_IO_MAX = 4096
DRIVER_REQUEST_SIZE = DRIVER_REQUEST_DATA + DRIVER_IO_MAX
DRIVER_SERVICE_LIMIT = 8

; 68.31. RSI = handle (0 for list head), RDX = record, R10 = capacity.
; Handles in the links, including the 0 sentinel, never kernel pointers.
SYSTEM_DRIVER_INFO = 151
DRIVER_INFO_NAME = 0            ; char[16], empty at the list head
DRIVER_INFO_NEXT = 16
DRIVER_INFO_PREV = 24
DRIVER_INFO_HANDLE = 32
DRIVER_INFO_SIZE = 40
