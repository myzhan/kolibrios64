; Native port of macgub's 3D shaking waved spiral.
WINDOW_CLIENT_WIDTH = 616
WINDOW_CLIENT_HEIGHT = 420
DEMO_X = 100
DEMO_Y = 100
include '../common/rgb-demo.inc'

EYE_X = CLIENT_W/2
EYE_Y = CLIENT_H/2
DEPTH = 200
ELLIPSE_SUM = 90
PROFILE_POINTS = 2*(ELLIPSE_SUM-10)+1

virtual at RGB_DATA_END
profile rd PROFILE_POINTS
angle rd 1
angle_rad dd ?
depth rd 1
bend rd 1
semi_height rd 1
x_center rd 1
y_center rd 1
x_step rd 1
y_step rd 1
height_step rd 1
end virtual

main:
        set_native_caption title
        mov     dword [semi_height],20
        mov     dword [x_center],200
        mov     dword [y_center],200
        mov     dword [x_step],1
        mov     dword [y_step],1
        mov     dword [height_step],1
.paint:
        call    render_spiral
        call    present_canvas
        call    advance_spiral
        mov     eax,SYS_WAIT_EVENT
        mov     edi,EVENT_KEY
        mov     esi,3
        syscall
        test    eax,eax
        js      quit
        jz      .paint
        mov     eax,SYS_READ_KEY
        syscall
        cmp     edx,1
        jne     .paint
        jmp     quit

render_spiral:
        xor     eax,eax
        lea     rdi,[frame]
        mov     ecx,CLIENT_W*CLIENT_H
        rep     stosd
        lea     r13,[frame]
        lea     r15,[profile]

        ; Each depth slice shares the same ellipse. Cache the rounded
        ; vertical offset for every horizontal position once per frame.
        mov     eax,ELLIPSE_SUM
        sub     eax,[semi_height]
        mov     r14d,eax
        cvtsi2sd xmm4,eax
        cvtsi2sd xmm5,dword [semi_height]
        mov     ecx,eax
        neg     ecx
        xor     esi,esi
.profile:
        cvtsi2sd xmm0,ecx
        divsd   xmm0,xmm4
        mulsd   xmm0,xmm0
        movsd   xmm1,[one]
        subsd   xmm1,xmm0
        sqrtsd  xmm1,xmm1
        mulsd   xmm1,xmm5
        cvtsd2si eax,xmm1
        mov     [r15+rsi*4],eax
        inc     esi
        inc     ecx
        cmp     ecx,r14d
        jle     .profile
        lea     r14d,[r14d*2+1]

        fldpi
        fidiv   dword [angle_divisor]
        fimul   dword [angle]
        fstp    dword [angle_rad]
        mov     dword [depth],0
.slice:
        fldpi
        fidiv   dword [wave_divisor]
        fimul   dword [depth]
        fadd    dword [angle_rad]
        fsin
        fimul   dword [wave_amplitude]
        fistp   dword [bend]

        mov     eax,[depth]
        imul    r11d,eax,724
        shr     r11d,10
        add     eax,DEPTH
        cvtsi2sd xmm6,eax
        movsd   xmm7,[eye_distance]
        divsd   xmm7,xmm6               ; perspective scale, 200/(200+depth)

        mov     r12d,[x_center]
        add     r12d,[bend]
        sub     r12d,EYE_X
        mov     ebx,[y_center]
        add     ebx,20-EYE_Y
        xor     ecx,ecx
.point:
        lea     eax,[r12d+ecx]
        cvtsi2sd xmm0,eax
        mulsd   xmm0,xmm7
        addsd   xmm0,[eye_x_coord]
        cvtsd2si edi,xmm0
        add     edi,r11d
        cmp     edi,CLIENT_W
        jae     .next
        mov     esi,[r15+rcx*4]
        mov     eax,ebx
        sub     eax,esi
        call    plot_side
        lea     eax,[rbx+rsi]
        call    plot_side
.next:
        inc     ecx
        cmp     ecx,r14d
        jb      .point
        inc     dword [depth]
        cmp     dword [depth],DEPTH
        jb      .slice
        ret

plot_side:
        cvtsi2sd xmm0,eax
        mulsd   xmm0,xmm7
        addsd   xmm0,[eye_y_coord]
        cvtsd2si eax,xmm0
        sub     eax,r11d
        cmp     eax,CLIENT_H
        jae     .skip
        imul    eax,CLIENT_W
        add     eax,edi
        mov     dword [r13+rax*4],0xffffff
.skip:
        ret

macro oscillate coordinate, direction, low, high
        local check_high, step
        cmp     dword [coordinate],low
        jne     check_high
        mov     dword [direction],1
        jmp     step
check_high:
        cmp     dword [coordinate],high
        jne     step
        mov     dword [direction],-1
step:
        mov     eax,[direction]
        add     [coordinate],eax
end macro

advance_spiral:
        inc     dword [angle]
        cmp     dword [angle],360
        jb      .vector
        mov     dword [angle],0
.vector:
        oscillate x_center, x_step, 55, 250
        oscillate y_center, y_step, 195, 205
        oscillate semi_height, height_step, 10, 60
        ret

title db '3D shaking waved spiral'
.end:
angle_divisor dd 20
wave_divisor dd 30
wave_amplitude dd 60
eye_distance dq 200.0
eye_x_coord dq 308.0
eye_y_coord dq 210.0
one dq 1.0
