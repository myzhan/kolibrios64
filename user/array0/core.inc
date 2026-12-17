; Adapted from Fabrice Bellard TinyGL for K64. See user/tinygl/LICENCE.
; Generated native x86-64 assembly.
init:
        push rbp
        mov rbp, rsp
        mov dword[zoom], 16
        mov edi, 2929
        call glEnable
        xorps xmm0, xmm0
        xorps xmm1, xmm1
        xorps xmm2, xmm2
        xorps xmm3, xmm3
        call glClearColor
        mov edi, 7425
        pop rbp
        jmp glShadeModel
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
        dd 0x3f000000
demo_LCPI2_1:
        dd 0x41a00000
demo_LCPI2_2:
        dd 0x3f800000
draw:
        push rbp
        mov rbp, rsp
        mov edi, 16640
        call glClear
        call glPushMatrix
        movss xmm2, dword[demo_LCPI2_0]
        xorps xmm0, xmm0
        xorps xmm1, xmm1
        call glTranslatef
        cvtsi2ss xmm0, dword[zoom]
        divss xmm0, dword[demo_LCPI2_1]
        movaps xmm1, xmm0
        movaps xmm2, xmm0
        call glScalef
        cvtsi2ss xmm0, dword[angle_z]
        movss xmm3, dword[demo_LCPI2_2]
        xorps xmm1, xmm1
        xorps xmm2, xmm2
        call glRotatef
        cvtsi2ss xmm0, dword[angle_y]
        xorps xmm1, xmm1
        xorps xmm3, xmm3
        movss xmm2, dword[demo_LCPI2_2]
        call glRotatef
        lea rcx, [vertices]
        push 2
        pop rdi
        mov esi, 5126
        xor edx, edx
        call glVertexPointer
        lea rcx, [colors]
        push 3
        pop rdi
        mov esi, 5126
        xor edx, edx
        call glColorPointer
        mov edi, 32884
        call glEnableClientState
        mov edi, 32886
        call glEnableClientState
        push 9
        pop rdi
        push 4
        pop rdx
        xor esi, esi
        call glDrawArrays
        mov edi, 32886
        call glDisableClientState
        mov edi, 32884
        call glDisableClientState
        call glPopMatrix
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
        push 3
        pop rax
        cmp edi, 57344
        je demo_LBB3_12
        cmp edi, 57345
        je demo_LBB3_11
        lea rcx, [angle_z]
        cmp edi, 57346
        je demo_LBB3_16
        cmp edi, 57347
        je demo_LBB3_10
        xor ebx, ebx
        cmp edi, 57348
        jne demo_LBB3_17
        xor edi, edi
        call exit
demo_LBB3_9:
        push 1
        jmp demo_LBB3_14
demo_LBB3_10:
        push -3
        pop rax
        jmp demo_LBB3_16
demo_LBB3_11:
        push -3
        pop rax
demo_LBB3_12:
        lea rcx, [angle_y]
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
        align 16
vertices:
        dd 0xbf666666
        dd 0xbf666666
        dd 0xbf666666
        dd 0x3f666666
        dd 0x3f666666
        dd 0x3f666666
        dd 0x3f666666
        dd 0xbf666666
        align 16
colors:
        dd 0x00000000
        dd 0x3f000000
        dd 0x3f800000
        dd 0x3f800000
        dd 0x00000000
        dd 0x3f000000
        dd 0x3f800000
        dd 0x3f800000
        dd 0x3f800000
        dd 0x3f000000
        dd 0x3f800000
        dd 0x00000000
demo_L_str:
        db 97,114,114,97,121,48,0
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
        align 4
angle_z:
        rb 4
        align 4
angle_y:
        rb 4
align 16
demo_rw:
        rb demo_initial_end - demo_initial
demo_end = $
end virtual
