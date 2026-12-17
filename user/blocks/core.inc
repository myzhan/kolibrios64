; Adapted from Fabrice Bellard TinyGL for K64. See user/tinygl/LICENCE.
; Generated native x86-64 assembly.
        align 16
demo_LCPI0_0:
        dd 0x7fffffff
        dd 0x7fffffff
        dd 0x7fffffff
        dd 0x7fffffff
demo_LCPI0_7:
        dd 0x80000000
        dd 0x80000000
        dd 0x80000000
        dd 0x80000000
        align 4
demo_LCPI0_1:
        dd 0x45800000
demo_LCPI0_2:
        dd 0x3e4ccccd
demo_LCPI0_3:
        dd 0x40400000
demo_LCPI0_4:
        dd 0x3f000000
demo_LCPI0_5:
        dd 0x43e18000
demo_LCPI0_6:
        dd 0x44200000
demo_LCPI0_8:
        dd 0x3e800000
demo_LCPI0_9:
        dd 0x3f800000
demo_LCPI0_10:
        dd 0x437f0000
demo_LCPI0_11:
        dd 0x3ba3d70a
demo_LCPI0_12:
        dd 0x3fb504f3
demo_LCPI0_13:
        dd 0xc0400000
demo_LCPI0_14:
        dd 0x43340000
blocks_main:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 88
        mov rbx, rdi
        push 13
        pop rdi
        push 57
        pop rsi
        mov edx, 16777216
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js demo_LBB0_2
        mov r14, rax
        lea rdi, [demo_L_str_1]
        mov edx, 4194304
        mov rsi, rax
        call load_bounded
        cmp rax, 4
        jge demo_LBB0_6
demo_LBB0_2:
        lea rax, [demo_L_str]
        mov qword[error], rax
        call panel
        mov edi, 640
        mov esi, 480
        call present
        push 15
        pop rbx
        push 1
        pop r14
        push -1
        pop r15
demo_LBB0_3:
        mov rdi, rbx
        mov rsi, r14
        mov rdx, r15
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        jle demo_LBB0_5
        call key_event
        and eax, 65280
        cmp eax, 256
        jne demo_LBB0_3
demo_LBB0_5:
        add rsp, 88
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
demo_LBB0_6:
        mov rcx, rax
        xor r10d, r10d
        mov eax, dword[nblocks]
        lea r8, [blocks]
        push 3
        pop r9
        push 24
        pop r11
        movaps xmm0, dqword[demo_LCPI0_0]
        movss xmm1, dword[demo_LCPI0_1]
demo_LBB0_7:
        lea edx, [r10 + 4]
        cmp rcx, rdx
        jl demo_LBB0_2
        mov esi, r10d
        lea rdx, [r14 + rsi]
        cmp byte[r14 + rsi], 0
        je demo_LBB0_22
        cmp eax, 128
        je demo_LBB0_2
        lea r15d, [rax + 1]
        mov dword[nblocks], r15d
        mov eax, eax
        shl rax, 5
        lea r13, [r8 + rax]
        mov qword[rax + r8], rdx
demo_LBB0_11:
        mov r10d, r10d
        cmp rcx, r10
        jbe demo_LBB0_14
        cmp byte[r14 + r10], 0
        je demo_LBB0_14
        inc r10d
        jmp demo_LBB0_11
demo_LBB0_14:
        mov eax, r10d
        and eax, -4
        lea r12d, [rax + 8]
        mov rdi, rcx
        sub rdi, r12
        jb demo_LBB0_2
        add eax, 4
        mov esi, dword[r14 + rax]
        mov eax, esi
        xor edx, edx
        div r9d
        mov dword[r13 + 24], esi
        test rsi, rsi
        je demo_LBB0_2
        test edx, edx
        jne demo_LBB0_2
        mov rax, rdi
        cqo
        idiv r11
        cmp rax, rsi
        jl demo_LBB0_2
        lea rax, [r14 + r12]
        mov qword[r13 + 8], rax
        lea edx, [rsi + 2*rsi]
        lea rax, [rax + 4*rdx]
        mov qword[r13 + 16], rax
        imul eax, esi, 6
        and r10d, -4
        add r10d, 8
        add r10, r14
        xor edx, edx
demo_LBB0_19:
        cmp rax, rdx
        je demo_LBB0_21
        movss xmm2, dword[r10 + 4*rdx]
        andps xmm2, xmm0
        inc rdx
        ucomiss xmm1, xmm2
        jae demo_LBB0_19
        jmp demo_LBB0_2
demo_LBB0_21:
        imul r10d, esi, 24
        add r10d, r12d
        mov eax, r15d
        jmp demo_LBB0_7
