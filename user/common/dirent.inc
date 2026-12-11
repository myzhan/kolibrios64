; SYS_SYSTEM (13), UTF-8 directory records. RSI = fd, RDX = output,
; R10 = byte capacity. RAX returns whole records or a negative errno.
SYSTEM_READDIR_UTF8 = 30
UTF8_DIRENT_SIZE = 256
SYSTEM_READDIR_UTF8_LONG = 105
UTF8_DIRENT_LONG_SIZE = 1024    ; operation 105 retains all 255 UTF-16 units
UTF8_DIRENT_NAME = 32            ; NUL-terminated UTF-8, empty for alias only
UTF8_DIRENT_MODIFIED = 28        ; packed FAT date/time, zero if unavailable
; Bytes 0..26 retain the short record layout (attr, size, alias).
FILE_STAT_MODIFIED = 16          ; same packed date/time in SYS_STAT
