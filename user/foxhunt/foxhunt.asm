; Albom's FoxHunt v0.2, programs/games/foxhunt/foxhunt.c.
WINDOW_CLIENT_WIDTH = 179
WINDOW_CLIENT_HEIGHT = 218
DEMO_X = 100
DEMO_Y = 100
include '../common/grid-game.inc'
virtual at RGB_DATA_END
hidden rq 1
opened rq 1
marked rq 1
moves rd 1
result rd 1
seed rd 1
bag rb 64
clue rb 2
count_text rb 16
end virtual

main:
        set_native_caption caption
.new:
        lea     rdi,[bag]
        mov     ecx,64
        call    shuffle_cells
        xor     eax,eax
        mov     [opened],rax
        mov     [marked],rax
        mov     [moves],eax
        mov     [result],eax
        mov     ecx,4
.place:
        movzx   edx,byte [rdi+rcx-1]
        bts     rax,rdx
        loop    .place
        mov     [hidden],rax
        mov     r15d,4
.draw:
        canvas_box 0,0,CLIENT_W,CLIENT_H,0xddddff
        canvas_box 5,5,40,16,0xccccee
        grid_text 13,10,0x2222ff,new_label
        grid_text 60,10,0x2222ff,fox_label
        lea     eax,[r15+'0']
        mov     [clue],al
        mov     byte [clue+1],0
        grid_text 72,10,0x2222ff,clue
        grid_text 78,10,0x2222ff,total_label
        grid_text 115,10,0x2222ff,moves_label
        mov     eax,[moves]
        lea     rdi,[count_text]
        call    format_decimal
        grid_text 127,10,0x2222ff,count_text
        mov     r12d,5
.lines:
        canvas_box r12d,30,1,161,0x33
        lea     esi,[r12+25]
        canvas_box 5,esi,161,1,0x33
        add     r12d,20
        cmp     r12d,165
        jbe     .lines
        xor     r12d,r12d
.cell:
        mov     eax,r12d
        shr     eax,3
        imul    eax,20*CLIENT_W
        mov     edx,r12d
        and     edx,7
        imul    edx,20
        add     eax,edx
        lea     r13,[frame+4*(36*CLIENT_W+11)]
        lea     r13,[r13+rax*4]
        mov     r8,r13
        bt      [marked],r12
        jnc     .hint
        lea     rsi,[fox]
        mov     ebx,0x227722
        call    draw_text6
        jmp     .reveal
.hint:
        bt      [opened],r12
        jnc     .reveal
        lea     rsi,[sight]
        mov     rax,[rsi+r12*8]
        and     rax,[hidden]
        mov     dl,'0'
.count:
        test    rax,rax
        jz      .show
        lea     rcx,[rax-1]
        and     rax,rcx
        inc     dl
        jmp     .count
.show:
        mov     [clue],dl
        lea     rsi,[clue]
        mov     ebx,0x2222ff
        call    draw_text6
.reveal:
        cmp     dword [result],0
        jge     .next
        bt      [hidden],r12
        jnc     .next
        lea     r8,[r13+4*(2*CLIENT_W+2)]
        lea     rsi,[fox]
        mov     ebx,0xff2222
        call    draw_text6
.next:
        inc     r12d
        cmp     r12d,64
        jb      .cell
        cmp     dword [result],0
        je      .present
        jl      .lost
        lea     r12,[victory]
        lea     r13,[frame+4*(200*CLIENT_W+36)]
        mov     ebx,0x227722
        jmp     .banner
.lost:
        lea     r12,[defeat]
        lea     r13,[frame+4*(200*CLIENT_W+20)]
        mov     ebx,0xff2222
.banner:
        mov     ebp,3
.bold:
        mov     rsi,r12
        mov     r8,r13
        call    draw_text6
        add     r13,4
        dec     ebp
        jnz     .bold
.present:
        call    present_canvas
.wait:
        call    grid_wait
        jc      .new
        sub     ebx,5
        cmp     ebx,160
        jae     .wait
        lea     ecx,[rax-5]
        cmp     ecx,16
        jae     .grid
        test    edx,POLL_PRESS
        jz      .wait
        cmp     ebx,40
        jb      .new
        jmp     .wait
.grid:
        cmp     dword [result],0
        jne     .wait
        sub     eax,30
        cmp     eax,160
        jae     .wait
        mov     esi,edx
        mov     ecx,20
        xor     edx,edx
        div     ecx
        mov     edi,eax
        mov     eax,ebx
        xor     edx,edx
        div     ecx
        lea     eax,[rax+rdi*8]
        and     esi,POLL_PRESS or POLL_RIGHT_PRESS
        cmp     esi,POLL_PRESS
        jne     .mark
        bt      [marked],rax
        jc      .wait
        btc     [opened],rax
        jmp     .changed
.mark:
        cmp     esi,POLL_RIGHT_PRESS
        jne     .wait
        bt      [opened],rax
        jc      .wait
        btc     [marked],rax
        jc      .unmark
        dec     r15d
        jnz     .changed
        mov     rax,[marked]
        cmp     rax,[hidden]
        mov     eax,1
        je      .finish
        neg     eax
.finish:
        mov     [result],eax
        jmp     .changed
.unmark:
        inc     r15d
.changed:
        inc     dword [moves]
        jmp     .draw

caption db 'FoxHunt v0.2 by Albom'
.end:
new_label db 'New',0
fox_label db 'F:',0
total_label db '/4',0
moves_label db 'M:',0
fox db 'F',0
victory db 'V I C T O R Y !',0
defeat db 'G A M E   O V E R !',0

; One bit per visible square. The four lines share the centre only once.
align 8
sight:
repeat 64
        x0 = (%-1) mod 8
        y0 = (%-1) shr 3
        visible = 0
        repeat 64
                dx0 = (%-1) mod 8 - x0
                dy0 = ((%-1) shr 3) - y0
                if dx0 = 0 | dy0 = 0 | dx0 = dy0 | dx0 = -dy0
                        visible = visible or (1 shl (%-1))
                end if
        end repeat
        dq visible
end repeat
