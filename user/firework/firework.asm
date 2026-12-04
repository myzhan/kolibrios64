; SPDX-License-Identifier: GPL-2.0-only
; Native port of the Yaniv Leviathan / Dex / Asper / Diamond Firework demo.
WINDOW_CLIENT_WIDTH = 600
WINDOW_CLIENT_HEIGHT = 400
DEMO_X = 100
DEMO_Y = 70
DEMO_PERIOD = 1
include '../common/indexed-demo.inc'

NUM_PARTS = 150
virtual at DEMO_DATA_END
particles rd NUM_PARTS * 4      ; x, y, vx, vy in 1/64 pixel units
origin_x rd 1
origin_y rd 1
seed rd 1
blur_phase rd 1
end virtual

initialize:
        lea     rdi, [palette]
        xor     eax, eax
.red:
        stosd
        stosd
        add     eax, 0x040000
        and     eax, 0xffffff
        jnz     .red
        mov     eax, 0xfc0000
.white:
        stosd
        stosd
        add     ax, 0x0404
        jnc     .white
        rdtsc
        mov     [seed], eax
        mov     dword [origin_x], 160 * 64
        mov     dword [origin_y], 100 * 64

advance:
        lea     rsi, [particles]
        lea     rdi, [indices]
        mov     ecx, NUM_PARTS
.particle:
        mov     eax, [rsi]
        sar     eax, 6
        sub     eax, 5
        cmp     eax, CLIENT_W - 10
        jae     .spawn
        mov     ebx, [rsi + 4]
        sar     ebx, 6
        sub     ebx, 5
        cmp     ebx, CLIENT_H - 10
        jb      .draw
.spawn:
        rdtsc
        test    al, 31
        jnz     .position
        call    random
        xor     edx, edx
        mov     ebx, CLIENT_W
        div     ebx
        shl     edx, 6
        mov     [origin_x], edx
        call    random
        xor     edx, edx
        mov     ebx, CLIENT_H
        div     ebx
        shl     edx, 6
        mov     [origin_y], edx
.position:
        mov     eax, [origin_x]
        mov     [rsi], eax
        mov     eax, [origin_y]
        mov     [rsi + 4], eax
        call    random
        and     eax, 31
        sub     eax, 15
        mov     [rsi + 8], eax
        call    random
        and     eax, 31
        sub     eax, 15
        mov     [rsi + 12], eax
        jmp     .particle
.draw:
        imul    ebx, CLIENT_W
        add     ebx, eax
        mov     byte [rdi + rbx + 5 * CLIENT_W + 5], 255
        mov     eax, [rsi + 8]
        add     [rsi], eax
        mov     eax, [rsi + 12]
        add     [rsi + 4], eax
        rdtsc
        test    al, 127
        jnz     .next
        inc     dword [rsi + 12]
.next:
        add     rsi, 16
        dec     ecx
        jnz     .particle

        movq    xmm1, qword [ones]
        mov     ecx, CLIENT_W * CLIENT_H / 8
.fade:
        movq    xmm0, qword [rdi]
        psubusb xmm0, xmm1
        movq    qword [rdi], xmm0
        add     rdi, 8
        dec     ecx
        jnz     .fade
        lea     rdi, [indices + CLIENT_W + 8]
        mov     ecx, ((CLIENT_H - 2) * CLIENT_W - 16) / 8
        test    dword [blur_phase], 0x800000
        jnz     .right
.blur:
        movq    xmm0, qword [rdi]
        movq    xmm1, qword [rdi + 1]
        movq    xmm2, qword [rdi - 1]
        movdqa  xmm3, xmm0
        movq    xmm4, qword [rdi - CLIENT_W]
        movq    xmm5, qword [rdi + CLIENT_W]
        pavgb   xmm0, xmm1
        pavgb   xmm3, xmm2
        pavgb   xmm4, xmm5
        pavgb   xmm3, xmm4
        pavgb   xmm0, xmm3
        movq    qword [rdi], xmm0
        add     rdi, 8
        dec     ecx
        jnz     .blur
        rdtsc
        test    al, 1
        jnz     .done
        jmp     .step
.right:
        movq    xmm0, qword [rdi]
        movq    xmm1, qword [rdi + 1]
        movq    xmm2, qword [rdi + CLIENT_W]
        movq    xmm3, qword [rdi + CLIENT_W + 1]
        pavgb   xmm0, xmm1
        pavgb   xmm2, xmm3
        pavgb   xmm0, xmm2
        movq    qword [rdi], xmm0
        add     rdi, 8
        dec     ecx
        jnz     .right
.step:
        add     dword [blur_phase], 0x1000
.done:
        ret

random:
        imul    eax, [seed], 214013
        add     eax, 2531011
        mov     [seed], eax
        shr     eax, 16
        ret
ones dq 0x0101010101010101
