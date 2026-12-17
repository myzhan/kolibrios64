; Adapted from Fabrice Bellard TinyGL for K64. See user/tinygl/LICENCE.
; Generated native x86-64 assembly.
        align 4
demo_LCPI0_0:
        dd 0x3f800000
demo_LCPI0_1:
        dd 0xbf800000
demo_LCPI0_2:
        dd 0xc2b40000
draw:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov edi, 16640
        call glClear
        movss xmm0, dword[demo_LCPI0_0]
        movaps xmm1, xmm0
        movaps xmm2, xmm0
        call glColor3f
        call glPushMatrix
        movss xmm0, dword[demo_LCPI0_1]
        xorps xmm1, xmm1
        xorps xmm2, xmm2
        call glTranslatef
        movss xmm0, dword[Angle]
        xorps xmm1, xmm1
        xorps xmm2, xmm2
        movss xmm3, dword[demo_LCPI0_0]
        call glRotatef
        mov eax, dword[v]
        lea r14, [TexObj]
        mov esi, dword[r14 + 4*rax]
        mov edi, 3553
        call glBindTexture
        mov edi, 3553
        call glEnable
        push 7
        pop rbx
        mov edi, ebx
        call glBegin
        xorps xmm0, xmm0
        xorps xmm1, xmm1
        call glTexCoord2f
        movss xmm0, dword[demo_LCPI0_1]
        movaps xmm1, xmm0
        call glVertex2f
        xorps xmm1, xmm1
        movss xmm0, dword[demo_LCPI0_0]
        call glTexCoord2f
        movss xmm0, dword[demo_LCPI0_0]
        movss xmm1, dword[demo_LCPI0_1]
        call glVertex2f
        movss xmm0, dword[demo_LCPI0_0]
        movaps xmm1, xmm0
        call glTexCoord2f
        movss xmm0, dword[demo_LCPI0_0]
        movaps xmm1, xmm0
        call glVertex2f
        xorps xmm0, xmm0
        movss xmm1, dword[demo_LCPI0_0]
        call glTexCoord2f
        movss xmm0, dword[demo_LCPI0_1]
        movss xmm1, dword[demo_LCPI0_0]
        call glVertex2f
        call glEnd
        mov edi, 3553
        call glDisable
        call glPopMatrix
        call glPushMatrix
        xorps xmm1, xmm1
        xorps xmm2, xmm2
        movss xmm0, dword[demo_LCPI0_0]
        call glTranslatef
        movss xmm0, dword[Angle]
        addss xmm0, dword[demo_LCPI0_2]
        xorps xmm1, xmm1
        xorps xmm3, xmm3
        movss xmm2, dword[demo_LCPI0_0]
        call glRotatef
        push 1
        pop rax
        sub eax, dword[v]
        shl eax, 2
        mov esi, dword[rax + r14]
        mov edi, 3553
        call glBindTexture
        mov edi, 3553
        call glEnable
        mov edi, ebx
        call glBegin
        xorps xmm0, xmm0
        xorps xmm1, xmm1
        call glTexCoord2f
        movss xmm0, dword[demo_LCPI0_1]
        movaps xmm1, xmm0
        call glVertex2f
        xorps xmm1, xmm1
        movss xmm0, dword[demo_LCPI0_0]
        call glTexCoord2f
        movss xmm0, dword[demo_LCPI0_0]
        movss xmm1, dword[demo_LCPI0_1]
        call glVertex2f
        movss xmm0, dword[demo_LCPI0_0]
        movaps xmm1, xmm0
        call glTexCoord2f
        movss xmm0, dword[demo_LCPI0_0]
        movaps xmm1, xmm0
        call glVertex2f
        xorps xmm0, xmm0
        movss xmm1, dword[demo_LCPI0_0]
        call glTexCoord2f
        movss xmm0, dword[demo_LCPI0_1]
        movss xmm1, dword[demo_LCPI0_0]
        call glVertex2f
        call glEnd
        mov edi, 3553
        call glDisable
        call glPopMatrix
        pop rbx
        pop r14
        pop rbp
        jmp tkSwapBuffers
        align 8
demo_LCPI1_0:
        dq 0xc000000000000000
demo_LCPI1_1:
        dq 0x4000000000000000
demo_LCPI1_2:
        dq 0x4018000000000000
demo_LCPI1_3:
        dq 0x4034000000000000
        align 4
demo_LCPI1_4:
        dd 0xc1000000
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
        movsd xmm0, qword[demo_LCPI1_0]
        movsd xmm1, qword[demo_LCPI1_1]
        movsd xmm4, qword[demo_LCPI1_2]
        movsd xmm5, qword[demo_LCPI1_3]
        movaps xmm2, xmm0
        movaps xmm3, xmm1
        call glFrustum
        mov edi, 5888
        call glMatrixMode
        call glLoadIdentity
        movss xmm2, dword[demo_LCPI1_4]
        xorps xmm0, xmm0
        xorps xmm1, xmm1
        pop rbp
        jmp glTranslatef
