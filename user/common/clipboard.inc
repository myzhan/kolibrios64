; SYS_SYSTEM clipboard history. Indices are zero-based, oldest first.
SYSTEM_CLIP_COUNT = 4          ; RAX items, RDX revision
SYSTEM_CLIP_READ = 5           ; RSI index, RDX destination, R10 capacity
                               ; RAX bytes, RDX type
SYSTEM_CLIP_PUSH = 6           ; RSI bytes, RDX length, R10 type
SYSTEM_CLIP_SLICE = 58         ; like READ, but R8=byte offset and R10=maximum length
SYSTEM_CLIP_POP = 7
SYSTEM_CLIP_CLEAR = 8

CLIPBOARD_MAX_ITEMS = 1024
CLIPBOARD_MAX_BYTES = 4096     ; text and raw items
CLIPBOARD_MAX_IMAGE_BYTES = 8 * 1024 * 1024
CLIPBOARD_TEXT = 0
CLIPBOARD_IMAGE = 1
CLIPBOARD_RAW = 2
