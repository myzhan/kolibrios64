; Adapted from Fabrice Bellard TinyGL for K64. See user/tinygl/LICENCE.
; Generated native x86-64 assembly.
        align 4
demo_LCPI0_0:
        dd 0x3a83126f
demo_LCPI0_1:
        dd 0x3f000000
demo_LCPI0_2:
        dd 0xc0800000
demo_LCPI0_3:
        dd 0x3f800000
demo_LCPI0_4:
        dd 0x40166666
demo_LCPI0_5:
        dd 0x3dcccccd
demo_LCPI0_7:
        dd 0x41000000
        align 16
demo_LCPI0_6:
        dd 0x7fffffff
        dd 0x7fffffff
        dd 0x7fffffff
        dd 0x7fffffff
demo_LCPI0_8:
        dq 0x4330000000000000
        dq 0x4330000000000000
demo_LCPI0_9:
        dd 0x00000000
        dd 0x00000000
        dd 0x3f800000
        dd 0x3f800000
md2_main:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 120
        mov rbx, rdi
        push 13
        pop rdi
        push 57
        pop rsi
        mov edx, 8388608
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov qword[heap], rax
        test rax, rax
        js demo_LBB0_38
        cmp byte[rbx], 0
        lea rdx, [demo_L_str_2]
        cmovne rdx, rbx
        cmp byte[rdx], 47
        lea rax, [demo_L_str_3]
        lea rsi, [demo_L_str_1]
        cmove rsi, rax
        lea rdi, [base]
        call join
        test eax, eax
        je demo_LBB0_38
        lea rdi, [base]
        call leaf
        mov rbx, rax
        push -2
        pop rax
demo_LBB0_3:
        lea ecx, [rax + 2]
        inc eax
        cmp byte[rbx + rcx], 0
        jne demo_LBB0_3
        lea ecx, [rax + 1]
        cmp ecx, 4
        jb demo_LBB0_11
        lea ecx, [rax - 3]
        cmp byte[rbx + rcx], 46
        jne demo_LBB0_11
        lea ecx, [rax - 2]
        mov cl, byte[rbx + rcx]
        and cl, -33
        cmp cl, 77
        jne demo_LBB0_11
        lea ecx, [rax - 1]
        mov cl, byte[rbx + rcx]
        and cl, -33
        cmp cl, 68
        jne demo_LBB0_11
        mov eax, eax
        cmp byte[rbx + rax], 50
        jne demo_LBB0_11
        lea rdi, [config]
        lea rsi, [demo_L_str_4]
        mov rdx, rbx
        call join
        test eax, eax
        je demo_LBB0_38
        mov byte[rbx], 0
        lea rdi, [config]
        xor esi, esi
        call load_md2
        jmp demo_LBB0_23
demo_LBB0_11:
        lea rdi, [base]
        lea r14, [config]
        mov rsi, r14
        mov edx, 8192
        call readfile
        test eax, eax
        je demo_LBB0_38
        xor ecx, ecx
        mov byte[rbx], cl
        mov eax, eax
        mov byte[rax + r14], cl
        lea rbx, [rbp - 56]
demo_LBB0_13:
        cmp byte[r14], 0
        je demo_LBB0_22
        mov qword[rbp - 56], r14
demo_LBB0_15:
        movzx eax, byte[r14]
        test eax, eax
        je demo_LBB0_20
        cmp eax, 10
        je demo_LBB0_19
        cmp eax, 13
        je demo_LBB0_19
        inc r14
        jmp demo_LBB0_15
demo_LBB0_19:
        mov byte[r14], 0
        inc r14
demo_LBB0_20:
        mov rdi, rbx
        call token
        test rax, rax
        je demo_LBB0_13
        mov r15, rax
        mov rdi, rbx
        call token
        mov rdi, r15
        mov rsi, rax
        call load_md2
        test eax, eax
        jne demo_LBB0_13
        jmp demo_LBB0_38
demo_LBB0_22:
        mov eax, dword[count]
demo_LBB0_23:
        test eax, eax
        je demo_LBB0_38
        mov edi, 480
        mov esi, 400
        xor edx, edx
        call setup
        test eax, eax
        je demo_LBB0_38
        mov rax, 5651572403255274280
        mov qword[rbp - 56], rax
        mov dword[rbp - 48], 1315859240
        mov rax, -3571799631452017880
        mov qword[rbp - 80], rax
        mov dword[rbp - 72], -831624408
        mov eax, dword[count]
        xor ecx, ecx
        lea r15, [models]
        push 10
        pop rdx
demo_LBB0_26:
        cmp rcx, rax
        je demo_LBB0_42
        mov r8, rcx
        shl r8, 6
        mov esi, dword[r8 + r15 + 20]
        mov edi, dword[r8 + r15 + 44]
        add rdi, qword[r8 + r15]
        mov r8d, edx
        xor r9d, r9d
demo_LBB0_28:
        cmp r9, rsi
        je demo_LBB0_37
        lea r10d, [4*r8]
        xor r11d, r11d
demo_LBB0_30:
        cmp r11, 12
        je demo_LBB0_36
        movzx ebx, byte[rdi + r10]
        cvtsi2ss xmm0, ebx
        mulss xmm0, dword[rdi + r11]
        addss xmm0, dword[rdi + r11 + 12]
        movss xmm1, dword[rbp + r11 - 56]
        ucomiss xmm1, xmm0
        jbe demo_LBB0_33
        movss dword[rbp + r11 - 56], xmm0
demo_LBB0_33:
        ucomiss xmm0, dword[rbp + r11 - 80]
        jbe demo_LBB0_35
        movss dword[rbp + r11 - 80], xmm0
demo_LBB0_35:
        add r11, 4
        inc r10
        jmp demo_LBB0_30
demo_LBB0_36:
        inc r9
        inc r8d
        jmp demo_LBB0_28
