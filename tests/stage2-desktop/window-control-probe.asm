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
; The argument page starts immediately above the last dword of static
; data. All four built-in stacks and the argument must remain intact.
DATA_LAST = 0x1007eeffc
org APP_BASE
        db 'K64APP01'
        dd 24,start-APP_BASE
        dq 0

virtual at 0x100600000
terminal_pid rq 1
child_tid rq 1
worker_tid rq 1
main_tid rq 1
worker_ready rd 1
resident_pid rq 1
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

macro change_window left,top,w,h
        control WINDOW_CHANGE,0,(left) or ((top) shl 16) or ((w) shl 32) or ((h) shl 48)
end macro

macro check_geometry left,top,w,h
        mov     edi,SYSTEM_WINDOW_GEOMETRY
        mov     eax,SYS_SYSTEM
        syscall
        cmp     eax,(left) or (((top)+24) shl 16)
        jne     fail
        cmp     edx,(w) or ((h) shl 16)
        jne     fail
end macro

macro expect_color color
        mov     r15d,color
        call    wait_color
end macro

start:
        cmp     byte [rdi],'f'
        je      fault_owner
        cmp     byte [rdi],'x'
        je      owner_exit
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
        control WINDOW_TOGGLE_MAXIMIZE+1,0,0
        cmp     rax,-1
        jne     fail
        control WINDOW_TOGGLE_MAXIMIZE,0,1
        cmp     rax,-1
        jne     fail
        control WINDOW_REQUEST_REDRAW,0,1
        cmp     rax,-1
        jne     fail
        control WINDOW_RESIZE,0,0
        cmp     rax,-6
        jne     fail
        ; A move preserves the backing and layer. A partial resize
        ; commits only the requested axis and coalesces redraw requests.
        mov     ebx,3
        call    poll_redraw
        control WINDOW_SET_LAYER,0,WINDOW_LAYER_TOP
        change_window 701,WINDOW_KEEP,WINDOW_KEEP,WINDOW_KEEP
        check_geometry 701,318,WIDTH,HEIGHT
        expect_color RED
        control WINDOW_GET_LAYER,0,0
        cmp     rdx,WINDOW_LAYER_TOP
        jne     fail
        call    poll_redraw
        cmp     eax,EVENT_REDRAW
        jne     fail
        control WINDOW_SET_LAYER,0,WINDOW_LAYER_NORMAL
        control WINDOW_ALLOW_RESIZE,0,180 or (100 shl 16)
        change_window WINDOW_KEEP,320,200,WINDOW_KEEP
        check_geometry 701,320,200,HEIGHT
        control WINDOW_RESIZE,0,0
        change_window 700,318,WIDTH,HEIGHT
        check_geometry 700,318,WIDTH,HEIGHT
        call    poll_redraw
        cmp     eax,EVENT_REDRAW
        jne     fail
        call    draw
        mov     ebx,1
        change_window 705,320,179,WINDOW_KEEP
        cmp     rax,-1
        jne     fail
        change_window 700,65534,WINDOW_KEEP,100
        cmp     rax,-1
        jne     fail
        check_geometry 700,318,WIDTH,HEIGHT
        call    poll_redraw
        test    eax,eax
        jnz     fail
        expect_color RED
        control WINDOW_RESIZE,0,0
        test    rax,rax
        jne     fail
        control WINDOW_ALLOW_RESIZE,0,127 or (HEIGHT shl 16)
        cmp     rax,-1
        jne     fail
        control WINDOW_ALLOW_RESIZE,0,WIDTH or ((HEIGHT+1) shl 16)
        cmp     rax,-1
        jne     fail
        control WINDOW_ALLOW_RESIZE,0,WIDTH or (HEIGHT shl 16)
        test    rax,rax
        jnz     fail
        control WINDOW_RESIZE,0,0
        test    rax,rax
        jnz     fail
        control WINDOW_RESIZE,0,WIDTH or (HEIGHT shl 16)
        test    rax,rax
        jns     fail
        control WINDOW_ALLOW_RESIZE,0,0
        cmp     rax,-1
        jne     fail
        control WINDOW_TOGGLE_SHADE,0,0
        cmp     rax,-6
        jne     fail

        control WINDOW_ATTACH,0,0
        cmp     rax,-6
        jne     fail
        call    test_thread_windows
        mov     ebx,1
        control WINDOW_GET_ACTIVE,1,0
        cmp     rax,-1
        jne     fail
        mov     ebx,2
        control WINDOW_DEACTIVATE,0,0
        control WINDOW_GET_ACTIVE,0,0
        test    rdx,rdx
        jz      fail
        mov     [terminal_pid],rdx
        control WINDOW_ACTIVATE,0,0
        lea     rsi,[program]
        lea     rdx,[child_argument]
        mov     edi,PROCESS_SPAWN_IDENTIFIED
        mov     eax,SYS_PROCESS
        syscall
        test    rax,rax
        jle     fail
        mov     r13,rax
        mov     [child_tid],rdx
        expect_color BLUE
        control WINDOW_GET_ACTIVE,0,0
        cmp     rdx,r13
        jne     fail
        cmp     r8,[child_tid]
        jne     fail
        control WINDOW_DEACTIVATE,[child_tid],0
        expect_color RED
        control WINDOW_GET_ACTIVE,0,0
        mov     r12,rdx
        mov     edi,PROCESS_SELF
        mov     eax,SYS_PROCESS
        syscall
        cmp     rax,r12
        jne     fail
        control WINDOW_ACTIVATE,[child_tid],0
        control WINDOW_MINIMIZE_ACTIVE,0,0
        cmp     rdx,1
        jne     fail
        control WINDOW_RESTORE,[child_tid],0
        control WINDOW_GET_ACTIVE,0,0
        cmp     rdx,r12
        jne     fail
        expect_color BLUE

        ; An @ program remains visible; every normal window, including
        ; the launching terminal, must be minimized exactly once.
        lea     rsi,[resident]
        lea     rdx,[child_argument]
        mov     edi,PROCESS_SPAWN_CHECKED
        mov     eax,SYS_PROCESS
        syscall
        test    rax,rax
        jle     fail
        mov     [resident_pid],rax
        control WINDOW_MINIMIZE_ALL,0,0
        cmp     rdx,3
        jne     fail
        control WINDOW_MINIMIZE_ALL,0,0
        test    rdx,rdx
        jnz     fail
        control WINDOW_GET_ACTIVE,0,0
        cmp     rdx,[resident_pid]
        jne     fail
        mov     rsi,[resident_pid]
        call    thread_info
        cmp     dword [result+THREAD_INFO_WINDOW],THREAD_WINDOW_NORMAL
        jne     fail
        mov     rsi,[resident_pid]
        mov     edi,SYSTEM_TERMINATE
        mov     eax,SYS_SYSTEM
        syscall
        test    rax,rax
        jnz     fail
        mov     rsi,[resident_pid]
        mov     edi,11
        mov     eax,SYS_PROCESS
        syscall
        test    rax,rax
        jnz     fail
        control WINDOW_GET_ACTIVE,0,0
        or      rdx,r8
        jnz     fail
        control WINDOW_MINIMIZE_ACTIVE,0,0
        test    rdx,rdx
        jnz     fail
        control WINDOW_RESTORE,[terminal_pid],0
        control WINDOW_ACTIVATE,0,0
        control WINDOW_ACTIVATE,[child_tid],0
        expect_color BLUE

        change_window 701,WINDOW_KEEP,WINDOW_KEEP,WINDOW_KEEP
        control WINDOW_GET_ACTIVE,0,0
        cmp     rdx,r13
        jne     fail
        change_window 700,WINDOW_KEEP,WINDOW_KEEP,WINDOW_KEEP
        mov     ebx,1
        control WINDOW_REQUEST_REDRAW,[child_tid],0
        cmp     rax,-5
        jne     fail
        control WINDOW_REQUEST_REDRAW,r13,0
        cmp     rax,-5
        jne     fail
        control WINDOW_CHANGE,r13,-1
        cmp     rax,-6
        jne     fail
        control WINDOW_ALLOW_RESIZE,r13,WIDTH or (HEIGHT shl 16)
        cmp     rax,-6
        jne     fail
        mov     ebx,2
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

        control WINDOW_SET_LAYER,0,WINDOW_LAYER_TOP
        control WINDOW_ACTIVATE,0,0
        expect_color RED
        control WINDOW_ALLOW_SHADE,0,0
        control WINDOW_TOGGLE_SHADE,0,0
        expect_color BLUE
        xor     esi,esi
        call    thread_info
        cmp     dword [result+THREAD_INFO_WINDOW],THREAD_WINDOW_SHADED
        jne     fail
        cmp     dword [result+THREAD_INFO_H],24
        jne     fail
        cmp     dword [result+THREAD_INFO_CLIENT_H],0
        jne     fail
        mov     edi,SYSTEM_WINDOW_GEOMETRY
        mov     eax,SYS_SYSTEM
        syscall
        cmp     edx,WIDTH
        jne     fail
        control WINDOW_TOGGLE_SHADE,0,0
        expect_color RED
        control WINDOW_SET_LAYER,0,WINDOW_LAYER_NORMAL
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
        control WINDOW_CHANGE,0,0      ; ignored while maximized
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

