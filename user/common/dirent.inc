; SYS_SYSTEM (13), SYSTEM_READDIR_UTF8. RSI = fd, RDX = output,
; R10 = byte capacity. RAX returns whole records or a negative errno.
SYSTEM_READDIR_UTF8 = 30
UTF8_DIRENT_SIZE = 256
UTF8_DIRENT_NAME = 32            ; NUL-terminated UTF-8, empty for alias only
; Bytes 0..31 retain the short record layout (attr, size, alias).