demo_LBB0_37:
        inc rcx
        jmp demo_LBB0_26
demo_LBB0_38:
        lea rax, [frame]
        mov qword[pixels], rax
        mov dword[width], 480
        mov dword[height], 400
        lea rdx, [demo_L_str]
        push 10
        pop rdi
        push 12
        pop rsi
        call text
        mov edi, dword[width]
        mov esi, dword[height]
        call present
        push 15
        pop rbx
        push 1
        pop r14
        push -1
        pop r15
demo_LBB0_39:
        mov rdi, rbx
        mov rsi, r14
        mov rdx, r15
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        jle demo_LBB0_41
        call key_event
        and eax, 65280
        cmp eax, 256
        jne demo_LBB0_39
demo_LBB0_41:
        add rsp, 120
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
demo_LBB0_42:
        mov dword[radius], 981668463
        movss xmm0, dword[demo_LCPI0_0]
        xor eax, eax
        movss xmm1, dword[demo_LCPI0_1]
        lea rcx, [center]
demo_LBB0_43:
        cmp rax, 12
        je demo_LBB0_47
        movss xmm3, dword[rbp + rax - 56]
        movss xmm2, dword[rbp + rax - 80]
        movaps xmm4, xmm3
        addss xmm4, xmm2
        mulss xmm4, xmm1
        movss dword[rax + rcx], xmm4
        subss xmm2, xmm3
        ucomiss xmm2, xmm0
        jbe demo_LBB0_46
        movss dword[radius], xmm2
        movaps xmm0, xmm2
demo_LBB0_46:
        add rax, 4
        jmp demo_LBB0_43
demo_LBB0_47:
        mov dword[show], 1
        call clock_ticks
        lea r13, [points]
        mov dword[rbp - 44], 0
        mov dword[rbp - 64], 0
        xor ebx, ebx
        mov qword[rbp - 88], rax
        mov esi, eax
demo_LBB0_48:
        mov dword[rbp - 92], esi
        mov edi, 16640
        call glClear
        call glLoadIdentity
        xorps xmm0, xmm0
        xorps xmm1, xmm1
        movss xmm2, dword[demo_LCPI0_2]
        call glTranslatef
        mov eax, dword[pitch]
        add eax, -90
        cvtsi2ss xmm0, eax
        xorps xmm2, xmm2
        xorps xmm3, xmm3
        movss xmm1, dword[demo_LCPI0_3]
        call glRotatef
        mov eax, dword[yaw]
        add eax, -90
        cvtsi2ss xmm0, eax
        xorps xmm1, xmm1
        xorps xmm2, xmm2
        movss xmm3, dword[demo_LCPI0_3]
        call glRotatef
        movss xmm0, dword[demo_LCPI0_4]
        movaps xmm1, xmm0
        movaps xmm2, xmm0
        call glScalef
        mov eax, dword[mode]
        xor ecx, ecx
        cmp eax, 2
        setne cl
        cmp eax, 1
        lea esi, [rcx + rcx + 6912]
        mov eax, 6913
        cmove esi, eax
        mov edi, 1032
        call glPolygonMode
        mov dword[rbp - 60], ebx
        mov eax, ebx
        xor edx, edx
        push 10
        pop rcx
        div ecx
        mov dword[rbp - 104], eax
        cvtsi2ss xmm5, edx
        mulss xmm5, dword[demo_LCPI0_5]
        movss xmm6, dword[demo_LCPI0_3]
        subss xmm6, xmm5
        mov ecx, dword[count]
        xor r9d, r9d
        lea r11, [center]
        movaps xmm3, dqword[demo_LCPI0_6]
        movss xmm4, dword[demo_LCPI0_7]
        movss dword[rbp - 100], xmm5
        movss dword[rbp - 96], xmm6
demo_LBB0_49:
        mov eax, ecx
        cmp r9, rax
        jae demo_LBB0_76
        mov qword[rbp - 112], r9
        shl r9, 6
        mov esi, dword[r9 + r15 + 32]
        mov eax, dword[rbp - 104]
        xor edx, edx
        div esi
        lea edi, [rdx + 1]
        cmp edi, esi
        mov eax, 0
        cmove edi, eax
        lea rbx, [r15 + r9]
        mov rax, qword[r9 + r15]
        mov r8d, dword[r9 + r15 + 44]
        lea rsi, [rax + r8]
        mov r9d, dword[r9 + r15 + 16]
        imul edx, r9d
        add rdx, rsi
        imul edi, r9d
        add rsi, rdi
        movss xmm0, dword[radius]
        xor r9d, r9d
        xor r10d, r10d
demo_LBB0_51:
        cmp r9, 12
        je demo_LBB0_53
        movss xmm1, dword[rdx + 4*r10]
        mulss xmm1, xmm6
        divss xmm1, xmm0
        movss dword[rbp + r9 - 56], xmm1
        movss xmm1, dword[rsi + r9]
        mulss xmm1, xmm5
        divss xmm1, xmm0
        movss dword[rbp + r9 - 80], xmm1
        movss xmm1, dword[rdx + 4*r10 + 12]
        mulss xmm1, xmm6
        movss xmm2, dword[rsi + r9 + 12]
        mulss xmm2, xmm5
        addss xmm2, xmm1
        subss xmm2, dword[r9 + r11]
        divss xmm2, xmm0
        movss dword[rbp + r9 - 156], xmm2
        inc r10
        add r9, 4
        jmp demo_LBB0_51
demo_LBB0_53:
        mov esi, dword[rbx + 20]
        add r8, rdi
        add rax, r8
        push 10
        pop rdi
        xor r8d, r8d
demo_LBB0_54:
        cmp r8, rsi
        je demo_LBB0_60
        lea r9d, [4*rdi]
        add r9, rax
        lea r10d, [4*r8 + 40]
        xor r11d, r11d
