; Generated native x86-64 assembly.
        align 4
caritas_LCPI0_0:
        dd 0x437e0000
caritas_LCPI0_1:
        dd 0x3f99999a
caritas_LCPI0_2:
        dd 0x3f000000
caritas_LCPI0_3:
        dd 0x428c0000
caritas_LCPI0_6:
        dd 0x41000000
caritas_LCPI0_10:
        dd 0xc3f98000
caritas_LCPI0_11:
        dd 0x43fa0000
caritas_LCPI0_12:
        dd 0x432f0000
caritas_LCPI0_15:
        dd 0x3dcccccd
caritas_LCPI0_16:
        dd 0x42400000
caritas_LCPI0_17:
        dd 0x3fa66666
caritas_LCPI0_18:
        dd 0x3f333333
        align 16
caritas_LCPI0_4:
        dd 0xc1c80000
        dd 0xc2960000
        db 4 dup 0
        db 4 dup 0
caritas_LCPI0_5:
        dd 0x80000000
        dd 0x80000000
        dd 0x80000000
        dd 0x80000000
caritas_LCPI0_7:
        dd 0x437f0000
        dd 0x437f0000
        db 4 dup 0
        db 4 dup 0
caritas_LCPI0_8:
        dd 0x437f0000
        dd 0x437f0000
        dd 0x432a0000
        db 4 dup 0
caritas_LCPI0_9:
        db 4 dup 0
        db 4 dup 0
        db 4 dup 0
        dd 0x41000000
caritas_LCPI0_13:
        db 4 dup 0
        dd 0x432f0000
        db 4 dup 0
        db 4 dup 0
caritas_LCPI0_14:
        dd 0x43fa0000
        dd 0x43fa0000
        db 4 dup 0
        db 4 dup 0
heart_main:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 248
        mov dword[red], 255
        mov dword[green], 25
        mov dword[blue], 35
        mov dword[scale], 1090519040
        mov dword[mode], 2
        mov dword[catmull], 1
        xor r13d, r13d
        lea r12, [normals]
caritas_LBB0_1:
        cmp r13, 1717
        je caritas_LBB0_2
        imul rax, r13, 6
        lea rcx, [mesh_faces]
        movzx ebx, word[rax + rcx]
        movzx r14d, word[rax + rcx + 2]
        movzx r15d, word[rax + rcx + 4]
        mov edi, r14d
        call model
        movaps dqword[rbp - 128], xmm0
        movaps dqword[rbp - 80], xmm1
        mov edi, ebx
        call model
        movaps dqword[rbp - 144], xmm0
        movaps dqword[rbp - 64], xmm1
        mov edi, r15d
        call model
        movaps xmm4, dqword[rbp - 128]
        movaps xmm2, xmm4
        shufps xmm2, xmm0, 16
        shufps xmm2, xmm0, 226
        movaps xmm3, xmm0
        shufps xmm3, xmm4, 16
        shufps xmm3, xmm4, 226
        movaps xmm0, xmm4
        movaps xmm5, dqword[rbp - 144]
        shufps xmm0, xmm5, 16
        shufps xmm0, xmm5, 226
        subps xmm3, xmm0
        shufps xmm5, xmm4, 16
        shufps xmm5, xmm4, 226
        subps xmm2, xmm5
        movaps xmm0, dqword[rbp - 80]
        unpcklps xmm1, xmm0
        unpcklps xmm0, dqword[rbp - 64]
        subps xmm1, xmm0
        movaps xmm0, xmm1
        mulps xmm0, xmm3
        shufps xmm1, xmm1, 225
        mulps xmm1, xmm2
        subps xmm0, xmm1
        movaps xmm4, xmm3
        shufps xmm4, xmm3, 85
        mulss xmm4, xmm3
        movaps xmm1, xmm2
        shufps xmm1, xmm2, 85
        mulss xmm1, xmm2
        subss xmm1, xmm4
        call unit
        mov dword[rbp - 288], ebx
        mov dword[rbp - 284], r14d
        mov dword[rbp - 280], r15d
        xor eax, eax
caritas_LBB0_12:
        cmp rax, 3
        je caritas_LBB0_13
        movsxd rcx, dword[rbp + 4*rax - 288]
        imul rcx, rcx, 12
        movsd xmm2, qword[rcx + r12]
        addps xmm2, xmm0
        movlps qword[rcx + r12], xmm2
        movss xmm2, dword[rcx + r12 + 8]
        addss xmm2, xmm1
        movss dword[rcx + r12 + 8], xmm2
        inc rax
        jmp caritas_LBB0_12
caritas_LBB0_13:
        inc r13
        jmp caritas_LBB0_1
caritas_LBB0_2:
        push 8
        pop rbx
caritas_LBB0_3:
        cmp rbx, 10340
        je caritas_LBB0_4
        movsd xmm0, qword[rbx + r12 - 8]
        movss xmm1, dword[rbx + r12]
        call unit
        movlps qword[rbx + r12 - 8], xmm0
        movss dword[rbx + r12], xmm1
        add rbx, 12
        jmp caritas_LBB0_3
caritas_LBB0_4:
        xor r14d, r14d
        mov r15d, 65535
        lea rbx, [bump]
        mov r12d, -256
        xor r13d, r13d
caritas_LBB0_5:
        cmp r14, 262144
        je caritas_LBB0_6
        add r13d, 37448
        and r13d, r15d
        mov eax, r13d
        shr eax, 3
        shl r13d, 13
        or r13d, eax
        mov eax, r13d
        and eax, r15d
        imul eax, eax, 255
        shr eax, 16
        mov byte[r14 + rbx], al
        mov eax, r14d
        and eax, 511
        add eax, r12d
        mov ecx, r14d
        shr ecx, 9
        add ecx, r12d
        imul eax, eax
        imul ecx, ecx
        add ecx, eax
        cvtsi2ss xmm0, ecx
        call sqrtf
        movss xmm1, dword[caritas_LCPI0_0]
        subss xmm1, xmm0
        mulss xmm1, dword[caritas_LCPI0_1]
        addss xmm1, dword[caritas_LCPI0_2]
        cvttss2si eax, xmm1
        test eax, eax
        jg caritas_LBB0_18
        xor eax, eax
caritas_LBB0_18:
        mov ecx, 254
        cmp eax, ecx
        jl caritas_LBB0_20
        mov eax, 254
caritas_LBB0_20:
        lea rcx, [env]
        mov byte[r14 + rcx], al
        inc r14
        jmp caritas_LBB0_5
caritas_LBB0_6:
        xor eax, eax
        mov ecx, 262143
caritas_LBB0_7:
        cmp eax, 4
        je caritas_LBB0_22
        xor edx, edx
caritas_LBB0_9:
        cmp rdx, 262144
        je caritas_LBB0_10
        lea esi, [rdx - 1]
        and esi, ecx
        movzx esi, byte[rsi + rbx]
        lea rdi, [rdx + 1]
        mov r8d, edi
        and r8d, 262143
        movzx r8d, byte[r8 + rbx]
        add r8d, esi
        lea esi, [rdx + 261632]
        and esi, ecx
        movzx esi, byte[rsi + rbx]
        lea r9d, [rdx + 512]
        and r9d, ecx
        movzx r9d, byte[r9 + rbx]
        add r9d, esi
        add r9d, r8d
        shr r9d, 2
        mov byte[rdx + rbx], r9b
        mov rdx, rdi
        jmp caritas_LBB0_9
caritas_LBB0_10:
        inc eax
        jmp caritas_LBB0_7
caritas_LBB0_22:
        push -1
        pop rdi
        call panel
        mov qword[rbp - 88], 0
        lea r12, [order]
        lea r15, [world]
caritas_LBB0_23:
        mov rdi, qword[rbp - 88]
        lea rsi, [sine]
        lea rdx, [cosine]
        call heart_angle
        cvtsi2ss xmm0, dword[move_z]
        movss dword[rbp - 96], xmm0
        movss xmm0, dword[scale]
        movss dword[rbp - 92], xmm0
        movss xmm0, dword[move_y]
        movss xmm1, dword[move_x]
        unpcklps xmm1, xmm0
        cvtdq2ps xmm0, xmm1
        movaps dqword[rbp - 160], xmm0
        lea rbx, [normals+8]
        xor r13d, r13d
        xor r14d, r14d
        movss xmm5, dword[caritas_LCPI0_10]
        movss xmm7, dword[caritas_LCPI0_12]
        movaps xmm8, dqword[caritas_LCPI0_13]
caritas_LBB0_24:
        cmp r14, 861
        je caritas_LBB0_25
        mov edi, r14d
        call model
        movaps dqword[rbp - 80], xmm0
        movaps dqword[rbp - 64], xmm1
        movsd xmm0, qword[rbx - 8]
        movss xmm1, dword[rbx]
        call rotate
        movaps dqword[rbp - 144], xmm0
        movaps dqword[rbp - 128], xmm1
        movss xmm2, dword[rbp - 92]
        movaps xmm0, xmm2
        movaps xmm1, dqword[rbp - 80]
        mulss xmm0, xmm1
        shufps xmm1, xmm1, 85
        movaps dqword[rbp - 80], xmm1
        mulss xmm1, xmm2
        addss xmm1, dword[caritas_LCPI0_3]
        unpcklps xmm0, xmm1
        movaps xmm1, xmm2
        mulss xmm1, dword[rbp - 64]
        call rotate
        movss xmm5, dword[caritas_LCPI0_10]
        addss xmm1, dword[rbp - 96]
        addps xmm0, dqword[rbp - 160]
        addps xmm0, dqword[caritas_LCPI0_4]
        movaps xmm3, dqword[rbp - 128]
        movaps xmm2, xmm3
        xorps xmm2, dqword[caritas_LCPI0_5]
        cmpltss xmm3, xmm2
        andps xmm3, xmm2
        movaps xmm4, dqword[rbp - 80]
        mulss xmm4, dword[caritas_LCPI0_6]
        movlps qword[r13 + r15], xmm0
        movss dword[r13 + r15 + 8], xmm1
        movss dword[r13 + r15 + 12], xmm3
        movaps xmm3, dqword[rbp - 144]
        mulps xmm3, dqword[caritas_LCPI0_7]
        unpcklps xmm4, dqword[rbp - 64]
        movlhps xmm2, xmm4
        movlhps xmm3, xmm4
        addps xmm3, dqword[caritas_LCPI0_8]
        mulps xmm2, dqword[caritas_LCPI0_9]
        shufps xmm2, xmm3, 35
        shufps xmm3, xmm2, 36
        movaps dqword[r13 + r15 + 16], xmm3
        ucomiss xmm1, xmm5
        jae caritas_LBB0_31
        lea rax, [r15 + r13]
        lea rcx, [screen]
        add rcx, r13
        movaps xmm0, dqword[rax]
        movaps xmm1, dqword[rax + 16]
        movaps dqword[rcx + 16], xmm1
        movaps dqword[rcx], xmm0
        movss xmm7, dword[caritas_LCPI0_12]
        movaps xmm8, dqword[caritas_LCPI0_13]
        jmp caritas_LBB0_33
caritas_LBB0_31:
        lea rax, [r15 + r13]
        add rax, 12
        movaps xmm2, xmm1
        movss xmm3, dword[caritas_LCPI0_11]
        addss xmm2, xmm3
        divss xmm3, xmm2
        shufps xmm3, xmm3, 0
        mulps xmm0, xmm3
        movss xmm7, dword[caritas_LCPI0_12]
        movaps xmm2, xmm7
        subps xmm2, xmm0
        movaps xmm8, dqword[caritas_LCPI0_13]
        addps xmm0, xmm8
        shufps xmm0, xmm2, 1
        shufps xmm0, xmm2, 226
        lea rcx, [screen]
        movlps qword[r13 + rcx], xmm0
        movss dword[r13 + rcx + 8], xmm1
        movups xmm0, dqword[rax]
        movups dqword[r13 + rcx + 12], xmm0
        mov eax, dword[rax + 16]
        mov dword[r13 + rcx + 28], eax
caritas_LBB0_33:
        inc r14
        add r13, 32
        add rbx, 12
        jmp caritas_LBB0_24
caritas_LBB0_25:
        mov ebx, dword[catmull]
        lea rax, [frame]
        lea rcx, [depth]
        xor edx, edx
caritas_LBB0_26:
        cmp rdx, 350
        je caritas_LBB0_34
        xor esi, esi
caritas_LBB0_28:
        cmp rsi, 350
        je caritas_LBB0_29
        and dword[rax + 4*rsi], 0
        test ebx, ebx
        je caritas_LBB0_42
        mov dword[rcx + 4*rsi], 1232348160
caritas_LBB0_42:
        inc rsi
        jmp caritas_LBB0_28
caritas_LBB0_29:
        inc rdx
        add rcx, 1400
        add rax, 1720
        jmp caritas_LBB0_26
caritas_LBB0_34:
        test ebx, ebx
        mov dword[rbp - 80], ebx
        je caritas_LBB0_35
caritas_LBB0_58:
        xor r14d, r14d
caritas_LBB0_59:
        cmp r14, 1717
        je caritas_LBB0_78
        mov eax, r14d
        test ebx, ebx
        jne caritas_LBB0_62
        mov eax, dword[r12 + 4*r14]
caritas_LBB0_62:
        cdqe
        imul rcx, rax, 6
        lea rdx, [mesh_faces]
        mov eax, dword[rcx + rdx]
        movzx edx, word[rcx + rdx + 4]
        mov rcx, rdx
        shl rcx, 32
        or rcx, rax
        movzx edi, cx
        shr rcx, 16
        mov esi, edi
        shl esi, 5
        movss xmm0, dword[rsi + r15 + 8]
        ucomiss xmm0, xmm5
        movaps xmm6, dqword[caritas_LCPI0_14]
        jb caritas_LBB0_67
        movzx esi, cx
        mov r8d, esi
        shl r8d, 5
        movss xmm0, dword[r8 + r15 + 8]
        ucomiss xmm0, xmm5
        jb caritas_LBB0_67
        mov r8d, edx
        shl r8d, 5
        movss xmm0, dword[r8 + r15 + 8]
        ucomiss xmm0, xmm5
        jae caritas_LBB0_65
caritas_LBB0_67:
        mov esi, 65535
        and eax, esi
        mov dword[rbp - 108], eax
        and ecx, esi
        mov dword[rbp - 104], ecx
        mov dword[rbp - 100], edx
        shl edx, 5
        add rdx, r15
        xor eax, eax
        xor ecx, ecx
caritas_LBB0_68:
        movsxd rbx, ecx
        cmp rax, 3
        je caritas_LBB0_69
        movsxd rdi, dword[rbp + 4*rax - 108]
        shl rdi, 5
        lea rsi, [r15 + rdi]
        movss xmm2, dword[rdx + 8]
        movss xmm0, dword[rdi + r15 + 8]
        movaps xmm1, xmm2
        cmpltss xmm1, xmm5
        movaps xmm3, xmm0
        cmpnltss xmm3, xmm5
        xorps xmm3, xmm1
        movd r8d, xmm3
        test r8b, 1
        jne caritas_LBB0_74
        movaps xmm1, xmm5
        subss xmm1, xmm2
        movaps xmm3, xmm0
        subss xmm3, xmm2
        divss xmm1, xmm3
        lea ecx, [rbx + 1]
        shl rbx, 5
        movss xmm3, dword[rdx + 28]
        movss xmm2, dword[rsi + 28]
        subss xmm2, xmm3
        mulss xmm2, xmm1
        addss xmm2, xmm3
        movsd xmm3, qword[rdx]
        movsd xmm4, qword[rsi]
        subps xmm4, xmm3
        shufps xmm1, xmm1, 0
        mulps xmm4, xmm1
        addps xmm4, xmm3
        mulps xmm4, xmm6
        movaps xmm3, xmm7
        subps xmm3, xmm4
        addps xmm4, xmm8
        shufps xmm4, xmm3, 1
        shufps xmm4, xmm3, 226
        movlps qword[rbp + rbx - 288], xmm4
        mov dword[rbp + rbx - 280], -1007058944
        movups xmm3, dqword[rdx + 12]
        movups xmm4, dqword[rsi + 12]
        subps xmm4, xmm3
        mulps xmm4, xmm1
        addps xmm4, xmm3
        movups dqword[rbp + rbx - 276], xmm4
        movss dword[rbp + rbx - 260], xmm2
