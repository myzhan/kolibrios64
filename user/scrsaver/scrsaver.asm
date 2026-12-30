; Original /SYS/@SS startup entry. The desktop owns the idle deadline
; and input sequence, so repeated launches reset the same timer.
use64
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24,start-APP_BASE
        dq 0
include '../common/system.inc'
include '../common/screen.inc'
start:
        mov     edi,SYSTEM_WINDOW_VISIBLE
        xor     esi,esi
        mov     eax,SYS_SYSTEM
        syscall
        mov     edi,SYSTEM_RELOAD_SAVER
        mov     eax,SYS_SYSTEM
        syscall
        xor     edi,edi
        ; A missing SYSTEM.INI means there is no configured saver.
        cmp     rax,-3
        je      .exit
        test    rax,rax
        setnz   dil
.exit:
        xor     eax,eax
        syscall