demo_LBB0_56:
        cmp r11, 3
        je demo_LBB0_59
        mov r14, r11
        or r14, r10
        movzx r14d, byte[rdx + r14]
        cvtsi2ss xmm1, r14d
        movzx r14d, byte[r9 + r11]
        cvtsi2ss xmm0, r14d
        mulss xmm1, dword[rbp + 4*r11 - 56]
        mulss xmm0, dword[rbp + 4*r11 - 80]
        addss xmm0, xmm1
        addss xmm0, dword[rbp + 4*r11 - 156]
        movaps xmm1, xmm0
        andps xmm1, xmm3
        ucomiss xmm1, xmm4
        ja demo_LBB0_75
        movss dword[rbp + 4*r11 - 144], xmm0
        inc r11
        jmp demo_LBB0_56
demo_LBB0_59:
        imul r9, r8, 12
        movss xmm0, dword[rbp - 136]
        movsd xmm1, qword[rbp - 144]
        movsd qword[r9 + r13], xmm1
        movss dword[r9 + r13 + 8], xmm0
        inc r8
        inc edi
        jmp demo_LBB0_54
demo_LBB0_60:
        cmp dword[mode], 0
        jne demo_LBB0_63
        cmp qword[rbx + 8], 0
        je demo_LBB0_63
        mov edi, 3553
        call glEnable
        mov esi, dword[rbx + 56]
        mov edi, 3553
        call glBindTexture
        jmp demo_LBB0_64
demo_LBB0_63:
        mov edi, 3553
        call glDisable
demo_LBB0_64:
        movss xmm0, dword[demo_LCPI0_3]
        movaps xmm1, xmm0
        movaps xmm2, xmm0
        call glColor3f
        push 4
        pop rdi
        call glBegin
        xor ecx, ecx
        xor edx, edx
demo_LBB0_65:
        mov eax, dword[rbx + 28]
        cmp rdx, rax
        jae demo_LBB0_74
        mov qword[rbp - 120], rdx
        mov qword[rbp - 128], rcx
        lea r15d, [4*rcx]
        push 3
        pop r14
demo_LBB0_67:
        sub r14, 1
        jb demo_LBB0_73
        mov rcx, qword[rbx]
        mov eax, dword[rbx + 40]
        add rax, rcx
        mov edx, dword[rbx + 36]
        add rdx, rcx
        movzx ecx, word[r15 + rax + 6]
        movd xmm0, dword[rdx + 4*rcx]
        pshuflw xmm0, xmm0, 96
        psrad xmm0, 16
        cvtdq2ps xmm2, xmm0
        movsd xmm0, qword[rbx + 48]
        xorps xmm1, xmm1
        unpcklps xmm0, xmm1
        movaps xmm1, dqword[demo_LCPI0_8]
        orps xmm0, xmm1
        subpd xmm0, xmm1
        cvtpd2ps xmm0, xmm0
        divps xmm2, xmm0
        movaps xmm0, xmm2
        shufps xmm0, xmm2, 17
        movaps xmm1, dqword[demo_LCPI0_9]
        movaps xmm3, xmm1
        cmpltps xmm3, xmm0
        cmpltps xmm0, xmm1
        movhlps xmm3, xmm3
        orps xmm3, xmm0
        pextrw ecx, xmm3, 2
        xorps xmm1, xmm1
        xorps xmm0, xmm0
        test cl, 1
        jne demo_LBB0_70
        movaps xmm0, xmm2
demo_LBB0_70:
        movd ecx, xmm3
        test cl, 1
        jne demo_LBB0_72
        shufps xmm2, xmm2, 85
        movaps xmm1, xmm2
demo_LBB0_72:
        movzx eax, word[r15 + rax]
        imul r12, rax, 12
        call glTexCoord2f
        movss xmm0, dword[r12 + r13]
        movss xmm1, dword[r12 + r13 + 4]
        movss xmm2, dword[r12 + r13 + 8]
        call glVertex3f
        add r15, 2
        jmp demo_LBB0_67
demo_LBB0_73:
        mov rdx, qword[rbp - 120]
        inc rdx
        mov rcx, qword[rbp - 128]
        add ecx, 3
        jmp demo_LBB0_65
demo_LBB0_74:
        call glEnd
        mov ecx, dword[count]
        lea r15, [models]
        movaps xmm3, dqword[demo_LCPI0_6]
        movss xmm4, dword[demo_LCPI0_7]
        movss xmm5, dword[rbp - 100]
        movss xmm6, dword[rbp - 96]
demo_LBB0_75:
        mov r9, qword[rbp - 112]
        inc r9
        lea r11, [center]
        jmp demo_LBB0_49
demo_LBB0_76:
        cmp dword[show], 0
        mov r12d, 128
        je demo_LBB0_81
        mov rax, 3472328227678277702
        mov qword[rbp - 56], rax
        mov byte[rbp - 48], 0
        push 7
        pop rcx
        mov eax, dword[rbp - 64]
demo_LBB0_78:
        cmp rcx, 4
        jbe demo_LBB0_80
        xor edx, edx
        push 10
        pop rsi
        div esi
        or dl, 48
        mov byte[rbp + rcx - 56], dl
        dec rcx
        jmp demo_LBB0_78
demo_LBB0_80:
        push 6
        pop rbx
        mov edi, ebx
        push 5
        pop rsi
        lea rdx, [rbp - 56]
        call text
        mov edi, ebx
        push 16
        pop rsi
        lea rdx, [demo_L_str_5]
        call text
        mov edi, ebx
        push 27
        pop rsi
        lea rdx, [demo_L_str_6]
        call text
demo_LBB0_81:
        cmp dword[full], 0
        je demo_LBB0_85
        xor ebx, ebx
        xor r14d, r14d