caritas_LBB0_74:
        ucomiss xmm0, xmm5
        jb caritas_LBB0_76
        movsxd rdx, ecx
        inc ecx
        shl rdx, 5
        lea r8, [screen]
        movaps xmm0, dqword[rdi + r8]
        movaps xmm1, dqword[rdi + r8 + 16]
        movaps dqword[rbp + rdx - 272], xmm1
        movaps dqword[rbp + rdx - 288], xmm0
caritas_LBB0_76:
        inc rax
        mov rdx, rsi
        jmp caritas_LBB0_68
caritas_LBB0_69:
        mov qword[rbp - 64], r14
        lea r14, [rbp - 224]
        push 2
        pop r13
caritas_LBB0_70:
        cmp r13, rbx
        jge caritas_LBB0_71
        lea rsi, [r14 - 32]
        lea rdi, [rbp - 288]
        mov rdx, r14
        call triangle
        inc r13
        add r14, 32
        jmp caritas_LBB0_70
caritas_LBB0_71:
        mov ebx, dword[rbp - 80]
        mov r14, qword[rbp - 64]
caritas_LBB0_66:
        inc r14
        movss xmm5, dword[caritas_LCPI0_10]
        movss xmm7, dword[caritas_LCPI0_12]
        movaps xmm8, dqword[caritas_LCPI0_13]
        jmp caritas_LBB0_59
caritas_LBB0_65:
        shl edi, 5
        lea rax, [screen]
        add rdi, rax
        shl esi, 5
        add rsi, rax
        shl edx, 5
        add rdx, rax
        call triangle
        jmp caritas_LBB0_66
caritas_LBB0_78:
        mov edi, 430
        mov esi, 350
        call present
        mov rax, qword[rbp - 88]
        inc eax
        cdq
        mov ecx, 360
        idiv ecx
        xor eax, eax
        cmp dword[fast], 0
        sete al
        shl eax, 2
        mov qword[rbp - 88], rdx
        push 15
        pop rdi
        push 3
        pop rsi
        mov rdx, rax
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js caritas_LBB0_114
        mov r14, rax
        test r14b, 1
        je caritas_LBB0_81
        call key_event
        and eax, -256
        cmp eax, 256
        je caritas_LBB0_114
caritas_LBB0_81:
        test r14b, 2
        je caritas_LBB0_23
        call click_event
        mov edi, eax
        call panel
        mov ecx, eax
        cmp eax, 4
        je caritas_LBB0_87
        cmp ecx, 3
        je caritas_LBB0_86
        cmp ecx, 2
        jne caritas_LBB0_88
        mov eax, dword[axis]
        inc eax
        xor edx, edx
        push 3
        pop rsi
        div esi
        mov dword[axis], edx
        jmp caritas_LBB0_88
caritas_LBB0_35:
        lea rax, [mesh_faces+4]
        xor ecx, ecx
        xor edx, edx
caritas_LBB0_36:
        cmp rdx, 1717
        je caritas_LBB0_37
        movzx esi, word[rax - 4]
        movzx edi, word[rax - 2]
        movzx r8d, word[rax]
        shl esi, 5
        lea r9, [screen]
        movss xmm0, dword[rsi + r9 + 8]
        shl edi, 5
        addss xmm0, dword[rdi + r9 + 8]
        shl r8d, 5
        addss xmm0, dword[r8 + r9 + 8]
        lea rsi, [distance]
        movss dword[rcx + rsi], xmm0
        mov dword[rcx + r12], edx
        inc rdx
        add rcx, 4
        add rax, 6
        jmp caritas_LBB0_36
caritas_LBB0_37:
        push 1
        pop rax
        mov ecx, eax
        lea rsi, [work]
caritas_LBB0_38:
        cmp ecx, 1716
        ja caritas_LBB0_58
        lea eax, [rcx + rcx]
        mov qword[rbp - 64], rax
        mov edx, ecx
        shl rdx, 3
        xor edi, edi
caritas_LBB0_45:
        cmp edi, 1717
        jae caritas_LBB0_46
        mov rax, r15
        lea r9d, [rcx + rdi]
        mov r10d, 1717
        cmp r9d, r10d
        cmovae r9d, r10d
        mov r8, qword[rbp - 64]
        add r8, rdi
        cmp r8d, r10d
        mov r10d, 1717
        cmovb r10d, r8d
        xor r11d, r11d
        mov ebx, edi
        mov r14d, r9d
caritas_LBB0_50:
        lea r15, [rdi + r11]
        cmp r15, r10
        jae caritas_LBB0_44
        cmp r14d, r10d
        jne caritas_LBB0_52
caritas_LBB0_54:
        lea r13d, [rbx + 1]
        mov r15d, r14d
        jmp caritas_LBB0_56
caritas_LBB0_52:
        cmp ebx, r9d
        jge caritas_LBB0_55
        movsxd r15, ebx
        movsxd r15, dword[r12 + 4*r15]
        lea r13, [distance]
        movss xmm0, dword[r13 + 4*r15]
        movsxd r15, r14d
        movsxd r15, dword[r12 + 4*r15]
        ucomiss xmm0, dword[r13 + 4*r15]
        jae caritas_LBB0_54
caritas_LBB0_55:
        lea r15d, [r14 + 1]
        mov r13d, ebx
        mov ebx, r14d
caritas_LBB0_56:
        movsxd rbx, ebx
        mov ebx, dword[r12 + 4*rbx]
        mov dword[rsi + 4*r11], ebx
        inc r11
        mov ebx, r13d
        mov r14d, r15d
        jmp caritas_LBB0_50
caritas_LBB0_44:
        add rsi, rdx
        mov rdi, r8
        mov r15, rax
        mov ebx, dword[rbp - 80]
        jmp caritas_LBB0_45
caritas_LBB0_46:
        xor ecx, ecx
        lea rsi, [work]
caritas_LBB0_47:
        cmp rcx, 6868
        je caritas_LBB0_48
        mov edx, dword[rcx + rsi]
        mov dword[rcx + r12], edx
        add rcx, 4
        jmp caritas_LBB0_47
caritas_LBB0_48:
        mov rcx, qword[rbp - 64]
        jmp caritas_LBB0_38
caritas_LBB0_86:
        mov eax, dword[mode]
        inc eax
        and eax, 3
        mov dword[mode], eax
        jmp caritas_LBB0_88
caritas_LBB0_87:
        xor byte[fast], 1
caritas_LBB0_88:
        movss xmm0, dword[scale]
        cmp ecx, 5
        jne caritas_LBB0_91
        ucomiss xmm0, dword[caritas_LCPI0_15]
        jbe caritas_LBB0_91
        mulss xmm0, dword[caritas_LCPI0_18]
        movss dword[scale], xmm0
        jmp caritas_LBB0_23
caritas_LBB0_91:
        cmp ecx, 6
        jne caritas_LBB0_94
        movss xmm1, dword[caritas_LCPI0_16]
        ucomiss xmm1, xmm0
        jbe caritas_LBB0_94
        mulss xmm0, dword[caritas_LCPI0_17]
        movss dword[scale], xmm0
        jmp caritas_LBB0_23
caritas_LBB0_94:
        cmp cl, 12
        je caritas_LBB0_105
        movzx eax, cl
        cmp eax, 8
        je caritas_LBB0_101
        cmp eax, 9
        je caritas_LBB0_102
        cmp eax, 10
        je caritas_LBB0_103
        cmp eax, 11
        je caritas_LBB0_104
        cmp eax, 7
        jne caritas_LBB0_106
        mov eax, dword[move_y]
        cmp eax, -1989
        mov ecx, -1990
        cmovl eax, ecx
        add eax, -10
        mov dword[move_y], eax
        jmp caritas_LBB0_23
caritas_LBB0_102:
        mov eax, dword[move_x]
        cmp eax, -1989
        mov ecx, -1990
        cmovl eax, ecx
        add eax, -10
        mov dword[move_x], eax
        jmp caritas_LBB0_23
caritas_LBB0_104:
        mov eax, dword[move_z]
        cmp eax, -479
        mov ecx, -480
        cmovl eax, ecx
        add eax, -10
        mov dword[move_z], eax
        jmp caritas_LBB0_23
caritas_LBB0_103:
        mov eax, dword[move_x]
        mov ecx, 1990
        cmp eax, ecx
        cmovge eax, ecx
        add eax, 10
        mov dword[move_x], eax
        jmp caritas_LBB0_23
caritas_LBB0_106:
        lea eax, [rcx - 13]
        cmp eax, 5
        ja caritas_LBB0_112
        lea edx, [rcx - 16]
        cmp eax, 3
        cmovb edx, eax
        cmp edx, 1
        lea rax, [blue]
        lea rsi, [green]
        cmove rax, rsi
        test edx, edx
        lea rdx, [red]
        cmove rax, rdx
        mov edx, dword[rax]
        cmp ecx, 16
        jae caritas_LBB0_110
        cmp edx, 244
        jg caritas_LBB0_23
        add edx, 10
        mov dword[rax], edx
        jmp caritas_LBB0_23
caritas_LBB0_101:
        mov eax, dword[move_z]
        mov ecx, 1990
        cmp eax, ecx
        cmovge eax, ecx
        add eax, 10
        mov dword[move_z], eax
        jmp caritas_LBB0_23
caritas_LBB0_105:
        mov eax, dword[move_y]
        mov ecx, 1990
        cmp eax, ecx
        cmovge eax, ecx
        add eax, 10
        mov dword[move_y], eax
        jmp caritas_LBB0_23
caritas_LBB0_112:
        cmp ecx, 19
        jne caritas_LBB0_23
        xor byte[catmull], 1
        jmp caritas_LBB0_23
caritas_LBB0_110:
        cmp edx, 11
        jl caritas_LBB0_23
        add edx, -10
        mov dword[rax], edx
        jmp caritas_LBB0_23
caritas_LBB0_114:
        add rsp, 248
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
panel:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        movzx eax, di
        mov dword[rbp - 48], eax
        mov dword[rbp - 52], edi
        shr edi, 16
        mov dword[rbp - 44], edi
        xor r12d, r12d
        lea r13, [controls]
caritas_LBB1_1:
        cmp r12, 21
        je caritas_LBB1_2
        imul r15, r12, 14
        movzx eax, byte[r15 + r13 + 1]
        xor edx, edx
        cmp eax, 2
        sete dl
        imul esi, eax, 20
        movzx ecx, byte[r15 + r13]
        movzx eax, byte[r15 + r13 + 2]
        lea edi, [rax - 7]
        cmp dil, 12
        push 62
        pop rdi
        push 20
        pop r8
        cmovb edi, r8d
        cmp dword[rbp - 52], 0
        js caritas_LBB1_10
        add edx, esi
        add edx, 360
        cmp dword[rbp - 48], edx
        jb caritas_LBB1_9
        add edi, edx
        cmp dword[rbp - 48], edi
        jae caritas_LBB1_9
        imul ecx, ecx, 15
        lea edx, [rcx + 25]
        cmp dword[rbp - 44], edx
        jb caritas_LBB1_9
        add ecx, 37
        cmp dword[rbp - 44], ecx
        jb caritas_LBB1_3
caritas_LBB1_9:
        inc r12
        jmp caritas_LBB1_1
caritas_LBB1_10:
        test eax, eax
        je caritas_LBB1_17
        mov eax, edi
        imul rdi, rcx, 25800
        lea r8d, [rsi + rdx]
        lea rdi, [rdi + 4*r8]
        lea r8, [frame]
        add rdi, r8
        add rdi, 44440
        xor r8d, r8d
caritas_LBB1_12:
        cmp r8, 12
        je caritas_LBB1_17
        xor r9d, r9d
caritas_LBB1_14:
        cmp rax, r9
        je caritas_LBB1_15
        mov dword[rdi + 4*r9], 6719709
        inc r9
        jmp caritas_LBB1_14
caritas_LBB1_15:
        inc r8
        add rdi, 1720
        jmp caritas_LBB1_12
caritas_LBB1_17:
        add r15, r13
        add r15, 3
        imul rax, rcx, 25800
        add esi, edx
        lea rax, [rax + 4*rsi]
        lea rcx, [frame]
        lea rbx, [rax + rcx]
        add rbx, 49608
caritas_LBB1_18:
        movzx r14d, byte[r15]
        test r14, r14
        je caritas_LBB1_9
        call glyphs
        lea rcx, [r14 + 8*r14]
        add rcx, rax
        mov rax, rbx
        xor edx, edx
caritas_LBB1_20:
        cmp rdx, 9
        je caritas_LBB1_27
        xor esi, esi
caritas_LBB1_22:
        cmp rsi, 6
        je caritas_LBB1_23
        movzx edi, byte[rcx + rdx]
        bt edi, esi
        jae caritas_LBB1_26
        mov dword[rax + 4*rsi], 14544639
caritas_LBB1_26:
        inc rsi
        jmp caritas_LBB1_22
caritas_LBB1_23:
        inc rdx
        add rax, 1720
        jmp caritas_LBB1_20
caritas_LBB1_27:
        inc r15
        add rbx, 24
        jmp caritas_LBB1_18
caritas_LBB1_2:
        xor eax, eax
caritas_LBB1_3:
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
        align 16
caritas_LCPI2_0:
        dd 0x80000000
        dd 0x80000000
        dd 0x80000000
        dd 0x80000000
model:
        push rbp
        mov rbp, rsp
        movsxd rax, edi
        imul rax, rax, 12
        lea rcx, [mesh_points]
        movss xmm1, dword[rax + rcx]
        movss xmm0, dword[rax + rcx + 4]
        movss xmm2, dword[rax + rcx + 8]
        movaps xmm3, dqword[caritas_LCPI2_0]
        xorps xmm2, xmm3
        unpcklps xmm0, xmm2
        xorps xmm1, xmm3
        pop rbp
        ret
unit:
        push rbp
        mov rbp, rsp
        sub rsp, 32
        movaps dqword[rbp - 32], xmm1
        movaps dqword[rbp - 16], xmm0
        mulps xmm0, xmm0
        movaps xmm2, xmm0
        shufps xmm2, xmm0, 85
        addss xmm2, xmm0
        movaps xmm0, xmm1
        mulss xmm0, xmm1
        addss xmm0, xmm2
        call sqrtf
        movaps xmm4, dqword[rbp - 32]
        xorps xmm1, xmm1
        ucomiss xmm0, xmm1
        movaps xmm2, xmm4
        divss xmm2, xmm0
        ja caritas_LBB3_1
        movaps xmm3, dqword[rbp - 16]
        jmp caritas_LBB3_3
caritas_LBB3_1:
        movaps xmm3, xmm0
        shufps xmm3, xmm0, 0
        movaps xmm5, dqword[rbp - 16]
        divps xmm5, xmm3
        movaps xmm3, xmm5
caritas_LBB3_3:
        cmpltss xmm1, xmm0
        andps xmm2, xmm1
        andnps xmm1, xmm4
        orps xmm1, xmm2
        movaps xmm0, xmm3
        add rsp, 32
        pop rbp
        ret
rotate:
        push rbp
        mov rbp, rsp
        movaps xmm2, xmm0
        mov eax, dword[axis]
        movss xmm0, dword[cosine]
        cmp eax, 2
        je caritas_LBB4_3
        cmp eax, 1
        jne caritas_LBB4_4
        shufps xmm0, xmm0, 0
        mulps xmm0, xmm2
        shufps xmm2, xmm2, 225
        movss xmm3, dword[sine]
        shufps xmm3, xmm3, 0
        mulps xmm3, xmm2
        movaps xmm2, xmm0
        addps xmm2, xmm3
        subps xmm0, xmm3
        shufps xmm0, xmm2, 1
        shufps xmm0, xmm2, 226
        jmp caritas_LBB4_5
caritas_LBB4_3:
        movaps xmm3, xmm2
        shufps xmm3, xmm2, 85
        movaps xmm4, xmm3
        mulss xmm4, xmm0
        movss xmm5, dword[sine]
        movaps xmm6, xmm1
        mulss xmm6, xmm5
        addss xmm6, xmm4
        movlhps xmm6, xmm2
        shufps xmm6, xmm2, 226
        mulss xmm1, xmm0
        mulss xmm3, xmm5
        subss xmm1, xmm3
        movaps xmm0, xmm6
        jmp caritas_LBB4_5
