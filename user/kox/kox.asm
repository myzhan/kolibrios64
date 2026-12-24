; KOX v0.1 (2012), native adaptation of games/kox/main.inc and macs.inc
WINDOW_CLIENT_WIDTH = 250
WINDOW_CLIENT_HEIGHT = 250
DEMO_X = 100
DEMO_Y = 100
include '../common/rgb-demo.inc'
virtual at RGB_DATA_END
colors rd SC_BASE_SIZE/4
crosses rd 1
rings rd 1
result rd 1
end virtual

main:
        set_native_caption caption
.new:
        mov     dword [crosses],0
        mov     dword [rings],0
        mov     dword [result],0
.draw:
        call    render
.wait:
        mov     edi,EVENT_MASK or EVENT_REDRAW
        mov     rsi,EVENT_FOREVER
        mov     eax,SYS_WAIT_EVENT
        syscall
        test    eax,EVENT_REDRAW
        jnz     .draw
        test    eax,EVENT_KEY
        jz      .mouse
        mov     eax,SYS_READ_KEY
        syscall
        cmp     dl,1
        je      quit
        jmp     .wait
.mouse:
        mov     edi,POLL_CLIENT
        mov     eax,SYS_POLL
        syscall
        test    edx,POLL_PRESS
        jz      .wait
        movzx   ebx,ax
        shr     eax,16
        lea     ecx,[rbx-200]
        cmp     ecx,35
        jae     .grid
        lea     ecx,[rax-15]
        cmp     ecx,20
        jb      .new
.grid:
        cmp     dword [result],0
        jne     .wait
        sub     eax,42
        cmp     eax,150
        jae     .wait
        sub     ebx,42
        cmp     ebx,150
        jae     .wait
        mov     ecx,50
        xor     edx,edx
        div     ecx
        imul    esi,eax,3
        mov     eax,ebx
        xor     edx,edx
        div     ecx
        add     esi,eax
        mov     ebx,[crosses]
        or      ebx,[rings]
        bt      ebx,esi
        jc      .wait
        bts     [crosses],esi
        bts     ebx,esi
        mov     edi,[crosses]
        call    won
        jc      .win
        cmp     ebx,511
        je      .draw
        call    render
        xor     edi,edi
        mov     esi,50
        mov     eax,SYS_WAIT_EVENT
        syscall
        mov     edi,[rings]
        call    complete_line
        jnc     .put
        mov     edi,[crosses]
        call    complete_line
        jnc     .put
        mov     ecx,4
        bt      ebx,ecx
        jnc     .put
        rdtsc
        xor     edx,edx
        mov     ecx,9
        div     ecx
        mov     ecx,edx
.find:
        bt      ebx,ecx
        jnc     .put
        inc     ecx
        cmp     ecx,9
        jb      .find
        xor     ecx,ecx
        jmp     .find
.put:
        bts     [rings],ecx
        mov     edi,[rings]
        call    won
        jnc     .draw
        mov     dword [result],2
        jmp     .draw
.win:
        mov     dword [result],1
        jmp     .draw

; EDI = one player's marks. Carry indicates a completed line.
won:
        lea     rsi,[oxwall]
        mov     ecx,8
.next:
        lodsw
        mov     edx,edi
        and     dx,ax
        cmp     dx,ax
        je      .yes
        loop    .next
        clc
        ret
.yes:
        stc
        ret

; Original order of the 24 two-mark patterns. EBX = occupied squares.
complete_line:
        lea     rsi,[prav]
        lea     r8,[prav_end]
.next:
        lodsd
        mov     ecx,eax
        shr     ecx,16
        bt      ebx,ecx
        jc      .skip
        mov     edx,edi
        and     dx,ax
        cmp     dx,ax
        je      .found
.skip:
        cmp     rsi,r8
        jb      .next
        stc
.found:
        ret

render:
        push    rbx
        mov     edi,SYSTEM_GET_COLORS
        lea     rsi,[colors]
        mov     edx,SC_BASE_SIZE
        mov     eax,SYS_SYSTEM
        syscall
        canvas_box 0,0,250,250,0xffffff
        canvas_box 92,42,1,151,0
        canvas_box 142,42,1,151,0
        canvas_box 42,92,151,1,0
        canvas_box 42,142,151,1,0
        canvas_box 200,15,35,20,[colors+SC_WORK_BUTTON]
        mov     ebx,[colors+SC_WORK_BUTTON_TEXT]
        lea     rsi,[new_label]
        lea     r8,[frame+20*STRIDE+210*4]
        call    draw_text6
        xor     r12d,r12d
.cell:
        lea     rdx,[pole]
        movzx   r13d,word [rdx+r12*4]
        movzx   r14d,word [rdx+r12*4+2]
        bt      [rings],r12d
        jnc     .cross
        canvas_box r13d,r14d,35,35,0
        add     r13d,2
        add     r14d,2
        canvas_box r13d,r14d,31,31,0xffffff
        jmp     .next
.cross:
        bt      [crosses],r12d
        jnc     .next
        imul    eax,r14d,STRIDE
        lea     rdi,[frame]
        add     rdi,rax
        lea     rdi,[rdi+r13*4]
        lea     rsi,[rdi+35*4]
        mov     ecx,36
.stroke:
        mov     qword [rdi],0
        mov     qword [rsi],0
        add     rdi,STRIDE+4
        add     rsi,STRIDE-4
        loop    .stroke
.next:
        inc     r12d
        cmp     r12d,9
        jb      .cell
        cmp     dword [result],0
        je      .show
        lea     rsi,[winner]
        lea     r8,[frame+215*STRIDE+18*4]
        cmp     dword [result],1
        je      .label
        lea     rsi,[loser]
        add     r8,30*4
.label:
        mov     ebx,[colors+SC_WORK_TEXT]
        call    draw_text6
.show:
        pop     rbx
        jmp     present_canvas

include '../common/text6.inc'
font6 file '../charsets/fonts/cp866-6x9.raw'
caption db 'KOX v0.1'
.end:
new_label db 'New',0
winner db 'Congratulations! You are winner.',0
loser db 'oops! - Looser...',0
; Coordinate, win and move tables from games/kox/data.inc.
pole:    dw  50, 50
        dw 100, 50
        dw 150, 50
        dw  50,100
        dw 100,100
        dw 150,100
        dw  50,150
        dw 100,150
        dw 150,150
oxwall:  dw 100100100b,0010010010b,0001001001b
        dw 111000000b,0000111000b,0000000111b
        dw 100010001b,0001010100b
prav:
        dw 000000110b,0
        dw 000000101b,1
        dw 000000011b,2
        dw 000110000b,3
        dw 000101000b,4
        dw 000011000b,5
        dw 110000000b,6
        dw 101000000b,7
        dw 011000000b,8
        dw 001001000b,0
        dw 001000001b,3
        dw 000001001b,6
        dw 010010000b,1
        dw 010000010b,4
        dw 000010010b,7
        dw 100100000b,2
        dw 100000100b,5
        dw 000100100b,8
        dw 000010001b,8
        dw 100010000b,0
        dw 100000001b,4
        dw 000010100b,6
        dw 001010000b,2
        dw 001000100b,4
prav_end:
