; Generated native x86-64 assembly.
        align 16, 0x90
expf:
        push rbp
        mov rbp, rsp
        cvtss2sd xmm0, xmm0
        call exp
        cvtsd2ss xmm0, xmm0
        pop rbp
        ret
        align 16, 0x90
logf:
        push rbp
        mov rbp, rsp
        cvtss2sd xmm0, xmm0
        call marble_log
        cvtsd2ss xmm0, xmm0
        pop rbp
        ret
        align 8
marble_LCPI2_0:
        dq 0x3f50624dd2f1a9fc
        align 16, 0x90
pow:
        movsd xmm2, qword[marble_LCPI2_0]
        ucomisd xmm2, xmm0
        jbe marble_LBB2_2
        xorpd xmm0, xmm0
        ret
marble_LBB2_2:
        push rbp
        mov rbp, rsp
        sub rsp, 16
        movsd qword[rbp - 8], xmm1
        call marble_log
        mulsd xmm0, qword[rbp - 8]
        add rsp, 16
        pop rbp
        jmp exp
        align 16, 0x90
powf:
        push rbp
        mov rbp, rsp
        sub rsp, 16
        movss dword[rbp - 4], xmm1
        cvtss2sd xmm0, xmm0
        call marble_log
        cvtsd2ss xmm0, xmm0
        mulss xmm0, dword[rbp - 4]
        cvtss2sd xmm0, xmm0
        call exp
        cvtsd2ss xmm0, xmm0
        add rsp, 16
        pop rbp
        ret
        align 16, 0x90
marble_abs:
        push rbp
        mov rbp, rsp
        mov eax, edi
        neg eax
        cmovs eax, edi
        pop rbp
        ret
        align 16
marble_LCPI5_0:
        dq 0x8000000000000000
        dq 0x8000000000000000
        align 16, 0x90
marble_fabs:
        push rbp
        mov rbp, rsp
        movapd xmm1, dqword[marble_LCPI5_0]
        xorpd xmm1, xmm0
        maxsd xmm0, xmm1
        pop rbp
        ret
        align 16, 0x90
floor:
        push rbp
        mov rbp, rsp
        cvttpd2dq xmm0, xmm0
        cvtdq2pd xmm0, xmm0
        pop rbp
        ret
        align 8
marble_LCPI7_0:
        dq 0x3fe0000000000000
        align 16, 0x90
round:
        push rbp
        mov rbp, rsp
        addsd xmm0, qword[marble_LCPI7_0]
        cvttpd2dq xmm0, xmm0
        cvtdq2pd xmm0, xmm0
        pop rbp
        ret
        align 8
marble_LCPI8_0:
        dq 0x3fe0000000000000
        align 16, 0x90
roundf:
        push rbp
        mov rbp, rsp
        cvtss2sd xmm0, xmm0
        addsd xmm0, qword[marble_LCPI8_0]
        cvttpd2dq xmm0, xmm0
        cvtdq2ps xmm0, xmm0
        pop rbp
        ret
        align 16, 0x90
strchr:
        movzx ecx, byte[rdi]
        test cl, cl
        je marble_LBB9_1
        push rbp
        mov rbp, rsp
        mov rax, rdi
        movsx edx, sil
        align 16, 0x90
marble_LBB9_4:
        movsx ecx, cl
        cmp edx, ecx
        je marble_LBB9_7
        movzx ecx, byte[rax + 1]
        inc rax
        test cl, cl
        jne marble_LBB9_4
        xor eax, eax
marble_LBB9_7:
        pop rbp
        ret
marble_LBB9_1:
        xor eax, eax
        ret
        align 16, 0x90
strlen:
        push rbp
        mov rbp, rsp
        cmp byte[rdi], 0
        je marble_LBB10_4
        xor eax, eax
        align 16, 0x90
marble_LBB10_2:
        cmp byte[rdi + rax + 1], 0
        lea rax, [rax + 1]
        jne marble_LBB10_2
        pop rbp
        ret
marble_LBB10_4:
        xor eax, eax
        pop rbp
        ret
        align 16, 0x90
rs_vec3_sub:
        push rbp
        mov rbp, rsp
        subss xmm1, xmm3
        subps xmm0, xmm2
        pop rbp
        ret
        align 16, 0x90
rs_vec3:
        push rbp
        mov rbp, rsp
        unpcklps xmm0, xmm1
        movaps xmm1, xmm2
        pop rbp
        ret
        align 16, 0x90
rs_vec3_add:
        push rbp
        mov rbp, rsp
        addss xmm1, xmm3
        addps xmm0, xmm2
        pop rbp
        ret
        align 16, 0x90
rs_vec3_mult:
        push rbp
        mov rbp, rsp
        movaps xmm3, xmm0
        mulss xmm3, xmm2
        shufps xmm0, xmm0, 85
        mulss xmm0, xmm2
        unpcklps xmm3, xmm0
        mulss xmm1, xmm2
        movaps xmm0, xmm3
        pop rbp
        ret
        align 16, 0x90
rs_vec4_sub:
        push rbp
        mov rbp, rsp
        subps xmm0, xmm2
        shufps xmm1, xmm1, 0
        subps xmm1, xmm3
        pop rbp
        ret
        align 16, 0x90
rs_vec4:
        push rbp
        mov rbp, rsp
        unpcklps xmm0, xmm1
        unpcklps xmm2, xmm3
        movaps xmm1, xmm2
        pop rbp
        ret
        align 16, 0x90
rs_vec4_length_sqr:
        push rbp
        mov rbp, rsp
        mulps xmm0, xmm0
        mulps xmm1, xmm1
        movaps xmm2, xmm0
        shufps xmm2, xmm0, 85
        addss xmm0, xmm2
        addss xmm0, xmm1
        shufps xmm1, xmm1, 85
        addss xmm0, xmm1
        pop rbp
        ret
        align 16, 0x90
rs_vec3_length_sqr:
        push rbp
        mov rbp, rsp
        mulps xmm0, xmm0
        movaps xmm2, xmm0
        shufps xmm2, xmm0, 85
        addss xmm0, xmm2
        mulss xmm1, xmm1
        addss xmm0, xmm1
        pop rbp
        ret
        align 16, 0x90
rs_vec4_length:
        push rbp
        mov rbp, rsp
        mulps xmm0, xmm0
        mulps xmm1, xmm1
        movaps xmm2, xmm0
        shufps xmm2, xmm0, 85
        addss xmm0, xmm2
        addss xmm0, xmm1
        shufps xmm1, xmm1, 85
        addss xmm0, xmm1
        pop rbp
        jmp sqrtf
        align 16, 0x90
rs_vec3_length:
        push rbp
        mov rbp, rsp
        mulps xmm0, xmm0
        movaps xmm2, xmm0
        shufps xmm2, xmm0, 85
        addss xmm0, xmm2
        mulss xmm1, xmm1
        addss xmm0, xmm1
        pop rbp
        jmp sqrtf
        align 8
marble_LCPI21_0:
        dq 0x3ee4f8b588e368f1
        align 16, 0x90
rs_vec3_normalize:
        push rbp
        mov rbp, rsp
        sub rsp, 48
        movaps xmm2, xmm0
        shufps xmm2, xmm0, 85
        movaps dqword[rbp - 48], xmm0
        mulss xmm0, xmm0
        movaps dqword[rbp - 32], xmm2
        mulss xmm2, xmm2
        addss xmm2, xmm0
        movss dword[rbp - 4], xmm1
        movaps xmm0, xmm1
        mulss xmm0, xmm1
        addss xmm0, xmm2
        call sqrtf
        xorps xmm1, xmm1
        cvtss2sd xmm1, xmm0
        ucomisd xmm1, qword[marble_LCPI21_0]
        jbe marble_LBB21_1
        movaps xmm2, dqword[rbp - 48]
        divss xmm2, xmm0
        movaps xmm1, dqword[rbp - 32]
        divss xmm1, xmm0
        unpcklps xmm2, xmm1
        movss xmm1, dword[rbp - 4]
        divss xmm1, xmm0
        jmp marble_LBB21_3
marble_LBB21_1:
        xorps xmm1, xmm1
        xorps xmm2, xmm2
marble_LBB21_3:
        movaps xmm0, xmm2
        add rsp, 48
        pop rbp
        ret
        align 16, 0x90
rs_vec4_dot:
        push rbp
        mov rbp, rsp
        mulps xmm0, xmm2
        mulps xmm1, xmm3
        movaps xmm2, xmm0
        shufps xmm2, xmm0, 85
        addss xmm0, xmm2
        addss xmm0, xmm1
        shufps xmm1, xmm1, 85
        addss xmm0, xmm1
        pop rbp
        ret
        align 16, 0x90
rs_vec3_dot:
        push rbp
        mov rbp, rsp
        mulps xmm0, xmm2
        movaps xmm2, xmm0
        shufps xmm2, xmm0, 85
        addss xmm0, xmm2
        mulss xmm1, xmm3
        addss xmm0, xmm1
        pop rbp
        ret
        align 16, 0x90
rs_vec3_cross:
        push rbp
        mov rbp, rsp
        movaps xmm5, xmm0
        shufps xmm5, xmm0, 85
        movaps xmm4, xmm5
        mulss xmm4, xmm3
        movaps xmm6, xmm1
        mulss xmm1, xmm2
        mulss xmm5, xmm2
        shufps xmm2, xmm2, 85
        mulss xmm6, xmm2
        subss xmm4, xmm6
        mulss xmm3, xmm0
        subss xmm1, xmm3
        unpcklps xmm4, xmm1
        mulss xmm2, xmm0
        subss xmm2, xmm5
        movaps xmm0, xmm4
        movaps xmm1, xmm2
        pop rbp
        ret
        align 16, 0x90
rs_vec4_angle:
        push rbp
        mov rbp, rsp
        sub rsp, 96
        movaps dqword[rbp - 32], xmm3
        movaps dqword[rbp - 80], xmm2
        movaps xmm6, xmm0
        mulss xmm6, xmm2
        movaps xmm5, xmm0
        shufps xmm5, xmm0, 85
        shufps xmm2, xmm2, 85
        movaps dqword[rbp - 64], xmm2
        movaps xmm4, xmm5
        mulss xmm4, xmm2
        addss xmm4, xmm6
        movaps xmm2, xmm1
        mulss xmm2, xmm3
        addss xmm2, xmm4
        movaps xmm4, xmm1
        shufps xmm4, xmm1, 85
        movaps xmm6, xmm3
        shufps xmm6, xmm3, 85
        movaps dqword[rbp - 48], xmm6
        movaps xmm3, xmm4
        mulss xmm3, xmm6
        addss xmm3, xmm2
        movaps dqword[rbp - 96], xmm3
        mulss xmm0, xmm0
        mulss xmm5, xmm5
        addss xmm0, xmm5
        mulss xmm1, xmm1
        addss xmm0, xmm1
        mulss xmm4, xmm4
        addss xmm0, xmm4
        call sqrtf
        movss dword[rbp - 4], xmm0
        movaps xmm1, dqword[rbp - 80]
        mulss xmm1, xmm1
        movaps xmm0, dqword[rbp - 64]
        mulss xmm0, xmm0
        addss xmm0, xmm1
        movaps xmm1, xmm0
        movaps xmm0, dqword[rbp - 32]
        mulss xmm0, xmm0
        addss xmm0, xmm1
        movaps xmm1, dqword[rbp - 48]
        mulss xmm1, xmm1
        addss xmm1, xmm0
        movaps xmm0, xmm1
        call sqrtf
        mulss xmm0, dword[rbp - 4]
        movaps xmm1, dqword[rbp - 96]
        divss xmm1, xmm0
        movaps xmm0, xmm1
        add rsp, 96
        pop rbp
        ret
        align 16, 0x90
rs_vec3_cos_angle:
        push rbp
        mov rbp, rsp
        sub rsp, 48
        movss dword[rbp - 8], xmm3
        movaps dqword[rbp - 48], xmm2
        movaps xmm6, xmm0
        mulss xmm6, xmm2
        movaps xmm5, xmm0
        shufps xmm5, xmm0, 85
        shufps xmm2, xmm2, 85
        movaps dqword[rbp - 32], xmm2
        movaps xmm4, xmm5
        mulss xmm4, xmm2
        addss xmm4, xmm6
        movaps xmm2, xmm1
        mulss xmm2, xmm3
        addss xmm2, xmm4
        movss dword[rbp - 12], xmm2
        mulss xmm0, xmm0
        mulss xmm5, xmm5
        addss xmm0, xmm5
        mulss xmm1, xmm1
        addss xmm0, xmm1
        call sqrtf
        movss dword[rbp - 4], xmm0
        movaps xmm1, dqword[rbp - 48]
        mulss xmm1, xmm1
        movaps xmm0, dqword[rbp - 32]
        mulss xmm0, xmm0
        addss xmm0, xmm1
        movaps xmm1, xmm0
        movss xmm0, dword[rbp - 8]
        mulss xmm0, xmm0
        addss xmm0, xmm1
        call sqrtf
        mulss xmm0, dword[rbp - 4]
        movss xmm1, dword[rbp - 12]
        divss xmm1, xmm0
        movaps xmm0, xmm1
        add rsp, 48
        pop rbp
        ret
        align 16, 0x90
rs_vec3_distance_sqr:
        push rbp
        mov rbp, rsp
        subps xmm0, xmm2
        subss xmm1, xmm3
        mulps xmm0, xmm0
        movaps xmm2, xmm0
        shufps xmm2, xmm0, 85
        addss xmm0, xmm2
        mulss xmm1, xmm1
        addss xmm0, xmm1
        pop rbp
        ret
        align 16, 0x90
rs_clamp:
        push rbp
        mov rbp, rsp
        minss xmm2, xmm0
        cmpltss xmm0, xmm1
        movaps xmm3, xmm0
        andnps xmm3, xmm2
        andps xmm0, xmm1
        orps xmm0, xmm3
        pop rbp
        ret
        align 16, 0x90
rs_clamp_i:
        push rbp
        mov rbp, rsp
        mov eax, edx
        cmp edi, edx
        cmovl eax, edi
        cmp edi, esi
        cmovl eax, esi
        pop rbp
        ret
        align 16
marble_LCPI30_0:
        dd 0x80000000
        dd 0x80000000
        dd 0x80000000
        dd 0x80000000
        align 8
marble_LCPI30_1:
        dq 0x3ff0000000000000
        align 16, 0x90
rs_exp_interpolate:
        push rbp
        mov rbp, rsp
        sub rsp, 16
        cvtss2sd xmm3, xmm0
        movsd qword[rbp - 16], xmm3
        subss xmm1, xmm0
        xorps xmm0, xmm0
        cvtss2sd xmm0, xmm1
        movsd qword[rbp - 8], xmm0
        xorps xmm2, dqword[marble_LCPI30_0]
        xorps xmm0, xmm0
        cvtss2sd xmm0, xmm2
        call exp
        movsd xmm1, qword[marble_LCPI30_1]
        subsd xmm1, xmm0
        mulsd xmm1, qword[rbp - 8]
        addsd xmm1, qword[rbp - 16]
        xorps xmm0, xmm0
        cvtsd2ss xmm0, xmm1
        add rsp, 16
        pop rbp
        ret
        align 16, 0x90
rs_max:
        push rbp
        mov rbp, rsp
        maxss xmm0, xmm1
        pop rbp
        ret
        align 16, 0x90
rs_min:
        push rbp
        mov rbp, rsp
        minss xmm0, xmm1
        pop rbp
        ret
        align 4
marble_LCPI33_0:
        dd 0xbf800000
        dd 0x3f800000
        align 16, 0x90
rs_sign:
        push rbp
        mov rbp, rsp
        xorps xmm1, xmm1
        xor eax, eax
        ucomiss xmm0, xmm1
        setae al
        lea rcx, [marble_LCPI33_0]
        movss xmm0, dword[rcx + 4*rax]
        pop rbp
        ret
        align 16
marble_LCPI34_0:
        dq 0x8000000000000000
        dq 0x8000000000000000
        align 8
marble_LCPI34_1:
        dq 0x3f50624dd2f1a9fc
marble_LCPI34_2:
        dd 0xbf800000
        dd 0x3f800000
        align 16, 0x90
rs_pow:
        movaps xmm4, xmm0
        cvtss2sd xmm0, xmm0
        xorps xmm2, xmm2
        ucomiss xmm4, xmm2
        ja marble_LBB34_2
        xorps xmm0, dqword[marble_LCPI34_0]
marble_LBB34_2:
        push rbp
        mov rbp, rsp
        sub rsp, 16
        xorps xmm2, xmm2
        movsd xmm3, qword[marble_LCPI34_1]
        ucomisd xmm3, xmm0
        ja marble_LBB34_4
        cvtss2sd xmm1, xmm1
        movsd qword[rbp - 16], xmm1
        movss dword[rbp - 4], xmm4
        call marble_log
        mulsd xmm0, qword[rbp - 16]
        call exp
        movss xmm4, dword[rbp - 4]
        movapd xmm2, xmm0
marble_LBB34_4:
        xorpd xmm0, xmm0
        xor eax, eax
        ucomiss xmm4, xmm0
        setae al
        lea rcx, [marble_LCPI34_2]
        movss xmm0, dword[rcx + 4*rax]
        cvtss2sd xmm0, xmm0
        mulsd xmm0, xmm2
        cvtsd2ss xmm0, xmm0
        add rsp, 16
        pop rbp
        ret
        align 8
marble_LCPI35_0:
        dq 0x401921fb54442d18
marble_LCPI35_1:
        dq 0xc01921fb54442d18
        align 16, 0x90
rs_clamp_angle:
        push rbp
        mov rbp, rsp
        cvtss2sd xmm1, xmm0
        ucomisd xmm1, qword[marble_LCPI35_0]
        jbe marble_LBB35_2
        addsd xmm1, qword[marble_LCPI35_1]
        jmp marble_LBB35_4
marble_LBB35_2:
        movsd xmm2, qword[marble_LCPI35_1]
        ucomisd xmm2, xmm1
        jbe marble_LBB35_5
        addsd xmm1, qword[marble_LCPI35_0]
marble_LBB35_4:
        xorps xmm0, xmm0
        cvtsd2ss xmm0, xmm1
marble_LBB35_5:
        pop rbp
        ret
        align 8
marble_LCPI36_0:
        dq 0x3ff0000000000000
        align 16, 0x90
rs_linear_interpolate:
        push rbp
        mov rbp, rsp
        cvtss2sd xmm0, xmm0
        cvtss2sd xmm3, xmm2
        movsd xmm4, qword[marble_LCPI36_0]
        subsd xmm4, xmm3
        mulsd xmm4, xmm0
        mulss xmm1, xmm2
        xorps xmm0, xmm0
        cvtss2sd xmm0, xmm1
        addsd xmm0, xmm4
        cvtsd2ss xmm0, xmm0
        pop rbp
        ret
        align 16, 0x90
rs_fract:
        push rbp
        mov rbp, rsp
        cvttps2dq xmm1, xmm0
        cvtdq2ps xmm1, xmm1
        subss xmm0, xmm1
        pop rbp
        ret
        align 8
marble_LCPI38_0:
        dq 0x3fe0000000000000
marble_LCPI38_1:
        dq 0x3fb999999999999a
        align 16, 0x90
rs_perlin_configure:
        push rbp
        mov rbp, rsp
        movss dword[rs_perlin_conf], xmm0
        mov dword[rs_perlin_conf+4], edi
        movss dword[rs_perlin_conf+8], xmm1
        cvtss2sd xmm0, xmm0
        addsd xmm0, qword[marble_LCPI38_0]
        movss dword[rs_perlin_conf+12], xmm2
        cvttpd2dq xmm0, xmm0
        cvtdq2ps xmm0, xmm0
        cvtss2sd xmm0, xmm0
        addsd xmm0, qword[marble_LCPI38_1]
        mov dword[rs_perlin_conf+20], esi
        cvttsd2si eax, xmm0
        mov dword[rs_perlin_conf+16], eax
        pop rbp
        ret
        align 8
marble_LCPI39_0:
        dq 0xbe10000000000000
marble_LCPI39_1:
        dq 0x3ff0000000000000
        align 16, 0x90
rs_noise:
        push rbp
        mov rbp, rsp
        imul eax, esi, 285
        add eax, edi
        mov ecx, eax
        shl ecx, 13
        xor ecx, eax
        mov eax, ecx
        imul eax, ecx
        imul eax, eax, 15731
        add eax, 789221
        imul eax, ecx
        add eax, 1376312589
        and eax, 2147483647
        cvtsi2ss xmm0, eax
        cvtss2sd xmm0, xmm0
        mulsd xmm0, qword[marble_LCPI39_0]
        addsd xmm0, qword[marble_LCPI39_1]
        cvtsd2ss xmm0, xmm0
        pop rbp
        ret
        align 8
marble_LCPI40_0:
        dq 0xbe10000000000000
marble_LCPI40_1:
        dq 0x3ff0000000000000
        align 16, 0x90
rs_noise_for_perlin:
        push rbp
        mov rbp, rsp
        mov eax, edi
        mov edi, dword[rs_perlin_conf+16]
        cdq
        idiv edi
        mov ecx, edx
        mov eax, esi
        cdq
        idiv edi
        imul eax, edx, 285
        add eax, ecx
        mov ecx, eax
        shl ecx, 13
        xor ecx, eax
        mov eax, ecx
        imul eax, ecx
        imul eax, eax, 15731
        add eax, 789221
        imul eax, ecx
        add eax, 1376312589
        and eax, 2147483647
        cvtsi2ss xmm0, eax
        cvtss2sd xmm0, xmm0
        mulsd xmm0, qword[marble_LCPI40_0]
        addsd xmm0, qword[marble_LCPI40_1]
        cvtsd2ss xmm0, xmm0
        pop rbp
        ret
        align 4
marble_LCPI41_0:
        dd 0x3f800000
        align 8
marble_LCPI41_1:
        dq 0x4008000000000000
        align 16, 0x90
rs_interpolate:
        push rbp
        mov rbp, rsp
        movss xmm3, dword[marble_LCPI41_0]
        subss xmm3, xmm2
        movaps xmm4, xmm3
        mulss xmm4, xmm3
        cvtss2sd xmm5, xmm4
        movsd xmm6, qword[marble_LCPI41_1]
        mulsd xmm5, xmm6
        mulss xmm4, xmm3
        xorps xmm3, xmm3
        cvtss2sd xmm3, xmm4
        addsd xmm3, xmm3
        subsd xmm5, xmm3
        xorps xmm3, xmm3
        cvtsd2ss xmm3, xmm5
        movaps xmm4, xmm2
        mulss xmm4, xmm2
        xorps xmm5, xmm5
        cvtss2sd xmm5, xmm4
        mulsd xmm5, xmm6
        mulss xmm4, xmm2
        xorps xmm2, xmm2
        cvtss2sd xmm2, xmm4
        addsd xmm2, xmm2
        subsd xmm5, xmm2
        xorps xmm2, xmm2
        cvtsd2ss xmm2, xmm5
        mulss xmm0, xmm3
        mulss xmm2, xmm1
        addss xmm0, xmm2
        pop rbp
        ret
        align 8
marble_LCPI42_0:
        dq 0x3e10000000000000
marble_LCPI42_1:
        dq 0x3ff0000000000000
marble_LCPI42_2:
        dq 0x3fb0000000000000
marble_LCPI42_3:
        dq 0x3fc0000000000000
marble_LCPI42_4:
        dq 0x3fd0000000000000
marble_LCPI42_6:
        dq 0x4008000000000000
        align 4
marble_LCPI42_5:
        dd 0x3f800000
        align 16, 0x90
rs_perlin_noise:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        sub rsp, 80
        cvttss2si r8d, xmm0
        cvttss2si ecx, xmm1
        cvttps2dq xmm2, xmm0
        cvtdq2ps xmm2, xmm2
        subss xmm0, xmm2
        movaps dqword[rbp - 80], xmm0
        cvttps2dq xmm0, xmm1
        movaps xmm2, xmm1
        cvtdq2ps xmm0, xmm0
        lea eax, [r8 - 1]
        lea edi, [rcx - 1]
        mov r10d, dword[rs_perlin_conf+16]
        cdq
        idiv r10d
        mov esi, edx
        mov eax, edi
        cdq
        idiv r10d
        imul r11d, edx, 285
        lea eax, [r11 + rsi]
        mov edx, eax
        shl edx, 13
        xor edx, eax
        mov eax, edx
        imul eax, edx
        imul eax, eax, 15731
        add eax, 789221
        imul eax, edx
        add eax, 1376312589
        and eax, 2147483647
        xorps xmm1, xmm1
        cvtsi2ss xmm1, eax
        subss xmm2, xmm0
        movaps dqword[rbp - 96], xmm2
        cvtss2sd xmm1, xmm1
        movsd xmm10, qword[marble_LCPI42_0]
        mulsd xmm1, xmm10
        lea eax, [r8 + 1]
        cdq
        idiv r10d
        mov edi, edx
        lea eax, [r11 + rdi]
        mov edx, eax
        shl edx, 13
        xor edx, eax
        mov eax, edx
        imul eax, edx
        imul eax, eax, 15731
        add eax, 789221
        imul eax, edx
        add eax, 1376312589
        and eax, 2147483647
        xorps xmm2, xmm2
        cvtsi2ss xmm2, eax
        movsd xmm7, qword[marble_LCPI42_1]
        movapd xmm0, xmm7
        cvtss2sd xmm2, xmm2
        subsd xmm0, xmm1
        mulsd xmm2, xmm10
        movapd xmm12, xmm7
        subsd xmm12, xmm2
        lea eax, [rcx + 1]
        cdq
        idiv r10d
        imul ebx, edx, 285
        lea eax, [rbx + rsi]
        mov edx, eax
        shl edx, 13
        xor edx, eax
        mov eax, edx
        imul eax, edx
        imul eax, eax, 15731
        add eax, 789221
        imul eax, edx
        add eax, 1376312589
        and eax, 2147483647
        xorps xmm1, xmm1
        cvtsi2ss xmm1, eax
        xorps xmm2, xmm2
        cvtss2sd xmm2, xmm1
        lea eax, [rbx + rdi]
        mov edx, eax
        shl edx, 13
        xor edx, eax
        mov eax, edx
        imul eax, edx
        imul eax, eax, 15731
        add eax, 789221
        imul eax, edx
        add eax, 1376312589
        and eax, 2147483647
        cvtsi2ss xmm3, eax
        mulsd xmm2, xmm10
        movapd xmm1, xmm7
        cvtss2sd xmm3, xmm3
        subsd xmm1, xmm2
        movsd qword[rbp - 64], xmm1
        mov eax, ecx
        cdq
        idiv r10d
        imul r14d, edx, 285
        lea eax, [r14 + rsi]
        mov edx, eax
        shl edx, 13
        xor edx, eax
        mov eax, edx
        imul eax, edx
        imul eax, eax, 15731
        add eax, 789221
        imul eax, edx
        add eax, 1376312589
        and eax, 2147483647
        cvtsi2ss xmm4, eax
        mulsd xmm3, xmm10
        movapd xmm1, xmm7
        cvtss2sd xmm4, xmm4
        subsd xmm1, xmm3
        movsd qword[rbp - 56], xmm1
        mulsd xmm4, xmm10
        lea eax, [r14 + rdi]
        mov edx, eax
        shl edx, 13
        xor edx, eax
        mov eax, edx
        imul eax, edx
        imul eax, eax, 15731
        add eax, 789221
        imul eax, edx
        add eax, 1376312589
        and eax, 2147483647
        xorps xmm3, xmm3
        cvtsi2ss xmm3, eax
        movapd xmm8, xmm7
        subsd xmm8, xmm4
        cvtss2sd xmm3, xmm3
        mulsd xmm3, xmm10
        movapd xmm1, xmm7
        mov eax, r8d
        cdq
        idiv r10d
        mov r9d, edx
        lea eax, [r9 + r11]
        mov edx, eax
        shl edx, 13
        xor edx, eax
        mov eax, edx
        imul eax, edx
        imul eax, eax, 15731
        add eax, 789221
        imul eax, edx
        add eax, 1376312589
        and eax, 2147483647
        xorps xmm4, xmm4
        cvtsi2ss xmm4, eax
        subsd xmm1, xmm3
        movsd qword[rbp - 48], xmm1
        xorps xmm3, xmm3
        cvtss2sd xmm3, xmm4
        mulsd xmm3, xmm10
        movapd xmm9, xmm7
        subsd xmm9, xmm3
        lea eax, [r9 + rbx]
        mov edx, eax
        shl edx, 13
        xor edx, eax
        mov eax, edx
        imul eax, edx
        imul eax, eax, 15731
        add eax, 789221
        imul eax, edx
        add eax, 1376312589
        and eax, 2147483647
        xorps xmm3, xmm3
        cvtsi2ss xmm3, eax
        xorps xmm4, xmm4
        cvtss2sd xmm4, xmm3
        lea eax, [r14 + r9]
        mov edx, eax
        shl edx, 13
        xor edx, eax
        mov eax, edx
        imul eax, edx
        imul eax, eax, 15731
        add eax, 789221
        imul eax, edx
        add eax, 1376312589
        and eax, 2147483647
        xorps xmm3, xmm3
        cvtsi2ss xmm3, eax
        mulsd xmm4, xmm10
        movapd xmm6, xmm7
        cvtss2sd xmm3, xmm3
        subsd xmm6, xmm4
        add r8d, 2
        mov eax, r8d
        cdq
        idiv r10d
        mov r8d, edx
        add r11d, edx
        mov eax, r11d
        shl eax, 13
        xor eax, r11d
        mov edx, eax
        imul edx, eax
        imul edx, edx, 15731
        add edx, 789221
        imul edx, eax
        add edx, 1376312589
        and edx, 2147483647
        xorps xmm4, xmm4
        cvtsi2ss xmm4, edx
        mulsd xmm3, xmm10
        movapd xmm1, xmm7
        cvtss2sd xmm4, xmm4
        subsd xmm1, xmm3
        movsd qword[rbp - 40], xmm1
        mulsd xmm4, xmm10
        add ebx, r8d
        mov eax, ebx
        shl eax, 13
        xor eax, ebx
        mov edx, eax
        imul edx, eax
        imul edx, edx, 15731
        add edx, 789221
        imul edx, eax
        add edx, 1376312589
        and edx, 2147483647
        xorps xmm3, xmm3
        cvtsi2ss xmm3, edx
        movapd xmm14, xmm7
        subsd xmm14, xmm4
        cvtss2sd xmm3, xmm3
        mulsd xmm3, xmm10
        movapd xmm13, xmm7
        add r14d, r8d
        mov eax, r14d
        shl eax, 13
        xor eax, r14d
        mov edx, eax
        imul edx, eax
        imul edx, edx, 15731
        add edx, 789221
        imul edx, eax
        add edx, 1376312589
        and edx, 2147483647
        xorps xmm4, xmm4
        cvtsi2ss xmm4, edx
        subsd xmm13, xmm3
        xorps xmm3, xmm3
        cvtss2sd xmm3, xmm4
        mulsd xmm3, xmm10
        add ecx, 2
        mov eax, ecx
        cdq
        idiv r10d
        imul eax, edx, 285
        add esi, eax
        mov ecx, esi
        shl ecx, 13
        xor ecx, esi
        mov edx, ecx
        imul edx, ecx
        imul edx, edx, 15731
        add edx, 789221
        imul edx, ecx
        add edx, 1376312589
        and edx, 2147483647
        xorps xmm4, xmm4
        cvtsi2ss xmm4, edx
        movapd xmm5, xmm7
        subsd xmm5, xmm3
        xorps xmm3, xmm3
        cvtss2sd xmm3, xmm4
        mulsd xmm3, xmm10
        add edi, eax
        mov ecx, edi
        shl ecx, 13
        xor ecx, edi
        mov edx, ecx
        imul edx, ecx
        imul edx, edx, 15731
        add edx, 789221
        imul edx, ecx
        add edx, 1376312589
        and edx, 2147483647
        movapd xmm1, xmm7
        xorps xmm4, xmm4
        cvtsi2ss xmm4, edx
        subsd xmm1, xmm3
        movsd qword[rbp - 24], xmm1
        xorps xmm3, xmm3
        cvtss2sd xmm3, xmm4
        mulsd xmm3, xmm10
        movapd xmm1, xmm7
        subsd xmm1, xmm3
        movsd qword[rbp - 32], xmm1
        add r9d, eax
        mov ecx, r9d
        shl ecx, 13
        xor ecx, r9d
        mov edx, ecx
        imul edx, ecx
        imul edx, edx, 15731
        add edx, 789221
        imul edx, ecx
        add edx, 1376312589
        and edx, 2147483647
        xorps xmm3, xmm3
        cvtsi2ss xmm3, edx
        xorps xmm4, xmm4
        cvtss2sd xmm4, xmm3
        add eax, r8d
        mov ecx, eax
        shl ecx, 13
        xor ecx, eax
        mov eax, ecx
        imul eax, ecx
        imul eax, eax, 15731
        add eax, 789221
        imul eax, ecx
        add eax, 1376312589
        and eax, 2147483647
        xorps xmm3, xmm3
        cvtsi2ss xmm3, eax
        mulsd xmm4, xmm10
        xorps xmm1, xmm1
        cvtss2sd xmm1, xmm3
        movapd xmm11, xmm7
        subsd xmm11, xmm4
        mulsd xmm1, xmm10
        cvtsd2ss xmm0, xmm0
        cvtsd2ss xmm2, xmm12
        movsd xmm3, qword[rbp - 64]
        cvtsd2ss xmm3, xmm3
        movsd xmm4, qword[rbp - 56]
        cvtsd2ss xmm10, xmm4
        cvtsd2ss xmm8, xmm8
        movsd xmm4, qword[rbp - 48]
        cvtsd2ss xmm15, xmm4
        xorps xmm4, xmm4
        cvtsd2ss xmm4, xmm9
        cvtsd2ss xmm6, xmm6
        cvtsd2ss xmm9, xmm14
        subsd xmm7, xmm1
        addss xmm0, xmm2
        addss xmm0, xmm3
        addss xmm0, xmm10
        cvtss2sd xmm0, xmm0
        mulsd xmm0, qword[marble_LCPI42_2]
        addss xmm8, xmm15
        movaps xmm1, xmm8
        addss xmm1, xmm4
        addss xmm1, xmm6
        cvtss2sd xmm1, xmm1
        mulsd xmm1, qword[marble_LCPI42_3]
        addsd xmm1, xmm0
        addss xmm9, xmm4
        movsd xmm0, qword[rbp - 40]
        cvtsd2ss xmm0, xmm0
        cvtsd2ss xmm13, xmm13
        cvtsd2ss xmm14, xmm5
        cvtss2sd xmm5, xmm0
        movsd xmm12, qword[marble_LCPI42_4]
        mulsd xmm5, xmm12
        addss xmm9, xmm6
        addss xmm9, xmm13
        xorps xmm4, xmm4
        cvtss2sd xmm4, xmm9
        addsd xmm5, xmm1
        mulsd xmm4, qword[marble_LCPI42_2]
        addss xmm14, xmm0
        addss xmm2, xmm14
        addss xmm2, xmm10
        xorps xmm1, xmm1
        cvtss2sd xmm1, xmm2
        mulsd xmm1, qword[marble_LCPI42_3]
        addsd xmm1, xmm4
        xorps xmm9, xmm9
        cvtss2sd xmm9, xmm15
        mulsd xmm9, xmm12
        addsd xmm9, xmm1
        movsd xmm1, qword[rbp - 24]
        cvtsd2ss xmm1, xmm1
        addss xmm8, xmm1
        addss xmm3, xmm10
        addss xmm3, xmm0
        movsd xmm0, qword[rbp - 32]
        xorps xmm1, xmm1
        cvtsd2ss xmm1, xmm0
        xorps xmm0, xmm0
        cvtsd2ss xmm0, xmm11
        xorps xmm2, xmm2
        cvtsd2ss xmm2, xmm7
        addss xmm8, xmm1
        xorps xmm4, xmm4
        cvtss2sd xmm4, xmm8
        movsd xmm7, qword[marble_LCPI42_2]
        mulsd xmm4, xmm7
        addss xmm3, xmm0
        cvtss2sd xmm3, xmm3
        movsd xmm8, qword[marble_LCPI42_3]
        mulsd xmm3, xmm8
        addsd xmm3, xmm4
        addss xmm14, xmm0
        xorps xmm0, xmm0
        cvtss2sd xmm0, xmm6
        addss xmm14, xmm2
        mulsd xmm0, xmm12
        xorps xmm2, xmm2
        cvtss2sd xmm2, xmm14
        addsd xmm0, xmm3
        mulsd xmm2, xmm7
        addss xmm6, xmm13
        addss xmm6, xmm15
        addss xmm6, xmm1
        cvtss2sd xmm6, xmm6
        mulsd xmm6, xmm8
        addsd xmm6, xmm2
        xorps xmm4, xmm4
        cvtss2sd xmm4, xmm10
        mulsd xmm4, xmm12
        movss xmm1, dword[marble_LCPI42_5]
        movaps xmm3, xmm1
        movaps xmm10, dqword[rbp - 80]
        subss xmm3, xmm10
        movaps xmm7, xmm3
        mulss xmm7, xmm3
        xorps xmm8, xmm8
        cvtss2sd xmm8, xmm7
        movsd xmm2, qword[marble_LCPI42_6]
        mulsd xmm8, xmm2
        mulss xmm7, xmm3
        xorps xmm3, xmm3
        cvtss2sd xmm3, xmm7
        addsd xmm3, xmm3
        subsd xmm8, xmm3
        movaps xmm3, xmm10
        mulss xmm3, xmm10
        xorps xmm7, xmm7
        cvtss2sd xmm7, xmm3
        mulss xmm3, xmm10
        mulsd xmm7, xmm2
        cvtss2sd xmm3, xmm3
        addsd xmm3, xmm3
        subsd xmm7, xmm3
        cvtsd2ss xmm5, xmm5
        xorps xmm3, xmm3
        cvtsd2ss xmm3, xmm9
        cvtsd2ss xmm8, xmm8
        cvtsd2ss xmm7, xmm7
        addsd xmm4, xmm6
        mulss xmm5, xmm8
        mulss xmm3, xmm7
        addss xmm3, xmm5
        cvtsd2ss xmm0, xmm0
        cvtsd2ss xmm4, xmm4
        mulss xmm0, xmm8
        mulss xmm4, xmm7
        addss xmm4, xmm0
        movaps xmm6, dqword[rbp - 96]
        subss xmm1, xmm6
        movaps xmm0, xmm1
        mulss xmm0, xmm1
        xorps xmm5, xmm5
        cvtss2sd xmm5, xmm0
        mulsd xmm5, xmm2
        mulss xmm0, xmm1
        cvtss2sd xmm0, xmm0
        addsd xmm0, xmm0
        subsd xmm5, xmm0
        movaps xmm0, xmm6
        mulss xmm0, xmm6
        xorps xmm1, xmm1
        cvtss2sd xmm1, xmm0
        mulsd xmm1, xmm2
        mulss xmm0, xmm6
        cvtss2sd xmm0, xmm0
        addsd xmm0, xmm0
        subsd xmm1, xmm0
        xorps xmm2, xmm2
        cvtsd2ss xmm2, xmm5
        xorps xmm0, xmm0
        cvtsd2ss xmm0, xmm1
        mulss xmm2, xmm3
        mulss xmm0, xmm4
        addss xmm0, xmm2
        add rsp, 80
        pop rbx
        pop r14
        pop rbp
        ret
        align 4
marble_LCPI43_0:
        dd 0x7fc00000
marble_LCPI43_1:
        dd 0x3f800000
        align 16, 0x90
rs_perlin:
        push rbp
        mov rbp, rsp
        push rbx
        sub rsp, 40
        mov ebx, dword[rs_perlin_conf+4]
        test ebx, ebx
        jle marble_LBB43_1
        movaps xmm3, xmm0
        movss xmm0, dword[rs_perlin_conf+8]
        mov eax, ebx
        and eax, 7
        cmp ebx, 8
        jae marble_LBB43_4
        movss xmm2, dword[marble_LCPI43_1]
        xorps xmm4, xmm4
        jmp marble_LBB43_6
marble_LBB43_1:
        movss xmm0, dword[marble_LCPI43_0]
        jmp marble_LBB43_11
marble_LBB43_4:
        mov ecx, ebx
        and ecx, 2147483640
        movss xmm2, dword[marble_LCPI43_1]
        xorps xmm4, xmm4
        align 16, 0x90
marble_LBB43_5:
        addss xmm4, xmm2
        mulss xmm2, xmm0
        addss xmm4, xmm2
        mulss xmm2, xmm0
        addss xmm4, xmm2
        mulss xmm2, xmm0
        addss xmm4, xmm2
        mulss xmm2, xmm0
        addss xmm4, xmm2
        mulss xmm2, xmm0
        addss xmm4, xmm2
        mulss xmm2, xmm0
        addss xmm4, xmm2
        mulss xmm2, xmm0
        addss xmm4, xmm2
        mulss xmm2, xmm0
        add ecx, -8
        jne marble_LBB43_5
marble_LBB43_6:
        test eax, eax
        je marble_LBB43_8
        align 16, 0x90
marble_LBB43_7:
        addss xmm4, xmm2
        mulss xmm2, xmm0
        dec eax
        jne marble_LBB43_7
marble_LBB43_8:
        movss dword[rbp - 16], xmm4
        movss xmm2, dword[rs_perlin_conf]
        xorps xmm0, xmm0
        cvtsi2ss xmm0, dword[rs_perlin_conf+20]
        movss dword[rbp - 28], xmm0
        movss xmm0, dword[rs_perlin_conf+12]
        movss dword[rbp - 24], xmm0
        xorps xmm0, xmm0
        movss xmm4, dword[marble_LCPI43_1]
        movss xmm5, dword[rs_perlin_conf+8]
        movss dword[rbp - 20], xmm5
        movss dword[rbp - 36], xmm1
        movss dword[rbp - 32], xmm3
        align 16, 0x90
marble_LBB43_9:
        movss dword[rbp - 40], xmm4
        movss dword[rbp - 44], xmm2
        movss dword[rbp - 12], xmm0
        movaps xmm0, xmm1
        mulss xmm0, xmm2
        movss xmm4, dword[rbp - 28]
        divss xmm0, xmm4
        movss xmm5, dword[rbp - 24]
        addss xmm0, xmm5
        mulss xmm3, xmm2
        divss xmm3, xmm4
        addss xmm3, xmm5
        movaps xmm1, xmm3
        call rs_perlin_noise
        movss xmm4, dword[rbp - 40]
        movss xmm3, dword[rbp - 32]
        movss xmm1, dword[rbp - 36]
        mulss xmm0, xmm4
        movss xmm2, dword[rbp - 12]
        addss xmm2, xmm0
        movss dword[rbp - 12], xmm2
        movss xmm2, dword[rbp - 44]
        movss xmm0, dword[rbp - 12]
        mulss xmm4, dword[rbp - 20]
        addss xmm2, xmm2
        dec ebx
        jne marble_LBB43_9
        divss xmm0, dword[rbp - 16]
marble_LBB43_11:
        add rsp, 40
        pop rbx
        pop rbp
        ret
        align 4
marble_LCPI44_0:
        dd 0x7fc00000
marble_LCPI44_1:
        dd 0x3f800000
        align 8
marble_LCPI44_2:
        dq 0xbe10000000000000
marble_LCPI44_3:
        dq 0x3ff0000000000000
        align 16, 0x90
rs_quad_noise:
        mov eax, dword[rs_perlin_conf+4]
        test eax, eax
        jle marble_LBB44_1
        movss xmm2, dword[rs_perlin_conf+8]
        mov ecx, eax
        and ecx, 7
        cmp eax, 8
        jae marble_LBB44_4
        movss xmm4, dword[marble_LCPI44_1]
        xorps xmm3, xmm3
        jmp marble_LBB44_6
marble_LBB44_1:
        movss xmm0, dword[marble_LCPI44_0]
        ret
marble_LBB44_4:
        mov edx, eax
        and edx, 2147483640
        movss xmm4, dword[marble_LCPI44_1]
        xorps xmm3, xmm3
        align 16, 0x90
marble_LBB44_5:
        addss xmm3, xmm4
        mulss xmm4, xmm2
        addss xmm3, xmm4
        mulss xmm4, xmm2
        addss xmm3, xmm4
        mulss xmm4, xmm2
        addss xmm3, xmm4
        mulss xmm4, xmm2
        addss xmm3, xmm4
        mulss xmm4, xmm2
        addss xmm3, xmm4
        mulss xmm4, xmm2
        addss xmm3, xmm4
        mulss xmm4, xmm2
        addss xmm3, xmm4
        mulss xmm4, xmm2
        add edx, -8
        jne marble_LBB44_5
marble_LBB44_6:
        test ecx, ecx
        je marble_LBB44_8
        align 16, 0x90
marble_LBB44_7:
        addss xmm3, xmm4
        mulss xmm4, xmm2
        dec ecx
        jne marble_LBB44_7
marble_LBB44_8:
        push rbp
        mov rbp, rsp
        xorps xmm4, xmm4
        cvtsi2ss xmm4, dword[rs_perlin_conf+20]
        movss xmm5, dword[rs_perlin_conf]
        movss xmm6, dword[rs_perlin_conf+12]
        xorps xmm2, xmm2
        movss xmm7, dword[marble_LCPI44_1]
        movss xmm8, dword[rs_perlin_conf+8]
        movsd xmm9, qword[marble_LCPI44_2]
        movsd xmm10, qword[marble_LCPI44_3]
        pop rbp
        align 16, 0x90
marble_LBB44_9:
        movaps xmm11, xmm1
        movaps xmm12, xmm0
        mulss xmm12, xmm5
        mulss xmm11, xmm5
        divss xmm12, xmm4
        addss xmm12, xmm6
        cvttss2si ecx, xmm12
        divss xmm11, xmm4
        addss xmm11, xmm6
        cvttss2si edx, xmm11
        imul ecx, ecx, 285
        add ecx, edx
        mov edx, ecx
        shl edx, 13
        xor edx, ecx
        mov ecx, edx
        imul ecx, edx
        imul ecx, ecx, 15731
        add ecx, 789221
        imul ecx, edx
        add ecx, 1376312589
        and ecx, 2147483647
        xorps xmm11, xmm11
        cvtsi2ss xmm11, ecx
        cvtss2sd xmm11, xmm11
        mulsd xmm11, xmm9
        addsd xmm11, xmm10
        cvtsd2ss xmm11, xmm11
        mulss xmm11, xmm7
        addss xmm2, xmm11
        mulss xmm7, xmm8
        addss xmm5, xmm5
        dec eax
        jne marble_LBB44_9
        divss xmm2, xmm3
        movaps xmm0, xmm2
        ret
        align 16, 0x90
rs_sgen_init:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov ebx, esi
        mov dword[rs_sgen_reg+4], edi
        mov dword[rs_sgen_reg], esi
        imul edi, esi
        lea r14d, [4*rdi]
        mov edi, r14d
        call malloc
        mov qword[rs_sgen_reg+8], rax
        add ebx, ebx
        mov edi, ebx
        call malloc
        mov qword[rs_sgen_reg+16], rax
        mov rdi, qword[rs_sgen_reg+8]
        xor esi, esi
        mov edx, r14d
        call memset
        mov rdi, qword[rs_sgen_reg+16]
        xor esi, esi
        mov edx, ebx
        pop rbx
        pop r14
        pop rbp
        jmp memset
        align 16, 0x90
malloc:
        push rbp
        mov rbp, rsp
        mov rax, qword[heap]
        test rax, rax
        je marble_LBB46_12
        add edi, 15
        and edi, -16
        jmp marble_LBB46_2
        align 16, 0x90
marble_LBB46_6:
        xor ecx, ecx
marble_LBB46_7:
        mov edx, dword[rax + 8]
        mov esi, edx
        sub esi, edi
        jae marble_LBB46_8
marble_LBB46_11:
        mov rax, rcx
        test rcx, rcx
        je marble_LBB46_12
marble_LBB46_2:
        cmp dword[rax + 12], 0
        mov rcx, qword[rax]
        jne marble_LBB46_11
        jmp marble_LBB46_3
        align 16, 0x90
marble_LBB46_5:
        mov edx, dword[rcx + 8]
        mov esi, dword[rax + 8]
        add edx, esi
        add edx, 16
        mov dword[rax + 8], edx
        mov rcx, qword[rcx]
        mov qword[rax], rcx
marble_LBB46_3:
        test rcx, rcx
        je marble_LBB46_6
        cmp dword[rcx + 12], 0
        je marble_LBB46_5
        jmp marble_LBB46_7
marble_LBB46_12:
        xor edi, edi
        xor esi, esi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        xor r9d, r9d
        call marble_call
        xor eax, eax
        pop rbp
        ret
marble_LBB46_8:
        lea r8, [rdi + 16]
        cmp r8, rdx
        jae marble_LBB46_10
        lea rdx, [rax + rdi]
        add rdx, 16
        add esi, -16
        mov qword[rax + rdi + 16], rcx
        mov dword[rax + rdi + 24], esi
        mov dword[rax + rdi + 28], 0
        mov qword[rax], rdx
        mov dword[rax + 8], edi
        mov edx, edi
marble_LBB46_10:
        mov dword[rax + 12], 1
        add rax, 16
        mov rdi, rax
        xor esi, esi
        pop rbp
        jmp memset
        align 16, 0x90
rs_sgen_term:
        push rbp
        mov rbp, rsp
        mov rax, qword[rs_sgen_reg+8]
        test rax, rax
        je marble_LBB47_2
        mov dword[rax - 4], 0
marble_LBB47_2:
        mov rax, qword[rs_sgen_reg+16]
        test rax, rax
        je marble_LBB47_4
        mov dword[rax - 4], 0
marble_LBB47_4:
        pop rbp
        ret
        align 16, 0x90
free:
        push rbp
        mov rbp, rsp
        test rdi, rdi
        je marble_LBB48_2
        mov dword[rdi - 4], 0
marble_LBB48_2:
        pop rbp
        ret
        align 4
marble_LCPI49_0:
        dd 0x3f800000
marble_LCPI49_1:
        dd 0x46fffe00
marble_LCPI49_2:
        dd 0xbf800000
marble_LCPI49_3:
        dd 0xc6fffe00
        align 16, 0x90
rs_sgen_wave_out:
        movsxd rax, dword[rs_sgen_reg]
        test rax, rax
        jle marble_LBB49_4
        push rbp
        mov rbp, rsp
        mov rcx, qword[rs_sgen_reg+8]
        imul edi, eax
        mov rdx, qword[rs_sgen_reg+16]
        xor esi, esi
        movss xmm0, dword[marble_LCPI49_0]
        movss xmm1, dword[marble_LCPI49_1]
        movss xmm2, dword[marble_LCPI49_2]
        movss xmm3, dword[marble_LCPI49_3]
        align 16, 0x90
marble_LBB49_2:
        lea r8d, [rdi + rsi]
        movsxd r8, r8d
        movss xmm4, dword[rcx + 4*r8]
        movaps xmm5, xmm0
        minss xmm5, xmm4
        mulss xmm5, xmm1
        cmpltss xmm4, xmm2
        movaps xmm6, xmm4
        andnps xmm6, xmm5
        andps xmm4, xmm3
        orps xmm4, xmm6
        cvttss2si r8d, xmm4
        mov word[rdx + 2*rsi], r8w
        inc rsi
        cmp rax, rsi
        jne marble_LBB49_2
        pop rbp
marble_LBB49_4:
        ret
        align 4
marble_LCPI50_0:
        dd 0x46ac4400
marble_LCPI50_1:
        dd 0x472c4400
        align 8
marble_LCPI50_2:
        dq 0x401921fb54442d18
        align 16, 0x90
phaser_reset:
        push rbp
        mov rbp, rsp
        sub rsp, 32
        movss dword[rbp - 24], xmm5
        movss dword[rbp - 20], xmm4
        movss dword[rbp - 16], xmm3
        movss dword[rbp - 12], xmm2
        movss dword[rbp - 8], xmm1
        movss dword[rbp - 4], xmm0
        lea rdi, [phaser_alps_a1]
        xor esi, esi
        mov edx, 24
        call memset
        lea rdi, [phaser_alps_zm1]
        xor esi, esi
        mov edx, 24
        call memset
        mov dword[phaser_sample_rate], 1194083328
        movss xmm0, dword[rbp - 4]
        movss dword[phaser_fb], xmm0
        movss xmm0, dword[rbp - 8]
        movss dword[phaser_lfoPhase], xmm0
        movss xmm0, dword[rbp - 12]
        movss dword[phaser_depth], xmm0
        mov dword[phaser_zm1], 0
        movss xmm0, dword[marble_LCPI50_0]
        movss xmm1, dword[rbp - 16]
        divss xmm1, xmm0
        movss dword[phaser_dmin], xmm1
        movss xmm1, dword[rbp - 20]
        divss xmm1, xmm0
        movss xmm0, dword[rbp - 24]
        divss xmm0, dword[marble_LCPI50_1]
        cvtss2sd xmm0, xmm0
        mulsd xmm0, qword[marble_LCPI50_2]
        movss dword[phaser_dmax], xmm1
        cvtsd2ss xmm0, xmm0
        movss dword[phaser_lfoInc], xmm0
        add rsp, 32
        pop rbp
        ret
        align 4
marble_LCPI51_0:
        dd 0x3f000000
        align 16, 0x90
phaser_set_range:
        push rbp
        mov rbp, rsp
        movss xmm2, dword[phaser_sample_rate]
        mulss xmm2, dword[marble_LCPI51_0]
        divss xmm0, xmm2
        movss dword[phaser_dmin], xmm0
        divss xmm1, xmm2
        movss dword[phaser_dmax], xmm1
        pop rbp
        ret
        align 8
marble_LCPI52_0:
        dq 0x401921fb54442d18
        align 16, 0x90
phaser_set_rate:
        push rbp
        mov rbp, rsp
        divss xmm0, dword[phaser_sample_rate]
        cvtss2sd xmm0, xmm0
        mulsd xmm0, qword[marble_LCPI52_0]
        cvtsd2ss xmm0, xmm0
        movss dword[phaser_lfoInc], xmm0
        pop rbp
        ret
        align 8
marble_LCPI53_0:
        dq 0x3fe0000000000000
marble_LCPI53_1:
        dq 0x3ff0000000000000
marble_LCPI53_2:
        dq 0x401921fb54442d18
marble_LCPI53_3:
        dq 0xc01921fb54442d18
        align 4
marble_LCPI53_4:
        dd 0x3f800000
        align 16, 0x90
phaser_update_sample:
        push rbp
        mov rbp, rsp
        sub rsp, 16
        movaps xmm4, xmm0
        mov eax, dword[phaser_value_index]
        movss xmm2, dword[phaser_dmin]
        movss xmm3, dword[phaser_dmax]
        cmp eax, -1
        je marble_LBB53_1
        mov rcx, qword[rs_sgen_reg+8]
        imul eax, dword[rs_sgen_reg]
        add eax, edi
        cdqe
        movss xmm0, dword[rcx + 4*rax]
        cvtss2sd xmm0, xmm0
        movsd xmm1, qword[marble_LCPI53_0]
        mulsd xmm0, xmm1
        addsd xmm0, xmm1
        jmp marble_LBB53_3
marble_LBB53_1:
        movss xmm0, dword[phaser_lfoPhase]
        cvtss2sd xmm0, xmm0
        movss dword[rbp - 12], xmm4
        movss dword[rbp - 8], xmm2
        movss dword[rbp - 4], xmm3
        call sin
        movss xmm3, dword[rbp - 4]
        movss xmm2, dword[rbp - 8]
        movss xmm4, dword[rbp - 12]
        addsd xmm0, qword[marble_LCPI53_1]
        mulsd xmm0, qword[marble_LCPI53_0]
marble_LBB53_3:
        subss xmm3, xmm2
        xorps xmm1, xmm1
        cvtss2sd xmm1, xmm3
        mulsd xmm1, xmm0
        xorps xmm0, xmm0
        cvtss2sd xmm0, xmm2
        addsd xmm0, xmm1
        cvtsd2ss xmm0, xmm0
        movss xmm1, dword[phaser_lfoInc]
        addss xmm1, dword[phaser_lfoPhase]
        xorps xmm2, xmm2
        cvtss2sd xmm2, xmm1
        ucomisd xmm2, qword[marble_LCPI53_2]
        jb marble_LBB53_5
        addsd xmm2, qword[marble_LCPI53_3]
        xorps xmm1, xmm1
        cvtsd2ss xmm1, xmm2
marble_LBB53_5:
        movss dword[phaser_lfoPhase], xmm1
        movss xmm2, dword[marble_LCPI53_4]
        movaps xmm1, xmm2
        subss xmm1, xmm0
        addss xmm0, xmm2
        divss xmm1, xmm0
        movss dword[phaser_alps_a1], xmm1
        movss dword[phaser_alps_a1+4], xmm1
        movss dword[phaser_alps_a1+8], xmm1
        movss dword[phaser_alps_a1+12], xmm1
        movss dword[phaser_alps_a1+16], xmm1
        movss xmm0, dword[phaser_zm1]
        mulss xmm0, dword[phaser_fb]
        movss dword[phaser_alps_a1+20], xmm1
        addss xmm0, xmm4
        movss xmm2, dword[phaser_alps_zm1+20]
        movaps xmm3, xmm1
        mulss xmm3, xmm0
        subss xmm2, xmm3
        movaps xmm3, xmm1
        mulss xmm3, xmm2
        addss xmm0, xmm3
        movss dword[phaser_alps_zm1+20], xmm0
        movss xmm0, dword[phaser_alps_zm1+16]
        subss xmm0, xmm3
        movaps xmm3, xmm1
        mulss xmm3, xmm0
        addss xmm2, xmm3
        movss dword[phaser_alps_zm1+16], xmm2
        movss xmm2, dword[phaser_alps_zm1+12]
        subss xmm2, xmm3
        movaps xmm3, xmm1
        mulss xmm3, xmm2
        addss xmm0, xmm3
        movss dword[phaser_alps_zm1+12], xmm0
        movss xmm0, dword[phaser_alps_zm1+8]
        subss xmm0, xmm3
        movaps xmm3, xmm1
        mulss xmm3, xmm0
        addss xmm2, xmm3
        movss dword[phaser_alps_zm1+8], xmm2
        movss xmm2, dword[phaser_alps_zm1+4]
        subss xmm2, xmm3
        movaps xmm3, xmm1
        mulss xmm3, xmm2
        addss xmm0, xmm3
        movss dword[phaser_alps_zm1+4], xmm0
        movss xmm0, dword[phaser_alps_zm1]
        subss xmm0, xmm3
        mulss xmm1, xmm0
        addss xmm1, xmm2
        movss dword[phaser_alps_zm1], xmm1
        movss dword[phaser_zm1], xmm0
        mulss xmm0, dword[phaser_depth]
        addss xmm0, xmm4
        add rsp, 16
        pop rbp
        ret
        align 4
marble_LCPI54_0:
        dd 0x3f800000
        align 16, 0x90
phaser_alps_delay:
        push rbp
        mov rbp, rsp
        movss xmm1, dword[marble_LCPI54_0]
        movaps xmm2, xmm1
        subss xmm2, xmm0
        addss xmm0, xmm1
        divss xmm2, xmm0
        movsxd rax, edi
        lea rcx, [phaser_alps_a1]
        movss dword[rcx + 4*rax], xmm2
        pop rbp
        ret
        align 16, 0x90
phaser_alps_update:
        push rbp
        mov rbp, rsp
        movsxd rax, edi
        lea rcx, [phaser_alps_a1]
        movss xmm2, dword[rcx + 4*rax]
        lea rcx, [phaser_alps_zm1]
        movss xmm1, dword[rcx + 4*rax]
        movaps xmm3, xmm0
        mulss xmm3, xmm2
        subss xmm1, xmm3
        mulss xmm2, xmm1
        addss xmm2, xmm0
        movss dword[rcx + 4*rax], xmm2
        movaps xmm0, xmm1
        pop rbp
        ret
        align 8
marble_LCPI56_0:
        dq 0x3e10000000000000
marble_LCPI56_1:
        dq 0x3ff0000000000000
marble_LCPI56_2:
        dq 0x3fd999999999999a
marble_LCPI56_3:
        dq 0x3fd3333340000000
        align 16, 0x90
rs_sgen_func_speaker:
        movsxd rax, dword[rs_sgen_reg]
        test rax, rax
        jle marble_LBB56_5
        push rbp
        mov rbp, rsp
        push rbx
        mov rcx, qword[rs_sgen_reg+8]
        imul edi, eax
        movsxd rdx, edi
        mov dword[rcx + 4*rdx], -1108944934
        cmp eax, 1
        je marble_LBB56_4
        mov edx, edi
        dec rax
        xor r8d, r8d
        movsd xmm0, qword[marble_LCPI56_0]
        movsd xmm1, qword[marble_LCPI56_1]
        movsd xmm2, qword[marble_LCPI56_2]
        movsd xmm3, qword[marble_LCPI56_3]
        xor r9d, r9d
        align 16, 0x90
marble_LBB56_3:
        lea rsi, [r8 + 1]
        lea r10d, [rdx + r8]
        lea edi, [rdx + r8]
        inc edi
        xor r8d, r9d
        add r9d, 8192
        mov r11d, esi
        xor r11d, r9d
        mov ebx, r11d
        movsxd r10, r10d
        imul ebx, r11d
        imul ebx, ebx, 15731
        add ebx, 789221
        imul ebx, r11d
        add ebx, 1376312589
        movapd xmm4, xmm1
        mov r11d, r8d
        and ebx, 2147483647
        imul r11d, r8d
        xorps xmm5, xmm5
        cvtsi2ss xmm5, ebx
        imul r11d, r11d, 15731
        add r11d, 789221
        cvtss2sd xmm5, xmm5
        imul r11d, r8d
        add r11d, 1376312589
        and r11d, 2147483647
        mulsd xmm5, xmm0
        xorps xmm6, xmm6
        cvtsi2ss xmm6, r11d
        movss xmm7, dword[rcx + 4*r10]
        cvtss2sd xmm6, xmm6
        cvtss2sd xmm7, xmm7
        subsd xmm4, xmm5
        mulsd xmm6, xmm0
        movapd xmm5, xmm1
        subsd xmm5, xmm6
        cvtsd2ss xmm4, xmm4
        cvtss2sd xmm4, xmm4
        mulsd xmm4, xmm2
        cvtsd2ss xmm5, xmm5
        addsd xmm4, xmm7
        cvtss2sd xmm5, xmm5
        mulsd xmm5, xmm2
        subsd xmm4, xmm5
        mulsd xmm4, xmm3
        cvtsd2ss xmm4, xmm4
        movsxd rdi, edi
        movss dword[rcx + 4*rdi], xmm4
        mov r8, rsi
        cmp rax, rsi
        jne marble_LBB56_3
marble_LBB56_4:
        pop rbx
        pop rbp
marble_LBB56_5:
        ret
        align 8
marble_LCPI57_0:
        dq 0xbe10000000000000
marble_LCPI57_1:
        dq 0x3ff0000000000000
        align 16, 0x90
rs_sgen_func_noise:
        movsxd rax, dword[rs_sgen_reg]
        test rax, rax
        jle marble_LBB57_4
        push rbp
        mov rbp, rsp
        mov rcx, qword[rs_sgen_reg+8]
        imul edi, eax
        mov edx, esi
        shl edx, 13
        movsd xmm0, qword[marble_LCPI57_0]
        movsd xmm1, qword[marble_LCPI57_1]
        align 16, 0x90
marble_LBB57_2:
        mov r8d, edx
        xor r8d, esi
        mov r9d, r8d
        imul r9d, r8d
        imul r9d, r9d, 15731
        add r9d, 789221
        imul r9d, r8d
        add r9d, 1376312589
        and r9d, 2147483647
        xorps xmm2, xmm2
        cvtsi2ss xmm2, r9d
        cvtss2sd xmm2, xmm2
        mulsd xmm2, xmm0
        addsd xmm2, xmm1
        cvtsd2ss xmm2, xmm2
        movsxd rdi, edi
        movss dword[rcx + 4*rdi], xmm2
        inc edi
        add edx, 8192
        inc esi
        dec rax
        jne marble_LBB57_2
        pop rbp
marble_LBB57_4:
        ret
        align 8
marble_LCPI58_0:
        dq 0x401921fb54442d18
marble_LCPI58_1:
        dq 0x40e5888000000000
marble_LCPI58_2:
        dd 0xbf800000
        dd 0x3f800000
marble_LCPI58_4:
        dq 0x3f50624dd2f1a9fc
        align 16
marble_LCPI58_3:
        dq 0x8000000000000000
        dq 0x8000000000000000
        align 16, 0x90
rs_sgen_func_sin:
        cmp dword[rs_sgen_reg], 0
        jle marble_LBB58_8
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov ebx, edi
        cvtss2sd xmm0, xmm0
        mulsd xmm0, qword[marble_LCPI58_0]
        movsd qword[rbp - 56], xmm0
        xorps xmm0, xmm0
        cvtss2sd xmm0, xmm1
        movsd qword[rbp - 48], xmm0
        xor r14d, r14d
        lea r15, [marble_LCPI58_2]
        jmp marble_LBB58_2
        align 16, 0x90
marble_LBB58_6:
        mov r12b, r13b
        movss xmm0, dword[r15 + 4*r12]
        cvtss2sd xmm0, xmm0
        mulsd xmm0, xmm1
        cvtsd2ss xmm0, xmm0
        mov rax, qword[rs_sgen_reg+8]
        mov ecx, dword[rs_sgen_reg]
        mov edx, ecx
        imul edx, ebx
        add edx, r14d
        movsxd rdx, edx
        movss dword[rax + 4*rdx], xmm0
        inc r14d
        cmp r14d, ecx
        jge marble_LBB58_7
marble_LBB58_2:
        xorps xmm0, xmm0
        cvtsi2sd xmm0, r14d
        mulsd xmm0, qword[rbp - 56]
        divsd xmm0, qword[marble_LCPI58_1]
        call sin
        cvtsd2ss xmm0, xmm0
        xor r12d, r12d
        xorps xmm1, xmm1
        ucomiss xmm0, xmm1
        setae r13b
        cvtss2sd xmm0, xmm0
        ja marble_LBB58_4
        xorps xmm0, dqword[marble_LCPI58_3]
marble_LBB58_4:
        xorps xmm1, xmm1
        movsd xmm2, qword[marble_LCPI58_4]
        ucomisd xmm2, xmm0
        ja marble_LBB58_6
        call marble_log
        mulsd xmm0, qword[rbp - 48]
        call exp
        movapd xmm1, xmm0
        jmp marble_LBB58_6
marble_LBB58_7:
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
marble_LBB58_8:
        ret
        align 8
marble_LCPI59_0:
        dq 0x401921fb54442d18
marble_LCPI59_1:
        dq 0x40e5888000000000
marble_LCPI59_3:
        dq 0x3f50624dd2f1a9fc
marble_LCPI59_4:
        dd 0xbf800000
        dd 0x3f800000
        align 16
marble_LCPI59_2:
        dq 0x8000000000000000
        dq 0x8000000000000000
        align 16, 0x90
rs_sgen_func_pm:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        sub rsp, 56
        movss dword[rbp - 40], xmm2
        cmp dword[rs_sgen_reg], 0
        jle marble_LBB59_11
        mov ebx, edi
        xorps xmm2, xmm2
        cvtss2sd xmm2, xmm0
        movsd xmm0, qword[marble_LCPI59_0]
        cvtss2sd xmm3, xmm3
        mulsd xmm2, xmm0
        movsd qword[rbp - 72], xmm2
        mulsd xmm3, xmm0
        movsd qword[rbp - 64], xmm3
        xorps xmm0, xmm0
        cvtss2sd xmm0, xmm4
        movsd qword[rbp - 56], xmm0
        xorps xmm0, xmm0
        cvtss2sd xmm0, xmm1
        movsd qword[rbp - 48], xmm0
        xor r14d, r14d
        lea r15, [marble_LCPI59_4]
        jmp marble_LBB59_2
        align 16, 0x90
marble_LBB59_10:
        xor eax, eax
        ucomiss xmm4, xmm2
        setae al
        movss xmm0, dword[r15 + 4*rax]
        cvtss2sd xmm0, xmm0
        mulsd xmm0, xmm1
        cvtsd2ss xmm0, xmm0
        mov rax, qword[rs_sgen_reg+8]
        mov ecx, dword[rs_sgen_reg]
        mov edx, ecx
        imul edx, ebx
        add edx, r14d
        movsxd rdx, edx
        movss dword[rax + 4*rdx], xmm0
        inc r14d
        cmp r14d, ecx
        jge marble_LBB59_11
marble_LBB59_2:
        xorps xmm1, xmm1
        cvtsi2sd xmm1, r14d
        movsd xmm0, qword[rbp - 64]
        movsd qword[rbp - 32], xmm1
        mulsd xmm0, xmm1
        divsd xmm0, qword[marble_LCPI59_1]
        call sin
        xorpd xmm2, xmm2
        xorps xmm4, xmm4
        cvtsd2ss xmm4, xmm0
        xorps xmm1, xmm1
        cvtss2sd xmm1, xmm4
        ucomiss xmm4, xmm2
        ja marble_LBB59_4
        xorps xmm1, dqword[marble_LCPI59_2]
marble_LBB59_4:
        xorpd xmm0, xmm0
        movsd xmm3, qword[marble_LCPI59_3]
        ucomisd xmm3, xmm1
        ja marble_LBB59_6
        movapd xmm0, xmm1
        movss dword[rbp - 36], xmm4
        call marble_log
        mulsd xmm0, qword[rbp - 56]
        call exp
        movss xmm4, dword[rbp - 36]
        xorps xmm2, xmm2
marble_LBB59_6:
        movsd xmm3, qword[rbp - 32]
        mulsd xmm3, qword[rbp - 72]
        xor eax, eax
        ucomiss xmm4, xmm2
        setae al
        movss xmm1, dword[r15 + 4*rax]
        cvtss2sd xmm1, xmm1
        divsd xmm3, qword[marble_LCPI59_1]
        mulsd xmm1, xmm0
        xorps xmm0, xmm0
        cvtsd2ss xmm0, xmm1
        mulss xmm0, dword[rbp - 40]
        cvtss2sd xmm0, xmm0
        addsd xmm0, xmm3
        call sin
        xorps xmm2, xmm2
        xorps xmm4, xmm4
        cvtsd2ss xmm4, xmm0
        xorps xmm0, xmm0
        cvtss2sd xmm0, xmm4
        ucomiss xmm4, xmm2
        ja marble_LBB59_8
        xorps xmm0, dqword[marble_LCPI59_2]
marble_LBB59_8:
        xorpd xmm1, xmm1
        movsd xmm3, qword[marble_LCPI59_3]
        ucomisd xmm3, xmm0
        ja marble_LBB59_10
        movss dword[rbp - 32], xmm4
        call marble_log
        mulsd xmm0, qword[rbp - 48]
        call exp
        movss xmm4, dword[rbp - 32]
        xorps xmm2, xmm2
        movapd xmm1, xmm0
        jmp marble_LBB59_10
marble_LBB59_11:
        add rsp, 56
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
        align 16, 0x90
rs_sgen_func_add:
        movsxd rax, dword[rs_sgen_reg]
        test rax, rax
        jle marble_LBB60_4
        push rbp
        mov rbp, rsp
        mov rcx, qword[rs_sgen_reg+8]
        imul esi, eax
        imul edx, eax
        imul edi, eax
        align 16, 0x90
marble_LBB60_2:
        movsxd rsi, esi
        movss xmm2, dword[rcx + 4*rsi]
        mulss xmm2, xmm0
        movsxd rdx, edx
        movss xmm3, dword[rcx + 4*rdx]
        mulss xmm3, xmm1
        addss xmm3, xmm2
        movsxd rdi, edi
        movss dword[rcx + 4*rdi], xmm3
        inc edi
        inc edx
        inc esi
        dec rax
        jne marble_LBB60_2
        pop rbp
marble_LBB60_4:
        ret
        align 16, 0x90
rs_sgen_func_mult:
        movsxd rcx, dword[rs_sgen_reg]
        test rcx, rcx
        jle marble_LBB61_7
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov rax, qword[rs_sgen_reg+8]
        imul esi, ecx
        imul edx, ecx
        imul edi, ecx
        xor r8d, r8d
        cmp ecx, 1
        je marble_LBB61_4
        mov r9d, ecx
        and r9d, 2147483646
        mov r10d, esi
        mov r11d, edx
        mov ebx, edi
        xor r8d, r8d
        align 16, 0x90
marble_LBB61_3:
        lea r14d, [r10 + r8]
        movsxd r14, r14d
        movss xmm0, dword[rax + 4*r14]
        lea r14d, [r11 + r8]
        movsxd r14, r14d
        mulss xmm0, dword[rax + 4*r14]
        lea r14d, [rbx + r8]
        movsxd r14, r14d
        movss dword[rax + 4*r14], xmm0
        lea r14d, [r10 + r8 + 1]
        movsxd r14, r14d
        movss xmm0, dword[rax + 4*r14]
        lea r14d, [r11 + r8 + 1]
        movsxd r14, r14d
        mulss xmm0, dword[rax + 4*r14]
        lea r14d, [rbx + r8]
        inc r14d
        movsxd r14, r14d
        movss dword[rax + 4*r14], xmm0
        add r8, 2
        cmp r9, r8
        jne marble_LBB61_3
marble_LBB61_4:
        test cl, 1
        je marble_LBB61_6
        add esi, r8d
        movsxd rcx, esi
        movss xmm0, dword[rax + 4*rcx]
        add edx, r8d
        movsxd rcx, edx
        mulss xmm0, dword[rax + 4*rcx]
        add edi, r8d
        movsxd rcx, edi
        movss dword[rax + 4*rcx], xmm0
marble_LBB61_6:
        pop rbx
        pop r14
        pop rbp
marble_LBB61_7:
        ret
        align 8
marble_LCPI62_0:
        dq 0x3ff0000000000000
marble_LCPI62_1:
        dq 0x3f60000000000000
        align 16
marble_LCPI62_2:
        dd 0x80000000
        dd 0x80000000
        dd 0x80000000
        dd 0x80000000
        align 16, 0x90
rs_sgen_func_normalize:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        sub rsp, 16
        movss dword[rbp - 20], xmm0
        mov ebx, edi
        mov eax, dword[rs_sgen_reg]
        lea ecx, [rax + 511]
        test eax, eax
        cmovns ecx, eax
        sar ecx, 9
        lea edi, [4*rcx + 8]
        call malloc
        mov r14, rax
        mov eax, dword[rs_sgen_reg]
        lea ecx, [rax + 511]
        test eax, eax
        cmovns ecx, eax
        sar ecx, 9
        lea edx, [4*rcx + 8]
        mov rdi, r14
        xor esi, esi
        call memset
        mov esi, dword[rs_sgen_reg]
        lea edi, [rsi + 511]
        test esi, esi
        cmovns edi, esi
        and edi, -512
        mov eax, esi
        sub eax, edi
        cmove eax, edi
        cvtsi2sd xmm1, eax
        mov dword[rbp - 28], 989855744
        movsd xmm0, qword[marble_LCPI62_0]
        movapd xmm2, xmm0
        divsd xmm2, xmm1
        xorps xmm1, xmm1
        cvtsd2ss xmm1, xmm2
        movss dword[rbp - 24], xmm1
        test esi, esi
        jle marble_LBB62_7
        mov r8, qword[rs_sgen_reg+8]
        imul ebx, esi
        xor ecx, ecx
        align 16, 0x90
marble_LBB62_2:
        mov eax, ecx
        xor edx, edx
        div edi
        movss xmm1, dword[rbp + 4*rax - 28]
        lea eax, [rbx + rcx]
        cdqe
        mulss xmm1, dword[r8 + 4*rax]
        mov eax, ecx
        shr eax, 9
        addss xmm1, dword[r14 + 4*rax + 4]
        movss dword[r14 + 4*rax + 4], xmm1
        inc rcx
        cmp rsi, rcx
        jne marble_LBB62_2
        mov rax, qword[rs_sgen_reg+8]
        mov ecx, ebx
        xor edx, edx
        movsd xmm1, qword[marble_LCPI62_1]
        align 16, 0x90
marble_LBB62_4:
        mov edi, edx
        xorps xmm2, xmm2
        cvtsi2sd xmm2, edx
        shr edi, 9
        mulsd xmm2, xmm1
        cvtsd2ss xmm2, xmm2
        movss xmm3, dword[r14 + 4*rdi]
        cvttps2dq xmm4, xmm2
        cvtdq2ps xmm4, xmm4
        cvtss2sd xmm3, xmm3
        subss xmm2, xmm4
        movapd xmm4, xmm0
        xorps xmm5, xmm5
        cvtss2sd xmm5, xmm2
        subsd xmm4, xmm5
        mulss xmm2, dword[r14 + 4*rdi + 4]
        mulsd xmm4, xmm3
        cvtss2sd xmm2, xmm2
        lea edi, [rcx + rdx]
        addsd xmm2, xmm4
        movsxd rdi, edi
        movss xmm3, dword[rax + 4*rdi]
        cvtsd2ss xmm2, xmm2
        subss xmm3, xmm2
        movss dword[rax + 4*rdi], xmm3
        inc rdx
        cmp rsi, rdx
        jne marble_LBB62_4
        mov dword[r14 - 4], 0
        mov rcx, qword[rs_sgen_reg+8]
        mov rax, rsi
        dec rax
        je marble_LBB62_6
        mov edi, esi
        and edi, 2147483646
        xorpd xmm0, xmm0
        xor edx, edx
        movaps xmm1, dqword[marble_LCPI62_2]
        mov r8d, ebx
        align 16, 0x90
marble_LBB62_10:
        movsxd r8, r8d
        movss xmm2, dword[rcx + 4*r8]
        movaps xmm3, xmm2
        xorps xmm3, xmm1
        maxss xmm2, xmm3
        maxss xmm0, xmm2
        lea r9d, [r8 + 1]
        movsxd r9, r9d
        movss xmm2, dword[rcx + 4*r9]
        movaps xmm3, xmm2
        xorps xmm3, xmm1
        maxss xmm2, xmm3
        maxss xmm0, xmm2
        add rdx, 2
        add r8d, 2
        cmp rdi, rdx
        jne marble_LBB62_10
        test sil, 1
        je marble_LBB62_13
marble_LBB62_12:
        add edx, ebx
        movsxd rdx, edx
        movss xmm1, dword[rcx + 4*rdx]
        movaps xmm2, dqword[marble_LCPI62_2]
        xorps xmm2, xmm1
        maxss xmm1, xmm2
        maxss xmm0, xmm1
marble_LBB62_13:
        movss xmm1, dword[rbp - 20]
        divss xmm1, xmm0
        mov rcx, qword[rs_sgen_reg+8]
        test rax, rax
        je marble_LBB62_14
        mov edx, esi
        and edx, 2147483646
        xor eax, eax
        mov edi, ebx
        align 16, 0x90
marble_LBB62_16:
        movsxd rdi, edi
        movss xmm0, dword[rcx + 4*rdi]
        mulss xmm0, xmm1
        movss dword[rcx + 4*rdi], xmm0
        lea r8d, [rdi + 1]
        movsxd r8, r8d
        movss xmm0, dword[rcx + 4*r8]
        mulss xmm0, xmm1
        movss dword[rcx + 4*r8], xmm0
        add rax, 2
        add edi, 2
        cmp rdx, rax
        jne marble_LBB62_16
        test sil, 1
        jne marble_LBB62_18
        jmp marble_LBB62_19
marble_LBB62_7:
        test r14, r14
        je marble_LBB62_19
        mov dword[r14 - 4], 0
        jmp marble_LBB62_19
marble_LBB62_6:
        xor edx, edx
        xorpd xmm0, xmm0
        test sil, 1
        jne marble_LBB62_12
        jmp marble_LBB62_13
marble_LBB62_14:
        xor eax, eax
        test sil, 1
        je marble_LBB62_19
marble_LBB62_18:
        add ebx, eax
        movsxd rax, ebx
        mulss xmm1, dword[rcx + 4*rax]
        movss dword[rcx + 4*rax], xmm1
marble_LBB62_19:
        add rsp, 16
        pop rbx
        pop r14
        pop rbp
        ret
        align 4
marble_LCPI63_0:
        dd 0x3f800000
marble_LCPI63_1:
        dd 0xbf800000
        align 16, 0x90
rs_sgen_func_limiter:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov ebx, edi
        movss xmm1, dword[marble_LCPI63_0]
        divss xmm1, xmm0
        movaps xmm0, xmm1
        call rs_sgen_func_normalize
        movss xmm4, dword[marble_LCPI63_0]
        movsxd rax, dword[rs_sgen_reg]
        test rax, rax
        jle marble_LBB63_3
        mov rcx, qword[rs_sgen_reg+8]
        imul ebx, eax
        movss xmm0, dword[marble_LCPI63_1]
        align 16, 0x90
marble_LBB63_2:
        movsxd rbx, ebx
        movss xmm1, dword[rcx + 4*rbx]
        movaps xmm2, xmm4
        minss xmm2, xmm1
        cmpltss xmm1, xmm0
        movaps xmm3, xmm1
        andnps xmm3, xmm2
        andps xmm1, xmm0
        orps xmm1, xmm3
        movss dword[rcx + 4*rbx], xmm1
        inc ebx
        dec rax
        jne marble_LBB63_2
marble_LBB63_3:
        add rsp, 8
        pop rbx
        pop rbp
        ret
        align 16, 0x90
rs_sgen_func_reverb:
        mov ecx, dword[rs_sgen_reg]
        test ecx, ecx
        setle al
        cmp edx, ecx
        setge sil
        or sil, al
        jne marble_LBB64_7
        push rbp
        mov rbp, rsp
        mov rax, qword[rs_sgen_reg+8]
        imul edi, ecx
        movsxd rsi, edx
        mov r8, rcx
        sub r8, rsi
        cmp rcx, r8
        cmovl r8, rcx
        xor ecx, ecx
        cmp r8, 2
        mov esi, 1
        cmovge rsi, r8
        jl marble_LBB64_4
        mov r8, 9223372036854775806
        and r8, rsi
        xor ecx, ecx
        mov r9d, edi
        align 16, 0x90
marble_LBB64_3:
        movsxd r9, r9d
        movss xmm1, dword[rax + 4*r9]
        mulss xmm1, xmm0
        lea r10d, [rdx + r9]
        movsxd r10, r10d
        addss xmm1, dword[rax + 4*r10]
        movss dword[rax + 4*r10], xmm1
        lea r10d, [r9 + 1]
        movsxd r10, r10d
        movss xmm1, dword[rax + 4*r10]
        mulss xmm1, xmm0
        lea r10d, [rdx + r9 + 1]
        movsxd r10, r10d
        addss xmm1, dword[rax + 4*r10]
        movss dword[rax + 4*r10], xmm1
        add rcx, 2
        add r9d, 2
        cmp r8, rcx
        jne marble_LBB64_3
marble_LBB64_4:
        test sil, 1
        je marble_LBB64_6
        add edx, edi
        add edi, ecx
        movsxd rsi, edi
        mulss xmm0, dword[rax + 4*rsi]
        add edx, ecx
        movsxd rcx, edx
        addss xmm0, dword[rax + 4*rcx]
        movss dword[rax + 4*rcx], xmm0
marble_LBB64_6:
        pop rbp
marble_LBB64_7:
        ret
        align 8
marble_LCPI65_0:
        dq 0x3ff0000000000000
marble_LCPI65_1:
        dq 0x3f50624dd2f1a9fc
        align 16, 0x90
rs_sgen_func_lowpass:
        mov eax, dword[rs_sgen_reg]
        test eax, eax
        jle marble_LBB65_7
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        sub rsp, 24
        mov r14d, edi
        mov rcx, qword[rs_sgen_reg+8]
        mov edx, eax
        imul edx, edi
        movsxd rdx, edx
        mov dword[rcx + 4*rdx], 0
        cmp eax, 1
        jne marble_LBB65_2
marble_LBB65_6:
        add rsp, 24
        pop rbx
        pop r14
        pop r15
        pop rbp
marble_LBB65_7:
        ret
marble_LBB65_2:
        mov ebx, esi
        cvtss2sd xmm4, xmm0
        xorps xmm0, xmm0
        cvtss2sd xmm0, xmm2
        movsd qword[rbp - 40], xmm0
        mov r15d, 1
        movsd xmm5, qword[marble_LCPI65_0]
        movsd xmm6, qword[marble_LCPI65_1]
        movss dword[rbp - 28], xmm1
        movsd qword[rbp - 48], xmm4
        jmp marble_LBB65_3
        align 16, 0x90
marble_LBB65_5:
        mov edx, eax
        imul edx, ebx
        add edx, r15d
        movsxd rdx, edx
        xorps xmm0, xmm0
        cvtss2sd xmm0, xmm2
        mulss xmm2, dword[rcx + 4*rdx]
        xorps xmm3, xmm3
        cvtss2sd xmm3, xmm2
        movapd xmm2, xmm5
        subsd xmm2, xmm0
        mov edx, eax
        imul edx, r14d
        lea esi, [r15 + rdx]
        add edx, r15d
        dec edx
        movsxd rdx, edx
        movss xmm0, dword[rcx + 4*rdx]
        cvtss2sd xmm0, xmm0
        mulsd xmm0, xmm2
        addsd xmm0, xmm3
        cvtsd2ss xmm0, xmm0
        movsxd rdx, esi
        movss dword[rcx + 4*rdx], xmm0
        inc r15d
        cmp r15d, eax
        jge marble_LBB65_6
marble_LBB65_3:
        xorps xmm0, xmm0
        cvtsi2ss xmm0, r15d
        xorps xmm2, xmm2
        cvtsi2ss xmm2, eax
        divss xmm0, xmm2
        xorps xmm3, xmm3
        cvtss2sd xmm3, xmm0
        movapd xmm2, xmm5
        subsd xmm2, xmm3
        mulsd xmm2, xmm4
        mulss xmm0, xmm1
        cvtss2sd xmm0, xmm0
        addsd xmm0, xmm2
        cvtsd2ss xmm0, xmm0
        cvtss2sd xmm0, xmm0
        xorpd xmm2, xmm2
        ucomisd xmm6, xmm0
        ja marble_LBB65_5
        call marble_log
        mulsd xmm0, qword[rbp - 40]
        call exp
        movsd xmm6, qword[marble_LCPI65_1]
        movsd xmm5, qword[marble_LCPI65_0]
        movsd xmm4, qword[rbp - 48]
        movss xmm1, dword[rbp - 28]
        xorps xmm2, xmm2
        cvtsd2ss xmm2, xmm0
        mov rcx, qword[rs_sgen_reg+8]
        mov eax, dword[rs_sgen_reg]
        jmp marble_LBB65_5
        align 8
marble_LCPI66_0:
        dq 0x3ff0000000000000
marble_LCPI66_1:
        dq 0x3f50624dd2f1a9fc
        align 16, 0x90
rs_sgen_func_highpass:
        mov eax, dword[rs_sgen_reg]
        test eax, eax
        jle marble_LBB66_7
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        sub rsp, 24
        mov r14d, edi
        mov rcx, qword[rs_sgen_reg+8]
        mov edx, eax
        imul edx, edi
        movsxd rdx, edx
        mov dword[rcx + 4*rdx], 0
        cmp eax, 1
        jne marble_LBB66_2
marble_LBB66_6:
        add rsp, 24
        pop rbx
        pop r14
        pop r15
        pop rbp
marble_LBB66_7:
        ret
marble_LBB66_2:
        mov ebx, esi
        cvtss2sd xmm4, xmm0
        xorps xmm0, xmm0
        cvtss2sd xmm0, xmm2
        movsd qword[rbp - 40], xmm0
        mov r15d, 1
        movsd xmm5, qword[marble_LCPI66_0]
        movsd xmm6, qword[marble_LCPI66_1]
        movss dword[rbp - 28], xmm1
        movsd qword[rbp - 48], xmm4
        jmp marble_LBB66_3
        align 16, 0x90
marble_LBB66_5:
        mov edx, eax
        imul edx, r14d
        lea esi, [r15 + rdx]
        add edx, r15d
        dec edx
        movsxd rdx, edx
        movss xmm0, dword[rcx + 4*rdx]
        mov edx, eax
        imul edx, ebx
        lea edi, [r15 + rdx]
        movsxd rdi, edi
        addss xmm0, dword[rcx + 4*rdi]
        add edx, r15d
        dec edx
        movsxd rdx, edx
        subss xmm0, dword[rcx + 4*rdx]
        mulss xmm0, xmm2
        movsxd rdx, esi
        movss dword[rcx + 4*rdx], xmm0
        inc r15d
        cmp r15d, eax
        jge marble_LBB66_6
marble_LBB66_3:
        xorps xmm0, xmm0
        cvtsi2ss xmm0, r15d
        xorps xmm2, xmm2
        cvtsi2ss xmm2, eax
        divss xmm0, xmm2
        xorps xmm3, xmm3
        cvtss2sd xmm3, xmm0
        movapd xmm2, xmm5
        subsd xmm2, xmm3
        mulsd xmm2, xmm4
        mulss xmm0, xmm1
        cvtss2sd xmm0, xmm0
        addsd xmm0, xmm2
        cvtsd2ss xmm0, xmm0
        cvtss2sd xmm0, xmm0
        xorpd xmm2, xmm2
        ucomisd xmm6, xmm0
        ja marble_LBB66_5
        call marble_log
        mulsd xmm0, qword[rbp - 40]
        call exp
        movsd xmm6, qword[marble_LCPI66_1]
        movsd xmm5, qword[marble_LCPI66_0]
        movsd xmm4, qword[rbp - 48]
        movss xmm1, dword[rbp - 28]
        xorps xmm2, xmm2
        cvtsd2ss xmm2, xmm0
        mov rcx, qword[rs_sgen_reg+8]
        mov eax, dword[rs_sgen_reg]
        jmp marble_LBB66_5
        align 4
marble_LCPI67_0:
        dd 0x46ac4400
marble_LCPI67_1:
        dd 0x472c4400
        align 8
marble_LCPI67_2:
        dq 0x401921fb54442d18
        align 16, 0x90
rs_sgen_func_phaser:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        sub rsp, 24
        movss dword[rbp - 48], xmm5
        movss dword[rbp - 44], xmm4
        movss dword[rbp - 40], xmm3
        movss dword[rbp - 36], xmm2
        movss dword[rbp - 32], xmm1
        movss dword[rbp - 28], xmm0
        mov ebx, esi
        mov r14d, edi
        lea rdi, [phaser_alps_a1]
        xor r15d, r15d
        xor esi, esi
        mov edx, 24
        call memset
        lea rdi, [phaser_alps_zm1]
        xor esi, esi
        mov edx, 24
        call memset
        mov dword[phaser_sample_rate], 1194083328
        movss xmm0, dword[rbp - 28]
        movss dword[phaser_fb], xmm0
        movss xmm0, dword[rbp - 32]
        movss dword[phaser_lfoPhase], xmm0
        movss xmm0, dword[rbp - 36]
        movss dword[phaser_depth], xmm0
        mov dword[phaser_zm1], 0
        movss xmm0, dword[marble_LCPI67_0]
        movss xmm1, dword[rbp - 40]
        divss xmm1, xmm0
        movss dword[phaser_dmin], xmm1
        movss xmm1, dword[rbp - 44]
        divss xmm1, xmm0
        movss dword[phaser_dmax], xmm1
        movss xmm0, dword[rbp - 48]
        divss xmm0, dword[marble_LCPI67_1]
        cvtss2sd xmm0, xmm0
        mulsd xmm0, qword[marble_LCPI67_2]
        cvtsd2ss xmm0, xmm0
        movss dword[phaser_lfoInc], xmm0
        mov esi, dword[rs_sgen_reg]
        lea eax, [rsi + 12]
        test eax, eax
        jle marble_LBB67_3
        mov rcx, qword[rs_sgen_reg+8]
        align 16, 0x90
marble_LBB67_2:
        mov r8d, esi
        imul r8d, ebx
        mov eax, r15d
        cdq
        idiv esi
        mov edi, edx
        add r8d, edx
        movsxd rax, r8d
        movss xmm0, dword[rcx + 4*rax]
        call phaser_update_sample
        mov rcx, qword[rs_sgen_reg+8]
        mov esi, dword[rs_sgen_reg]
        mov edi, esi
        imul edi, r14d
        mov eax, r15d
        cdq
        idiv esi
        add edx, edi
        movsxd rax, edx
        movss dword[rcx + 4*rax], xmm0
        inc r15d
        lea eax, [rsi + 12]
        cmp r15d, eax
        jl marble_LBB67_2
marble_LBB67_3:
        add rsp, 24
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
        align 16, 0x90
rs_sgen_func_shift:
        movsxd r10, dword[rs_sgen_reg]
        test r10, r10
        jle marble_LBB68_7
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov r9, qword[rs_sgen_reg+8]
        imul esi, r10d
        mov ecx, r10d
        shr ecx, 1
        imul edi, r10d
        xor r11d, r11d
        cmp r10d, 1
        je marble_LBB68_4
        mov ebx, r10d
        and ebx, 2147483646
        xor r11d, r11d
        mov r14d, edi
        mov r8d, ecx
        align 16, 0x90
marble_LBB68_3:
        mov eax, r8d
        cdq
        idiv r10d
        add edx, esi
        movsxd rax, edx
        movss xmm0, dword[r9 + 4*rax]
        movsxd r14, r14d
        movss dword[r9 + 4*r14], xmm0
        lea eax, [r8 + 1]
        cdq
        idiv r10d
        add edx, esi
        movsxd rax, edx
        movss xmm0, dword[r9 + 4*rax]
        lea eax, [r14 + 1]
        cdqe
        movss dword[r9 + 4*rax], xmm0
        add r11, 2
        add r8d, 2
        add r14d, 2
        cmp rbx, r11
        jne marble_LBB68_3
marble_LBB68_4:
        test r10b, 1
        je marble_LBB68_6
        add ecx, r11d
        mov eax, ecx
        cdq
        idiv r10d
        add edx, esi
        movsxd rax, edx
        movss xmm0, dword[r9 + 4*rax]
        add edi, r11d
        movsxd rax, edi
        movss dword[r9 + 4*rax], xmm0
marble_LBB68_6:
        pop rbx
        pop r14
        pop rbp
marble_LBB68_7:
        ret
        align 16, 0x90
rs_gen_func_mult_add_value:
        movsxd rcx, dword[rs_gen_reg+4]
        test rcx, rcx
        jle marble_LBB69_7
        push rbp
        mov rbp, rsp
        mov rax, qword[rs_gen_reg+16]
        imul esi, ecx
        imul edi, ecx
        xor edx, edx
        cmp ecx, 1
        je marble_LBB69_4
        mov r8d, ecx
        and r8d, 2147483646
        xor edx, edx
        mov r9d, edi
        mov r10d, esi
        align 16, 0x90
marble_LBB69_3:
        movsxd r10, r10d
        movss xmm2, dword[rax + 4*r10]
        mulss xmm2, xmm0
        addss xmm2, xmm1
        movsxd r9, r9d
        movss dword[rax + 4*r9], xmm2
        lea r11d, [r10 + 1]
        movsxd r11, r11d
        movss xmm2, dword[rax + 4*r11]
        mulss xmm2, xmm0
        addss xmm2, xmm1
        lea r11d, [r9 + 1]
        movsxd r11, r11d
        movss dword[rax + 4*r11], xmm2
        add rdx, 2
        add r10d, 2
        add r9d, 2
        cmp r8, rdx
        jne marble_LBB69_3
marble_LBB69_4:
        test cl, 1
        je marble_LBB69_6
        add esi, edx
        movsxd rcx, esi
        mulss xmm0, dword[rax + 4*rcx]
        addss xmm1, xmm0
        add edi, edx
        movsxd rcx, edi
        movss dword[rax + 4*rcx], xmm1
marble_LBB69_6:
        pop rbp
marble_LBB69_7:
        ret
        align 8
marble_LCPI70_0:
        dq 0x3fe0000000000000
marble_LCPI70_1:
        dq 0x3fb999999999999a
        align 4
marble_LCPI70_2:
        dd 0x7fc00000
marble_LCPI70_3:
        dd 0x3f800000
        align 16, 0x90
rs_gen_func_perlin:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 72
        mov dword[rbp - 44], edi
        movsxd r12, dword[rs_gen_reg]
        movss dword[rs_perlin_conf], xmm0
        mov dword[rs_perlin_conf+4], esi
        movss dword[rs_perlin_conf+8], xmm1
        movss dword[rs_perlin_conf+12], xmm2
        cvtss2sd xmm0, xmm0
        addsd xmm0, qword[marble_LCPI70_0]
        mov dword[rs_perlin_conf+20], r12d
        cvttpd2dq xmm0, xmm0
        cvtdq2ps xmm0, xmm0
        cvtss2sd xmm0, xmm0
        addsd xmm0, qword[marble_LCPI70_1]
        cvttsd2si eax, xmm0
        mov dword[rs_perlin_conf+16], eax
        test r12, r12
        jle marble_LBB70_15
        mov r13d, esi
        xorps xmm2, xmm2
        cvtsi2ss xmm2, r12d
        mov rax, qword[rs_gen_reg+16]
        mov qword[rbp - 104], rax
        mov eax, dword[rbp - 44]
        imul eax, dword[rs_gen_reg+4]
        mov dword[rbp - 44], eax
        mov eax, esi
        and eax, 7
        mov dword[rbp - 52], eax
        mov eax, esi
        and eax, 2147483640
        mov dword[rbp - 56], eax
        xor r14d, r14d
        movss xmm1, dword[marble_LCPI70_3]
        movss dword[rbp - 64], xmm2
        jmp marble_LBB70_2
        align 16, 0x90
marble_LBB70_14:
        mov r14, qword[rbp - 96]
        inc r14d
        cmp r14d, r12d
        je marble_LBB70_15
marble_LBB70_2:
        xorps xmm3, xmm3
        cvtsi2ss xmm3, r14d
        mov qword[rbp - 96], r14
        imul r14d, r12d
        add r14d, dword[rbp - 44]
        xor r15d, r15d
        movss dword[rbp - 68], xmm3
        jmp marble_LBB70_3
        align 16, 0x90
marble_LBB70_13:
        lea eax, [r14 + r15]
        cdqe
        mov rdx, qword[rbp - 104]
        movss dword[rdx + 4*rax], xmm0
        inc r15
        cmp r15, r12
        je marble_LBB70_14
marble_LBB70_3:
        movss xmm0, dword[marble_LCPI70_2]
        test r13d, r13d
        jle marble_LBB70_13
        xorps xmm4, xmm4
        movss xmm5, dword[rs_perlin_conf+8]
        movaps xmm0, xmm1
        cmp r13d, 8
        jb marble_LBB70_7
        mov eax, dword[rbp - 56]
        movaps xmm0, xmm1
        align 16, 0x90
marble_LBB70_6:
        addss xmm4, xmm0
        mulss xmm0, xmm5
        addss xmm4, xmm0
        mulss xmm0, xmm5
        addss xmm4, xmm0
        mulss xmm0, xmm5
        addss xmm4, xmm0
        mulss xmm0, xmm5
        addss xmm4, xmm0
        mulss xmm0, xmm5
        addss xmm4, xmm0
        mulss xmm0, xmm5
        addss xmm4, xmm0
        mulss xmm0, xmm5
        addss xmm4, xmm0
        mulss xmm0, xmm5
        add eax, -8
        jne marble_LBB70_6
marble_LBB70_7:
        cmp dword[rbp - 52], 0
        je marble_LBB70_10
        mov eax, dword[rbp - 52]
        align 16, 0x90
marble_LBB70_9:
        addss xmm4, xmm0
        mulss xmm0, xmm5
        dec eax
        jne marble_LBB70_9
marble_LBB70_10:
        movss dword[rbp - 60], xmm4
        xorps xmm0, xmm0
        cvtsi2ss xmm0, r15d
        movss dword[rbp - 76], xmm0
        movss xmm4, dword[rs_perlin_conf]
        xorps xmm0, xmm0
        movss xmm6, dword[rs_perlin_conf+12]
        movss dword[rbp - 72], xmm6
        mov ebx, r13d
        movaps xmm6, xmm1
        movss dword[rbp - 80], xmm5
        align 16, 0x90
marble_LBB70_11:
        movss dword[rbp - 84], xmm6
        movss dword[rbp - 88], xmm4
        movss dword[rbp - 48], xmm0
        movaps xmm0, xmm4
        mulss xmm0, dword[rbp - 76]
        divss xmm0, xmm2
        movss xmm5, dword[rbp - 72]
        addss xmm0, xmm5
        movaps xmm1, xmm4
        mulss xmm1, xmm3
        divss xmm1, xmm2
        addss xmm1, xmm5
        call rs_perlin_noise
        movss xmm6, dword[rbp - 84]
        movss xmm4, dword[rbp - 88]
        movss xmm5, dword[rbp - 80]
        movss xmm3, dword[rbp - 68]
        movss xmm2, dword[rbp - 64]
        mulss xmm0, xmm6
        movss xmm1, dword[rbp - 48]
        addss xmm1, xmm0
        movss dword[rbp - 48], xmm1
        movss xmm0, dword[rbp - 48]
        mulss xmm6, xmm5
        addss xmm4, xmm4
        dec ebx
        jne marble_LBB70_11
        divss xmm0, dword[rbp - 60]
        cvtss2sd xmm0, xmm0
        movsd xmm1, qword[marble_LCPI70_0]
        mulsd xmm0, xmm1
        addsd xmm0, xmm1
        cvtsd2ss xmm0, xmm0
        movss xmm1, dword[marble_LCPI70_3]
        jmp marble_LBB70_13
marble_LBB70_15:
        add rsp, 72
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
        align 8
marble_LCPI71_0:
        dq 0x3fe0000000000000
marble_LCPI71_1:
        dq 0x3fb999999999999a
marble_LCPI71_4:
        dq 0xbe10000000000000
marble_LCPI71_5:
        dq 0x3ff0000000000000
        align 4
marble_LCPI71_2:
        dd 0x7fc00000
marble_LCPI71_3:
        dd 0x3f800000
        align 16, 0x90
rs_gen_func_quads:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        movsxd rax, dword[rs_gen_reg]
        movss dword[rs_perlin_conf], xmm0
        mov dword[rs_perlin_conf+4], esi
        movss dword[rs_perlin_conf+8], xmm1
        movss dword[rs_perlin_conf+12], xmm2
        cvtss2sd xmm0, xmm0
        addsd xmm0, qword[marble_LCPI71_0]
        mov dword[rs_perlin_conf+20], eax
        cvttpd2dq xmm0, xmm0
        cvtdq2ps xmm0, xmm0
        cvtss2sd xmm0, xmm0
        addsd xmm0, qword[marble_LCPI71_1]
        cvttsd2si ecx, xmm0
        mov dword[rs_perlin_conf+16], ecx
        test rax, rax
        jle marble_LBB71_15
        xorps xmm0, xmm0
        cvtsi2ss xmm0, eax
        mov rcx, qword[rs_gen_reg+16]
        imul edi, dword[rs_gen_reg+4]
        mov edx, esi
        and edx, 7
        mov r8d, esi
        and r8d, 2147483640
        xor r9d, r9d
        movss xmm1, dword[marble_LCPI71_2]
        movss xmm2, dword[marble_LCPI71_3]
        movsd xmm3, qword[marble_LCPI71_4]
        movsd xmm4, qword[marble_LCPI71_5]
        movsd xmm5, qword[marble_LCPI71_0]
        jmp marble_LBB71_2
        align 16, 0x90
marble_LBB71_14:
        inc r9d
        cmp r9d, eax
        je marble_LBB71_15
marble_LBB71_2:
        xorps xmm6, xmm6
        cvtsi2ss xmm6, r9d
        mov r10d, r9d
        imul r10d, eax
        add r10d, edi
        xor r11d, r11d
        jmp marble_LBB71_3
        align 16, 0x90
marble_LBB71_13:
        lea ebx, [r10 + r11]
        movsxd rbx, ebx
        movss dword[rcx + 4*rbx], xmm7
        inc r11
        cmp r11, rax
        je marble_LBB71_14
marble_LBB71_3:
        movaps xmm7, xmm1
        test esi, esi
        jle marble_LBB71_13
        xorps xmm7, xmm7
        movss xmm8, dword[rs_perlin_conf+8]
        movaps xmm9, xmm2
        cmp esi, 8
        jb marble_LBB71_7
        mov ebx, r8d
        movaps xmm9, xmm2
        align 16, 0x90
marble_LBB71_6:
        addss xmm7, xmm9
        mulss xmm9, xmm8
        addss xmm7, xmm9
        mulss xmm9, xmm8
        addss xmm7, xmm9
        mulss xmm9, xmm8
        addss xmm7, xmm9
        mulss xmm9, xmm8
        addss xmm7, xmm9
        mulss xmm9, xmm8
        addss xmm7, xmm9
        mulss xmm9, xmm8
        addss xmm7, xmm9
        mulss xmm9, xmm8
        addss xmm7, xmm9
        mulss xmm9, xmm8
        add ebx, -8
        jne marble_LBB71_6
marble_LBB71_7:
        test edx, edx
        je marble_LBB71_10
        mov ebx, edx
        align 16, 0x90
marble_LBB71_9:
        addss xmm7, xmm9
        mulss xmm9, xmm8
        dec ebx
        jne marble_LBB71_9
marble_LBB71_10:
        xorps xmm10, xmm10
        cvtsi2ss xmm10, r11d
        movss xmm11, dword[rs_perlin_conf]
        xorps xmm9, xmm9
        movss xmm12, dword[rs_perlin_conf+12]
        mov ebx, esi
        movaps xmm13, xmm2
        align 16, 0x90
marble_LBB71_11:
        movaps xmm14, xmm11
        movaps xmm15, xmm11
        mulss xmm15, xmm6
        mulss xmm14, xmm10
        divss xmm15, xmm0
        addss xmm15, xmm12
        cvttss2si r14d, xmm15
        divss xmm14, xmm0
        addss xmm14, xmm12
        cvttss2si r15d, xmm14
        imul r14d, r14d, 285
        add r14d, r15d
        mov r15d, r14d
        shl r15d, 13
        xor r15d, r14d
        mov r14d, r15d
        imul r14d, r15d
        imul r14d, r14d, 15731
        add r14d, 789221
        imul r14d, r15d
        add r14d, 1376312589
        and r14d, 2147483647
        xorps xmm14, xmm14
        cvtsi2ss xmm14, r14d
        cvtss2sd xmm14, xmm14
        mulsd xmm14, xmm3
        addsd xmm14, xmm4
        cvtsd2ss xmm14, xmm14
        mulss xmm14, xmm13
        addss xmm9, xmm14
        mulss xmm13, xmm8
        addss xmm11, xmm11
        dec ebx
        jne marble_LBB71_11
        divss xmm9, xmm7
        xorps xmm7, xmm7
        cvtss2sd xmm7, xmm9
        mulsd xmm7, xmm5
        addsd xmm7, xmm5
        cvtsd2ss xmm7, xmm7
        jmp marble_LBB71_13
marble_LBB71_15:
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
        align 8
marble_LCPI72_0:
        dq 0x3e10000000000000
marble_LCPI72_1:
        dq 0x3ff0000000000000
marble_LCPI72_2:
        dq 0x3fe0000000000000
marble_LCPI72_4:
        dq 0x3f50624dd2f1a9fc
marble_LCPI72_5:
        dd 0xbf800000
        dd 0x3f800000
        align 16
marble_LCPI72_3:
        dq 0x8000000000000000
        dq 0x8000000000000000
        align 16, 0x90
rs_gen_func_cell:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 104
        movss dword[rbp - 68], xmm4
        movss dword[rbp - 64], xmm2
        movss dword[rbp - 108], xmm0
        mov dword[rbp - 100], edi
        mov r9d, edx
        mov r10, rsp
        lea rax, [4*r9 + 15]
        and rax, -16
        sub r10, rax
        mov rsp, r10
        mov r11, rsp
        sub r11, rax
        mov rsp, r11
        mov eax, dword[rs_gen_reg]
        mov dword[rbp - 48], eax
        test rcx, rcx
        mov qword[rbp - 96], r9
        mov qword[rbp - 88], r10
        mov qword[rbp - 80], r11
        mov dword[rbp - 104], edx
        je marble_LBB72_4
        test edx, edx
        jle marble_LBB72_7
        movss xmm0, dword[rs_gen_reg+12]
        lea rax, [r9 + r9]
        xor edx, edx
        align 16, 0x90
marble_LBB72_3:
        movsxd rdi, edx
        movsx r8d, word[rcx + 2*rdi]
        xorps xmm2, xmm2
        cvtsi2ss xmm2, r8d
        mulss xmm2, xmm0
        cvttss2si r8d, xmm2
        mov dword[r10 + 2*rdx], r8d
        movsx edi, word[rcx + 2*rdi + 2]
        xorps xmm2, xmm2
        cvtsi2ss xmm2, edi
        mulss xmm2, xmm0
        cvttss2si edi, xmm2
        mov dword[r11 + 2*rdx], edi
        add rdx, 2
        cmp rax, rdx
        jne marble_LBB72_3
        jmp marble_LBB72_7
marble_LBB72_4:
        test edx, edx
        jle marble_LBB72_7
        imul eax, esi, 285
        xorps xmm0, xmm0
        cvtsi2sd xmm0, dword[rbp - 48]
        imul edx, esi, 2334720
        xor edi, edi
        movsd xmm2, qword[marble_LCPI72_0]
        movsd xmm4, qword[marble_LCPI72_1]
        movsd xmm6, qword[marble_LCPI72_2]
        align 16, 0x90
marble_LBB72_6:
        mov r9d, edx
        xor r9d, eax
        mov r8d, r9d
        imul r8d, r9d
        imul r8d, r8d, 15731
        lea r10d, [rax + 28500]
        lea r11d, [rdx + 233472000]
        add r8d, 789221
        xor r11d, r10d
        mov r10d, r11d
        imul r10d, r11d
        imul r8d, r9d
        imul r9d, r10d, 15731
        mov r10, qword[rbp - 88]
        add r9d, 789221
        imul r9d, r11d
        mov r11, qword[rbp - 80]
        add r8d, 1376312589
        and r8d, 2147483647
        xorps xmm7, xmm7
        cvtsi2ss xmm7, r8d
        add r9d, 1376312589
        and r9d, 2147483647
        cvtss2sd xmm7, xmm7
        xorps xmm8, xmm8
        cvtsi2ss xmm8, r9d
        mov r9, qword[rbp - 96]
        mulsd xmm7, xmm2
        movapd xmm9, xmm4
        cvtss2sd xmm8, xmm8
        subsd xmm9, xmm7
        mulsd xmm8, xmm2
        movapd xmm7, xmm4
        cvtsd2ss xmm9, xmm9
        subsd xmm7, xmm8
        xorps xmm8, xmm8
        cvtss2sd xmm8, xmm9
        mulsd xmm8, xmm6
        addsd xmm8, xmm6
        cvtsd2ss xmm7, xmm7
        mulsd xmm8, xmm0
        cvtss2sd xmm7, xmm7
        cvttsd2si r8d, xmm8
        mulsd xmm7, xmm6
        addsd xmm7, xmm6
        mov dword[r10 + 4*rdi], r8d
        mulsd xmm7, xmm0
        cvttsd2si r8d, xmm7
        mov dword[r11 + 4*rdi], r8d
        inc rdi
        inc eax
        add edx, 8192
        cmp r9, rdi
        jne marble_LBB72_6
marble_LBB72_7:
        test rcx, rcx
        sete al
        test esi, esi
        sete byte[rbp - 41]
        mov r8d, dword[rbp - 48]
        test r8d, r8d
        jle marble_LBB72_38
        or byte[rbp - 41], al
        mov eax, r8d
        imul eax, r8d
        mov dword[rbp - 60], eax
        mov ebx, r8d
        xorps xmm0, xmm0
        cvtss2sd xmm0, xmm1
        movsd qword[rbp - 136], xmm0
        xorps xmm0, xmm0
        cvtss2sd xmm0, xmm3
        movsd qword[rbp - 128], xmm0
        shr ebx, 1
        xorps xmm0, xmm0
        cvtss2sd xmm0, xmm5
        movsd qword[rbp - 120], xmm0
        xor r12d, r12d
        jmp marble_LBB72_9
        align 16, 0x90
marble_LBB72_37:
        inc r12d
        cmp r12d, r8d
        je marble_LBB72_38
marble_LBB72_9:
        mov eax, r12d
        imul eax, r8d
        mov qword[rbp - 144], rax
        xor r13d, r13d
        jmp marble_LBB72_10
        align 16, 0x90
marble_LBB72_35:
        xor eax, eax
        ucomiss xmm4, xmm2
        setae al
        lea rcx, [marble_LCPI72_5]
        movss xmm0, dword[rcx + 4*rax]
        cvtss2sd xmm0, xmm0
        mulsd xmm0, xmm1
        cvtsd2ss xmm0, xmm0
        mulss xmm0, dword[rbp - 68]
        movss xmm1, dword[rbp - 52]
        addss xmm1, xmm0
        mov r9, qword[rbp - 96]
        mov r10, qword[rbp - 88]
        mov r11, qword[rbp - 80]
        mov r8d, dword[rbp - 48]
marble_LBB72_36:
        mov rax, qword[rs_gen_reg+16]
        mov ecx, dword[rs_gen_reg+4]
        imul ecx, dword[rbp - 100]
        mov rdx, qword[rbp - 144]
        add edx, r13d
        add ecx, edx
        movsxd rcx, ecx
        movss dword[rax + 4*rcx], xmm1
        inc r13d
        cmp r13d, r8d
        je marble_LBB72_37
marble_LBB72_10:
        mov r14d, dword[rbp - 60]
        mov esi, r14d
        mov r15d, r14d
        cmp dword[rbp - 104], 0
        jle marble_LBB72_20
        xor eax, eax
        mov ecx, dword[rbp - 60]
        mov r14d, ecx
        mov r15d, ecx
        jmp marble_LBB72_12
        align 16, 0x90
marble_LBB72_15:
        mov esi, edx
marble_LBB72_19:
        mov r14d, r15d
        mov r15d, ecx
        inc rax
        mov ecx, esi
        cmp r9, rax
        je marble_LBB72_20
marble_LBB72_12:
        mov edx, r13d
        sub edx, dword[r10 + 4*rax]
        mov esi, edx
        neg esi
        cmovs esi, edx
        mov edi, r12d
        sub edi, dword[r11 + 4*rax]
        mov edx, edi
        neg edx
        cmovs edx, edi
        cmp byte[rbp - 41], 0
        je marble_LBB72_14
        mov edi, r8d
        sub edi, esi
        cmp esi, ebx
        cmovg esi, edi
        mov edi, r8d
        sub edi, edx
        cmp edx, ebx
        cmovg edx, edi
marble_LBB72_14:
        imul esi, esi
        imul edx, edx
        add edx, esi
        cmp edx, ecx
        jl marble_LBB72_15
        cmp edx, r15d
        jge marble_LBB72_18
        mov esi, ecx
        mov ecx, edx
        jmp marble_LBB72_19
        align 16, 0x90
marble_LBB72_18:
        cmp edx, r14d
        cmovl r14d, edx
        mov esi, ecx
        mov ecx, r15d
        mov r15d, r14d
        jmp marble_LBB72_19
        align 16, 0x90
marble_LBB72_20:
        xorps xmm0, xmm0
        cvtsi2ss xmm0, esi
        call sqrtf
        movaps xmm4, xmm0
        cvtss2sd xmm0, xmm0
        xorps xmm2, xmm2
        ucomiss xmm4, xmm2
        ja marble_LBB72_22
        xorps xmm0, dqword[marble_LCPI72_3]
marble_LBB72_22:
        xorps xmm1, xmm1
        movsd xmm3, qword[marble_LCPI72_4]
        ucomisd xmm3, xmm0
        ja marble_LBB72_24
        movss dword[rbp - 52], xmm4
        call marble_log
        mulsd xmm0, qword[rbp - 136]
        call exp
        movss xmm4, dword[rbp - 52]
        xorps xmm2, xmm2
        movapd xmm1, xmm0
marble_LBB72_24:
        xor eax, eax
        ucomiss xmm4, xmm2
        setae al
        movss xmm0, dword[rbp - 64]
        ucomiss xmm0, xmm2
        lea rcx, [marble_LCPI72_5]
        movss xmm0, dword[rcx + 4*rax]
        cvtss2sd xmm0, xmm0
        mulsd xmm0, xmm1
        xorps xmm1, xmm1
        cvtsd2ss xmm1, xmm0
        mulss xmm1, dword[rbp - 108]
        jne marble_LBB72_25
        jnp marble_LBB72_30
marble_LBB72_25:
        movss dword[rbp - 52], xmm1
        xorps xmm0, xmm0
        cvtsi2ss xmm0, r15d
        call sqrtf
        xorps xmm2, xmm2
        movaps xmm4, xmm0
        cvtss2sd xmm0, xmm0
        ucomiss xmm4, xmm2
        ja marble_LBB72_27
        xorps xmm0, dqword[marble_LCPI72_3]
marble_LBB72_27:
        xorps xmm1, xmm1
        movsd xmm3, qword[marble_LCPI72_4]
        ucomisd xmm3, xmm0
        ja marble_LBB72_29
        movss dword[rbp - 56], xmm4
        call marble_log
        mulsd xmm0, qword[rbp - 128]
        call exp
        movss xmm4, dword[rbp - 56]
        xorps xmm2, xmm2
        movapd xmm1, xmm0
marble_LBB72_29:
        xor eax, eax
        ucomiss xmm4, xmm2
        setae al
        lea rcx, [marble_LCPI72_5]
        movss xmm0, dword[rcx + 4*rax]
        cvtss2sd xmm0, xmm0
        mulsd xmm0, xmm1
        cvtsd2ss xmm0, xmm0
        mulss xmm0, dword[rbp - 64]
        movss xmm1, dword[rbp - 52]
        addss xmm1, xmm0
marble_LBB72_30:
        mov r9, qword[rbp - 96]
        mov r10, qword[rbp - 88]
        mov r11, qword[rbp - 80]
        mov r8d, dword[rbp - 48]
        movss xmm0, dword[rbp - 68]
        ucomiss xmm0, xmm2
        jne marble_LBB72_31
        jnp marble_LBB72_36
marble_LBB72_31:
        movss dword[rbp - 52], xmm1
        xorps xmm0, xmm0
        cvtsi2ss xmm0, r14d
        call sqrtf
        xorps xmm2, xmm2
        movaps xmm4, xmm0
        cvtss2sd xmm0, xmm0
        ucomiss xmm4, xmm2
        ja marble_LBB72_33
        xorps xmm0, dqword[marble_LCPI72_3]
marble_LBB72_33:
        xorps xmm1, xmm1
        movsd xmm3, qword[marble_LCPI72_4]
        ucomisd xmm3, xmm0
        ja marble_LBB72_35
        movss dword[rbp - 56], xmm4
        call marble_log
        mulsd xmm0, qword[rbp - 120]
        call exp
        movss xmm4, dword[rbp - 56]
        xorps xmm2, xmm2
        movapd xmm1, xmm0
        jmp marble_LBB72_35
marble_LBB72_38:
        lea rsp, [rbp - 40]
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
        align 8
marble_LCPI73_0:
        dq 0xbfe0000000000000
        align 16, 0x90
rs_gen_func_adr:
        mov r10d, dword[rs_gen_reg]
        test r10d, r10d
        jle marble_LBB73_6
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        mov r8d, edx
        cvtss2sd xmm1, xmm1
        mov r11, qword[rs_gen_reg+16]
        mov eax, dword[rs_gen_reg+4]
        imul r8d, eax
        cvtsi2sd xmm2, r10d
        imul ecx, eax
        imul esi, eax
        imul edi, eax
        xor ebx, ebx
        movsd xmm3, qword[marble_LCPI73_0]
        align 16, 0x90
marble_LBB73_2:
        xorps xmm4, xmm4
        cvtsi2ss xmm4, ebx
        mulss xmm4, xmm0
        cvtss2sd xmm4, xmm4
        xor r14d, r14d
        align 16, 0x90
marble_LBB73_3:
        lea eax, [r8 + r14]
        xorps xmm5, xmm5
        cvtsi2ss xmm5, r14d
        cdqe
        movss xmm6, dword[r11 + 4*rax]
        cvtss2sd xmm6, xmm6
        mulss xmm5, xmm0
        addsd xmm6, xmm3
        cvtss2sd xmm5, xmm5
        mulsd xmm6, xmm1
        lea eax, [rcx + r14]
        cdqe
        mulsd xmm6, xmm2
        movss xmm7, dword[r11 + 4*rax]
        cvtss2sd xmm7, xmm7
        addsd xmm6, xmm5
        addsd xmm7, xmm3
        mulsd xmm7, xmm1
        cvttsd2si eax, xmm6
        mulsd xmm7, xmm2
        addsd xmm7, xmm4
        cvttsd2si r15d, xmm7
        movzx eax, ax
        xor edx, edx
        div r10d
        mov r9d, edx
        movzx eax, r15w
        xor edx, edx
        div r10d
        imul edx, r10d
        add r9d, esi
        add r9d, edx
        movsxd rax, r9d
        movss xmm5, dword[r11 + 4*rax]
        lea eax, [rdi + r14]
        cdqe
        movss dword[r11 + 4*rax], xmm5
        inc r14
        cmp r10, r14
        jne marble_LBB73_3
        inc ebx
        add rdi, r10
        add rcx, r10
        add r8, r10
        cmp ebx, r10d
        jne marble_LBB73_2
        pop rbx
        pop r14
        pop r15
        pop rbp
marble_LBB73_6:
        ret
        align 8
marble_LCPI74_0:
        dq 0x4060000000000000
marble_LCPI74_1:
        dq 0x3ee4f8b588e368f1
marble_LCPI74_4:
        dq 0x3fe0000000000000
        align 16
marble_LCPI74_2:
        dd 0x80000000
        dd 0x80000000
        dd 0x80000000
        dd 0x80000000
        align 4
marble_LCPI74_3:
        dd 0x3f800000
        align 16, 0x90
rs_gen_func_normalmap:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 136
        movss dword[rbp - 48], xmm0
        mov dword[rbp - 68], ecx
        mov dword[rbp - 64], edx
        mov dword[rbp - 60], esi
        mov dword[rbp - 56], edi
        mov r8d, dword[rs_gen_reg]
        test r8d, r8d
        jle marble_LBB74_10
        movss xmm0, dword[rbp - 48]
        cvtss2sd xmm0, xmm0
        movsd qword[rbp - 136], xmm0
        xor ebx, ebx
        jmp marble_LBB74_2
        align 16, 0x90
marble_LBB74_9:
        inc ebx
        cmp ebx, r8d
        jge marble_LBB74_10
marble_LBB74_2:
        test r8d, r8d
        jle marble_LBB74_9
        lea r14d, [rbx + 65534]
        lea eax, [rbx + 2]
        movzx r13d, ax
        movzx r15d, bx
        mov r9, qword[rs_gen_reg+16]
        xor r12d, r12d
        mov r10d, dword[rs_gen_reg+4]
        jmp marble_LBB74_4
        align 16, 0x90
marble_LBB74_8:
        movaps xmm4, dqword[rbp - 176]
        movaps xmm0, xmm4
        shufps xmm0, xmm4, 85
        movaps xmm8, xmm0
        mulss xmm8, xmm3
        movaps xmm6, xmm2
        shufps xmm6, xmm2, 85
        movss xmm7, dword[rbp - 44]
        movaps xmm1, xmm7
        mulss xmm1, xmm6
        subss xmm8, xmm1
        movaps dqword[rbp - 96], xmm8
        mulss xmm7, xmm2
        mulss xmm3, xmm4
        subss xmm7, xmm3
        movss dword[rbp - 44], xmm7
        mulss xmm6, xmm4
        mulss xmm0, xmm2
        subss xmm6, xmm0
        movaps dqword[rbp - 128], xmm6
        movss xmm0, dword[rbp - 48]
        mulss xmm5, xmm0
        mulss xmm5, xmm5
        movss xmm1, dword[rbp - 52]
        mulss xmm1, xmm0
        mulss xmm1, xmm1
        addss xmm1, xmm5
        movss xmm0, dword[marble_LCPI74_3]
        subss xmm0, xmm1
        call sqrtf
        movaps xmm0, dqword[rbp - 96]
        cvtss2sd xmm0, xmm0
        movsd xmm1, qword[marble_LCPI74_4]
        mulsd xmm0, xmm1
        addsd xmm0, xmm1
        cvtsd2ss xmm0, xmm0
        mov r9, qword[rs_gen_reg+16]
        mov r10d, dword[rs_gen_reg+4]
        mov ecx, r10d
        imul ecx, dword[rbp - 56]
        mov r8d, dword[rs_gen_reg]
        mov eax, ebx
        imul eax, r8d
        add ecx, eax
        add ecx, r12d
        movsxd rcx, ecx
        movss dword[r9 + 4*rcx], xmm0
        movss xmm0, dword[rbp - 44]
        cvtss2sd xmm0, xmm0
        mulsd xmm0, xmm1
        addsd xmm0, xmm1
        cvtsd2ss xmm0, xmm0
        mov ecx, r10d
        imul ecx, dword[rbp - 60]
        add ecx, eax
        add ecx, r12d
        movsxd rcx, ecx
        movss dword[r9 + 4*rcx], xmm0
        movaps xmm0, dqword[rbp - 128]
        cvtss2sd xmm0, xmm0
        mulsd xmm0, xmm1
        addsd xmm0, xmm1
        cvtsd2ss xmm0, xmm0
        mov ecx, r10d
        imul ecx, dword[rbp - 64]
        add ecx, eax
        add ecx, r12d
        movsxd rax, ecx
        movss dword[r9 + 4*rax], xmm0
        inc r12d
        cmp r12d, r8d
        jge marble_LBB74_9
marble_LBB74_4:
        lea eax, [r8 + r12]
        add eax, 65534
        lea ecx, [r14 + r8]
        lea edi, [r12 + 2]
        movzx eax, ax
        xor edx, edx
        idiv r8d
        mov esi, edx
        movzx eax, cx
        xor edx, edx
        idiv r8d
        mov ecx, edx
        movzx eax, di
        xor edx, edx
        idiv r8d
        mov edi, edx
        mov eax, r13d
        xor edx, edx
        idiv r8d
        imul r10d, dword[rbp - 68]
        mov eax, r8d
        imul eax, r15d
        add eax, r10d
        lea r11d, [rax + rdi]
        movsxd r11, r11d
        movss xmm0, dword[r9 + 4*r11]
        movss dword[rbp - 128], xmm0
        imul ecx, r8d
        add ecx, r10d
        lea r11d, [rcx + rdi]
        movsxd r11, r11d
        movss xmm0, dword[r9 + 4*r11]
        imul edx, r8d
        add edx, r10d
        add edi, edx
        movsxd rdi, edi
        movss xmm1, dword[r9 + 4*rdi]
        lea edi, [rcx + rsi]
        movsxd rdi, edi
        movss xmm2, dword[r9 + 4*rdi]
        add eax, esi
        add esi, edx
        movsxd rsi, esi
        movss xmm3, dword[r9 + 4*rsi]
        movzx esi, r12w
        add edx, esi
        movsxd rdx, edx
        movss xmm4, dword[r9 + 4*rdx]
        cvtsi2sd xmm5, r8d
        cvtss2sd xmm7, xmm0
        cvtss2sd xmm6, xmm1
        cvtss2sd xmm2, xmm2
        add ecx, esi
        cvtss2sd xmm3, xmm3
        movsxd rcx, ecx
        movss xmm0, dword[r9 + 4*rcx]
        xorps xmm1, xmm1
        cvtss2sd xmm1, xmm4
        addsd xmm1, xmm1
        movsd qword[rbp - 160], xmm3
        addsd xmm1, xmm3
        movsd qword[rbp - 152], xmm6
        addsd xmm1, xmm6
        cvtsd2ss xmm1, xmm1
        cdqe
        cvtss2sd xmm0, xmm0
        addsd xmm0, xmm0
        movsd qword[rbp - 112], xmm2
        addsd xmm0, xmm2
        movsd qword[rbp - 144], xmm7
        addsd xmm0, xmm7
        cvtsd2ss xmm0, xmm0
        movss xmm2, dword[r9 + 4*rax]
        movss dword[rbp - 72], xmm2
        subss xmm1, xmm0
        movsd xmm0, qword[marble_LCPI74_0]
        divsd xmm0, xmm5
        divsd xmm0, qword[rbp - 136]
        xorps xmm2, xmm2
        cvtsd2ss xmm2, xmm0
        movaps dqword[rbp - 96], xmm2
        mulss xmm2, xmm2
        movss dword[rbp - 52], xmm1
        movaps xmm0, xmm1
        mulss xmm0, xmm1
        movss dword[rbp - 76], xmm2
        addss xmm0, xmm2
        call sqrtf
        xorps xmm1, xmm1
        cvtss2sd xmm1, xmm0
        ucomisd xmm1, qword[marble_LCPI74_1]
        xorps xmm2, xmm2
        xorps xmm1, xmm1
        movss dword[rbp - 44], xmm1
        jbe marble_LBB74_6
        movaps xmm2, dqword[rbp - 96]
        divss xmm2, xmm0
        divss xmm1, xmm0
        unpcklps xmm2, xmm1
        movss xmm1, dword[rbp - 52]
        divss xmm1, xmm0
        movss dword[rbp - 44], xmm1
marble_LBB74_6:
        movaps dqword[rbp - 176], xmm2
        movss xmm0, dword[rbp - 128]
        cvtss2sd xmm0, xmm0
        addsd xmm0, xmm0
        addsd xmm0, qword[rbp - 144]
        addsd xmm0, qword[rbp - 152]
        xorps xmm1, xmm1
        cvtsd2ss xmm1, xmm0
        movss xmm0, dword[rbp - 72]
        cvtss2sd xmm0, xmm0
        addsd xmm0, xmm0
        addsd xmm0, qword[rbp - 112]
        addsd xmm0, qword[rbp - 160]
        cvtsd2ss xmm0, xmm0
        subss xmm1, xmm0
        movaps dqword[rbp - 112], xmm1
        mulss xmm1, xmm1
        movss xmm0, dword[rbp - 76]
        addss xmm0, xmm1
        call sqrtf
        movaps xmm5, dqword[rbp - 112]
        xorps xmm1, xmm1
        cvtss2sd xmm1, xmm0
        ucomisd xmm1, qword[marble_LCPI74_1]
        xorps xmm2, xmm2
        xorps xmm3, xmm3
        jbe marble_LBB74_8
        movaps xmm3, xmm5
        xorps xmm3, dqword[marble_LCPI74_2]
        xorps xmm2, xmm2
        divss xmm2, xmm0
        movaps xmm1, dqword[rbp - 96]
        divss xmm1, xmm0
        unpcklps xmm2, xmm1
        divss xmm3, xmm0
        jmp marble_LBB74_8
marble_LBB74_10:
        add rsp, 136
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
        align 4
marble_LCPI75_0:
        dd 0x3f800000
        align 8
marble_LCPI75_1:
        dq 0x3f50624dd2f1a9fc
marble_LCPI75_2:
        dq 0x3ff0000000000000
        align 16, 0x90
rs_gen_func_radial:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        sub rsp, 40
        movss dword[rbp - 28], xmm1
        movss dword[rbp - 32], xmm0
        mov eax, dword[rs_gen_reg]
        test eax, eax
        jle marble_LBB75_8
        mov ebx, edi
        xorps xmm0, xmm0
        cvtsi2ss xmm0, eax
        movss xmm1, dword[rbp - 32]
        mulss xmm1, xmm0
        movss dword[rbp - 32], xmm1
        movss xmm1, dword[rbp - 28]
        mulss xmm1, xmm0
        movss dword[rbp - 28], xmm1
        mulss xmm2, xmm0
        xorps xmm0, xmm0
        cvtss2sd xmm0, xmm2
        movsd qword[rbp - 64], xmm0
        xorps xmm0, xmm0
        cvtss2sd xmm0, xmm4
        movsd qword[rbp - 48], xmm0
        xorps xmm0, xmm0
        cvtss2sd xmm0, xmm3
        movsd qword[rbp - 56], xmm0
        xor r14d, r14d
        jmp marble_LBB75_2
        align 16, 0x90
marble_LBB75_7:
        inc r14d
        cmp r14d, eax
        jge marble_LBB75_8
marble_LBB75_2:
        test eax, eax
        jle marble_LBB75_7
        xorps xmm0, xmm0
        cvtsi2ss xmm0, r14d
        subss xmm0, dword[rbp - 28]
        mulss xmm0, xmm0
        movss dword[rbp - 36], xmm0
        xor r15d, r15d
        jmp marble_LBB75_4
        align 16, 0x90
marble_LBB75_6:
        mov rcx, qword[rs_gen_reg+16]
        mov edx, dword[rs_gen_reg+4]
        imul edx, ebx
        mov eax, dword[rs_gen_reg]
        mov esi, r14d
        imul esi, eax
        add esi, edx
        add esi, r15d
        movsxd rdx, esi
        xorps xmm0, xmm0
        cvtss2sd xmm0, xmm1
        mulss xmm1, dword[rcx + 4*rdx]
        cvtss2sd xmm1, xmm1
        movsd xmm2, qword[marble_LCPI75_2]
        subsd xmm2, xmm0
        mulsd xmm2, qword[rbp - 56]
        addsd xmm2, xmm1
        xorps xmm0, xmm0
        cvtsd2ss xmm0, xmm2
        movss dword[rcx + 4*rdx], xmm0
        inc r15d
        cmp r15d, eax
        jge marble_LBB75_7
marble_LBB75_4:
        xorps xmm0, xmm0
        cvtsi2ss xmm0, r15d
        subss xmm0, dword[rbp - 32]
        mulss xmm0, xmm0
        addss xmm0, dword[rbp - 36]
        cvtss2sd xmm0, xmm0
        call sqrt
        divsd xmm0, qword[rbp - 64]
        cvtsd2ss xmm0, xmm0
        movss xmm2, dword[marble_LCPI75_0]
        minss xmm2, xmm0
        xorps xmm1, xmm1
        cmpltss xmm0, xmm1
        andnps xmm0, xmm2
        cvtss2sd xmm0, xmm0
        movsd xmm2, qword[marble_LCPI75_1]
        ucomisd xmm2, xmm0
        ja marble_LBB75_6
        call marble_log
        mulsd xmm0, qword[rbp - 48]
        call exp
        xorps xmm1, xmm1
        cvtsd2ss xmm1, xmm0
        jmp marble_LBB75_6
marble_LBB75_8:
        add rsp, 40
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
        align 4
marble_LCPI76_0:
        dd 0x3f800000
        align 8
marble_LCPI76_1:
        dq 0x3f50624dd2f1a9fc
marble_LCPI76_2:
        dq 0x3ff0000000000000
        align 16, 0x90
rs_gen_func_gradient_v:
        mov eax, dword[rs_gen_reg]
        test eax, eax
        jle marble_LBB76_12
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        sub rsp, 16
        mov ebx, edi
        cvtss2sd xmm1, xmm1
        movsd qword[rbp - 24], xmm1
        cvtss2sd xmm0, xmm0
        movsd qword[rbp - 32], xmm0
        xor r14d, r14d
        movss xmm3, dword[marble_LCPI76_0]
        movsd xmm4, qword[marble_LCPI76_1]
        jmp marble_LBB76_2
        align 16, 0x90
marble_LBB76_10:
        inc r14d
        cmp r14d, eax
        jge marble_LBB76_11
marble_LBB76_2:
        xorps xmm0, xmm0
        cvtsi2ss xmm0, r14d
        xorps xmm1, xmm1
        cvtsi2ss xmm1, eax
        divss xmm0, xmm1
        movaps xmm2, xmm3
        minss xmm2, xmm0
        xorps xmm1, xmm1
        cmpltss xmm0, xmm1
        andnps xmm0, xmm2
        cvtss2sd xmm0, xmm0
        ucomisd xmm4, xmm0
        ja marble_LBB76_4
        call marble_log
        mulsd xmm0, qword[rbp - 24]
        call exp
        movsd xmm4, qword[marble_LCPI76_1]
        movss xmm3, dword[marble_LCPI76_0]
        xorps xmm1, xmm1
        cvtsd2ss xmm1, xmm0
        mov eax, dword[rs_gen_reg]
marble_LBB76_4:
        test eax, eax
        jle marble_LBB76_10
        mov rcx, qword[rs_gen_reg+16]
        mov esi, dword[rs_gen_reg+4]
        imul esi, ebx
        mov edx, eax
        imul edx, r14d
        add edx, esi
        xorps xmm2, xmm2
        cvtss2sd xmm2, xmm1
        movsd xmm0, qword[marble_LCPI76_2]
        subsd xmm0, xmm2
        mulsd xmm0, qword[rbp - 32]
        mov esi, eax
        xor edi, edi
        cmp eax, 1
        je marble_LBB76_8
        mov r8d, esi
        and r8d, 2147483646
        mov r9d, edx
        xor edi, edi
        align 16, 0x90
marble_LBB76_7:
        movsxd r9, r9d
        movss xmm2, dword[rcx + 4*r9]
        mulss xmm2, xmm1
        cvtss2sd xmm2, xmm2
        addsd xmm2, xmm0
        cvtsd2ss xmm2, xmm2
        movss dword[rcx + 4*r9], xmm2
        lea r10d, [r9 + 1]
        movsxd r10, r10d
        movss xmm2, dword[rcx + 4*r10]
        mulss xmm2, xmm1
        cvtss2sd xmm2, xmm2
        addsd xmm2, xmm0
        cvtsd2ss xmm2, xmm2
        movss dword[rcx + 4*r10], xmm2
        add rdi, 2
        add r9d, 2
        cmp r8, rdi
        jne marble_LBB76_7
marble_LBB76_8:
        test sil, 1
        je marble_LBB76_10
        add edx, edi
        movsxd rdx, edx
        mulss xmm1, dword[rcx + 4*rdx]
        cvtss2sd xmm1, xmm1
        addsd xmm0, xmm1
        cvtsd2ss xmm0, xmm0
        movss dword[rcx + 4*rdx], xmm0
        jmp marble_LBB76_10
marble_LBB76_11:
        add rsp, 16
        pop rbx
        pop r14
        pop rbp
marble_LBB76_12:
        ret
        align 16, 0x90
rs_gen_func_normalize:
        movsxd rax, dword[rs_gen_reg]
        test rax, rax
        jle marble_LBB77_17
        push rbp
        mov rbp, rsp
        push rbx
        mov rcx, qword[rs_gen_reg+16]
        imul edi, dword[rs_gen_reg+4]
        movsxd rdx, edi
        movss xmm2, dword[rcx + 4*rdx]
        lea rdx, [rax - 1]
        mov esi, eax
        and esi, 2147483646
        xor r8d, r8d
        mov r9d, edi
        movaps xmm3, xmm2
        jmp marble_LBB77_2
        align 16, 0x90
marble_LBB77_8:
        inc r8d
        add r9d, eax
        cmp r8d, eax
        je marble_LBB77_9
marble_LBB77_2:
        test rdx, rdx
        je marble_LBB77_3
        mov r11d, r9d
        xor r10d, r10d
        align 16, 0x90
marble_LBB77_5:
        movsxd r11, r11d
        movss xmm4, dword[rcx + 4*r11]
        maxss xmm3, xmm4
        minss xmm2, xmm4
        lea ebx, [r11 + 1]
        movsxd rbx, ebx
        movss xmm4, dword[rcx + 4*rbx]
        maxss xmm3, xmm4
        minss xmm2, xmm4
        add r10, 2
        add r11d, 2
        cmp rsi, r10
        jne marble_LBB77_5
        test al, 1
        je marble_LBB77_8
        jmp marble_LBB77_7
        align 16, 0x90
marble_LBB77_3:
        xor r10d, r10d
        test al, 1
        je marble_LBB77_8
marble_LBB77_7:
        mov r11d, eax
        imul r11d, r8d
        add r11d, edi
        add r11d, r10d
        movsxd r10, r11d
        movss xmm4, dword[rcx + 4*r10]
        maxss xmm3, xmm4
        minss xmm2, xmm4
        jmp marble_LBB77_8
marble_LBB77_9:
        subss xmm1, xmm0
        subss xmm3, xmm2
        divss xmm1, xmm3
        subss xmm1, xmm0
        mov esi, eax
        and esi, 2147483646
        xor r8d, r8d
        mov r9d, edi
        jmp marble_LBB77_10
        align 16, 0x90
marble_LBB77_15:
        inc r8d
        add r9d, eax
        cmp r8d, eax
        je marble_LBB77_16
marble_LBB77_10:
        mov r10d, 0
        test rdx, rdx
        je marble_LBB77_13
        mov r11d, r9d
        xor r10d, r10d
        align 16, 0x90
marble_LBB77_12:
        movsxd r11, r11d
        movss xmm3, dword[rcx + 4*r11]
        subss xmm3, xmm2
        mulss xmm3, xmm1
        addss xmm3, xmm0
        movss dword[rcx + 4*r11], xmm3
        lea ebx, [r11 + 1]
        movsxd rbx, ebx
        movss xmm3, dword[rcx + 4*rbx]
        subss xmm3, xmm2
        mulss xmm3, xmm1
        addss xmm3, xmm0
        movss dword[rcx + 4*rbx], xmm3
        add r10, 2
        add r11d, 2
        cmp rsi, r10
        jne marble_LBB77_12
marble_LBB77_13:
        test al, 1
        je marble_LBB77_15
        mov r11d, r8d
        imul r11d, eax
        add r11d, edi
        add r11d, r10d
        movsxd r10, r11d
        movss xmm3, dword[rcx + 4*r10]
        subss xmm3, xmm2
        mulss xmm3, xmm1
        addss xmm3, xmm0
        movss dword[rcx + 4*r10], xmm3
        jmp marble_LBB77_15
marble_LBB77_16:
        pop rbx
        pop rbp
marble_LBB77_17:
        ret
        align 16, 0x90
rs_gen_func_clamp:
        mov eax, dword[rs_gen_reg]
        test eax, eax
        jle marble_LBB78_6
        push rbp
        mov rbp, rsp
        mov rcx, qword[rs_gen_reg+16]
        imul edi, dword[rs_gen_reg+4]
        xor edx, edx
        align 16, 0x90
marble_LBB78_2:
        xor esi, esi
        align 16, 0x90
marble_LBB78_3:
        lea r8d, [rdi + rsi]
        movsxd r8, r8d
        movss xmm2, dword[rcx + 4*r8]
        movaps xmm3, xmm1
        minss xmm3, xmm2
        cmpltss xmm2, xmm0
        movaps xmm4, xmm2
        andnps xmm4, xmm3
        andps xmm2, xmm0
        orps xmm2, xmm4
        movss dword[rcx + 4*r8], xmm2
        inc rsi
        cmp rax, rsi
        jne marble_LBB78_3
        inc edx
        add rdi, rax
        cmp edx, eax
        jne marble_LBB78_2
        pop rbp
marble_LBB78_6:
        ret
        align 16, 0x90
rs_gen_func_set:
        movsxd rax, dword[rs_gen_reg]
        test rax, rax
        jle marble_LBB79_9
        push rbp
        mov rbp, rsp
        mov rcx, qword[rs_gen_reg+16]
        imul edi, dword[rs_gen_reg+4]
        mov edx, eax
        and edx, 3
        mov esi, eax
        and esi, 2147483644
        xor r8d, r8d
        jmp marble_LBB79_2
        align 16, 0x90
marble_LBB79_7:
        inc r8d
        add rdi, rax
        cmp r8d, eax
        je marble_LBB79_8
marble_LBB79_2:
        xor r9d, r9d
        cmp eax, 4
        jb marble_LBB79_4
        align 16, 0x90
marble_LBB79_3:
        lea r10d, [rdi + r9]
        movsxd r10, r10d
        movss dword[rcx + 4*r10], xmm0
        lea r10d, [rdi + r9]
        inc r10d
        movsxd r10, r10d
        movss dword[rcx + 4*r10], xmm0
        lea r10d, [rdi + r9 + 2]
        movsxd r10, r10d
        movss dword[rcx + 4*r10], xmm0
        lea r10d, [rdi + r9]
        add r10d, 3
        movsxd r10, r10d
        movss dword[rcx + 4*r10], xmm0
        add r9, 4
        cmp rsi, r9
        jne marble_LBB79_3
marble_LBB79_4:
        test rdx, rdx
        je marble_LBB79_7
        add r9d, edi
        mov r10, rdx
        align 16, 0x90
marble_LBB79_6:
        movsxd r9, r9d
        movss dword[rcx + 4*r9], xmm0
        inc r9d
        dec r10
        jne marble_LBB79_6
        jmp marble_LBB79_7
marble_LBB79_8:
        pop rbp
marble_LBB79_9:
        ret
        align 8
marble_LCPI80_0:
        dq 0xbe10000000000000
marble_LCPI80_1:
        dq 0x3ff0000000000000
        align 16, 0x90
rs_gen_func_noise:
        mov eax, dword[rs_gen_reg]
        test eax, eax
        jle marble_LBB80_6
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        movsxd rcx, esi
        imul r8, rcx, 1374389535
        mov rdx, r8
        shr rdx, 63
        sar r8, 37
        add r8d, edx
        mov rdx, qword[rs_gen_reg+16]
        imul edi, dword[rs_gen_reg+4]
        imul esi, r8d, 285
        add esi, ecx
        imul r8d, r8d, 2334720
        shl ecx, 13
        add ecx, r8d
        xor r8d, r8d
        movsd xmm0, qword[marble_LCPI80_0]
        movsd xmm1, qword[marble_LCPI80_1]
        align 16, 0x90
marble_LBB80_2:
        mov r9d, ecx
        mov r10d, esi
        xor r11d, r11d
        align 16, 0x90
marble_LBB80_3:
        mov ebx, r9d
        xor ebx, r10d
        mov r14d, ebx
        imul r14d, ebx
        imul r14d, r14d, 15731
        add r14d, 789221
        imul r14d, ebx
        add r14d, 1376312589
        and r14d, 2147483647
        xorps xmm2, xmm2
        cvtsi2ss xmm2, r14d
        cvtss2sd xmm2, xmm2
        mulsd xmm2, xmm0
        addsd xmm2, xmm1
        cvtsd2ss xmm2, xmm2
        lea ebx, [rdi + r11]
        movsxd rbx, ebx
        movss dword[rdx + 4*rbx], xmm2
        inc r11
        add r10d, 285
        add r9d, 2334720
        cmp rax, r11
        jne marble_LBB80_3
        inc r8d
        add rdi, rax
        inc esi
        add ecx, 8192
        cmp r8d, eax
        jne marble_LBB80_2
        pop rbx
        pop r14
        pop rbp
marble_LBB80_6:
        ret
        align 16, 0x90
rs_gen_func_add:
        movsxd rax, dword[rs_gen_reg+4]
        test rax, rax
        jle marble_LBB81_4
        push rbp
        mov rbp, rsp
        mov rcx, qword[rs_gen_reg+16]
        imul esi, eax
        imul edx, eax
        imul edi, eax
        align 16, 0x90
marble_LBB81_2:
        movsxd rsi, esi
        movss xmm2, dword[rcx + 4*rsi]
        mulss xmm2, xmm0
        movsxd rdx, edx
        movss xmm3, dword[rcx + 4*rdx]
        mulss xmm3, xmm1
        addss xmm3, xmm2
        movsxd rdi, edi
        movss dword[rcx + 4*rdi], xmm3
        inc edi
        inc edx
        inc esi
        dec rax
        jne marble_LBB81_2
        pop rbp
marble_LBB81_4:
        ret
        align 8
marble_LCPI82_0:
        dq 0x3fe0000000000000
marble_LCPI82_1:
        dq 0x3ff0000000000000
        align 16, 0x90
rs_gen_func_add_lerped:
        movsxd rax, dword[rs_gen_reg+4]
        test rax, rax
        jle marble_LBB82_4
        push rbp
        mov rbp, rsp
        mov rcx, qword[rs_gen_reg+16]
        imul esi, eax
        imul edx, eax
        imul edi, eax
        movsd xmm0, qword[marble_LCPI82_0]
        movsd xmm1, qword[marble_LCPI82_1]
        align 16, 0x90
marble_LBB82_2:
        movsxd rsi, esi
        movss xmm2, dword[rcx + 4*rsi]
        cvtss2sd xmm2, xmm2
        movsxd rdx, edx
        movss xmm3, dword[rcx + 4*rdx]
        cvtss2sd xmm3, xmm3
        movaps xmm4, xmm3
        mulsd xmm4, xmm0
        movapd xmm5, xmm1
        subsd xmm5, xmm4
        mulsd xmm5, xmm2
        mulsd xmm2, xmm0
        movapd xmm4, xmm1
        subsd xmm4, xmm2
        mulsd xmm4, xmm3
        addsd xmm4, xmm5
        xorps xmm2, xmm2
        cvtsd2ss xmm2, xmm4
        movsxd rdi, edi
        movss dword[rcx + 4*rdi], xmm2
        inc edi
        inc edx
        inc esi
        dec rax
        jne marble_LBB82_2
        pop rbp
marble_LBB82_4:
        ret
        align 8
marble_LCPI83_0:
        dq 0x3ff0000000000000
        align 16, 0x90
rs_gen_func_lerp_parametric:
        movsxd rax, dword[rs_gen_reg+4]
        test rax, rax
        jle marble_LBB83_4
        push rbp
        mov rbp, rsp
        mov r8, qword[rs_gen_reg+16]
        imul esi, eax
        imul ecx, eax
        imul edx, eax
        imul edi, eax
        movsd xmm0, qword[marble_LCPI83_0]
        align 16, 0x90
marble_LBB83_2:
        movsxd rsi, esi
        movsxd rcx, ecx
        movss xmm1, dword[r8 + 4*rcx]
        movss xmm2, dword[r8 + 4*rsi]
        mulss xmm2, xmm1
        cvtss2sd xmm2, xmm2
        movsxd rdx, edx
        movss xmm3, dword[r8 + 4*rdx]
        cvtss2sd xmm3, xmm3
        cvtss2sd xmm1, xmm1
        movapd xmm4, xmm0
        subsd xmm4, xmm1
        mulsd xmm4, xmm3
        addsd xmm4, xmm2
        xorps xmm1, xmm1
        cvtsd2ss xmm1, xmm4
        movsxd rdi, edi
        movss dword[r8 + 4*rdi], xmm1
        inc edi
        inc edx
        inc ecx
        inc esi
        dec rax
        jne marble_LBB83_2
        pop rbp
marble_LBB83_4:
        ret
        align 16, 0x90
rs_gen_func_mult:
        movsxd rcx, dword[rs_gen_reg+4]
        test rcx, rcx
        jle marble_LBB84_7
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov rax, qword[rs_gen_reg+16]
        imul esi, ecx
        imul edx, ecx
        imul edi, ecx
        xor r8d, r8d
        cmp ecx, 1
        je marble_LBB84_4
        mov r9d, ecx
        and r9d, 2147483646
        mov r10d, esi
        mov r11d, edx
        mov ebx, edi
        xor r8d, r8d
        align 16, 0x90
marble_LBB84_3:
        lea r14d, [r10 + r8]
        movsxd r14, r14d
        movss xmm0, dword[rax + 4*r14]
        lea r14d, [r11 + r8]
        movsxd r14, r14d
        mulss xmm0, dword[rax + 4*r14]
        lea r14d, [rbx + r8]
        movsxd r14, r14d
        movss dword[rax + 4*r14], xmm0
        lea r14d, [r10 + r8 + 1]
        movsxd r14, r14d
        movss xmm0, dword[rax + 4*r14]
        lea r14d, [r11 + r8 + 1]
        movsxd r14, r14d
        mulss xmm0, dword[rax + 4*r14]
        lea r14d, [rbx + r8]
        inc r14d
        movsxd r14, r14d
        movss dword[rax + 4*r14], xmm0
        add r8, 2
        cmp r9, r8
        jne marble_LBB84_3
marble_LBB84_4:
        test cl, 1
        je marble_LBB84_6
        add esi, r8d
        movsxd rcx, esi
        movss xmm0, dword[rax + 4*rcx]
        add edx, r8d
        movsxd rcx, edx
        mulss xmm0, dword[rax + 4*rcx]
        add edi, r8d
        movsxd rcx, edi
        movss dword[rax + 4*rcx], xmm0
marble_LBB84_6:
        pop rbx
        pop r14
        pop rbp
marble_LBB84_7:
        ret
        align 16, 0x90
rs_gen_init:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov dword[rs_gen_reg+8], edi
        mov dword[rs_gen_reg], esi
        imul esi, esi
        mov dword[rs_gen_reg+4], esi
        lea ebx, [4*rsi]
        imul edi, ebx
        call malloc
        mov qword[rs_gen_reg+16], rax
        mov edi, ebx
        call malloc
        mov qword[rs_gen_reg+24], rax
        cmp dword[rs_gen_reg+4], 0
        jle marble_LBB85_3
        xor eax, eax
        xor ecx, ecx
        align 16, 0x90
marble_LBB85_2:
        mov rdx, qword[rs_gen_reg+24]
        cdqe
        mov byte[rdx + rax], 0
        mov rdx, qword[rs_gen_reg+24]
        mov byte[rdx + rax + 1], 0
        mov rdx, qword[rs_gen_reg+24]
        mov byte[rdx + rax + 2], 0
        mov rdx, qword[rs_gen_reg+24]
        mov byte[rdx + rax + 3], 0
        inc rcx
        movsxd rdx, dword[rs_gen_reg+4]
        add eax, 4
        cmp rcx, rdx
        jl marble_LBB85_2
marble_LBB85_3:
        add rsp, 8
        pop rbx
        pop rbp
        ret
        align 4
marble_LCPI86_0:
        dd 0x437f0000
        align 16, 0x90
rs_gen_tex_out_rgba_set:
        cmp dword[rs_gen_reg+4], 0
        jle marble_LBB86_4
        push rbp
        mov rbp, rsp
        movss xmm4, dword[marble_LCPI86_0]
        mulss xmm0, xmm4
        cvttss2si eax, xmm0
        mulss xmm1, xmm4
        cvttss2si ecx, xmm1
        mulss xmm2, xmm4
        cvttss2si edx, xmm2
        mulss xmm3, xmm4
        cvttss2si esi, xmm3
        xor edi, edi
        xor r8d, r8d
        align 16, 0x90
marble_LBB86_2:
        mov r9, qword[rs_gen_reg+24]
        movsxd rdi, edi
        mov byte[r9 + rdi], al
        mov r9, qword[rs_gen_reg+24]
        mov byte[r9 + rdi + 1], cl
        mov r9, qword[rs_gen_reg+24]
        mov byte[r9 + rdi + 2], dl
        mov r9, qword[rs_gen_reg+24]
        mov byte[r9 + rdi + 3], sil
        inc r8
        movsxd r9, dword[rs_gen_reg+4]
        add edi, 4
        cmp r8, r9
        jl marble_LBB86_2
        pop rbp
marble_LBB86_4:
        ret
        align 16, 0x90
rs_gen_term:
        push rbp
        mov rbp, rsp
        mov rax, qword[rs_gen_reg+16]
        test rax, rax
        je marble_LBB87_2
        mov dword[rax - 4], 0
marble_LBB87_2:
        mov rax, qword[rs_gen_reg+24]
        test rax, rax
        je marble_LBB87_4
        mov dword[rax - 4], 0
marble_LBB87_4:
        pop rbp
        ret
        align 4
marble_LCPI88_0:
        dd 0x437f0000
        align 16, 0x90
rs_gen_tex_out:
        mov r8d, dword[rs_gen_reg+4]
        test r8d, r8d
        jle marble_LBB88_8
        push rbp
        mov rbp, rsp
        mov eax, esi
        xor ecx, ecx
        movss xmm0, dword[marble_LCPI88_0]
        xor edx, edx
        jmp marble_LBB88_2
        align 16, 0x90
marble_LBB88_6:
        inc edx
        add ecx, esi
        cmp edx, r8d
        jge marble_LBB88_7
marble_LBB88_2:
        test esi, esi
        jle marble_LBB88_6
        mov r8, rax
        mov r9d, ecx
        align 16, 0x90
marble_LBB88_4:
        mov r10, qword[rs_gen_reg+16]
        mov r11d, dword[rs_gen_reg+4]
        imul r11d, edi
        add r11d, edx
        movsxd r11, r11d
        movss xmm1, dword[r10 + 4*r11]
        mulss xmm1, xmm0
        cvttss2si r10d, xmm1
        mov r11, qword[rs_gen_reg+24]
        movsxd r9, r9d
        mov byte[r11 + r9], r10b
        inc r9d
        dec r8
        jne marble_LBB88_4
        mov r8d, dword[rs_gen_reg+4]
        jmp marble_LBB88_6
marble_LBB88_7:
        pop rbp
marble_LBB88_8:
        ret
        align 4
marble_LCPI89_0:
        dd 0x437f0000
        align 16, 0x90
rs_gen_tex_out_rgb:
        mov r8d, dword[rs_gen_reg+4]
        test r8d, r8d
        jle marble_LBB89_4
        push rbp
        mov rbp, rsp
        movss xmm3, dword[marble_LCPI89_0]
        mulss xmm0, xmm3
        mulss xmm1, xmm3
        mulss xmm2, xmm3
        mov eax, 2
        xor ecx, ecx
        align 16, 0x90
marble_LBB89_2:
        mov r9, qword[rs_gen_reg+16]
        imul r8d, edi
        add r8d, ecx
        movsxd r8, r8d
        movss xmm3, dword[r9 + 4*r8]
        mov r8, qword[rs_gen_reg+24]
        lea r9d, [rax - 2]
        movsxd r9, r9d
        movzx r10d, byte[r8 + r9]
        xorps xmm4, xmm4
        cvtsi2ss xmm4, r10d
        mulss xmm3, xmm0
        addss xmm4, xmm3
        cvttss2si r10d, xmm4
        mov byte[r8 + r9], r10b
        mov r8, qword[rs_gen_reg+16]
        mov r9d, dword[rs_gen_reg+4]
        imul r9d, esi
        add r9d, ecx
        movsxd r9, r9d
        movss xmm3, dword[r8 + 4*r9]
        mulss xmm3, xmm1
        mov r8, qword[rs_gen_reg+24]
        lea r9d, [rax - 1]
        movsxd r9, r9d
        movzx r10d, byte[r8 + r9]
        xorps xmm4, xmm4
        cvtsi2ss xmm4, r10d
        addss xmm4, xmm3
        cvttss2si r10d, xmm4
        mov byte[r8 + r9], r10b
        mov r8, qword[rs_gen_reg+16]
        mov r9d, dword[rs_gen_reg+4]
        imul r9d, edx
        add r9d, ecx
        movsxd r9, r9d
        movss xmm3, dword[r8 + 4*r9]
        mulss xmm3, xmm2
        mov r8, qword[rs_gen_reg+24]
        cdqe
        movzx r9d, byte[r8 + rax]
        xorps xmm4, xmm4
        cvtsi2ss xmm4, r9d
        addss xmm4, xmm3
        cvttss2si r9d, xmm4
        mov byte[r8 + rax], r9b
        inc rcx
        movsxd r8, dword[rs_gen_reg+4]
        add eax, 3
        cmp rcx, r8
        jl marble_LBB89_2
        pop rbp
marble_LBB89_4:
        ret
        align 4
marble_LCPI90_0:
        dd 0x437f0000
        align 16, 0x90
rs_gen_tex_out_rgb_set:
        cmp dword[rs_gen_reg+4], 0
        jle marble_LBB90_4
        push rbp
        mov rbp, rsp
        movss xmm3, dword[marble_LCPI90_0]
        mulss xmm0, xmm3
        cvttss2si eax, xmm0
        mulss xmm1, xmm3
        cvttss2si ecx, xmm1
        mulss xmm2, xmm3
        cvttss2si edx, xmm2
        mov esi, 2
        xor edi, edi
        align 16, 0x90
marble_LBB90_2:
        mov r8, qword[rs_gen_reg+24]
        lea r9d, [rsi - 2]
        movsxd r9, r9d
        mov byte[r8 + r9], al
        mov r8, qword[rs_gen_reg+24]
        lea r9d, [rsi - 1]
        movsxd r9, r9d
        mov byte[r8 + r9], cl
        mov r8, qword[rs_gen_reg+24]
        movsxd rsi, esi
        mov byte[r8 + rsi], dl
        inc rdi
        movsxd r8, dword[rs_gen_reg+4]
        add esi, 3
        cmp rdi, r8
        jl marble_LBB90_2
        pop rbp
marble_LBB90_4:
        ret
        align 4
marble_LCPI91_0:
        dd 0x437f0000
        align 16, 0x90
rs_gen_tex_out_rgba:
        mov r9d, dword[rs_gen_reg+4]
        test r9d, r9d
        jle marble_LBB91_6
        push rbp
        mov rbp, rsp
        movss xmm4, dword[marble_LCPI91_0]
        mulss xmm0, xmm4
        mulss xmm1, xmm4
        mulss xmm2, xmm4
        mulss xmm3, xmm4
        xor eax, eax
        xor r8d, r8d
        jmp marble_LBB91_2
        align 16, 0x90
marble_LBB91_4:
        mov r9, qword[rs_gen_reg+24]
        movzx r10d, byte[r9 + rax + 3]
        xorps xmm6, xmm6
        cvtsi2ss xmm6, r10d
        addss xmm6, xmm5
        cvttss2si r10d, xmm6
        mov byte[r9 + rax + 3], r10b
        inc r8
        movsxd r9, dword[rs_gen_reg+4]
        add eax, 4
        cmp r8, r9
        jge marble_LBB91_5
marble_LBB91_2:
        mov r10, qword[rs_gen_reg+16]
        imul r9d, edi
        add r9d, r8d
        movsxd r9, r9d
        movss xmm5, dword[r10 + 4*r9]
        mov r9, qword[rs_gen_reg+24]
        cdqe
        movzx r10d, byte[r9 + rax]
        xorps xmm6, xmm6
        cvtsi2ss xmm6, r10d
        mulss xmm5, xmm0
        addss xmm6, xmm5
        cvttss2si r10d, xmm6
        mov byte[r9 + rax], r10b
        mov r9, qword[rs_gen_reg+16]
        mov r10d, dword[rs_gen_reg+4]
        imul r10d, esi
        add r10d, r8d
        movsxd r10, r10d
        movss xmm5, dword[r9 + 4*r10]
        mov r9, qword[rs_gen_reg+24]
        movzx r10d, byte[r9 + rax + 1]
        xorps xmm6, xmm6
        cvtsi2ss xmm6, r10d
        mulss xmm5, xmm1
        addss xmm6, xmm5
        cvttss2si r10d, xmm6
        mov byte[r9 + rax + 1], r10b
        mov r9d, dword[rs_gen_reg+4]
        imul r9d, edx
        add r9d, r8d
        mov r10, qword[rs_gen_reg+16]
        movsxd r9, r9d
        movss xmm5, dword[r10 + 4*r9]
        mov r9, qword[rs_gen_reg+24]
        movzx r10d, byte[r9 + rax + 2]
        xorps xmm6, xmm6
        cvtsi2ss xmm6, r10d
        mulss xmm5, xmm2
        addss xmm6, xmm5
        cvttss2si r10d, xmm6
        mov byte[r9 + rax + 2], r10b
        movaps xmm5, xmm4
        test ecx, ecx
        js marble_LBB91_4
        mov r9, qword[rs_gen_reg+16]
        mov r10d, dword[rs_gen_reg+4]
        imul r10d, ecx
        add r10d, r8d
        movsxd r10, r10d
        movss xmm5, dword[r9 + 4*r10]
        mulss xmm5, xmm3
        jmp marble_LBB91_4
marble_LBB91_5:
        pop rbp
marble_LBB91_6:
        ret
        align 8
marble_LCPI92_0:
        dq 0x3ff0000000000000
        align 16, 0x90
rs_gen_func_apply_mask:
        mov eax, dword[rs_gen_reg]
        test eax, eax
        jle marble_LBB92_8
        push rbp
        mov rbp, rsp
        push rbx
        mov rdx, qword[rs_gen_reg+16]
        imul edi, dword[rs_gen_reg+4]
        xor r8d, r8d
        movsd xmm0, qword[marble_LCPI92_0]
        jmp marble_LBB92_2
        align 16, 0x90
marble_LBB92_6:
        inc r8d
        add rdi, rax
        cmp r8d, eax
        je marble_LBB92_7
marble_LBB92_2:
        mov ecx, r8d
        not cl
        and cl, 7
        mov r9d, 1
        shl r9d, cl
        mov ecx, r8d
        shr ecx, 3
        xor r10d, r10d
        xor r11d, r11d
        jmp marble_LBB92_3
        align 16, 0x90
marble_LBB92_5:
        lea ebx, [rdi + r11]
        movsxd rbx, ebx
        movss xmm2, dword[rdx + 4*rbx]
        cvtss2sd xmm2, xmm2
        mulsd xmm2, xmm1
        xorps xmm1, xmm1
        cvtsd2ss xmm1, xmm2
        movss dword[rdx + 4*rbx], xmm1
        inc r11
        add r10d, eax
        cmp rax, r11
        je marble_LBB92_6
marble_LBB92_3:
        lea ebx, [r10 + 7]
        test r10d, r10d
        cmovns ebx, r10d
        sar ebx, 3
        add ebx, ecx
        movsxd rbx, ebx
        movzx ebx, byte[rsi + rbx]
        xorpd xmm1, xmm1
        test r9d, ebx
        je marble_LBB92_5
        movapd xmm1, xmm0
        jmp marble_LBB92_5
marble_LBB92_7:
        pop rbx
        pop rbp
marble_LBB92_8:
        ret
        align 8
marble_LCPI93_0:
        dq 0x3fefdfdfdfdfdfe0
        align 16, 0x90
rs_gen_func_posterize:
        movsxd rcx, dword[rs_gen_reg+4]
        test rcx, rcx
        jle marble_LBB93_7
        push rbp
        mov rbp, rsp
        mov rax, qword[rs_gen_reg+16]
        cvtsi2sd xmm1, esi
        imul edi, ecx
        cvtsi2ss xmm0, esi
        addsd xmm1, qword[marble_LCPI93_0]
        xor edx, edx
        cmp ecx, 1
        je marble_LBB93_4
        mov esi, ecx
        and esi, 2147483646
        xor edx, edx
        mov r8d, edi
        align 16, 0x90
marble_LBB93_3:
        movsxd r8, r8d
        movss xmm2, dword[rax + 4*r8]
        cvtss2sd xmm2, xmm2
        mulsd xmm2, xmm1
        cvtsd2ss xmm2, xmm2
        cvttps2dq xmm2, xmm2
        cvtdq2ps xmm2, xmm2
        divss xmm2, xmm0
        movss dword[rax + 4*r8], xmm2
        lea r9d, [r8 + 1]
        movsxd r9, r9d
        movss xmm2, dword[rax + 4*r9]
        cvtss2sd xmm2, xmm2
        mulsd xmm2, xmm1
        cvtsd2ss xmm2, xmm2
        cvttps2dq xmm2, xmm2
        cvtdq2ps xmm2, xmm2
        divss xmm2, xmm0
        movss dword[rax + 4*r9], xmm2
        add rdx, 2
        add r8d, 2
        cmp rsi, rdx
        jne marble_LBB93_3
marble_LBB93_4:
        test cl, 1
        je marble_LBB93_6
        add edi, edx
        movsxd rcx, edi
        movss xmm2, dword[rax + 4*rcx]
        cvtss2sd xmm2, xmm2
        mulsd xmm1, xmm2
        cvtsd2ss xmm1, xmm1
        cvttps2dq xmm1, xmm1
        cvtdq2ps xmm1, xmm1
        divss xmm1, xmm0
        movss dword[rax + 4*rcx], xmm1
marble_LBB93_6:
        pop rbp
marble_LBB93_7:
        ret
        align 16
marble_LCPI94_0:
        dq 0x8000000000000000
        dq 0x8000000000000000
        align 8
marble_LCPI94_1:
        dq 0x3f50624dd2f1a9fc
marble_LCPI94_2:
        dd 0xbf800000
        dd 0x3f800000
        align 16, 0x90
rs_gen_func_pow:
        mov eax, dword[rs_gen_reg+4]
        test eax, eax
        jle marble_LBB94_8
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        sub rsp, 16
        mov ebx, esi
        mov r14d, edi
        cvtss2sd xmm0, xmm0
        movsd qword[rbp - 48], xmm0
        xor r15d, r15d
        mov rcx, qword[rs_gen_reg+16]
        xorps xmm2, xmm2
        movsd xmm3, qword[marble_LCPI94_1]
        lea r12, [marble_LCPI94_2]
        jmp marble_LBB94_2
        align 16, 0x90
marble_LBB94_6:
        xor edx, edx
        ucomiss xmm4, xmm2
        setae dl
        movss xmm1, dword[r12 + 4*rdx]
        cvtss2sd xmm1, xmm1
        mulsd xmm1, xmm0
        xorps xmm0, xmm0
        cvtsd2ss xmm0, xmm1
        mov edx, eax
        imul edx, r14d
        add edx, r15d
        movsxd rdx, edx
        movss dword[rcx + 4*rdx], xmm0
        inc r15d
        cmp r15d, eax
        jge marble_LBB94_7
marble_LBB94_2:
        mov edx, eax
        imul edx, ebx
        add edx, r15d
        movsxd rdx, edx
        movss xmm4, dword[rcx + 4*rdx]
        xorps xmm1, xmm1
        cvtss2sd xmm1, xmm4
        ucomiss xmm4, xmm2
        ja marble_LBB94_4
        xorps xmm1, dqword[marble_LCPI94_0]
marble_LBB94_4:
        xorps xmm0, xmm0
        ucomisd xmm3, xmm1
        ja marble_LBB94_6
        movapd xmm0, xmm1
        movss dword[rbp - 36], xmm4
        call marble_log
        mulsd xmm0, qword[rbp - 48]
        call exp
        movss xmm4, dword[rbp - 36]
        movsd xmm3, qword[marble_LCPI94_1]
        xorps xmm2, xmm2
        mov rcx, qword[rs_gen_reg+16]
        mov eax, dword[rs_gen_reg+4]
        jmp marble_LBB94_6
marble_LBB94_7:
        add rsp, 16
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
marble_LBB94_8:
        ret
        align 16
marble_LCPI95_0:
        dq 0x8000000000000000
        dq 0x8000000000000000
        align 8
marble_LCPI95_1:
        dq 0x3f50624dd2f1a9fc
marble_LCPI95_2:
        dd 0xbf800000
        dd 0x3f800000
marble_LCPI95_3:
        dq 0x3ff0000000000000
        align 16, 0x90
rs_gen_func_inv:
        mov eax, dword[rs_gen_reg+4]
        test eax, eax
        jle marble_LBB95_8
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        sub rsp, 16
        mov ebx, esi
        mov r14d, edi
        cvtss2sd xmm0, xmm0
        movsd qword[rbp - 48], xmm0
        xor r15d, r15d
        mov rcx, qword[rs_gen_reg+16]
        xorps xmm2, xmm2
        movsd xmm3, qword[marble_LCPI95_1]
        lea r12, [marble_LCPI95_2]
        movsd xmm4, qword[marble_LCPI95_3]
        jmp marble_LBB95_2
        align 16, 0x90
marble_LBB95_6:
        xor edx, edx
        ucomiss xmm5, xmm2
        setae dl
        movss xmm1, dword[r12 + 4*rdx]
        cvtss2sd xmm1, xmm1
        mulsd xmm1, xmm0
        xorps xmm0, xmm0
        cvtsd2ss xmm0, xmm1
        cvtss2sd xmm0, xmm0
        addsd xmm0, xmm4
        movapd xmm1, xmm4
        divsd xmm1, xmm0
        xorps xmm0, xmm0
        cvtsd2ss xmm0, xmm1
        mov edx, eax
        imul edx, r14d
        add edx, r15d
        movsxd rdx, edx
        movss dword[rcx + 4*rdx], xmm0
        inc r15d
        cmp r15d, eax
        jge marble_LBB95_7
marble_LBB95_2:
        mov edx, eax
        imul edx, ebx
        add edx, r15d
        movsxd rdx, edx
        movss xmm5, dword[rcx + 4*rdx]
        xorps xmm1, xmm1
        cvtss2sd xmm1, xmm5
        ucomiss xmm5, xmm2
        ja marble_LBB95_4
        xorps xmm1, dqword[marble_LCPI95_0]
marble_LBB95_4:
        xorps xmm0, xmm0
        ucomisd xmm3, xmm1
        ja marble_LBB95_6
        movapd xmm0, xmm1
        movss dword[rbp - 36], xmm5
        call marble_log
        mulsd xmm0, qword[rbp - 48]
        call exp
        movss xmm5, dword[rbp - 36]
        movsd xmm4, qword[marble_LCPI95_3]
        movsd xmm3, qword[marble_LCPI95_1]
        xorps xmm2, xmm2
        mov rcx, qword[rs_gen_reg+16]
        mov eax, dword[rs_gen_reg+4]
        jmp marble_LBB95_6
marble_LBB95_7:
        add rsp, 16
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
marble_LBB95_8:
        ret
        align 4
marble_LCPI96_0:
        dd 0x42000000
marble_LCPI96_1:
        dd 0x3f800000
        align 8
marble_LCPI96_2:
        dq 0x3fa0000000000000
marble_LCPI96_3:
        dq 0x3fe0000000000000
marble_LCPI96_4:
        dq 0x3ff0000000000000
        align 16, 0x90
game_font_init:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 40
        xor ecx, ecx
        jmp marble_LBB96_1
        align 16, 0x90
marble_LBB96_90:
        inc rcx
        cmp rcx, 4
        je marble_LBB96_91
marble_LBB96_1:
        cmp rcx, 3
        mov qword[rbp - 72], rcx
        mov eax, ecx
        mov r12d, 0
        cmovne r12, rax
        lea rax, [marble_L__const_game_font_init_scales]
        movss xmm0, dword[rax + 4*r12]
        movss dword[rs_gen_reg+12], xmm0
        mulss xmm0, dword[marble_LCPI96_0]
        cvttss2si ebx, xmm0
        mov dword[rs_gen_reg+8], 97
        mov dword[rs_gen_reg], ebx
        mov dword[rbp - 60], ebx
        imul ebx, ebx
        mov dword[rs_gen_reg+4], ebx
        imul edi, ebx, 388
        shl ebx, 2
        call malloc
        mov qword[rs_gen_reg+16], rax
        mov dword[rbp - 56], ebx
        mov edi, ebx
        call malloc
        mov qword[rs_gen_reg+24], rax
        cmp dword[rs_gen_reg+4], 0
        jle marble_LBB96_4
        xor eax, eax
        xor ecx, ecx
        align 16, 0x90
marble_LBB96_3:
        mov rdx, qword[rs_gen_reg+24]
        cdqe
        mov byte[rdx + rax], 0
        mov rdx, qword[rs_gen_reg+24]
        mov byte[rdx + rax + 1], 0
        mov rdx, qword[rs_gen_reg+24]
        mov byte[rdx + rax + 2], 0
        mov rdx, qword[rs_gen_reg+24]
        mov byte[rdx + rax + 3], 0
        inc rcx
        movsxd rdx, dword[rs_gen_reg+4]
        add eax, 4
        cmp rcx, rdx
        jl marble_LBB96_3
marble_LBB96_4:
        lea rax, [marble_L__const_game_font_init_ks1]
        movss xmm0, dword[rax + 4*r12]
        movss dword[rbp - 52], xmm0
        lea rax, [marble_L__const_game_font_init_ks2]
        movss xmm0, dword[rax + 4*r12]
        movss dword[rbp - 48], xmm0
        lea rax, [marble_L__const_game_font_init_pows2]
        movss xmm0, dword[rax + 4*r12]
        movss dword[rbp - 44], xmm0
        xor r14d, r14d
        jmp marble_LBB96_5
        align 16, 0x90
marble_LBB96_53:
        inc r14
        cmp r14, 32
        je marble_LBB96_54
marble_LBB96_5:
        mov rcx, r14
        shl rcx, 4
        lea rax, [pp_seg]
        add rcx, rax
        xorps xmm4, xmm4
        xorps xmm5, xmm5
        mov edi, r14d
        mov esi, 1
        mov edx, 2
        movss xmm0, dword[rbp - 52]
        movss xmm1, dword[marble_LCPI96_1]
        movss xmm2, dword[rbp - 48]
        movss xmm3, dword[rbp - 44]
        call rs_gen_func_cell
        movss xmm3, dword[marble_LCPI96_1]
        mov eax, dword[rs_gen_reg]
        test eax, eax
        xorps xmm6, xmm6
        jle marble_LBB96_47
        mov rcx, qword[rs_gen_reg+16]
        mov edx, dword[rs_gen_reg+4]
        mov esi, edx
        imul esi, r14d
        movsxd r9, esi
        movss xmm0, dword[rcx + 4*r9]
        lea rdi, [rax - 1]
        mov r8d, eax
        and r8d, 2147483646
        xor r10d, r10d
        mov r11d, esi
        movaps xmm1, xmm0
        jmp marble_LBB96_7
        align 16, 0x90
marble_LBB96_13:
        inc r10d
        add r11d, eax
        cmp r10d, eax
        je marble_LBB96_14
marble_LBB96_7:
        test rdi, rdi
        je marble_LBB96_8
        mov ebx, r11d
        xor r15d, r15d
        align 16, 0x90
marble_LBB96_10:
        movsxd rbx, ebx
        movss xmm2, dword[rcx + 4*rbx]
        maxss xmm1, xmm2
        minss xmm0, xmm2
        lea r13d, [rbx + 1]
        movsxd r13, r13d
        movss xmm2, dword[rcx + 4*r13]
        maxss xmm1, xmm2
        minss xmm0, xmm2
        add r15, 2
        add ebx, 2
        cmp r8, r15
        jne marble_LBB96_10
        test al, 1
        je marble_LBB96_13
        jmp marble_LBB96_12
        align 16, 0x90
marble_LBB96_8:
        xor r15d, r15d
        test al, 1
        je marble_LBB96_13
marble_LBB96_12:
        mov ebx, r10d
        imul ebx, eax
        add ebx, esi
        add ebx, r15d
        movsxd rbx, ebx
        movss xmm2, dword[rcx + 4*rbx]
        maxss xmm1, xmm2
        minss xmm0, xmm2
        jmp marble_LBB96_13
        align 16, 0x90
marble_LBB96_14:
        subss xmm1, xmm0
        movaps xmm2, xmm3
        divss xmm2, xmm1
        mov r10d, edx
        imul r10d, r14d
        xor r11d, r11d
        jmp marble_LBB96_15
        align 16, 0x90
marble_LBB96_20:
        inc r11d
        add r10d, eax
        cmp r11d, eax
        je marble_LBB96_21
marble_LBB96_15:
        mov r15d, 0
        test rdi, rdi
        je marble_LBB96_18
        mov ebx, r10d
        xor r15d, r15d
        align 16, 0x90
marble_LBB96_17:
        movsxd rbx, ebx
        movss xmm1, dword[rcx + 4*rbx]
        subss xmm1, xmm0
        mulss xmm1, xmm2
        addss xmm1, xmm6
        movss dword[rcx + 4*rbx], xmm1
        lea r13d, [rbx + 1]
        movsxd r13, r13d
        movss xmm1, dword[rcx + 4*r13]
        subss xmm1, xmm0
        mulss xmm1, xmm2
        addss xmm1, xmm6
        movss dword[rcx + 4*r13], xmm1
        add r15, 2
        add ebx, 2
        cmp r8, r15
        jne marble_LBB96_17
marble_LBB96_18:
        test al, 1
        je marble_LBB96_20
        mov ebx, r11d
        imul ebx, eax
        add ebx, esi
        add ebx, r15d
        movsxd rbx, ebx
        movss xmm1, dword[rcx + 4*rbx]
        subss xmm1, xmm0
        mulss xmm1, xmm2
        addss xmm1, xmm6
        movss dword[rcx + 4*rbx], xmm1
        jmp marble_LBB96_20
        align 16, 0x90
marble_LBB96_21:
        lea r10, [marble_L__const_game_font_init_clamp1]
        movss xmm0, dword[r10 + 4*r12]
        lea r10, [marble_L__const_game_font_init_clamp2]
        movss xmm1, dword[r10 + 4*r12]
        mov r10, qword[rs_gen_reg+16]
        mov r11d, dword[rs_gen_reg+4]
        imul r11d, r14d
        xor r15d, r15d
        align 16, 0x90
marble_LBB96_22:
        xor ebx, ebx
        align 16, 0x90
marble_LBB96_23:
        lea r13d, [r11 + rbx]
        movsxd r13, r13d
        movss xmm2, dword[r10 + 4*r13]
        movaps xmm5, xmm1
        minss xmm5, xmm2
        cmpltss xmm2, xmm0
        movaps xmm4, xmm2
        andnps xmm4, xmm5
        andps xmm2, xmm0
        orps xmm2, xmm4
        movss dword[r10 + 4*r13], xmm2
        inc rbx
        cmp rax, rbx
        jne marble_LBB96_23
        inc r15d
        add r11, rax
        cmp r15d, eax
        jne marble_LBB96_22
        movss xmm0, dword[rcx + 4*r9]
        mov r9d, edx
        imul r9d, r14d
        xor r10d, r10d
        movaps xmm1, xmm0
        jmp marble_LBB96_26
        align 16, 0x90
marble_LBB96_32:
        inc r10d
        add r9d, eax
        cmp r10d, eax
        je marble_LBB96_33
marble_LBB96_26:
        test rdi, rdi
        je marble_LBB96_27
        mov ebx, r9d
        xor r11d, r11d
        align 16, 0x90
marble_LBB96_29:
        movsxd rbx, ebx
        movss xmm2, dword[rcx + 4*rbx]
        maxss xmm1, xmm2
        minss xmm0, xmm2
        lea r15d, [rbx + 1]
        movsxd r15, r15d
        movss xmm2, dword[rcx + 4*r15]
        maxss xmm1, xmm2
        minss xmm0, xmm2
        add r11, 2
        add ebx, 2
        cmp r8, r11
        jne marble_LBB96_29
        test al, 1
        je marble_LBB96_32
        jmp marble_LBB96_31
        align 16, 0x90
marble_LBB96_27:
        xor r11d, r11d
        test al, 1
        je marble_LBB96_32
marble_LBB96_31:
        mov ebx, r10d
        imul ebx, eax
        add ebx, esi
        add ebx, r11d
        movsxd r11, ebx
        movss xmm2, dword[rcx + 4*r11]
        maxss xmm1, xmm2
        minss xmm0, xmm2
        jmp marble_LBB96_32
        align 16, 0x90
marble_LBB96_33:
        subss xmm1, xmm0
        movaps xmm2, xmm3
        divss xmm2, xmm1
        imul edx, r14d
        xor r9d, r9d
        jmp marble_LBB96_34
        align 16, 0x90
marble_LBB96_39:
        inc r9d
        add edx, eax
        cmp r9d, eax
        je marble_LBB96_40
marble_LBB96_34:
        mov r10d, 0
        test rdi, rdi
        je marble_LBB96_37
        mov r11d, edx
        xor r10d, r10d
        align 16, 0x90
marble_LBB96_36:
        movsxd r11, r11d
        movss xmm1, dword[rcx + 4*r11]
        subss xmm1, xmm0
        mulss xmm1, xmm2
        addss xmm1, xmm6
        movss dword[rcx + 4*r11], xmm1
        lea ebx, [r11 + 1]
        movsxd rbx, ebx
        movss xmm1, dword[rcx + 4*rbx]
        subss xmm1, xmm0
        mulss xmm1, xmm2
        addss xmm1, xmm6
        movss dword[rcx + 4*rbx], xmm1
        add r10, 2
        add r11d, 2
        cmp r8, r10
        jne marble_LBB96_36
marble_LBB96_37:
        test al, 1
        je marble_LBB96_39
        mov r11d, r9d
        imul r11d, eax
        add r11d, esi
        add r11d, r10d
        movsxd r10, r11d
        movss xmm1, dword[rcx + 4*r10]
        subss xmm1, xmm0
        mulss xmm1, xmm2
        addss xmm1, xmm6
        movss dword[rcx + 4*r10], xmm1
        jmp marble_LBB96_39
        align 16, 0x90
marble_LBB96_40:
        mov rcx, qword[rs_gen_reg+16]
        mov edx, dword[rs_gen_reg+4]
        shl edx, 5
        lea edx, [rdx + 2*rdx]
        mov esi, eax
        and esi, 3
        mov edi, eax
        and edi, 2147483644
        xor r8d, r8d
        jmp marble_LBB96_41
        align 16, 0x90
marble_LBB96_46:
        inc r8d
        add rdx, rax
        cmp r8d, eax
        je marble_LBB96_47
marble_LBB96_41:
        xor r9d, r9d
        cmp eax, 4
        jb marble_LBB96_43
        align 16, 0x90
marble_LBB96_42:
        lea r10d, [rdx + r9]
        movsxd r10, r10d
        mov dword[rcx + 4*r10], 0
        lea r10d, [rdx + r9]
        inc r10d
        movsxd r10, r10d
        mov dword[rcx + 4*r10], 0
        lea r10d, [rdx + r9 + 2]
        movsxd r10, r10d
        mov dword[rcx + 4*r10], 0
        lea r10d, [rdx + r9]
        add r10d, 3
        movsxd r10, r10d
        mov dword[rcx + 4*r10], 0
        add r9, 4
        cmp rdi, r9
        jne marble_LBB96_42
marble_LBB96_43:
        test rsi, rsi
        je marble_LBB96_46
        add r9d, edx
        mov r10, rsi
        align 16, 0x90
marble_LBB96_45:
        movsxd r9, r9d
        mov dword[rcx + 4*r9], 0
        inc r9d
        dec r10
        jne marble_LBB96_45
        jmp marble_LBB96_46
        align 16, 0x90
marble_LBB96_47:
        lea rax, [8*r14]
        lea rdx, [pp_seg]
        movsx ecx, word[rdx + 2*rax + 8]
        xorps xmm0, xmm0
        cvtsi2sd xmm0, ecx
        movsd xmm4, qword[marble_LCPI96_2]
        mulsd xmm0, xmm4
        cvtsd2ss xmm0, xmm0
        movsx ecx, word[rdx + 2*rax + 10]
        xorps xmm1, xmm1
        cvtsi2sd xmm1, ecx
        mulsd xmm1, xmm4
        cvtsd2ss xmm1, xmm1
        movsx eax, word[rdx + 2*rax + 12]
        xorps xmm2, xmm2
        cvtsi2sd xmm2, eax
        mulsd xmm2, xmm4
        lea rax, [marble_L__const_game_font_init_radiuses]
        movss xmm4, dword[rax + 4*r12]
        cvtss2sd xmm4, xmm4
        mulsd xmm4, xmm2
        xorps xmm2, xmm2
        cvtsd2ss xmm2, xmm4
        lea rax, [marble_L__const_game_font_init_pows]
        movss xmm4, dword[rax + 4*r12]
        mov edi, 96
        call rs_gen_func_radial
        movsxd rcx, dword[rs_gen_reg+4]
        test rcx, rcx
        jle marble_LBB96_53
        mov rax, qword[rs_gen_reg+16]
        mov edx, ecx
        shl edx, 5
        lea edx, [rdx + 2*rdx]
        xor esi, esi
        cmp ecx, 1
        je marble_LBB96_51
        mov edi, ecx
        and edi, 2147483646
        mov r8d, ecx
        imul r8d, r14d
        mov r9d, edx
        xor esi, esi
        align 16, 0x90
marble_LBB96_50:
        movsxd r8, r8d
        movss xmm0, dword[rax + 4*r8]
        movsxd r9, r9d
        mulss xmm0, dword[rax + 4*r9]
        movss dword[rax + 4*r8], xmm0
        lea r10d, [r8 + 1]
        movsxd r10, r10d
        movss xmm0, dword[rax + 4*r10]
        lea r11d, [r9 + 1]
        movsxd r11, r11d
        mulss xmm0, dword[rax + 4*r11]
        movss dword[rax + 4*r10], xmm0
        add rsi, 2
        add r8d, 2
        add r9d, 2
        cmp rdi, rsi
        jne marble_LBB96_50
marble_LBB96_51:
        test cl, 1
        je marble_LBB96_53
        imul ecx, r14d
        add ecx, esi
        movsxd rcx, ecx
        movss xmm0, dword[rax + 4*rcx]
        add edx, esi
        movsxd rdx, edx
        mulss xmm0, dword[rax + 4*rdx]
        movss dword[rax + 4*rcx], xmm0
        jmp marble_LBB96_53
        align 16, 0x90
marble_LBB96_54:
        mov r14, qword[rbp - 72]
        lea rax, [marble_L__const_game_font_init_colors_b]
        movss xmm0, dword[rax + 4*r14]
        movss dword[rbp - 52], xmm0
        lea rax, [marble_L__const_game_font_init_colors_g]
        movss xmm0, dword[rax + 4*r14]
        movss dword[rbp - 48], xmm0
        lea rax, [marble_L__const_game_font_init_colors_r]
        movss xmm0, dword[rax + 4*r14]
        movss dword[rbp - 44], xmm0
        shl r14, 6
        mov qword[rbp - 80], r14
        mov r12d, 32
        xor r15d, r15d
        movsd xmm6, qword[marble_LCPI96_3]
        movsd xmm7, qword[marble_LCPI96_4]
        jmp marble_LBB96_55
        align 16, 0x90
marble_LBB96_85:
        mov edi, 96
        mov esi, 96
        mov edx, 96
        movss xmm0, dword[rbp - 52]
        movss xmm1, dword[rbp - 48]
        movss xmm2, dword[rbp - 44]
        call rs_gen_tex_out_rgba
        mov rax, qword[rbp - 80]
        add rax, r15
        lea rbx, [rax + 2*rax]
        lea r13, [game]
        mov dword[r13 + 8*rbx + 592], 1
        mov eax, dword[rbp - 60]
        mov dword[r13 + 8*rbx + 596], eax
        mov dword[r13 + 8*rbx + 600], eax
        mov r14d, dword[rbp - 56]
        mov edi, r14d
        call malloc
        mov qword[r13 + 8*rbx + 608], rax
        mov rsi, qword[rs_gen_reg+24]
        mov rdi, rax
        mov edx, r14d
        call memcpy
        inc r15
        inc r12d
        cmp r15, 64
        movsd xmm6, qword[marble_LCPI96_3]
        movsd xmm7, qword[marble_LCPI96_4]
        je marble_LBB96_86
marble_LBB96_55:
        lea rcx, [r15 + 32]
        mov eax, dword[rs_gen_reg]
        mov edx, dword[rs_gen_reg+4]
        test eax, eax
        movss xmm3, dword[marble_LCPI96_1]
        xorps xmm5, xmm5
        jle marble_LBB96_64
        mov rsi, qword[rs_gen_reg+16]
        mov edi, eax
        and edi, 3
        mov r8d, eax
        and r8d, 2147483644
        imul edx, r12d
        xor r9d, r9d
        jmp marble_LBB96_57
        align 16, 0x90
marble_LBB96_62:
        inc r9d
        add rdx, rax
        cmp r9d, eax
        je marble_LBB96_63
marble_LBB96_57:
        xor r10d, r10d
        cmp eax, 4
        jb marble_LBB96_59
        align 16, 0x90
marble_LBB96_58:
        lea r11d, [rdx + r10]
        movsxd r11, r11d
        mov dword[rsi + 4*r11], 0
        lea r11d, [rdx + r10]
        inc r11d
        movsxd r11, r11d
        mov dword[rsi + 4*r11], 0
        lea r11d, [rdx + r10 + 2]
        movsxd r11, r11d
        mov dword[rsi + 4*r11], 0
        lea r11d, [rdx + r10]
        add r11d, 3
        movsxd r11, r11d
        mov dword[rsi + 4*r11], 0
        add r10, 4
        cmp r8, r10
        jne marble_LBB96_58
marble_LBB96_59:
        test rdi, rdi
        je marble_LBB96_62
        add r10d, edx
        mov r11, rdi
        align 16, 0x90
marble_LBB96_61:
        movsxd r10, r10d
        mov dword[rsi + 4*r10], 0
        inc r10d
        dec r11
        jne marble_LBB96_61
        jmp marble_LBB96_62
        align 16, 0x90
marble_LBB96_63:
        mov edx, dword[rs_gen_reg+4]
marble_LBB96_64:
        lea rsi, [ch_seg]
        mov esi, dword[rsi + 4*r15]
        mov rdi, qword[rs_gen_reg+16]
        mov ebx, edx
        imul edx, ecx
        xor r9d, r9d
        xor r10d, r10d
        jmp marble_LBB96_65
        align 16, 0x90
marble_LBB96_68:
        inc r10d
        add r9d, ebx
        cmp r10d, 32
        je marble_LBB96_69
marble_LBB96_65:
        test ebx, ebx
        setle r8b
        bt esi, r10d
        setae r11b
        or r11b, r8b
        jne marble_LBB96_68
        mov r11d, edx
        mov r13d, r9d
        mov r8, rbx
        align 16, 0x90
marble_LBB96_67:
        movsxd r11, r11d
        movss xmm0, dword[rdi + 4*r11]
        cvtss2sd xmm0, xmm0
        movsxd r13, r13d
        movss xmm1, dword[rdi + 4*r13]
        cvtss2sd xmm1, xmm1
        movaps xmm2, xmm1
        mulsd xmm2, xmm6
        movapd xmm4, xmm7
        subsd xmm4, xmm2
        mulsd xmm4, xmm0
        mulsd xmm0, xmm6
        movapd xmm2, xmm7
        subsd xmm2, xmm0
        mulsd xmm2, xmm1
        addsd xmm2, xmm4
        xorps xmm0, xmm0
        cvtsd2ss xmm0, xmm2
        movss dword[rdi + 4*r11], xmm0
        inc r13d
        inc r11d
        dec r8
        jne marble_LBB96_67
        jmp marble_LBB96_68
        align 16, 0x90
marble_LBB96_69:
        mov edx, dword[rs_gen_reg+4]
        test eax, eax
        jle marble_LBB96_82
        mov rsi, qword[rs_gen_reg+16]
        imul edx, ecx
        xor edi, edi
        align 16, 0x90
marble_LBB96_71:
        xor r8d, r8d
        align 16, 0x90
marble_LBB96_72:
        lea r9d, [rdx + r8]
        movsxd r9, r9d
        movss xmm0, dword[rsi + 4*r9]
        movaps xmm1, xmm3
        minss xmm1, xmm0
        cmpltss xmm0, xmm5
        andnps xmm0, xmm1
        movss dword[rsi + 4*r9], xmm0
        inc r8
        cmp rax, r8
        jne marble_LBB96_72
        inc edi
        add rdx, rax
        cmp edi, eax
        jne marble_LBB96_71
        mov rdx, qword[rs_gen_reg+16]
        mov esi, dword[rs_gen_reg+4]
        shl esi, 5
        lea esi, [rsi + 2*rsi]
        mov edi, eax
        and edi, 3
        mov r8d, eax
        and r8d, 2147483644
        xor r9d, r9d
        jmp marble_LBB96_75
        align 16, 0x90
marble_LBB96_80:
        inc r9d
        add rsi, rax
        cmp r9d, eax
        je marble_LBB96_81
marble_LBB96_75:
        xor r10d, r10d
        cmp eax, 4
        jb marble_LBB96_77
        align 16, 0x90
marble_LBB96_76:
        lea r11d, [rsi + r10]
        movsxd r11, r11d
        mov dword[rdx + 4*r11], 1065353216
        lea r11d, [rsi + r10]
        inc r11d
        movsxd r11, r11d
        mov dword[rdx + 4*r11], 1065353216
        lea r11d, [rsi + r10 + 2]
        movsxd r11, r11d
        mov dword[rdx + 4*r11], 1065353216
        lea r11d, [rsi + r10]
        add r11d, 3
        movsxd r11, r11d
        mov dword[rdx + 4*r11], 1065353216
        add r10, 4
        cmp r8, r10
        jne marble_LBB96_76
marble_LBB96_77:
        test rdi, rdi
        je marble_LBB96_80
        add r10d, esi
        mov r11, rdi
        align 16, 0x90
marble_LBB96_79:
        movsxd r10, r10d
        mov dword[rdx + 4*r10], 1065353216
        inc r10d
        dec r11
        jne marble_LBB96_79
        jmp marble_LBB96_80
        align 16, 0x90
marble_LBB96_81:
        mov edx, dword[rs_gen_reg+4]
marble_LBB96_82:
        test edx, edx
        jle marble_LBB96_85
        xor eax, eax
        xor edx, edx
        align 16, 0x90
marble_LBB96_84:
        mov rsi, qword[rs_gen_reg+24]
        cdqe
        mov byte[rsi + rax], 0
        mov rsi, qword[rs_gen_reg+24]
        mov byte[rsi + rax + 1], 0
        mov rsi, qword[rs_gen_reg+24]
        mov byte[rsi + rax + 2], 0
        mov rsi, qword[rs_gen_reg+24]
        mov byte[rsi + rax + 3], 0
        inc rdx
        movsxd rsi, dword[rs_gen_reg+4]
        add eax, 4
        cmp rdx, rsi
        jl marble_LBB96_84
        jmp marble_LBB96_85
        align 16, 0x90
marble_LBB96_86:
        mov rax, qword[rs_gen_reg+16]
        test rax, rax
        je marble_LBB96_88
        mov dword[rax - 4], 0
marble_LBB96_88:
        mov rax, qword[rs_gen_reg+24]
        test rax, rax
        mov rcx, qword[rbp - 72]
        je marble_LBB96_90
        mov dword[rax - 4], 0
        jmp marble_LBB96_90
marble_LBB96_91:
        mov dword[rs_gen_reg+12], 1065353216
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
        align 16, 0x90
texture_init:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
        mov dword[rdi], 1
        mov dword[rdi + 4], esi
        mov dword[rdi + 8], edx
        imul esi, edx
        lea edi, [4*rsi]
        call malloc
        mov qword[rbx + 16], rax
        add rsp, 8
        pop rbx
        pop rbp
        ret
        align 16, 0x90
game_font_term:
        push rbp
        mov rbp, rsp
        mov eax, 632
        lea rcx, [game]
        jmp marble_LBB98_1
        align 16, 0x90
marble_LBB98_5:
        mov dword[rax + rcx - 16], 0
        add rax, 48
        cmp rax, 6776
        je marble_LBB98_6
marble_LBB98_1:
        mov rdx, qword[rax + rcx - 24]
        test rdx, rdx
        je marble_LBB98_3
        mov dword[rdx - 4], 0
marble_LBB98_3:
        mov dword[rax + rcx - 40], 0
        mov rdx, qword[rax + rcx]
        test rdx, rdx
        je marble_LBB98_5
        mov dword[rdx - 4], 0
        jmp marble_LBB98_5
marble_LBB98_6:
        pop rbp
        ret
        align 16, 0x90
texture_free:
        mov rax, qword[rdi + 16]
        test rax, rax
        je marble_LBB99_2
        push rbp
        mov rbp, rsp
        mov dword[rax - 4], 0
        pop rbp
marble_LBB99_2:
        mov dword[rdi], 0
        ret
        align 16, 0x90
game_textout:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov rbx, rcx
        mov r14d, edx
        mov dword[rbp - 48], esi
        mov dword[rbp - 44], edi
        shl r14d, 6
        movsxd rax, r14d
        shl rax, 3
        lea r15, [rax + 2*rax]
        xor r12d, r12d
        lea r13, [game]
        jmp marble_LBB100_1
        align 16, 0x90
marble_LBB100_4:
        inc r12
marble_LBB100_1:
        movzx eax, byte[rbx + r12]
        cmp eax, 32
        je marble_LBB100_4
        test eax, eax
        je marble_LBB100_5
        movsx eax, al
        cwde
        lea ecx, [rax - 48]
        lea edx, [rax + 15]
        test cx, cx
        cmovns edx, ecx
        and edx, -64
        neg edx
        add eax, edx
        add eax, -48
        cwde
        add eax, r14d
        cdqe
        lea rax, [rax + 2*rax]
        lea rsi, [8*rax + 592]
        add rsi, r13
        mov edx, dword[r15 + r13 + 596]
        imul edx, r12d
        add edx, dword[rbp - 44]
        mov rdi, r13
        mov ecx, dword[rbp - 48]
        mov r8d, 2
        call texture_draw
        jmp marble_LBB100_4
marble_LBB100_5:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
        align 16, 0x90
game_textout_adv:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov rbx, r9
        mov dword[rbp - 52], r8d
        mov r15d, ecx
        mov dword[rbp - 48], edx
        mov dword[rbp - 44], esi
        mov qword[rbp - 64], rdi
        shl r15d, 6
        movsxd rax, r15d
        shl rax, 3
        lea r12, [rax + 2*rax]
        xor r13d, r13d
        lea r14, [game]
        jmp marble_LBB101_1
        align 16, 0x90
marble_LBB101_4:
        inc r13
marble_LBB101_1:
        movzx eax, byte[rbx + r13]
        cmp eax, 32
        je marble_LBB101_4
        test eax, eax
        je marble_LBB101_5
        movsx eax, al
        cwde
        lea ecx, [rax - 48]
        lea edx, [rax + 15]
        test cx, cx
        cmovns edx, ecx
        and edx, -64
        neg edx
        add eax, edx
        add eax, -48
        cwde
        add eax, r15d
        cdqe
        lea rax, [rax + 2*rax]
        lea rsi, [r14 + 8*rax]
        add rsi, 592
        mov edx, dword[r12 + r14 + 596]
        imul edx, r13d
        add edx, dword[rbp - 44]
        mov rdi, qword[rbp - 64]
        mov ecx, dword[rbp - 48]
        mov r8d, dword[rbp - 52]
        call texture_draw
        jmp marble_LBB101_4
marble_LBB101_5:
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
        align 16, 0x90
game_textout_at_center:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov rbx, rcx
        mov r14d, edx
        mov dword[rbp - 44], esi
        shl r14d, 6
        movsxd rax, r14d
        shl rax, 3
        lea rax, [rax + 2*rax]
        lea r12, [game]
        mov qword[rbp - 56], rax
        mov ecx, dword[r12 + rax + 596]
        movzx eax, byte[rbx]
        xor edx, edx
        test al, al
        je marble_LBB102_2
        align 16, 0x90
marble_LBB102_1:
        cmp byte[rbx + rdx + 1], 0
        lea rdx, [rdx + 1]
        jne marble_LBB102_1
marble_LBB102_2:
        imul edx, ecx
        mov r15d, 512
        sub r15d, edx
        shr r15d, 1
        add r15d, edi
        xor r13d, r13d
        jmp marble_LBB102_3
        align 16, 0x90
marble_LBB102_6:
        movzx eax, byte[rbx + r13 + 1]
        inc r13
marble_LBB102_3:
        cmp al, 32
        je marble_LBB102_6
        movzx ecx, al
        test ecx, ecx
        je marble_LBB102_7
        movsx eax, al
        lea ecx, [rax - 48]
        lea edx, [rax + 15]
        test cx, cx
        cmovns edx, ecx
        and edx, -64
        neg edx
        add eax, edx
        add eax, -48
        cwde
        add eax, r14d
        cdqe
        lea rax, [rax + 2*rax]
        lea rsi, [r12 + 8*rax]
        add rsi, 592
        mov rax, qword[rbp - 56]
        mov edx, dword[rax + r12 + 596]
        imul edx, r13d
        add edx, r15d
        mov rdi, r12
        mov ecx, dword[rbp - 44]
        mov r8d, 2
        call texture_draw
        jmp marble_LBB102_6
marble_LBB102_7:
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
        align 8
marble_LCPI103_0:
        dq 0x406fe00000000000
marble_LCPI103_1:
        dq 0x3ff0000000000000
        align 16, 0x90
texture_draw:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 48
        mov r9d, ecx
        mov eax, dword[rsi + 4]
        mov r10d, dword[rsi + 8]
        mov qword[rbp - 48], r9
        add r9d, r10d
        mov ecx, dword[rdi + 4]
        mov r11d, dword[rdi + 8]
        xor r15d, r15d
        mov dword[rbp - 52], r11d
        sub r11d, r9d
        cmovge r11d, r15d
        mov qword[rbp - 72], rdx
        lea ebx, [rax + rdx]
        mov r9d, ecx
        sub r9d, ebx
        cmovge r9d, r15d
        test r8d, 65536
        jne marble_LBB103_2
        mov rcx, qword[rbp - 48]
        mov ebx, ecx
        neg ebx
        mov r14d, ecx
        sar r14d, 31
        and r14d, ebx
        add r11d, r10d
        mov rdx, qword[rbp - 72]
        mov ebx, edx
        neg ebx
        mov ecx, edx
        sar ecx, 31
        and ecx, ebx
        mov dword[rbp - 56], ecx
        add r9d, eax
        mov dword[rbp - 52], r11d
        mov ecx, r9d
        xor r9d, r9d
        jmp marble_LBB103_3
marble_LBB103_2:
        xor r14d, r14d
        mov dword[rbp - 56], 0
        mov edx, ecx
        mov rcx, qword[rbp - 48]
        mov r15d, ecx
        mov rcx, qword[rbp - 72]
        mov r9d, ecx
        mov ecx, edx
        mov qword[rbp - 48], 0
        mov qword[rbp - 72], 0
marble_LBB103_3:
        mov qword[rbp - 80], r9
        imul r10d, eax
        shl r10d, 2
        movzx eax, r8w
        cmp eax, 1
        mov dword[rbp - 88], ecx
        jg marble_LBB103_12
        test eax, eax
        je marble_LBB103_26
        cmp eax, 1
        jne marble_LBB103_32
        cmp r14d, dword[rbp - 52]
        jge marble_LBB103_32
        mov eax, ecx
        mov edx, dword[rbp - 56]
        sub eax, edx
        mov dword[rbp - 84], eax
        add r15d, r14d
        mov rax, qword[rbp - 80]
        add eax, edx
        mov qword[rbp - 80], rax
        mov rax, qword[rbp - 48]
        add eax, r14d
        mov qword[rbp - 48], rax
        mov rax, qword[rbp - 72]
        add eax, edx
        mov qword[rbp - 72], rax
        jmp marble_LBB103_8
        align 16, 0x90
marble_LBB103_11:
        mov r14d, dword[rbp - 60]
        inc r14d
        inc r11d
        mov rax, qword[rbp - 48]
        inc eax
        mov qword[rbp - 48], rax
        cmp r14d, dword[rbp - 52]
        mov r15d, r11d
        mov ecx, dword[rbp - 88]
        je marble_LBB103_32
marble_LBB103_8:
        mov dword[rbp - 60], r14d
        cmp ecx, dword[rbp - 56]
        mov r11d, r15d
        jle marble_LBB103_11
        mov rax, qword[rbp - 72]
        mov r9d, eax
        mov rax, qword[rbp - 80]
        mov r12d, eax
        mov r8d, dword[rbp - 84]
        align 16, 0x90
marble_LBB103_10:
        mov r14, qword[rdi + 16]
        mov eax, dword[rdi + 4]
        mov rcx, qword[rbp - 48]
        imul eax, ecx
        add eax, r9d
        shl eax, 2
        movsxd r15, eax
        movzx r13d, byte[r14 + r15]
        mov rbx, qword[rsi + 16]
        mov eax, dword[rsi + 4]
        imul eax, r11d
        add eax, r12d
        shl eax, 2
        cdq
        idiv r10d
        movsxd rax, edx
        movzx eax, byte[rbx + rax]
        add eax, r13d
        cmp eax, 255
        mov edx, 255
        cmovae eax, edx
        mov byte[r14 + r15], al
        mov r14, qword[rdi + 16]
        mov eax, dword[rdi + 4]
        imul eax, ecx
        add eax, r9d
        shl eax, 2
        movsxd rbx, eax
        movzx r15d, byte[r14 + rbx + 1]
        mov r13, qword[rsi + 16]
        mov eax, dword[rsi + 4]
        imul eax, r11d
        add eax, r12d
        lea eax, [4*rax + 1]
        cdq
        idiv r10d
        movsxd rax, edx
        movzx eax, byte[r13 + rax]
        add eax, r15d
        cmp eax, 255
        mov edx, 255
        cmovae eax, edx
        mov byte[r14 + rbx + 1], al
        mov r14, qword[rdi + 16]
        mov eax, dword[rdi + 4]
        imul eax, ecx
        add eax, r9d
        shl eax, 2
        movsxd rbx, eax
        movzx r15d, byte[r14 + rbx + 2]
        mov r13, qword[rsi + 16]
        mov eax, dword[rsi + 4]
        imul eax, r11d
        add eax, r12d
        lea eax, [4*rax + 2]
        cdq
        idiv r10d
        movsxd rax, edx
        mov ecx, 255
        movzx eax, byte[r13 + rax]
        add eax, r15d
        cmp eax, 255
        cmovae eax, ecx
        mov byte[r14 + rbx + 2], al
        inc r12d
        inc r9d
        dec r8d
        jne marble_LBB103_10
        jmp marble_LBB103_11
marble_LBB103_12:
        cmp eax, 3
        je marble_LBB103_20
        cmp eax, 2
        jne marble_LBB103_32
        cmp r14d, dword[rbp - 52]
        jge marble_LBB103_32
        add r15d, r14d
        mov rax, qword[rbp - 48]
        add eax, r14d
        mov qword[rbp - 48], rax
        movsd xmm0, qword[marble_LCPI103_0]
        movsd xmm1, qword[marble_LCPI103_1]
        jmp marble_LBB103_16
        align 16, 0x90
marble_LBB103_19:
        inc r14d
        inc r9d
        mov rax, qword[rbp - 48]
        inc eax
        mov qword[rbp - 48], rax
        cmp r14d, dword[rbp - 52]
        mov r15d, r9d
        je marble_LBB103_32
marble_LBB103_16:
        cmp ecx, dword[rbp - 56]
        mov r9d, r15d
        jle marble_LBB103_19
        mov eax, dword[rbp - 56]
        mov ebx, eax
        mov dword[rbp - 60], r9d
        align 16, 0x90
marble_LBB103_18:
        mov r8d, dword[rsi + 4]
        mov eax, r14d
        imul eax, r8d
        mov r13, qword[rsi + 16]
        add eax, ebx
        lea eax, [4*rax + 3]
        cdq
        idiv r10d
        movsxd rax, edx
        movzx eax, byte[r13 + rax]
        xorps xmm2, xmm2
        cvtsi2sd xmm2, eax
        divsd xmm2, xmm0
        mov r15, qword[rdi + 16]
        mov eax, dword[rdi + 4]
        imul eax, dword[rbp - 48]
        mov rdx, qword[rbp - 72]
        lea r12d, [rdx + rbx]
        add eax, r12d
        shl eax, 2
        mov ecx, r14d
        movsxd r14, eax
        imul r8d, r9d
        movzx r11d, byte[r15 + r14]
        mov rax, qword[rbp - 80]
        lea r9d, [rax + rbx]
        add r8d, r9d
        shl r8d, 2
        mov eax, r8d
        cdq
        idiv r10d
        movsxd rax, edx
        movzx eax, byte[r13 + rax]
        xorps xmm3, xmm3
        cvtsi2ss xmm3, eax
        cvtsd2ss xmm2, xmm2
        xorps xmm4, xmm4
        cvtss2sd xmm4, xmm2
        mulss xmm3, xmm2
        movapd xmm2, xmm1
        subsd xmm2, xmm4
        xorps xmm4, xmm4
        cvtsi2sd xmm4, r11d
        cvtss2sd xmm3, xmm3
        mulsd xmm4, xmm2
        addsd xmm3, xmm4
        cvttsd2si eax, xmm3
        mov byte[r15 + r14], al
        mov r13d, dword[rsi + 4]
        mov eax, ecx
        imul eax, r13d
        add eax, ebx
        lea eax, [4*rax + 3]
        mov r15, qword[rsi + 16]
        cdq
        idiv r10d
        movsxd rax, edx
        movzx eax, byte[r15 + rax]
        xorps xmm2, xmm2
        cvtsi2sd xmm2, eax
        mov r8, qword[rdi + 16]
        mov eax, dword[rdi + 4]
        imul eax, dword[rbp - 48]
        add eax, r12d
        shl eax, 2
        imul r13d, dword[rbp - 60]
        add r13d, r9d
        movsxd r11, eax
        lea eax, [4*r13 + 1]
        cdq
        movzx r14d, byte[r8 + r11 + 1]
        idiv r10d
        movsxd rax, edx
        movzx eax, byte[r15 + rax]
        divsd xmm2, xmm0
        xorps xmm3, xmm3
        cvtsi2ss xmm3, eax
        cvtsd2ss xmm2, xmm2
        xorps xmm4, xmm4
        cvtss2sd xmm4, xmm2
        mulss xmm3, xmm2
        movapd xmm2, xmm1
        subsd xmm2, xmm4
        xorps xmm4, xmm4
        cvtsi2sd xmm4, r14d
        mov r14d, ecx
        mov ecx, dword[rbp - 88]
        cvtss2sd xmm3, xmm3
        mulsd xmm4, xmm2
        addsd xmm3, xmm4
        cvttsd2si eax, xmm3
        mov byte[r8 + r11 + 1], al
        mov r13d, dword[rsi + 4]
        mov eax, r14d
        imul eax, r13d
        add eax, ebx
        lea eax, [4*rax + 3]
        mov r15, qword[rsi + 16]
        cdq
        idiv r10d
        movsxd rax, edx
        movzx eax, byte[r15 + rax]
        xorps xmm2, xmm2
        cvtsi2sd xmm2, eax
        mov r8, qword[rdi + 16]
        mov eax, dword[rdi + 4]
        imul eax, dword[rbp - 48]
        add eax, r12d
        shl eax, 2
        imul r13d, dword[rbp - 60]
        add r13d, r9d
        movsxd r9, eax
        lea eax, [4*r13 + 2]
        cdq
        movzx r11d, byte[r8 + r9 + 2]
        idiv r10d
        movsxd rax, edx
        movzx eax, byte[r15 + rax]
        xorps xmm3, xmm3
        cvtsi2ss xmm3, eax
        divsd xmm2, xmm0
        cvtsd2ss xmm2, xmm2
        xorps xmm4, xmm4
        cvtss2sd xmm4, xmm2
        mulss xmm3, xmm2
        movapd xmm2, xmm1
        subsd xmm2, xmm4
        xorps xmm4, xmm4
        cvtsi2sd xmm4, r11d
        cvtss2sd xmm3, xmm3
        mulsd xmm4, xmm2
        addsd xmm3, xmm4
        cvttsd2si eax, xmm3
        mov byte[r8 + r9 + 2], al
        mov r9d, dword[rbp - 60]
        inc ebx
        cmp ecx, ebx
        jne marble_LBB103_18
        jmp marble_LBB103_19
marble_LBB103_26:
        cmp r14d, dword[rbp - 52]
        jge marble_LBB103_32
        mov rax, qword[rbp - 48]
        add eax, r14d
        mov qword[rbp - 48], rax
        add r15d, r14d
        mov r12, qword[rbp - 80]
        mov r11, qword[rbp - 72]
        jmp marble_LBB103_28
        align 16, 0x90
marble_LBB103_31:
        mov r14d, dword[rbp - 60]
        inc r14d
        mov rax, qword[rbp - 48]
        inc eax
        mov qword[rbp - 48], rax
        inc r15d
        cmp r14d, dword[rbp - 52]
        je marble_LBB103_32
marble_LBB103_28:
        mov dword[rbp - 60], r14d
        cmp ecx, dword[rbp - 56]
        jle marble_LBB103_31
        mov eax, dword[rbp - 56]
        mov r8d, eax
        align 16, 0x90
marble_LBB103_30:
        mov eax, dword[rsi + 4]
        imul eax, r15d
        lea r9d, [r12 + r8]
        add eax, r9d
        shl eax, 2
        cdq
        mov rbx, qword[rsi + 16]
        idiv r10d
        movsxd rax, edx
        movzx eax, byte[rbx + rax]
        mov rdx, qword[rdi + 16]
        mov r14d, dword[rdi + 4]
        mov r13, qword[rbp - 48]
        imul r14d, r13d
        lea ebx, [r11 + r8]
        add r14d, ebx
        shl r14d, 2
        movsxd r14, r14d
        mov byte[rdx + r14], al
        mov eax, dword[rsi + 4]
        imul eax, r15d
        add eax, r9d
        mov r14, qword[rsi + 16]
        lea eax, [4*rax + 1]
        cdq
        idiv r10d
        movsxd rax, edx
        mov rdx, qword[rdi + 16]
        movzx eax, byte[r14 + rax]
        mov r14d, dword[rdi + 4]
        imul r14d, r13d
        add r14d, ebx
        shl r14d, 2
        movsxd r14, r14d
        mov byte[rdx + r14 + 1], al
        mov eax, dword[rsi + 4]
        mov r14, qword[rsi + 16]
        imul eax, r15d
        add eax, r9d
        lea eax, [4*rax + 2]
        cdq
        idiv r10d
        movsxd rax, edx
        movzx eax, byte[r14 + rax]
        mov edx, dword[rdi + 4]
        imul edx, r13d
        mov r14, qword[rdi + 16]
        add edx, ebx
        shl edx, 2
        movsxd rdx, edx
        mov byte[r14 + rdx + 2], al
        mov eax, dword[rsi + 4]
        imul eax, r15d
        add eax, r9d
        mov r9, qword[rsi + 16]
        lea eax, [4*rax + 3]
        cdq
        idiv r10d
        movsxd rax, edx
        movzx eax, byte[r9 + rax]
        mov edx, dword[rdi + 4]
        imul edx, r13d
        add edx, ebx
        mov r9, qword[rdi + 16]
        shl edx, 2
        movsxd rdx, edx
        mov byte[r9 + rdx + 3], al
        inc r8d
        cmp ecx, r8d
        jne marble_LBB103_30
        jmp marble_LBB103_31
marble_LBB103_20:
        cmp r14d, dword[rbp - 52]
        jge marble_LBB103_32
        mov eax, ecx
        mov edx, dword[rbp - 56]
        sub eax, edx
        mov dword[rbp - 84], eax
        add r15d, r14d
        mov rax, qword[rbp - 80]
        add eax, edx
        mov qword[rbp - 80], rax
        mov rax, qword[rbp - 48]
        add eax, r14d
        mov qword[rbp - 48], rax
        mov rax, qword[rbp - 72]
        add eax, edx
        mov qword[rbp - 72], rax
        jmp marble_LBB103_22
        align 16, 0x90
marble_LBB103_25:
        mov r14d, dword[rbp - 60]
        inc r14d
        inc r11d
        mov rax, qword[rbp - 48]
        inc eax
        mov qword[rbp - 48], rax
        cmp r14d, dword[rbp - 52]
        mov r15d, r11d
        mov ecx, dword[rbp - 88]
        je marble_LBB103_32
marble_LBB103_22:
        mov dword[rbp - 60], r14d
        cmp ecx, dword[rbp - 56]
        mov r11d, r15d
        jle marble_LBB103_25
        mov rax, qword[rbp - 72]
        mov r9d, eax
        mov rax, qword[rbp - 80]
        mov ebx, eax
        mov r12d, dword[rbp - 84]
        align 16, 0x90
marble_LBB103_24:
        mov r14, qword[rdi + 16]
        mov eax, dword[rdi + 4]
        mov rcx, qword[rbp - 48]
        imul eax, ecx
        add eax, r9d
        shl eax, 2
        movsxd r15, eax
        movzx r13d, byte[r14 + r15]
        mov r8, qword[rsi + 16]
        mov eax, dword[rsi + 4]
        imul eax, r11d
        add eax, ebx
        shl eax, 2
        cdq
        idiv r10d
        movsxd rax, edx
        movzx eax, byte[r8 + rax]
        imul eax, r13d
        imul eax, eax, 32897
        shr eax, 23
        mov byte[r14 + r15], al
        mov r14, qword[rdi + 16]
        mov eax, dword[rdi + 4]
        imul eax, ecx
        add eax, r9d
        shl eax, 2
        movsxd r8, eax
        movzx r15d, byte[r14 + r8 + 1]
        mov r13, qword[rsi + 16]
        mov eax, dword[rsi + 4]
        imul eax, r11d
        add eax, ebx
        lea eax, [4*rax + 1]
        cdq
        idiv r10d
        movsxd rax, edx
        movzx eax, byte[r13 + rax]
        imul eax, r15d
        imul eax, eax, 32897
        shr eax, 23
        mov byte[r14 + r8 + 1], al
        mov r14, qword[rdi + 16]
        mov eax, dword[rdi + 4]
        imul eax, ecx
        add eax, r9d
        shl eax, 2
        movsxd r8, eax
        movzx r15d, byte[r14 + r8 + 2]
        mov r13, qword[rsi + 16]
        mov eax, dword[rsi + 4]
        imul eax, r11d
        add eax, ebx
        lea eax, [4*rax + 2]
        cdq
        idiv r10d
        movsxd rax, edx
        movzx eax, byte[r13 + rax]
        imul eax, r15d
        imul eax, eax, 32897
        shr eax, 23
        mov byte[r14 + r8 + 2], al
        inc ebx
        inc r9d
        dec r12d
        jne marble_LBB103_24
        jmp marble_LBB103_25
marble_LBB103_32:
        add rsp, 48
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
        align 16, 0x90
menu_cursor_click:
        push rbp
        mov rbp, rsp
        pop rbp
        ret
        align 16, 0x90
menu_action_start:
        push rbp
        mov rbp, rsp
        mov dword[game+7008], 2
        pop rbp
        ret
        align 16, 0x90
menu_action_exit:
        push rbp
        mov rbp, rsp
        call GameTerm
        xor edi, edi
        xor esi, esi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        xor r9d, r9d
        pop rbp
        jmp marble_call
        align 16, 0x90
game_draw:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 40
        cmp dword[game+7116], 0
        je marble_LBB107_145
        cmp dword[game+7008], 1
        ja marble_LBB107_101
        lea rbx, [game]
        lea rsi, [game+40]
        mov rdi, rbx
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call texture_draw
        cmp dword[game+7008], 0
        je marble_LBB107_3
        lea r14, [game]
        lea rsi, [game+112]
        mov rdi, r14
        xor edx, edx
        mov ecx, 50
        mov r8d, 2
        call texture_draw
        cmp dword[game+7120], 0
        je marble_LBB107_67
        mov eax, dword[game+596]
        lea eax, [rax + 8*rax]
        mov r12d, 512
        sub r12d, eax
        shr r12d, 1
        mov al, 71
        xor r13d, r13d
        lea r15, [marble_L_str_2]
        jmp marble_LBB107_15
        align 16, 0x90
marble_LBB107_18:
        movzx eax, byte[r13 + r15 + 1]
        inc r13
marble_LBB107_15:
        cmp al, 32
        je marble_LBB107_18
        movzx ecx, al
        test ecx, ecx
        je marble_LBB107_19
        movsx eax, al
        lea ecx, [rax - 48]
        lea edx, [rax + 15]
        test cx, cx
        cmovns edx, ecx
        and edx, -64
        neg edx
        add eax, edx
        add eax, -48
        movsx rax, ax
        lea rax, [rax + 2*rax]
        lea rsi, [r14 + 8*rax]
        add rsi, 592
        mov edx, dword[game+596]
        imul edx, r13d
        add edx, r12d
        mov rdi, r14
        mov ecx, 230
        mov r8d, 2
        call texture_draw
        jmp marble_LBB107_18
marble_LBB107_101:
        lea rdi, [game]
        lea rsi, [game+64]
        xor r14d, r14d
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call texture_draw
        mov rax, qword[game+7032]
        xor r12d, r12d
        mov dword[rbp - 60], 0
        jmp marble_LBB107_102
        align 16, 0x90
marble_LBB107_108:
        inc r12
        add r14, 11
        cmp r12, 8
        je marble_LBB107_109
marble_LBB107_102:
        lea ecx, [8*r12]
        lea r13d, [rcx + 4*rcx]
        mov rbx, -440
        mov r15, r14
        jmp marble_LBB107_103
        align 16, 0x90
marble_LBB107_106:
        add ecx, r13d
        and edx, 15
        lea rax, [rdx + 2*rdx]
        lea rdi, [game]
        lea rsi, [rdi + 8*rax]
        add rsi, 160
        lea edx, [rbx + 476]
        mov r8d, 2
        call texture_draw
        mov rax, qword[game+7032]
marble_LBB107_107:
        inc r15
        add rbx, 40
        je marble_LBB107_108
marble_LBB107_103:
        movzx edx, byte[rax + r15]
        test dl, 16
        je marble_LBB107_107
        mov ecx, 128
        test dl, 64
        je marble_LBB107_106
        mov eax, dword[game+7020]
        lea eax, [rax + 4*rax]
        lea ecx, [8*rax + 40]
        sar ecx, 2
        add ecx, 88
        mov dword[rbp - 60], 1
        jmp marble_LBB107_106
marble_LBB107_109:
        cmp dword[game+7040], 0
        je marble_LBB107_111
        lea rdi, [game]
        movzx eax, byte[game+7044]
        lea eax, [rax + 4*rax]
        lea edx, [8*rax + 36]
        movzx eax, byte[game+7045]
        lea eax, [rax + 4*rax]
        lea ecx, [8*rax + 128]
        lea rsi, [game+328]
        mov r8d, 2
        call texture_draw
marble_LBB107_111:
        cmp dword[game+7048], 0
        lea r15, [game]
        je marble_LBB107_114
        xor ebx, ebx
        align 16, 0x90
marble_LBB107_113:
        movsxd rbx, ebx
        mov eax, dword[r15 + 4*rbx + 7052]
        movzx ecx, al
        movzx edi, ah
        shr eax, 16
        movzx eax, al
        lea rax, [rax + 2*rax]
        lea rsi, [r15 + 8*rax]
        add rsi, 352
        lea eax, [rcx + 4*rcx]
        lea edx, [8*rax + 24]
        lea eax, [rdi + 4*rdi]
        lea ecx, [8*rax + 116]
        mov rdi, r15
        mov r8d, 2
        call texture_draw
        inc ebx
        cmp ebx, dword[game+7048]
        jb marble_LBB107_113
marble_LBB107_114:
        mov eax, dword[game+7124]
        cmp eax, 251
        jl marble_LBB107_116
        cmp dword[rbp - 60], 0
        sete r14b
        jmp marble_LBB107_120
marble_LBB107_116:
        cmp eax, 126
        jl marble_LBB107_118
        mov ecx, eax
        shr ecx, 3
        jmp marble_LBB107_119
marble_LBB107_19:
        mov eax, dword[game+5204]
        lea eax, [rax + 8*rax]
        mov r12d, 512
        sub r12d, eax
        shr r12d, 1
        add r12d, -3
        mov al, 71
        xor r13d, r13d
        jmp marble_LBB107_20
        align 16, 0x90
marble_LBB107_23:
        movzx eax, byte[r13 + r15 + 1]
        inc r13
marble_LBB107_20:
        cmp al, 32
        je marble_LBB107_23
        movzx ecx, al
        test ecx, ecx
        je marble_LBB107_24
        movsx eax, al
        lea ecx, [rax - 48]
        lea edx, [rax + 15]
        test cx, cx
        cmovns edx, ecx
        and edx, -64
        neg edx
        add eax, edx
        add eax, 144
        movzx eax, ax
        lea rax, [rax + 2*rax]
        lea rsi, [r14 + 8*rax]
        add rsi, 592
        mov edx, dword[game+5204]
        imul edx, r13d
        add edx, r12d
        mov rdi, r14
        mov ecx, 228
        mov r8d, 2
        call texture_draw
        jmp marble_LBB107_23
marble_LBB107_24:
        mov rax, 8655982553212142389
        mov qword[rbp - 72], rax
        mov dword[rbp - 65], 7895160
        lea rax, [rbp - 70]
        align 16, 0x90
marble_LBB107_25:
        cmp byte[rax - 1], 120
        lea rax, [rax + 1]
        jne marble_LBB107_25
        movsxd rcx, dword[game+7120]
        imul rdx, rcx, 1374389535
        mov rsi, rdx
        shr rsi, 63
        sar rdx, 37
        add edx, esi
        movsxd rdx, edx
        imul rsi, rdx, 1717986919
        mov rdi, rsi
        shr rdi, 63
        shr rsi, 34
        add esi, edi
        add esi, esi
        lea esi, [rsi + 4*rsi]
        sub edx, esi
        add dl, 48
        mov byte[rax - 2], dl
        imul rcx, rcx, 1717986919
        mov rdx, rcx
        shr rdx, 63
        sar rcx, 34
        add ecx, edx
        movsxd rcx, ecx
        imul rdx, rcx, 1717986919
        mov rsi, rdx
        shr rsi, 63
        shr rdx, 34
        add edx, esi
        add edx, edx
        lea edx, [rdx + 4*rdx]
        sub ecx, edx
        add cl, 48
        mov byte[rax - 1], cl
        movsxd rcx, dword[game+7120]
        imul rdx, rcx, 1717986919
        mov rsi, rdx
        shr rsi, 63
        shr rdx, 34
        add edx, esi
        add edx, edx
        lea edx, [rdx + 4*rdx]
        sub ecx, edx
        add cl, 48
        mov byte[rax], cl
        mov eax, dword[game+596]
        mov r15d, 512
        lea rcx, [rbp - 71]
        align 16, 0x90
marble_LBB107_27:
        sub r15d, eax
        cmp byte[rcx], 0
        lea rcx, [rcx + 1]
        jne marble_LBB107_27
        shr r15d, 1
        mov al, 53
        xor r12d, r12d
        jmp marble_LBB107_29
        align 16, 0x90
marble_LBB107_32:
        movzx eax, byte[rbp + r12 - 71]
        inc r12
marble_LBB107_29:
        cmp al, 32
        je marble_LBB107_32
        movzx ecx, al
        test ecx, ecx
        je marble_LBB107_33
        movsx eax, al
        lea ecx, [rax - 48]
        lea edx, [rax + 15]
        test cx, cx
        cmovns edx, ecx
        and edx, -64
        neg edx
        add eax, edx
        add eax, -48
        movsx rax, ax
        lea rax, [rax + 2*rax]
        lea rsi, [r14 + 8*rax]
        add rsi, 592
        mov edx, dword[game+596]
        imul edx, r12d
        add edx, r15d
        mov rdi, r14
        mov ecx, 260
        mov r8d, 2
        call texture_draw
        jmp marble_LBB107_32
marble_LBB107_33:
        mov eax, dword[game+5204]
        mov r15d, 512
        lea rcx, [rbp - 71]
        align 16, 0x90
marble_LBB107_34:
        sub r15d, eax
        cmp byte[rcx], 0
        lea rcx, [rcx + 1]
        jne marble_LBB107_34
        shr r15d, 1
        add r15d, -3
        mov al, 53
        xor r12d, r12d
        jmp marble_LBB107_36
        align 16, 0x90
marble_LBB107_39:
        movzx eax, byte[rbp + r12 - 71]
        inc r12
marble_LBB107_36:
        cmp al, 32
        je marble_LBB107_39
        movzx ecx, al
        test ecx, ecx
        je marble_LBB107_40
        movsx eax, al
        lea ecx, [rax - 48]
        lea edx, [rax + 15]
        test cx, cx
        cmovns edx, ecx
        and edx, -64
        neg edx
        add eax, edx
        add eax, 144
        movzx eax, ax
        lea rax, [rax + 2*rax]
        lea rsi, [r14 + 8*rax]
        add rsi, 592
        mov edx, dword[game+5204]
        imul edx, r12d
        add edx, r15d
        mov rdi, r14
        mov ecx, 258
        mov r8d, 2
        call texture_draw
        jmp marble_LBB107_39
marble_LBB107_40:
        mov ecx, dword[game+7024]
        cmp dword[game+7120], ecx
        jne marble_LBB107_51
        mov eax, dword[game+596]
        add eax, eax
        lea eax, [rax + 4*rax]
        mov r12d, 512
        sub r12d, eax
        shr r12d, 1
        mov al, 78
        xor r13d, r13d
        lea r15, [marble_L_str_3]
        jmp marble_LBB107_42
        align 16, 0x90
marble_LBB107_45:
        movzx eax, byte[r13 + r15 + 1]
        inc r13
marble_LBB107_42:
        cmp al, 32
        je marble_LBB107_45
        movzx ecx, al
        test ecx, ecx
        je marble_LBB107_46
        movsx eax, al
        lea ecx, [rax - 48]
        lea edx, [rax + 15]
        test cx, cx
        cmovns edx, ecx
        and edx, -64
        neg edx
        add eax, edx
        add eax, -48
        movsx rax, ax
        lea rax, [rax + 2*rax]
        lea rsi, [r14 + 8*rax]
        add rsi, 592
        mov edx, dword[game+596]
        imul edx, r13d
        add edx, r12d
        mov rdi, r14
        mov ecx, 290
        mov r8d, 2
        call texture_draw
        jmp marble_LBB107_45
marble_LBB107_3:
        mov eax, dword[game+596]
        add eax, eax
        lea eax, [rax + 4*rax]
        mov r15d, 512
        sub r15d, eax
        shr r15d, 1
        mov al, 76
        xor r12d, r12d
        lea r14, [marble_L_str_1]
        jmp marble_LBB107_4
        align 16, 0x90
marble_LBB107_7:
        movzx eax, byte[r12 + r14 + 1]
        inc r12
marble_LBB107_4:
        cmp al, 32
        je marble_LBB107_7
        movzx ecx, al
        test ecx, ecx
        je marble_LBB107_8
        movsx eax, al
        lea ecx, [rax - 48]
        lea edx, [rax + 15]
        test cx, cx
        cmovns edx, ecx
        and edx, -64
        neg edx
        add eax, edx
        add eax, -48
        movsx rax, ax
        lea rax, [rax + 2*rax]
        lea rsi, [rbx + 8*rax]
        add rsi, 592
        mov edx, dword[game+596]
        imul edx, r12d
        add edx, r15d
        mov rdi, rbx
        mov ecx, 240
        mov r8d, 2
        call texture_draw
        jmp marble_LBB107_7
marble_LBB107_8:
        mov eax, dword[game+5204]
        add eax, eax
        lea eax, [rax + 4*rax]
        mov r15d, 512
        sub r15d, eax
        shr r15d, 1
        add r15d, -3
        mov al, 76
        xor r12d, r12d
        jmp marble_LBB107_9
        align 16, 0x90
marble_LBB107_12:
        movzx eax, byte[r12 + r14 + 1]
        inc r12
marble_LBB107_9:
        cmp al, 32
        je marble_LBB107_12
        movzx ecx, al
        test ecx, ecx
        je marble_LBB107_85
        movsx eax, al
        lea ecx, [rax - 48]
        lea edx, [rax + 15]
        test cx, cx
        cmovns edx, ecx
        and edx, -64
        neg edx
        add eax, edx
        add eax, 144
        movzx eax, ax
        lea rax, [rax + 2*rax]
        lea rsi, [rbx + 8*rax]
        add rsi, 592
        mov edx, dword[game+5204]
        imul edx, r12d
        add edx, r15d
        mov rdi, rbx
        mov ecx, 238
        mov r8d, 2
        call texture_draw
        jmp marble_LBB107_12
marble_LBB107_118:
        lea ecx, [rax + 3]
        test eax, eax
        cmovns ecx, eax
        sar ecx, 2
marble_LBB107_119:
        xor r14d, r14d
        test cl, 1
        jne marble_LBB107_120
marble_LBB107_132:
        mov rax, 8655982553212142389
        mov qword[rbp - 56], rax
        mov dword[rbp - 49], 7895160
        lea rax, [rbp - 54]
        align 16, 0x90
marble_LBB107_133:
        cmp byte[rax - 1], 120
        lea rax, [rax + 1]
        jne marble_LBB107_133
        movsxd rcx, dword[game+7120]
        imul rdx, rcx, 1374389535
        mov rsi, rdx
        shr rsi, 63
        sar rdx, 37
        add edx, esi
        movsxd rdx, edx
        imul rsi, rdx, 1717986919
        mov rdi, rsi
        shr rdi, 63
        shr rsi, 34
        add esi, edi
        add esi, esi
        lea esi, [rsi + 4*rsi]
        sub edx, esi
        add dl, 48
        mov byte[rax - 2], dl
        imul rcx, rcx, 1717986919
        mov rdx, rcx
        shr rdx, 63
        sar rcx, 34
        add ecx, edx
        movsxd rcx, ecx
        imul rdx, rcx, 1717986919
        mov rsi, rdx
        shr rsi, 63
        shr rdx, 34
        add edx, esi
        add edx, edx
        lea edx, [rdx + 4*rdx]
        sub ecx, edx
        add cl, 48
        mov byte[rax - 1], cl
        movsxd rcx, dword[game+7120]
        imul rdx, rcx, 1717986919
        mov rsi, rdx
        shr rsi, 63
        shr rdx, 34
        add edx, esi
        add edx, edx
        lea edx, [rdx + 4*rdx]
        sub ecx, edx
        add cl, 48
        mov byte[rax], cl
        mov al, 53
        xor ebx, ebx
        jmp marble_LBB107_135
        align 16, 0x90
marble_LBB107_143:
        movzx eax, byte[rbp + rbx - 55]
        inc rbx
marble_LBB107_135:
        cmp al, 32
        je marble_LBB107_143
        movzx ecx, al
        test ecx, ecx
        je marble_LBB107_137
        movsx eax, al
        lea ecx, [rax - 48]
        lea edx, [rax + 15]
        test cx, cx
        cmovns edx, ecx
        and edx, -64
        neg edx
        add eax, edx
        add eax, -48
        movsx rax, ax
        lea rax, [rax + 2*rax]
        lea rsi, [r15 + 8*rax]
        add rsi, 592
        mov edx, dword[game+596]
        imul edx, ebx
        add edx, 59
        mov rdi, r15
        mov ecx, 66
        mov r8d, 2
        call texture_draw
        jmp marble_LBB107_143
marble_LBB107_137:
        mov al, 53
        xor ebx, ebx
        jmp marble_LBB107_138
        align 16, 0x90
marble_LBB107_141:
        movzx eax, byte[rbp + rbx - 55]
        inc rbx
marble_LBB107_138:
        cmp al, 32
        je marble_LBB107_141
        movzx ecx, al
        test ecx, ecx
        je marble_LBB107_144
        movsx eax, al
        lea ecx, [rax - 48]
        lea edx, [rax + 15]
        test cx, cx
        cmovns edx, ecx
        and edx, -64
        neg edx
        add eax, edx
        add eax, 144
        movzx eax, ax
        lea rax, [rax + 2*rax]
        lea rsi, [r15 + 8*rax]
        add rsi, 592
        mov edx, dword[game+5204]
        imul edx, ebx
        add edx, 56
        mov rdi, r15
        mov ecx, 64
        mov r8d, 2
        call texture_draw
        jmp marble_LBB107_141
marble_LBB107_144:
        mov rsi, qword[game+16]
        lea rbx, [pixels]
        mov rdi, rbx
        mov edx, 1048576
        call memcpy
        mov edi, 1
        mov edx, 192
        mov ecx, 224
        mov r8d, 512
        mov r9d, 512
        mov rsi, rbx
        call marble_call
        test r14b, r14b
        jne marble_LBB107_145
        jmp marble_LBB107_146
marble_LBB107_120:
        mov rcx, 3467807147718166868
        mov qword[rbp - 56], rcx
        mov dword[rbp - 48], 7895098
        movsxd rdx, eax
        imul rcx, rdx, 1374389535
        mov rax, rcx
        shr rax, 63
        sar rcx, 35
        add ecx, eax
        lea rax, [rbp - 55]
        align 16, 0x90
marble_LBB107_121:
        cmp byte[rax], 120
        lea rax, [rax + 1]
        jne marble_LBB107_121
        imul rdx, rdx, 274877907
        mov rsi, rdx
        shr rsi, 63
        sar rdx, 36
        add edx, esi
        movsxd rdx, edx
        imul rsi, rdx, 1717986919
        mov rdi, rsi
        shr rdi, 63
        shr rsi, 34
        add esi, edi
        add esi, esi
        lea esi, [rsi + 4*rsi]
        sub edx, esi
        add dl, 48
        mov byte[rax - 1], dl
        movsxd rcx, ecx
        imul rdx, rcx, 1717986919
        mov rsi, rdx
        shr rsi, 63
        shr rdx, 34
        add edx, esi
        add edx, edx
        lea edx, [rdx + 4*rdx]
        sub ecx, edx
        add cl, 48
        mov byte[rax], cl
        mov al, 84
        xor ebx, ebx
        jmp marble_LBB107_123
        align 16, 0x90
marble_LBB107_131:
        movzx eax, byte[rbp + rbx - 55]
        inc rbx
marble_LBB107_123:
        cmp al, 32
        je marble_LBB107_131
        movzx ecx, al
        test ecx, ecx
        je marble_LBB107_125
        movsx eax, al
        lea ecx, [rax - 48]
        lea edx, [rax + 15]
        test cx, cx
        cmovns edx, ecx
        and edx, -64
        neg edx
        add eax, edx
        add eax, -48
        movsx rax, ax
        lea rax, [rax + 2*rax]
        lea rsi, [r15 + 8*rax]
        add rsi, 592
        mov edx, dword[game+596]
        imul edx, ebx
        add edx, 59
        mov rdi, r15
        mov ecx, 34
        mov r8d, 2
        call texture_draw
        jmp marble_LBB107_131
marble_LBB107_125:
        mov al, 84
        xor ebx, ebx
        jmp marble_LBB107_126
        align 16, 0x90
marble_LBB107_129:
        movzx eax, byte[rbp + rbx - 55]
        inc rbx
marble_LBB107_126:
        cmp al, 32
        je marble_LBB107_129
        movzx ecx, al
        test ecx, ecx
        je marble_LBB107_132
        movsx eax, al
        lea ecx, [rax - 48]
        lea edx, [rax + 15]
        test cx, cx
        cmovns edx, ecx
        and edx, -64
        neg edx
        add eax, edx
        add eax, 144
        movzx eax, ax
        lea rax, [rax + 2*rax]
        lea rsi, [r15 + 8*rax]
        add rsi, 592
        mov edx, dword[game+5204]
        imul edx, ebx
        add edx, 56
        mov rdi, r15
        mov ecx, 32
        mov r8d, 2
        call texture_draw
        jmp marble_LBB107_129
marble_LBB107_67:
        mov ecx, dword[game+7024]
        test ecx, ecx
        je marble_LBB107_84
        mov rax, 2322243677650634066
        mov qword[rbp - 56], rax
        mov dword[rbp - 48], 7895160
        lea rax, [rbp - 54]
        align 16, 0x90
marble_LBB107_69:
        cmp byte[rax - 1], 120
        lea rax, [rax + 1]
        jne marble_LBB107_69
        movsxd rcx, ecx
        imul rdx, rcx, 1374389535
        mov rsi, rdx
        shr rsi, 63
        sar rdx, 37
        add edx, esi
        movsxd rdx, edx
        imul rsi, rdx, 1717986919
        mov rdi, rsi
        shr rdi, 63
        shr rsi, 34
        add esi, edi
        add esi, esi
        lea esi, [rsi + 4*rsi]
        sub edx, esi
        add dl, 48
        mov byte[rax - 2], dl
        imul rcx, rcx, 1717986919
        mov rdx, rcx
        shr rdx, 63
        sar rcx, 34
        add ecx, edx
        movsxd rcx, ecx
        imul rdx, rcx, 1717986919
        mov rsi, rdx
        shr rsi, 63
        shr rdx, 34
        add edx, esi
        add edx, edx
        lea edx, [rdx + 4*rdx]
        sub ecx, edx
        add cl, 48
        mov byte[rax - 1], cl
        movsxd rcx, dword[game+7024]
        imul rdx, rcx, 1717986919
        mov rsi, rdx
        shr rsi, 63
        shr rdx, 34
        add edx, esi
        add edx, edx
        lea edx, [rdx + 4*rdx]
        sub ecx, edx
        add cl, 48
        mov byte[rax], cl
        mov eax, dword[game+596]
        mov r15d, 512
        lea rcx, [rbp - 55]
        align 16, 0x90
marble_LBB107_71:
        sub r15d, eax
        cmp byte[rcx], 0
        lea rcx, [rcx + 1]
        jne marble_LBB107_71
        shr r15d, 1
        mov al, 82
        xor r12d, r12d
        jmp marble_LBB107_73
        align 16, 0x90
marble_LBB107_76:
        movzx eax, byte[rbp + r12 - 55]
        inc r12
marble_LBB107_73:
        cmp al, 32
        je marble_LBB107_76
        movzx ecx, al
        test ecx, ecx
        je marble_LBB107_77
        movsx eax, al
        lea ecx, [rax - 48]
        lea edx, [rax + 15]
        test cx, cx
        cmovns edx, ecx
        and edx, -64
        neg edx
        add eax, edx
        add eax, -48
        movsx rax, ax
        lea rax, [rax + 2*rax]
        lea rsi, [r14 + 8*rax]
        add rsi, 592
        mov edx, dword[game+596]
        imul edx, r12d
        add edx, r15d
        mov rdi, r14
        mov ecx, 230
        mov r8d, 2
        call texture_draw
        jmp marble_LBB107_76
marble_LBB107_51:
        mov rax, 2322243677650634066
        mov qword[rbp - 56], rax
        mov dword[rbp - 48], 7895160
        lea rax, [rbp - 54]
        align 16, 0x90
marble_LBB107_52:
        cmp byte[rax - 1], 120
        lea rax, [rax + 1]
        jne marble_LBB107_52
        movsxd rcx, ecx
        imul rdx, rcx, 1374389535
        mov rsi, rdx
        shr rsi, 63
        sar rdx, 37
        add edx, esi
        movsxd rdx, edx
        imul rsi, rdx, 1717986919
        mov rdi, rsi
        shr rdi, 63
        shr rsi, 34
        add esi, edi
        add esi, esi
        lea esi, [rsi + 4*rsi]
        sub edx, esi
        add dl, 48
        mov byte[rax - 2], dl
        imul rcx, rcx, 1717986919
        mov rdx, rcx
        shr rdx, 63
        sar rcx, 34
        add ecx, edx
        movsxd rcx, ecx
        imul rdx, rcx, 1717986919
        mov rsi, rdx
        shr rsi, 63
        shr rdx, 34
        add edx, esi
        add edx, edx
        lea edx, [rdx + 4*rdx]
        sub ecx, edx
        add cl, 48
        mov byte[rax - 1], cl
        movsxd rcx, dword[game+7024]
        imul rdx, rcx, 1717986919
        mov rsi, rdx
        shr rsi, 63
        shr rdx, 34
        add edx, esi
        add edx, edx
        lea edx, [rdx + 4*rdx]
        sub ecx, edx
        add cl, 48
        mov byte[rax], cl
        mov eax, dword[game+596]
        mov r15d, 512
        lea rcx, [rbp - 55]
        align 16, 0x90
marble_LBB107_54:
        sub r15d, eax
        cmp byte[rcx], 0
        lea rcx, [rcx + 1]
        jne marble_LBB107_54
        shr r15d, 1
        mov al, 82
        xor r12d, r12d
        jmp marble_LBB107_56
        align 16, 0x90
marble_LBB107_59:
        movzx eax, byte[rbp + r12 - 55]
        inc r12
marble_LBB107_56:
        cmp al, 32
        je marble_LBB107_59
        movzx ecx, al
        test ecx, ecx
        je marble_LBB107_60
        movsx eax, al
        lea ecx, [rax - 48]
        lea edx, [rax + 15]
        test cx, cx
        cmovns edx, ecx
        and edx, -64
        neg edx
        add eax, edx
        add eax, -48
        movsx rax, ax
        lea rax, [rax + 2*rax]
        lea rsi, [r14 + 8*rax]
        add rsi, 592
        mov edx, dword[game+596]
        imul edx, r12d
        add edx, r15d
        mov rdi, r14
        mov ecx, 290
        mov r8d, 2
        call texture_draw
        jmp marble_LBB107_59
marble_LBB107_46:
        mov eax, dword[game+5204]
        add eax, eax
        lea eax, [rax + 4*rax]
        mov r12d, 512
        sub r12d, eax
        shr r12d, 1
        add r12d, -3
        mov al, 78
        xor r13d, r13d
        jmp marble_LBB107_47
        align 16, 0x90
marble_LBB107_50:
        movzx eax, byte[r13 + r15 + 1]
        inc r13
marble_LBB107_47:
        cmp al, 32
        je marble_LBB107_50
        movzx ecx, al
        test ecx, ecx
        je marble_LBB107_84
        movsx eax, al
        lea ecx, [rax - 48]
        lea edx, [rax + 15]
        test cx, cx
        cmovns edx, ecx
        and edx, -64
        neg edx
        add eax, edx
        add eax, 144
        movzx eax, ax
        lea rax, [rax + 2*rax]
        lea rsi, [r14 + 8*rax]
        add rsi, 592
        mov edx, dword[game+5204]
        imul edx, r13d
        add edx, r12d
        mov rdi, r14
        mov ecx, 288
        mov r8d, 2
        call texture_draw
        jmp marble_LBB107_50
marble_LBB107_60:
        mov eax, dword[game+5204]
        mov r15d, 512
        lea rcx, [rbp - 55]
        align 16, 0x90
marble_LBB107_61:
        sub r15d, eax
        cmp byte[rcx], 0
        lea rcx, [rcx + 1]
        jne marble_LBB107_61
        shr r15d, 1
        add r15d, -3
        mov al, 82
        xor r12d, r12d
        jmp marble_LBB107_63
        align 16, 0x90
marble_LBB107_66:
        movzx eax, byte[rbp + r12 - 55]
        inc r12
marble_LBB107_63:
        cmp al, 32
        je marble_LBB107_66
        movzx ecx, al
        test ecx, ecx
        je marble_LBB107_84
        movsx eax, al
        lea ecx, [rax - 48]
        lea edx, [rax + 15]
        test cx, cx
        cmovns edx, ecx
        and edx, -64
        neg edx
        add eax, edx
        add eax, 144
        movzx eax, ax
        lea rax, [rax + 2*rax]
        lea rsi, [r14 + 8*rax]
        add rsi, 592
        mov edx, dword[game+5204]
        imul edx, r12d
        add edx, r15d
        mov rdi, r14
        mov ecx, 288
        mov r8d, 2
        call texture_draw
        jmp marble_LBB107_66
marble_LBB107_77:
        mov eax, dword[game+5204]
        mov r15d, 512
        lea rcx, [rbp - 55]
        align 16, 0x90
marble_LBB107_78:
        sub r15d, eax
        cmp byte[rcx], 0
        lea rcx, [rcx + 1]
        jne marble_LBB107_78
        shr r15d, 1
        add r15d, -3
        mov al, 82
        xor r12d, r12d
        jmp marble_LBB107_80
        align 16, 0x90
marble_LBB107_83:
        movzx eax, byte[rbp + r12 - 55]
        inc r12
marble_LBB107_80:
        cmp al, 32
        je marble_LBB107_83
        movzx ecx, al
        test ecx, ecx
        je marble_LBB107_84
        movsx eax, al
        lea ecx, [rax - 48]
        lea edx, [rax + 15]
        test cx, cx
        cmovns edx, ecx
        and edx, -64
        neg edx
        add eax, edx
        add eax, 144
        movzx eax, ax
        lea rax, [rax + 2*rax]
        lea rsi, [r14 + 8*rax]
        add rsi, 592
        mov edx, dword[game+5204]
        imul edx, r12d
        add edx, r15d
        mov rdi, r14
        mov ecx, 228
        mov r8d, 2
        call texture_draw
        jmp marble_LBB107_83
marble_LBB107_84:
        cmp dword[game+7012], 0
        je marble_LBB107_90
marble_LBB107_85:
        xor r14d, r14d
        lea r15, [marble_L_str_6]
        jmp marble_LBB107_86
        align 16, 0x90
marble_LBB107_89:
        inc r14
marble_LBB107_86:
        movzx eax, byte[r14 + r15]
        cmp eax, 32
        je marble_LBB107_89
        test eax, eax
        je marble_LBB107_100
        movsx eax, al
        cwde
        lea ecx, [rax - 48]
        lea edx, [rax + 15]
        test cx, cx
        cmovns edx, ecx
        and edx, -64
        neg edx
        add eax, edx
        add eax, 80
        movzx eax, ax
        lea rax, [rax + 2*rax]
        lea rsi, [rbx + 8*rax]
        add rsi, 592
        mov edx, dword[game+3668]
        imul edx, r14d
        add edx, 2
        mov rdi, rbx
        mov ecx, 502
        mov r8d, 2
        call texture_draw
        jmp marble_LBB107_89
marble_LBB107_100:
        mov rsi, qword[game+16]
        lea rbx, [pixels]
        mov rdi, rbx
        mov edx, 1048576
        call memcpy
        mov edi, 1
        mov edx, 192
        mov ecx, 224
        mov r8d, 512
        mov r9d, 512
        mov rsi, rbx
        call marble_call
marble_LBB107_145:
        mov dword[game+7116], 0
marble_LBB107_146:
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
marble_LBB107_90:
        imul r12d, dword[game+596], -14
        add r12d, 512
        shr r12d, 1
        mov al, 67
        xor r13d, r13d
        lea r15, [marble_L_str_5]
        jmp marble_LBB107_91
        align 16, 0x90
marble_LBB107_94:
        movzx eax, byte[r13 + r15 + 1]
        inc r13
marble_LBB107_91:
        cmp al, 32
        je marble_LBB107_94
        movzx ecx, al
        test ecx, ecx
        je marble_LBB107_95
        movsx eax, al
        lea ecx, [rax - 48]
        lea edx, [rax + 15]
        test cx, cx
        cmovns edx, ecx
        and edx, -64
        neg edx
        add eax, edx
        add eax, -48
        movsx rax, ax
        lea rax, [rax + 2*rax]
        lea rsi, [r14 + 8*rax]
        add rsi, 592
        mov edx, dword[game+596]
        imul edx, r13d
        add edx, r12d
        mov rdi, r14
        mov ecx, 400
        mov r8d, 2
        call texture_draw
        jmp marble_LBB107_94
marble_LBB107_95:
        imul r12d, dword[game+5204], -14
        add r12d, 512
        shr r12d, 1
        add r12d, -3
        mov al, 67
        xor r13d, r13d
        jmp marble_LBB107_96
        align 16, 0x90
marble_LBB107_99:
        movzx eax, byte[r13 + r15 + 1]
        inc r13
marble_LBB107_96:
        cmp al, 32
        je marble_LBB107_99
        movzx ecx, al
        test ecx, ecx
        je marble_LBB107_85
        movsx eax, al
        lea ecx, [rax - 48]
        lea edx, [rax + 15]
        test cx, cx
        cmovns edx, ecx
        and edx, -64
        neg edx
        add eax, edx
        add eax, 144
        movzx eax, ax
        lea rax, [rax + 2*rax]
        lea rsi, [r14 + 8*rax]
        add rsi, 592
        mov edx, dword[game+5204]
        imul edx, r13d
        add edx, r12d
        mov rdi, r14
        mov ecx, 398
        mov r8d, 2
        call texture_draw
        jmp marble_LBB107_99
        align 16, 0x90
rskos_draw_area:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rsi, r9
        lea rbx, [pixels]
        mov rdi, rbx
        mov edx, 1048576
        call memcpy
        mov edi, 1
        mov edx, 192
        mov ecx, 224
        mov r8d, 512
        mov r9d, 512
        mov rsi, rbx
        add rsp, 8
        pop rbx
        pop rbp
        jmp marble_call
        align 4
marble_LCPI109_0:
        dd 0x41000000
marble_LCPI109_1:
        dd 0x3f000000
marble_LCPI109_2:
        dd 0x44898000
marble_LCPI109_3:
        dd 0x3f800000
marble_LCPI109_5:
        dd 0x40c00000
marble_LCPI109_6:
        dd 0x3f19999a
marble_LCPI109_7:
        dd 0x3ecccccd
marble_LCPI109_8:
        dd 0x437f0000
marble_LCPI109_9:
        dd 0x41a80000
marble_LCPI109_10:
        dd 0x447a0000
marble_LCPI109_11:
        dd 0x40000000
marble_LCPI109_12:
        dd 0x3dcccccd
marble_LCPI109_13:
        dd 0x3e4ccccd
marble_LCPI109_14:
        dd 0x3f400000
marble_LCPI109_15:
        dd 0x41200000
marble_LCPI109_16:
        dd 0xbf000000
marble_LCPI109_17:
        dd 0xc0000000
        align 8
marble_LCPI109_4:
        dq 0x401bfbfbfbfbfbfc
marble_LCPI109_18:
        dq 0x3fd999999999999a
marble_LCPI109_19:
        dq 0x4024000000000000
marble_LCPI109_20:
        dq 0x3fb999999999999a
marble_LCPI109_21:
        dq 0x3ff0000000000000
marble_LCPI109_22:
        dq 0x4004000000000000
        align 16, 0x90
game_textures_init_stage1:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 40
        mov r14, 2199023255553
        mov qword[game], r14
        mov dword[game+8], 512
        mov edi, 1048576
        call malloc
        mov qword[game+16], rax
        mov rax, 549755813889
        mov qword[game+136], rax
        mov dword[game+144], 128
        mov edi, 65536
        call malloc
        mov qword[game+152], rax
        mov dword[rs_gen_reg+8], 1
        mov rax, 70368744177792
        mov qword[rs_gen_reg], rax
        mov edi, 65536
        call malloc
        mov qword[rs_gen_reg+16], rax
        mov edi, 65536
        call malloc
        mov qword[rs_gen_reg+24], rax
        cmp dword[rs_gen_reg+4], 0
        jle marble_LBB109_3
        xor eax, eax
        xor ecx, ecx
        align 16, 0x90
marble_LBB109_2:
        mov rdx, qword[rs_gen_reg+24]
        cdqe
        mov byte[rdx + rax], 0
        mov rdx, qword[rs_gen_reg+24]
        mov byte[rdx + rax + 1], 0
        mov rdx, qword[rs_gen_reg+24]
        mov byte[rdx + rax + 2], 0
        mov rdx, qword[rs_gen_reg+24]
        mov byte[rdx + rax + 3], 0
        inc rcx
        movsxd rdx, dword[rs_gen_reg+4]
        add eax, 4
        cmp rcx, rdx
        jl marble_LBB109_2
marble_LBB109_3:
        xor ebx, ebx
        movss xmm0, dword[marble_LCPI109_0]
        movss xmm1, dword[marble_LCPI109_1]
        movss xmm2, dword[marble_LCPI109_2]
        xor edi, edi
        mov esi, 5
        call rs_gen_func_perlin
        mov rax, qword[rs_gen_reg+16]
        movsxd rcx, dword[rs_gen_reg]
        test rcx, rcx
        jle marble_LBB109_19
        movss xmm0, dword[rax]
        lea rdx, [rcx - 1]
        mov esi, ecx
        and esi, 2147483646
        mov edi, 1
        movaps xmm1, xmm0
        jmp marble_LBB109_5
        align 16, 0x90
marble_LBB109_11:
        inc ebx
        add edi, ecx
        cmp ebx, ecx
        je marble_LBB109_12
marble_LBB109_5:
        test rdx, rdx
        je marble_LBB109_6
        mov r9d, edi
        xor r8d, r8d
        align 16, 0x90
marble_LBB109_8:
        lea r10d, [r9 - 1]
        movsxd r10, r10d
        movss xmm2, dword[rax + 4*r10]
        maxss xmm1, xmm2
        minss xmm0, xmm2
        movsxd r9, r9d
        movss xmm2, dword[rax + 4*r9]
        maxss xmm1, xmm2
        minss xmm0, xmm2
        add r8, 2
        add r9d, 2
        cmp rsi, r8
        jne marble_LBB109_8
        test cl, 1
        je marble_LBB109_11
        jmp marble_LBB109_10
        align 16, 0x90
marble_LBB109_6:
        xor r8d, r8d
        test cl, 1
        je marble_LBB109_11
marble_LBB109_10:
        mov r9d, ebx
        imul r9d, ecx
        add r9d, r8d
        movsxd r8, r9d
        movss xmm2, dword[rax + 4*r8]
        maxss xmm1, xmm2
        minss xmm0, xmm2
        jmp marble_LBB109_11
marble_LBB109_12:
        subss xmm1, xmm0
        movss xmm2, dword[marble_LCPI109_3]
        divss xmm2, xmm1
        mov esi, ecx
        and esi, 2147483646
        xor edi, edi
        mov r8d, 1
        xorps xmm1, xmm1
        jmp marble_LBB109_13
        align 16, 0x90
marble_LBB109_18:
        inc edi
        add r8d, ecx
        cmp edi, ecx
        je marble_LBB109_19
marble_LBB109_13:
        mov r9d, 0
        test rdx, rdx
        je marble_LBB109_16
        mov r10d, r8d
        xor r9d, r9d
        align 16, 0x90
marble_LBB109_15:
        lea r11d, [r10 - 1]
        movsxd r11, r11d
        movss xmm3, dword[rax + 4*r11]
        subss xmm3, xmm0
        mulss xmm3, xmm2
        addss xmm3, xmm1
        movss dword[rax + 4*r11], xmm3
        movsxd r10, r10d
        movss xmm3, dword[rax + 4*r10]
        subss xmm3, xmm0
        mulss xmm3, xmm2
        addss xmm3, xmm1
        movss dword[rax + 4*r10], xmm3
        add r9, 2
        add r10d, 2
        cmp rsi, r9
        jne marble_LBB109_15
marble_LBB109_16:
        test cl, 1
        je marble_LBB109_18
        mov r10d, edi
        imul r10d, ecx
        add r10d, r9d
        movsxd r9, r10d
        movss xmm3, dword[rax + 4*r9]
        subss xmm3, xmm0
        mulss xmm3, xmm2
        addss xmm3, xmm1
        movss dword[rax + 4*r9], xmm3
        jmp marble_LBB109_18
marble_LBB109_19:
        mov r12, 8589934592
        movsxd rcx, dword[rs_gen_reg+4]
        test rcx, rcx
        jle marble_LBB109_36
        mov rdx, rcx
        dec rdx
        je marble_LBB109_21
        mov edi, ecx
        and edi, 2147483646
        xor esi, esi
        movsd xmm0, qword[marble_LCPI109_4]
        movss xmm1, dword[marble_LCPI109_5]
        align 16, 0x90
marble_LBB109_23:
        mov r8, rsi
        sar r8, 30
        movss xmm2, dword[rax + r8]
        cvtss2sd xmm2, xmm2
        mulsd xmm2, xmm0
        cvtsd2ss xmm2, xmm2
        movss xmm3, dword[rax + r8 + 4]
        cvttps2dq xmm2, xmm2
        cvtdq2ps xmm2, xmm2
        divss xmm2, xmm1
        movss dword[rax + r8], xmm2
        xorps xmm2, xmm2
        cvtss2sd xmm2, xmm3
        mulsd xmm2, xmm0
        cvtsd2ss xmm2, xmm2
        cvttps2dq xmm2, xmm2
        cvtdq2ps xmm2, xmm2
        divss xmm2, xmm1
        movss dword[rax + r8 + 4], xmm2
        add rsi, r12
        add rdi, -2
        jne marble_LBB109_23
        sar rsi, 30
        test cl, 1
        je marble_LBB109_27
marble_LBB109_26:
        movss xmm0, dword[rax + rsi]
        cvtss2sd xmm0, xmm0
        mulsd xmm0, qword[marble_LCPI109_4]
        cvtsd2ss xmm0, xmm0
        cvttps2dq xmm0, xmm0
        cvtdq2ps xmm0, xmm0
        divss xmm0, dword[marble_LCPI109_5]
        movss dword[rax + rsi], xmm0
marble_LBB109_27:
        test rdx, rdx
        je marble_LBB109_28
        mov esi, ecx
        and esi, 2147483646
        xor edx, edx
        movss xmm0, dword[marble_LCPI109_6]
        movss xmm1, dword[marble_LCPI109_7]
        align 16, 0x90
marble_LBB109_30:
        mov rdi, rdx
        sar rdi, 30
        movss xmm2, dword[rax + rdi]
        mulss xmm2, xmm0
        addss xmm2, xmm1
        movss dword[rax + rdi], xmm2
        movss xmm2, dword[rax + rdi + 4]
        mulss xmm2, xmm0
        addss xmm2, xmm1
        movss dword[rax + rdi + 4], xmm2
        add rdx, r12
        add rsi, -2
        jne marble_LBB109_30
        sar rdx, 30
        test cl, 1
        je marble_LBB109_34
marble_LBB109_33:
        movss xmm0, dword[rax + rdx]
        mulss xmm0, dword[marble_LCPI109_6]
        addss xmm0, dword[marble_LCPI109_7]
        movss dword[rax + rdx], xmm0
marble_LBB109_34:
        xor eax, eax
        movss xmm0, dword[marble_LCPI109_8]
        xor ecx, ecx
        align 16, 0x90
marble_LBB109_35:
        mov rdx, qword[rs_gen_reg+16]
        movss xmm1, dword[rdx + rax]
        mulss xmm1, xmm0
        mov rsi, qword[rs_gen_reg+24]
        movsxd rdx, eax
        movzx edi, byte[rsi + rdx]
        xorps xmm2, xmm2
        cvtsi2ss xmm2, edi
        addss xmm2, xmm1
        cvttss2si edi, xmm2
        mov byte[rsi + rdx], dil
        mov rsi, qword[rs_gen_reg+16]
        movss xmm1, dword[rsi + rax]
        mulss xmm1, xmm0
        mov rsi, qword[rs_gen_reg+24]
        movzx edi, byte[rsi + rdx + 1]
        xorps xmm2, xmm2
        cvtsi2ss xmm2, edi
        addss xmm2, xmm1
        cvttss2si edi, xmm2
        mov byte[rsi + rdx + 1], dil
        mov rsi, qword[rs_gen_reg+16]
        movss xmm1, dword[rsi + rax]
        mulss xmm1, xmm0
        mov rsi, qword[rs_gen_reg+24]
        movzx edi, byte[rsi + rdx + 2]
        xorps xmm2, xmm2
        cvtsi2ss xmm2, edi
        addss xmm2, xmm1
        cvttss2si edi, xmm2
        mov byte[rsi + rdx + 2], dil
        mov rsi, qword[rs_gen_reg+24]
        dec byte[rsi + rdx + 3]
        inc rcx
        movsxd rdx, dword[rs_gen_reg+4]
        add rax, 4
        cmp rcx, rdx
        jl marble_LBB109_35
marble_LBB109_36:
        mov rdi, qword[game+152]
        mov rsi, qword[rs_gen_reg+24]
        mov edx, 65536
        call memcpy
        mov rax, qword[rs_gen_reg+16]
        test rax, rax
        je marble_LBB109_38
        mov dword[rax - 4], 0
marble_LBB109_38:
        mov rax, qword[rs_gen_reg+24]
        test rax, rax
        je marble_LBB109_40
        mov dword[rax - 4], 0
marble_LBB109_40:
        mov rax, 274877906945
        mov qword[rbp - 72], rax
        mov dword[rbp - 64], 64
        mov edi, 16384
        call malloc
        mov r15, rax
        mov qword[rbp - 56], rax
        mov dword[rs_gen_reg+8], 1
        mov rax, 17592186044480
        mov qword[rs_gen_reg], rax
        mov edi, 16384
        call malloc
        mov qword[rs_gen_reg+16], rax
        mov edi, 16384
        call malloc
        mov qword[rs_gen_reg+24], rax
        cmp dword[rs_gen_reg+4], 0
        jle marble_LBB109_43
        xor eax, eax
        xor ecx, ecx
        align 16, 0x90
marble_LBB109_42:
        mov rdx, qword[rs_gen_reg+24]
        cdqe
        mov byte[rdx + rax], 0
        mov rdx, qword[rs_gen_reg+24]
        mov byte[rdx + rax + 1], 0
        mov rdx, qword[rs_gen_reg+24]
        mov byte[rdx + rax + 2], 0
        mov rdx, qword[rs_gen_reg+24]
        mov byte[rdx + rax + 3], 0
        inc rcx
        movsxd rdx, dword[rs_gen_reg+4]
        add eax, 4
        cmp rcx, rdx
        jl marble_LBB109_42
marble_LBB109_43:
        xor ebx, ebx
        movss xmm0, dword[marble_LCPI109_9]
        movss xmm1, dword[marble_LCPI109_1]
        movss xmm2, dword[marble_LCPI109_10]
        xor edi, edi
        mov esi, 6
        call rs_gen_func_perlin
        movss xmm3, dword[marble_LCPI109_1]
        movsxd rax, dword[rs_gen_reg]
        test rax, rax
        jle marble_LBB109_59
        mov rcx, qword[rs_gen_reg+16]
        movss xmm0, dword[rcx]
        lea rdx, [rax - 1]
        mov esi, eax
        and esi, 2147483646
        mov edi, 1
        movaps xmm1, xmm0
        jmp marble_LBB109_45
        align 16, 0x90
marble_LBB109_51:
        inc ebx
        add edi, eax
        cmp ebx, eax
        je marble_LBB109_52
marble_LBB109_45:
        test rdx, rdx
        je marble_LBB109_46
        mov r9d, edi
        xor r8d, r8d
        align 16, 0x90
marble_LBB109_48:
        lea r10d, [r9 - 1]
        movsxd r10, r10d
        movss xmm2, dword[rcx + 4*r10]
        maxss xmm1, xmm2
        minss xmm0, xmm2
        movsxd r9, r9d
        movss xmm2, dword[rcx + 4*r9]
        maxss xmm1, xmm2
        minss xmm0, xmm2
        add r8, 2
        add r9d, 2
        cmp rsi, r8
        jne marble_LBB109_48
        test al, 1
        je marble_LBB109_51
        jmp marble_LBB109_50
        align 16, 0x90
marble_LBB109_46:
        xor r8d, r8d
        test al, 1
        je marble_LBB109_51
marble_LBB109_50:
        mov r9d, ebx
        imul r9d, eax
        add r9d, r8d
        movsxd r8, r9d
        movss xmm2, dword[rcx + 4*r8]
        maxss xmm1, xmm2
        minss xmm0, xmm2
        jmp marble_LBB109_51
marble_LBB109_52:
        subss xmm1, xmm0
        divss xmm3, xmm1
        mov esi, eax
        and esi, 2147483646
        xor edi, edi
        mov r8d, 1
        xorps xmm1, xmm1
        jmp marble_LBB109_53
        align 16, 0x90
marble_LBB109_58:
        inc edi
        add r8d, eax
        cmp edi, eax
        je marble_LBB109_59
marble_LBB109_53:
        mov r9d, 0
        test rdx, rdx
        je marble_LBB109_56
        mov r10d, r8d
        xor r9d, r9d
        align 16, 0x90
marble_LBB109_55:
        lea r11d, [r10 - 1]
        movsxd r11, r11d
        movss xmm2, dword[rcx + 4*r11]
        subss xmm2, xmm0
        mulss xmm2, xmm3
        addss xmm2, xmm1
        movss dword[rcx + 4*r11], xmm2
        movsxd r10, r10d
        movss xmm2, dword[rcx + 4*r10]
        subss xmm2, xmm0
        mulss xmm2, xmm3
        addss xmm2, xmm1
        movss dword[rcx + 4*r10], xmm2
        add r9, 2
        add r10d, 2
        cmp rsi, r9
        jne marble_LBB109_55
marble_LBB109_56:
        test al, 1
        je marble_LBB109_58
        mov r10d, edi
        imul r10d, eax
        add r10d, r9d
        movsxd r9, r10d
        movss xmm2, dword[rcx + 4*r9]
        subss xmm2, xmm0
        mulss xmm2, xmm3
        addss xmm2, xmm1
        movss dword[rcx + 4*r9], xmm2
        jmp marble_LBB109_58
marble_LBB109_59:
        cmp dword[rs_gen_reg+4], 0
        jle marble_LBB109_62
        xor eax, eax
        movss xmm0, dword[marble_LCPI109_8]
        xor ecx, ecx
        align 16, 0x90
marble_LBB109_61:
        mov rdx, qword[rs_gen_reg+16]
        movss xmm1, dword[rdx + rax]
        mulss xmm1, xmm0
        mov rsi, qword[rs_gen_reg+24]
        movsxd rdx, eax
        movzx edi, byte[rsi + rdx]
        xorps xmm2, xmm2
        cvtsi2ss xmm2, edi
        addss xmm2, xmm1
        cvttss2si edi, xmm2
        mov byte[rsi + rdx], dil
        mov rsi, qword[rs_gen_reg+16]
        movss xmm1, dword[rsi + rax]
        mulss xmm1, xmm0
        mov rsi, qword[rs_gen_reg+24]
        movzx edi, byte[rsi + rdx + 1]
        xorps xmm2, xmm2
        cvtsi2ss xmm2, edi
        addss xmm2, xmm1
        cvttss2si edi, xmm2
        mov byte[rsi + rdx + 1], dil
        mov rsi, qword[rs_gen_reg+16]
        movss xmm1, dword[rsi + rax]
        mulss xmm1, xmm0
        mov rsi, qword[rs_gen_reg+24]
        movzx edi, byte[rsi + rdx + 2]
        xorps xmm2, xmm2
        cvtsi2ss xmm2, edi
        addss xmm2, xmm1
        cvttss2si edi, xmm2
        mov byte[rsi + rdx + 2], dil
        mov rsi, qword[rs_gen_reg+24]
        dec byte[rsi + rdx + 3]
        inc rcx
        movsxd rdx, dword[rs_gen_reg+4]
        add rax, 4
        cmp rcx, rdx
        jl marble_LBB109_61
marble_LBB109_62:
        mov rsi, qword[rs_gen_reg+24]
        mov rdi, r15
        mov edx, 16384
        call memcpy
        mov rax, qword[rs_gen_reg+16]
        test rax, rax
        je marble_LBB109_64
        mov dword[rax - 4], 0
marble_LBB109_64:
        mov rax, qword[rs_gen_reg+24]
        test rax, rax
        je marble_LBB109_66
        mov dword[rax - 4], 0
marble_LBB109_66:
        mov qword[rbp - 48], r15
        mov qword[game+112], r14
        mov dword[game+120], 128
        mov edi, 262144
        call malloc
        mov qword[game+128], rax
        mov ecx, dword[game+120]
        imul ecx, dword[game+116]
        test ecx, ecx
        jle marble_LBB109_69
        xor ecx, ecx
        xor edx, edx
        align 16, 0x90
marble_LBB109_68:
        movsxd rcx, ecx
        mov dword[rax + rcx], 0
        mov esi, dword[game+120]
        imul esi, dword[game+116]
        inc rdx
        movsxd rsi, esi
        add ecx, 4
        cmp rdx, rsi
        jl marble_LBB109_68
marble_LBB109_69:
        xor ebx, ebx
        lea r15, [marble_L_str_7]
        lea r14, [game+112]
        jmp marble_LBB109_70
        align 16, 0x90
marble_LBB109_78:
        inc rbx
marble_LBB109_70:
        movzx eax, byte[rbx + r15]
        cmp eax, 32
        je marble_LBB109_78
        test eax, eax
        je marble_LBB109_72
        movsx eax, al
        cwde
        lea ecx, [rax - 48]
        lea edx, [rax + 15]
        test cx, cx
        cmovns edx, ecx
        and edx, -64
        neg edx
        add eax, edx
        add eax, 16
        movzx eax, ax
        lea rax, [rax + 2*rax]
        lea rcx, [game]
        lea rsi, [rcx + 8*rax]
        add rsi, 592
        mov edx, dword[game+2132]
        imul edx, ebx
        add edx, 64
        mov rdi, r14
        mov ecx, 4
        xor r8d, r8d
        call texture_draw
        jmp marble_LBB109_78
marble_LBB109_72:
        xor r13d, r13d
        lea rbx, [marble_L_str_8]
        lea r14, [game+112]
        jmp marble_LBB109_73
        align 16, 0x90
marble_LBB109_76:
        inc r13
marble_LBB109_73:
        movzx eax, byte[r13 + rbx]
        cmp eax, 32
        je marble_LBB109_76
        test eax, eax
        je marble_LBB109_79
        movsx eax, al
        cwde
        lea ecx, [rax - 48]
        lea edx, [rax + 15]
        test cx, cx
        cmovns edx, ecx
        and edx, -64
        neg edx
        add eax, edx
        add eax, 16
        movzx eax, ax
        lea rax, [rax + 2*rax]
        lea rcx, [game]
        lea rsi, [rcx + 8*rax]
        add rsi, 592
        mov edx, dword[game+2132]
        imul edx, r13d
        add edx, 64
        mov rdi, r14
        mov ecx, 63
        xor r8d, r8d
        call texture_draw
        jmp marble_LBB109_76
marble_LBB109_79:
        lea r14, [game+112]
        lea rsi, [rbp - 72]
        xor r13d, r13d
        mov rdi, r14
        xor edx, edx
        xor ecx, ecx
        mov r8d, 65539
        call texture_draw
        jmp marble_LBB109_80
        align 16, 0x90
marble_LBB109_88:
        inc r13
marble_LBB109_80:
        movzx eax, byte[r13 + r15]
        cmp eax, 32
        je marble_LBB109_88
        test eax, eax
        je marble_LBB109_82
        movsx eax, al
        cwde
        lea ecx, [rax - 48]
        lea edx, [rax + 15]
        test cx, cx
        cmovns edx, ecx
        and edx, -64
        neg edx
        add eax, edx
        add eax, 16
        movzx eax, ax
        lea rax, [rax + 2*rax]
        lea rcx, [game]
        lea rsi, [rcx + 8*rax]
        add rsi, 592
        mov edx, dword[game+2132]
        imul edx, r13d
        add edx, 59
        mov rdi, r14
        xor ecx, ecx
        mov r8d, 2
        call texture_draw
        jmp marble_LBB109_88
marble_LBB109_82:
        xor r15d, r15d
        lea r14, [game+112]
        jmp marble_LBB109_83
        align 16, 0x90
marble_LBB109_86:
        inc r15
marble_LBB109_83:
        movzx eax, byte[r15 + rbx]
        cmp eax, 32
        je marble_LBB109_86
        test eax, eax
        je marble_LBB109_89
        movsx eax, al
        cwde
        lea ecx, [rax - 48]
        lea edx, [rax + 15]
        test cx, cx
        cmovns edx, ecx
        and edx, -64
        neg edx
        add eax, edx
        add eax, 16
        movzx eax, ax
        lea rax, [rax + 2*rax]
        lea rcx, [game]
        lea rsi, [rcx + 8*rax]
        add rsi, 592
        mov edx, dword[game+2132]
        imul edx, r15d
        add edx, 60
        mov rdi, r14
        mov ecx, 60
        mov r8d, 2
        call texture_draw
        jmp marble_LBB109_86
marble_LBB109_89:
        lea rdi, [game+112]
        lea rsi, [game+136]
        xor edx, edx
        xor ecx, ecx
        mov r8d, 65539
        call texture_draw
        mov rax, qword[rbp - 48]
        test rax, rax
        je marble_LBB109_91
        mov dword[rax - 4], 0
marble_LBB109_91:
        mov dword[rbp - 72], 0
        mov rbx, 2199023255553
        mov qword[game+40], rbx
        mov dword[game+48], 512
        mov edi, 1048576
        call malloc
        mov qword[game+56], rax
        mov ecx, dword[game+48]
        imul ecx, dword[game+44]
        test ecx, ecx
        jle marble_LBB109_94
        xor ecx, ecx
        xor edx, edx
        align 16, 0x90
marble_LBB109_93:
        movsxd rcx, ecx
        mov dword[rax + rcx], -3355427
        mov esi, dword[game+48]
        imul esi, dword[game+44]
        inc rdx
        movsxd rsi, esi
        add ecx, 4
        cmp rdx, rsi
        jl marble_LBB109_93
marble_LBB109_94:
        mov qword[game+64], rbx
        mov dword[game+72], 512
        mov edi, 1048576
        call malloc
        mov qword[game+80], rax
        mov ecx, dword[game+72]
        imul ecx, dword[game+68]
        test ecx, ecx
        jle marble_LBB109_97
        xor ecx, ecx
        xor edx, edx
        align 16, 0x90
marble_LBB109_96:
        movsxd rcx, ecx
        mov dword[rax + rcx], -3355427
        mov esi, dword[game+72]
        imul esi, dword[game+68]
        inc rdx
        movsxd rsi, esi
        add ecx, 4
        cmp rdx, rsi
        jl marble_LBB109_96
marble_LBB109_97:
        mov rax, 171798691841
        mov qword[game+328], rax
        mov dword[game+336], 40
        mov edi, 6400
        call malloc
        mov qword[game+344], rax
        mov dword[rs_gen_reg+8], 2
        mov rbx, 6871947673640
        mov qword[rs_gen_reg], rbx
        mov edi, 12800
        call malloc
        mov qword[rs_gen_reg+16], rax
        mov edi, 6400
        call malloc
        mov qword[rs_gen_reg+24], rax
        cmp dword[rs_gen_reg+4], 0
        jle marble_LBB109_100
        xor eax, eax
        xor ecx, ecx
        align 16, 0x90
marble_LBB109_99:
        mov rdx, qword[rs_gen_reg+24]
        cdqe
        mov byte[rdx + rax], 0
        mov rdx, qword[rs_gen_reg+24]
        mov byte[rdx + rax + 1], 0
        mov rdx, qword[rs_gen_reg+24]
        mov byte[rdx + rax + 2], 0
        mov rdx, qword[rs_gen_reg+24]
        mov byte[rdx + rax + 3], 0
        inc rcx
        movsxd rdx, dword[rs_gen_reg+4]
        add eax, 4
        cmp rcx, rdx
        jl marble_LBB109_99
marble_LBB109_100:
        movsxd rax, dword[rs_gen_reg]
        test rax, rax
        jle marble_LBB109_110
        mov rcx, qword[rs_gen_reg+16]
        mov edx, eax
        and edx, 3
        mov esi, eax
        and esi, 2147483644
        mov edi, 3
        xor r8d, r8d
        xor r9d, r9d
        jmp marble_LBB109_102
        align 16, 0x90
marble_LBB109_109:
        inc r9d
        add edi, eax
        add r8d, eax
        cmp r9d, eax
        je marble_LBB109_110
marble_LBB109_102:
        cmp eax, 4
        jae marble_LBB109_104
        xor r10d, r10d
        jmp marble_LBB109_106
        align 16, 0x90
marble_LBB109_104:
        mov r11d, edi
        xor r10d, r10d
        align 16, 0x90
marble_LBB109_105:
        lea r14d, [r11 - 3]
        movsxd r14, r14d
        mov dword[rcx + 4*r14], 0
        lea r14d, [r11 - 2]
        movsxd r14, r14d
        mov dword[rcx + 4*r14], 0
        lea r14d, [r11 - 1]
        movsxd r14, r14d
        mov dword[rcx + 4*r14], 0
        movsxd r11, r11d
        mov dword[rcx + 4*r11], 0
        add r10, 4
        add r11d, 4
        cmp rsi, r10
        jne marble_LBB109_105
marble_LBB109_106:
        test rdx, rdx
        je marble_LBB109_109
        add r10d, r8d
        mov r11, rdx
        align 16, 0x90
marble_LBB109_108:
        movsxd r10, r10d
        mov dword[rcx + 4*r10], 0
        inc r10d
        dec r11
        jne marble_LBB109_108
        jmp marble_LBB109_109
marble_LBB109_110:
        xor r14d, r14d
        movss xmm0, dword[marble_LCPI109_1]
        movss xmm3, dword[marble_LCPI109_3]
        movss xmm4, dword[marble_LCPI109_11]
        xor edi, edi
        movaps xmm1, xmm0
        movaps xmm2, xmm0
        call rs_gen_func_radial
        mov eax, dword[rs_gen_reg]
        mov rcx, qword[rs_gen_reg+16]
        test eax, eax
        jle marble_LBB109_111
        movss xmm0, dword[marble_LCPI109_12]
        xor edx, edx
        movss xmm4, dword[marble_LCPI109_3]
        movss xmm5, dword[marble_LCPI109_1]
        align 16, 0x90
marble_LBB109_113:
        xor esi, esi
        align 16, 0x90
marble_LBB109_114:
        lea edi, [rdx + rsi]
        movsxd rdi, edi
        movss xmm1, dword[rcx + 4*rdi]
        movaps xmm2, xmm5
        minss xmm2, xmm1
        cmpltss xmm1, xmm0
        movaps xmm3, xmm1
        andnps xmm3, xmm2
        andps xmm1, xmm0
        orps xmm1, xmm3
        movss dword[rcx + 4*rdi], xmm1
        inc rsi
        cmp rax, rsi
        jne marble_LBB109_114
        inc r14d
        add rdx, rax
        cmp r14d, eax
        jne marble_LBB109_113
        mov rcx, qword[rs_gen_reg+16]
        movss xmm0, dword[rcx]
        lea rdx, [rax - 1]
        mov esi, eax
        and esi, 2147483646
        xor edi, edi
        mov r8d, 1
        movaps xmm1, xmm0
        jmp marble_LBB109_117
        align 16, 0x90
marble_LBB109_123:
        inc edi
        add r8d, eax
        cmp edi, eax
        je marble_LBB109_124
marble_LBB109_117:
        test rdx, rdx
        je marble_LBB109_118
        mov r10d, r8d
        xor r9d, r9d
        align 16, 0x90
marble_LBB109_120:
        lea r11d, [r10 - 1]
        movsxd r11, r11d
        movss xmm2, dword[rcx + 4*r11]
        maxss xmm1, xmm2
        minss xmm0, xmm2
        movsxd r10, r10d
        movss xmm2, dword[rcx + 4*r10]
        maxss xmm1, xmm2
        minss xmm0, xmm2
        add r9, 2
        add r10d, 2
        cmp rsi, r9
        jne marble_LBB109_120
        test al, 1
        je marble_LBB109_123
        jmp marble_LBB109_122
        align 16, 0x90
marble_LBB109_118:
        xor r9d, r9d
        test al, 1
        je marble_LBB109_123
marble_LBB109_122:
        mov r10d, edi
        imul r10d, eax
        add r10d, r9d
        movsxd r9, r10d
        movss xmm2, dword[rcx + 4*r9]
        maxss xmm1, xmm2
        minss xmm0, xmm2
        jmp marble_LBB109_123
marble_LBB109_124:
        subss xmm1, xmm0
        movaps xmm2, xmm4
        divss xmm2, xmm1
        mov esi, eax
        and esi, 2147483646
        xor edi, edi
        mov r8d, 1
        xorps xmm1, xmm1
        jmp marble_LBB109_125
        align 16, 0x90
marble_LBB109_130:
        inc edi
        add r8d, eax
        cmp edi, eax
        je marble_LBB109_131
marble_LBB109_125:
        mov r9d, 0
        test rdx, rdx
        je marble_LBB109_128
        mov r10d, r8d
        xor r9d, r9d
        align 16, 0x90
marble_LBB109_127:
        lea r11d, [r10 - 1]
        movsxd r11, r11d
        movss xmm3, dword[rcx + 4*r11]
        subss xmm3, xmm0
        mulss xmm3, xmm2
        addss xmm3, xmm1
        movss dword[rcx + 4*r11], xmm3
        movsxd r10, r10d
        movss xmm3, dword[rcx + 4*r10]
        subss xmm3, xmm0
        mulss xmm3, xmm2
        addss xmm3, xmm1
        movss dword[rcx + 4*r10], xmm3
        add r9, 2
        add r10d, 2
        cmp rsi, r9
        jne marble_LBB109_127
marble_LBB109_128:
        test al, 1
        je marble_LBB109_130
        mov r10d, edi
        imul r10d, eax
        add r10d, r9d
        movsxd r9, r10d
        movss xmm3, dword[rcx + 4*r9]
        subss xmm3, xmm0
        mulss xmm3, xmm2
        addss xmm3, xmm1
        movss dword[rcx + 4*r9], xmm3
        jmp marble_LBB109_130
marble_LBB109_111:
        movss xmm4, dword[marble_LCPI109_3]
marble_LBB109_131:
        movsxd rdx, dword[rs_gen_reg+4]
        test rdx, rdx
        jle marble_LBB109_139
        cmp edx, 1
        jne marble_LBB109_134
        xor esi, esi
        test dl, 1
        jne marble_LBB109_138
        jmp marble_LBB109_139
marble_LBB109_134:
        mov edi, edx
        and edi, 2147483646
        xor esi, esi
        align 16, 0x90
marble_LBB109_135:
        mov r8, rsi
        sar r8, 30
        movaps xmm0, xmm4
        subss xmm0, dword[rcx + r8]
        movss dword[rcx + r8], xmm0
        movaps xmm0, xmm4
        subss xmm0, dword[rcx + r8 + 4]
        movss dword[rcx + r8 + 4], xmm0
        add rsi, r12
        add rdi, -2
        jne marble_LBB109_135
        sar rsi, 30
        test dl, 1
        je marble_LBB109_139
marble_LBB109_138:
        subss xmm4, dword[rcx + rsi]
        movss dword[rcx + rsi], xmm4
marble_LBB109_139:
        test eax, eax
        jle marble_LBB109_147
        mov rcx, qword[rs_gen_reg+16]
        mov edx, dword[rs_gen_reg+4]
        mov esi, eax
        and esi, 3
        mov edi, eax
        and edi, 2147483644
        xor r8d, r8d
        jmp marble_LBB109_141
        align 16, 0x90
marble_LBB109_146:
        inc r8d
        add rdx, rax
        cmp r8d, eax
        je marble_LBB109_147
marble_LBB109_141:
        xor r9d, r9d
        cmp eax, 4
        jb marble_LBB109_143
        align 16, 0x90
marble_LBB109_142:
        lea r10d, [rdx + r9]
        movsxd r10, r10d
        mov dword[rcx + 4*r10], 0
        lea r10d, [rdx + r9]
        inc r10d
        movsxd r10, r10d
        mov dword[rcx + 4*r10], 0
        lea r10d, [rdx + r9 + 2]
        movsxd r10, r10d
        mov dword[rcx + 4*r10], 0
        lea r10d, [rdx + r9]
        add r10d, 3
        movsxd r10, r10d
        mov dword[rcx + 4*r10], 0
        add r9, 4
        cmp rdi, r9
        jne marble_LBB109_142
marble_LBB109_143:
        test rsi, rsi
        je marble_LBB109_146
        add r9d, edx
        mov r10, rsi
        align 16, 0x90
marble_LBB109_145:
        movsxd r9, r9d
        mov dword[rcx + 4*r9], 0
        inc r9d
        dec r10
        jne marble_LBB109_145
        jmp marble_LBB109_146
marble_LBB109_147:
        movss xmm0, dword[marble_LCPI109_1]
        movss xmm3, dword[marble_LCPI109_3]
        movss xmm4, dword[marble_LCPI109_11]
        mov edi, 1
        movaps xmm1, xmm0
        movaps xmm2, xmm0
        call rs_gen_func_radial
        mov ecx, dword[rs_gen_reg]
        mov rdx, qword[rs_gen_reg+16]
        mov eax, dword[rs_gen_reg+4]
        test ecx, ecx
        jle marble_LBB109_167
        xor esi, esi
        movss xmm0, dword[marble_LCPI109_13]
        xorps xmm1, xmm1
        movss xmm4, dword[marble_LCPI109_3]
        align 16, 0x90
marble_LBB109_149:
        xor edi, edi
        align 16, 0x90
marble_LBB109_150:
        lea r8d, [rax + rdi]
        movsxd r8, r8d
        movss xmm2, dword[rdx + 4*r8]
        movaps xmm3, xmm0
        minss xmm3, xmm2
        cmpltss xmm2, xmm1
        andnps xmm2, xmm3
        movss dword[rdx + 4*r8], xmm2
        inc rdi
        cmp rcx, rdi
        jne marble_LBB109_150
        inc esi
        add rax, rcx
        cmp esi, ecx
        jne marble_LBB109_149
        mov rdx, qword[rs_gen_reg+16]
        movsxd rax, dword[rs_gen_reg+4]
        movss xmm0, dword[rdx + 4*rax]
        lea rsi, [rcx - 1]
        mov edi, ecx
        and edi, 2147483646
        xor r8d, r8d
        mov r9d, eax
        movaps xmm1, xmm0
        jmp marble_LBB109_153
        align 16, 0x90
marble_LBB109_159:
        inc r8d
        add r9d, ecx
        cmp r8d, ecx
        je marble_LBB109_160
marble_LBB109_153:
        test rsi, rsi
        je marble_LBB109_154
        mov r11d, r9d
        xor r10d, r10d
        align 16, 0x90
marble_LBB109_156:
        movsxd r11, r11d
        movss xmm2, dword[rdx + 4*r11]
        maxss xmm1, xmm2
        minss xmm0, xmm2
        lea r14d, [r11 + 1]
        movsxd r14, r14d
        movss xmm2, dword[rdx + 4*r14]
        maxss xmm1, xmm2
        minss xmm0, xmm2
        add r10, 2
        add r11d, 2
        cmp rdi, r10
        jne marble_LBB109_156
        test cl, 1
        je marble_LBB109_159
        jmp marble_LBB109_158
        align 16, 0x90
marble_LBB109_154:
        xor r10d, r10d
        test cl, 1
        je marble_LBB109_159
marble_LBB109_158:
        mov r11d, r8d
        imul r11d, ecx
        add r11d, eax
        add r11d, r10d
        movsxd r10, r11d
        movss xmm2, dword[rdx + 4*r10]
        maxss xmm1, xmm2
        minss xmm0, xmm2
        jmp marble_LBB109_159
marble_LBB109_160:
        subss xmm1, xmm0
        movaps xmm2, xmm4
        divss xmm2, xmm1
        mov edi, ecx
        and edi, 2147483646
        xor r8d, r8d
        xorps xmm1, xmm1
        mov r9d, eax
        jmp marble_LBB109_161
        align 16, 0x90
marble_LBB109_166:
        inc r8d
        add r9d, ecx
        cmp r8d, ecx
        je marble_LBB109_167
marble_LBB109_161:
        mov r10d, 0
        test rsi, rsi
        je marble_LBB109_164
        mov r11d, r9d
        xor r10d, r10d
        align 16, 0x90
marble_LBB109_163:
        movsxd r11, r11d
        movss xmm3, dword[rdx + 4*r11]
        subss xmm3, xmm0
        mulss xmm3, xmm2
        addss xmm3, xmm1
        movss dword[rdx + 4*r11], xmm3
        lea r14d, [r11 + 1]
        movsxd r14, r14d
        movss xmm3, dword[rdx + 4*r14]
        subss xmm3, xmm0
        mulss xmm3, xmm2
        addss xmm3, xmm1
        movss dword[rdx + 4*r14], xmm3
        add r10, 2
        add r11d, 2
        cmp rdi, r10
        jne marble_LBB109_163
marble_LBB109_164:
        test cl, 1
        je marble_LBB109_166
        mov r11d, r8d
        imul r11d, ecx
        add r11d, eax
        add r11d, r10d
        movsxd r10, r11d
        movss xmm3, dword[rdx + 4*r10]
        subss xmm3, xmm0
        mulss xmm3, xmm2
        addss xmm3, xmm1
        movss dword[rdx + 4*r10], xmm3
        jmp marble_LBB109_166
marble_LBB109_167:
        test eax, eax
        jle marble_LBB109_174
        mov esi, eax
        cmp eax, 1
        jne marble_LBB109_170
        xor edi, edi
        jmp marble_LBB109_172
marble_LBB109_170:
        mov r8d, esi
        and r8d, 2147483646
        xor r9d, r9d
        mov r10, 4294967296
        mov r11d, eax
        xor edi, edi
        align 16, 0x90
marble_LBB109_171:
        mov r14, r9
        sar r14, 30
        movss xmm0, dword[rdx + r14]
        movsxd r11, r11d
        mulss xmm0, dword[rdx + 4*r11]
        movss dword[rdx + r14], xmm0
        lea r14, [r9 + r10]
        sar r14, 30
        movss xmm0, dword[rdx + r14]
        lea r15d, [r11 + 1]
        movsxd r15, r15d
        mulss xmm0, dword[rdx + 4*r15]
        movss dword[rdx + r14], xmm0
        add rdi, 2
        add r11d, 2
        add r9, r12
        cmp r8, rdi
        jne marble_LBB109_171
marble_LBB109_172:
        test sil, 1
        je marble_LBB109_174
        movsxd rsi, edi
        movss xmm0, dword[rdx + 4*rsi]
        lea edi, [rax + rsi]
        movsxd rdi, edi
        mulss xmm0, dword[rdx + 4*rdi]
        movss dword[rdx + 4*rsi], xmm0
marble_LBB109_174:
        test ecx, ecx
        jle marble_LBB109_182
        mov rdx, qword[rs_gen_reg+16]
        mov esi, dword[rs_gen_reg+4]
        mov edi, ecx
        and edi, 3
        mov r8d, ecx
        and r8d, 2147483644
        xor r9d, r9d
        jmp marble_LBB109_176
        align 16, 0x90
marble_LBB109_181:
        inc r9d
        add rsi, rcx
        cmp r9d, ecx
        je marble_LBB109_182
marble_LBB109_176:
        xor r10d, r10d
        cmp ecx, 4
        jb marble_LBB109_178
        align 16, 0x90
marble_LBB109_177:
        lea r11d, [rsi + r10]
        movsxd r11, r11d
        mov dword[rdx + 4*r11], 1065353216
        lea r11d, [rsi + r10]
        inc r11d
        movsxd r11, r11d
        mov dword[rdx + 4*r11], 1065353216
        lea r11d, [rsi + r10 + 2]
        movsxd r11, r11d
        mov dword[rdx + 4*r11], 1065353216
        lea r11d, [rsi + r10]
        add r11d, 3
        movsxd r11, r11d
        mov dword[rdx + 4*r11], 1065353216
        add r10, 4
        cmp r8, r10
        jne marble_LBB109_177
marble_LBB109_178:
        test rdi, rdi
        je marble_LBB109_181
        add r10d, esi
        mov r11, rdi
        align 16, 0x90
marble_LBB109_180:
        movsxd r10, r10d
        mov dword[rdx + 4*r10], 1065353216
        inc r10d
        dec r11
        jne marble_LBB109_180
        jmp marble_LBB109_181
marble_LBB109_182:
        test eax, eax
        jle marble_LBB109_185
        xor ecx, ecx
        movss xmm0, dword[marble_LCPI109_8]
        xor edx, edx
        align 16, 0x90
marble_LBB109_184:
        mov rsi, qword[rs_gen_reg+16]
        add eax, edx
        cdqe
        movss xmm1, dword[rsi + 4*rax]
        mov rsi, qword[rs_gen_reg+24]
        movsxd rax, ecx
        movzx edi, byte[rsi + rax]
        xorps xmm2, xmm2
        cvtsi2ss xmm2, edi
        mulss xmm1, xmm0
        addss xmm2, xmm1
        cvttss2si edi, xmm2
        mov byte[rsi + rax], dil
        mov rsi, qword[rs_gen_reg+16]
        mov edi, dword[rs_gen_reg+4]
        add edi, edx
        movsxd rdi, edi
        movss xmm1, dword[rsi + 4*rdi]
        mov rsi, qword[rs_gen_reg+24]
        movzx edi, byte[rsi + rax + 1]
        xorps xmm2, xmm2
        cvtsi2ss xmm2, edi
        mulss xmm1, xmm0
        addss xmm2, xmm1
        cvttss2si edi, xmm2
        mov byte[rsi + rax + 1], dil
        mov rsi, qword[rs_gen_reg+16]
        mov edi, dword[rs_gen_reg+4]
        add edi, edx
        movsxd rdi, edi
        movss xmm1, dword[rsi + 4*rdi]
        mulss xmm1, xmm0
        mov rsi, qword[rs_gen_reg+24]
        movzx edi, byte[rsi + rax + 2]
        xorps xmm2, xmm2
        cvtsi2ss xmm2, edi
        addss xmm2, xmm1
        cvttss2si edi, xmm2
        mov byte[rsi + rax + 2], dil
        mov rsi, qword[rs_gen_reg+16]
        movss xmm1, dword[rsi + rcx]
        mulss xmm1, xmm0
        mov rsi, qword[rs_gen_reg+24]
        movzx edi, byte[rsi + rax + 3]
        xorps xmm2, xmm2
        cvtsi2ss xmm2, edi
        addss xmm2, xmm1
        cvttss2si edi, xmm2
        mov byte[rsi + rax + 3], dil
        inc rdx
        movsxd rax, dword[rs_gen_reg+4]
        add rcx, 4
        cmp rdx, rax
        jl marble_LBB109_184
marble_LBB109_185:
        mov rdi, qword[game+344]
        mov rsi, qword[rs_gen_reg+24]
        mov edx, 6400
        call memcpy
        mov rax, qword[rs_gen_reg+16]
        test rax, rax
        je marble_LBB109_187
        mov dword[rax - 4], 0
marble_LBB109_187:
        mov rax, qword[rs_gen_reg+24]
        test rax, rax
        je marble_LBB109_189
        mov dword[rax - 4], 0
marble_LBB109_189:
        mov rax, 1919850381313
        mov qword[game+88], rax
        mov dword[game+96], 327
        mov edi, 584676
        call malloc
        mov qword[game+104], rax
        mov ecx, dword[game+96]
        imul ecx, dword[game+92]
        test ecx, ecx
        jle marble_LBB109_192
        xor ecx, ecx
        xor edx, edx
        align 16, 0x90
marble_LBB109_191:
        movsxd rcx, ecx
        mov dword[rax + rcx], -1430537285
        mov esi, dword[game+96]
        imul esi, dword[game+92]
        inc rdx
        movsxd rsi, esi
        add ecx, 4
        cmp rdx, rsi
        jl marble_LBB109_191
marble_LBB109_192:
        mov dword[rs_gen_reg+8], 5
        mov qword[rs_gen_reg], rbx
        mov edi, 32000
        call malloc
        mov qword[rs_gen_reg+16], rax
        mov edi, 6400
        call malloc
        mov qword[rs_gen_reg+24], rax
        cmp dword[rs_gen_reg+4], 0
        jle marble_LBB109_195
        xor eax, eax
        xor ecx, ecx
        align 16, 0x90
marble_LBB109_194:
        mov rdx, qword[rs_gen_reg+24]
        cdqe
        mov byte[rdx + rax], 0
        mov rdx, qword[rs_gen_reg+24]
        mov byte[rdx + rax + 1], 0
        mov rdx, qword[rs_gen_reg+24]
        mov byte[rdx + rax + 2], 0
        mov rdx, qword[rs_gen_reg+24]
        mov byte[rdx + rax + 3], 0
        inc rcx
        movsxd rdx, dword[rs_gen_reg+4]
        add eax, 4
        cmp rcx, rdx
        jl marble_LBB109_194
marble_LBB109_195:
        xor r14d, r14d
        lea rbx, [game]
        jmp marble_LBB109_196
        align 16, 0x90
marble_LBB109_307:
        lea rbx, [game]
        mov rax, qword[rbp - 48]
        lea rax, [rbx + 8*rax]
        add rax, 160
        mov rdi, qword[rax + 16]
        mov rsi, qword[rs_gen_reg+24]
        mov edx, 6400
        call memcpy
        inc r14
        cmp r14, 7
        je marble_LBB109_308
marble_LBB109_196:
        lea r15, [r14 + 2*r14]
        mov rax, 171798691841
        mov qword[rbx + 8*r15 + 160], rax
        mov dword[rbx + 8*r15 + 168], 40
        mov edi, 6400
        call malloc
        mov qword[rbp - 48], r15
        mov qword[rbx + 8*r15 + 176], rax
        movsxd rax, dword[rs_gen_reg]
        test rax, rax
        movss xmm0, dword[marble_LCPI109_1]
        jle marble_LBB109_206
        mov rcx, qword[rs_gen_reg+16]
        mov edx, eax
        and edx, 3
        mov esi, eax
        and esi, 2147483644
        mov edi, 3
        xor r8d, r8d
        xor r9d, r9d
        jmp marble_LBB109_198
        align 16, 0x90
marble_LBB109_205:
        inc r9d
        add edi, eax
        add r8d, eax
        cmp r9d, eax
        je marble_LBB109_206
marble_LBB109_198:
        cmp eax, 4
        jae marble_LBB109_200
        xor r10d, r10d
        jmp marble_LBB109_202
        align 16, 0x90
marble_LBB109_200:
        mov r11d, edi
        xor r10d, r10d
        align 16, 0x90
marble_LBB109_201:
        lea ebx, [r11 - 3]
        movsxd rbx, ebx
        mov dword[rcx + 4*rbx], 0
        lea ebx, [r11 - 2]
        movsxd rbx, ebx
        mov dword[rcx + 4*rbx], 0
        lea ebx, [r11 - 1]
        movsxd rbx, ebx
        mov dword[rcx + 4*rbx], 0
        movsxd r11, r11d
        mov dword[rcx + 4*r11], 0
        add r10, 4
        add r11d, 4
        cmp rsi, r10
        jne marble_LBB109_201
marble_LBB109_202:
        test rdx, rdx
        je marble_LBB109_205
        add r10d, r8d
        mov r11, rdx
        align 16, 0x90
marble_LBB109_204:
        movsxd r10, r10d
        mov dword[rcx + 4*r10], 0
        inc r10d
        dec r11
        jne marble_LBB109_204
        jmp marble_LBB109_205
        align 16, 0x90
marble_LBB109_206:
        xor edi, edi
        movaps xmm1, xmm0
        movaps xmm2, xmm0
        movss xmm3, dword[marble_LCPI109_14]
        movss xmm4, dword[marble_LCPI109_15]
        call rs_gen_func_radial
        movsxd rax, dword[rs_gen_reg]
        test rax, rax
        movss xmm1, dword[marble_LCPI109_3]
        jle marble_LBB109_214
        mov rcx, qword[rs_gen_reg+16]
        mov edx, dword[rs_gen_reg+4]
        mov esi, eax
        and esi, 3
        mov edi, eax
        and edi, 2147483644
        xor r8d, r8d
        jmp marble_LBB109_208
        align 16, 0x90
marble_LBB109_213:
        inc r8d
        add rdx, rax
        cmp r8d, eax
        je marble_LBB109_214
marble_LBB109_208:
        xor r9d, r9d
        cmp eax, 4
        jb marble_LBB109_210
        align 16, 0x90
marble_LBB109_209:
        lea r10d, [rdx + r9]
        movsxd r10, r10d
        mov dword[rcx + 4*r10], 1065353216
        lea r10d, [rdx + r9]
        inc r10d
        movsxd r10, r10d
        mov dword[rcx + 4*r10], 1065353216
        lea r10d, [rdx + r9 + 2]
        movsxd r10, r10d
        mov dword[rcx + 4*r10], 1065353216
        lea r10d, [rdx + r9]
        add r10d, 3
        movsxd r10, r10d
        mov dword[rcx + 4*r10], 1065353216
        add r9, 4
        cmp rdi, r9
        jne marble_LBB109_209
marble_LBB109_210:
        test rsi, rsi
        je marble_LBB109_213
        add r9d, edx
        mov r10, rsi
        align 16, 0x90
marble_LBB109_212:
        movsxd r9, r9d
        mov dword[rcx + 4*r9], 1065353216
        inc r9d
        dec r10
        jne marble_LBB109_212
        jmp marble_LBB109_213
        align 16, 0x90
marble_LBB109_214:
        imul esi, r14d, 100
        add esi, 310
        xorps xmm3, xmm3
        mov edi, 1
        mov edx, 5
        xor ecx, ecx
        movss xmm0, dword[marble_LCPI109_16]
        movaps xmm2, xmm1
        movss xmm4, dword[marble_LCPI109_17]
        movss xmm5, dword[marble_LCPI109_11]
        call rs_gen_func_cell
        movss xmm0, dword[marble_LCPI109_3]
        movsxd rax, dword[rs_gen_reg]
        test rax, rax
        xorps xmm4, xmm4
        jle marble_LBB109_230
        mov rcx, qword[rs_gen_reg+16]
        mov edx, dword[rs_gen_reg+4]
        movsxd rsi, edx
        movss xmm3, dword[rcx + 4*rsi]
        lea rsi, [rax - 1]
        mov edi, eax
        and edi, 2147483646
        xor r8d, r8d
        mov r9d, edx
        movaps xmm1, xmm3
        jmp marble_LBB109_216
        align 16, 0x90
marble_LBB109_222:
        inc r8d
        add r9d, eax
        cmp r8d, eax
        je marble_LBB109_223
marble_LBB109_216:
        test rsi, rsi
        je marble_LBB109_217
        mov r11d, r9d
        xor r10d, r10d
        align 16, 0x90
marble_LBB109_219:
        movsxd r11, r11d
        movss xmm2, dword[rcx + 4*r11]
        maxss xmm1, xmm2
        minss xmm3, xmm2
        lea ebx, [r11 + 1]
        movsxd rbx, ebx
        movss xmm2, dword[rcx + 4*rbx]
        maxss xmm1, xmm2
        minss xmm3, xmm2
        add r10, 2
        add r11d, 2
        cmp rdi, r10
        jne marble_LBB109_219
        test al, 1
        je marble_LBB109_222
        jmp marble_LBB109_221
        align 16, 0x90
marble_LBB109_217:
        xor r10d, r10d
        test al, 1
        je marble_LBB109_222
marble_LBB109_221:
        mov r11d, r8d
        imul r11d, eax
        add r11d, edx
        add r11d, r10d
        movsxd r10, r11d
        movss xmm2, dword[rcx + 4*r10]
        maxss xmm1, xmm2
        minss xmm3, xmm2
        jmp marble_LBB109_222
        align 16, 0x90
marble_LBB109_223:
        subss xmm1, xmm3
        movaps xmm2, xmm0
        divss xmm2, xmm1
        xor r8d, r8d
        mov r9d, edx
        jmp marble_LBB109_224
        align 16, 0x90
marble_LBB109_229:
        inc r8d
        add r9d, eax
        cmp r8d, eax
        je marble_LBB109_230
marble_LBB109_224:
        mov r10d, 0
        test rsi, rsi
        je marble_LBB109_227
        mov r11d, r9d
        xor r10d, r10d
        align 16, 0x90
marble_LBB109_226:
        movsxd r11, r11d
        movss xmm1, dword[rcx + 4*r11]
        subss xmm1, xmm3
        mulss xmm1, xmm2
        addss xmm1, xmm4
        movss dword[rcx + 4*r11], xmm1
        lea ebx, [r11 + 1]
        movsxd rbx, ebx
        movss xmm1, dword[rcx + 4*rbx]
        subss xmm1, xmm3
        mulss xmm1, xmm2
        addss xmm1, xmm4
        movss dword[rcx + 4*rbx], xmm1
        add r10, 2
        add r11d, 2
        cmp rdi, r10
        jne marble_LBB109_226
marble_LBB109_227:
        test al, 1
        je marble_LBB109_229
        mov r11d, r8d
        imul r11d, eax
        add r11d, edx
        add r11d, r10d
        movsxd r10, r11d
        movss xmm1, dword[rcx + 4*r10]
        subss xmm1, xmm3
        mulss xmm1, xmm2
        addss xmm1, xmm4
        movss dword[rcx + 4*r10], xmm1
        jmp marble_LBB109_229
        align 16, 0x90
marble_LBB109_230:
        mov edi, 2
        mov esi, 3
        mov edx, 4
        mov ecx, 1
        call rs_gen_func_normalmap
        movsxd rax, dword[rs_gen_reg+4]
        mov esi, eax
        test rax, rax
        movss xmm3, dword[marble_LCPI109_1]
        movss xmm5, dword[marble_LCPI109_8]
        jle marble_LBB109_236
        mov rcx, qword[rs_gen_reg+16]
        lea edx, [rax + 2*rax]
        xor edi, edi
        cmp eax, 1
        je marble_LBB109_234
        mov r8d, esi
        and r8d, 2147483646
        mov r9d, edx
        xor edi, edi
        movss xmm1, dword[marble_LCPI109_3]
        align 16, 0x90
marble_LBB109_233:
        movsxd r9, r9d
        movaps xmm0, xmm1
        subss xmm0, dword[rcx + 4*r9]
        movss dword[rcx + 4*r9], xmm0
        lea r10d, [r9 + 1]
        movsxd r10, r10d
        movaps xmm0, xmm1
        subss xmm0, dword[rcx + 4*r10]
        movss dword[rcx + 4*r10], xmm0
        add rdi, 2
        add r9d, 2
        cmp r8, rdi
        jne marble_LBB109_233
marble_LBB109_234:
        test sil, 1
        je marble_LBB109_236
        add edx, edi
        movsxd rdx, edx
        movss xmm0, dword[marble_LCPI109_3]
        subss xmm0, dword[rcx + 4*rdx]
        movss dword[rcx + 4*rdx], xmm0
marble_LBB109_236:
        mov ecx, dword[rs_gen_reg]
        mov rdx, qword[rs_gen_reg+16]
        test ecx, ecx
        jle marble_LBB109_237
        mov edi, dword[rs_gen_reg+4]
        add edi, edi
        xor r8d, r8d
        movss xmm4, dword[marble_LCPI109_3]
        xorps xmm6, xmm6
        align 16, 0x90
marble_LBB109_239:
        xor r9d, r9d
        align 16, 0x90
marble_LBB109_240:
        lea r10d, [rdi + r9]
        movsxd r10, r10d
        movss xmm0, dword[rdx + 4*r10]
        movaps xmm1, xmm4
        minss xmm1, xmm0
        cmpltss xmm0, xmm3
        movaps xmm2, xmm0
        andnps xmm2, xmm1
        andps xmm0, xmm3
        orps xmm0, xmm2
        movss dword[rdx + 4*r10], xmm0
        inc r9
        cmp rcx, r9
        jne marble_LBB109_240
        inc r8d
        add rdi, rcx
        cmp r8d, ecx
        jne marble_LBB109_239
        mov rdx, qword[rs_gen_reg+16]
        lea edi, [rax + rax]
        movsxd r8, edi
        movss xmm0, dword[rdx + 4*r8]
        lea r8, [rcx - 1]
        mov r9d, ecx
        and r9d, 2147483646
        xor r10d, r10d
        mov r11d, edi
        movaps xmm1, xmm0
        jmp marble_LBB109_243
        align 16, 0x90
marble_LBB109_249:
        inc r10d
        add r11d, ecx
        cmp r10d, ecx
        je marble_LBB109_250
marble_LBB109_243:
        test r8, r8
        je marble_LBB109_244
        mov ebx, r11d
        xor r15d, r15d
        align 16, 0x90
marble_LBB109_246:
        movsxd rbx, ebx
        movss xmm2, dword[rdx + 4*rbx]
        maxss xmm1, xmm2
        minss xmm0, xmm2
        lea r12d, [rbx + 1]
        movsxd r12, r12d
        movss xmm2, dword[rdx + 4*r12]
        maxss xmm1, xmm2
        minss xmm0, xmm2
        add r15, 2
        add ebx, 2
        cmp r9, r15
        jne marble_LBB109_246
        test cl, 1
        je marble_LBB109_249
        jmp marble_LBB109_248
        align 16, 0x90
marble_LBB109_244:
        xor r15d, r15d
        test cl, 1
        je marble_LBB109_249
marble_LBB109_248:
        mov ebx, r10d
        imul ebx, ecx
        add ebx, edi
        add ebx, r15d
        movsxd rbx, ebx
        movss xmm2, dword[rdx + 4*rbx]
        maxss xmm1, xmm2
        minss xmm0, xmm2
        jmp marble_LBB109_249
        align 16, 0x90
marble_LBB109_250:
        subss xmm1, xmm0
        movaps xmm2, xmm4
        divss xmm2, xmm1
        xor r10d, r10d
        mov r11d, edi
        jmp marble_LBB109_251
        align 16, 0x90
marble_LBB109_256:
        inc r10d
        add r11d, ecx
        cmp r10d, ecx
        je marble_LBB109_257
marble_LBB109_251:
        mov ebx, 0
        test r8, r8
        je marble_LBB109_254
        mov r15d, r11d
        xor ebx, ebx
        align 16, 0x90
marble_LBB109_253:
        movsxd r15, r15d
        movss xmm1, dword[rdx + 4*r15]
        subss xmm1, xmm0
        mulss xmm1, xmm2
        addss xmm1, xmm6
        movss dword[rdx + 4*r15], xmm1
        lea r12d, [r15 + 1]
        movsxd r12, r12d
        movss xmm1, dword[rdx + 4*r12]
        subss xmm1, xmm0
        mulss xmm1, xmm2
        addss xmm1, xmm6
        movss dword[rdx + 4*r12], xmm1
        add rbx, 2
        add r15d, 2
        cmp r9, rbx
        jne marble_LBB109_253
marble_LBB109_254:
        test cl, 1
        je marble_LBB109_256
        mov r15d, r10d
        imul r15d, ecx
        add r15d, edi
        add r15d, ebx
        movsxd rbx, r15d
        movss xmm1, dword[rdx + 4*rbx]
        subss xmm1, xmm0
        mulss xmm1, xmm2
        addss xmm1, xmm6
        movss dword[rdx + 4*rbx], xmm1
        jmp marble_LBB109_256
        align 16, 0x90
marble_LBB109_257:
        mov r10, qword[rs_gen_reg+16]
        mov r11d, dword[rs_gen_reg+4]
        lea r11d, [r11 + 2*r11]
        xor ebx, ebx
        align 16, 0x90
marble_LBB109_258:
        xor r15d, r15d
        align 16, 0x90
marble_LBB109_259:
        lea r12d, [r11 + r15]
        movsxd r12, r12d
        movss xmm0, dword[r10 + 4*r12]
        movaps xmm1, xmm4
        minss xmm1, xmm0
        cmpltss xmm0, xmm3
        movaps xmm2, xmm0
        andnps xmm2, xmm1
        andps xmm0, xmm3
        orps xmm0, xmm2
        movss dword[r10 + 4*r12], xmm0
        inc r15
        cmp rcx, r15
        jne marble_LBB109_259
        inc ebx
        add r11, rcx
        cmp ebx, ecx
        jne marble_LBB109_258
        lea r15d, [rax + 2*rax]
        movsxd r10, r15d
        movss xmm0, dword[rdx + 4*r10]
        xor r11d, r11d
        mov r10d, r15d
        movaps xmm1, xmm0
        jmp marble_LBB109_262
        align 16, 0x90
marble_LBB109_268:
        inc r11d
        add r10d, ecx
        cmp r11d, ecx
        je marble_LBB109_269
marble_LBB109_262:
        test r8, r8
        je marble_LBB109_263
        mov r12d, r10d
        xor ebx, ebx
        align 16, 0x90
marble_LBB109_265:
        movsxd r12, r12d
        movss xmm2, dword[rdx + 4*r12]
        maxss xmm1, xmm2
        minss xmm0, xmm2
        lea r13d, [r12 + 1]
        movsxd r13, r13d
        movss xmm2, dword[rdx + 4*r13]
        maxss xmm1, xmm2
        minss xmm0, xmm2
        add rbx, 2
        add r12d, 2
        cmp r9, rbx
        jne marble_LBB109_265
        test cl, 1
        je marble_LBB109_268
        jmp marble_LBB109_267
        align 16, 0x90
marble_LBB109_263:
        xor ebx, ebx
        test cl, 1
        je marble_LBB109_268
marble_LBB109_267:
        mov r12d, r11d
        imul r12d, ecx
        add r12d, r15d
        add r12d, ebx
        movsxd rbx, r12d
        movss xmm2, dword[rdx + 4*rbx]
        maxss xmm1, xmm2
        minss xmm0, xmm2
        jmp marble_LBB109_268
        align 16, 0x90
marble_LBB109_269:
        subss xmm1, xmm0
        movaps xmm2, xmm4
        divss xmm2, xmm1
        xor r10d, r10d
        mov r11d, r15d
        jmp marble_LBB109_270
        align 16, 0x90
marble_LBB109_275:
        inc r10d
        add r11d, ecx
        cmp r10d, ecx
        je marble_LBB109_276
marble_LBB109_270:
        mov ebx, 0
        test r8, r8
        je marble_LBB109_273
        mov r12d, r11d
        xor ebx, ebx
        align 16, 0x90
marble_LBB109_272:
        movsxd r12, r12d
        movss xmm1, dword[rdx + 4*r12]
        subss xmm1, xmm0
        mulss xmm1, xmm2
        addss xmm1, xmm6
        movss dword[rdx + 4*r12], xmm1
        lea r13d, [r12 + 1]
        movsxd r13, r13d
        movss xmm1, dword[rdx + 4*r13]
        subss xmm1, xmm0
        mulss xmm1, xmm2
        addss xmm1, xmm6
        movss dword[rdx + 4*r13], xmm1
        add rbx, 2
        add r12d, 2
        cmp r9, rbx
        jne marble_LBB109_272
marble_LBB109_273:
        test cl, 1
        je marble_LBB109_275
        mov r12d, r10d
        imul r12d, ecx
        add r12d, r15d
        add r12d, ebx
        movsxd rbx, r12d
        movss xmm1, dword[rdx + 4*rbx]
        subss xmm1, xmm0
        mulss xmm1, xmm2
        addss xmm1, xmm6
        movss dword[rdx + 4*rbx], xmm1
        jmp marble_LBB109_275
        align 16, 0x90
marble_LBB109_237:
        lea edi, [rax + rax]
        lea r15d, [rax + 2*rax]
        movss xmm4, dword[marble_LCPI109_3]
        xorps xmm6, xmm6
marble_LBB109_276:
        test eax, eax
        jle marble_LBB109_284
        lea r8d, [4*rax]
        mov r9d, r15d
        mov edi, edi
        xor r10d, r10d
        align 16, 0x90
marble_LBB109_278:
        lea r11d, [rdi + r10]
        movsxd r11, r11d
        movss xmm0, dword[rdx + 4*r11]
        mulss xmm0, xmm3
        lea r11d, [r9 + r10]
        movsxd r11, r11d
        movss xmm1, dword[rdx + 4*r11]
        mulss xmm1, xmm3
        addss xmm1, xmm0
        lea r11d, [r8 + r10]
        movsxd r11, r11d
        movss dword[rdx + 4*r11], xmm1
        inc r10
        cmp rsi, r10
        jne marble_LBB109_278
        xor edi, edi
        cmp esi, 1
        je marble_LBB109_282
        mov r9d, esi
        and r9d, 2147483646
        mov r10d, r8d
        mov r11d, eax
        xor edi, edi
        align 16, 0x90
marble_LBB109_281:
        movsxd r11, r11d
        movss xmm0, dword[rdx + 4*r11]
        movsxd r10, r10d
        mulss xmm0, dword[rdx + 4*r10]
        movss dword[rdx + 4*r11], xmm0
        lea ebx, [r11 + 1]
        movsxd rbx, ebx
        movss xmm0, dword[rdx + 4*rbx]
        lea r15d, [r10 + 1]
        movsxd r15, r15d
        mulss xmm0, dword[rdx + 4*r15]
        movss dword[rdx + 4*rbx], xmm0
        add rdi, 2
        add r11d, 2
        add r10d, 2
        cmp r9, rdi
        jne marble_LBB109_281
marble_LBB109_282:
        test sil, 1
        je marble_LBB109_284
        lea esi, [rax + rdi]
        movsxd rsi, esi
        movss xmm0, dword[rdx + 4*rsi]
        add r8d, edi
        movsxd rdi, r8d
        mulss xmm0, dword[rdx + 4*rdi]
        movss dword[rdx + 4*rsi], xmm0
marble_LBB109_284:
        test ecx, ecx
        jle marble_LBB109_300
        movss xmm0, dword[rdx + 4*rax]
        lea rsi, [rcx - 1]
        mov edi, ecx
        and edi, 2147483646
        xor r8d, r8d
        mov r9d, eax
        movaps xmm1, xmm0
        jmp marble_LBB109_286
        align 16, 0x90
marble_LBB109_292:
        inc r8d
        add r9d, ecx
        cmp r8d, ecx
        je marble_LBB109_293
marble_LBB109_286:
        test rsi, rsi
        je marble_LBB109_287
        mov r11d, r9d
        xor r10d, r10d
        align 16, 0x90
marble_LBB109_289:
        movsxd r11, r11d
        movss xmm2, dword[rdx + 4*r11]
        maxss xmm1, xmm2
        minss xmm0, xmm2
        lea ebx, [r11 + 1]
        movsxd rbx, ebx
        movss xmm2, dword[rdx + 4*rbx]
        maxss xmm1, xmm2
        minss xmm0, xmm2
        add r10, 2
        add r11d, 2
        cmp rdi, r10
        jne marble_LBB109_289
        test cl, 1
        je marble_LBB109_292
        jmp marble_LBB109_291
        align 16, 0x90
marble_LBB109_287:
        xor r10d, r10d
        test cl, 1
        je marble_LBB109_292
marble_LBB109_291:
        mov r11d, r8d
        imul r11d, ecx
        add r11d, eax
        add r11d, r10d
        movsxd r10, r11d
        movss xmm2, dword[rdx + 4*r10]
        maxss xmm1, xmm2
        minss xmm0, xmm2
        jmp marble_LBB109_292
        align 16, 0x90
marble_LBB109_293:
        subss xmm1, xmm0
        movaps xmm2, xmm4
        divss xmm2, xmm1
        xor r8d, r8d
        mov r9d, eax
        jmp marble_LBB109_294
        align 16, 0x90
marble_LBB109_299:
        inc r8d
        add r9d, ecx
        cmp r8d, ecx
        je marble_LBB109_300
marble_LBB109_294:
        mov r10d, 0
        test rsi, rsi
        je marble_LBB109_297
        mov r11d, r9d
        xor r10d, r10d
        align 16, 0x90
marble_LBB109_296:
        movsxd r11, r11d
        movss xmm1, dword[rdx + 4*r11]
        subss xmm1, xmm0
        mulss xmm1, xmm2
        addss xmm1, xmm6
        movss dword[rdx + 4*r11], xmm1
        lea ebx, [r11 + 1]
        movsxd rbx, ebx
        movss xmm1, dword[rdx + 4*rbx]
        subss xmm1, xmm0
        mulss xmm1, xmm2
        addss xmm1, xmm6
        movss dword[rdx + 4*rbx], xmm1
        add r10, 2
        add r11d, 2
        cmp rdi, r10
        jne marble_LBB109_296
marble_LBB109_297:
        test cl, 1
        je marble_LBB109_299
        mov r11d, r8d
        imul r11d, ecx
        add r11d, eax
        add r11d, r10d
        movsxd r10, r11d
        movss xmm1, dword[rdx + 4*r10]
        subss xmm1, xmm0
        mulss xmm1, xmm2
        addss xmm1, xmm6
        movss dword[rdx + 4*r10], xmm1
        jmp marble_LBB109_299
        align 16, 0x90
marble_LBB109_300:
        test eax, eax
        jle marble_LBB109_303
        xor eax, eax
        xor ecx, ecx
        align 16, 0x90
marble_LBB109_302:
        mov rdx, qword[rs_gen_reg+24]
        cdqe
        mov byte[rdx + rax], 0
        mov rdx, qword[rs_gen_reg+24]
        mov byte[rdx + rax + 1], 0
        mov rdx, qword[rs_gen_reg+24]
        mov byte[rdx + rax + 2], 0
        mov rdx, qword[rs_gen_reg+24]
        mov byte[rdx + rax + 3], 0
        inc rcx
        movsxd rdx, dword[rs_gen_reg+4]
        add eax, 4
        cmp rcx, rdx
        jl marble_LBB109_302
        test edx, edx
        jg marble_LBB109_305
        jmp marble_LBB109_307
        align 16, 0x90
marble_LBB109_303:
        mov edx, dword[rs_gen_reg+4]
        test edx, edx
        jle marble_LBB109_307
marble_LBB109_305:
        lea rax, [marble_L__const_game_textures_init_stage1_cr_b]
        movss xmm0, dword[rax + 4*r14]
        mulss xmm0, xmm5
        lea rax, [marble_L__const_game_textures_init_stage1_cr_g]
        movss xmm1, dword[rax + 4*r14]
        mulss xmm1, xmm5
        lea rax, [marble_L__const_game_textures_init_stage1_cr_r]
        movss xmm2, dword[rax + 4*r14]
        mulss xmm2, xmm5
        xor eax, eax
        xor ecx, ecx
        align 16, 0x90
marble_LBB109_306:
        mov rsi, qword[rs_gen_reg+16]
        add edx, ecx
        movsxd rdx, edx
        movss xmm3, dword[rsi + 4*rdx]
        mov rsi, qword[rs_gen_reg+24]
        movsxd rdx, eax
        movzx edi, byte[rsi + rdx]
        xorps xmm4, xmm4
        cvtsi2ss xmm4, edi
        mulss xmm3, xmm0
        addss xmm4, xmm3
        cvttss2si edi, xmm4
        mov byte[rsi + rdx], dil
        mov rsi, qword[rs_gen_reg+16]
        mov edi, dword[rs_gen_reg+4]
        add edi, ecx
        movsxd rdi, edi
        movss xmm3, dword[rsi + 4*rdi]
        mov rsi, qword[rs_gen_reg+24]
        movzx edi, byte[rsi + rdx + 1]
        xorps xmm4, xmm4
        cvtsi2ss xmm4, edi
        mulss xmm3, xmm1
        addss xmm4, xmm3
        cvttss2si edi, xmm4
        mov byte[rsi + rdx + 1], dil
        mov rsi, qword[rs_gen_reg+16]
        mov edi, dword[rs_gen_reg+4]
        add edi, ecx
        movsxd rdi, edi
        movss xmm3, dword[rsi + 4*rdi]
        mulss xmm3, xmm2
        mov rsi, qword[rs_gen_reg+24]
        movzx edi, byte[rsi + rdx + 2]
        xorps xmm4, xmm4
        cvtsi2ss xmm4, edi
        addss xmm4, xmm3
        cvttss2si edi, xmm4
        mov byte[rsi + rdx + 2], dil
        mov rsi, qword[rs_gen_reg+16]
        movss xmm3, dword[rsi + rax]
        mulss xmm3, xmm5
        mov rsi, qword[rs_gen_reg+24]
        movzx edi, byte[rsi + rdx + 3]
        xorps xmm4, xmm4
        cvtsi2ss xmm4, edi
        addss xmm4, xmm3
        cvttss2si edi, xmm4
        mov byte[rsi + rdx + 3], dil
        inc rcx
        movsxd rdx, dword[rs_gen_reg+4]
        add rax, 4
        cmp rcx, rdx
        jl marble_LBB109_306
        jmp marble_LBB109_307
marble_LBB109_308:
        mov rax, qword[rs_gen_reg+16]
        test rax, rax
        je marble_LBB109_310
        mov dword[rax - 4], 0
marble_LBB109_310:
        mov rax, qword[rs_gen_reg+24]
        test rax, rax
        je marble_LBB109_312
        mov dword[rax - 4], 0
marble_LBB109_312:
        mov dword[rs_gen_reg+8], 3
        mov rax, 17592186044480
        mov qword[rs_gen_reg], rax
        mov edi, 49152
        call malloc
        mov qword[rs_gen_reg+16], rax
        mov edi, 16384
        call malloc
        mov qword[rs_gen_reg+24], rax
        cmp dword[rs_gen_reg+4], 0
        jle marble_LBB109_315
        xor eax, eax
        xor ecx, ecx
        align 16, 0x90
marble_LBB109_314:
        mov rdx, qword[rs_gen_reg+24]
        cdqe
        mov byte[rdx + rax], 0
        mov rdx, qword[rs_gen_reg+24]
        mov byte[rdx + rax + 1], 0
        mov rdx, qword[rs_gen_reg+24]
        mov byte[rdx + rax + 2], 0
        mov rdx, qword[rs_gen_reg+24]
        mov byte[rdx + rax + 3], 0
        inc rcx
        movsxd rdx, dword[rs_gen_reg+4]
        add eax, 4
        cmp rcx, rdx
        jl marble_LBB109_314
marble_LBB109_315:
        xor ebx, ebx
        mov r14d, 3435973837
        lea r12, [game]
        jmp marble_LBB109_316
        align 16, 0x90
marble_LBB109_339:
        lea r12, [game]
        lea rax, [r12 + 8*r15]
        add rax, 352
        mov rdi, qword[rax + 16]
        mov rsi, qword[rs_gen_reg+24]
        mov edx, 16384
        call memcpy
        inc rbx
        cmp rbx, 10
        je marble_LBB109_340
marble_LBB109_316:
        lea r15, [rbx + 2*rbx]
        mov rax, 274877906945
        mov qword[r12 + 8*r15 + 352], rax
        mov dword[r12 + 8*r15 + 360], 64
        mov edi, 16384
        call malloc
        mov qword[r12 + 8*r15 + 368], rax
        movsxd rax, dword[rs_gen_reg]
        test rax, rax
        jle marble_LBB109_333
        mov rsi, qword[rs_gen_reg+16]
        mov ecx, eax
        and ecx, 3
        mov edx, eax
        and edx, 2147483644
        mov edi, 3
        xor r8d, r8d
        xor r9d, r9d
        jmp marble_LBB109_318
        align 16, 0x90
marble_LBB109_325:
        inc r9d
        add edi, eax
        add r8d, eax
        cmp r9d, eax
        je marble_LBB109_326
marble_LBB109_318:
        cmp eax, 4
        jae marble_LBB109_320
        xor r10d, r10d
        jmp marble_LBB109_322
        align 16, 0x90
marble_LBB109_320:
        mov r11d, edi
        xor r10d, r10d
        align 16, 0x90
marble_LBB109_321:
        lea r12d, [r11 - 3]
        movsxd r12, r12d
        mov dword[rsi + 4*r12], 1065353216
        lea r12d, [r11 - 2]
        movsxd r12, r12d
        mov dword[rsi + 4*r12], 1065353216
        lea r12d, [r11 - 1]
        movsxd r12, r12d
        mov dword[rsi + 4*r12], 1065353216
        movsxd r11, r11d
        mov dword[rsi + 4*r11], 1065353216
        add r10, 4
        add r11d, 4
        cmp rdx, r10
        jne marble_LBB109_321
marble_LBB109_322:
        test rcx, rcx
        je marble_LBB109_325
        add r10d, r8d
        mov r11, rcx
        align 16, 0x90
marble_LBB109_324:
        movsxd r10, r10d
        mov dword[rsi + 4*r10], 1065353216
        inc r10d
        dec r11
        jne marble_LBB109_324
        jmp marble_LBB109_325
        align 16, 0x90
marble_LBB109_326:
        mov rsi, qword[rs_gen_reg+16]
        mov edi, dword[rs_gen_reg+4]
        xor r8d, r8d
        jmp marble_LBB109_327
        align 16, 0x90
marble_LBB109_332:
        inc r8d
        add rdi, rax
        cmp r8d, eax
        je marble_LBB109_333
marble_LBB109_327:
        xor r9d, r9d
        cmp eax, 4
        jb marble_LBB109_329
        align 16, 0x90
marble_LBB109_328:
        lea r10d, [rdi + r9]
        movsxd r10, r10d
        mov dword[rsi + 4*r10], 0
        lea r10d, [rdi + r9]
        inc r10d
        movsxd r10, r10d
        mov dword[rsi + 4*r10], 0
        lea r10d, [rdi + r9 + 2]
        movsxd r10, r10d
        mov dword[rsi + 4*r10], 0
        lea r10d, [rdi + r9]
        add r10d, 3
        movsxd r10, r10d
        mov dword[rsi + 4*r10], 0
        add r9, 4
        cmp rdx, r9
        jne marble_LBB109_328
marble_LBB109_329:
        test al, 3
        je marble_LBB109_332
        add r9d, edi
        mov r10, rcx
        align 16, 0x90
marble_LBB109_331:
        movsxd r9, r9d
        mov dword[rsi + 4*r9], 0
        inc r9d
        dec r10
        jne marble_LBB109_331
        jmp marble_LBB109_332
        align 16, 0x90
marble_LBB109_333:
        xorps xmm0, xmm0
        cvtsi2sd xmm0, ebx
        movapd xmm1, xmm0
        mulsd xmm1, qword[marble_LCPI109_18]
        movsd xmm3, qword[marble_LCPI109_19]
        divsd xmm1, xmm3
        addsd xmm1, qword[marble_LCPI109_20]
        xorps xmm2, xmm2
        cvtsd2ss xmm2, xmm1
        divsd xmm0, xmm3
        movsd xmm1, qword[marble_LCPI109_21]
        subsd xmm1, xmm0
        xorps xmm3, xmm3
        cvtsd2ss xmm3, xmm1
        mov rax, rbx
        imul rax, r14
        shr rax, 34
        lea eax, [rax + 4*rax]
        mov ecx, ebx
        sub ecx, eax
        xorps xmm0, xmm0
        cvtsi2sd xmm0, ecx
        addsd xmm0, qword[marble_LCPI109_22]
        xorps xmm4, xmm4
        cvtsd2ss xmm4, xmm0
        mov edi, 1
        movss xmm0, dword[marble_LCPI109_1]
        movaps xmm1, xmm0
        call rs_gen_func_radial
        cmp dword[rs_gen_reg+4], 0
        movss xmm2, dword[marble_LCPI109_8]
        jle marble_LBB109_339
        xor eax, eax
        xor ecx, ecx
        align 16, 0x90
marble_LBB109_335:
        mov rdx, qword[rs_gen_reg+24]
        cdqe
        mov byte[rdx + rax], 0
        mov rdx, qword[rs_gen_reg+24]
        mov byte[rdx + rax + 1], 0
        mov rdx, qword[rs_gen_reg+24]
        mov byte[rdx + rax + 2], 0
        mov rdx, qword[rs_gen_reg+24]
        mov byte[rdx + rax + 3], 0
        inc rcx
        movsxd rdx, dword[rs_gen_reg+4]
        add eax, 4
        cmp rcx, rdx
        jl marble_LBB109_335
        test edx, edx
        jle marble_LBB109_339
        xor eax, eax
        xor ecx, ecx
        align 16, 0x90
marble_LBB109_338:
        mov rdx, qword[rs_gen_reg+16]
        movss xmm0, dword[rdx + rax]
        mov rsi, qword[rs_gen_reg+24]
        movsxd rdx, eax
        movzx edi, byte[rsi + rdx]
        xorps xmm1, xmm1
        cvtsi2ss xmm1, edi
        mulss xmm0, xmm2
        addss xmm1, xmm0
        cvttss2si edi, xmm1
        mov byte[rsi + rdx], dil
        mov rsi, qword[rs_gen_reg+16]
        movss xmm0, dword[rsi + rax]
        mov rsi, qword[rs_gen_reg+24]
        movzx edi, byte[rsi + rdx + 1]
        xorps xmm1, xmm1
        cvtsi2ss xmm1, edi
        mulss xmm0, xmm2
        addss xmm1, xmm0
        cvttss2si edi, xmm1
        mov byte[rsi + rdx + 1], dil
        mov rsi, qword[rs_gen_reg+16]
        movss xmm0, dword[rsi + rax]
        mov rsi, qword[rs_gen_reg+24]
        movzx edi, byte[rsi + rdx + 2]
        xorps xmm1, xmm1
        cvtsi2ss xmm1, edi
        mulss xmm0, xmm2
        addss xmm1, xmm0
        cvttss2si edi, xmm1
        mov byte[rsi + rdx + 2], dil
        mov rsi, qword[rs_gen_reg+16]
        mov edi, dword[rs_gen_reg+4]
        add edi, ecx
        movsxd rdi, edi
        movss xmm0, dword[rsi + 4*rdi]
        mulss xmm0, xmm2
        mov rsi, qword[rs_gen_reg+24]
        movzx edi, byte[rsi + rdx + 3]
        xorps xmm1, xmm1
        cvtsi2ss xmm1, edi
        addss xmm1, xmm0
        cvttss2si edi, xmm1
        mov byte[rsi + rdx + 3], dil
        inc rcx
        movsxd rdx, dword[rs_gen_reg+4]
        add rax, 4
        cmp rcx, rdx
        jl marble_LBB109_338
        jmp marble_LBB109_339
marble_LBB109_340:
        mov rax, qword[rs_gen_reg+16]
        test rax, rax
        je marble_LBB109_342
        mov dword[rax - 4], 0
marble_LBB109_342:
        mov rax, qword[rs_gen_reg+24]
        test rax, rax
        je marble_LBB109_344
        mov dword[rax - 4], 0
marble_LBB109_344:
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
marble_LBB109_21:
        xor esi, esi
        test cl, 1
        jne marble_LBB109_26
        jmp marble_LBB109_27
marble_LBB109_28:
        xor edx, edx
        test cl, 1
        jne marble_LBB109_33
        jmp marble_LBB109_34
        align 16, 0x90
texture_clear:
        mov eax, dword[rdi + 8]
        imul eax, dword[rdi + 4]
        test eax, eax
        jle marble_LBB110_4
        push rbp
        mov rbp, rsp
        mov rax, qword[rdi + 16]
        xor ecx, ecx
        xor edx, edx
        align 16, 0x90
marble_LBB110_2:
        movsxd rcx, ecx
        mov dword[rax + rcx], esi
        mov r8d, dword[rdi + 8]
        imul r8d, dword[rdi + 4]
        inc rdx
        movsxd r8, r8d
        add ecx, 4
        cmp rdx, r8
        jl marble_LBB110_2
        pop rbp
marble_LBB110_4:
        ret
        align 4
marble_LCPI111_0:
        dd 0x41000000
marble_LCPI111_1:
        dd 0x3f000000
marble_LCPI111_2:
        dd 0x44898000
marble_LCPI111_3:
        dd 0x3f800000
marble_LCPI111_4:
        dd 0x44d48000
marble_LCPI111_5:
        dd 0x3f63126f
marble_LCPI111_6:
        dd 0xbeaa7efa
marble_LCPI111_7:
        dd 0x40800000
marble_LCPI111_15:
        dd 0x3f733333
marble_LCPI111_16:
        dd 0x3e99999a
marble_LCPI111_17:
        dd 0x3f4ccccd
marble_LCPI111_18:
        dd 0x3d4ccccd
marble_LCPI111_19:
        dd 0x43658000
        align 8
marble_LCPI111_8:
        dq 0xbfe0000000000000
marble_LCPI111_9:
        dq 0x3fd3333340000000
marble_LCPI111_11:
        dq 0x3f50624dd2f1a9fc
marble_LCPI111_12:
        dq 0x401e000000000000
marble_LCPI111_13:
        dd 0xbf800000
        dd 0x3f800000
marble_LCPI111_14:
        dq 0x3ff0000000000000
        align 16
marble_LCPI111_10:
        dq 0x8000000000000000
        dq 0x8000000000000000
        align 16, 0x90
game_textures_init_stage2:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov dword[rs_gen_reg+8], 6
        mov rax, 1125899906843136
        mov qword[rs_gen_reg], rax
        mov edi, 6291456
        call malloc
        mov qword[rs_gen_reg+16], rax
        mov edi, 1048576
        call malloc
        mov qword[rs_gen_reg+24], rax
        cmp dword[rs_gen_reg+4], 0
        jle marble_LBB111_3
        xor eax, eax
        xor ecx, ecx
        align 16, 0x90
marble_LBB111_2:
        mov rdx, qword[rs_gen_reg+24]
        cdqe
        mov byte[rdx + rax], 0
        mov rdx, qword[rs_gen_reg+24]
        mov byte[rdx + rax + 1], 0
        mov rdx, qword[rs_gen_reg+24]
        mov byte[rdx + rax + 2], 0
        mov rdx, qword[rs_gen_reg+24]
        mov byte[rdx + rax + 3], 0
        inc rcx
        movsxd rdx, dword[rs_gen_reg+4]
        add eax, 4
        cmp rcx, rdx
        jl marble_LBB111_2
marble_LBB111_3:
        xor ebx, ebx
        movss xmm0, dword[marble_LCPI111_0]
        movss xmm1, dword[marble_LCPI111_1]
        movss xmm2, dword[marble_LCPI111_2]
        xor edi, edi
        mov esi, 5
        call rs_gen_func_perlin
        movsxd rax, dword[rs_gen_reg]
        test rax, rax
        jle marble_LBB111_19
        mov rcx, qword[rs_gen_reg+16]
        movss xmm0, dword[rcx]
        lea rdx, [rax - 1]
        mov esi, eax
        and esi, 2147483646
        mov edi, 1
        movaps xmm1, xmm0
        jmp marble_LBB111_5
        align 16, 0x90
marble_LBB111_11:
        inc ebx
        add edi, eax
        cmp ebx, eax
        je marble_LBB111_12
marble_LBB111_5:
        test rdx, rdx
        je marble_LBB111_6
        mov r9d, edi
        xor r8d, r8d
        align 16, 0x90
marble_LBB111_8:
        lea r10d, [r9 - 1]
        movsxd r10, r10d
        movss xmm2, dword[rcx + 4*r10]
        maxss xmm1, xmm2
        minss xmm0, xmm2
        movsxd r9, r9d
        movss xmm2, dword[rcx + 4*r9]
        maxss xmm1, xmm2
        minss xmm0, xmm2
        add r8, 2
        add r9d, 2
        cmp rsi, r8
        jne marble_LBB111_8
        test al, 1
        je marble_LBB111_11
        jmp marble_LBB111_10
        align 16, 0x90
marble_LBB111_6:
        xor r8d, r8d
        test al, 1
        je marble_LBB111_11
marble_LBB111_10:
        mov r9d, ebx
        imul r9d, eax
        add r9d, r8d
        movsxd r8, r9d
        movss xmm2, dword[rcx + 4*r8]
        maxss xmm1, xmm2
        minss xmm0, xmm2
        jmp marble_LBB111_11
marble_LBB111_12:
        subss xmm1, xmm0
        movss xmm2, dword[marble_LCPI111_3]
        divss xmm2, xmm1
        mov esi, eax
        and esi, 2147483646
        xor edi, edi
        mov r8d, 1
        xorps xmm1, xmm1
        jmp marble_LBB111_13
        align 16, 0x90
marble_LBB111_18:
        inc edi
        add r8d, eax
        cmp edi, eax
        je marble_LBB111_19
marble_LBB111_13:
        mov r9d, 0
        test rdx, rdx
        je marble_LBB111_16
        mov r10d, r8d
        xor r9d, r9d
        align 16, 0x90
marble_LBB111_15:
        lea r11d, [r10 - 1]
        movsxd r11, r11d
        movss xmm3, dword[rcx + 4*r11]
        subss xmm3, xmm0
        mulss xmm3, xmm2
        addss xmm3, xmm1
        movss dword[rcx + 4*r11], xmm3
        movsxd r10, r10d
        movss xmm3, dword[rcx + 4*r10]
        subss xmm3, xmm0
        mulss xmm3, xmm2
        addss xmm3, xmm1
        movss dword[rcx + 4*r10], xmm3
        add r9, 2
        add r10d, 2
        cmp rsi, r9
        jne marble_LBB111_15
marble_LBB111_16:
        test al, 1
        je marble_LBB111_18
        mov r10d, edi
        imul r10d, eax
        add r10d, r9d
        movsxd r9, r10d
        movss xmm3, dword[rcx + 4*r9]
        subss xmm3, xmm0
        mulss xmm3, xmm2
        addss xmm3, xmm1
        movss dword[rcx + 4*r9], xmm3
        jmp marble_LBB111_18
marble_LBB111_19:
        movss xmm0, dword[marble_LCPI111_0]
        movss xmm1, dword[marble_LCPI111_1]
        movss xmm2, dword[marble_LCPI111_4]
        mov edi, 1
        mov esi, 5
        call rs_gen_func_perlin
        movsxd rax, dword[rs_gen_reg]
        test rax, rax
        jle marble_LBB111_35
        mov rcx, qword[rs_gen_reg+16]
        mov edx, dword[rs_gen_reg+4]
        movsxd rsi, edx
        movss xmm0, dword[rcx + 4*rsi]
        lea rsi, [rax - 1]
        mov edi, eax
        and edi, 2147483646
        xor r8d, r8d
        mov r9d, edx
        movaps xmm1, xmm0
        jmp marble_LBB111_21
        align 16, 0x90
marble_LBB111_27:
        inc r8d
        add r9d, eax
        cmp r8d, eax
        je marble_LBB111_28
marble_LBB111_21:
        test rsi, rsi
        je marble_LBB111_22
        mov r11d, r9d
        xor r10d, r10d
        align 16, 0x90
marble_LBB111_24:
        movsxd r11, r11d
        movss xmm2, dword[rcx + 4*r11]
        maxss xmm1, xmm2
        minss xmm0, xmm2
        lea ebx, [r11 + 1]
        movsxd rbx, ebx
        movss xmm2, dword[rcx + 4*rbx]
        maxss xmm1, xmm2
        minss xmm0, xmm2
        add r10, 2
        add r11d, 2
        cmp rdi, r10
        jne marble_LBB111_24
        test al, 1
        je marble_LBB111_27
        jmp marble_LBB111_26
        align 16, 0x90
marble_LBB111_22:
        xor r10d, r10d
        test al, 1
        je marble_LBB111_27
marble_LBB111_26:
        mov r11d, r8d
        imul r11d, eax
        add r11d, edx
        add r11d, r10d
        movsxd r10, r11d
        movss xmm2, dword[rcx + 4*r10]
        maxss xmm1, xmm2
        minss xmm0, xmm2
        jmp marble_LBB111_27
marble_LBB111_28:
        subss xmm1, xmm0
        movss xmm2, dword[marble_LCPI111_3]
        divss xmm2, xmm1
        mov edi, eax
        and edi, 2147483646
        xor r8d, r8d
        xorps xmm1, xmm1
        mov r9d, edx
        jmp marble_LBB111_29
        align 16, 0x90
marble_LBB111_34:
        inc r8d
        add r9d, eax
        cmp r8d, eax
        je marble_LBB111_35
marble_LBB111_29:
        mov r10d, 0
        test rsi, rsi
        je marble_LBB111_32
        mov r11d, r9d
        xor r10d, r10d
        align 16, 0x90
marble_LBB111_31:
        movsxd r11, r11d
        movss xmm3, dword[rcx + 4*r11]
        subss xmm3, xmm0
        mulss xmm3, xmm2
        addss xmm3, xmm1
        movss dword[rcx + 4*r11], xmm3
        lea ebx, [r11 + 1]
        movsxd rbx, ebx
        movss xmm3, dword[rcx + 4*rbx]
        subss xmm3, xmm0
        mulss xmm3, xmm2
        addss xmm3, xmm1
        movss dword[rcx + 4*rbx], xmm3
        add r10, 2
        add r11d, 2
        cmp rdi, r10
        jne marble_LBB111_31
marble_LBB111_32:
        test al, 1
        je marble_LBB111_34
        mov r11d, r8d
        imul r11d, eax
        add r11d, edx
        add r11d, r10d
        movsxd r10, r11d
        movss xmm3, dword[rcx + 4*r10]
        subss xmm3, xmm0
        mulss xmm3, xmm2
        addss xmm3, xmm1
        movss dword[rcx + 4*r10], xmm3
        jmp marble_LBB111_34
marble_LBB111_35:
        xor ebx, ebx
        movss xmm1, dword[marble_LCPI111_5]
        movss xmm2, dword[marble_LCPI111_6]
        movss xmm0, dword[marble_LCPI111_3]
        movss xmm5, dword[marble_LCPI111_7]
        xorpd xmm4, xmm4
        mov edi, 2
        mov esi, 1118
        mov edx, 50
        xor ecx, ecx
        movapd xmm3, xmm0
        call rs_gen_func_cell
        mov rdi, qword[rs_gen_reg+16]
        mov r8d, dword[rs_gen_reg+4]
        mov esi, dword[rs_gen_reg]
        test esi, esi
        jle marble_LBB111_55
        lea eax, [r8 + r8]
        movsxd rcx, eax
        movss xmm0, dword[rdi + 4*rcx]
        lea rcx, [rsi - 1]
        mov edx, esi
        and edx, 2147483646
        mov r9d, eax
        movaps xmm1, xmm0
        movss xmm3, dword[marble_LCPI111_1]
        jmp marble_LBB111_37
        align 16, 0x90
marble_LBB111_43:
        inc ebx
        add r9d, esi
        cmp ebx, esi
        je marble_LBB111_44
marble_LBB111_37:
        test rcx, rcx
        je marble_LBB111_38
        mov r11d, r9d
        xor r10d, r10d
        align 16, 0x90
marble_LBB111_40:
        movsxd r11, r11d
        movss xmm2, dword[rdi + 4*r11]
        maxss xmm1, xmm2
        minss xmm0, xmm2
        lea r14d, [r11 + 1]
        movsxd r14, r14d
        movss xmm2, dword[rdi + 4*r14]
        maxss xmm1, xmm2
        minss xmm0, xmm2
        add r10, 2
        add r11d, 2
        cmp rdx, r10
        jne marble_LBB111_40
        test sil, 1
        je marble_LBB111_43
        jmp marble_LBB111_42
        align 16, 0x90
marble_LBB111_38:
        xor r10d, r10d
        test sil, 1
        je marble_LBB111_43
marble_LBB111_42:
        mov r11d, ebx
        imul r11d, esi
        add r11d, eax
        add r11d, r10d
        movsxd r10, r11d
        movss xmm2, dword[rdi + 4*r10]
        maxss xmm1, xmm2
        minss xmm0, xmm2
        jmp marble_LBB111_43
marble_LBB111_44:
        subss xmm1, xmm0
        divss xmm3, xmm1
        mov edx, esi
        and edx, 2147483646
        xor r9d, r9d
        xorps xmm1, xmm1
        mov r10d, eax
        jmp marble_LBB111_45
        align 16, 0x90
marble_LBB111_50:
        inc r9d
        add r10d, esi
        cmp r9d, esi
        je marble_LBB111_51
marble_LBB111_45:
        mov r11d, 0
        test rcx, rcx
        je marble_LBB111_48
        mov ebx, r10d
        xor r11d, r11d
        align 16, 0x90
marble_LBB111_47:
        movsxd rbx, ebx
        movss xmm2, dword[rdi + 4*rbx]
        subss xmm2, xmm0
        mulss xmm2, xmm3
        addss xmm2, xmm1
        movss dword[rdi + 4*rbx], xmm2
        lea r14d, [rbx + 1]
        movsxd r14, r14d
        movss xmm2, dword[rdi + 4*r14]
        subss xmm2, xmm0
        mulss xmm2, xmm3
        addss xmm2, xmm1
        movss dword[rdi + 4*r14], xmm2
        add r11, 2
        add ebx, 2
        cmp rdx, r11
        jne marble_LBB111_47
marble_LBB111_48:
        test sil, 1
        je marble_LBB111_50
        mov ebx, r9d
        imul ebx, esi
        add ebx, eax
        add ebx, r11d
        movsxd r11, ebx
        movss xmm2, dword[rdi + 4*r11]
        subss xmm2, xmm0
        mulss xmm2, xmm3
        addss xmm2, xmm1
        movss dword[rdi + 4*r11], xmm2
        jmp marble_LBB111_50
marble_LBB111_51:
        mov r9, qword[rs_gen_reg+16]
        mov r10d, dword[rs_gen_reg+4]
        xorps xmm0, xmm0
        cvtsi2sd xmm0, esi
        lea r11d, [r10 + r10]
        lea ebx, [r10 + 2*r10]
        xor r14d, r14d
        movsd xmm1, qword[marble_LCPI111_8]
        movsd xmm2, qword[marble_LCPI111_9]
        xor r15d, r15d
        align 16, 0x90
marble_LBB111_52:
        xorps xmm3, xmm3
        cvtsi2ss xmm3, r15d
        cvtss2sd xmm3, xmm3
        xor r12d, r12d
        align 16, 0x90
marble_LBB111_53:
        xorps xmm4, xmm4
        cvtsi2ss xmm4, r12d
        lea eax, [r14 + r12]
        cdqe
        cvtss2sd xmm4, xmm4
        movss xmm5, dword[r9 + 4*rax]
        cvtss2sd xmm5, xmm5
        addsd xmm5, xmm1
        mulsd xmm5, xmm2
        lea eax, [r10 + r12]
        cdqe
        mulsd xmm5, xmm0
        movss xmm6, dword[r9 + 4*rax]
        cvtss2sd xmm6, xmm6
        addsd xmm5, xmm4
        addsd xmm6, xmm1
        mulsd xmm6, xmm2
        cvttsd2si eax, xmm5
        mulsd xmm6, xmm0
        addsd xmm6, xmm3
        cvttsd2si r13d, xmm6
        movzx eax, ax
        xor edx, edx
        div esi
        mov ecx, edx
        movzx eax, r13w
        xor edx, edx
        div esi
        imul edx, esi
        add ecx, r11d
        add ecx, edx
        movsxd rax, ecx
        movss xmm4, dword[r9 + 4*rax]
        lea eax, [rbx + r12]
        cdqe
        movss dword[r9 + 4*rax], xmm4
        inc r12
        cmp rsi, r12
        jne marble_LBB111_53
        inc r15d
        add rbx, rsi
        add r10, rsi
        add r14, rsi
        cmp r15d, esi
        jne marble_LBB111_52
marble_LBB111_55:
        test r8d, r8d
        movss xmm3, dword[marble_LCPI111_3]
        jle marble_LBB111_63
        xor ebx, ebx
        xorps xmm2, xmm2
        movsd xmm4, qword[marble_LCPI111_11]
        lea r14, [marble_LCPI111_13]
        movsd xmm5, qword[marble_LCPI111_14]
        jmp marble_LBB111_57
        align 16, 0x90
marble_LBB111_61:
        xor ecx, ecx
        ucomiss xmm6, xmm2
        setae cl
        movss xmm1, dword[r14 + 4*rcx]
        cvtss2sd xmm1, xmm1
        mulsd xmm1, xmm0
        xorps xmm0, xmm0
        cvtsd2ss xmm0, xmm1
        cvtss2sd xmm0, xmm0
        addsd xmm0, xmm5
        movapd xmm1, xmm5
        divsd xmm1, xmm0
        xorps xmm0, xmm0
        cvtsd2ss xmm0, xmm1
        movss dword[rdi + 4*rax], xmm0
        inc ebx
        cmp ebx, r8d
        jge marble_LBB111_62
marble_LBB111_57:
        lea eax, [r8 + 2*r8]
        add eax, ebx
        cdqe
        movss xmm6, dword[rdi + 4*rax]
        xorps xmm1, xmm1
        cvtss2sd xmm1, xmm6
        ucomiss xmm6, xmm2
        ja marble_LBB111_59
        xorps xmm1, dqword[marble_LCPI111_10]
marble_LBB111_59:
        xorpd xmm0, xmm0
        ucomisd xmm4, xmm1
        ja marble_LBB111_61
        movapd xmm0, xmm1
        movss dword[rbp - 44], xmm6
        call marble_log
        mulsd xmm0, qword[marble_LCPI111_12]
        call exp
        movss xmm6, dword[rbp - 44]
        movsd xmm5, qword[marble_LCPI111_14]
        movsd xmm4, qword[marble_LCPI111_11]
        xorps xmm2, xmm2
        movss xmm3, dword[marble_LCPI111_3]
        mov rdi, qword[rs_gen_reg+16]
        mov r8d, dword[rs_gen_reg+4]
        lea eax, [r8 + 2*r8]
        add eax, ebx
        cdqe
        jmp marble_LBB111_61
marble_LBB111_62:
        mov esi, dword[rs_gen_reg]
marble_LBB111_63:
        test esi, esi
        jle marble_LBB111_79
        mov rax, qword[rs_gen_reg+16]
        mov ecx, dword[rs_gen_reg+4]
        lea ecx, [rcx + 2*rcx]
        movsxd rdx, ecx
        movss xmm0, dword[rax + 4*rdx]
        mov edx, esi
        lea rdi, [rdx - 1]
        mov r8d, edx
        and r8d, 2147483646
        xor r9d, r9d
        mov r10d, ecx
        movaps xmm1, xmm0
        jmp marble_LBB111_65
        align 16, 0x90
marble_LBB111_71:
        inc r9d
        add r10d, esi
        cmp r9d, esi
        je marble_LBB111_72
marble_LBB111_65:
        test rdi, rdi
        je marble_LBB111_66
        mov ebx, r10d
        xor r11d, r11d
        align 16, 0x90
marble_LBB111_68:
        movsxd rbx, ebx
        movss xmm2, dword[rax + 4*rbx]
        maxss xmm1, xmm2
        minss xmm0, xmm2
        lea r14d, [rbx + 1]
        movsxd r14, r14d
        movss xmm2, dword[rax + 4*r14]
        maxss xmm1, xmm2
        minss xmm0, xmm2
        add r11, 2
        add ebx, 2
        cmp r8, r11
        jne marble_LBB111_68
        test dl, 1
        je marble_LBB111_71
        jmp marble_LBB111_70
        align 16, 0x90
marble_LBB111_66:
        xor r11d, r11d
        test dl, 1
        je marble_LBB111_71
marble_LBB111_70:
        mov ebx, r9d
        imul ebx, esi
        add ebx, ecx
        add ebx, r11d
        movsxd r11, ebx
        movss xmm2, dword[rax + 4*r11]
        maxss xmm1, xmm2
        minss xmm0, xmm2
        jmp marble_LBB111_71
marble_LBB111_72:
        subss xmm1, xmm0
        divss xmm3, xmm1
        mov r8d, edx
        and r8d, 2147483646
        xor r9d, r9d
        xorps xmm1, xmm1
        mov r10d, ecx
        jmp marble_LBB111_73
        align 16, 0x90
marble_LBB111_78:
        inc r9d
        add r10d, esi
        cmp r9d, esi
        je marble_LBB111_79
marble_LBB111_73:
        mov r11d, 0
        test rdi, rdi
        je marble_LBB111_76
        mov ebx, r10d
        xor r11d, r11d
        align 16, 0x90
marble_LBB111_75:
        movsxd rbx, ebx
        movss xmm2, dword[rax + 4*rbx]
        subss xmm2, xmm0
        mulss xmm2, xmm3
        addss xmm2, xmm1
        movss dword[rax + 4*rbx], xmm2
        lea r14d, [rbx + 1]
        movsxd r14, r14d
        movss xmm2, dword[rax + 4*r14]
        subss xmm2, xmm0
        mulss xmm2, xmm3
        addss xmm2, xmm1
        movss dword[rax + 4*r14], xmm2
        add r11, 2
        add ebx, 2
        cmp r8, r11
        jne marble_LBB111_75
marble_LBB111_76:
        test dl, 1
        je marble_LBB111_78
        mov ebx, r9d
        imul ebx, esi
        add ebx, ecx
        add ebx, r11d
        movsxd r11, ebx
        movss xmm2, dword[rax + 4*r11]
        subss xmm2, xmm0
        mulss xmm2, xmm3
        addss xmm2, xmm1
        movss dword[rax + 4*r11], xmm2
        jmp marble_LBB111_78
marble_LBB111_79:
        movaps xmm0, dqword[marble_L__const_game_textures_init_stage2_c]
        movaps dqword[rbp - 64], xmm0
        xor ebx, ebx
        lea rcx, [rbp - 64]
        movss xmm0, dword[marble_LCPI111_3]
        movss xmm3, dword[marble_LCPI111_15]
        movss xmm1, dword[marble_LCPI111_16]
        xorps xmm2, xmm2
        xorpd xmm4, xmm4
        mov edi, 4
        xor esi, esi
        mov edx, 4
        movaps xmm5, xmm1
        call rs_gen_func_cell
        movss xmm3, dword[marble_LCPI111_3]
        mov rcx, qword[rs_gen_reg+16]
        mov eax, dword[rs_gen_reg+4]
        lea edx, [4*rax]
        movsxd rsi, dword[rs_gen_reg]
        test rsi, rsi
        jle marble_LBB111_95
        movsxd rdi, edx
        movss xmm0, dword[rcx + 4*rdi]
        lea rdi, [rsi - 1]
        mov r8d, esi
        and r8d, 2147483646
        mov r9d, edx
        movaps xmm1, xmm0
        jmp marble_LBB111_81
        align 16, 0x90
marble_LBB111_87:
        inc ebx
        add r9d, esi
        cmp ebx, esi
        je marble_LBB111_88
marble_LBB111_81:
        test rdi, rdi
        je marble_LBB111_82
        mov r11d, r9d
        xor r10d, r10d
        align 16, 0x90
marble_LBB111_84:
        movsxd r11, r11d
        movss xmm2, dword[rcx + 4*r11]
        maxss xmm1, xmm2
        minss xmm0, xmm2
        lea r14d, [r11 + 1]
        movsxd r14, r14d
        movss xmm2, dword[rcx + 4*r14]
        maxss xmm1, xmm2
        minss xmm0, xmm2
        add r10, 2
        add r11d, 2
        cmp r8, r10
        jne marble_LBB111_84
        test sil, 1
        je marble_LBB111_87
        jmp marble_LBB111_86
        align 16, 0x90
marble_LBB111_82:
        xor r10d, r10d
        test sil, 1
        je marble_LBB111_87
marble_LBB111_86:
        mov r11d, ebx
        imul r11d, esi
        add r11d, edx
        add r11d, r10d
        movsxd r10, r11d
        movss xmm2, dword[rcx + 4*r10]
        maxss xmm1, xmm2
        minss xmm0, xmm2
        jmp marble_LBB111_87
marble_LBB111_88:
        subss xmm1, xmm0
        divss xmm3, xmm1
        mov r8d, esi
        and r8d, 2147483646
        xor r9d, r9d
        xorps xmm1, xmm1
        mov r10d, edx
        jmp marble_LBB111_89
        align 16, 0x90
marble_LBB111_94:
        inc r9d
        add r10d, esi
        cmp r9d, esi
        je marble_LBB111_95
marble_LBB111_89:
        mov r11d, 0
        test rdi, rdi
        je marble_LBB111_92
        mov ebx, r10d
        xor r11d, r11d
        align 16, 0x90
marble_LBB111_91:
        movsxd rbx, ebx
        movss xmm2, dword[rcx + 4*rbx]
        subss xmm2, xmm0
        mulss xmm2, xmm3
        addss xmm2, xmm1
        movss dword[rcx + 4*rbx], xmm2
        lea r14d, [rbx + 1]
        movsxd r14, r14d
        movss xmm2, dword[rcx + 4*r14]
        subss xmm2, xmm0
        mulss xmm2, xmm3
        addss xmm2, xmm1
        movss dword[rcx + 4*r14], xmm2
        add r11, 2
        add ebx, 2
        cmp r8, r11
        jne marble_LBB111_91
marble_LBB111_92:
        test sil, 1
        je marble_LBB111_94
        mov ebx, r9d
        imul ebx, esi
        add ebx, edx
        add ebx, r11d
        movsxd r11, ebx
        movss xmm2, dword[rcx + 4*r11]
        subss xmm2, xmm0
        mulss xmm2, xmm3
        addss xmm2, xmm1
        movss dword[rcx + 4*r11], xmm2
        jmp marble_LBB111_94
marble_LBB111_95:
        test eax, eax
        jle marble_LBB111_114
        lea esi, [rax + 2*rax]
        mov r8, rax
        dec r8
        je marble_LBB111_97
        mov r9d, eax
        and r9d, 2147483646
        xor edi, edi
        mov r10d, esi
        mov r11d, edx
        movss xmm3, dword[marble_LCPI111_15]
        align 16, 0x90
marble_LBB111_99:
        movsxd r11, r11d
        movss xmm0, dword[rcx + 4*r11]
        movsxd r10, r10d
        mulss xmm0, dword[rcx + 4*r10]
        movss dword[rcx + 4*r11], xmm0
        lea ebx, [r11 + 1]
        movsxd rbx, ebx
        movss xmm0, dword[rcx + 4*rbx]
        lea r14d, [r10 + 1]
        movsxd r14, r14d
        mulss xmm0, dword[rcx + 4*r14]
        movss dword[rcx + 4*rbx], xmm0
        add rdi, 2
        add r11d, 2
        add r10d, 2
        cmp r9, rdi
        jne marble_LBB111_99
        test al, 1
        je marble_LBB111_102
marble_LBB111_101:
        lea r9d, [rdx + rdi]
        movsxd r9, r9d
        movss xmm0, dword[rcx + 4*r9]
        add edi, esi
        movsxd rdi, edi
        mulss xmm0, dword[rcx + 4*rdi]
        movss dword[rcx + 4*r9], xmm0
marble_LBB111_102:
        mov rdi, 4294967296
        test r8, r8
        je marble_LBB111_103
        mov r9d, eax
        and r9d, 2147483646
        xor r10d, r10d
        movss xmm0, dword[marble_LCPI111_17]
        xorps xmm1, xmm1
        mov r11, 8589934592
        mov ebx, edx
        xor r8d, r8d
        align 16, 0x90
marble_LBB111_105:
        movsxd rbx, ebx
        movss xmm2, dword[rcx + 4*rbx]
        mulss xmm2, xmm0
        addss xmm2, xmm1
        mov r14, r10
        sar r14, 30
        movss dword[rcx + r14], xmm2
        lea r14d, [rbx + 1]
        movsxd r14, r14d
        movss xmm2, dword[rcx + 4*r14]
        mulss xmm2, xmm0
        addss xmm2, xmm1
        lea r14, [r10 + rdi]
        sar r14, 30
        movss dword[rcx + r14], xmm2
        add r8, 2
        add ebx, 2
        add r10, r11
        cmp r9, r8
        jne marble_LBB111_105
        test al, 1
        je marble_LBB111_108
marble_LBB111_107:
        lea r9d, [rdx + r8]
        movsxd r9, r9d
        movss xmm0, dword[rcx + 4*r9]
        mulss xmm0, dword[marble_LCPI111_17]
        xorps xmm1, xmm1
        addss xmm1, xmm0
        movsxd r8, r8d
        movss dword[rcx + 4*r8], xmm1
marble_LBB111_108:
        mov edx, edx
        xor r8d, r8d
        movss xmm0, dword[marble_LCPI111_18]
        xor r9d, r9d
        align 16, 0x90
marble_LBB111_109:
        lea r10d, [rdx + r9]
        movsxd r10, r10d
        movss xmm1, dword[rcx + 4*r10]
        mulss xmm1, xmm3
        lea r10d, [rax + r9]
        movsxd r10, r10d
        movss xmm2, dword[rcx + 4*r10]
        mulss xmm2, xmm0
        addss xmm2, xmm1
        mov r10, r8
        sar r10, 30
        movss dword[rcx + r10], xmm2
        inc r9
        add r8, rdi
        cmp rax, r9
        jne marble_LBB111_109
        lea edi, [rax + rax]
        mov esi, esi
        xor r8d, r8d
        align 16, 0x90
marble_LBB111_111:
        lea r9d, [rdx + r8]
        movsxd r9, r9d
        movss xmm1, dword[rcx + 4*r9]
        mulss xmm1, xmm3
        lea r9d, [rdi + r8]
        movsxd r9, r9d
        movss xmm2, dword[rcx + 4*r9]
        mulss xmm2, xmm0
        addss xmm2, xmm1
        lea r9d, [rsi + r8]
        movsxd r9, r9d
        movss dword[rcx + 4*r9], xmm2
        inc r8
        cmp rax, r8
        jne marble_LBB111_111
        xor ecx, ecx
        movss xmm0, dword[marble_LCPI111_19]
        xor edx, edx
        align 16, 0x90
marble_LBB111_113:
        mov rsi, qword[rs_gen_reg+16]
        lea eax, [rdx + 4*rax]
        cdqe
        movss xmm1, dword[rsi + 4*rax]
        mulss xmm1, xmm0
        mov rsi, qword[rs_gen_reg+24]
        movsxd rax, ecx
        movzx edi, byte[rsi + rax]
        xorps xmm2, xmm2
        cvtsi2ss xmm2, edi
        addss xmm2, xmm1
        cvttss2si edi, xmm2
        mov byte[rsi + rax], dil
        mov rsi, qword[rs_gen_reg+16]
        movss xmm1, dword[rsi + rcx]
        mulss xmm1, xmm0
        mov rsi, qword[rs_gen_reg+24]
        movzx edi, byte[rsi + rax + 1]
        xorps xmm2, xmm2
        cvtsi2ss xmm2, edi
        addss xmm2, xmm1
        cvttss2si edi, xmm2
        mov byte[rsi + rax + 1], dil
        mov rsi, qword[rs_gen_reg+16]
        mov edi, dword[rs_gen_reg+4]
        lea edi, [rdi + 2*rdi]
        add edi, edx
        movsxd rdi, edi
        movss xmm1, dword[rsi + 4*rdi]
        mulss xmm1, xmm0
        mov rsi, qword[rs_gen_reg+24]
        movzx edi, byte[rsi + rax + 2]
        xorps xmm2, xmm2
        cvtsi2ss xmm2, edi
        addss xmm2, xmm1
        cvttss2si edi, xmm2
        mov byte[rsi + rax + 2], dil
        mov rsi, qword[rs_gen_reg+24]
        dec byte[rsi + rax + 3]
        inc rdx
        movsxd rax, dword[rs_gen_reg+4]
        add rcx, 4
        cmp rdx, rax
        jl marble_LBB111_113
marble_LBB111_114:
        mov rdi, qword[game+56]
        mov rsi, qword[rs_gen_reg+24]
        mov edx, 1048576
        call memcpy
        mov rax, qword[rs_gen_reg+16]
        test rax, rax
        je marble_LBB111_116
        mov dword[rax - 4], 0
marble_LBB111_116:
        mov rax, qword[rs_gen_reg+24]
        test rax, rax
        je marble_LBB111_118
        mov dword[rax - 4], 0
marble_LBB111_118:
        lea rdi, [game+64]
        lea rsi, [game+40]
        mov edx, 256
        mov ecx, 256
        mov r8d, 65536
        call texture_draw
        mov esi, dword[game+72]
        cmp esi, 453
        mov eax, 453
        cmovl eax, esi
        add eax, -123
        test eax, eax
        jle marble_LBB111_125
        mov rcx, qword[game+80]
        mov edx, 492
        cmp esi, 124
        je marble_LBB111_123
        mov esi, eax
        and esi, 2147483646
        mov edx, 496
        align 16, 0x90
marble_LBB111_121:
        lea edi, [rdx - 4]
        imul edi, dword[game+68]
        add edi, 124
        movsxd rdi, edi
        mov dword[rcx + rdi], -12566432
        mov edi, dword[game+68]
        imul edi, edx
        add edi, 124
        movsxd rdi, edi
        mov dword[rcx + rdi], -12566432
        add edx, 8
        add esi, -2
        jne marble_LBB111_121
        add edx, -4
marble_LBB111_123:
        test al, 1
        je marble_LBB111_125
        imul edx, dword[game+68]
        add edx, 124
        movsxd rax, edx
        mov dword[rcx + rax], -12566432
marble_LBB111_125:
        mov edx, dword[game+68]
        cmp edx, 481
        mov ecx, 481
        cmovl ecx, edx
        add ecx, -31
        test ecx, ecx
        jle marble_LBB111_131
        mov rax, qword[game+80]
        mov r8d, 31
        cmp edx, 32
        je marble_LBB111_129
        mov edx, ecx
        and edx, 2147483646
        neg edx
        mov edi, 31
        mov esi, 128
        align 16, 0x90
marble_LBB111_128:
        imul r8d, dword[game+68], 492
        add r8d, esi
        add r8d, -4
        movsxd r8, r8d
        mov dword[rax + r8], -12566432
        imul r8d, dword[game+68], 492
        add r8d, esi
        movsxd r8, r8d
        mov dword[rax + r8], -12566432
        add esi, 8
        mov r8d, edi
        add r8d, 2
        lea r9d, [rdx + rdi]
        add r9d, 2
        mov edi, r8d
        cmp r9d, 31
        jne marble_LBB111_128
marble_LBB111_129:
        test cl, 1
        je marble_LBB111_131
        imul ecx, dword[game+68], 123
        add r8d, ecx
        shl r8d, 2
        movsxd rcx, r8d
        mov dword[rax + rcx], -12566432
marble_LBB111_131:
        mov edi, dword[game+72]
        cmp edi, 452
        mov ecx, 452
        cmovl ecx, edi
        lea esi, [rcx - 124]
        test esi, esi
        jle marble_LBB111_138
        mov rax, qword[game+80]
        mov edx, 496
        cmp edi, 125
        je marble_LBB111_136
        and esi, 2147483646
        mov edx, 500
        align 16, 0x90
marble_LBB111_134:
        lea edi, [rdx - 4]
        imul edi, dword[game+68]
        sub edi, -128
        movsxd rdi, edi
        mov dword[rax + rdi], -10461056
        mov edi, dword[game+68]
        imul edi, edx
        sub edi, -128
        movsxd rdi, edi
        mov dword[rax + rdi], -10461056
        add edx, 8
        add esi, -2
        jne marble_LBB111_134
        add edx, -4
marble_LBB111_136:
        test cl, 1
        je marble_LBB111_138
        imul edx, dword[game+68]
        sub edx, -128
        movsxd rcx, edx
        mov dword[rax + rcx], -10461056
marble_LBB111_138:
        mov esi, dword[game+68]
        cmp esi, 480
        mov ecx, 480
        cmovl ecx, esi
        lea edx, [rcx - 32]
        test edx, edx
        jle marble_LBB111_144
        mov rax, qword[game+80]
        mov r8d, 32
        cmp esi, 33
        je marble_LBB111_142
        and edx, 2147483646
        neg edx
        mov edi, 32
        mov esi, 132
        align 16, 0x90
marble_LBB111_141:
        imul r8d, dword[game+68], 496
        add r8d, esi
        add r8d, -4
        movsxd r8, r8d
        mov dword[rax + r8], -10461056
        imul r8d, dword[game+68], 496
        add r8d, esi
        movsxd r8, r8d
        mov dword[rax + r8], -10461056
        add esi, 8
        mov r8d, edi
        add r8d, 2
        lea r9d, [rdx + rdi]
        add r9d, 2
        mov edi, r8d
        cmp r9d, 32
        jne marble_LBB111_141
marble_LBB111_142:
        test cl, 1
        je marble_LBB111_144
        imul ecx, dword[game+68], 124
        add r8d, ecx
        shl r8d, 2
        movsxd rcx, r8d
        mov dword[rax + rcx], -10461056
marble_LBB111_144:
        mov edi, dword[game+72]
        cmp edi, 452
        mov ecx, 452
        cmovl ecx, edi
        lea esi, [rcx - 124]
        test esi, esi
        jle marble_LBB111_151
        mov rax, qword[game+80]
        mov edx, 496
        cmp edi, 125
        je marble_LBB111_149
        and esi, 2147483646
        mov edx, 500
        align 16, 0x90
marble_LBB111_147:
        lea edi, [rdx - 4]
        imul edi, dword[game+68]
        add edi, 1920
        movsxd rdi, edi
        mov dword[rax + rdi], -4144960
        mov edi, dword[game+68]
        imul edi, edx
        add edi, 1920
        movsxd rdi, edi
        mov dword[rax + rdi], -4144960
        add edx, 8
        add esi, -2
        jne marble_LBB111_147
        add edx, -4
marble_LBB111_149:
        test cl, 1
        je marble_LBB111_151
        imul edx, dword[game+68]
        add edx, 1920
        movsxd rcx, edx
        mov dword[rax + rcx], -4144960
marble_LBB111_151:
        mov esi, dword[game+68]
        cmp esi, 481
        mov ecx, 481
        cmovl ecx, esi
        lea edx, [rcx - 32]
        test edx, edx
        jle marble_LBB111_157
        mov rax, qword[game+80]
        mov r8d, 32
        cmp esi, 33
        je marble_LBB111_155
        and edx, 2147483646
        neg edx
        mov edi, 32
        mov esi, 132
        align 16, 0x90
marble_LBB111_154:
        imul r8d, dword[game+68], 1808
        add r8d, esi
        add r8d, -4
        movsxd r8, r8d
        mov dword[rax + r8], -4144960
        imul r8d, dword[game+68], 1808
        add r8d, esi
        movsxd r8, r8d
        mov dword[rax + r8], -4144960
        add esi, 8
        mov r8d, edi
        add r8d, 2
        lea r9d, [rdx + rdi]
        add r9d, 2
        mov edi, r8d
        cmp r9d, 32
        jne marble_LBB111_154
marble_LBB111_155:
        test cl, 1
        je marble_LBB111_157
        imul ecx, dword[game+68], 452
        add r8d, ecx
        shl r8d, 2
        movsxd rcx, r8d
        mov dword[rax + rcx], -4144960
marble_LBB111_157:
        mov esi, dword[game+72]
        cmp esi, 453
        mov eax, 453
        cmovl eax, esi
        add eax, -123
        test eax, eax
        jle marble_LBB111_164
        mov rcx, qword[game+80]
        mov edx, 492
        cmp esi, 124
        je marble_LBB111_162
        mov esi, eax
        and esi, 2147483646
        mov edx, 496
        align 16, 0x90
marble_LBB111_160:
        lea edi, [rdx - 4]
        imul edi, dword[game+68]
        add edi, 1924
        movsxd rdi, edi
        mov dword[rcx + rdi], -2039584
        mov edi, dword[game+68]
        imul edi, edx
        add edi, 1924
        movsxd rdi, edi
        mov dword[rcx + rdi], -2039584
        add edx, 8
        add esi, -2
        jne marble_LBB111_160
        add edx, -4
marble_LBB111_162:
        test al, 1
        je marble_LBB111_164
        imul edx, dword[game+68]
        add edx, 1924
        movsxd rax, edx
        mov dword[rcx + rax], -2039584
marble_LBB111_164:
        mov edx, dword[game+68]
        cmp edx, 482
        mov ecx, 482
        cmovl ecx, edx
        add ecx, -31
        test ecx, ecx
        jle marble_LBB111_170
        mov rax, qword[game+80]
        mov r8d, 31
        cmp edx, 32
        je marble_LBB111_168
        mov edx, ecx
        and edx, 2147483646
        neg edx
        mov edi, 31
        mov esi, 128
        align 16, 0x90
marble_LBB111_167:
        imul r8d, dword[game+68], 1812
        add r8d, esi
        add r8d, -4
        movsxd r8, r8d
        mov dword[rax + r8], -2039584
        imul r8d, dword[game+68], 1812
        add r8d, esi
        movsxd r8, r8d
        mov dword[rax + r8], -2039584
        add esi, 8
        mov r8d, edi
        add r8d, 2
        lea r9d, [rdx + rdi]
        add r9d, 2
        mov edi, r8d
        cmp r9d, 31
        jne marble_LBB111_167
marble_LBB111_168:
        test cl, 1
        je marble_LBB111_170
        imul ecx, dword[game+68], 453
        add r8d, ecx
        shl r8d, 2
        movsxd rcx, r8d
        mov dword[rax + rcx], -2039584
marble_LBB111_170:
        lea rdi, [game+64]
        lea rsi, [game+88]
        mov edx, 33
        mov ecx, 125
        mov r8d, 2
        call texture_draw
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
marble_LBB111_97:
        xor edi, edi
        movss xmm3, dword[marble_LCPI111_15]
        test al, 1
        jne marble_LBB111_101
        jmp marble_LBB111_102
marble_LBB111_103:
        xor r8d, r8d
        test al, 1
        jne marble_LBB111_107
        jmp marble_LBB111_108
        align 16, 0x90
texture_draw_vline:
        lea r10d, [rcx + rdx]
        mov r9d, dword[rdi + 8]
        mov eax, r9d
        sub eax, edx
        cmp r10d, r9d
        cmovl eax, ecx
        test eax, eax
        jle marble_LBB112_7
        push rbp
        mov rbp, rsp
        push rbx
        cmp r9d, r10d
        cmovl r10d, r9d
        mov rcx, qword[rdi + 16]
        lea r11d, [rdx + 1]
        xor r9d, r9d
        cmp r10d, r11d
        je marble_LBB112_4
        mov r10d, eax
        and r10d, 2147483646
        xor r9d, r9d
        mov r11d, edx
        align 16, 0x90
marble_LBB112_3:
        mov ebx, dword[rdi + 4]
        imul ebx, r11d
        add ebx, esi
        shl ebx, 2
        movsxd rbx, ebx
        mov dword[rcx + rbx], r8d
        lea ebx, [r11 + 1]
        imul ebx, dword[rdi + 4]
        add ebx, esi
        shl ebx, 2
        movsxd rbx, ebx
        mov dword[rcx + rbx], r8d
        add r9d, 2
        add r11d, 2
        cmp r10d, r9d
        jne marble_LBB112_3
marble_LBB112_4:
        test al, 1
        je marble_LBB112_6
        add r9d, edx
        imul r9d, dword[rdi + 4]
        add r9d, esi
        shl r9d, 2
        movsxd rax, r9d
        mov dword[rcx + rax], r8d
marble_LBB112_6:
        pop rbx
        pop rbp
marble_LBB112_7:
        ret
        align 16, 0x90
texture_draw_hline:
        lea r10d, [rcx + rsi]
        mov r9d, dword[rdi + 4]
        mov eax, r9d
        sub eax, esi
        cmp r10d, r9d
        cmovl eax, ecx
        test eax, eax
        jle marble_LBB113_8
        push rbp
        mov rbp, rsp
        push rbx
        cmp r9d, r10d
        cmovl r10d, r9d
        mov rcx, qword[rdi + 16]
        lea r11d, [rsi + 1]
        xor r9d, r9d
        cmp r10d, r11d
        je marble_LBB113_5
        mov r10d, eax
        and r10d, 2147483646
        neg r10d
        xor r9d, r9d
        mov r11d, esi
        align 16, 0x90
marble_LBB113_3:
        mov ebx, dword[rdi + 4]
        imul ebx, edx
        add ebx, r11d
        shl ebx, 2
        movsxd rbx, ebx
        mov dword[rcx + rbx], r8d
        mov ebx, dword[rdi + 4]
        imul ebx, edx
        add ebx, r11d
        lea ebx, [4*rbx + 4]
        movsxd rbx, ebx
        mov dword[rcx + rbx], r8d
        add r11d, 2
        add r9d, -2
        cmp r10d, r9d
        jne marble_LBB113_3
        neg r9d
marble_LBB113_5:
        test al, 1
        je marble_LBB113_7
        imul edx, dword[rdi + 4]
        add r9d, esi
        add r9d, edx
        shl r9d, 2
        movsxd rax, r9d
        mov dword[rcx + rax], r8d
marble_LBB113_7:
        pop rbx
        pop rbp
marble_LBB113_8:
        ret
        align 16, 0x90
game_textures_free:
        push rbp
        mov rbp, rsp
        mov rax, qword[game+24]
        test rax, rax
        je marble_LBB114_2
        mov dword[rax - 4], 0
marble_LBB114_2:
        mov rax, qword[game+176]
        test rax, rax
        je marble_LBB114_4
        mov dword[rax - 4], 0
marble_LBB114_4:
        mov dword[game+160], 0
        mov rax, qword[game+200]
        test rax, rax
        je marble_LBB114_6
        mov dword[rax - 4], 0
marble_LBB114_6:
        mov dword[game+184], 0
        mov rax, qword[game+224]
        test rax, rax
        je marble_LBB114_8
        mov dword[rax - 4], 0
marble_LBB114_8:
        mov dword[game+208], 0
        mov rax, qword[game+248]
        test rax, rax
        je marble_LBB114_10
        mov dword[rax - 4], 0
marble_LBB114_10:
        mov dword[game+232], 0
        mov rax, qword[game+272]
        test rax, rax
        je marble_LBB114_12
        mov dword[rax - 4], 0
marble_LBB114_12:
        mov dword[game+256], 0
        mov rax, qword[game+296]
        test rax, rax
        je marble_LBB114_14
        mov dword[rax - 4], 0
marble_LBB114_14:
        mov dword[game+280], 0
        mov rax, qword[game+320]
        test rax, rax
        je marble_LBB114_16
        mov dword[rax - 4], 0
marble_LBB114_16:
        mov dword[game+304], 0
        mov rax, qword[game+368]
        test rax, rax
        je marble_LBB114_18
        mov dword[rax - 4], 0
marble_LBB114_18:
        mov dword[game+352], 0
        mov rax, qword[game+392]
        test rax, rax
        je marble_LBB114_20
        mov dword[rax - 4], 0
marble_LBB114_20:
        mov dword[game+376], 0
        mov rax, qword[game+416]
        test rax, rax
        je marble_LBB114_22
        mov dword[rax - 4], 0
marble_LBB114_22:
        mov dword[game+400], 0
        mov rax, qword[game+440]
        test rax, rax
        je marble_LBB114_24
        mov dword[rax - 4], 0
marble_LBB114_24:
        mov dword[game+424], 0
        mov rax, qword[game+464]
        test rax, rax
        je marble_LBB114_26
        mov dword[rax - 4], 0
marble_LBB114_26:
        mov dword[game+448], 0
        mov rax, qword[game+488]
        test rax, rax
        je marble_LBB114_28
        mov dword[rax - 4], 0
marble_LBB114_28:
        mov dword[game+472], 0
        mov rax, qword[game+512]
        test rax, rax
        je marble_LBB114_30
        mov dword[rax - 4], 0
marble_LBB114_30:
        mov dword[game+496], 0
        mov rax, qword[game+536]
        test rax, rax
        je marble_LBB114_32
        mov dword[rax - 4], 0
marble_LBB114_32:
        mov dword[game+520], 0
        mov rax, qword[game+560]
        test rax, rax
        je marble_LBB114_34
        mov dword[rax - 4], 0
marble_LBB114_34:
        mov dword[game+544], 0
        mov rax, qword[game+584]
        test rax, rax
        je marble_LBB114_36
        mov dword[rax - 4], 0
marble_LBB114_36:
        mov dword[game+568], 0
        mov rax, qword[game+16]
        test rax, rax
        je marble_LBB114_38
        mov dword[rax - 4], 0
marble_LBB114_38:
        mov dword[game], 0
        mov rax, qword[game+128]
        test rax, rax
        je marble_LBB114_40
        mov dword[rax - 4], 0
marble_LBB114_40:
        mov dword[game+112], 0
        mov rax, qword[game+152]
        test rax, rax
        je marble_LBB114_42
        mov dword[rax - 4], 0
marble_LBB114_42:
        mov dword[game+136], 0
        mov rax, qword[game+56]
        test rax, rax
        je marble_LBB114_44
        mov dword[rax - 4], 0
marble_LBB114_44:
        mov dword[game+40], 0
        mov rax, qword[game+80]
        test rax, rax
        je marble_LBB114_46
        mov dword[rax - 4], 0
marble_LBB114_46:
        mov dword[game+64], 0
        pop rbp
        ret
        align 16, 0x90
clamp_byte:
        push rbp
        mov rbp, rsp
        mov ecx, edi
        shr ecx, 31
        inc ecx
        imul ecx, edi
        cmp ecx, 255
        mov eax, 255
        cmovl eax, ecx
        pop rbp
        ret
        align 16, 0x90
texture_set_pixel:
        push rbp
        mov rbp, rsp
        mov rax, qword[rdi + 16]
        imul edx, dword[rdi + 4]
        add edx, esi
        shl edx, 2
        movsxd rdx, edx
        mov dword[rax + rdx], ecx
        pop rbp
        ret
        align 16, 0x90
soundbuf_init:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov ebx, esi
        mov r14, rdi
        mov dword[rdi], 1
        mov dword[rdi + 4], esi
        lea edi, [rbx + rbx]
        call malloc
        mov qword[r14 + 16], rax
        mov ecx, dword[voice_count]
        lea edx, [rcx + 1]
        mov dword[voice_count], edx
        mov dword[r14 + 8], ecx
        shl rcx, 4
        lea rdx, [voices]
        lea esi, [rbx + 2*rbx]
        mov qword[rcx + rdx], rax
        mov dword[rcx + rdx + 8], ebx
        mov dword[rcx + rdx + 12], esi
        pop rbx
        pop r14
        pop rbp
        ret
        align 16, 0x90
rskos_snd_create_buffer:
        push rbp
        mov rbp, rsp
        mov eax, dword[voice_count]
        lea ecx, [rax + 1]
        mov dword[voice_count], ecx
        mov dword[rdi], eax
        shl rax, 4
        lea rcx, [voices]
        lea edi, [rdx + 2*rdx]
        mov qword[rax + rcx], rsi
        mov dword[rax + rcx + 8], edx
        mov dword[rax + rcx + 12], edi
        pop rbp
        ret
        align 16, 0x90
soundbuf_update:
        push rbp
        mov rbp, rsp
        mov rax, qword[rdi + 16]
        mov ecx, dword[rdi + 4]
        mov edx, dword[rdi + 8]
        shl rdx, 4
        lea rsi, [voices]
        lea edi, [rcx + 2*rcx]
        mov qword[rdx + rsi], rax
        mov dword[rdx + rsi + 8], ecx
        mov dword[rdx + rsi + 12], edi
        pop rbp
        ret
        align 16, 0x90
rskos_snd_update_buffer:
        push rbp
        mov rbp, rsp
        mov eax, dword[rdi]
        shl rax, 4
        lea rcx, [voices]
        lea edi, [rdx + 2*rdx]
        mov qword[rax + rcx], rsi
        mov dword[rax + rcx + 8], edx
        mov dword[rax + rcx + 12], edi
        pop rbp
        ret
        align 16, 0x90
soundbuf_free:
        mov dword[rdi], 0
        mov rax, qword[rdi + 16]
        test rax, rax
        je marble_LBB121_2
        push rbp
        mov rbp, rsp
        mov dword[rax - 4], 0
        pop rbp
marble_LBB121_2:
        ret
        align 16, 0x90
soundbuf_fill:
        movsxd r8, dword[rdi + 4]
        test r8, r8
        jle marble_LBB122_1
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov ecx, edx
        mov r9d, esi
        neg r9d
        shr r9d, 31
        sub r9d, esi
        sar r9d, 1
        mov r11d, esi
        shr r11d, 31
        add r11d, esi
        sar r11d, 1
        mov ebx, edx
        shr ebx, 31
        add ebx, edx
        sar ebx, 1
        mov r10, qword[rdi + 16]
        cmp r8d, 1
        jne marble_LBB122_5
        xor esi, esi
marble_LBB122_11:
        test r8b, 1
        je marble_LBB122_13
        mov eax, esi
        cdq
        idiv ecx
        xor eax, eax
        cmp edx, ebx
        cmovg eax, r11d
        add eax, r9d
        mov word[r10 + 2*rsi], ax
marble_LBB122_13:
        pop rbx
        pop r14
        pop rbp
        jmp marble_LBB122_2
marble_LBB122_1:
        mov r10, qword[rdi + 16]
marble_LBB122_2:
        mov eax, dword[rdi + 8]
        shl rax, 4
        lea rcx, [voices]
        lea edx, [r8 + 2*r8]
        mov qword[rax + rcx], r10
        mov dword[rax + rcx + 8], r8d
        mov dword[rax + rcx + 12], edx
        ret
marble_LBB122_5:
        mov r14d, r8d
        and r14d, 2147483646
        xor esi, esi
        jmp marble_LBB122_6
        align 16, 0x90
marble_LBB122_10:
        add eax, r9d
        mov word[r10 + 2*rsi + 2], ax
        add rsi, 2
        cmp rsi, r14
        je marble_LBB122_11
marble_LBB122_6:
        mov eax, esi
        cdq
        idiv ecx
        mov eax, r11d
        cmp edx, ebx
        jg marble_LBB122_8
        xor eax, eax
marble_LBB122_8:
        add eax, r9d
        mov word[r10 + 2*rsi], ax
        lea eax, [rsi + 1]
        cdq
        idiv ecx
        mov eax, r11d
        cmp edx, ebx
        jg marble_LBB122_10
        xor eax, eax
        jmp marble_LBB122_10
        align 8
marble_LCPI123_0:
        dq 0x3ff0000000000000
marble_LCPI123_1:
        dq 0x40dc520000000000
        align 16, 0x90
soundbuf_sin:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        sub rsp, 16
        mov rbx, rdi
        mov eax, dword[rdi + 4]
        test eax, eax
        jle marble_LBB123_4
        movaps xmm2, xmm0
        xor r14d, r14d
        movss dword[rbp - 20], xmm0
        align 16, 0x90
marble_LBB123_2:
        xorps xmm0, xmm0
        cvtsi2sd xmm0, r14d
        xorps xmm1, xmm1
        cvtsi2sd xmm1, eax
        divsd xmm0, xmm1
        movsd xmm3, qword[marble_LCPI123_0]
        xorps xmm1, xmm1
        cvtsi2ss xmm1, r14d
        subsd xmm3, xmm0
        movsd qword[rbp - 32], xmm3
        mulss xmm1, xmm2
        xorps xmm0, xmm0
        cvtss2sd xmm0, xmm1
        call sin
        movss xmm2, dword[rbp - 20]
        mulsd xmm0, qword[rbp - 32]
        mulsd xmm0, qword[marble_LCPI123_1]
        cvttsd2si eax, xmm0
        mov rcx, qword[rbx + 16]
        mov word[rcx + 2*r14], ax
        inc r14
        movsxd rax, dword[rbx + 4]
        cmp r14, rax
        jl marble_LBB123_2
        jmp marble_LBB123_3
marble_LBB123_4:
        mov rcx, qword[rbx + 16]
marble_LBB123_3:
        mov edx, dword[rbx + 8]
        shl rdx, 4
        lea rsi, [voices]
        lea edi, [rax + 2*rax]
        mov qword[rdx + rsi], rcx
        mov dword[rdx + rsi + 8], eax
        mov dword[rdx + rsi + 12], edi
        add rsp, 16
        pop rbx
        pop r14
        pop rbp
        ret
        align 8
marble_LCPI124_0:
        dq 0x3ff0000000000000
marble_LCPI124_1:
        dq 0xbfdeb851eb851eb8
marble_LCPI124_2:
        dq 0x40dc520000000000
        align 16, 0x90
soundbuf_sin_fade:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        sub rsp, 16
        mov rbx, rdi
        mov eax, dword[rdi + 4]
        test eax, eax
        jle marble_LBB124_1
        cvtss2sd xmm0, xmm0
        movsd qword[rbp - 24], xmm0
        xor r14d, r14d
        align 16, 0x90
marble_LBB124_3:
        xorps xmm1, xmm1
        cvtsi2sd xmm1, r14d
        xorps xmm2, xmm2
        cvtsi2sd xmm2, eax
        movapd xmm0, xmm1
        mulsd xmm0, qword[marble_LCPI124_1]
        divsd xmm0, xmm2
        movsd xmm3, qword[marble_LCPI124_0]
        addsd xmm0, xmm3
        mulsd xmm0, qword[rbp - 24]
        mulsd xmm0, xmm1
        divsd xmm1, xmm2
        subsd xmm3, xmm1
        movsd qword[rbp - 32], xmm3
        call sin
        mulsd xmm0, qword[rbp - 32]
        mulsd xmm0, qword[marble_LCPI124_2]
        cvttsd2si eax, xmm0
        mov rcx, qword[rbx + 16]
        mov word[rcx + 2*r14], ax
        inc r14
        movsxd rax, dword[rbx + 4]
        cmp r14, rax
        jl marble_LBB124_3
        jmp marble_LBB124_4
marble_LBB124_1:
        mov rcx, qword[rbx + 16]
marble_LBB124_4:
        mov edx, dword[rbx + 8]
        shl rdx, 4
        lea rsi, [voices]
        lea edi, [rax + 2*rax]
        mov qword[rdx + rsi], rcx
        mov dword[rdx + rsi + 8], eax
        mov dword[rdx + rsi + 12], edi
        add rsp, 16
        pop rbx
        pop r14
        pop rbp
        ret
        align 16, 0x90
soundbuf_play:
        push rbp
        mov rbp, rsp
        mov eax, dword[rdi + 8]
        shl rax, 4
        lea rcx, [voices]
        mov dword[rax + rcx + 12], 0
        pop rbp
        ret
        align 16, 0x90
rskos_snd_play:
        push rbp
        mov rbp, rsp
        mov eax, dword[rdi]
        shl rax, 4
        lea rcx, [voices]
        mov dword[rax + rcx + 12], 0
        pop rbp
        ret
        align 16, 0x90
soundbuf_stop:
        push rbp
        mov rbp, rsp
        mov eax, dword[rdi + 8]
        shl rax, 4
        lea rcx, [voices]
        mov edx, dword[rax + rcx + 8]
        lea edx, [rdx + 2*rdx]
        mov dword[rax + rcx + 12], edx
        pop rbp
        ret
        align 16, 0x90
rskos_snd_stop:
        push rbp
        mov rbp, rsp
        mov eax, dword[rdi]
        shl rax, 4
        lea rcx, [voices]
        mov edx, dword[rax + rcx + 8]
        lea edx, [rdx + 2*rdx]
        mov dword[rax + rcx + 12], edx
        pop rbp
        ret
        align 16, 0x90
game_reg_init:
        push rbp
        mov rbp, rsp
        mov dword[game+32], 0
        mov dword[game+7024], 0
        mov dword[game+6736], 0
        mov qword[game+7116], 1
        mov dword[game+7124], 0
        mov dword[game+7040], 0
        mov word[game+7044], 0
        mov dword[game+7048], 0
        xorps xmm0, xmm0
        movups dqword[game+7008], xmm0
        pop rbp
        ret
        align 16, 0x90
is_key_pressed:
        push rbp
        mov rbp, rsp
        xor eax, eax
        test dword[game+7016], edi
        setne al
        pop rbp
        ret
        align 16, 0x90
get_random_crystal:
        push rbp
        mov rbp, rsp
        mov eax, dword[seed]
        lea ecx, [rax + 2]
        mov dword[seed], ecx
        mov ecx, dword[ticks]
        add ecx, ecx
        lea ecx, [rcx + 4*rcx]
        movzx ecx, cx
        add ecx, eax
        add ecx, 2
        imul rdx, rcx, 613566757
        shr rdx, 32
        mov eax, ecx
        sub eax, edx
        shr eax, 1
        add eax, edx
        shr eax, 2
        lea edx, [8*rax]
        sub eax, edx
        add eax, ecx
        or eax, 16
        pop rbp
        ret
        align 16, 0x90
game_check_and_explode:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 32
        mov rsi, 94489280512
        mov rcx, 47244640256
        xor edi, edi
        xor r8d, r8d
        mov dword[rbp - 44], 0
        jmp marble_LBB132_1
        align 16, 0x90
marble_LBB132_23:
        inc r8
        add rdi, rbx
        cmp r8, 11
        je marble_LBB132_24
marble_LBB132_1:
        mov r15d, 255
        mov r10d, 8
        mov r11d, 9
        mov ebx, 7
        mov rdx, qword[game+7032]
        xor r14d, r14d
        xor r9d, r9d
        jmp marble_LBB132_2
        align 16, 0x90
marble_LBB132_3:
        mov r15d, 255
marble_LBB132_15:
        xor r9d, r9d
marble_LBB132_16:
        dec r10
        dec r11d
        inc r14
        sub rbx, 1
        jb marble_LBB132_17
marble_LBB132_2:
        lea rax, [rbx + 4*rbx]
        lea rax, [rbx + 2*rax]
        add rax, r8
        movzx r12d, byte[rdx + rax]
        mov r13d, r12d
        and r13d, 80
        cmp r13d, 16
        jne marble_LBB132_3
        and r12d, 15
        cmp r12d, r15d
        jne marble_LBB132_6
        inc r9d
        jmp marble_LBB132_16
        align 16, 0x90
marble_LBB132_6:
        cmp r9d, 2
        jl marble_LBB132_14
        lea r15, [rbx + 1]
        lea r12d, [rbx + r9]
        add r12d, 2
        movsxd r12, r12d
        mov dword[rbp - 44], 1
        cmp r15, r12
        jge marble_LBB132_14
        add r9d, r11d
        lea edx, [r14 + r9]
        mov r15, r10
        test dl, 1
        je marble_LBB132_10
        mov rdx, qword[game+7032]
        lea r15d, [r10 + 4*r10]
        lea r15d, [r10 + 2*r15]
        add r15d, r8d
        movsxd r15, r15d
        or byte[rdx + r15], 32
        lea r15, [r10 + 1]
marble_LBB132_10:
        lea rdx, [r14 - 9]
        mov r12, r9
        add r12, rdx
        je marble_LBB132_13
        mov rdx, r15
        imul rdx, rcx
        add rdx, rdi
        sub r9, r15
        align 16, 0x90
marble_LBB132_12:
        mov r15, qword[game+7032]
        mov r12, rdx
        sar r12, 32
        or byte[r15 + r12], 32
        mov r15, qword[game+7032]
        lea r12, [rdx + rcx]
        sar r12, 32
        or byte[r15 + r12], 32
        add rdx, rsi
        add r9, -2
        jne marble_LBB132_12
marble_LBB132_13:
        mov rdx, qword[game+7032]
marble_LBB132_14:
        movzx r15d, byte[rdx + rax]
        and r15d, 15
        jmp marble_LBB132_15
        align 16, 0x90
marble_LBB132_17:
        cmp r9d, 2
        mov rbx, 4294967296
        jl marble_LBB132_23
        mov dword[rbp - 44], 1
        cmp r9d, 2147483647
        je marble_LBB132_23
        inc r9d
        mov edx, r9d
        and edx, 2147483646
        mov rax, rdi
        align 16, 0x90
marble_LBB132_20:
        mov r10, qword[game+7032]
        mov r11, rax
        sar r11, 32
        or byte[r10 + r11], 32
        mov r10, qword[game+7032]
        lea r11, [rax + rcx]
        sar r11, 32
        or byte[r10 + r11], 32
        add rax, rsi
        add rdx, -2
        jne marble_LBB132_20
        test r9b, 1
        je marble_LBB132_23
        mov rdx, qword[game+7032]
        sar rax, 32
        or byte[rdx + rax], 32
        jmp marble_LBB132_23
marble_LBB132_24:
        mov eax, 1
        mov qword[rbp - 64], rax
        mov rdi, 8589934592
        xor ebx, ebx
        mov qword[rbp - 56], 0
        xor r10d, r10d
        jmp marble_LBB132_25
        align 16, 0x90
marble_LBB132_47:
        inc r10
        add qword[rbp - 64], 11
        add qword[rbp - 56], 11
        add rbx, rcx
        cmp r10, 8
        je marble_LBB132_48
marble_LBB132_25:
        mov qword[rbp - 72], rbx
        lea rax, [r10 + 4*r10]
        lea rbx, [r10 + 2*rax]
        mov eax, 255
        mov r14d, 11
        mov r15d, 12
        mov r12d, 10
        mov r8, qword[game+7032]
        xor r13d, r13d
        xor r11d, r11d
        jmp marble_LBB132_26
        align 16, 0x90
marble_LBB132_27:
        mov eax, 255
marble_LBB132_39:
        xor r11d, r11d
marble_LBB132_40:
        dec r14
        dec r15d
        inc r13
        sub r12, 1
        jb marble_LBB132_41
marble_LBB132_26:
        lea rdx, [r12 + rbx]
        movzx r9d, byte[r8 + rdx]
        mov esi, r9d
        and esi, 80
        cmp esi, 16
        jne marble_LBB132_27
        and r9d, 15
        cmp r9d, eax
        jne marble_LBB132_30
        inc r11d
        jmp marble_LBB132_40
        align 16, 0x90
marble_LBB132_30:
        cmp r11d, 2
        jl marble_LBB132_38
        lea rax, [r12 + 1]
        lea esi, [r12 + r11]
        add esi, 2
        movsxd rsi, esi
        mov dword[rbp - 44], 1
        cmp rax, rsi
        jge marble_LBB132_38
        add r11d, r15d
        mov eax, r13d
        sub eax, r11d
        mov r8, r14
        test al, 1
        jne marble_LBB132_34
        mov rax, qword[game+7032]
        lea esi, [r14 + rbx]
        movsxd rsi, esi
        or byte[rax + rsi], 32
        lea r8, [r14 + 1]
marble_LBB132_34:
        lea rax, [r13 - 12]
        mov rsi, r11
        add rsi, rax
        je marble_LBB132_37
        mov rax, qword[rbp - 64]
        add eax, r8d
        shl rax, 32
        sub r11, r8
        mov rsi, qword[rbp - 56]
        add r8d, esi
        shl r8, 32
        align 16, 0x90
marble_LBB132_36:
        mov rsi, qword[game+7032]
        mov r9, r8
        sar r9, 32
        or byte[rsi + r9], 32
        mov rsi, qword[game+7032]
        mov r9, rax
        sar r9, 32
        or byte[rsi + r9], 32
        add rax, rdi
        add r8, rdi
        add r11, -2
        jne marble_LBB132_36
marble_LBB132_37:
        mov r8, qword[game+7032]
marble_LBB132_38:
        movzx eax, byte[r8 + rdx]
        and eax, 15
        jmp marble_LBB132_39
        align 16, 0x90
marble_LBB132_41:
        cmp r11d, 2
        mov rbx, qword[rbp - 72]
        jl marble_LBB132_47
        mov dword[rbp - 44], 1
        cmp r11d, 2147483647
        mov r9, 4294967296
        je marble_LBB132_47
        inc r11d
        mov edx, r11d
        and edx, 2147483646
        mov rax, rbx
        align 16, 0x90
marble_LBB132_44:
        mov rsi, qword[game+7032]
        mov r8, rax
        sar r8, 32
        or byte[rsi + r8], 32
        mov rsi, qword[game+7032]
        lea r8, [rax + r9]
        sar r8, 32
        or byte[rsi + r8], 32
        add rax, rdi
        add rdx, -2
        jne marble_LBB132_44
        test r11b, 1
        je marble_LBB132_47
        mov rdx, qword[game+7032]
        sar rax, 32
        or byte[rdx + rax], 32
        jmp marble_LBB132_47
marble_LBB132_48:
        mov rsi, qword[game+7032]
        xor ecx, ecx
        mov edx, 3123612579
        lea r9, [game]
        mov eax, dword[rbp - 44]
        jmp marble_LBB132_49
        align 16, 0x90
marble_LBB132_52:
        inc rcx
        cmp rcx, 88
        je marble_LBB132_53
marble_LBB132_49:
        test byte[rsi + rcx], 32
        je marble_LBB132_52
        mov byte[rsi + rcx], 0
        inc dword[game+7120]
        mov edi, dword[game+7048]
        mov rsi, qword[game+7032]
        cmp rdi, 14
        ja marble_LBB132_52
        mov r8d, ecx
        imul r8, rdx
        shr r8, 35
        imul r8d, r8d, 245
        add r8d, ecx
        mov dword[r9 + 4*rdi + 7052], r8d
        inc edi
        mov dword[game+7048], edi
        jmp marble_LBB132_52
marble_LBB132_53:
        test eax, eax
        je marble_LBB132_55
        mov dword[game+7116], 1
        movsxd rcx, dword[game+6736]
        lea rdx, [rcx + 2*rcx]
        mov esi, dword[r9 + 8*rdx + 6752]
        shl rsi, 4
        lea rdx, [voices]
        mov dword[rsi + rdx + 12], 0
        lea esi, [rcx + 1]
        lea edx, [rcx + 8]
        test esi, esi
        cmovns edx, esi
        and edx, -8
        neg edx
        add ecx, edx
        inc ecx
        mov dword[game+6736], ecx
marble_LBB132_55:
        add rsp, 32
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
        align 16, 0x90
game_fall:
        push rbp
        mov rbp, rsp
        push rbx
        mov eax, dword[ticks]
        add eax, eax
        lea eax, [rax + 4*rax]
        movzx eax, ax
        add eax, 2
        mov rsi, qword[game+7032]
        xor ecx, ecx
        jmp marble_LBB133_1
        align 16, 0x90
marble_LBB133_20:
        movzx edx, byte[r10 + rcx]
        or dl, 64
        mov byte[r10 + rcx + 11], dl
        mov dword[game+7116], 1
        mov rsi, qword[game+7032]
marble_LBB133_22:
        mov edx, dword[seed]
        lea edi, [rdx + 2]
        mov dword[seed], edi
        add edx, eax
        imul rdi, rdx, 613566757
        shr rdi, 32
        mov r8d, edx
        sub r8d, edi
        shr r8d, 1
        add r8d, edi
        shr r8d, 2
        lea edi, [8*r8]
        sub r8d, edi
        add r8d, edx
        or r8b, 16
        mov byte[rsi + rcx], r8b
        mov rsi, qword[game+7032]
marble_LBB133_23:
        inc rcx
        cmp rcx, 11
        je marble_LBB133_24
marble_LBB133_1:
        movzx edx, byte[rsi + rcx + 77]
        test dl, 16
        jne marble_LBB133_3
        movzx edi, byte[rsi + rcx + 66]
        or dil, 64
        mov byte[rsi + rcx + 77], dil
        mov dword[game+7116], 1
        mov rdi, qword[game+7032]
        lea r8, [rdi + rcx]
        add r8, 66
        movzx esi, byte[rdi + rcx + 66]
        jmp marble_LBB133_5
        align 16, 0x90
marble_LBB133_3:
        mov edi, edx
        and dil, -65
        mov byte[rsi + rcx + 77], dil
        mov rdi, qword[game+7032]
        movzx esi, byte[rdi + rcx + 66]
        test sil, 16
        jne marble_LBB133_6
        lea r8, [rdi + rcx]
        add r8, 66
marble_LBB133_5:
        movzx edi, byte[rdi + rcx + 55]
        or dil, 64
        mov byte[r8], dil
        mov dword[game+7116], 1
        jmp marble_LBB133_7
        align 16, 0x90
marble_LBB133_6:
        mov r8d, esi
        and r8b, -65
        mov byte[rdi + rcx + 66], r8b
marble_LBB133_7:
        mov rdi, qword[game+7032]
        movzx r9d, byte[rdi + rcx + 55]
        mov r8d, edx
        and r8b, sil
        and r8b, r9b
        test r8b, 16
        jne marble_LBB133_9
        movzx r8d, byte[rdi + rcx + 44]
        or r8b, 64
        mov byte[rdi + rcx + 55], r8b
        mov dword[game+7116], 1
        jmp marble_LBB133_10
        align 16, 0x90
marble_LBB133_9:
        mov r8d, r9d
        and r8b, -65
        mov byte[rdi + rcx + 55], r8b
marble_LBB133_10:
        mov r8, qword[game+7032]
        movzx edi, byte[r8 + rcx + 44]
        mov r10d, esi
        and r10b, r9b
        mov r11d, edx
        and r11b, dil
        and r11b, r10b
        test r11b, 16
        jne marble_LBB133_12
        movzx r10d, byte[r8 + rcx + 33]
        or r10b, 64
        mov byte[r8 + rcx + 44], r10b
        mov dword[game+7116], 1
        jmp marble_LBB133_13
        align 16, 0x90
marble_LBB133_12:
        mov r10d, edi
        and r10b, -65
        mov byte[r8 + rcx + 44], r10b
marble_LBB133_13:
        mov r10, qword[game+7032]
        movzx r8d, byte[r10 + rcx + 33]
        mov r11d, esi
        and r11b, dil
        and dl, r9b
        and r11b, dl
        and r11b, r8b
        test r11b, 16
        jne marble_LBB133_15
        movzx r9d, byte[r10 + rcx + 22]
        or r9b, 64
        mov byte[r10 + rcx + 33], r9b
        mov dword[game+7116], 1
        jmp marble_LBB133_16
        align 16, 0x90
marble_LBB133_15:
        mov r9d, r8d
        and r9b, -65
        mov byte[r10 + rcx + 33], r9b
marble_LBB133_16:
        mov r10, qword[game+7032]
        movzx r9d, byte[r10 + rcx + 22]
        mov r11d, esi
        and r11b, r8b
        and r11b, dl
        mov ebx, edi
        and bl, r9b
        and bl, r11b
        test bl, 16
        jne marble_LBB133_18
        movzx r11d, byte[r10 + rcx + 11]
        or r11b, 64
        mov byte[r10 + rcx + 22], r11b
        mov dword[game+7116], 1
        jmp marble_LBB133_19
        align 16, 0x90
marble_LBB133_18:
        mov r11d, r9d
        and r11b, -65
        mov byte[r10 + rcx + 22], r11b
marble_LBB133_19:
        mov r10, qword[game+7032]
        movzx r11d, byte[r10 + rcx + 11]
        and sil, r9b
        and sil, dl
        and dil, r8b
        and dil, r11b
        and dil, sil
        test dil, 16
        je marble_LBB133_20
        and r11b, -65
        mov byte[r10 + rcx + 11], r11b
        mov rsi, qword[game+7032]
        test byte[rsi + rcx], 16
        je marble_LBB133_22
        jmp marble_LBB133_23
marble_LBB133_24:
        pop rbx
        pop rbp
        ret
        align 8
marble_LCPI134_0:
        dq 0xbe10000000000000
marble_LCPI134_1:
        dq 0x3ff0000000000000
marble_LCPI134_2:
        dq 0x3fc0000000000000
marble_LCPI134_3:
        dq 0x402e666666666666
marble_LCPI134_5:
        dq 0x401921fb54442d18
marble_LCPI134_6:
        dq 0x40e5888000000000
marble_LCPI134_7:
        dd 0xbf800000
        dd 0x3f800000
marble_LCPI134_9:
        dq 0x3f50624dd2f1a9fc
marble_LCPI134_10:
        dq 0x405b933340000000
marble_LCPI134_11:
        dq 0x3ff8000000000000
marble_LCPI134_12:
        dq 0x405b8cccc0000000
marble_LCPI134_18:
        dq 0x3fa99999a0000000
marble_LCPI134_19:
        dq 0x4030000000000000
marble_LCPI134_25:
        dq 0x40dc520000000000
        align 4
marble_LCPI134_4:
        dd 0x3f800000
marble_LCPI134_13:
        dd 0x3e4ccccd
marble_LCPI134_14:
        dd 0x41a00000
marble_LCPI134_15:
        dd 0x46fffe00
marble_LCPI134_16:
        dd 0xbf800000
marble_LCPI134_17:
        dd 0xc6fffe00
marble_LCPI134_20:
        dd 0x435c0000
marble_LCPI134_21:
        dd 0x3f99999a
marble_LCPI134_22:
        dd 0x455c0000
marble_LCPI134_23:
        dd 0x41700000
marble_LCPI134_24:
        dd 0x3e800000
        align 16
marble_LCPI134_8:
        dq 0x8000000000000000
        dq 0x8000000000000000
        align 16, 0x90
GameProcess:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 40
        mov eax, dword[game+7008]
        cmp eax, 2
        je marble_LBB134_71
        test eax, eax
        jne marble_LBB134_86
        mov eax, dword[game+32]
        inc eax
        mov dword[game+32], eax
        cmp eax, 2
        jne marble_LBB134_90
        lea rdi, [marble_L_str_10]
        lea rsi, [rbp - 52]
        mov edx, 4
        call load_bounded
        cmp rax, 4
        jne marble_LBB134_6
        cmp dword[rbp - 52], 0
        js marble_LBB134_6
        lea rdi, [game+7024]
        lea rsi, [rbp - 52]
        mov edx, 4
        call memcpy
marble_LBB134_6:
        call game_textures_init_stage2
        xor ebx, ebx
        lea r14, [game]
        lea r13, [voices]
        lea r12, [marble_LCPI134_7]
        jmp marble_LBB134_7
        align 16, 0x90
marble_LBB134_47:
        inc rbx
        cmp rbx, 8
        je marble_LBB134_48
marble_LBB134_7:
        lea r15, [rbx + 2*rbx]
        mov rax, 174182398689281
        mov qword[r14 + 8*r15 + 6744], rax
        mov edi, 81110
        call malloc
        mov qword[r14 + 8*r15 + 6760], rax
        mov ecx, dword[voice_count]
        lea edx, [rcx + 1]
        mov dword[voice_count], edx
        mov qword[rbp - 72], r15
        mov dword[r14 + 8*r15 + 6752], ecx
        shl rcx, 4
        mov qword[rcx + r13], rax
        mov rax, 522547196108395
        mov qword[rcx + r13 + 8], rax
        mov rax, 12884942443
        mov qword[rs_sgen_reg], rax
        mov edi, 486660
        call malloc
        mov qword[rs_sgen_reg+8], rax
        mov edi, 81110
        call malloc
        mov qword[rs_sgen_reg+16], rax
        mov rdi, qword[rs_sgen_reg+8]
        xor esi, esi
        mov edx, 486660
        call memset
        mov rdi, qword[rs_sgen_reg+16]
        xor esi, esi
        mov edx, 81110
        call memset
        movsxd rax, dword[rs_sgen_reg]
        test rax, rax
        movsd xmm1, qword[marble_LCPI134_1]
        movsd xmm2, qword[marble_LCPI134_0]
        jle marble_LBB134_10
        mov rcx, qword[rs_sgen_reg+8]
        lea edx, [rax + rax]
        mov esi, 8192000
        xor edi, edi
        align 16, 0x90
marble_LBB134_9:
        lea r8d, [rdi + 1000]
        xor r8d, esi
        mov r9d, r8d
        imul r9d, r8d
        imul r9d, r9d, 15731
        add r9d, 789221
        imul r9d, r8d
        add r9d, 1376312589
        and r9d, 2147483647
        xorps xmm0, xmm0
        cvtsi2ss xmm0, r9d
        cvtss2sd xmm0, xmm0
        mulsd xmm0, xmm2
        addsd xmm0, xmm1
        cvtsd2ss xmm0, xmm0
        lea r8d, [rdx + rdi]
        movsxd r8, r8d
        movss dword[rcx + 4*r8], xmm0
        inc rdi
        add esi, 8192
        cmp rax, rdi
        jne marble_LBB134_9
marble_LBB134_10:
        mov qword[rbp - 64], rbx
        xorps xmm0, xmm0
        cvtsi2sd xmm0, ebx
        mulsd xmm0, qword[marble_LCPI134_2]
        addsd xmm0, qword[marble_LCPI134_3]
        cvtsd2ss xmm0, xmm0
        movss dword[rbp - 48], xmm0
        lea rdi, [phaser_alps_a1]
        xor esi, esi
        mov edx, 24
        call memset
        lea rdi, [phaser_alps_zm1]
        xor esi, esi
        mov edx, 24
        call memset
        mov dword[phaser_sample_rate], 1194083328
        mov dword[phaser_fb], 1063675494
        movss xmm0, dword[rbp - 48]
        movss dword[phaser_lfoPhase], xmm0
        mov dword[phaser_depth], 1086324736
        mov dword[phaser_zm1], 0
        mov dword[phaser_dmin], 957262293
        mov dword[phaser_dmax], 1035584120
        mov dword[phaser_lfoInc], 964770411
        mov ecx, dword[rs_sgen_reg]
        lea eax, [rcx + 12]
        test eax, eax
        jle marble_LBB134_13
        xor r15d, r15d
        mov rsi, qword[rs_sgen_reg+8]
        align 16, 0x90
marble_LBB134_12:
        mov eax, r15d
        cdq
        idiv ecx
        mov edi, edx
        lea eax, [rdi + 2*rcx]
        cdqe
        movss xmm0, dword[rsi + 4*rax]
        call phaser_update_sample
        mov rsi, qword[rs_sgen_reg+8]
        mov ecx, dword[rs_sgen_reg]
        mov eax, r15d
        cdq
        idiv ecx
        movss dword[rsi + 4*rdx], xmm0
        inc r15d
        lea eax, [rcx + 12]
        cmp r15d, eax
        jl marble_LBB134_12
marble_LBB134_13:
        xor edi, edi
        movss xmm0, dword[marble_LCPI134_4]
        call rs_sgen_func_normalize
        cmp dword[rs_sgen_reg], 0
        jle marble_LBB134_40
        mov rax, qword[rbp - 64]
        lea rcx, [marble_L__const_GameProcess_freqs]
        mov r15d, dword[rcx + 4*rax]
        xorps xmm0, xmm0
        cvtsi2ss xmm0, r15d
        cvtss2sd xmm0, xmm0
        mulsd xmm0, qword[marble_LCPI134_5]
        movsd qword[rbp - 48], xmm0
        xor ebx, ebx
        jmp marble_LBB134_15
        align 16, 0x90
marble_LBB134_19:
        mov r13b, r14b
        movss xmm0, dword[r12 + 4*r13]
        cvtss2sd xmm0, xmm0
        mulsd xmm0, xmm1
        cvtsd2ss xmm0, xmm0
        mov rcx, qword[rs_sgen_reg+8]
        mov eax, dword[rs_sgen_reg]
        lea edx, [rbx + rax]
        movsxd rdx, edx
        movss dword[rcx + 4*rdx], xmm0
        inc ebx
        cmp ebx, eax
        jge marble_LBB134_20
marble_LBB134_15:
        xorps xmm0, xmm0
        cvtsi2sd xmm0, ebx
        mulsd xmm0, qword[rbp - 48]
        divsd xmm0, qword[marble_LCPI134_6]
        call sin
        cvtsd2ss xmm0, xmm0
        xor r13d, r13d
        xorpd xmm1, xmm1
        ucomiss xmm0, xmm1
        setae r14b
        cvtss2sd xmm0, xmm0
        ja marble_LBB134_17
        xorps xmm0, dqword[marble_LCPI134_8]
marble_LBB134_17:
        xorpd xmm1, xmm1
        movsd xmm2, qword[marble_LCPI134_9]
        ucomisd xmm2, xmm0
        ja marble_LBB134_19
        call marble_log
        mulsd xmm0, qword[marble_LCPI134_10]
        call exp
        movapd xmm1, xmm0
        jmp marble_LBB134_19
        align 16, 0x90
marble_LBB134_20:
        test eax, eax
        lea r13, [voices]
        jle marble_LBB134_40
        xorps xmm0, xmm0
        cvtsi2sd xmm0, r15d
        mulsd xmm0, qword[marble_LCPI134_11]
        cvtsd2ss xmm0, xmm0
        cvtss2sd xmm0, xmm0
        mulsd xmm0, qword[marble_LCPI134_5]
        movsd qword[rbp - 48], xmm0
        xor r15d, r15d
        jmp marble_LBB134_22
        align 16, 0x90
marble_LBB134_26:
        mov bl, r14b
        movss xmm0, dword[r12 + 4*rbx]
        cvtss2sd xmm0, xmm0
        mulsd xmm0, xmm1
        cvtsd2ss xmm0, xmm0
        mov rax, qword[rs_sgen_reg+8]
        mov ecx, dword[rs_sgen_reg]
        lea edx, [r15 + 2*rcx]
        movsxd rdx, edx
        movss dword[rax + 4*rdx], xmm0
        inc r15d
        cmp r15d, ecx
        jge marble_LBB134_27
marble_LBB134_22:
        xorps xmm0, xmm0
        cvtsi2sd xmm0, r15d
        mulsd xmm0, qword[rbp - 48]
        divsd xmm0, qword[marble_LCPI134_6]
        call sin
        cvtsd2ss xmm0, xmm0
        xor ebx, ebx
        xorpd xmm1, xmm1
        ucomiss xmm0, xmm1
        setae r14b
        cvtss2sd xmm0, xmm0
        ja marble_LBB134_24
        xorps xmm0, dqword[marble_LCPI134_8]
marble_LBB134_24:
        xorpd xmm1, xmm1
        movsd xmm2, qword[marble_LCPI134_9]
        ucomisd xmm2, xmm0
        ja marble_LBB134_26
        call marble_log
        mulsd xmm0, qword[marble_LCPI134_12]
        call exp
        movapd xmm1, xmm0
        jmp marble_LBB134_26
        align 16, 0x90
marble_LBB134_27:
        test ecx, ecx
        mov r14, 8589934592
        jle marble_LBB134_40
        mov edx, ecx
        mov rsi, rdx
        dec rsi
        je marble_LBB134_29
        mov r8d, edx
        and r8d, 2147483646
        xor r9d, r9d
        mov r10d, ecx
        xor edi, edi
        mov r15, 4294967296
        movss xmm1, dword[marble_LCPI134_13]
        align 16, 0x90
marble_LBB134_31:
        mov r11, r9
        sar r11, 30
        movsxd r10, r10d
        movss xmm0, dword[rax + 4*r10]
        mulss xmm0, xmm1
        addss xmm0, dword[rax + r11]
        movss dword[rax + r11], xmm0
        lea r11, [r9 + r15]
        sar r11, 30
        lea ebx, [r10 + 1]
        movsxd rbx, ebx
        movss xmm0, dword[rax + 4*rbx]
        mulss xmm0, xmm1
        addss xmm0, dword[rax + r11]
        movss dword[rax + r11], xmm0
        add rdi, 2
        add r10d, 2
        add r9, r14
        cmp r8, rdi
        jne marble_LBB134_31
        test dl, 1
        je marble_LBB134_34
marble_LBB134_33:
        movsxd rdi, edi
        lea r8d, [rcx + rdi]
        movsxd r8, r8d
        movss xmm0, dword[rax + 4*r8]
        mulss xmm0, xmm1
        addss xmm0, dword[rax + 4*rdi]
        movss dword[rax + 4*rdi], xmm0
marble_LBB134_34:
        add ecx, ecx
        test rsi, rsi
        je marble_LBB134_35
        mov edi, edx
        and edi, 2147483646
        xor r8d, r8d
        mov r9d, ecx
        xor esi, esi
        align 16, 0x90
marble_LBB134_37:
        mov r10, r8
        sar r10, 30
        movsxd r9, r9d
        movss xmm0, dword[rax + 4*r9]
        mulss xmm0, xmm1
        addss xmm0, dword[rax + r10]
        movss dword[rax + r10], xmm0
        lea r10, [r8 + r15]
        sar r10, 30
        lea r11d, [r9 + 1]
        movsxd r11, r11d
        movss xmm0, dword[rax + 4*r11]
        mulss xmm0, xmm1
        addss xmm0, dword[rax + r10]
        movss dword[rax + r10], xmm0
        add rsi, 2
        add r9d, 2
        add r8, r14
        cmp rdi, rsi
        jne marble_LBB134_37
        test dl, 1
        je marble_LBB134_40
marble_LBB134_39:
        movsxd rdx, esi
        add ecx, edx
        movsxd rcx, ecx
        movss xmm0, dword[rax + 4*rcx]
        mulss xmm0, dword[marble_LCPI134_13]
        addss xmm0, dword[rax + 4*rdx]
        movss dword[rax + 4*rdx], xmm0
        align 16, 0x90
marble_LBB134_40:
        xorpd xmm1, xmm1
        mov edi, 2
        xor esi, esi
        movss xmm0, dword[marble_LCPI134_4]
        movss xmm2, dword[marble_LCPI134_14]
        call rs_sgen_func_lowpass
        mov edi, 2
        movss xmm0, dword[marble_LCPI134_4]
        call rs_sgen_func_normalize
        movss xmm6, dword[marble_LCPI134_4]
        movsxd rax, dword[rs_sgen_reg]
        mov rsi, qword[rs_sgen_reg+16]
        test rax, rax
        movss xmm3, dword[marble_LCPI134_15]
        movss xmm4, dword[marble_LCPI134_16]
        movss xmm5, dword[marble_LCPI134_17]
        jle marble_LBB134_43
        mov rcx, qword[rs_sgen_reg+8]
        lea edx, [rax + rax]
        xor edi, edi
        align 16, 0x90
marble_LBB134_42:
        lea r8d, [rdx + rdi]
        movsxd r8, r8d
        movss xmm0, dword[rcx + 4*r8]
        movaps xmm1, xmm6
        minss xmm1, xmm0
        mulss xmm1, xmm3
        cmpltss xmm0, xmm4
        movaps xmm2, xmm0
        andnps xmm2, xmm1
        andps xmm0, xmm5
        orps xmm0, xmm2
        cvttss2si r8d, xmm0
        mov word[rsi + 2*rdi], r8w
        inc rdi
        cmp rax, rdi
        jne marble_LBB134_42
marble_LBB134_43:
        lea r14, [game]
        mov rax, qword[rbp - 72]
        lea rbx, [r14 + 8*rax]
        add rbx, 6744
        mov rdi, qword[rbx + 16]
        mov edx, 81110
        call memcpy
        mov rax, qword[rbx + 16]
        mov ecx, dword[rbx + 4]
        mov edx, dword[rbx + 8]
        shl rdx, 4
        lea esi, [rcx + 2*rcx]
        mov qword[rdx + r13], rax
        mov dword[rdx + r13 + 8], ecx
        mov dword[rdx + r13 + 12], esi
        mov rax, qword[rs_sgen_reg+8]
        test rax, rax
        je marble_LBB134_45
        mov dword[rax - 4], 0
marble_LBB134_45:
        mov rax, qword[rs_sgen_reg+16]
        test rax, rax
        mov rbx, qword[rbp - 64]
        je marble_LBB134_47
        mov dword[rax - 4], 0
        jmp marble_LBB134_47
marble_LBB134_29:
        xor edi, edi
        mov r15, 4294967296
        movss xmm1, dword[marble_LCPI134_13]
        test dl, 1
        jne marble_LBB134_33
        jmp marble_LBB134_34
marble_LBB134_35:
        xor esi, esi
        test dl, 1
        jne marble_LBB134_39
        jmp marble_LBB134_40
marble_LBB134_71:
        mov eax, dword[game+7020]
        inc eax
        mov dword[game+7020], eax
        cmp eax, 4
        jl marble_LBB134_73
        call game_check_and_explode
        call game_fall
        mov dword[game+7020], 0
marble_LBB134_73:
        cmp dword[game+7048], 0
        je marble_LBB134_78
        xor ecx, ecx
        lea rax, [game]
        jmp marble_LBB134_75
        align 16, 0x90
marble_LBB134_77:
        inc ecx
        cmp ecx, esi
        jae marble_LBB134_78
marble_LBB134_75:
        mov dword[game+7116], 1
        movsxd rdx, ecx
        movzx edi, word[rax + 4*rdx + 7054]
        shl edi, 16
        add edi, 65536
        mov esi, edi
        shr esi, 16
        mov word[rax + 4*rdx + 7054], si
        mov esi, dword[game+7048]
        cmp edi, 589825
        jb marble_LBB134_77
        dec esi
        mov ecx, dword[rax + 4*rsi + 7052]
        mov dword[rax + 4*rdx + 7052], ecx
        mov esi, dword[game+7048]
        dec esi
        mov dword[game+7048], esi
        dec edx
        mov ecx, edx
        jmp marble_LBB134_77
marble_LBB134_78:
        movsxd rcx, dword[game+7124]
        lea eax, [rcx - 1]
        movsxd rdx, eax
        imul rdx, rdx, 1374389535
        mov rsi, rdx
        shr rsi, 63
        sar rdx, 35
        add edx, esi
        imul rsi, rcx, 1374389535
        mov rdi, rsi
        shr rdi, 63
        sar rsi, 35
        add esi, edi
        cmp edx, esi
        je marble_LBB134_82
        mov dword[game+7116], 1
        cmp ecx, 250
        jge marble_LBB134_80
        mov ecx, dword[game+6944]
        shl rcx, 4
        lea rdx, [voices]
        mov dword[rcx + rdx + 12], 0
marble_LBB134_82:
        mov dword[game+7124], eax
        test eax, eax
        jg marble_LBB134_90
        mov dword[game+7008], 1
        mov dword[game+7116], 1
        mov eax, dword[game+7120]
        cmp eax, dword[game+7024]
        jle marble_LBB134_85
        mov dword[game+7024], eax
        lea rsi, [game+7024]
        mov edx, 4
        call rskos_file_save
marble_LBB134_85:
        mov eax, dword[game+6992]
        shl rax, 4
        lea rcx, [voices]
        mov dword[rax + rcx + 12], 0
        mov dword[game+7012], 40
        jmp marble_LBB134_90
marble_LBB134_86:
        cmp eax, 1
        sete cl
        mov eax, dword[game+7012]
        test eax, eax
        setg dl
        and dl, cl
        cmp dl, 1
        jne marble_LBB134_90
        dec eax
        mov dword[game+7012], eax
        cmp eax, 1
        jne marble_LBB134_90
        mov dword[game+7012], 0
        jmp marble_LBB134_89
marble_LBB134_48:
        mov rbx, 4398046511105
        mov qword[game+6936], rbx
        mov edi, 2048
        call malloc
        mov qword[game+6952], rax
        mov ecx, dword[voice_count]
        lea edx, [rcx + 1]
        mov dword[voice_count], edx
        mov dword[game+6944], ecx
        shl rcx, 4
        mov qword[rcx + r13], rax
        mov r14, 13194139534336
        mov qword[rcx + r13 + 8], r14
        mov rax, 8589935616
        mov qword[rs_sgen_reg], rax
        mov edi, 8192
        call malloc
        mov qword[rs_sgen_reg+8], rax
        mov edi, 2048
        call malloc
        mov qword[rs_sgen_reg+16], rax
        mov rdi, qword[rs_sgen_reg+8]
        xor esi, esi
        mov edx, 8192
        call memset
        mov rdi, qword[rs_sgen_reg+16]
        xor esi, esi
        mov edx, 2048
        call memset
        mov eax, dword[rs_sgen_reg]
        test eax, eax
        movsd xmm3, qword[marble_LCPI134_1]
        jle marble_LBB134_56
        mov edx, 8192000
        mov rcx, qword[rs_sgen_reg+8]
        xor esi, esi
        movsd xmm1, qword[marble_LCPI134_0]
        align 16, 0x90
marble_LBB134_50:
        lea edi, [rsi + 1000]
        xor edi, edx
        mov r8d, edi
        imul r8d, edi
        imul r8d, r8d, 15731
        add r8d, 789221
        imul r8d, edi
        add r8d, 1376312589
        and r8d, 2147483647
        xorps xmm0, xmm0
        cvtsi2ss xmm0, r8d
        cvtss2sd xmm0, xmm0
        mulsd xmm0, xmm1
        addsd xmm0, xmm3
        cvtsd2ss xmm0, xmm0
        lea edi, [rax + rsi]
        movsxd rdi, edi
        movss dword[rcx + 4*rdi], xmm0
        inc rsi
        add edx, 8192
        cmp rax, rsi
        jne marble_LBB134_50
        mov dword[rcx], 0
        cmp eax, 1
        jne marble_LBB134_52
marble_LBB134_56:
        movss xmm0, dword[marble_LCPI134_4]
        xor edi, edi
        call rs_sgen_func_normalize
        movss xmm6, dword[marble_LCPI134_4]
        movsxd rax, dword[rs_sgen_reg]
        mov rsi, qword[rs_sgen_reg+16]
        test rax, rax
        movss xmm3, dword[marble_LCPI134_15]
        movss xmm4, dword[marble_LCPI134_16]
        movss xmm5, dword[marble_LCPI134_17]
        jle marble_LBB134_59
        mov rcx, qword[rs_sgen_reg+8]
        xor edx, edx
        align 16, 0x90
marble_LBB134_58:
        movss xmm0, dword[rcx + 4*rdx]
        movaps xmm1, xmm6
        minss xmm1, xmm0
        mulss xmm1, xmm3
        cmpltss xmm0, xmm4
        movaps xmm2, xmm0
        andnps xmm2, xmm1
        andps xmm0, xmm5
        orps xmm0, xmm2
        cvttss2si edi, xmm0
        mov word[rsi + 2*rdx], di
        inc rdx
        cmp rax, rdx
        jne marble_LBB134_58
marble_LBB134_59:
        mov rdi, qword[game+6952]
        mov edx, 2048
        call memcpy
        mov rax, qword[game+6952]
        mov ecx, dword[game+6940]
        mov edx, dword[game+6944]
        shl rdx, 4
        lea esi, [rcx + 2*rcx]
        mov qword[rdx + r13], rax
        mov dword[rdx + r13 + 8], ecx
        mov dword[rdx + r13 + 12], esi
        mov rax, qword[rs_sgen_reg+8]
        test rax, rax
        je marble_LBB134_61
        mov dword[rax - 4], 0
marble_LBB134_61:
        mov rax, qword[rs_sgen_reg+16]
        test rax, rax
        je marble_LBB134_63
        mov dword[rax - 4], 0
marble_LBB134_63:
        mov rax, 528280977408001
        mov qword[game+6984], rax
        mov edi, 246000
        call malloc
        mov qword[game+7000], rax
        mov ecx, dword[voice_count]
        lea edx, [rcx + 1]
        mov dword[voice_count], edx
        mov dword[game+6992], ecx
        shl rcx, 4
        mov qword[rcx + r13], rax
        mov rax, 1584842932347000
        mov qword[rcx + r13 + 8], rax
        mov rax, 8590057592
        mov qword[rs_sgen_reg], rax
        mov edi, 984000
        call malloc
        mov qword[rs_sgen_reg+8], rax
        mov edi, 246000
        call malloc
        mov qword[rs_sgen_reg+16], rax
        mov rdi, qword[rs_sgen_reg+8]
        xor esi, esi
        mov edx, 984000
        call memset
        mov rdi, qword[rs_sgen_reg+16]
        xor esi, esi
        mov edx, 246000
        call memset
        movss xmm0, dword[marble_LCPI134_20]
        movss xmm1, dword[marble_LCPI134_21]
        movss xmm3, dword[marble_LCPI134_22]
        movss xmm2, dword[marble_LCPI134_4]
        mov edi, 1
        movaps xmm4, xmm2
        call rs_sgen_func_pm
        movss xmm2, dword[marble_LCPI134_23]
        xorps xmm1, xmm1
        xor edi, edi
        mov esi, 1
        movss xmm0, dword[marble_LCPI134_4]
        call rs_sgen_func_lowpass
        xor edi, edi
        movss xmm0, dword[marble_LCPI134_4]
        call rs_sgen_func_normalize
        movss xmm6, dword[marble_LCPI134_4]
        movsxd rax, dword[rs_sgen_reg]
        mov rsi, qword[rs_sgen_reg+16]
        test rax, rax
        movss xmm3, dword[marble_LCPI134_15]
        movss xmm4, dword[marble_LCPI134_16]
        movss xmm5, dword[marble_LCPI134_17]
        jle marble_LBB134_66
        mov rcx, qword[rs_sgen_reg+8]
        xor edx, edx
        align 16, 0x90
marble_LBB134_65:
        movss xmm0, dword[rcx + 4*rdx]
        movaps xmm1, xmm6
        minss xmm1, xmm0
        mulss xmm1, xmm3
        cmpltss xmm0, xmm4
        movaps xmm2, xmm0
        andnps xmm2, xmm1
        andps xmm0, xmm5
        orps xmm0, xmm2
        cvttss2si edi, xmm0
        mov word[rsi + 2*rdx], di
        inc rdx
        cmp rax, rdx
        jne marble_LBB134_65
marble_LBB134_66:
        mov rdi, qword[game+7000]
        mov edx, 246000
        call memcpy
        mov rax, qword[game+7000]
        mov ecx, dword[game+6988]
        mov edx, dword[game+6992]
        shl rdx, 4
        lea esi, [rcx + 2*rcx]
        mov qword[rdx + r13], rax
        mov dword[rdx + r13 + 8], ecx
        mov dword[rdx + r13 + 12], esi
        mov qword[game+6960], rbx
        mov edi, 2048
        call malloc
        mov qword[game+6976], rax
        mov edx, dword[voice_count]
        lea ecx, [rdx + 1]
        mov dword[voice_count], ecx
        mov dword[game+6968], edx
        mov rcx, rdx
        shl rcx, 4
        mov qword[rcx + r13], rax
        mov qword[rcx + r13 + 8], r14
        mov ecx, dword[game+6964]
        test ecx, ecx
        jle marble_LBB134_70
        xor ebx, ebx
        align 16, 0x90
marble_LBB134_68:
        xorps xmm0, xmm0
        cvtsi2sd xmm0, ebx
        xorps xmm1, xmm1
        cvtsi2sd xmm1, ecx
        divsd xmm0, xmm1
        movsd xmm2, qword[marble_LCPI134_1]
        xorps xmm1, xmm1
        cvtsi2ss xmm1, ebx
        subsd xmm2, xmm0
        movsd qword[rbp - 48], xmm2
        mulss xmm1, dword[marble_LCPI134_24]
        xorps xmm0, xmm0
        cvtss2sd xmm0, xmm1
        call sin
        mulsd xmm0, qword[rbp - 48]
        mulsd xmm0, qword[marble_LCPI134_25]
        cvttsd2si ecx, xmm0
        mov rax, qword[game+6976]
        mov word[rax + 2*rbx], cx
        inc rbx
        movsxd rcx, dword[game+6964]
        cmp rbx, rcx
        jl marble_LBB134_68
        mov edx, dword[game+6968]
marble_LBB134_70:
        shl rdx, 4
        lea esi, [rcx + 2*rcx]
        mov qword[rdx + r13], rax
        mov dword[rdx + r13 + 8], ecx
        mov dword[rdx + r13 + 12], esi
        mov eax, dword[game+6992]
        shl rax, 4
        mov dword[rax + r13 + 12], 0
        mov dword[game+7008], 1
marble_LBB134_89:
        mov dword[game+7116], 1
        jmp marble_LBB134_90
marble_LBB134_80:
        mov dword[game+7124], eax
marble_LBB134_90:
        call game_draw
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
marble_LBB134_52:
        mov r15d, 1
        xor r12d, r12d
        movsd xmm4, qword[marble_LCPI134_18]
        jmp marble_LBB134_53
        align 16, 0x90
marble_LBB134_55:
        movss xmm0, dword[rcx + 4*r15 - 4]
        lea edx, [r15 + rax]
        movsxd rdx, edx
        addss xmm0, dword[rcx + 4*rdx]
        lea edx, [r12 + rax]
        movsxd rdx, edx
        subss xmm0, dword[rcx + 4*rdx]
        mulss xmm0, xmm1
        movss dword[rcx + 4*r15], xmm0
        inc r15
        movsxd rdx, eax
        inc r12
        cmp r15, rdx
        jge marble_LBB134_56
marble_LBB134_53:
        xorps xmm0, xmm0
        cvtsi2ss xmm0, r15d
        xorps xmm1, xmm1
        cvtsi2ss xmm1, eax
        divss xmm0, xmm1
        xorps xmm1, xmm1
        cvtss2sd xmm1, xmm0
        movapd xmm2, xmm3
        subsd xmm2, xmm1
        xorps xmm1, xmm1
        mulss xmm0, xmm1
        cvtss2sd xmm0, xmm0
        mulsd xmm2, xmm4
        addsd xmm0, xmm2
        cvtsd2ss xmm0, xmm0
        cvtss2sd xmm0, xmm0
        movsd xmm2, qword[marble_LCPI134_9]
        ucomisd xmm2, xmm0
        ja marble_LBB134_55
        call marble_log
        mulsd xmm0, qword[marble_LCPI134_19]
        call exp
        movsd xmm4, qword[marble_LCPI134_18]
        movsd xmm3, qword[marble_LCPI134_1]
        xorps xmm1, xmm1
        cvtsd2ss xmm1, xmm0
        mov rcx, qword[rs_sgen_reg+8]
        mov eax, dword[rs_sgen_reg]
        jmp marble_LBB134_55
        align 16, 0x90
rskos_file_load:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rsi
        lea rdi, [marble_L_str_10]
        lea rsi, [rbp - 12]
        mov edx, 4
        call load_bounded
        mov rcx, rax
        mov eax, -1
        cmp rcx, 4
        jne marble_LBB135_3
        cmp dword[rbp - 12], 0
        js marble_LBB135_3
        lea rsi, [rbp - 12]
        mov rdi, rbx
        mov edx, 4
        call memcpy
        xor eax, eax
marble_LBB135_3:
        add rsp, 8
        pop rbx
        pop rbp
        ret
        align 16, 0x90
rskos_file_save:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov r15d, edx
        mov r14, rsi
        lea rdx, [marble_L_str_10]
        mov edi, 11
        mov esi, 6
        xor ecx, ecx
        xor r8d, r8d
        xor r9d, r9d
        call marble_call
        mov ebx, -1
        test rax, rax
        js marble_LBB136_4
        movsxd rcx, r15d
        xor ebx, ebx
        mov edi, 11
        mov esi, 7
        mov rdx, r14
        xor r8d, r8d
        xor r9d, r9d
        call marble_call
        test rax, rax
        js marble_LBB136_3
        mov edi, 11
        mov esi, 8
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        xor r9d, r9d
        call marble_call
        test rax, rax
        jns marble_LBB136_4
marble_LBB136_3:
        mov edi, 11
        mov esi, 9
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        xor r9d, r9d
        call marble_call
        mov ebx, -1
marble_LBB136_4:
        mov eax, ebx
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
        align 8
marble_LCPI137_0:
        dq 0xbe10000000000000
marble_LCPI137_1:
        dq 0x3ff0000000000000
marble_LCPI137_3:
        dq 0x3fefae147ae147ae
marble_LCPI137_4:
        dq 0x401c000000000000
        align 16
marble_LCPI137_2:
        dq 0x8000000000000000
        dq 0x8000000000000000
        align 16, 0x90
GameInit:
        push rbp
        mov rbp, rsp
        mov dword[game+32], 0
        mov dword[game+7024], 0
        mov dword[game+6736], 0
        mov qword[game+7116], 1
        mov dword[game+7124], 0
        mov dword[game+7040], 0
        mov word[game+7044], 0
        mov dword[game+7048], 0
        xorps xmm0, xmm0
        movups dqword[game+7008], xmm0
        mov edi, 88
        call malloc
        mov qword[game+7032], rax
        mov eax, -2047550906
        mov ecx, 23350050
        xor edx, edx
        movsd xmm0, qword[marble_LCPI137_0]
        movsd xmm1, qword[marble_LCPI137_1]
        xorps xmm2, xmm2
        movaps xmm3, dqword[marble_LCPI137_2]
        movsd xmm4, qword[marble_LCPI137_3]
        movsd xmm5, qword[marble_LCPI137_4]
        jmp marble_LBB137_1
        align 16, 0x90
marble_LBB137_3:
        mulsd xmm6, xmm4
        mulsd xmm6, xmm5
        cvttsd2si esi, xmm6
        or sil, 16
        mov rdi, qword[game+7032]
        mov byte[rdi + rdx], sil
        inc rdx
        add eax, 128884083
        add ecx, 8193
        cmp rdx, 88
        je marble_LBB137_4
marble_LBB137_1:
        mov esi, eax
        imul esi, ecx
        add esi, 789221
        imul esi, ecx
        add esi, 1376312589
        and esi, 2147483647
        xorps xmm6, xmm6
        cvtsi2ss xmm6, esi
        cvtss2sd xmm6, xmm6
        mulsd xmm6, xmm0
        addsd xmm6, xmm1
        xorps xmm7, xmm7
        cvtsd2ss xmm7, xmm6
        xorps xmm6, xmm6
        cvtss2sd xmm6, xmm7
        ucomiss xmm7, xmm2
        ja marble_LBB137_3
        xorps xmm6, xmm3
        jmp marble_LBB137_3
marble_LBB137_4:
        mov edi, 786432
        call malloc
        mov qword[game+24], rax
        call game_font_init
        pop rbp
        jmp game_textures_init_stage1
        align 16, 0x90
GameTerm:
        mov rax, qword[game+7032]
        test rax, rax
        je marble_LBB138_2
        mov dword[rax - 4], 0
marble_LBB138_2:
        push rbp
        mov rbp, rsp
        mov eax, 632
        lea rcx, [game]
        jmp marble_LBB138_3
        align 16, 0x90
marble_LBB138_7:
        mov dword[rax + rcx - 16], 0
        add rax, 48
        cmp rax, 6776
        je marble_LBB138_8
marble_LBB138_3:
        mov rdx, qword[rax + rcx - 24]
        test rdx, rdx
        je marble_LBB138_5
        mov dword[rdx - 4], 0
marble_LBB138_5:
        mov dword[rax + rcx - 40], 0
        mov rdx, qword[rax + rcx]
        test rdx, rdx
        je marble_LBB138_7
        mov dword[rdx - 4], 0
        jmp marble_LBB138_7
marble_LBB138_8:
        call game_textures_free
        mov dword[game+6744], 0
        mov rax, qword[game+6760]
        test rax, rax
        je marble_LBB138_10
        mov dword[rax - 4], 0
marble_LBB138_10:
        mov dword[game+6768], 0
        mov rax, qword[game+6784]
        test rax, rax
        je marble_LBB138_12
        mov dword[rax - 4], 0
marble_LBB138_12:
        mov dword[game+6792], 0
        mov rax, qword[game+6808]
        test rax, rax
        je marble_LBB138_14
        mov dword[rax - 4], 0
marble_LBB138_14:
        mov dword[game+6816], 0
        mov rax, qword[game+6832]
        test rax, rax
        je marble_LBB138_16
        mov dword[rax - 4], 0
marble_LBB138_16:
        mov dword[game+6840], 0
        mov rax, qword[game+6856]
        test rax, rax
        je marble_LBB138_18
        mov dword[rax - 4], 0
marble_LBB138_18:
        mov dword[game+6864], 0
        mov rax, qword[game+6880]
        test rax, rax
        je marble_LBB138_20
        mov dword[rax - 4], 0
marble_LBB138_20:
        mov dword[game+6888], 0
        mov rax, qword[game+6904]
        test rax, rax
        je marble_LBB138_22
        mov dword[rax - 4], 0
marble_LBB138_22:
        mov dword[game+6912], 0
        mov rax, qword[game+6928]
        test rax, rax
        je marble_LBB138_24
        mov dword[rax - 4], 0
marble_LBB138_24:
        mov dword[game+6960], 0
        mov rax, qword[game+6976]
        test rax, rax
        je marble_LBB138_26
        mov dword[rax - 4], 0
marble_LBB138_26:
        mov dword[game+6936], 0
        mov rax, qword[game+6952]
        test rax, rax
        je marble_LBB138_28
        mov dword[rax - 4], 0
marble_LBB138_28:
        mov dword[game+6984], 0
        mov rax, qword[game+7000]
        test rax, rax
        je marble_LBB138_30
        mov dword[rax - 4], 0
marble_LBB138_30:
        pop rbp
        ret
        align 16, 0x90
GameKeyDown:
        push rbp
        mov rbp, rsp
        cmp edi, 74
        jle marble_LBB139_1
        cmp edi, 80
        je marble_LBB139_9
        cmp edi, 77
        je marble_LBB139_8
        cmp edi, 75
        jne marble_LBB139_11
        or byte[game+7016], 1
        pop rbp
        ret
marble_LBB139_1:
        cmp edi, 30
        je marble_LBB139_10
        cmp edi, 72
        jne marble_LBB139_11
        or byte[game+7016], 4
        pop rbp
        ret
marble_LBB139_9:
        or byte[game+7016], 2
        pop rbp
        ret
marble_LBB139_8:
        or byte[game+7016], 8
        pop rbp
        ret
marble_LBB139_10:
        or byte[game+7016], 16
        pop rbp
        ret
marble_LBB139_11:
        cmp edi, 1
        jne marble_LBB139_14
        cmp dword[game+7008], 2
        jne marble_LBB139_14
        mov dword[game+7124], 0
        mov dword[game+7008], 1
        mov qword[game+7116], 1
marble_LBB139_14:
        pop rbp
        ret
        align 16, 0x90
GameKeyUp:
        push rbp
        mov rbp, rsp
        cmp edi, 74
        jle marble_LBB140_1
        cmp edi, 75
        je marble_LBB140_5
        cmp edi, 80
        je marble_LBB140_9
        cmp edi, 77
        jne marble_LBB140_12
        mov eax, -9
        jmp marble_LBB140_11
marble_LBB140_1:
        cmp edi, 30
        je marble_LBB140_10
        cmp edi, 72
        jne marble_LBB140_12
        mov eax, -5
        jmp marble_LBB140_11
marble_LBB140_5:
        mov eax, -2
        jmp marble_LBB140_11
marble_LBB140_9:
        mov eax, -3
        jmp marble_LBB140_11
marble_LBB140_10:
        mov eax, -17
marble_LBB140_11:
        and dword[game+7016], eax
marble_LBB140_12:
        pop rbp
        ret
        align 8
marble_LCPI141_0:
        dq 0xbe10000000000000
marble_LCPI141_1:
        dq 0x3ff0000000000000
marble_LCPI141_3:
        dq 0x3fefae147ae147ae
marble_LCPI141_4:
        dq 0x401c000000000000
        align 16
marble_LCPI141_2:
        dq 0x8000000000000000
        dq 0x8000000000000000
        align 16, 0x90
GameMouseDown:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        movsx eax, si
        mov dword[game+7116], 1
        mov ecx, dword[game+7008]
        cmp ecx, 2
        je marble_LBB141_8
        cmp ecx, 1
        jne marble_LBB141_19
        cmp dword[game+7012], 0
        sete cl
        test eax, eax
        setg al
        and al, cl
        cmp al, 1
        jne marble_LBB141_19
        mov rax, -88
        mov ecx, 23347200
        movsd xmm0, qword[marble_LCPI141_0]
        movsd xmm1, qword[marble_LCPI141_1]
        xorps xmm2, xmm2
        movaps xmm3, dqword[marble_LCPI141_2]
        movsd xmm4, qword[marble_LCPI141_3]
        movsd xmm5, qword[marble_LCPI141_4]
        jmp marble_LBB141_4
        align 16, 0x90
marble_LBB141_6:
        mulsd xmm6, xmm4
        mulsd xmm6, xmm5
        cvttsd2si edx, xmm6
        or dl, 16
        mov rsi, qword[game+7032]
        mov byte[rsi + rax + 88], dl
        add ecx, 8192
        inc rax
        je marble_LBB141_7
marble_LBB141_4:
        mov edx, dword[seed]
        imul esi, edx, 1995
        add esi, eax
        add esi, 2938
        imul edx, edx, 16343040
        add edx, ecx
        xor edx, esi
        mov esi, edx
        imul esi, edx
        imul esi, esi, 15731
        add esi, 789221
        imul esi, edx
        add esi, 1376312589
        and esi, 2147483647
        xorps xmm6, xmm6
        cvtsi2ss xmm6, esi
        cvtss2sd xmm6, xmm6
        mulsd xmm6, xmm0
        addsd xmm6, xmm1
        xorps xmm7, xmm7
        cvtsd2ss xmm7, xmm6
        xorps xmm6, xmm6
        cvtss2sd xmm6, xmm7
        ucomiss xmm7, xmm2
        ja marble_LBB141_6
        xorps xmm6, xmm3
        jmp marble_LBB141_6
marble_LBB141_8:
        movsx ecx, di
        add ecx, -36
        cmp ecx, 439
        ja marble_LBB141_19
        add eax, -128
        cmp eax, 319
        ja marble_LBB141_19
        mov edx, 3435973837
        imul rcx, rdx
        shr rcx, 37
        imul rax, rdx
        shr rax, 37
        cmp dword[game+7040], 0
        je marble_LBB141_11
        movzx edx, byte[game+7044]
        mov esi, ecx
        sub esi, edx
        mov edi, edx
        sub edi, ecx
        cmovb edi, esi
        movzx esi, byte[game+7045]
        mov r8d, eax
        sub r8d, esi
        mov r9d, esi
        sub r9d, eax
        cmovb r9d, r8d
        add r9d, edi
        cmp r9d, 1
        jne marble_LBB141_16
        mov dword[game+7040], 0
        mov rdi, qword[game+7032]
        lea r8d, [rax + 4*rax]
        lea eax, [rax + 2*r8]
        mov ebx, ecx
        add rbx, rax
        movzx r14d, byte[rdi + rbx]
        mov eax, esi
        lea rcx, [rax + 4*rax]
        lea rax, [rax + 2*rcx]
        mov ecx, edx
        add rax, rdi
        movzx eax, byte[rcx + rax]
        mov byte[rdi + rbx], al
        movzx eax, byte[game+7045]
        lea rcx, [rax + 4*rax]
        lea rax, [rax + 2*rcx]
        movzx ecx, byte[game+7044]
        add rax, qword[game+7032]
        mov byte[rcx + rax], r14b
        call game_check_and_explode
        test eax, eax
        je marble_LBB141_14
        mov dword[game+7020], 0
        jmp marble_LBB141_19
marble_LBB141_7:
        mov dword[game+6736], 0
        mov dword[game+7040], 0
        mov rax, 6438155976704
        mov qword[game+7120], rax
        mov dword[game+7008], 2
marble_LBB141_19:
        pop rbx
        pop r14
        pop rbp
        ret
marble_LBB141_11:
        mov dword[game+7040], 1
        mov byte[game+7044], cl
        mov byte[game+7045], al
        mov eax, dword[game+6968]
        shl rax, 4
        lea rcx, [voices]
        mov dword[rax + rcx + 12], 0
        jmp marble_LBB141_19
marble_LBB141_16:
        mov edi, dword[game+6968]
        shl rdi, 4
        lea r8, [voices]
        mov dword[rdi + r8 + 12], 0
        cmp edx, ecx
        sete dl
        cmp esi, eax
        sete sil
        or sil, dl
        je marble_LBB141_17
        mov dword[game+7040], 0
        jmp marble_LBB141_19
marble_LBB141_17:
        mov byte[game+7044], cl
        mov byte[game+7045], al
        jmp marble_LBB141_19
marble_LBB141_14:
        mov rax, qword[game+7032]
        movzx ecx, byte[rax + rbx]
        movzx edx, byte[game+7045]
        lea rsi, [rdx + 4*rdx]
        lea rdx, [rdx + 2*rsi]
        movzx esi, byte[game+7044]
        add rdx, rax
        mov byte[rsi + rdx], cl
        mov rax, qword[game+7032]
        mov byte[rax + rbx], r14b
        jmp marble_LBB141_19
        align 16, 0x90
GameMouseUp:
        push rbp
        mov rbp, rsp
        pop rbp
        ret
        align 16, 0x90
game_ding:
        push rbp
        mov rbp, rsp
        pop rbp
        ret
        align 16, 0x90
rskos_exit:
        push rbp
        mov rbp, rsp
        xor edi, edi
        xor esi, esi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        xor r9d, r9d
        pop rbp
        jmp marble_call
        align 16, 0x90
get_time:
        push rbp
        mov rbp, rsp
        mov eax, dword[ticks]
        add eax, eax
        lea eax, [rax + 4*rax]
        pop rbp
        ret
        align 16, 0x90
marble_main:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 1928
        mov edi, 13
        mov esi, 57
        mov edx, 25165824
        xor ecx, ecx
        xor r8d, r8d
        xor r9d, r9d
        call marble_call
        test rax, rax
        jle marble_LBB146_61
        mov qword[heap], rax
        mov qword[rax], 0
        mov qword[rax + 8], 25165808
        call GameInit
        xor edi, edi
        call wait_input
        shr rax, 32
        mov dword[ticks], eax
        mov r13d, -32768
        mov ebx, 32767
        mov r15d, 2863311531
marble_LBB146_2:
        mov r12d, eax
        call GameProcess
        mov eax, dword[voice_count]
        mov rcx, rax
        shl rcx, 4
        lea r11, [voices]
        add rcx, r11
        xor edx, edx
        xor r14d, r14d
        jmp marble_LBB146_3
        align 16, 0x90
marble_LBB146_4:
        cmp edi, -32767
        cmovl edi, r13d
        cmp edi, 32767
        cmovge edi, ebx
        mov word[rbp + 2*rdx - 1968], di
        mov rdx, rsi
        cmp rsi, 960
        je marble_LBB146_5
marble_LBB146_3:
        lea rsi, [rdx + 1]
        xor edi, edi
        test eax, eax
        je marble_LBB146_4
        mov r8, r11
        jmp marble_LBB146_33
        align 16, 0x90
marble_LBB146_35:
        add r8, 16
        cmp r8, rcx
        jae marble_LBB146_4
marble_LBB146_33:
        mov r9d, dword[r8 + 12]
        add r9d, edx
        mov r10d, dword[r8 + 8]
        lea r10d, [r10 + 2*r10]
        cmp r9d, r10d
        jae marble_LBB146_35
        mov r10, qword[r8]
        mov r9d, r9d
        imul r9, r15
        shr r9, 32
        and r9d, -2
        movsx r9d, word[r10 + r9]
        add edi, r9d
        mov r14d, esi
        jmp marble_LBB146_35
        align 16, 0x90
marble_LBB146_5:
        test r14d, r14d
        je marble_LBB146_24
        lea ecx, [r14 + r14]
        mov edi, 13
        mov esi, 61
        mov r8d, 1
        lea rdx, [rbp - 1968]
        xor r9d, r9d
        call marble_call
        lea r11, [voices]
        mov eax, dword[voice_count]
        mov rcx, rax
        shl rcx, 4
        add rcx, r11
        test rax, rax
        je marble_LBB146_11
        mov rdx, r11
        jmp marble_LBB146_8
        align 16, 0x90
marble_LBB146_10:
        add rdx, 16
        cmp rdx, rcx
        jae marble_LBB146_11
marble_LBB146_8:
        mov edi, dword[rdx + 8]
        mov esi, dword[rdx + 12]
        lea edi, [rdi + 2*rdi]
        cmp esi, edi
        jae marble_LBB146_10
        add esi, r14d
        mov dword[rdx + 12], esi
        jmp marble_LBB146_10
        align 16, 0x90
marble_LBB146_11:
        xor edx, edx
        xor r14d, r14d
        jmp marble_LBB146_12
        align 16, 0x90
marble_LBB146_17:
        cmp edi, -32767
        cmovl edi, r13d
        cmp edi, 32767
        cmovge edi, ebx
        mov word[rbp + 2*rdx - 1968], di
        mov rdx, rsi
        cmp rsi, 960
        je marble_LBB146_18
marble_LBB146_12:
        lea rsi, [rdx + 1]
        xor edi, edi
        test eax, eax
        je marble_LBB146_17
        mov r8, r11
        jmp marble_LBB146_14
        align 16, 0x90
marble_LBB146_16:
        add r8, 16
        cmp r8, rcx
        jae marble_LBB146_17
marble_LBB146_14:
        mov r9d, dword[r8 + 12]
        add r9d, edx
        mov r10d, dword[r8 + 8]
        lea r10d, [r10 + 2*r10]
        cmp r9d, r10d
        jae marble_LBB146_16
        mov r10, qword[r8]
        mov r9d, r9d
        imul r9, r15
        shr r9, 32
        and r9d, -2
        movsx r9d, word[r10 + r9]
        add edi, r9d
        mov r14d, esi
        jmp marble_LBB146_16
        align 16, 0x90
marble_LBB146_18:
        test r14d, r14d
        je marble_LBB146_24
        lea ecx, [r14 + r14]
        mov edi, 13
        mov esi, 61
        mov r8d, 1
        lea rdx, [rbp - 1968]
        xor r9d, r9d
        call marble_call
        lea rcx, [voices]
        mov eax, dword[voice_count]
        test rax, rax
        je marble_LBB146_24
        shl rax, 4
        add rax, rcx
        jmp marble_LBB146_21
        align 16, 0x90
marble_LBB146_23:
        add rcx, 16
        cmp rcx, rax
        jae marble_LBB146_24
marble_LBB146_21:
        mov esi, dword[rcx + 8]
        mov edx, dword[rcx + 12]
        lea esi, [rsi + 2*rsi]
        cmp edx, esi
        jae marble_LBB146_23
        add edx, r14d
        mov dword[rcx + 12], edx
        jmp marble_LBB146_23
        align 16, 0x90
marble_LBB146_24:
        add r12d, 4
        xor edi, edi
        call wait_input
        shr rax, 32
        mov dword[ticks], eax
        jmp marble_LBB146_25
        align 16, 0x90
marble_LBB146_60:
        mov eax, dword[ticks]
        mov ecx, r12d
        sub ecx, eax
        test ecx, ecx
        jle marble_LBB146_2
marble_LBB146_25:
        mov edi, r12d
        sub edi, eax
        test edi, edi
        mov eax, 0
        cmovle edi, eax
        call wait_input
        mov r14, rax
        shr rax, 32
        mov dword[ticks], eax
        test r14b, 1
        jne marble_LBB146_26
marble_LBB146_57:
        test r14b, 2
        je marble_LBB146_60
        call sample_pointer
        bt rax, 40
        jae marble_LBB146_60
        movzx edi, ax
        shr eax, 16
        mov esi, eax
        call GameMouseDown
        jmp marble_LBB146_60
        align 16, 0x90
marble_LBB146_26:
        call sample_key
        mov ecx, eax
        xor ecx, 1
        mov edx, dword[game+7008]
        mov esi, edx
        xor esi, 1
        or esi, ecx
        je marble_LBB146_61
        test al, al
        js marble_LBB146_28
        cmp eax, 74
        jle marble_LBB146_45
        cmp eax, 80
        je marble_LBB146_53
        cmp eax, 77
        je marble_LBB146_52
        cmp eax, 75
        jne marble_LBB146_55
        or byte[game+7016], 1
        jmp marble_LBB146_57
        align 16, 0x90
marble_LBB146_28:
        and eax, 127
        cmp eax, 74
        jle marble_LBB146_29
        cmp eax, 75
        je marble_LBB146_37
        cmp eax, 80
        je marble_LBB146_41
        cmp eax, 77
        jne marble_LBB146_57
        mov eax, -9
        and dword[game+7016], eax
        jmp marble_LBB146_57
marble_LBB146_45:
        cmp eax, 30
        je marble_LBB146_54
        cmp eax, 72
        jne marble_LBB146_55
        or byte[game+7016], 4
        jmp marble_LBB146_57
marble_LBB146_29:
        cmp eax, 30
        je marble_LBB146_42
        cmp eax, 72
        jne marble_LBB146_57
        mov eax, -5
        and dword[game+7016], eax
        jmp marble_LBB146_57
marble_LBB146_53:
        or byte[game+7016], 2
        jmp marble_LBB146_57
marble_LBB146_37:
        mov eax, -2
        and dword[game+7016], eax
        jmp marble_LBB146_57
marble_LBB146_52:
        or byte[game+7016], 8
        jmp marble_LBB146_57
marble_LBB146_41:
        mov eax, -3
        and dword[game+7016], eax
        jmp marble_LBB146_57
marble_LBB146_54:
        or byte[game+7016], 16
        jmp marble_LBB146_57
marble_LBB146_42:
        mov eax, -17
        and dword[game+7016], eax
        jmp marble_LBB146_57
marble_LBB146_55:
        xor edx, 2
        or ecx, edx
        jne marble_LBB146_57
        mov dword[game+7124], 0
        mov dword[game+7008], 1
        mov qword[game+7116], 1
        jmp marble_LBB146_57
marble_LBB146_61:
        add rsp, 1928
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
        align 16
marble_L__const_game_font_init_scales:
        dd 0x3f30a3d7
        dd 0x40000000
        dd 0x3e4ccccd
        dd 0x3f000000
        align 16
marble_L__const_game_font_init_pows:
        dd 0x41000000
        dd 0x40e00000
        dd 0x41700000
        dd 0x41b00000
        align 16
marble_L__const_game_font_init_ks1:
        dd 0x3c23d70a
        dd 0x3d4ccccd
        dd 0x3f99999a
        dd 0x3f666666
        align 16
marble_L__const_game_font_init_ks2:
        dd 0xc0700000
        dd 0xc0300000
        dd 0xbf800000
        dd 0xbf800000
        align 16
marble_L__const_game_font_init_pows2:
        dd 0x3f19999a
        dd 0x3f19999a
        dd 0x3f800000
        dd 0x3f800000
        align 16
marble_L__const_game_font_init_clamp1:
        dd 0x3f266666
        dd 0x3f30a3d7
        dd 0x3f266666
        dd 0x3f5eb852
        align 16
marble_L__const_game_font_init_clamp2:
        dd 0x3f59999a
        dd 0x3f400000
        dd 0x3f59999a
        dd 0x3f6b851f
        align 16
marble_L__const_game_font_init_radiuses:
        dd 0x3f7779a7
        dd 0x3f7f3b64
        dd 0x3f99999a
        dd 0x3f5eb852
        align 16
marble_L__const_game_font_init_colors_r:
        dd 0x3e19999a
        dd 0x3f7f3b64
        dd 0x3f800000
        dd 0x3ecccccd
        align 16
marble_L__const_game_font_init_colors_g:
        dd 0x3dcccccd
        dd 0x3f600000
        dd 0x3f800000
        dd 0x3f19999a
        align 16
marble_L__const_game_font_init_colors_b:
        dd 0x3d4ccccd
        dd 0x3f4353f8
        dd 0x3f800000
        dd 0x3f4ccccd
marble_L_str:
        db 97,67,76,73,67,75,32,84,48,32,53,84,65,82,84,0
marble_L_str_1:
        db 76,48,65,68,73,78,71,96,96,96,0
marble_L_str_2:
        db 71,65,77,69,32,48,86,69,82,0
marble_L_str_3:
        db 78,69,87,32,82,69,67,48,82,68,0
marble_L__const_game_draw_hs_4:
        db 82,69,67,48,82,68,58,32,120,120,120,0
marble_L_str_5:
        db 67,76,73,67,75,32,84,48,32,53,84,65,82,84,0
marble_L_str_6:
        db 68,69,86,69,76,79,80,69,82,58,32,82,79,77,65,78,32,83,72,85,86,65,76,79,86,96,32,84,79,71,76,73,65,84,84,73,95,32,50,48,49,52,0
marble_L__const_game_draw_str:
        db 84,73,77,69,58,32,32,48,58,120,120,0
marble_L__const_game_draw_sstr:
        db 53,67,48,82,69,58,32,120,120,120,0
marble_L_str_7:
        db 77,65,82,66,76,69,0
marble_L_str_8:
        db 77,65,84,67,72,51,0
        align 16
marble_L__const_game_textures_init_stage1_cr_r:
        dd 0x3f800000
        dd 0x3ecccccd
        dd 0x3dcccccd
        dd 0x3f666666
        dd 0x3f800000
        dd 0x3e4ccccd
        dd 0x3f4ccccd
        align 16
marble_L__const_game_textures_init_stage1_cr_g:
        dd 0x3dcccccd
        dd 0x3f800000
        dd 0x3f400000
        dd 0x3dcccccd
        dd 0x3f666666
        dd 0x3e4ccccd
        dd 0x3f4ccccd
        align 16
marble_L__const_game_textures_init_stage1_cr_b:
        dd 0x00000000
        dd 0x3dcccccd
        dd 0x3f800000
        dd 0x3f800000
        dd 0x3dcccccd
        dd 0x3f666666
        dd 0x3f666666
        align 16
marble_L__const_game_textures_init_stage2_c:
        dw 0
        dw 0
        dw 0
        dw 512
        dw 512
        dw 0
        dw 512
        dw 512
        align 16
marble_L__const_GameProcess_freqs:
        dd 440
        dd 523
        dd 587
        dd 698
        dd 783
        dd 880
        dd 1046
        dd 1174
marble_L_str_10:
        db 47,77,65,82,66,76,69,46,68,65,84,0
align 16
marble_initial:
        align 4
        phaser_value_index = marble_rw + ($ - marble_initial)
        dd 4294967295
        align 16
        pp_seg = marble_rw + ($ - marble_initial)
        dw 16
        dw 65526
        dw 16
        dw 22
        dw 16
        dw 6
        dw 13
        dw 0
        dw 10
        dw 16
        dw 42
        dw 16
        dw 26
        dw 11
        dw 8
        dw 0
        dw 10
        dw 16
        dw 42
        dw 16
        dw 26
        dw 21
        dw 8
        dw 0
        dw 16
        dw 10
        dw 16
        dw 42
        dw 16
        dw 26
        dw 13
        dw 0
        dw 65526
        dw 16
        dw 22
        dw 16
        dw 6
        dw 21
        dw 8
        dw 0
        dw 65526
        dw 16
        dw 22
        dw 16
        dw 6
        dw 11
        dw 8
        dw 0
        dw 16
        dw 0
        dw 16
        dw 32
        dw 16
        dw 16
        dw 13
        dw 0
        dw 16
        dw 65518
        dw 16
        dw 26
        dw 16
        dw 4
        dw 4
        dw 0
        dw 0
        dw 16
        dw 32
        dw 16
        dw 16
        dw 11
        dw 8
        dw 0
        dw 0
        dw 16
        dw 32
        dw 16
        dw 16
        dw 21
        dw 8
        dw 0
        dw 5
        dw 27
        dw 37
        dw 65531
        dw 21
        dw 11
        dw 9
        dw 0
        dw 0
        dw 32
        dw 32
        dw 0
        dw 21
        dw 21
        dw 9
        dw 0
        dw 0
        dw 0
        dw 32
        dw 32
        dw 21
        dw 11
        dw 9
        dw 0
        dw 5
        dw 5
        dw 37
        dw 37
        dw 21
        dw 21
        dw 9
        dw 0
        dw 16
        dw 0
        dw 16
        dw 32
        dw 10
        dw 16
        dw 7
        dw 0
        dw 16
        dw 0
        dw 16
        dw 32
        dw 22
        dw 16
        dw 7
        dw 0
        dw 0
        dw 32
        dw 32
        dw 0
        dw 11
        dw 11
        dw 8
        dw 0
        dw 65531
        dw 37
        dw 27
        dw 5
        dw 11
        dw 21
        dw 9
        dw 0
        dw 65531
        dw 65531
        dw 27
        dw 27
        dw 11
        dw 11
        dw 9
        dw 0
        dw 0
        dw 0
        dw 32
        dw 32
        dw 11
        dw 21
        dw 9
        dw 0
        dw 65535
        dw 43
        dw 43
        dw 65535
        dw 21
        dw 21
        dw 9
        dw 0
        dw 15
        dw 19
        dw 39
        dw 37
        dw 27
        dw 27
        dw 4
        dw 0
        dw 65529
        dw 37
        dw 17
        dw 19
        dw 5
        dw 27
        dw 4
        dw 0
        dw 65526
        dw 16
        dw 22
        dw 16
        dw 6
        dw 8
        dw 5
        dw 0
        dw 65519
        dw 16
        dw 49
        dw 16
        dw 16
        dw 13
        dw 4
        dw 0
        dw 65519
        dw 16
        dw 49
        dw 16
        dw 16
        dw 26
        dw 4
        dw 0
        dw 16
        dw 65526
        dw 16
        dw 22
        dw 11
        dw 6
        dw 7
        dw 0
        dw 16
        dw 10
        dw 16
        dw 42
        dw 11
        dw 26
        dw 7
        dw 0
        dw 16
        dw 65526
        dw 16
        dw 22
        dw 21
        dw 6
        dw 7
        dw 0
        dw 16
        dw 10
        dw 16
        dw 42
        dw 21
        dw 26
        dw 7
        dw 0
        dw 65525
        dw 5
        dw 33
        dw 49
        dw 11
        dw 25
        dw 6
        dw 0
        dw 16
        dw 10
        dw 16
        dw 42
        dw 16
        dw 26
        dw 13
        dw 0
        align 16
        ch_seg = marble_rw + ($ - marble_initial)
        dd 63
        dd 67109640
        dd 91
        dd 36877
        dd 102
        dd 109
        dd 125
        dd 8396803
        dd 127
        dd 111
        dd 50331648
        dd 33554688
        dd 6144
        dd 64
        dd 589824
        dd 41976323
        dd 528384
        dd 119
        dd 67112056
        dd 57
        dd 201335856
        dd 16441
        dd 16433
        dd 32829
        dd 118
        dd 777
        dd 30
        dd 22576
        dd 56
        dd 69686
        dd 67638
        dd 596800
        dd 115
        dd 134228019
        dd 2163
        dd 604778532
        dd 769
        dd 62
        dd 139298
        dd 526390
        dd 595968
        dd 110
        dd 528393
        dd 604013316
        dd 134234678
        dd 124
        dd 528566
        dd 1073741824
        dd 33554432
        dd 524391
        dd 125
        dd 2097214
        dd 6554652
        dd 32783
        dd 867
        dd 49
        dd 574
        dd 528438
        dd 886
        dd 805323574
        dd 268697622
        dd 2097726
        dd 55
        dd 263936
        window_scale_str = marble_rw + ($ - marble_initial)
        db 99,60,32,50,88,32,62,0
        align 16
        menu_main_titles = marble_rw + ($ - marble_initial)
        dq marble_L_str
        dq 0
        align 16
        menu_titles = marble_rw + ($ - marble_initial)
        dq menu_main_titles
        dq menu_settings_titles
        dq menu_about_titles
        dq 0
marble_initial_end:
align 8
marble_constructors:
marble_constructors_end:
virtual at 0x100600000
        align 4
rs_perlin_conf:
        rb 24
        align 8
rs_sgen_reg:
        rb 24
        align 4
wave_shot_index:
        dd 0
        align 16
phaser_alps_a1:
        rb 24
        align 16
phaser_alps_zm1:
        rb 24
        align 4
phaser_sample_rate:
        dd 0x00000000
        align 4
phaser_fb:
        dd 0x00000000
        align 4
phaser_lfoPhase:
        dd 0x00000000
        align 4
phaser_depth:
        dd 0x00000000
        align 4
phaser_zm1:
        dd 0x00000000
        align 4
phaser_dmin:
        dd 0x00000000
        align 4
phaser_dmax:
        dd 0x00000000
        align 4
phaser_lfoInc:
        dd 0x00000000
        align 8
rs_gen_reg:
        rb 32
        align 8
game:
        rb 7128
        align 8
menu_settings_titles:
        rb 8
        align 8
menu_about_titles:
        rb 8
        align 4
seed:
        dd 0
        align 4
ticks:
        rb 4
        align 8
heap:
        rb 8
        align 16
pixels:
        rb 1048576
        align 16
voices:
        rb 176
        align 4
voice_count:
        rb 4
align 16
marble_rw:
        rb marble_initial_end - marble_initial
end virtual
