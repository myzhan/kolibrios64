; Piton 0.3.1 by A. Bogomaz. Native startup and syscall adapters.
WINDOW_CLIENT_WIDTH = 256
WINDOW_CLIENT_HEIGHT = 272
DEMO_X = 280
DEMO_Y = 30
include '../common/rgb-demo.inc'

main:
        and     rsp,-16
        mov     edi,SYSTEM_WINDOW_CLOSE_EVENTS
        mov     esi,1
        mov     eax,SYS_SYSTEM
        syscall
        call    kol_main
kol_exit:
        xor     edi,edi
        jmp     quit

kol_set_title:
        mov     edx,esi
        mov     rsi,rdi
        mov     edi,SYSTEM_WINDOW_TITLE
        mov     eax,SYS_SYSTEM
        syscall
        ret

kol_system_time_get:
        mov     edi,SYSTEM_TIME
        mov     eax,SYS_SYSTEM
        syscall
        ret

wait_events:
        mov     eax,SYS_WAIT_EVENT
        syscall
        ret

read_scan:
        mov     eax,SYS_READ_KEY
        syscall
        mov     eax,edx
        ret

include 'core.inc'
