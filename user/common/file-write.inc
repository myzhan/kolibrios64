; SYS_MUTATE (11) file writes. RSI = path, RDX = bytes, R10 = length.
MUTATE_WRITE_FILE = 0
MUTATE_APPEND_FILE = 14
MUTATE_RMDIR = 15                 ; RSI = path to an empty directory
MUTATE_TOUCH = 16                 ; RSI = path, EDX = packed FAT date/time
; RSI = existing file path, RDX = new byte length (up to 0xffffffff).
; New bytes read as zero. If the volume runs out of clusters, the file
; grows as far as possible and returns -2. Open files remain pinned.
MUTATE_RESIZE_FILE = 17
; RSI = existing file path, RDX = source, R10 = byte count, R9 = offset.
; RAX = status; RDX = bytes committed, including on a short write.
; A zero-length write updates access and modification times.
MUTATE_WRITE_AT = 18
