; Trans's Hunter, native K64 entry and pointer adapter.
use64
APP_BASE = 0x100400000
org APP_BASE
db 'K64APP01'
dd 24,entry-APP_BASE
dq 0
include '../common/window.inc'
include '../common/events.inc'
include '../common/system.inc'
app_data = 0x100600000
entry:
        cld
        and rsp,-16
        call hunter_main
        mov edi,eax
        mov eax,SYS_EXIT
        syscall
include '../common/native-calls.inc'
pointer_sample:
        mov edi,POLL_CLIENT
        mov eax,SYS_POLL
        syscall
        mov eax,eax
        shl rdx,32
        or rax,rdx
        ret
font:
sprites file 'sprites.dat'
include 'core.inc'