demo_LBB0_83:
        mov edx, dword[height]
        cmp r14d, edx
        jge demo_LBB0_86
        mov eax, dword[width]
        imul eax, r14d
        movsxd rdi, eax
        shl rdi, 2
        add rdi, qword[pixels]
        add edx, ebx
        cmp edx, r12d
        cmovge edx, r12d
        mov esi, r14d
        call upload_band
        add r14d, r12d
        add ebx, -128
        test rax, rax
        jns demo_LBB0_83
        jmp demo_LBB0_87
demo_LBB0_85:
        mov edi, dword[width]
        mov esi, dword[height]
        call present
        jmp demo_LBB0_88
demo_LBB0_86:
        push 13
        pop rdi
        push 28
        pop rsi
        push 2
        pop rdx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        jns demo_LBB0_88
demo_LBB0_87:
        call toggle
demo_LBB0_88:
        xor eax, eax
        xor r14d, r14d
        cmp r14d, dword[paused]
        setae al
        lea rdx, [rax + 4*rax - 1]
        push 15
        pop rdi
        push 1
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js demo_LBB0_117
        mov r12, rax
        inc dword[rbp - 44]
        call clock_ticks
        mov rsi, rax
        mov eax, dword[paused]
        mov ebx, esi
        sub ebx, dword[rbp - 92]
        test eax, eax
        cmovne ebx, r14d
        jne demo_LBB0_92
        mov ecx, esi
        sub ecx, dword[rbp - 88]
        cmp ecx, 100
        jb demo_LBB0_92
        imul eax, dword[rbp - 44], 100
        mov dword[rbp - 44], 0
        xor edx, edx
        div ecx
        mov dword[rbp - 64], eax
        mov eax, esi
        mov qword[rbp - 88], rax
demo_LBB0_92:
        mov eax, dword[rbp - 60]
        add ebx, eax
        test r12b, 1
        je demo_LBB0_48
        mov r14, rsi
        call key_event
        mov r12d, eax
        shr eax, 8
        cmp al, 72
        je demo_LBB0_101
        movzx edx, al
        lea rcx, [yaw]
        push 5
        pop rax
        cmp edx, 75
        je demo_LBB0_103
        cmp edx, 77
        je demo_LBB0_99
        cmp edx, 80
        je demo_LBB0_98
        cmp edx, 1
        jne demo_LBB0_104
        jmp demo_LBB0_117
demo_LBB0_98:
        lea rcx, [pitch]
        jmp demo_LBB0_100
demo_LBB0_99:
        lea rcx, [yaw]
demo_LBB0_100:
        push -5
        jmp demo_LBB0_102
demo_LBB0_101:
        lea rcx, [pitch]
        push 5
demo_LBB0_102:
        pop rax
demo_LBB0_103:
        add eax, dword[rcx]
        cdq
        mov esi, 360
        idiv esi
        mov dword[rcx], edx
demo_LBB0_104:
        mov eax, r12d
        and al, -33
        cmp al, 84
        je demo_LBB0_113
        mov eax, r12d
        and eax, 223
        cmp eax, 76
        mov rsi, r14
        je demo_LBB0_110
        cmp eax, 80
        je demo_LBB0_112
        cmp eax, 83
        je demo_LBB0_111
        cmp eax, 70
        jne demo_LBB0_115
        call toggle
        jmp demo_LBB0_114
demo_LBB0_110:
        mov dword[mode], 1
        jmp demo_LBB0_115
demo_LBB0_111:
        and dword[mode], 0
        jmp demo_LBB0_115
demo_LBB0_112:
        mov dword[mode], 2
        jmp demo_LBB0_115
demo_LBB0_113:
        xor byte[show], 1
demo_LBB0_114:
        mov rsi, r14
demo_LBB0_115:
        and r12d, 65280
        cmp r12d, 14592
        jne demo_LBB0_48
        xor byte[paused], 1
        mov dword[rbp - 44], 0
        mov eax, esi
        mov qword[rbp - 88], rax
        jmp demo_LBB0_48
demo_LBB0_117:
        cmp dword[full], 0
        je demo_LBB0_41
        push 13
        pop rdi
        push 28
        pop rsi
        push 3
        pop rdx
        xor ecx, ecx
        xor r8d, r8d
        add rsp, 120
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp native_call
        align 16
demo_LCPI1_0:
        dq 0x8000000000000000
        dq 0x8000000000000000
        align 8
demo_LCPI1_1:
        dq 0xbff0000000000000
demo_LCPI1_2:
        dq 0x3ff0000000000000
demo_LCPI1_3:
        dq 0x4004000000000000
demo_LCPI1_4:
        dq 0x4038000000000000
setup:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov r12d, edx
        mov eax, edi
        movsxd rcx, esi
        imul rax, rcx
        lea rdx, [4*rax]
        xor ebx, ebx
        test r12d, r12d
        mov r13d, 0
        cmovne r13, rdx
        test edi, edi
        sete dl
        test ecx, ecx
        setle cl
        or cl, dl
        jne demo_LBB1_8
        mov ecx, dword[count]
        shl ecx, 18
        lea rax, [rcx + 2*rax]
        add rax, 524288
        lea rdx, [rax + r13]
        add rdx, 8388608
        cmp rdx, 67108864
        jg demo_LBB1_8
        mov r14d, esi
        mov r15d, edi
        xor ebx, ebx
        push 13
        pop rdi
        push 57
        pop rsi
        xor ecx, ecx
        mov qword[rbp - 48], rax
        xor r8d, r8d
        call native_call
        mov r8, qword[rbp - 48]
        mov rcx, qword[heap]
        cmp rax, rcx
        jne demo_LBB1_8
        lea rax, [rcx + 8388608]
        test r12d, r12d
        mov dword[full], r12d
        mov dword[width], r15d
        mov dword[height], r14d
        lea rdi, [frame]
        cmovne rdi, rax
        mov qword[pixels], rdi
        add rcx, r13
        add rcx, 8388608
        mov esi, r15d
        mov edx, r14d
        call tgl_open
        xor r12d, r12d
        xor edi, edi
        xor esi, esi
        mov edx, r15d
        mov ecx, r14d
        call glViewport
        mov edi, 5889
        call glMatrixMode
        call glLoadIdentity
        cvtsi2sd xmm1, r15d
        cvtsi2sd xmm0, r14d
        divsd xmm1, xmm0
        movapd xmm0, dqword[demo_LCPI1_0]
        xorpd xmm0, xmm1
        movsd xmm2, qword[demo_LCPI1_1]
        movsd xmm3, qword[demo_LCPI1_2]
        movsd xmm4, qword[demo_LCPI1_3]
        movsd xmm5, qword[demo_LCPI1_4]
        call glFrustum
        mov edi, 5888
        call glMatrixMode
        mov edi, 2929
        call glEnable
        mov edi, 8960
        mov esi, 8704
        mov edx, 8449
        call glTexEnvi
        lea r14, [models+56]
        mov eax, dword[count]
        push 1
        pop rbx
        push 3
        pop r15
