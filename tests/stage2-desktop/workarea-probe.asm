; 48.5/6. Exercise normal, maximized, and shaped geometry in one session.
use64
include '../../user/common/events.inc'
include '../../user/common/screen.inc'
include '../../user/common/system.inc'
include '../../user/common/window.inc'
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24,start-APP_BASE
        dq 0
pixels = 0x100600000

macro system_call op
        mov     edi,op
        mov     eax,SYS_SYSTEM
        syscall
end macro
macro set_area x,y,status
        mov     esi,x
        mov     edx,y
        system_call SYSTEM_SET_WORKAREA
        cmp     rax,status
        jne     fail
end macro
macro check_pair op,x,y
        system_call op
        cmp     eax,x
        jne     fail
        cmp     edx,y
        jne     fail
end macro
macro check_owner x,y,owned
        mov     esi,x
        mov     edx,y
        system_call SYSTEM_SCREEN_OWNER
        test    rax,rax
        if owned
        jz      fail
        else
        jnz     fail
        end if
end macro
start:
        cld
        mov     esi,256 or 128 shl 16
        mov     edx,200 or 160 shl 16
        xor     r10d,r10d
        system_call SYSTEM_WINDOW_PLACE
        test    rax,rax
        jnz     fail
        set_area 0xfff07fff,0xfff07fff,0
        check_pair SYSTEM_SCREEN_WORKAREA,1023,739
        set_area 80 shl 16 or 879,64 shl 16 or 487,0
        set_area 200 shl 16 or 299,0,-1
        set_area 0x7fff,800 shl 16 or 900,-1
        set_area 3 shl 16 or 2,1 shl 16 or 1,0
        check_pair SYSTEM_SCREEN_WORKAREA,80 shl 16 or 879,64 shl 16 or 487
        check_pair SYSTEM_WINDOW_GEOMETRY,200 or 184 shl 16,256 or 128 shl 16
        mov     eax,0x223344
        call    paint
        call    wait_key
        check_pair SYSTEM_WINDOW_GEOMETRY,80 or 88 shl 16,800 or 400 shl 16
        check_owner 80,64,1
        check_owner 879,487,1
        check_owner 79,64,0
        check_owner 880,487,0
        check_owner 80,63,0
        check_owner 879,488,0
        set_area 180 shl 16 or 779,0,0
        check_pair SYSTEM_SCREEN_WORKAREA,180 shl 16 or 779,64 shl 16 or 487
        check_pair SYSTEM_WINDOW_GEOMETRY,180 or 138 shl 16,600 or 300 shl 16
        lea     rsi,[mask]
        mov     edx,3
        system_call SYSTEM_WINDOW_SHAPE
        test    rax,rax
        jnz     fail
        check_owner 479,200,1
        check_owner 480,200,0
        mov     eax,0x116633
        call    paint
        call    wait_key
        xor     esi,esi
        system_call SYSTEM_WINDOW_SHAPE
        set_area 0,0x7fff,0
        check_pair SYSTEM_SCREEN_WORKAREA,180 shl 16 or 779,739
        set_area 0x7fff,0x7fff,0
        check_pair SYSTEM_SCREEN_WORKAREA,1023,739
        check_pair SYSTEM_WINDOW_GEOMETRY,126 shl 16,1024 or 512 shl 16
        mov     eax,0x662244
        call    paint
        call    wait_key
        xor     edi,edi
        jmp     exit
paint:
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
        ret
wait_key:
        mov     edi,EVENT_KEY
        mov     rsi,EVENT_FOREVER
        mov     eax,SYS_WAIT_EVENT
        syscall
        mov     eax,SYS_READ_KEY
        syscall
        cmp     al,'n'
        jne     wait_key
        ret
fail:
        mov     edi,1
exit:
        mov     eax,SYS_EXIT
        syscall
        ud2
mask:
repeat 19
        db 16 dup 1,16 dup 0
end repeat
