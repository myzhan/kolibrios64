; RDI = mask, RSI = relative timeout in 100 Hz ticks (-1 waits indefinitely).
; RAX = available event bits, zero at timeout, or a negative error.
; On success RDX is the monotonic tick count. Waiting leaves input queued.
SYS_WAIT_EVENT = 15
EVENT_KEY = 1
EVENT_POINTER = 2
EVENT_AUX_POINTER = 4           ; opt in to right/middle press events
EVENT_SCROLL = 8                ; wheel input over this window client
; Coalesced per window. Losing keyboard ownership or entering a system
; menu sets FOCUS_LOST even if focus returns before the next wait.
; POINTER_MOVE is ready in the foreground when the desktop pointer differs
; from its last reported position (initially 0,0). SYS_POLL reads the
; latest client position. Neither event consumes clicks or key releases.
EVENT_FOCUS_LOST = 1 shl 25
EVENT_POINTER_MOVE = 1 shl 26
EVENT_WINDOW_CLOSE = 16        ; consumed when returned, requires SYSTEM_WINDOW_CLOSE_EVENTS
EVENT_PCM_VOLUME = 32           ; PCM setting changed, including global volume shortcuts
EVENT_MESSAGE = 64              ; process mailbox contains a message until PROC_RECEIVE
EVENT_PIPE_READ = 128           ; RDX = owned reader or socket-pair endpoint. Data or EOF is ready.
EVENT_PIPE_WRITE = 16777216     ; RDX = writer or pair. Space for >=1 byte or peer closed.
; Combine READ and WRITE on one duplex endpoint. A ready writer may
; still need to wait for enough space for a larger atomic pipe write.
EVENT_CHILD_EXIT = 256          ; R10 = direct child PID. PROC_WAIT still reaps the exit status.
; Socket events are level-triggered. Zero watches the process default.
EVENT_DGRAM_READ = 1048576      ; R8 UDP handle, datagram or pending error
EVENT_STREAM_READ = 2097152     ; R9 TCP handle, data, FIN, failure or accept
EVENT_STREAM_WRITE = 4194304    ; R9 TCP stream, connected with space or failure
EVENT_PPPOE = 8388608          ; discovery or session control information
EVENT_BACKGROUND = 524288       ; original event 5, see SYSTEM_BACKGROUND_DAMAGE
EVENT_SERIAL_RX = 262144        ; any process-owned COM port has unread bytes, until read or purged
EVENT_SIGNAL = 131072          ; thread has pending 24-byte signals
EVENT_IPC = 65536              ; thread IPC receive area has queued data
EVENT_EXT_BUTTONS = 32768       ; unread client transitions for mouse buttons 4..32
EVENT_CLIPBOARD = 16384         ; history changed since this thread last received the event
EVENT_THREAD_MESSAGE = 8192     ; current thread mailbox has data
EVENT_HSCROLL = 512             ; horizontal wheel input over the window client
EVENT_WINDOW_RESIZE = 4096     ; client target differs from the current backing
EVENT_REDRAW = 2048             ; coalesced window or screen refresh, independent of focus
EVENT_KEY_LOCKS = 1024          ; keyboard lock state changed, independent of focus
; For a watched endpoint or child, losing access after the wait begins
; also wakes the caller. The corresponding read or wait reports the error.
EVENT_MASK = EVENT_KEY or EVENT_POINTER
EVENT_FOREVER = -1
EVENT_TICKS_PER_SECOND = 100
