; Native port of Life Screen by Mike Hibbett, with the ASCL random seed.
WINDOW_CLIENT_WIDTH = 512
WINDOW_CLIENT_HEIGHT = 512
DEMO_X = 50
DEMO_Y = 50
include '../common/rgb-demo.inc'

PITCH = CLIENT_W + 2
GRID_BYTES = PITCH * (CLIENT_H + 2)
TICKS = 5

virtual at RGB_DATA_END
seed1 rw 1
seed2 rw 1
cells_a rb GRID_BYTES
cells_b rb GRID_BYTES
end virtual

main:
        set_native_caption title
        lea     r12, [cells_a]
        lea     r13, [cells_b]
        call    seed_field
        call    paint_generation
.wait:
        mov     eax, SYS_WAIT_EVENT
        mov     edi, EVENT_KEY
        mov     esi, TICKS
        syscall
        test    eax, eax
        js      quit
        jz      .grow
        mov     eax, SYS_READ_KEY
        syscall
        cmp     edx, 1
        je      quit
        test    edx, 0x80               ; a release does not advance Life
        jnz     .wait
.grow:
        call    advance_generation
        call    paint_generation
        jmp     .wait

seed_field:
        lea     rsi, [seed_cells]
        mov     ecx, 5
.seed_row:
        lodsd
        mov     byte [r12 + rax], 1
        mov     byte [r12 + rax - 130], 1
        loop    .seed_row

        ; The original randomizer seeded byte offsets in a packed BGR
        ; surface. Positions landing on its blue channel are live cells.
        mov     word [seed1], 0x4321
        mov     word [seed2], 0x1234
        mov     r14d, 20000
.random:
        mov     ecx, 30000
        call    ascl_random
        lea     eax, [rax*8 + 512*460]
        xor     edx, edx
        mov     ebx, 30000
        div     ebx
        lea     eax, [rdx*8 + 512*460]
        xor     edx, edx
        mov     ebx, 3
        div     ebx
        test    edx, edx
        jnz     .next
        mov     ebx, eax
        and     eax, CLIENT_W - 1
        shr     ebx, 9
        imul    ebx, PITCH
        lea     eax, [rax + rbx + PITCH + 1]
        mov     byte [r12 + rax], 1
.next:
        dec     r14d
        jnz     .random
        ret

; Each grid has a permanent dead border. Count eight neighbors in 16
; independent byte lanes, then apply B3/S23 and exchange the two grids.
macro add_neighbors offset
        movdqu  xmm1, [rsi + offset]
        paddb   xmm0, xmm1
end macro

advance_generation:
        lea     rsi, [r12 + PITCH + 1]
        lea     rdi, [r13 + PITCH + 1]
        movdqa  xmm2, dqword [two]
        movdqa  xmm3, dqword [three]
        movdqa  xmm4, dqword [one]
        mov     r8d, CLIENT_H
.row:
        mov     ecx, CLIENT_W / 16
.group:
        movdqu  xmm0, [rsi - PITCH - 1]
        add_neighbors -PITCH
        add_neighbors -PITCH + 1
        add_neighbors -1
        add_neighbors 1
        add_neighbors PITCH - 1
        add_neighbors PITCH
        add_neighbors PITCH + 1
        movdqa  xmm5, xmm0
        pcmpeqb xmm0, xmm3
        pand    xmm0, xmm4
        pcmpeqb xmm5, xmm2
        movdqu  xmm1, [rsi]
        pand    xmm5, xmm1
        por     xmm0, xmm5
        movdqu  [rdi], xmm0
        add     rsi, 16
        add     rdi, 16
        dec     ecx
        jnz     .group
        add     rsi, 2
        add     rdi, 2
        dec     r8d
        jnz     .row
        xchg    r12, r13
        ret

paint_generation:
        lea     rsi, [r12 + PITCH + 1]
        lea     rdi, [frame]
        mov     r8d, CLIENT_H
.row:
        mov     ecx, CLIENT_W
.pixel:
        movzx   eax, byte [rsi]
        neg     al                     ; blue live cells on black
        stosd
        inc     rsi
        dec     ecx
        jnz     .pixel
        add     rsi, 2
        dec     r8d
        jnz     .row
        jmp     present_canvas

include '../common/ascl-random.inc'

title db 'Life Screen'
.end:
seed_cells dd 121*PITCH+201, 121*PITCH+202, 122*PITCH+201, 122*PITCH+200, 123*PITCH+201
align 16
one   db 16 dup 1
two   db 16 dup 2
three db 16 dup 3
