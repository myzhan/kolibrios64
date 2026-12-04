; Native SYS_PROCESS operations for a zero-initialized shared data page.
PROCESS_SHARED_OPEN = 14        ; RSI = nonzero u64 key, RDX = flags, RAX = VA
PROCESS_SHARED_CLOSE = 15       ; RSI = VA returned by OPEN, RAX = status
PROCESS_SHARED_CREATE = 1       ; create the page if this key is absent
PROCESS_SHARED_PAGE_BYTES = 4096
; OPEN on the same key is idempotent per process. On final close or exit
; the page and key disappear. Keys identify public, writable data pages.
