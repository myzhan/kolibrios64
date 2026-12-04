; Tiny ray tracer by Maciej Guba, adapted for the native x86-64 window ABI.
WINDOW_CLIENT_WIDTH = 500
WINDOW_CLIENT_HEIGHT = 500
DEMO_X = 100
DEMO_Y = 100
include '../common/rgb-demo.inc'
XRES = CLIENT_W
YRES = CLIENT_H
MAX_LIGHTS = 6
MAX_SPHERES = 4

virtual at RGB_DATA_END
align 16
surface: rd 4
surface_without_d: rd 4
nearest_sphere: rd 4
light rd MAX_LIGHTS * 4
sphere rd MAX_SPHERES * 4
nearest_radius rd 1
smalest_t rd 1
sin rd 1
cos rd 1
deg_counter rw 1
end virtual

main:
        movaps  xmm0, [initial_surface]
        movaps  [surface], xmm0
.paint:
        xor     eax, eax
        lea     rdi, [frame]
        mov     ecx, XRES*YRES
        rep     stosd
        add     [deg_counter], 1
        cmp     [deg_counter], 360
        jne     @f
        mov     [deg_counter], 0
@@:
        fninit
        fld     [one_deg]
        fimul   [deg_counter]
        fsincos
        fstp    [sin]
        fstp    [cos]

        mov     ecx, MAX_SPHERES  ;MAX_LIGHTS

        lea     rsi, [non_rot_sphere]

        lea     rdi, [sphere]
.rotary:

        fld     dword[rsi]
        fsub    [xo]
        fmul    [cos]
        fld     dword[rsi+8]
        fsub    [zo]
        fmul    [sin]
        fchs
        faddp
        fadd    [xo]  ; top of stack - new 'x'
        fstp    dword[rdi]

        fld     dword[rsi+8]
        fsub    [zo]
        fmul    [cos]
        fld     dword[rsi]
        fsub    dword[xo]
        fmul    [sin]
        faddp
        fadd    [zo]
        fstp    dword[rdi+8]
        mov     eax, [rsi+4]
        mov     [rdi+4], eax
        mov     dword[rdi+12], 0.0

        add     rsi, 12
        add     rdi, 16
        sub     ecx, 1
        jnz     .rotary

        mov     ecx, MAX_LIGHTS

        lea     rsi, [non_rot_light]

        lea     rdi, [light]
.rotary_lights:

        fld     dword[rsi]
        fsub    [xo]
        fmul    [cos]
        fld     dword[rsi+4]
        fsub    [yo]
        fmul    [sin]
        fchs
        faddp
        fadd    [xo]  ; top of stack - new 'x'
        fstp    dword[rdi]

        fld     dword[rsi]
        fsub    [xo]
        fmul    [sin]
        fchs
        fld     dword[rsi+4]
        fsub    dword[yo]
        fmul    [cos]
        faddp
        fadd    [yo]
        fstp    dword[rdi+4]
        mov     eax, [rsi+8]
        mov     [rdi+8], eax
        mov     dword[rdi+12], 0.0

        add     rsi, 12
        add     rdi, 16
        sub     ecx, 1
        jnz     .rotary_lights

        call    main_loop
        call    present_canvas
.wait:
        mov     edi, EVENT_KEY
        mov     esi, 3
        mov     eax, SYS_WAIT_EVENT
        syscall
        test    eax, EVENT_KEY
        jz      .paint
        mov     eax, SYS_READ_KEY
        syscall
        jmp     .wait

xo dd 0.5
yo dd 0.5
zo dd 0.5
one_deg dd 0.017453
include 'trace.inc'
include 'scene.inc'
