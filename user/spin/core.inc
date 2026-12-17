; Adapted from Fabrice Bellard TinyGL for K64. See user/tinygl/LICENCE.
; Generated native x86-64 assembly.
        align 8
demo_LCPI0_0:
        dq 0xbff0000000000000
demo_LCPI0_1:
        dq 0x3ff0000000000000
demo_LCPI0_2:
        dq 0x4014000000000000
demo_LCPI0_3:
        dq 0x402e000000000000
reshape:
        push rbp
        mov rbp, rsp
        mov ecx, esi
        mov edx, edi
        xor edi, edi
        xor esi, esi
        call glViewport
        mov edi, 5889
        call glMatrixMode
        call glLoadIdentity
        movsd xmm0, qword[demo_LCPI0_0]
        movsd xmm1, qword[demo_LCPI0_1]
        movsd xmm4, qword[demo_LCPI0_2]
        movsd xmm5, qword[demo_LCPI0_3]
        movaps xmm2, xmm0
        movaps xmm3, xmm1
        call glFrustum
        mov edi, 5888
        pop rbp
        jmp glMatrixMode
key:
        cmp edi, 57348
        je demo_LBB1_2
        xor eax, eax
        ret
demo_LBB1_2:
        push rbp
        mov rbp, rsp
        xor edi, edi
        call exit
        align 4
demo_LCPI2_0:
        dd 0xc1200000
demo_LCPI2_1:
        dd 0x3f800000
draw:
        push rbp
        mov rbp, rsp
        mov edi, 16384
        call glClear
        call glPushMatrix
        movss xmm2, dword[demo_LCPI2_0]
        xorps xmm0, xmm0
        xorps xmm1, xmm1
        call glTranslatef
        movss xmm0, dword[demo_LCPI2_1]
        movaps xmm1, xmm0
        movaps xmm2, xmm0
        call glScalef
        xorps xmm1, xmm1
        movss xmm0, dword[Xstep]
        ucomiss xmm0, xmm1
        jne demo_LBB2_1
        jnp demo_LBB2_2
demo_LBB2_1:
        movss xmm0, dword[Xrot]
        movss xmm1, dword[demo_LCPI2_1]
        xorps xmm2, xmm2
        jmp demo_LBB2_4
demo_LBB2_2:
        movss xmm0, dword[Ystep]
        ucomiss xmm0, xmm1
        jne demo_LBB2_3
        jnp demo_LBB2_5
demo_LBB2_3:
        movss xmm0, dword[Yrot]
        movss xmm2, dword[demo_LCPI2_1]
demo_LBB2_4:
        xorps xmm3, xmm3
demo_LBB2_6:
        call glRotatef
        mov edi, dword[Object]
        call glCallList
        call glPopMatrix
        call glFlush
        pop rbp
        jmp tkSwapBuffers
demo_LBB2_5:
        movss xmm0, dword[Zrot]
        movss xmm3, dword[demo_LCPI2_1]
        xorps xmm2, xmm2
        jmp demo_LBB2_6
        align 4
demo_LCPI3_0:
        dd 0x43b40000
idle:
        push rbp
        mov rbp, rsp
        movss xmm2, dword[Xstep]
        addss xmm2, dword[Xrot]
        movss dword[Xrot], xmm2
        movss xmm0, dword[Ystep]
        addss xmm0, dword[Yrot]
        movss dword[Yrot], xmm0
        movss xmm1, dword[Zstep]
        addss xmm1, dword[Zrot]
        movss dword[Zrot], xmm1
        ucomiss xmm2, dword[demo_LCPI3_0]
        jae demo_LBB3_1
        ucomiss xmm0, dword[demo_LCPI3_0]
        jae demo_LBB3_3
        ucomiss xmm1, dword[demo_LCPI3_0]
        jb demo_LBB3_7
        lea rax, [Xstep]
        lea rcx, [Zrot]
        lea rdx, [Zstep]
        jmp demo_LBB3_6
demo_LBB3_1:
        lea rdx, [Xstep]
        lea rcx, [Xrot]
        lea rax, [Ystep]
        jmp demo_LBB3_6
demo_LBB3_3:
        lea rax, [Zstep]
        lea rcx, [Yrot]
        lea rdx, [Ystep]
demo_LBB3_6:
        and dword[rdx], 0
        and dword[rcx], 0
        mov dword[rax], 1084227584
demo_LBB3_7:
        pop rbp
        jmp draw
        align 4
demo_LCPI4_0:
        dd 0x3f800000
demo_LCPI4_1:
        dd 0x3f000000
demo_LCPI4_2:
        dd 0xbecccccd
demo_LCPI4_3:
        dd 0xbf000000
demo_LCPI4_4:
        dd 0xbf800000
demo_LCPI4_5:
        dd 0x3ecccccd
init:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        push 1
        pop r14
        mov edi, r14d
        call glGenLists
        mov ebx, eax
        mov edi, eax
        mov esi, 4864
        call glNewList
        push 2
        pop r15
        mov edi, r15d
        call glBegin
        movss xmm0, dword[demo_LCPI4_0]
        movaps xmm1, xmm0
        movaps xmm2, xmm0
        call glColor3f
        movss xmm1, dword[demo_LCPI4_1]
        movss xmm2, dword[demo_LCPI4_2]
        movss xmm0, dword[demo_LCPI4_0]
        call glVertex3f
        xorps xmm1, xmm1
        xorps xmm2, xmm2
        movss xmm0, dword[demo_LCPI4_0]
        call glColor3f
        movss xmm1, dword[demo_LCPI4_3]
        movss xmm0, dword[demo_LCPI4_0]
        movss xmm2, dword[demo_LCPI4_2]
        call glVertex3f
        xorps xmm0, xmm0
        xorps xmm2, xmm2
        movss xmm1, dword[demo_LCPI4_0]
        call glColor3f
        movss xmm0, dword[demo_LCPI4_4]
        movss xmm1, dword[demo_LCPI4_3]
        movss xmm2, dword[demo_LCPI4_2]
        call glVertex3f
        xorps xmm0, xmm0
        xorps xmm1, xmm1
        movss xmm2, dword[demo_LCPI4_0]
        call glColor3f
        movss xmm0, dword[demo_LCPI4_4]
        movss xmm1, dword[demo_LCPI4_1]
        movss xmm2, dword[demo_LCPI4_2]
        call glVertex3f
        call glEnd
        movss xmm0, dword[demo_LCPI4_0]
        movaps xmm1, xmm0
        movaps xmm2, xmm0
        call glColor3f
        mov edi, r15d
        call glBegin
        movss xmm2, dword[demo_LCPI4_5]
        movss xmm0, dword[demo_LCPI4_0]
        movss xmm1, dword[demo_LCPI4_1]
        call glVertex3f
        movss xmm0, dword[demo_LCPI4_0]
        movss xmm1, dword[demo_LCPI4_3]
        movss xmm2, dword[demo_LCPI4_5]
        call glVertex3f
        movss xmm0, dword[demo_LCPI4_4]
        movss xmm1, dword[demo_LCPI4_3]
        movss xmm2, dword[demo_LCPI4_5]
        call glVertex3f
        movss xmm0, dword[demo_LCPI4_4]
        movss xmm1, dword[demo_LCPI4_1]
        movss xmm2, dword[demo_LCPI4_5]
        call glVertex3f
        call glEnd
        mov edi, r14d
        call glBegin
        movss xmm0, dword[demo_LCPI4_0]
        movss xmm1, dword[demo_LCPI4_1]
        movss xmm2, dword[demo_LCPI4_2]
        call glVertex3f
        movss xmm0, dword[demo_LCPI4_0]
        movss xmm1, dword[demo_LCPI4_1]
        movss xmm2, dword[demo_LCPI4_5]
        call glVertex3f
        movss xmm0, dword[demo_LCPI4_0]
        movss xmm1, dword[demo_LCPI4_3]
        movss xmm2, dword[demo_LCPI4_2]
        call glVertex3f
        movss xmm0, dword[demo_LCPI4_0]
        movss xmm1, dword[demo_LCPI4_3]
        movss xmm2, dword[demo_LCPI4_5]
        call glVertex3f
        movss xmm0, dword[demo_LCPI4_4]
        movss xmm1, dword[demo_LCPI4_3]
        movss xmm2, dword[demo_LCPI4_2]
        call glVertex3f
        movss xmm0, dword[demo_LCPI4_4]
        movss xmm1, dword[demo_LCPI4_3]
        movss xmm2, dword[demo_LCPI4_5]
        call glVertex3f
        movss xmm0, dword[demo_LCPI4_4]
        movss xmm1, dword[demo_LCPI4_1]
        movss xmm2, dword[demo_LCPI4_2]
        call glVertex3f
        movss xmm0, dword[demo_LCPI4_4]
        movss xmm1, dword[demo_LCPI4_1]
        movss xmm2, dword[demo_LCPI4_5]
        call glVertex3f
        call glEnd
        call glEndList
        mov dword[Object], ebx
        mov edi, 1029
        call glCullFace
        mov edi, 3024
        call glDisable
        mov edi, 7424
        call glShadeModel
        and dword[Zrot], 0
        and dword[Yrot], 0
        and dword[Xrot], 0
        and dword[Zstep], 0
        mov dword[Xstep], 1084227584
        and dword[Ystep], 0
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
main:
        push rbp
        mov rbp, rsp
        lea rdx, [demo_L_str]
        pop rbp
        jmp ui_loop
demo_L_str:
        db 115,112,105,110,0
align 16
demo_initial:
demo_initial_end:
align 8
demo_constructors:
demo_constructors_end:
virtual at demo_bss
        align 4
Xstep:
        rb 4
        align 4
Xrot:
        rb 4
        align 4
Ystep:
        rb 4
        align 4
Yrot:
        rb 4
        align 4
Zrot:
        rb 4
        align 4
Object:
        rb 4
        align 4
Zstep:
        rb 4
align 16
demo_rw:
        rb demo_initial_end - demo_initial
demo_end = $
end virtual
