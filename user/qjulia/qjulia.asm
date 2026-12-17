; SPDX-License-Identifier: NOASSERTION
; Original renderer by randall, ported to KolibriOS and MenuetOS64 by macgub.
; Preserve the packed SSE2 distance estimator, ray marcher and lighting.

WINDOW_CLIENT_WIDTH = 800
WINDOW_CLIENT_HEIGHT = 600
DEMO_X = 50
DEMO_Y = 50
include '../common/rgb-demo.inc'

main:
        and     rsp, -16
        set_native_caption title
        lea     r14, [frame]
        xor     r13d, r13d
.row:
        xor     r12d, r12d
.pixel:
        cvtsi2ss xmm0, r12d
        divss   xmm0, [g_ImgWidth]
        subss   xmm0, [g_0_5]
        addss   xmm0, xmm0
        mulss   xmm0, [g_Aspect]
        cvtsi2ss xmm1, r13d
        divss   xmm1, [g_ImgHeight]
        subss   xmm1, [g_0_5]
        addss   xmm1, xmm1
        call    ComputeColor
        maxss   xmm0, [g_0_0]
        minss   xmm0, [g_1_0]
        mulss   xmm0, [g_255_0]
        cvttss2si eax, xmm0
        imul    eax, 0x010101
        mov     [r14], eax
        add     r14, 4
        inc     r12d
        cmp     r12d, CLIENT_W
        jb      .pixel
        inc     r13d
        test    r13d, 15
        jnz     .next
        call    read_escape
.next:
        cmp     r13d, CLIENT_H
        jb      .row
        call    present_canvas
.wait:
        mov     eax, SYS_WAIT_EVENT
        mov     edi, EVENT_KEY
        mov     rsi, EVENT_FOREVER
        syscall
        test    eax, eax
        js      quit
        call    read_escape
        jmp     .wait

read_escape:
        mov     eax, SYS_READ_KEY
        syscall
        cmp     edx, 1
        je      quit
        ret

title db 'qjulia'
.end:

macro shuf d*,s*,z*,y*,x*,w*
        shufps  d,s,(z shl 6) or (y shl 4) or (x shl 2) or w
end macro

macro length4
        mulps   xmm0,xmm0
        movaps  xmm1,xmm0
        movaps  xmm2,xmm0
        movaps  xmm3,xmm0
        shufps  xmm0,xmm0,0x00
        shufps  xmm1,xmm1,0x55
        shufps  xmm2,xmm2,0xaa
        shufps  xmm3,xmm3,0xff
        addps   xmm0,xmm1
        addps   xmm2,xmm3
        addps   xmm0,xmm2
        sqrtps  xmm0,xmm0
end macro

macro normalize3
        movaps  xmm3,xmm0
        mulps   xmm0,xmm0
        movaps  xmm1,xmm0
        movaps  xmm2,xmm0
        shufps  xmm0,xmm0,0x00
        shufps  xmm1,xmm1,0x55
        shufps  xmm2,xmm2,0xaa
        addps   xmm0,xmm1
        addps   xmm0,xmm2
        rsqrtps xmm0,xmm0
        mulps   xmm0,xmm3
end macro

macro cross
        movaps  xmm2,xmm0
        movaps  xmm3,xmm1
        shuf    xmm0,xmm0,3,0,2,1
        shuf    xmm1,xmm1,3,1,0,2
        shuf    xmm2,xmm2,3,1,0,2
        shuf    xmm3,xmm3,3,0,2,1
        mulps   xmm0,xmm1
        mulps   xmm2,xmm3
        subps   xmm0,xmm2
end macro

macro dot3
        mulps   xmm0,xmm1
        movaps  xmm1,xmm0
        movaps  xmm2,xmm0
        shufps  xmm0,xmm0,0x00
        shufps  xmm1,xmm1,0x55
        shufps  xmm2,xmm2,0xaa
        addps   xmm0,xmm1
        addps   xmm0,xmm2
end macro

macro dot4
        mulps   xmm0,xmm1
        movaps  xmm1,xmm0
        movaps  xmm2,xmm0
        movaps  xmm3,xmm0
        shufps  xmm0,xmm0,0x00
        shufps  xmm1,xmm1,0x55
        shufps  xmm2,xmm2,0xaa
        shufps  xmm3,xmm3,0xff
        addps   xmm0,xmm1
        addps   xmm2,xmm3
        addps   xmm0,xmm2
end macro