demo_LBB1_4:
        mov ecx, eax
        cmp r12, rcx
        jae demo_LBB1_8
        cmp qword[r14 - 48], 0
        je demo_LBB1_7
        mov edi, ebx
        mov rsi, r14
        call glGenTextures
        mov esi, dword[r14]
        mov edi, 3553
        call glBindTexture
        sub rsp, 8
        mov edi, 3553
        xor esi, esi
        mov edx, r15d
        mov ecx, 256
        mov r8d, 256
        xor r9d, r9d
        push qword[r14 - 48]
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
        mov eax, dword[count]
demo_LBB1_7:
        inc r12
        add r14, 64
        jmp demo_LBB1_4
demo_LBB1_8:
        mov eax, ebx
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
text:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov rbx, rdx
        mov r14d, esi
        mov r15d, edi
        mov r12d, esi
        mov eax, dword[width]
demo_LBB2_1:
        cmp byte[rbx], 0
        je demo_LBB2_12
        lea r13d, [r15 + 6]
        cmp r13d, eax
        jg demo_LBB2_12
        call glyphs
        movzx ecx, byte[rbx]
        lea rcx, [rcx + 8*rcx]
        add rcx, rax
        movsxd rdx, dword[height]
        mov rsi, qword[pixels]
        mov eax, dword[width]
        mov edi, r14d
        imul edi, eax
        add r15d, edi
        xor edi, edi
demo_LBB2_4:
        cmp rdi, 9
        je demo_LBB2_13
        lea r8, [rdi + r12]
        cmp r8, rdx
        jge demo_LBB2_13
        xor r8d, r8d
demo_LBB2_7:
        cmp r8, 6
        je demo_LBB2_8
        movzx r9d, byte[rcx + rdi]
        bt r9d, r8d
        jae demo_LBB2_11
        lea r9d, [r15 + r8]
        movsxd r9, r9d
        mov dword[rsi + 4*r9], 16777215
demo_LBB2_11:
        inc r8
        jmp demo_LBB2_7
demo_LBB2_8:
        inc rdi
        add r15, rax
        jmp demo_LBB2_4
demo_LBB2_13:
        inc rbx
        mov r15d, r13d
        jmp demo_LBB2_1
demo_LBB2_12:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
toggle:
        push rbp
        mov rbp, rsp
        cmp dword[full], 0
        je demo_LBB3_1
        push 13
        pop rdi
        push 28
        pop rsi
        push 3
        pop rdx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov edi, 480
        mov esi, 400
        xor edx, edx
        pop rbp
        jmp setup
demo_LBB3_1:
        call acquire_screen
        test rax, rax
        js demo_LBB3_3
        movzx edi, ax
        shr rax, 16
        push 1
        pop rdx
        mov esi, eax
        call setup
        test eax, eax
        je demo_LBB3_5
demo_LBB3_3:
        pop rbp
        ret
demo_LBB3_5:
        push 13
        pop rdi
        push 28
        pop rsi
        push 3
        pop rdx
        xor ecx, ecx
        xor r8d, r8d
        pop rbp
        jmp native_call
join:
        push rbp
        mov rbp, rsp
        xor ecx, ecx
demo_LBB4_1:
        mov al, byte[rsi + rcx]
        test al, al
        je demo_LBB4_4
        cmp rcx, 511
        jae demo_LBB4_4
        mov byte[rdi + rcx], al
        inc rcx
        jmp demo_LBB4_1
demo_LBB4_4:
        mov al, byte[rdx]
        inc rdx
        cmp al, 47
        je demo_LBB4_4
        push 47
        pop r8
        mov r9, rcx
demo_LBB4_6:
        test al, al
        je demo_LBB4_9
        cmp r9, 510
        ja demo_LBB4_9
        cmp al, 92
        movzx eax, al
        cmove eax, r8d
        mov byte[rdi + r9], al
        inc r9
        mov al, byte[rdx]
        inc rdx
        jmp demo_LBB4_6
demo_LBB4_9:
        mov byte[rdi + r9], 0
        xor eax, eax
        cmp byte[rdx - 1], 0
        jne demo_LBB4_11
        xor eax, eax
        cmp byte[rsi + rcx], 0
        sete al
demo_LBB4_11:
        pop rbp
        ret
leaf:
        push rbp
        mov rbp, rsp
        mov rax, rdi
        lea rcx, [rdi + 1]
demo_LBB5_1:
        movzx edx, byte[rcx - 1]
        cmp edx, 47
        je demo_LBB5_5
        cmp edx, 92
        je demo_LBB5_5
        test edx, edx
        je demo_LBB5_4
        jmp demo_LBB5_6
demo_LBB5_5:
        mov rax, rcx
