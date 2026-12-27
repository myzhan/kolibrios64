; Native SYS_PROCESS (10) operations. Handles are opaque and process-owned.
PROCESS_PIPE_CREATE = 18        ; RAX = read handle, RDX = write handle
PROCESS_PIPE_READ = 19          ; RSI handle, RDX destination, R10 count, R8 flags
PROCESS_PIPE_WRITE = 20         ; RSI handle, RDX source, R10 count, R8 flags
PROCESS_PIPE_CLOSE = 21         ; RSI handle
PROCESS_PIPE_TRANSFER = 22      ; RSI handle, RDX direct child PID, moves ownership

; Original 75.10 AF_LOCAL/SOCK_STREAM. Both RAX and RDX can read and
; write. Use PIPE_READ, PIPE_WRITE, PIPE_CLOSE and PIPE_TRANSFER above.
; Each direction has its own stream. A write can return a short count
; whenever only part fits. The ordinary one-way pipe atomicity rule below
; does not apply. PEEK takes RSI handle and returns the unread byte count,
; AGAIN on an empty live stream or zero at EOF.
PROCESS_SOCKET_PAIR = 83
PROCESS_SOCKET_PEEK = 84
; RSI endpoint, RAX access bits (1 read, 2 write, 3 duplex) or -3
; for a closed, foreign or unknown endpoint. No data is consumed.
PROCESS_PIPE_MODE = 89
PROCESS_SOCKET_BYTES = 4096 * 32

PROCESS_PIPE_NONBLOCK = 1
PROCESS_PIPE_BYTES = 4096
PROCESS_PIPE_AGAIN = -12
PROCESS_PIPE_BROKEN = -18

; Read returns a byte count, or zero after the writer is gone and all
; buffered bytes are read. Writes up to PROCESS_PIPE_BYTES are atomic.
; Larger writes may return a partial count. A missing reader yields
; PROCESS_PIPE_BROKEN. By default, an operation waiting for data or
; space sleeps. NONBLOCK returns PROCESS_PIPE_AGAIN in the same case.