demo_LBB0_22:
        test eax, eax
        je demo_LBB0_2
        cmp dword[rdx], 0
        jne demo_LBB0_2
        add r14, 4194304
        lea rdi, [frame+74240]
        mov r8d, 12582912
        mov esi, 640
        mov edx, 451
        mov rcx, r14
        call tgl_open
        xor edi, edi
        xor esi, esi
        mov edx, 640
        mov ecx, 451
        call glViewport
        mov edi, 2929
        call glEnable
        movss xmm0, dword[demo_LCPI0_2]
        xorps xmm3, xmm3
        movaps xmm1, xmm0
        movaps xmm2, xmm0
        call glClearColor
        mov edi, 2977
        call glEnable
        lea r15, [rbp - 72]
        and dword[r15 + 8], 0
        movaps xmm0, dqword[demo_L__const_light_pos]
        and qword[r15], 0
        lea rdx, [rbp - 128]
        movaps dqword[rdx], xmm0
        movaps xmm0, dqword[demo_L__const_light_white]
        lea r12, [rbp - 112]
        movaps dqword[r12], xmm0
        movaps xmm0, dqword[demo_L__const_light_gray]
        lea r14, [rbp - 96]
        movaps dqword[r14], xmm0
        mov edi, 16384
        mov esi, 4611
        call glLightfv
        mov edi, 16384
        mov esi, 4612
        mov rdx, r15
        call glLightfv
        mov edi, 16384
        mov esi, 4609
        mov rdx, r12
        call glLightfv
        mov edi, 16384
        mov esi, 4610
        mov rdx, r12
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
        movss xmm0, dword[demo_LCPI0_3]
        mov edi, 1028
        mov esi, 5633
        call glMaterialf
        mov edi, 2899
        mov rsi, r14
        call glLightModelfv
        mov edi, 2896
        call glEnable
        mov edi, 16384
        call glEnable
        mov dword[angle_x], 1124532224
        mov dword[scale], 1036831949
        mov rdi, rbx
        call open_model
        push 1
        pop r12
        lea rbx, [scene]
        mov r14d, 255
demo_LBB0_25:
        test r12d, r12d
        je demo_LBB0_48
        mov edi, 16640
        call glClear
        call glPushMatrix
        xorps xmm0, xmm0
        xorps xmm1, xmm1
        movss xmm2, dword[demo_LCPI0_4]
        call glTranslatef
        movss xmm2, dword[scale]
        movaps xmm0, xmm2
        mulss xmm0, dword[demo_LCPI0_5]
        divss xmm0, dword[demo_LCPI0_6]
        movaps xmm1, xmm2
        xorps xmm1, dqword[demo_LCPI0_7]
        mulss xmm2, dword[demo_LCPI0_8]
        call glScalef
        movss xmm1, dword[shift]
        xorps xmm0, xmm0
        xorps xmm2, xmm2
        call glTranslatef
        movss xmm0, dword[angle_x]
        xorps xmm2, xmm2
        xorps xmm3, xmm3
        movss xmm1, dword[demo_LCPI0_9]
        call glRotatef
        movss xmm0, dword[az]
        xorps xmm1, xmm1
        xorps xmm2, xmm2
        movss xmm3, dword[demo_LCPI0_9]
        call glRotatef
        xor r12d, r12d
        xor r15d, r15d
demo_LBB0_27:
        mov eax, dword[count]
        cmp r12, rax
        jae demo_LBB0_43
        mov eax, dword[active]
        imul rax, rax, 98304
        imul r13, r12, 48
        add r13, rbx
        add r13, rax
demo_LBB0_29:
        cmp r15d, dword[r13 + 16]
        jbe demo_LBB0_31
        call glPopMatrix
        dec r15d
        jmp demo_LBB0_29
demo_LBB0_31:
        call glPushMatrix
        movss xmm0, dword[r13 + 20]
        movss xmm1, dword[r13 + 24]
        movss xmm2, dword[r13 + 28]
        call glTranslatef
        movss xmm0, dword[r13 + 32]
        xorps xmm1, xmm1
        ucomiss xmm0, xmm1
        jne demo_LBB0_32
        jnp demo_LBB0_33
demo_LBB0_32:
        xorps xmm2, xmm2
        xorps xmm3, xmm3
        movss xmm1, dword[demo_LCPI0_9]
        call glRotatef
demo_LBB0_33:
        movss xmm0, dword[r13 + 36]
        xorps xmm1, xmm1
        ucomiss xmm0, xmm1
        jne demo_LBB0_34
        jnp demo_LBB0_35
demo_LBB0_34:
        xorps xmm3, xmm3
        movss xmm2, dword[demo_LCPI0_9]
        call glRotatef
demo_LBB0_35:
        movss xmm0, dword[r13 + 40]
        xorps xmm1, xmm1
        ucomiss xmm0, xmm1
        jne demo_LBB0_36
        jnp demo_LBB0_37
demo_LBB0_36:
        xorps xmm2, xmm2
        movss xmm3, dword[demo_LCPI0_9]
        call glRotatef
demo_LBB0_37:
        cmp dword[single], 0
        mov eax, dword[r13 + 12]
        mov ecx, dword[step]
        je demo_LBB0_41
        cmp eax, ecx
        jne demo_LBB0_40
demo_LBB0_39:
        mov rdi, qword[r13]
        call compile
        mov eax, dword[r13 + 8]
        mov ecx, eax
        shr ecx, 16
        and ecx, r14d
        cvtsi2ss xmm0, ecx
        mov ecx, eax
        shr ecx, 8
        and ecx, r14d
        cvtsi2ss xmm1, ecx
        movss xmm3, dword[demo_LCPI0_10]
        divss xmm0, xmm3
        divss xmm1, xmm3
        and eax, r14d
        cvtsi2ss xmm2, eax
        divss xmm2, xmm3
        call glColor3f
        mov rax, qword[r13]
        mov edi, dword[rax + 28]
        call glCallList
demo_LBB0_40:
        inc r15d
        inc r12
        jmp demo_LBB0_27
demo_LBB0_41:
        cmp eax, ecx
        jbe demo_LBB0_39
        jmp demo_LBB0_40
demo_LBB0_42:
        call glPopMatrix
demo_LBB0_43:
        sub r15d, 1
        jae demo_LBB0_42
        cmp dword[count], 0
        jne demo_LBB0_47
        cmp dword[nblocks], 0
        je demo_LBB0_47
        lea rdi, [blocks]
        call compile
        xorps xmm2, xmm2
        movss xmm0, dword[demo_LCPI0_9]
        movaps xmm1, xmm0
        call glColor3f
        mov edi, dword[blocks+28]
        call glCallList
