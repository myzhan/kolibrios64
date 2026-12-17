; Native 15.8/9 and original event 5. The worker waits without focus.
use64
include '../../user/common/console.inc'
include '../../user/common/events.inc'
include '../../user/common/process.inc'
include '../../user/common/screen.inc'
include '../../user/common/system.inc'
include '../../user/common/window.inc'
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24,start-APP_BASE
        dq 0
virtual at 0x100600000
phase rd 1
pixels rd 256*128
end virtual

macro system_call op
        mov     edi,op
        mov     eax,SYS_SYSTEM
        syscall
end macro
macro redraw x,y,status
        mov     rsi,x
        mov     rdx,y
        system_call SYSTEM_BACKGROUND_REDRAW
        cmp     rax,status
        jne     fail
end macro
macro damage x,y,valid
        system_call SYSTEM_BACKGROUND_DAMAGE
        cmp     rax,x
        jne     fail
        cmp     rdx,y
        jne     fail
        cmp     r8,valid
        jne     fail
end macro
macro check_event ticks,result
        mov     edi,EVENT_BACKGROUND
        mov     esi,ticks
        mov     eax,SYS_WAIT_EVENT
        syscall
        cmp     rax,result
        jne     fail
end macro
macro await_phase expected
        local again
again:
        mov     edi,PROC_SLEEP
        mov     esi,1
        mov     eax,SYS_PROCESS
        syscall
        cmp     dword [phase],expected
        jne     again
end macro
start:
        cld
        mov     esi,256 or 128 shl 16
        mov     edx,200 or 160 shl 16
        xor     r10d,r10d
        system_call SYSTEM_WINDOW_PLACE
        test    rax,rax
        jnz     fail
        damage 0,0,0
        redraw 1024,767,-1
        redraw 0,768,-1
        redraw 3 shl 16 or 2,3,-1
        redraw 0,4 shl 16 or 1,-1
        redraw 1 shl 32,0,-1
        check_event 0,0
        damage 0,0,0
        redraw 0,0,0
        damage 0,0,1
        check_event 0,0
        redraw 0,0,0
        redraw 5 shl 16 or 17,12 shl 16 or 21,0
        check_event 0,EVENT_BACKGROUND
        check_event 0,0
        damage 17,21,1
        damage 0,0,0
        lea     rsi,[worker]
        xor     edx,edx
        xor     r10d,r10d
        xor     r8d,r8d
        mov     edi,PROCESS_THREAD_CREATE_IDENTIFIED
        mov     eax,SYS_PROCESS
        syscall
        test    rax,rax
        jle     fail
        await_phase 1
        redraw 33 shl 16 or 99,11 shl 16 or 37,0
        await_phase 2
        redraw 7 shl 16 or 51,19 shl 16 or 767,0
        damage 7 shl 16 or 99,11 shl 16 or 767,1
        check_event 0,0
        await_phase 3
        lea     rsi,[tile]
        mov     edx,2 or 2 shl 16
        mov     r10d,BACKGROUND_TILE
        system_call SYSTEM_BACKGROUND
        test    rax,rax
        jnz     fail
        check_event 0,EVENT_BACKGROUND
        damage 1023,767,1
        xor     esi,esi
        mov     edx,0x315172
        system_call SYSTEM_BACKGROUND_SET_PIXEL
        test    rax,rax
        jnz     fail
        damage 1023,767,1
        mov     eax,0x339944
        mov     rdi,pixels
        mov     ecx,256*128
        rep     stosd
        mov     rdi,pixels
        mov     esi,CLIENT_X
        mov     edx,CLIENT_Y
        mov     r10d,256
        mov     r8d,128
        mov     eax,SYS_BLIT
        syscall
        mov     edi,EVENT_KEY
        mov     rsi,EVENT_FOREVER
        mov     eax,SYS_WAIT_EVENT
        syscall
        xor     edi,edi
        jmp     exit
worker:
        damage 0,0,0
        mov     dword [phase],1
        check_event 300,EVENT_BACKGROUND
        check_event 0,0
        mov     dword [phase],2
        check_event 300,EVENT_BACKGROUND
        damage 7 shl 16 or 99,11 shl 16 or 767,1
        damage 0,0,0
        mov     dword [phase],3
        mov     edi,PROCESS_THREAD_EXIT
        mov     eax,SYS_PROCESS
        syscall
fail:
        mov     edi,1
exit:
        mov     eax,SYS_EXIT
        syscall
        ud2
tile dd 4 dup 0x315172
