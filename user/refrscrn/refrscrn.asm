; Native counterpart to the KolibriOS Refresh Screen utility.
use64
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24, start - APP_BASE
        dq 0

include '../common/screen.inc'
include '../common/system.inc'

start:
        mov     edi, SYSTEM_WINDOW_VISIBLE
        xor     esi, esi
        mov     eax, SYS_SYSTEM
        syscall
        mov     edi, SYSTEM_REFRESH_SCREEN
        mov     eax, SYS_SYSTEM
        syscall
        xor     edi, edi
        xor     eax, eax
        syscall