test_thread_windows:
        mov     ebx,9
        set_native_caption main_label
        test    rax,rax
        jnz     fail
        mov     edi,PROCESS_THREAD_SELF
        mov     eax,SYS_PROCESS
        syscall
        mov     [main_tid],rax
        xor     edx,edx
        call    launch_worker
        call    wait_worker
        expect_color BLUE
        check_geometry 700,318,WIDTH,HEIGHT
        mov     rsi,[worker_tid]
        call    thread_info
        cmp     dword [result+THREAD_INFO_X],780
        jne     fail
        mov     edi,PROCESS_SELF
        mov     eax,SYS_PROCESS
        syscall
        mov     r13,rax
        control WINDOW_GET_ACTIVE,0,0
        cmp     rdx,r13
        jne     fail
        cmp     r8,[worker_tid]
        jne     fail
        ; Restore an existing auxiliary window by lifetime TID, without
        ; creating another thread or losing its backing.
        control WINDOW_MINIMIZE,[worker_tid],0
        expect_color RED
        control WINDOW_GET_ACTIVE,0,0
        cmp     r8,[main_tid]
        jne     fail
        control WINDOW_ACTIVATE,[worker_tid],0
        expect_color BLUE
        call    poll_redraw
        mov     dword [worker_ready],2
        mov     r14d,200
