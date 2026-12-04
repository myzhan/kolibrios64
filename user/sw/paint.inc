draw_game:
        canvas_box 0,0,CLIENT_W,CLIENT_H,0xffffff
        canvas_box 120,7,70,15,0xc5bdb9
        canvas_box 121,8,68,13,0xffffff
        canvas_box 230,7,70,15,0xc5bdb9
        canvas_box 231,8,68,13,0xffffff
        sea_label 40,12,0,user_label
        sea_label 350,12,0,cpu_label
        sea_label 135,12,0,new_button
        sea_label 240,12,0,auto_button
        cmp     dword [ended],0
        je      .boards
        cmp     dword [sunk_count+4],10
        jne     .cpu_wins
        sea_label 69,12,0xff0000,win_label
        jmp     .boards
.cpu_wins:
        sea_label 372,12,0xff0000,win_label
.boards:
        xor     r15d,r15d
.board:
        imul    r14d,r15d,220
        inc     r14d
        xor     r13d,r13d
.grid:
        imul    ebx,r13d,20
        lea     edi,[r14+rbx]
        canvas_box edi,27,1,201,0xb0b0b0
        lea     esi,[rbx+27]
        canvas_box r14d,esi,201,1,0xb0b0b0
        inc     r13d
        cmp     r13d,10
        jbe     .grid
        xor     r13d,r13d
.row:
        xor     r12d,r12d
.cell:
        imul    eax,r15d,AREA
        imul    edx,r13d,SIDE
        lea     edx,[rdx+r12+SIDE+1]
        add     eax,edx
        lea     rsi,[shots]
        movzx   ebp,byte [rsi+rax]
        test    ebp,ebp
        jnz     .paint
        test    r15d,r15d
        jnz     .next
        lea     rsi,[fleet]
        cmp     byte [rsi+rax],0
        je      .next
        inc     ebp
.paint:
        imul    edi,r12d,20
        add     edi,r14d
        imul    esi,r13d,20
        add     esi,27
        cmp     ebp,MISS
        je      .miss
        push    rdi
        push    rsi
        inc     esi
        inc     edi
        mov     ecx,0x00aa66
        cmp     ebp,1
        je      .square
        mov     ecx,0xff0000
        cmp     ebp,HIT
        je      .square
        mov     ecx,0x555555
.square:
        mov     edx,19
        mov     r8d,19
        call    fill_box
        pop     rsi
        pop     rdi
        cmp     ebp,1
        je      .next
        mov     edx,21
        xor     ecx,ecx
        jmp     .cross
.miss:
        add     edi,7
        add     esi,7
        mov     edx,7
        mov     ecx,0x508cec
.cross:
        imul    esi,STRIDE
        lea     r8,[frame]
        add     r8,rsi
        lea     r8,[r8+rdi*4]
        lea     r9,[r8+rdx*4-4]
.pixel:
        mov     [r8],ecx
        mov     [r9],ecx
        add     r8,STRIDE+4
        add     r9,STRIDE-4
        dec     edx
        jnz     .pixel
.next:
        inc     r12d
        cmp     r12d,10
        jb      .cell
        inc     r13d
        cmp     r13d,10
        jb      .row
        inc     r15d
        cmp     r15d,2
        jb      .board
        jmp     present_canvas

include '../common/text6.inc'
font6 file '../../kernel/desktop/assets/classic-font.raw'
user_label db 'USER',0
cpu_label db 'CPU',0
new_button db 'New',0
auto_button db 'Auto fill',0
win_label db 'Won!',0
