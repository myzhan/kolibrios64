; Native ktcc/libc.obj/samples/clayer/rasterworks.c.
use64
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24,start-APP_BASE
        dq 0
include '../inputbox/native.inc'
include '../common/events.inc'
include '../common/screen.inc'
include '../common/console.inc'

title db 'Rasterworks Example'
.end:
start:
        cld
        and     rsp,-16
        call    demo_main
        test    rax,rax
        jz      fail
        mov     r12,rax
        set_native_caption title
        mov     edi,SYSTEM_WINDOW_CLOSE_EVENTS
        mov     esi,1
        mov     eax,SYS_SYSTEM
        syscall
        mov     edi,SYSTEM_WINDOW_PLACE
        mov     esi,800 or (300 shl 16)
        mov     edx,50 or (50 shl 16)
        xor     r10d,r10d
        mov     eax,SYS_SYSTEM
        syscall
        test    rax,rax
        js      fail
redraw:
        mov     edi,SYSTEM_DRAW_RECT
        mov     esi,800
        mov     edx,300
        mov     r10d,0x999999
        mov     eax,SYS_SYSTEM
        syscall
        mov     edi,SYSTEM_PUT_IMAGE
        lea     rsi,[r12+8]
        mov     edx,768*65536+256
        mov     r10d,10*65536+10
        mov     r9d,24
        mov     eax,SYS_SYSTEM
        syscall
        test    rax,rax
        js      fail
wait_input:
        mov     edi,EVENT_REDRAW or EVENT_KEY or EVENT_WINDOW_CLOSE
        mov     rsi,EVENT_FOREVER
        mov     eax,SYS_WAIT_EVENT
        syscall
        test    eax,EVENT_WINDOW_CLOSE
        jnz     quit
        test    eax,EVENT_REDRAW
        jnz     redraw
        mov     eax,SYS_READ_KEY
        syscall
        cmp     edx,1
        jne     wait_input
quit:
        xor     edi,edi
        jmp     exit
fail:
        mov     edi,1
exit:
        mov     eax,SYS_EXIT
        syscall
demo_bss = 0x100600000
include 'rasterworks.inc'