demo_LBB0_47:
        call glPopMatrix
        call panel
        mov edi, 640
        mov esi, 480
        call present
demo_LBB0_48:
        xor eax, eax
        cmp dword[drag], 1
        setae al
        lea rdx, [rax + rax - 1]
        push 15
        pop rdi
        push 11
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js demo_LBB0_5
        mov r13, rax
        xor r12d, r12d
        test r13b, 1
        je demo_LBB0_78
        call key_event
        mov ecx, eax
        shr ecx, 8
        cmp cl, 12
        je demo_LBB0_66
        movzx ecx, cl
        cmp ecx, 13
        je demo_LBB0_70
        cmp ecx, 57
        je demo_LBB0_64
        cmp ecx, 61
        je demo_LBB0_62
        cmp ecx, 71
        je demo_LBB0_75
        cmp ecx, 72
        je demo_LBB0_63
        cmp ecx, 75
        je demo_LBB0_65
        cmp ecx, 77
        je demo_LBB0_73
        cmp ecx, 79
        je demo_LBB0_76
        cmp ecx, 80
        je demo_LBB0_68
        cmp ecx, 1
        je demo_LBB0_5
        xor r12d, r12d
        cmp al, 111
        jne demo_LBB0_25
demo_LBB0_62:
        call choose_model
        mov rdi, rax
        call open_model
        jmp demo_LBB0_77
demo_LBB0_63:
        movss xmm0, dword[angle_x]
        addss xmm0, dword[demo_LCPI0_3]
        jmp demo_LBB0_69
demo_LBB0_64:
        xor byte[single], 1
        jmp demo_LBB0_77
demo_LBB0_65:
        movss xmm0, dword[az]
        addss xmm0, dword[demo_LCPI0_3]
        jmp demo_LBB0_74
demo_LBB0_66:
        movss xmm0, dword[scale]
        ucomiss xmm0, dword[demo_LCPI0_11]
        push 1
        pop r12
        jbe demo_LBB0_78
        divss xmm0, dword[demo_LCPI0_12]
        jmp demo_LBB0_72
demo_LBB0_68:
        movss xmm0, dword[angle_x]
        addss xmm0, dword[demo_LCPI0_13]
demo_LBB0_69:
        movss dword[angle_x], xmm0
        jmp demo_LBB0_77
demo_LBB0_70:
        movss xmm0, dword[scale]
        movss xmm1, dword[demo_LCPI0_4]
        ucomiss xmm1, xmm0
        push 1
        pop r12
        jbe demo_LBB0_78
        mulss xmm0, dword[demo_LCPI0_12]
demo_LBB0_72:
        movss dword[scale], xmm0
        jmp demo_LBB0_78
demo_LBB0_73:
        movss xmm0, dword[az]
        addss xmm0, dword[demo_LCPI0_13]
demo_LBB0_74:
        movss dword[az], xmm0
        jmp demo_LBB0_77
demo_LBB0_75:
        and dword[step], 0
        jmp demo_LBB0_77
demo_LBB0_76:
        mov eax, dword[last]
        mov dword[step], eax
demo_LBB0_77:
        push 1
        pop r12
demo_LBB0_78:
        test r13b, 2
        jne demo_LBB0_80
        cmp dword[drag], 0
        je demo_LBB0_86
demo_LBB0_80:
        call block_pointer
        cmp eax, -1
        je demo_LBB0_83
        mov r15, rax
        shr r15, 32
        movzx r8d, ax
        mov r9d, eax
        shr r9d, 16
        bt r15d, 8
        jb demo_LBB0_94
demo_LBB0_82:
        test r15b, 1
        jne demo_LBB0_96
demo_LBB0_83:
        and dword[drag], 0
demo_LBB0_84:
        xor ecx, ecx
demo_LBB0_85:
        or r12d, ecx
demo_LBB0_86:
        test r13b, 8
        je demo_LBB0_25
        push 13
        pop rdi
        push 50
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        movss xmm0, dword[scale]
        test eax, eax
        jns demo_LBB0_90
        movss xmm1, dword[demo_LCPI0_4]
        ucomiss xmm1, xmm0
        jbe demo_LBB0_90
        mulss xmm0, dword[demo_LCPI0_12]
        jmp demo_LBB0_93
demo_LBB0_90:
        push 1
        pop r12
        test eax, eax
        jle demo_LBB0_25
        ucomiss xmm0, dword[demo_LCPI0_11]
        jbe demo_LBB0_25
        divss xmm0, dword[demo_LCPI0_12]
demo_LBB0_93:
        movss dword[scale], xmm0
        push 1
        pop r12
        jmp demo_LBB0_25
demo_LBB0_94:
        and dword[drag], 0
        cmp eax, 1900544
        jb demo_LBB0_101
        mov dword[drag], 1
        mov dword[old_x], r8d
        mov dword[old_y], r9d
        jmp demo_LBB0_84
demo_LBB0_96:
        xor ecx, ecx
        mov eax, dword[drag]
        cmp eax, 1
        je demo_LBB0_105
        cmp eax, 2
        jne demo_LBB0_85
        xor ecx, ecx
        mov eax, 0
        cmp r8d, 125
        jb demo_LBB0_115
        cmp r8d, 276
        jb demo_LBB0_114
        mov eax, dword[last]
        jmp demo_LBB0_115