macro qsq
        movaps  xmm3,xmm0
        movaps  xmm4,xmm0
        movaps  xmm1,xmm0
        dot3
        shufps  xmm3,xmm3,0xff
        movaps  xmm5,xmm3
        mulps   xmm3,xmm3
        subps   xmm3,xmm0   ; r.___w
        mulps   xmm4,xmm5
        addps   xmm4,xmm4   ; r.xyz_
        andps   xmm3,dqword [g_ClearXYZ]
        andps   xmm4,dqword [g_ClearW]
        orps    xmm3,xmm4
        movaps  xmm0,xmm3
end macro

macro qmul
        movaps  xmm6,xmm0 ; q1.xyzw
        movaps  xmm7,xmm1 ; q2.xyzw
        dot3
        movaps  xmm4,xmm6
        movaps  xmm5,xmm7
        shufps  xmm4,xmm4,0xff ; q1.wwww
        shufps  xmm5,xmm5,0xff ; q2.wwww
        movaps  xmm1,xmm4
        mulps   xmm1,xmm5
        subps   xmm1,xmm0
        andps   xmm1,dqword [g_ClearXYZ]
        movaps  xmm8,xmm1        ; r.000w
        movaps  xmm0,xmm6
        movaps  xmm1,xmm7
        cross
        mulps   xmm7,xmm4
        mulps   xmm6,xmm5
        addps   xmm6,xmm7
        addps   xmm0,xmm6
        andps   xmm0,dqword [g_ClearW]
        orps    xmm0,xmm8
end macro

macro logss
        maxss   xmm0,[g_MinNormPos]
        movss   xmm1,[g_1_0]
        movd    edx,xmm0
        andps   xmm0,dqword [g_InvMantMask]
        orps    xmm0,xmm1
        movaps  xmm4,xmm0
        subss   xmm0,xmm1
        addss   xmm4,xmm1
        shr     edx,23
        rcpss   xmm4,xmm4
        mulss   xmm0,xmm4
        addss   xmm0,xmm0
        movaps  xmm2,xmm0
        mulss   xmm0,xmm0
        sub     edx,0x7f
        movss   xmm4,[g_log_p0]
        movss   xmm6,[g_log_q0]
        mulss   xmm4,xmm0
        movss   xmm5,[g_log_p1]
        mulss   xmm6,xmm0
        movss   xmm7,[g_log_q1]
        addss   xmm4,xmm5
        addss   xmm6,xmm7
        movss   xmm5,[g_log_p2]
        mulss   xmm4,xmm0
        movss   xmm7,[g_log_q2]
        mulss   xmm6,xmm0
        addss   xmm4,xmm5
        movss   xmm5,[g_log_c0]
        addss   xmm6,xmm7
        cvtsi2ss xmm1,edx
        mulss   xmm0,xmm4
        rcpss   xmm6,xmm6
        mulss   xmm0,xmm6
        mulss   xmm0,xmm2
        mulss   xmm1,xmm5
        addss   xmm0,xmm2
        addss   xmm0,xmm1
end macro

; Distance estimate from quaternion iteration and its derivative.
QJuliaDist:
        Z       equ rbp-16
        Zp      equ rbp-32
        NormZ   equ rbp-36
        NormZp  equ rbp-40
        push    rbp
        mov     rbp,rsp
        sub     rsp,64
        ; init Z and Zp
        andps   xmm0,dqword [g_ClearW]
        shuf    xmm0,xmm0,0,3,2,1
        movups  [Z],xmm0
        movaps  xmm1,dqword [g_UnitW]
        movups  [Zp],xmm1
        ; iterate
        mov     ecx,10
.Iterate:
        ; compute and update Zp
        movups  xmm0,dqword [Z]
        movups  xmm1,dqword [Zp]
        qmul
        addps   xmm0,xmm0
        movups  [Zp],xmm0
        ; compute and update Z
        movups  xmm0,dqword [Z]
        qsq
        addps   xmm0,dqword [g_Quat]
        movups  [Z],xmm0
; check if squared length of Z is greater than g_EscapeThreshold,
        ; break the loop if it is
        movaps  xmm1,xmm0
        dot4
        movss   xmm1,[g_EscapeThreshold]
        cmpltss xmm1,xmm0
        movd    eax,xmm1
        cmp     eax,0xffffffff
        je      .IterateEnd
        ; continue the loop
        sub     ecx,1
        test    ecx,ecx
        jnz     .Iterate