demo_LBB5_6:
        inc rcx
        jmp demo_LBB5_1
demo_LBB5_4:
        pop rbp
        ret
        align 16
demo_LCPI6_0:
        dd 0x7fffffff
        dd 0x7fffffff
        dd 0x7fffffff
        dd 0x7fffffff
        align 4
demo_LCPI6_1:
        dd 0x47c35000
load_md2:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 120
        mov ebx, dword[count]
        xor r14d, r14d
        cmp rbx, 8
        je demo_LBB6_87
        mov r12, rsi
        mov rdx, rdi
        lea rdi, [path]
        lea rsi, [base]
        call join
        test eax, eax
        je demo_LBB6_87
        mov qword[rbp - 88], r12
        shl rbx, 6
        lea rax, [models]
        mov rcx, qword[heap]
        mov r12d, dword[used]
        mov qword[rbp - 72], rcx
        lea r13, [rcx + r12]
        mov r15, rax
        mov qword[rbx + rax], r13
        mov edx, 8388608
        sub edx, r12d
        lea rdi, [path]
        mov rsi, r13
        call readfile
        cmp eax, 68
        jb demo_LBB6_87
        cmp dword[r13], 844121161
        jne demo_LBB6_87
        cmp dword[r13 + 4], 8
        jne demo_LBB6_87
        mov ecx, dword[r13 + 64]
        cmp ecx, eax
        seta sil
        cmp ecx, 68
        setb dl
        or dl, sil
        jne demo_LBB6_87
        mov dword[rbp - 44], eax
        add r15, rbx
        mov rbx, r15
        mov eax, dword[r13 + 8]
        mov dword[r15 + 48], eax
        mov edx, dword[r13 + 12]
        mov dword[r15 + 52], edx
        mov r15d, dword[r13 + 16]
        mov dword[rbx + 16], r15d
        mov r8d, dword[r13 + 24]
        mov dword[rbx + 20], r8d
        mov r9d, dword[r13 + 28]
        mov dword[rbx + 24], r9d
        mov r10d, dword[r13 + 32]
        mov dword[rbx + 28], r10d
        mov esi, dword[r13 + 40]
        mov qword[rbp - 56], rsi
        mov dword[rbx + 32], esi
        mov edi, dword[r13 + 48]
        mov dword[rbx + 36], edi
        mov esi, dword[r13 + 52]
        mov dword[rbx + 40], esi
        mov r11d, dword[r13 + 56]
        mov dword[rbx + 44], r11d
        test eax, eax
        sete al
        test edx, edx
        sete dl
        or dl, al
        je demo_LBB6_7
demo_LBB6_87:
        mov eax, r14d
        add rsp, 120
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
demo_LBB6_7:
        lea eax, [r8 - 4097]
        cmp eax, -4096
        jb demo_LBB6_87
        cmp dword[rbp - 56], 0
        je demo_LBB6_87
        lea eax, [r10 - 8193]
        cmp eax, -8192
        jb demo_LBB6_87
        lea eax, [4*r8 + 40]
        cmp r15d, eax
        jb demo_LBB6_87
        cmp r11d, 68
        jb demo_LBB6_87
        cmp ecx, r11d
        jb demo_LBB6_87
        mov eax, ecx
        sub eax, r11d
        xor r14d, r14d
        xor edx, edx
        div r15d
        cmp dword[rbp - 56], eax
        ja demo_LBB6_87
        cmp edi, 68
        jb demo_LBB6_87
        mov eax, ecx
        sub eax, edi
        jb demo_LBB6_87
        shr eax, 2
        cmp r9d, eax
        ja demo_LBB6_87
        cmp esi, 68
        jb demo_LBB6_87
        cmp ecx, esi
        jb demo_LBB6_87
        mov eax, ecx
        sub eax, esi
        xor r14d, r14d
        push 12
        pop rdi
        xor edx, edx
        div edi
        cmp r10d, eax
        ja demo_LBB6_87
        add rsi, r12
        mov rax, qword[rbp - 72]
        add rax, rsi
        add rax, 6
        xor edx, edx
demo_LBB6_21:
        push -6
        pop rdi
        cmp rdx, r10
        je demo_LBB6_22
demo_LBB6_28:
        test rdi, rdi
        je demo_LBB6_31
        xor r14d, r14d
        cmp word[rax + rdi], r8w
        jae demo_LBB6_87
        mov esi, r15d
        mov r15, rbx
        movzx ebx, word[rax + rdi + 6]
        add rdi, 2
        cmp r9d, ebx
        mov rbx, r15
        mov r15d, esi
        ja demo_LBB6_28
        jmp demo_LBB6_87
demo_LBB6_31:
        inc rdx
        add rax, 12
        jmp demo_LBB6_21
demo_LBB6_22:
        add r12, r11
        add qword[rbp - 72], r12
        xor eax, eax
        movaps xmm0, dqword[demo_LCPI6_0]
        movss xmm1, dword[demo_LCPI6_1]
        xor edx, edx
demo_LBB6_23:
        cmp rdx, qword[rbp - 56]
        je demo_LBB6_33
        mov esi, eax
        add rsi, qword[rbp - 72]
        xor edi, edi
demo_LBB6_25:
        cmp rdi, 6
        je demo_LBB6_32
        movss xmm2, dword[rsi + 4*rdi]
        andps xmm2, xmm0
        inc rdi
        ucomiss xmm1, xmm2
        jae demo_LBB6_25
        jmp demo_LBB6_27
demo_LBB6_32:
        inc rdx
        add eax, r15d
        jmp demo_LBB6_23
demo_LBB6_33:
        mov eax, dword[rbp - 44]
        add eax, 15
        and eax, -16
        add eax, dword[used]
        mov dword[used], eax
        cmp eax, 8192000
        jbe demo_LBB6_34