demo_LBB0_101:
        lea eax, [r8 - 10]
        cmp eax, 50
        jae demo_LBB0_103
        mov qword[rbp - 56], r8
        mov dword[rbp - 44], r9d
        call choose_model
        mov rdi, rax
        call open_model
        mov r9d, dword[rbp - 44]
        mov r8, qword[rbp - 56]
        cmp dword[drag], 0
        push 1
        pop rcx
        jne demo_LBB0_82
        jmp demo_LBB0_85
demo_LBB0_103:
        lea eax, [r8 - 310]
        cmp eax, 129
        ja demo_LBB0_107
        xor byte[single], 1
        jmp demo_LBB0_117
demo_LBB0_105:
        mov eax, dword[old_x]
        mov esi, r8d
        xor esi, eax
        mov edx, dword[old_y]
        mov edi, r9d
        xor edi, edx
        or edi, esi
        je demo_LBB0_85
        mov ecx, r9d
        sub ecx, edx
        cvtsi2ss xmm0, ecx
        movss xmm1, dword[demo_LCPI0_14]
        mulss xmm0, xmm1
        divss xmm0, dword[demo_LCPI0_6]
        addss xmm0, dword[angle_x]
        movss dword[angle_x], xmm0
        mov ecx, r8d
        sub ecx, eax
        cvtsi2ss xmm0, ecx
        mulss xmm0, xmm1
        divss xmm0, dword[demo_LCPI0_5]
        addss xmm0, dword[az]
        movss dword[az], xmm0
        mov dword[old_x], r8d
        mov dword[old_y], r9d
        jmp demo_LBB0_117
demo_LBB0_107:
        lea eax, [r8 - 100]
        cmp eax, 15
        ja demo_LBB0_111
        mov eax, dword[step]
        push 1
        pop rcx
        test eax, eax
        je demo_LBB0_85
        dec eax
        jmp demo_LBB0_110
demo_LBB0_111:
        lea eax, [r8 - 284]
        cmp eax, 15
        ja demo_LBB0_118
        mov eax, dword[step]
        push 1
        pop rcx
        cmp eax, dword[last]
        jae demo_LBB0_85
        inc eax
demo_LBB0_110:
        mov dword[step], eax
        jmp demo_LBB0_85
demo_LBB0_114:
        add r8d, -124
        imul r8d, dword[last]
        add r8d, 76
        mov eax, r8d
        xor edx, edx
        mov esi, 152
        div esi
demo_LBB0_115:
        cmp dword[step], eax
        je demo_LBB0_85
        mov dword[step], eax
demo_LBB0_117:
        push 1
        pop rcx
        jmp demo_LBB0_85
demo_LBB0_118:
        lea eax, [r8 - 116]
        xor ecx, ecx
        cmp eax, 167
        ja demo_LBB0_85
        mov dword[drag], 2
        jmp demo_LBB0_82
panel:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        push 29
        pop rcx
        xor edi, edi
        xor esi, esi
        mov edx, 640
        mov r8d, 3355443
        call rect
        push 10
        pop rbx
        push 4
        pop rsi
        push 50
        pop rdx
        push 19
        pop rcx
        mov edi, ebx
        mov r8d, 15790320
        call rect
        lea rcx, [demo_L_str_2]
        push 21
        pop rdi
        mov esi, ebx
        xor edx, edx
        call label_text
        mov byte[rbp - 9], 0
        push 3
        pop rsi
        mov ecx, dword[step]
demo_LBB1_1:
        mov eax, ecx
        xor edx, edx
        div ebx
        or dl, 48
        mov edi, esi
        mov byte[rbp + rdi - 13], dl
        dec esi
        cmp ecx, 9
        mov ecx, eax
        ja demo_LBB1_1
        lea rcx, [rdi + rbp]
        add rcx, -13
        push 70
        pop rdi
        push 9
        pop rbx
        mov esi, ebx
        mov edx, 16777215
        call label_text
        push 100
        pop rdi
        push 4
        pop rsi
        push 19
        pop rcx
        mov edx, 200
        mov r8d, 8421504
        call rect
        push 101
        pop rdi
        push 5
        pop rsi
        push 17
        pop rcx
        mov edx, 198
        mov r8d, 16777215
        call rect
        lea rcx, [demo_L_str_3]
        push 106
        pop rdi
        mov esi, ebx
        xor edx, edx
        call label_text
        lea rcx, [demo_L_str_4]
        mov edi, 289
        mov esi, ebx
        xor edx, edx
        call label_text
        mov ecx, dword[last]
        test ecx, ecx
        je demo_LBB1_3
        imul eax, dword[step], 152
        xor edx, edx
        div ecx
        mov edi, eax
        add edi, 116
        push 16
        pop rdx
        jmp demo_LBB1_5
demo_LBB1_3:
        push 116
        pop rdi
        mov edx, 168
demo_LBB1_5:
        push 5
        pop rsi
        push 17
        pop rcx
        mov r8d, 8421504
        call rect
        push 6
        pop rsi
        push 16
        pop rcx
        mov edi, 310
        mov edx, ecx
        mov r8d, 8421504
        call rect
        push 7
        pop rsi
        push 14
        pop rcx
        mov edi, 311
        mov edx, ecx
        mov r8d, 16777215
        call rect
        cmp dword[single], 0
        je demo_LBB1_7
        push 10
        pop rsi
        push 8
        pop rcx
        mov edi, 314
        mov edx, ecx
        xor r8d, r8d
        call rect
demo_LBB1_7:
        lea rcx, [demo_L_str_5]
        push 10
        pop rsi
        mov edi, 332
        mov edx, 16777215
        call label_text
        mov rcx, qword[error]
        test rcx, rcx
        je demo_LBB1_8
        push 10
        pop rsi
        mov edi, 462
        mov edx, 16750984
        add rsp, 8
        pop rbx
        pop rbp
        jmp label_text