.wait_request:
        call    short_sleep
        cmp     dword [worker_ready],3
        je      .notified
        dec     r14d
        jnz     .wait_request
        jmp     fail
.notified:
        call    poll_redraw
        cmp     eax,EVENT_REDRAW
        jne     fail
        call    poll_redraw
        test    eax,eax
        jnz     fail
        control WINDOW_GET_ACTIVE,0,0
        cmp     r8,[worker_tid]
        jne     fail
        control WINDOW_REQUEST_REDRAW,[worker_tid],0
        call    poll_redraw
        test    eax,eax
        jnz     fail
        ; Alt+Tab switches to the main window of this same process.
        call    wait_key
        cmp     al,'m'
        jne     fail
        control WINDOW_GET_ACTIVE,0,0
        cmp     rdx,r13
        jne     fail
        cmp     r8,[main_tid]
        jne     fail
        mov     ebp,AMBER
        call    draw
        ; The worker handles a keystroke and its title-bar close button.
        mov     r14d,4500
.wait:
        call    short_sleep
        mov     rsi,[worker_tid]
        mov     edi,PROCESS_THREAD_OWNER
        mov     eax,SYS_PROCESS
        syscall
        cmp     rax,-3
        je      .returned
        dec     r14d
        jnz     .wait
        jmp     fail
