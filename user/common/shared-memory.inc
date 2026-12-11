; Native SYS_PROCESS operations for a zero-initialized shared data page.
PROCESS_SHARED_OPEN = 14        ; RSI = nonzero u64 key, RDX = flags, RAX = VA
PROCESS_SHARED_CLOSE = 15       ; RSI = VA returned by OPEN, RAX = status
PROCESS_SHARED_CREATE = 1       ; create the page if this key is absent
PROCESS_SHARED_PAGE_BYTES = 4096
; OPEN on the same key is idempotent per process. On final close or exit
; the page and key disappear. Keys identify public, writable data pages.

; Sized shared regions have an independent key space. Create is exclusive.
; OPEN takes RSI=key, RDX=flags, R10=size (required for creation, zero to
; query an existing size). It returns RAX=base and RDX=exact size.
PROCESS_REGION_OPEN = 27
PROCESS_REGION_CLOSE = 28       ; RSI = returned base, RAX = status
PROCESS_REGION_CREATE = 1
PROCESS_REGION_WRITE = 2        ; required on create, creator only otherwise
PROCESS_REGION_MAX_BYTES = 1048576