demo_LBB1_8:
        add rsp, 8
        pop rbx
        pop rbp
        ret
        align 4
demo_LCPI2_0:
        dd 0x3dcccccd
demo_LCPI2_2:
        dd 0x47c35000
demo_LCPI2_3:
        dd 0x41200000
demo_LCPI2_4:
        dd 0x3f000000
        align 16
demo_LCPI2_1:
        dd 0x80000000
        dd 0x80000000
        dd 0x80000000
        dd 0x80000000
open_model:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 88
        test rdi, rdi
        je demo_LBB2_74
        mov rbx, rdi
        cmp byte[rdi], 0
        je demo_LBB2_74
        lea r14, [source]
        mov edx, 131072
        mov rdi, rbx
        mov rsi, r14
        call load_bounded
        test rax, rax
        jle demo_LBB2_3
        mov qword[rbp - 128], rbx
        mov byte[rax + r14], 0
        mov qword[cursor], r14
        lea r14, [colors+12]
        xor ebx, ebx
        lea r15, [demo_L_str_8]
        push 61
        pop r12
        push 59
        pop r13
demo_LBB2_5:
        mov rdi, r15
        call literal
        test eax, eax
        je demo_LBB2_11
        cmp rbx, 32
        je demo_LBB2_72
        call ident
        mov dword[r14 - 4], eax
        mov rcx, qword[cursor]
        mov edx, eax
        sub rcx, rdx
        mov qword[r14 - 12], rcx
        test eax, eax
        je demo_LBB2_72
        mov edi, r12d
        call take
        test eax, eax
        je demo_LBB2_72
        mov rdi, r14
        call number
        test eax, eax
        je demo_LBB2_72
        mov edi, r13d
        call take
        add r14, 16
        inc rbx
        test eax, eax
        jne demo_LBB2_5
        jmp demo_LBB2_72
demo_LBB2_3:
        lea rax, [demo_L_str_6]
        jmp demo_LBB2_73
demo_LBB2_11:
        lea rdi, [demo_L_str_9]
        call literal
        test eax, eax
        je demo_LBB2_72
        push 61
        pop rdi
        call take
        test eax, eax
        je demo_LBB2_72
        push 91
        pop rdi
        call take
        test eax, eax
        je demo_LBB2_72
        mov eax, dword[active]
        push 1
        pop rcx
        sub rcx, rax
        mov eax, dword[nblocks]
        mov qword[rbp - 112], rax
        xorps xmm0, xmm0
        movss dword[rbp - 44], xmm0
        push 93
        pop r15
        mov qword[rbp - 104], rcx
        imul rax, rcx, 98304
        lea rcx, [scene]
        add rcx, rax
        mov qword[rbp - 120], rcx
        mov qword[rbp - 72], 0
        movss dword[rbp - 60], xmm0
        xor r14d, r14d
        mov dword[rbp - 64], 0
demo_LBB2_15:
        mov edi, r15d
        call take
        test eax, eax
        jne demo_LBB2_70
        mov dword[rbp - 84], r14d
        cmp qword[rbp - 72], 2048
        je demo_LBB2_72
        push 91
        pop rdi
        call take
        test eax, eax
        je demo_LBB2_72
        push 39
        pop rdi
        call take
        test eax, eax
        je demo_LBB2_72
        imul rax, qword[rbp - 72], 48
        add rax, qword[rbp - 120]
        mov qword[rbp - 56], rax
        mov r15, qword[cursor]
        lea rax, [r15 + 1]
        xor r14d, r14d
demo_LBB2_20:
        movzx ecx, byte[r15 + r14]
        test ecx, ecx
        je demo_LBB2_23
        cmp ecx, 39
        je demo_LBB2_23
        lea rcx, [rax + r14]
        mov qword[cursor], rcx
        inc r14
        jmp demo_LBB2_20
demo_LBB2_23:
        push 39
        pop rdi
        call take
        test eax, eax
        je demo_LBB2_72
        push 44
        pop rdi
        call take
        test eax, eax
        je demo_LBB2_72
        mov qword[rbp - 80], r15
        mov rax, qword[rbp - 56]
        and qword[rax], 0
        mov r13, qword[rbp - 112]
        lea r12, [blocks]
        mov qword[rbp - 96], 0
demo_LBB2_26:
        sub r13, 1
        jb demo_LBB2_27
        mov r15, qword[r12]
        mov rdi, r15
        call length
        cmp eax, r14d
        jne demo_LBB2_37
        mov rdi, qword[rbp - 80]
        mov rsi, r15
        mov edx, r14d
        call equal
        test eax, eax
        je demo_LBB2_37
        mov rax, qword[rbp - 56]
        mov qword[rax], r12
        mov qword[rbp - 96], r12
demo_LBB2_37:
        add r12, 32
        jmp demo_LBB2_26
demo_LBB2_27:
        cmp qword[rbp - 96], 0
        je demo_LBB2_72
        mov rax, qword[rbp - 56]
        lea r14, [rax + 8]
        mov rdi, r14
        call number
        test eax, eax
        je demo_LBB2_29
demo_LBB2_40:
        push 44
        pop rdi
        call take
        test eax, eax
        je demo_LBB2_72
        mov rax, qword[rbp - 56]
        lea r14, [rax + 12]
        mov rdi, r14
        call number
        test eax, eax
        je demo_LBB2_72
        mov eax, dword[r14]
        cmp eax, 9999
        ja demo_LBB2_72
        mov ecx, dword[rbp - 64]
        cmp eax, ecx
        cmova ecx, eax
        mov dword[rbp - 64], ecx
        xor r14d, r14d