.returned:
        mov     ebx,1
        control WINDOW_REQUEST_REDRAW,[worker_tid],0
        cmp     rax,-3
        jne     fail
        control WINDOW_ACTIVATE,[worker_tid],0
        cmp     rax,-3
        jne     fail
        mov     ebx,9
        expect_color AMBER
        mov     ebp,RED
        call    draw
        expect_color RED
        control WINDOW_GET_ACTIVE,0,0
        cmp     r8,[main_tid]
        jne     fail
        ; Repeat beyond the number of desktop slots. Forced termination
        ; must release the worker's slot and its independently drawn pixels.
        mov     r12d,12
.repeat:
        mov     edx,1
        call    launch_worker
        call    wait_worker
        control WINDOW_MINIMIZE,[worker_tid],0
        control WINDOW_ACTIVATE,[worker_tid],0
        mov     rsi,[worker_tid]
        mov     edi,PROCESS_THREAD_TERMINATE
        mov     eax,SYS_PROCESS
        syscall
        test    rax,rax
        jnz     fail
        control WINDOW_GET_ACTIVE,0,0
        cmp     r8,[main_tid]
        jne     fail
        dec     r12d
        jnz     .repeat
        expect_color RED
        ; A process may also exit while a worker is awaiting input.
        ; Its worker must disappear with it, leaving no extra window
        ; in the later MINIMIZE_ALL count.
        lea     rdx,[owner_argument]
        xor     r12d,r12d
        call    .spawn
        ; A fault in the third independent window terminates the whole
        ; child. Its writable region must not alias the parent's pages.
        mov     r15,DATA_LAST
        mov     dword [r15],0x12349876
        lea     rdx,[fault_argument]
        mov     r12,-9
        call    .spawn
        mov     r15,DATA_LAST
        cmp     dword [r15],0x12349876
        jne     fail
        ret
.spawn:
        lea     rsi,[program]
        mov     edi,PROCESS_SPAWN_CHECKED
        mov     eax,SYS_PROCESS
        syscall
        test    rax,rax
        jle     fail
        mov     rsi,rax
        mov     edi,PROC_WAIT_BLOCK
        mov     eax,SYS_PROCESS
        syscall
        test    rax,rax
        jnz     fail
        cmp     rdx,r12
        jne     fail
        control WINDOW_GET_ACTIVE,0,0
        cmp     r8,[main_tid]
        jne     fail
        expect_color RED
        ret

fault_owner:
        mov     ebx,9
        mov     r12,rdi
        mov     edx,700 or (318 shl 16)
        mov     ebp,AMBER
        call    open_window
        mov     r15,DATA_LAST
        mov     dword [r15],0
        mov     r13d,1
.launch:
        mov     edx,r13d
        call    launch_worker
        call    wait_worker
        cmp     [r15],r13d
        jne     fail
        cmp     byte [r12],'f'
        jne     fail
        inc     r13d
        cmp     r13d,3
        jbe     .launch
        mov     dword [worker_ready],3
        ; Only the last worker should fault. A timeout is a test failure.
        mov     edi,PROC_SLEEP
        mov     esi,300
        mov     eax,SYS_PROCESS
        syscall
        jmp     fail

owner_exit:
        mov     ebx,9
        mov     edx,700 or (318 shl 16)
        mov     ebp,AMBER
        call    open_window
        mov     edx,1
        call    launch_worker
        call    wait_worker
        xor     ebx,ebx
        jmp     fail

