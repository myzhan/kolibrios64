; Native port of macgub's Waved 3D Form.
WINDOW_CLIENT_WIDTH = 512
WINDOW_CLIENT_HEIGHT = 384
DEMO_X = 100
DEMO_Y = 100
include '../common/rgb-demo.inc'

virtual at RGB_DATA_END
radii rq 299 * 50
degree rd 1
sine rd 1
cosine rd 1
wave_phase rd 1
x rd 1
z rd 1
dx rd 1
dz rd 1
rx rd 1
rz rd 1
height rd 1
end virtual

main:
        fninit
        lea     rdi, [radii]
        mov     dword [x], 1
.radial_row:
        mov     dword [z], 1
.radial:
        fild    dword [x]
        fisub   dword [center_x]
        fidiv   dword [scale]
        fmul    st0, st0
        fild    dword [z]
        fisub   dword [center_z]
        fidiv   dword [scale]
        fmul    st0, st0
        faddp   st1, st0
        fsqrt
        fstp    qword [rdi]
        add     rdi, 8
        add     dword [z], 4
        cmp     dword [z], 201
        jb      .radial
        inc     dword [x]
        cmp     dword [x], 300
        jb      .radial_row
.paint:
        fldpi
        fidiv   dword [quarter]
        fimul   dword [degree]
        fst     dword [wave_phase]
        fsincos
        fstp    dword [cosine]
        fstp    dword [sine]
        fld     dword [wave_phase]
        fimul   dword [multiplier]
        fstp    dword [wave_phase]
        xor     eax, eax
        lea     rdi, [frame]
        mov     ecx, CLIENT_W * CLIENT_H
        rep stosd
        lea     rsi, [radii]
        lea     rdi, [frame]
        mov     dword [x], 1
.row:
        mov     eax, [x]
        sub     eax, 160                ; x + 40 translated about the axis at 200
        mov     [dx], eax
        mov     dword [dz], -79
.point:
        fld     qword [rsi]
        add     rsi, 8
        fadd    dword [wave_phase]
        fsin
        fimul   dword [scale]
        fistp   dword [height]
        add     dword [height], 260
        fld     dword [cosine]
        fimul   dword [dx]
        fld     dword [sine]
        fimul   dword [dz]
        fsubp   st1, st0
        fiadd   dword [axis_x]
        fistp   dword [rx]
        fld     dword [sine]
        fimul   dword [dx]
        fld     dword [cosine]
        fimul   dword [dz]
        faddp   st1, st0
        fiadd   dword [axis_z]
        fistp   dword [rz]
        fild    dword [rz]
        fmul    dword [projection]
        fld     st0
        fchs
        fiadd   dword [height]
        fistp   dword [height]
        fiadd   dword [rx]
        fistp   dword [rx]
        mov     eax, [height]
        dec     eax
        cmp     eax, CLIENT_H
        jae     .skip
        mov     edx, [rx]
        cmp     edx, CLIENT_W
        jae     .skip
        shl     eax, 9
        add     eax, edx
        mov     dword [rdi + rax*4], 0xffffff
.skip:
        add     dword [dz], 4
        cmp     dword [dz], 121
        jl      .point
        inc     dword [x]
        cmp     dword [x], 300
        jb      .row
        call    present_canvas
        inc     dword [degree]
        cmp     dword [degree], 360
        jb      .wait
        mov     dword [degree], 0
.wait:
        mov     edi, EVENT_KEY
        mov     esi, 2
        mov     eax, SYS_WAIT_EVENT
        syscall
        test    eax, EVENT_KEY
        jz      .paint
        mov     eax, SYS_READ_KEY
        syscall
        cmp     edx, 1
        jne     .wait
        jmp     quit

center_x dd 150
center_z dd 100
axis_x dd 200
axis_z dd 80
quarter dd 90
scale dd 20
multiplier dd 12
projection dd 0.707