caritas_LBB4_4:
        movaps xmm3, xmm2
        mulss xmm3, xmm0
        movss xmm4, dword[sine]
        movaps xmm5, xmm1
        mulss xmm5, xmm4
        subss xmm3, xmm5
        mulss xmm1, xmm0
        movaps xmm0, xmm2
        movss xmm0, xmm3
        mulss xmm4, xmm2
        addss xmm1, xmm4
caritas_LBB4_5:
        pop rbp
        ret
        align 16
caritas_LCPI5_0:
        dd 0x7fffffff
        dd 0x7fffffff
        dd 0x7fffffff
        dd 0x7fffffff
caritas_LCPI5_5:
        dd 2147483648
        dd 2147483648
        dd 2147483648
        dd 2147483648
caritas_LCPI5_6:
        dd 2147484159
        dd 2147484159
        dd 2147484159
        dd 2147484159
        align 4
caritas_LCPI5_1:
        dd 0x3a83126f
caritas_LCPI5_2:
        dd 0x42aa0000
caritas_LCPI5_3:
        dd 0x3f000000
caritas_LCPI5_4:
        dd 0x3f800000
caritas_LCPI5_7:
        dd 0x437f0000
triangle:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 248
        movss xmm0, dword[rdi + 12]
        movss xmm8, dword[rsi + 12]
        movss dword[rbp - 48], xmm0
        addss xmm0, xmm8
        movss xmm1, dword[rdx + 12]
        movaps dqword[rbp - 144], xmm1
        addss xmm0, xmm1
        xorps xmm1, xmm1
        ucomiss xmm0, xmm1
        jne caritas_LBB5_1
        jnp caritas_LBB5_23
caritas_LBB5_1:
        mov r9, rdi
        movss xmm3, dword[rsi]
        movss xmm1, dword[rsi + 4]
        movss xmm9, dword[rdi]
        movss xmm5, dword[rdi + 4]
        movss xmm4, dword[rdx]
        movss xmm2, dword[rdx + 4]
        movaps xmm7, xmm1
        unpcklps xmm7, xmm2
        movaps dqword[rbp - 240], xmm5
        shufps xmm5, xmm5, 0
        subps xmm7, xmm5
        movaps xmm6, xmm4
        unpcklps xmm6, xmm3
        movaps xmm5, xmm9
        shufps xmm5, xmm9, 0
        subps xmm6, xmm5
        movaps dqword[rbp - 224], xmm6
        movaps xmm5, xmm6
        mulps xmm5, xmm7
        movaps xmm6, xmm5
        shufps xmm6, xmm5, 85
        subps xmm6, xmm5
        movaps xmm5, dqword[caritas_LCPI5_0]
        movaps dqword[rbp - 128], xmm6
        andps xmm5, xmm6
        movss xmm6, dword[caritas_LCPI5_1]
        ucomiss xmm6, xmm5
        jbe caritas_LBB5_2
caritas_LBB5_23:
        add rsp, 248
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
caritas_LBB5_2:
        cvttss2si eax, xmm9
        cvttss2si ecx, xmm3
        cvttss2si r14d, xmm4
        cmp ecx, r14d
        mov r13d, r14d
        cmovl r13d, ecx
        cmovg r14d, ecx
        cmp eax, r13d
        cmovl r13d, eax
        xor ecx, ecx
        test r13d, r13d
        cmovle r13d, ecx
        cmp eax, r14d
        cmovg r14d, eax
        mov eax, 349
        cmp r14d, eax
        cmovge r14d, eax
        cvttss2si edi, dword[rbp - 240]
        cvttss2si r8d, xmm1
        cvttss2si r15d, xmm2
        cmp r8d, r15d
        mov ebx, r15d
        cmovl ebx, r8d
        cmovg r15d, r8d
        cmp edi, ebx
        cmovl ebx, edi
        test ebx, ebx
        cmovle ebx, ecx
        cmp edi, r15d
        cmovg r15d, edi
        cmp r15d, eax
        cmovge r15d, eax
        mulss xmm0, dword[caritas_LCPI5_2]
        cvttss2si edi, xmm0
        mov qword[rbp - 80], rdx
        mov qword[rbp - 72], rsi
        mov qword[rbp - 64], r9
        movaps dqword[rbp - 160], xmm7
        movaps dqword[rbp - 112], xmm8
        movaps dqword[rbp - 176], xmm9
        call colour
        movaps xmm5, dqword[rbp - 160]
        mov r10, qword[rbp - 64]
        mov r9, qword[rbp - 72]
        mov r8, qword[rbp - 80]
        cvtsi2ss xmm0, r13d
        mov dword[rbp - 44], eax
        addss xmm0, dword[caritas_LCPI5_3]
        subss xmm0, dword[rbp - 176]
        movaps xmm1, xmm5
        shufps xmm1, xmm5, 85
        mulss xmm1, xmm0
        movaps dqword[rbp - 272], xmm1
        mulss xmm0, xmm5
        movaps dqword[rbp - 288], xmm0
        mov eax, dword[catmull]
        mov dword[rbp - 176], eax
        mov r11d, dword[mode]
        movaps xmm0, dqword[rbp - 128]
        shufps xmm0, xmm0, 0
        movaps dqword[rbp - 128], xmm0
        divps xmm5, xmm0
        movsxd r14, r14d
        movsxd rax, r15d
        mov qword[rbp - 184], rax
        movaps xmm0, dqword[rbp - 224]
        shufps xmm0, xmm0, 85
        movaps dqword[rbp - 256], xmm0
        movaps xmm0, dqword[rbp - 144]
        unpcklps xmm0, dqword[rbp - 112]
        movaps dqword[rbp - 144], xmm0
        imul rax, rbx, 1400
        lea rax, [rax + 4*r13]
        lea r12, [depth]
        add r12, rax
        imul rax, rbx, 1720
        lea rax, [rax + 4*r13]
        lea rdx, [frame]
        add rdx, rax
        mov qword[rbp - 88], rdx
        movss xmm6, dword[caritas_LCPI5_4]
        xorps xmm7, xmm7
        movaps dqword[rbp - 160], xmm5
        mov dword[rbp - 52], r11d
caritas_LBB5_3:
        cmp rbx, qword[rbp - 184]
        jg caritas_LBB5_23
        mov qword[rbp - 192], rbx
        cvtsi2ss xmm8, ebx
        addss xmm8, dword[caritas_LCPI5_3]
        subss xmm8, dword[rbp - 240]
        movaps xmm0, dqword[rbp - 224]
        mulss xmm0, xmm8
        mulss xmm8, dword[rbp - 256]
        unpcklps xmm8, dqword[rbp - 272]
        movaps xmm1, dqword[rbp - 288]
        movlhps xmm0, xmm1
        shufps xmm0, xmm1, 226
        subps xmm8, xmm0
        divps xmm8, dqword[rbp - 128]
        xor ebx, ebx
        mov qword[rbp - 200], r12
caritas_LBB5_5:
        lea rax, [rbx + r13]
        cmp rax, r14
        jg caritas_LBB5_6
        movaps xmm1, xmm8
        shufps xmm1, xmm8, 85
        movaps xmm0, xmm6
        subss xmm0, xmm1
        subss xmm0, xmm8
        ucomiss xmm7, xmm0
        ja caritas_LBB5_22
        ucomiss xmm7, xmm1
        ja caritas_LBB5_22
        ucomiss xmm7, xmm8
        ja caritas_LBB5_22
        cmp dword[rbp - 176], 0
        je caritas_LBB5_13
        movss xmm3, dword[r10 + 8]
        mulss xmm3, xmm0
        movss xmm2, dword[r9 + 8]
        movss xmm4, dword[r8 + 8]
        unpcklps xmm4, xmm2
        mulps xmm4, xmm8
        movaps xmm2, xmm4
        shufps xmm2, xmm4, 85
        addss xmm2, xmm3
        addss xmm2, xmm4
        ucomiss xmm2, dword[r12 + 4*rbx]
        jae caritas_LBB5_22
        movss dword[r12 + 4*rbx], xmm2
caritas_LBB5_13:
        cmp r11d, 1
        jne caritas_LBB5_15
        mulss xmm0, dword[rbp - 48]
        movaps xmm1, dqword[rbp - 144]
        movaps dqword[rbp - 112], xmm8
        mulps xmm1, xmm8
        movaps xmm2, xmm1
        shufps xmm2, xmm1, 85
        addss xmm2, xmm0
        addss xmm2, xmm1
        mulss xmm2, dword[caritas_LCPI5_7]
        cvttss2si edi, xmm2
caritas_LBB5_20:
        call colour
        mov r8, qword[rbp - 80]
        mov r9, qword[rbp - 72]
        mov r10, qword[rbp - 64]
        movaps xmm5, dqword[rbp - 160]
        mov r11d, dword[rbp - 52]
        movss xmm6, dword[caritas_LCPI5_4]
        xorps xmm7, xmm7
        movaps xmm8, dqword[rbp - 112]
        jmp caritas_LBB5_21
caritas_LBB5_15:
        mov eax, dword[rbp - 44]
        jle caritas_LBB5_21
        movsd xmm2, qword[r10 + 16]
        movaps xmm3, xmm0
        shufps xmm3, xmm0, 0
        mulps xmm3, xmm2
        movsd xmm2, qword[r9 + 16]
        mulps xmm2, xmm1
        addps xmm2, xmm3
        movsd xmm3, qword[r8 + 16]
        movaps xmm4, xmm8
        shufps xmm4, xmm8, 0
        mulps xmm4, xmm3
        addps xmm4, xmm2
        cvttps2dq xmm2, xmm4
        cmp r11d, 3
        jne caritas_LBB5_18
        movss xmm3, dword[r10 + 24]
        mulss xmm3, xmm0
        movss xmm4, dword[r9 + 24]
        mulss xmm4, xmm1
        addss xmm4, xmm3
        movss xmm3, dword[r8 + 24]
        mulss xmm3, xmm8
        addss xmm3, xmm4
        cvttss2si eax, xmm3
        mulss xmm0, dword[r10 + 28]
        mulss xmm1, dword[r9 + 28]
        addss xmm1, xmm0
        movss xmm0, dword[r8 + 28]
        mulss xmm0, xmm8
        addss xmm0, xmm1
        cvttss2si ecx, xmm0
        shl ecx, 9
        lea edx, [rcx + rax]
        dec edx
        mov r12d, 262143
        and edx, r12d
        lea r15, [bump]
        movzx edx, byte[rdx + r15]
        lea esi, [rcx + rax]
        inc esi
        and esi, r12d
        movzx esi, byte[rsi + r15]
        lea edi, [rcx + rax]
        add edi, 261632
        and edi, r12d
        add eax, ecx
        add eax, 512
        and eax, r12d
        mov r12, qword[rbp - 200]
        movzx ecx, byte[rdi + r15]
        shl ecx, 8
        or ecx, edx
        movd xmm0, ecx
        xorps xmm3, xmm3
        punpcklbw xmm0, xmm3
        punpcklwd xmm0, xmm3
        movzx eax, byte[rax + r15]
        shl eax, 8
        or eax, esi
        movd xmm1, eax
        punpcklbw xmm1, xmm3
        punpcklwd xmm1, xmm3
        paddd xmm0, xmm2
        psubd xmm0, xmm1
        movdqa xmm2, xmm0
caritas_LBB5_18:
        pshufd xmm0, xmm2, 80
        pxor xmm0, dqword[caritas_LCPI5_5]
        pcmpgtd xmm0, dqword[caritas_LCPI5_6]
        movmskpd ecx, xmm0
        xor ecx, 3
        xor eax, eax
        cmp ecx, 3
        jne caritas_LBB5_21
        movaps dqword[rbp - 112], xmm8
        pshufd xmm0, xmm2, 85
        movd eax, xmm0
        shl eax, 9
        movd ecx, xmm2
        or ecx, eax
        lea rax, [env]
        movzx edi, byte[rcx + rax]
        jmp caritas_LBB5_20
caritas_LBB5_21:
        mov rcx, qword[rbp - 88]
        mov dword[rcx + 4*rbx], eax
caritas_LBB5_22:
        movaps xmm0, xmm8
        subps xmm0, xmm5
        addps xmm8, xmm5
        shufps xmm8, xmm0, 1
        shufps xmm8, xmm0, 226
        inc rbx
        jmp caritas_LBB5_5
caritas_LBB5_6:
        mov rbx, qword[rbp - 192]
        inc rbx
        add r12, 1400
        add qword[rbp - 88], 1720
        jmp caritas_LBB5_3
colour:
        push rbp
        mov rbp, rsp
        mov ecx, dword[red]
        imul ecx, edi
        shl ecx, 8
        and ecx, -65536
        mov eax, dword[green]
        imul eax, edi
        and eax, -256
        imul edi, dword[blue]
        sar edi, 8
        or eax, edi
        or eax, ecx
        pop rbp
        ret
        align 16
controls:
        db 0
        db 0
        db 2
        db 114,111,116,97,114,121,0,0,0,0,0
        db 1
        db 0
        db 3
        db 115,104,100,46,32,109,111,100,101,0,0
        db 2
        db 0
        db 4
        db 115,112,101,101,100,0,0,0,0,0,0
        db 3
        db 0
        db 5
        db 122,111,111,109,32,111,117,116,0,0,0
        db 4
        db 0
        db 6
        db 122,111,111,109,32,105,110,0,0,0,0
        db 5
        db 0
        db 0
        db 97,100,100,32,118,101,99,116,111,114,0
        db 6
        db 1
        db 7
        db 121,32,45,0,0,0,0,0,0,0,0
        db 6
        db 2
        db 8
        db 122,32,43,0,0,0,0,0,0,0,0
        db 7
        db 0
        db 9
        db 120,32,45,0,0,0,0,0,0,0,0
        db 7
        db 2
        db 10
        db 120,32,43,0,0,0,0,0,0,0,0
        db 8
        db 0
        db 11
        db 122,32,45,0,0,0,0,0,0,0,0
        db 8
        db 1
        db 12
        db 121,32,43,0,0,0,0,0,0,0,0
        db 9
        db 0
        db 0
        db 109,97,105,110,32,99,111,108,111,114,0
        db 10
        db 0
        db 13
        db 114,32,43,0,0,0,0,0,0,0,0
        db 10
        db 1
        db 14
        db 103,32,43,0,0,0,0,0,0,0,0
        db 10
        db 2
        db 15
        db 98,32,43,0,0,0,0,0,0,0,0
        db 11
        db 0
        db 16
        db 114,32,45,0,0,0,0,0,0,0,0
        db 11
        db 1
        db 17
        db 103,32,45,0,0,0,0,0,0,0,0
        db 11
        db 2
        db 18
        db 98,32,45,0,0,0,0,0,0,0,0
        db 12
        db 0
        db 0
        db 99,97,116,109,117,108,108,0,0,0,0
        db 13
        db 0
        db 19
        db 111,110,47,111,102,102,0,0,0,0,0
virtual at heart_bss
        align 4
red:
        rb 4
        align 4
green:
        rb 4
        align 4
blue:
        rb 4
        align 4
scale:
        rb 4
        align 4
mode:
        rb 4
        align 4
catmull:
        rb 4
        align 4
fast:
        rb 4
        align 16
normals:
        rb 10332
        align 16
bump:
        rb 262144
        align 16
env:
        rb 262144
        align 16
depth:
        rb 490000
        align 16
order:
        rb 6868
        align 4
sine:
        rb 4
        align 4
cosine:
        rb 4
        align 4
move_z:
        rb 4
        align 16
world:
        rb 27552
        align 4
move_x:
        rb 4
        align 4
move_y:
        rb 4
        align 16
screen:
        rb 27552
        align 4
axis:
        rb 4
        align 16
distance:
        rb 6868
        align 16
work:
        rb 6868
