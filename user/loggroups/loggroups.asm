; Native programs/develop/examples/loggroups. Keep the stock group
; definitions and message calls so both filters are exercised.
use64
org 0x100400000
        db 'K64APP01'
        dd 24,start-0x100400000
        dq 0
include '../common/system.inc'
include '../common/debuglog.inc'
include '../common/debug-fdo.inc'

__DEBUG__ = 1
__DEBUG_LEVEL__ = 2

LOG_FLOW equ 1
LOG_CALC equ 3
LOG_SEND equ

start:
        DEBUGFG 1, LOG_FLOW, '1 flow\n'
        DEBUGFG 2, LOG_FLOW, '2 flow\n'
        DEBUGFG 3, LOG_FLOW, '3 flow\n'

        DEBUGFG 1, LOG_CALC, '1 calc\n'
        DEBUGFG 2, LOG_CALC, '2 calc\n'
        DEBUGFG 3, LOG_CALC, '3 calc\n'

        DEBUGFG 1, LOG_SEND, '1 send\n'
        DEBUGFG 2, LOG_SEND, '2 send\n'
        DEBUGFG 3, LOG_SEND, '3 send\n'

        DEBUGF 1, '1 blah\n'
        DEBUGF 2, '2 blah\n'
        DEBUGF 3, '3 blah\n'

        xor     edi,edi
        xor     eax,eax
        syscall
        ud2

include_debug_strings
