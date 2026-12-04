; SPDX-License-Identifier: GPL-2.0-only
; Native port of the KolibriOS MoveBack demo.
WINDOW_CLIENT_WIDTH = 590
WINDOW_CLIENT_HEIGHT = 400
DEMO_X = 100
DEMO_Y = 100
DEMO_PERIOD = 1
include '../common/indexed-demo.inc'

virtual at DEMO_DATA_END
sine_table rw 256
phase rd 1
end virtual

initialize:
        fninit
        lea     rdi, [palette]
        xor     ecx, ecx
.palette:
        mov     eax, ecx
        shr     eax, 2
        imul    eax, 0x010101
        stosd
        inc     ecx
        cmp     ecx, 256
        jb      .palette

        ; Match the original single-precision angle accumulator.
        sub     rsp, 8
        mov     dword [rsp], 0
        lea     rdi, [sine_table]
        mov     ecx, 256
.angle:
        fld     dword [rsp]
        fld     st0
        fsin
        fmul    dword [amplitude]
        fistp   word [rdi]
        fadd    dword [angle_step]
        fstp    dword [rsp]
        add     rdi, 2
        dec     ecx
        jnz     .angle
        add     rsp, 8

advance:
        inc     dword [phase]
        movzx   ecx, byte [phase]
        lea     rsi, [sine_table]
        movsx   edx, word [rsi + rcx*2]
        add     cl, cl
        movsx   ebx, word [rsi + rcx*2]
        add     ebx, CLIENT_W - 1
        add     edx, CLIENT_H - 1
        lea     rdi, [indices]
        mov     r8d, CLIENT_H
.row:
        mov     eax, ebx
        mov     ecx, CLIENT_W
.pixel:
        ; The source's 256x256 tile contains x XOR y. Its sampling
        ; coordinates decrease in both dimensions while output advances.
        mov     r9d, eax
        xor     r9b, dl
        mov     [rdi], r9b
        inc     rdi
        dec     eax
        dec     ecx
        jnz     .pixel
        dec     edx
        dec     r8d
        jnz     .row
        ret

amplitude dd 128.0
angle_step dd 0.0245436926066
