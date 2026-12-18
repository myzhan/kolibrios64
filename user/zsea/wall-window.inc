; zSea win_bcgr.inc creates just one settings thread. A second W raises
; its window without disturbing the selected mode or the viewer canvas.
zsea_wall_open:
        mov     rdx,[wall_thread]
        test    rdx,rdx
        jz      .create
        mov     edi,SYSTEM_WINDOW_CONTROL
        mov     esi,WINDOW_ACTIVATE
        xor     r10d,r10d
        mov     eax,SYS_SYSTEM
        syscall
        ret
.create:
        mov     qword [status_text],0
        call    paint_viewer
        mov     edi,PROCESS_THREAD_CREATE_IDENTIFIED
        lea     rsi,[wall_worker]
        xor     edx,edx
        xor     r10d,r10d
        xor     r8d,r8d
        mov     eax,10
        syscall
        test    rax,rax
        js      .failed
        mov     [wall_thread],rax
        ret
.failed:
        lea     rax,[wall_window_error]
        mov     [status_text],rax
        call    paint_viewer
        ret

WALL_W = 300
WALL_H = 170-24
WALL_X = 100
WALL_Y = 100

wall_worker:
        cld
        mov     rbp,rsi                 ; main window PID
        mov     r15d,3                  ; startup failure
        mov     edi,SYSTEM_WINDOW_CONTROL
        mov     esi,WINDOW_ATTACH
        xor     edx,edx
        xor     r10d,r10d
        mov     eax,SYS_SYSTEM
        syscall
        test    rax,rax
        js      .notify
        set_native_caption wall_caption
        mov     edi,SYSTEM_WINDOW_PLACE
        mov     esi,WALL_W or (WALL_H shl 16)
        mov     edx,WALL_X or (WALL_Y shl 16)
        xor     r10d,r10d
        mov     eax,SYS_SYSTEM
        syscall
        test    rax,rax
        js      .detach
        mov     edi,PROCESS_BLOCK_ALLOC
        mov     esi,WALL_W*WALL_H*4
        mov     eax,10
        syscall
        test    rax,rax
        js      .detach
        mov     [wall_frame],rax
        mov     byte [wall_group],0
        xor     r15d,r15d
.paint:
        call    wall_ui.draw
.wait:
        mov     edi,EVENT_MASK or EVENT_REDRAW or EVENT_WINDOW_CLOSE
        mov     rsi,EVENT_FOREVER
        mov     eax,SYS_WAIT_EVENT
        syscall
        test    eax,eax
        js      .cancel
        test    eax,EVENT_WINDOW_CLOSE
        jnz     .cancel
        test    eax,EVENT_KEY
        jnz     .key
        test    eax,EVENT_POINTER
        jz      .paint
        mov     edi,POLL_CLIENT
        mov     eax,SYS_POLL
        syscall
        test    edx,POLL_PRESS
        jz      .wait
        call    zsea_wall_click
        jmp     .handled
.key:
        mov     eax,SYS_READ_KEY
        syscall
        test    dl,0x80
        jnz     .wait
        call    zsea_wall_key
.handled:
        test    r15d,r15d
        jz      .paint
        jmp     .free
.cancel:
        mov     r15d,2
.free:
        mov     rsi,[wall_frame]
        mov     edi,PROCESS_BLOCK_FREE
        mov     eax,10
        syscall
.detach:
        mov     edi,SYSTEM_WINDOW_CONTROL
        mov     esi,WINDOW_DETACH
        xor     edx,edx
        xor     r10d,r10d
        mov     eax,SYS_SYSTEM
        syscall
.notify:
        ; Publish only after the worker has stopped using all shared state.
        ; The redraw wakes the viewer even when no GIF timer is running.
        mov     [wall_result],r15b
        mov     edi,SYSTEM_WINDOW_CONTROL
        mov     esi,WINDOW_REQUEST_REDRAW
        mov     rdx,rbp
        xor     r10d,r10d
        mov     eax,SYS_SYSTEM
        syscall
        mov     edi,PROCESS_THREAD_EXIT
        mov     eax,10
        syscall
        ud2

