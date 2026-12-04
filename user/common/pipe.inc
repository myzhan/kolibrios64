; Native SYS_PROCESS (10) operations. Handles are opaque and process-owned.
PROCESS_PIPE_CREATE = 18        ; RAX = read handle, RDX = write handle
PROCESS_PIPE_READ = 19          ; RSI handle, RDX destination, R10 count, R8 flags
PROCESS_PIPE_WRITE = 20         ; RSI handle, RDX source, R10 count, R8 flags
PROCESS_PIPE_CLOSE = 21         ; RSI handle
PROCESS_PIPE_TRANSFER = 22      ; RSI handle, RDX direct child PID, moves ownership

PROCESS_PIPE_NONBLOCK = 1
PROCESS_PIPE_BYTES = 4096
PROCESS_PIPE_AGAIN = -12
PROCESS_PIPE_BROKEN = -18

; Read returns a byte count, or zero after the writer is gone and all
; buffered bytes are read. Writes up to PROCESS_PIPE_BYTES are atomic.
; Larger writes may return a partial count. A missing reader yields
; PROCESS_PIPE_BROKEN. By default, an operation waiting for data or
; space sleeps. NONBLOCK returns PROCESS_PIPE_AGAIN in the same case.