.IterateEnd:
        movups  xmm0,dqword [Z]
        length4
        movss   [NormZ],xmm0
        movups  xmm0,dqword [Zp]
        length4
        movss   [NormZp],xmm0
        movss   xmm0,[NormZ]
        logss
        divss   xmm0,[NormZp]
        mulss   xmm0,[NormZ]
        mulss   xmm0,[g_0_5]
        shufps  xmm0,xmm0,0x00
        mov     rsp,rbp
        pop     rbp
        ret

; Scene distance is the minimum of the Julia set and the plane at y = -1.
Map:
        sub     rsp, 24
        movaps  [rsp], xmm0
        call    QJuliaDist
        minps   xmm0, dqword [g_255_0]
        movaps  xmm1, dqword [rsp]
        shufps  xmm1, xmm1, 0x55
        addps   xmm1, dqword [g_1_0]
        minps   xmm0, xmm1
        add     rsp, 24
        ret

; March the primary ray. Return -1.0 for unobstructed background.
CastRay:
        push    rbp
        mov     rbp,rsp
        sub     rsp,128
        ; init stack variables
        movaps  [rbp - 16],xmm0
        movaps  [rbp - 32],xmm1
        xorps   xmm0,xmm0
        movaps  [rbp - 48],xmm0
.March:
        ; find distance to the nearest object
        movaps  xmm0,dqword [rbp - 32]
        mulps   xmm0,dqword [rbp - 48]
        addps   xmm0,dqword [rbp - 16]
        call    Map
        ; return if distance is less than g_HitDist
        movaps  xmm1,xmm0
        cmpltps xmm1,dqword [g_HitDist]
        movd    eax,xmm1
        cmp     eax,0xffffffff
        je      .Hit
        ; increment T with distance to the nearest object
        movaps  xmm1,dqword [rbp - 48]
        addps   xmm1,xmm0
        movaps  [rbp - 48],xmm1
        ; continue loop only if distance is less than g_MaxDist
        cmpltps xmm1,dqword [g_MaxDist]
        movd    eax,xmm1
        cmp     eax,0xffffffff
        je      .March
        xorps   xmm0,xmm0
        subps   xmm0,dqword [g_1_0]
        movaps  [rbp - 48],xmm0
.Hit:
        movaps  xmm0,dqword [rbp - 48]
        mov     rsp,rbp
        pop     rbp
        ret

; March toward a light and estimate soft visibility.
CastShadowRay:
        R       equ rbp-48
        push    rbp
        mov     rbp,rsp
        sub     rsp,128
        ; init stack variables
        movaps  [rbp - 16],xmm0
        movaps  [rbp - 32],xmm1
        movaps  xmm0,dqword [g_0_01]
        movaps  [rbp - 64],xmm0
        movaps  xmm0,dqword [g_1_0]
        movups  [R],xmm0
.March:
        ; find distance to the nearest object
        movaps  xmm0,dqword [rbp - 32]
        mulps   xmm0,dqword [rbp - 64]
        addps   xmm0,dqword [rbp - 16]
        call    Map
        ; return 0.0 if distance is less than g_ShadowHitDist
        movaps  xmm1,xmm0
        cmpltps xmm1,dqword [g_ShadowHitDist]
        movd    eax,xmm1
        cmp     eax,0xffffffff
        je      .Hit
        ; compute R
        movaps  xmm1,xmm0
        rcpps   xmm2,dqword [rbp - 64]
        mulps   xmm1,xmm2
        mulps   xmm1,dqword [g_ShadowSoftness]
        movups  xmm2,dqword [R]
        minps   xmm2,xmm1
        movups  [R],xmm2
        ; increment T with distance to the nearest object
        movaps  xmm1,dqword [rbp - 64]
        addps   xmm1,xmm0
        movaps  [rbp - 64],xmm1
        ; continue loop only if distance is less than g_ShadowMaxDist
        cmpltps xmm1,dqword [g_ShadowMaxDist]
        movd    eax,xmm1
        cmp     eax,0xffffffff
        je      .March
        ; return (R,R,R,R)
        movups  xmm0,dqword [R]
        mov     rsp,rbp
        pop     rbp
        ret
.Hit:
        ; return (0,0,0,0)
        xorps   xmm0,xmm0
        mov     rsp,rbp
        pop     rbp
        ret

