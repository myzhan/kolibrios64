; Adapted from Fabrice Bellard TinyGL for K64. See user/tinygl/LICENCE.
; Generated native x86-64 assembly.
        align 4
demo_LCPI0_0:
        dd 0x3f000000
init:
        push rbp
        mov rbp, rsp
        mov dword[zoom], 8
        call gluNewQuadric
        mov qword[obj], rax
        mov edi, 2929
        call glEnable
        movss xmm0, dword[demo_LCPI0_0]
        xorps xmm3, xmm3
        movaps xmm1, xmm0
        movaps xmm2, xmm0
        pop rbp
        jmp glClearColor
reshape:
        push rbp
        mov rbp, rsp
        lea edx, [rdi - 20]
        lea ecx, [rsi - 20]
        push 10
        pop rdi
        mov esi, edi
        pop rbp
        jmp glViewport
        align 4
demo_LCPI2_0:
        dd 0x41a00000
demo_LCPI2_1:
        dd 0x3f800000
demo_LCPI2_2:
        dd 0x42c80000
demo_LCPI2_3:
        dd 0xbfcccccd
demo_LCPI2_4:
        dd 0x3f0ccccd
demo_LCPI2_5:
        dd 0x404ccccd
draw:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov edi, 16640
        call glClear
        call glPushMatrix
        cvtsi2ss xmm0, dword[zoom]
        divss xmm0, dword[demo_LCPI2_0]
        movaps xmm1, xmm0
        movaps xmm2, xmm0
        call glScalef
        movss xmm0, dword[demo_LCPI2_1]
        xorps xmm2, xmm2
        movaps xmm1, xmm0
        call glColor3f
        mov eax, dword[az]
        mov ebx, 36000
        cdq
        idiv ebx
        cvtsi2ss xmm0, edx
        divss xmm0, dword[demo_LCPI2_2]
        xorps xmm1, xmm1
        xorps xmm2, xmm2
        movss xmm3, dword[demo_LCPI2_1]
        call glRotatef
        mov eax, dword[ay]
        cdq
        idiv ebx
        cvtsi2ss xmm0, edx
        divss xmm0, dword[demo_LCPI2_2]
        xorps xmm1, xmm1
        xorps xmm3, xmm3
        movss xmm2, dword[demo_LCPI2_1]
        call glRotatef
        mov rdi, qword[obj]
        push 16
        pop rdx
        movss xmm0, dword[demo_LCPI2_1]
        mov esi, edx
        call gluSphere
        movss xmm0, dword[demo_LCPI2_3]
        xorps xmm1, xmm1
        xorps xmm2, xmm2
        call glTranslatef
        xor r14d, r14d
        push 1
        pop r15
        push 8
        pop rbx
demo_LBB2_1:
        cmp r14d, 2
        je demo_LBB2_3
        cvtsi2ss xmm0, r15d
        cvtsi2ss xmm2, r14d
        xorps xmm1, xmm1
        call glColor3f
        mov rdi, qword[obj]
        movss xmm0, dword[demo_LCPI2_4]
        mov esi, ebx
        mov edx, ebx
        call gluSphere
        xorps xmm1, xmm1
        xorps xmm2, xmm2
        movss xmm0, dword[demo_LCPI2_5]
        call glTranslatef
        inc r14d
        dec r15d
        jmp demo_LBB2_1
demo_LBB2_3:
        call glPopMatrix
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        jmp tkSwapBuffers
key:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        cmp edi, 43
        je demo_LBB3_9
        cmp edi, 45
        je demo_LBB3_13
        cmp edi, 61
        je demo_LBB3_9
        mov eax, 300
        cmp edi, 57344
        je demo_LBB3_12
        cmp edi, 57345
        je demo_LBB3_11
        lea rcx, [az]
        cmp edi, 57346
        je demo_LBB3_16
        cmp edi, 57347
        je demo_LBB3_10
        xor ebx, ebx
        cmp edi, 57348
        jne demo_LBB3_17
        mov rdi, qword[obj]
        call gluDeleteQuadric
        xor edi, edi
        call exit
demo_LBB3_9:
        push 1
        jmp demo_LBB3_14
demo_LBB3_10:
        mov eax, -300
        jmp demo_LBB3_16
demo_LBB3_11:
        mov eax, -300
demo_LBB3_12:
        lea rcx, [ay]
        jmp demo_LBB3_16
demo_LBB3_13:
        push -1
demo_LBB3_14:
        pop rax
        lea rcx, [zoom]
demo_LBB3_16:
        push 1
        pop rbx
        add dword[rcx], eax
        call draw
demo_LBB3_17:
        mov eax, ebx
        add rsp, 8
        pop rbx
        pop rbp
        ret
idle:
        push rbp
        mov rbp, rsp
        pop rbp
        ret
main:
        push rbp
        mov rbp, rsp
        lea rdx, [demo_L_str]
        xor edi, edi
        xor esi, esi
        pop rbp
        jmp ui_loop
demo_L_str:
        db 103,108,117,0
align 16
demo_initial:
demo_initial_end:
align 8
demo_constructors:
demo_constructors_end:
virtual at demo_bss
        align 4
zoom:
        rb 4
        align 8
obj:
        rb 8
        align 4
az:
        rb 4
        align 4
ay:
        rb 4
align 16
demo_rw:
        rb demo_initial_end - demo_initial
demo_end = $
end virtual
