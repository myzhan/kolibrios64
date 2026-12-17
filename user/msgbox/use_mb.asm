include '../common/console.inc'
use64
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24,start-APP_BASE
        dq 0
start:
        cld
        and rsp,-16
        call Main
        mov edi,eax
        mov eax,SYS_EXIT
        syscall
        ud2
include '../inputbox/native.inc'
include '../inputbox/thread-entry.inc'
include 'client.inc'