; Estimate the surface normal by central differences.
ComputeNormal:
        P       equ rbp-16
        N       equ rbp-32
        push    rbp
        mov     rbp,rsp
        sub     rsp,128
        movups  [P],xmm0
        mov     dword [N+12],0
        ; compute x coordinate
        addps   xmm0,dqword [g_NormalDX]
        call    Map
        movss   [N+0],xmm0
        movups  xmm0,dqword [P]
        subps   xmm0,dqword [g_NormalDX]
        call    Map
        movss   xmm1,[N+0]
        subss   xmm1,xmm0
        movss   [N+0],xmm1
        ; compute y coordinate
        movups  xmm0,dqword [P]
        addps   xmm0,dqword [g_NormalDY]
        call    Map
        movss   [N+4],xmm0
        movups  xmm0,dqword [P]
        subps   xmm0,dqword [g_NormalDY]
        call    Map
        movss   xmm1,[N+4]
        subss   xmm1,xmm0
        movss   [N+4],xmm1
        ; compute z coordinate
        movups  xmm0,dqword [P]
        addps   xmm0,dqword [g_NormalDZ]
        call    Map
        movss   [N+8],xmm0
        movups  xmm0,dqword [P]
        subps   xmm0,dqword [g_NormalDZ]
        call    Map
        movss   xmm1,[N+8]
        subss   xmm1,xmm0
        movss   [N+8],xmm1
        ; normalize
        movups  xmm0,dqword [N]
        normalize3
        mov     rsp,rbp
        pop     rbp
        ret

; Five ambient-occlusion samples and two soft-shadowed lights.
Shade:
        C       equ rbp-64
        NdotL   equ rbp-80
        L       equ rbp-96
        Temp    equ rbp-144
        Idx     equ rbp-148
        push    rbp
        mov     rbp,rsp
        sub     rsp,256
        movaps  [rbp - 16],xmm0
        movaps  [rbp - 32],xmm1
;
; AO
        ;
        xorps   xmm0,xmm0
        movaps  [rbp - 128],xmm0
        movaps  xmm0,dqword [g_10_0]
        movaps  [rbp - 112],xmm0
        mov     dword [Idx],0
.AOLoop:
        cvtsi2ss xmm0,dword [Idx]
        shufps  xmm0,xmm0,0x00
        mulps   xmm0,xmm0
        mulps   xmm0,dqword [g_0_015]
        addps   xmm0,dqword [g_0_01]
        movups  [Temp],xmm0
        mulps   xmm0,dqword [rbp - 32]
        addps   xmm0,dqword [rbp - 16]
        call    Map
        movups  xmm1,dqword [Temp]
        subps   xmm1,xmm0
        mulps   xmm1,dqword [rbp - 112]
        movaps  xmm0,dqword [rbp - 128]
        addps   xmm0,xmm1
        movaps  [rbp - 128],xmm0
        movaps  xmm0,dqword [rbp - 112]
        mulps   xmm0,dqword [g_0_5]
        movaps  [rbp - 112],xmm0
        add     dword [Idx],1
        cmp     dword [Idx],5
        jne     .AOLoop
        movaps  xmm0,dqword [rbp - 128]
        maxps   xmm0,dqword [g_0_0]
        minps   xmm0,dqword [g_1_0]
        movaps  xmm1,dqword [g_1_0]
        subps   xmm1,xmm0
        movaps  [rbp - 128],xmm1
;
; Light0 Contribution
;
        ; compute light vector and "N dot L" value
        movaps  xmm0,dqword [g_L0Pos]
        subps   xmm0,dqword [rbp - 16]
        normalize3
        movups  [L],xmm0
        movups  xmm1,dqword [N]
        dot3
        movups  [NdotL],xmm0
        ; cast shadow ray
        movaps  xmm0,dqword [rbp - 16]
        movups  xmm1,dqword [L]
        call    CastShadowRay
        movups  xmm1,dqword [NdotL]
        mulps   xmm0,xmm1
        mulps   xmm0,dqword [g_0_6]
        addps   xmm0,dqword [g_0_4]
        maxps   xmm0,dqword [g_0_0]
        mulps   xmm0,dqword [g_0_7]
        movups  [C],xmm0
;
; Light1 Contribution
;
        ; compute light vector and "N dot L" value
        movaps  xmm0,dqword [g_L1Pos]
        subps   xmm0,dqword [rbp - 16]
        normalize3
        movups  [L],xmm0
        movaps  xmm1,dqword [rbp - 32]
        dot3
        movups  [NdotL],xmm0
        ; cast shadow ray
        movaps  xmm0,dqword [rbp - 16]
        movups  xmm1,dqword [L]
        call    CastShadowRay
        movups  xmm1,dqword [NdotL]
        mulps   xmm0,xmm1
        mulps   xmm0,dqword [g_0_6]
        addps   xmm0,dqword [g_0_4]
        maxps   xmm0,dqword [g_0_0]
        mulps   xmm0,dqword [g_0_3]
        movups  xmm1,dqword [C]
        addps   xmm0,xmm1
        mulps   xmm0,dqword [rbp - 128]
        mov     rsp,rbp
        pop     rbp
        ret

