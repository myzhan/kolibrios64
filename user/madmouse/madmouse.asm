; Native resident port of Mad Mouse by Sourcerer, popovpa and Mario79.
use64
include '../common/system.inc'
include '../common/window.inc'
include '../common/events.inc'
include '../common/notify.inc'
include '../common/screen.inc'
include '../common/pointer-config.inc'

org 0x100400000
image:
        db 'K64APP01'
        dd 24,start-image
        dq 0

start:
        mov     edi,SYSTEM_MAD_MOUSE
        mov     eax,SYS_SYSTEM
        syscall
        test    rax,rax
        jnz     .exit
        xor     esi,esi
        mov     edi,SYSTEM_WINDOW_VISIBLE
        mov     eax,SYS_SYSTEM
        syscall
        lea     rsi,[notice]
        mov     edi,SYSTEM_NOTICE_POST
        mov     eax,SYS_SYSTEM
        syscall
.wait:
        xor     edi,edi
        mov     rsi,EVENT_FOREVER
        mov     eax,SYS_WAIT_EVENT
        syscall
        jmp     .wait
.exit:
        xor     edi,edi
        mov     eax,SYS_EXIT
        syscall
        ud2

notice:
        dd .end-.text,0,NOTICE_TITLE,0,0
.text:  db 'Mad Mouse',10,'The pointer jumps at screen edges.',10
        db 'End Mad Mouse in System Monitor to stop.'
.end:
