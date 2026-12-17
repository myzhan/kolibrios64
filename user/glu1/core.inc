; Adapted from Fabrice Bellard TinyGL for K64. See user/tinygl/LICENCE.
; Generated native x86-64 assembly.
        align 4
demo_LCPI0_0:
        dd 0x3e800000
demo_LCPI0_1:
        dd 0x40400000
init:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        sub rsp, 80
        mov dword[zoom], 8
        call gluNewQuadric
        mov qword[obj], rax
        mov edi, 2929
        call glEnable
        mov edi, 2977
        call glEnable
        movss xmm0, dword[demo_LCPI0_0]
        xorps xmm3, xmm3
        movaps xmm1, xmm0
        movaps xmm2, xmm0
        call glClearColor
        mov edi, 7425
        call glShadeModel
        movaps xmm0, dqword[demo_L__const_light_position]
        lea rdx, [rbp - 112]
        movaps dqword[rdx], xmm0
        lea r12, [rbp - 48]
        and dword[r12 + 8], 0
        and qword[r12], 0
        movaps xmm0, dqword[demo_L__const_light_white]
        lea r15, [rbp - 96]
        movaps dqword[r15], xmm0
        movaps xmm0, dqword[demo_L__const_light_spec]
        lea r14, [rbp - 80]
        movaps dqword[r14], xmm0
        movaps xmm0, dqword[demo_L__const_light_ambient]
        lea rbx, [rbp - 64]
        movaps dqword[rbx], xmm0
        mov edi, 16384
        mov esi, 4611
        call glLightfv
        mov edi, 16384
        mov esi, 4612
        mov rdx, r12
        call glLightfv
        mov edi, 16384
        mov esi, 4609
        mov rdx, r15
        call glLightfv
        mov edi, 16384
        mov esi, 4610
        mov rdx, r15
        call glLightfv
        mov edi, 2903
        call glEnable
        mov edi, 1028
        mov esi, 5634
        call glColorMaterial
        mov edi, 1028
        mov esi, 4610
        mov rdx, r14
        call glMaterialfv
        movss xmm0, dword[demo_LCPI0_1]
        mov edi, 1028
        mov esi, 5633
        call glMaterialf
        mov edi, 2899
        mov rsi, rbx
        call glLightModelfv
        mov edi, 2896
        call glEnable
        mov edi, 16384
        call glEnable
        xor eax, eax
        lea rsi, [frame]
demo_LBB0_1:
        cmp rax, 60000
        je demo_LBB0_2
        mov dword[rax + rsi], 16777215
        add rax, 4
        jmp demo_LBB0_1
demo_LBB0_2:
        mov edi, 2505
        lea r8, [glu_icons]
        xor r9d, r9d
        push 21
        pop r10
demo_LBB0_3:
        cmp r9, 5
        je demo_LBB0_9
        xor ecx, ecx
demo_LBB0_5:
        mov rax, rcx
        xor edx, edx
        div r10
        cmp rcx, 441
        je demo_LBB0_6
        imul rax, rax, 479
        add rax, rdi
        mov edx, dword[r8 + 4*rcx]
        add eax, ecx
        mov dword[rsi + 4*rax], edx
        inc rcx
        jmp demo_LBB0_5
demo_LBB0_6:
        inc r9
        add rdi, 30
        add r8, 1764
        jmp demo_LBB0_3
demo_LBB0_9:
        mov dword[az], -4500
        mov dword[ay], -15000
        add rsp, 80
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
reshape:
        push rbp
        mov rbp, rsp
        mov edx, edi
        lea ecx, [rsi - 30]
        xor edi, edi
        xor esi, esi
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
        dd 0xbf800000
demo_LCPI2_6:
        dd 0x40000000
demo_LCPI2_8:
        dd 0xc0000000
demo_LCPI2_9:
        dd 0xbfcccccd
demo_LCPI2_12:
        dd 0x404ccccd
        align 8
demo_LCPI2_4:
        dq 0x3ff0000000000000
demo_LCPI2_5:
        dq 0x4000000000000000
demo_LCPI2_7:
        dq 0x3fc3333333333333
demo_LCPI2_10:
        dq 0x3fe199999999999a
demo_LCPI2_11:
        dq 0x3ff4000000000000
draw:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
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
        movss xmm2, dword[demo_LCPI2_3]
        xorps xmm0, xmm0
        xorps xmm1, xmm1
        call glTranslatef
        mov rdi, qword[obj]
        movsd xmm0, qword[demo_LCPI2_4]
        movsd xmm2, qword[demo_LCPI2_5]
        push 32
        pop r14
        push 8
        pop rbx
        movaps xmm1, xmm0
        mov esi, r14d
        mov edx, ebx
        call gluCylinder
        movss xmm2, dword[demo_LCPI2_6]
        xorps xmm0, xmm0
        xorps xmm1, xmm1
        call glTranslatef
        mov rdi, qword[obj]
        movsd xmm0, qword[demo_LCPI2_7]
        push 4
        pop rdx
        movsd xmm1, qword[demo_LCPI2_4]
        mov esi, r14d
        call gluDisk
        movss xmm2, dword[demo_LCPI2_8]
        xorps xmm0, xmm0
        xorps xmm1, xmm1
        call glTranslatef
        movss xmm0, dword[demo_LCPI2_9]
        xorps xmm1, xmm1
        xorps xmm2, xmm2
        call glTranslatef
        xor r15d, r15d
        push 1
        pop r12
        push 16
        pop r14
demo_LBB2_1:
        cmp r15d, 2
        je demo_LBB2_3
        cvtsi2ss xmm0, r12d
        cvtsi2ss xmm2, r15d
        xorps xmm1, xmm1
        call glColor3f
        mov rdi, qword[obj]
        movsd xmm0, qword[demo_LCPI2_10]
        movsd xmm1, qword[demo_LCPI2_7]
        movsd xmm2, qword[demo_LCPI2_11]
        mov esi, r14d
        mov edx, ebx
        call gluCylinder
        xorps xmm1, xmm1
        xorps xmm2, xmm2
        movss xmm0, dword[demo_LCPI2_12]
        call glTranslatef
        inc r15d
        dec r12d
        jmp demo_LBB2_1
demo_LBB2_3:
        call glPopMatrix
        imul edx, dword[zoom], 50
        lea rsi, [demo_L_str]
        push 5
        pop rdi
        mov ecx, 1000
        call readout
        mov edx, dword[az]
        lea rsi, [demo_L_str_1]
        push 15
        pop rdi
        push 100
        pop rbx
        mov ecx, ebx
        call readout
        mov edx, dword[ay]
        lea rsi, [demo_L_str_2]
        push 25
        pop rdi
        mov ecx, ebx
        call readout
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        jmp tkSwapBuffers
readout:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        sub rsp, 40
        mov r8d, edx
        xor r9d, r9d
demo_LBB3_1:
        mov al, byte[rsi + r9]
        test al, al
        je demo_LBB3_3
        movsxd rdx, r9d
        mov byte[rbp + rdx - 64], al
        inc r9
        jmp demo_LBB3_1
demo_LBB3_3:
        test r8d, r8d
        jns demo_LBB3_5
        movsxd rax, r9d
        inc r9d
        mov byte[rbp + rax - 64], 45
        neg r8d
demo_LBB3_5:
        push 10
        pop r10
        mov eax, r8d
        cdq
        idiv r10d
        mov esi, ecx
demo_LBB3_6:
        cmp esi, eax
        jg demo_LBB3_8
        imul esi, esi, 10
        jmp demo_LBB3_6
demo_LBB3_14:
        mov eax, r8d
        cdq
        idiv esi
        add al, 48
        lea r11d, [r9 + 1]
        movsxd r8, r9d
        mov byte[rbp + r8 - 64], al
        mov r8d, edx
        cmp esi, ecx
        jne demo_LBB3_16
        add r9d, 2
        movsxd rax, r11d
        mov byte[rbp + rax - 64], 46
        mov r11d, r9d
demo_LBB3_16:
        mov eax, esi
        cdq
        idiv r10d
        mov r9d, r11d
        mov esi, eax
demo_LBB3_8:
        test esi, esi
        jne demo_LBB3_14
        xor eax, eax
        test r9d, r9d
        cmovle r9d, eax
        mov ecx, edi
        imul rdx, rcx, 500
        add rdx, 15005
        lea rsi, [glu_font]
        lea rdi, [frame]
demo_LBB3_10:
        cmp rax, r9
        je demo_LBB3_17
        movsx r8d, byte[rbp + rax - 64]
        mov ecx, r8d
        shr ecx, 4
        lea r10d, [rcx + 8*rcx]
        and r8d, 15
        mov r11, rdx
        xor ebx, ebx
demo_LBB3_12:
        cmp rbx, 9
        je demo_LBB3_13
        lea ecx, [r10 + rbx]
        shl ecx, 4
        or ecx, r8d
        movzx r14d, byte[rcx + rsi]
        xor ecx, ecx
demo_LBB3_19:
        cmp rcx, 8
        je demo_LBB3_20
        mov r15d, r14d
        shl r15d, cl
        test r15b, r15b
        js demo_LBB3_23
        lea r15d, [r11 + rcx]
        movsxd r15, r15d
        mov dword[rdi + 4*r15], 16776960
demo_LBB3_23:
        inc rcx
        jmp demo_LBB3_19
demo_LBB3_20:
        inc rbx
        add r11, 500
        jmp demo_LBB3_12
demo_LBB3_13:
        inc rax
        add rdx, 8
        jmp demo_LBB3_10
demo_LBB3_17:
        add rsp, 40
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
key:
        push rbp
        mov rbp, rsp
        cmp edi, 43
        je demo_LBB4_13
        cmp edi, 45
        je demo_LBB4_15
        cmp edi, 61
        je demo_LBB4_13
        cmp edi, 57344
        je demo_LBB4_11
        cmp edi, 57345
        je demo_LBB4_12
        cmp edi, 57346
        je demo_LBB4_9
        cmp edi, 57347
        je demo_LBB4_10
        xor eax, eax
        cmp edi, 57348
        jne demo_LBB4_19
        mov rdi, qword[obj]
        call gluDeleteQuadric
        xor edi, edi
        call exit
demo_LBB4_13:
        mov eax, dword[zoom]
        cmp eax, 21
        jg demo_LBB4_18
        inc eax
        jmp demo_LBB4_17
demo_LBB4_11:
        add dword[ay], 300
        jmp demo_LBB4_18
demo_LBB4_10:
        add dword[az], -300
        jmp demo_LBB4_18
demo_LBB4_12:
        add dword[ay], -300
        jmp demo_LBB4_18
demo_LBB4_9:
        add dword[az], 300
        jmp demo_LBB4_18
demo_LBB4_15:
        mov eax, dword[zoom]
        cmp eax, 3
        jl demo_LBB4_18
        dec eax
demo_LBB4_17:
        mov dword[zoom], eax
demo_LBB4_18:
        call draw
        push 1
        pop rax
demo_LBB4_19:
        pop rbp
        ret
pointer_event:
        cmp edi, -1
        je demo_LBB5_11
        movzx ecx, di
        mov eax, edi
        shr eax, 16
        bt esi, 8
        jb demo_LBB5_2
        test sil, 1
        je demo_LBB5_11
        cmp dword[pointer_event.drag], 0
        je demo_LBB5_11
        cmp eax, 31
        push 30
        pop rdx
        cmovae edx, eax
        mov eax, dword[pointer_event.lastx]
        mov edi, eax
        xor edi, ecx
        mov esi, dword[pointer_event.lasty]
        mov r8d, esi
        xor r8d, edx
        or r8d, edi
        je demo_LBB5_12
        sub esi, edx
        imul esi, esi, 36
        add dword[az], esi
        sub eax, ecx
        imul eax, eax, 45
        add dword[ay], eax
        mov dword[pointer_event.lastx], ecx
        mov dword[pointer_event.lasty], edx
        jmp draw
demo_LBB5_11:
        and dword[pointer_event.drag], 0
demo_LBB5_12:
        ret
demo_LBB5_2:
        xor edx, edx
        cmp edi, 1966080
        setae dl
        mov dword[pointer_event.drag], edx
        mov dword[pointer_event.lastx], ecx
        mov dword[pointer_event.lasty], eax
        lea edx, [rcx - 5]
        movzx eax, dl
        mov sil, 30
        div sil
        add edi, -327680
        movzx esi, ah
        cmp edi, 1376255
        ja demo_LBB5_12
        cmp edx, 140
        ja demo_LBB5_12
        cmp sil, 20
        ja demo_LBB5_12
        cmp edx, 90
        jb demo_LBB5_6
        add ecx, -95
        xor edi, edi
        cmp ecx, 30
        setb dil
        shl edi, 4
        or edi, 45
        jmp key
demo_LBB5_6:
        push rbp
        mov rbp, rsp
        movzx esi, al
        mov rdi, qword[obj]
        add esi, 100010
        call gluQuadricDrawStyle
        pop rbp
        jmp draw
idle:
        push rbp
        mov rbp, rsp
        pop rbp
        ret
main:
        push rbp
        mov rbp, rsp
        lea rdx, [demo_L_str_3]
        xor edi, edi
        xor esi, esi
        pop rbp
        jmp ui_loop
demo_L_str:
        db 83,99,97,108,101,58,32,0
demo_L_str_1:
        db 82,111,116,97,116,101,32,122,58,32,0
demo_L_str_2:
        db 82,111,116,97,116,101,32,121,58,32,0
demo_L_str_3:
        db 103,108,117,0
        align 16
demo_L__const_light_position:
        dd 0x40400000
        dd 0x40000000
        dd 0xc1200000
        dd 0x3f800000
        align 16
demo_L__const_light_white:
        dd 0x3f4ccccd
        dd 0x3f4ccccd
        dd 0x3f4ccccd
        dd 0x3f800000
        align 16
demo_L__const_light_spec:
        dd 0x3dcccccd
        dd 0x3dcccccd
        dd 0x3dcccccd
        dd 0x3f800000
        align 16
demo_L__const_light_ambient:
        dd 0x3e4ccccd
        dd 0x3e4ccccd
        dd 0x3e4ccccd
        dd 0x3f800000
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
        align 4
pointer_event.drag:
        rb 4
        align 4
pointer_event.lastx:
        rb 4
        align 4
pointer_event.lasty:
        rb 4
align 16
demo_rw:
        rb demo_initial_end - demo_initial
demo_end = $
end virtual