assert $ <= 0x1007fc000
end virtual
align 4
mesh_points:
        dd 3239833384,3206909949,1098753453
        dd 3239860587,3074732734,1098906791
        dd 3239525486,3206614650,1098810611
        dd 3239232057,3205865254,1098864519
        dd 3238965796,3204701098,1098910330
        dd 3238738068,3201905960,1098930910
        dd 3238558480,3198272822,1098947048
        dd 3238434487,3192356848,1098958142
        dd 3238371198,3179730055,1098963788
        dd 3238371198,1032244746,1098963788
        dd 3238434487,1044873093,1098958142
        dd 3238558480,1050788758,1098947048
        dd 3238738079,1054421895,1098930916
        dd 3238965796,1057217239,1098910334
        dd 3239232057,1058381395,1098864529
        dd 3239525498,1059130790,1098810611
        dd 3239833395,1059426089,1098753463
        dd 3240142301,1059246443,1098695501
        dd 3240438540,1058592036,1098639293
        dd 3240708936,1057485526,1098587437
        dd 3240941412,1054980218,1098542403
        dd 3241125542,1051272395,1098506431
        dd 3241253070,1045527122,1098481359
        dd 3241318296,1032705878,1098468475
        dd 3241318296,3180191257,1098468475
        dd 3241253070,3193011634,1098481359
        dd 3241125531,3198756838,1098506431
        dd 3240941400,3202464298,1098542403
        dd 3240708936,3204969389,1098587437
        dd 3240438529,3206075899,1098639293
        dd 3240142290,3206730305,1098695501
        dd 3239133170,3214770491,1098406161
        dd 3239746825,3215117907,1098290427
        dd 3238550753,3213987378,1098514249
        dd 3238024735,3212795984,1098610619
        dd 3237151322,3209794050,1098691875
        dd 3236448244,3206261883,1098755279
        dd 3235964576,3200232051,1098798715
        dd 3235718266,3187764025,1098820785
        dd 3235718290,1040279565,1098820797
        dd 3235964598,1052747996,1098798715
        dd 3236448266,1058778030,1098755279
        dd 3237151346,1062310195,1098691887
        dd 3238024758,1065312130,1098610631
        dd 3238550775,1066503625,1098514259
        dd 3239133182,1067286739,1098406161
        dd 3239746847,1067634153,1098290441
        dd 3240364523,1067513513,1098171759
        dd 3240958259,1066913308,1098055347
        dd 3241500921,1065848129,1097946729
        dd 3241967706,1063366847,1097851457
        dd 3242337408,1059680415,1097774699
        dd 3242593404,1053954554,1097720857
        dd 3242724285,1041125727,1097693089
        dd 3242724285,3188610258,1097693089
        dd 3242593392,3201438642,1097720847
        dd 3242337397,3207164465,1097774699
        dd 3241967695,3210850898,1097851445
        dd 3241500910,3213331885,1097946719
        dd 3240958236,3214397064,1098055337
        dd 3240364500,3214997269,1098171749
        dd 3238671267,3219424485,1097687585
        dd 3239585353,3220009463,1097509865
        dd 3237612988,3218227427,1097852773
        dd 3236062238,3216499049,1097999627
        dd 3234750410,3214322193,1098123303
        dd 3233726494,3210723994,1098219809
        dd 3233025568,3205089930,1098286011
        dd 3232669768,3191481628,1098319681
        dd 3232669768,1043997186,1098319681
        dd 3233025568,1057606263,1098286011
        dd 3233726540,1063240145,1098219823
        dd 3234750456,1066838445,1098123313
        dd 3236062282,1069015298,1097999651
        dd 3237613034,1070743676,1097852783
        dd 3238671301,1071940733,1097687595
        dd 3239585387,1072525709,1097509875
        dd 3240508501,1072430540,1097326493
        dd 3241397413,1071616790,1097145319
        dd 3242210141,1070091623,1096975045
        dd 3242908689,1067914676,1096824675
        dd 3243461150,1065032230,1096702833
        dd 3243843099,1058778927,1096616977
        dd 3244038152,1045622818,1096572589
        dd 3244038141,3193107366,1096572589
        dd 3243843088,3206262799,1096616977
        dd 3243461128,3212516102,1096702823
        dd 3242908666,3215398435,1096824665
        dd 3242210118,3217575470,1096975033
        dd 3241397390,3219100547,1097145307
        dd 3240508468,3219914294,1097326481
        dd 3238119927,3222393973,1096646977
        dd 3239322049,3222809822,1096402777
        dd 3235977628,3221608639,1096874073
        dd 3233961816,3219791930,1097076435
        dd 3232269056,3217050128,1097247501
        dd 3230957298,3213841175,1097381589
        dd 3230064762,3207670576,1097473971
        dd 3229613051,3195002726,1097521115
        dd 3229613095,1047519029,1097521115
        dd 3230064785,1060186913,1097473983
        dd 3230957342,1066357429,1097381601
        dd 3232269102,1069566470,1097247513
        dd 3233961860,1072308181,1097076445
        dd 3235977696,1074124941,1096874093
        dd 3238119962,1074910275,1096646991
        dd 3239322083,1075326122,1096402801
        dd 3240539953,1075314474,1096150519
        dd 3241714045,1074832823,1095900689
        dd 3242786769,1073873237,1095665187
        dd 3243706882,1071201756,1095456571
        dd 3244432575,1067666055,1095287079
        dd 3244932921,1061840679,1095167395
        dd 3245187942,1049169942,1095105443
        dd 3245187942,3196654047,1095105431
        dd 3244932908,3209324555,1095167385
        dd 3244432552,3215149816,1095287067
        dd 3243706859,3218685606,1095456561
        dd 3242786735,3221356940,1095665163
        dd 3241714011,3222316525,1095900675
        dd 3240539919,3222798175,1096150497
        dd 3236906508,3224165993,1095279125
        dd 3238920230,3224687343,1094964351
        dd 3234165500,3223244248,1095573075
        dd 3231737102,3221982384,1095836505
        dd 3229714333,3219588808,1096060653
        dd 3226705246,3215835484,1096237545
        dd 3224604572,3210245964,1096360085
        dd 3223547778,3197317841,1096422865
        dd 3223547778,1049834177,1096422875
        dd 3224604618,1062762125,1096360097
        dd 3226705337,1068351741,1096237555
        dd 3229714400,1072105153,1096060673
        dd 3231737172,1074498688,1095836527
        dd 3234165594,1075760551,1095573101
        dd 3236906576,1076682294,1095279137
        dd 3238920275,1077203645,1094964373
        dd 3240409106,1077240035,1094640081
        dd 3241844859,1076715421,1094319437
        dd 3243154285,1075599847,1094017375
        dd 3244273676,1073929749,1093749881
        dd 3245152933,1069862396,1093532567
        dd 3245756843,1064556377,1093379117
        dd 3246063801,1051003729,1093299695
        dd 3246063801,3198488202,1093299685
        dd 3245756832,3212040255,1093379117
        dd 3245152910,3217346250,1093532553
        dd 3244273642,3221413453,1093749857
        dd 3243154250,3223083550,1094017365
        dd 3241844814,3224199123,1094319415
        dd 3240409061,3224723737,1094640059
        dd 3235303008,3225629617,1093587151
        dd 3238339872,3226210653,1093199841
        dd 3232161968,3224652946,1093950971
        dd 3229181660,3223329267,1094279149
        dd 3224614996,3221642355,1094560321
        dd 3221045872,3217882182,1094783619
        dd 3216381092,3212912586,1094939131
        dd 3214046891,3199256041,1095019073
        dd 3214046891,1051772024,1095019085
        dd 3216381185,1065428935,1094939141
        dd 3221046055,1070398529,1094783629
        dd 3224615133,1074158660,1094560333
        dd 3229181843,1075845570,1094279173
        dd 3232162060,1077169249,1093950995
        dd 3235303122,1078145919,1093587173
        dd 3238339929,1078726954,1093199877
        dd 3240056705,1078804992,1092802791
        dd 3241710828,1078263519,1092411757
        dd 3243214671,1077038818,1092044603
        dd 3244494163,1075157669,1091720369
        dd 3245493800,1071723921,1091457589
        dd 3246176977,1066108710,1091272383
        dd 3246457148,1052563791,1091176635
        dd 3246457148,3200047903,1091176621
        dd 3246176955,3213592564,1091272371
        dd 3245493767,3219207773,1091457579
        dd 3244494130,3222641373,1091720355
        dd 3243214627,3224522520,1092044581
        dd 3241710782,3225747266,1092411721
        dd 3240056649,3226288693,1092802769
        dd 3233407110,3226798621,1091588185
        dd 3237096556,3227366197,1091130087
        dd 3229983324,3225871212,1092020891
        dd 3224361889,3224597973,1092413387
        dd 3217677942,3222892389,1092751467
        dd 3207684288,3220060939,1093021239
        dd 3184967680,3214417630,1093209825
        dd 3207684837,1072577289,1093021263
        dd 3184970624,1066933982,1093209835
        dd 3217678309,1075408741,1092751489
        dd 3224362072,1077114322,1092413409
        dd 3229983416,1078387515,1092020913
        dd 3233407200,1079314924,1091588217
        dd 3237096672,1079882499,1091130123
        dd 3239427474,1079972231,1090662893
        dd 3241232203,1079426814,1089891034
        dd 3242865048,1078139572,1089035318
        dd 3244245421,1076114761,1088282934
        dd 3245316411,1073197244,1087675590
        dd 3246043793,1067031496,1087248958
        dd 3246400967,1053817135,1087028866
        dd 3246400962,3201301608,1087028842
        dd 3246043782,3214515260,1087248934
        dd 3245316389,3220681096,1087675570
        dd 3244245375,3223598465,1088282886
        dd 3242864991,3225623274,1089035250
        dd 3241232145,3226910516,1089890990
        dd 3239427416,3227455929,1090662873
        dd 3231247500,3227702373,1088116358
        dd 3235081038,3228165807,1087071686
        dd 3225773896,3226933173,1089106738
        dd 3217937440,3225813790,1090008114
        dd 3201285138,3224165945,1090652923
        dd 3217937808,1078330142,1090008182
        dd 3201286608,1076682297,1090652947
        dd 3225774126,1079449476,1089106810
        dd 3231247616,1080218677,1088116430
        dd 3235081152,1080682108,1087071734
        dd 3238489210,1080730237,1086010526
        dd 3240351710,1080174307,1084975098
        dd 3242024765,1078862049,1084012090
        dd 3243426913,1076763368,1083169634
        dd 3244505030,1073984132,1082492882
        dd 3245231426,1067690889,1081908532
        dd 3245595758,1054724243,1081421532
        dd 3245595746,3202208349,1081421484
        dd 3245231415,3215174742,1081908484
        dd 3244504997,3221467881,1082492858
        dd 3243426879,3224247117,1083169586
        dd 3242024708,3226345750,1084012046
        dd 3240351653,3227658008,1084975050
        dd 3238489142,3228213936,1086010454
        dd 3228219945,3228370692,1083143278
        dd 3232689166,3228639661,1081857628
        dd 3221200050,3227849568,1084233630
        dd 3205170721,3226955604,1085226250
        dd 3221200510,1080365874,1084233698
        dd 3205171638,1079471956,1085226322
        dd 3228220175,1080886997,1083143346
        dd 3232689280,1081155965,1081857764
        dd 3236501450,1081094329,1079526516
        dd 3239060174,1080500650,1077257660
        dd 3240667109,1079184131,1075154988
        dd 3241997494,1077073986,1072905384
        dd 3243007803,1074249521,1069977144
        dd 3243697151,1068050451,1068029424
        dd 3244058117,1055233271,1067122136
        dd 3244058106,3202717731,1067122048
        dd 3243697128,3215534303,1068029424
        dd 3243007768,3221733224,1069976960
        dd 3241997448,3224557687,1072905208
        dd 3240667052,3226667833,1075154908
        dd 3239060118,3227984349,1077257572
        dd 3236501314,3228578029,1079526380
        dd 3223528430,3228816767,1073537120
        dd 3230064288,3228823838,1068661704
        dd 3212699845,3228591440,1075945756
        dd 3223528659,1081333119,1073537304
        dd 3212700944,1081107792,1075945892
        dd 3230064402,1081340142,1068661888
        dd 3233677644,1081101900,1063468160
        dd 3237175958,1080428865,1053990112
        dd 3239185538,1079109311,3163526656
        dd 3240547840,1077034332,3200503296
        dd 3241614844,1074246848,3207278304
        dd 3242345487,1068078459,3210575184
        dd 3242716016,1055295997,3212250352
        dd 3242716016,3202780449,3212250352
        dd 3242345466,3215562218,3210575360
        dd 3241614808,3221730549,3207278480
        dd 3240547795,3224518033,3200503968
        dd 3239185493,3226593009,3163544064
        dd 3237175820,3227912564,1053989376
        dd 3233677506,3228585550,1063467616
        dd 3217844904,3229024238,3194608448
        dd 3226150544,3228745390,3207511088
        dd 3190337936,3229085463,1045798208
        dd 3217845364,1081540590,3194606272
        dd 3190341608,1081601815,1045800384
        dd 3226150820,1081261739,3207510544
        dd 3231320240,1080801298,3214002888
        dd 3234692518,1080006944,3217707360
        dd 3237805664,1078670622,3221123048
        dd 3239245724,1076658592,3222652792
        dd 3240304864,1073975705,3223826328
        dd 3241034386,1067763130,3224637816
        dd 3241405696,1054888491,3225051664
        dd 3241405686,3202372574,3225051712
        dd 3241034362,3215246977,3224637856
        dd 3240304841,3221459405,3223826376
        dd 3239245690,3224142292,3222652884
        dd 3237805550,3226154320,3221123232
        dd 3234692406,3227490644,3217707632
        dd 3231320102,3228284949,3214003072
        dd 3209905121,3228942981,3221579552
        dd 3222391784,3228409394,3223325196
        dd 1040700344,3229135450,3207395968
        dd 1040751088,3229104725,3219574680
        dd 1040695936,1081651802,3207395440
        dd 3209906220,1081459287,3221579416
        dd 1040746688,1081621031,3219574504
        dd 3222392014,1080925700,3223325060
        dd 3228796002,1080237031,3225144392
        dd 3232378212,1079296979,3226957696
        dd 3235334350,1077927345,3228668128
        dd 3237902330,1075990363,3229893920
        dd 3238972800,1073180751,3230498680
        dd 3239679006,1067126490,3230920306
        dd 3240039554,1054032148,3231136410
        dd 3240039542,3201516220,3231136410
        dd 3239678984,3214610244,3230920328
        dd 3238972777,3220664505,3230498704
        dd 3237902240,3223474017,3229893966
        dd 3235334260,3225411043,3228668216
        dd 3232378120,3226780674,3226957832
        dd 3228795773,3227720681,3225144484
        dd 3191668512,3228496906,3228766200
        dd 3216971428,3227792330,3230023694
        dd 1040800384,3228566470,3228361592
        dd 3191672192,1081013258,3228766064
        dd 1040796704,1081082822,3228361500
        dd 3216971888,1080308682,3230023626
        dd 3224905726,1079434794,3230918972
        dd 3230156674,1078358466,3231831624
        dd 3232872576,1076952035,3232706738
        dd 3235245594,1075096582,3233486679
        dd 3237140722,1071765258,3234119219
        dd 3238230134,1066227089,3234563368
        dd 3238567126,1052803099,3234792070
        dd 3238567126,3200287164,3234792093
        dd 3238230111,3213710840,3234563391
        dd 3237140676,3219249009,3234119241
        dd 3235245526,3222580234,3233486723
        dd 3232872484,3224435731,3232706782
        dd 3230156559,3225842161,3231831668
        dd 3224905496,3226918489,3230919016
        dd 1040815616,3227959059,3231277376
        dd 1040822848,3227434173,3232860236
        dd 3209569223,3226846204,3233527739
        dd 1040811200,1080475411,3231277308
        dd 1040819176,1079950525,3232860166
        dd 3209570138,1079362556,3233527693
        dd 3221308255,1078392049,3234413432
        dd 3226406149,1077230883,3235326384
        dd 3230408624,1075811264,3236208875
        dd 3232512334,1074051298,3237000581
        dd 3234198474,1070091173,3237646286
        dd 3235373618,1064945589,3238052272
        dd 3235976272,1051317727,3238169920
        dd 3235976248,3198801782,3238169932
        dd 3235373598,3212429441,3238052272
        dd 3234198430,3217574922,3237646309
        dd 3232512266,3221534995,3237000626
        dd 3230408532,3223294915,3236208921
        dd 3226405966,3224714533,3235326429
        dd 3221308026,3225875742,3234413499
        dd 1040840960,3225725872,3236763110
        dd 3193795272,3225512555,3237050297
        dd 3193798936,1078028907,3237050251
        dd 1040838024,1078242178,3236763065
        dd 3214841894,1077078023,3237905400
        dd 3222325351,1075921027,3238394794
        dd 3226367900,1074545368,3238820986
        dd 3229767270,1072085938,3239203728
        dd 3231194253,1068277325,3239516462
        dd 3232190932,1062605680,3239737529
        dd 3232702834,1049701473,3239851892
        dd 3232702810,3197185156,3239851892
        dd 3232190909,3210089526,3239737540
        dd 3231194208,3215761071,3239516474
        dd 3229767202,3219569593,3239203750
        dd 3226367762,3222029062,3238820996
        dd 3222325168,3223404722,3238394816
        dd 3214841528,3224561671,3237905445
        dd 1040858368,3224243260,3238748475
        dd 1040855432,1076759612,3238748452
        dd 1040864848,1076112457,3239313377
        dd 3205300182,1075444951,3239642677
        dd 3215907708,1074401390,3240043240
        dd 3221782974,1072568497,3240428384
        dd 3224609748,1069675510,3240773114
        dd 3226882861,1066393141,3241054353
        dd 3228472562,1060197428,3241253088
        dd 3229289846,1047511053,3241355906
        dd 3229289800,3194994751,3241355906
        dd 3228472516,3207681270,3241253100
        dd 3226882814,3213876886,3241054364
        dd 3224609656,3217159163,3240773126
        dd 3221782836,3220052240,3240428396
        dd 3215907433,3221885083,3240043251
        dd 3205299631,3222928599,3239642688
        dd 1040867776,3223596103,3239313388
        dd 1040900376,1073342095,3241097792
        dd 3205646423,1071500146,3241487071
        dd 3213976394,1069460518,3241803363
        dd 3218129521,1067088337,3242084613
        dd 3221346415,1063506266,3242313112
        dd 3222513744,1057733343,3242474199
        dd 3223114084,1044146577,3242557438
        dd 3223114084,3191630981,3242557450
        dd 3222513697,3205217181,3242474199
        dd 3221346324,3210990101,3242313123
        dd 3218129338,3214572079,3242084625
        dd 3213976210,3216944259,3241803386
        dd 3205646055,3218983796,3241487082
        dd 1040902568,3220825743,3241097803
        dd 1040907624,1072137786,3241406584
        dd 1040937352,1067391342,3242560531
        dd 3196369364,1065895450,3242801425
        dd 3205769510,1063056520,3242997861
        dd 3210067020,1059241925,3243156443
        dd 3212952819,1053250513,3243267792
        dd 3213724329,1040596473,3243325199
        dd 3213724328,3188080859,3243325199
        dd 3212952819,3200734167,3243267792
        dd 3210066838,3206725577,3243156454
        dd 3205769325,3210540172,3242997861
        dd 3196368994,3213379099,3242801425
        dd 1040940280,3214554766,3242609182
        dd 1040909816,3219621524,3241406607
        dd 1040951864,1062203617,3243057771
        dd 1040959112,1057931120,3243306313
        dd 1040967088,1032530545,3243542232
        dd 1041731352,1045995610,3243531832
        dd 1040967088,3180014189,3243542232
        dd 1041731352,3193479981,3243531832
        dd 1040329856,1053817549,1093386977
        dd 1040329856,3201301195,1093386977
        dd 1050272912,3198133938,3243455946
        dd 1040959832,3205414768,3243306313
        dd 1055531732,3202850018,3243357920
        dd 1040952584,3209687267,3243057771
        dd 1057872222,3204794984,3243296298
        dd 1055144892,1058582264,3243246888
        dd 1040964176,1052511273,3243451867
        dd 1054552840,1054045231,3243383196
        dd 3159196288,3198139014,3243455946
        dd 3195713968,3204805680,3243296286
        dd 3159207936,1050655366,3243455946
        dd 3187950992,1054057557,3243383185
        dd 3197150662,3205460631,3243262319
        dd 1040637200,1081481312,1050370656
        dd 1040394320,1080561155,1077661580
        dd 1040332688,1080165157,1080895188
        dd 1040234096,1078611801,1085705250
        dd 1040213800,1077270176,1088446874
        dd 1040225408,1075320415,1090834109
        dd 1040246456,1073915842,1091619681
        dd 1040297936,1067211243,1092829155
        dd 1040323328,1058217536,1093286639
        dd 1040324056,3205701184,1093286639
        dd 1040299416,3214694892,1092829145
        dd 1040227624,3222804062,1090834087
        dd 1040248648,3221399489,1091619659
        dd 1040216728,3224753824,1088446826
        dd 1040237744,3226095495,1085705182
        dd 1040336360,3227648805,1080895052
        dd 1040397992,3228044803,1077661492
        dd 1040641608,3228964960,1050369600
        dd 1092734208,897456412,1098906631
        dd 1092708874,3206882908,1098753307
        dd 1092408794,3206585434,1098810453
        dd 1092122876,3205835677,1098864371
        dd 1091863436,3204672972,1098910256
        dd 1091641531,3201856598,1098930836
        dd 1091466498,3198234337,1098946968
        dd 1091345644,3192308158,1098958066
        dd 1091283941,3179695034,1098963716
        dd 1091283941,1032211607,1098963716
        dd 1091345632,1044824620,1098958066
        dd 1091466498,1050750745,1098946976
        dd 1091641520,1054373006,1098930836
        dd 1091863425,1057189352,1098910256
        dd 1092122865,1058352238,1098864371
        dd 1092408794,1059101997,1098810465
        dd 1092708862,1059399291,1098753307
        dd 1093010019,1059222909,1098695355
        dd 1093298950,1058572310,1098639137
        dd 1093562832,1057469788,1098587267
        dd 1093789834,1054956722,1098542243
        dd 1093969740,1051256513,1098506271
        dd 1094094402,1045509136,1098481187
        dd 1094158178,1032694561,1098468317
        dd 1094158188,3180177920,1098468317
        dd 1094094402,3192991914,1098481187
        dd 1093969740,3198740090,1098506261
        dd 1093789847,3202439938,1098542243
        dd 1093562844,3204953403,1098587267
        dd 1093298962,3206055744,1098639137
        dd 1093010019,3206706345,1098695343
        dd 1092628002,3215089069,1098290271
        dd 1092030062,3214737122,1098406005
        dd 1091462487,3213951653,1098514089
        dd 1090949521,3212725442,1098610461
        dd 1090505888,3209730760,1098691729
        dd 1089818782,3206211646,1098755119
        dd 1089345630,3200167833,1098798569
        dd 1089104488,3187718979,1098820637
        dd 1089104488,1040236148,1098820637
        dd 1089345608,1052684233,1098798569
        dd 1089818762,1058728202,1098755129
        dd 1090505866,1062247316,1098691741
        dd 1090949498,1065242000,1098610471
        dd 1091462476,1066468109,1098514099
        dd 1092030040,1067253579,1098406015
        dd 1092627979,1067605527,1098290281
        dd 1093230054,1067490508,1098171603
        dd 1093809345,1066896194,1098055189
        dd 1094339555,1065836273,1097946559
        dd 1094796383,1063351839,1097851287
        dd 1095158799,1059671571,1097774539
        dd 1095410093,1053945569,1097720677
        dd 1095538708,1041120811,1097692919
        dd 1095538708,3188603572,1097692919
        dd 1095410104,3201428774,1097720677
        dd 1095158810,3207155000,1097774529
        dd 1094796405,3210835270,1097851275
        dd 1094339578,3213319812,1097946559
        dd 1093809367,3214379735,1098055177
        dd 1093230077,3214974140,1098171589
        dd 1092476285,3219962045,1097509695
        dd 1091585585,3219366916,1097687425
        dd 1090743195,3218164240,1097852613
        dd 1089450996,3216436134,1097999481
        dd 1088164502,3214265987,1098123167
        dd 1087157264,3210635512,1098219675
        dd 1086465856,3205033898,1098285863
        dd 1086114224,3191404695,1098319547
        dd 1086114224,1043921122,1098319547
        dd 1086465832,1057550267,1098285873
        dd 1087157242,1063152065,1098219675
        dd 1088164456,1066782350,1098123167
        dd 1089450952,1068952589,1097999491
        dd 1090743161,1070680604,1097852635
        dd 1091585551,1071883373,1097687435
        dd 1092476262,1072478411,1097509717
        dd 1093375789,1072395389,1097326323
        dd 1094243059,1071593332,1097145149
        dd 1095037773,1070077683,1096974873
        dd 1095722816,1067907354,1096824493
        dd 1096266260,1065025565,1096702653
        dd 1096642974,1058776251,1096616797
        dd 1096835705,1045620818,1096572407
        dd 1096835705,3193103564,1096572407
        dd 1096642974,3206259674,1096616785
        dd 1096266272,3212508990,1096702641
        dd 1095722839,3215390892,1096824483
        dd 1095037796,3217561312,1096974863
        dd 1094243082,3219076872,1097145137
        dd 1093375823,3219878929,1097326311
        dd 1092227076,3222774556,1096402619
        dd 1091054842,3222350460,1096646821
        dd 1089380458,3221560958,1096873927
        dd 1087399110,3219698744,1097076287
        dd 1085725432,3216968906,1097247355
        dd 1084420472,3213779262,1097381465
        dd 1083527822,3207594063,1097473847
        dd 1083074904,3194899710,1097520991
        dd 1083074904,1047416117,1097520991
        dd 1083527798,1060110430,1097473857
        dd 1084420448,1066295622,1097381475
        dd 1085725388,1069485267,1097247365
        dd 1087399064,1072215105,1097076297
        dd 1089380388,1074077362,1096873937
        dd 1091054808,1074866865,1096646831
        dd 1092227042,1075290916,1096402641
        dd 1093413427,1075289421,1096150349
        dd 1094558401,1074817378,1095900519
        dd 1095607502,1073865225,1095665007
        dd 1096511039,1071194980,1095456391
        dd 1097226842,1067663811,1095286887
        dd 1097722361,1061839819,1095167195
        dd 1097975637,1049170037,1095105235
        dd 1097975637,3196653227,1095105235
        dd 1097722373,3209323241,1095167185
        dd 1097226865,3215147346,1095286875
        dd 1096511073,3218678516,1095456369
        dd 1095607536,3221348817,1095664995
        dd 1094558434,3222300971,1095900493
        dd 1093413461,3222773014,1096150327
        dd 1091843460,3224638256,1094964193
        dd 1090304376,3224106030,1095278967
        dd 1087610976,3223180254,1095572941
        dd 1085204490,3221922378,1095836369
        dd 1083179726,3219489825,1096060539
        dd 1081084375,3215764600,1096237431
        dd 1078940693,3210163110,1096359997
        dd 1077855573,3197264166,1096422773
        dd 1077855531,1049780536,1096422773
        dd 1078940649,1062679654,1096359997
        dd 1081084331,1068280957,1096237443
        dd 1083179680,1072006273,1096060549
        dd 1085204422,1074438735,1095836391
        dd 1087610886,1075696656,1095572951
        dd 1090304286,1076622434,1095278991
        dd 1091843415,1077154662,1094964215
        dd 1093293761,1077205464,1094639913
        dd 1094692816,1076694946,1094319257
        dd 1095972603,1075590023,1094017195
        dd 1097072022,1073926226,1093749687
        dd 1097940549,1069860787,1093532367
        dd 1098540245,1064556244,1093378919
        dd 1098846217,1051004555,1093299485
        dd 1098846217,3198487377,1093299485
        dd 1098540267,3212039482,1093378905
        dd 1097940573,3217344322,1093532357
        dd 1097072055,3221409816,1093749675
        dd 1095972638,3223073615,1094017183
        dd 1094692862,3224178539,1094319235
        dd 1093293807,3224689058,1094639889
        dd 1091284280,3226146066,1093199685
        dd 1088742590,3225553295,1093586991
        dd 1085634430,3224575446,1093950835
        dd 1082863216,3223261647,1094279025
        dd 1078946949,3221591958,1094560219
        dd 1075348934,3217818913,1094783541
        dd 1072065668,3212880588,1094939073
        dd 1069595416,3199218327,1095019027
        dd 1069595416,1051734689,1095019027
        dd 1072065484,1065396942,1094939085
        dd 1075348843,1070335268,1094783551
        dd 1078946811,1074108313,1094560229
        dd 1082863148,1075778048,1094279049
        dd 1085634316,1077091848,1093950857
        dd 1088742500,1078069652,1093587027
        dd 1091284224,1078662472,1093199707
        dd 1092957767,1078758730,1092802621
        dd 1094568269,1078236021,1092411585
        dd 1096036073,1077025867,1092044433
        dd 1097291376,1075153284,1091720189
        dd 1098278515,1071722223,1091457403
        dd 1098932509,1066108735,1091272183
        dd 1099105225,1052564256,1091176423
        dd 1099105225,3200047438,1091176423
        dd 1098932520,3213592267,1091272171
        dd 1098278539,3219205756,1091457381
        dd 1097291422,3222636829,1091720175
        dd 1096036118,3224509458,1092044411
        dd 1094568326,3225719658,1092411551
        dd 1092957823,3226242324,1092802599
        dd 1090512210,3227285976,1091129931
        dd 1086877170,3226708613,1091588047
        dd 1083455898,3225786551,1092020765
        dd 1078682195,3224532484,1092413295
        dd 1073405840,3222852644,1092751411
        dd 1065516250,3220027402,1093021207
        dd 1052994668,3214411103,1093209811
        dd 1052994296,1066927456,1093209825
        dd 1065516064,1072543755,1093021229
        dd 1073405564,1075368998,1092751421
        dd 1078682009,1077048839,1092413321
        dd 1083455808,1078302909,1092020789
        dd 1086877078,1079224971,1091588071
        dd 1090512118,1079802382,1091129963
        dd 1092349391,1079912370,1090662735
        dd 1094105617,1079389935,1089890710
        dd 1095696428,1078121544,1089034978
        dd 1097047627,1076108292,1088282586
        dd 1098102983,1073194365,1087675246
        dd 1098824619,1067031249,1087248590
        dd 1099049008,1053817961,1087028498
        dd 1099049014,3201301145,1087028474
        dd 1098824643,3214514782,1087248566
        dd 1098103017,3220677901,1087675222
        dd 1097047661,3223591837,1088282546
        dd 1095696474,3225605137,1089034930
        dd 1094105674,3226873572,1089890666
        dd 1092349448,3227395966,1090662713
        dd 1088532854,3228071946,1087071418
        dd 1084727120,3227604344,1088116110
        dd 1080130229,3226850690,1089106558
        dd 1073665338,3225762489,1090008002
        dd 1060432058,3224149902,1090652901
        dd 1060431328,1076666255,1090652923
        dd 1073664968,1078278843,1090008046
        dd 1080129999,1079367044,1089106606
        dd 1084727008,1080120747,1088116178
        dd 1088532740,1080588348,1087071462
        dd 1091434060,1080656011,1086010226
        dd 1093247047,1080125869,1084974798
        dd 1094873990,1078836498,1084011814
        dd 1096242149,1076753001,1083169334
        dd 1097300518,1073981152,1082492606
        dd 1098018337,1067689915,1081907932
        dd 1098380189,1054724339,1081420884
        dd 1098380199,3202207165,1081420884
        dd 1098018361,3215173359,1081907884
        dd 1097300552,3221464698,1082492558
        dd 1096242194,3224236592,1083169286
        dd 1094874047,3226320135,1084011746
        dd 1093247104,3227609464,1084974750
        dd 1091434117,3228139651,1086010178
        dd 1086160650,3228536692,1081857172
        dd 1082377350,3228272892,1083143070
        dd 1075417545,3227780319,1084233494
        dd 1062937112,3226930723,1085226206
        dd 1062936372,1079447078,1085226250
        dd 1075417315,1080296674,1084233542
        dd 1082377236,1080789246,1083143118
        dd 1086160538,1081053095,1081857316
        dd 1089916646,1081006871,1079526004
        dd 1091980788,1080439250,1077257148
        dd 1093541315,1079148654,1075154532
        dd 1094834811,1077057363,1072904464
        dd 1095821600,1074243368,1069976304
        dd 1096498927,1068046938,1068028576
        dd 1096855304,1055231184,1067121208
        dd 1096855304,3202714380,1067121208
        dd 1096498949,3215530474,1068028496
        dd 1095821634,3221726960,1069976120
        dd 1094834857,3224540955,1072904280
        dd 1093541361,3226632248,1075154388
        dd 1091980833,3227922845,1077257060
        dd 1089916760,3228490510,1079525868
        dd 1083531058,3228718738,1068660880
        dd 1077832687,3228728756,1073536488
        dd 1068232216,3228545894,1075945580
        dd 1068231754,1081062248,1075945716
        dd 1077832457,1081245111,1073536672
        dd 1083530946,1081235096,1068661160
        dd 1087121596,1081004649,1063466512
        dd 1090534317,1080354866,1053986720
        dd 1092087809,1079062185,3163585536
        dd 1093411964,1077009097,3200506944
        dd 1094451525,1074235436,3207280160
        dd 1095166060,1068069868,3210577216
        dd 1095529598,1055288100,3212252384
        dd 1095529609,3202771306,3212252384
        dd 1095166082,3215553406,3210577392
        dd 1094451560,3221719029,3207280528
        dd 1093412009,3224492737,3200507680
        dd 1092087854,3226545781,3163603456
        dd 1090534374,3227838460,1053985632
        dd 1087121708,3228488247,1063465984
        dd 1080520783,3228646637,3207512544
        dd 1073647748,3228955124,3194612096
        dd 1055531060,3229070962,1045797440
        dd 1055529216,1081587268,1045799616
        dd 1073647286,1081471479,3194609920
        dd 1080520549,1081162992,3207512000
        dd 1084779916,1080700196,3214003712
        dd 1088108804,1079923065,3217708352
        dd 1090834817,1078611851,3221124064
        dd 1092139969,1076623160,3222653348
        dd 1093170050,1073957177,3223826928
        dd 1093880721,1067746651,3224638412
        dd 1094243126,1054870437,3225052312
        dd 1094243138,3202353649,3225052312
        dd 1093880744,3215230192,3224638456
        dd 1093170084,3221440770,3223826976
        dd 1092140014,3224106800,3222653440
        dd 1090834862,3226095490,3221124336
        dd 1088108916,3227406707,3217708632
        dd 1084780028,3228183793,3214003976
        dd 1076672926,3228325371,3223325516
        dd 1066812638,3228899337,3221579736
        dd 1066812086,1081415692,3221579600
        dd 1076672696,1080841726,3223325376
        dd 1082662224,1080139780,3225144800
        dd 1085825380,1079208519,3226958244
        dd 1088732436,1077859417,3228668724
        dd 1090879047,1075944960,3229894264
        dd 1091871897,1073127471,3230499024
        dd 1092558720,1067099948,3230920668
        dd 1092909512,1054000669,3231136770
        dd 1092909512,3201483889,3231136770
        dd 1092558731,3214583490,3230920690
        dd 1091871920,3220611014,3230499046
        dd 1090879093,3223428556,3229894286
        dd 1088732528,3225343060,3228668812
        dd 1085825494,3226692161,3226958380
        dd 1082662336,3227623422,3225144936
        dd 1072753870,3227729743,3230023830
        dd 1056416396,3228481360,3228766292
        dd 1056414196,1080997667,3228766156
        dd 1072753410,1080246053,3230023760
        dd 1079253205,1079349551,3230919172
        dd 1083615736,1078272727,3231831878
        dd 1086311880,1076880027,3232707058
        dd 1088643248,1075043927,3233487021
        dd 1090494372,1071697564,3234119561
        dd 1091148095,1066190575,3234563733
        dd 1091476013,1052757473,3234792458
        dd 1091476024,3200240702,3234792458
        dd 1091148107,3213674119,3234563756
        dd 1090494440,3219181200,3234119584
        dd 1088643340,3222527568,3233487067
        dd 1086311970,3224363670,3232707102
        dd 1083615828,3225756369,3231831948
        dd 1079253437,3226833196,3230919216
        dd 1066647306,1079324716,3233527762
        dd 1075554493,1078325749,3234413612
        dd 1080779279,1077155837,3235326606
        dd 1083866736,1075742383,3236209178
        dd 1085954922,1073996648,3237000901
        dd 1087614984,1070015409,3237646606
        dd 1088766470,1064858599,3238052432
        dd 1089355618,1051261577,3238170092
        dd 1089355642,3198745178,3238170103
        dd 1088766494,3212342227,3238052444
        dd 1087615028,3217499048,3237646652
        dd 1085954992,3221480291,3237000923
        dd 1083866804,3223225981,3236209199
        dd 1080779509,3224639483,3235326674
        dd 1075554723,3225809394,3234413658
        dd 1066647764,3226808407,3233527806
        dd 1057289966,1078014949,3237050274
        dd 1070518002,1077034519,3237905490
        dd 1076607751,1075863565,3238394885
        dd 1080740305,1074487272,3238821088
        dd 1083224610,1071986333,3239203852
        dd 1084647650,1068203644,3239516588
        dd 1085635262,1062516872,3239737666
        dd 1086140796,1049642414,3239852028
        dd 1086140796,3197126025,3239852028
        dd 1085635306,3210000502,3239737666
        dd 1084647696,3215687285,3239516599
        dd 1083224678,3219469884,3239203864
        dd 1080740443,3221970916,3238821110
        dd 1076607890,3223347210,3238394907
        dd 1070518370,3224518164,3237905558
        dd 1057290700,3225498597,3237050320
        dd 1063382476,1075424060,3239642699
        dd 1071647896,1074365271,3240043297
        dd 1076049376,1072485929,3240428453
        dd 1078952333,1069598653,3240773194
        dd 1081261065,1066332783,3241054444
        dd 1082497124,1060121486,3241253179
        dd 1082907422,1047407415,3241355997
        dd 1082907444,3194891008,3241355997
        dd 1082497148,3207605121,3241253191
        dd 1081261157,3213816424,3241054455
        dd 1078952423,3217082298,3240773217
        dd 1076049467,3219969573,3240428464
        dd 1071648174,3221848917,3240043308
        dd 1063383028,3222907707,3239642722
        dd 1048601908,1073149217,3241154860
        dd 1063774032,1071468968,3241487093
        dd 1069617150,1069416288,3241803398
        dd 1073863683,1067042477,3242084659
        dd 1075600037,1063428867,3242313169
        dd 1076805433,1057682594,3242474256
        dd 1077422723,1044076275,3242557495
        dd 1077422723,3191559886,3242557495
        dd 1076805478,3205166234,3242474256
        dd 1075600083,3210912509,3242313169
        dd 1073863729,3214526123,3242084670
        dd 1069617330,3216899936,3241803409
        dd 1063774400,3218952616,3241487105
        dd 1048603004,3220632955,3241154882
        dd 1058126916,1065884121,3242801425
        dd 1063925760,1063024799,3242997872
        dd 1066942420,1059211294,3243156466
        dd 1068540550,1053207376,3243267815
        dd 1069358832,1040566034,3243325223
        dd 1069358832,3188049663,3243325223
        dd 1068540550,3200691016,3243267815
        dd 1066942420,3206695120,3243156466
        dd 1063925940,3210508446,3242997883
        dd 1058127278,3213367768,3242801436