launch_worker:
        mov     dword [worker_ready],0
        lea     rsi,[worker]
        xor     r10d,r10d
        xor     r8d,r8d
        mov     edi,PROCESS_THREAD_CREATE_IDENTIFIED
        mov     eax,SYS_PROCESS
        syscall
        test    rax,rax
        jle     fail
        mov     [worker_tid],rax
        ret

wait_worker:
        mov     r14d,200
.wait:
        call    short_sleep
        cmp     dword [worker_ready],1
        je      .ready
        dec     r14d
        jnz     .wait
        jmp     fail
.ready:
        ret

short_sleep:
        mov     edi,PROC_SLEEP
        mov     esi,1
        mov     eax,SYS_PROCESS
        syscall
        ret

worker:
        mov     ebx,9
        mov     r13,rdi
        check_geometry 700,318,WIDTH,HEIGHT
        control WINDOW_ATTACH,0,0
        test    r13,r13
        jnz     .park
        set_native_caption worker_label
        test    rax,rax
        jnz     fail
        mov     edx,780 or (336 shl 16)
        mov     ebp,BLUE
        call    open_window
        mov     dword [worker_ready],1
.await_parent:
        call    short_sleep
        cmp     dword [worker_ready],2
        jne     .await_parent
        ; PID and main TID select the same background window. The worker
        ; must receive neither request, only the main window's reply.
        call    poll_redraw
        mov     edi,PROCESS_SELF
        mov     eax,SYS_PROCESS
        syscall
        control WINDOW_REQUEST_REDRAW,rax,0
        control WINDOW_REQUEST_REDRAW,[main_tid],0
        call    poll_redraw
        test    eax,eax
        jnz     fail
        mov     dword [worker_ready],3
        mov     edi,EVENT_REDRAW
        mov     esi,200
        mov     eax,SYS_WAIT_EVENT
        syscall
        cmp     eax,EVENT_REDRAW
        jne     fail
        mov     ebp,GREEN
        call    draw
        call    wait_key
        cmp     al,'w'
        jne     fail
        control WINDOW_GET_ACTIVE,0,0
        cmp     r8,[worker_tid]
        jne     fail
        mov     ebp,BLUE
        call    draw
        call    wait_worker_close
        mov     ebp,GREEN
        call    draw
        call    wait_worker_close
        mov     ebp,RED
        call    draw
        call    wait_worker_close
        control WINDOW_DETACH,0,0
        check_geometry 700,318,WIDTH,HEIGHT
        control WINDOW_ATTACH,0,0
        mov     edi,PROCESS_THREAD_EXIT
        mov     eax,SYS_PROCESS
        syscall
        ud2
.park:
        mov     r15,DATA_LAST
        mov     [r15],r13d
        mov     dword [worker_ready],1
        cmp     r13d,3
        jne     .block
.await_fault:
        call    short_sleep
        cmp     dword [worker_ready],3
        jne     .await_fault
        ud2                             ; unhandled user-mode #UD
.block:
        mov     edi,EVENT_WINDOW_CLOSE
        mov     rsi,EVENT_FOREVER
        mov     eax,SYS_WAIT_EVENT
        syscall
        jmp     fail

wait_worker_close:
        mov     edi,EVENT_WINDOW_CLOSE
        mov     esi,1500
        mov     eax,SYS_WAIT_EVENT
        syscall
        cmp     eax,EVENT_WINDOW_CLOSE
        jne     fail
        control WINDOW_GET_ACTIVE,0,0
        cmp     r8,[worker_tid]
        jne     fail
        ret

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

poll_redraw:
        mov     edi,EVENT_REDRAW
        xor     esi,esi
        mov     eax,SYS_WAIT_EVENT
        syscall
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

resident db '/PROGRAMS/@KEEP.BIN',0
program db '/PROGRAMS/WPROBE.BIN',0
child_argument db 'c',0
owner_argument db 'x',0
fault_argument db 'f',0

main_label db 'Main'
.end:
worker_label db 'Tools'
.end:
