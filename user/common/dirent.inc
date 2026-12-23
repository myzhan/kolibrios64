; SYS_SYSTEM (13), UTF-8 directory records. RSI = fd, RDX = output,
; R10 = byte capacity. RAX returns bytes in whole records or a negative errno.
SYSTEM_READDIR_UTF8 = 30
UTF8_DIRENT_SIZE = 256
SYSTEM_READDIR_UTF8_LONG = 105
UTF8_DIRENT_LONG_SIZE = 1024    ; operation 105 retains all 255 UTF-16 units
UTF8_DIRENT_NAME = 32            ; NUL-terminated UTF-8, empty for alias only
UTF8_DIRENT_MODIFIED = 28        ; packed FAT date/time, zero if unavailable
; Bytes 0..26 retain the short record layout (attr, size, alias).
; Only long records expose these additional FILE_INFO fields, zero if
; unavailable. Even 255 three-byte UTF-8 characters fit before the tail.
UTF8_DIRENT_CREATED = 1016       ; packed date and time
UTF8_DIRENT_ACCESSED = 1020      ; date word
UTF8_DIRENT_CREATE_FRACTION = 1022 ; hundredths within the two-second tick
UTF8_DIRENT_LONG_NAME_BYTES = UTF8_DIRENT_CREATED - UTF8_DIRENT_NAME
FILE_STAT_MODIFIED = 16          ; same packed date/time in SYS_STAT

; SYS_MUTATE (11), indexed directory read (original function 70.1).
; RSI = path, RDX = destination, R9 = zero-based first visible record,
; R10 = requested long record count (u32). A zero count queries the total.
; RAX = 0 if complete, 1 at short EOF, or negative error. RDX = records
; copied. R9 = total visible records on success or EOF, zero on error.
MUTATE_READ_DIR_AT = 32

; SYS_MUTATE (11), original 70.1 folder header and BDFE records.
; Same arguments and status as READ_DIR_AT, except R10 packs the record
; count in bits 0..31 and the desired name encoding in bits 32..63.
; RDX must point to 32 + count * stride writable bytes, even when count
; is zero. The path encoding is independent (see file-path.inc).
; CP866 substitutes '_' for unrepresentable scalars. A UTF-8 name over
; 519 bytes returns -10 rather than a truncated path. Use READ_DIR_AT
; for the native full-width record. Only trust the header on 0 or EOF.
MUTATE_READ_BDFE_AT = 33
; Original 70.1/80.1 virtual root. Same BDFE contract with RSI pointing
; to "/". Lists each available device once (e.g. rd, hd0, usbhd0, vblk0,
; mmc1, cd0, tmp0, vd0). Ordinary reads of "/" keep the boot volume.
; Use MUTATE_CHECK_MEDIA_BIT and a snapshot generation across pages.
MUTATE_READ_DEVICE_ROOT = 39
; Original 70.1/80.1 namespace with the same BDFE paging contract.
; "/" lists devices, "/hd0" lists its partitions, "/hd0/1" and "0:/"
; list volume roots. Non-root disk directories include "." and ".." as
; records 0 and 1. Existing READ_BDFE_AT keeps its native filtered view.
MUTATE_READ_FOLDER = 41
BDFE_DEFAULT = 0                ; original CP866
BDFE_CP866 = 1
BDFE_UTF16LE = 2
BDFE_UTF8 = 3
BDFE_ENCODING_SHIFT = 32
BDFE_HEADER_SIZE = 32
BDFE_VERSION = 0                ; dword 1
BDFE_COPIED = 4                 ; dword, also returned in RDX
BDFE_TOTAL = 8                  ; dword, also returned in R9
BDFE_OEM_SIZE = 304
BDFE_UNICODE_SIZE = 560
BDFE_ATTRIBUTES = 0
BDFE_ENCODING = 4
BDFE_CREATED = 8                ; second, minute, hour, 0, day, month, year (word)
BDFE_ACCESSED = 16              ; unavailable fields are zero
BDFE_MODIFIED = 24
BDFE_SIZE = 32                  ; qword
BDFE_NAME = 40                  ; NUL-terminated in requested encoding

; SYS_MUTATE (11), original 70.5. RSI path, RDX writable output, R10
; capacity in bytes, R9 encoding (0..3). RAX = 0, RDX = bytes copied
; on success, or RAX negative and RDX zero. File/directory replies are
; exactly the first 40 bytes of a BDFE, with a 64-bit byte size.
; Device directories report whole-disk bytes. A volume root reports
; volume bytes and appends a terminated label only for nonzero R9.
; BDFE_UNICODE_SIZE accommodates every reply. A short buffer returns
; -10 without copying a partial result.
MUTATE_GET_BDFE = 34
BDFE_INFO_SIZE = BDFE_NAME
BDFE_VOLUME = 8

; SYS_MUTATE (11), original 70.6. RSI existing path, RDX address of the
; first 32 bytes of a BDFE, R10 available bytes, R9 zero for all fields
; or FILE_INFO_SET_* bits from file-info.inc for a partial update.
; The encoding field and type bits (directory, volume) are ignored.
; Access time is date-only. Modification seconds use two-second ticks.
; A zero timestamp requests the filesystem's unspecified value.
MUTATE_SET_BDFE = 35
BDFE_SET_BYTES = BDFE_SIZE
