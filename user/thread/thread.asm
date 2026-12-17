; Native x86-64 port of programs/develop/examples/thread/thread.asm.
; One address space, one immutable canvas, independent stacks and windows.
use64
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24,START-APP_BASE
        dq 0

WINDOW_CLIENT_WIDTH  = 290
WINDOW_CLIENT_HEIGHT = 130-24
include '../common/window.inc'
include '../common/console.inc'
include '../common/events.inc'
include '../common/screen.inc'
include '../common/process.inc'
include '../common/system.inc'

virtual at 0x100600000
frame rd CLIENT_W*CLIENT_H
button_style rd 1
used rd 1
live rd 1
end virtual
include '../common/button.inc'

START:
        cld
        mov     dword [used],1
        mov     dword [live],1
        call    read_button_style
        canvas_box 0,0,CLIENT_W,CLIENT_H,0xffffff
        canvas_button 20,63,129,21,0x90b0d0
        lea     rsi,[text]
        mov     ebx,0x224466
        repeat 7
                lea     r8,[frame+20*4+10*%*STRIDE]
                call    draw_text6
        end repeat
        xor     r15d,r15d
        mov     edi,SYSTEM_WINDOW_CLOSE_EVENTS
        mov     esi,1
        mov     eax,SYS_SYSTEM
        syscall
        jmp     draw_window

worker:
        cld
        mov     r15d,edi
        mov     edi,SYSTEM_WINDOW_CONTROL
        mov     esi,WINDOW_ATTACH
        xor     edx,edx
        xor     r10d,r10d
        mov     eax,SYS_SYSTEM
        syscall
        test    rax,rax
        js      failed
draw_window:
        set_native_caption title
        mov     edi,SYSTEM_WINDOW_PLACE
        mov     esi,CLIENT_W or (CLIENT_H shl 16)
        imul    edx,r15d,16
        add     edx,10
        imul    edx,edx,0x10001
        xor     r10d,r10d
        mov     eax,SYS_SYSTEM
        syscall
        test    rax,rax
        js      failed
red:
        call    present_canvas
still:
        mov     edi,EVENT_REDRAW or EVENT_KEY or EVENT_POINTER or EVENT_WINDOW_CLOSE
        mov     rsi,EVENT_FOREVER
        mov     eax,SYS_WAIT_EVENT
        syscall
        test    eax,eax
        js      close
        test    eax,EVENT_WINDOW_CLOSE
        jnz     close
        test    eax,EVENT_REDRAW
        jnz     red
        test    eax,EVENT_KEY
        jz      button
        mov     eax,SYS_READ_KEY         ; read and ignore, as in the example
        syscall
        jmp     still
button:
        mov     edi,POLL_CLIENT
        mov     eax,SYS_POLL
        syscall
        test    edx,POLL_PRESS
        jz      still
        movzx   ecx,ax
        shr     eax,16
        sub     ecx,20
        cmp     ecx,129
        jae     still
        sub     eax,63
        cmp     eax,21
        jae     still

        ; The old thread_stack ran from 1000h to 1f00h. Closing a
        ; window never replenishes its ticket. Only failed starts do.
.reserve:
        mov     eax,[used]
        xor     eax,0xffff
        bsf     r14d,eax
        jz      still
        lock bts [used],r14d
        jc      .reserve
        lock inc dword [live]           ; count the child before it can run
        mov     edi,PROCESS_THREAD_CREATE
        lea     rsi,[worker]
        mov     edx,r14d
        mov     eax,SYS_PROCESS
        syscall
        test    rax,rax
        jns     still
        lock dec dword [live]
        lock btr [used],r14d
        jmp     still

failed:
        lock btr [used],r15d
close:
        lock dec dword [live]
        jz      quit
        test    r15d,r15d
        jz      withdraw
        mov     edi,PROCESS_THREAD_EXIT
        mov     eax,SYS_PROCESS
        syscall
        ud2
withdraw:
        ; The primary thread owns the address space. Withdraw its task
        ; button too, then park it until the last worker exits the process.
        mov     edi,SYSTEM_WINDOW_VISIBLE
        xor     esi,esi
        mov     eax,SYS_SYSTEM
        syscall
.wait:
        mov     edi,EVENT_REDRAW
        mov     rsi,EVENT_FOREVER
        mov     eax,SYS_WAIT_EVENT
        syscall
        jmp     .wait
quit:
        xor     edi,edi
        mov     eax,SYS_EXIT
        syscall
        ud2

title db 'THREAD EXAMPLE'
.end:
text:
        db 'THIS EXAMPLE CREATES THREADS BY RUNNING',0
        db 'THE SAME CODE MULTIPLE TIMES. ALL WE',0
        db 'NEED IS A NEW STACK FOR EACH THREAD.',0
        db 'ALL THREADS SHARE THE SAME MEMORY.',0
        db 0,0
        db '  CREATE NEW THREAD',0

include '../common/canvas.inc'
include '../common/text6.inc'
font6 file '../../kernel/desktop/assets/classic-font.raw'
