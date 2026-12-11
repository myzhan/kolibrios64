use64
include '../../user/common/console.inc'
include '../../user/common/debuglog.inc'
include '../../user/common/system.inc'

APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24, start - APP_BASE
        dq 0

start:
        lea     rsi, [first]
        mov     edx, second - first
        call    write_log
        mov     edi, PROC_SLEEP
        mov     esi, 100
        mov     eax, SYS_PROCESS
        syscall
        lea     rsi, [second]
        mov     edx, done - second
        call    write_log
        xor     edi, edi
        xor     eax, eax
        syscall
        ud2

write_log:
        mov     edi, SYSTEM_DEBUG_WRITE
        mov     eax, SYS_SYSTEM
        syscall
        ret

first  db 'W: split '
second db 'warning', 10, 'S: ready', 10
done:
