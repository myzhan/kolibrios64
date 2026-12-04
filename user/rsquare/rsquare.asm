; Red Square by Vladimir Privalov and Willow. Original 49x49 torus and levels.
WINDOW_CLIENT_WIDTH = 408
WINDOW_CLIENT_HEIGHT = 406
DEMO_X = 100
DEMO_Y = 100
include '../common/rgb-demo.inc'
SIDE = 49
CELLS = SIDE*SIDE
PLAY = -1
NEXT_LEVEL = 0
LOST = 1
WON = 2
PAUSED = 3
HELP = 4
virtual at RGB_DATA_END
board rb CELLS
scratch rb CELLS
neighbors rw CELLS*8
level_pos rq 1
level_no rd 1
mode rd 1
locked rd 1
captured rd 1
cross_pos rd 1
rng rd 1
title rb 64
end virtual

main:
        call    build_neighbors
        rdtsc
        xor     eax, edx
        mov     [rng], eax
.reset:
        lea     rax, [levels]
        mov     [level_pos], rax
        mov     dword [level_no], 0
.load:
        call    load_level
.draw:
        call    paint
.wait:
        mov     rsi, EVENT_FOREVER
        cmp     dword [mode], PLAY
        jne     .event
        mov     esi, [level_no]
        shr     esi, 1
        neg     esi
        add     esi, 20
        imul    esi, 10
.event:
        mov     edi, EVENT_MASK
        mov     eax, SYS_WAIT_EVENT
        syscall
        test    al, EVENT_KEY
        jnz     .key
        test    al, EVENT_POINTER
        jnz     .pointer
        jmp     .step
.pointer:
        mov     edi, POLL_CLIENT
        mov     eax, SYS_POLL
        syscall
        test    edx, POLL_PRESS
        jz      .wait
        cmp     dword [mode], PLAY
        je      .wait
        movzx   ecx, ax
        sub     ecx, 352
        cmp     ecx, 35
        jae     .wait
        shr     eax, 16
        sub     eax, 350
        cmp     eax, 15
        jae     .wait
        jmp     .accept
.key:
        mov     eax, SYS_READ_KEY
        syscall
        test    dl, 0x80
        jnz     .wait
        cmp     dl, 1
        je      .accept
        cmp     al, 13
        je      .accept
        cmp     dword [mode], PLAY
        jne     .wait
        cmp     al, 'p'
        je      .pause
        cmp     al, 'h'
        je      .help
        cmp     al, ' '
        je      .step
        cmp     dword [locked], 0
        jne     .wait
        xor     ecx, ecx
        cmp     dl, 0x4b
        je      .move
        inc     ecx
        cmp     dl, 0x50
        je      .move
        inc     ecx
        cmp     dl, 0x48
        je      .move
        inc     ecx
        cmp     dl, 0x4d
        jne     .wait
.move:
        call    move_red
.step:
        call    evolve
        jmp     .draw
.pause:
        mov     dword [mode], PAUSED
        jmp     .draw
.help:
        mov     dword [mode], HELP
        jmp     .draw
.accept:
        mov     eax, [mode]
        cmp     eax, NEXT_LEVEL
        je      .load
        cmp     eax, LOST
        je      .reset
        cmp     eax, WON
        je      .reset
        mov     dword [mode], PLAY
        jmp     .draw

; Each cell has the four cardinal and four diagonal destinations in stock order.
build_neighbors:
        xor     r12d, r12d
        lea     rdi, [neighbors]
        lea     rsi, [offsets]
.cell:
        mov     eax, r12d
        xor     edx, edx
        mov     ecx, SIDE
        div     ecx
        xor     ebx, ebx
.direction:
        movsx   r8d, byte [rsi+rbx*2]
        movsx   r9d, byte [rsi+rbx*2+1]
        add     r8d, edx
        add     r9d, eax
        lea     ecx, [r8+SIDE]
        test    r8d, r8d
        cmovs   r8d, ecx
        lea     ecx, [r9+SIDE]
        test    r9d, r9d
        cmovs   r9d, ecx
        lea     ecx, [r8-SIDE]
        cmp     r8d, SIDE
        cmovae  r8d, ecx
        lea     ecx, [r9-SIDE]
        cmp     r9d, SIDE
        cmovae  r9d, ecx
        imul    r9d, SIDE
        add     r8d, r9d
        mov     [rdi], r8w
        add     rdi, 2
        inc     ebx
        cmp     ebx, 8
        jb      .direction
        inc     r12d
        cmp     r12d, CELLS
        jb      .cell
        ret

random:
        mov     eax, [rng]
        sub     eax, 0x43ab45b5
        ror     eax, 1
        xor     eax, 0x32c4324f
        ror     eax, 1
        mov     [rng], eax
        ret

load_level:
        inc     dword [level_no]
        mov     dword [locked], 0
        mov     dword [captured], 0
        mov     dword [mode], PLAY
        call    random
        xor     edx, edx
        mov     ecx, CELLS
        div     ecx
        mov     [cross_pos], edx
        mov     rsi, [level_pos]
        movzx   eax, word [rsi]
        mov     edx, eax
        and     edx, 0x7fff
        add     rdx, rsi
        mov     [level_pos], rdx
        shr     eax, 15
        add     rsi, 2
        lea     rdi, [board]