mesh_faces:
        dw 2,1,0
        dw 2,3,1
        dw 3,4,1
        dw 4,5,1
        dw 5,6,1
        dw 6,7,1
        dw 7,8,1
        dw 8,9,1
        dw 9,10,1
        dw 10,11,1
        dw 11,12,1
        dw 12,13,1
        dw 13,14,1
        dw 14,15,1
        dw 15,16,1
        dw 16,17,1
        dw 17,18,1
        dw 18,19,1
        dw 19,20,1
        dw 20,21,1
        dw 21,22,1
        dw 22,23,1
        dw 23,24,1
        dw 24,25,1
        dw 25,26,1
        dw 26,27,1
        dw 27,28,1
        dw 28,29,1
        dw 29,30,1
        dw 1,30,0
        dw 32,31,2
        dw 2,0,32
        dw 31,33,3
        dw 3,2,31
        dw 33,34,4
        dw 4,3,33
        dw 34,35,5
        dw 5,4,34
        dw 35,36,6
        dw 6,5,35
        dw 36,37,7
        dw 7,6,36
        dw 37,38,8
        dw 8,7,37
        dw 38,39,9
        dw 9,8,38
        dw 39,40,10
        dw 10,9,39
        dw 40,41,11
        dw 11,10,40
        dw 41,42,12
        dw 12,11,41
        dw 42,43,13
        dw 13,12,42
        dw 43,44,14
        dw 14,13,43
        dw 44,45,15
        dw 15,14,44
        dw 45,46,16
        dw 16,15,45
        dw 46,47,17
        dw 17,16,46
        dw 47,48,18
        dw 18,17,47
        dw 48,49,19
        dw 19,18,48
        dw 49,50,20
        dw 20,19,49
        dw 50,51,21
        dw 21,20,50
        dw 51,52,22
        dw 22,21,51
        dw 52,53,23
        dw 23,22,52
        dw 53,54,24
        dw 24,23,53
        dw 54,55,25
        dw 25,24,54
        dw 55,56,26
        dw 26,25,55
        dw 56,57,27
        dw 27,26,56
        dw 57,58,28
        dw 28,27,57
        dw 58,59,29
        dw 29,28,58
        dw 59,60,30
        dw 30,29,59
        dw 60,32,0
        dw 0,30,60
        dw 62,61,31
        dw 31,32,62
        dw 61,63,33
        dw 33,31,61
        dw 63,64,34
        dw 34,33,63
        dw 64,65,35
        dw 35,34,64
        dw 65,66,36
        dw 36,35,65
        dw 66,67,37
        dw 37,36,66
        dw 67,68,38
        dw 38,37,67
        dw 68,69,39
        dw 39,38,68
        dw 69,70,40
        dw 40,39,69
        dw 70,71,41
        dw 41,40,70
        dw 71,72,42
        dw 42,41,71
        dw 72,73,43
        dw 43,42,72
        dw 73,74,44
        dw 44,43,73
        dw 74,75,45
        dw 45,44,74
        dw 75,76,46
        dw 46,45,75
        dw 76,77,47
        dw 47,46,76
        dw 77,78,48
        dw 48,47,77
        dw 78,79,49
        dw 49,48,78
        dw 79,80,50
        dw 50,49,79
        dw 80,81,51
        dw 51,50,80
        dw 81,82,52
        dw 52,51,81
        dw 82,83,53
        dw 53,52,82
        dw 83,84,54
        dw 54,53,83
        dw 84,85,55
        dw 55,54,84
        dw 85,86,56
        dw 56,55,85
        dw 86,87,57
        dw 57,56,86
        dw 87,88,58
        dw 58,57,87
        dw 88,89,59
        dw 59,58,88
        dw 89,90,60
        dw 60,59,89
        dw 90,62,32
        dw 32,60,90
        dw 92,91,61
        dw 61,62,92
        dw 91,93,63
        dw 63,61,91
        dw 93,94,64
        dw 64,63,93
        dw 94,95,65
        dw 65,64,94
        dw 95,96,66
        dw 66,65,95
        dw 96,97,67
        dw 67,66,96
        dw 97,98,68
        dw 68,67,97
        dw 98,99,69
        dw 69,68,98
        dw 99,100,70
        dw 70,69,99
        dw 100,101,71
        dw 71,70,100
        dw 101,102,72
        dw 72,71,101
        dw 102,103,73
        dw 73,72,102
        dw 103,104,74
        dw 74,73,103
        dw 104,105,75
        dw 75,74,104
        dw 105,106,76
        dw 76,75,105
        dw 106,107,77
        dw 77,76,106
        dw 107,108,78
        dw 78,77,107
        dw 108,109,79
        dw 79,78,108
        dw 109,110,80
        dw 80,79,109
        dw 110,111,81
        dw 81,80,110
        dw 111,112,82
        dw 82,81,111
        dw 112,113,83
        dw 83,82,112
        dw 113,114,84
        dw 84,83,113
        dw 114,115,85
        dw 85,84,114
        dw 115,116,86
        dw 86,85,115
        dw 116,117,87
        dw 87,86,116
        dw 117,118,88
        dw 88,87,117
        dw 118,119,89
        dw 89,88,118
        dw 119,120,90
        dw 90,89,119
        dw 120,92,62
        dw 62,90,120
        dw 122,121,91
        dw 91,92,122
        dw 121,123,93
        dw 93,91,121
        dw 123,124,94
        dw 94,93,123
        dw 124,125,95
        dw 95,94,124
        dw 125,126,96
        dw 96,95,125
        dw 126,127,97
        dw 97,96,126
        dw 127,128,98
        dw 98,97,127
        dw 128,129,99
        dw 99,98,128
        dw 129,130,100
        dw 100,99,129
        dw 130,131,101
        dw 101,100,130
        dw 131,132,102
        dw 102,101,131
        dw 132,133,103
        dw 103,102,132
        dw 133,134,104
        dw 104,103,133
        dw 134,135,105
        dw 105,104,134
        dw 135,136,106
        dw 106,105,135
        dw 136,137,107
        dw 107,106,136
        dw 137,138,108
        dw 108,107,137
        dw 138,139,109
        dw 109,108,138
        dw 139,140,110
        dw 110,109,139
        dw 140,141,111
        dw 111,110,140
        dw 141,142,112
        dw 112,111,141
        dw 142,143,113
        dw 113,112,142
        dw 143,144,114
        dw 114,113,143
        dw 144,145,115
        dw 115,114,144
        dw 145,146,116
        dw 116,115,145
        dw 146,147,117
        dw 117,116,146
        dw 147,148,118
        dw 118,117,147
        dw 148,149,119
        dw 119,118,148
        dw 149,150,120
        dw 120,119,149
        dw 150,122,92
        dw 92,120,150
        dw 152,151,121
        dw 121,122,152
        dw 151,153,123
        dw 123,121,151
        dw 153,154,124
        dw 124,123,153
        dw 154,155,125
        dw 125,124,154
        dw 155,156,126
        dw 126,125,155
        dw 156,157,127
        dw 127,126,156
        dw 157,158,128
        dw 128,127,157
        dw 158,159,129
        dw 129,128,158
        dw 159,160,130
        dw 130,129,159
        dw 160,161,131
        dw 131,130,160
        dw 161,162,132
        dw 132,131,161
        dw 162,163,133
        dw 133,132,162
        dw 163,164,134
        dw 134,133,163
        dw 164,165,135
        dw 135,134,164
        dw 165,166,136
        dw 136,135,165
        dw 166,167,137
        dw 137,136,166
        dw 167,168,138
        dw 138,137,167
        dw 168,169,139
        dw 139,138,168
        dw 169,170,140
        dw 140,139,169
        dw 170,171,141
        dw 141,140,170
        dw 171,172,142
        dw 142,141,171
        dw 172,173,143
        dw 143,142,172
        dw 173,174,144
        dw 144,143,173
        dw 174,175,145
        dw 145,144,174
        dw 175,176,146
        dw 146,145,175
        dw 176,177,147
        dw 147,146,176
        dw 177,178,148
        dw 148,147,177
        dw 178,179,149
        dw 149,148,178
        dw 179,180,150
        dw 150,149,179
        dw 180,152,122
        dw 122,150,180
        dw 182,181,151
        dw 151,152,182
        dw 181,183,153
        dw 153,151,181
        dw 183,184,154
        dw 154,153,183
        dw 184,185,155
        dw 155,154,184
        dw 185,186,156
        dw 156,155,185
        dw 186,187,157
        dw 157,156,186
        dw 189,188,161
        dw 161,160,189
        dw 188,190,162
        dw 162,161,188
        dw 190,191,163
        dw 163,162,190
        dw 191,192,164
        dw 164,163,191
        dw 192,193,165
        dw 165,164,192
        dw 193,194,166
        dw 166,165,193
        dw 194,195,167
        dw 167,166,194
        dw 195,196,168
        dw 168,167,195
        dw 196,197,169
        dw 169,168,196
        dw 197,198,170
        dw 170,169,197
        dw 198,199,171
        dw 171,170,198
        dw 199,200,172
        dw 172,171,199
        dw 200,201,173
        dw 173,172,200
        dw 201,202,174
        dw 174,173,201
        dw 202,203,175
        dw 175,174,202
        dw 203,204,176
        dw 176,175,203
        dw 204,205,177
        dw 177,176,204
        dw 205,206,178
        dw 178,177,205
        dw 206,207,179
        dw 179,178,206
        dw 207,208,180
        dw 180,179,207
        dw 208,182,152
        dw 152,180,208
        dw 210,209,181
        dw 181,182,210
        dw 209,211,183
        dw 183,181,209
        dw 211,212,184
        dw 184,183,211
        dw 212,213,185
        dw 185,184,212
        dw 215,214,191
        dw 191,190,215
        dw 214,216,192
        dw 192,191,214
        dw 216,217,193
        dw 193,192,216
        dw 217,218,194
        dw 194,193,217
        dw 218,219,195
        dw 195,194,218
        dw 219,220,196
        dw 196,195,219
        dw 220,221,197
        dw 197,196,220
        dw 221,222,198
        dw 198,197,221
        dw 222,223,199
        dw 199,198,222
        dw 223,224,200
        dw 200,199,223
        dw 224,225,201
        dw 201,200,224
        dw 225,226,202
        dw 202,201,225
        dw 226,227,203
        dw 203,202,226
        dw 227,228,204
        dw 204,203,227
        dw 228,229,205
        dw 205,204,228
        dw 229,230,206
        dw 206,205,229
        dw 230,231,207
        dw 207,206,230
        dw 231,232,208
        dw 208,207,231
        dw 232,210,182
        dw 182,208,232
        dw 234,233,209
        dw 209,210,234
        dw 233,235,211
        dw 211,209,233
        dw 235,236,212
        dw 212,211,235
        dw 238,237,216
        dw 216,214,238
        dw 237,239,217
        dw 217,216,237
        dw 239,240,218
        dw 218,217,239
        dw 240,241,219
        dw 219,218,240
        dw 241,242,220
        dw 220,219,241
        dw 242,243,221
        dw 221,220,242
        dw 243,244,222
        dw 222,221,243
        dw 244,245,223
        dw 223,222,244
        dw 245,246,224
        dw 224,223,245
        dw 246,247,225
        dw 225,224,246
        dw 247,248,226
        dw 226,225,247
        dw 248,249,227
        dw 227,226,248
        dw 249,250,228
        dw 228,227,249
        dw 250,251,229
        dw 229,228,250
        dw 251,252,230
        dw 230,229,251
        dw 252,253,231
        dw 231,230,252
        dw 253,254,232
        dw 232,231,253
        dw 254,234,210
        dw 210,232,254
        dw 256,255,233
        dw 233,234,256
        dw 255,257,235
        dw 235,233,255
        dw 259,258,239
        dw 239,237,259
        dw 258,260,240
        dw 240,239,258
        dw 260,261,241
        dw 241,240,260
        dw 261,262,242
        dw 242,241,261
        dw 262,263,243
        dw 243,242,262
        dw 263,264,244
        dw 244,243,263
        dw 264,265,245
        dw 245,244,264
        dw 265,266,246
        dw 246,245,265
        dw 266,267,247
        dw 247,246,266
        dw 267,268,248
        dw 248,247,267
        dw 268,269,249
        dw 249,248,268
        dw 269,270,250
        dw 250,249,269
        dw 270,271,251
        dw 251,250,270
        dw 271,272,252
        dw 252,251,271
        dw 272,273,253
        dw 253,252,272
        dw 273,274,254
        dw 254,253,273
        dw 274,256,234
        dw 234,254,274
        dw 276,275,255
        dw 255,256,276
        dw 275,277,257
        dw 257,255,275
        dw 279,278,258
        dw 258,259,279
        dw 278,280,260
        dw 260,258,278
        dw 280,281,261
        dw 261,260,280
        dw 281,282,262
        dw 262,261,281
        dw 282,283,263
        dw 263,262,282
        dw 283,284,264
        dw 264,263,283
        dw 284,285,265
        dw 265,264,284
        dw 285,286,266
        dw 266,265,285
        dw 286,287,267
        dw 267,266,286
        dw 287,288,268
        dw 268,267,287
        dw 288,289,269
        dw 269,268,288
        dw 289,290,270
        dw 270,269,289
        dw 290,291,271
        dw 271,270,290
        dw 291,292,272
        dw 272,271,291
        dw 292,293,273
        dw 273,272,292
        dw 293,294,274
        dw 274,273,293
        dw 294,276,256
        dw 256,274,294
        dw 296,295,275
        dw 275,276,296
        dw 277,275,297
        dw 297,275,295
        dw 297,295,298
        dw 278,279,299
        dw 278,299,300
        dw 300,299,301
        dw 300,302,280
        dw 280,278,300
        dw 302,303,281
        dw 281,280,302
        dw 303,304,282
        dw 282,281,303
        dw 304,305,283
        dw 283,282,304
        dw 305,306,284
        dw 284,283,305
        dw 306,307,285
        dw 285,284,306
        dw 307,308,286
        dw 286,285,307
        dw 308,309,287
        dw 287,286,308
        dw 309,310,288
        dw 288,287,309
        dw 310,311,289
        dw 289,288,310
        dw 311,312,290
        dw 290,289,311
        dw 312,313,291
        dw 291,290,312
        dw 313,314,292
        dw 292,291,313
        dw 314,315,293
        dw 293,292,314
        dw 315,316,294
        dw 294,293,315
        dw 316,296,276
        dw 276,294,316
        dw 318,317,295
        dw 295,296,318
        dw 317,319,298
        dw 298,295,317
        dw 321,320,300
        dw 300,301,321
        dw 320,322,302
        dw 302,300,320
        dw 322,323,303
        dw 303,302,322
        dw 323,324,304
        dw 304,303,323
        dw 324,325,305
        dw 305,304,324
        dw 325,326,306
        dw 306,305,325
        dw 326,327,307
        dw 307,306,326
        dw 327,328,308
        dw 308,307,327
        dw 328,329,309
        dw 309,308,328
        dw 329,330,310
        dw 310,309,329
        dw 330,331,311
        dw 311,310,330
        dw 331,332,312
        dw 312,311,331
        dw 332,333,313
        dw 313,312,332
        dw 333,334,314
        dw 314,313,333
        dw 334,335,315
        dw 315,314,334
        dw 335,336,316
        dw 316,315,335
        dw 336,318,296
        dw 296,316,336
        dw 317,318,337
        dw 337,318,338
        dw 338,318,339
        dw 317,337,319
        dw 321,340,320
        dw 322,320,340
        dw 322,340,341
        dw 322,341,342
        dw 342,343,323
        dw 323,322,342
        dw 343,344,324
        dw 324,323,343
        dw 344,345,325
        dw 325,324,344
        dw 345,346,326
        dw 326,325,345
        dw 346,347,327
        dw 327,326,346
        dw 347,348,328
        dw 328,327,347
        dw 348,349,329
        dw 329,328,348
        dw 349,350,330
        dw 330,329,349
        dw 350,351,331
        dw 331,330,350
        dw 351,352,332
        dw 332,331,351
        dw 352,353,333
        dw 333,332,352
        dw 353,354,334
        dw 334,333,353
        dw 354,355,335
        dw 335,334,354
        dw 355,356,336
        dw 336,335,355
        dw 356,339,318
        dw 318,336,356
        dw 358,357,338
        dw 338,339,358
        dw 360,359,342
        dw 342,341,360
        dw 359,361,343
        dw 343,342,359
        dw 361,362,344
        dw 344,343,361
        dw 362,363,345
        dw 345,344,362
        dw 363,364,346
        dw 346,345,363
        dw 364,365,347
        dw 347,346,364
        dw 365,366,348
        dw 348,347,365
        dw 366,367,349
        dw 349,348,366
        dw 367,368,350
        dw 350,349,367
        dw 368,369,351
        dw 351,350,368
        dw 369,370,352
        dw 352,351,369
        dw 370,371,353
        dw 353,352,370
        dw 371,372,354
        dw 354,353,371
        dw 372,373,355
        dw 355,354,372
        dw 373,374,356
        dw 356,355,373
        dw 374,358,339
        dw 339,356,374
        dw 358,375,357
        dw 360,376,359
        dw 361,359,376
        dw 361,376,377
        dw 361,377,378
        dw 378,379,362
        dw 362,361,378
        dw 379,380,363
        dw 363,362,379
        dw 380,381,364
        dw 364,363,380
        dw 381,382,365
        dw 365,364,381
        dw 382,383,366
        dw 366,365,382
        dw 383,384,367
        dw 367,366,383
        dw 384,385,368
        dw 368,367,384
        dw 385,386,369
        dw 369,368,385
        dw 386,387,370
        dw 370,369,386
        dw 387,388,371
        dw 371,370,387
        dw 388,389,372
        dw 372,371,388
        dw 389,390,373
        dw 373,372,389
        dw 390,391,374
        dw 374,373,390
        dw 358,374,375
        dw 375,374,392
        dw 392,374,391
        dw 378,377,393
        dw 393,394,379
        dw 379,378,393
        dw 394,395,380
        dw 380,379,394
        dw 395,396,381
        dw 381,380,395
        dw 396,397,382
        dw 382,381,396
        dw 397,398,383
        dw 383,382,397
        dw 398,399,384
        dw 384,383,398
        dw 399,400,385
        dw 385,384,399
        dw 400,401,386
        dw 386,385,400
        dw 401,402,387
        dw 387,386,401
        dw 402,403,388
        dw 388,387,402
        dw 403,404,389
        dw 389,388,403
        dw 404,405,390
        dw 390,389,404
        dw 405,406,391
        dw 391,390,405
        dw 392,391,406
        dw 393,407,408
        dw 393,408,394
        dw 408,409,395
        dw 395,394,408
        dw 409,410,396
        dw 396,395,409
        dw 410,411,397
        dw 397,396,410
        dw 411,412,398
        dw 398,397,411
        dw 412,413,399
        dw 399,398,412
        dw 413,414,400
        dw 400,399,413
        dw 414,415,401
        dw 401,400,414
        dw 415,416,402
        dw 402,401,415
        dw 416,417,403
        dw 403,402,416
        dw 417,418,404
        dw 404,403,417
        dw 418,419,405
        dw 405,404,418
        dw 420,406,419
        dw 419,406,405
        dw 408,421,409
        dw 421,422,410
        dw 410,409,421
        dw 424,423,413
        dw 413,412,424
        dw 423,425,414
        dw 414,413,423
        dw 425,426,415
        dw 415,414,425
        dw 428,427,159
        dw 159,158,428
        dw 431,430,429
        dw 430,432,418
        dw 418,417,430
        dw 437,438,416
        dw 426,437,416
        dw 426,416,415
        dw 440,439,411
        dw 439,424,411
        dw 411,424,412
        dw 410,440,411
        dw 422,440,410
        dw 417,441,438
        dw 438,417,416
        dw 438,430,417
        dw 434,436,422
        dw 279,442,299
        dw 443,442,279
        dw 279,259,443
        dw 237,238,444
        dw 237,444,443
        dw 237,443,259
        dw 238,445,444
        dw 214,215,446
        dw 214,446,445
        dw 214,445,238
        dw 188,448,447
        dw 188,447,190
        dw 190,447,215
        dw 215,447,446
        dw 449,448,188
        dw 188,189,449
        dw 159,427,450
        dw 159,450,160
        dw 160,450,189
        dw 189,450,449
        dw 435,422,436
        dw 157,187,451
        dw 157,451,428
        dw 157,428,158
        dw 430,431,433
        dw 419,418,432
        dw 187,452,451
        dw 185,213,453
        dw 185,453,454
        dw 185,454,186
        dw 454,452,187
        dw 187,186,454
        dw 213,455,453
        dw 213,212,455
        dw 455,212,456
        dw 456,212,236
        dw 236,457,456
        dw 236,235,457
        dw 457,235,458
        dw 458,235,257
        dw 459,458,257
        dw 257,277,459
        dw 297,459,277
        dw 462,461,460
        dw 460,463,462
        dw 460,464,463
        dw 460,465,464
        dw 460,466,465
        dw 460,467,466
        dw 460,468,467
        dw 460,469,468
        dw 460,470,469
        dw 460,471,470
        dw 460,472,471
        dw 460,473,472
        dw 460,474,473
        dw 460,475,474
        dw 460,476,475
        dw 460,477,476
        dw 460,478,477
        dw 460,479,478
        dw 460,480,479
        dw 460,481,480
        dw 460,482,481
        dw 460,483,482
        dw 460,484,483
        dw 460,485,484
        dw 460,486,485
        dw 460,487,486
        dw 460,488,487
        dw 460,489,488
        dw 460,490,489
        dw 461,490,460
        dw 492,491,461
        dw 461,462,492
        dw 493,492,462
        dw 462,463,493
        dw 494,493,463
        dw 463,464,494
        dw 495,494,464
        dw 464,465,495
        dw 496,495,465
        dw 465,466,496
        dw 497,496,466
        dw 466,467,497
        dw 498,497,467
        dw 467,468,498
        dw 499,498,468
        dw 468,469,499
        dw 500,499,469
        dw 469,470,500
        dw 501,500,470
        dw 470,471,501
        dw 502,501,471
        dw 471,472,502
        dw 503,502,472
        dw 472,473,503
        dw 504,503,473
        dw 473,474,504
        dw 505,504,474
        dw 474,475,505
        dw 506,505,475
        dw 475,476,506
        dw 507,506,476
        dw 476,477,507
        dw 508,507,477
        dw 477,478,508
        dw 509,508,478
        dw 478,479,509
        dw 510,509,479
        dw 479,480,510
        dw 511,510,480
        dw 480,481,511
        dw 512,511,481
        dw 481,482,512
        dw 513,512,482
        dw 482,483,513
        dw 514,513,483
        dw 483,484,514
        dw 515,514,484
        dw 484,485,515
        dw 516,515,485
        dw 485,486,516
        dw 517,516,486
        dw 486,487,517
        dw 518,517,487
        dw 487,488,518
        dw 519,518,488
        dw 488,489,519
        dw 520,519,489
        dw 489,490,520
        dw 491,520,490
        dw 490,461,491
        dw 522,521,491
        dw 491,492,522
        dw 523,522,492
        dw 492,493,523
        dw 524,523,493
        dw 493,494,524
        dw 525,524,494
        dw 494,495,525
        dw 526,525,495
        dw 495,496,526
        dw 527,526,496
        dw 496,497,527
        dw 528,527,497
        dw 497,498,528
        dw 529,528,498
        dw 498,499,529
        dw 530,529,499
        dw 499,500,530
        dw 531,530,500
        dw 500,501,531
        dw 532,531,501
        dw 501,502,532
        dw 533,532,502
        dw 502,503,533
        dw 534,533,503
        dw 503,504,534
        dw 535,534,504
        dw 504,505,535
        dw 536,535,505
        dw 505,506,536
        dw 537,536,506
        dw 506,507,537
        dw 538,537,507
        dw 507,508,538
        dw 539,538,508
        dw 508,509,539
        dw 540,539,509
        dw 509,510,540
        dw 541,540,510
        dw 510,511,541
        dw 542,541,511
        dw 511,512,542
        dw 543,542,512
        dw 512,513,543
        dw 544,543,513
        dw 513,514,544
        dw 545,544,514
        dw 514,515,545
        dw 546,545,515
        dw 515,516,546
        dw 547,546,516
        dw 516,517,547
        dw 548,547,517
        dw 517,518,548
        dw 549,548,518
        dw 518,519,549
        dw 550,549,519
        dw 519,520,550
        dw 521,550,520
        dw 520,491,521
        dw 552,551,521
        dw 521,522,552
        dw 553,552,522
        dw 522,523,553
        dw 554,553,523
        dw 523,524,554
        dw 555,554,524
        dw 524,525,555
        dw 556,555,525
        dw 525,526,556
        dw 557,556,526
        dw 526,527,557
        dw 558,557,527
        dw 527,528,558
        dw 559,558,528
        dw 528,529,559
        dw 560,559,529
        dw 529,530,560
        dw 561,560,530
        dw 530,531,561
        dw 562,561,531
        dw 531,532,562
        dw 563,562,532
        dw 532,533,563
        dw 564,563,533
        dw 533,534,564
        dw 565,564,534
        dw 534,535,565
        dw 566,565,535
        dw 535,536,566
        dw 567,566,536
        dw 536,537,567
        dw 568,567,537
        dw 537,538,568
        dw 569,568,538
        dw 538,539,569
        dw 570,569,539
        dw 539,540,570
        dw 571,570,540
        dw 540,541,571
        dw 572,571,541
        dw 541,542,572
        dw 573,572,542
        dw 542,543,573
        dw 574,573,543
        dw 543,544,574
        dw 575,574,544
        dw 544,545,575
        dw 576,575,545
        dw 545,546,576
        dw 577,576,546
        dw 546,547,577
        dw 578,577,547
        dw 547,548,578
        dw 579,578,548
        dw 548,549,579
        dw 580,579,549
        dw 549,550,580
        dw 551,580,550
        dw 550,521,551
        dw 582,581,551
        dw 551,552,582
        dw 583,582,552
        dw 552,553,583
        dw 584,583,553
        dw 553,554,584
        dw 585,584,554
        dw 554,555,585
        dw 586,585,555
        dw 555,556,586
        dw 587,586,556
        dw 556,557,587
        dw 588,587,557
        dw 557,558,588
        dw 589,588,558
        dw 558,559,589
        dw 590,589,559
        dw 559,560,590
        dw 591,590,560
        dw 560,561,591
        dw 592,591,561
        dw 561,562,592
        dw 593,592,562
        dw 562,563,593
        dw 594,593,563
        dw 563,564,594
        dw 595,594,564
        dw 564,565,595
        dw 596,595,565
        dw 565,566,596
        dw 597,596,566
        dw 566,567,597
        dw 598,597,567
        dw 567,568,598
        dw 599,598,568
        dw 568,569,599
        dw 600,599,569
        dw 569,570,600
        dw 601,600,570
        dw 570,571,601
        dw 602,601,571
        dw 571,572,602
        dw 603,602,572
        dw 572,573,603
        dw 604,603,573
        dw 573,574,604
        dw 605,604,574
        dw 574,575,605
        dw 606,605,575
        dw 575,576,606
        dw 607,606,576
        dw 576,577,607
        dw 608,607,577
        dw 577,578,608
        dw 609,608,578
        dw 578,579,609
        dw 610,609,579
        dw 579,580,610
        dw 581,610,580
        dw 580,551,581
        dw 612,611,581
        dw 581,582,612
        dw 613,612,582
        dw 582,583,613
        dw 614,613,583
        dw 583,584,614
        dw 615,614,584
        dw 584,585,615
        dw 616,615,585
        dw 585,586,616
        dw 617,616,586
        dw 586,587,617
        dw 618,617,587
        dw 587,588,618
        dw 619,618,588
        dw 588,589,619
        dw 620,619,589
        dw 589,590,620
        dw 621,620,590
        dw 590,591,621
        dw 622,621,591
        dw 591,592,622
        dw 623,622,592
        dw 592,593,623
        dw 624,623,593
        dw 593,594,624
        dw 625,624,594
        dw 594,595,625
        dw 626,625,595
        dw 595,596,626
        dw 627,626,596
        dw 596,597,627
        dw 628,627,597
        dw 597,598,628
        dw 629,628,598
        dw 598,599,629
        dw 630,629,599
        dw 599,600,630
        dw 631,630,600
        dw 600,601,631
        dw 632,631,601
        dw 601,602,632
        dw 633,632,602
        dw 602,603,633
        dw 634,633,603
        dw 603,604,634
        dw 635,634,604
        dw 604,605,635
        dw 636,635,605
        dw 605,606,636
        dw 637,636,606
        dw 606,607,637
        dw 638,637,607
        dw 607,608,638
        dw 639,638,608
        dw 608,609,639
        dw 640,639,609
        dw 609,610,640
        dw 611,640,610
        dw 610,581,611
        dw 642,641,611
        dw 611,612,642
        dw 643,642,612
        dw 612,613,643
        dw 644,643,613
        dw 613,614,644
        dw 645,644,614
        dw 614,615,645
        dw 646,645,615
        dw 615,616,646
        dw 647,646,616
        dw 616,617,647
        dw 617,618,647
        dw 647,618,428
        dw 647,428,451
        dw 618,619,427
        dw 427,428,618
        dw 619,620,648
        dw 619,648,427
        dw 427,648,450
        dw 649,648,620
        dw 620,621,649
        dw 650,649,621
        dw 621,622,650
        dw 651,650,622
        dw 622,623,651
        dw 652,651,623
        dw 623,624,652
        dw 653,652,624
        dw 624,625,653
        dw 654,653,625
        dw 625,626,654
        dw 655,654,626
        dw 626,627,655
        dw 656,655,627
        dw 627,628,656
        dw 657,656,628
        dw 628,629,657
        dw 658,657,629
        dw 629,630,658
        dw 659,658,630
        dw 630,631,659
        dw 660,659,631
        dw 631,632,660
        dw 661,660,632
        dw 632,633,661
        dw 662,661,633
        dw 633,634,662
        dw 663,662,634
        dw 634,635,663
        dw 664,663,635
        dw 635,636,664
        dw 665,664,636
        dw 636,637,665
        dw 666,665,637
        dw 637,638,666
        dw 667,666,638
        dw 638,639,667
        dw 668,667,639
        dw 639,640,668
        dw 641,668,640
        dw 640,611,641
        dw 670,669,641
        dw 641,642,670
        dw 671,670,642
        dw 642,643,671
        dw 672,671,643
        dw 643,644,672
        dw 673,672,644
        dw 644,645,673
        dw 645,646,673
        dw 673,646,454
        dw 673,454,453
        dw 646,647,452
        dw 452,454,646
        dw 452,647,451
        dw 450,648,449
        dw 648,649,448
        dw 448,449,648
        dw 649,650,674
        dw 649,674,448
        dw 448,674,447
        dw 675,674,650
        dw 650,651,675
        dw 676,675,651
        dw 651,652,676
        dw 677,676,652
        dw 652,653,677
        dw 678,677,653
        dw 653,654,678
        dw 679,678,654
        dw 654,655,679
        dw 680,679,655
        dw 655,656,680
        dw 681,680,656
        dw 656,657,681
        dw 682,681,657
        dw 657,658,682
        dw 683,682,658
        dw 658,659,683
        dw 684,683,659
        dw 659,660,684
        dw 685,684,660
        dw 660,661,685
        dw 686,685,661
        dw 661,662,686
        dw 687,686,662
        dw 662,663,687
        dw 688,687,663
        dw 663,664,688
        dw 689,688,664
        dw 664,665,689
        dw 690,689,665
        dw 665,666,690
        dw 691,690,666
        dw 666,667,691
        dw 692,691,667
        dw 667,668,692
        dw 669,692,668
        dw 668,641,669
        dw 694,693,669
        dw 669,670,694
        dw 695,694,670
        dw 670,671,695
        dw 696,695,671
        dw 671,672,696
        dw 672,673,696
        dw 696,673,455
        dw 696,455,456
        dw 455,673,453
        dw 447,674,446
        dw 674,675,697
        dw 674,697,446
        dw 446,697,445
        dw 698,697,675
        dw 675,676,698
        dw 699,698,676
        dw 676,677,699
        dw 700,699,677
        dw 677,678,700
        dw 701,700,678
        dw 678,679,701
        dw 702,701,679
        dw 679,680,702
        dw 703,702,680
        dw 680,681,703
        dw 704,703,681
        dw 681,682,704
        dw 705,704,682
        dw 682,683,705
        dw 706,705,683
        dw 683,684,706
        dw 707,706,684
        dw 684,685,707
        dw 708,707,685
        dw 685,686,708
        dw 709,708,686
        dw 686,687,709
        dw 710,709,687
        dw 687,688,710
        dw 711,710,688
        dw 688,689,711
        dw 712,711,689
        dw 689,690,712
        dw 713,712,690
        dw 690,691,713
        dw 714,713,691
        dw 691,692,714
        dw 693,714,692
        dw 692,669,693
        dw 716,715,693
        dw 693,694,716
        dw 717,716,694
        dw 694,695,717
        dw 695,696,457
        dw 695,457,458
        dw 695,458,717
        dw 457,696,456
        dw 445,697,444
        dw 697,698,444
        dw 444,698,443
        dw 443,698,718
        dw 719,718,698
        dw 698,699,719
        dw 720,719,699
        dw 699,700,720
        dw 721,720,700
        dw 700,701,721
        dw 722,721,701
        dw 701,702,722
        dw 723,722,702
        dw 702,703,723
        dw 724,723,703
        dw 703,704,724
        dw 725,724,704
        dw 704,705,725
        dw 726,725,705
        dw 705,706,726
        dw 727,726,706
        dw 706,707,727
        dw 728,727,707
        dw 707,708,728
        dw 729,728,708
        dw 708,709,729
        dw 730,729,709
        dw 709,710,730
        dw 731,730,710
        dw 710,711,731
        dw 732,731,711
        dw 711,712,732
        dw 733,732,712
        dw 712,713,733
        dw 734,733,713
        dw 713,714,734
        dw 715,734,714
        dw 714,693,715
        dw 736,735,715
        dw 715,716,736
        dw 737,736,716
        dw 716,717,737
        dw 737,717,458
        dw 458,459,737
        dw 718,738,442
        dw 442,443,718
        dw 739,738,718
        dw 718,719,739
        dw 740,739,719
        dw 719,720,740
        dw 741,740,720
        dw 720,721,741
        dw 742,741,721
        dw 721,722,742
        dw 743,742,722
        dw 722,723,743
        dw 744,743,723
        dw 723,724,744
        dw 745,744,724
        dw 724,725,745
        dw 746,745,725
        dw 725,726,746
        dw 747,746,726
        dw 726,727,747
        dw 748,747,727
        dw 727,728,748
        dw 749,748,728
        dw 728,729,749
        dw 750,749,729
        dw 729,730,750
        dw 751,750,730
        dw 730,731,751
        dw 752,751,731
        dw 731,732,752
        dw 753,752,732
        dw 732,733,753
        dw 754,753,733
        dw 733,734,754
        dw 735,754,734
        dw 734,715,735
        dw 756,755,735
        dw 735,736,756
        dw 297,737,459
        dw 442,738,299
        dw 758,757,739
        dw 739,740,758
        dw 759,758,740
        dw 740,741,759
        dw 760,759,741
        dw 741,742,760
        dw 761,760,742
        dw 742,743,761
        dw 762,761,743
        dw 743,744,762
        dw 763,762,744
        dw 744,745,763
        dw 764,763,745
        dw 745,746,764
        dw 765,764,746
        dw 746,747,765
        dw 766,765,747
        dw 747,748,766
        dw 767,766,748
        dw 748,749,767
        dw 768,767,749
        dw 749,750,768
        dw 769,768,750
        dw 750,751,769
        dw 770,769,751
        dw 751,752,770
        dw 771,770,752
        dw 752,753,771
        dw 772,771,753
        dw 753,754,772
        dw 755,772,754
        dw 754,735,755
        dw 774,773,755
        dw 755,756,774
        dw 776,775,757
        dw 757,758,776
        dw 777,776,758
        dw 758,759,777
        dw 778,777,759
        dw 759,760,778
        dw 779,778,760
        dw 760,761,779
        dw 780,779,761
        dw 761,762,780
        dw 781,780,762
        dw 762,763,781
        dw 782,781,763
        dw 763,764,782
        dw 783,782,764
        dw 764,765,783
        dw 784,783,765
        dw 765,766,784
        dw 785,784,766
        dw 766,767,785
        dw 786,785,767
        dw 767,768,786
        dw 787,786,768
        dw 768,769,787
        dw 788,787,769
        dw 769,770,788
        dw 789,788,770
        dw 770,771,789
        dw 790,789,771
        dw 771,772,790
        dw 773,790,772
        dw 772,755,773
        dw 792,791,776
        dw 776,777,792
        dw 793,792,777
        dw 777,778,793
        dw 794,793,778
        dw 778,779,794
        dw 795,794,779
        dw 779,780,795
        dw 796,795,780
        dw 780,781,796
        dw 797,796,781
        dw 781,782,797
        dw 798,797,782
        dw 782,783,798
        dw 799,798,783
        dw 783,784,799
        dw 800,799,784
        dw 784,785,800
        dw 801,800,785
        dw 785,786,801
        dw 802,801,786
        dw 786,787,802
        dw 803,802,787
        dw 787,788,803
        dw 804,803,788
        dw 788,789,804
        dw 805,804,789
        dw 789,790,805
        dw 806,805,790
        dw 790,773,806
        dw 808,807,791
        dw 791,792,808
        dw 809,808,792
        dw 792,793,809
        dw 810,809,793
        dw 793,794,810
        dw 811,810,794
        dw 794,795,811
        dw 812,811,795
        dw 795,796,812
        dw 813,812,796
        dw 796,797,813
        dw 814,813,797
        dw 797,798,814
        dw 815,814,798
        dw 798,799,815
        dw 816,815,799
        dw 799,800,816
        dw 817,816,800
        dw 800,801,817
        dw 818,817,801
        dw 801,802,818
        dw 819,818,802
        dw 802,803,819
        dw 820,819,803
        dw 803,804,820
        dw 821,820,804
        dw 804,805,821
        dw 822,821,805
        dw 805,806,822
        dw 824,823,808
        dw 808,809,824
        dw 825,824,809
        dw 809,810,825
        dw 826,825,810
        dw 810,811,826
        dw 827,826,811
        dw 811,812,827
        dw 828,827,812
        dw 812,813,828
        dw 829,828,813
        dw 813,814,829
        dw 830,829,814
        dw 814,815,830
        dw 831,830,815
        dw 815,816,831
        dw 832,831,816
        dw 816,817,832
        dw 833,832,817
        dw 817,818,833
        dw 834,833,818
        dw 818,819,834
        dw 835,834,819
        dw 819,820,835
        dw 836,835,820
        dw 820,821,836
        dw 838,837,823
        dw 823,824,838
        dw 839,838,824
        dw 824,825,839
        dw 840,839,825
        dw 825,826,840
        dw 841,840,826
        dw 826,827,841
        dw 842,841,827
        dw 827,828,842
        dw 843,842,828
        dw 828,829,843
        dw 844,843,829
        dw 829,830,844
        dw 845,844,830
        dw 830,831,845
        dw 846,845,831
        dw 831,832,846
        dw 847,846,832
        dw 832,833,847
        dw 848,847,833
        dw 833,834,848
        dw 849,848,834
        dw 834,835,849
        dw 850,849,835
        dw 835,836,850
        dw 851,408,838
        dw 838,839,851
        dw 852,851,839
        dw 839,840,852
        dw 853,852,840
        dw 840,841,853
        dw 854,853,841
        dw 841,842,854
        dw 855,854,842
        dw 842,843,855
        dw 856,855,843
        dw 843,844,856
        dw 857,856,844
        dw 844,845,857
        dw 858,857,845
        dw 845,846,858
        dw 859,858,846
        dw 846,847,859
        dw 860,859,847
        dw 847,848,860
        dw 419,860,848
        dw 848,849,419
        dw 853,854,434
        dw 434,854,436
        dw 436,854,435
        dw 435,854,424
        dw 423,424,854
        dw 854,855,423
        dw 425,423,855
        dw 855,856,425
        dw 426,425,856
        dw 856,857,426
        dw 438,437,429
        dw 859,860,432
        dw 432,430,859
        dw 429,430,438
        dw 424,439,435
        dw 439,440,422
        dw 422,435,439
        dw 419,432,860
        dw 851,852,422
        dw 422,421,851
        dw 852,853,434
        dw 852,434,422
        dw 299,738,739
        dw 299,739,301
        dw 301,739,757
        dw 757,775,321
        dw 321,301,757
        dw 321,775,340
        dw 775,776,340
        dw 340,776,341
        dw 341,776,791
        dw 791,807,360
        dw 360,341,791
        dw 807,808,823
        dw 807,823,376
        dw 376,823,377
        dw 360,807,376
        dw 393,837,407
        dw 823,837,393
        dw 393,377,823
        dw 837,838,407
        dw 407,838,408
        dw 408,851,421
        dw 426,429,437
        dw 857,858,431
        dw 857,431,429
        dw 857,429,426
        dw 433,859,430
        dw 858,859,433
        dw 858,433,431
        dw 849,850,420
        dw 849,420,419
        dw 420,850,406
        dw 821,822,836
        dw 836,822,375
        dw 836,375,392
        dw 850,836,392
        dw 392,406,850
        dw 375,822,357
        dw 822,806,338
        dw 338,357,822
        dw 773,774,337
        dw 773,337,338
        dw 773,338,806
        dw 337,774,319
        dw 774,756,298
        dw 298,319,774
        dw 737,297,736
        dw 736,297,298
        dw 736,298,756