demo_LBB6_27:
        xor r14d, r14d
        jmp demo_LBB6_87
demo_LBB6_34:
        mov r15d, eax
        mov rax, qword[rbp - 88]
        mov r14, rax
        test rax, rax
        je demo_LBB6_35
demo_LBB6_42:
        cmp byte[r14], 0
        je demo_LBB6_86
        lea r12, [path]
        mov rdi, r12
        call leaf
        mov byte[rax], 0
        mov rdi, r14
        call leaf
        cmp rax, r14
        lea rsi, [base]
        cmove rsi, r12
        lea rdi, [skinpath]
        mov rdx, r14
        call join
        xor r14d, r14d
        test eax, eax
        je demo_LBB6_87
        mov r13, qword[heap]
        mov eax, r15d
        mov r12d, r15d
        lea r15, [r12 + r13]
        add r15, 196608
        mov edx, 8192000
        sub edx, eax
        lea rdi, [skinpath]
        mov rsi, r15
        call readfile
        test eax, eax
        je demo_LBB6_84
        cmp eax, 897
        jb demo_LBB6_87
        cmp byte[r15], 10
        jne demo_LBB6_87
        add r13, r12
        cmp byte[r13 + 196610], 1
        jne demo_LBB6_87
        cmp byte[r13 + 196611], 8
        jne demo_LBB6_87
        cmp byte[r13 + 196673], 1
        jne demo_LBB6_87
        lea ecx, [rax - 769]
        mov qword[rbp - 72], rcx
        cmp byte[r15 + rcx], 12
        jne demo_LBB6_87
        movzx edx, word[r13 + 196616]
        inc edx
        movzx esi, word[r13 + 196612]
        sub edx, esi
        je demo_LBB6_87
        movzx ecx, word[r13 + 196674]
        mov dword[rbp - 56], ecx
        cmp cx, 4096
        ja demo_LBB6_87
        cmp edx, dword[rbp - 56]
        ja demo_LBB6_87
        movzx edi, word[r13 + 196618]
        inc edi
        movzx esi, word[r13 + 196614]
        cmp edi, esi
        je demo_LBB6_87
        mov ecx, edi
        sub ecx, esi
        mov dword[rbp - 60], ecx
        cmp ecx, 4096
        ja demo_LBB6_87
        mov r8d, dword[used]
        add r8, qword[heap]
        mov esi, eax
        lea r9, [r15 + rsi]
        add r9, -768
        xor r10d, r10d
        mov ecx, 128
        lea r12, [row]
        mov dword[rbp - 44], 0
demo_LBB6_57:
        mov esi, dword[rbp - 44]
        cmp esi, dword[rbp - 60]
        je demo_LBB6_83
        xor r11d, r11d
demo_LBB6_59:
        mov esi, dword[rbp - 56]
        sub esi, r11d
        jbe demo_LBB6_69
        cmp ecx, dword[rbp - 72]
        jae demo_LBB6_69
        mov edi, ecx
        movzx r13d, byte[r15 + rdi]
        inc rdi
        cmp r13d, 192
        jb demo_LBB6_62
        and r13d, 63
        je demo_LBB6_82
        cmp esi, r13d
        jb demo_LBB6_82
        cmp edi, dword[rbp - 72]
        jae demo_LBB6_82
        add ecx, 2
        mov dil, byte[r15 + rdi]
        jmp demo_LBB6_67
demo_LBB6_62:
        mov ecx, edi
        mov edi, r13d
        push 1
        pop r13
        jmp demo_LBB6_67
demo_LBB6_68:
        mov esi, r11d
        inc r11d
        mov byte[rsi + r12], dil
demo_LBB6_67:
        sub r13d, 1
        jb demo_LBB6_59
        jmp demo_LBB6_68
demo_LBB6_69:
        cmp dword[rbp - 56], r11d
        ja demo_LBB6_82
        cmp r10d, 257
        mov esi, 256
        cmovae esi, r10d
        mov dword[rbp - 76], esi
demo_LBB6_71:
        cmp r10d, dword[rbp - 76]
        je demo_LBB6_72
        mov esi, r10d
        imul esi, dword[rbp - 60]
        shr esi, 8
        cmp esi, dword[rbp - 44]
        jne demo_LBB6_73
        xor r13d, r13d
demo_LBB6_76:
        cmp r13d, 256
        je demo_LBB6_77
        mov esi, r13d
        imul esi, edx
        shr esi, 8
        movzx esi, byte[rsi + r12]
        lea rdi, [rsi + 2*rsi]
        add rdi, r9
        xor esi, esi
demo_LBB6_79:
        cmp rsi, 3
        je demo_LBB6_80
        mov r11b, byte[rdi + rsi]
        mov byte[r8 + rsi], r11b
        inc rsi
        jmp demo_LBB6_79
demo_LBB6_80:
        inc r13d
        add r8, rsi
        jmp demo_LBB6_76
demo_LBB6_77:
        inc r10d
        jmp demo_LBB6_71
demo_LBB6_72:
        mov esi, dword[rbp - 76]
        mov r10d, esi
demo_LBB6_73:
        inc dword[rbp - 44]
        jmp demo_LBB6_57
demo_LBB6_35:
        mov edx, dword[r13 + 20]
        test edx, edx
        je demo_LBB6_86
        mov eax, dword[r13 + 44]
        cmp eax, 68
        setb sil
        cmp ecx, eax
        setb dil
        xor r14d, r14d
        or dil, sil
        jne demo_LBB6_87
        sub ecx, eax
        shr ecx, 6
        cmp edx, ecx
        ja demo_LBB6_87
        xor ecx, ecx
demo_LBB6_39:
        cmp rcx, 64
        je demo_LBB6_41
        lea edx, [rax + rcx]
        mov dl, byte[r13 + rdx]
        mov byte[rbp + rcx - 160], dl
        inc rcx
        jmp demo_LBB6_39
