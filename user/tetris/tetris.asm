; Tetris 1.62 by Paolo Minazzi, ported from programs/games/tetris/tetris.asm.
WINDOW_CLIENT_WIDTH = 264
WINDOW_CLIENT_HEIGHT = 386
DEMO_X = 320
DEMO_Y = 25
include '../common/rgb-demo.inc'

COLS = 17
ROWS = 27
SIDE = 12
GRID_X = 30
GRID_Y = 26                    ; SF_DEFINE_WINDOW coordinates included the title
WORK = 0xddd7cf
BUTTON = 0x7887a6
virtual at RGB_DATA_END
board rb COLS*ROWS
piece_x rd 1
piece_y rd 1
shape rd 1
paint_color rd 1
points rd 1
period rd 1
seed rd 1
paused rb 1
finished rb 1
has_fallen rb 1
deadline rq 1
digits rb 10
end virtual

main:
        set_native_caption title
        xor     edi,edi
        xor     esi,esi
        mov     eax,SYS_WAIT_EVENT
        syscall
        mov     [seed],edx
new_game:
        lea     rdi,[board]
        mov     ecx,COLS*ROWS
        xor     eax,eax
        rep stosb
        mov     [points],eax
        mov     [finished],al
        mov     [paused],al
        call    spawn
        call    schedule
redraw:
        call    paint
wait_event:
        mov     rsi,EVENT_FOREVER
        cmp     byte [finished],0
        jne     .wait
        cmp     byte [paused],0
        jne     .wait
        xor     edi,edi
        xor     esi,esi
        mov     eax,SYS_WAIT_EVENT
        syscall
        mov     rsi,[deadline]
        sub     rsi,rdx
        jle     drop_row
.wait:
        mov     edi,EVENT_MASK
        mov     eax,SYS_WAIT_EVENT
        syscall
        test    eax,EVENT_KEY
        jnz     key
        test    eax,EVENT_POINTER
        jz      wait_event
        mov     edi,POLL_CLIENT
        mov     eax,SYS_POLL
        syscall
        test    edx,POLL_PRESS
        jz      wait_event
        movzx   ecx,ax
        shr     eax,16
        sub     eax,354
        cmp     eax,22
        jae     wait_event
        lea     eax,[rcx-30]
        cmp     eax,100
        jb      new_game
        sub     ecx,132
        cmp     ecx,102
        jae     wait_event
        cmp     byte [finished],0
        jne     new_game
        xor     byte [paused],1
        call    schedule
        jmp     redraw
key:
        mov     eax,SYS_READ_KEY
        syscall
        cmp     dl,1
        je      quit
        cmp     byte [paused],0
        jne     wait_event
        cmp     byte [finished],0
        jne     wait_event
        mov     edi,[piece_x]
        mov     esi,[piece_y]
        mov     ecx,[shape]
        cmp     dl,0x4b
        je      .left
        cmp     dl,0x4d
        je      .right
        cmp     dl,0x48
        je      .turn
        cmp     dl,0x50
        je      .fast
        cmp     dl,0x39
        jne     wait_event
.fast:
        cmp     byte [has_fallen],0
        je      wait_event
        mov     dword [period],5
        jmp     drop_row
.left:
        dec     edi
        jmp     .try
.right:
        inc     edi
        jmp     .try
.turn:
        lea     rax,[next_shape]
        movzx   ecx,byte [rax+rcx]
.try:
        call    occupied
        jc      wait_event
        mov     [piece_x],edi
        mov     [shape],ecx
        jmp     redraw

drop_row:
        mov     edi,[piece_x]
        mov     esi,[piece_y]
        inc     esi
        mov     ecx,[shape]
        call    occupied
        jc      .lock
        mov     [piece_y],esi
        mov     byte [has_fallen],1
        jmp     .schedule
.lock:
        call    fix_piece
        call    remove_lines
        inc     dword [points]
        call    spawn
        mov     edi,[piece_x]
        mov     esi,[piece_y]
        mov     ecx,[shape]
        call    occupied
        setc    [finished]
.schedule:
        call    schedule
        jmp     redraw
schedule:
        xor     edi,edi
        xor     esi,esi
        mov     eax,SYS_WAIT_EVENT
        syscall
        mov     eax,[period]
        add     rax,rdx
        mov     [deadline],rax
        ret
spawn:
        mov     dword [piece_x],6
        mov     dword [piece_y],0
        mov     dword [period],22
        mov     byte [has_fallen],0
        call    random
        and     eax,7
        jnz     .color
        inc     eax
.color:
        mov     [paint_color],eax
        call    random
        movzx   eax,al
        xor     edx,edx
        mov     ecx,28
        div     ecx
        lea     rsi,[start_shapes]
        movzx   eax,byte [rsi+rdx]
        mov     [shape],eax
        ret
random:
        xor     edi,edi
        xor     esi,esi
        mov     eax,SYS_WAIT_EVENT
        syscall
        mov     eax,[seed]
        sub     eax,0x43ab45b5
        ror     eax,1
        xor     eax,0x32c4324f
        ror     eax,1
        xor     edx,0xdeadbeef
        add     eax,edx
        mov     [seed],eax
        ret

