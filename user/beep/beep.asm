; Native counterpart to the original headless Beep diagnosis utility.
use64
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24,start-APP_BASE
        dq 0

include '../common/console.inc'
include '../common/screen.inc'
include '../common/system.inc'

start:
        mov     edi,SYSTEM_WINDOW_VISIBLE
        xor     esi,esi
        mov     eax,SYS_SYSTEM
        syscall
.pulse:
        mov     edi,SYSTEM_SPEAKER_NOTE
        mov     esi,0x37                 ; original note code
        mov     edx,15                   ; 0x90 - 0x81, in 10 ms ticks
        mov     eax,SYS_SYSTEM
        syscall
        mov     edi,PROC_SLEEP
        mov     esi,150                  ; original 1.5 s pulse period
        mov     eax,SYS_PROCESS
        syscall
        jmp     .pulse
