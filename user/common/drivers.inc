; SYS_SYSTEM, RSI = output buffer, RDX = capacity in bytes.
; RAX = record count, or a negative error. RSI=RDX=0 queries the count.
; Records report currently bound native drivers and instance counts.
SYSTEM_DRIVER_SNAPSHOT = 104
DRIVER_RECORD_LIMIT = 32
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
