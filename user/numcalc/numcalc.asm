; Native port of programs/develop/examples/numcalc/@numcalc.asm.
; Its scan 45h registration is process-scoped: do not write to the
; persistent desktop hotkey table when starting this resident utility.
use64
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24, start - APP_BASE
        dq 0

include '../common/window.inc'
include '../common/console.inc'
include '../common/events.inc'
include '../common/process.inc'
include '../common/shared-memory.inc'
include '../common/system.inc'
include '../common/screen.inc'

start:
        ; Claim a single instance. The exclusive name disappears on exit.
        mov     edi, PROCESS_NAMED_REGION_OPEN
        lea     rsi, [instance]
        mov     edx, PROCESS_NAMED_REGION_CREATE
        mov     r10d, 1
        mov     eax, SYS_PROCESS
        syscall
        test    rax, rax
        js      .exit
        mov     edi, SYSTEM_WINDOW_VISIBLE
        xor     esi, esi
        mov     eax, SYS_SYSTEM
        syscall
        test    rax, rax
        js      .exit
        mov     edi, PROCESS_HOTKEY_REGISTER
        mov     esi, 0x45
        xor     edx, edx
        mov     eax, SYS_PROCESS
        syscall
        test    rax, rax
        js      .exit
.event:
        mov     edi, EVENT_KEY
        mov     rsi, EVENT_FOREVER
        mov     eax, SYS_WAIT_EVENT
        syscall
        test    eax, eax
        js      .exit
        mov     eax, SYS_READ_KEY
        syscall
        cmp     eax, 2
        jne     .event
        cmp     edx, 0x45
        jne     .event
        mov     edi, PROCESS_SPAWN_CHECKED
        lea     rsi, [fileinfo]
        xor     edx, edx
        mov     eax, SYS_PROCESS
        syscall
        jmp     .event
.exit:
        xor     edi, edi
        mov     eax, SYS_EXIT
        syscall
        ud2

instance db '@numcalc',0
fileinfo db '/PROGRAMS/CALC.BIN',0
