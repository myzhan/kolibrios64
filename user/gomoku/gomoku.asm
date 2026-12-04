; Port of programs/games/gomoku. The stock player scores every unblocked
; five-cell line with 4/20/100/500 weights and a 17:16 attack preference.
WINDOW_CLIENT_WIDTH = 308
WINDOW_CLIENT_HEIGHT = 328
DEMO_X = 100
DEMO_Y = 100
include '../common/rgb-demo.inc'
N = 19
CELLS = N*N
virtual at RGB_DATA_END
board rb CELLS
align 4
x_value rd CELLS
o_value rd CELLS
seed1 rw 1
seed2 rw 1
turn rd 1
result rd 1
autoplay rd 1
best_cell rd 1
best_score rd 1
open_lines rd 1
end virtual

main:
        set_native_caption caption
        mov     eax, SYS_SYSTEM
        mov     edi, SYSTEM_TIME
        syscall
        mov     [seed1], ax
        shr     eax, 16
        mov     [seed2], ax
.new:
        lea     rdi, [board]
        xor     eax, eax
        mov     ecx, CELLS
        rep stosb
        mov     [result], eax
        mov     [autoplay], eax
        mov     dword [turn], 1
        call    evaluate
.draw:
        call    paint
.wait:
        mov     edi, EVENT_MASK
        mov     rsi, EVENT_FOREVER
        cmp     dword [autoplay], 0
        je      .event
        mov     esi, 1
.event:
        mov     eax, SYS_WAIT_EVENT
        syscall
        test    eax, EVENT_KEY
        jnz     .key
        test    eax, EVENT_POINTER
        jnz     .pointer
        jmp     .computer
.key:
        mov     eax, SYS_READ_KEY
        syscall
        test    edx, 0x80
        jnz     .wait
        cmp     al, 'n'
        je      .new
        cmp     al, 'a'
        je      .auto
        jmp     .wait
.pointer:
        mov     edi, POLL_CLIENT
        mov     eax, SYS_POLL
        syscall
        test    edx, POLL_PRESS
        jz      .wait
        movzx   ebx, ax
        shr     eax, 16
        cmp     eax, 20
        jae     .board
        sub     eax, 3
        cmp     eax, 13
        jae     .wait
        lea     eax, [rbx-3]
        cmp     eax, 41
        jb      .new
        sub     ebx, 50
        cmp     ebx, 41
        jae     .wait
.auto:
        cmp     dword [result], 0
        jne     .wait
        mov     dword [autoplay], 1
        jmp     .computer
.board:
        cmp     dword [result], 0
        jne     .wait
        cmp     dword [autoplay], 0
        jne     .wait
        sub     ebx, 1
        cmp     ebx, N*16
        jae     .wait
        sub     eax, 20
        cmp     eax, N*16
        jae     .wait
        shr     eax, 4
        shr     ebx, 4
        imul    eax, N
        add     eax, ebx
        lea     rdi, [board]
        cmp     byte [rdi+rax], 0
        jne     .wait
        call    move
        cmp     dword [result], 0
        jne     .draw
.computer:
        call    find_move
        cmp     eax, -1
        je      .tie
        call    move
        jmp     .draw
.tie:
        mov     dword [result], 2
        mov     dword [autoplay], 0
        jmp     .draw

move:
        lea     rdi, [board]
        mov     edx, [turn]
        mov     [rdi+rax], dl
        call    evaluate
        xor     dword [turn], 3
        ret

find_move:
        mov     dword [best_cell], -1
        mov     dword [best_score], -1
        lea     r11, [board]
        cmp     byte [r11+10*N+10], 0
        jne     .scan
        mov     dword [best_cell], 10*N+10
        mov     dword [best_score], 4
.scan:
        lea     r12, [x_value]
        lea     r13, [o_value]
        cmp     dword [turn], 1
        je      .start
        xchg    r12, r13
.start:
        xor     r14d, r14d
.next:
        cmp     byte [r11+r14], 0
        jne     .skip
        mov     ecx, 4
        call    ascl_random
        mov     edx, [r12+r14*4]
        imul    edx, 17
        shr     edx, 4
        add     edx, [r13+r14*4]
        add     edx, eax
        cmp     edx, [best_score]
        jle     .skip
        mov     [best_score], edx
        mov     [best_cell], r14d
.skip:
        inc     r14d
        cmp     r14d, CELLS
        jb      .next
        mov     eax, [best_cell]
        ret

; Inspect each of the 1020 five-cell segments once. Recomputing their small
; sums also handles new games and victories on the outermost cells.
evaluate:
        lea     rdi, [x_value]
        mov     ecx, 2*CELLS
        xor     eax, eax
        rep stosd
        mov     [open_lines], eax
        lea     r12, [board]
        lea     r15, [directions]
        mov     r14d, 4
