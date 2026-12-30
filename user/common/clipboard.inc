; SYS_SYSTEM clipboard history. Indices are zero-based, oldest first.
SYSTEM_CLIP_COUNT = 4          ; RAX items, RDX revision
SYSTEM_CLIP_READ = 5           ; RSI index, RDX destination, R10 capacity
                               ; RAX bytes, RDX type
SYSTEM_CLIP_PUSH = 6           ; RSI bytes, RDX length, R10 type
SYSTEM_CLIP_SLICE = 58         ; like READ, but R8=byte offset and R10=maximum length
SYSTEM_CLIP_SNAPSHOT = 130     ; READ at revision R8, R9=-1 for full or byte offset for slice
                               ; -12 if stale, destination remains untouched
                               ; R9 returns encoding for text, zero otherwise
SYSTEM_CLIP_PUSH_TEXT = 131    ; RSI bytes, RDX length, R10 encoding
SYSTEM_CLIP_PUSH_BLOCK = 206   ; same arguments as PUSH_TEXT, preserve rectangular text
SYSTEM_CLIP_TYPED_SNAPSHOT = 207 ; like SNAPSHOT, distinguish CLIPBOARD_TEXT_BLOCK from text
; One printable CP866 paste per physical Ctrl+Alt+V, for the subscribed
; process only. RSI = source, RDX = bytes. Also pushes the history item.
SYSTEM_CLIP_PASTE_HOTKEY = 208
CLIP_UTF8 = 0                  ; default for SYSTEM_CLIP_PUSH
CLIP_CP866 = 1
CLIP_CP1251 = 2
CLIP_KOI8R = 3
CLIP_ENCODING_MAX = CLIP_KOI8R
SYSTEM_CLIP_POP_AT = 132       ; RSI expected revision. -12 if the history changed
SYSTEM_CLIP_POP = 7
SYSTEM_CLIP_CLEAR = 8

CLIPBOARD_MAX_ITEMS = 1024
CLIPBOARD_MAX_BYTES = 8 * 1024 * 1024
; BGR24 and BGRX32 can exceed 8 MiB on a UHD desktop.
CLIPBOARD_MAX_IMAGE_BYTES = 64 * 1024 * 1024
; Copy a rectangle from the caller's immutable SYSTEM_SCREEN_CAPTURE.
; RSI = x | y<<16, RDX = width | height<<16. Zero for both selects
; the entire snapshot. RAX = 0 or negative error, capture stays valid.
SYSTEM_CLIP_CAPTURE = 223
COMMAND_PASTE_BYTES = 4096     ; bounded command-line scratch space
CLIPBOARD_TEXT = 0
CLIPBOARD_IMAGE = 1
CLIPBOARD_RAW = 2
CLIPBOARD_FILES = 3           ; KLF1, see file-transfer.h
CLIPBOARD_TEXT_BLOCK = 4      ; legacy reads expose the same bytes as CLIPBOARD_TEXT