demo_LBB2_44:
        cmp r14, 6
        je demo_LBB2_59
        push 44
        pop rdi
        call take
        test eax, eax
        je demo_LBB2_72
        push 45
        pop rdi
        call take
        mov r12d, eax
        test eax, eax
        jne demo_LBB2_48
        push 43
        pop rdi
        call take
demo_LBB2_48:
        mov rcx, qword[cursor]
        lea rdx, [rcx + 1]
        add rcx, 2
        xorps xmm0, xmm0
        xor eax, eax
        movss xmm2, dword[demo_LCPI2_3]
        movss xmm3, dword[demo_LCPI2_0]
demo_LBB2_49:
        movzx esi, byte[rdx - 1]
        lea edi, [rsi - 48]
        cmp dil, 9
        ja demo_LBB2_51
        mulss xmm0, xmm2
        mov qword[cursor], rdx
        add esi, -48
        cvtsi2ss xmm1, esi
        addss xmm0, xmm1
        inc eax
        inc rdx
        inc rcx
        jmp demo_LBB2_49
demo_LBB2_51:
        cmp esi, 46
        jne demo_LBB2_55
        mov qword[cursor], rdx
        movaps xmm1, xmm3
demo_LBB2_53:
        movzx edx, byte[rcx - 1]
        lea esi, [rdx - 48]
        cmp sil, 9
        ja demo_LBB2_55
        mov qword[cursor], rcx
        add edx, -48
        cvtsi2ss xmm2, edx
        mulss xmm2, xmm1
        addss xmm0, xmm2
        inc eax
        mulss xmm1, xmm3
        inc rcx
        jmp demo_LBB2_53
demo_LBB2_55:
        movaps xmm1, xmm0
        test r12d, r12d
        je demo_LBB2_57
        movaps xmm1, xmm0
        xorps xmm1, dqword[demo_LCPI2_1]
demo_LBB2_57:
        mov rcx, qword[rbp - 56]
        movss dword[rcx + 4*r14 + 20], xmm1
        test eax, eax
        je demo_LBB2_72
        inc r14
        movss xmm1, dword[demo_LCPI2_2]
        ucomiss xmm1, xmm0
        jae demo_LBB2_44
        jmp demo_LBB2_72
demo_LBB2_29:
        mov qword[rbp - 80], r14
        call ident
        mov r12d, eax
        mov r15, qword[cursor]
        mov eax, eax
        sub r15, rax
        lea r13, [colors+12]
        xor r14d, r14d
demo_LBB2_30:
        cmp rbx, r14
        je demo_LBB2_72
        cmp dword[r13 - 4], r12d
        jne demo_LBB2_33
        mov rsi, qword[r13 - 12]
        mov rdi, r15
        mov edx, r12d
        call equal
        test eax, eax
        jne demo_LBB2_38
demo_LBB2_33:
        inc r14
        add r13, 16
        jmp demo_LBB2_30
demo_LBB2_59:
        mov rax, qword[rbp - 56]
        lea r14, [rax + 16]
        and dword[rax + 16], 0
        push 44
        pop rdi
        call take
        test eax, eax
        je demo_LBB2_61
        mov rdi, r14
        call number
        test eax, eax
        je demo_LBB2_72
demo_LBB2_61:
        push 93
        pop rdi
        call take
        test eax, eax
        je demo_LBB2_72
        mov r14d, dword[r14]
        cmp r14d, 28
        ja demo_LBB2_72
        mov ecx, dword[rbp - 84]
        inc ecx
        cmp qword[rbp - 72], 0
        mov eax, 0
        cmove ecx, eax
        cmp r14d, ecx
        ja demo_LBB2_72
        test r14d, r14d
        jne demo_LBB2_68
        mov rax, qword[rbp - 56]
        movss xmm0, dword[rax + 28]
        movaps xmm1, xmm0
        minss xmm1, dword[rbp - 44]
        ucomiss xmm0, dword[rbp - 60]
        jbe demo_LBB2_66
        movss dword[rbp - 44], xmm1
        movss dword[rbp - 60], xmm0
        jmp demo_LBB2_68
demo_LBB2_38:
        cmp ebx, r14d
        je demo_LBB2_72
        mov eax, dword[r13]
        mov rcx, qword[rbp - 80]
        mov dword[rcx], eax
        jmp demo_LBB2_40
demo_LBB2_66:
        movss dword[rbp - 44], xmm1
demo_LBB2_68:
        push 93
        pop r15
        inc qword[rbp - 72]
        push 44
        pop rdi
        call take
        test eax, eax
        jne demo_LBB2_15
        push 93
        pop rdi
        call take
        test eax, eax
        jne demo_LBB2_71
        jmp demo_LBB2_72
demo_LBB2_70:
        cmp qword[rbp - 72], 0
        je demo_LBB2_72
demo_LBB2_71:
        push 59
        pop rdi
        call take
        test eax, eax
        je demo_LBB2_72
        mov rax, qword[rbp - 104]
        mov dword[active], eax
        mov rax, qword[rbp - 72]
        mov dword[count], eax
        mov eax, dword[rbp - 64]
        mov dword[last], eax
        mov dword[step], eax
        movss xmm2, dword[rbp - 60]
        subss xmm2, dword[rbp - 44]
        movss xmm0, dword[demo_LCPI2_4]
        mulss xmm2, xmm0
        movss dword[shift], xmm2
        divss xmm0, xmm2
        xorps xmm1, xmm1
        cmpltss xmm1, xmm2
        andps xmm0, xmm1
        movss xmm2, dword[demo_LCPI2_0]
        andnps xmm1, xmm2
        orps xmm1, xmm0
        movss dword[scale], xmm1
        mov dword[angle_x], 1124532224
        mov dword[az], -1036779520
        and qword[error], 0
        mov rbx, qword[rbp - 128]
        mov rdi, rbx
        call length
        mov eax, eax