.direction:
        movsx   ebp, byte [r15]
        movsx   ebx, byte [r15+1]
        imul    r13d, ebx, N
        add     r13d, ebp
        xor     r8d, r8d
.row:
        xor     r9d, r9d
.column:
        lea     eax, [r9+rbp*4]
        cmp     eax, N
        jae     .next
        lea     eax, [r8+rbx*4]
        cmp     eax, N
        jae     .next
        imul    esi, r8d, N
        add     esi, r9d
        mov     edi, esi
        xor     eax, eax
        xor     edx, edx
        mov     ecx, 5
.count:
        cmp     byte [r12+rdi], 1
        jne     .other
        inc     eax
        jmp     .step
.other:
        cmp     byte [r12+rdi], 2
        jne     .step
        inc     edx
.step:
        add     edi, r13d
        loop    .count
        test    edx, edx
        jz      .crosses
        test    eax, eax
        jnz     .next
        mov     eax, edx
        lea     r10, [o_value]
        jmp     .rate
.crosses:
        lea     r10, [x_value]
.rate:
        inc     dword [open_lines]
        cmp     eax, 5
        je      .win
        test    eax, eax
        jz      .next
        lea     rdi, [weights]
        mov     edx, [rdi+rax*4]
        mov     ecx, 5
.score:
        add     [r10+rsi*4], edx
        add     esi, r13d
        loop    .score
.next:
        inc     r9d
        cmp     r9d, N
        jb      .column
        inc     r8d
        cmp     r8d, N
        jb      .row
        add     r15, 2
        dec     r14d
        jnz     .direction
        cmp     dword [open_lines], 0
        jne     .done
        mov     dword [result], 2
        jmp     .stop
.win:
        mov     ecx, 5
.red:
        add     byte [r12+rsi], 2
        add     esi, r13d
        loop    .red
        mov     dword [result], 1
.stop:
        mov     dword [autoplay], 0
.done:
        ret

paint:
        canvas_box 0,0,CLIENT_W,CLIENT_H,0xffffff
        xor     ebp, ebp
.grid:
        imul    edi, ebp, 16
        inc     edi
        canvas_box edi,20,1,16*N+1,0xa0a0a0
        imul    esi, ebp, 16
        add     esi, 20
        canvas_box 1,esi,16*N+1,1,0xa0a0a0
        inc     ebp
        cmp     ebp, N
        jbe     .grid
        lea     rsi, [buttons]
        lea     r8, [frame+(5*CLIENT_W+7)*4]
        xor     ebx, ebx
        call    draw_text6
        cmp     dword [result], 0
        je      .pieces
        lea     rsi, [game_over]
        cmp     dword [result], 1
        je      .message
        lea     rsi, [tie]
.message:
        lea     r8, [frame+(6*CLIENT_W+100)*4]
        mov     ebx, 0x0000ff
        call    draw_text6
.pieces:
        lea     rsi, [board]
        xor     r12d, r12d
.row:
        xor     r13d, r13d
.cell:
        lodsb
        test    al, al
        jz      .next
        lea     rdi, [piece_x]
        mov     ecx, 0x4ba010
        test    al, 1
        jnz     .colour
        lea     rdi, [piece_o]
        mov     ecx, 0x00459a
.colour:
        cmp     al, 2
        jbe     .render
        mov     ecx, 0xff0000
.render:
        imul    eax, r12d, 16*CLIENT_W
        mov     edx, r13d
        shl     edx, 4
        add     eax, edx
        lea     r8, [frame+(25*CLIENT_W+6)*4]
        lea     r8, [r8+rax*4]
        mov     ebp, 7
.glyph:
        mov     al, [rdi]
        inc     rdi
        xor     edx, edx
.bit:
        shl     al, 1
        jnc     .bit_next
        mov     [r8+rdx*4], ecx
.bit_next:
        inc     edx
        cmp     edx, 7
        jb      .bit
        add     r8, STRIDE
        dec     ebp
        jnz     .glyph
.next:
        inc     r13d
        cmp     r13d, N
        jb      .cell
        inc     r12d
        cmp     r12d, N
        jb      .row
        jmp     present_canvas

include '../common/ascl-random.inc'
include '../common/text6.inc'
font6 file '../charsets/fonts/cp866-6x9.raw'
directions db 1,0,1,1,1,-1,0,1
weights dd 0,4,20,100,500
piece_x db 0x82,0x44,0x28,0x10,0x28,0x44,0x82
piece_o db 0x7c,0x82,0x82,0x82,0x82,0x82,0x7c
caption db 'Gomoku'
.end:
buttons db 'New     Auto',0
game_over db 'Game over',0
tie db 'Tie game',0
