; Native SYS_PROCESS (10) operations.
PROCESS_LIBRARY_OPEN = 23       ; RSI = path, RAX = opaque handle or error
PROCESS_LIBRARY_RESOLVE = 24    ; RSI = handle, RDX = zero-based ordinal, RAX = code VA
PROCESS_LIBRARY_CLOSE = 25      ; RSI = handle

; Native position-independent module, all integers little endian:
; magic[8], file size u32, export count u32, then export offsets u32.
; Each offset is relative to the image start and points beyond the table.
; Code and constants are mapped read-only and executable in this process.
; The caller keeps the handle open while any thread may use the module.
LIBRARY_MAGIC = 'K64LIB01'
LIBRARY_HEADER_BYTES = 16
LIBRARY_MAX_EXPORTS = 256
LIBRARY_MAX_BYTES = 16384
