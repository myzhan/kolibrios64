; Native console channels and process operations.
SYS_PROCESS = 10
PROC_SPAWN = 0
PROC_SLEEP = 4
PROC_WAIT = 5
PROC_SPAWN_CONSOLE = 10
PROC_WAIT_BLOCK = 11
PROC_SPAWN_FOREGROUND = 30    ; RSI program, RDX arguments, RAX child PID

SYS_CONSOLE = 14
CONSOLE_READ = 0
CONSOLE_WRITE = 1
CONSOLE_INFO = 2              ; ATTACHED returns frontend PID in RDX
; Byte streams and keyboard events consume the same ordered input queue.
CONSOLE_READ_KEY = 3          ; child receives scan:byte, R10 = NONBLOCK or 0
CONSOLE_WRITE_KEY = 4         ; frontend supplies scan:byte in SI
CONSOLE_REPORT = 5            ; frontend publishes state in RSI, returns key mode
CONSOLE_STATE = 6             ; child reads state after pending output is rendered
CONSOLE_KEY_MODE = 7          ; child opts in to extended keyboard events in RSI
CONSOLE_PENDING = 8           ; input count, no side effects
; Child-only byte stream. Read up to the next Ctrl+D, leaving it in
; the queue until a separate read consumes it and returns 0. Subsequent
; bytes and scan codes remain available to a foreground child.
CONSOLE_READ_TEXT = 9
CONSOLE_NONBLOCK = 1
CONSOLE_ATTACHED = 1
CONSOLE_OWNER = 2
CONSOLE_EOF = 3
CONSOLE_BUSY = -12
CONSOLE_CAPACITY = 1024
CONSOLE_TEXT_COLUMNS = 74
