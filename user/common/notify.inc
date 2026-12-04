; SYS_SYSTEM notification API. A positive 64-bit handle identifies a notice.
SYSTEM_NOTICE_POST = 76       ; RSI = request, returns handle
SYSTEM_NOTICE_UPDATE = 77     ; RSI = request, RDX = handle, returns same handle
SYSTEM_NOTICE_CLOSE = 78      ; RSI = handle
NOTICE_PIN = 1                ; no automatic timeout
NOTICE_NO_CLICK = 2           ; ignore click dismissal
NOTICE_TITLE = 4              ; highlight first line
NOTICE_PROGRESS = 8           ; show bar, maximum must be positive
NOTICE_FLAGS_ALL = 15
NOTICE_REQ_LENGTH = 0         ; u32, 1..256 bytes
NOTICE_REQ_ICON = 4           ; u32, 0..11
NOTICE_REQ_FLAGS = 8          ; u32, NOTICE_* flags
NOTICE_REQ_CURRENT = 12       ; u32, at most maximum
NOTICE_REQ_MAXIMUM = 16       ; u32
NOTICE_REQ_TEXT = 20          ; length bytes of CP866, LF separates lines
NOTICE_TEXT_MAX = 256
NOTICE_LINE_MAX = 120
NOTICE_LINES_MAX = 8
