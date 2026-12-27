; SYS_SYSTEM, RDI=SYSTEM_INPUT_SESSION. One foreground task can start
; a session after local opt-in. Local Esc or owner exit revokes it.
; RSI operation. RAX=0 or negative error. All arguments below use dwords.
SYSTEM_INPUT_SESSION = 139
INPUT_SESSION_CLOSE   = 0
INPUT_SESSION_OPEN    = 1
INPUT_SESSION_MOVE    = 2       ; EDX x, R10D y in logical desktop pixels
INPUT_SESSION_BUTTONS = 3       ; EDX absolute mask, L/R/M/back/forward
INPUT_SESSION_KEY     = 4       ; EDX Set 1, bit 8 E0, bit 7 break
INPUT_SESSION_WHEEL   = 5       ; EDX up, R10D right (-127..127)
INPUT_SESSION_QUERY   = 6       ; zero only for current owner
INPUT_SESSION_RESET   = 7       ; release keys and buttons, retain session
; Original 18.19.4/5. No OPEN is needed. A foreground caller can move
; once, or hold a synthetic button mask until release, Escape or exit.
; An implicit hold never grants access to keyboard or wheel operations.
INPUT_SESSION_POSITION = 8      ; EDX x, R10D y
INPUT_SESSION_SIMULATE = 9      ; EDX L/R/M/back/forward
