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
; The kernel chooses the returned address. The same object has the
; same address in every process, independent of the physical pool.
PROCESS_REGION_MAX_BYTES = 1 shl 30

; Native named regions (original 68.22/23), distinct from integer keys.
; RSI = case-sensitive NUL-terminated name (1..31 bytes), RDX = flags,
; R10 = bytes when creating. RAX = base, RDX = actual size, or RAX < 0.
; OPEN_ALWAYS creates only if absent. CREATE is exclusive. The creator
; always has write access. WRITE on creation permits other processes
; to request WRITE. Reopening is idempotent per process. Close a read-only
; mapping before requesting write access. CLOSE takes the name in RSI.
PROCESS_NAMED_REGION_OPEN = 41
PROCESS_NAMED_REGION_CLOSE = 42
PROCESS_NAMED_REGION_NAME_BYTES = 32
PROCESS_NAMED_REGION_WRITE = 1
PROCESS_NAMED_REGION_OPEN_ALWAYS = 4
PROCESS_NAMED_REGION_CREATE = 8

; Counted thread references (original 68.22/23 lifetime). Same names,
; permissions and arguments as 41/42, with one process-wide address per
; region. RAX = address, RDX = 0 on creation or existing size in bytes.
; Each successful OPEN requires a matching CLOSE by that thread. Thread
; termination drops all its references. Process-scoped opens are separate.
; A read-only view must still close before the process requests a writer.
PROCESS_THREAD_REGION_OPEN = 67
PROCESS_THREAD_REGION_CLOSE = 68

; Publish an optional, unique name for an existing integer region. Only
; its creator holding a mapping may do this, once. RSI = key, RDX = name,
; R10 = 0. Returns zero on success. Both lookups identify the same object
; and the same idempotent process open. Thread references remain counted.
; Publishing grants read-only access to peers, including OPEN_ALWAYS.
PROCESS_REGION_PUBLISH = 93
