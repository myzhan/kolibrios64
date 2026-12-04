; SPDX-License-Identifier: GPL-2.0
; Native port of Tube by Milos Bazelides, KolibriOS adaptation by VT.
WINDOW_CLIENT_WIDTH = 590
WINDOW_CLIENT_HEIGHT = 390
DEMO_X = 100
DEMO_Y = 100
DEMO_PERIOD = 1
DEMO_EXIT_ON_KEY = 1
include '../common/indexed-demo.inc'

virtual at DEMO_DATA_END
angle rt 1
sine rt 1
cosine rt 1
texture_phase rd 1
coord_x rd 1
coord_y rd 1
tex_u rw 1
tex_v rw 1
end virtual

initialize:
        fninit
        fldz
        fstp    tword [angle]
        lea     rdi, [palette]
        xor     eax, eax
        mov     ecx, 256
.palette:
        stosd
        add     eax, 16
        dec     ecx
        jnz     .palette
        jmp     render

advance:
        ; The original blurs each signed intensity after presenting it.
        lea     rdi, [indices]
        mov     ecx, CLIENT_W * CLIENT_H
.blur:
        sar     byte [rdi], 2
        inc     rdi
        dec     ecx
        jnz     .blur

render:
        fld     tword [angle]
        fadd    dword [angle_step]
        fld     st0
        fstp    tword [angle]
        fsincos
        fstp    tword [cosine]
        fstp    tword [sine]
        add     dword [texture_phase], 10 shl 8
        mov     ebx, [texture_phase]
        lea     rdi, [indices]
        mov     dword [coord_y], -(CLIENT_H / 2)
.row:
        mov     dword [coord_x], -(CLIENT_W / 2)
.pixel:
        fild    dword [radius]
        fild    dword [coord_x]
        fild    dword [coord_y]
        ; Rotate (y,x,z) twice using the frame's sine and cosine.
        repeat 2
                fld     tword [sine]
                fld     tword [cosine]
                fld     st2
                fmul    st0, st1
                fld     st4
                fmul    st0, st3
                fsubp   st1, st0
                fxch    st3
                fmulp   st2, st0
                fmulp   st3, st0
                faddp   st2, st0
                fxch    st2
        end repeat
        fld     st1
        fmul    st0, st0
        fld     st1
        fmul    st0, st0
        faddp   st1, st0
        fsqrt
        fdivp   st3, st0
        fpatan
        fimul   word [texture_scale]
        fistp   word [tex_u]
        fimul   word [texture_scale]
        fistp   word [tex_v]
        ; The original packs the low byte of u followed by v.
        movzx   ecx, word [tex_v]
        shl     ecx, 8
        mov     cl, byte [tex_u]
        lea     eax, [ebx + ecx]
        add     al, ah
        test    al, 64
        mov     dl, -5
        jz      .store
        lea     eax, [ebx + ecx*4]
        sub     al, ah
        mov     dl, -16
        jns     .store
        mov     dl, -48
.store:
        add     [rdi], dl
        inc     rdi
        inc     dword [coord_x]
        cmp     dword [coord_x], CLIENT_W / 2
        jl      .pixel
        inc     dword [coord_y]
        cmp     dword [coord_y], CLIENT_H / 2
        jl      .row
        ret

radius dd CLIENT_W / 2
angle_step dd 0x3cc30029
texture_scale dw 41
