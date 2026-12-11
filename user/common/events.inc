; RDI = mask, RSI = relative timeout in 100 Hz ticks (-1 waits indefinitely).
; RAX = available event bits, zero at timeout, or a negative error.
; On success RDX is the monotonic tick count. Waiting leaves input queued.
SYS_WAIT_EVENT = 15
EVENT_KEY = 1
EVENT_POINTER = 2
EVENT_AUX_POINTER = 4           ; opt in to right/middle press events
EVENT_SCROLL = 8                ; wheel input over this window client
EVENT_WINDOW_CLOSE = 16        ; consumed when returned, requires SYSTEM_WINDOW_CLOSE_EVENTS
EVENT_PCM_VOLUME = 32           ; PCM setting changed, including global volume shortcuts
EVENT_MESSAGE = 64              ; process mailbox contains a message until PROC_RECEIVE
EVENT_PIPE_READ = 128           ; RDX = owned read endpoint. Data or EOF is ready.
EVENT_CHILD_EXIT = 256          ; R10 = direct child PID. PROC_WAIT still reaps the exit status.
EVENT_HSCROLL = 512             ; horizontal wheel input over the window client
; For a watched endpoint or child, losing access after the wait begins
; also wakes the caller. The corresponding read or wait reports the error.
EVENT_MASK = EVENT_KEY or EVENT_POINTER
EVENT_FOREVER = -1
EVENT_TICKS_PER_SECOND = 100
