; System call 13, operation 88.
; RSI = PID (0 for caller), RDX = thread index (-1 for caller or target's
; main thread), R10 = writable THREAD_INFO_SIZE-byte result. RAX = status.
; RSI may also be a live TID with RDX = -1. On success RDX returns
; the lifetime TID, while THREAD_INFO_ID remains the per-process slot.
SYSTEM_THREAD_INFO = 88
THREAD_INFO_PID = 0
THREAD_INFO_CYCLES = 8
THREAD_INFO_PRIVATE_KIB = 16
THREAD_INFO_CODE = 24
THREAD_INFO_NAME = 32
THREAD_INFO_ID = 64
THREAD_INFO_STATE = 68
THREAD_INFO_WINDOW = 72
THREAD_INFO_ORDER = 76         ; layer then stack order (0 = top, -1 = absent)
THREAD_INFO_EVENTS = 80
THREAD_INFO_X = 84
THREAD_INFO_Y = 88
THREAD_INFO_W = 92
THREAD_INFO_H = 96
THREAD_INFO_CLIENT_X = 100
THREAD_INFO_CLIENT_Y = 104
THREAD_INFO_CLIENT_W = 108
THREAD_INFO_CLIENT_H = 112
THREAD_INFO_PRIORITY = 116     ; u32, same value as PROCESS_THREAD_GET_PRIORITY
THREAD_INFO_SIZE = 120

THREAD_STATE_READY = 0
THREAD_STATE_RUNNING = 1
THREAD_STATE_SLEEP = 2
THREAD_STATE_LINK = 3
THREAD_STATE_EVENT = 4
THREAD_STATE_FUTEX = 5
THREAD_STATE_PIPE = 6
THREAD_STATE_CLOSING = 7
THREAD_STATE_SUSPENDED = 8

THREAD_WINDOW_NORMAL = 0
THREAD_WINDOW_MAXIMIZED = 1
THREAD_WINDOW_MINIMIZED = 2
THREAD_WINDOW_NONE = 3
THREAD_WINDOW_SHADED = 4

; SYS_PROCESS (10), global application thread slots (original 9, 18.21,
; 51.2). One-based slots may be reused. Use the lifetime TID for actions.
; SLOT accepts RSI = TID, PID (main thread), or -1 for the caller.
; Returns the global slot, or zero for an unknown identifier.
PROCESS_THREAD_SLOT = 69
; SLOT_INFO accepts RSI = slot or -1 for the caller, R10 = writable
; THREAD_INFO_SIZE-byte buffer. Returns RAX = highest occupied slot,
; RDX = lifetime TID. Empty slots have RDX = 0 and state FREE, other
; fields zero. Invalid slot or buffer returns negative status.
PROCESS_SLOT_INFO = 70
THREAD_STATE_FREE = 9