.run:
        cmp     rsi, rdx
        jae     .caption
        movzx   ecx, byte [rsi]
        inc     rsi
        test    ecx, ecx
        jz      .red
        mov     ebx, ecx
        rep     stosb
        cmp     ebx, 255
        je      .run
        xor     al, 1
        jmp     .run
.red:
        mov     word [rdi], 0x0202
        add     rdi, 2
        xor     al, 1
        jmp     .run
.caption:
        lea     rsi, [caption]
        lea     rdi, [title]
        mov     ecx, caption.end-caption
        rep     movsb
        mov     eax, [level_no]
        mov     ecx, 10
        xor     edx, edx
        div     ecx
        add     al, '0'
        add     dl, '0'
        mov     byte [title+19], al
        mov     byte [title+20], dl
        lea     rsi, [title]
        mov     edx, caption.end-caption
        mov     edi, SYSTEM_WINDOW_TITLE
        mov     eax, SYS_SYSTEM
        syscall
        ret

move_red:
        lea     r8, [neighbors]
        lea     r8, [r8+rcx*2]
        lea     r9, [board]
        lea     r10, [scratch]
        mov     rdi, r10
        mov     ecx, CELLS
        xor     eax, eax
        rep     stosb
        xor     ebx, ebx
.cell:
        cmp     byte [r9+rbx], 2
        jne     .next
        mov     byte [r9+rbx], 0
        movzx   eax, word [r8]
        mov     byte [r10+rax], 2
.next:
        add     r8, 16
        inc     ebx
        cmp     ebx, CELLS
        jb      .cell
        xor     ebx, ebx
.overlay:
        cmp     byte [r10+rbx], 2
        jne     .skip
        mov     byte [r9+rbx], 2
.skip:
        inc     ebx
        cmp     ebx, CELLS
        jb      .overlay
        ret

evolve:
        lea     r8, [neighbors]
        lea     r9, [board]
        lea     r10, [scratch]
        xor     ebx, ebx
        xor     r12d, r12d               ; new black population
        xor     r13d, r13d               ; new red population
.cell:
        xor     ecx, ecx
        xor     edi, edi
        xor     esi, esi
.count:
        movzx   eax, word [r8+rcx*2]
        movzx   eax, byte [r9+rax]
        cmp     eax, 1
        sete    dl
        movzx   edx, dl
        add     edi, edx
        cmp     eax, 2
        sete    dl
        movzx   edx, dl
        add     esi, edx
        inc     ecx
        cmp     ecx, 8
        jb      .count
        lea     ecx, [rdi+rsi]
        mov     al, [r9+rbx]
        cmp     ecx, 2
        je      .store
        xor     eax, eax
        cmp     ecx, 3
        jne     .store
        cmp     esi, edi
        setae   al
        inc     al
.store:
        mov     [r10+rbx], al
        cmp     al, 2
        jne     .black
        inc     r13d
        jmp     .next
.black:
        add     r12d, eax
.next:
        add     r8, 16
        inc     ebx
        cmp     ebx, CELLS
        jb      .cell
        mov     rdi, r9
        mov     rsi, r10
        mov     ecx, CELLS
        rep     movsb
        cmp     r13d, r12d
        ja      .won
        test    r13d, r13d
        jz      .lost
        mov     dword [locked], 1
        cmp     r13d, 4
        jne     .cross
        lea     r8, [neighbors]
        xor     ebx, ebx
.square:
        cmp     byte [r9+rbx], 2
        jne     .more
        movzx   eax, word [r8+2]          ; down
        movzx   ecx, word [r8+6]          ; right
        movzx   edx, word [r8+14]         ; down-right
        cmp     byte [r9+rax], 2
        jne     .more
        cmp     byte [r9+rcx], 2
        jne     .more
        cmp     byte [r9+rdx], 2
        jne     .more
        mov     dword [locked], 0
        jmp     .cross
.more:
        add     r8, 16
        inc     ebx
        cmp     ebx, CELLS
        jb      .square
.cross:
        call    random
        xor     edx, edx
        mov     ecx, 9
        div     ecx
        mov     eax, [cross_pos]
        cmp     edx, 8
        je      .capture
        shr     edx, 1
        shl     eax, 4
        lea     r8, [neighbors]
        add     r8, rax
        movzx   eax, word [r8+rdx*2]
        mov     [cross_pos], eax
.capture:
        cmp     byte [r9+rax], 2
        jne     .clear
        inc     dword [captured]
        cmp     dword [captured], 2
        jb      .done
.won:
        mov     dword [mode], NEXT_LEVEL
        mov     rsi, [level_pos]
        cmp     word [rsi], 0
        jne     .done
        mov     dword [mode], WON
        ret
.clear:
        mov     dword [captured], 0
.done:
        ret
.lost:
        mov     dword [mode], LOST
        ret

include 'draw.inc'
include '../common/text6.inc'
font6 file '../charsets/fonts/cp866-6x9.raw'
offsets db -1,0, 0,1, 0,-1, 1,0, -1,-1, 1,-1, -1,1, 1,1
levels file 'rlevels.bin'
caption db 'Red Square - Level 00    h - Help,  p - Pause'
.end:
