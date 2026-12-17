; Commands use SYS_PROCESS SEND (6). RECEIVE (7) returns the broker PID
; in RDX. Broadcast data starts with the original sender's u64 PID.
KOBRA_REGISTER = 'R'
KOBRA_JOIN = 'J'                ; J name NUL
KOBRA_UNJOIN = 'U'              ; U name NUL
KOBRA_SEND = 'S'                ; S name NUL binary_payload
KOBRA_GET_LIST = 'G'            ; reply "kobra_list", NUL
KOBRA_MAX_PAYLOAD = 120
; PROCESS_REGION_OPEN without flags. Copy only while the sequence is even
; and unchanged. Slot zero is the broker. Group zero is "main".
KOBRA_KEY = 'kobra_li'
KOBRA_SIZE = 4096
KOBRA_SEQUENCE = 0              ; u64
KOBRA_PIDS = 8                  ; 11 u64
KOBRA_GROUPS = 96               ; 30 entries of 132 bytes
KOBRA_GROUP_BYTES = 132
KOBRA_GROUP_MASK = 0            ; u32, one bit per PID slot
KOBRA_GROUP_NAME = 4            ; 128 bytes including NUL

; Thread clients send to the broker TID via PROCESS_THREAD_SEND.
; This directory also includes process clients in slots 0..10. Thread
; memberships occupy bits 11..54. Both mappings are read-only for clients.
KOBRA_THREAD_KEY = 'kobra_t2'
KOBRA_THREAD_BYTES = 8192
KOBRA_BROKER_TID = 8            ; u64, after sequence
KOBRA_ENDPOINTS = 16            ; 11 PIDs followed by 44 TIDs
KOBRA_ALL_GROUPS = 456          ; 30 entries of 136 bytes
KOBRA_ALL_GROUP_BYTES = 136
KOBRA_ALL_GROUP_MASK = 0        ; u64
KOBRA_ALL_GROUP_NAME = 8
