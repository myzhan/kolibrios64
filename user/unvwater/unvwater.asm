; SPDX-License-Identifier: GPL-2.0-only
; Native port of Octavio Vega Fernandez's UnvWater, FASM version by Asper.
WINDOW_CLIENT_WIDTH = 590
WINDOW_CLIENT_HEIGHT = 400
DEMO_X = 100
DEMO_Y = 70
DEMO_PERIOD = 2
include '../common/indexed-demo.inc'

initialize:
        lea     rdi, [palette]
        mov     eax, 0x40
.colors:
        stosd
        inc     al
        jnz     .colors
        mov     byte [indices], 1
        jmp     advance

; Update the original 3x3 stencil in scan order. Neighbours wrap
; around the linear image, and preceding cells already hold new values.
advance:
        lea     rdi, [indices]
        xor     esi, esi
        xor     eax, eax
.cell:
        xor     ebx, ebx
        mov     edx, 0x303
        sub     esi, CLIENT_W + 1
.sample:
        test    esi, esi
        jns     .upper
        add     esi, CLIENT_W * CLIENT_H
.upper:
        cmp     esi, CLIENT_W * CLIENT_H
        jl      .sum
        sub     esi, CLIENT_W * CLIENT_H
.sum:
        add     bl, [rdi + rsi]
        adc     bh, ah
        inc     esi
        dec     dh
        jnz     .sample
        mov     dh, 3
        add     esi, CLIENT_W - 3
        dec     dl
        jnz     .sample
        sub     esi, 2 * CLIENT_W - 1
        test    esi, esi
        jns     .center_upper
        add     esi, CLIENT_W * CLIENT_H
.center_upper:
        cmp     esi, CLIENT_W * CLIENT_H
        jl      .update
        sub     esi, CLIENT_W * CLIENT_H
.update:
        mov     al, [rdi + rsi]
        sub     bx, ax
        shl     ax, 2
        sub     bx, ax
        shr     bx, 2
        mov     ax, bx
        shr     ax, 7
        sub     bx, ax
        mov     [rdi + rsi], bl
        inc     esi
        cmp     esi, CLIENT_W * CLIENT_H
        jb      .cell
        ret