; Construct the viewing ray and shade its first surface hit.
ComputeColor:
        P       equ rbp-80
        N       equ rbp-96
        push    rbp
        mov     rbp,rsp
        sub     rsp,128
        ; save function parameters on the stack
        shufps  xmm0,xmm0,0x00
        shufps  xmm1,xmm1,0x00
        movaps  [rbp - 32],xmm0
        movaps  [rbp - 48],xmm1
        ; compute z axis
        xorps   xmm0,xmm0
        subps   xmm0,dqword [g_CamPos]
        normalize3
        movaps  xmm7,xmm0
        ; compute x axis
        movaps  xmm0,dqword [g_UnitY]
        movaps  xmm1,xmm7
        cross
        normalize3
        movaps  xmm6,xmm0
        ; compute y axis
        movaps  xmm0,xmm7
        movaps  xmm1,xmm6
        cross
        normalize3
        ; compute ray direction
        mulps   xmm0,dqword [rbp - 48]
        mulps   xmm6,dqword [rbp - 32]
        movaps  xmm1,xmm7
        mulps   xmm1,dqword [g_0_5]
        addps   xmm7,xmm1
        addps   xmm0,xmm6
        addps   xmm0,xmm7
        normalize3
        movaps  [rbp - 64],xmm0
        ; cast ray
        movaps  xmm0,dqword [g_CamPos]
        movaps  xmm1,dqword [rbp - 64]
        call    CastRay
        ; return if there is no intersection
        movaps  xmm1,xmm0
        cmpltps xmm0,dqword [g_0_0]
        movd    eax,xmm0
        cmp     eax,0xffffffff
        je      .Return
        ; compute intersection point
        movaps  xmm0,dqword [rbp - 64]
        mulps   xmm0,xmm1
        addps   xmm0,dqword [g_CamPos]
        movups  [P],xmm0
        ; compute normal vector
        call    ComputeNormal
        movups  [N],xmm0
        ; shade
        movups  xmm0,dqword [P]
        movups  xmm1,dqword [N]
        call    Shade
.Return:
        mov     rsp,rbp
        pop     rbp
        ret

align 4
g_Aspect dd 1.777
g_ImgWidth dd 800.0
g_ImgHeight dd 600.0
g_EscapeThreshold dd 16.0
g_MinNormPos dd 0x00800000
g_log_p0 dd -0.789580278884799154124
g_log_p1 dd 16.3866645699558079767
g_log_p2 dd -64.1409952958715622951
g_log_q0 dd -35.6722798256324312549
g_log_q1 dd 312.093766372244180303
g_log_q2 dd -769.691943550460008604
g_log_c0 dd 0.693147180559945

align 16
g_InvMantMask dd 4 dup (not 0x7f800000)
g_0_0 dd 4 dup 0.0
g_0_5 dd 4 dup 0.5
g_1_0 dd 4 dup 1.0
g_255_0  dd 4 dup 255.0
g_ShadowSoftness dd 4 dup 128.0
g_10_0 dd 4 dup 10.0
g_0_6 dd 4 dup 0.6
g_0_4 dd 4 dup 0.4
g_0_7 dd 4 dup 0.7
g_0_3 dd 4 dup 0.3
g_0_01 dd 4 dup 0.01
g_0_015  dd 4 dup 0.015
g_CamPos dd 1.2,1.4,1.2,1.0
g_UnitY  dd 0.0,1.0,0.0,0.0
g_UnitW  dd 0.0,0.0,0.0,1.0
g_HitDist dd 4 dup 0.001
g_ShadowHitDist  dd 4 dup 0.0005
g_ShadowMaxDist  dd 4 dup 10.0
g_MaxDist dd 4 dup 40.0
g_NormalDX dd 0.001,0.0,0.0,0.0
g_NormalDY dd 0.0,0.001,0.0,0.0
g_NormalDZ dd 0.0,0.0,0.001,0.0
g_L0Pos  dd 10.0,8.0,-6.0,1.0
g_L1Pos  dd -12.0,19.0,6.0,1.0
g_ClearXYZ dd 0x00000000,0x00000000,0x00000000,0xffffffff
g_ClearW dd 0xffffffff,0xffffffff,0xffffffff,0x00000000
g_Quat dd 0.2,0.0,0.0,-1.0