; This canvas is separate from both the primary window and the decoder heap.
namespace wall_ui
CLIENT_W = WALL_W
STRIDE = WALL_W * 4
frame = wall_frame
TEXT_FRAME_POINTER = 1
include '../common/text.inc'

fill_box:
        imul    esi,STRIDE
        add     rsi,[wall_frame]
        lea     r9,[rsi+rdi*4]
        mov     eax,ecx
.row:
        mov     rdi,r9
        mov     ecx,edx
        rep stosd
        add     r9,STRIDE
        dec     r8d
        jnz     .row
        ret

draw:
        canvas_box 0,0,WALL_W,WALL_H,0x909090
        canvas_text 14,5,0xffffff,wall_title
        canvas_text 200,5,0xffffff,wall_corner
        mov     r14d,0xdddddd
        cmp     byte [wall_group],0
        jne     .rows
        mov     r14d,0xffff80
.rows:
        xor     ebx,ebx
.row:
        imul    r12d,ebx,19
        add     r12d,26
        cmp     bl,[wall_choice]
        jne     .label
        canvas_box 12,r12d,172,18,r14d
.label:
        mov     edi,22
        lea     esi,[r12+1]
        xor     edx,edx
        lea     rcx,[wall_labels]
        mov     rcx,[rcx+rbx*8]
        call    draw_text
        inc     ebx
        cmp     ebx,4
        jb      .row
        xor     ebx,ebx
.cell:
        mov     eax,ebx
        xor     edx,edx
        mov     ecx,3
        div     ecx
        imul    r12d,eax,23
        imul    r13d,edx,23
        add     r12d,26
        add     r13d,200
        mov     r14d,0xffffff
        cmp     bl,[wall_anchor]
        jne     .draw
        mov     r14d,0x444444
        cmp     byte [wall_group],0
        je      .draw
        mov     r14d,0xffff80
.draw:
        canvas_box r13d,r12d,20,20,r14d
        inc     ebx
        cmp     ebx,9
        jb      .cell
        canvas_box 14,112,56,24,0xdddddd
        canvas_text 34,116,0,zsea_sort_ok
        canvas_box 78,112,72,24,0xdddddd
        canvas_text 90,116,0,wall_cancel
        canvas_text 180,116,0xffffff,wall_fill
        canvas_box 226,112,50,24,[wall_color]
        mov     rdi,[wall_frame]
        mov     esi,CLIENT_X
        mov     edx,CLIENT_Y
        mov     r10d,WALL_W
        mov     r8d,WALL_H
        mov     eax,SYS_BLIT
        syscall
        ret
end namespace

zsea_wall_click:
        movzx   ecx,ax
        shr     eax,16
        cmp     eax,112
        jae     .buttons
        sub     eax,26
        cmp     ecx,200
        jae     .grid
        sub     ecx,12
        cmp     ecx,172
        jae     .out
        cmp     eax,4*19
        jae     .out
        xor     edx,edx
        mov     ecx,19
        div     ecx
        mov     [wall_choice],al
        mov     byte [wall_group],0
        ret
.grid:
        sub     ecx,200
        cmp     ecx,69
        jae     .out
        cmp     eax,69
        jae     .out
        mov     esi,23
        xor     edx,edx
        div     esi
        cmp     edx,20
        jae     .out
        imul    r8d,eax,3
        mov     eax,ecx
        xor     edx,edx
        div     esi
        cmp     edx,20
        jae     .out
        add     eax,r8d
        mov     [wall_anchor],al
        mov     byte [wall_group],1
        ret
.buttons:
        cmp     eax,136
        jae     .out
        sub     ecx,14
        cmp     ecx,56
        jb      zsea_wall_key.apply
        sub     ecx,78-14
        cmp     ecx,72
        jb      zsea_wall_key.cancel
        sub     ecx,226-78
        cmp     ecx,50
        jb      zsea_wall_color
.out:
        ret