demo_LBB2_76:
        mov rcx, rax
        sub rax, 1
        jb demo_LBB2_78
        cmp byte[rbx + rcx - 1], 47
        jne demo_LBB2_76
demo_LBB2_78:
        mov eax, ecx
        add rbx, rax
        mov rdi, rbx
        call length
        mov ecx, eax
        push 13
        pop rdi
        push 35
        pop rsi
        mov rdx, rbx
        xor r8d, r8d
        add rsp, 88
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp native_call
demo_LBB2_72:
        lea rax, [demo_L_str_7]
demo_LBB2_73:
        mov qword[error], rax
demo_LBB2_74:
        add rsp, 88
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
rect:
        push rbp
        mov rbp, rsp
        add ecx, esi
        add edx, edi
        mov eax, edi
        imul r9d, esi, 640
        add r9d, edi
        lea rdi, [frame]
        lea rdi, [rdi + 4*r9]
demo_LBB3_1:
        mov r9, rdi
        mov r10, rax
        cmp esi, ecx
        jae demo_LBB3_5
        jmp demo_LBB3_2
demo_LBB3_4:
        mov dword[r9], r8d
        inc r10
        add r9, 4
demo_LBB3_2:
        cmp r10, rdx
        jb demo_LBB3_4
        inc esi
        add rdi, 2560
        jmp demo_LBB3_1
demo_LBB3_5:
        pop rbp
        ret
label_text:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov rbx, rcx
        mov r14d, edx
        mov r15d, edi
        imul eax, esi, 640
        add eax, edi
        lea rcx, [frame]
        lea r12, [rcx + 4*rax]
demo_LBB4_1:
        cmp byte[rbx], 0
        je demo_LBB4_11
        cmp r15d, 633
        ja demo_LBB4_11
        add r15d, 6
        call glyphs
        movzx ecx, byte[rbx]
        lea rcx, [rcx + 8*rcx]
        add rcx, rax
        mov rax, r12
        xor edx, edx
demo_LBB4_4:
        cmp rdx, 9
        je demo_LBB4_12
        xor esi, esi
demo_LBB4_6:
        cmp rsi, 6
        je demo_LBB4_7
        movzx edi, byte[rcx + rdx]
        bt edi, esi
        jae demo_LBB4_10
        mov dword[rax + 4*rsi], r14d
demo_LBB4_10:
        inc rsi
        jmp demo_LBB4_6
demo_LBB4_7:
        inc rdx
        add rax, 2560
        jmp demo_LBB4_4
demo_LBB4_12:
        inc rbx
        add r12, 24
        jmp demo_LBB4_1
demo_LBB4_11:
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
length:
        push rbp
        mov rbp, rsp
        push -1
        pop rax
demo_LBB5_1:
        inc eax
        cmp byte[rdi + rax], 0
        jne demo_LBB5_1
        pop rbp
        ret
literal:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov r15, rdi
        call spaces
        mov rdi, r15
        call length
        mov r14d, eax
        mov rbx, qword[cursor]
        mov rdi, rbx
        mov rsi, r15
        mov edx, eax
        call equal
        test eax, eax
        je demo_LBB6_1
        mov eax, r14d
        add rbx, rax
        mov qword[cursor], rbx
        push 1
        pop rax
        jmp demo_LBB6_3
demo_LBB6_1:
        xor eax, eax
demo_LBB6_3:
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
ident:
        push rbp
        mov rbp, rsp
        call spaces
        mov rcx, qword[cursor]
        inc rcx
        xor eax, eax
demo_LBB7_1:
        mov dl, byte[rcx - 1]
        lea esi, [rdx - 48]
        cmp sil, 10
        jb demo_LBB7_4
        cmp dl, 95
        je demo_LBB7_4
        or dl, 32
        add dl, -97
        cmp dl, 25
        ja demo_LBB7_5
demo_LBB7_4:
        mov qword[cursor], rcx
        inc eax
        inc rcx
        jmp demo_LBB7_1
demo_LBB7_5:
        pop rbp
        ret
take:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov ebx, edi
        call spaces
        mov rcx, qword[cursor]
        xor eax, eax
        cmp byte[rcx], bl
        jne demo_LBB8_2
        inc rcx
        mov qword[cursor], rcx
        push 1
        pop rax
demo_LBB8_2:
        add rsp, 8
        pop rbx
        pop rbp
        ret
number:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
        call spaces
        mov rax, qword[cursor]
        push 10
        pop rcx
        cmp byte[rax], 48
        jne demo_LBB9_3
        mov dl, byte[rax + 1]
        and dl, -33
        cmp dl, 88
        jne demo_LBB9_3
        add rax, 2
        mov qword[cursor], rax
        push 16
        pop rcx
demo_LBB9_3:
        mov edx, ecx
        inc rax
        xor ecx, ecx
        xor esi, esi
demo_LBB9_4:
        movsx edi, byte[rax - 1]
        lea r8d, [rdi - 48]
        cmp r8d, 10
        jb demo_LBB9_7
        or edi, 32
        lea r8d, [rdi - 97]
        cmp r8d, 5
        ja demo_LBB9_11
        add edi, -87
        mov r8d, edi
