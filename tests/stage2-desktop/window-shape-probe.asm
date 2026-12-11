use64
include '../../user/common/console.inc'
include '../../user/common/events.inc'
include '../../user/common/process.inc'
include '../../user/common/screen.inc'
include '../../user/common/system.inc'
include '../../user/common/window.inc'

APP_BASE = 0x100400000
WIDTH = 240
HEIGHT = 120
COLS = WIDTH/4
ROWS = (HEIGHT+24)/4
RED = 0x00b02820
BLUE = 0x001d58b2
GREEN = 0x00228c49
AMBER = 0x00a27616
org APP_BASE
        db 'K64APP01'
        dd 24,start-APP_BASE
        dq 0

virtual at 0x100600000
sample rd 1
pixels rd WIDTH*HEIGHT
mask rb COLS*ROWS
end virtual

macro expect_pixel x,y,color
        mov     r15d,color
        mov     r14d,x or (y shl 16)
        call    wait_color
end macro

macro set_shape source,scale
        mov     rsi,source
        mov     edx,scale
        mov     edi,SYSTEM_WINDOW_SHAPE
        mov     eax,SYS_SYSTEM
        syscall
end macro

start:
        cmp     byte [rdi],'c'
        je      child
        mov     ebx,1
        mov     edi,PROCESS_SELF
        mov     eax,SYS_PROCESS
        syscall
        mov     r12,rax
        mov     edx,690 or (318 shl 16)
        xor     r10d,r10d
        mov     ebp,RED
        call    open_window
        lea     rsi,[program]
        lea     rdx,[child_argument]
        mov     edi,PROCESS_SPAWN_CHECKED
        mov     eax,SYS_PROCESS
        syscall
        test    rax,rax
        jle     fail
        mov     r13,rax

        mov     ebx,2
        expect_pixel 880,404,BLUE
        expect_pixel 915,404,RED
        expect_pixel 915,344,RED
        mov     r15d,919 or (400 shl 16)
        call    await_pointer
        mov     edi,EVENT_POINTER
        mov     esi,900
        mov     eax,SYS_WAIT_EVENT
        syscall
        test    eax,EVENT_POINTER
        jz      fail
        mov     edi,POLL_CLIENT
        mov     eax,SYS_POLL
        syscall
        test    edx,POLL_PRESS
        jz      fail
        mov     ebp,GREEN
        call    draw

        mov     ebx,3
        expect_pixel 500,400,BLUE
        expect_pixel 778,400,GREEN
        mov     r15d,760 or (399 shl 16)
        call    await_pointer
        mov     ebp,AMBER
        call    draw

        mov     ebx,4
        expect_pixel 778,400,BLUE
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
        mov     ebx,5
        mov     edx,748 or (326 shl 16)
        mov     r10d,WINDOW_TOPMOST
        mov     ebp,BLUE
        call    open_window
        cld
        lea     rdi,[mask]
        mov     ecx,COLS*ROWS
        mov     al,1
        rep     stosb
        lea     rdi,[mask+40]
        mov     ecx,ROWS
.hole:
        mov     qword [rdi],0
        add     rdi,COLS
        loop    .hole
        lea     r9,[mask]
        set_shape r9,2
        test    rax,rax
        jnz     fail
        set_shape -1,2
        cmp     rax,-11
        jne     fail
        lea     r9,[mask]
        set_shape r9,5
        cmp     rax,-1
        jne     fail
        mov     byte [mask+19*COLS+41],2
        lea     r9,[mask]
        set_shape r9,2
        cmp     rax,-1
        jne     fail

.wait:
        mov     edi,EVENT_KEY
        mov     rsi,-1
        mov     eax,SYS_WAIT_EVENT
        syscall
        mov     eax,SYS_READ_KEY
        syscall
        cmp     al,'c'
        jne     .wait
        set_shape 0,0
        test    rax,rax
        jnz     fail
.sleep:
        call    yield_tick
        jmp     .sleep

open_window:
        mov     esi,WIDTH or (HEIGHT shl 16)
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
        rep     stosd
        lea     rdi,[pixels]
        mov     esi,CLIENT_X
        mov     edx,CLIENT_Y
        mov     r10d,WIDTH
        mov     r8d,HEIGHT
        mov     eax,SYS_BLIT
        syscall
        test    rax,rax
        jnz     fail
        ret

wait_color:
        mov     r9d,900
.next:
        push    r9
        call    yield_tick
        lea     rsi,[sample]
        mov     edx,r14d
        mov     r10d,1 or (1 shl 16)
        mov     edi,SYSTEM_SCREEN_READ
        mov     eax,SYS_SYSTEM
        syscall
        pop     r9
        cmp     rax,4
        jne     fail
        mov     eax,[sample]
        and     eax,0xffffff
        cmp     eax,r15d
        je      .out
        dec     r9d
        jnz     .next
        jmp     fail
.out:
        ret

await_pointer:
        mov     r14d,900
.next:
        call    yield_tick
        mov     edi,SYSTEM_POINTER_WINDOW
        mov     eax,SYS_SYSTEM
        syscall
        cmp     eax,r15d
        je      .check
        dec     r14d
        jnz     .next
        jmp     fail
.check:
        cmp     rdx,r12
        jne     fail
        ret

yield_tick:
        mov     esi,1
        mov     edi,PROC_SLEEP
        mov     eax,SYS_PROCESS
        syscall
        ret

program db '/PROGRAMS/SPROBE.BIN',0
child_argument db 'c',0
