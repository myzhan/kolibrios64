; Restart the desktop-owned taskbar from its text configuration.
use64
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24,start-APP_BASE
        dq 0
include '../common/screen.inc'
include '../common/taskbar-config.inc'
start:
        mov     edi,SYSTEM_WINDOW_VISIBLE
        xor     esi,esi
        mov     eax,13
        syscall
        mov     edi,SYSTEM_TASKBAR
        mov     esi,TASKBAR_RELOAD_INI
        mov     eax,13
        syscall
        xor     edi,edi
        test    rax,rax
        sets    dil
        xor     eax,eax
        syscall
        ud2