demo_LBB6_41:
        lea rdi, [rbp - 160]
        mov byte[rdi + 64], 0
        call leaf
        mov r14, rax
        test rax, rax
        jne demo_LBB6_42
        jmp demo_LBB6_86
demo_LBB6_82:
        mov ecx, dword[rbp - 44]
        cmp ecx, dword[rbp - 60]
        jae demo_LBB6_83
demo_LBB6_84:
        cmp qword[rbp - 88], 0
        jne demo_LBB6_87
        test eax, eax
        jne demo_LBB6_87
demo_LBB6_86:
        push 1
        pop r14
        inc dword[count]
        jmp demo_LBB6_87
demo_LBB6_83:
        mov eax, dword[used]
        lea ecx, [rax + 196608]
        add rax, qword[heap]
        mov qword[rbx + 8], rax
        mov dword[used], ecx
        jmp demo_LBB6_86
readfile:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov r12d, edx
        mov r15, rsi
        mov rsi, rdi
        xor ebx, ebx
        push 4
        pop rdi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js demo_LBB7_6
        mov r14, rax
        push 7
        pop rdi
        push 2
        pop rcx
        mov rsi, rax
        xor edx, edx
        xor r8d, r8d
        call native_call
        mov rbx, rax
        test rax, rax
        setle al
        mov ecx, r12d
        cmp rbx, rcx
        setg cl
        or cl, al
        jne demo_LBB7_4
        push 7
        pop rdi
        mov rsi, r14
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        jne demo_LBB7_4
        push 5
        pop rdi
        mov rsi, r14
        mov rdx, r15
        mov rcx, rbx
        xor r8d, r8d
        call native_call
        cmp rax, rbx
        je demo_LBB7_5
demo_LBB7_4:
        xor ebx, ebx
demo_LBB7_5:
        push 6
        pop rdi
        mov rsi, r14
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
demo_LBB7_6:
        mov eax, ebx
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
token:
        push rbp
        mov rbp, rsp
        mov rax, qword[rdi]
demo_LBB8_1:
        movzx edx, byte[rax]
        cmp edx, 9
        je demo_LBB8_18
        cmp edx, 32
        jne demo_LBB8_3
demo_LBB8_18:
        inc rax
        jmp demo_LBB8_1
demo_LBB8_3:
        test edx, edx
        je demo_LBB8_16
        cmp edx, 35
        jne demo_LBB8_5
demo_LBB8_16:
        xor eax, eax
        jmp demo_LBB8_17
demo_LBB8_5:
        lea rcx, [rax + 1]
demo_LBB8_6:
        test dl, dl
        je demo_LBB8_14
        movzx edx, dl
        cmp edx, 9
        je demo_LBB8_8
        cmp edx, 32
        je demo_LBB8_8
        cmp edx, 35
        je demo_LBB8_12
        mov dl, byte[rcx]
        inc rcx
        jmp demo_LBB8_6
demo_LBB8_8:
        mov rdx, rcx
        jmp demo_LBB8_13
demo_LBB8_14:
        dec rcx
        mov rdx, rcx
        jmp demo_LBB8_15
demo_LBB8_12:
        lea rdx, [rcx - 1]
demo_LBB8_13:
        mov byte[rcx - 1], 0
demo_LBB8_15:
        mov qword[rdi], rdx
demo_LBB8_17:
        pop rbp
        ret
demo_L_str:
        db 85,110,97,98,108,101,32,116,111,32,108,111,97,100,32,77,68,50,32,109,111,100,101,108,44,32,99,111,110,102,105,103,117,114,97,116,105,111,110,32,111,114,32,80,67,88,32,115,107,105,110,46,0
demo_L_str_1:
        db 47,75,79,76,73,66,82,73,79,83,47,51,68,47,77,68,50,86,73,69,87,47,0
demo_L_str_2:
        db 109,100,50,46,99,102,103,0
demo_L_str_3:
        db 47,0
demo_L_str_4:
        db 1 dup 0
        align 4
demo_L__const_fit_lo:
        dd 0x4e6e6b28
        dd 0x4e6e6b28
        dd 0x4e6e6b28
        align 4
demo_L__const_fit_hi:
        dd 0xce6e6b28
        dd 0xce6e6b28
        dd 0xce6e6b28
demo_L__const_draw_value:
        db 70,80,83,58,32,48,48,48,0
demo_L_str_5:
        db 69,83,67,32,45,32,101,120,105,116,0
demo_L_str_6:
        db 60,45,47,45,62,44,85,112,47,68,111,119,110,32,99,97,109,101,114,97,44,32,70,32,102,117,108,108,32,115,99,114,101,101,110,44,32,84,32,116,101,120,116,44,32,83,47,76,47,80,32,114,101,110,100,101,114,32,109,111,100,101,0
align 16
demo_initial:
demo_initial_end:
align 8
demo_constructors:
demo_constructors_end:
virtual at demo_bss
        align 8
heap:
        rb 8
        align 8
pixels:
        rb 8
        align 4
width:
        rb 4
        align 4
height:
        rb 4
        align 4
show:
        rb 4
        align 4
paused:
        rb 4
        align 4
yaw:
        rb 4
        align 4
pitch:
        rb 4
        align 4
mode:
        rb 4
        align 4
full:
        rb 4
        align 16
base:
        rb 512
        align 16
config:
        rb 8193
        align 4
count:
        rb 4
        align 16
path:
        rb 512
        align 16
models:
        rb 512
        align 4
used:
        rb 4
        align 16
skinpath:
        rb 512
        align 16
row:
        rb 4096
        align 4
radius:
        rb 4
        align 4
center:
        rb 12
        align 16
points:
        rb 49152
align 16
demo_rw:
        rb demo_initial_end - demo_initial
demo_end = $
end virtual
