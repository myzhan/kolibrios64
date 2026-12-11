use64
include '../../user/common/console.inc'
include '../../user/common/events.inc'
include '../../user/common/process.inc'
include '../../user/common/screen.inc'
include '../../user/common/system.inc'
include '../../user/common/thread-info.inc'
include '../../user/common/window.inc'

APP_BASE = 0x100400000
WIDTH = 220
HEIGHT = 116
RED = 0x00b02820
BLUE = 0x001d58b2
GREEN = 0x00228c49
AMBER = 0x00a27616
SAMPLE_X = 895
SAMPLE_Y = 404
org APP_BASE
        db 'K64APP01'
        dd 24,start-APP_BASE
        dq 0

virtual at 0x100600000
result rb THREAD_INFO_SIZE
sample rd 1
pixels rd WIDTH*HEIGHT
end virtual

macro control operation,target,value
        mov     esi,operation
        mov     rdx,target
        mov     r10,value
        call    window_control
end macro

macro expect_color color
        mov     r15d,color
        call    wait_color
end macro

start:
        cmp     byte [rdi],'c'
        je      child
        mov     ebx,1
        mov     edx,700 or (318 shl 16)
        mov     ebp,RED
        call    open_window
        control WINDOW_GET_LAYER,0,0
        test    rax,rax
        jnz     fail
        test    rdx,rdx
        jnz     fail
        control WINDOW_SET_LAYER,0,2
        cmp     rax,-1
        jne     fail
        control WINDOW_SET_LAYER,0,-3
        cmp     rax,-1
        jne     fail
        control WINDOW_GET_LAYER,-1,0
        cmp     rax,-3
        jne     fail
        control WINDOW_ACTIVATE+1,0,0
        cmp     rax,-1
        jne     fail

        mov     ebx,2
        lea     rsi,[program]
        lea     rdx,[child_argument]
        mov     edi,PROCESS_SPAWN_CHECKED
        mov     eax,SYS_PROCESS
        syscall
        test    rax,rax
        jle     fail
        mov     r13,rax
        expect_color BLUE

        mov     ebx,3
        control WINDOW_SET_LAYER,r13,WINDOW_LAYER_BACK
        control WINDOW_GET_LAYER,r13,0
        cmp     rdx,WINDOW_LAYER_BACK
        jne     fail
        expect_color RED
        xor     esi,esi
        call    thread_info
        mov     r12d,dword [result+THREAD_INFO_ORDER]
        mov     rsi,r13
        call    thread_info
        cmp     r12d,dword [result+THREAD_INFO_ORDER]
        jae     fail

        mov     ebx,4
        control WINDOW_SET_LAYER,r13,WINDOW_LAYER_DESKTOP
        control WINDOW_SET_LAYER,0,WINDOW_LAYER_BACK
        expect_color RED
        control WINDOW_SET_LAYER,r13,WINDOW_LAYER_BACK
        control WINDOW_SET_LAYER,0,WINDOW_LAYER_DESKTOP
        expect_color BLUE

        mov     ebx,5
        control WINDOW_SET_LAYER,0,WINDOW_LAYER_TOP
        control WINDOW_SET_LAYER,r13,WINDOW_LAYER_TOP
        expect_color BLUE
        control WINDOW_ACTIVATE,0,0
        expect_color RED
        control WINDOW_SET_LAYER,0,WINDOW_LAYER_NORMAL
        expect_color BLUE

        mov     ebx,6
        control WINDOW_MINIMIZE,r13,0
        expect_color RED
        mov     rsi,r13
        call    thread_info
        cmp     dword [result+THREAD_INFO_WINDOW],THREAD_WINDOW_MINIMIZED
        jne     fail
        control WINDOW_RESTORE,r13,0
        expect_color BLUE

        mov     ebx,7
        mov     ebp,GREEN
        call    draw
        call    wait_key
        cmp     al,'r'
        jne     fail
        mov     ebp,AMBER
        call    draw
        call    wait_key
        cmp     al,'q'
        jne     fail
        xor     esi,esi
        call    thread_info
        cmp     dword [result+THREAD_INFO_WINDOW],THREAD_WINDOW_MAXIMIZED
        jne     fail
        expect_color BLUE
        mov     edi,SYSTEM_POINTER_WINDOW
        mov     eax,SYS_SYSTEM
        syscall
        cmp     rdx,r13
        jne     fail
        mov     rsi,r13
        mov     edi,SYSTEM_TERMINATE
        mov     eax,SYS_SYSTEM
        syscall
        test    rax,rax
        jnz     fail
        xor     ebx,ebx
fail:
        mov     edi,ebx
        xor     eax,eax
        syscall
        ud2

child:
        mov     ebx,8
        mov     edx,780 or (336 shl 16)
        mov     ebp,BLUE
        call    open_window
.wait:
        mov     edi,PROC_SLEEP
        mov     esi,100
        mov     eax,SYS_PROCESS
        syscall
        jmp     .wait

open_window:
        mov     esi,WIDTH or (HEIGHT shl 16)
        xor     r10d,r10d
        mov     edi,SYSTEM_WINDOW_PLACE
        mov     eax,SYS_SYSTEM
        syscall
        test    rax,rax
        jnz     fail
draw:
        mov     eax,ebp
        lea     rdi,[pixels]
        mov     ecx,WIDTH*HEIGHT
        cld
        rep stosd
        lea     rdi,[pixels]
        mov     esi,CLIENT_X
        mov     edx,CLIENT_Y
        mov     r10d,WIDTH
        mov     r8d,HEIGHT
        mov     eax,SYS_BLIT
        syscall
        test    rax,rax
        js      fail
        ret

window_control:
        mov     edi,SYSTEM_WINDOW_CONTROL
        mov     eax,SYS_SYSTEM
        syscall
        cmp     ebx,1                  ; validation path checks its own errno
        je      .out
        test    rax,rax
        jnz     fail
.out:
        ret

thread_info:
        mov     rdx,-1
        lea     r10,[result]
        mov     edi,SYSTEM_THREAD_INFO
        mov     eax,SYS_SYSTEM
        syscall
        test    rax,rax
        jnz     fail
        ret

wait_key:
        mov     edi,EVENT_KEY
        mov     esi,2000
        mov     eax,SYS_WAIT_EVENT
        syscall
        test    eax,EVENT_KEY
        jz      fail
        mov     eax,SYS_READ_KEY
        syscall
        test    al,al                 ; releases and focus-change notifications
        jz      wait_key
        ret

wait_color:
        mov     r14d,150
.poll:
        mov     esi,1
        mov     edi,PROC_SLEEP
        mov     eax,SYS_PROCESS
        syscall
        lea     rsi,[sample]
        mov     edx,SAMPLE_X or (SAMPLE_Y shl 16)
        mov     r10d,1 or (1 shl 16)
        mov     edi,SYSTEM_SCREEN_READ
        mov     eax,SYS_SYSTEM
        syscall
        cmp     rax,4
        jne     fail
        mov     eax,[sample]
        and     eax,0xffffff
        cmp     eax,r15d
        je      .out
        dec     r14d
        jnz     .poll
        jmp     fail
.out:
        ret

program db '/PROGRAMS/WPROBE.BIN',0
child_argument db 'c',0