; Input EDI/ESI/ECX = candidate anchor x/y and rotation. Preserve all three.
occupied:
        lea     rax,[shapes]
        movzx   r8d,word [rax+rcx*2]
        lea     r10,[board]
.cell:
        bsf     edx,r8d
        lea     eax,[r8-1]
        and     r8d,eax
        mov     r9d,edx
        and     r9d,3
        add     r9d,edi
        cmp     r9d,COLS
        jae     .collision
        shr     edx,2
        add     edx,esi
        cmp     edx,ROWS
        jae     .collision
        imul    edx,COLS
        add     edx,r9d
        cmp     byte [r10+rdx],0
        jne     .collision
        test    r8d,r8d
        jnz     .cell
        clc
        ret
.collision:
        stc
        ret

fix_piece:
        mov     eax,[shape]
        lea     rsi,[shapes]
        movzx   ecx,word [rsi+rax*2]
        imul    edx,[piece_y],COLS
        add     edx,[piece_x]
        movsxd  rdx,edx
        lea     rdi,[board]
        add     rdi,rdx
        mov     r8d,[paint_color]
.cell:
        bsf     eax,ecx
        mov     edx,eax
        and     edx,3
        shr     eax,2
        imul    eax,COLS
        add     eax,edx
        mov     [rdi+rax],r8b
        lea     eax,[rcx-1]
        and     ecx,eax
        jnz     .cell
        ret

; Compact non-full rows downwards once, including adjacent completed lines.
remove_lines:
        lea     rsi,[board+(ROWS-1)*COLS]
        mov     rdx,rsi
        mov     r8d,ROWS
.scan:
        mov     rdi,rsi
        mov     ecx,COLS
        xor     eax,eax
        repne scasb
        je      .keep
        add     dword [points],50
        jmp     .next
.keep:
        mov     rdi,rdx
        mov     ecx,COLS
        push    rsi
        rep movsb
        pop     rsi
        sub     rdx,COLS
.next:
        sub     rsi,COLS
        dec     r8d
        jnz     .scan
        lea     rdi,[board]
        lea     rcx,[rdx+COLS]
        sub     rcx,rdi
        xor     eax,eax
        rep stosb
        ret

paint:
        canvas_box 0,0,CLIENT_W,CLIENT_H,WORK
        canvas_box GRID_X,GRID_Y,COLS*SIDE,ROWS*SIDE,0
        xor     r12d,r12d
        lea     r13,[board]
.board:
        movzx   ecx,byte [r13+r12]
        test    ecx,ecx
        jz      .next
        mov     eax,r12d
        xor     edx,edx
        mov     ebx,COLS
        div     ebx
        mov     esi,eax
        mov     edi,edx
        call    tile
.next:
        inc     r12d
        cmp     r12d,COLS*ROWS
        jb      .board
        cmp     byte [finished],0
        jne     .labels
        mov     eax,[shape]
        lea     rsi,[shapes]
        movzx   r12d,word [rsi+rax*2]
.active:
        bsf     esi,r12d
        mov     edi,esi
        and     edi,3
        add     edi,[piece_x]
        shr     esi,2
        add     esi,[piece_y]
        mov     ecx,[paint_color]
        call    tile
        lea     eax,[r12-1]
        and     r12d,eax
        jnz     .active
.labels:
        canvas_box 30,354,100,22,BUTTON
        canvas_box 132,354,102,22,BUTTON
        canvas_text 49,359,0xfefefe,new_label
        canvas_text 164,359,0xfefefe,pause_label
        canvas_text 38,8,0,score_label
        lea     rdi,[digits+9]
        mov     byte [rdi],0
        mov     eax,[points]
        mov     ecx,9
        mov     ebx,10
.digit:
        xor     edx,edx
        div     ebx
        add     dl,'0'
        dec     rdi
        mov     [rdi],dl
        loop    .digit
        canvas_text 90,8,0,digits
        jmp     present_canvas

; Match the original light upper/left and half-intensity lower/right edges.
tile:
        imul    r14d,edi,SIDE
        add     r14d,GRID_X
        imul    r15d,esi,SIDE
        add     r15d,GRID_Y
        lea     rax,[colors]
        mov     ebx,[rax+rcx*4]
        canvas_box r14d,r15d,SIDE,SIDE,ebx
        add     ebx,0x282828
        canvas_box r14d,r15d,1,SIDE,ebx
        canvas_box r14d,r15d,SIDE,1,ebx
        sub     ebx,0x282828
        shr     ebx,1
        and     ebx,0x7f7f7f
        lea     edi,[r14+SIDE-1]
        canvas_box edi,r15d,1,SIDE,ebx
        lea     esi,[r15+SIDE-1]
        canvas_box r14d,esi,SIDE,1,ebx
        ret

include 'shapes.inc'
colors dd 0,0xcccccc,0xcc0000,0x00cc00,0x0000cc,0xcccc00,0x00cccc,0xcc00cc
title db 'Tetris 1.62'
.end:
score_label db 'Score:',0
new_label db 'NEW GAME',0
pause_label db 'PAUSE',0
