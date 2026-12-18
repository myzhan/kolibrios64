; Native process-private futex operations on a writable, aligned 32-bit word.
PROCESS_FUTEX_WAIT = 12         ; sys 10: RSI word, RDX expected u32, R10 timeout ticks
PROCESS_FUTEX_WAKE = 13         ; sys 10: RSI word, RDX maximum u32, RAX woken count
PROCESS_FUTEX_FOREVER = -1
PROCESS_FUTEX_CHANGED = -12     ; word differs, so the caller may retry
PROCESS_FUTEX_TIMED_OUT = -17   ; deadline elapsed, including a zero timeout
; WAIT returns zero after an explicit wake or -11 if the word was unmapped.
; The caller updates the word before waking and always rechecks its condition.

; Same arguments and results for a word on a mapped shared-memory page.
PROCESS_SHARED_FUTEX_WAIT = 16
PROCESS_SHARED_FUTEX_WAKE = 17
; The process-private operations still address only the caller's threads.

; Per-process futex objects (original 77.0..3) have distinct FIFO queues
; even if they use the same word. The operations below use syscall 10.
; CREATE takes RSI = writable aligned dword address, returns a positive
; handle or zero. Unmapping the page invalidates all handles bound to it.
PROCESS_FUTEX_CREATE = 63
PROCESS_FUTEX_DESTROY = 64      ; RSI handle, -1 if invalid or waiters remain
; RSI handle, EDX expected u32, R10 timeout in 10ms ticks (zero = forever).
; Returns 0 on change after wake, -1 timeout, -2 initial mismatch,
; -3 bad handle, -11 revoked mapping.
PROCESS_FUTEX_WAIT_HANDLE = 65
PROCESS_FUTEX_WAKE_HANDLE = 66  ; RSI handle, EDX maximum, RAX woken count
; Objects occupy demand-allocated pages, independent of the thread count.
PROCESS_FUTEX_OBJECT_LIMIT = 1024