demo_LBB9_7:
        cmp r8d, edx
        jae demo_LBB9_11
        mov rdi, rsi
        imul rdi, rdx
        mov esi, r8d
        add rsi, rdi
        mov rdi, rsi
        shr rdi, 32
        jne demo_LBB9_9
        mov qword[cursor], rax
        dec rcx
        inc rax
        jmp demo_LBB9_4
demo_LBB9_11:
        mov dword[rbx], esi
        xor eax, eax
        test rcx, rcx
        setne al
        jmp demo_LBB9_12
demo_LBB9_9:
        xor eax, eax
demo_LBB9_12:
        add rsp, 8
        pop rbx
        pop rbp
        ret
equal:
        push rbp
        mov rbp, rsp
        mov ecx, edx
        xor eax, eax
demo_LBB10_1:
        mov rdx, rax
        cmp rcx, rax
        je demo_LBB10_3
        mov r8b, byte[rdi + rdx]
        lea rax, [rdx + 1]
        cmp r8b, byte[rsi + rdx]
        je demo_LBB10_1
demo_LBB10_3:
        xor eax, eax
        cmp rdx, rcx
        setae al
        pop rbp
        ret
spaces:
        push rbp
        mov rbp, rsp
        mov rax, qword[cursor]
        mov ecx, 9217
demo_LBB11_1:
        mov dl, byte[rax]
        lea esi, [rdx - 1]
        cmp sil, 31
        ja demo_LBB11_4
        inc rax
        mov qword[cursor], rax
        jmp demo_LBB11_1
demo_LBB11_4:
        cmp dl, 47
        jne demo_LBB11_10
        cmp byte[rax + 1], 47
        jne demo_LBB11_10
        inc rax
        mov dl, 47
demo_LBB11_7:
        cmp dl, 13
        ja demo_LBB11_9
        movzx edx, dl
        bt ecx, edx
        jb demo_LBB11_3
demo_LBB11_9:
        mov qword[cursor], rax
        mov dl, byte[rax]
        inc rax
        jmp demo_LBB11_7
demo_LBB11_3:
        dec rax
        jmp demo_LBB11_1
demo_LBB11_10:
        pop rbp
        ret
compile:
        cmp dword[rdi + 28], 0
        je demo_LBB12_1
        ret
demo_LBB12_1:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov rbx, rdi
        push 1
        pop rdi
        call glGenLists
        mov dword[rbx + 28], eax
        mov edi, eax
        mov esi, 4864
        call glNewList
        push 4
        pop rdi
        call glBegin
        xor r15d, r15d
        xor r12d, r12d
demo_LBB12_2:
        mov eax, dword[rbx + 24]
        cmp r12, rax
        jae demo_LBB12_5
        mov r14d, r15d
        shl r14, 2
        mov rdi, qword[rbx + 16]
        add rdi, r14
        call glNormal3fv
        add r14, qword[rbx + 8]
        mov rdi, r14
        call glVertex3fv
        inc r12
        add r15, 3
        jmp demo_LBB12_2
demo_LBB12_5:
        call glEnd
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        jmp glEndList
demo_L_str:
        db 67,97,110,110,111,116,32,114,101,97,100,32,98,108,111,99,107,46,98,105,110,0
demo_L_str_1:
        db 47,75,79,76,73,66,82,73,79,83,47,51,68,47,66,76,79,67,75,83,47,66,76,79,67,75,46,66,73,78,0
demo_L_str_2:
        db 79,112,101,110,0
demo_L_str_3:
        db 60,0
demo_L_str_4:
        db 62,0
demo_L_str_5:
        db 83,104,111,119,32,97,99,116,105,118,101,32,108,101,118,101,108,0
        align 16
demo_L__const_light_pos:
        dd 0xc1f00000
        dd 0x42a00000
        dd 0xc2480000
        dd 0x3f800000
        align 16
demo_L__const_light_white:
        dd 0x3f800000
        dd 0x3f800000
        dd 0x3f800000
        dd 0x3f800000
        align 16
demo_L__const_light_gray:
        dd 0x3e99999a
        dd 0x3e99999a
        dd 0x3e99999a
        dd 0x3f800000
demo_L_str_6:
        db 67,97,110,110,111,116,32,114,101,97,100,32,109,111,100,101,108,0
demo_L_str_7:
        db 73,110,118,97,108,105,100,32,66,74,83,32,109,111,100,101,108,0
demo_L_str_8:
        db 99,111,110,115,116,0
demo_L_str_9:
        db 109,111,100,101,108,95,108,105,115,116,0
align 16
demo_initial:
demo_initial_end:
align 8
demo_constructors:
demo_constructors_end:
virtual at demo_bss
        align 8
error:
        rb 8
        align 4
angle_x:
        rb 4
        align 4
scale:
        rb 4
        align 4
drag:
        rb 4
        align 4
az:
        rb 4
        align 4
step:
        rb 4
        align 4
last:
        rb 4
        align 4
single:
        rb 4
        align 4
nblocks:
        rb 4
        align 16
blocks:
        rb 4096
        align 16
source:
        rb 131073
        align 8
cursor:
        rb 8
        align 16
colors:
        rb 512
        align 16
scene:
        rb 196608
        align 4
active:
        rb 4
        align 4
count:
        rb 4
        align 4
shift:
        rb 4
        align 4
old_x:
        rb 4
        align 4
old_y:
        rb 4
align 16
demo_rw:
        rb demo_initial_end - demo_initial
demo_end = $
end virtual
