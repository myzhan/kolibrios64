; Native file paths are NUL-terminated UTF-8 by default. As in function
; 70, an optional single byte identifies the encoding of the following
; path. It may precede the path or follow the first ASCII '/'.
; UTF-16LE paths end in a zero word and need not be aligned.
; Each path of a two-path operation may use a different encoding.
; The decoded UTF-8 path, including its terminator, must fit in 4096 bytes.
FILE_PATH_CP866 = 1
FILE_PATH_UTF16LE = 2
FILE_PATH_UTF8 = 3

; SYS_MUTATE (11), original 80 explicit path encoding. OR one selector
; into RDI. It applies to both input paths (including a symlink target).
; Zero keeps ordinary UTF-8 and independent per-path tags. Explicit input
; starts at the very first byte, even if it resembles a tag. Output name
; encoding remains independent, e.g. BDFE_ENCODING_SHIFT in R10.
MUTATE_PATH_SHIFT = 33
MUTATE_PATH_CP866 = FILE_PATH_CP866 shl MUTATE_PATH_SHIFT
MUTATE_PATH_UTF16LE = FILE_PATH_UTF16LE shl MUTATE_PATH_SHIFT
MUTATE_PATH_UTF8 = FILE_PATH_UTF8 shl MUTATE_PATH_SHIFT

; SYS_OPEN (4). RDI = path, ESI = one selector below or zero to accept
; per-path tags. Access stays read-only. The returned descriptor works
; with ordinary READ, SEEK, READDIR and CLOSE calls.
OPEN_PATH_SHIFT = 16
OPEN_PATH_CP866 = FILE_PATH_CP866 shl OPEN_PATH_SHIFT
OPEN_PATH_UTF16LE = FILE_PATH_UTF16LE shl OPEN_PATH_SHIFT
OPEN_PATH_UTF8 = FILE_PATH_UTF8 shl OPEN_PATH_SHIFT

; SYS_MUTATE (11). RDI = MUTATE_STAT_PATH or a MUTATE_PATH_* selector,
; RSI = path, RDX = 64 writable bytes. Same layout and result as SYS_STAT.
MUTATE_STAT_PATH = 38