bind_texture:
        push rbp
        mov rbp, rsp
        push rbx
        sub rsp, 200
        mov ebx, esi
        mov esi, edi
        mov edi, 3553
        call glBindTexture
        movsxd rcx, ebx
        imul rdx, rcx, 12
        lea rax, [bind_texture.color]
        add rax, rdx
        shl rcx, 6
        lea rdx, [bind_texture.texchar]
        add rcx, rdx
        add rcx, 56
        lea rdx, [rbp - 208]
        xor esi, esi
demo_LBB2_1:
        cmp rsi, 8
        je demo_LBB2_9
        mov rdi, rdx
        xor r8d, r8d
demo_LBB2_3:
        cmp r8, 8
        je demo_LBB2_8
        cmp byte[rcx + r8], 0
        je demo_LBB2_6
        mov r10b, byte[rax]
        mov r9b, byte[rax + 4]
        mov byte[rdi], r10b
        xor r10d, r10d
        jmp demo_LBB2_7
demo_LBB2_6:
        mov byte[rdi], -1
        mov r9b, -1
        mov r10b, -1
demo_LBB2_7:
        mov byte[rdi + 1], r9b
        mov byte[rdi + 2], r10b
        inc r8
        add rdi, 3
        jmp demo_LBB2_3
demo_LBB2_8:
        inc rsi
        add rcx, -8
        add rdx, 24
        jmp demo_LBB2_1
demo_LBB2_9:
        sub rsp, 8
        lea rax, [rbp - 208]
        push 3
        pop rdx
        push 8
        pop rcx
        mov edi, 3553
        xor esi, esi
        mov r8d, ecx
        xor r9d, r9d
        push rax
        push 5121
        push 6407
        call glTexImage2D
        add rsp, 32
        mov edi, 3553
        mov esi, 10241
        mov edx, 9728
        call glTexParameteri
        mov edi, 3553
        mov esi, 10240
        mov edx, 9728
        call glTexParameteri
        mov edi, 3553
        mov esi, 10242
        mov edx, 10497
        call glTexParameteri
        mov edi, 3553
        mov esi, 10243
        mov edx, 10497
        call glTexParameteri
        add rsp, 200
        pop rbx
        pop rbp
        ret
init:
        push rbp
        mov rbp, rsp
        mov edi, 2929
        call glEnable
        mov edi, 8960
        mov esi, 8704
        mov edx, 8449
        call glTexEnvi
        mov edi, 3152
        mov esi, 4353
        call glHint
        lea rsi, [TexObj]
        push 2
        pop rdi
        call glGenTextures
        mov edi, dword[TexObj]
        xor esi, esi
        call bind_texture
        mov edi, dword[TexObj+4]
        push 1
        pop rsi
        pop rbp
        jmp bind_texture
        align 4
demo_LCPI4_0:
        dd 0x40000000
idle:
        push rbp
        mov rbp, rsp
        movss xmm0, dword[Angle]
        addss xmm0, dword[demo_LCPI4_0]
        movss dword[Angle], xmm0
        mov eax, dword[cnt]
        inc eax
        mov dword[cnt], eax
        cmp eax, 5
        jne demo_LBB4_2
        and dword[cnt], 0
        xor eax, eax
        cmp dword[v], 0
        sete al
        mov dword[v], eax
demo_LBB4_2:
        pop rbp
        jmp draw
key:
        cmp edi, 57348
        je demo_LBB5_3
        cmp edi, 113
        je demo_LBB5_3
        xor eax, eax
        ret
demo_LBB5_3:
        push rbp
        mov rbp, rsp
        xor edi, edi
        call exit
main:
        push rbp
        mov rbp, rsp
        lea rdx, [demo_L_str]
        pop rbp
        jmp ui_loop
        align 16
bind_texture.color:
        dd 255
        dd 0
        dd 0
        dd 0
        dd 255
        dd 0
        align 16
bind_texture.texchar:
        db 0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,1,1,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,1,0,0,0,0,0,0,1,1,1
        db 10 dup 0
        db 0,0,0,0,0,0,0,0,0,0,0,2,2,0,0,0,0,0,2,0,0,2,0,0,0,0,0,0,0,2,0,0,0,0,0,0,2,0,0,0,0,0,0,2,0,0,0,0,0,0,2,2,2,2
        db 10 dup 0
demo_L_str:
        db 116,101,120,111,98,106,0
align 16
demo_initial:
demo_initial_end:
align 8
demo_constructors:
demo_constructors_end:
virtual at demo_bss
        align 4
Angle:
        rb 4
        align 4
TexObj:
        rb 8
        align 4
v:
        rb 4
        align 4
cnt:
        rb 4
align 16
demo_rw:
        rb demo_initial_end - demo_initial
demo_end = $
end virtual
