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
        call helio_log
        cvtsd2ss xmm0, xmm0
        pop rbp
        ret
        align 8
helio_LCPI2_0:
        dq 0x3f50624dd2f1a9fc
        align 16, 0x90
pow:
        movsd xmm2, qword[helio_LCPI2_0]
        ucomisd xmm2, xmm0
        jbe helio_LBB2_2
        xorpd xmm0, xmm0
        ret
helio_LBB2_2:
        push rbp
        mov rbp, rsp
        sub rsp, 16
        movsd qword[rbp - 8], xmm1
        call helio_log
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
        call helio_log
        cvtsd2ss xmm0, xmm0
        mulss xmm0, dword[rbp - 4]
        cvtss2sd xmm0, xmm0
        call exp
        cvtsd2ss xmm0, xmm0
        add rsp, 16
        pop rbp
        ret
        align 16, 0x90
helio_abs:
        push rbp
        mov rbp, rsp
        mov eax, edi
        neg eax
        cmovs eax, edi
        pop rbp
        ret
        align 16
helio_LCPI5_0:
        dq 0x8000000000000000
        dq 0x8000000000000000
        align 16, 0x90
helio_fabs:
        push rbp
        mov rbp, rsp
        movapd xmm1, dqword[helio_LCPI5_0]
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
helio_LCPI7_0:
        dq 0x3fe0000000000000
        align 16, 0x90
round:
        push rbp
        mov rbp, rsp
        addsd xmm0, qword[helio_LCPI7_0]
        cvttpd2dq xmm0, xmm0
        cvtdq2pd xmm0, xmm0
        pop rbp
        ret
        align 8
helio_LCPI8_0:
        dq 0x3fe0000000000000
        align 16, 0x90
roundf:
        push rbp
        mov rbp, rsp
        cvtss2sd xmm0, xmm0
        addsd xmm0, qword[helio_LCPI8_0]
        cvttpd2dq xmm0, xmm0
        cvtdq2ps xmm0, xmm0
        pop rbp
        ret
        align 16, 0x90
strchr:
        movzx ecx, byte[rdi]
        test cl, cl
        je helio_LBB9_1
        push rbp
        mov rbp, rsp
        mov rax, rdi
        movsx edx, sil
        align 16, 0x90
helio_LBB9_4:
        movsx ecx, cl
        cmp edx, ecx
        je helio_LBB9_7
        movzx ecx, byte[rax + 1]
        inc rax
        test cl, cl
        jne helio_LBB9_4
        xor eax, eax
helio_LBB9_7:
        pop rbp
        ret
helio_LBB9_1:
        xor eax, eax
        ret
        align 16, 0x90
strlen:
        push rbp
        mov rbp, rsp
        cmp byte[rdi], 0
        je helio_LBB10_4
        xor eax, eax
        align 16, 0x90
helio_LBB10_2:
        cmp byte[rdi + rax + 1], 0
        lea rax, [rax + 1]
        jne helio_LBB10_2
        pop rbp
        ret
helio_LBB10_4:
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
helio_LCPI21_0:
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
        ucomisd xmm1, qword[helio_LCPI21_0]
        jbe helio_LBB21_1
        movaps xmm2, dqword[rbp - 48]
        divss xmm2, xmm0
        movaps xmm1, dqword[rbp - 32]
        divss xmm1, xmm0
        unpcklps xmm2, xmm1
        movss xmm1, dword[rbp - 4]
        divss xmm1, xmm0
        jmp helio_LBB21_3
helio_LBB21_1:
        xorps xmm1, xmm1
        xorps xmm2, xmm2
helio_LBB21_3:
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
helio_LCPI30_0:
        dd 0x80000000
        dd 0x80000000
        dd 0x80000000
        dd 0x80000000
        align 8
helio_LCPI30_1:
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
        xorps xmm2, dqword[helio_LCPI30_0]
        xorps xmm0, xmm0
        cvtss2sd xmm0, xmm2
        call exp
        movsd xmm1, qword[helio_LCPI30_1]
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
helio_LCPI33_0:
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
        lea rcx, [helio_LCPI33_0]
        movss xmm0, dword[rcx + 4*rax]
        pop rbp
        ret
        align 16
helio_LCPI34_0:
        dq 0x8000000000000000
        dq 0x8000000000000000
        align 8
helio_LCPI34_1:
        dq 0x3f50624dd2f1a9fc
helio_LCPI34_2:
        dd 0xbf800000
        dd 0x3f800000
        align 16, 0x90
rs_pow:
        movaps xmm4, xmm0
        cvtss2sd xmm0, xmm0
        xorps xmm2, xmm2
        ucomiss xmm4, xmm2
        ja helio_LBB34_2
        xorps xmm0, dqword[helio_LCPI34_0]
helio_LBB34_2:
        push rbp
        mov rbp, rsp
        sub rsp, 16
        xorps xmm2, xmm2
        movsd xmm3, qword[helio_LCPI34_1]
        ucomisd xmm3, xmm0
        ja helio_LBB34_4
        cvtss2sd xmm1, xmm1
        movsd qword[rbp - 16], xmm1
        movss dword[rbp - 4], xmm4
        call helio_log
        mulsd xmm0, qword[rbp - 16]
        call exp
        movss xmm4, dword[rbp - 4]
        movapd xmm2, xmm0
helio_LBB34_4:
        xorpd xmm0, xmm0
        xor eax, eax
        ucomiss xmm4, xmm0
        setae al
        lea rcx, [helio_LCPI34_2]
        movss xmm0, dword[rcx + 4*rax]
        cvtss2sd xmm0, xmm0
        mulsd xmm0, xmm2
        cvtsd2ss xmm0, xmm0
        add rsp, 16
        pop rbp
        ret
        align 8
helio_LCPI35_0:
        dq 0x401921fb54442d18
helio_LCPI35_1:
        dq 0xc01921fb54442d18
        align 16, 0x90
rs_clamp_angle:
        push rbp
        mov rbp, rsp
        cvtss2sd xmm1, xmm0
        ucomisd xmm1, qword[helio_LCPI35_0]
        jbe helio_LBB35_2
        addsd xmm1, qword[helio_LCPI35_1]
        jmp helio_LBB35_4
helio_LBB35_2:
        movsd xmm2, qword[helio_LCPI35_1]
        ucomisd xmm2, xmm1
        jbe helio_LBB35_5
        addsd xmm1, qword[helio_LCPI35_0]
helio_LBB35_4:
        xorps xmm0, xmm0
        cvtsd2ss xmm0, xmm1
helio_LBB35_5:
        pop rbp
        ret
        align 8
helio_LCPI36_0:
        dq 0x3ff0000000000000
        align 16, 0x90
rs_linear_interpolate:
        push rbp
        mov rbp, rsp
        cvtss2sd xmm0, xmm0
        cvtss2sd xmm3, xmm2
        movsd xmm4, qword[helio_LCPI36_0]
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
helio_LCPI38_0:
        dq 0x3fe0000000000000
helio_LCPI38_1:
        dq 0x3fb999999999999a
        align 16, 0x90
rs_perlin_configure:
        push rbp
        mov rbp, rsp
        movss dword[rs_perlin_conf], xmm0
        mov dword[rs_perlin_conf+4], edi
        movss dword[rs_perlin_conf+8], xmm1
        cvtss2sd xmm0, xmm0
        addsd xmm0, qword[helio_LCPI38_0]
        movss dword[rs_perlin_conf+12], xmm2
        cvttpd2dq xmm0, xmm0
        cvtdq2ps xmm0, xmm0
        cvtss2sd xmm0, xmm0
        addsd xmm0, qword[helio_LCPI38_1]
        mov dword[rs_perlin_conf+20], esi
        cvttsd2si eax, xmm0
        mov dword[rs_perlin_conf+16], eax
        pop rbp
        ret
        align 8
helio_LCPI39_0:
        dq 0xbe10000000000000
helio_LCPI39_1:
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
        mulsd xmm0, qword[helio_LCPI39_0]
        addsd xmm0, qword[helio_LCPI39_1]
        cvtsd2ss xmm0, xmm0
        pop rbp
        ret
        align 8
helio_LCPI40_0:
        dq 0xbe10000000000000
helio_LCPI40_1:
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
        mulsd xmm0, qword[helio_LCPI40_0]
        addsd xmm0, qword[helio_LCPI40_1]
        cvtsd2ss xmm0, xmm0
        pop rbp
        ret
        align 4
helio_LCPI41_0:
        dd 0x3f800000
        align 8
helio_LCPI41_1:
        dq 0x4008000000000000
        align 16, 0x90
rs_interpolate:
        push rbp
        mov rbp, rsp
        movss xmm3, dword[helio_LCPI41_0]
        subss xmm3, xmm2
        movaps xmm4, xmm3
        mulss xmm4, xmm3
        cvtss2sd xmm5, xmm4
        movsd xmm6, qword[helio_LCPI41_1]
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
helio_LCPI42_0:
        dq 0x3e10000000000000
helio_LCPI42_1:
        dq 0x3ff0000000000000
helio_LCPI42_2:
        dq 0x3fb0000000000000
helio_LCPI42_3:
        dq 0x3fc0000000000000
helio_LCPI42_4:
        dq 0x3fd0000000000000
helio_LCPI42_6:
        dq 0x4008000000000000
        align 4
helio_LCPI42_5:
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
        movsd xmm10, qword[helio_LCPI42_0]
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
        movsd xmm7, qword[helio_LCPI42_1]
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
        mulsd xmm0, qword[helio_LCPI42_2]
        addss xmm8, xmm15
        movaps xmm1, xmm8
        addss xmm1, xmm4
        addss xmm1, xmm6
        cvtss2sd xmm1, xmm1
        mulsd xmm1, qword[helio_LCPI42_3]
        addsd xmm1, xmm0
        addss xmm9, xmm4
        movsd xmm0, qword[rbp - 40]
        cvtsd2ss xmm0, xmm0
        cvtsd2ss xmm13, xmm13
        cvtsd2ss xmm14, xmm5
        cvtss2sd xmm5, xmm0
        movsd xmm12, qword[helio_LCPI42_4]
        mulsd xmm5, xmm12
        addss xmm9, xmm6
        addss xmm9, xmm13
        xorps xmm4, xmm4
        cvtss2sd xmm4, xmm9
        addsd xmm5, xmm1
        mulsd xmm4, qword[helio_LCPI42_2]
        addss xmm14, xmm0
        addss xmm2, xmm14
        addss xmm2, xmm10
        xorps xmm1, xmm1
        cvtss2sd xmm1, xmm2
        mulsd xmm1, qword[helio_LCPI42_3]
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
        movsd xmm7, qword[helio_LCPI42_2]
        mulsd xmm4, xmm7
        addss xmm3, xmm0
        cvtss2sd xmm3, xmm3
        movsd xmm8, qword[helio_LCPI42_3]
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
        movss xmm1, dword[helio_LCPI42_5]
        movaps xmm3, xmm1
        movaps xmm10, dqword[rbp - 80]
        subss xmm3, xmm10
        movaps xmm7, xmm3
        mulss xmm7, xmm3
        xorps xmm8, xmm8
        cvtss2sd xmm8, xmm7
        movsd xmm2, qword[helio_LCPI42_6]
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
helio_LCPI43_0:
        dd 0x7fc00000
helio_LCPI43_1:
        dd 0x3f800000
        align 16, 0x90
rs_perlin:
        push rbp
        mov rbp, rsp
        push rbx
        sub rsp, 40
        mov ebx, dword[rs_perlin_conf+4]
        test ebx, ebx
        jle helio_LBB43_1
        movaps xmm3, xmm0
        movss xmm0, dword[rs_perlin_conf+8]
        mov eax, ebx
        and eax, 7
        cmp ebx, 8
        jae helio_LBB43_4
        movss xmm2, dword[helio_LCPI43_1]
        xorps xmm4, xmm4
        jmp helio_LBB43_6
helio_LBB43_1:
        movss xmm0, dword[helio_LCPI43_0]
        jmp helio_LBB43_11
helio_LBB43_4:
        mov ecx, ebx
        and ecx, 2147483640
        movss xmm2, dword[helio_LCPI43_1]
        xorps xmm4, xmm4
        align 16, 0x90
helio_LBB43_5:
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
        jne helio_LBB43_5
helio_LBB43_6:
        test eax, eax
        je helio_LBB43_8
        align 16, 0x90
helio_LBB43_7:
        addss xmm4, xmm2
        mulss xmm2, xmm0
        dec eax
        jne helio_LBB43_7
helio_LBB43_8:
        movss dword[rbp - 16], xmm4
        movss xmm2, dword[rs_perlin_conf]
        xorps xmm0, xmm0
        cvtsi2ss xmm0, dword[rs_perlin_conf+20]
        movss dword[rbp - 28], xmm0
        movss xmm0, dword[rs_perlin_conf+12]
        movss dword[rbp - 24], xmm0
        xorps xmm0, xmm0
        movss xmm4, dword[helio_LCPI43_1]
        movss xmm5, dword[rs_perlin_conf+8]
        movss dword[rbp - 20], xmm5
        movss dword[rbp - 36], xmm1
        movss dword[rbp - 32], xmm3
        align 16, 0x90
helio_LBB43_9:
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
        jne helio_LBB43_9
        divss xmm0, dword[rbp - 16]
helio_LBB43_11:
        add rsp, 40
        pop rbx
        pop rbp
        ret
        align 4
helio_LCPI44_0:
        dd 0x7fc00000
helio_LCPI44_1:
        dd 0x3f800000
        align 8
helio_LCPI44_2:
        dq 0xbe10000000000000
helio_LCPI44_3:
        dq 0x3ff0000000000000
        align 16, 0x90
rs_quad_noise:
        mov eax, dword[rs_perlin_conf+4]
        test eax, eax
        jle helio_LBB44_1
        movss xmm2, dword[rs_perlin_conf+8]
        mov ecx, eax
        and ecx, 7
        cmp eax, 8
        jae helio_LBB44_4
        movss xmm4, dword[helio_LCPI44_1]
        xorps xmm3, xmm3
        jmp helio_LBB44_6
helio_LBB44_1:
        movss xmm0, dword[helio_LCPI44_0]
        ret
helio_LBB44_4:
        mov edx, eax
        and edx, 2147483640
        movss xmm4, dword[helio_LCPI44_1]
        xorps xmm3, xmm3
        align 16, 0x90
helio_LBB44_5:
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
        jne helio_LBB44_5
helio_LBB44_6:
        test ecx, ecx
        je helio_LBB44_8
        align 16, 0x90
helio_LBB44_7:
        addss xmm3, xmm4
        mulss xmm4, xmm2
        dec ecx
        jne helio_LBB44_7
helio_LBB44_8:
        push rbp
        mov rbp, rsp
        xorps xmm4, xmm4
        cvtsi2ss xmm4, dword[rs_perlin_conf+20]
        movss xmm5, dword[rs_perlin_conf]
        movss xmm6, dword[rs_perlin_conf+12]
        xorps xmm2, xmm2
        movss xmm7, dword[helio_LCPI44_1]
        movss xmm8, dword[rs_perlin_conf+8]
        movsd xmm9, qword[helio_LCPI44_2]
        movsd xmm10, qword[helio_LCPI44_3]
        pop rbp
        align 16, 0x90
helio_LBB44_9:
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
        jne helio_LBB44_9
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
        je helio_LBB46_12
        add edi, 15
        and edi, -16
        jmp helio_LBB46_2
        align 16, 0x90
helio_LBB46_6:
        xor ecx, ecx
helio_LBB46_7:
        mov edx, dword[rax + 8]
        mov esi, edx
        sub esi, edi
        jae helio_LBB46_8
helio_LBB46_11:
        mov rax, rcx
        test rcx, rcx
        je helio_LBB46_12
helio_LBB46_2:
        cmp dword[rax + 12], 0
        mov rcx, qword[rax]
        jne helio_LBB46_11
        jmp helio_LBB46_3
        align 16, 0x90
helio_LBB46_5:
        mov edx, dword[rcx + 8]
        mov esi, dword[rax + 8]
        add edx, esi
        add edx, 16
        mov dword[rax + 8], edx
        mov rcx, qword[rcx]
        mov qword[rax], rcx
helio_LBB46_3:
        test rcx, rcx
        je helio_LBB46_6
        cmp dword[rcx + 12], 0
        je helio_LBB46_5
        jmp helio_LBB46_7
helio_LBB46_12:
        xor edi, edi
        xor esi, esi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        xor r9d, r9d
        call helio_call
        xor eax, eax
        pop rbp
        ret
helio_LBB46_8:
        lea r8, [rdi + 16]
        cmp r8, rdx
        jae helio_LBB46_10
        lea rdx, [rax + rdi]
        add rdx, 16
        add esi, -16
        mov qword[rax + rdi + 16], rcx
        mov dword[rax + rdi + 24], esi
        mov dword[rax + rdi + 28], 0
        mov qword[rax], rdx
        mov dword[rax + 8], edi
        mov edx, edi
helio_LBB46_10:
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
        je helio_LBB47_2
        mov dword[rax - 4], 0
helio_LBB47_2:
        mov rax, qword[rs_sgen_reg+16]
        test rax, rax
        je helio_LBB47_4
        mov dword[rax - 4], 0
helio_LBB47_4:
        pop rbp
        ret
        align 16, 0x90
free:
        push rbp
        mov rbp, rsp
        test rdi, rdi
        je helio_LBB48_2
        mov dword[rdi - 4], 0
helio_LBB48_2:
        pop rbp
        ret
        align 4
helio_LCPI49_0:
        dd 0x3f800000
helio_LCPI49_1:
        dd 0x46fffe00
helio_LCPI49_2:
        dd 0xbf800000
helio_LCPI49_3:
        dd 0xc6fffe00
        align 16, 0x90
rs_sgen_wave_out:
        movsxd rax, dword[rs_sgen_reg]
        test rax, rax
        jle helio_LBB49_4
        push rbp
        mov rbp, rsp
        mov rcx, qword[rs_sgen_reg+8]
        imul edi, eax
        mov rdx, qword[rs_sgen_reg+16]
        xor esi, esi
        movss xmm0, dword[helio_LCPI49_0]
        movss xmm1, dword[helio_LCPI49_1]
        movss xmm2, dword[helio_LCPI49_2]
        movss xmm3, dword[helio_LCPI49_3]
        align 16, 0x90
helio_LBB49_2:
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
        jne helio_LBB49_2
        pop rbp
helio_LBB49_4:
        ret
        align 4
helio_LCPI50_0:
        dd 0x46ac4400
helio_LCPI50_1:
        dd 0x472c4400
        align 8
helio_LCPI50_2:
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
        movss xmm0, dword[helio_LCPI50_0]
        movss xmm1, dword[rbp - 16]
        divss xmm1, xmm0
        movss dword[phaser_dmin], xmm1
        movss xmm1, dword[rbp - 20]
        divss xmm1, xmm0
        movss xmm0, dword[rbp - 24]
        divss xmm0, dword[helio_LCPI50_1]
        cvtss2sd xmm0, xmm0
        mulsd xmm0, qword[helio_LCPI50_2]
        movss dword[phaser_dmax], xmm1
        cvtsd2ss xmm0, xmm0
        movss dword[phaser_lfoInc], xmm0
        add rsp, 32
        pop rbp
        ret
        align 4
helio_LCPI51_0:
        dd 0x3f000000
        align 16, 0x90
phaser_set_range:
        push rbp
        mov rbp, rsp
        movss xmm2, dword[phaser_sample_rate]
        mulss xmm2, dword[helio_LCPI51_0]
        divss xmm0, xmm2
        movss dword[phaser_dmin], xmm0
        divss xmm1, xmm2
        movss dword[phaser_dmax], xmm1
        pop rbp
        ret
        align 8
helio_LCPI52_0:
        dq 0x401921fb54442d18
        align 16, 0x90
phaser_set_rate:
        push rbp
        mov rbp, rsp
        divss xmm0, dword[phaser_sample_rate]
        cvtss2sd xmm0, xmm0
        mulsd xmm0, qword[helio_LCPI52_0]
        cvtsd2ss xmm0, xmm0
        movss dword[phaser_lfoInc], xmm0
        pop rbp
        ret
        align 8
helio_LCPI53_0:
        dq 0x3fe0000000000000
helio_LCPI53_1:
        dq 0x3ff0000000000000
helio_LCPI53_2:
        dq 0x401921fb54442d18
helio_LCPI53_3:
        dq 0xc01921fb54442d18
        align 4
helio_LCPI53_4:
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
        je helio_LBB53_1
        mov rcx, qword[rs_sgen_reg+8]
        imul eax, dword[rs_sgen_reg]
        add eax, edi
        cdqe
        movss xmm0, dword[rcx + 4*rax]
        cvtss2sd xmm0, xmm0
        movsd xmm1, qword[helio_LCPI53_0]
        mulsd xmm0, xmm1
        addsd xmm0, xmm1
        jmp helio_LBB53_3
helio_LBB53_1:
        movss xmm0, dword[phaser_lfoPhase]
        cvtss2sd xmm0, xmm0
        movss dword[rbp - 12], xmm4
        movss dword[rbp - 8], xmm2
        movss dword[rbp - 4], xmm3
        call sin
        movss xmm3, dword[rbp - 4]
        movss xmm2, dword[rbp - 8]
        movss xmm4, dword[rbp - 12]
        addsd xmm0, qword[helio_LCPI53_1]
        mulsd xmm0, qword[helio_LCPI53_0]
helio_LBB53_3:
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
        ucomisd xmm2, qword[helio_LCPI53_2]
        jb helio_LBB53_5
        addsd xmm2, qword[helio_LCPI53_3]
        xorps xmm1, xmm1
        cvtsd2ss xmm1, xmm2
helio_LBB53_5:
        movss dword[phaser_lfoPhase], xmm1
        movss xmm2, dword[helio_LCPI53_4]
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
helio_LCPI54_0:
        dd 0x3f800000
        align 16, 0x90
phaser_alps_delay:
        push rbp
        mov rbp, rsp
        movss xmm1, dword[helio_LCPI54_0]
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
helio_LCPI56_0:
        dq 0x3e10000000000000
helio_LCPI56_1:
        dq 0x3ff0000000000000
helio_LCPI56_2:
        dq 0x3fd999999999999a
helio_LCPI56_3:
        dq 0x3fd3333340000000
        align 16, 0x90
rs_sgen_func_speaker:
        movsxd rax, dword[rs_sgen_reg]
        test rax, rax
        jle helio_LBB56_5
        push rbp
        mov rbp, rsp
        push rbx
        mov rcx, qword[rs_sgen_reg+8]
        imul edi, eax
        movsxd rdx, edi
        mov dword[rcx + 4*rdx], -1108944934
        cmp eax, 1
        je helio_LBB56_4
        mov edx, edi
        dec rax
        xor r8d, r8d
        movsd xmm0, qword[helio_LCPI56_0]
        movsd xmm1, qword[helio_LCPI56_1]
        movsd xmm2, qword[helio_LCPI56_2]
        movsd xmm3, qword[helio_LCPI56_3]
        xor r9d, r9d
        align 16, 0x90
helio_LBB56_3:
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
        jne helio_LBB56_3
helio_LBB56_4:
        pop rbx
        pop rbp
helio_LBB56_5:
        ret
        align 8
helio_LCPI57_0:
        dq 0xbe10000000000000
helio_LCPI57_1:
        dq 0x3ff0000000000000
        align 16, 0x90
rs_sgen_func_noise:
        movsxd rax, dword[rs_sgen_reg]
        test rax, rax
        jle helio_LBB57_4
        push rbp
        mov rbp, rsp
        mov rcx, qword[rs_sgen_reg+8]
        imul edi, eax
        mov edx, esi
        shl edx, 13
        movsd xmm0, qword[helio_LCPI57_0]
        movsd xmm1, qword[helio_LCPI57_1]
        align 16, 0x90
helio_LBB57_2:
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
        jne helio_LBB57_2
        pop rbp
helio_LBB57_4:
        ret
        align 8
helio_LCPI58_0:
        dq 0x401921fb54442d18
helio_LCPI58_1:
        dq 0x40e5888000000000
helio_LCPI58_2:
        dd 0xbf800000
        dd 0x3f800000
helio_LCPI58_4:
        dq 0x3f50624dd2f1a9fc
        align 16
helio_LCPI58_3:
        dq 0x8000000000000000
        dq 0x8000000000000000
        align 16, 0x90
rs_sgen_func_sin:
        cmp dword[rs_sgen_reg], 0
        jle helio_LBB58_8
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
        mulsd xmm0, qword[helio_LCPI58_0]
        movsd qword[rbp - 56], xmm0
        xorps xmm0, xmm0
        cvtss2sd xmm0, xmm1
        movsd qword[rbp - 48], xmm0
        xor r14d, r14d
        lea r15, [helio_LCPI58_2]
        jmp helio_LBB58_2
        align 16, 0x90
helio_LBB58_6:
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
        jge helio_LBB58_7
helio_LBB58_2:
        xorps xmm0, xmm0
        cvtsi2sd xmm0, r14d
        mulsd xmm0, qword[rbp - 56]
        divsd xmm0, qword[helio_LCPI58_1]
        call sin
        cvtsd2ss xmm0, xmm0
        xor r12d, r12d
        xorps xmm1, xmm1
        ucomiss xmm0, xmm1
        setae r13b
        cvtss2sd xmm0, xmm0
        ja helio_LBB58_4
        xorps xmm0, dqword[helio_LCPI58_3]
helio_LBB58_4:
        xorps xmm1, xmm1
        movsd xmm2, qword[helio_LCPI58_4]
        ucomisd xmm2, xmm0
        ja helio_LBB58_6
        call helio_log
        mulsd xmm0, qword[rbp - 48]
        call exp
        movapd xmm1, xmm0
        jmp helio_LBB58_6
helio_LBB58_7:
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
helio_LBB58_8:
        ret
        align 8
helio_LCPI59_0:
        dq 0x401921fb54442d18
helio_LCPI59_1:
        dq 0x40e5888000000000
helio_LCPI59_3:
        dq 0x3f50624dd2f1a9fc
helio_LCPI59_4:
        dd 0xbf800000
        dd 0x3f800000
        align 16
helio_LCPI59_2:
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
        jle helio_LBB59_11
        mov ebx, edi
        xorps xmm2, xmm2
        cvtss2sd xmm2, xmm0
        movsd xmm0, qword[helio_LCPI59_0]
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
        lea r15, [helio_LCPI59_4]
        jmp helio_LBB59_2
        align 16, 0x90
helio_LBB59_10:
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
        jge helio_LBB59_11
helio_LBB59_2:
        xorps xmm1, xmm1
        cvtsi2sd xmm1, r14d
        movsd xmm0, qword[rbp - 64]
        movsd qword[rbp - 32], xmm1
        mulsd xmm0, xmm1
        divsd xmm0, qword[helio_LCPI59_1]
        call sin
        xorpd xmm2, xmm2
        xorps xmm4, xmm4
        cvtsd2ss xmm4, xmm0
        xorps xmm1, xmm1
        cvtss2sd xmm1, xmm4
        ucomiss xmm4, xmm2
        ja helio_LBB59_4
        xorps xmm1, dqword[helio_LCPI59_2]
helio_LBB59_4:
        xorpd xmm0, xmm0
        movsd xmm3, qword[helio_LCPI59_3]
        ucomisd xmm3, xmm1
        ja helio_LBB59_6
        movapd xmm0, xmm1
        movss dword[rbp - 36], xmm4
        call helio_log
        mulsd xmm0, qword[rbp - 56]
        call exp
        movss xmm4, dword[rbp - 36]
        xorps xmm2, xmm2
helio_LBB59_6:
        movsd xmm3, qword[rbp - 32]
        mulsd xmm3, qword[rbp - 72]
        xor eax, eax
        ucomiss xmm4, xmm2
        setae al
        movss xmm1, dword[r15 + 4*rax]
        cvtss2sd xmm1, xmm1
        divsd xmm3, qword[helio_LCPI59_1]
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
        ja helio_LBB59_8
        xorps xmm0, dqword[helio_LCPI59_2]
helio_LBB59_8:
        xorpd xmm1, xmm1
        movsd xmm3, qword[helio_LCPI59_3]
        ucomisd xmm3, xmm0
        ja helio_LBB59_10
        movss dword[rbp - 32], xmm4
        call helio_log
        mulsd xmm0, qword[rbp - 48]
        call exp
        movss xmm4, dword[rbp - 32]
        xorps xmm2, xmm2
        movapd xmm1, xmm0
        jmp helio_LBB59_10
helio_LBB59_11:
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
        jle helio_LBB60_4
        push rbp
        mov rbp, rsp
        mov rcx, qword[rs_sgen_reg+8]
        imul esi, eax
        imul edx, eax
        imul edi, eax
        align 16, 0x90
helio_LBB60_2:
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
        jne helio_LBB60_2
        pop rbp
helio_LBB60_4:
        ret
        align 16, 0x90
rs_sgen_func_mult:
        movsxd rcx, dword[rs_sgen_reg]
        test rcx, rcx
        jle helio_LBB61_7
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
        je helio_LBB61_4
        mov r9d, ecx
        and r9d, 2147483646
        mov r10d, esi
        mov r11d, edx
        mov ebx, edi
        xor r8d, r8d
        align 16, 0x90
helio_LBB61_3:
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
        jne helio_LBB61_3
helio_LBB61_4:
        test cl, 1
        je helio_LBB61_6
        add esi, r8d
        movsxd rcx, esi
        movss xmm0, dword[rax + 4*rcx]
        add edx, r8d
        movsxd rcx, edx
        mulss xmm0, dword[rax + 4*rcx]
        add edi, r8d
        movsxd rcx, edi
        movss dword[rax + 4*rcx], xmm0
helio_LBB61_6:
        pop rbx
        pop r14
        pop rbp
helio_LBB61_7:
        ret
        align 8
helio_LCPI62_0:
        dq 0x3ff0000000000000
helio_LCPI62_1:
        dq 0x3f60000000000000
        align 16
helio_LCPI62_2:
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
        movsd xmm0, qword[helio_LCPI62_0]
        movapd xmm2, xmm0
        divsd xmm2, xmm1
        xorps xmm1, xmm1
        cvtsd2ss xmm1, xmm2
        movss dword[rbp - 24], xmm1
        test esi, esi
        jle helio_LBB62_7
        mov r8, qword[rs_sgen_reg+8]
        imul ebx, esi
        xor ecx, ecx
        align 16, 0x90
helio_LBB62_2:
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
        jne helio_LBB62_2
        mov rax, qword[rs_sgen_reg+8]
        mov ecx, ebx
        xor edx, edx
        movsd xmm1, qword[helio_LCPI62_1]
        align 16, 0x90
helio_LBB62_4:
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
        jne helio_LBB62_4
        mov dword[r14 - 4], 0
        mov rcx, qword[rs_sgen_reg+8]
        mov rax, rsi
        dec rax
        je helio_LBB62_6
        mov edi, esi
        and edi, 2147483646
        xorpd xmm0, xmm0
        xor edx, edx
        movaps xmm1, dqword[helio_LCPI62_2]
        mov r8d, ebx
        align 16, 0x90
helio_LBB62_10:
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
        jne helio_LBB62_10
        test sil, 1
        je helio_LBB62_13
helio_LBB62_12:
        add edx, ebx
        movsxd rdx, edx
        movss xmm1, dword[rcx + 4*rdx]
        movaps xmm2, dqword[helio_LCPI62_2]
        xorps xmm2, xmm1
        maxss xmm1, xmm2
        maxss xmm0, xmm1
helio_LBB62_13:
        movss xmm1, dword[rbp - 20]
        divss xmm1, xmm0
        mov rcx, qword[rs_sgen_reg+8]
        test rax, rax
        je helio_LBB62_14
        mov edx, esi
        and edx, 2147483646
        xor eax, eax
        mov edi, ebx
        align 16, 0x90
helio_LBB62_16:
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
        jne helio_LBB62_16
        test sil, 1
        jne helio_LBB62_18
        jmp helio_LBB62_19
helio_LBB62_7:
        test r14, r14
        je helio_LBB62_19
        mov dword[r14 - 4], 0
        jmp helio_LBB62_19
helio_LBB62_6:
        xor edx, edx
        xorpd xmm0, xmm0
        test sil, 1
        jne helio_LBB62_12
        jmp helio_LBB62_13
helio_LBB62_14:
        xor eax, eax
        test sil, 1
        je helio_LBB62_19
helio_LBB62_18:
        add ebx, eax
        movsxd rax, ebx
        mulss xmm1, dword[rcx + 4*rax]
        movss dword[rcx + 4*rax], xmm1
helio_LBB62_19:
        add rsp, 16
        pop rbx
        pop r14
        pop rbp
        ret
        align 4
helio_LCPI63_0:
        dd 0x3f800000
helio_LCPI63_1:
        dd 0xbf800000
        align 16, 0x90
rs_sgen_func_limiter:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov ebx, edi
        movss xmm1, dword[helio_LCPI63_0]
        divss xmm1, xmm0
        movaps xmm0, xmm1
        call rs_sgen_func_normalize
        movss xmm4, dword[helio_LCPI63_0]
        movsxd rax, dword[rs_sgen_reg]
        test rax, rax
        jle helio_LBB63_3
        mov rcx, qword[rs_sgen_reg+8]
        imul ebx, eax
        movss xmm0, dword[helio_LCPI63_1]
        align 16, 0x90
helio_LBB63_2:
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
        jne helio_LBB63_2
helio_LBB63_3:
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
        jne helio_LBB64_7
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
        jl helio_LBB64_4
        mov r8, 9223372036854775806
        and r8, rsi
        xor ecx, ecx
        mov r9d, edi
        align 16, 0x90
helio_LBB64_3:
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
        jne helio_LBB64_3
helio_LBB64_4:
        test sil, 1
        je helio_LBB64_6
        add edx, edi
        add edi, ecx
        movsxd rsi, edi
        mulss xmm0, dword[rax + 4*rsi]
        add edx, ecx
        movsxd rcx, edx
        addss xmm0, dword[rax + 4*rcx]
        movss dword[rax + 4*rcx], xmm0
helio_LBB64_6:
        pop rbp
helio_LBB64_7:
        ret
        align 8
helio_LCPI65_0:
        dq 0x3ff0000000000000
helio_LCPI65_1:
        dq 0x3f50624dd2f1a9fc
        align 16, 0x90
rs_sgen_func_lowpass:
        mov eax, dword[rs_sgen_reg]
        test eax, eax
        jle helio_LBB65_7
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
        jne helio_LBB65_2
helio_LBB65_6:
        add rsp, 24
        pop rbx
        pop r14
        pop r15
        pop rbp
helio_LBB65_7:
        ret
helio_LBB65_2:
        mov ebx, esi
        cvtss2sd xmm4, xmm0
        xorps xmm0, xmm0
        cvtss2sd xmm0, xmm2
        movsd qword[rbp - 40], xmm0
        mov r15d, 1
        movsd xmm5, qword[helio_LCPI65_0]
        movsd xmm6, qword[helio_LCPI65_1]
        movss dword[rbp - 28], xmm1
        movsd qword[rbp - 48], xmm4
        jmp helio_LBB65_3
        align 16, 0x90
helio_LBB65_5:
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
        jge helio_LBB65_6
helio_LBB65_3:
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
        ja helio_LBB65_5
        call helio_log
        mulsd xmm0, qword[rbp - 40]
        call exp
        movsd xmm6, qword[helio_LCPI65_1]
        movsd xmm5, qword[helio_LCPI65_0]
        movsd xmm4, qword[rbp - 48]
        movss xmm1, dword[rbp - 28]
        xorps xmm2, xmm2
        cvtsd2ss xmm2, xmm0
        mov rcx, qword[rs_sgen_reg+8]
        mov eax, dword[rs_sgen_reg]
        jmp helio_LBB65_5
        align 8
helio_LCPI66_0:
        dq 0x3ff0000000000000
helio_LCPI66_1:
        dq 0x3f50624dd2f1a9fc
        align 16, 0x90
rs_sgen_func_highpass:
        mov eax, dword[rs_sgen_reg]
        test eax, eax
        jle helio_LBB66_7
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
        jne helio_LBB66_2
helio_LBB66_6:
        add rsp, 24
        pop rbx
        pop r14
        pop r15
        pop rbp
helio_LBB66_7:
        ret
helio_LBB66_2:
        mov ebx, esi
        cvtss2sd xmm4, xmm0
        xorps xmm0, xmm0
        cvtss2sd xmm0, xmm2
        movsd qword[rbp - 40], xmm0
        mov r15d, 1
        movsd xmm5, qword[helio_LCPI66_0]
        movsd xmm6, qword[helio_LCPI66_1]
        movss dword[rbp - 28], xmm1
        movsd qword[rbp - 48], xmm4
        jmp helio_LBB66_3
        align 16, 0x90
helio_LBB66_5:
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
        jge helio_LBB66_6
helio_LBB66_3:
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
        ja helio_LBB66_5
        call helio_log
        mulsd xmm0, qword[rbp - 40]
        call exp
        movsd xmm6, qword[helio_LCPI66_1]
        movsd xmm5, qword[helio_LCPI66_0]
        movsd xmm4, qword[rbp - 48]
        movss xmm1, dword[rbp - 28]
        xorps xmm2, xmm2
        cvtsd2ss xmm2, xmm0
        mov rcx, qword[rs_sgen_reg+8]
        mov eax, dword[rs_sgen_reg]
        jmp helio_LBB66_5
        align 4
helio_LCPI67_0:
        dd 0x46ac4400
helio_LCPI67_1:
        dd 0x472c4400
        align 8
helio_LCPI67_2:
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
        movss xmm0, dword[helio_LCPI67_0]
        movss xmm1, dword[rbp - 40]
        divss xmm1, xmm0
        movss dword[phaser_dmin], xmm1
        movss xmm1, dword[rbp - 44]
        divss xmm1, xmm0
        movss dword[phaser_dmax], xmm1
        movss xmm0, dword[rbp - 48]
        divss xmm0, dword[helio_LCPI67_1]
        cvtss2sd xmm0, xmm0
        mulsd xmm0, qword[helio_LCPI67_2]
        cvtsd2ss xmm0, xmm0
        movss dword[phaser_lfoInc], xmm0
        mov esi, dword[rs_sgen_reg]
        lea eax, [rsi + 12]
        test eax, eax
        jle helio_LBB67_3
        mov rcx, qword[rs_sgen_reg+8]
        align 16, 0x90
helio_LBB67_2:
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
        jl helio_LBB67_2
helio_LBB67_3:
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
        jle helio_LBB68_7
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
        je helio_LBB68_4
        mov ebx, r10d
        and ebx, 2147483646
        xor r11d, r11d
        mov r14d, edi
        mov r8d, ecx
        align 16, 0x90
helio_LBB68_3:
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
        jne helio_LBB68_3
helio_LBB68_4:
        test r10b, 1
        je helio_LBB68_6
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
helio_LBB68_6:
        pop rbx
        pop r14
        pop rbp
helio_LBB68_7:
        ret
        align 16, 0x90
rs_gen_func_mult_add_value:
        movsxd rcx, dword[rs_gen_reg+4]
        test rcx, rcx
        jle helio_LBB69_7
        push rbp
        mov rbp, rsp
        mov rax, qword[rs_gen_reg+16]
        imul esi, ecx
        imul edi, ecx
        xor edx, edx
        cmp ecx, 1
        je helio_LBB69_4
        mov r8d, ecx
        and r8d, 2147483646
        xor edx, edx
        mov r9d, edi
        mov r10d, esi
        align 16, 0x90
helio_LBB69_3:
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
        jne helio_LBB69_3
helio_LBB69_4:
        test cl, 1
        je helio_LBB69_6
        add esi, edx
        movsxd rcx, esi
        mulss xmm0, dword[rax + 4*rcx]
        addss xmm1, xmm0
        add edi, edx
        movsxd rcx, edi
        movss dword[rax + 4*rcx], xmm1
helio_LBB69_6:
        pop rbp
helio_LBB69_7:
        ret
        align 8
helio_LCPI70_0:
        dq 0x3fe0000000000000
helio_LCPI70_1:
        dq 0x3fb999999999999a
        align 4
helio_LCPI70_2:
        dd 0x7fc00000
helio_LCPI70_3:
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
        addsd xmm0, qword[helio_LCPI70_0]
        mov dword[rs_perlin_conf+20], r12d
        cvttpd2dq xmm0, xmm0
        cvtdq2ps xmm0, xmm0
        cvtss2sd xmm0, xmm0
        addsd xmm0, qword[helio_LCPI70_1]
        cvttsd2si eax, xmm0
        mov dword[rs_perlin_conf+16], eax
        test r12, r12
        jle helio_LBB70_15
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
        movss xmm1, dword[helio_LCPI70_3]
        movss dword[rbp - 64], xmm2
        jmp helio_LBB70_2
        align 16, 0x90
helio_LBB70_14:
        mov r14, qword[rbp - 96]
        inc r14d
        cmp r14d, r12d
        je helio_LBB70_15
helio_LBB70_2:
        xorps xmm3, xmm3
        cvtsi2ss xmm3, r14d
        mov qword[rbp - 96], r14
        imul r14d, r12d
        add r14d, dword[rbp - 44]
        xor r15d, r15d
        movss dword[rbp - 68], xmm3
        jmp helio_LBB70_3
        align 16, 0x90
helio_LBB70_13:
        lea eax, [r14 + r15]
        cdqe
        mov rdx, qword[rbp - 104]
        movss dword[rdx + 4*rax], xmm0
        inc r15
        cmp r15, r12
        je helio_LBB70_14
helio_LBB70_3:
        movss xmm0, dword[helio_LCPI70_2]
        test r13d, r13d
        jle helio_LBB70_13
        xorps xmm4, xmm4
        movss xmm5, dword[rs_perlin_conf+8]
        movaps xmm0, xmm1
        cmp r13d, 8
        jb helio_LBB70_7
        mov eax, dword[rbp - 56]
        movaps xmm0, xmm1
        align 16, 0x90
helio_LBB70_6:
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
        jne helio_LBB70_6
helio_LBB70_7:
        cmp dword[rbp - 52], 0
        je helio_LBB70_10
        mov eax, dword[rbp - 52]
        align 16, 0x90
helio_LBB70_9:
        addss xmm4, xmm0
        mulss xmm0, xmm5
        dec eax
        jne helio_LBB70_9
helio_LBB70_10:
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
helio_LBB70_11:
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
        jne helio_LBB70_11
        divss xmm0, dword[rbp - 60]
        cvtss2sd xmm0, xmm0
        movsd xmm1, qword[helio_LCPI70_0]
        mulsd xmm0, xmm1
        addsd xmm0, xmm1
        cvtsd2ss xmm0, xmm0
        movss xmm1, dword[helio_LCPI70_3]
        jmp helio_LBB70_13
helio_LBB70_15:
        add rsp, 72
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
        align 8
helio_LCPI71_0:
        dq 0x3fe0000000000000
helio_LCPI71_1:
        dq 0x3fb999999999999a
helio_LCPI71_4:
        dq 0xbe10000000000000
helio_LCPI71_5:
        dq 0x3ff0000000000000
        align 4
helio_LCPI71_2:
        dd 0x7fc00000
helio_LCPI71_3:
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
        addsd xmm0, qword[helio_LCPI71_0]
        mov dword[rs_perlin_conf+20], eax
        cvttpd2dq xmm0, xmm0
        cvtdq2ps xmm0, xmm0
        cvtss2sd xmm0, xmm0
        addsd xmm0, qword[helio_LCPI71_1]
        cvttsd2si ecx, xmm0
        mov dword[rs_perlin_conf+16], ecx
        test rax, rax
        jle helio_LBB71_15
        xorps xmm0, xmm0
        cvtsi2ss xmm0, eax
        mov rcx, qword[rs_gen_reg+16]
        imul edi, dword[rs_gen_reg+4]
        mov edx, esi
        and edx, 7
        mov r8d, esi
        and r8d, 2147483640
        xor r9d, r9d
        movss xmm1, dword[helio_LCPI71_2]
        movss xmm2, dword[helio_LCPI71_3]
        movsd xmm3, qword[helio_LCPI71_4]
        movsd xmm4, qword[helio_LCPI71_5]
        movsd xmm5, qword[helio_LCPI71_0]
        jmp helio_LBB71_2
        align 16, 0x90
helio_LBB71_14:
        inc r9d
        cmp r9d, eax
        je helio_LBB71_15
helio_LBB71_2:
        xorps xmm6, xmm6
        cvtsi2ss xmm6, r9d
        mov r10d, r9d
        imul r10d, eax
        add r10d, edi
        xor r11d, r11d
        jmp helio_LBB71_3
        align 16, 0x90
helio_LBB71_13:
        lea ebx, [r10 + r11]
        movsxd rbx, ebx
        movss dword[rcx + 4*rbx], xmm7
        inc r11
        cmp r11, rax
        je helio_LBB71_14
helio_LBB71_3:
        movaps xmm7, xmm1
        test esi, esi
        jle helio_LBB71_13
        xorps xmm7, xmm7
        movss xmm8, dword[rs_perlin_conf+8]
        movaps xmm9, xmm2
        cmp esi, 8
        jb helio_LBB71_7
        mov ebx, r8d
        movaps xmm9, xmm2
        align 16, 0x90
helio_LBB71_6:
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
        jne helio_LBB71_6
helio_LBB71_7:
        test edx, edx
        je helio_LBB71_10
        mov ebx, edx
        align 16, 0x90
helio_LBB71_9:
        addss xmm7, xmm9
        mulss xmm9, xmm8
        dec ebx
        jne helio_LBB71_9
helio_LBB71_10:
        xorps xmm10, xmm10
        cvtsi2ss xmm10, r11d
        movss xmm11, dword[rs_perlin_conf]
        xorps xmm9, xmm9
        movss xmm12, dword[rs_perlin_conf+12]
        mov ebx, esi
        movaps xmm13, xmm2
        align 16, 0x90
helio_LBB71_11:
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
        jne helio_LBB71_11
        divss xmm9, xmm7
        xorps xmm7, xmm7
        cvtss2sd xmm7, xmm9
        mulsd xmm7, xmm5
        addsd xmm7, xmm5
        cvtsd2ss xmm7, xmm7
        jmp helio_LBB71_13
helio_LBB71_15:
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
        align 8
helio_LCPI72_0:
        dq 0x3e10000000000000
helio_LCPI72_1:
        dq 0x3ff0000000000000
helio_LCPI72_2:
        dq 0x3fe0000000000000
helio_LCPI72_4:
        dq 0x3f50624dd2f1a9fc
helio_LCPI72_5:
        dd 0xbf800000
        dd 0x3f800000
        align 16
helio_LCPI72_3:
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
        je helio_LBB72_4
        test edx, edx
        jle helio_LBB72_7
        movss xmm0, dword[rs_gen_reg+12]
        lea rax, [r9 + r9]
        xor edx, edx
        align 16, 0x90
helio_LBB72_3:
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
        jne helio_LBB72_3
        jmp helio_LBB72_7
helio_LBB72_4:
        test edx, edx
        jle helio_LBB72_7
        imul eax, esi, 285
        xorps xmm0, xmm0
        cvtsi2sd xmm0, dword[rbp - 48]
        imul edx, esi, 2334720
        xor edi, edi
        movsd xmm2, qword[helio_LCPI72_0]
        movsd xmm4, qword[helio_LCPI72_1]
        movsd xmm6, qword[helio_LCPI72_2]
        align 16, 0x90
helio_LBB72_6:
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
        jne helio_LBB72_6
helio_LBB72_7:
        test rcx, rcx
        sete al
        test esi, esi
        sete byte[rbp - 41]
        mov r8d, dword[rbp - 48]
        test r8d, r8d
        jle helio_LBB72_38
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
        jmp helio_LBB72_9
        align 16, 0x90
helio_LBB72_37:
        inc r12d
        cmp r12d, r8d
        je helio_LBB72_38
helio_LBB72_9:
        mov eax, r12d
        imul eax, r8d
        mov qword[rbp - 144], rax
        xor r13d, r13d
        jmp helio_LBB72_10
        align 16, 0x90
helio_LBB72_35:
        xor eax, eax
        ucomiss xmm4, xmm2
        setae al
        lea rcx, [helio_LCPI72_5]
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
helio_LBB72_36:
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
        je helio_LBB72_37
helio_LBB72_10:
        mov r14d, dword[rbp - 60]
        mov esi, r14d
        mov r15d, r14d
        cmp dword[rbp - 104], 0
        jle helio_LBB72_20
        xor eax, eax
        mov ecx, dword[rbp - 60]
        mov r14d, ecx
        mov r15d, ecx
        jmp helio_LBB72_12
        align 16, 0x90
helio_LBB72_15:
        mov esi, edx
helio_LBB72_19:
        mov r14d, r15d
        mov r15d, ecx
        inc rax
        mov ecx, esi
        cmp r9, rax
        je helio_LBB72_20
helio_LBB72_12:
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
        je helio_LBB72_14
        mov edi, r8d
        sub edi, esi
        cmp esi, ebx
        cmovg esi, edi
        mov edi, r8d
        sub edi, edx
        cmp edx, ebx
        cmovg edx, edi
helio_LBB72_14:
        imul esi, esi
        imul edx, edx
        add edx, esi
        cmp edx, ecx
        jl helio_LBB72_15
        cmp edx, r15d
        jge helio_LBB72_18
        mov esi, ecx
        mov ecx, edx
        jmp helio_LBB72_19
        align 16, 0x90
helio_LBB72_18:
        cmp edx, r14d
        cmovl r14d, edx
        mov esi, ecx
        mov ecx, r15d
        mov r15d, r14d
        jmp helio_LBB72_19
        align 16, 0x90
helio_LBB72_20:
        xorps xmm0, xmm0
        cvtsi2ss xmm0, esi
        call sqrtf
        movaps xmm4, xmm0
        cvtss2sd xmm0, xmm0
        xorps xmm2, xmm2
        ucomiss xmm4, xmm2
        ja helio_LBB72_22
        xorps xmm0, dqword[helio_LCPI72_3]
helio_LBB72_22:
        xorps xmm1, xmm1
        movsd xmm3, qword[helio_LCPI72_4]
        ucomisd xmm3, xmm0
        ja helio_LBB72_24
        movss dword[rbp - 52], xmm4
        call helio_log
        mulsd xmm0, qword[rbp - 136]
        call exp
        movss xmm4, dword[rbp - 52]
        xorps xmm2, xmm2
        movapd xmm1, xmm0
helio_LBB72_24:
        xor eax, eax
        ucomiss xmm4, xmm2
        setae al
        movss xmm0, dword[rbp - 64]
        ucomiss xmm0, xmm2
        lea rcx, [helio_LCPI72_5]
        movss xmm0, dword[rcx + 4*rax]
        cvtss2sd xmm0, xmm0
        mulsd xmm0, xmm1
        xorps xmm1, xmm1
        cvtsd2ss xmm1, xmm0
        mulss xmm1, dword[rbp - 108]
        jne helio_LBB72_25
        jnp helio_LBB72_30
helio_LBB72_25:
        movss dword[rbp - 52], xmm1
        xorps xmm0, xmm0
        cvtsi2ss xmm0, r15d
        call sqrtf
        xorps xmm2, xmm2
        movaps xmm4, xmm0
        cvtss2sd xmm0, xmm0
        ucomiss xmm4, xmm2
        ja helio_LBB72_27
        xorps xmm0, dqword[helio_LCPI72_3]
helio_LBB72_27:
        xorps xmm1, xmm1
        movsd xmm3, qword[helio_LCPI72_4]
        ucomisd xmm3, xmm0
        ja helio_LBB72_29
        movss dword[rbp - 56], xmm4
        call helio_log
        mulsd xmm0, qword[rbp - 128]
        call exp
        movss xmm4, dword[rbp - 56]
        xorps xmm2, xmm2
        movapd xmm1, xmm0
helio_LBB72_29:
        xor eax, eax
        ucomiss xmm4, xmm2
        setae al
        lea rcx, [helio_LCPI72_5]
        movss xmm0, dword[rcx + 4*rax]
        cvtss2sd xmm0, xmm0
        mulsd xmm0, xmm1
        cvtsd2ss xmm0, xmm0
        mulss xmm0, dword[rbp - 64]
        movss xmm1, dword[rbp - 52]
        addss xmm1, xmm0
helio_LBB72_30:
        mov r9, qword[rbp - 96]
        mov r10, qword[rbp - 88]
        mov r11, qword[rbp - 80]
        mov r8d, dword[rbp - 48]
        movss xmm0, dword[rbp - 68]
        ucomiss xmm0, xmm2
        jne helio_LBB72_31
        jnp helio_LBB72_36
helio_LBB72_31:
        movss dword[rbp - 52], xmm1
        xorps xmm0, xmm0
        cvtsi2ss xmm0, r14d
        call sqrtf
        xorps xmm2, xmm2
        movaps xmm4, xmm0
        cvtss2sd xmm0, xmm0
        ucomiss xmm4, xmm2
        ja helio_LBB72_33
        xorps xmm0, dqword[helio_LCPI72_3]
helio_LBB72_33:
        xorps xmm1, xmm1
        movsd xmm3, qword[helio_LCPI72_4]
        ucomisd xmm3, xmm0
        ja helio_LBB72_35
        movss dword[rbp - 56], xmm4
        call helio_log
        mulsd xmm0, qword[rbp - 120]
        call exp
        movss xmm4, dword[rbp - 56]
        xorps xmm2, xmm2
        movapd xmm1, xmm0
        jmp helio_LBB72_35
helio_LBB72_38:
        lea rsp, [rbp - 40]
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
        align 8
helio_LCPI73_0:
        dq 0xbfe0000000000000
        align 16, 0x90
rs_gen_func_adr:
        mov r10d, dword[rs_gen_reg]
        test r10d, r10d
        jle helio_LBB73_6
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
        movsd xmm3, qword[helio_LCPI73_0]
        align 16, 0x90
helio_LBB73_2:
        xorps xmm4, xmm4
        cvtsi2ss xmm4, ebx
        mulss xmm4, xmm0
        cvtss2sd xmm4, xmm4
        xor r14d, r14d
        align 16, 0x90
helio_LBB73_3:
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
        jne helio_LBB73_3
        inc ebx
        add rdi, r10
        add rcx, r10
        add r8, r10
        cmp ebx, r10d
        jne helio_LBB73_2
        pop rbx
        pop r14
        pop r15
        pop rbp
helio_LBB73_6:
        ret
        align 8
helio_LCPI74_0:
        dq 0x4060000000000000
helio_LCPI74_1:
        dq 0x3ee4f8b588e368f1
helio_LCPI74_4:
        dq 0x3fe0000000000000
        align 16
helio_LCPI74_2:
        dd 0x80000000
        dd 0x80000000
        dd 0x80000000
        dd 0x80000000
        align 4
helio_LCPI74_3:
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
        jle helio_LBB74_10
        movss xmm0, dword[rbp - 48]
        cvtss2sd xmm0, xmm0
        movsd qword[rbp - 136], xmm0
        xor ebx, ebx
        jmp helio_LBB74_2
        align 16, 0x90
helio_LBB74_9:
        inc ebx
        cmp ebx, r8d
        jge helio_LBB74_10
helio_LBB74_2:
        test r8d, r8d
        jle helio_LBB74_9
        lea r14d, [rbx + 65534]
        lea eax, [rbx + 2]
        movzx r13d, ax
        movzx r15d, bx
        mov r9, qword[rs_gen_reg+16]
        xor r12d, r12d
        mov r10d, dword[rs_gen_reg+4]
        jmp helio_LBB74_4
        align 16, 0x90
helio_LBB74_8:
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
        movss xmm0, dword[helio_LCPI74_3]
        subss xmm0, xmm1
        call sqrtf
        movaps xmm0, dqword[rbp - 96]
        cvtss2sd xmm0, xmm0
        movsd xmm1, qword[helio_LCPI74_4]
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
        jge helio_LBB74_9
helio_LBB74_4:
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
        movsd xmm0, qword[helio_LCPI74_0]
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
        ucomisd xmm1, qword[helio_LCPI74_1]
        xorps xmm2, xmm2
        xorps xmm1, xmm1
        movss dword[rbp - 44], xmm1
        jbe helio_LBB74_6
        movaps xmm2, dqword[rbp - 96]
        divss xmm2, xmm0
        divss xmm1, xmm0
        unpcklps xmm2, xmm1
        movss xmm1, dword[rbp - 52]
        divss xmm1, xmm0
        movss dword[rbp - 44], xmm1
helio_LBB74_6:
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
        ucomisd xmm1, qword[helio_LCPI74_1]
        xorps xmm2, xmm2
        xorps xmm3, xmm3
        jbe helio_LBB74_8
        movaps xmm3, xmm5
        xorps xmm3, dqword[helio_LCPI74_2]
        xorps xmm2, xmm2
        divss xmm2, xmm0
        movaps xmm1, dqword[rbp - 96]
        divss xmm1, xmm0
        unpcklps xmm2, xmm1
        divss xmm3, xmm0
        jmp helio_LBB74_8
helio_LBB74_10:
        add rsp, 136
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
        align 4
helio_LCPI75_0:
        dd 0x3f800000
        align 8
helio_LCPI75_1:
        dq 0x3f50624dd2f1a9fc
helio_LCPI75_2:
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
        jle helio_LBB75_8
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
        jmp helio_LBB75_2
        align 16, 0x90
helio_LBB75_7:
        inc r14d
        cmp r14d, eax
        jge helio_LBB75_8
helio_LBB75_2:
        test eax, eax
        jle helio_LBB75_7
        xorps xmm0, xmm0
        cvtsi2ss xmm0, r14d
        subss xmm0, dword[rbp - 28]
        mulss xmm0, xmm0
        movss dword[rbp - 36], xmm0
        xor r15d, r15d
        jmp helio_LBB75_4
        align 16, 0x90
helio_LBB75_6:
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
        movsd xmm2, qword[helio_LCPI75_2]
        subsd xmm2, xmm0
        mulsd xmm2, qword[rbp - 56]
        addsd xmm2, xmm1
        xorps xmm0, xmm0
        cvtsd2ss xmm0, xmm2
        movss dword[rcx + 4*rdx], xmm0
        inc r15d
        cmp r15d, eax
        jge helio_LBB75_7
helio_LBB75_4:
        xorps xmm0, xmm0
        cvtsi2ss xmm0, r15d
        subss xmm0, dword[rbp - 32]
        mulss xmm0, xmm0
        addss xmm0, dword[rbp - 36]
        cvtss2sd xmm0, xmm0
        call sqrt
        divsd xmm0, qword[rbp - 64]
        cvtsd2ss xmm0, xmm0
        movss xmm2, dword[helio_LCPI75_0]
        minss xmm2, xmm0
        xorps xmm1, xmm1
        cmpltss xmm0, xmm1
        andnps xmm0, xmm2
        cvtss2sd xmm0, xmm0
        movsd xmm2, qword[helio_LCPI75_1]
        ucomisd xmm2, xmm0
        ja helio_LBB75_6
        call helio_log
        mulsd xmm0, qword[rbp - 48]
        call exp
        xorps xmm1, xmm1
        cvtsd2ss xmm1, xmm0
        jmp helio_LBB75_6
helio_LBB75_8:
        add rsp, 40
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
        align 4
helio_LCPI76_0:
        dd 0x3f800000
        align 8
helio_LCPI76_1:
        dq 0x3f50624dd2f1a9fc
helio_LCPI76_2:
        dq 0x3ff0000000000000
        align 16, 0x90
rs_gen_func_gradient_v:
        mov eax, dword[rs_gen_reg]
        test eax, eax
        jle helio_LBB76_12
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
        movss xmm3, dword[helio_LCPI76_0]
        movsd xmm4, qword[helio_LCPI76_1]
        jmp helio_LBB76_2
        align 16, 0x90
helio_LBB76_10:
        inc r14d
        cmp r14d, eax
        jge helio_LBB76_11
helio_LBB76_2:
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
        ja helio_LBB76_4
        call helio_log
        mulsd xmm0, qword[rbp - 24]
        call exp
        movsd xmm4, qword[helio_LCPI76_1]
        movss xmm3, dword[helio_LCPI76_0]
        xorps xmm1, xmm1
        cvtsd2ss xmm1, xmm0
        mov eax, dword[rs_gen_reg]
helio_LBB76_4:
        test eax, eax
        jle helio_LBB76_10
        mov rcx, qword[rs_gen_reg+16]
        mov esi, dword[rs_gen_reg+4]
        imul esi, ebx
        mov edx, eax
        imul edx, r14d
        add edx, esi
        xorps xmm2, xmm2
        cvtss2sd xmm2, xmm1
        movsd xmm0, qword[helio_LCPI76_2]
        subsd xmm0, xmm2
        mulsd xmm0, qword[rbp - 32]
        mov esi, eax
        xor edi, edi
        cmp eax, 1
        je helio_LBB76_8
        mov r8d, esi
        and r8d, 2147483646
        mov r9d, edx
        xor edi, edi
        align 16, 0x90
helio_LBB76_7:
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
        jne helio_LBB76_7
helio_LBB76_8:
        test sil, 1
        je helio_LBB76_10
        add edx, edi
        movsxd rdx, edx
        mulss xmm1, dword[rcx + 4*rdx]
        cvtss2sd xmm1, xmm1
        addsd xmm0, xmm1
        cvtsd2ss xmm0, xmm0
        movss dword[rcx + 4*rdx], xmm0
        jmp helio_LBB76_10
helio_LBB76_11:
        add rsp, 16
        pop rbx
        pop r14
        pop rbp
helio_LBB76_12:
        ret
        align 16, 0x90
rs_gen_func_normalize:
        movsxd rax, dword[rs_gen_reg]
        test rax, rax
        jle helio_LBB77_17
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
        jmp helio_LBB77_2
        align 16, 0x90
helio_LBB77_8:
        inc r8d
        add r9d, eax
        cmp r8d, eax
        je helio_LBB77_9
helio_LBB77_2:
        test rdx, rdx
        je helio_LBB77_3
        mov r11d, r9d
        xor r10d, r10d
        align 16, 0x90
helio_LBB77_5:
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
        jne helio_LBB77_5
        test al, 1
        je helio_LBB77_8
        jmp helio_LBB77_7
        align 16, 0x90
helio_LBB77_3:
        xor r10d, r10d
        test al, 1
        je helio_LBB77_8
helio_LBB77_7:
        mov r11d, eax
        imul r11d, r8d
        add r11d, edi
        add r11d, r10d
        movsxd r10, r11d
        movss xmm4, dword[rcx + 4*r10]
        maxss xmm3, xmm4
        minss xmm2, xmm4
        jmp helio_LBB77_8
helio_LBB77_9:
        subss xmm1, xmm0
        subss xmm3, xmm2
        divss xmm1, xmm3
        subss xmm1, xmm0
        mov esi, eax
        and esi, 2147483646
        xor r8d, r8d
        mov r9d, edi
        jmp helio_LBB77_10
        align 16, 0x90
helio_LBB77_15:
        inc r8d
        add r9d, eax
        cmp r8d, eax
        je helio_LBB77_16
helio_LBB77_10:
        mov r10d, 0
        test rdx, rdx
        je helio_LBB77_13
        mov r11d, r9d
        xor r10d, r10d
        align 16, 0x90
helio_LBB77_12:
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
        jne helio_LBB77_12
helio_LBB77_13:
        test al, 1
        je helio_LBB77_15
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
        jmp helio_LBB77_15
helio_LBB77_16:
        pop rbx
        pop rbp
helio_LBB77_17:
        ret
        align 16, 0x90
rs_gen_func_clamp:
        mov eax, dword[rs_gen_reg]
        test eax, eax
        jle helio_LBB78_6
        push rbp
        mov rbp, rsp
        mov rcx, qword[rs_gen_reg+16]
        imul edi, dword[rs_gen_reg+4]
        xor edx, edx
        align 16, 0x90
helio_LBB78_2:
        xor esi, esi
        align 16, 0x90
helio_LBB78_3:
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
        jne helio_LBB78_3
        inc edx
        add rdi, rax
        cmp edx, eax
        jne helio_LBB78_2
        pop rbp
helio_LBB78_6:
        ret
        align 16, 0x90
rs_gen_func_set:
        movsxd rax, dword[rs_gen_reg]
        test rax, rax
        jle helio_LBB79_9
        push rbp
        mov rbp, rsp
        mov rcx, qword[rs_gen_reg+16]
        imul edi, dword[rs_gen_reg+4]
        mov edx, eax
        and edx, 3
        mov esi, eax
        and esi, 2147483644
        xor r8d, r8d
        jmp helio_LBB79_2
        align 16, 0x90
helio_LBB79_7:
        inc r8d
        add rdi, rax
        cmp r8d, eax
        je helio_LBB79_8
helio_LBB79_2:
        xor r9d, r9d
        cmp eax, 4
        jb helio_LBB79_4
        align 16, 0x90
helio_LBB79_3:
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
        jne helio_LBB79_3
helio_LBB79_4:
        test rdx, rdx
        je helio_LBB79_7
        add r9d, edi
        mov r10, rdx
        align 16, 0x90
helio_LBB79_6:
        movsxd r9, r9d
        movss dword[rcx + 4*r9], xmm0
        inc r9d
        dec r10
        jne helio_LBB79_6
        jmp helio_LBB79_7
helio_LBB79_8:
        pop rbp
helio_LBB79_9:
        ret
        align 8
helio_LCPI80_0:
        dq 0xbe10000000000000
helio_LCPI80_1:
        dq 0x3ff0000000000000
        align 16, 0x90
rs_gen_func_noise:
        mov eax, dword[rs_gen_reg]
        test eax, eax
        jle helio_LBB80_6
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
        movsd xmm0, qword[helio_LCPI80_0]
        movsd xmm1, qword[helio_LCPI80_1]
        align 16, 0x90
helio_LBB80_2:
        mov r9d, ecx
        mov r10d, esi
        xor r11d, r11d
        align 16, 0x90
helio_LBB80_3:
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
        jne helio_LBB80_3
        inc r8d
        add rdi, rax
        inc esi
        add ecx, 8192
        cmp r8d, eax
        jne helio_LBB80_2
        pop rbx
        pop r14
        pop rbp
helio_LBB80_6:
        ret
        align 16, 0x90
rs_gen_func_add:
        movsxd rax, dword[rs_gen_reg+4]
        test rax, rax
        jle helio_LBB81_4
        push rbp
        mov rbp, rsp
        mov rcx, qword[rs_gen_reg+16]
        imul esi, eax
        imul edx, eax
        imul edi, eax
        align 16, 0x90
helio_LBB81_2:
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
        jne helio_LBB81_2
        pop rbp
helio_LBB81_4:
        ret
        align 8
helio_LCPI82_0:
        dq 0x3fe0000000000000
helio_LCPI82_1:
        dq 0x3ff0000000000000
        align 16, 0x90
rs_gen_func_add_lerped:
        movsxd rax, dword[rs_gen_reg+4]
        test rax, rax
        jle helio_LBB82_4
        push rbp
        mov rbp, rsp
        mov rcx, qword[rs_gen_reg+16]
        imul esi, eax
        imul edx, eax
        imul edi, eax
        movsd xmm0, qword[helio_LCPI82_0]
        movsd xmm1, qword[helio_LCPI82_1]
        align 16, 0x90
helio_LBB82_2:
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
        jne helio_LBB82_2
        pop rbp
helio_LBB82_4:
        ret
        align 8
helio_LCPI83_0:
        dq 0x3ff0000000000000
        align 16, 0x90
rs_gen_func_lerp_parametric:
        movsxd rax, dword[rs_gen_reg+4]
        test rax, rax
        jle helio_LBB83_4
        push rbp
        mov rbp, rsp
        mov r8, qword[rs_gen_reg+16]
        imul esi, eax
        imul ecx, eax
        imul edx, eax
        imul edi, eax
        movsd xmm0, qword[helio_LCPI83_0]
        align 16, 0x90
helio_LBB83_2:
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
        jne helio_LBB83_2
        pop rbp
helio_LBB83_4:
        ret
        align 16, 0x90
rs_gen_func_mult:
        movsxd rcx, dword[rs_gen_reg+4]
        test rcx, rcx
        jle helio_LBB84_7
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
        je helio_LBB84_4
        mov r9d, ecx
        and r9d, 2147483646
        mov r10d, esi
        mov r11d, edx
        mov ebx, edi
        xor r8d, r8d
        align 16, 0x90
helio_LBB84_3:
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
        jne helio_LBB84_3
helio_LBB84_4:
        test cl, 1
        je helio_LBB84_6
        add esi, r8d
        movsxd rcx, esi
        movss xmm0, dword[rax + 4*rcx]
        add edx, r8d
        movsxd rcx, edx
        mulss xmm0, dword[rax + 4*rcx]
        add edi, r8d
        movsxd rcx, edi
        movss dword[rax + 4*rcx], xmm0
helio_LBB84_6:
        pop rbx
        pop r14
        pop rbp
helio_LBB84_7:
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
        jle helio_LBB85_3
        xor eax, eax
        xor ecx, ecx
        align 16, 0x90
helio_LBB85_2:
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
        jl helio_LBB85_2
helio_LBB85_3:
        add rsp, 8
        pop rbx
        pop rbp
        ret
        align 4
helio_LCPI86_0:
        dd 0x437f0000
        align 16, 0x90
rs_gen_tex_out_rgba_set:
        cmp dword[rs_gen_reg+4], 0
        jle helio_LBB86_4
        push rbp
        mov rbp, rsp
        movss xmm4, dword[helio_LCPI86_0]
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
helio_LBB86_2:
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
        jl helio_LBB86_2
        pop rbp
helio_LBB86_4:
        ret
        align 16, 0x90
rs_gen_term:
        push rbp
        mov rbp, rsp
        mov rax, qword[rs_gen_reg+16]
        test rax, rax
        je helio_LBB87_2
        mov dword[rax - 4], 0
helio_LBB87_2:
        mov rax, qword[rs_gen_reg+24]
        test rax, rax
        je helio_LBB87_4
        mov dword[rax - 4], 0
helio_LBB87_4:
        pop rbp
        ret
        align 4
helio_LCPI88_0:
        dd 0x437f0000
        align 16, 0x90
rs_gen_tex_out:
        mov r8d, dword[rs_gen_reg+4]
        test r8d, r8d
        jle helio_LBB88_8
        push rbp
        mov rbp, rsp
        mov eax, esi
        xor ecx, ecx
        movss xmm0, dword[helio_LCPI88_0]
        xor edx, edx
        jmp helio_LBB88_2
        align 16, 0x90
helio_LBB88_6:
        inc edx
        add ecx, esi
        cmp edx, r8d
        jge helio_LBB88_7
helio_LBB88_2:
        test esi, esi
        jle helio_LBB88_6
        mov r8, rax
        mov r9d, ecx
        align 16, 0x90
helio_LBB88_4:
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
        jne helio_LBB88_4
        mov r8d, dword[rs_gen_reg+4]
        jmp helio_LBB88_6
helio_LBB88_7:
        pop rbp
helio_LBB88_8:
        ret
        align 4
helio_LCPI89_0:
        dd 0x437f0000
        align 16, 0x90
rs_gen_tex_out_rgb:
        mov r8d, dword[rs_gen_reg+4]
        test r8d, r8d
        jle helio_LBB89_4
        push rbp
        mov rbp, rsp
        movss xmm3, dword[helio_LCPI89_0]
        mulss xmm0, xmm3
        mulss xmm1, xmm3
        mulss xmm2, xmm3
        mov eax, 2
        xor ecx, ecx
        align 16, 0x90
helio_LBB89_2:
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
        jl helio_LBB89_2
        pop rbp
helio_LBB89_4:
        ret
        align 4
helio_LCPI90_0:
        dd 0x437f0000
        align 16, 0x90
rs_gen_tex_out_rgb_set:
        cmp dword[rs_gen_reg+4], 0
        jle helio_LBB90_4
        push rbp
        mov rbp, rsp
        movss xmm3, dword[helio_LCPI90_0]
        mulss xmm0, xmm3
        cvttss2si eax, xmm0
        mulss xmm1, xmm3
        cvttss2si ecx, xmm1
        mulss xmm2, xmm3
        cvttss2si edx, xmm2
        mov esi, 2
        xor edi, edi
        align 16, 0x90
helio_LBB90_2:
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
        jl helio_LBB90_2
        pop rbp
helio_LBB90_4:
        ret
        align 4
helio_LCPI91_0:
        dd 0x437f0000
        align 16, 0x90
rs_gen_tex_out_rgba:
        mov r9d, dword[rs_gen_reg+4]
        test r9d, r9d
        jle helio_LBB91_6
        push rbp
        mov rbp, rsp
        movss xmm4, dword[helio_LCPI91_0]
        mulss xmm0, xmm4
        mulss xmm1, xmm4
        mulss xmm2, xmm4
        mulss xmm3, xmm4
        xor eax, eax
        xor r8d, r8d
        jmp helio_LBB91_2
        align 16, 0x90
helio_LBB91_4:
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
        jge helio_LBB91_5
helio_LBB91_2:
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
        js helio_LBB91_4
        mov r9, qword[rs_gen_reg+16]
        mov r10d, dword[rs_gen_reg+4]
        imul r10d, ecx
        add r10d, r8d
        movsxd r10, r10d
        movss xmm5, dword[r9 + 4*r10]
        mulss xmm5, xmm3
        jmp helio_LBB91_4
helio_LBB91_5:
        pop rbp
helio_LBB91_6:
        ret
        align 8
helio_LCPI92_0:
        dq 0x3ff0000000000000
        align 16, 0x90
rs_gen_func_apply_mask:
        mov eax, dword[rs_gen_reg]
        test eax, eax
        jle helio_LBB92_8
        push rbp
        mov rbp, rsp
        push rbx
        mov rdx, qword[rs_gen_reg+16]
        imul edi, dword[rs_gen_reg+4]
        xor r8d, r8d
        movsd xmm0, qword[helio_LCPI92_0]
        jmp helio_LBB92_2
        align 16, 0x90
helio_LBB92_6:
        inc r8d
        add rdi, rax
        cmp r8d, eax
        je helio_LBB92_7
helio_LBB92_2:
        mov ecx, r8d
        not cl
        and cl, 7
        mov r9d, 1
        shl r9d, cl
        mov ecx, r8d
        shr ecx, 3
        xor r10d, r10d
        xor r11d, r11d
        jmp helio_LBB92_3
        align 16, 0x90
helio_LBB92_5:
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
        je helio_LBB92_6
helio_LBB92_3:
        lea ebx, [r10 + 7]
        test r10d, r10d
        cmovns ebx, r10d
        sar ebx, 3
        add ebx, ecx
        movsxd rbx, ebx
        movzx ebx, byte[rsi + rbx]
        xorpd xmm1, xmm1
        test r9d, ebx
        je helio_LBB92_5
        movapd xmm1, xmm0
        jmp helio_LBB92_5
helio_LBB92_7:
        pop rbx
        pop rbp
helio_LBB92_8:
        ret
        align 8
helio_LCPI93_0:
        dq 0x3fefdfdfdfdfdfe0
        align 16, 0x90
rs_gen_func_posterize:
        movsxd rcx, dword[rs_gen_reg+4]
        test rcx, rcx
        jle helio_LBB93_7
        push rbp
        mov rbp, rsp
        mov rax, qword[rs_gen_reg+16]
        cvtsi2sd xmm1, esi
        imul edi, ecx
        cvtsi2ss xmm0, esi
        addsd xmm1, qword[helio_LCPI93_0]
        xor edx, edx
        cmp ecx, 1
        je helio_LBB93_4
        mov esi, ecx
        and esi, 2147483646
        xor edx, edx
        mov r8d, edi
        align 16, 0x90
helio_LBB93_3:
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
        jne helio_LBB93_3
helio_LBB93_4:
        test cl, 1
        je helio_LBB93_6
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
helio_LBB93_6:
        pop rbp
helio_LBB93_7:
        ret
        align 4
helio_LCPI94_0:
        dd 0x42000000
helio_LCPI94_1:
        dd 0xbf800000
helio_LCPI94_2:
        dd 0x3f800000
        align 8
helio_LCPI94_3:
        dq 0x3fa0000000000000
helio_LCPI94_4:
        dq 0x3fe0000000000000
helio_LCPI94_5:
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
        jmp helio_LBB94_1
        align 16, 0x90
helio_LBB94_83:
        inc rcx
        cmp rcx, 4
        je helio_LBB94_84
helio_LBB94_1:
        cmp rcx, 3
        mov qword[rbp - 72], rcx
        mov eax, ecx
        mov r12d, 0
        cmovne r12, rax
        lea rax, [helio_L__const_game_font_init_scales]
        movss xmm0, dword[rax + 4*r12]
        movss dword[rs_gen_reg+12], xmm0
        mulss xmm0, dword[helio_LCPI94_0]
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
        jle helio_LBB94_4
        xor eax, eax
        xor ecx, ecx
        align 16, 0x90
helio_LBB94_3:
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
        jl helio_LBB94_3
helio_LBB94_4:
        lea rax, [helio_L__const_game_font_init_ks1]
        movss xmm0, dword[rax + 4*r12]
        movss dword[rbp - 52], xmm0
        lea rax, [helio_L__const_game_font_init_pows1]
        movss xmm0, dword[rax + 4*r12]
        movss dword[rbp - 48], xmm0
        lea rax, [helio_L__const_game_font_init_pows2]
        movss xmm0, dword[rax + 4*r12]
        movss dword[rbp - 44], xmm0
        xor r14d, r14d
        jmp helio_LBB94_5
        align 16, 0x90
helio_LBB94_53:
        inc r14
        cmp r14, 32
        je helio_LBB94_54
helio_LBB94_5:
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
        movss xmm1, dword[rbp - 48]
        movss xmm2, dword[helio_LCPI94_1]
        movss xmm3, dword[rbp - 44]
        call rs_gen_func_cell
        mov eax, dword[rs_gen_reg]
        test eax, eax
        xorps xmm5, xmm5
        movss xmm3, dword[helio_LCPI94_2]
        jle helio_LBB94_47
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
        jmp helio_LBB94_7
        align 16, 0x90
helio_LBB94_13:
        inc r10d
        add r11d, eax
        cmp r10d, eax
        je helio_LBB94_14
helio_LBB94_7:
        test rdi, rdi
        je helio_LBB94_8
        mov ebx, r11d
        xor r15d, r15d
        align 16, 0x90
helio_LBB94_10:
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
        jne helio_LBB94_10
        test al, 1
        je helio_LBB94_13
        jmp helio_LBB94_12
        align 16, 0x90
helio_LBB94_8:
        xor r15d, r15d
        test al, 1
        je helio_LBB94_13
helio_LBB94_12:
        mov ebx, r10d
        imul ebx, eax
        add ebx, esi
        add ebx, r15d
        movsxd rbx, ebx
        movss xmm2, dword[rcx + 4*rbx]
        maxss xmm1, xmm2
        minss xmm0, xmm2
        jmp helio_LBB94_13
        align 16, 0x90
helio_LBB94_14:
        subss xmm1, xmm0
        movaps xmm2, xmm3
        divss xmm2, xmm1
        mov r10d, edx
        imul r10d, r14d
        xor r11d, r11d
        jmp helio_LBB94_15
        align 16, 0x90
helio_LBB94_20:
        inc r11d
        add r10d, eax
        cmp r11d, eax
        je helio_LBB94_21
helio_LBB94_15:
        mov r15d, 0
        test rdi, rdi
        je helio_LBB94_18
        mov ebx, r10d
        xor r15d, r15d
        align 16, 0x90
helio_LBB94_17:
        movsxd rbx, ebx
        movss xmm1, dword[rcx + 4*rbx]
        subss xmm1, xmm0
        mulss xmm1, xmm2
        addss xmm1, xmm5
        movss dword[rcx + 4*rbx], xmm1
        lea r13d, [rbx + 1]
        movsxd r13, r13d
        movss xmm1, dword[rcx + 4*r13]
        subss xmm1, xmm0
        mulss xmm1, xmm2
        addss xmm1, xmm5
        movss dword[rcx + 4*r13], xmm1
        add r15, 2
        add ebx, 2
        cmp r8, r15
        jne helio_LBB94_17
helio_LBB94_18:
        test al, 1
        je helio_LBB94_20
        mov ebx, r11d
        imul ebx, eax
        add ebx, esi
        add ebx, r15d
        movsxd rbx, ebx
        movss xmm1, dword[rcx + 4*rbx]
        subss xmm1, xmm0
        mulss xmm1, xmm2
        addss xmm1, xmm5
        movss dword[rcx + 4*rbx], xmm1
        jmp helio_LBB94_20
        align 16, 0x90
helio_LBB94_21:
        lea r10, [helio_L__const_game_font_init_clamp1]
        movss xmm0, dword[r10 + 4*r12]
        lea r10, [helio_L__const_game_font_init_clamp2]
        movss xmm1, dword[r10 + 4*r12]
        mov r10, qword[rs_gen_reg+16]
        mov r11d, dword[rs_gen_reg+4]
        imul r11d, r14d
        xor r15d, r15d
        align 16, 0x90
helio_LBB94_22:
        xor ebx, ebx
        align 16, 0x90
helio_LBB94_23:
        lea r13d, [r11 + rbx]
        movsxd r13, r13d
        movss xmm2, dword[r10 + 4*r13]
        movaps xmm6, xmm1
        minss xmm6, xmm2
        cmpltss xmm2, xmm0
        movaps xmm4, xmm2
        andnps xmm4, xmm6
        andps xmm2, xmm0
        orps xmm2, xmm4
        movss dword[r10 + 4*r13], xmm2
        inc rbx
        cmp rax, rbx
        jne helio_LBB94_23
        inc r15d
        add r11, rax
        cmp r15d, eax
        jne helio_LBB94_22
        movss xmm0, dword[rcx + 4*r9]
        mov r9d, edx
        imul r9d, r14d
        xor r10d, r10d
        movaps xmm1, xmm0
        jmp helio_LBB94_26
        align 16, 0x90
helio_LBB94_32:
        inc r10d
        add r9d, eax
        cmp r10d, eax
        je helio_LBB94_33
helio_LBB94_26:
        test rdi, rdi
        je helio_LBB94_27
        mov ebx, r9d
        xor r11d, r11d
        align 16, 0x90
helio_LBB94_29:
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
        jne helio_LBB94_29
        test al, 1
        je helio_LBB94_32
        jmp helio_LBB94_31
        align 16, 0x90
helio_LBB94_27:
        xor r11d, r11d
        test al, 1
        je helio_LBB94_32
helio_LBB94_31:
        mov ebx, r10d
        imul ebx, eax
        add ebx, esi
        add ebx, r11d
        movsxd r11, ebx
        movss xmm2, dword[rcx + 4*r11]
        maxss xmm1, xmm2
        minss xmm0, xmm2
        jmp helio_LBB94_32
        align 16, 0x90
helio_LBB94_33:
        subss xmm1, xmm0
        movaps xmm2, xmm3
        divss xmm2, xmm1
        imul edx, r14d
        xor r9d, r9d
        jmp helio_LBB94_34
        align 16, 0x90
helio_LBB94_39:
        inc r9d
        add edx, eax
        cmp r9d, eax
        je helio_LBB94_40
helio_LBB94_34:
        mov r10d, 0
        test rdi, rdi
        je helio_LBB94_37
        mov r11d, edx
        xor r10d, r10d
        align 16, 0x90
helio_LBB94_36:
        movsxd r11, r11d
        movss xmm1, dword[rcx + 4*r11]
        subss xmm1, xmm0
        mulss xmm1, xmm2
        addss xmm1, xmm5
        movss dword[rcx + 4*r11], xmm1
        lea ebx, [r11 + 1]
        movsxd rbx, ebx
        movss xmm1, dword[rcx + 4*rbx]
        subss xmm1, xmm0
        mulss xmm1, xmm2
        addss xmm1, xmm5
        movss dword[rcx + 4*rbx], xmm1
        add r10, 2
        add r11d, 2
        cmp r8, r10
        jne helio_LBB94_36
helio_LBB94_37:
        test al, 1
        je helio_LBB94_39
        mov r11d, r9d
        imul r11d, eax
        add r11d, esi
        add r11d, r10d
        movsxd r10, r11d
        movss xmm1, dword[rcx + 4*r10]
        subss xmm1, xmm0
        mulss xmm1, xmm2
        addss xmm1, xmm5
        movss dword[rcx + 4*r10], xmm1
        jmp helio_LBB94_39
        align 16, 0x90
helio_LBB94_40:
        mov rcx, qword[rs_gen_reg+16]
        mov edx, dword[rs_gen_reg+4]
        shl edx, 5
        lea edx, [rdx + 2*rdx]
        mov esi, eax
        and esi, 3
        mov edi, eax
        and edi, 2147483644
        xor r8d, r8d
        jmp helio_LBB94_41
        align 16, 0x90
helio_LBB94_46:
        inc r8d
        add rdx, rax
        cmp r8d, eax
        je helio_LBB94_47
helio_LBB94_41:
        xor r9d, r9d
        cmp eax, 4
        jb helio_LBB94_43
        align 16, 0x90
helio_LBB94_42:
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
        jne helio_LBB94_42
helio_LBB94_43:
        test rsi, rsi
        je helio_LBB94_46
        add r9d, edx
        mov r10, rsi
        align 16, 0x90
helio_LBB94_45:
        movsxd r9, r9d
        mov dword[rcx + 4*r9], 0
        inc r9d
        dec r10
        jne helio_LBB94_45
        jmp helio_LBB94_46
        align 16, 0x90
helio_LBB94_47:
        lea rax, [8*r14]
        lea rdx, [pp_seg]
        movsx ecx, word[rdx + 2*rax + 8]
        xorps xmm0, xmm0
        cvtsi2sd xmm0, ecx
        movsd xmm4, qword[helio_LCPI94_3]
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
        lea rax, [helio_L__const_game_font_init_radiuses]
        movss xmm4, dword[rax + 4*r12]
        cvtss2sd xmm4, xmm4
        mulsd xmm4, xmm2
        xorps xmm2, xmm2
        cvtsd2ss xmm2, xmm4
        lea rax, [helio_L__const_game_font_init_pows]
        movss xmm4, dword[rax + 4*r12]
        mov edi, 96
        call rs_gen_func_radial
        movsxd rcx, dword[rs_gen_reg+4]
        test rcx, rcx
        jle helio_LBB94_53
        mov rax, qword[rs_gen_reg+16]
        mov edx, ecx
        shl edx, 5
        lea edx, [rdx + 2*rdx]
        xor esi, esi
        cmp ecx, 1
        je helio_LBB94_51
        mov edi, ecx
        and edi, 2147483646
        mov r8d, ecx
        imul r8d, r14d
        mov r9d, edx
        xor esi, esi
        align 16, 0x90
helio_LBB94_50:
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
        jne helio_LBB94_50
helio_LBB94_51:
        test cl, 1
        je helio_LBB94_53
        imul ecx, r14d
        add ecx, esi
        movsxd rcx, ecx
        movss xmm0, dword[rax + 4*rcx]
        add edx, esi
        movsxd rdx, edx
        mulss xmm0, dword[rax + 4*rdx]
        movss dword[rax + 4*rcx], xmm0
        jmp helio_LBB94_53
        align 16, 0x90
helio_LBB94_54:
        mov r14, qword[rbp - 72]
        lea rax, [helio_L__const_game_font_init_colors_b]
        movss xmm0, dword[rax + 4*r14]
        movss dword[rbp - 52], xmm0
        lea rax, [helio_L__const_game_font_init_colors_g]
        movss xmm0, dword[rax + 4*r14]
        movss dword[rbp - 48], xmm0
        lea rax, [helio_L__const_game_font_init_colors_r]
        movss xmm0, dword[rax + 4*r14]
        movss dword[rbp - 44], xmm0
        shl r14, 6
        mov qword[rbp - 80], r14
        mov r12d, 32
        xor r15d, r15d
        movsd xmm6, qword[helio_LCPI94_4]
        movsd xmm7, qword[helio_LCPI94_5]
        jmp helio_LBB94_55
        align 16, 0x90
helio_LBB94_78:
        mov edi, ecx
        mov esi, ecx
        mov edx, ecx
        movss xmm0, dword[rbp - 52]
        movss xmm1, dword[rbp - 48]
        movss xmm2, dword[rbp - 44]
        call rs_gen_tex_out_rgba
        mov rax, qword[rbp - 80]
        add rax, r15
        lea rbx, [rax + 2*rax]
        lea r13, [game]
        mov dword[r13 + 8*rbx + 1352], 1
        mov eax, dword[rbp - 60]
        mov dword[r13 + 8*rbx + 1356], eax
        mov dword[r13 + 8*rbx + 1360], eax
        mov r14d, dword[rbp - 56]
        mov edi, r14d
        call malloc
        mov qword[r13 + 8*rbx + 1368], rax
        mov rsi, qword[rs_gen_reg+24]
        mov rdi, rax
        mov edx, r14d
        call memcpy
        inc r15
        inc r12d
        cmp r15, 64
        movsd xmm6, qword[helio_LCPI94_4]
        movsd xmm7, qword[helio_LCPI94_5]
        je helio_LBB94_79
helio_LBB94_55:
        lea rcx, [r15 + 32]
        mov eax, dword[rs_gen_reg]
        mov edx, dword[rs_gen_reg+4]
        test eax, eax
        xorps xmm4, xmm4
        movss xmm3, dword[helio_LCPI94_2]
        jle helio_LBB94_64
        mov rsi, qword[rs_gen_reg+16]
        mov edi, eax
        and edi, 3
        mov r8d, eax
        and r8d, 2147483644
        imul edx, r12d
        xor r9d, r9d
        jmp helio_LBB94_57
        align 16, 0x90
helio_LBB94_62:
        inc r9d
        add rdx, rax
        cmp r9d, eax
        je helio_LBB94_63
helio_LBB94_57:
        xor r10d, r10d
        cmp eax, 4
        jb helio_LBB94_59
        align 16, 0x90
helio_LBB94_58:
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
        jne helio_LBB94_58
helio_LBB94_59:
        test rdi, rdi
        je helio_LBB94_62
        add r10d, edx
        mov r11, rdi
        align 16, 0x90
helio_LBB94_61:
        movsxd r10, r10d
        mov dword[rsi + 4*r10], 0
        inc r10d
        dec r11
        jne helio_LBB94_61
        jmp helio_LBB94_62
        align 16, 0x90
helio_LBB94_63:
        mov edx, dword[rs_gen_reg+4]
helio_LBB94_64:
        lea rsi, [ch_seg]
        mov esi, dword[rsi + 4*r15]
        mov rdi, qword[rs_gen_reg+16]
        mov ebx, edx
        imul edx, ecx
        xor r9d, r9d
        xor r10d, r10d
        jmp helio_LBB94_65
        align 16, 0x90
helio_LBB94_68:
        inc r10d
        add r9d, ebx
        cmp r10d, 32
        je helio_LBB94_69
helio_LBB94_65:
        test ebx, ebx
        setle r8b
        bt esi, r10d
        setae r11b
        or r11b, r8b
        jne helio_LBB94_68
        mov r11d, edx
        mov r13d, r9d
        mov r8, rbx
        align 16, 0x90
helio_LBB94_67:
        movsxd r11, r11d
        movss xmm0, dword[rdi + 4*r11]
        cvtss2sd xmm0, xmm0
        movsxd r13, r13d
        movss xmm1, dword[rdi + 4*r13]
        cvtss2sd xmm1, xmm1
        movaps xmm2, xmm1
        mulsd xmm2, xmm6
        movapd xmm5, xmm7
        subsd xmm5, xmm2
        mulsd xmm5, xmm0
        mulsd xmm0, xmm6
        movapd xmm2, xmm7
        subsd xmm2, xmm0
        mulsd xmm2, xmm1
        addsd xmm2, xmm5
        xorps xmm0, xmm0
        cvtsd2ss xmm0, xmm2
        movss dword[rdi + 4*r11], xmm0
        inc r13d
        inc r11d
        dec r8
        jne helio_LBB94_67
        jmp helio_LBB94_68
        align 16, 0x90
helio_LBB94_69:
        mov edx, dword[rs_gen_reg+4]
        test eax, eax
        jle helio_LBB94_75
        mov rsi, qword[rs_gen_reg+16]
        imul edx, ecx
        xor edi, edi
        align 16, 0x90
helio_LBB94_71:
        xor r8d, r8d
        align 16, 0x90
helio_LBB94_72:
        lea r9d, [rdx + r8]
        movsxd r9, r9d
        movss xmm0, dword[rsi + 4*r9]
        movaps xmm1, xmm3
        minss xmm1, xmm0
        cmpltss xmm0, xmm4
        andnps xmm0, xmm1
        movss dword[rsi + 4*r9], xmm0
        inc r8
        cmp rax, r8
        jne helio_LBB94_72
        inc edi
        add rdx, rax
        cmp edi, eax
        jne helio_LBB94_71
        mov edx, dword[rs_gen_reg+4]
helio_LBB94_75:
        test edx, edx
        jle helio_LBB94_78
        xor eax, eax
        xor edx, edx
        align 16, 0x90
helio_LBB94_77:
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
        jl helio_LBB94_77
        jmp helio_LBB94_78
        align 16, 0x90
helio_LBB94_79:
        mov rax, qword[rs_gen_reg+16]
        test rax, rax
        je helio_LBB94_81
        mov dword[rax - 4], 0
helio_LBB94_81:
        mov rax, qword[rs_gen_reg+24]
        test rax, rax
        mov rcx, qword[rbp - 72]
        je helio_LBB94_83
        mov dword[rax - 4], 0
        jmp helio_LBB94_83
helio_LBB94_84:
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
        mov eax, 1392
        lea rcx, [game]
        jmp helio_LBB96_1
        align 16, 0x90
helio_LBB96_5:
        mov dword[rax + rcx - 16], 0
        add rax, 48
        cmp rax, 7536
        je helio_LBB96_6
helio_LBB96_1:
        mov rdx, qword[rax + rcx - 24]
        test rdx, rdx
        je helio_LBB96_3
        mov dword[rdx - 4], 0
helio_LBB96_3:
        mov dword[rax + rcx - 40], 0
        mov rdx, qword[rax + rcx]
        test rdx, rdx
        je helio_LBB96_5
        mov dword[rdx - 4], 0
        jmp helio_LBB96_5
helio_LBB96_6:
        pop rbp
        ret
        align 16, 0x90
texture_free:
        mov rax, qword[rdi + 16]
        test rax, rax
        je helio_LBB97_2
        push rbp
        mov rbp, rsp
        mov dword[rax - 4], 0
        pop rbp
helio_LBB97_2:
        mov dword[rdi], 0
        ret
        align 16, 0x90
game_textout_init:
        push rbp
        mov rbp, rsp
        pop rbp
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
        jmp helio_LBB99_1
        align 16, 0x90
helio_LBB99_4:
        inc r12
helio_LBB99_1:
        movzx eax, byte[rbx + r12]
        cmp eax, 32
        je helio_LBB99_4
        test eax, eax
        je helio_LBB99_5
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
        lea rsi, [8*rax + 1352]
        add rsi, r13
        mov edx, dword[r15 + r13 + 1356]
        imul edx, r12d
        add edx, dword[rbp - 44]
        mov rdi, r13
        mov ecx, dword[rbp - 48]
        mov r8d, 2
        call texture_draw
        jmp helio_LBB99_4
helio_LBB99_5:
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
        shl r15d, 6
        movsxd rax, r15d
        shl rax, 3
        lea r12, [rax + 2*rax]
        xor r13d, r13d
        lea r14, [game]
        jmp helio_LBB100_1
        align 16, 0x90
helio_LBB100_4:
        inc r13
helio_LBB100_1:
        movzx eax, byte[rbx + r13]
        cmp eax, 32
        je helio_LBB100_4
        test eax, eax
        je helio_LBB100_5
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
        add rsi, 1352
        mov edx, dword[r12 + r14 + 1356]
        imul edx, r13d
        add edx, dword[rbp - 44]
        mov rdi, r14
        mov ecx, dword[rbp - 48]
        mov r8d, dword[rbp - 52]
        call texture_draw
        jmp helio_LBB100_4
helio_LBB100_5:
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
        mov ecx, dword[r12 + rax + 1356]
        movzx eax, byte[rbx]
        xor edx, edx
        test al, al
        je helio_LBB101_2
        align 16, 0x90
helio_LBB101_1:
        cmp byte[rbx + rdx + 1], 0
        lea rdx, [rdx + 1]
        jne helio_LBB101_1
helio_LBB101_2:
        imul edx, ecx
        mov r15d, 320
        sub r15d, edx
        shr r15d, 1
        add r15d, edi
        xor r13d, r13d
        jmp helio_LBB101_3
        align 16, 0x90
helio_LBB101_6:
        movzx eax, byte[rbx + r13 + 1]
        inc r13
helio_LBB101_3:
        cmp al, 32
        je helio_LBB101_6
        movzx ecx, al
        test ecx, ecx
        je helio_LBB101_7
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
        add rsi, 1352
        mov rax, qword[rbp - 56]
        mov edx, dword[rax + r12 + 1356]
        imul edx, r13d
        add edx, r15d
        mov rdi, r12
        mov ecx, dword[rbp - 44]
        mov r8d, 2
        call texture_draw
        jmp helio_LBB101_6
helio_LBB101_7:
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
        align 8
helio_LCPI102_0:
        dq 0x406fe00000000000
helio_LCPI102_1:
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
        sub rsp, 56
        mov r11d, edx
        mov eax, dword[rsi + 4]
        mov r10d, dword[rsi + 8]
        mov qword[rbp - 48], rcx
        lea r9d, [r10 + rcx]
        mov ebx, dword[rdi + 4]
        mov edx, dword[rdi + 8]
        xor r12d, r12d
        mov dword[rbp - 52], edx
        sub edx, r9d
        cmovge edx, r12d
        mov qword[rbp - 64], r11
        add r11d, eax
        mov r9d, ebx
        sub r9d, r11d
        cmovge r9d, r12d
        test r8d, 65536
        jne helio_LBB102_2
        mov rcx, qword[rbp - 48]
        mov r11d, ecx
        neg r11d
        mov r13d, ecx
        sar r13d, 31
        and r13d, r11d
        add edx, r10d
        mov rbx, qword[rbp - 64]
        mov r11d, ebx
        neg r11d
        sar ebx, 31
        and ebx, r11d
        mov dword[rbp - 56], ebx
        add r9d, eax
        mov dword[rbp - 52], edx
        mov ebx, r9d
        xor edx, edx
        jmp helio_LBB102_3
helio_LBB102_2:
        xor r13d, r13d
        mov dword[rbp - 56], 0
        mov rcx, qword[rbp - 48]
        mov r12d, ecx
        mov rcx, qword[rbp - 64]
        mov edx, ecx
        mov qword[rbp - 48], 0
        mov qword[rbp - 64], 0
helio_LBB102_3:
        imul r10d, eax
        shl r10d, 2
        test r8w, r8w
        je helio_LBB102_18
        mov qword[rbp - 88], rdx
        movzx eax, r8w
        cmp eax, 1
        mov dword[rbp - 76], ebx
        je helio_LBB102_12
        cmp eax, 2
        jne helio_LBB102_24
        cmp r13d, dword[rbp - 52]
        jge helio_LBB102_24
        add r12d, r13d
        mov rax, qword[rbp - 48]
        add eax, r13d
        mov qword[rbp - 48], rax
        movsd xmm0, qword[helio_LCPI102_0]
        movsd xmm1, qword[helio_LCPI102_1]
        jmp helio_LBB102_8
        align 16, 0x90
helio_LBB102_11:
        inc r13d
        inc r12d
        mov rax, qword[rbp - 48]
        inc eax
        mov qword[rbp - 48], rax
        cmp r13d, dword[rbp - 52]
        je helio_LBB102_24
helio_LBB102_8:
        cmp ebx, dword[rbp - 56]
        jle helio_LBB102_11
        mov eax, dword[rbp - 56]
        mov r11d, eax
        mov dword[rbp - 68], r13d
        align 16, 0x90
helio_LBB102_10:
        mov r8d, dword[rsi + 4]
        mov eax, r13d
        imul eax, r8d
        mov r15, qword[rsi + 16]
        add eax, r11d
        lea eax, [4*rax + 3]
        cdq
        idiv r10d
        movsxd rax, edx
        movzx eax, byte[r15 + rax]
        xorps xmm2, xmm2
        cvtsi2sd xmm2, eax
        divsd xmm2, xmm0
        mov r14, qword[rdi + 16]
        mov eax, dword[rdi + 4]
        mov r9, qword[rbp - 48]
        imul eax, r9d
        mov rdx, qword[rbp - 64]
        lea ecx, [rdx + r11]
        mov dword[rbp - 72], ecx
        add eax, ecx
        shl eax, 2
        movsxd rbx, eax
        imul r8d, r12d
        mov ecx, r12d
        movzx r12d, byte[r14 + rbx]
        mov rax, qword[rbp - 88]
        add eax, r11d
        mov dword[rbp - 92], eax
        add r8d, eax
        shl r8d, 2
        mov eax, r8d
        cdq
        idiv r10d
        movsxd rax, edx
        movzx eax, byte[r15 + rax]
        xorps xmm3, xmm3
        cvtsi2ss xmm3, eax
        cvtsd2ss xmm2, xmm2
        xorps xmm4, xmm4
        cvtss2sd xmm4, xmm2
        mulss xmm3, xmm2
        movapd xmm2, xmm1
        subsd xmm2, xmm4
        xorps xmm4, xmm4
        cvtsi2sd xmm4, r12d
        mov r12d, ecx
        mov rcx, r9
        cvtss2sd xmm3, xmm3
        mulsd xmm4, xmm2
        addsd xmm3, xmm4
        cvttsd2si eax, xmm3
        mov byte[r14 + rbx], al
        mov r14d, dword[rsi + 4]
        mov eax, r13d
        imul eax, r14d
        add eax, r11d
        lea eax, [4*rax + 3]
        mov r9, qword[rsi + 16]
        cdq
        idiv r10d
        movsxd rax, edx
        movzx eax, byte[r9 + rax]
        xorps xmm2, xmm2
        cvtsi2sd xmm2, eax
        mov r8, qword[rdi + 16]
        mov eax, dword[rdi + 4]
        imul eax, ecx
        mov r13d, dword[rbp - 72]
        add eax, r13d
        shl eax, 2
        imul r14d, r12d
        mov r15d, dword[rbp - 92]
        add r14d, r15d
        movsxd rbx, eax
        lea eax, [4*r14 + 1]
        cdq
        movzx r14d, byte[r8 + rbx + 1]
        idiv r10d
        movsxd rax, edx
        movzx eax, byte[r9 + rax]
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
        cvtss2sd xmm3, xmm3
        mulsd xmm4, xmm2
        addsd xmm3, xmm4
        cvttsd2si eax, xmm3
        mov byte[r8 + rbx + 1], al
        mov r14d, dword[rsi + 4]
        mov ebx, dword[rbp - 68]
        mov eax, ebx
        imul eax, r14d
        add eax, r11d
        lea eax, [4*rax + 3]
        mov r9, qword[rsi + 16]
        cdq
        idiv r10d
        movsxd rax, edx
        movzx eax, byte[r9 + rax]
        xorps xmm2, xmm2
        cvtsi2sd xmm2, eax
        mov r8, qword[rdi + 16]
        mov eax, dword[rdi + 4]
        imul eax, ecx
        add eax, r13d
        mov r13d, ebx
        shl eax, 2
        imul r14d, r12d
        add r14d, r15d
        movsxd rbx, eax
        lea eax, [4*r14 + 2]
        cdq
        movzx r14d, byte[r8 + rbx + 2]
        idiv r10d
        movsxd rax, edx
        movzx eax, byte[r9 + rax]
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
        cvtsi2sd xmm4, r14d
        cvtss2sd xmm3, xmm3
        mulsd xmm4, xmm2
        addsd xmm3, xmm4
        cvttsd2si eax, xmm3
        mov byte[r8 + rbx + 2], al
        mov ebx, dword[rbp - 76]
        inc r11d
        cmp ebx, r11d
        jne helio_LBB102_10
        jmp helio_LBB102_11
helio_LBB102_12:
        cmp r13d, dword[rbp - 52]
        jge helio_LBB102_24
        mov edx, ebx
        mov eax, dword[rbp - 56]
        sub edx, eax
        mov dword[rbp - 72], edx
        add r12d, r13d
        mov rdx, qword[rbp - 88]
        add edx, eax
        mov qword[rbp - 88], rdx
        mov rcx, qword[rbp - 48]
        add ecx, r13d
        mov qword[rbp - 48], rcx
        mov rdx, qword[rbp - 64]
        add edx, eax
        mov qword[rbp - 64], rdx
        jmp helio_LBB102_14
        align 16, 0x90
helio_LBB102_17:
        mov r13d, dword[rbp - 68]
        inc r13d
        inc r12d
        mov rax, qword[rbp - 48]
        inc eax
        mov qword[rbp - 48], rax
        cmp r13d, dword[rbp - 52]
        mov ebx, dword[rbp - 76]
        je helio_LBB102_24
helio_LBB102_14:
        mov dword[rbp - 68], r13d
        cmp ebx, dword[rbp - 56]
        jle helio_LBB102_17
        mov rax, qword[rbp - 64]
        mov r15d, eax
        mov rax, qword[rbp - 88]
        mov r13d, eax
        mov r8d, dword[rbp - 72]
        align 16, 0x90
helio_LBB102_16:
        mov r9, qword[rdi + 16]
        mov eax, dword[rdi + 4]
        mov rcx, qword[rbp - 48]
        imul eax, ecx
        add eax, r15d
        shl eax, 2
        movsxd rbx, eax
        movzx r14d, byte[r9 + rbx]
        mov r11, qword[rsi + 16]
        mov eax, dword[rsi + 4]
        imul eax, r12d
        add eax, r13d
        shl eax, 2
        cdq
        idiv r10d
        movsxd rax, edx
        movzx eax, byte[r11 + rax]
        add eax, r14d
        cmp eax, 255
        mov edx, 255
        cmovae eax, edx
        mov byte[r9 + rbx], al
        mov r9, qword[rdi + 16]
        mov eax, dword[rdi + 4]
        imul eax, ecx
        add eax, r15d
        shl eax, 2
        movsxd r11, eax
        movzx ebx, byte[r9 + r11 + 1]
        mov r14, qword[rsi + 16]
        mov eax, dword[rsi + 4]
        imul eax, r12d
        add eax, r13d
        lea eax, [4*rax + 1]
        cdq
        idiv r10d
        movsxd rax, edx
        movzx eax, byte[r14 + rax]
        add eax, ebx
        cmp eax, 255
        mov edx, 255
        cmovae eax, edx
        mov byte[r9 + r11 + 1], al
        mov r9, qword[rdi + 16]
        mov eax, dword[rdi + 4]
        imul eax, ecx
        add eax, r15d
        shl eax, 2
        movsxd r11, eax
        movzx ebx, byte[r9 + r11 + 2]
        mov r14, qword[rsi + 16]
        mov eax, dword[rsi + 4]
        imul eax, r12d
        add eax, r13d
        lea eax, [4*rax + 2]
        cdq
        idiv r10d
        movsxd rax, edx
        mov edx, 255
        movzx eax, byte[r14 + rax]
        add eax, ebx
        cmp eax, 255
        cmovae eax, edx
        mov byte[r9 + r11 + 2], al
        inc r13d
        inc r15d
        dec r8d
        jne helio_LBB102_16
        jmp helio_LBB102_17
helio_LBB102_18:
        cmp r13d, dword[rbp - 52]
        jge helio_LBB102_24
        mov rax, qword[rbp - 48]
        add eax, r13d
        mov qword[rbp - 48], rax
        jmp helio_LBB102_20
        align 16, 0x90
helio_LBB102_23:
        inc r13d
        mov rax, qword[rbp - 48]
        inc eax
        mov qword[rbp - 48], rax
        cmp r13d, dword[rbp - 52]
        je helio_LBB102_24
helio_LBB102_20:
        cmp ebx, dword[rbp - 56]
        jle helio_LBB102_23
        mov eax, dword[rbp - 56]
        mov r8d, eax
        align 16, 0x90
helio_LBB102_22:
        mov r9, qword[rsi + 16]
        mov eax, dword[rsi + 4]
        imul eax, r13d
        add eax, r8d
        shl eax, 2
        cdq
        idiv r10d
        movsxd rax, edx
        movzx eax, byte[r9 + rax]
        mov rdx, qword[rdi + 16]
        mov r9d, dword[rdi + 4]
        mov rcx, qword[rbp - 48]
        imul r9d, ecx
        mov r11, qword[rbp - 64]
        add r11d, r8d
        add r9d, r11d
        shl r9d, 2
        movsxd r9, r9d
        mov byte[rdx + r9], al
        mov r9, qword[rsi + 16]
        mov eax, dword[rsi + 4]
        imul eax, r13d
        add eax, r8d
        lea eax, [4*rax + 1]
        cdq
        idiv r10d
        movsxd rax, edx
        movzx eax, byte[r9 + rax]
        mov rdx, qword[rdi + 16]
        mov r9d, dword[rdi + 4]
        imul r9d, ecx
        add r9d, r11d
        shl r9d, 2
        movsxd r9, r9d
        mov byte[rdx + r9 + 1], al
        mov r9, qword[rsi + 16]
        mov eax, dword[rsi + 4]
        imul eax, r13d
        add eax, r8d
        lea eax, [4*rax + 2]
        cdq
        idiv r10d
        movsxd rax, edx
        movzx eax, byte[r9 + rax]
        mov rdx, qword[rdi + 16]
        mov r9d, dword[rdi + 4]
        imul r9d, ecx
        add r9d, r11d
        shl r9d, 2
        movsxd r9, r9d
        mov byte[rdx + r9 + 2], al
        mov r9, qword[rsi + 16]
        mov eax, dword[rsi + 4]
        imul eax, r13d
        add eax, r8d
        lea eax, [4*rax + 3]
        cdq
        idiv r10d
        movsxd rax, edx
        movzx eax, byte[r9 + rax]
        mov rdx, qword[rdi + 16]
        mov r9d, dword[rdi + 4]
        imul r9d, ecx
        add r9d, r11d
        shl r9d, 2
        movsxd r9, r9d
        mov byte[rdx + r9 + 3], al
        inc r8d
        cmp ebx, r8d
        jne helio_LBB102_22
        jmp helio_LBB102_23
helio_LBB102_24:
        add rsp, 56
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
        align 16, 0x90
menu_cursor_down:
        push rbp
        mov rbp, rsp
        mov eax, dword[game+7904]
        movsxd rcx, dword[game+7900]
        lea rdx, [menu_titles]
        mov rcx, qword[rdx + 8*rcx]
        align 16, 0x90
helio_LBB103_1:
        inc eax
        movsxd rdx, eax
        mov rdx, qword[rcx + 8*rdx]
        test rdx, rdx
        je helio_LBB103_4
        cmp byte[rdx], 32
        je helio_LBB103_1
        mov dword[game+7904], eax
        mov eax, dword[game+7608]
        lea rax, [rax + 2*rax]
        lea rcx, [voices]
        mov qword[rcx + 8*rax + 12], 0
helio_LBB103_4:
        pop rbp
        ret
        align 16, 0x90
game_ding:
        test edi, edi
        je helio_LBB104_1
        cmp edi, 1
        jne helio_LBB104_5
        lea rax, [game+7608]
        jmp helio_LBB104_4
helio_LBB104_1:
        lea rax, [game+7584]
helio_LBB104_4:
        push rbp
        mov rbp, rsp
        mov eax, dword[rax]
        lea rax, [rax + 2*rax]
        lea rcx, [voices]
        mov qword[rcx + 8*rax + 12], 0
        pop rbp
helio_LBB104_5:
        ret
        align 16, 0x90
menu_cursor_up:
        push rbp
        mov rbp, rsp
        mov eax, dword[game+7904]
        movsxd rcx, dword[game+7900]
        lea rdx, [menu_titles]
        align 16, 0x90
helio_LBB105_1:
        sub eax, 1
        jb helio_LBB105_4
        mov rsi, qword[rdx + 8*rcx]
        movsxd rdi, eax
        mov rsi, qword[rsi + 8*rdi]
        cmp byte[rsi], 32
        je helio_LBB105_1
        mov dword[game+7904], eax
        mov eax, dword[game+7608]
        lea rax, [rax + 2*rax]
        lea rcx, [voices]
        mov qword[rcx + 8*rax + 12], 0
helio_LBB105_4:
        pop rbp
        ret
        align 16, 0x90
menu_open:
        push rbp
        mov rbp, rsp
        cmp dword[game+7900], 4
        sete al
        cmp edi, 4
        setne cl
        cmp edi, 3
        je helio_LBB106_2
        and cl, al
        je helio_LBB106_3
helio_LBB106_2:
        mov eax, dword[game+7872]
        lea rax, [rax + 2*rax]
        lea rcx, [voices]
        mov rdx, 4294967296
        mov qword[rcx + 8*rax + 12], rdx
helio_LBB106_3:
        mov dword[game+7900], edi
        mov dword[game+7904], -1
        movsxd rax, edi
        lea rcx, [menu_titles]
        mov rax, qword[rcx + 8*rax]
        mov rdx, qword[rax]
        test rdx, rdx
        je helio_LBB106_8
        xor ecx, ecx
        align 16, 0x90
helio_LBB106_5:
        cmp byte[rdx], 32
        jne helio_LBB106_6
        inc ecx
        movsxd rdx, ecx
        mov rdx, qword[rax + 8*rdx]
        test rdx, rdx
        jne helio_LBB106_5
helio_LBB106_8:
        pop rbp
        ret
helio_LBB106_6:
        mov dword[game+7904], ecx
        pop rbp
        ret
        align 16, 0x90
soundbuf_play:
        push rbp
        mov rbp, rsp
        mov eax, dword[rdi + 8]
        lea rax, [rax + 2*rax]
        lea rcx, [voices]
        mov dword[rcx + 8*rax + 12], 0
        and esi, 1
        mov eax, dword[rdi + 8]
        lea rax, [rax + 2*rax]
        mov dword[rcx + 8*rax + 16], esi
        pop rbp
        ret
        align 16, 0x90
menu_cursor_click:
        push rbp
        mov rbp, rsp
        movsxd rdi, dword[game+7900]
        lea rax, [menu_titles]
        mov rcx, qword[rax + 8*rdi]
        movsxd rdx, dword[game+7904]
        mov rcx, qword[rcx + 8*rdx]
        movsx rcx, byte[rcx]
        mov edx, dword[game+7584]
        lea rsi, [rdx + 2*rdx]
        lea rdx, [voices]
        mov qword[rdx + 8*rsi + 12], 0
        cmp rcx, 58
        jl helio_LBB108_1
        lea rdx, [menu_actions]
        xor eax, eax
        pop rbp
        jmp qword[rdx + 8*rcx - 776]
helio_LBB108_1:
        lea esi, [rcx - 48]
        cmp edi, 4
        sete dil
        cmp esi, 4
        setne r8b
        cmp esi, 3
        je helio_LBB108_3
        and dil, r8b
        je helio_LBB108_4
helio_LBB108_3:
        mov edi, dword[game+7872]
        lea rdi, [rdi + 2*rdi]
        mov r8, 4294967296
        mov qword[rdx + 8*rdi + 12], r8
helio_LBB108_4:
        mov dword[game+7900], esi
        mov dword[game+7904], -1
        mov rax, qword[rax + 8*rcx - 384]
        mov rdx, qword[rax]
        test rdx, rdx
        je helio_LBB108_9
        xor ecx, ecx
        align 16, 0x90
helio_LBB108_6:
        cmp byte[rdx], 32
        jne helio_LBB108_7
        inc ecx
        movsxd rdx, ecx
        mov rdx, qword[rax + 8*rdx]
        test rdx, rdx
        jne helio_LBB108_6
helio_LBB108_9:
        pop rbp
        ret
helio_LBB108_7:
        mov dword[game+7904], ecx
        pop rbp
        ret
        align 16
helio_LCPI109_0:
        dd 0
        dd 8
        dd 24
        dd 0
        align 16, 0x90
menu_action_start:
        push rbp
        mov rbp, rsp
        mov qword[game+7888], 1
        mov rax, 343597383790
        mov qword[game+7916], rax
        mov qword[game+7948], 0
        mov qword[game+7924], 0
        movaps xmm0, dqword[helio_LCPI109_0]
        movups dqword[game+7932], xmm0
        mov dword[game+7956], 0
        mov dword[game+7968], 0
        mov dword[game+7520], -16777216
        mov eax, dword[game+7872]
        lea rax, [rax + 2*rax]
        lea rcx, [voices]
        mov dword[rcx + 8*rax + 16], 0
        mov edx, dword[rcx + 8*rax + 8]
        mov dword[rcx + 8*rax + 12], edx
        pop rbp
        ret
        align 16, 0x90
soundbuf_stop:
        push rbp
        mov rbp, rsp
        mov eax, dword[rdi + 8]
        lea rax, [rax + 2*rax]
        lea rcx, [voices]
        mov dword[rcx + 8*rax + 16], 0
        mov eax, dword[rdi + 8]
        lea rax, [rax + 2*rax]
        mov edx, dword[rcx + 8*rax + 8]
        mov dword[rcx + 8*rax + 12], edx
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
        jmp helio_call
        align 16, 0x90
menu_action_change_window_scale:
        push rbp
        mov rbp, rsp
        mov edi, 1
        pop rbp
        jmp game_change_window_scale
        align 16, 0x90
game_change_window_scale:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov ebx, edi
        movsx r14d, byte[window_scale_str+3]
        mov edi, 13
        mov esi, 9
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        xor r9d, r9d
        call helio_call
        movzx ecx, ax
        cmp ecx, 341
        mov edx, 340
        cmovae edx, ecx
        cmp edx, 2900
        mov ecx, 2900
        cmovb ecx, edx
        add ecx, -20
        movzx ecx, cx
        imul ecx, ecx, 52429
        shr ecx, 24
        mov edx, 1
        mov esi, 1
        cmp eax, 13369344
        jb helio_LBB113_2
        shr eax, 16
        add eax, -24
        shr eax, 2
        imul rsi, rax, 381774871
        shr rsi, 34
helio_LBB113_2:
        cmp esi, ecx
        cmovb ecx, esi
        lea eax, [rbx + r14]
        add eax, -48
        test eax, eax
        mov r14d, eax
        cmovle r14d, ecx
        cmp eax, ecx
        cmovg r14d, edx
        mov dword[game+7908], r14d
        mov rax, qword[game+24]
        test rax, rax
        je helio_LBB113_4
        mov dword[rax - 4], 0
helio_LBB113_4:
        mov eax, r14d
        imul eax, r14d
        imul edi, eax, 230400
        call malloc
        mov qword[game+24], rax
        mov eax, r14d
        shl eax, 6
        lea r15d, [rax + 4*rax]
        imul r12d, r14d, -180
        xor ebx, ebx
        mov edi, 13
        mov esi, 9
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        xor r9d, r9d
        call helio_call
        movzx ecx, ax
        sub ecx, r15d
        shr eax, 16
        test ecx, ecx
        cmovle ecx, ebx
        cmp ecx, 100
        mov edx, 100
        cmovge ecx, edx
        add eax, r12d
        add eax, -24
        test eax, eax
        cmovg ebx, eax
        cmp ebx, 100
        cmovge ebx, edx
        imul eax, r14d, 11796480
        or eax, r15d
        movsxd rdx, eax
        shl ebx, 16
        or ebx, ecx
        mov edi, 13
        mov esi, 31
        mov rcx, rbx
        xor r8d, r8d
        xor r9d, r9d
        call helio_call
        test rax, rax
        jns helio_LBB113_6
        xor edi, edi
        xor esi, esi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        xor r9d, r9d
        call helio_call
helio_LBB113_6:
        add r14b, 48
        mov byte[window_scale_str+3], r14b
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
        align 16, 0x90
menu_action_resume:
        push rbp
        mov rbp, rsp
        mov dword[game+7888], 1
        pop rbp
        ret
        align 8
helio_LCPI115_0:
        dq 0x3e10000000000000
helio_LCPI115_1:
        dq 0x3ff0000000000000
helio_LCPI115_2:
        dq 0x3fdccccccccccccd
helio_LCPI115_3:
        dq 0x3fe0000000000000
helio_LCPI115_4:
        dq 0x406fe00000000000
helio_LCPI115_5:
        dq 0x3fa999999999999a
helio_LCPI115_6:
        dq 0x3fdf5c28f5c28f5c
helio_LCPI115_7:
        dq 0x4074000000000000
helio_LCPI115_8:
        dq 0x4066800000000000
        align 16
helio_LCPI115_9:
        dd 1111228416
        dd 4
        dd 1056964608
        dd 1148846080
        align 4
helio_LCPI115_10:
        dd 0x3f800000
helio_LCPI115_11:
        dd 0x3f000000
helio_LCPI115_12:
        dd 0x423c0000
helio_LCPI115_13:
        dd 0x447a0000
helio_LCPI115_14:
        dd 0x41c80000
helio_LCPI115_15:
        dd 0x40000000
helio_LCPI115_16:
        dd 0xc1800000
helio_LCPI115_17:
        dd 0xbf800000
helio_LCPI115_18:
        dd 0xc0800000
helio_LCPI115_19:
        dd 0xc0400000
helio_LCPI115_20:
        dd 0xc0000000
        align 16, 0x90
game_draw:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 72
        mov ecx, dword[game+8]
        imul ecx, dword[game+4]
        mov rax, qword[game+16]
        test ecx, ecx
        jle helio_LBB115_3
        mov ecx, dword[game+7520]
        xor edx, edx
        xor esi, esi
        align 16, 0x90
helio_LBB115_2:
        movsxd rdx, edx
        mov dword[rax + rdx], ecx
        mov edi, dword[game+8]
        imul edi, dword[game+4]
        inc rsi
        movsxd rdi, edi
        add edx, 4
        cmp rsi, rdi
        jl helio_LBB115_2
helio_LBB115_3:
        mov dword[game+7520], -16777216
        mov ecx, 55869440
        mov edx, 377420
        movsd xmm0, qword[helio_LCPI115_0]
        movsd xmm1, qword[helio_LCPI115_1]
        movsd xmm2, qword[helio_LCPI115_2]
        movsd xmm3, qword[helio_LCPI115_3]
        movsd xmm4, qword[helio_LCPI115_4]
        movsd xmm5, qword[helio_LCPI115_5]
        movsd xmm6, qword[helio_LCPI115_6]
        movsd xmm7, qword[helio_LCPI115_7]
        movsd xmm8, qword[helio_LCPI115_8]
        align 16, 0x90
helio_LBB115_4:
        lea esi, [rdx - 371550]
        lea edi, [rcx - 7782400]
        xor edi, esi
        mov esi, edi
        imul esi, edi
        imul esi, esi, 15731
        add esi, 789221
        movapd xmm9, xmm1
        imul esi, edi
        lea edi, [rdx - 370600]
        xor edi, ecx
        mov r8d, edi
        add esi, 1376312589
        imul r8d, edi
        imul r8d, r8d, 15731
        add r8d, 789221
        and esi, 2147483647
        imul r8d, edi
        xorps xmm10, xmm10
        cvtsi2ss xmm10, esi
        add r8d, 1376312589
        and r8d, 2147483647
        cvtss2sd xmm10, xmm10
        xorps xmm11, xmm11
        cvtsi2ss xmm11, r8d
        mulsd xmm10, xmm0
        cvtss2sd xmm11, xmm11
        mulsd xmm11, xmm0
        subsd xmm9, xmm10
        movapd xmm10, xmm1
        subsd xmm10, xmm11
        cvtsd2ss xmm9, xmm9
        xorps xmm11, xmm11
        cvtsd2ss xmm11, xmm10
        cvtss2sd xmm9, xmm9
        movaps xmm10, xmm9
        cvtss2sd xmm11, xmm11
        mulsd xmm9, xmm5
        lea esi, [rcx - 1259012096]
        xor esi, edx
        mov edi, esi
        mulsd xmm11, xmm6
        imul edi, esi
        imul edi, edi, 15731
        add edi, 789221
        mulsd xmm10, xmm2
        imul edi, esi
        add edi, 1376312589
        and edi, 2147483647
        mulsd xmm9, xmm4
        cvtsi2ss xmm12, edi
        addsd xmm10, xmm3
        addsd xmm11, xmm3
        cvtss2sd xmm12, xmm12
        mulsd xmm10, xmm4
        mulsd xmm11, xmm7
        mulsd xmm12, xmm0
        cvttsd2si esi, xmm11
        movapd xmm11, xmm1
        subsd xmm11, xmm12
        cvttpd2dq xmm12, xmm10
        cvtsd2ss xmm11, xmm11
        cvtdq2pd xmm12, xmm12
        cvtss2sd xmm11, xmm11
        mulsd xmm11, xmm6
        addsd xmm9, xmm12
        addsd xmm11, xmm3
        mulsd xmm11, xmm8
        cvttsd2si edi, xmm10
        cvttsd2si r8d, xmm11
        cvttsd2si r9d, xmm9
        imul r8d, dword[game+4]
        imul r9d, r9d, 65792
        add r8d, esi
        shl r8d, 2
        movsxd rsi, r8d
        add edi, r9d
        add edi, -16777216
        mov dword[rax + rsi], edi
        add ecx, 2334720
        add edx, 285
        cmp ecx, 289341440
        jne helio_LBB115_4
        mov eax, dword[game+84]
        mov ecx, dword[game+88]
        imul ecx, eax
        test ecx, ecx
        jle helio_LBB115_8
        xor ecx, ecx
        mov rdx, qword[game+96]
        xor esi, esi
        align 16, 0x90
helio_LBB115_7:
        movsxd rcx, ecx
        mov dword[rdx + rcx], 0
        inc rsi
        mov eax, dword[game+84]
        mov edi, dword[game+88]
        imul edi, eax
        movsxd rdi, edi
        add ecx, 4
        cmp rsi, rdi
        jl helio_LBB115_7
helio_LBB115_8:
        movaps xmm0, dqword[helio_LCPI115_9]
        movups dqword[rs_perlin_conf], xmm0
        mov rcx, 1099511627823
        mov qword[rs_perlin_conf+16], rcx
        test eax, eax
        jle helio_LBB115_44
        xor ebx, ebx
        mov r14, qword[game+96]
        movss xmm1, dword[helio_LCPI115_10]
        movss xmm2, dword[helio_LCPI115_13]
        xorpd xmm3, xmm3
        movss xmm4, dword[helio_LCPI115_11]
        mov r12d, 999
        jmp helio_LBB115_10
        align 16, 0x90
helio_LBB115_42:
        mov edi, dword[game+84]
helio_LBB115_43:
        inc ebx
        cmp ebx, edi
        jge helio_LBB115_44
helio_LBB115_10:
        mov eax, dword[game+7912]
        add eax, ebx
        xorps xmm5, xmm5
        cvtsi2ss xmm5, eax
        mov r15d, dword[rs_perlin_conf+4]
        test r15d, r15d
        jle helio_LBB115_19
        xorpd xmm6, xmm6
        movaps xmm0, xmm1
        cmp r15d, 8
        jb helio_LBB115_14
        mov eax, r15d
        and eax, 2147483640
        movaps xmm0, xmm1
        align 16, 0x90
helio_LBB115_13:
        addss xmm6, xmm0
        mulss xmm0, xmm4
        addss xmm6, xmm0
        mulss xmm0, xmm4
        addss xmm6, xmm0
        mulss xmm0, xmm4
        addss xmm6, xmm0
        mulss xmm0, xmm4
        addss xmm6, xmm0
        mulss xmm0, xmm4
        addss xmm6, xmm0
        mulss xmm0, xmm4
        addss xmm6, xmm0
        mulss xmm0, xmm4
        addss xmm6, xmm0
        mulss xmm0, xmm4
        add eax, -8
        jne helio_LBB115_13
helio_LBB115_14:
        mov eax, r15d
        and eax, 7
        je helio_LBB115_16
        align 16, 0x90
helio_LBB115_15:
        addss xmm6, xmm0
        mulss xmm0, xmm4
        dec eax
        jne helio_LBB115_15
helio_LBB115_16:
        movss dword[rbp - 60], xmm6
        xorps xmm0, xmm0
        cvtsi2ss xmm0, dword[rs_perlin_conf+20]
        movss dword[rbp - 64], xmm0
        xorps xmm6, xmm6
        mov r13d, r15d
        movss xmm0, dword[helio_LCPI115_12]
        movss dword[rbp - 76], xmm5
        align 16, 0x90
helio_LBB115_17:
        movss dword[rbp - 68], xmm1
        movss dword[rbp - 56], xmm0
        movss dword[rbp - 72], xmm6
        movss xmm0, dword[rbp - 56]
        mulss xmm0, xmm5
        movss xmm4, dword[rbp - 64]
        divss xmm0, xmm4
        addss xmm0, xmm2
        movss xmm1, dword[rbp - 56]
        mulss xmm1, xmm3
        divss xmm1, xmm4
        addss xmm1, xmm2
        call rs_perlin_noise
        movss xmm1, dword[rbp - 68]
        movss xmm6, dword[rbp - 72]
        movss xmm5, dword[rbp - 76]
        movss xmm4, dword[helio_LCPI115_11]
        xorps xmm3, xmm3
        movss xmm2, dword[helio_LCPI115_13]
        mulss xmm0, xmm1
        addss xmm6, xmm0
        movss xmm0, dword[rbp - 56]
        mulss xmm1, xmm4
        addss xmm0, xmm0
        dec r13d
        jne helio_LBB115_17
        divss xmm6, dword[rbp - 60]
        movss xmm0, dword[helio_LCPI115_14]
        mulss xmm6, xmm0
        addss xmm6, xmm0
        cvttss2si eax, xmm6
        movss xmm1, dword[helio_LCPI115_10]
helio_LBB115_19:
        lea esi, [rax + 2]
        mov edx, dword[game+88]
        mov ecx, edx
        sub ecx, eax
        cmp esi, edx
        mov edi, 2
        cmovl ecx, edi
        test ecx, ecx
        jle helio_LBB115_26
        cmp edx, esi
        cmovl esi, edx
        lea edi, [rax + 1]
        xor edx, edx
        cmp esi, edi
        je helio_LBB115_23
        mov esi, ecx
        and esi, 2147483646
        xor edx, edx
        mov edi, eax
        align 16, 0x90
helio_LBB115_22:
        mov r8d, dword[game+84]
        imul r8d, edi
        add r8d, ebx
        shl r8d, 2
        movsxd r8, r8d
        mov dword[r14 + r8], -15650048
        lea r8d, [rdi + 1]
        imul r8d, dword[game+84]
        add r8d, ebx
        shl r8d, 2
        movsxd r8, r8d
        mov dword[r14 + r8], -15650048
        add edx, 2
        add edi, 2
        cmp esi, edx
        jne helio_LBB115_22
helio_LBB115_23:
        test cl, 1
        je helio_LBB115_25
        add edx, eax
        imul edx, dword[game+84]
        add edx, ebx
        shl edx, 2
        movsxd rax, edx
        mov dword[r14 + rax], -15650048
helio_LBB115_25:
        mov r15d, dword[rs_perlin_conf+4]
        mov eax, dword[game+7912]
        add eax, ebx
        xorps xmm5, xmm5
        cvtsi2ss xmm5, eax
helio_LBB115_26:
        test r15d, r15d
        jle helio_LBB115_35
        xorpd xmm6, xmm6
        movaps xmm0, xmm1
        cmp r15d, 8
        jb helio_LBB115_30
        mov eax, r15d
        and eax, 2147483640
        movaps xmm0, xmm1
        align 16, 0x90
helio_LBB115_29:
        addss xmm6, xmm0
        mulss xmm0, xmm4
        addss xmm6, xmm0
        mulss xmm0, xmm4
        addss xmm6, xmm0
        mulss xmm0, xmm4
        addss xmm6, xmm0
        mulss xmm0, xmm4
        addss xmm6, xmm0
        mulss xmm0, xmm4
        addss xmm6, xmm0
        mulss xmm0, xmm4
        addss xmm6, xmm0
        mulss xmm0, xmm4
        addss xmm6, xmm0
        mulss xmm0, xmm4
        add eax, -8
        jne helio_LBB115_29
helio_LBB115_30:
        mov eax, r15d
        and eax, 7
        je helio_LBB115_32
        align 16, 0x90
helio_LBB115_31:
        addss xmm6, xmm0
        mulss xmm0, xmm4
        dec eax
        jne helio_LBB115_31
helio_LBB115_32:
        movss dword[rbp - 60], xmm6
        xorps xmm0, xmm0
        cvtsi2ss xmm0, dword[rs_perlin_conf+20]
        movss dword[rbp - 64], xmm0
        xorps xmm6, xmm6
        movss xmm0, dword[helio_LCPI115_12]
        movss dword[rbp - 76], xmm5
        align 16, 0x90
helio_LBB115_33:
        movss dword[rbp - 68], xmm1
        movss dword[rbp - 56], xmm0
        movss dword[rbp - 72], xmm6
        movss xmm0, dword[rbp - 56]
        mulss xmm0, xmm5
        movss xmm4, dword[rbp - 64]
        divss xmm0, xmm4
        addss xmm0, xmm2
        movss xmm1, dword[rbp - 56]
        mulss xmm1, xmm3
        divss xmm1, xmm4
        addss xmm1, xmm2
        call rs_perlin_noise
        movss xmm1, dword[rbp - 68]
        movss xmm6, dword[rbp - 72]
        movss xmm5, dword[rbp - 76]
        movss xmm4, dword[helio_LCPI115_11]
        xorps xmm3, xmm3
        movss xmm2, dword[helio_LCPI115_13]
        mulss xmm0, xmm1
        addss xmm6, xmm0
        movss xmm0, dword[rbp - 56]
        mulss xmm1, xmm4
        addss xmm0, xmm0
        dec r15d
        jne helio_LBB115_33
        divss xmm6, dword[rbp - 60]
        movss xmm0, dword[helio_LCPI115_14]
        mulss xmm6, xmm0
        addss xmm6, xmm0
        addss xmm6, dword[helio_LCPI115_15]
        cvttss2si eax, xmm6
        movss xmm1, dword[helio_LCPI115_10]
helio_LBB115_35:
        lea esi, [rax + 999]
        mov edx, dword[game+88]
        mov ecx, edx
        sub ecx, eax
        cmp esi, edx
        cmovl ecx, r12d
        mov edi, dword[game+84]
        cmp ebx, edi
        jge helio_LBB115_43
        test ecx, ecx
        jle helio_LBB115_43
        cmp edx, esi
        cmovl esi, edx
        lea edi, [rax + 1]
        xor edx, edx
        cmp esi, edi
        je helio_LBB115_40
        mov esi, ecx
        and esi, 2147483646
        xor edx, edx
        mov edi, eax
        align 16, 0x90
helio_LBB115_39:
        mov r8d, dword[game+84]
        imul r8d, edi
        add r8d, ebx
        shl r8d, 2
        movsxd r8, r8d
        mov dword[r14 + r8], -16777216
        lea r8d, [rdi + 1]
        imul r8d, dword[game+84]
        add r8d, ebx
        shl r8d, 2
        movsxd r8, r8d
        mov dword[r14 + r8], -16777216
        add edx, 2
        add edi, 2
        cmp esi, edx
        jne helio_LBB115_39
helio_LBB115_40:
        test cl, 1
        je helio_LBB115_42
        add edx, eax
        imul edx, dword[game+84]
        add edx, ebx
        shl edx, 2
        movsxd rax, edx
        mov dword[r14 + rax], -16777216
        jmp helio_LBB115_42
helio_LBB115_44:
        cmp dword[game+7888], 0
        je helio_LBB115_52
        cmp dword[game+7968], 0
        jle helio_LBB115_104
        xor r15d, r15d
        lea rbx, [game]
        lea r14, [game+200]
        mov r12d, 8
        movss xmm7, dword[helio_LCPI115_10]
        jmp helio_LBB115_47
helio_LBB115_114:
        movsxd rax, dword[r13 + 8]
        lea rax, [rax + 2*rax]
        lea rsi, [rbx + 8*rax]
        add rsi, 392
helio_LBB115_113:
        xorps xmm0, xmm0
        cvtsi2ss xmm0, dword[r13 + 12]
        movss xmm1, dword[r13 + 16]
        subss xmm1, xmm0
        cvttss2si edx, xmm1
        movss xmm1, dword[r13 + 20]
        subss xmm1, xmm0
        cvttss2si ecx, xmm1
        mov rdi, rbx
        mov r8d, 2
        call texture_draw
        movss xmm7, dword[helio_LCPI115_10]
helio_LBB115_103:
        inc r15
        movsxd rax, dword[game+7968]
        cmp r15, rax
        jge helio_LBB115_104
helio_LBB115_47:
        mov rax, qword[game+7960]
        mov rcx, r15
        shl rcx, 5
        lea r13, [rax + rcx]
        mov eax, dword[rax + rcx]
        cmp eax, 3
        jle helio_LBB115_48
        cmp eax, 5
        jg helio_LBB115_107
        cmp eax, 4
        je helio_LBB115_114
        cmp eax, 5
        jne helio_LBB115_103
        xorps xmm0, xmm0
        cvtsi2ss xmm0, dword[r13 + 12]
        movss xmm1, dword[r13 + 16]
        subss xmm1, xmm0
        cvttss2si edx, xmm1
        movss xmm1, dword[r13 + 20]
        subss xmm1, xmm0
        cvttss2si ecx, xmm1
        mov rdi, rbx
        mov rsi, r14
        mov r8d, 2
        call texture_draw
        xorps xmm0, xmm0
        cvtsi2ss xmm0, dword[r13 + 12]
        movss xmm1, dword[r13 + 16]
        subss xmm1, xmm0
        cvttss2si edx, xmm1
        movss xmm1, dword[r13 + 20]
        subss xmm1, xmm0
        cvttss2si ecx, xmm1
        mov rdi, rbx
        mov rsi, r14
        mov r8d, 1
        call texture_draw
        movss xmm8, dword[helio_LCPI115_15]
        movss xmm7, dword[helio_LCPI115_10]
        movss xmm6, dword[helio_LCPI115_16]
        cmp dword[r13 + 8], -5
        jl helio_LBB115_103
        movss xmm0, dword[r13 + 16]
        movss xmm1, dword[r13 + 20]
        xor ecx, ecx
        mov rax, qword[game+16]
        jmp helio_LBB115_76
        align 16, 0x90
helio_LBB115_102:
        movsxd rdx, dword[r13 + 8]
        imul rdx, rdx, 715827883
        mov rsi, rdx
        shr rsi, 63
        shr rdx, 32
        add edx, esi
        cmp ecx, edx
        lea ecx, [rcx + 1]
        jge helio_LBB115_103
helio_LBB115_76:
        xorps xmm4, xmm4
        cvtsi2ss xmm4, dword[r13 + 12]
        movaps xmm3, xmm0
        subss xmm3, xmm4
        lea edx, [4*rcx]
        xorps xmm2, xmm2
        cvtsi2ss xmm2, edx
        addss xmm3, xmm2
        cvttss2si r9d, xmm3
        movaps xmm5, xmm1
        subss xmm5, xmm4
        addss xmm5, xmm6
        cvttss2si edx, xmm5
        lea r8d, [rdx + 8]
        mov edi, dword[game+8]
        mov esi, edi
        sub esi, edx
        cmp r8d, edi
        mov r10d, esi
        cmovl r10d, r12d
        test r9d, r9d
        js helio_LBB115_85
        cmp dword[game+4], r9d
        jle helio_LBB115_85
        test r10d, r10d
        jle helio_LBB115_85
        cmp edi, r8d
        cmovl r8d, edi
        lea edi, [rdx + 1]
        xor esi, esi
        cmp r8d, edi
        je helio_LBB115_82
        mov edi, r10d
        and edi, 2147483646
        xor esi, esi
        mov r8d, edx
        align 16, 0x90
helio_LBB115_81:
        mov r11d, dword[game+4]
        imul r11d, r8d
        add r11d, r9d
        shl r11d, 2
        movsxd r11, r11d
        mov dword[rax + r11], -6737101
        lea r11d, [r8 + 1]
        imul r11d, dword[game+4]
        add r11d, r9d
        shl r11d, 2
        movsxd r11, r11d
        mov dword[rax + r11], -6737101
        add esi, 2
        add r8d, 2
        cmp edi, esi
        jne helio_LBB115_81
helio_LBB115_82:
        test r10b, 1
        je helio_LBB115_84
        add esi, edx
        imul esi, dword[game+4]
        add esi, r9d
        shl esi, 2
        movsxd rdx, esi
        mov dword[rax + rdx], -6737101
helio_LBB115_84:
        xorps xmm4, xmm4
        cvtsi2ss xmm4, dword[r13 + 12]
        mov edi, dword[game+8]
        movaps xmm3, xmm0
        subss xmm3, xmm4
        movaps xmm5, xmm1
        subss xmm5, xmm4
        addss xmm5, xmm6
        cvttss2si edx, xmm5
        addss xmm3, xmm2
        lea r8d, [rdx + 8]
        mov esi, edi
        sub esi, edx
helio_LBB115_85:
        movaps xmm4, xmm3
        addss xmm4, xmm7
        cvttss2si r9d, xmm4
        cmp r8d, edi
        mov r10d, esi
        cmovl r10d, r12d
        test r9d, r9d
        js helio_LBB115_94
        cmp dword[game+4], r9d
        jle helio_LBB115_94
        test r10d, r10d
        jle helio_LBB115_94
        xor esi, esi
        cmp r10d, 1
        je helio_LBB115_91
        mov edi, r10d
        and edi, 2147483646
        xor esi, esi
        mov r8d, edx
        align 16, 0x90
helio_LBB115_90:
        mov r11d, dword[game+4]
        imul r11d, r8d
        add r11d, r9d
        shl r11d, 2
        movsxd r11, r11d
        mov dword[rax + r11], -6737101
        lea r11d, [r8 + 1]
        imul r11d, dword[game+4]
        add r11d, r9d
        shl r11d, 2
        movsxd r11, r11d
        mov dword[rax + r11], -6737101
        add esi, 2
        add r8d, 2
        cmp edi, esi
        jne helio_LBB115_90
helio_LBB115_91:
        test r10b, 1
        je helio_LBB115_93
        add esi, edx
        imul esi, dword[game+4]
        add esi, r9d
        shl esi, 2
        movsxd rdx, esi
        mov dword[rax + rdx], -6737101
helio_LBB115_93:
        xorps xmm4, xmm4
        cvtsi2ss xmm4, dword[r13 + 12]
        movaps xmm3, xmm0
        subss xmm3, xmm4
        movaps xmm5, xmm1
        subss xmm5, xmm4
        mov edi, dword[game+8]
        addss xmm5, xmm6
        cvttss2si edx, xmm5
        addss xmm3, xmm2
        lea r8d, [rdx + 8]
        mov esi, edi
        sub esi, edx
helio_LBB115_94:
        addss xmm3, xmm8
        cvttss2si r9d, xmm3
        cmp r8d, edi
        cmovl esi, r12d
        test r9d, r9d
        js helio_LBB115_102
        cmp dword[game+4], r9d
        jle helio_LBB115_102
        test esi, esi
        jle helio_LBB115_102
        xor edi, edi
        cmp esi, 1
        je helio_LBB115_100
        mov r8d, esi
        and r8d, 2147483646
        xor edi, edi
        mov r10d, edx
        align 16, 0x90
helio_LBB115_99:
        mov r11d, dword[game+4]
        imul r11d, r10d
        add r11d, r9d
        shl r11d, 2
        movsxd r11, r11d
        mov dword[rax + r11], -6737101
        lea r11d, [r10 + 1]
        imul r11d, dword[game+4]
        add r11d, r9d
        shl r11d, 2
        movsxd r11, r11d
        mov dword[rax + r11], -6737101
        add edi, 2
        add r10d, 2
        cmp r8d, edi
        jne helio_LBB115_99
helio_LBB115_100:
        test sil, 1
        je helio_LBB115_102
        add edi, edx
        imul edi, dword[game+4]
        add edi, r9d
        shl edi, 2
        movsxd rdx, edi
        mov dword[rax + rdx], -6737101
        jmp helio_LBB115_102
        align 16, 0x90
helio_LBB115_48:
        cmp eax, 1
        je helio_LBB115_110
        cmp eax, 2
        je helio_LBB115_112
        cmp eax, 3
        jne helio_LBB115_103
        movsxd rax, dword[r13 + 8]
        lea rax, [rax + 2*rax]
        lea rsi, [rbx + 8*rax]
        add rsi, 200
        jmp helio_LBB115_113
        align 16, 0x90
helio_LBB115_107:
        cmp eax, 6
        je helio_LBB115_111
        cmp eax, 7
        jne helio_LBB115_103
        movsxd rax, dword[r13 + 24]
        lea rax, [rax + 2*rax]
        lea rsi, [rbx + 8*rax]
        add rsi, 776
        jmp helio_LBB115_113
helio_LBB115_110:
        movss xmm0, dword[r13 + 16]
        movaps xmm1, xmm0
        addss xmm1, dword[helio_LCPI115_18]
        cvttss2si edx, xmm1
        cvttss2si ecx, dword[r13 + 20]
        mov rax, qword[game+16]
        mov esi, dword[game+4]
        imul esi, ecx
        add esi, edx
        shl esi, 2
        movsxd rdx, esi
        mov dword[rax + rdx], -16729344
        movaps xmm1, xmm0
        addss xmm1, dword[helio_LCPI115_19]
        cvttss2si edx, xmm1
        mov esi, dword[game+4]
        imul esi, ecx
        add esi, edx
        shl esi, 2
        movsxd rdx, esi
        movaps xmm1, xmm0
        addss xmm1, dword[helio_LCPI115_20]
        cvttss2si esi, xmm1
        mov dword[rax + rdx], -16724992
        mov edx, dword[game+4]
        imul edx, ecx
        add edx, esi
        shl edx, 2
        movsxd rdx, edx
        cvttss2si esi, xmm0
        mov dword[rax + rdx], -16720640
        addss xmm0, dword[helio_LCPI115_17]
        cvttss2si edx, xmm0
        mov edi, dword[game+4]
        imul edi, ecx
        add edi, edx
        shl edi, 2
        movsxd rdx, edi
        mov dword[rax + rdx], -16716288
        imul ecx, dword[game+4]
        add ecx, esi
        shl ecx, 2
        movsxd rcx, ecx
        mov dword[rax + rcx], -16711936
        jmp helio_LBB115_103
helio_LBB115_111:
        movss xmm0, dword[r13 + 16]
        movss xmm1, dword[r13 + 20]
        movaps xmm2, xmm0
        movss xmm3, dword[helio_LCPI115_17]
        addss xmm2, xmm3
        cvttss2si esi, xmm2
        cvttss2si ecx, xmm1
        mov rax, qword[game+16]
        mov edx, dword[game+4]
        imul edx, ecx
        add edx, esi
        shl edx, 2
        movsxd rdx, edx
        mov dword[rax + rdx], -65536
        addss xmm1, xmm3
        cvttss2si edx, xmm1
        mov edi, dword[game+4]
        imul edi, edx
        add edi, esi
        shl edi, 2
        movsxd rdi, edi
        mov dword[rax + rdi], -39424
        mov edi, dword[game+4]
        imul edi, ecx
        add edi, esi
        shl edi, 2
        movsxd rsi, edi
        cvttss2si edi, xmm0
        mov dword[rax + rsi], -65536
        mov esi, dword[game+4]
        imul esi, edx
        add esi, edi
        shl esi, 2
        movsxd rsi, esi
        mov dword[rax + rsi], -65536
        mov esi, dword[game+4]
        imul esi, ecx
        add esi, edi
        shl esi, 2
        movsxd rsi, esi
        mov dword[rax + rsi], -39424
        addss xmm0, xmm7
        cvttss2si esi, xmm0
        imul edx, dword[game+4]
        add edx, esi
        shl edx, 2
        movsxd rdx, edx
        mov dword[rax + rdx], -65536
        imul ecx, dword[game+4]
        add ecx, esi
        shl ecx, 2
        movsxd rcx, ecx
        mov dword[rax + rcx], -39424
        jmp helio_LBB115_103
helio_LBB115_112:
        movsxd rax, dword[r13 + 24]
        lea rax, [rax + 2*rax]
        lea rsi, [rbx + 8*rax]
        add rsi, 584
        jmp helio_LBB115_113
helio_LBB115_104:
        lea rbx, [game]
        mov edx, dword[game+7916]
        add edx, -8
        mov ecx, dword[game+7920]
        add ecx, -4
        lea rsi, [game+104]
        mov rdi, rbx
        mov r8d, 2
        call texture_draw
        mov edx, dword[game+7916]
        add edx, -8
        mov ecx, dword[game+7920]
        add ecx, -4
        lea rsi, [game+128]
        mov rdi, rbx
        mov r8d, 2
        call texture_draw
        mov edx, dword[game+7916]
        mov ecx, dword[game+7920]
        add ecx, -4
        lea rsi, [game+152]
        mov rdi, rbx
        mov r8d, 2
        call texture_draw
        mov edx, dword[game+7916]
        mov ecx, dword[game+7920]
        add ecx, -4
        lea rsi, [game+176]
        mov rdi, rbx
        mov r8d, 2
        call texture_draw
        cmp dword[game+7948], 0
        jne helio_LBB115_129
        mov eax, dword[game+7952]
        add eax, -25
        mov ecx, eax
        imul ecx, eax
        imul ecx, eax
        movsxd rax, ecx
        imul rax, rax, -1374389535
        mov rcx, rax
        sar rcx, 37
        shr rax, 63
        mov rdx, 8680723763676927029
        mov qword[rbp - 88], rdx
        mov byte[rbp - 80], 0
        mov edx, dword[game+7956]
        inc edx
        cmp edx, 10
        jl helio_LBB115_115
        mov edi, edx
        mov esi, 3435973837
        imul rsi, rdi
        shr rsi, 35
        lea edi, [rsi + rsi]
        lea edi, [rdi + 4*rdi]
        sub edx, edi
        or dl, 48
        jmp helio_LBB115_116
helio_LBB115_52:
        lea rdi, [game]
        movsxd rax, dword[game+7900]
        test rax, rax
        lea rcx, [menu_titles]
        mov rbx, qword[rcx + 8*rax]
        mov eax, 80
        mov r14d, 50
        cmove r14d, eax
        mov eax, dword[game+7904]
        lea eax, [rax + 4*rax]
        lea ecx, [rax + 2*rax]
        add ecx, r14d
        lea rsi, [game+7496]
        xor edx, edx
        mov r8d, 2
        call texture_draw
        mov r12, qword[rbx]
        jmp helio_LBB115_53
        align 16, 0x90
helio_LBB115_59:
        add r14d, 15
        mov rbx, qword[rbp - 56]
        mov r12, qword[rbx + 8]
        add rbx, 8
helio_LBB115_53:
        test r12, r12
        je helio_LBB115_60
        mov qword[rbp - 56], rbx
        cmp byte[r12], 32
        mov r13d, 0
        mov eax, 192
        cmove r13d, eax
        lea eax, [8*r13]
        lea r15, [rax + 2*rax]
        xor ebx, ebx
        jmp helio_LBB115_55
        align 16, 0x90
helio_LBB115_58:
        inc rbx
helio_LBB115_55:
        movzx eax, byte[r12 + rbx + 1]
        cmp eax, 32
        je helio_LBB115_58
        test eax, eax
        je helio_LBB115_59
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
        add eax, r13d
        cdqe
        lea rax, [rax + 2*rax]
        lea rdi, [game]
        lea rsi, [rdi + 8*rax]
        add rsi, 1352
        mov edx, dword[r15 + rdi + 1356]
        imul edx, ebx
        add edx, 20
        mov ecx, r14d
        mov r8d, 2
        call texture_draw
        jmp helio_LBB115_58
helio_LBB115_60:
        cmp dword[game+7900], 0
        jne helio_LBB115_185
        lea rsi, [game+200]
        lea rbx, [game]
        mov rdi, rbx
        mov edx, 236
        mov ecx, 13
        mov r8d, 1
        call texture_draw
        lea rsi, [game+224]
        mov rdi, rbx
        mov edx, 277
        mov ecx, 114
        mov r8d, 1
        call texture_draw
        lea rsi, [game+248]
        mov rdi, rbx
        mov edx, 231
        mov ecx, 72
        mov r8d, 1
        call texture_draw
        xor r14d, r14d
        lea r15, [helio_L_str_15]
        jmp helio_LBB115_62
        align 16, 0x90
helio_LBB115_69:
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
        lea rdi, [game]
        lea rsi, [rdi + 8*rax]
        add rsi, 1352
        mov edx, dword[game+2892]
        imul edx, r14d
        add edx, 60
        mov ecx, 40
        mov r8d, 2
        call texture_draw
helio_LBB115_70:
        inc r14
helio_LBB115_62:
        movzx eax, byte[r14 + r15]
        cmp eax, 32
        je helio_LBB115_70
        test eax, eax
        jne helio_LBB115_69
        xor r14d, r14d
        lea r15, [helio_L_str_16]
        jmp helio_LBB115_65
        align 16, 0x90
helio_LBB115_67:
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
        lea rdi, [game]
        lea rsi, [rdi + 8*rax]
        add rsi, 1352
        mov edx, dword[game+4428]
        imul edx, r14d
        add edx, 2
        mov ecx, 170
        mov r8d, 2
        call texture_draw
helio_LBB115_68:
        inc r14
helio_LBB115_65:
        movzx eax, byte[r14 + r15]
        cmp eax, 32
        je helio_LBB115_68
        test eax, eax
        jne helio_LBB115_67
        jmp helio_LBB115_185
helio_LBB115_115:
        movsxd rsi, edx
        imul rsi, rsi, 1717986919
        mov rdi, rsi
        shr rdi, 63
        sar rsi, 34
        add esi, edi
        add esi, esi
        lea esi, [rsi + 4*rsi]
        sub edx, esi
        mov esi, edx
        xor edx, edx
helio_LBB115_116:
        lea r14d, [rcx + rax]
        add r14d, 60
        add sil, 48
        mov byte[rbp - 82], sil
        mov byte[rbp - 81], dl
        mov eax, dword[game+2892]
        mov r15d, 320
        lea rcx, [rbp - 87]
        align 16, 0x90
helio_LBB115_117:
        sub r15d, eax
        cmp byte[rcx], 0
        lea rcx, [rcx + 1]
        jne helio_LBB115_117
        shr r15d, 1
        add r15d, -10
        mov al, 53
        xor r12d, r12d
        jmp helio_LBB115_119
        align 16, 0x90
helio_LBB115_122:
        movzx eax, byte[rbp + r12 - 87]
        inc r12
helio_LBB115_119:
        cmp al, 32
        je helio_LBB115_122
        movzx ecx, al
        test ecx, ecx
        je helio_LBB115_123
        movsx eax, al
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
        lea rsi, [rbx + 8*rax]
        add rsi, 1352
        mov edx, dword[game+2892]
        imul edx, r12d
        add edx, r15d
        mov rdi, rbx
        mov ecx, r14d
        mov r8d, 2
        call texture_draw
        jmp helio_LBB115_122
helio_LBB115_123:
        test byte[game+7892], 2
        jne helio_LBB115_129
        imul r14d, dword[game+4428], -49
        add r14d, 320
        shr r14d, 1
        mov al, 85
        xor r15d, r15d
        lea r12, [helio_L_str_17]
        jmp helio_LBB115_125
        align 16, 0x90
helio_LBB115_128:
        movzx eax, byte[r15 + r12 + 1]
        inc r15
helio_LBB115_125:
        cmp al, 32
        je helio_LBB115_128
        movzx ecx, al
        test ecx, ecx
        je helio_LBB115_129
        movsx eax, al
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
        add rsi, 1352
        mov edx, dword[game+4428]
        imul edx, r15d
        add edx, r14d
        mov rdi, rbx
        mov ecx, 135
        mov r8d, 2
        call texture_draw
        jmp helio_LBB115_128
helio_LBB115_129:
        mov dword[rbp - 48], 808464432
        mov byte[rbp - 44], 0
        movsxd rcx, dword[game+7944]
        imul rax, rcx, 274877907
        mov rdx, rax
        shr rdx, 63
        sar rax, 38
        add eax, edx
        cdqe
        imul rdx, rax, 1717986919
        mov rsi, rdx
        shr rsi, 63
        shr rdx, 34
        add edx, esi
        add edx, edx
        lea edx, [rdx + 4*rdx]
        sub eax, edx
        add al, 48
        imul rdx, rcx, 1374389535
        mov rsi, rdx
        shr rsi, 63
        sar rdx, 37
        add edx, esi
        movsxd rsi, edx
        imul rdx, rsi, 1717986919
        mov rdi, rdx
        shr rdi, 63
        shr rdx, 34
        add edx, edi
        add edx, edx
        lea edx, [rdx + 4*rdx]
        sub esi, edx
        lea rdx, [rbp - 47]
        add sil, 48
        mov byte[rbp - 47], sil
        imul rsi, rcx, 1717986919
        mov rdi, rsi
        shr rdi, 63
        sar rsi, 34
        add esi, edi
        movsxd rsi, esi
        imul rdi, rsi, 1717986919
        mov r8, rdi
        shr r8, 63
        shr rdi, 34
        add edi, r8d
        add edi, edi
        lea edi, [rdi + 4*rdi]
        mov r8d, esi
        sub r8d, edi
        add r8b, 48
        mov byte[rbp - 46], r8b
        add esi, esi
        lea esi, [rsi + 4*rsi]
        sub ecx, esi
        add cl, 48
        mov byte[rbp - 45], cl
        mov ecx, dword[game+5964]
        mov r14d, 320
        align 16, 0x90
helio_LBB115_130:
        sub r14d, ecx
        cmp byte[rdx], 0
        lea rdx, [rdx + 1]
        jne helio_LBB115_130
        shr r14d, 1
        xor r15d, r15d
        jmp helio_LBB115_132
        align 16, 0x90
helio_LBB115_134:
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
        add rsi, 1352
        mov edx, dword[game+5964]
        imul edx, r15d
        add edx, r14d
        mov rdi, rbx
        mov ecx, 10
        mov r8d, 2
        call texture_draw
helio_LBB115_135:
        movzx eax, byte[rbp + r15 - 47]
        inc r15
helio_LBB115_132:
        cmp al, 32
        je helio_LBB115_135
        movzx ecx, al
        test ecx, ecx
        jne helio_LBB115_134
        mov rax, 2322248084756710728
        mov qword[rbp - 88], rax
        mov dword[rbp - 81], 2109472
        mov rax, 3472310746993216833
        mov qword[rbp - 104], rax
        mov word[rbp - 96], 32
        movzx eax, byte[game+7936]
        add al, 48
        mov byte[rbp - 80], al
        movsxd rax, dword[game+7940]
        imul rcx, rax, 1717986919
        mov rdx, rcx
        shr rdx, 63
        sar rcx, 34
        add ecx, edx
        lea edx, [rcx + 48]
        mov byte[rbp - 98], dl
        add ecx, ecx
        lea ecx, [rcx + 4*rcx]
        sub eax, ecx
        add al, 48
        mov byte[rbp - 97], al
        mov al, 72
        xor r14d, r14d
        jmp helio_LBB115_137
        align 16, 0x90
helio_LBB115_163:
        movsx eax, al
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
        add rsi, 1352
        mov edx, dword[game+4428]
        imul edx, r14d
        add edx, 8
        mov rdi, rbx
        mov ecx, 8
        mov r8d, 2
        call texture_draw
helio_LBB115_164:
        movzx eax, byte[rbp + r14 - 87]
        inc r14
helio_LBB115_137:
        cmp al, 32
        je helio_LBB115_164
        movzx ecx, al
        test ecx, ecx
        jne helio_LBB115_163
        mov al, 65
        xor r14d, r14d
        jmp helio_LBB115_140
        align 16, 0x90
helio_LBB115_165:
        movsx eax, al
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
        add rsi, 1352
        mov edx, dword[game+4428]
        imul edx, r14d
        add edx, 259
        mov rdi, rbx
        mov ecx, 8
        mov r8d, 2
        call texture_draw
helio_LBB115_166:
        movzx eax, byte[rbp + r14 - 103]
        inc r14
helio_LBB115_140:
        cmp al, 32
        je helio_LBB115_166
        movzx ecx, al
        test ecx, ecx
        jne helio_LBB115_165
        mov r8d, dword[game+7940]
        test r8d, r8d
        jle helio_LBB115_153
        xor eax, eax
        mov rcx, qword[game+16]
        jmp helio_LBB115_144
        align 16, 0x90
helio_LBB115_151:
        mov r8d, dword[game+7940]
helio_LBB115_152:
        inc eax
        cmp eax, r8d
        jge helio_LBB115_153
helio_LBB115_144:
        lea edx, [rax + rax]
        mov r10d, dword[game+8]
        cmp r10d, 28
        mov esi, 28
        cmovl esi, r10d
        add edx, 260
        js helio_LBB115_152
        lea edi, [rsi - 20]
        cmp edx, dword[game+4]
        setl r9b
        test edi, edi
        setg r11b
        and r11b, r9b
        cmp r11b, 1
        jne helio_LBB115_152
        mov r9d, 20
        cmp r10d, 21
        je helio_LBB115_149
        and edi, 2147483646
        neg edi
        mov r8d, 20
        align 16, 0x90
helio_LBB115_148:
        mov r9d, dword[game+4]
        imul r9d, r8d
        add r9d, edx
        shl r9d, 2
        movsxd r9, r9d
        mov dword[rcx + r9], -13408513
        lea r9d, [r8 + 1]
        imul r9d, dword[game+4]
        add r9d, edx
        shl r9d, 2
        movsxd r9, r9d
        mov dword[rcx + r9], -13408513
        mov r9d, r8d
        add r9d, 2
        lea r10d, [rdi + r8]
        add r10d, 2
        mov r8d, r9d
        cmp r10d, 20
        jne helio_LBB115_148
helio_LBB115_149:
        test sil, 1
        je helio_LBB115_151
        imul r9d, dword[game+4]
        add r9d, edx
        shl r9d, 2
        movsxd rdx, r9d
        mov dword[rcx + rdx], -13408513
        jmp helio_LBB115_151
helio_LBB115_153:
        mov ecx, dword[game+7936]
        cmp ecx, 5
        mov eax, -8355824
        mov edx, -13395661
        cmovl edx, eax
        cmp ecx, 3
        mov eax, -52480
        cmovge eax, edx
        test ecx, ecx
        jle helio_LBB115_185
        xor ecx, ecx
        mov rdx, qword[game+16]
        jmp helio_LBB115_155
        align 16, 0x90
helio_LBB115_184:
        inc ecx
        cmp ecx, dword[game+7936]
        jge helio_LBB115_185
helio_LBB115_155:
        mov r9d, dword[game+8]
        cmp r9d, 28
        mov r10d, 28
        cmovl r10d, r9d
        lea esi, [4*rcx]
        lea edi, [r10 - 20]
        mov r8d, esi
        add r8d, 8
        js helio_LBB115_167
        cmp r8d, dword[game+4]
        setl r11b
        test edi, edi
        setg bl
        and bl, r11b
        cmp bl, 1
        jne helio_LBB115_167
        mov r11d, 20
        cmp r9d, 21
        je helio_LBB115_160
        and edi, 2147483646
        neg edi
        mov r9d, 20
        align 16, 0x90
helio_LBB115_159:
        mov r11d, dword[game+4]
        imul r11d, r9d
        add r11d, r8d
        shl r11d, 2
        movsxd r11, r11d
        mov dword[rdx + r11], eax
        lea r11d, [r9 + 1]
        imul r11d, dword[game+4]
        add r11d, r8d
        shl r11d, 2
        movsxd r11, r11d
        mov dword[rdx + r11], eax
        mov r11d, r9d
        add r11d, 2
        lea ebx, [rdi + r9]
        add ebx, 2
        mov r9d, r11d
        cmp ebx, 20
        jne helio_LBB115_159
helio_LBB115_160:
        test r10b, 1
        je helio_LBB115_162
        imul r11d, dword[game+4]
        add r11d, r8d
        shl r11d, 2
        movsxd rdi, r11d
        mov dword[rdx + rdi], eax
helio_LBB115_162:
        lea r8d, [rsi + 9]
        mov r9d, dword[game+8]
        cmp r9d, 28
        mov edi, 28
        cmovl edi, r9d
        add edi, -20
        jmp helio_LBB115_168
        align 16, 0x90
helio_LBB115_167:
        mov r8d, esi
        add r8d, 9
        js helio_LBB115_176
helio_LBB115_168:
        cmp r8d, dword[game+4]
        jge helio_LBB115_176
        test edi, edi
        jle helio_LBB115_176
        mov r11d, 20
        cmp edi, 1
        je helio_LBB115_173
        mov r9d, edi
        and r9d, 2147483646
        neg r9d
        mov r10d, 20
        align 16, 0x90
helio_LBB115_172:
        mov r11d, dword[game+4]
        imul r11d, r10d
        add r11d, r8d
        shl r11d, 2
        movsxd r11, r11d
        mov dword[rdx + r11], eax
        lea r11d, [r10 + 1]
        imul r11d, dword[game+4]
        add r11d, r8d
        shl r11d, 2
        movsxd r11, r11d
        mov dword[rdx + r11], eax
        mov r11d, r10d
        add r11d, 2
        lea ebx, [r9 + r10]
        add ebx, 2
        mov r10d, r11d
        cmp ebx, 20
        jne helio_LBB115_172
helio_LBB115_173:
        test dil, 1
        je helio_LBB115_175
        imul r11d, dword[game+4]
        add r11d, r8d
        shl r11d, 2
        movsxd rdi, r11d
        mov dword[rdx + rdi], eax
helio_LBB115_175:
        mov r9d, dword[game+8]
helio_LBB115_176:
        cmp r9d, 28
        mov edi, 28
        cmovl edi, r9d
        add esi, 10
        js helio_LBB115_184
        cmp esi, dword[game+4]
        jge helio_LBB115_184
        lea r8d, [rdi - 20]
        test r8d, r8d
        jle helio_LBB115_184
        mov r10d, 20
        cmp r9d, 21
        je helio_LBB115_182
        and r8d, 2147483646
        neg r8d
        mov r9d, 20
        align 16, 0x90
helio_LBB115_181:
        mov r10d, dword[game+4]
        imul r10d, r9d
        add r10d, esi
        shl r10d, 2
        movsxd r10, r10d
        mov dword[rdx + r10], eax
        lea r10d, [r9 + 1]
        imul r10d, dword[game+4]
        add r10d, esi
        shl r10d, 2
        movsxd r10, r10d
        mov dword[rdx + r10], eax
        mov r10d, r9d
        add r10d, 2
        lea r11d, [r8 + r9]
        add r11d, 2
        mov r9d, r10d
        cmp r11d, 20
        jne helio_LBB115_181
helio_LBB115_182:
        test dil, 1
        je helio_LBB115_184
        imul r10d, dword[game+4]
        add r10d, esi
        shl r10d, 2
        movsxd rsi, r10d
        mov dword[rdx + rsi], eax
        jmp helio_LBB115_184
helio_LBB115_185:
        lea rbx, [game]
        mov edx, dword[game+7912]
        lea r14, [game+80]
        lea rsi, [game+56]
        mov rdi, r14
        xor ecx, ecx
        mov r8d, 65537
        call texture_draw
        mov rdi, rbx
        mov rsi, r14
        xor edx, edx
        mov ecx, 130
        mov r8d, 2
        call texture_draw
        mov r8d, dword[game+7908]
        mov r9, qword[game+16]
        mov rax, qword[game+24]
        mov qword[rsp], rax
        xor edi, edi
        xor esi, esi
        mov edx, 320
        mov ecx, 180
        call rskos_draw_area
        add rsp, 72
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
        align 16, 0x90
texture_clear:
        mov eax, dword[rdi + 8]
        imul eax, dword[rdi + 4]
        test eax, eax
        jle helio_LBB116_4
        push rbp
        mov rbp, rsp
        mov rax, qword[rdi + 16]
        xor ecx, ecx
        xor edx, edx
        align 16, 0x90
helio_LBB116_2:
        movsxd rcx, ecx
        mov dword[rax + rcx], esi
        mov r8d, dword[rdi + 8]
        imul r8d, dword[rdi + 4]
        inc rdx
        movsxd r8, r8d
        add ecx, 4
        cmp rdx, r8
        jl helio_LBB116_2
        pop rbp
helio_LBB116_4:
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
texture_draw_vline:
        lea r10d, [rcx + rdx]
        mov r9d, dword[rdi + 8]
        mov eax, r9d
        sub eax, edx
        cmp r10d, r9d
        cmovl eax, ecx
        test esi, esi
        js helio_LBB118_8
        cmp esi, dword[rdi + 4]
        setl cl
        test eax, eax
        setg r11b
        and r11b, cl
        cmp r11b, 1
        jne helio_LBB118_8
        push rbp
        mov rbp, rsp
        push rbx
        cmp r9d, r10d
        cmovl r10d, r9d
        mov rcx, qword[rdi + 16]
        lea r11d, [rdx + 1]
        xor r9d, r9d
        cmp r10d, r11d
        je helio_LBB118_5
        mov r10d, eax
        and r10d, 2147483646
        xor r9d, r9d
        mov r11d, edx
        align 16, 0x90
helio_LBB118_4:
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
        jne helio_LBB118_4
helio_LBB118_5:
        test al, 1
        je helio_LBB118_7
        add r9d, edx
        imul r9d, dword[rdi + 4]
        add r9d, esi
        shl r9d, 2
        movsxd rax, r9d
        mov dword[rcx + rax], r8d
helio_LBB118_7:
        pop rbx
        pop rbp
helio_LBB118_8:
        ret
        align 16, 0x90
rskos_draw_area:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 88
        mov r11, r9
        mov r10d, r8d
        imul r10d, edx
        cmp r8d, 1
        jne helio_LBB119_2
        imul r8d, ecx
        mov r12d, r8d
        jmp helio_LBB119_22
helio_LBB119_2:
        mov r13, qword[rbp + 16]
        mov eax, dword[r13 - 8]
        mov r12d, r8d
        imul r12d, ecx
        mov r9d, r12d
        imul r9d, r10d
        movsxd r9, r9d
        shl r9, 2
        cmp r9, rax
        jbe helio_LBB119_3
        mov r15d, edi
        xor edi, edi
        mov ebx, esi
        xor esi, esi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        xor r9d, r9d
        mov r14, r10
        call helio_call
        mov edi, r15d
        mov r10, r14
        mov esi, ebx
        jmp helio_LBB119_21
helio_LBB119_3:
        test ecx, ecx
        jle helio_LBB119_21
        mov qword[rbp - 80], r13
        mov dword[rbp - 44], r12d
        mov dword[rbp - 48], edi
        mov dword[rbp - 52], esi
        mov eax, r10d
        imul eax, r8d
        mov dword[rbp - 56], eax
        lea eax, [4*r10]
        mov ecx, ecx
        mov qword[rbp - 104], rcx
        mov ecx, r8d
        mov r12d, ecx
        and r12d, 3
        mov r13d, ecx
        and r13d, 2147483644
        dec rcx
        mov qword[rbp - 96], rcx
        xor esi, esi
        mov dword[rbp - 64], r8d
        mov dword[rbp - 60], edx
        mov dword[rbp - 68], eax
        mov qword[rbp - 88], r12
        jmp helio_LBB119_5
        align 16, 0x90
helio_LBB119_15:
        mov rsi, qword[rbp - 112]
        inc rsi
        cmp rsi, qword[rbp - 104]
        mov r11, qword[rbp - 120]
        mov r8d, dword[rbp - 64]
        mov edx, dword[rbp - 60]
        mov r12, qword[rbp - 88]
        je helio_LBB119_16
helio_LBB119_5:
        mov eax, dword[rbp - 56]
        imul eax, esi
        cdqe
        mov rcx, qword[rbp - 80]
        lea r14, [rcx + 4*rax]
        test edx, edx
        mov qword[rbp - 112], rsi
        jle helio_LBB119_14
        mov eax, 3
        xor ecx, ecx
        xor r15d, r15d
        jmp helio_LBB119_7
        align 16, 0x90
helio_LBB119_13:
        add r11, 4
        inc r15d
        add eax, r8d
        add ecx, r8d
        cmp r15d, edx
        je helio_LBB119_14
helio_LBB119_7:
        test r8d, r8d
        jle helio_LBB119_13
        mov esi, dword[r11]
        cmp r8d, 4
        jae helio_LBB119_17
        xor edi, edi
        jmp helio_LBB119_10
        align 16, 0x90
helio_LBB119_17:
        mov ebx, eax
        xor edi, edi
        align 16, 0x90
helio_LBB119_18:
        lea r9d, [rbx - 3]
        movsxd r9, r9d
        mov dword[r14 + 4*r9], esi
        lea r9d, [rbx - 2]
        movsxd r9, r9d
        mov dword[r14 + 4*r9], esi
        lea r9d, [rbx - 1]
        movsxd r9, r9d
        mov dword[r14 + 4*r9], esi
        movsxd rbx, ebx
        mov dword[r14 + 4*rbx], esi
        add rdi, 4
        add ebx, 4
        cmp r13, rdi
        jne helio_LBB119_18
helio_LBB119_10:
        test r12, r12
        je helio_LBB119_13
        add edi, ecx
        mov r9, r12
        align 16, 0x90
helio_LBB119_12:
        movsxd rdi, edi
        mov dword[r14 + 4*rdi], esi
        inc edi
        dec r9
        jne helio_LBB119_12
        jmp helio_LBB119_13
        align 16, 0x90
helio_LBB119_14:
        mov qword[rbp - 120], r11
        mov rbx, qword[rbp - 96]
        mov r12d, r10d
        cmp r8d, 2
        jl helio_LBB119_15
        align 16, 0x90
helio_LBB119_19:
        movsxd r12, r12d
        lea rdi, [r14 + 4*r12]
        mov rsi, r14
        mov edx, dword[rbp - 68]
        mov r15, r10
        call memcpy
        mov r10, r15
        add r12d, r10d
        dec rbx
        jne helio_LBB119_19
        jmp helio_LBB119_15
helio_LBB119_21:
        mov r11, r13
        jmp helio_LBB119_22
helio_LBB119_16:
        mov r11, qword[rbp - 80]
        mov esi, dword[rbp - 52]
        mov edi, dword[rbp - 48]
        mov r12d, dword[rbp - 44]
helio_LBB119_22:
        add edi, 192
        movsxd rdx, edi
        add esi, 224
        movsxd rcx, esi
        movsxd r8, r10d
        movsxd r9, r12d
        mov edi, 1
        mov rsi, r11
        add rsp, 88
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp helio_call
        align 16, 0x90
next_stage_now:
        push rbp
        mov rbp, rsp
        mov dword[game+7952], 0
        inc dword[game+7948]
        pop rbp
        ret
        align 16, 0x90
next_stage_after:
        push rbp
        mov rbp, rsp
        cmp dword[game+7952], edi
        jle helio_LBB121_2
        mov dword[game+7952], 0
        inc dword[game+7948]
helio_LBB121_2:
        pop rbp
        ret
        align 16, 0x90
next_stage_after_sec:
        push rbp
        mov rbp, rsp
        lea eax, [rdi + 4*rdi]
        lea eax, [rax + 4*rax]
        cmp dword[game+7952], eax
        jle helio_LBB122_2
        mov dword[game+7952], 0
        inc dword[game+7948]
helio_LBB122_2:
        pop rbp
        ret
        align 4
helio_LCPI123_0:
        dd 0xc1000000
        align 16, 0x90
check_collision:
        push rbp
        mov rbp, rsp
        mov rax, qword[game+7960]
        movsxd rcx, edi
        shl rcx, 5
        cmp dword[rax + rcx], 1
        jne helio_LBB123_3
        lea rdx, [rax + rcx]
        movss xmm0, dword[rdx + 20]
        movsxd rdx, esi
        shl rdx, 5
        subss xmm0, dword[rax + rdx + 20]
        cvttss2si esi, xmm0
        mov edi, esi
        neg edi
        cmovs edi, esi
        mov esi, dword[rax + rdx + 12]
        lea r8d, [rsi + 4]
        cmp edi, r8d
        jge helio_LBB123_3
        add rdx, rax
        movss xmm0, dword[rax + rcx + 16]
        addss xmm0, dword[helio_LCPI123_0]
        subss xmm0, dword[rdx + 16]
        cvttss2si eax, xmm0
        mov ecx, eax
        neg ecx
        cmovs ecx, eax
        add esi, 8
        mov eax, 1
        cmp ecx, esi
        jl helio_LBB123_4
helio_LBB123_3:
        xor eax, eax
helio_LBB123_4:
        pop rbp
        ret
        align 16, 0x90
check_collision_with_player:
        push rbp
        mov rbp, rsp
        mov rax, qword[game+7960]
        movsxd rdx, edi
        shl rdx, 5
        mov ecx, dword[rax + rdx + 12]
        movss xmm0, dword[rax + rdx + 20]
        cvtsi2ss xmm1, dword[game+7920]
        subss xmm0, xmm1
        cvttss2si esi, xmm0
        mov edi, esi
        neg edi
        cmovs edi, esi
        lea esi, [rcx + 3]
        cmp edi, esi
        jge helio_LBB124_2
        xorps xmm0, xmm0
        cvtsi2ss xmm0, dword[game+7916]
        movss xmm1, dword[rax + rdx + 16]
        subss xmm1, xmm0
        cvttss2si eax, xmm1
        mov edx, eax
        neg edx
        cmovs edx, eax
        add ecx, 7
        mov eax, 1
        cmp edx, ecx
        jl helio_LBB124_3
helio_LBB124_2:
        xor eax, eax
helio_LBB124_3:
        pop rbp
        ret
        align 16, 0x90
player_hit:
        mov ecx, dword[game+7936]
        dec ecx
        mov dword[game+7936], ecx
        mov dword[game+7520], -12578816
        mov eax, dword[game+7824]
        lea rdx, [rax + 2*rax]
        lea rax, [voices]
        mov qword[rax + 8*rdx + 12], 0
        test ecx, ecx
        jle helio_LBB125_1
        ret
helio_LBB125_1:
        push rbp
        mov rbp, rsp
        mov dword[game+7888], 0
        mov ecx, dword[game+7872]
        lea rcx, [rcx + 2*rcx]
        mov rdx, 4294967296
        mov qword[rax + 8*rcx + 12], rdx
        mov rax, -4294967293
        mov qword[game+7900], rax
        mov rax, qword[menu_titles+24]
        mov rdx, qword[rax]
        test rdx, rdx
        je helio_LBB125_6
        xor ecx, ecx
        align 16, 0x90
helio_LBB125_3:
        cmp byte[rdx], 32
        jne helio_LBB125_4
        inc ecx
        movsxd rdx, ecx
        mov rdx, qword[rax + 8*rdx]
        test rdx, rdx
        jne helio_LBB125_3
        jmp helio_LBB125_6
helio_LBB125_4:
        mov dword[game+7904], ecx
helio_LBB125_6:
        movsxd rax, dword[game+7944]
        imul rcx, rax, 274877907
        mov rdx, rcx
        shr rdx, 63
        sar rcx, 38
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
        mov byte[level_passed_score_str+1], cl
        imul rcx, rax, 1374389535
        mov rdx, rcx
        shr rdx, 63
        sar rcx, 37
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
        mov byte[level_passed_score_str+2], cl
        imul rcx, rax, 1717986919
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
        mov esi, ecx
        sub esi, edx
        add sil, 48
        mov byte[level_passed_score_str+3], sil
        add ecx, ecx
        lea ecx, [rcx + 4*rcx]
        sub eax, ecx
        add al, 48
        mov byte[level_passed_score_str+4], al
        pop rbp
        ret
        align 16
helio_LCPI126_0:
        dd 1
        dd 0
        dd 0
        dd 0
helio_LCPI126_9:
        dd 6
        dd 0
        dd 0
        dd 3
        align 4
helio_LCPI126_1:
        dd 0x43700000
helio_LCPI126_6:
        dd 0xc0000000
helio_LCPI126_7:
        dd 0x43800000
helio_LCPI126_8:
        dd 0xc0a00000
helio_LCPI126_10:
        dd 0xc0c00000
helio_LCPI126_13:
        dd 0xc1000000
helio_LCPI126_14:
        dd 0x40800000
helio_LCPI126_15:
        dd 0x41300000
helio_LCPI126_16:
        dd 0x43a00000
helio_LCPI126_17:
        dd 1
        align 8
helio_LCPI126_2:
        dq 0x3f9eb851eb851eb8
helio_LCPI126_3:
        dq 0x3fd3333333333333
helio_LCPI126_4:
        dq 0x3fe0000000000000
helio_LCPI126_5:
        dq 0x4066800000000000
helio_LCPI126_11:
        dq 0x3fc999999999999a
helio_LCPI126_12:
        dq 0x401c000000000000
        align 16, 0x90
GameProcess:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        cmp dword[game+7888], 1
        jne helio_LBB126_140
        mov ecx, dword[game+7956]
        lea eax, [rcx + rcx]
        cmp ecx, 2
        mov esi, 2
        cmovl esi, ecx
        cmp dword[game+7928], 0
        je helio_LBB126_2
        mov edx, dword[game+7940]
        test edx, edx
        jg helio_LBB126_8
        jmp helio_LBB126_4
helio_LBB126_2:
        movzx edi, byte[game+7896]
        shr dil, 4
        mov edx, dword[game+7940]
        test edx, edx
        setg r8b
        test dil, r8b
        je helio_LBB126_3
helio_LBB126_8:
        mov esi, dword[game+7924]
        inc esi
        mov dword[game+7924], esi
        cmp esi, 4
        jl helio_LBB126_12
        mov dword[game+7932], 0
        dec edx
        mov dword[game+7940], edx
        mov edx, dword[game+7536]
        lea rdx, [rdx + 2*rdx]
        lea rsi, [voices]
        mov qword[rsi + 8*rdx + 12], 0
        movsxd rdx, dword[game+7968]
        cmp rdx, 1023
        jg helio_LBB126_11
        cvtsi2ss xmm0, dword[game+7920]
        mov eax, dword[game+7916]
        add eax, 5
        cvtsi2ss xmm1, eax
        mov rax, qword[game+7960]
        lea ecx, [rdx + 1]
        mov dword[game+7968], ecx
        shl rdx, 5
        movss xmm2, dword[helio_LCPI126_17]
        movups dqword[rax + rdx], xmm2
        movss dword[rax + rdx + 16], xmm1
        movss dword[rax + rdx + 20], xmm0
        mov qword[rax + rdx + 24], 0
        mov ecx, dword[game+7956]
        lea eax, [rcx + rcx]
helio_LBB126_11:
        mov qword[game+7924], 1
        jmp helio_LBB126_12
helio_LBB126_3:
        cmp edx, 23
        jg helio_LBB126_12
helio_LBB126_4:
        lea edi, [2*rcx + 6]
        mov r8d, dword[game+7932]
        inc r8d
        mov dword[game+7932], r8d
        cmp r8d, edi
        jle helio_LBB126_12
        add esi, 3
        mov edi, dword[game+7924]
        inc edi
        mov dword[game+7924], edi
        sub edi, esi
        jle helio_LBB126_12
        inc edx
        mov dword[game+7940], edx
        mov dword[game+7924], edi
helio_LBB126_12:
        mov edx, dword[game+7896]
        mov esi, edx
        and esi, 1
        bt edx, 3
        sbb esi, 0
        mov edi, dword[game+7916]
        shl esi, 2
        sub edi, esi
        mov esi, edx
        shl esi, 29
        sar esi, 31
        bt edx, 1
        adc esi, 0
        shl esi, 2
        add esi, dword[game+7920]
        cmp edi, 16
        mov edx, 15
        cmovl edi, edx
        cmp edi, 275
        mov r8d, 275
        cmovl r8d, edi
        mov dword[game+7916], r8d
        cmp esi, 16
        cmovl esi, edx
        cmp esi, 135
        mov edx, 135
        cmovl edx, esi
        mov dword[game+7920], edx
        inc dword[game+7912]
        mov edx, 9
        sub edx, eax
        cmp ecx, 4
        mov ebx, 4
        cmovl ebx, edx
        mov edx, 16
        sub edx, eax
        cmp ecx, 6
        mov r14d, 6
        cmovl r14d, edx
        mov esi, dword[game+7952]
        inc esi
        mov dword[game+7952], esi
        mov eax, dword[game+7948]
        cmp eax, 1
        je helio_LBB126_16
        test eax, eax
        jne helio_LBB126_24
        cmp esi, 76
        jl helio_LBB126_65
        mov qword[game+7948], 1
        jmp helio_LBB126_65
helio_LBB126_16:
        mov eax, dword[next_rock_timer]
        dec eax
        mov dword[next_rock_timer], eax
        test eax, eax
        jg helio_LBB126_21
        mov eax, dword[seed]
        mov edx, eax
        add edx, 1000
        movsxd rdx, edx
        imul rdx, rdx, 1239126313
        mov rdi, rdx
        shr rdi, 63
        sar rdx, 46
        add edx, edi
        imul edx, edx, 56789
        neg edx
        lea r8d, [rax + rdx]
        add r8d, 1000
        mov eax, dword[ticks]
        add eax, eax
        lea edi, [rax + 4*rax]
        imul eax, r8d, 285
        add eax, edi
        mov edx, eax
        shl edx, 13
        xor edx, eax
        mov eax, edx
        imul eax, edx
        imul eax, eax, 15731
        add eax, 2789
        imul eax, edx
        add eax, 56589
        movzx eax, ax
        xor edx, edx
        idiv r14d
        add edx, ebx
        mov dword[next_rock_timer], edx
        mov eax, 2
        cmp ecx, 5
        jl helio_LBB126_19
        add r8d, 1000
        movsxd r8, r8d
        imul rax, r8, 1239126313
        mov rdx, rax
        shr rdx, 63
        sar rax, 46
        add eax, edx
        imul eax, eax, 56789
        sub r8d, eax
        imul eax, r8d, 285
        add eax, edi
        mov edx, eax
        imul edx, eax
        imul edx, edx, 371
        add edx, 741
        imul edx, eax
        add edx, 269
        and edx, 1023
        shl ecx, 4
        xor eax, eax
        cmp ecx, edx
        setg al
        lea eax, [4*rax + 2]
helio_LBB126_19:
        add r8d, 1000
        movsxd rcx, r8d
        imul rdx, rcx, 1239126313
        mov r8, rdx
        shr r8, 63
        sar rdx, 46
        add edx, r8d
        imul edx, edx, 56789
        sub ecx, edx
        mov r8d, dword[game+204]
        lea edx, [rcx + 1000]
        movsxd rdx, edx
        imul rdx, rdx, 1239126313
        mov r9, rdx
        shr r9, 63
        sar rdx, 46
        add edx, r9d
        imul edx, edx, 56789
        neg edx
        lea r9d, [rcx + rdx]
        add r9d, 1000
        mov dword[seed], r9d
        movsxd rdx, dword[game+7968]
        cmp rdx, 1023
        jg helio_LBB126_21
        imul esi, r9d, 285
        add esi, edi
        mov r9d, esi
        shl r9d, 13
        xor r9d, esi
        mov esi, r9d
        imul esi, r9d
        imul esi, esi, 15731
        add esi, 2789
        imul esi, r9d
        add esi, -8947
        movzx r9d, si
        imul r9d, r9d, 11651
        shr r9d, 20
        imul r9d, r9d, 90
        sub esi, r9d
        add esi, 30
        movsx esi, si
        cvtsi2ss xmm0, esi
        mov esi, r8d
        shr esi, 31
        add esi, r8d
        sar esi, 1
        imul ecx, ecx, 285
        add ecx, edi
        mov edi, ecx
        imul edi, edi
        lea edi, [rdi + 2*rdi]
        add edi, 5
        imul edi, ecx
        add edi, 5
        and edi, 7
        mov rcx, qword[game+7960]
        lea r8d, [rdx + 1]
        mov dword[game+7968], r8d
        shl rdx, 5
        mov dword[rcx + rdx], 3
        mov dword[rcx + rdx + 4], eax
        mov dword[rcx + rdx + 8], edi
        mov dword[rcx + rdx + 12], esi
        mov dword[rcx + rdx + 16], 1136197632
        movss dword[rcx + rdx + 20], xmm0
        mov qword[rcx + rdx + 24], 0
        mov esi, dword[game+7952]
helio_LBB126_21:
        cmp esi, 301
        jl helio_LBB126_23
        mov dword[game+7952], 0
        mov eax, dword[game+7948]
        inc eax
        mov dword[game+7948], eax
        xor esi, esi
helio_LBB126_24:
        cmp eax, 5
        jle helio_LBB126_25
helio_LBB126_41:
        cmp eax, 7
        jle helio_LBB126_42
        cmp eax, 8
        je helio_LBB126_61
        cmp eax, 9
        je helio_LBB126_63
        cmp eax, 10
        jne helio_LBB126_65
        inc dword[game+7956]
        mov qword[game+7948], 0
        jmp helio_LBB126_65
helio_LBB126_23:
        mov eax, dword[game+7948]
        cmp eax, 5
        jg helio_LBB126_41
helio_LBB126_25:
        cmp eax, 3
        jg helio_LBB126_35
        cmp eax, 2
        je helio_LBB126_51
        cmp eax, 3
        jne helio_LBB126_65
        mov eax, dword[next_rock_timer]
        dec eax
        mov dword[next_rock_timer], eax
        test eax, eax
        jg helio_LBB126_33
        call rs_rand
        movzx eax, ax
        xor edx, edx
        idiv r14d
        lea eax, [rbx + rdx]
        inc eax
        mov dword[next_rock_timer], eax
        mov r14d, 2
        cmp dword[game+7956], 3
        jl helio_LBB126_31
        call rs_rand
        and eax, 1023
        mov ecx, dword[game+7956]
        shl ecx, 4
        xor edx, edx
        cmp ecx, eax
        setg dl
        lea r14d, [4*rdx + 2]
helio_LBB126_31:
        call rs_rand
        mov ebx, eax
        mov r15d, dword[game+396]
        call rs_rand
        movsxd rcx, dword[game+7968]
        cmp rcx, 1023
        jg helio_LBB126_33
        movzx edx, ax
        imul edx, edx, 11651
        shr edx, 20
        imul edx, edx, 90
        sub eax, edx
        add eax, 30
        cwde
        cvtsi2ss xmm0, eax
        mov eax, r15d
        shr eax, 31
        add eax, r15d
        sar eax, 1
        and ebx, 7
        mov rdx, qword[game+7960]
        lea esi, [rcx + 1]
        mov dword[game+7968], esi
        shl rcx, 5
        mov dword[rdx + rcx], 4
        mov dword[rdx + rcx + 4], r14d
        mov dword[rdx + rcx + 8], ebx
        mov dword[rdx + rcx + 12], eax
        mov dword[rdx + rcx + 16], 1136197632
        movss dword[rdx + rcx + 20], xmm0
        mov qword[rdx + rcx + 24], 0
helio_LBB126_33:
        cmp dword[game+7952], 401
        jge helio_LBB126_34
        jmp helio_LBB126_65
helio_LBB126_35:
        cmp eax, 4
        je helio_LBB126_53
        cmp eax, 5
        jne helio_LBB126_65
        mov eax, dword[next_rock_timer]
        dec eax
        mov dword[next_rock_timer], eax
        test eax, eax
        jg helio_LBB126_40
        mov dword[next_rock_timer], 5
        call rs_rand
        movsxd rcx, dword[game+7968]
        cmp rcx, 1023
        jg helio_LBB126_40
        mov edx, dword[game+396]
        mov esi, edx
        shr esi, 31
        add esi, edx
        sar esi, 1
        and eax, 7
        mov rdx, qword[game+7960]
        lea edi, [rcx + 1]
        mov dword[game+7968], edi
        shl rcx, 5
        mov rdi, 25769803780
        mov qword[rdx + rcx], rdi
        mov dword[rdx + rcx + 8], eax
        mov dword[rdx + rcx + 12], esi
        mov rax, 4733283209502588928
        mov qword[rdx + rcx + 16], rax
        mov qword[rdx + rcx + 24], 0
helio_LBB126_40:
        cmp dword[game+7952], 151
        jge helio_LBB126_34
        jmp helio_LBB126_65
helio_LBB126_42:
        cmp eax, 6
        je helio_LBB126_55
        cmp eax, 7
        jne helio_LBB126_65
        cmp esi, 76
        jl helio_LBB126_65
        mov qword[game+7948], 8
        and byte[game+7892], -2
        movsxd rcx, dword[game+7968]
        cmp rcx, 1023
        jg helio_LBB126_66
        mov eax, dword[game+204]
        mov edx, eax
        shr edx, 31
        add edx, eax
        sar edx, 1
        mov rax, qword[game+7960]
        lea esi, [rcx + 1]
        mov dword[game+7968], esi
        shl rcx, 5
        mov rsi, 42949672965
        mov qword[rax + rcx], rsi
        mov dword[rax + rcx + 8], 60
        mov dword[rax + rcx + 12], edx
        mov rdx, 4806466703447687168
        mov qword[rax + rcx + 16], rdx
        mov qword[rax + rcx + 24], 0
        jmp helio_LBB126_65
helio_LBB126_51:
        or byte[game+7892], 2
        cmp esi, 101
        jl helio_LBB126_65
        mov qword[game+7948], 3
        jmp helio_LBB126_65
helio_LBB126_53:
        cmp esi, 101
        jl helio_LBB126_65
        mov qword[game+7948], 5
        jmp helio_LBB126_65
helio_LBB126_61:
        test byte[game+7892], 1
        je helio_LBB126_65
        mov qword[game+7948], 9
        jmp helio_LBB126_65
helio_LBB126_55:
        mov eax, dword[next_rock_timer]
        dec eax
        mov dword[next_rock_timer], eax
        test eax, eax
        jg helio_LBB126_60
        call rs_rand
        movzx eax, ax
        add r14d, -3
        xor edx, edx
        idiv r14d
        add edx, ebx
        mov dword[next_rock_timer], edx
        mov eax, 2
        cmp dword[game+7956], 4
        jl helio_LBB126_58
        call rs_rand
        and eax, 1023
        mov ecx, dword[game+7956]
        shl ecx, 4
        xor edx, edx
        cmp ecx, eax
        setg dl
        lea eax, [4*rdx + 2]
helio_LBB126_58:
        mov dword[rbp - 44], eax
        call rs_rand
        mov r14d, eax
        call rs_rand
        mov ebx, eax
        call rs_rand
        mov r15d, eax
        mov r12d, dword[game+204]
        mov r13d, dword[game+396]
        call rs_rand
        movsxd rcx, dword[game+7968]
        cmp rcx, 1023
        jg helio_LBB126_60
        movzx edx, ax
        imul edx, edx, 11651
        shr edx, 20
        imul edx, edx, 90
        sub eax, edx
        add eax, 30
        cwde
        cvtsi2ss xmm0, eax
        not r15d
        test r15d, 768
        cmove r13d, r12d
        mov eax, r13d
        shr eax, 31
        add eax, r13d
        sar eax, 1
        and ebx, 7
        not r14d
        and r14d, 768
        cmp r14w, 1
        mov edx, 4
        sbb edx, 0
        mov rsi, qword[game+7960]
        lea edi, [rcx + 1]
        mov dword[game+7968], edi
        shl rcx, 5
        mov dword[rsi + rcx], edx
        mov edx, dword[rbp - 44]
        mov dword[rsi + rcx + 4], edx
        mov dword[rsi + rcx + 8], ebx
        mov dword[rsi + rcx + 12], eax
        mov dword[rsi + rcx + 16], 1137836032
        movss dword[rsi + rcx + 20], xmm0
        mov qword[rsi + rcx + 24], 0
helio_LBB126_60:
        cmp dword[game+7952], 251
        jl helio_LBB126_65
helio_LBB126_34:
        mov dword[game+7952], 0
        inc dword[game+7948]
        jmp helio_LBB126_65
helio_LBB126_63:
        cmp esi, 51
        jl helio_LBB126_65
        mov qword[game+7948], 10
helio_LBB126_65:
        mov ecx, dword[game+7968]
        test ecx, ecx
        jle helio_LBB126_140
helio_LBB126_66:
        xor r14d, r14d
        movss xmm3, dword[helio_LCPI126_10]
        lea rbx, [voices]
        mov r13d, 3
        jmp helio_LBB126_67
        align 16, 0x90
helio_LBB126_74:
        mov edx, dword[game+7968]
        dec edx
helio_LBB126_75:
        mov dword[game+7968], edx
        dec r14d
helio_LBB126_131:
        inc r14d
        mov ecx, dword[game+7968]
        cmp r14d, ecx
        jge helio_LBB126_76
helio_LBB126_67:
        mov rax, qword[game+7960]
        movsxd r12, r14d
        shl r12, 5
        lea r15, [rax + r12]
        mov edx, dword[rax + r12]
        cmp edx, 4
        jg helio_LBB126_82
        lea esi, [rdx - 3]
        cmp esi, 2
        jb helio_LBB126_108
        cmp edx, 1
        je helio_LBB126_86
        cmp edx, 2
        jne helio_LBB126_131
        mov edx, dword[r15 + 24]
        inc edx
        mov dword[r15 + 24], edx
        cmp edx, 8
        jl helio_LBB126_131
        jmp helio_LBB126_72
        align 16, 0x90
helio_LBB126_82:
        cmp edx, 5
        je helio_LBB126_122
        cmp edx, 6
        je helio_LBB126_98
        cmp edx, 7
        jne helio_LBB126_131
        mov edx, dword[r15 + 24]
        inc edx
        mov dword[r15 + 24], edx
        cmp edx, 24
        jl helio_LBB126_131
        jmp helio_LBB126_72
        align 16, 0x90
helio_LBB126_108:
        movss xmm0, dword[r15 + 16]
        addss xmm0, xmm3
        movss dword[r15 + 16], xmm0
        mov edx, dword[r15 + 12]
        lea esi, [rdx + rdx]
        neg esi
        xorps xmm1, xmm1
        cvtsi2ss xmm1, esi
        ucomiss xmm1, xmm0
        ja helio_LBB126_72
        test byte[r15 + 4], 4
        je helio_LBB126_111
        movss xmm0, dword[r15 + 28]
        cvtss2sd xmm0, xmm0
        addsd xmm0, qword[helio_LCPI126_11]
        cvtsd2ss xmm0, xmm0
        movss dword[r15 + 28], xmm0
        cvtss2sd xmm0, xmm0
        call sin
        movss xmm3, dword[helio_LCPI126_10]
        movss xmm1, dword[r15 + 20]
        cvtss2sd xmm1, xmm1
        mulsd xmm0, qword[helio_LCPI126_12]
        addsd xmm1, xmm0
        xorps xmm0, xmm0
        cvtsd2ss xmm0, xmm1
        movss dword[r15 + 20], xmm0
        mov rax, qword[game+7960]
        mov edx, dword[rax + r12 + 12]
helio_LBB126_111:
        movss xmm0, dword[rax + r12 + 20]
        xorps xmm1, xmm1
        cvtsi2ss xmm1, dword[game+7920]
        subss xmm0, xmm1
        cvttss2si ecx, xmm0
        mov esi, ecx
        neg esi
        cmovs esi, ecx
        lea ecx, [rdx + 3]
        cmp esi, ecx
        jge helio_LBB126_131
        movss xmm0, dword[rax + r12 + 16]
        xorps xmm1, xmm1
        cvtsi2ss xmm1, dword[game+7916]
        subss xmm0, xmm1
        cvttss2si ecx, xmm0
        mov esi, ecx
        neg esi
        cmovs esi, ecx
        add edx, 7
        cmp esi, edx
        jge helio_LBB126_131
        mov ecx, dword[game+7936]
        dec ecx
        mov dword[game+7936], ecx
        mov dword[game+7520], -12578816
        mov edx, dword[game+7824]
        lea rdx, [rdx + 2*rdx]
        mov qword[rbx + 8*rdx + 12], 0
        test ecx, ecx
        jg helio_LBB126_120
        mov dword[game+7888], 0
        mov ecx, dword[game+7872]
        lea rcx, [rcx + 2*rcx]
        mov rdx, 4294967296
        mov qword[rbx + 8*rcx + 12], rdx
        mov rcx, -4294967293
        mov qword[game+7900], rcx
        mov rcx, qword[menu_titles+24]
        mov rsi, qword[rcx]
        test rsi, rsi
        je helio_LBB126_119
        xor edx, edx
        align 16, 0x90
helio_LBB126_116:
        cmp byte[rsi], 32
        jne helio_LBB126_117
        inc edx
        movsxd rsi, edx
        mov rsi, qword[rcx + 8*rsi]
        test rsi, rsi
        jne helio_LBB126_116
        jmp helio_LBB126_119
helio_LBB126_122:
        movss xmm0, dword[r15 + 16]
        ucomiss xmm0, dword[helio_LCPI126_1]
        jbe helio_LBB126_124
        addss xmm0, dword[helio_LCPI126_6]
        movss dword[r15 + 16], xmm0
        jmp helio_LBB126_125
helio_LBB126_86:
        movss xmm0, dword[r15 + 16]
        addss xmm0, dword[helio_LCPI126_15]
        movss dword[r15 + 16], xmm0
        ucomiss xmm0, dword[helio_LCPI126_16]
        ja helio_LBB126_72
        test ecx, ecx
        jle helio_LBB126_131
        mov edi, ecx
        addss xmm0, dword[helio_LCPI126_13]
        shl rdi, 5
        xor edx, edx
        jmp helio_LBB126_89
        align 16, 0x90
helio_LBB126_97:
        add rdx, 32
        cmp rdi, rdx
        je helio_LBB126_131
helio_LBB126_89:
        mov esi, dword[rax + rdx + 4]
        test sil, 2
        je helio_LBB126_97
        movss xmm1, dword[r15 + 20]
        subss xmm1, dword[rax + rdx + 20]
        cvttss2si r8d, xmm1
        mov r9d, r8d
        neg r9d
        cmovs r9d, r8d
        mov r8d, dword[rax + rdx + 12]
        lea r10d, [r8 + 4]
        cmp r9d, r10d
        jge helio_LBB126_97
        movaps xmm1, xmm0
        subss xmm1, dword[rax + rdx + 16]
        cvttss2si r9d, xmm1
        mov r10d, r9d
        neg r10d
        cmovs r10d, r9d
        add r8d, 8
        cmp r10d, r8d
        jge helio_LBB126_97
        test sil, 8
        jne helio_LBB126_93
        or esi, 1
        mov dword[rax + rdx + 4], esi
        xor esi, esi
        cmp dword[rax + rdx], 3
        sete sil
        xor esi, 3
        add esi, dword[game+7944]
        mov dword[game+7944], esi
        jmp helio_LBB126_72
helio_LBB126_98:
        movss xmm0, dword[r15 + 16]
        addss xmm0, dword[helio_LCPI126_13]
        movss dword[r15 + 16], xmm0
        movss xmm1, dword[helio_LCPI126_14]
        ucomiss xmm1, xmm0
        jbe helio_LBB126_99
        align 16, 0x90
helio_LBB126_72:
        dec ecx
        mov edx, r14d
        cmp r14d, ecx
        je helio_LBB126_75
        movsxd rcx, ecx
        shl rcx, 5
        movups xmm0, dqword[rax + rcx]
        movups xmm1, dqword[rax + rcx + 16]
        movups dqword[r15 + 16], xmm1
        movups dqword[r15], xmm0
        jmp helio_LBB126_74
helio_LBB126_124:
        movss xmm0, dword[r15 + 28]
        cvtss2sd xmm0, xmm0
        addsd xmm0, qword[helio_LCPI126_2]
        cvtsd2ss xmm0, xmm0
        movss dword[r15 + 28], xmm0
        cvtss2sd xmm0, xmm0
        call sin
        movss xmm3, dword[helio_LCPI126_10]
        mulsd xmm0, qword[helio_LCPI126_3]
        addsd xmm0, qword[helio_LCPI126_4]
        mulsd xmm0, qword[helio_LCPI126_5]
        cvtsd2ss xmm0, xmm0
        movss dword[r15 + 20], xmm0
        movss xmm0, dword[r15 + 16]
helio_LBB126_125:
        movss xmm1, dword[helio_LCPI126_7]
        ucomiss xmm1, xmm0
        jbe helio_LBB126_131
        mov eax, dword[r15 + 24]
        dec eax
        mov dword[r15 + 24], eax
        test eax, eax
        jg helio_LBB126_131
        mov eax, dword[game+7560]
        lea rax, [rax + 2*rax]
        mov qword[rbx + 8*rax + 12], 0
        movsxd rax, dword[game+7968]
        cmp rax, 1023
        jg helio_LBB126_129
        movss xmm1, dword[r15 + 20]
        addss xmm0, dword[helio_LCPI126_8]
        mov rcx, qword[game+7960]
        lea edx, [rax + 1]
        mov dword[game+7968], edx
        shl rax, 5
        movaps xmm2, dqword[helio_LCPI126_9]
        movups dqword[rcx + rax], xmm2
        movss dword[rcx + rax + 16], xmm0
        movss dword[rcx + rax + 20], xmm1
        mov qword[rcx + rax + 24], 0
helio_LBB126_129:
        mov eax, dword[game+7956]
        mov ecx, 10
        sub ecx, eax
        sub ecx, eax
        cmp eax, 4
        cmovge ecx, r13d
        lea edx, [rax + 2*rax]
        mov esi, 20
        sub esi, edx
        cmp eax, 6
        cmovge esi, r13d
        mov eax, dword[seed]
        mov edx, eax
        add edx, 1000
        movsxd rdx, edx
        imul rdx, rdx, 1239126313
        mov rdi, rdx
        shr rdi, 63
        sar rdx, 46
        add edx, edi
        imul edx, edx, 56789
        neg edx
        add eax, edx
        add eax, 1000
        mov dword[seed], eax
        mov edx, dword[ticks]
        add edx, edx
        lea edi, [rdx + 4*rdx]
        imul eax, eax, 285
        add eax, edi
        mov edx, eax
        shl edx, 13
        xor edx, eax
        mov eax, edx
        imul eax, edx
        imul eax, eax, 15731
        add eax, 2789
        imul eax, edx
        add eax, 56589
        movzx eax, ax
        xor edx, edx
        idiv esi
        add edx, ecx
        mov dword[r15 + 24], edx
        mov eax, dword[seed]
        mov ecx, eax
        add ecx, 1000
        movsxd rcx, ecx
        imul rcx, rcx, 1239126313
        mov rdx, rcx
        shr rdx, 63
        sar rcx, 46
        add ecx, edx
        imul ecx, ecx, 56789
        neg ecx
        add eax, ecx
        add eax, 1000
        mov dword[seed], eax
        imul eax, eax, 285
        add eax, edi
        mov ecx, eax
        imul ecx, eax
        imul ecx, ecx, 15731
        add ecx, 741
        imul ecx, eax
        add ecx, 269
        and ecx, 1008
        cmp cx, 79
        ja helio_LBB126_131
        add dword[r15 + 24], 18
        jmp helio_LBB126_131
helio_LBB126_99:
        mov edx, dword[r15 + 12]
        movss xmm1, dword[r15 + 20]
        xorps xmm2, xmm2
        cvtsi2ss xmm2, dword[game+7920]
        subss xmm1, xmm2
        cvttss2si esi, xmm1
        mov edi, esi
        neg edi
        cmovs edi, esi
        lea esi, [rdx + 3]
        cmp edi, esi
        jge helio_LBB126_131
        xorps xmm1, xmm1
        cvtsi2ss xmm1, dword[game+7916]
        subss xmm0, xmm1
        cvttss2si esi, xmm0
        mov edi, esi
        neg edi
        cmovs edi, esi
        add edx, 7
        cmp edi, edx
        jge helio_LBB126_131
        mov edx, dword[game+7936]
        dec edx
        mov dword[game+7936], edx
        mov dword[game+7520], -12578816
        mov esi, dword[game+7824]
        lea rsi, [rsi + 2*rsi]
        mov qword[rbx + 8*rsi + 12], 0
        test edx, edx
        jg helio_LBB126_72
        mov dword[game+7888], 0
        mov edx, dword[game+7872]
        lea rdx, [rdx + 2*rdx]
        mov rsi, 4294967296
        mov qword[rbx + 8*rdx + 12], rsi
        mov rdx, -4294967293
        mov qword[game+7900], rdx
        mov rdx, qword[menu_titles+24]
        mov rdi, qword[rdx]
        test rdi, rdi
        je helio_LBB126_107
        xor esi, esi
        align 16, 0x90
helio_LBB126_104:
        cmp byte[rdi], 32
        jne helio_LBB126_105
        inc esi
        movsxd rdi, esi
        mov rdi, qword[rdx + 8*rdi]
        test rdi, rdi
        jne helio_LBB126_104
        jmp helio_LBB126_107
helio_LBB126_93:
        mov edi, dword[rax + rdx + 8]
        dec edi
        mov dword[rax + rdx + 8], edi
        test edi, edi
        jg helio_LBB126_72
        or esi, 1
        mov dword[rax + rdx + 4], esi
        or byte[game+7892], 1
        mov esi, dword[game+7944]
        add esi, 50
        mov dword[game+7944], esi
        jmp helio_LBB126_72
helio_LBB126_117:
        mov dword[game+7904], edx
helio_LBB126_119:
        movsxd rcx, dword[game+7944]
        imul rdx, rcx, 274877907
        mov rsi, rdx
        shr rsi, 63
        sar rdx, 38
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
        mov byte[level_passed_score_str+1], dl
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
        mov byte[level_passed_score_str+2], dl
        imul rdx, rcx, 1717986919
        mov rsi, rdx
        shr rsi, 63
        sar rdx, 34
        add edx, esi
        movsxd rdx, edx
        imul rsi, rdx, 1717986919
        mov rdi, rsi
        shr rdi, 63
        shr rsi, 34
        add esi, edi
        add esi, esi
        lea esi, [rsi + 4*rsi]
        mov edi, edx
        sub edi, esi
        add dil, 48
        mov byte[level_passed_score_str+3], dil
        add edx, edx
        lea edx, [rdx + 4*rdx]
        sub ecx, edx
        add cl, 48
        mov byte[level_passed_score_str+4], cl
helio_LBB126_120:
        mov ecx, dword[game+7968]
        dec ecx
        mov edx, r14d
        cmp r14d, ecx
        je helio_LBB126_75
        add r12, rax
        movsxd rcx, ecx
        shl rcx, 5
        movups xmm0, dqword[rax + rcx]
        movups xmm1, dqword[rax + rcx + 16]
        movups dqword[r12 + 16], xmm1
        movups dqword[r12], xmm0
        jmp helio_LBB126_74
helio_LBB126_105:
        mov dword[game+7904], esi
helio_LBB126_107:
        movsxd rdx, dword[game+7944]
        imul rsi, rdx, 274877907
        mov rdi, rsi
        shr rdi, 63
        sar rsi, 38
        add esi, edi
        movsxd rsi, esi
        imul rdi, rsi, 1717986919
        mov r8, rdi
        shr r8, 63
        shr rdi, 34
        add edi, r8d
        add edi, edi
        lea edi, [rdi + 4*rdi]
        sub esi, edi
        add sil, 48
        mov byte[level_passed_score_str+1], sil
        imul rsi, rdx, 1374389535
        mov rdi, rsi
        shr rdi, 63
        sar rsi, 37
        add esi, edi
        movsxd rsi, esi
        imul rdi, rsi, 1717986919
        mov r8, rdi
        shr r8, 63
        shr rdi, 34
        add edi, r8d
        add edi, edi
        lea edi, [rdi + 4*rdi]
        sub esi, edi
        add sil, 48
        mov byte[level_passed_score_str+2], sil
        imul rsi, rdx, 1717986919
        mov rdi, rsi
        shr rdi, 63
        sar rsi, 34
        add esi, edi
        movsxd rsi, esi
        imul rdi, rsi, 1717986919
        mov r8, rdi
        shr r8, 63
        shr rdi, 34
        add edi, r8d
        add edi, edi
        lea edi, [rdi + 4*rdi]
        mov r8d, esi
        sub r8d, edi
        add r8b, 48
        mov byte[level_passed_score_str+3], r8b
        add esi, esi
        lea esi, [rsi + 4*rsi]
        sub edx, esi
        add dl, 48
        mov byte[level_passed_score_str+4], dl
        jmp helio_LBB126_72
helio_LBB126_76:
        test ecx, ecx
        jle helio_LBB126_140
        mov eax, dword[ticks]
        add eax, eax
        lea eax, [rax + 4*rax]
        xor edx, edx
        mov rdi, qword[game+7960]
        lea rsi, [game]
        jmp helio_LBB126_78
        align 16, 0x90
helio_LBB126_137:
        movsxd rcx, ecx
        shl rcx, 5
        movups xmm0, dqword[rdi + rcx]
        movups xmm1, dqword[rdi + rcx + 16]
        movups dqword[r8 + 16], xmm1
        movups dqword[r8], xmm0
        mov ecx, dword[game+7968]
        dec ecx
        mov rdi, qword[game+7960]
helio_LBB126_138:
        mov dword[game+7968], ecx
        dec edx
helio_LBB126_139:
        inc edx
        cmp edx, ecx
        jge helio_LBB126_140
helio_LBB126_78:
        movsxd r8, edx
        shl r8, 5
        test byte[rdi + r8 + 4], 1
        je helio_LBB126_139
        add r8, rdi
        cmp dword[r8], 5
        jne helio_LBB126_132
        mov r9d, dword[game+7848]
        lea r9, [r9 + 2*r9]
        mov qword[rbx + 8*r9 + 12], 0
        cmp ecx, 1024
        jge helio_LBB126_135
        mov r9d, 32
        mov r10d, 7
        jmp helio_LBB126_134
        align 16, 0x90
helio_LBB126_132:
        mov r9d, dword[seed]
        mov r10d, r9d
        add r10d, 1000
        movsxd r10, r10d
        imul r10, r10, 1239126313
        mov r11, r10
        shr r11, 63
        sar r10, 46
        add r10d, r11d
        imul r10d, r10d, 56789
        neg r10d
        add r9d, r10d
        add r9d, 1000
        mov dword[seed], r9d
        imul r9d, r9d, 285
        add r9d, eax
        mov r10d, r9d
        imul r10d, r10d
        lea r10d, [r10 + 2*r10]
        add r10d, 5
        imul r10d, r9d
        add r10d, 5
        and r10d, 7
        lea r9, [r10 + 2*r10]
        mov r9d, dword[rsi + 8*r9 + 7632]
        lea r9, [r9 + 2*r9]
        mov qword[rbx + 8*r9 + 12], 0
        cmp ecx, 1023
        jg helio_LBB126_135
        mov r9d, 16
        mov r10d, 2
helio_LBB126_134:
        mov r11, qword[r8 + 16]
        lea r14d, [rcx + 1]
        mov dword[game+7968], r14d
        movsxd rcx, ecx
        shl rcx, 5
        mov dword[rdi + rcx], r10d
        mov qword[rdi + rcx + 4], 0
        mov dword[rdi + rcx + 12], r9d
        mov qword[rdi + rcx + 16], r11
        mov qword[rdi + rcx + 24], 0
helio_LBB126_135:
        mov ecx, dword[game+7968]
        dec ecx
        cmp edx, ecx
        jne helio_LBB126_137
        mov ecx, edx
        jmp helio_LBB126_138
helio_LBB126_140:
        call game_draw
        cmp dword[game+7888], 0
        jne helio_LBB126_144
        cmp dword[game+7900], 4
        je helio_LBB126_144
        mov eax, dword[game+7872]
        lea rax, [rax + 2*rax]
        lea rcx, [voices]
        mov edx, dword[rcx + 8*rax + 12]
        cmp edx, dword[rcx + 8*rax + 8]
        jne helio_LBB126_144
        mov rdx, 4294967296
        mov qword[rcx + 8*rax + 12], rdx
helio_LBB126_144:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
        align 16, 0x90
is_key_pressed:
        push rbp
        mov rbp, rsp
        xor eax, eax
        test dword[game+7896], edi
        setne al
        pop rbp
        ret
        align 16, 0x90
game_obj_add:
        movsxd rcx, dword[game+7968]
        xor eax, eax
        cmp rcx, 1023
        jg helio_LBB128_2
        push rbp
        mov rbp, rsp
        lea rax, [rbp + 16]
        mov rdx, qword[game+7960]
        lea esi, [rcx + 1]
        mov dword[game+7968], esi
        shl rcx, 5
        movups xmm0, dqword[rax]
        movups xmm1, dqword[rax + 16]
        movups dqword[rdx + rcx + 16], xmm1
        movups dqword[rdx + rcx], xmm0
        mov eax, dword[game+7968]
        dec eax
        pop rbp
helio_LBB128_2:
        ret
        align 16, 0x90
game_obj:
        push rbp
        mov rbp, rsp
        mov rax, rdi
        mov dword[rdi], esi
        mov dword[rdi + 4], edx
        mov dword[rdi + 8], ecx
        mov dword[rdi + 12], r8d
        movss dword[rdi + 16], xmm0
        movss dword[rdi + 20], xmm1
        mov dword[rdi + 24], r9d
        movss dword[rdi + 28], xmm2
        pop rbp
        ret
        align 16, 0x90
game_obj_remove:
        mov eax, dword[game+7968]
        dec eax
        cmp edi, eax
        je helio_LBB130_2
        push rbp
        mov rbp, rsp
        mov rcx, qword[game+7960]
        movsxd rdx, edi
        shl rdx, 5
        cdqe
        shl rax, 5
        movups xmm0, dqword[rcx + rax]
        movups xmm1, dqword[rcx + rax + 16]
        movups dqword[rcx + rdx + 16], xmm1
        movups dqword[rcx + rdx], xmm0
        mov eax, dword[game+7968]
        dec eax
        pop rbp
helio_LBB130_2:
        mov dword[game+7968], eax
        ret
        align 16, 0x90
soundbuf_loop_check:
        push rbp
        mov rbp, rsp
        mov eax, dword[rdi + 8]
        lea rcx, [rax + 2*rax]
        lea rax, [voices]
        mov edx, dword[rax + 8*rcx + 12]
        cmp edx, dword[rax + 8*rcx + 8]
        jne helio_LBB131_2
        mov dword[rax + 8*rcx + 12], 0
        mov ecx, dword[rdi + 8]
        lea rcx, [rcx + 2*rcx]
        mov dword[rax + 8*rcx + 16], 1
helio_LBB131_2:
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
soundbuf_init:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov ebx, esi
        mov r14, rdi
        mov dword[rdi], 1
        mov dword[rdi + 4], esi
        lea edi, [rbx + rbx]
        call malloc
        mov r15, rax
        mov qword[r14 + 16], rax
        mov eax, dword[voice_count]
        cmp eax, 15
        jb helio_LBB133_2
        xor edi, edi
        xor esi, esi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        xor r9d, r9d
        call helio_call
        mov eax, dword[voice_count]
helio_LBB133_2:
        lea ecx, [rax + 1]
        mov dword[voice_count], ecx
        mov dword[r14 + 8], eax
        mov eax, eax
        lea rax, [rax + 2*rax]
        lea rcx, [voices]
        mov qword[rcx + 8*rax], r15
        mov dword[rcx + 8*rax + 8], ebx
        mov dword[rcx + 8*rax + 12], ebx
        mov qword[rcx + 8*rax + 16], 0
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
        align 16, 0x90
rskos_snd_create_buffer:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov ebx, edx
        mov r14, rsi
        mov r15, rdi
        mov eax, dword[voice_count]
        cmp eax, 15
        jb helio_LBB134_2
        xor edi, edi
        xor esi, esi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        xor r9d, r9d
        call helio_call
        mov eax, dword[voice_count]
helio_LBB134_2:
        lea ecx, [rax + 1]
        mov dword[voice_count], ecx
        mov dword[r15], eax
        mov eax, eax
        lea rax, [rax + 2*rax]
        lea rcx, [voices]
        mov qword[rcx + 8*rax], r14
        mov dword[rcx + 8*rax + 8], ebx
        mov dword[rcx + 8*rax + 12], ebx
        mov qword[rcx + 8*rax + 16], 0
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
        align 16, 0x90
soundbuf_update:
        push rbp
        mov rbp, rsp
        mov rax, qword[rdi + 16]
        mov ecx, dword[rdi + 4]
        mov edx, dword[rdi + 8]
        lea rdx, [rdx + 2*rdx]
        lea rsi, [voices]
        mov qword[rsi + 8*rdx], rax
        mov dword[rsi + 8*rdx + 8], ecx
        mov dword[rsi + 8*rdx + 12], ecx
        mov qword[rsi + 8*rdx + 16], 0
        pop rbp
        ret
        align 16, 0x90
rskos_snd_update_buffer:
        push rbp
        mov rbp, rsp
        mov eax, dword[rdi]
        lea rax, [rax + 2*rax]
        lea rcx, [voices]
        mov qword[rcx + 8*rax], rsi
        mov dword[rcx + 8*rax + 8], edx
        mov dword[rcx + 8*rax + 12], edx
        mov qword[rcx + 8*rax + 16], 0
        pop rbp
        ret
        align 16, 0x90
soundbuf_free:
        mov dword[rdi], 0
        mov rax, qword[rdi + 16]
        test rax, rax
        je helio_LBB137_2
        push rbp
        mov rbp, rsp
        mov dword[rax - 4], 0
        pop rbp
helio_LBB137_2:
        ret
        align 16, 0x90
soundbuf_fill:
        movsxd r8, dword[rdi + 4]
        test r8, r8
        jle helio_LBB138_1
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
        jne helio_LBB138_5
        xor esi, esi
helio_LBB138_11:
        test r8b, 1
        je helio_LBB138_13
        mov eax, esi
        cdq
        idiv ecx
        xor eax, eax
        cmp edx, ebx
        cmovg eax, r11d
        add eax, r9d
        mov word[r10 + 2*rsi], ax
helio_LBB138_13:
        pop rbx
        pop r14
        pop rbp
        jmp helio_LBB138_2
helio_LBB138_1:
        mov r10, qword[rdi + 16]
helio_LBB138_2:
        mov eax, dword[rdi + 8]
        lea rax, [rax + 2*rax]
        lea rcx, [voices]
        mov qword[rcx + 8*rax], r10
        mov dword[rcx + 8*rax + 8], r8d
        mov dword[rcx + 8*rax + 12], r8d
        mov qword[rcx + 8*rax + 16], 0
        ret
helio_LBB138_5:
        mov r14d, r8d
        and r14d, 2147483646
        xor esi, esi
        jmp helio_LBB138_6
        align 16, 0x90
helio_LBB138_10:
        add eax, r9d
        mov word[r10 + 2*rsi + 2], ax
        add rsi, 2
        cmp rsi, r14
        je helio_LBB138_11
helio_LBB138_6:
        mov eax, esi
        cdq
        idiv ecx
        mov eax, r11d
        cmp edx, ebx
        jg helio_LBB138_8
        xor eax, eax
helio_LBB138_8:
        add eax, r9d
        mov word[r10 + 2*rsi], ax
        lea eax, [rsi + 1]
        cdq
        idiv ecx
        mov eax, r11d
        cmp edx, ebx
        jg helio_LBB138_10
        xor eax, eax
        jmp helio_LBB138_10
        align 8
helio_LCPI139_0:
        dq 0x3ff0000000000000
helio_LCPI139_1:
        dq 0x40d28e0000000000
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
        jle helio_LBB139_4
        movaps xmm2, xmm0
        xor r14d, r14d
        movss dword[rbp - 20], xmm0
        align 16, 0x90
helio_LBB139_2:
        xorps xmm0, xmm0
        cvtsi2sd xmm0, r14d
        xorps xmm1, xmm1
        cvtsi2sd xmm1, eax
        divsd xmm0, xmm1
        movsd xmm3, qword[helio_LCPI139_0]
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
        mulsd xmm0, qword[helio_LCPI139_1]
        cvttsd2si eax, xmm0
        mov rcx, qword[rbx + 16]
        mov word[rcx + 2*r14], ax
        inc r14
        movsxd rax, dword[rbx + 4]
        cmp r14, rax
        jl helio_LBB139_2
        jmp helio_LBB139_3
helio_LBB139_4:
        mov rcx, qword[rbx + 16]
helio_LBB139_3:
        mov edx, dword[rbx + 8]
        lea rdx, [rdx + 2*rdx]
        lea rsi, [voices]
        mov qword[rsi + 8*rdx], rcx
        mov dword[rsi + 8*rdx + 8], eax
        mov dword[rsi + 8*rdx + 12], eax
        mov qword[rsi + 8*rdx + 16], 0
        add rsp, 16
        pop rbx
        pop r14
        pop rbp
        ret
        align 8
helio_LCPI140_0:
        dq 0x3ff0000000000000
helio_LCPI140_1:
        dq 0xbfdeb851eb851eb8
helio_LCPI140_2:
        dq 0x40d28e0000000000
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
        jle helio_LBB140_1
        cvtss2sd xmm0, xmm0
        movsd qword[rbp - 24], xmm0
        xor r14d, r14d
        align 16, 0x90
helio_LBB140_3:
        xorps xmm1, xmm1
        cvtsi2sd xmm1, r14d
        xorps xmm2, xmm2
        cvtsi2sd xmm2, eax
        movapd xmm0, xmm1
        mulsd xmm0, qword[helio_LCPI140_1]
        divsd xmm0, xmm2
        movsd xmm3, qword[helio_LCPI140_0]
        addsd xmm0, xmm3
        mulsd xmm0, qword[rbp - 24]
        mulsd xmm0, xmm1
        divsd xmm1, xmm2
        subsd xmm3, xmm1
        movsd qword[rbp - 32], xmm3
        call sin
        mulsd xmm0, qword[rbp - 32]
        mulsd xmm0, qword[helio_LCPI140_2]
        cvttsd2si eax, xmm0
        mov rcx, qword[rbx + 16]
        mov word[rcx + 2*r14], ax
        inc r14
        movsxd rax, dword[rbx + 4]
        cmp r14, rax
        jl helio_LBB140_3
        jmp helio_LBB140_4
helio_LBB140_1:
        mov rcx, qword[rbx + 16]
helio_LBB140_4:
        mov edx, dword[rbx + 8]
        lea rdx, [rdx + 2*rdx]
        lea rsi, [voices]
        mov qword[rsi + 8*rdx], rcx
        mov dword[rsi + 8*rdx + 8], eax
        mov dword[rsi + 8*rdx + 12], eax
        mov qword[rsi + 8*rdx + 16], 0
        add rsp, 16
        pop rbx
        pop r14
        pop rbp
        ret
        align 16, 0x90
rskos_snd_play:
        push rbp
        mov rbp, rsp
        mov eax, dword[rdi]
        lea rax, [rax + 2*rax]
        lea rcx, [voices]
        mov dword[rcx + 8*rax + 12], 0
        and esi, 1
        mov eax, dword[rdi]
        lea rax, [rax + 2*rax]
        mov dword[rcx + 8*rax + 16], esi
        pop rbp
        ret
        align 16, 0x90
rskos_snd_stop:
        push rbp
        mov rbp, rsp
        mov eax, dword[rdi]
        lea rax, [rax + 2*rax]
        lea rcx, [voices]
        mov dword[rcx + 8*rax + 16], 0
        mov eax, dword[rdi]
        lea rax, [rax + 2*rax]
        mov edx, dword[rcx + 8*rax + 8]
        mov dword[rcx + 8*rax + 12], edx
        pop rbp
        ret
        align 16, 0x90
rskos_snd_check_loop:
        push rbp
        mov rbp, rsp
        mov eax, dword[rdi]
        lea rcx, [rax + 2*rax]
        lea rax, [voices]
        mov edx, dword[rax + 8*rcx + 12]
        cmp edx, dword[rax + 8*rcx + 8]
        jne helio_LBB143_2
        mov dword[rax + 8*rcx + 12], 0
        mov ecx, dword[rdi]
        lea rcx, [rcx + 2*rcx]
        mov dword[rax + 8*rcx + 16], 1
helio_LBB143_2:
        pop rbp
        ret
        align 16, 0x90
game_reg_init:
        push rbp
        mov rbp, rsp
        mov dword[game+7920], 0
        mov qword[game+7912], 0
        mov dword[game+7520], -16777216
        mov edi, 32768
        call malloc
        mov qword[game+7960], rax
        mov dword[game+7888], 0
        mov qword[game+7896], 0
        mov rax, 8589934592
        mov qword[game+7904], rax
        pop rbp
        ret
        align 16, 0x90
rs_rand:
        push rbp
        mov rbp, rsp
        mov eax, dword[seed]
        mov ecx, eax
        add ecx, 1000
        movsxd rcx, ecx
        imul rcx, rcx, 1239126313
        mov rdx, rcx
        shr rdx, 63
        sar rcx, 46
        add ecx, edx
        imul ecx, ecx, 56789
        neg ecx
        add eax, ecx
        add eax, 1000
        mov dword[seed], eax
        mov ecx, dword[ticks]
        lea ecx, [rcx + 4*rcx]
        imul eax, eax, 285
        lea eax, [rax + 2*rcx]
        mov ecx, eax
        shl ecx, 13
        xor ecx, eax
        mov eax, ecx
        imul eax, ecx
        imul eax, eax, 15731
        add eax, 2789
        imul eax, ecx
        add eax, -8947
        pop rbp
        ret
        align 4
helio_LCPI146_0:
        dd 0x3f800000
helio_LCPI146_2:
        dd 0x40a00000
helio_LCPI146_3:
        dd 0x437f0000
helio_LCPI146_4:
        dd 0x41000000
helio_LCPI146_5:
        dd 0x3f000000
helio_LCPI146_6:
        dd 0x44898000
helio_LCPI146_8:
        dd 0x3e800000
helio_LCPI146_9:
        dd 0x43658000
helio_LCPI146_10:
        dd 0x43328000
helio_LCPI146_11:
        dd 0x42ff0000
helio_LCPI146_12:
        dd 0x42de0000
helio_LCPI146_14:
        dd 0x3e99999a
helio_LCPI146_15:
        dd 0x3f333333
helio_LCPI146_17:
        dd 0x434c0000
helio_LCPI146_18:
        dd 0x4325c000
helio_LCPI146_19:
        dd 0x43284ccd
helio_LCPI146_20:
        dd 0x3dcccccd
helio_LCPI146_21:
        dd 0x3f666666
helio_LCPI146_22:
        dd 0x42cc0000
helio_LCPI146_23:
        dd 0x42990000
helio_LCPI146_24:
        dd 0x424c0000
helio_LCPI146_27:
        dd 0x3f400000
helio_LCPI146_28:
        dd 0x42040000
helio_LCPI146_29:
        dd 0xc0000000
helio_LCPI146_37:
        dd 0x3f4ccccd
helio_LCPI146_38:
        dd 0xbf4ccccd
helio_LCPI146_44:
        dd 0x45354000
helio_LCPI146_45:
        dd 0x3fd9999a
helio_LCPI146_46:
        dd 0x42820000
helio_LCPI146_47:
        dd 0x41880000
helio_LCPI146_48:
        dd 0x3f19999a
helio_LCPI146_51:
        dd 0x46fffe00
helio_LCPI146_52:
        dd 0xbf800000
helio_LCPI146_53:
        dd 0xc6fffe00
helio_LCPI146_55:
        dd 0x43630000
helio_LCPI146_56:
        dd 0x40966666
helio_LCPI146_57:
        dd 0x440ac000
helio_LCPI146_58:
        dd 0x43160000
helio_LCPI146_59:
        dd 0x3c23d70a
helio_LCPI146_60:
        dd 0x40400000
helio_LCPI146_62:
        dd 0x3ef5c28f
helio_LCPI146_64:
        dd 0x3e75c28f
helio_LCPI146_68:
        dd 0x41a00000
helio_LCPI146_70:
        dd 0x41200000
        align 8
helio_LCPI146_1:
        dq 0x4017fbfbfbfbfbfc
helio_LCPI146_7:
        dq 0x4013fbfbfbfbfbfc
helio_LCPI146_13:
        dq 0x4007f7f7f7f7f7f8
helio_LCPI146_16:
        dq 0x3ff0000000000000
helio_LCPI146_26:
        dq 0x4004000000000000
helio_LCPI146_30:
        dq 0x3f9eb851eb851eb8
helio_LCPI146_31:
        dq 0x3fe6666666666666
helio_LCPI146_32:
        dq 0x3fe0000000000000
helio_LCPI146_33:
        dq 0x3f847ae147ae147b
helio_LCPI146_34:
        dq 0x3fd999999999999a
helio_LCPI146_35:
        dq 0x3fc0000000000000
helio_LCPI146_36:
        dq 0x3fb999999999999a
helio_LCPI146_39:
        dq 0xbfe6666666666666
helio_LCPI146_40:
        dq 0x4038000000000000
helio_LCPI146_41:
        dq 0x3fe999999999999a
helio_LCPI146_42:
        dq 0x3fec28f5c28f5c29
helio_LCPI146_49:
        dq 0x3f50624dd2f1a9fc
helio_LCPI146_50:
        dq 0x4008000000000000
helio_LCPI146_63:
        dq 0x40d28e0000000000
helio_LCPI146_66:
        dq 0xbe10000000000000
helio_LCPI146_67:
        dq 0x4030333333333333
        align 16
helio_LCPI146_25:
        dd 1720228266
        dd 1720228266
        dd 1720228266
        dd 1720228266
helio_LCPI146_43:
        dd 1536
        dd 1536
        dd 0
        dd 0
helio_LCPI146_54:
        dd 4096
        dd 4096
        dd 0
        dd 0
helio_LCPI146_61:
        dd 1024
        dd 1024
        dd 0
        dd 0
helio_LCPI146_65:
        dd 55000
        dd 55000
        dd 0
        dd 0
helio_LCPI146_69:
        dd 95000
        dd 95000
        dd 0
        dd 0
helio_LCPI146_71:
        dd 17888
        dd 17888
        dd 0
        dd 0
        align 16, 0x90
GameInit:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 40
        mov dword[game+7920], 0
        mov qword[game+7912], 0
        mov dword[game+7520], -16777216
        mov edi, 32768
        call malloc
        mov qword[game+7960], rax
        mov dword[game+7888], 0
        mov qword[game+7896], 0
        mov rbx, 8589934592
        mov qword[game+7904], rbx
        mov edi, 921600
        call malloc
        mov qword[game+24], rax
        call game_font_init
        mov r15, 1374389534721
        mov qword[game], r15
        mov dword[game+8], 180
        mov edi, 230400
        call malloc
        mov qword[game+16], rax
        mov rax, 274877906945
        mov qword[game+32], rax
        mov dword[game+40], 64
        mov edi, 16384
        call malloc
        mov qword[game+48], rax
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
        jle helio_LBB146_3
        xor eax, eax
        xor ecx, ecx
        align 16, 0x90
helio_LBB146_2:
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
        jl helio_LBB146_2
helio_LBB146_3:
        movsxd rax, dword[rs_gen_reg]
        test rax, rax
        jle helio_LBB146_13
        mov rcx, qword[rs_gen_reg+16]
        mov edx, eax
        and edx, 3
        mov esi, eax
        and esi, 2147483644
        mov edi, 3
        xor r8d, r8d
        xor r9d, r9d
        jmp helio_LBB146_5
        align 16, 0x90
helio_LBB146_12:
        inc r9d
        add edi, eax
        add r8d, eax
        cmp r9d, eax
        je helio_LBB146_13
helio_LBB146_5:
        cmp eax, 4
        jae helio_LBB146_7
        xor r10d, r10d
        jmp helio_LBB146_9
        align 16, 0x90
helio_LBB146_7:
        mov r11d, edi
        xor r10d, r10d
        align 16, 0x90
helio_LBB146_8:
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
        jne helio_LBB146_8
helio_LBB146_9:
        test rdx, rdx
        je helio_LBB146_12
        add r10d, r8d
        mov r11, rdx
        align 16, 0x90
helio_LBB146_11:
        movsxd r10, r10d
        mov dword[rcx + 4*r10], 0
        inc r10d
        dec r11
        jne helio_LBB146_11
        jmp helio_LBB146_12
helio_LBB146_13:
        xor r14d, r14d
        movss xmm0, dword[helio_LCPI146_0]
        xorps xmm4, xmm4
        xor edi, edi
        mov esi, 1200
        mov edx, 10
        xor ecx, ecx
        movaps xmm1, xmm0
        movaps xmm2, xmm0
        movaps xmm3, xmm0
        movaps xmm5, xmm0
        call rs_gen_func_cell
        mov rax, qword[rs_gen_reg+16]
        movsxd rcx, dword[rs_gen_reg]
        test rcx, rcx
        jle helio_LBB146_29
        movss xmm0, dword[rax]
        lea rdx, [rcx - 1]
        mov esi, ecx
        and esi, 2147483646
        mov edi, 1
        movaps xmm1, xmm0
        jmp helio_LBB146_15
        align 16, 0x90
helio_LBB146_21:
        inc r14d
        add edi, ecx
        cmp r14d, ecx
        je helio_LBB146_22
helio_LBB146_15:
        test rdx, rdx
        je helio_LBB146_16
        mov r9d, edi
        xor r8d, r8d
        align 16, 0x90
helio_LBB146_18:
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
        jne helio_LBB146_18
        test cl, 1
        je helio_LBB146_21
        jmp helio_LBB146_20
        align 16, 0x90
helio_LBB146_16:
        xor r8d, r8d
        test cl, 1
        je helio_LBB146_21
helio_LBB146_20:
        mov r9d, r14d
        imul r9d, ecx
        add r9d, r8d
        movsxd r8, r9d
        movss xmm2, dword[rax + 4*r8]
        maxss xmm1, xmm2
        minss xmm0, xmm2
        jmp helio_LBB146_21
helio_LBB146_22:
        subss xmm1, xmm0
        movss xmm2, dword[helio_LCPI146_0]
        divss xmm2, xmm1
        mov esi, ecx
        and esi, 2147483646
        xor edi, edi
        mov r8d, 1
        xorps xmm1, xmm1
        jmp helio_LBB146_23
        align 16, 0x90
helio_LBB146_28:
        inc edi
        add r8d, ecx
        cmp edi, ecx
        je helio_LBB146_29
helio_LBB146_23:
        mov r9d, 0
        test rdx, rdx
        je helio_LBB146_26
        mov r10d, r8d
        xor r9d, r9d
        align 16, 0x90
helio_LBB146_25:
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
        jne helio_LBB146_25
helio_LBB146_26:
        test cl, 1
        je helio_LBB146_28
        mov r10d, edi
        imul r10d, ecx
        add r10d, r9d
        movsxd r9, r10d
        movss xmm3, dword[rax + 4*r9]
        subss xmm3, xmm0
        mulss xmm3, xmm2
        addss xmm3, xmm1
        movss dword[rax + 4*r9], xmm3
        jmp helio_LBB146_28
helio_LBB146_29:
        movsxd rcx, dword[rs_gen_reg+4]
        test rcx, rcx
        jle helio_LBB146_39
        cmp ecx, 1
        jne helio_LBB146_32
        xor edx, edx
        test cl, 1
        jne helio_LBB146_36
        jmp helio_LBB146_37
helio_LBB146_32:
        mov esi, ecx
        and esi, 2147483646
        xor edx, edx
        movsd xmm0, qword[helio_LCPI146_1]
        movss xmm1, dword[helio_LCPI146_2]
        align 16, 0x90
helio_LBB146_33:
        mov rdi, rdx
        sar rdi, 30
        movss xmm2, dword[rax + rdi]
        cvtss2sd xmm2, xmm2
        mulsd xmm2, xmm0
        cvtsd2ss xmm2, xmm2
        movss xmm3, dword[rax + rdi + 4]
        cvttps2dq xmm2, xmm2
        cvtdq2ps xmm2, xmm2
        divss xmm2, xmm1
        movss dword[rax + rdi], xmm2
        xorps xmm2, xmm2
        cvtss2sd xmm2, xmm3
        mulsd xmm2, xmm0
        cvtsd2ss xmm2, xmm2
        cvttps2dq xmm2, xmm2
        cvtdq2ps xmm2, xmm2
        divss xmm2, xmm1
        movss dword[rax + rdi + 4], xmm2
        add rdx, rbx
        add rsi, -2
        jne helio_LBB146_33
        sar rdx, 30
        test cl, 1
        je helio_LBB146_37
helio_LBB146_36:
        movss xmm0, dword[rax + rdx]
        cvtss2sd xmm0, xmm0
        mulsd xmm0, qword[helio_LCPI146_1]
        cvtsd2ss xmm0, xmm0
        cvttps2dq xmm0, xmm0
        cvtdq2ps xmm0, xmm0
        divss xmm0, dword[helio_LCPI146_2]
        movss dword[rax + rdx], xmm0
helio_LBB146_37:
        xor eax, eax
        movss xmm0, dword[helio_LCPI146_3]
        xor ecx, ecx
        align 16, 0x90
helio_LBB146_38:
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
        jl helio_LBB146_38
helio_LBB146_39:
        mov rdi, qword[game+48]
        mov rsi, qword[rs_gen_reg+24]
        mov edx, 16384
        call memcpy
        mov rax, qword[rs_gen_reg+16]
        test rax, rax
        je helio_LBB146_41
        mov dword[rax - 4], 0
helio_LBB146_41:
        mov rax, qword[rs_gen_reg+24]
        test rax, rax
        je helio_LBB146_43
        mov dword[rax - 4], 0
helio_LBB146_43:
        mov rax, 549755813889
        mov qword[game+56], rax
        mov dword[game+64], 128
        mov edi, 65536
        call malloc
        mov qword[game+72], rax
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
        jle helio_LBB146_46
        xor eax, eax
        xor ecx, ecx
        align 16, 0x90
helio_LBB146_45:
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
        jl helio_LBB146_45
helio_LBB146_46:
        xor r14d, r14d
        movss xmm0, dword[helio_LCPI146_4]
        movss xmm1, dword[helio_LCPI146_5]
        movss xmm2, dword[helio_LCPI146_6]
        xor edi, edi
        mov esi, 5
        call rs_gen_func_perlin
        mov rax, qword[rs_gen_reg+16]
        movsxd rcx, dword[rs_gen_reg]
        test rcx, rcx
        jle helio_LBB146_62
        movss xmm0, dword[rax]
        lea rdx, [rcx - 1]
        mov esi, ecx
        and esi, 2147483646
        mov edi, 1
        movaps xmm1, xmm0
        jmp helio_LBB146_48
        align 16, 0x90
helio_LBB146_54:
        inc r14d
        add edi, ecx
        cmp r14d, ecx
        je helio_LBB146_55
helio_LBB146_48:
        test rdx, rdx
        je helio_LBB146_49
        mov r9d, edi
        xor r8d, r8d
        align 16, 0x90
helio_LBB146_51:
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
        jne helio_LBB146_51
        test cl, 1
        je helio_LBB146_54
        jmp helio_LBB146_53
        align 16, 0x90
helio_LBB146_49:
        xor r8d, r8d
        test cl, 1
        je helio_LBB146_54
helio_LBB146_53:
        mov r9d, r14d
        imul r9d, ecx
        add r9d, r8d
        movsxd r8, r9d
        movss xmm2, dword[rax + 4*r8]
        maxss xmm1, xmm2
        minss xmm0, xmm2
        jmp helio_LBB146_54
helio_LBB146_55:
        subss xmm1, xmm0
        movss xmm2, dword[helio_LCPI146_0]
        divss xmm2, xmm1
        mov esi, ecx
        and esi, 2147483646
        xor edi, edi
        mov r8d, 1
        xorps xmm1, xmm1
        jmp helio_LBB146_56
        align 16, 0x90
helio_LBB146_61:
        inc edi
        add r8d, ecx
        cmp edi, ecx
        je helio_LBB146_62
helio_LBB146_56:
        mov r9d, 0
        test rdx, rdx
        je helio_LBB146_59
        mov r10d, r8d
        xor r9d, r9d
        align 16, 0x90
helio_LBB146_58:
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
        jne helio_LBB146_58
helio_LBB146_59:
        test cl, 1
        je helio_LBB146_61
        mov r10d, edi
        imul r10d, ecx
        add r10d, r9d
        movsxd r9, r10d
        movss xmm3, dword[rax + 4*r9]
        subss xmm3, xmm0
        mulss xmm3, xmm2
        addss xmm3, xmm1
        movss dword[rax + 4*r9], xmm3
        jmp helio_LBB146_61
helio_LBB146_62:
        movsxd rdx, dword[rs_gen_reg+4]
        test rdx, rdx
        movss xmm4, dword[helio_LCPI146_5]
        jle helio_LBB146_70
        cmp edx, 1
        jne helio_LBB146_65
        xor esi, esi
        test dl, 1
        jne helio_LBB146_69
        jmp helio_LBB146_70
helio_LBB146_65:
        mov edi, edx
        and edi, 2147483646
        xor esi, esi
        movsd xmm0, qword[helio_LCPI146_7]
        movss xmm1, dword[helio_LCPI146_8]
        align 16, 0x90
helio_LBB146_66:
        mov r8, rsi
        sar r8, 30
        movss xmm2, dword[rax + r8]
        cvtss2sd xmm2, xmm2
        mulsd xmm2, xmm0
        cvtsd2ss xmm2, xmm2
        movss xmm3, dword[rax + r8 + 4]
        cvttps2dq xmm2, xmm2
        cvtdq2ps xmm2, xmm2
        mulss xmm2, xmm1
        movss dword[rax + r8], xmm2
        xorps xmm2, xmm2
        cvtss2sd xmm2, xmm3
        mulsd xmm2, xmm0
        cvtsd2ss xmm2, xmm2
        cvttps2dq xmm2, xmm2
        cvtdq2ps xmm2, xmm2
        mulss xmm2, xmm1
        movss dword[rax + r8 + 4], xmm2
        add rsi, rbx
        add rdi, -2
        jne helio_LBB146_66
        sar rsi, 30
        test dl, 1
        je helio_LBB146_70
helio_LBB146_69:
        movss xmm0, dword[rax + rsi]
        cvtss2sd xmm0, xmm0
        mulsd xmm0, qword[helio_LCPI146_7]
        cvtsd2ss xmm0, xmm0
        cvttps2dq xmm0, xmm0
        cvtdq2ps xmm0, xmm0
        mulss xmm0, dword[helio_LCPI146_8]
        movss dword[rax + rsi], xmm0
helio_LBB146_70:
        test ecx, ecx
        jle helio_LBB146_86
        movss xmm0, dword[rax]
        lea rsi, [rcx - 1]
        mov edi, ecx
        and edi, 2147483646
        xor r8d, r8d
        mov r9d, 1
        movaps xmm1, xmm0
        jmp helio_LBB146_72
        align 16, 0x90
helio_LBB146_78:
        inc r8d
        add r9d, ecx
        cmp r8d, ecx
        je helio_LBB146_79
helio_LBB146_72:
        test rsi, rsi
        je helio_LBB146_73
        mov r11d, r9d
        xor r10d, r10d
        align 16, 0x90
helio_LBB146_75:
        lea r14d, [r11 - 1]
        movsxd r14, r14d
        movss xmm2, dword[rax + 4*r14]
        maxss xmm1, xmm2
        minss xmm0, xmm2
        movsxd r11, r11d
        movss xmm2, dword[rax + 4*r11]
        maxss xmm1, xmm2
        minss xmm0, xmm2
        add r10, 2
        add r11d, 2
        cmp rdi, r10
        jne helio_LBB146_75
        test cl, 1
        je helio_LBB146_78
        jmp helio_LBB146_77
        align 16, 0x90
helio_LBB146_73:
        xor r10d, r10d
        test cl, 1
        je helio_LBB146_78
helio_LBB146_77:
        mov r11d, r8d
        imul r11d, ecx
        add r11d, r10d
        movsxd r10, r11d
        movss xmm2, dword[rax + 4*r10]
        maxss xmm1, xmm2
        minss xmm0, xmm2
        jmp helio_LBB146_78
helio_LBB146_79:
        subss xmm1, xmm0
        divss xmm4, xmm1
        mov edi, ecx
        and edi, 2147483646
        xor r8d, r8d
        mov r9d, 1
        xorps xmm1, xmm1
        jmp helio_LBB146_80
        align 16, 0x90
helio_LBB146_85:
        inc r8d
        add r9d, ecx
        cmp r8d, ecx
        je helio_LBB146_86
helio_LBB146_80:
        mov r10d, 0
        test rsi, rsi
        je helio_LBB146_83
        mov r11d, r9d
        xor r10d, r10d
        align 16, 0x90
helio_LBB146_82:
        lea r14d, [r11 - 1]
        movsxd r14, r14d
        movss xmm2, dword[rax + 4*r14]
        subss xmm2, xmm0
        mulss xmm2, xmm4
        addss xmm2, xmm1
        movss dword[rax + 4*r14], xmm2
        movsxd r11, r11d
        movss xmm2, dword[rax + 4*r11]
        subss xmm2, xmm0
        mulss xmm2, xmm4
        addss xmm2, xmm1
        movss dword[rax + 4*r11], xmm2
        add r10, 2
        add r11d, 2
        cmp rdi, r10
        jne helio_LBB146_82
helio_LBB146_83:
        test cl, 1
        je helio_LBB146_85
        mov r11d, r8d
        imul r11d, ecx
        add r11d, r10d
        movsxd r10, r11d
        movss xmm2, dword[rax + 4*r10]
        subss xmm2, xmm0
        mulss xmm2, xmm4
        addss xmm2, xmm1
        movss dword[rax + 4*r10], xmm2
        jmp helio_LBB146_85
helio_LBB146_86:
        test edx, edx
        jle helio_LBB146_89
        xor eax, eax
        movss xmm0, dword[helio_LCPI146_9]
        movss xmm1, dword[helio_LCPI146_10]
        movss xmm2, dword[helio_LCPI146_11]
        xor ecx, ecx
        align 16, 0x90
helio_LBB146_88:
        mov rdx, qword[rs_gen_reg+16]
        movss xmm3, dword[rdx + rax]
        mulss xmm3, xmm0
        mov rsi, qword[rs_gen_reg+24]
        movsxd rdx, eax
        movzx edi, byte[rsi + rdx]
        xorps xmm4, xmm4
        cvtsi2ss xmm4, edi
        addss xmm4, xmm3
        cvttss2si edi, xmm4
        mov byte[rsi + rdx], dil
        mov rsi, qword[rs_gen_reg+16]
        movss xmm3, dword[rsi + rax]
        mulss xmm3, xmm1
        mov rsi, qword[rs_gen_reg+24]
        movzx edi, byte[rsi + rdx + 1]
        xorps xmm4, xmm4
        cvtsi2ss xmm4, edi
        addss xmm4, xmm3
        cvttss2si edi, xmm4
        mov byte[rsi + rdx + 1], dil
        mov rsi, qword[rs_gen_reg+16]
        movss xmm3, dword[rsi + rax]
        mulss xmm3, xmm2
        mov rsi, qword[rs_gen_reg+24]
        movzx edi, byte[rsi + rdx + 2]
        xorps xmm4, xmm4
        cvtsi2ss xmm4, edi
        addss xmm4, xmm3
        cvttss2si edi, xmm4
        mov byte[rsi + rdx + 2], dil
        mov rsi, qword[rs_gen_reg+24]
        dec byte[rsi + rdx + 3]
        inc rcx
        movsxd rdx, dword[rs_gen_reg+4]
        add rax, 4
        cmp rcx, rdx
        jl helio_LBB146_88
helio_LBB146_89:
        mov rdi, qword[game+72]
        mov rsi, qword[rs_gen_reg+24]
        mov edx, 65536
        call memcpy
        mov rax, qword[rs_gen_reg+16]
        test rax, rax
        je helio_LBB146_91
        mov dword[rax - 4], 0
helio_LBB146_91:
        mov rax, qword[rs_gen_reg+24]
        test rax, rax
        je helio_LBB146_93
        mov dword[rax - 4], 0
helio_LBB146_93:
        mov qword[game+80], r15
        mov dword[game+88], 50
        mov edi, 64000
        call malloc
        mov qword[game+96], rax
        mov rax, -90601688775501808
        mov qword[rbp - 80], rax
        mov rax, 1737329786776091772
        mov qword[rbp - 72], rax
        mov rax, -8895704256907306992
        mov qword[rbp - 64], rax
        mov rax, 1157478087489748992
        mov qword[rbp - 56], rax
        mov r12, 34359738369
        mov qword[game+104], r12
        mov dword[game+112], 8
        mov edi, 256
        call malloc
        mov qword[game+120], rax
        mov dword[rs_gen_reg+8], 2
        mov r13, 274877906952
        mov qword[rs_gen_reg], r13
        mov edi, 512
        call malloc
        mov qword[rs_gen_reg+16], rax
        mov edi, 256
        call malloc
        mov qword[rs_gen_reg+24], rax
        cmp dword[rs_gen_reg+4], 0
        jle helio_LBB146_96
        xor eax, eax
        xor ecx, ecx
        align 16, 0x90
helio_LBB146_95:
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
        jl helio_LBB146_95
helio_LBB146_96:
        xor r14d, r14d
        movss xmm0, dword[helio_LCPI146_4]
        movss xmm1, dword[helio_LCPI146_5]
        movss xmm2, dword[helio_LCPI146_12]
        xor edi, edi
        mov esi, 5
        call rs_gen_func_perlin
        mov rcx, qword[rs_gen_reg+16]
        mov eax, dword[rs_gen_reg]
        test eax, eax
        jle helio_LBB146_112
        movss xmm0, dword[rcx]
        lea rdx, [rax - 1]
        mov esi, eax
        and esi, 2147483646
        mov edi, 1
        movaps xmm1, xmm0
        jmp helio_LBB146_98
        align 16, 0x90
helio_LBB146_104:
        inc r14d
        add edi, eax
        cmp r14d, eax
        je helio_LBB146_105
helio_LBB146_98:
        test rdx, rdx
        je helio_LBB146_99
        mov r9d, edi
        xor r8d, r8d
        align 16, 0x90
helio_LBB146_101:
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
        jne helio_LBB146_101
        test al, 1
        je helio_LBB146_104
        jmp helio_LBB146_103
        align 16, 0x90
helio_LBB146_99:
        xor r8d, r8d
        test al, 1
        je helio_LBB146_104
helio_LBB146_103:
        mov r9d, r14d
        imul r9d, eax
        add r9d, r8d
        movsxd r8, r9d
        movss xmm2, dword[rcx + 4*r8]
        maxss xmm1, xmm2
        minss xmm0, xmm2
        jmp helio_LBB146_104
helio_LBB146_105:
        subss xmm1, xmm0
        movss xmm2, dword[helio_LCPI146_0]
        divss xmm2, xmm1
        mov esi, eax
        and esi, 2147483646
        xor edi, edi
        mov r8d, 1
        xorps xmm1, xmm1
        jmp helio_LBB146_106
        align 16, 0x90
helio_LBB146_111:
        inc edi
        add r8d, eax
        cmp edi, eax
        je helio_LBB146_112
helio_LBB146_106:
        mov r9d, 0
        test rdx, rdx
        je helio_LBB146_109
        mov r10d, r8d
        xor r9d, r9d
        align 16, 0x90
helio_LBB146_108:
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
        jne helio_LBB146_108
helio_LBB146_109:
        test al, 1
        je helio_LBB146_111
        mov r10d, edi
        imul r10d, eax
        add r10d, r9d
        movsxd r9, r10d
        movss xmm3, dword[rcx + 4*r9]
        subss xmm3, xmm0
        mulss xmm3, xmm2
        addss xmm3, xmm1
        movss dword[rcx + 4*r9], xmm3
        jmp helio_LBB146_111
helio_LBB146_112:
        movsxd rdx, dword[rs_gen_reg+4]
        test rdx, rdx
        jle helio_LBB146_127
        mov rsi, rdx
        dec rsi
        je helio_LBB146_114
        mov r8d, edx
        and r8d, 2147483646
        xor edi, edi
        movsd xmm0, qword[helio_LCPI146_13]
        movss xmm3, dword[helio_LCPI146_5]
        align 16, 0x90
helio_LBB146_116:
        mov r9, rdi
        sar r9, 30
        movss xmm1, dword[rcx + r9]
        cvtss2sd xmm1, xmm1
        mulsd xmm1, xmm0
        cvtsd2ss xmm1, xmm1
        movss xmm2, dword[rcx + r9 + 4]
        cvttps2dq xmm1, xmm1
        cvtdq2ps xmm1, xmm1
        mulss xmm1, xmm3
        movss dword[rcx + r9], xmm1
        xorps xmm1, xmm1
        cvtss2sd xmm1, xmm2
        mulsd xmm1, xmm0
        cvtsd2ss xmm1, xmm1
        cvttps2dq xmm1, xmm1
        cvtdq2ps xmm1, xmm1
        mulss xmm1, xmm3
        movss dword[rcx + r9 + 4], xmm1
        add rdi, rbx
        add r8, -2
        jne helio_LBB146_116
        sar rdi, 30
        test dl, 1
        je helio_LBB146_120
helio_LBB146_119:
        movss xmm0, dword[rcx + rdi]
        cvtss2sd xmm0, xmm0
        mulsd xmm0, qword[helio_LCPI146_13]
        cvtsd2ss xmm0, xmm0
        cvttps2dq xmm0, xmm0
        cvtdq2ps xmm0, xmm0
        mulss xmm0, dword[helio_LCPI146_5]
        movss dword[rcx + rdi], xmm0
helio_LBB146_120:
        test rsi, rsi
        je helio_LBB146_121
        mov edi, edx
        and edi, 2147483646
        xor esi, esi
        movss xmm0, dword[helio_LCPI146_14]
        movss xmm1, dword[helio_LCPI146_15]
        align 16, 0x90
helio_LBB146_123:
        mov r8, rsi
        sar r8, 30
        movss xmm2, dword[rcx + r8]
        mulss xmm2, xmm0
        addss xmm2, xmm1
        movss dword[rcx + r8], xmm2
        movss xmm2, dword[rcx + r8 + 4]
        mulss xmm2, xmm0
        addss xmm2, xmm1
        movss dword[rcx + r8 + 4], xmm2
        add rsi, rbx
        add rdi, -2
        jne helio_LBB146_123
        sar rsi, 30
        test dl, 1
        je helio_LBB146_127
helio_LBB146_126:
        movss xmm0, dword[rcx + rsi]
        mulss xmm0, dword[helio_LCPI146_14]
        addss xmm0, dword[helio_LCPI146_15]
        movss dword[rcx + rsi], xmm0
helio_LBB146_127:
        test eax, eax
        jle helio_LBB146_141
        mov rcx, qword[rs_gen_reg+16]
        mov esi, dword[rs_gen_reg+4]
        mov edi, eax
        and edi, 3
        mov r8d, eax
        and r8d, 2147483644
        xor r9d, r9d
        jmp helio_LBB146_129
        align 16, 0x90
helio_LBB146_134:
        inc r9d
        add rsi, rax
        cmp r9d, eax
        je helio_LBB146_135
helio_LBB146_129:
        xor r10d, r10d
        cmp eax, 4
        jb helio_LBB146_131
        align 16, 0x90
helio_LBB146_130:
        lea r11d, [rsi + r10]
        movsxd r11, r11d
        mov dword[rcx + 4*r11], 1065353216
        lea r11d, [rsi + r10]
        inc r11d
        movsxd r11, r11d
        mov dword[rcx + 4*r11], 1065353216
        lea r11d, [rsi + r10 + 2]
        movsxd r11, r11d
        mov dword[rcx + 4*r11], 1065353216
        lea r11d, [rsi + r10]
        add r11d, 3
        movsxd r11, r11d
        mov dword[rcx + 4*r11], 1065353216
        add r10, 4
        cmp r8, r10
        jne helio_LBB146_130
helio_LBB146_131:
        test rdi, rdi
        je helio_LBB146_134
        add r10d, esi
        mov r11, rdi
        align 16, 0x90
helio_LBB146_133:
        movsxd r10, r10d
        mov dword[rcx + 4*r10], 1065353216
        inc r10d
        dec r11
        jne helio_LBB146_133
        jmp helio_LBB146_134
helio_LBB146_135:
        mov rsi, qword[rs_gen_reg+16]
        mov edi, dword[rs_gen_reg+4]
        xor r8d, r8d
        movsd xmm0, qword[helio_LCPI146_16]
        jmp helio_LBB146_136
        align 16, 0x90
helio_LBB146_140:
        inc r8d
        add rdi, rax
        cmp r8d, eax
        je helio_LBB146_141
helio_LBB146_136:
        mov ecx, r8d
        not cl
        and cl, 7
        mov r9d, 1
        shl r9d, cl
        mov ecx, r8d
        shr ecx, 3
        xor r10d, r10d
        xor r11d, r11d
        jmp helio_LBB146_137
        align 16, 0x90
helio_LBB146_139:
        lea r14d, [rdi + r11]
        movsxd r14, r14d
        movss xmm2, dword[rsi + 4*r14]
        cvtss2sd xmm2, xmm2
        mulsd xmm2, xmm1
        xorps xmm1, xmm1
        cvtsd2ss xmm1, xmm2
        movss dword[rsi + 4*r14], xmm1
        inc r11
        add r10d, eax
        cmp rax, r11
        je helio_LBB146_140
helio_LBB146_137:
        lea r14d, [r10 + 7]
        test r10d, r10d
        cmovns r14d, r10d
        sar r14d, 3
        add r14d, ecx
        movsxd r14, r14d
        movzx r14d, byte[rbp + r14 - 80]
        xorps xmm1, xmm1
        test r9d, r14d
        je helio_LBB146_139
        movaps xmm1, xmm0
        jmp helio_LBB146_139
helio_LBB146_141:
        test edx, edx
        jle helio_LBB146_144
        xor eax, eax
        movss xmm0, dword[helio_LCPI146_17]
        movss xmm1, dword[helio_LCPI146_18]
        movss xmm2, dword[helio_LCPI146_19]
        movss xmm3, dword[helio_LCPI146_3]
        xor ecx, ecx
        align 16, 0x90
helio_LBB146_143:
        mov rdx, qword[rs_gen_reg+16]
        movss xmm4, dword[rdx + rax]
        mov rsi, qword[rs_gen_reg+24]
        movsxd rdx, eax
        movzx edi, byte[rsi + rdx]
        xorps xmm5, xmm5
        cvtsi2ss xmm5, edi
        mulss xmm4, xmm0
        addss xmm5, xmm4
        cvttss2si edi, xmm5
        mov byte[rsi + rdx], dil
        mov rsi, qword[rs_gen_reg+16]
        movss xmm4, dword[rsi + rax]
        mov rsi, qword[rs_gen_reg+24]
        movzx edi, byte[rsi + rdx + 1]
        xorps xmm5, xmm5
        cvtsi2ss xmm5, edi
        mulss xmm4, xmm1
        addss xmm5, xmm4
        cvttss2si edi, xmm5
        mov byte[rsi + rdx + 1], dil
        mov rsi, qword[rs_gen_reg+16]
        movss xmm4, dword[rsi + rax]
        mov rsi, qword[rs_gen_reg+24]
        movzx edi, byte[rsi + rdx + 2]
        xorps xmm5, xmm5
        cvtsi2ss xmm5, edi
        mulss xmm4, xmm2
        addss xmm5, xmm4
        cvttss2si edi, xmm5
        mov byte[rsi + rdx + 2], dil
        mov rsi, qword[rs_gen_reg+16]
        mov edi, dword[rs_gen_reg+4]
        add edi, ecx
        movsxd rdi, edi
        movss xmm4, dword[rsi + 4*rdi]
        mulss xmm4, xmm3
        mov rsi, qword[rs_gen_reg+24]
        movzx edi, byte[rsi + rdx + 3]
        xorps xmm5, xmm5
        cvtsi2ss xmm5, edi
        addss xmm5, xmm4
        cvttss2si edi, xmm5
        mov byte[rsi + rdx + 3], dil
        inc rcx
        movsxd rdx, dword[rs_gen_reg+4]
        add rax, 4
        cmp rcx, rdx
        jl helio_LBB146_143
helio_LBB146_144:
        mov rdi, qword[game+120]
        mov rsi, qword[rs_gen_reg+24]
        mov edx, 256
        call memcpy
        mov rax, qword[rs_gen_reg+16]
        test rax, rax
        je helio_LBB146_146
        mov dword[rax - 4], 0
helio_LBB146_146:
        mov rax, qword[rs_gen_reg+24]
        test rax, rax
        je helio_LBB146_148
        mov dword[rax - 4], 0
helio_LBB146_148:
        mov qword[game+128], r12
        mov dword[game+136], 8
        mov edi, 256
        call malloc
        mov qword[game+144], rax
        mov dword[rs_gen_reg+8], 2
        mov qword[rs_gen_reg], r13
        mov edi, 512
        call malloc
        mov qword[rs_gen_reg+16], rax
        mov edi, 256
        call malloc
        mov qword[rs_gen_reg+24], rax
        cmp dword[rs_gen_reg+4], 0
        jle helio_LBB146_151
        xor eax, eax
        xor ecx, ecx
        align 16, 0x90
helio_LBB146_150:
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
        jl helio_LBB146_150
helio_LBB146_151:
        xor r14d, r14d
        movss xmm0, dword[helio_LCPI146_4]
        movss xmm1, dword[helio_LCPI146_5]
        movss xmm2, dword[helio_LCPI146_6]
        xor edi, edi
        mov esi, 5
        call rs_gen_func_perlin
        mov rcx, qword[rs_gen_reg+16]
        mov eax, dword[rs_gen_reg]
        test eax, eax
        jle helio_LBB146_167
        movss xmm0, dword[rcx]
        lea rdx, [rax - 1]
        mov esi, eax
        and esi, 2147483646
        mov edi, 1
        movaps xmm1, xmm0
        jmp helio_LBB146_153
        align 16, 0x90
helio_LBB146_159:
        inc r14d
        add edi, eax
        cmp r14d, eax
        je helio_LBB146_160
helio_LBB146_153:
        test rdx, rdx
        je helio_LBB146_154
        mov r9d, edi
        xor r8d, r8d
        align 16, 0x90
helio_LBB146_156:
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
        jne helio_LBB146_156
        test al, 1
        je helio_LBB146_159
        jmp helio_LBB146_158
        align 16, 0x90
helio_LBB146_154:
        xor r8d, r8d
        test al, 1
        je helio_LBB146_159
helio_LBB146_158:
        mov r9d, r14d
        imul r9d, eax
        add r9d, r8d
        movsxd r8, r9d
        movss xmm2, dword[rcx + 4*r8]
        maxss xmm1, xmm2
        minss xmm0, xmm2
        jmp helio_LBB146_159
helio_LBB146_160:
        subss xmm1, xmm0
        movss xmm2, dword[helio_LCPI146_0]
        divss xmm2, xmm1
        mov esi, eax
        and esi, 2147483646
        xor edi, edi
        mov r8d, 1
        xorps xmm1, xmm1
        jmp helio_LBB146_161
        align 16, 0x90
helio_LBB146_166:
        inc edi
        add r8d, eax
        cmp edi, eax
        je helio_LBB146_167
helio_LBB146_161:
        mov r9d, 0
        test rdx, rdx
        je helio_LBB146_164
        mov r10d, r8d
        xor r9d, r9d
        align 16, 0x90
helio_LBB146_163:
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
        jne helio_LBB146_163
helio_LBB146_164:
        test al, 1
        je helio_LBB146_166
        mov r10d, edi
        imul r10d, eax
        add r10d, r9d
        movsxd r9, r10d
        movss xmm3, dword[rcx + 4*r9]
        subss xmm3, xmm0
        mulss xmm3, xmm2
        addss xmm3, xmm1
        movss dword[rcx + 4*r9], xmm3
        jmp helio_LBB146_166
helio_LBB146_167:
        movsxd rdx, dword[rs_gen_reg+4]
        test rdx, rdx
        jle helio_LBB146_182
        mov rsi, rdx
        dec rsi
        je helio_LBB146_169
        mov r8d, edx
        and r8d, 2147483646
        xor edi, edi
        movsd xmm0, qword[helio_LCPI146_13]
        movss xmm3, dword[helio_LCPI146_5]
        align 16, 0x90
helio_LBB146_171:
        mov r9, rdi
        sar r9, 30
        movss xmm1, dword[rcx + r9]
        cvtss2sd xmm1, xmm1
        mulsd xmm1, xmm0
        cvtsd2ss xmm1, xmm1
        movss xmm2, dword[rcx + r9 + 4]
        cvttps2dq xmm1, xmm1
        cvtdq2ps xmm1, xmm1
        mulss xmm1, xmm3
        movss dword[rcx + r9], xmm1
        xorps xmm1, xmm1
        cvtss2sd xmm1, xmm2
        mulsd xmm1, xmm0
        cvtsd2ss xmm1, xmm1
        cvttps2dq xmm1, xmm1
        cvtdq2ps xmm1, xmm1
        mulss xmm1, xmm3
        movss dword[rcx + r9 + 4], xmm1
        add rdi, rbx
        add r8, -2
        jne helio_LBB146_171
        sar rdi, 30
        test dl, 1
        je helio_LBB146_175
helio_LBB146_174:
        movss xmm0, dword[rcx + rdi]
        cvtss2sd xmm0, xmm0
        mulsd xmm0, qword[helio_LCPI146_13]
        cvtsd2ss xmm0, xmm0
        cvttps2dq xmm0, xmm0
        cvtdq2ps xmm0, xmm0
        mulss xmm0, dword[helio_LCPI146_5]
        movss dword[rcx + rdi], xmm0
helio_LBB146_175:
        test rsi, rsi
        je helio_LBB146_176
        mov edi, edx
        and edi, 2147483646
        xor esi, esi
        movss xmm0, dword[helio_LCPI146_20]
        movss xmm1, dword[helio_LCPI146_21]
        align 16, 0x90
helio_LBB146_178:
        mov r8, rsi
        sar r8, 30
        movss xmm2, dword[rcx + r8]
        mulss xmm2, xmm0
        addss xmm2, xmm1
        movss dword[rcx + r8], xmm2
        movss xmm2, dword[rcx + r8 + 4]
        mulss xmm2, xmm0
        addss xmm2, xmm1
        movss dword[rcx + r8 + 4], xmm2
        add rsi, rbx
        add rdi, -2
        jne helio_LBB146_178
        sar rsi, 30
        test dl, 1
        je helio_LBB146_182
helio_LBB146_181:
        movss xmm0, dword[rcx + rsi]
        mulss xmm0, dword[helio_LCPI146_20]
        addss xmm0, dword[helio_LCPI146_21]
        movss dword[rcx + rsi], xmm0
helio_LBB146_182:
        test eax, eax
        jle helio_LBB146_196
        mov rcx, qword[rs_gen_reg+16]
        mov esi, dword[rs_gen_reg+4]
        mov edi, eax
        and edi, 3
        mov r8d, eax
        and r8d, 2147483644
        xor r9d, r9d
        jmp helio_LBB146_184
        align 16, 0x90
helio_LBB146_189:
        inc r9d
        add rsi, rax
        cmp r9d, eax
        je helio_LBB146_190
helio_LBB146_184:
        xor r10d, r10d
        cmp eax, 4
        jb helio_LBB146_186
        align 16, 0x90
helio_LBB146_185:
        lea r11d, [rsi + r10]
        movsxd r11, r11d
        mov dword[rcx + 4*r11], 1065353216
        lea r11d, [rsi + r10]
        inc r11d
        movsxd r11, r11d
        mov dword[rcx + 4*r11], 1065353216
        lea r11d, [rsi + r10 + 2]
        movsxd r11, r11d
        mov dword[rcx + 4*r11], 1065353216
        lea r11d, [rsi + r10]
        add r11d, 3
        movsxd r11, r11d
        mov dword[rcx + 4*r11], 1065353216
        add r10, 4
        cmp r8, r10
        jne helio_LBB146_185
helio_LBB146_186:
        test rdi, rdi
        je helio_LBB146_189
        add r10d, esi
        mov r11, rdi
        align 16, 0x90
helio_LBB146_188:
        movsxd r10, r10d
        mov dword[rcx + 4*r10], 1065353216
        inc r10d
        dec r11
        jne helio_LBB146_188
        jmp helio_LBB146_189
helio_LBB146_190:
        mov rsi, qword[rs_gen_reg+16]
        mov edi, dword[rs_gen_reg+4]
        xor r8d, r8d
        movsd xmm0, qword[helio_LCPI146_16]
        jmp helio_LBB146_191
        align 16, 0x90
helio_LBB146_195:
        inc r8d
        add rdi, rax
        cmp r8d, eax
        je helio_LBB146_196
helio_LBB146_191:
        mov ecx, r8d
        not cl
        and cl, 7
        mov r9d, 1
        shl r9d, cl
        mov ecx, r8d
        shr ecx, 3
        xor r10d, r10d
        xor r11d, r11d
        jmp helio_LBB146_192
        align 16, 0x90
helio_LBB146_194:
        lea r14d, [rdi + r11]
        movsxd r14, r14d
        movss xmm2, dword[rsi + 4*r14]
        cvtss2sd xmm2, xmm2
        mulsd xmm2, xmm1
        xorps xmm1, xmm1
        cvtsd2ss xmm1, xmm2
        movss dword[rsi + 4*r14], xmm1
        inc r11
        add r10d, eax
        cmp rax, r11
        je helio_LBB146_195
helio_LBB146_192:
        lea r14d, [r10 + 7]
        test r10d, r10d
        cmovns r14d, r10d
        sar r14d, 3
        add r14d, ecx
        movsxd r14, r14d
        movzx r14d, byte[rbp + r14 - 64]
        xorps xmm1, xmm1
        test r9d, r14d
        je helio_LBB146_194
        movaps xmm1, xmm0
        jmp helio_LBB146_194
helio_LBB146_196:
        test edx, edx
        jle helio_LBB146_199
        xor eax, eax
        movss xmm0, dword[helio_LCPI146_22]
        movss xmm1, dword[helio_LCPI146_23]
        movss xmm2, dword[helio_LCPI146_3]
        xor ecx, ecx
        align 16, 0x90
helio_LBB146_198:
        mov rdx, qword[rs_gen_reg+16]
        movss xmm3, dword[rdx + rax]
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
        movss xmm3, dword[rsi + rax]
        mov rsi, qword[rs_gen_reg+24]
        movzx edi, byte[rsi + rdx + 1]
        xorps xmm4, xmm4
        cvtsi2ss xmm4, edi
        mulss xmm3, xmm1
        addss xmm4, xmm3
        cvttss2si edi, xmm4
        mov byte[rsi + rdx + 1], dil
        mov rsi, qword[rs_gen_reg+16]
        movss xmm3, dword[rsi + rax]
        mov rsi, qword[rs_gen_reg+24]
        movzx edi, byte[rsi + rdx + 2]
        xorps xmm4, xmm4
        cvtsi2ss xmm4, edi
        mulss xmm3, xmm1
        addss xmm4, xmm3
        cvttss2si edi, xmm4
        mov byte[rsi + rdx + 2], dil
        mov rsi, qword[rs_gen_reg+16]
        mov edi, dword[rs_gen_reg+4]
        add edi, ecx
        movsxd rdi, edi
        movss xmm3, dword[rsi + 4*rdi]
        mulss xmm3, xmm2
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
        jl helio_LBB146_198
helio_LBB146_199:
        mov rdi, qword[game+144]
        mov rsi, qword[rs_gen_reg+24]
        mov edx, 256
        call memcpy
        mov rax, qword[rs_gen_reg+16]
        test rax, rax
        je helio_LBB146_201
        mov dword[rax - 4], 0
helio_LBB146_201:
        mov rax, qword[rs_gen_reg+24]
        test rax, rax
        je helio_LBB146_203
        mov dword[rax - 4], 0
helio_LBB146_203:
        mov qword[game+152], r12
        mov dword[game+160], 8
        mov edi, 256
        call malloc
        mov qword[game+168], rax
        mov dword[rs_gen_reg+8], 2
        mov qword[rs_gen_reg], r13
        mov edi, 512
        call malloc
        mov qword[rs_gen_reg+16], rax
        mov edi, 256
        call malloc
        mov qword[rs_gen_reg+24], rax
        cmp dword[rs_gen_reg+4], 0
        jle helio_LBB146_206
        xor eax, eax
        xor ecx, ecx
        align 16, 0x90
helio_LBB146_205:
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
        jl helio_LBB146_205
helio_LBB146_206:
        xor r14d, r14d
        movss xmm0, dword[helio_LCPI146_4]
        movss xmm1, dword[helio_LCPI146_5]
        movss xmm2, dword[helio_LCPI146_12]
        xor edi, edi
        mov esi, 5
        call rs_gen_func_perlin
        mov rcx, qword[rs_gen_reg+16]
        mov eax, dword[rs_gen_reg]
        test eax, eax
        jle helio_LBB146_222
        movss xmm0, dword[rcx]
        lea rdx, [rax - 1]
        mov esi, eax
        and esi, 2147483646
        mov edi, 1
        movaps xmm1, xmm0
        jmp helio_LBB146_208
        align 16, 0x90
helio_LBB146_214:
        inc r14d
        add edi, eax
        cmp r14d, eax
        je helio_LBB146_215
helio_LBB146_208:
        test rdx, rdx
        je helio_LBB146_209
        mov r9d, edi
        xor r8d, r8d
        align 16, 0x90
helio_LBB146_211:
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
        jne helio_LBB146_211
        test al, 1
        je helio_LBB146_214
        jmp helio_LBB146_213
        align 16, 0x90
helio_LBB146_209:
        xor r8d, r8d
        test al, 1
        je helio_LBB146_214
helio_LBB146_213:
        mov r9d, r14d
        imul r9d, eax
        add r9d, r8d
        movsxd r8, r9d
        movss xmm2, dword[rcx + 4*r8]
        maxss xmm1, xmm2
        minss xmm0, xmm2
        jmp helio_LBB146_214
helio_LBB146_215:
        subss xmm1, xmm0
        movss xmm2, dword[helio_LCPI146_0]
        divss xmm2, xmm1
        mov esi, eax
        and esi, 2147483646
        xor edi, edi
        mov r8d, 1
        xorps xmm1, xmm1
        jmp helio_LBB146_216
        align 16, 0x90
helio_LBB146_221:
        inc edi
        add r8d, eax
        cmp edi, eax
        je helio_LBB146_222
helio_LBB146_216:
        mov r9d, 0
        test rdx, rdx
        je helio_LBB146_219
        mov r10d, r8d
        xor r9d, r9d
        align 16, 0x90
helio_LBB146_218:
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
        jne helio_LBB146_218
helio_LBB146_219:
        test al, 1
        je helio_LBB146_221
        mov r10d, edi
        imul r10d, eax
        add r10d, r9d
        movsxd r9, r10d
        movss xmm3, dword[rcx + 4*r9]
        subss xmm3, xmm0
        mulss xmm3, xmm2
        addss xmm3, xmm1
        movss dword[rcx + 4*r9], xmm3
        jmp helio_LBB146_221
helio_LBB146_222:
        movsxd rdx, dword[rs_gen_reg+4]
        test rdx, rdx
        jle helio_LBB146_237
        mov rsi, rdx
        dec rsi
        je helio_LBB146_224
        mov r8d, edx
        and r8d, 2147483646
        xor edi, edi
        movsd xmm0, qword[helio_LCPI146_13]
        movss xmm3, dword[helio_LCPI146_5]
        align 16, 0x90
helio_LBB146_226:
        mov r9, rdi
        sar r9, 30
        movss xmm1, dword[rcx + r9]
        cvtss2sd xmm1, xmm1
        mulsd xmm1, xmm0
        cvtsd2ss xmm1, xmm1
        movss xmm2, dword[rcx + r9 + 4]
        cvttps2dq xmm1, xmm1
        cvtdq2ps xmm1, xmm1
        mulss xmm1, xmm3
        movss dword[rcx + r9], xmm1
        xorps xmm1, xmm1
        cvtss2sd xmm1, xmm2
        mulsd xmm1, xmm0
        cvtsd2ss xmm1, xmm1
        cvttps2dq xmm1, xmm1
        cvtdq2ps xmm1, xmm1
        mulss xmm1, xmm3
        movss dword[rcx + r9 + 4], xmm1
        add rdi, rbx
        add r8, -2
        jne helio_LBB146_226
        sar rdi, 30
        test dl, 1
        je helio_LBB146_230
helio_LBB146_229:
        movss xmm0, dword[rcx + rdi]
        cvtss2sd xmm0, xmm0
        mulsd xmm0, qword[helio_LCPI146_13]
        cvtsd2ss xmm0, xmm0
        cvttps2dq xmm0, xmm0
        cvtdq2ps xmm0, xmm0
        mulss xmm0, dword[helio_LCPI146_5]
        movss dword[rcx + rdi], xmm0
helio_LBB146_230:
        test rsi, rsi
        je helio_LBB146_231
        mov edi, edx
        and edi, 2147483646
        xor esi, esi
        movss xmm0, dword[helio_LCPI146_14]
        movss xmm1, dword[helio_LCPI146_15]
        align 16, 0x90
helio_LBB146_233:
        mov r8, rsi
        sar r8, 30
        movss xmm2, dword[rcx + r8]
        mulss xmm2, xmm0
        addss xmm2, xmm1
        movss dword[rcx + r8], xmm2
        movss xmm2, dword[rcx + r8 + 4]
        mulss xmm2, xmm0
        addss xmm2, xmm1
        movss dword[rcx + r8 + 4], xmm2
        add rsi, rbx
        add rdi, -2
        jne helio_LBB146_233
        sar rsi, 30
        test dl, 1
        je helio_LBB146_237
helio_LBB146_236:
        movss xmm0, dword[rcx + rsi]
        mulss xmm0, dword[helio_LCPI146_14]
        addss xmm0, dword[helio_LCPI146_15]
        movss dword[rcx + rsi], xmm0
helio_LBB146_237:
        test eax, eax
        jle helio_LBB146_251
        mov rcx, qword[rs_gen_reg+16]
        mov esi, dword[rs_gen_reg+4]
        mov edi, eax
        and edi, 3
        mov r8d, eax
        and r8d, 2147483644
        xor r9d, r9d
        jmp helio_LBB146_239
        align 16, 0x90
helio_LBB146_244:
        inc r9d
        add rsi, rax
        cmp r9d, eax
        je helio_LBB146_245
helio_LBB146_239:
        xor r10d, r10d
        cmp eax, 4
        jb helio_LBB146_241
        align 16, 0x90
helio_LBB146_240:
        lea r11d, [rsi + r10]
        movsxd r11, r11d
        mov dword[rcx + 4*r11], 1065353216
        lea r11d, [rsi + r10]
        inc r11d
        movsxd r11, r11d
        mov dword[rcx + 4*r11], 1065353216
        lea r11d, [rsi + r10 + 2]
        movsxd r11, r11d
        mov dword[rcx + 4*r11], 1065353216
        lea r11d, [rsi + r10]
        add r11d, 3
        movsxd r11, r11d
        mov dword[rcx + 4*r11], 1065353216
        add r10, 4
        cmp r8, r10
        jne helio_LBB146_240
helio_LBB146_241:
        test rdi, rdi
        je helio_LBB146_244
        add r10d, esi
        mov r11, rdi
        align 16, 0x90
helio_LBB146_243:
        movsxd r10, r10d
        mov dword[rcx + 4*r10], 1065353216
        inc r10d
        dec r11
        jne helio_LBB146_243
        jmp helio_LBB146_244
helio_LBB146_245:
        mov rsi, qword[rs_gen_reg+16]
        mov edi, dword[rs_gen_reg+4]
        xor r8d, r8d
        movsd xmm0, qword[helio_LCPI146_16]
        jmp helio_LBB146_246
        align 16, 0x90
helio_LBB146_250:
        inc r8d
        add rdi, rax
        cmp r8d, eax
        je helio_LBB146_251
helio_LBB146_246:
        mov ecx, r8d
        not cl
        and cl, 7
        mov r9d, 1
        shl r9d, cl
        mov ecx, r8d
        shr ecx, 3
        xor r10d, r10d
        xor r11d, r11d
        jmp helio_LBB146_247
        align 16, 0x90
helio_LBB146_249:
        lea r14d, [rdi + r11]
        movsxd r14, r14d
        movss xmm2, dword[rsi + 4*r14]
        cvtss2sd xmm2, xmm2
        mulsd xmm2, xmm1
        xorps xmm1, xmm1
        cvtsd2ss xmm1, xmm2
        movss dword[rsi + 4*r14], xmm1
        inc r11
        add r10d, eax
        cmp rax, r11
        je helio_LBB146_250
helio_LBB146_247:
        lea r14d, [r10 + 7]
        test r10d, r10d
        cmovns r14d, r10d
        sar r14d, 3
        add r14d, ecx
        movsxd r14, r14d
        movzx r14d, byte[rbp + r14 - 72]
        xorps xmm1, xmm1
        test r9d, r14d
        je helio_LBB146_249
        movaps xmm1, xmm0
        jmp helio_LBB146_249
helio_LBB146_251:
        test edx, edx
        jle helio_LBB146_254
        xor eax, eax
        movss xmm0, dword[helio_LCPI146_17]
        movss xmm1, dword[helio_LCPI146_18]
        movss xmm2, dword[helio_LCPI146_19]
        movss xmm3, dword[helio_LCPI146_3]
        xor ecx, ecx
        align 16, 0x90
helio_LBB146_253:
        mov rdx, qword[rs_gen_reg+16]
        movss xmm4, dword[rdx + rax]
        mov rsi, qword[rs_gen_reg+24]
        movsxd rdx, eax
        movzx edi, byte[rsi + rdx]
        xorps xmm5, xmm5
        cvtsi2ss xmm5, edi
        mulss xmm4, xmm0
        addss xmm5, xmm4
        cvttss2si edi, xmm5
        mov byte[rsi + rdx], dil
        mov rsi, qword[rs_gen_reg+16]
        movss xmm4, dword[rsi + rax]
        mov rsi, qword[rs_gen_reg+24]
        movzx edi, byte[rsi + rdx + 1]
        xorps xmm5, xmm5
        cvtsi2ss xmm5, edi
        mulss xmm4, xmm1
        addss xmm5, xmm4
        cvttss2si edi, xmm5
        mov byte[rsi + rdx + 1], dil
        mov rsi, qword[rs_gen_reg+16]
        movss xmm4, dword[rsi + rax]
        mov rsi, qword[rs_gen_reg+24]
        movzx edi, byte[rsi + rdx + 2]
        xorps xmm5, xmm5
        cvtsi2ss xmm5, edi
        mulss xmm4, xmm2
        addss xmm5, xmm4
        cvttss2si edi, xmm5
        mov byte[rsi + rdx + 2], dil
        mov rsi, qword[rs_gen_reg+16]
        mov edi, dword[rs_gen_reg+4]
        add edi, ecx
        movsxd rdi, edi
        movss xmm4, dword[rsi + 4*rdi]
        mulss xmm4, xmm3
        mov rsi, qword[rs_gen_reg+24]
        movzx edi, byte[rsi + rdx + 3]
        xorps xmm5, xmm5
        cvtsi2ss xmm5, edi
        addss xmm5, xmm4
        cvttss2si edi, xmm5
        mov byte[rsi + rdx + 3], dil
        inc rcx
        movsxd rdx, dword[rs_gen_reg+4]
        add rax, 4
        cmp rcx, rdx
        jl helio_LBB146_253
helio_LBB146_254:
        mov rdi, qword[game+168]
        mov rsi, qword[rs_gen_reg+24]
        mov edx, 256
        call memcpy
        mov rax, qword[rs_gen_reg+16]
        test rax, rax
        je helio_LBB146_256
        mov dword[rax - 4], 0
helio_LBB146_256:
        mov rax, qword[rs_gen_reg+24]
        test rax, rax
        je helio_LBB146_258
        mov dword[rax - 4], 0
helio_LBB146_258:
        mov qword[game+176], r12
        mov dword[game+184], 8
        mov edi, 256
        call malloc
        mov qword[game+192], rax
        mov dword[rs_gen_reg+8], 2
        mov qword[rs_gen_reg], r13
        mov edi, 512
        call malloc
        mov qword[rs_gen_reg+16], rax
        mov edi, 256
        call malloc
        mov qword[rs_gen_reg+24], rax
        cmp dword[rs_gen_reg+4], 0
        jle helio_LBB146_261
        xor eax, eax
        xor ecx, ecx
        align 16, 0x90
helio_LBB146_260:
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
        jl helio_LBB146_260
helio_LBB146_261:
        xor r14d, r14d
        movss xmm0, dword[helio_LCPI146_4]
        movss xmm1, dword[helio_LCPI146_5]
        movss xmm2, dword[helio_LCPI146_6]
        xor edi, edi
        mov esi, 5
        call rs_gen_func_perlin
        mov rcx, qword[rs_gen_reg+16]
        mov eax, dword[rs_gen_reg]
        test eax, eax
        jle helio_LBB146_277
        movss xmm0, dword[rcx]
        lea rdx, [rax - 1]
        mov esi, eax
        and esi, 2147483646
        mov edi, 1
        movaps xmm1, xmm0
        jmp helio_LBB146_263
        align 16, 0x90
helio_LBB146_269:
        inc r14d
        add edi, eax
        cmp r14d, eax
        je helio_LBB146_270
helio_LBB146_263:
        test rdx, rdx
        je helio_LBB146_264
        mov r9d, edi
        xor r8d, r8d
        align 16, 0x90
helio_LBB146_266:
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
        jne helio_LBB146_266
        test al, 1
        je helio_LBB146_269
        jmp helio_LBB146_268
        align 16, 0x90
helio_LBB146_264:
        xor r8d, r8d
        test al, 1
        je helio_LBB146_269
helio_LBB146_268:
        mov r9d, r14d
        imul r9d, eax
        add r9d, r8d
        movsxd r8, r9d
        movss xmm2, dword[rcx + 4*r8]
        maxss xmm1, xmm2
        minss xmm0, xmm2
        jmp helio_LBB146_269
helio_LBB146_270:
        subss xmm1, xmm0
        movss xmm2, dword[helio_LCPI146_0]
        divss xmm2, xmm1
        mov esi, eax
        and esi, 2147483646
        xor edi, edi
        mov r8d, 1
        xorps xmm1, xmm1
        jmp helio_LBB146_271
        align 16, 0x90
helio_LBB146_276:
        inc edi
        add r8d, eax
        cmp edi, eax
        je helio_LBB146_277
helio_LBB146_271:
        mov r9d, 0
        test rdx, rdx
        je helio_LBB146_274
        mov r10d, r8d
        xor r9d, r9d
        align 16, 0x90
helio_LBB146_273:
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
        jne helio_LBB146_273
helio_LBB146_274:
        test al, 1
        je helio_LBB146_276
        mov r10d, edi
        imul r10d, eax
        add r10d, r9d
        movsxd r9, r10d
        movss xmm3, dword[rcx + 4*r9]
        subss xmm3, xmm0
        mulss xmm3, xmm2
        addss xmm3, xmm1
        movss dword[rcx + 4*r9], xmm3
        jmp helio_LBB146_276
helio_LBB146_277:
        movsxd rdx, dword[rs_gen_reg+4]
        test rdx, rdx
        movss xmm3, dword[helio_LCPI146_5]
        jle helio_LBB146_292
        mov rsi, rdx
        dec rsi
        je helio_LBB146_279
        mov r8d, edx
        and r8d, 2147483646
        xor edi, edi
        movsd xmm0, qword[helio_LCPI146_13]
        align 16, 0x90
helio_LBB146_281:
        mov r9, rdi
        sar r9, 30
        movss xmm1, dword[rcx + r9]
        cvtss2sd xmm1, xmm1
        mulsd xmm1, xmm0
        cvtsd2ss xmm1, xmm1
        movss xmm2, dword[rcx + r9 + 4]
        cvttps2dq xmm1, xmm1
        cvtdq2ps xmm1, xmm1
        mulss xmm1, xmm3
        movss dword[rcx + r9], xmm1
        xorps xmm1, xmm1
        cvtss2sd xmm1, xmm2
        mulsd xmm1, xmm0
        cvtsd2ss xmm1, xmm1
        cvttps2dq xmm1, xmm1
        cvtdq2ps xmm1, xmm1
        mulss xmm1, xmm3
        movss dword[rcx + r9 + 4], xmm1
        add rdi, rbx
        add r8, -2
        jne helio_LBB146_281
        sar rdi, 30
        test dl, 1
        je helio_LBB146_285
helio_LBB146_284:
        movss xmm0, dword[rcx + rdi]
        cvtss2sd xmm0, xmm0
        mulsd xmm0, qword[helio_LCPI146_13]
        cvtsd2ss xmm0, xmm0
        cvttps2dq xmm0, xmm0
        cvtdq2ps xmm0, xmm0
        mulss xmm0, dword[helio_LCPI146_5]
        movss dword[rcx + rdi], xmm0
helio_LBB146_285:
        test rsi, rsi
        je helio_LBB146_286
        mov edi, edx
        and edi, 2147483646
        xor esi, esi
        movss xmm0, dword[helio_LCPI146_20]
        movss xmm1, dword[helio_LCPI146_21]
        align 16, 0x90
helio_LBB146_288:
        mov r8, rsi
        sar r8, 30
        movss xmm2, dword[rcx + r8]
        mulss xmm2, xmm0
        addss xmm2, xmm1
        movss dword[rcx + r8], xmm2
        movss xmm2, dword[rcx + r8 + 4]
        mulss xmm2, xmm0
        addss xmm2, xmm1
        movss dword[rcx + r8 + 4], xmm2
        add rsi, rbx
        add rdi, -2
        jne helio_LBB146_288
        sar rsi, 30
        test dl, 1
        je helio_LBB146_292
helio_LBB146_291:
        movss xmm0, dword[rcx + rsi]
        mulss xmm0, dword[helio_LCPI146_20]
        addss xmm0, dword[helio_LCPI146_21]
        movss dword[rcx + rsi], xmm0
helio_LBB146_292:
        test eax, eax
        jle helio_LBB146_306
        mov rcx, qword[rs_gen_reg+16]
        mov esi, dword[rs_gen_reg+4]
        mov edi, eax
        and edi, 3
        mov r8d, eax
        and r8d, 2147483644
        xor r9d, r9d
        jmp helio_LBB146_294
        align 16, 0x90
helio_LBB146_299:
        inc r9d
        add rsi, rax
        cmp r9d, eax
        je helio_LBB146_300
helio_LBB146_294:
        xor r10d, r10d
        cmp eax, 4
        jb helio_LBB146_296
        align 16, 0x90
helio_LBB146_295:
        lea r11d, [rsi + r10]
        movsxd r11, r11d
        mov dword[rcx + 4*r11], 1065353216
        lea r11d, [rsi + r10]
        inc r11d
        movsxd r11, r11d
        mov dword[rcx + 4*r11], 1065353216
        lea r11d, [rsi + r10 + 2]
        movsxd r11, r11d
        mov dword[rcx + 4*r11], 1065353216
        lea r11d, [rsi + r10]
        add r11d, 3
        movsxd r11, r11d
        mov dword[rcx + 4*r11], 1065353216
        add r10, 4
        cmp r8, r10
        jne helio_LBB146_295
helio_LBB146_296:
        test rdi, rdi
        je helio_LBB146_299
        add r10d, esi
        mov r11, rdi
        align 16, 0x90
helio_LBB146_298:
        movsxd r10, r10d
        mov dword[rcx + 4*r10], 1065353216
        inc r10d
        dec r11
        jne helio_LBB146_298
        jmp helio_LBB146_299
helio_LBB146_300:
        mov rsi, qword[rs_gen_reg+16]
        mov edi, dword[rs_gen_reg+4]
        xor r8d, r8d
        movsd xmm0, qword[helio_LCPI146_16]
        jmp helio_LBB146_301
        align 16, 0x90
helio_LBB146_305:
        inc r8d
        add rdi, rax
        cmp r8d, eax
        je helio_LBB146_306
helio_LBB146_301:
        mov ecx, r8d
        not cl
        and cl, 7
        mov r9d, 1
        shl r9d, cl
        mov ecx, r8d
        shr ecx, 3
        xor r10d, r10d
        xor r11d, r11d
        jmp helio_LBB146_302
        align 16, 0x90
helio_LBB146_304:
        lea r14d, [rdi + r11]
        movsxd r14, r14d
        movss xmm2, dword[rsi + 4*r14]
        cvtss2sd xmm2, xmm2
        mulsd xmm2, xmm1
        xorps xmm1, xmm1
        cvtsd2ss xmm1, xmm2
        movss dword[rsi + 4*r14], xmm1
        inc r11
        add r10d, eax
        cmp rax, r11
        je helio_LBB146_305
helio_LBB146_302:
        lea r14d, [r10 + 7]
        test r10d, r10d
        cmovns r14d, r10d
        sar r14d, 3
        add r14d, ecx
        movsxd r14, r14d
        movzx r14d, byte[rbp + r14 - 56]
        xorps xmm1, xmm1
        test r9d, r14d
        je helio_LBB146_304
        movaps xmm1, xmm0
        jmp helio_LBB146_304
helio_LBB146_306:
        test edx, edx
        jle helio_LBB146_309
        xor eax, eax
        movss xmm0, dword[helio_LCPI146_22]
        movss xmm1, dword[helio_LCPI146_23]
        movss xmm2, dword[helio_LCPI146_24]
        movss xmm3, dword[helio_LCPI146_3]
        xor ecx, ecx
        align 16, 0x90
helio_LBB146_308:
        mov rdx, qword[rs_gen_reg+16]
        movss xmm4, dword[rdx + rax]
        mov rsi, qword[rs_gen_reg+24]
        movsxd rdx, eax
        movzx edi, byte[rsi + rdx]
        xorps xmm5, xmm5
        cvtsi2ss xmm5, edi
        mulss xmm4, xmm0
        addss xmm5, xmm4
        cvttss2si edi, xmm5
        mov byte[rsi + rdx], dil
        mov rsi, qword[rs_gen_reg+16]
        movss xmm4, dword[rsi + rax]
        mov rsi, qword[rs_gen_reg+24]
        movzx edi, byte[rsi + rdx + 1]
        xorps xmm5, xmm5
        cvtsi2ss xmm5, edi
        mulss xmm4, xmm1
        addss xmm5, xmm4
        cvttss2si edi, xmm5
        mov byte[rsi + rdx + 1], dil
        mov rsi, qword[rs_gen_reg+16]
        movss xmm4, dword[rsi + rax]
        mov rsi, qword[rs_gen_reg+24]
        movzx edi, byte[rsi + rdx + 2]
        xorps xmm5, xmm5
        cvtsi2ss xmm5, edi
        mulss xmm4, xmm2
        addss xmm5, xmm4
        cvttss2si edi, xmm5
        mov byte[rsi + rdx + 2], dil
        mov rsi, qword[rs_gen_reg+16]
        mov edi, dword[rs_gen_reg+4]
        add edi, ecx
        movsxd rdi, edi
        movss xmm4, dword[rsi + 4*rdi]
        mulss xmm4, xmm3
        mov rsi, qword[rs_gen_reg+24]
        movzx edi, byte[rsi + rdx + 3]
        xorps xmm5, xmm5
        cvtsi2ss xmm5, edi
        addss xmm5, xmm4
        cvttss2si edi, xmm5
        mov byte[rsi + rdx + 3], dil
        inc rcx
        movsxd rdx, dword[rs_gen_reg+4]
        add rax, 4
        cmp rcx, rdx
        jl helio_LBB146_308
helio_LBB146_309:
        mov rdi, qword[game+192]
        mov rsi, qword[rs_gen_reg+24]
        mov edx, 256
        call memcpy
        mov rax, qword[rs_gen_reg+16]
        test rax, rax
        je helio_LBB146_311
        mov dword[rax - 4], 0
helio_LBB146_311:
        mov rax, qword[rs_gen_reg+24]
        test rax, rax
        je helio_LBB146_313
        mov dword[rax - 4], 0
helio_LBB146_313:
        mov qword[game+7496], r15
        mov dword[game+7504], 13
        mov edi, 16640
        call malloc
        mov qword[game+7512], rax
        mov ecx, 7
        movaps xmm0, dqword[helio_LCPI146_25]
        align 16, 0x90
helio_LBB146_314:
        movups dqword[rax + 4*rcx - 28], xmm0
        movups dqword[rax + 4*rcx - 12], xmm0
        add rcx, 8
        cmp rcx, 4167
        jne helio_LBB146_314
        mov dword[rs_gen_reg+8], 3
        mov rax, 4398046511136
        mov qword[rs_gen_reg], rax
        mov edi, 12288
        call malloc
        mov qword[rs_gen_reg+16], rax
        mov edi, 4096
        call malloc
        mov qword[rs_gen_reg+24], rax
        cmp dword[rs_gen_reg+4], 0
        jle helio_LBB146_318
        xor eax, eax
        xor ecx, ecx
        align 16, 0x90
helio_LBB146_317:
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
        jl helio_LBB146_317
helio_LBB146_318:
        mov r12, 4294967296
        xor r14d, r14d
        lea rax, [game]
        jmp helio_LBB146_319
        align 16, 0x90
helio_LBB146_459:
        lea r15, [game]
        mov rax, qword[rbp - 48]
        lea rax, [r15 + 8*rax]
        add rax, 200
        mov rdi, qword[rax + 16]
        mov rsi, qword[rs_gen_reg+24]
        mov edx, 4096
        call memcpy
        mov rax, r15
        inc r14
        cmp r14, 8
        je helio_LBB146_460
helio_LBB146_319:
        lea r13, [r14 + 2*r14]
        mov rcx, 137438953473
        mov qword[rax + 8*r13 + 200], rcx
        mov dword[rax + 8*r13 + 208], 32
        mov edi, 4096
        mov r15, rax
        call malloc
        mov qword[rbp - 48], r13
        mov qword[r15 + 8*r13 + 216], rax
        movsxd rax, dword[rs_gen_reg]
        test rax, rax
        jle helio_LBB146_329
        mov rcx, qword[rs_gen_reg+16]
        mov edx, eax
        and edx, 3
        mov esi, eax
        and esi, 2147483644
        mov edi, 3
        xor r8d, r8d
        xor r9d, r9d
        jmp helio_LBB146_321
        align 16, 0x90
helio_LBB146_328:
        inc r9d
        add edi, eax
        add r8d, eax
        cmp r9d, eax
        je helio_LBB146_329
helio_LBB146_321:
        cmp eax, 4
        jae helio_LBB146_323
        xor r10d, r10d
        jmp helio_LBB146_325
        align 16, 0x90
helio_LBB146_323:
        mov r11d, edi
        xor r10d, r10d
        align 16, 0x90
helio_LBB146_324:
        lea r13d, [r11 - 3]
        movsxd r13, r13d
        mov dword[rcx + 4*r13], 0
        lea r13d, [r11 - 2]
        movsxd r13, r13d
        mov dword[rcx + 4*r13], 0
        lea r13d, [r11 - 1]
        movsxd r13, r13d
        mov dword[rcx + 4*r13], 0
        movsxd r11, r11d
        mov dword[rcx + 4*r11], 0
        add r10, 4
        add r11d, 4
        cmp rsi, r10
        jne helio_LBB146_324
helio_LBB146_325:
        test rdx, rdx
        je helio_LBB146_328
        add r10d, r8d
        mov r11, rdx
        align 16, 0x90
helio_LBB146_327:
        movsxd r10, r10d
        mov dword[rcx + 4*r10], 0
        inc r10d
        dec r11
        jne helio_LBB146_327
        jmp helio_LBB146_328
        align 16, 0x90
helio_LBB146_329:
        mov rax, r14
        mov ecx, 3435973837
        imul rax, rcx
        shr rax, 34
        lea eax, [rax + 4*rax]
        mov ecx, r14d
        sub ecx, eax
        xorps xmm0, xmm0
        cvtsi2sd xmm0, ecx
        addsd xmm0, qword[helio_LCPI146_26]
        xorps xmm4, xmm4
        cvtsd2ss xmm4, xmm0
        xor edi, edi
        movss xmm0, dword[helio_LCPI146_5]
        movaps xmm1, xmm0
        movaps xmm2, xmm0
        movss xmm3, dword[helio_LCPI146_27]
        call rs_gen_func_radial
        lea eax, [r14 + 350]
        xorps xmm2, xmm2
        cvtsi2ss xmm2, eax
        mov edi, 2
        movss xmm0, dword[helio_LCPI146_28]
        mov esi, 4
        movss xmm1, dword[helio_LCPI146_5]
        call rs_gen_func_perlin
        mov rax, qword[rs_gen_reg+16]
        mov edx, dword[rs_gen_reg+4]
        lea ecx, [rdx + rdx]
        movsxd rsi, dword[rs_gen_reg]
        test rsi, rsi
        movsd xmm3, qword[helio_LCPI146_7]
        movss xmm4, dword[helio_LCPI146_8]
        xorps xmm5, xmm5
        jle helio_LBB146_345
        movsxd rdi, ecx
        movss xmm0, dword[rax + 4*rdi]
        lea rdi, [rsi - 1]
        mov r8d, esi
        and r8d, 2147483646
        xor r9d, r9d
        mov r10d, ecx
        movaps xmm1, xmm0
        jmp helio_LBB146_331
        align 16, 0x90
helio_LBB146_337:
        inc r9d
        add r10d, esi
        cmp r9d, esi
        je helio_LBB146_338
helio_LBB146_331:
        test rdi, rdi
        je helio_LBB146_332
        mov r13d, r10d
        xor r11d, r11d
        align 16, 0x90
helio_LBB146_334:
        movsxd r13, r13d
        movss xmm2, dword[rax + 4*r13]
        maxss xmm1, xmm2
        minss xmm0, xmm2
        lea r15d, [r13 + 1]
        movsxd r15, r15d
        movss xmm2, dword[rax + 4*r15]
        maxss xmm1, xmm2
        minss xmm0, xmm2
        add r11, 2
        add r13d, 2
        cmp r8, r11
        jne helio_LBB146_334
        test sil, 1
        je helio_LBB146_337
        jmp helio_LBB146_336
        align 16, 0x90
helio_LBB146_332:
        xor r11d, r11d
        test sil, 1
        je helio_LBB146_337
helio_LBB146_336:
        mov r15d, r9d
        imul r15d, esi
        add r15d, ecx
        add r15d, r11d
        movsxd r11, r15d
        movss xmm2, dword[rax + 4*r11]
        maxss xmm1, xmm2
        minss xmm0, xmm2
        jmp helio_LBB146_337
        align 16, 0x90
helio_LBB146_338:
        subss xmm1, xmm0
        movss xmm2, dword[helio_LCPI146_0]
        divss xmm2, xmm1
        xor r9d, r9d
        mov r10d, ecx
        jmp helio_LBB146_339
        align 16, 0x90
helio_LBB146_344:
        inc r9d
        add r10d, esi
        cmp r9d, esi
        je helio_LBB146_345
helio_LBB146_339:
        mov r11d, 0
        test rdi, rdi
        je helio_LBB146_342
        mov r13d, r10d
        xor r11d, r11d
        align 16, 0x90
helio_LBB146_341:
        movsxd r13, r13d
        movss xmm1, dword[rax + 4*r13]
        subss xmm1, xmm0
        mulss xmm1, xmm2
        addss xmm1, xmm5
        movss dword[rax + 4*r13], xmm1
        lea r15d, [r13 + 1]
        movsxd r15, r15d
        movss xmm1, dword[rax + 4*r15]
        subss xmm1, xmm0
        mulss xmm1, xmm2
        addss xmm1, xmm5
        movss dword[rax + 4*r15], xmm1
        add r11, 2
        add r13d, 2
        cmp r8, r11
        jne helio_LBB146_341
helio_LBB146_342:
        test sil, 1
        je helio_LBB146_344
        mov r15d, r9d
        imul r15d, esi
        add r15d, ecx
        add r15d, r11d
        movsxd r11, r15d
        movss xmm1, dword[rax + 4*r11]
        subss xmm1, xmm0
        mulss xmm1, xmm2
        addss xmm1, xmm5
        movss dword[rax + 4*r11], xmm1
        jmp helio_LBB146_344
        align 16, 0x90
helio_LBB146_345:
        test edx, edx
        jle helio_LBB146_351
        xor esi, esi
        cmp edx, 1
        je helio_LBB146_349
        mov edi, edx
        and edi, 2147483646
        mov r8d, ecx
        xor esi, esi
        align 16, 0x90
helio_LBB146_348:
        movsxd r8, r8d
        movss xmm0, dword[rax + 4*r8]
        cvtss2sd xmm0, xmm0
        mulsd xmm0, xmm3
        cvtsd2ss xmm0, xmm0
        cvttps2dq xmm0, xmm0
        cvtdq2ps xmm0, xmm0
        mulss xmm0, xmm4
        movss dword[rax + 4*r8], xmm0
        lea r9d, [r8 + 1]
        movsxd r9, r9d
        movss xmm0, dword[rax + 4*r9]
        cvtss2sd xmm0, xmm0
        mulsd xmm0, xmm3
        cvtsd2ss xmm0, xmm0
        cvttps2dq xmm0, xmm0
        cvtdq2ps xmm0, xmm0
        mulss xmm0, xmm4
        movss dword[rax + 4*r9], xmm0
        add rsi, 2
        add r8d, 2
        cmp rdi, rsi
        jne helio_LBB146_348
helio_LBB146_349:
        test dl, 1
        je helio_LBB146_351
        add ecx, esi
        movsxd rcx, ecx
        movss xmm0, dword[rax + 4*rcx]
        cvtss2sd xmm0, xmm0
        mulsd xmm0, xmm3
        cvtsd2ss xmm0, xmm0
        cvttps2dq xmm0, xmm0
        cvtdq2ps xmm0, xmm0
        mulss xmm0, xmm4
        movss dword[rax + 4*rcx], xmm0
helio_LBB146_351:
        lea esi, [r14 + 410]
        xorps xmm4, xmm4
        mov edi, 1
        mov edx, 50
        xor ecx, ecx
        movss xmm0, dword[helio_LCPI146_29]
        movss xmm1, dword[helio_LCPI146_0]
        movapd xmm2, xmm1
        movapd xmm3, xmm1
        movapd xmm5, xmm1
        call rs_gen_func_cell
        xorps xmm6, xmm6
        movsxd rax, dword[rs_gen_reg+4]
        test rax, rax
        movss xmm3, dword[helio_LCPI146_3]
        movss xmm4, dword[helio_LCPI146_5]
        jle helio_LBB146_357
        mov rcx, qword[rs_gen_reg+16]
        xor edx, edx
        cmp eax, 1
        je helio_LBB146_355
        mov esi, eax
        and esi, 2147483646
        mov edi, eax
        xor edx, edx
        movsd xmm1, qword[helio_LCPI146_13]
        align 16, 0x90
helio_LBB146_354:
        movsxd rdi, edi
        movss xmm0, dword[rcx + 4*rdi]
        cvtss2sd xmm0, xmm0
        mulsd xmm0, xmm1
        cvtsd2ss xmm0, xmm0
        cvttps2dq xmm0, xmm0
        cvtdq2ps xmm0, xmm0
        mulss xmm0, xmm4
        movss dword[rcx + 4*rdi], xmm0
        lea r8d, [rdi + 1]
        movsxd r8, r8d
        movss xmm0, dword[rcx + 4*r8]
        cvtss2sd xmm0, xmm0
        mulsd xmm0, xmm1
        cvtsd2ss xmm0, xmm0
        cvttps2dq xmm0, xmm0
        cvtdq2ps xmm0, xmm0
        mulss xmm0, xmm4
        movss dword[rcx + 4*r8], xmm0
        add rdx, 2
        add edi, 2
        cmp rsi, rdx
        jne helio_LBB146_354
helio_LBB146_355:
        test al, 1
        je helio_LBB146_357
        add edx, eax
        movsxd rdx, edx
        movss xmm0, dword[rcx + 4*rdx]
        cvtss2sd xmm0, xmm0
        mulsd xmm0, qword[helio_LCPI146_13]
        cvtsd2ss xmm0, xmm0
        cvttps2dq xmm0, xmm0
        cvtdq2ps xmm0, xmm0
        mulss xmm0, xmm4
        movss dword[rcx + 4*rdx], xmm0
helio_LBB146_357:
        mov rcx, qword[rs_gen_reg+16]
        movsxd rdx, dword[rs_gen_reg]
        test rdx, rdx
        movss xmm5, dword[helio_LCPI146_8]
        jle helio_LBB146_373
        movss xmm0, dword[rcx + 4*rax]
        lea rsi, [rdx - 1]
        mov edi, edx
        and edi, 2147483646
        xor r8d, r8d
        mov r9d, eax
        movaps xmm1, xmm0
        jmp helio_LBB146_359
        align 16, 0x90
helio_LBB146_365:
        inc r8d
        add r9d, edx
        cmp r8d, edx
        je helio_LBB146_366
helio_LBB146_359:
        test rsi, rsi
        je helio_LBB146_360
        mov r11d, r9d
        xor r10d, r10d
        align 16, 0x90
helio_LBB146_362:
        movsxd r11, r11d
        movss xmm2, dword[rcx + 4*r11]
        maxss xmm1, xmm2
        minss xmm0, xmm2
        lea r15d, [r11 + 1]
        movsxd r15, r15d
        movss xmm2, dword[rcx + 4*r15]
        maxss xmm1, xmm2
        minss xmm0, xmm2
        add r10, 2
        add r11d, 2
        cmp rdi, r10
        jne helio_LBB146_362
        test dl, 1
        je helio_LBB146_365
        jmp helio_LBB146_364
        align 16, 0x90
helio_LBB146_360:
        xor r10d, r10d
        test dl, 1
        je helio_LBB146_365
helio_LBB146_364:
        mov r11d, r8d
        imul r11d, edx
        add r11d, eax
        add r11d, r10d
        movsxd r10, r11d
        movss xmm2, dword[rcx + 4*r10]
        maxss xmm1, xmm2
        minss xmm0, xmm2
        jmp helio_LBB146_365
        align 16, 0x90
helio_LBB146_366:
        subss xmm1, xmm0
        movss xmm2, dword[helio_LCPI146_0]
        divss xmm2, xmm1
        xor r8d, r8d
        mov r9d, eax
        jmp helio_LBB146_367
        align 16, 0x90
helio_LBB146_372:
        inc r8d
        add r9d, edx
        cmp r8d, edx
        je helio_LBB146_373
helio_LBB146_367:
        mov r10d, 0
        test rsi, rsi
        je helio_LBB146_370
        mov r11d, r9d
        xor r10d, r10d
        align 16, 0x90
helio_LBB146_369:
        movsxd r11, r11d
        movss xmm1, dword[rcx + 4*r11]
        subss xmm1, xmm0
        mulss xmm1, xmm2
        addss xmm1, xmm6
        movss dword[rcx + 4*r11], xmm1
        lea r15d, [r11 + 1]
        movsxd r15, r15d
        movss xmm1, dword[rcx + 4*r15]
        subss xmm1, xmm0
        mulss xmm1, xmm2
        addss xmm1, xmm6
        movss dword[rcx + 4*r15], xmm1
        add r10, 2
        add r11d, 2
        cmp rdi, r10
        jne helio_LBB146_369
helio_LBB146_370:
        test dl, 1
        je helio_LBB146_372
        mov r11d, r8d
        imul r11d, edx
        add r11d, eax
        add r11d, r10d
        movsxd r10, r11d
        movss xmm1, dword[rcx + 4*r10]
        subss xmm1, xmm0
        mulss xmm1, xmm2
        addss xmm1, xmm6
        movss dword[rcx + 4*r10], xmm1
        jmp helio_LBB146_372
        align 16, 0x90
helio_LBB146_373:
        test eax, eax
        jle helio_LBB146_379
        lea esi, [rax + rax]
        xor edi, edi
        cmp eax, 1
        je helio_LBB146_377
        mov r8d, eax
        and r8d, 2147483646
        mov r9d, esi
        mov r10d, eax
        xor edi, edi
        align 16, 0x90
helio_LBB146_376:
        movsxd r10, r10d
        movsxd r9, r9d
        movss xmm0, dword[rcx + 4*r9]
        mulss xmm0, xmm4
        addss xmm0, dword[rcx + 4*r10]
        movss dword[rcx + 4*r10], xmm0
        lea r11d, [r10 + 1]
        movsxd r11, r11d
        lea r15d, [r9 + 1]
        movsxd r15, r15d
        movss xmm0, dword[rcx + 4*r15]
        mulss xmm0, xmm4
        addss xmm0, dword[rcx + 4*r11]
        movss dword[rcx + 4*r11], xmm0
        add rdi, 2
        add r10d, 2
        add r9d, 2
        cmp r8, rdi
        jne helio_LBB146_376
helio_LBB146_377:
        test al, 1
        je helio_LBB146_379
        lea r8d, [rax + rdi]
        movsxd r8, r8d
        add esi, edi
        movsxd rsi, esi
        movss xmm0, dword[rcx + 4*rsi]
        mulss xmm0, xmm4
        addss xmm0, dword[rcx + 4*r8]
        movss dword[rcx + 4*r8], xmm0
helio_LBB146_379:
        test edx, edx
        movsd xmm4, qword[helio_LCPI146_7]
        jle helio_LBB146_395
        movss xmm0, dword[rcx + 4*rax]
        lea rsi, [rdx - 1]
        mov edi, edx
        and edi, 2147483646
        xor r8d, r8d
        mov r9d, eax
        movaps xmm1, xmm0
        jmp helio_LBB146_381
        align 16, 0x90
helio_LBB146_387:
        inc r8d
        add r9d, edx
        cmp r8d, edx
        je helio_LBB146_388
helio_LBB146_381:
        test rsi, rsi
        je helio_LBB146_382
        mov r11d, r9d
        xor r10d, r10d
        align 16, 0x90
helio_LBB146_384:
        movsxd r11, r11d
        movss xmm2, dword[rcx + 4*r11]
        maxss xmm1, xmm2
        minss xmm0, xmm2
        lea r15d, [r11 + 1]
        movsxd r15, r15d
        movss xmm2, dword[rcx + 4*r15]
        maxss xmm1, xmm2
        minss xmm0, xmm2
        add r10, 2
        add r11d, 2
        cmp rdi, r10
        jne helio_LBB146_384
        test dl, 1
        je helio_LBB146_387
        jmp helio_LBB146_386
        align 16, 0x90
helio_LBB146_382:
        xor r10d, r10d
        test dl, 1
        je helio_LBB146_387
helio_LBB146_386:
        mov r11d, r8d
        imul r11d, edx
        add r11d, eax
        add r11d, r10d
        movsxd r10, r11d
        movss xmm2, dword[rcx + 4*r10]
        maxss xmm1, xmm2
        minss xmm0, xmm2
        jmp helio_LBB146_387
        align 16, 0x90
helio_LBB146_388:
        subss xmm1, xmm0
        movss xmm2, dword[helio_LCPI146_0]
        divss xmm2, xmm1
        xor r8d, r8d
        mov r9d, eax
        jmp helio_LBB146_389
        align 16, 0x90
helio_LBB146_394:
        inc r8d
        add r9d, edx
        cmp r8d, edx
        je helio_LBB146_395
helio_LBB146_389:
        mov r10d, 0
        test rsi, rsi
        je helio_LBB146_392
        mov r11d, r9d
        xor r10d, r10d
        align 16, 0x90
helio_LBB146_391:
        movsxd r11, r11d
        movss xmm1, dword[rcx + 4*r11]
        subss xmm1, xmm0
        mulss xmm1, xmm2
        addss xmm1, xmm6
        movss dword[rcx + 4*r11], xmm1
        lea r15d, [r11 + 1]
        movsxd r15, r15d
        movss xmm1, dword[rcx + 4*r15]
        subss xmm1, xmm0
        mulss xmm1, xmm2
        addss xmm1, xmm6
        movss dword[rcx + 4*r15], xmm1
        add r10, 2
        add r11d, 2
        cmp rdi, r10
        jne helio_LBB146_391
helio_LBB146_392:
        test dl, 1
        je helio_LBB146_394
        mov r11d, r8d
        imul r11d, edx
        add r11d, eax
        add r11d, r10d
        movsxd r10, r11d
        movss xmm1, dword[rcx + 4*r10]
        subss xmm1, xmm0
        mulss xmm1, xmm2
        addss xmm1, xmm6
        movss dword[rcx + 4*r10], xmm1
        jmp helio_LBB146_394
        align 16, 0x90
helio_LBB146_395:
        test eax, eax
        jle helio_LBB146_408
        mov rsi, rax
        dec rsi
        je helio_LBB146_397
        mov r8d, eax
        and r8d, 2147483646
        mov r9d, eax
        xor edi, edi
        align 16, 0x90
helio_LBB146_399:
        movsxd r9, r9d
        movss xmm0, dword[rcx + 4*r9]
        cvtss2sd xmm0, xmm0
        mulsd xmm0, xmm4
        cvtsd2ss xmm0, xmm0
        cvttps2dq xmm0, xmm0
        cvtdq2ps xmm0, xmm0
        mulss xmm0, xmm5
        movss dword[rcx + 4*r9], xmm0
        lea r10d, [r9 + 1]
        movsxd r10, r10d
        movss xmm0, dword[rcx + 4*r10]
        cvtss2sd xmm0, xmm0
        mulsd xmm0, xmm4
        cvtsd2ss xmm0, xmm0
        cvttps2dq xmm0, xmm0
        cvtdq2ps xmm0, xmm0
        mulss xmm0, xmm5
        movss dword[rcx + 4*r10], xmm0
        add rdi, 2
        add r9d, 2
        cmp r8, rdi
        jne helio_LBB146_399
        test al, 1
        je helio_LBB146_402
helio_LBB146_401:
        add edi, eax
        movsxd rdi, edi
        movss xmm0, dword[rcx + 4*rdi]
        cvtss2sd xmm0, xmm0
        mulsd xmm0, xmm4
        cvtsd2ss xmm0, xmm0
        cvttps2dq xmm0, xmm0
        cvtdq2ps xmm0, xmm0
        mulss xmm0, xmm5
        movss dword[rcx + 4*rdi], xmm0
helio_LBB146_402:
        test rsi, rsi
        je helio_LBB146_403
        mov edi, eax
        and edi, 2147483646
        xor r8d, r8d
        mov r9d, eax
        xor esi, esi
        align 16, 0x90
helio_LBB146_405:
        mov r10, r8
        sar r10, 30
        movss xmm0, dword[rcx + r10]
        movsxd r9, r9d
        addss xmm0, dword[rcx + 4*r9]
        movss dword[rcx + 4*r9], xmm0
        lea r10, [r8 + r12]
        sar r10, 30
        movss xmm0, dword[rcx + r10]
        lea r10d, [r9 + 1]
        movsxd r10, r10d
        addss xmm0, dword[rcx + 4*r10]
        movss dword[rcx + 4*r10], xmm0
        add rsi, 2
        add r9d, 2
        add r8, rbx
        cmp rdi, rsi
        jne helio_LBB146_405
        test al, 1
        je helio_LBB146_408
helio_LBB146_407:
        movsxd rsi, esi
        movss xmm0, dword[rcx + 4*rsi]
        add esi, eax
        movsxd rsi, esi
        addss xmm0, dword[rcx + 4*rsi]
        movss dword[rcx + 4*rsi], xmm0
helio_LBB146_408:
        test edx, edx
        jle helio_LBB146_424
        movss xmm0, dword[rcx + 4*rax]
        lea rsi, [rdx - 1]
        mov edi, edx
        and edi, 2147483646
        xor r8d, r8d
        mov r9d, eax
        movaps xmm1, xmm0
        jmp helio_LBB146_410
        align 16, 0x90
helio_LBB146_416:
        inc r8d
        add r9d, edx
        cmp r8d, edx
        je helio_LBB146_417
helio_LBB146_410:
        test rsi, rsi
        je helio_LBB146_411
        mov r11d, r9d
        xor r10d, r10d
        align 16, 0x90
helio_LBB146_413:
        movsxd r11, r11d
        movss xmm2, dword[rcx + 4*r11]
        maxss xmm1, xmm2
        minss xmm0, xmm2
        lea r15d, [r11 + 1]
        movsxd r15, r15d
        movss xmm2, dword[rcx + 4*r15]
        maxss xmm1, xmm2
        minss xmm0, xmm2
        add r10, 2
        add r11d, 2
        cmp rdi, r10
        jne helio_LBB146_413
        test dl, 1
        je helio_LBB146_416
        jmp helio_LBB146_415
        align 16, 0x90
helio_LBB146_411:
        xor r10d, r10d
        test dl, 1
        je helio_LBB146_416
helio_LBB146_415:
        mov r11d, r8d
        imul r11d, edx
        add r11d, eax
        add r11d, r10d
        movsxd r10, r11d
        movss xmm2, dword[rcx + 4*r10]
        maxss xmm1, xmm2
        minss xmm0, xmm2
        jmp helio_LBB146_416
        align 16, 0x90
helio_LBB146_417:
        subss xmm1, xmm0
        movss xmm2, dword[helio_LCPI146_0]
        divss xmm2, xmm1
        xor r8d, r8d
        mov r9d, eax
        jmp helio_LBB146_418
        align 16, 0x90
helio_LBB146_423:
        inc r8d
        add r9d, edx
        cmp r8d, edx
        je helio_LBB146_424
helio_LBB146_418:
        mov r10d, 0
        test rsi, rsi
        je helio_LBB146_421
        mov r11d, r9d
        xor r10d, r10d
        align 16, 0x90
helio_LBB146_420:
        movsxd r11, r11d
        movss xmm1, dword[rcx + 4*r11]
        subss xmm1, xmm0
        mulss xmm1, xmm2
        addss xmm1, xmm6
        movss dword[rcx + 4*r11], xmm1
        lea r15d, [r11 + 1]
        movsxd r15, r15d
        movss xmm1, dword[rcx + 4*r15]
        subss xmm1, xmm0
        mulss xmm1, xmm2
        addss xmm1, xmm6
        movss dword[rcx + 4*r15], xmm1
        add r10, 2
        add r11d, 2
        cmp rdi, r10
        jne helio_LBB146_420
helio_LBB146_421:
        test dl, 1
        je helio_LBB146_423
        mov r11d, r8d
        imul r11d, edx
        add r11d, eax
        add r11d, r10d
        movsxd r10, r11d
        movss xmm1, dword[rcx + 4*r10]
        subss xmm1, xmm0
        mulss xmm1, xmm2
        addss xmm1, xmm6
        movss dword[rcx + 4*r10], xmm1
        jmp helio_LBB146_423
        align 16, 0x90
helio_LBB146_424:
        test eax, eax
        jle helio_LBB146_431
        cmp eax, 1
        jne helio_LBB146_427
        xor esi, esi
        jmp helio_LBB146_429
        align 16, 0x90
helio_LBB146_427:
        mov edi, eax
        and edi, 2147483646
        xor r8d, r8d
        mov r9d, eax
        xor esi, esi
        align 16, 0x90
helio_LBB146_428:
        mov r10, r8
        sar r10, 30
        movss xmm0, dword[rcx + r10]
        movsxd r9, r9d
        mulss xmm0, dword[rcx + 4*r9]
        movss dword[rcx + 4*r9], xmm0
        lea r10, [r8 + r12]
        sar r10, 30
        movss xmm0, dword[rcx + r10]
        lea r10d, [r9 + 1]
        movsxd r10, r10d
        mulss xmm0, dword[rcx + 4*r10]
        movss dword[rcx + 4*r10], xmm0
        add rsi, 2
        add r9d, 2
        add r8, rbx
        cmp rdi, rsi
        jne helio_LBB146_428
helio_LBB146_429:
        test al, 1
        je helio_LBB146_431
        movsxd rsi, esi
        movss xmm0, dword[rcx + 4*rsi]
        add esi, eax
        movsxd rsi, esi
        mulss xmm0, dword[rcx + 4*rsi]
        movss dword[rcx + 4*rsi], xmm0
helio_LBB146_431:
        test edx, edx
        jle helio_LBB146_447
        movss xmm0, dword[rcx + 4*rax]
        lea rsi, [rdx - 1]
        mov edi, edx
        and edi, 2147483646
        xor r8d, r8d
        mov r9d, eax
        movaps xmm1, xmm0
        jmp helio_LBB146_433
        align 16, 0x90
helio_LBB146_439:
        inc r8d
        add r9d, edx
        cmp r8d, edx
        je helio_LBB146_440
helio_LBB146_433:
        test rsi, rsi
        je helio_LBB146_434
        mov r11d, r9d
        xor r10d, r10d
        align 16, 0x90
helio_LBB146_436:
        movsxd r11, r11d
        movss xmm2, dword[rcx + 4*r11]
        maxss xmm1, xmm2
        minss xmm0, xmm2
        lea r15d, [r11 + 1]
        movsxd r15, r15d
        movss xmm2, dword[rcx + 4*r15]
        maxss xmm1, xmm2
        minss xmm0, xmm2
        add r10, 2
        add r11d, 2
        cmp rdi, r10
        jne helio_LBB146_436
        test dl, 1
        je helio_LBB146_439
        jmp helio_LBB146_438
        align 16, 0x90
helio_LBB146_434:
        xor r10d, r10d
        test dl, 1
        je helio_LBB146_439
helio_LBB146_438:
        mov r11d, r8d
        imul r11d, edx
        add r11d, eax
        add r11d, r10d
        movsxd r10, r11d
        movss xmm2, dword[rcx + 4*r10]
        maxss xmm1, xmm2
        minss xmm0, xmm2
        jmp helio_LBB146_439
        align 16, 0x90
helio_LBB146_440:
        subss xmm1, xmm0
        movss xmm2, dword[helio_LCPI146_0]
        divss xmm2, xmm1
        xor r8d, r8d
        mov r9d, eax
        jmp helio_LBB146_441
        align 16, 0x90
helio_LBB146_446:
        inc r8d
        add r9d, edx
        cmp r8d, edx
        je helio_LBB146_447
helio_LBB146_441:
        mov r10d, 0
        test rsi, rsi
        je helio_LBB146_444
        mov r11d, r9d
        xor r10d, r10d
        align 16, 0x90
helio_LBB146_443:
        movsxd r11, r11d
        movss xmm1, dword[rcx + 4*r11]
        subss xmm1, xmm0
        mulss xmm1, xmm2
        addss xmm1, xmm6
        movss dword[rcx + 4*r11], xmm1
        lea r15d, [r11 + 1]
        movsxd r15, r15d
        movss xmm1, dword[rcx + 4*r15]
        subss xmm1, xmm0
        mulss xmm1, xmm2
        addss xmm1, xmm6
        movss dword[rcx + 4*r15], xmm1
        add r10, 2
        add r11d, 2
        cmp rdi, r10
        jne helio_LBB146_443
helio_LBB146_444:
        test dl, 1
        je helio_LBB146_446
        mov r11d, r8d
        imul r11d, edx
        add r11d, eax
        add r11d, r10d
        movsxd r10, r11d
        movss xmm1, dword[rcx + 4*r10]
        subss xmm1, xmm0
        mulss xmm1, xmm2
        addss xmm1, xmm6
        movss dword[rcx + 4*r10], xmm1
        jmp helio_LBB146_446
        align 16, 0x90
helio_LBB146_447:
        test eax, eax
        jle helio_LBB146_448
        xor edx, edx
        cmp eax, 1
        je helio_LBB146_452
        mov esi, eax
        and esi, 2147483646
        mov edi, eax
        xor edx, edx
        align 16, 0x90
helio_LBB146_451:
        movsxd rdi, edi
        movss xmm0, dword[rcx + 4*rdi]
        cvtss2sd xmm0, xmm0
        mulsd xmm0, xmm4
        cvtsd2ss xmm0, xmm0
        cvttps2dq xmm0, xmm0
        cvtdq2ps xmm0, xmm0
        mulss xmm0, xmm5
        movss dword[rcx + 4*rdi], xmm0
        lea r8d, [rdi + 1]
        movsxd r8, r8d
        movss xmm0, dword[rcx + 4*r8]
        cvtss2sd xmm0, xmm0
        mulsd xmm0, xmm4
        cvtsd2ss xmm0, xmm0
        cvttps2dq xmm0, xmm0
        cvtdq2ps xmm0, xmm0
        mulss xmm0, xmm5
        movss dword[rcx + 4*r8], xmm0
        add rdx, 2
        add edi, 2
        cmp rsi, rdx
        jne helio_LBB146_451
helio_LBB146_452:
        test al, 1
        je helio_LBB146_454
        add edx, eax
        movsxd rax, edx
        movss xmm0, dword[rcx + 4*rax]
        cvtss2sd xmm0, xmm0
        mulsd xmm0, xmm4
        cvtsd2ss xmm0, xmm0
        cvttps2dq xmm0, xmm0
        cvtdq2ps xmm0, xmm0
        mulss xmm0, xmm5
        movss dword[rcx + 4*rax], xmm0
helio_LBB146_454:
        xor eax, eax
        xor ecx, ecx
        align 16, 0x90
helio_LBB146_455:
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
        jl helio_LBB146_455
        jmp helio_LBB146_456
        align 16, 0x90
helio_LBB146_448:
        mov edx, dword[rs_gen_reg+4]
helio_LBB146_456:
        movss xmm4, dword[helio_LCPI146_9]
        test edx, edx
        jle helio_LBB146_459
        mov eax, r14d
        mov ecx, 2863311531
        imul rax, rcx
        shr rax, 33
        lea eax, [rax + 2*rax]
        mov ecx, r14d
        sub ecx, eax
        xorps xmm0, xmm0
        cvtsi2sd xmm0, ecx
        movsd xmm2, qword[helio_LCPI146_30]
        mulsd xmm0, xmm2
        addsd xmm0, qword[helio_LCPI146_31]
        cvtsd2ss xmm0, xmm0
        mov eax, r14d
        and eax, 1
        xorps xmm1, xmm1
        cvtsi2sd xmm1, eax
        mulsd xmm1, xmm2
        addsd xmm1, qword[helio_LCPI146_32]
        cvtsd2ss xmm1, xmm1
        mulss xmm1, xmm3
        mulss xmm0, xmm3
        xor eax, eax
        xor ecx, ecx
        align 16, 0x90
helio_LBB146_458:
        mov rsi, qword[rs_gen_reg+16]
        add edx, ecx
        movsxd rdx, edx
        movss xmm2, dword[rsi + 4*rdx]
        mov rdx, qword[rs_gen_reg+24]
        cdqe
        movzx esi, byte[rdx + rax]
        xorps xmm3, xmm3
        cvtsi2ss xmm3, esi
        mulss xmm2, xmm1
        addss xmm3, xmm2
        cvttss2si esi, xmm3
        mov byte[rdx + rax], sil
        mov rdx, qword[rs_gen_reg+16]
        mov esi, dword[rs_gen_reg+4]
        add esi, ecx
        movsxd rsi, esi
        movss xmm2, dword[rdx + 4*rsi]
        mov rdx, qword[rs_gen_reg+24]
        movzx esi, byte[rdx + rax + 1]
        xorps xmm3, xmm3
        cvtsi2ss xmm3, esi
        mulss xmm2, xmm0
        addss xmm3, xmm2
        cvttss2si esi, xmm3
        mov byte[rdx + rax + 1], sil
        mov rdx, qword[rs_gen_reg+16]
        mov esi, dword[rs_gen_reg+4]
        add esi, ecx
        movsxd rsi, esi
        movss xmm2, dword[rdx + 4*rsi]
        mulss xmm2, xmm4
        mov rdx, qword[rs_gen_reg+24]
        movzx esi, byte[rdx + rax + 2]
        xorps xmm3, xmm3
        cvtsi2ss xmm3, esi
        addss xmm3, xmm2
        cvttss2si esi, xmm3
        mov byte[rdx + rax + 2], sil
        mov rdx, qword[rs_gen_reg+24]
        dec byte[rdx + rax + 3]
        inc rcx
        movsxd rdx, dword[rs_gen_reg+4]
        add eax, 4
        cmp rcx, rdx
        jl helio_LBB146_458
        jmp helio_LBB146_459
        align 16, 0x90
helio_LBB146_397:
        xor edi, edi
        test al, 1
        jne helio_LBB146_401
        jmp helio_LBB146_402
        align 16, 0x90
helio_LBB146_403:
        xor esi, esi
        test al, 1
        jne helio_LBB146_407
        jmp helio_LBB146_408
helio_LBB146_460:
        mov rax, qword[rs_gen_reg+16]
        test rax, rax
        je helio_LBB146_462
        mov dword[rax - 4], 0
helio_LBB146_462:
        mov rax, qword[rs_gen_reg+24]
        test rax, rax
        je helio_LBB146_464
        mov dword[rax - 4], 0
helio_LBB146_464:
        mov dword[rs_gen_reg+8], 3
        mov rax, 1099511627792
        mov qword[rs_gen_reg], rax
        mov edi, 3072
        call malloc
        mov qword[rs_gen_reg+16], rax
        mov edi, 1024
        call malloc
        mov qword[rs_gen_reg+24], rax
        cmp dword[rs_gen_reg+4], 0
        jle helio_LBB146_467
        xor eax, eax
        xor ecx, ecx
        align 16, 0x90
helio_LBB146_466:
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
        jl helio_LBB146_466
helio_LBB146_467:
        xor r14d, r14d
        lea r15, [game]
        jmp helio_LBB146_468
        align 16, 0x90
helio_LBB146_607:
        lea r15, [game]
        mov rax, qword[rbp - 48]
        lea rax, [r15 + 8*rax]
        add rax, 392
        mov rdi, qword[rax + 16]
        mov rsi, qword[rs_gen_reg+24]
        mov edx, 1024
        call memcpy
        inc r14
        cmp r14, 8
        je helio_LBB146_608
helio_LBB146_468:
        lea r13, [r14 + 2*r14]
        mov rax, 68719476737
        mov qword[r15 + 8*r13 + 392], rax
        mov dword[r15 + 8*r13 + 400], 16
        mov edi, 1024
        call malloc
        mov qword[rbp - 48], r13
        mov qword[r15 + 8*r13 + 408], rax
        movsxd rax, dword[rs_gen_reg]
        test rax, rax
        jle helio_LBB146_478
        mov rcx, qword[rs_gen_reg+16]
        mov edx, eax
        and edx, 3
        mov esi, eax
        and esi, 2147483644
        mov edi, 3
        xor r8d, r8d
        xor r9d, r9d
        jmp helio_LBB146_470
        align 16, 0x90
helio_LBB146_477:
        inc r9d
        add edi, eax
        add r8d, eax
        cmp r9d, eax
        je helio_LBB146_478
helio_LBB146_470:
        cmp eax, 4
        jae helio_LBB146_472
        xor r10d, r10d
        jmp helio_LBB146_474
        align 16, 0x90
helio_LBB146_472:
        mov r11d, edi
        xor r10d, r10d
        align 16, 0x90
helio_LBB146_473:
        lea r13d, [r11 - 3]
        movsxd r13, r13d
        mov dword[rcx + 4*r13], 0
        lea r13d, [r11 - 2]
        movsxd r13, r13d
        mov dword[rcx + 4*r13], 0
        lea r13d, [r11 - 1]
        movsxd r13, r13d
        mov dword[rcx + 4*r13], 0
        movsxd r11, r11d
        mov dword[rcx + 4*r11], 0
        add r10, 4
        add r11d, 4
        cmp rsi, r10
        jne helio_LBB146_473
helio_LBB146_474:
        test rdx, rdx
        je helio_LBB146_477
        add r10d, r8d
        mov r11, rdx
        align 16, 0x90
helio_LBB146_476:
        movsxd r10, r10d
        mov dword[rcx + 4*r10], 0
        inc r10d
        dec r11
        jne helio_LBB146_476
        jmp helio_LBB146_477
        align 16, 0x90
helio_LBB146_478:
        mov rax, r14
        mov ecx, 3435973837
        imul rax, rcx
        shr rax, 34
        lea eax, [rax + 4*rax]
        mov ecx, r14d
        sub ecx, eax
        xorps xmm0, xmm0
        cvtsi2sd xmm0, ecx
        addsd xmm0, qword[helio_LCPI146_26]
        xorps xmm4, xmm4
        cvtsd2ss xmm4, xmm0
        xor edi, edi
        movss xmm0, dword[helio_LCPI146_5]
        movaps xmm1, xmm0
        movaps xmm2, xmm0
        movss xmm3, dword[helio_LCPI146_27]
        call rs_gen_func_radial
        lea eax, [r14 + 350]
        xorps xmm2, xmm2
        cvtsi2ss xmm2, eax
        mov edi, 2
        movss xmm0, dword[helio_LCPI146_28]
        mov esi, 4
        movss xmm1, dword[helio_LCPI146_5]
        call rs_gen_func_perlin
        mov rax, qword[rs_gen_reg+16]
        mov edx, dword[rs_gen_reg+4]
        lea ecx, [rdx + rdx]
        movsxd rsi, dword[rs_gen_reg]
        test rsi, rsi
        movsd xmm3, qword[helio_LCPI146_7]
        movss xmm4, dword[helio_LCPI146_8]
        xorps xmm5, xmm5
        jle helio_LBB146_494
        movsxd rdi, ecx
        movss xmm0, dword[rax + 4*rdi]
        lea rdi, [rsi - 1]
        mov r8d, esi
        and r8d, 2147483646
        xor r9d, r9d
        mov r10d, ecx
        movaps xmm1, xmm0
        jmp helio_LBB146_480
        align 16, 0x90
helio_LBB146_486:
        inc r9d
        add r10d, esi
        cmp r9d, esi
        je helio_LBB146_487
helio_LBB146_480:
        test rdi, rdi
        je helio_LBB146_481
        mov r13d, r10d
        xor r11d, r11d
        align 16, 0x90
helio_LBB146_483:
        movsxd r13, r13d
        movss xmm2, dword[rax + 4*r13]
        maxss xmm1, xmm2
        minss xmm0, xmm2
        lea r15d, [r13 + 1]
        movsxd r15, r15d
        movss xmm2, dword[rax + 4*r15]
        maxss xmm1, xmm2
        minss xmm0, xmm2
        add r11, 2
        add r13d, 2
        cmp r8, r11
        jne helio_LBB146_483
        test sil, 1
        je helio_LBB146_486
        jmp helio_LBB146_485
        align 16, 0x90
helio_LBB146_481:
        xor r11d, r11d
        test sil, 1
        je helio_LBB146_486
helio_LBB146_485:
        mov r15d, r9d
        imul r15d, esi
        add r15d, ecx
        add r15d, r11d
        movsxd r11, r15d
        movss xmm2, dword[rax + 4*r11]
        maxss xmm1, xmm2
        minss xmm0, xmm2
        jmp helio_LBB146_486
        align 16, 0x90
helio_LBB146_487:
        subss xmm1, xmm0
        movss xmm2, dword[helio_LCPI146_0]
        divss xmm2, xmm1
        xor r9d, r9d
        mov r10d, ecx
        jmp helio_LBB146_488
        align 16, 0x90
helio_LBB146_493:
        inc r9d
        add r10d, esi
        cmp r9d, esi
        je helio_LBB146_494
helio_LBB146_488:
        mov r11d, 0
        test rdi, rdi
        je helio_LBB146_491
        mov r13d, r10d
        xor r11d, r11d
        align 16, 0x90
helio_LBB146_490:
        movsxd r13, r13d
        movss xmm1, dword[rax + 4*r13]
        subss xmm1, xmm0
        mulss xmm1, xmm2
        addss xmm1, xmm5
        movss dword[rax + 4*r13], xmm1
        lea r15d, [r13 + 1]
        movsxd r15, r15d
        movss xmm1, dword[rax + 4*r15]
        subss xmm1, xmm0
        mulss xmm1, xmm2
        addss xmm1, xmm5
        movss dword[rax + 4*r15], xmm1
        add r11, 2
        add r13d, 2
        cmp r8, r11
        jne helio_LBB146_490
helio_LBB146_491:
        test sil, 1
        je helio_LBB146_493
        mov r15d, r9d
        imul r15d, esi
        add r15d, ecx
        add r15d, r11d
        movsxd r11, r15d
        movss xmm1, dword[rax + 4*r11]
        subss xmm1, xmm0
        mulss xmm1, xmm2
        addss xmm1, xmm5
        movss dword[rax + 4*r11], xmm1
        jmp helio_LBB146_493
        align 16, 0x90
helio_LBB146_494:
        test edx, edx
        jle helio_LBB146_500
        xor esi, esi
        cmp edx, 1
        je helio_LBB146_498
        mov edi, edx
        and edi, 2147483646
        mov r8d, ecx
        xor esi, esi
        align 16, 0x90
helio_LBB146_497:
        movsxd r8, r8d
        movss xmm0, dword[rax + 4*r8]
        cvtss2sd xmm0, xmm0
        mulsd xmm0, xmm3
        cvtsd2ss xmm0, xmm0
        cvttps2dq xmm0, xmm0
        cvtdq2ps xmm0, xmm0
        mulss xmm0, xmm4
        movss dword[rax + 4*r8], xmm0
        lea r9d, [r8 + 1]
        movsxd r9, r9d
        movss xmm0, dword[rax + 4*r9]
        cvtss2sd xmm0, xmm0
        mulsd xmm0, xmm3
        cvtsd2ss xmm0, xmm0
        cvttps2dq xmm0, xmm0
        cvtdq2ps xmm0, xmm0
        mulss xmm0, xmm4
        movss dword[rax + 4*r9], xmm0
        add rsi, 2
        add r8d, 2
        cmp rdi, rsi
        jne helio_LBB146_497
helio_LBB146_498:
        test dl, 1
        je helio_LBB146_500
        add ecx, esi
        movsxd rcx, ecx
        movss xmm0, dword[rax + 4*rcx]
        cvtss2sd xmm0, xmm0
        mulsd xmm0, xmm3
        cvtsd2ss xmm0, xmm0
        cvttps2dq xmm0, xmm0
        cvtdq2ps xmm0, xmm0
        mulss xmm0, xmm4
        movss dword[rax + 4*rcx], xmm0
helio_LBB146_500:
        lea esi, [r14 + 410]
        xorps xmm4, xmm4
        mov edi, 1
        mov edx, 50
        xor ecx, ecx
        movss xmm0, dword[helio_LCPI146_29]
        movss xmm1, dword[helio_LCPI146_0]
        movapd xmm2, xmm1
        movapd xmm3, xmm1
        movapd xmm5, xmm1
        call rs_gen_func_cell
        xorps xmm6, xmm6
        movsxd rax, dword[rs_gen_reg+4]
        test rax, rax
        movss xmm3, dword[helio_LCPI146_3]
        movss xmm4, dword[helio_LCPI146_5]
        jle helio_LBB146_506
        mov rcx, qword[rs_gen_reg+16]
        xor edx, edx
        cmp eax, 1
        je helio_LBB146_504
        mov esi, eax
        and esi, 2147483646
        mov edi, eax
        xor edx, edx
        movsd xmm1, qword[helio_LCPI146_13]
        align 16, 0x90
helio_LBB146_503:
        movsxd rdi, edi
        movss xmm0, dword[rcx + 4*rdi]
        cvtss2sd xmm0, xmm0
        mulsd xmm0, xmm1
        cvtsd2ss xmm0, xmm0
        cvttps2dq xmm0, xmm0
        cvtdq2ps xmm0, xmm0
        mulss xmm0, xmm4
        movss dword[rcx + 4*rdi], xmm0
        lea r8d, [rdi + 1]
        movsxd r8, r8d
        movss xmm0, dword[rcx + 4*r8]
        cvtss2sd xmm0, xmm0
        mulsd xmm0, xmm1
        cvtsd2ss xmm0, xmm0
        cvttps2dq xmm0, xmm0
        cvtdq2ps xmm0, xmm0
        mulss xmm0, xmm4
        movss dword[rcx + 4*r8], xmm0
        add rdx, 2
        add edi, 2
        cmp rsi, rdx
        jne helio_LBB146_503
helio_LBB146_504:
        test al, 1
        je helio_LBB146_506
        add edx, eax
        movsxd rdx, edx
        movss xmm0, dword[rcx + 4*rdx]
        cvtss2sd xmm0, xmm0
        mulsd xmm0, qword[helio_LCPI146_13]
        cvtsd2ss xmm0, xmm0
        cvttps2dq xmm0, xmm0
        cvtdq2ps xmm0, xmm0
        mulss xmm0, xmm4
        movss dword[rcx + 4*rdx], xmm0
helio_LBB146_506:
        mov rcx, qword[rs_gen_reg+16]
        movsxd rdx, dword[rs_gen_reg]
        test rdx, rdx
        movss xmm5, dword[helio_LCPI146_8]
        jle helio_LBB146_522
        movss xmm0, dword[rcx + 4*rax]
        lea rsi, [rdx - 1]
        mov edi, edx
        and edi, 2147483646
        xor r8d, r8d
        mov r9d, eax
        movaps xmm1, xmm0
        jmp helio_LBB146_508
        align 16, 0x90
helio_LBB146_514:
        inc r8d
        add r9d, edx
        cmp r8d, edx
        je helio_LBB146_515
helio_LBB146_508:
        test rsi, rsi
        je helio_LBB146_509
        mov r11d, r9d
        xor r10d, r10d
        align 16, 0x90
helio_LBB146_511:
        movsxd r11, r11d
        movss xmm2, dword[rcx + 4*r11]
        maxss xmm1, xmm2
        minss xmm0, xmm2
        lea r15d, [r11 + 1]
        movsxd r15, r15d
        movss xmm2, dword[rcx + 4*r15]
        maxss xmm1, xmm2
        minss xmm0, xmm2
        add r10, 2
        add r11d, 2
        cmp rdi, r10
        jne helio_LBB146_511
        test dl, 1
        je helio_LBB146_514
        jmp helio_LBB146_513
        align 16, 0x90
helio_LBB146_509:
        xor r10d, r10d
        test dl, 1
        je helio_LBB146_514
helio_LBB146_513:
        mov r11d, r8d
        imul r11d, edx
        add r11d, eax
        add r11d, r10d
        movsxd r10, r11d
        movss xmm2, dword[rcx + 4*r10]
        maxss xmm1, xmm2
        minss xmm0, xmm2
        jmp helio_LBB146_514
        align 16, 0x90
helio_LBB146_515:
        subss xmm1, xmm0
        movss xmm2, dword[helio_LCPI146_0]
        divss xmm2, xmm1
        xor r8d, r8d
        mov r9d, eax
        jmp helio_LBB146_516
        align 16, 0x90
helio_LBB146_521:
        inc r8d
        add r9d, edx
        cmp r8d, edx
        je helio_LBB146_522
helio_LBB146_516:
        mov r10d, 0
        test rsi, rsi
        je helio_LBB146_519
        mov r11d, r9d
        xor r10d, r10d
        align 16, 0x90
helio_LBB146_518:
        movsxd r11, r11d
        movss xmm1, dword[rcx + 4*r11]
        subss xmm1, xmm0
        mulss xmm1, xmm2
        addss xmm1, xmm6
        movss dword[rcx + 4*r11], xmm1
        lea r15d, [r11 + 1]
        movsxd r15, r15d
        movss xmm1, dword[rcx + 4*r15]
        subss xmm1, xmm0
        mulss xmm1, xmm2
        addss xmm1, xmm6
        movss dword[rcx + 4*r15], xmm1
        add r10, 2
        add r11d, 2
        cmp rdi, r10
        jne helio_LBB146_518
helio_LBB146_519:
        test dl, 1
        je helio_LBB146_521
        mov r11d, r8d
        imul r11d, edx
        add r11d, eax
        add r11d, r10d
        movsxd r10, r11d
        movss xmm1, dword[rcx + 4*r10]
        subss xmm1, xmm0
        mulss xmm1, xmm2
        addss xmm1, xmm6
        movss dword[rcx + 4*r10], xmm1
        jmp helio_LBB146_521
        align 16, 0x90
helio_LBB146_522:
        test eax, eax
        jle helio_LBB146_528
        lea esi, [rax + rax]
        xor edi, edi
        cmp eax, 1
        je helio_LBB146_526
        mov r8d, eax
        and r8d, 2147483646
        mov r9d, esi
        mov r10d, eax
        xor edi, edi
        align 16, 0x90
helio_LBB146_525:
        movsxd r10, r10d
        movsxd r9, r9d
        movss xmm0, dword[rcx + 4*r9]
        mulss xmm0, xmm4
        addss xmm0, dword[rcx + 4*r10]
        movss dword[rcx + 4*r10], xmm0
        lea r11d, [r10 + 1]
        movsxd r11, r11d
        lea r15d, [r9 + 1]
        movsxd r15, r15d
        movss xmm0, dword[rcx + 4*r15]
        mulss xmm0, xmm4
        addss xmm0, dword[rcx + 4*r11]
        movss dword[rcx + 4*r11], xmm0
        add rdi, 2
        add r10d, 2
        add r9d, 2
        cmp r8, rdi
        jne helio_LBB146_525
helio_LBB146_526:
        test al, 1
        je helio_LBB146_528
        lea r8d, [rax + rdi]
        movsxd r8, r8d
        add esi, edi
        movsxd rsi, esi
        movss xmm0, dword[rcx + 4*rsi]
        mulss xmm0, xmm4
        addss xmm0, dword[rcx + 4*r8]
        movss dword[rcx + 4*r8], xmm0
helio_LBB146_528:
        test edx, edx
        movsd xmm4, qword[helio_LCPI146_7]
        jle helio_LBB146_544
        movss xmm0, dword[rcx + 4*rax]
        lea rsi, [rdx - 1]
        mov edi, edx
        and edi, 2147483646
        xor r8d, r8d
        mov r9d, eax
        movaps xmm1, xmm0
        jmp helio_LBB146_530
        align 16, 0x90
helio_LBB146_536:
        inc r8d
        add r9d, edx
        cmp r8d, edx
        je helio_LBB146_537
helio_LBB146_530:
        test rsi, rsi
        je helio_LBB146_531
        mov r11d, r9d
        xor r10d, r10d
        align 16, 0x90
helio_LBB146_533:
        movsxd r11, r11d
        movss xmm2, dword[rcx + 4*r11]
        maxss xmm1, xmm2
        minss xmm0, xmm2
        lea r15d, [r11 + 1]
        movsxd r15, r15d
        movss xmm2, dword[rcx + 4*r15]
        maxss xmm1, xmm2
        minss xmm0, xmm2
        add r10, 2
        add r11d, 2
        cmp rdi, r10
        jne helio_LBB146_533
        test dl, 1
        je helio_LBB146_536
        jmp helio_LBB146_535
        align 16, 0x90
helio_LBB146_531:
        xor r10d, r10d
        test dl, 1
        je helio_LBB146_536
helio_LBB146_535:
        mov r11d, r8d
        imul r11d, edx
        add r11d, eax
        add r11d, r10d
        movsxd r10, r11d
        movss xmm2, dword[rcx + 4*r10]
        maxss xmm1, xmm2
        minss xmm0, xmm2
        jmp helio_LBB146_536
        align 16, 0x90
helio_LBB146_537:
        subss xmm1, xmm0
        movss xmm2, dword[helio_LCPI146_0]
        divss xmm2, xmm1
        xor r8d, r8d
        mov r9d, eax
        jmp helio_LBB146_538
        align 16, 0x90
helio_LBB146_543:
        inc r8d
        add r9d, edx
        cmp r8d, edx
        je helio_LBB146_544
helio_LBB146_538:
        mov r10d, 0
        test rsi, rsi
        je helio_LBB146_541
        mov r11d, r9d
        xor r10d, r10d
        align 16, 0x90
helio_LBB146_540:
        movsxd r11, r11d
        movss xmm1, dword[rcx + 4*r11]
        subss xmm1, xmm0
        mulss xmm1, xmm2
        addss xmm1, xmm6
        movss dword[rcx + 4*r11], xmm1
        lea r15d, [r11 + 1]
        movsxd r15, r15d
        movss xmm1, dword[rcx + 4*r15]
        subss xmm1, xmm0
        mulss xmm1, xmm2
        addss xmm1, xmm6
        movss dword[rcx + 4*r15], xmm1
        add r10, 2
        add r11d, 2
        cmp rdi, r10
        jne helio_LBB146_540
helio_LBB146_541:
        test dl, 1
        je helio_LBB146_543
        mov r11d, r8d
        imul r11d, edx
        add r11d, eax
        add r11d, r10d
        movsxd r10, r11d
        movss xmm1, dword[rcx + 4*r10]
        subss xmm1, xmm0
        mulss xmm1, xmm2
        addss xmm1, xmm6
        movss dword[rcx + 4*r10], xmm1
        jmp helio_LBB146_543
        align 16, 0x90
helio_LBB146_544:
        test eax, eax
        jle helio_LBB146_557
        mov rsi, rax
        dec rsi
        je helio_LBB146_546
        mov r8d, eax
        and r8d, 2147483646
        mov r9d, eax
        xor edi, edi
        align 16, 0x90
helio_LBB146_548:
        movsxd r9, r9d
        movss xmm0, dword[rcx + 4*r9]
        cvtss2sd xmm0, xmm0
        mulsd xmm0, xmm4
        cvtsd2ss xmm0, xmm0
        cvttps2dq xmm0, xmm0
        cvtdq2ps xmm0, xmm0
        mulss xmm0, xmm5
        movss dword[rcx + 4*r9], xmm0
        lea r10d, [r9 + 1]
        movsxd r10, r10d
        movss xmm0, dword[rcx + 4*r10]
        cvtss2sd xmm0, xmm0
        mulsd xmm0, xmm4
        cvtsd2ss xmm0, xmm0
        cvttps2dq xmm0, xmm0
        cvtdq2ps xmm0, xmm0
        mulss xmm0, xmm5
        movss dword[rcx + 4*r10], xmm0
        add rdi, 2
        add r9d, 2
        cmp r8, rdi
        jne helio_LBB146_548
        test al, 1
        je helio_LBB146_551
helio_LBB146_550:
        add edi, eax
        movsxd rdi, edi
        movss xmm0, dword[rcx + 4*rdi]
        cvtss2sd xmm0, xmm0
        mulsd xmm0, xmm4
        cvtsd2ss xmm0, xmm0
        cvttps2dq xmm0, xmm0
        cvtdq2ps xmm0, xmm0
        mulss xmm0, xmm5
        movss dword[rcx + 4*rdi], xmm0
helio_LBB146_551:
        test rsi, rsi
        je helio_LBB146_552
        mov edi, eax
        and edi, 2147483646
        xor r8d, r8d
        mov r9d, eax
        xor esi, esi
        align 16, 0x90
helio_LBB146_554:
        mov r10, r8
        sar r10, 30
        movss xmm0, dword[rcx + r10]
        movsxd r9, r9d
        addss xmm0, dword[rcx + 4*r9]
        movss dword[rcx + 4*r9], xmm0
        lea r10, [r8 + r12]
        sar r10, 30
        movss xmm0, dword[rcx + r10]
        lea r10d, [r9 + 1]
        movsxd r10, r10d
        addss xmm0, dword[rcx + 4*r10]
        movss dword[rcx + 4*r10], xmm0
        add rsi, 2
        add r9d, 2
        add r8, rbx
        cmp rdi, rsi
        jne helio_LBB146_554
        test al, 1
        je helio_LBB146_557
helio_LBB146_556:
        movsxd rsi, esi
        movss xmm0, dword[rcx + 4*rsi]
        add esi, eax
        movsxd rsi, esi
        addss xmm0, dword[rcx + 4*rsi]
        movss dword[rcx + 4*rsi], xmm0
helio_LBB146_557:
        test edx, edx
        jle helio_LBB146_573
        movss xmm0, dword[rcx + 4*rax]
        lea rsi, [rdx - 1]
        mov edi, edx
        and edi, 2147483646
        xor r8d, r8d
        mov r9d, eax
        movaps xmm1, xmm0
        jmp helio_LBB146_559
        align 16, 0x90
helio_LBB146_565:
        inc r8d
        add r9d, edx
        cmp r8d, edx
        je helio_LBB146_566
helio_LBB146_559:
        test rsi, rsi
        je helio_LBB146_560
        mov r11d, r9d
        xor r10d, r10d
        align 16, 0x90
helio_LBB146_562:
        movsxd r11, r11d
        movss xmm2, dword[rcx + 4*r11]
        maxss xmm1, xmm2
        minss xmm0, xmm2
        lea r15d, [r11 + 1]
        movsxd r15, r15d
        movss xmm2, dword[rcx + 4*r15]
        maxss xmm1, xmm2
        minss xmm0, xmm2
        add r10, 2
        add r11d, 2
        cmp rdi, r10
        jne helio_LBB146_562
        test dl, 1
        je helio_LBB146_565
        jmp helio_LBB146_564
        align 16, 0x90
helio_LBB146_560:
        xor r10d, r10d
        test dl, 1
        je helio_LBB146_565
helio_LBB146_564:
        mov r11d, r8d
        imul r11d, edx
        add r11d, eax
        add r11d, r10d
        movsxd r10, r11d
        movss xmm2, dword[rcx + 4*r10]
        maxss xmm1, xmm2
        minss xmm0, xmm2
        jmp helio_LBB146_565
        align 16, 0x90
helio_LBB146_566:
        subss xmm1, xmm0
        movss xmm2, dword[helio_LCPI146_0]
        divss xmm2, xmm1
        xor r8d, r8d
        mov r9d, eax
        jmp helio_LBB146_567
        align 16, 0x90
helio_LBB146_572:
        inc r8d
        add r9d, edx
        cmp r8d, edx
        je helio_LBB146_573
helio_LBB146_567:
        mov r10d, 0
        test rsi, rsi
        je helio_LBB146_570
        mov r11d, r9d
        xor r10d, r10d
        align 16, 0x90
helio_LBB146_569:
        movsxd r11, r11d
        movss xmm1, dword[rcx + 4*r11]
        subss xmm1, xmm0
        mulss xmm1, xmm2
        addss xmm1, xmm6
        movss dword[rcx + 4*r11], xmm1
        lea r15d, [r11 + 1]
        movsxd r15, r15d
        movss xmm1, dword[rcx + 4*r15]
        subss xmm1, xmm0
        mulss xmm1, xmm2
        addss xmm1, xmm6
        movss dword[rcx + 4*r15], xmm1
        add r10, 2
        add r11d, 2
        cmp rdi, r10
        jne helio_LBB146_569
helio_LBB146_570:
        test dl, 1
        je helio_LBB146_572
        mov r11d, r8d
        imul r11d, edx
        add r11d, eax
        add r11d, r10d
        movsxd r10, r11d
        movss xmm1, dword[rcx + 4*r10]
        subss xmm1, xmm0
        mulss xmm1, xmm2
        addss xmm1, xmm6
        movss dword[rcx + 4*r10], xmm1
        jmp helio_LBB146_572
        align 16, 0x90
helio_LBB146_573:
        test eax, eax
        jle helio_LBB146_580
        cmp eax, 1
        jne helio_LBB146_576
        xor esi, esi
        jmp helio_LBB146_578
        align 16, 0x90
helio_LBB146_576:
        mov edi, eax
        and edi, 2147483646
        xor r8d, r8d
        mov r9d, eax
        xor esi, esi
        align 16, 0x90
helio_LBB146_577:
        mov r10, r8
        sar r10, 30
        movss xmm0, dword[rcx + r10]
        movsxd r9, r9d
        mulss xmm0, dword[rcx + 4*r9]
        movss dword[rcx + 4*r9], xmm0
        lea r10, [r8 + r12]
        sar r10, 30
        movss xmm0, dword[rcx + r10]
        lea r10d, [r9 + 1]
        movsxd r10, r10d
        mulss xmm0, dword[rcx + 4*r10]
        movss dword[rcx + 4*r10], xmm0
        add rsi, 2
        add r9d, 2
        add r8, rbx
        cmp rdi, rsi
        jne helio_LBB146_577
helio_LBB146_578:
        test al, 1
        je helio_LBB146_580
        movsxd rsi, esi
        movss xmm0, dword[rcx + 4*rsi]
        add esi, eax
        movsxd rsi, esi
        mulss xmm0, dword[rcx + 4*rsi]
        movss dword[rcx + 4*rsi], xmm0
helio_LBB146_580:
        test edx, edx
        jle helio_LBB146_596
        movss xmm0, dword[rcx + 4*rax]
        lea rsi, [rdx - 1]
        mov edi, edx
        and edi, 2147483646
        xor r8d, r8d
        mov r9d, eax
        movaps xmm1, xmm0
        jmp helio_LBB146_582
        align 16, 0x90
helio_LBB146_588:
        inc r8d
        add r9d, edx
        cmp r8d, edx
        je helio_LBB146_589
helio_LBB146_582:
        test rsi, rsi
        je helio_LBB146_583
        mov r11d, r9d
        xor r10d, r10d
        align 16, 0x90
helio_LBB146_585:
        movsxd r11, r11d
        movss xmm2, dword[rcx + 4*r11]
        maxss xmm1, xmm2
        minss xmm0, xmm2
        lea r15d, [r11 + 1]
        movsxd r15, r15d
        movss xmm2, dword[rcx + 4*r15]
        maxss xmm1, xmm2
        minss xmm0, xmm2
        add r10, 2
        add r11d, 2
        cmp rdi, r10
        jne helio_LBB146_585
        test dl, 1
        je helio_LBB146_588
        jmp helio_LBB146_587
        align 16, 0x90
helio_LBB146_583:
        xor r10d, r10d
        test dl, 1
        je helio_LBB146_588
helio_LBB146_587:
        mov r11d, r8d
        imul r11d, edx
        add r11d, eax
        add r11d, r10d
        movsxd r10, r11d
        movss xmm2, dword[rcx + 4*r10]
        maxss xmm1, xmm2
        minss xmm0, xmm2
        jmp helio_LBB146_588
        align 16, 0x90
helio_LBB146_589:
        subss xmm1, xmm0
        movss xmm2, dword[helio_LCPI146_0]
        divss xmm2, xmm1
        xor r8d, r8d
        mov r9d, eax
        jmp helio_LBB146_590
        align 16, 0x90
helio_LBB146_595:
        inc r8d
        add r9d, edx
        cmp r8d, edx
        je helio_LBB146_596
helio_LBB146_590:
        mov r10d, 0
        test rsi, rsi
        je helio_LBB146_593
        mov r11d, r9d
        xor r10d, r10d
        align 16, 0x90
helio_LBB146_592:
        movsxd r11, r11d
        movss xmm1, dword[rcx + 4*r11]
        subss xmm1, xmm0
        mulss xmm1, xmm2
        addss xmm1, xmm6
        movss dword[rcx + 4*r11], xmm1
        lea r15d, [r11 + 1]
        movsxd r15, r15d
        movss xmm1, dword[rcx + 4*r15]
        subss xmm1, xmm0
        mulss xmm1, xmm2
        addss xmm1, xmm6
        movss dword[rcx + 4*r15], xmm1
        add r10, 2
        add r11d, 2
        cmp rdi, r10
        jne helio_LBB146_592
helio_LBB146_593:
        test dl, 1
        je helio_LBB146_595
        mov r11d, r8d
        imul r11d, edx
        add r11d, eax
        add r11d, r10d
        movsxd r10, r11d
        movss xmm1, dword[rcx + 4*r10]
        subss xmm1, xmm0
        mulss xmm1, xmm2
        addss xmm1, xmm6
        movss dword[rcx + 4*r10], xmm1
        jmp helio_LBB146_595
        align 16, 0x90
helio_LBB146_596:
        test eax, eax
        movss xmm6, dword[helio_LCPI146_18]
        jle helio_LBB146_607
        xor edx, edx
        cmp eax, 1
        je helio_LBB146_600
        mov esi, eax
        and esi, 2147483646
        mov edi, eax
        xor edx, edx
        align 16, 0x90
helio_LBB146_599:
        movsxd rdi, edi
        movss xmm0, dword[rcx + 4*rdi]
        cvtss2sd xmm0, xmm0
        mulsd xmm0, xmm4
        cvtsd2ss xmm0, xmm0
        cvttps2dq xmm0, xmm0
        cvtdq2ps xmm0, xmm0
        mulss xmm0, xmm5
        movss dword[rcx + 4*rdi], xmm0
        lea r8d, [rdi + 1]
        movsxd r8, r8d
        movss xmm0, dword[rcx + 4*r8]
        cvtss2sd xmm0, xmm0
        mulsd xmm0, xmm4
        cvtsd2ss xmm0, xmm0
        cvttps2dq xmm0, xmm0
        cvtdq2ps xmm0, xmm0
        mulss xmm0, xmm5
        movss dword[rcx + 4*r8], xmm0
        add rdx, 2
        add edi, 2
        cmp rsi, rdx
        jne helio_LBB146_599
helio_LBB146_600:
        test al, 1
        je helio_LBB146_602
        add edx, eax
        movsxd rax, edx
        movss xmm0, dword[rcx + 4*rax]
        cvtss2sd xmm0, xmm0
        mulsd xmm0, xmm4
        cvtsd2ss xmm0, xmm0
        cvttps2dq xmm0, xmm0
        cvtdq2ps xmm0, xmm0
        mulss xmm0, xmm5
        movss dword[rcx + 4*rax], xmm0
helio_LBB146_602:
        xor eax, eax
        xor ecx, ecx
        align 16, 0x90
helio_LBB146_603:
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
        jl helio_LBB146_603
        test edx, edx
        jle helio_LBB146_607
        mov eax, r14d
        mov ecx, 2863311531
        imul rax, rcx
        shr rax, 33
        lea eax, [rax + 2*rax]
        mov ecx, r14d
        sub ecx, eax
        xorps xmm0, xmm0
        cvtsi2sd xmm0, ecx
        movsd xmm4, qword[helio_LCPI146_33]
        mulsd xmm0, xmm4
        movsd xmm2, qword[helio_LCPI146_31]
        addsd xmm0, xmm2
        cvtsd2ss xmm0, xmm0
        mov eax, r14d
        and eax, 1
        xorps xmm1, xmm1
        cvtsi2sd xmm1, eax
        mulsd xmm1, xmm4
        addsd xmm1, xmm2
        cvtsd2ss xmm1, xmm1
        mulss xmm1, xmm3
        mulss xmm0, xmm3
        xor eax, eax
        xor ecx, ecx
        align 16, 0x90
helio_LBB146_606:
        mov rsi, qword[rs_gen_reg+16]
        add edx, ecx
        movsxd rdx, edx
        movss xmm2, dword[rsi + 4*rdx]
        mov rdx, qword[rs_gen_reg+24]
        cdqe
        movzx esi, byte[rdx + rax]
        xorps xmm3, xmm3
        cvtsi2ss xmm3, esi
        mulss xmm2, xmm1
        addss xmm3, xmm2
        cvttss2si esi, xmm3
        mov byte[rdx + rax], sil
        mov rdx, qword[rs_gen_reg+16]
        mov esi, dword[rs_gen_reg+4]
        add esi, ecx
        movsxd rsi, esi
        movss xmm2, dword[rdx + 4*rsi]
        mov rdx, qword[rs_gen_reg+24]
        movzx esi, byte[rdx + rax + 1]
        xorps xmm3, xmm3
        cvtsi2ss xmm3, esi
        mulss xmm2, xmm0
        addss xmm3, xmm2
        cvttss2si esi, xmm3
        mov byte[rdx + rax + 1], sil
        mov rdx, qword[rs_gen_reg+16]
        mov esi, dword[rs_gen_reg+4]
        add esi, ecx
        movsxd rsi, esi
        movss xmm2, dword[rdx + 4*rsi]
        mulss xmm2, xmm6
        mov rdx, qword[rs_gen_reg+24]
        movzx esi, byte[rdx + rax + 2]
        xorps xmm3, xmm3
        cvtsi2ss xmm3, esi
        addss xmm3, xmm2
        cvttss2si esi, xmm3
        mov byte[rdx + rax + 2], sil
        mov rdx, qword[rs_gen_reg+24]
        dec byte[rdx + rax + 3]
        inc rcx
        movsxd rdx, dword[rs_gen_reg+4]
        add eax, 4
        cmp rcx, rdx
        jl helio_LBB146_606
        jmp helio_LBB146_607
        align 16, 0x90
helio_LBB146_546:
        xor edi, edi
        test al, 1
        jne helio_LBB146_550
        jmp helio_LBB146_551
        align 16, 0x90
helio_LBB146_552:
        xor esi, esi
        test al, 1
        jne helio_LBB146_556
        jmp helio_LBB146_557
helio_LBB146_608:
        mov rax, qword[rs_gen_reg+16]
        test rax, rax
        je helio_LBB146_610
        mov dword[rax - 4], 0
helio_LBB146_610:
        mov rax, qword[rs_gen_reg+24]
        test rax, rax
        je helio_LBB146_612
        mov dword[rax - 4], 0
helio_LBB146_612:
        mov dword[rs_gen_reg+8], 3
        mov rax, 4398046511136
        mov qword[rs_gen_reg], rax
        mov edi, 12288
        call malloc
        mov qword[rs_gen_reg+16], rax
        mov edi, 4096
        call malloc
        mov qword[rs_gen_reg+24], rax
        cmp dword[rs_gen_reg+4], 0
        jle helio_LBB146_615
        xor eax, eax
        xor ecx, ecx
        align 16, 0x90
helio_LBB146_614:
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
        jl helio_LBB146_614
helio_LBB146_615:
        xor r14d, r14d
        lea r15, [game]
        jmp helio_LBB146_616
        align 16, 0x90
helio_LBB146_661:
        lea r15, [game]
        lea rax, [r15 + 8*r13]
        add rax, 584
        mov rdi, qword[rax + 16]
        mov rsi, qword[rs_gen_reg+24]
        mov edx, 4096
        call memcpy
        inc r14
        cmp r14, 8
        je helio_LBB146_662
helio_LBB146_616:
        lea r13, [r14 + 2*r14]
        mov rax, 137438953473
        mov qword[r15 + 8*r13 + 584], rax
        mov dword[r15 + 8*r13 + 592], 32
        mov edi, 4096
        call malloc
        mov qword[r15 + 8*r13 + 600], rax
        movsxd rax, dword[rs_gen_reg]
        test rax, rax
        jle helio_LBB146_626
        mov rcx, qword[rs_gen_reg+16]
        mov edx, eax
        and edx, 3
        mov esi, eax
        and esi, 2147483644
        mov edi, 3
        xor r8d, r8d
        xor r9d, r9d
        jmp helio_LBB146_618
        align 16, 0x90
helio_LBB146_625:
        inc r9d
        add edi, eax
        add r8d, eax
        cmp r9d, eax
        je helio_LBB146_626
helio_LBB146_618:
        cmp eax, 4
        jae helio_LBB146_620
        xor r10d, r10d
        jmp helio_LBB146_622
        align 16, 0x90
helio_LBB146_620:
        mov r11d, edi
        xor r10d, r10d
        align 16, 0x90
helio_LBB146_621:
        lea r15d, [r11 - 3]
        movsxd r15, r15d
        mov dword[rcx + 4*r15], 1065353216
        lea r15d, [r11 - 2]
        movsxd r15, r15d
        mov dword[rcx + 4*r15], 1065353216
        lea r15d, [r11 - 1]
        movsxd r15, r15d
        mov dword[rcx + 4*r15], 1065353216
        movsxd r11, r11d
        mov dword[rcx + 4*r11], 1065353216
        add r10, 4
        add r11d, 4
        cmp rsi, r10
        jne helio_LBB146_621
helio_LBB146_622:
        test rdx, rdx
        je helio_LBB146_625
        add r10d, r8d
        mov r11, rdx
        align 16, 0x90
helio_LBB146_624:
        movsxd r10, r10d
        mov dword[rcx + 4*r10], 1065353216
        inc r10d
        dec r11
        jne helio_LBB146_624
        jmp helio_LBB146_625
        align 16, 0x90
helio_LBB146_626:
        lea eax, [r14 + 10]
        xorps xmm0, xmm0
        cvtsi2ss xmm0, eax
        imul eax, r14d, 1000
        add eax, 100
        xorps xmm2, xmm2
        cvtsi2ss xmm2, eax
        mov edi, 2
        mov esi, 7
        movss xmm1, dword[helio_LCPI146_5]
        call rs_gen_func_perlin
        movsxd rax, dword[rs_gen_reg]
        test rax, rax
        movsd xmm3, qword[helio_LCPI146_16]
        xorps xmm4, xmm4
        jle helio_LBB146_649
        mov rcx, qword[rs_gen_reg+16]
        mov edx, dword[rs_gen_reg+4]
        add edx, edx
        movsxd rsi, edx
        movss xmm0, dword[rcx + 4*rsi]
        lea rsi, [rax - 1]
        mov edi, eax
        and edi, 2147483646
        xor r8d, r8d
        mov r9d, edx
        movaps xmm1, xmm0
        jmp helio_LBB146_628
        align 16, 0x90
helio_LBB146_634:
        inc r8d
        add r9d, eax
        cmp r8d, eax
        je helio_LBB146_635
helio_LBB146_628:
        test rsi, rsi
        je helio_LBB146_629
        mov r11d, r9d
        xor r10d, r10d
        align 16, 0x90
helio_LBB146_631:
        movsxd r11, r11d
        movss xmm2, dword[rcx + 4*r11]
        maxss xmm1, xmm2
        minss xmm0, xmm2
        lea r15d, [r11 + 1]
        movsxd r15, r15d
        movss xmm2, dword[rcx + 4*r15]
        maxss xmm1, xmm2
        minss xmm0, xmm2
        add r10, 2
        add r11d, 2
        cmp rdi, r10
        jne helio_LBB146_631
        test al, 1
        je helio_LBB146_634
        jmp helio_LBB146_633
        align 16, 0x90
helio_LBB146_629:
        xor r10d, r10d
        test al, 1
        je helio_LBB146_634
helio_LBB146_633:
        mov r11d, r8d
        imul r11d, eax
        add r11d, edx
        add r11d, r10d
        movsxd r10, r11d
        movss xmm2, dword[rcx + 4*r10]
        maxss xmm1, xmm2
        minss xmm0, xmm2
        jmp helio_LBB146_634
        align 16, 0x90
helio_LBB146_635:
        subss xmm1, xmm0
        movss xmm2, dword[helio_LCPI146_0]
        divss xmm2, xmm1
        xor r8d, r8d
        mov r9d, edx
        jmp helio_LBB146_636
        align 16, 0x90
helio_LBB146_641:
        inc r8d
        add r9d, eax
        cmp r8d, eax
        je helio_LBB146_642
helio_LBB146_636:
        mov r10d, 0
        test rsi, rsi
        je helio_LBB146_639
        mov r11d, r9d
        xor r10d, r10d
        align 16, 0x90
helio_LBB146_638:
        movsxd r11, r11d
        movss xmm1, dword[rcx + 4*r11]
        subss xmm1, xmm0
        mulss xmm1, xmm2
        addss xmm1, xmm4
        movss dword[rcx + 4*r11], xmm1
        lea r15d, [r11 + 1]
        movsxd r15, r15d
        movss xmm1, dword[rcx + 4*r15]
        subss xmm1, xmm0
        mulss xmm1, xmm2
        addss xmm1, xmm4
        movss dword[rcx + 4*r15], xmm1
        add r10, 2
        add r11d, 2
        cmp rdi, r10
        jne helio_LBB146_638
helio_LBB146_639:
        test al, 1
        je helio_LBB146_641
        mov r11d, r8d
        imul r11d, eax
        add r11d, edx
        add r11d, r10d
        movsxd r10, r11d
        movss xmm1, dword[rcx + 4*r10]
        subss xmm1, xmm0
        mulss xmm1, xmm2
        addss xmm1, xmm4
        movss dword[rcx + 4*r10], xmm1
        jmp helio_LBB146_641
        align 16, 0x90
helio_LBB146_642:
        mov rcx, qword[rs_gen_reg+16]
        mov edx, dword[rs_gen_reg+4]
        mov esi, eax
        and esi, 3
        mov edi, eax
        and edi, 2147483644
        xor r8d, r8d
        jmp helio_LBB146_643
        align 16, 0x90
helio_LBB146_648:
        inc r8d
        add rdx, rax
        cmp r8d, eax
        je helio_LBB146_649
helio_LBB146_643:
        xor r9d, r9d
        cmp eax, 4
        jb helio_LBB146_645
        align 16, 0x90
helio_LBB146_644:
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
        jne helio_LBB146_644
helio_LBB146_645:
        test rsi, rsi
        je helio_LBB146_648
        add r9d, edx
        mov r10, rsi
        align 16, 0x90
helio_LBB146_647:
        movsxd r9, r9d
        mov dword[rcx + 4*r9], 0
        inc r9d
        dec r10
        jne helio_LBB146_647
        jmp helio_LBB146_648
        align 16, 0x90
helio_LBB146_649:
        xorps xmm4, xmm4
        cvtsi2sd xmm4, r14d
        movapd xmm0, xmm4
        mulsd xmm0, qword[helio_LCPI146_34]
        movsd xmm1, qword[helio_LCPI146_35]
        mulsd xmm0, xmm1
        addsd xmm0, qword[helio_LCPI146_36]
        xorps xmm2, xmm2
        cvtsd2ss xmm2, xmm0
        movsd qword[rbp - 48], xmm4
        movapd xmm0, xmm4
        mulsd xmm0, xmm1
        movapd xmm1, xmm3
        subsd xmm1, xmm0
        xorps xmm3, xmm3
        cvtsd2ss xmm3, xmm1
        mov eax, r14d
        mov ecx, 3435973837
        imul rax, rcx
        shr rax, 34
        lea eax, [rax + 4*rax]
        mov ecx, r14d
        sub ecx, eax
        xorps xmm0, xmm0
        cvtsi2sd xmm0, ecx
        addsd xmm0, qword[helio_LCPI146_26]
        xorps xmm4, xmm4
        cvtsd2ss xmm4, xmm0
        mov edi, 1
        movss xmm0, dword[helio_LCPI146_5]
        movaps xmm1, xmm0
        call rs_gen_func_radial
        movsxd rdx, dword[rs_gen_reg+4]
        test rdx, rdx
        movss xmm4, dword[helio_LCPI146_3]
        jle helio_LBB146_661
        mov rax, qword[rs_gen_reg+16]
        lea ecx, [rdx + rdx]
        cmp edx, 1
        jne helio_LBB146_652
        xor esi, esi
        jmp helio_LBB146_654
        align 16, 0x90
helio_LBB146_652:
        mov edi, edx
        and edi, 2147483646
        xor r8d, r8d
        mov r9d, ecx
        xor esi, esi
        movss xmm2, dword[helio_LCPI146_37]
        align 16, 0x90
helio_LBB146_653:
        mov r10, r8
        sar r10, 30
        movss xmm0, dword[rax + r10]
        movsxd r9, r9d
        movss xmm1, dword[rax + 4*r9]
        mulss xmm1, xmm2
        subss xmm0, xmm1
        movss dword[rax + r10], xmm0
        lea r10, [r8 + r12]
        sar r10, 30
        movss xmm0, dword[rax + r10]
        lea r11d, [r9 + 1]
        movsxd r11, r11d
        movss xmm1, dword[rax + 4*r11]
        mulss xmm1, xmm2
        subss xmm0, xmm1
        movss dword[rax + r10], xmm0
        add rsi, 2
        add r9d, 2
        add r8, rbx
        cmp rdi, rsi
        jne helio_LBB146_653
helio_LBB146_654:
        test dl, 1
        je helio_LBB146_656
        movsxd rdx, esi
        add ecx, edx
        movsxd rcx, ecx
        movss xmm0, dword[rax + 4*rcx]
        mulss xmm0, dword[helio_LCPI146_38]
        addss xmm0, dword[rax + 4*rdx]
        movss dword[rax + 4*rdx], xmm0
helio_LBB146_656:
        xor eax, eax
        xor ecx, ecx
        align 16, 0x90
helio_LBB146_657:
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
        jl helio_LBB146_657
        test edx, edx
        jle helio_LBB146_661
        movsd xmm2, qword[rbp - 48]
        movapd xmm0, xmm2
        mulsd xmm0, qword[helio_LCPI146_39]
        movsd xmm1, qword[helio_LCPI146_35]
        mulsd xmm0, xmm1
        addsd xmm0, qword[helio_LCPI146_16]
        cvtsd2ss xmm0, xmm0
        mulsd xmm2, qword[helio_LCPI146_32]
        mulsd xmm2, xmm1
        xorps xmm1, xmm1
        cvtsd2ss xmm1, xmm2
        mulss xmm1, xmm4
        mulss xmm0, xmm4
        xor eax, eax
        xor ecx, ecx
        align 16, 0x90
helio_LBB146_660:
        mov rdx, qword[rs_gen_reg+16]
        movss xmm2, dword[rdx + rax]
        mov rsi, qword[rs_gen_reg+24]
        movsxd rdx, eax
        movzx edi, byte[rsi + rdx]
        xorps xmm3, xmm3
        cvtsi2ss xmm3, edi
        mulss xmm2, xmm1
        addss xmm3, xmm2
        cvttss2si edi, xmm3
        mov byte[rsi + rdx], dil
        mov rsi, qword[rs_gen_reg+16]
        movss xmm2, dword[rsi + rax]
        mov rsi, qword[rs_gen_reg+24]
        movzx edi, byte[rsi + rdx + 1]
        xorps xmm3, xmm3
        cvtsi2ss xmm3, edi
        mulss xmm2, xmm0
        addss xmm3, xmm2
        cvttss2si edi, xmm3
        mov byte[rsi + rdx + 1], dil
        mov rsi, qword[rs_gen_reg+16]
        movss xmm2, dword[rsi + rax]
        mov rsi, qword[rs_gen_reg+24]
        movzx edi, byte[rsi + rdx + 2]
        xorps xmm3, xmm3
        cvtsi2ss xmm3, edi
        mulss xmm2, xmm4
        addss xmm3, xmm2
        cvttss2si edi, xmm3
        mov byte[rsi + rdx + 2], dil
        mov rsi, qword[rs_gen_reg+16]
        mov edi, dword[rs_gen_reg+4]
        add edi, ecx
        movsxd rdi, edi
        movss xmm2, dword[rsi + 4*rdi]
        mulss xmm2, xmm4
        mov rsi, qword[rs_gen_reg+24]
        movzx edi, byte[rsi + rdx + 3]
        xorps xmm3, xmm3
        cvtsi2ss xmm3, edi
        addss xmm3, xmm2
        cvttss2si edi, xmm3
        mov byte[rsi + rdx + 3], dil
        inc rcx
        movsxd rdx, dword[rs_gen_reg+4]
        add rax, 4
        cmp rcx, rdx
        jl helio_LBB146_660
        jmp helio_LBB146_661
helio_LBB146_662:
        mov rax, qword[rs_gen_reg+16]
        test rax, rax
        je helio_LBB146_664
        mov dword[rax - 4], 0
helio_LBB146_664:
        mov rax, qword[rs_gen_reg+24]
        test rax, rax
        je helio_LBB146_666
        mov dword[rax - 4], 0
helio_LBB146_666:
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
        jle helio_LBB146_669
        xor eax, eax
        xor ecx, ecx
        align 16, 0x90
helio_LBB146_668:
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
        jl helio_LBB146_668
helio_LBB146_669:
        xor r14d, r14d
        lea r15, [game]
        jmp helio_LBB146_670
        align 16, 0x90
helio_LBB146_715:
        lea r15, [game]
        lea rax, [r15 + 8*r13]
        add rax, 776
        mov rdi, qword[rax + 16]
        mov rsi, qword[rs_gen_reg+24]
        mov edx, 16384
        call memcpy
        inc r14
        cmp r14, 24
        je helio_LBB146_716
helio_LBB146_670:
        lea r13, [r14 + 2*r14]
        mov rax, 274877906945
        mov qword[r15 + 8*r13 + 776], rax
        mov dword[r15 + 8*r13 + 784], 64
        mov edi, 16384
        call malloc
        mov qword[r15 + 8*r13 + 792], rax
        movsxd rax, dword[rs_gen_reg]
        test rax, rax
        jle helio_LBB146_680
        mov rcx, qword[rs_gen_reg+16]
        mov edx, eax
        and edx, 3
        mov esi, eax
        and esi, 2147483644
        mov edi, 3
        xor r8d, r8d
        xor r9d, r9d
        jmp helio_LBB146_672
        align 16, 0x90
helio_LBB146_679:
        inc r9d
        add edi, eax
        add r8d, eax
        cmp r9d, eax
        je helio_LBB146_680
helio_LBB146_672:
        cmp eax, 4
        jae helio_LBB146_674
        xor r10d, r10d
        jmp helio_LBB146_676
        align 16, 0x90
helio_LBB146_674:
        mov r11d, edi
        xor r10d, r10d
        align 16, 0x90
helio_LBB146_675:
        lea r15d, [r11 - 3]
        movsxd r15, r15d
        mov dword[rcx + 4*r15], 1065353216
        lea r15d, [r11 - 2]
        movsxd r15, r15d
        mov dword[rcx + 4*r15], 1065353216
        lea r15d, [r11 - 1]
        movsxd r15, r15d
        mov dword[rcx + 4*r15], 1065353216
        movsxd r11, r11d
        mov dword[rcx + 4*r11], 1065353216
        add r10, 4
        add r11d, 4
        cmp rsi, r10
        jne helio_LBB146_675
helio_LBB146_676:
        test rdx, rdx
        je helio_LBB146_679
        add r10d, r8d
        mov r11, rdx
        align 16, 0x90
helio_LBB146_678:
        movsxd r10, r10d
        mov dword[rcx + 4*r10], 1065353216
        inc r10d
        dec r11
        jne helio_LBB146_678
        jmp helio_LBB146_679
        align 16, 0x90
helio_LBB146_680:
        lea eax, [r14 + 10]
        xorps xmm0, xmm0
        cvtsi2ss xmm0, eax
        imul eax, r14d, 2000
        add eax, 500
        xorps xmm2, xmm2
        cvtsi2ss xmm2, eax
        mov edi, 2
        mov esi, 7
        movss xmm1, dword[helio_LCPI146_5]
        call rs_gen_func_perlin
        movsxd rax, dword[rs_gen_reg]
        test rax, rax
        movsd xmm3, qword[helio_LCPI146_16]
        xorps xmm4, xmm4
        jle helio_LBB146_703
        mov rcx, qword[rs_gen_reg+16]
        mov edx, dword[rs_gen_reg+4]
        add edx, edx
        movsxd rsi, edx
        movss xmm0, dword[rcx + 4*rsi]
        lea rsi, [rax - 1]
        mov edi, eax
        and edi, 2147483646
        xor r8d, r8d
        mov r9d, edx
        movaps xmm1, xmm0
        jmp helio_LBB146_682
        align 16, 0x90
helio_LBB146_688:
        inc r8d
        add r9d, eax
        cmp r8d, eax
        je helio_LBB146_689
helio_LBB146_682:
        test rsi, rsi
        je helio_LBB146_683
        mov r11d, r9d
        xor r10d, r10d
        align 16, 0x90
helio_LBB146_685:
        movsxd r11, r11d
        movss xmm2, dword[rcx + 4*r11]
        maxss xmm1, xmm2
        minss xmm0, xmm2
        lea r15d, [r11 + 1]
        movsxd r15, r15d
        movss xmm2, dword[rcx + 4*r15]
        maxss xmm1, xmm2
        minss xmm0, xmm2
        add r10, 2
        add r11d, 2
        cmp rdi, r10
        jne helio_LBB146_685
        test al, 1
        je helio_LBB146_688
        jmp helio_LBB146_687
        align 16, 0x90
helio_LBB146_683:
        xor r10d, r10d
        test al, 1
        je helio_LBB146_688
helio_LBB146_687:
        mov r11d, r8d
        imul r11d, eax
        add r11d, edx
        add r11d, r10d
        movsxd r10, r11d
        movss xmm2, dword[rcx + 4*r10]
        maxss xmm1, xmm2
        minss xmm0, xmm2
        jmp helio_LBB146_688
        align 16, 0x90
helio_LBB146_689:
        subss xmm1, xmm0
        movss xmm2, dword[helio_LCPI146_0]
        divss xmm2, xmm1
        xor r8d, r8d
        mov r9d, edx
        jmp helio_LBB146_690
        align 16, 0x90
helio_LBB146_695:
        inc r8d
        add r9d, eax
        cmp r8d, eax
        je helio_LBB146_696
helio_LBB146_690:
        mov r10d, 0
        test rsi, rsi
        je helio_LBB146_693
        mov r11d, r9d
        xor r10d, r10d
        align 16, 0x90
helio_LBB146_692:
        movsxd r11, r11d
        movss xmm1, dword[rcx + 4*r11]
        subss xmm1, xmm0
        mulss xmm1, xmm2
        addss xmm1, xmm4
        movss dword[rcx + 4*r11], xmm1
        lea r15d, [r11 + 1]
        movsxd r15, r15d
        movss xmm1, dword[rcx + 4*r15]
        subss xmm1, xmm0
        mulss xmm1, xmm2
        addss xmm1, xmm4
        movss dword[rcx + 4*r15], xmm1
        add r10, 2
        add r11d, 2
        cmp rdi, r10
        jne helio_LBB146_692
helio_LBB146_693:
        test al, 1
        je helio_LBB146_695
        mov r11d, r8d
        imul r11d, eax
        add r11d, edx
        add r11d, r10d
        movsxd r10, r11d
        movss xmm1, dword[rcx + 4*r10]
        subss xmm1, xmm0
        mulss xmm1, xmm2
        addss xmm1, xmm4
        movss dword[rcx + 4*r10], xmm1
        jmp helio_LBB146_695
        align 16, 0x90
helio_LBB146_696:
        mov rcx, qword[rs_gen_reg+16]
        mov edx, dword[rs_gen_reg+4]
        mov esi, eax
        and esi, 3
        mov edi, eax
        and edi, 2147483644
        xor r8d, r8d
        jmp helio_LBB146_697
        align 16, 0x90
helio_LBB146_702:
        inc r8d
        add rdx, rax
        cmp r8d, eax
        je helio_LBB146_703
helio_LBB146_697:
        xor r9d, r9d
        cmp eax, 4
        jb helio_LBB146_699
        align 16, 0x90
helio_LBB146_698:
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
        jne helio_LBB146_698
helio_LBB146_699:
        test rsi, rsi
        je helio_LBB146_702
        add r9d, edx
        mov r10, rsi
        align 16, 0x90
helio_LBB146_701:
        movsxd r9, r9d
        mov dword[rcx + 4*r9], 0
        inc r9d
        dec r10
        jne helio_LBB146_701
        jmp helio_LBB146_702
        align 16, 0x90
helio_LBB146_703:
        xorps xmm4, xmm4
        cvtsi2sd xmm4, r14d
        movapd xmm0, xmm4
        mulsd xmm0, qword[helio_LCPI146_34]
        movsd xmm1, qword[helio_LCPI146_40]
        divsd xmm0, xmm1
        addsd xmm0, qword[helio_LCPI146_36]
        xorps xmm2, xmm2
        cvtsd2ss xmm2, xmm0
        movsd qword[rbp - 48], xmm4
        movapd xmm0, xmm4
        divsd xmm0, xmm1
        movapd xmm1, xmm3
        subsd xmm1, xmm0
        xorps xmm3, xmm3
        cvtsd2ss xmm3, xmm1
        mov eax, r14d
        mov ecx, 3435973837
        imul rax, rcx
        shr rax, 34
        lea eax, [rax + 4*rax]
        mov ecx, r14d
        sub ecx, eax
        xorps xmm0, xmm0
        cvtsi2sd xmm0, ecx
        addsd xmm0, qword[helio_LCPI146_26]
        xorps xmm4, xmm4
        cvtsd2ss xmm4, xmm0
        mov edi, 1
        movss xmm0, dword[helio_LCPI146_5]
        movaps xmm1, xmm0
        call rs_gen_func_radial
        movsxd rdx, dword[rs_gen_reg+4]
        test rdx, rdx
        movss xmm4, dword[helio_LCPI146_3]
        jle helio_LBB146_715
        mov rax, qword[rs_gen_reg+16]
        lea ecx, [rdx + rdx]
        cmp edx, 1
        jne helio_LBB146_706
        xor esi, esi
        jmp helio_LBB146_708
        align 16, 0x90
helio_LBB146_706:
        mov edi, edx
        and edi, 2147483646
        xor r8d, r8d
        mov r9d, ecx
        xor esi, esi
        movss xmm2, dword[helio_LCPI146_37]
        align 16, 0x90
helio_LBB146_707:
        mov r10, r8
        sar r10, 30
        movss xmm0, dword[rax + r10]
        movsxd r9, r9d
        movss xmm1, dword[rax + 4*r9]
        mulss xmm1, xmm2
        subss xmm0, xmm1
        movss dword[rax + r10], xmm0
        lea r10, [r8 + r12]
        sar r10, 30
        movss xmm0, dword[rax + r10]
        lea r11d, [r9 + 1]
        movsxd r11, r11d
        movss xmm1, dword[rax + 4*r11]
        mulss xmm1, xmm2
        subss xmm0, xmm1
        movss dword[rax + r10], xmm0
        add rsi, 2
        add r9d, 2
        add r8, rbx
        cmp rdi, rsi
        jne helio_LBB146_707
helio_LBB146_708:
        test dl, 1
        je helio_LBB146_710
        movsxd rdx, esi
        add ecx, edx
        movsxd rcx, ecx
        movss xmm0, dword[rax + 4*rcx]
        mulss xmm0, dword[helio_LCPI146_38]
        addss xmm0, dword[rax + 4*rdx]
        movss dword[rax + 4*rdx], xmm0
helio_LBB146_710:
        xor eax, eax
        xor ecx, ecx
        align 16, 0x90
helio_LBB146_711:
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
        jl helio_LBB146_711
        test edx, edx
        jle helio_LBB146_715
        movsd xmm5, qword[rbp - 48]
        movapd xmm0, xmm5
        movsd xmm1, qword[helio_LCPI146_41]
        mulsd xmm0, xmm1
        movsd xmm2, qword[helio_LCPI146_40]
        divsd xmm0, xmm2
        subsd xmm1, xmm0
        xorps xmm0, xmm0
        cvtsd2ss xmm0, xmm1
        mulsd xmm5, qword[helio_LCPI146_42]
        divsd xmm5, xmm2
        xorps xmm1, xmm1
        cvtsd2ss xmm1, xmm5
        mulss xmm1, xmm4
        mulss xmm0, xmm4
        xor eax, eax
        xor ecx, ecx
        align 16, 0x90
helio_LBB146_714:
        mov rdx, qword[rs_gen_reg+16]
        movss xmm2, dword[rdx + rax]
        mov rsi, qword[rs_gen_reg+24]
        movsxd rdx, eax
        movzx edi, byte[rsi + rdx]
        xorps xmm3, xmm3
        cvtsi2ss xmm3, edi
        mulss xmm2, xmm1
        addss xmm3, xmm2
        cvttss2si edi, xmm3
        mov byte[rsi + rdx], dil
        mov rsi, qword[rs_gen_reg+16]
        movss xmm2, dword[rsi + rax]
        mov rsi, qword[rs_gen_reg+24]
        movzx edi, byte[rsi + rdx + 1]
        xorps xmm3, xmm3
        cvtsi2ss xmm3, edi
        mulss xmm2, xmm0
        addss xmm3, xmm2
        cvttss2si edi, xmm3
        mov byte[rsi + rdx + 1], dil
        mov rsi, qword[rs_gen_reg+16]
        movss xmm2, dword[rsi + rax]
        mov rsi, qword[rs_gen_reg+24]
        movzx edi, byte[rsi + rdx + 2]
        xorps xmm3, xmm3
        cvtsi2ss xmm3, edi
        mulss xmm2, xmm4
        addss xmm3, xmm2
        cvttss2si edi, xmm3
        mov byte[rsi + rdx + 2], dil
        mov rsi, qword[rs_gen_reg+16]
        mov edi, dword[rs_gen_reg+4]
        add edi, ecx
        movsxd rdi, edi
        movss xmm2, dword[rsi + 4*rdi]
        mulss xmm2, xmm4
        mov rsi, qword[rs_gen_reg+24]
        movzx edi, byte[rsi + rdx + 3]
        xorps xmm3, xmm3
        cvtsi2ss xmm3, edi
        addss xmm3, xmm2
        cvttss2si edi, xmm3
        mov byte[rsi + rdx + 3], dil
        inc rcx
        movsxd rdx, dword[rs_gen_reg+4]
        add rax, 4
        cmp rcx, rdx
        jl helio_LBB146_714
        jmp helio_LBB146_715
helio_LBB146_716:
        mov rax, qword[rs_gen_reg+16]
        test rax, rax
        je helio_LBB146_718
        mov dword[rax - 4], 0
helio_LBB146_718:
        mov rax, qword[rs_gen_reg+24]
        test rax, rax
        je helio_LBB146_720
        mov dword[rax - 4], 0
helio_LBB146_720:
        mov rax, 6597069766657
        mov qword[game+7528], rax
        mov edi, 3072
        call malloc
        mov rbx, rax
        mov qword[game+7544], rax
        mov eax, dword[voice_count]
        cmp eax, 15
        jb helio_LBB146_722
        xor edi, edi
        xor esi, esi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        xor r9d, r9d
        call helio_call
        mov eax, dword[voice_count]
helio_LBB146_722:
        lea ecx, [rax + 1]
        mov dword[voice_count], ecx
        mov dword[game+7536], eax
        mov eax, eax
        lea rax, [rax + 2*rax]
        lea r13, [voices]
        mov qword[r13 + 8*rax], rbx
        movsd xmm0, qword[helio_LCPI146_43]
        movups dqword[r13 + 8*rax + 8], xmm0
        mov ebx, dword[game+7532]
        mov dword[rs_sgen_reg+4], 2
        mov dword[rs_sgen_reg], ebx
        lea r14d, [8*rbx]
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
        call memset
        movss xmm0, dword[helio_LCPI146_44]
        movss xmm1, dword[helio_LCPI146_45]
        movss xmm2, dword[helio_LCPI146_46]
        movss xmm3, dword[helio_LCPI146_47]
        movss xmm4, dword[helio_LCPI146_0]
        mov edi, 1
        call rs_sgen_func_pm
        movss xmm0, dword[helio_LCPI146_48]
        mov edi, 1
        call rs_sgen_func_normalize
        mov ecx, dword[rs_sgen_reg]
        test ecx, ecx
        jle helio_LBB146_723
        mov rax, qword[rs_sgen_reg+8]
        mov dword[rax], 0
        cmp ecx, 1
        jne helio_LBB146_725
        mov ecx, 1
        mov rsi, qword[rs_sgen_reg+16]
        movss xmm6, dword[helio_LCPI146_0]
        jmp helio_LBB146_730
helio_LBB146_723:
        mov rsi, qword[rs_sgen_reg+16]
        jmp helio_LBB146_732
helio_LBB146_725:
        mov ebx, 1
        xor r14d, r14d
        movsd xmm5, qword[helio_LCPI146_49]
        movsd xmm4, qword[helio_LCPI146_16]
        movss xmm6, dword[helio_LCPI146_0]
        jmp helio_LBB146_726
        align 16, 0x90
helio_LBB146_728:
        movss xmm0, dword[rax + 4*rbx - 4]
        lea edx, [rbx + rcx]
        movsxd rdx, edx
        addss xmm0, dword[rax + 4*rdx]
        lea edx, [r14 + rcx]
        movsxd rdx, edx
        subss xmm0, dword[rax + 4*rdx]
        mulss xmm0, xmm1
        movss dword[rax + 4*rbx], xmm0
        inc rbx
        movsxd rdx, ecx
        inc r14
        cmp rbx, rdx
        jge helio_LBB146_729
helio_LBB146_726:
        xorps xmm0, xmm0
        cvtsi2ss xmm0, ebx
        xorps xmm1, xmm1
        cvtsi2ss xmm1, ecx
        divss xmm0, xmm1
        xorps xmm2, xmm2
        cvtss2sd xmm2, xmm0
        movapd xmm3, xmm4
        xorps xmm1, xmm1
        mulss xmm0, xmm1
        cvtss2sd xmm0, xmm0
        subsd xmm3, xmm2
        addsd xmm0, xmm3
        cvtsd2ss xmm0, xmm0
        cvtss2sd xmm0, xmm0
        ucomisd xmm5, xmm0
        ja helio_LBB146_728
        call helio_log
        mulsd xmm0, qword[helio_LCPI146_50]
        call exp
        movsd xmm5, qword[helio_LCPI146_49]
        movss xmm6, dword[helio_LCPI146_0]
        movsd xmm4, qword[helio_LCPI146_16]
        xorps xmm1, xmm1
        cvtsd2ss xmm1, xmm0
        mov rax, qword[rs_sgen_reg+8]
        mov ecx, dword[rs_sgen_reg]
        jmp helio_LBB146_728
helio_LBB146_729:
        mov rsi, qword[rs_sgen_reg+16]
        test ecx, ecx
        jle helio_LBB146_732
helio_LBB146_730:
        mov ecx, ecx
        xor edx, edx
        movss xmm0, dword[helio_LCPI146_51]
        movss xmm1, dword[helio_LCPI146_52]
        movss xmm2, dword[helio_LCPI146_53]
        xor edi, edi
        align 16, 0x90
helio_LBB146_731:
        mov r8, rdx
        sar r8, 30
        movss xmm3, dword[rax + r8]
        movaps xmm4, xmm6
        minss xmm4, xmm3
        mulss xmm4, xmm0
        cmpltss xmm3, xmm1
        movaps xmm5, xmm3
        andnps xmm5, xmm4
        andps xmm3, xmm2
        orps xmm3, xmm5
        cvttss2si r8d, xmm3
        mov word[rsi + 2*rdi], r8w
        inc rdi
        add rdx, r12
        cmp rcx, rdi
        jne helio_LBB146_731
helio_LBB146_732:
        mov rdi, qword[game+7544]
        mov edx, dword[game+7532]
        add edx, edx
        call memcpy
        mov rax, qword[rs_sgen_reg+8]
        test rax, rax
        je helio_LBB146_734
        mov dword[rax - 4], 0
helio_LBB146_734:
        mov rax, qword[rs_sgen_reg+16]
        test rax, rax
        je helio_LBB146_736
        mov dword[rax - 4], 0
helio_LBB146_736:
        mov rax, qword[game+7544]
        mov ecx, dword[game+7532]
        mov edx, dword[game+7536]
        lea rdx, [rdx + 2*rdx]
        mov qword[r13 + 8*rdx], rax
        mov dword[r13 + 8*rdx + 8], ecx
        mov dword[r13 + 8*rdx + 12], ecx
        mov qword[r13 + 8*rdx + 16], 0
        mov rax, 17592186044417
        mov qword[game+7552], rax
        mov edi, 8192
        call malloc
        mov rbx, rax
        mov qword[game+7568], rax
        mov eax, dword[voice_count]
        cmp eax, 15
        jb helio_LBB146_738
        xor edi, edi
        xor esi, esi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        xor r9d, r9d
        call helio_call
        mov eax, dword[voice_count]
helio_LBB146_738:
        lea ecx, [rax + 1]
        mov dword[voice_count], ecx
        mov dword[game+7560], eax
        mov eax, eax
        lea rax, [rax + 2*rax]
        mov qword[r13 + 8*rax], rbx
        movsd xmm0, qword[helio_LCPI146_54]
        movups dqword[r13 + 8*rax + 8], xmm0
        mov ebx, dword[game+7556]
        mov dword[rs_sgen_reg+4], 2
        mov dword[rs_sgen_reg], ebx
        lea r14d, [8*rbx]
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
        call memset
        movss xmm0, dword[helio_LCPI146_55]
        movss xmm1, dword[helio_LCPI146_56]
        movss xmm2, dword[helio_LCPI146_57]
        movss xmm3, dword[helio_LCPI146_58]
        movss xmm4, dword[helio_LCPI146_59]
        mov edi, 1
        call rs_sgen_func_pm
        movss xmm0, dword[helio_LCPI146_48]
        mov edi, 1
        call rs_sgen_func_normalize
        movss xmm0, dword[helio_LCPI146_0]
        movss xmm2, dword[helio_LCPI146_60]
        xorps xmm1, xmm1
        xor edi, edi
        mov esi, 1
        call rs_sgen_func_lowpass
        movss xmm6, dword[helio_LCPI146_0]
        movsxd rax, dword[rs_sgen_reg]
        mov rsi, qword[rs_sgen_reg+16]
        test rax, rax
        jle helio_LBB146_741
        mov rcx, qword[rs_sgen_reg+8]
        xor edx, edx
        movss xmm0, dword[helio_LCPI146_51]
        movss xmm1, dword[helio_LCPI146_52]
        movss xmm2, dword[helio_LCPI146_53]
        align 16, 0x90
helio_LBB146_740:
        movss xmm3, dword[rcx + 4*rdx]
        movaps xmm4, xmm6
        minss xmm4, xmm3
        mulss xmm4, xmm0
        cmpltss xmm3, xmm1
        movaps xmm5, xmm3
        andnps xmm5, xmm4
        andps xmm3, xmm2
        orps xmm3, xmm5
        cvttss2si edi, xmm3
        mov word[rsi + 2*rdx], di
        inc rdx
        cmp rax, rdx
        jne helio_LBB146_740
helio_LBB146_741:
        mov rdi, qword[game+7568]
        mov edx, dword[game+7556]
        add edx, edx
        call memcpy
        mov rax, qword[rs_sgen_reg+8]
        test rax, rax
        je helio_LBB146_743
        mov dword[rax - 4], 0
helio_LBB146_743:
        mov rax, qword[rs_sgen_reg+16]
        test rax, rax
        je helio_LBB146_745
        mov dword[rax - 4], 0
helio_LBB146_745:
        mov rax, qword[game+7568]
        mov ecx, dword[game+7556]
        mov edx, dword[game+7560]
        lea rdx, [rdx + 2*rdx]
        mov qword[r13 + 8*rdx], rax
        mov dword[r13 + 8*rdx + 8], ecx
        mov dword[r13 + 8*rdx + 12], ecx
        mov qword[r13 + 8*rdx + 16], 0
        mov r14, 4398046511105
        mov qword[game+7576], r14
        mov edi, 2048
        call malloc
        mov rbx, rax
        mov qword[game+7592], rax
        mov eax, dword[voice_count]
        cmp eax, 15
        jb helio_LBB146_747
        xor edi, edi
        xor esi, esi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        xor r9d, r9d
        call helio_call
        mov eax, dword[voice_count]
helio_LBB146_747:
        lea ecx, [rax + 1]
        mov dword[voice_count], ecx
        mov dword[game+7584], eax
        mov edx, eax
        lea rax, [rdx + 2*rdx]
        mov qword[r13 + 8*rax], rbx
        movsd xmm0, qword[helio_LCPI146_61]
        movupd dqword[r13 + 8*rax + 8], xmm0
        mov eax, dword[game+7580]
        test eax, eax
        jle helio_LBB146_810
        xor ebx, ebx
        align 16, 0x90
helio_LBB146_749:
        xorps xmm0, xmm0
        cvtsi2sd xmm0, ebx
        xorps xmm1, xmm1
        cvtsi2sd xmm1, eax
        divsd xmm0, xmm1
        movsd xmm2, qword[helio_LCPI146_16]
        xorps xmm1, xmm1
        cvtsi2ss xmm1, ebx
        subsd xmm2, xmm0
        movsd qword[rbp - 48], xmm2
        mulss xmm1, dword[helio_LCPI146_62]
        xorps xmm0, xmm0
        cvtss2sd xmm0, xmm1
        call sin
        mulsd xmm0, qword[rbp - 48]
        mulsd xmm0, qword[helio_LCPI146_63]
        cvttsd2si eax, xmm0
        mov rcx, qword[game+7592]
        mov word[rcx + 2*rbx], ax
        inc rbx
        movsxd rax, dword[game+7580]
        cmp rbx, rax
        jl helio_LBB146_749
        mov edx, dword[game+7584]
        jmp helio_LBB146_751
helio_LBB146_810:
        mov rcx, qword[game+7592]
helio_LBB146_751:
        lea rdx, [rdx + 2*rdx]
        mov qword[r13 + 8*rdx], rcx
        mov dword[r13 + 8*rdx + 8], eax
        mov dword[r13 + 8*rdx + 12], eax
        mov qword[r13 + 8*rdx + 16], 0
        mov qword[game+7600], r14
        mov edi, 2048
        call malloc
        mov rbx, rax
        mov qword[game+7616], rax
        mov eax, dword[voice_count]
        cmp eax, 15
        jb helio_LBB146_753
        xor edi, edi
        xor esi, esi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        xor r9d, r9d
        call helio_call
        mov eax, dword[voice_count]
helio_LBB146_753:
        lea ecx, [rax + 1]
        mov dword[voice_count], ecx
        mov dword[game+7608], eax
        mov edx, eax
        lea rax, [rdx + 2*rdx]
        mov qword[r13 + 8*rax], rbx
        movsd xmm0, qword[helio_LCPI146_61]
        movupd dqword[r13 + 8*rax + 8], xmm0
        mov eax, dword[game+7604]
        test eax, eax
        jle helio_LBB146_811
        xor ebx, ebx
        align 16, 0x90
helio_LBB146_755:
        xorps xmm0, xmm0
        cvtsi2sd xmm0, ebx
        xorps xmm1, xmm1
        cvtsi2sd xmm1, eax
        divsd xmm0, xmm1
        movsd xmm2, qword[helio_LCPI146_16]
        xorps xmm1, xmm1
        cvtsi2ss xmm1, ebx
        subsd xmm2, xmm0
        movsd qword[rbp - 48], xmm2
        mulss xmm1, dword[helio_LCPI146_64]
        xorps xmm0, xmm0
        cvtss2sd xmm0, xmm1
        call sin
        mulsd xmm0, qword[rbp - 48]
        mulsd xmm0, qword[helio_LCPI146_63]
        cvttsd2si eax, xmm0
        mov rcx, qword[game+7616]
        mov word[rcx + 2*rbx], ax
        inc rbx
        movsxd rax, dword[game+7604]
        cmp rbx, rax
        jl helio_LBB146_755
        mov edx, dword[game+7608]
        jmp helio_LBB146_757
helio_LBB146_811:
        mov rcx, qword[game+7616]
helio_LBB146_757:
        lea rdx, [rdx + 2*rdx]
        mov qword[r13 + 8*rdx], rcx
        mov dword[r13 + 8*rdx + 8], eax
        mov dword[r13 + 8*rdx + 12], eax
        mov qword[r13 + 8*rdx + 16], 0
        xor ebx, ebx
        lea rcx, [game]
        jmp helio_LBB146_758
        align 16, 0x90
helio_LBB146_773:
        inc rbx
        cmp rbx, 8
        je helio_LBB146_774
helio_LBB146_758:
        lea r14, [rbx + 2*rbx]
        mov rax, 236223201280001
        mov qword[rcx + 8*r14 + 7624], rax
        mov edi, 110000
        call malloc
        lea rcx, [game]
        mov r15, rax
        mov qword[rcx + 8*r14 + 7640], rax
        mov eax, dword[voice_count]
        cmp eax, 15
        jb helio_LBB146_760
        xor edi, edi
        xor esi, esi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        xor r9d, r9d
        call helio_call
        lea rcx, [game]
        mov eax, dword[voice_count]
helio_LBB146_760:
        lea r14, [rcx + 8*r14]
        add r14, 7624
        lea ecx, [rax + 1]
        mov dword[voice_count], ecx
        mov dword[r14 + 8], eax
        mov eax, eax
        lea rax, [rax + 2*rax]
        mov qword[r13 + 8*rax], r15
        movsd xmm0, qword[helio_LCPI146_65]
        movups dqword[r13 + 8*rax + 8], xmm0
        mov rax, 12884956888
        mov qword[rs_sgen_reg], rax
        mov edi, 660000
        call malloc
        mov qword[rs_sgen_reg+8], rax
        mov edi, 110000
        call malloc
        mov qword[rs_sgen_reg+16], rax
        mov rdi, qword[rs_sgen_reg+8]
        xor esi, esi
        mov edx, 660000
        call memset
        mov rdi, qword[rs_sgen_reg+16]
        xor esi, esi
        mov edx, 110000
        call memset
        movsxd rax, dword[rs_sgen_reg]
        test rax, rax
        movsd xmm1, qword[helio_LCPI146_16]
        movsd xmm2, qword[helio_LCPI146_66]
        jle helio_LBB146_763
        mov rcx, qword[rs_sgen_reg+8]
        lea edx, [rax + rax]
        mov esi, 8192000
        xor edi, edi
        align 16, 0x90
helio_LBB146_762:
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
        jne helio_LBB146_762
helio_LBB146_763:
        xorps xmm0, xmm0
        cvtsi2sd xmm0, ebx
        mulsd xmm0, qword[helio_LCPI146_32]
        mulsd xmm0, qword[helio_LCPI146_35]
        addsd xmm0, qword[helio_LCPI146_67]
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
        mov dword[phaser_dmax], 1025978117
        mov dword[phaser_lfoInc], 957018210
        mov ecx, dword[rs_sgen_reg]
        lea eax, [rcx + 12]
        test eax, eax
        jle helio_LBB146_766
        xor r15d, r15d
        mov rsi, qword[rs_sgen_reg+8]
        align 16, 0x90
helio_LBB146_765:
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
        jl helio_LBB146_765
helio_LBB146_766:
        xor edi, edi
        movss xmm0, dword[helio_LCPI146_0]
        call rs_sgen_func_normalize
        xorpd xmm1, xmm1
        mov edi, 2
        xor esi, esi
        movss xmm0, dword[helio_LCPI146_48]
        movss xmm2, dword[helio_LCPI146_68]
        call rs_sgen_func_lowpass
        mov edi, 2
        movss xmm0, dword[helio_LCPI146_5]
        call rs_sgen_func_normalize
        movss xmm6, dword[helio_LCPI146_0]
        movsxd rax, dword[rs_sgen_reg]
        mov rsi, qword[rs_sgen_reg+16]
        test rax, rax
        movss xmm3, dword[helio_LCPI146_51]
        movss xmm4, dword[helio_LCPI146_52]
        movss xmm5, dword[helio_LCPI146_53]
        jle helio_LBB146_769
        mov rcx, qword[rs_sgen_reg+8]
        lea edx, [rax + rax]
        xor edi, edi
        align 16, 0x90
helio_LBB146_768:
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
        jne helio_LBB146_768
helio_LBB146_769:
        mov rdi, qword[r14 + 16]
        mov edx, 110000
        call memcpy
        mov rax, qword[r14 + 16]
        mov ecx, dword[r14 + 4]
        mov edx, dword[r14 + 8]
        lea rdx, [rdx + 2*rdx]
        mov qword[r13 + 8*rdx], rax
        mov dword[r13 + 8*rdx + 8], ecx
        mov dword[r13 + 8*rdx + 12], ecx
        mov qword[r13 + 8*rdx + 16], 0
        mov rax, qword[rs_sgen_reg+8]
        test rax, rax
        je helio_LBB146_771
        mov dword[rax - 4], 0
helio_LBB146_771:
        mov rax, qword[rs_sgen_reg+16]
        test rax, rax
        lea rcx, [game]
        je helio_LBB146_773
        mov dword[rax - 4], 0
        jmp helio_LBB146_773
helio_LBB146_774:
        mov rax, 408021893120001
        mov qword[game+7840], rax
        mov edi, 190000
        call malloc
        mov rbx, rax
        mov qword[game+7856], rax
        mov eax, dword[voice_count]
        cmp eax, 15
        jb helio_LBB146_776
        xor edi, edi
        xor esi, esi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        xor r9d, r9d
        call helio_call
        mov eax, dword[voice_count]
helio_LBB146_776:
        lea ecx, [rax + 1]
        mov dword[voice_count], ecx
        mov dword[game+7848], eax
        mov eax, eax
        lea rax, [rax + 2*rax]
        mov qword[r13 + 8*rax], rbx
        movsd xmm0, qword[helio_LCPI146_69]
        movups dqword[r13 + 8*rax + 8], xmm0
        mov rax, 12884996888
        mov qword[rs_sgen_reg], rax
        mov edi, 1140000
        call malloc
        mov qword[rs_sgen_reg+8], rax
        mov edi, 190000
        call malloc
        mov qword[rs_sgen_reg+16], rax
        mov rdi, qword[rs_sgen_reg+8]
        xor esi, esi
        mov edx, 1140000
        call memset
        mov rdi, qword[rs_sgen_reg+16]
        xor esi, esi
        mov edx, 190000
        call memset
        movsxd rax, dword[rs_sgen_reg]
        test rax, rax
        movsd xmm1, qword[helio_LCPI146_16]
        movsd xmm2, qword[helio_LCPI146_66]
        jle helio_LBB146_779
        mov rcx, qword[rs_sgen_reg+8]
        lea edx, [rax + rax]
        mov esi, 8192000
        xor edi, edi
        align 16, 0x90
helio_LBB146_778:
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
        jne helio_LBB146_778
helio_LBB146_779:
        lea rdi, [phaser_alps_a1]
        xor ebx, ebx
        xor esi, esi
        mov edx, 24
        call memset
        lea rdi, [phaser_alps_zm1]
        xor esi, esi
        mov edx, 24
        call memset
        mov dword[phaser_sample_rate], 1194083328
        mov dword[phaser_fb], 1063675494
        mov dword[phaser_lfoPhase], 1099274650
        mov dword[phaser_depth], 1086324736
        mov dword[phaser_zm1], 0
        mov dword[phaser_dmin], 957262293
        mov dword[phaser_dmax], 999594899
        mov dword[phaser_lfoInc], 949902414
        mov ecx, dword[rs_sgen_reg]
        lea eax, [rcx + 12]
        test eax, eax
        jle helio_LBB146_782
        mov rsi, qword[rs_sgen_reg+8]
        align 16, 0x90
helio_LBB146_781:
        mov eax, ebx
        cdq
        idiv ecx
        mov edi, edx
        lea eax, [rdi + 2*rcx]
        cdqe
        movss xmm0, dword[rsi + 4*rax]
        call phaser_update_sample
        mov rsi, qword[rs_sgen_reg+8]
        mov ecx, dword[rs_sgen_reg]
        mov eax, ebx
        cdq
        idiv ecx
        movss dword[rsi + 4*rdx], xmm0
        inc ebx
        lea eax, [rcx + 12]
        cmp ebx, eax
        jl helio_LBB146_781
helio_LBB146_782:
        movss xmm0, dword[helio_LCPI146_0]
        xor edi, edi
        call rs_sgen_func_normalize
        movss xmm0, dword[helio_LCPI146_37]
        movss xmm2, dword[helio_LCPI146_70]
        xorpd xmm1, xmm1
        mov edi, 2
        xor esi, esi
        call rs_sgen_func_lowpass
        movss xmm0, dword[helio_LCPI146_5]
        mov edi, 2
        call rs_sgen_func_normalize
        movss xmm6, dword[helio_LCPI146_0]
        movsxd rax, dword[rs_sgen_reg]
        mov rsi, qword[rs_sgen_reg+16]
        test rax, rax
        movss xmm3, dword[helio_LCPI146_51]
        movss xmm4, dword[helio_LCPI146_52]
        movss xmm5, dword[helio_LCPI146_53]
        jle helio_LBB146_785
        mov rcx, qword[rs_sgen_reg+8]
        lea edx, [rax + rax]
        xor edi, edi
        align 16, 0x90
helio_LBB146_784:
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
        jne helio_LBB146_784
helio_LBB146_785:
        mov rdi, qword[game+7856]
        mov edx, 190000
        call memcpy
        mov rax, qword[game+7856]
        mov ecx, dword[game+7844]
        mov edx, dword[game+7848]
        lea rdx, [rdx + 2*rdx]
        mov qword[r13 + 8*rdx], rax
        mov dword[r13 + 8*rdx + 8], ecx
        mov dword[r13 + 8*rdx + 12], ecx
        mov qword[r13 + 8*rdx + 16], 0
        mov rax, qword[rs_sgen_reg+8]
        test rax, rax
        je helio_LBB146_787
        mov dword[rax - 4], 0
helio_LBB146_787:
        mov rax, qword[rs_sgen_reg+16]
        test rax, rax
        je helio_LBB146_789
        mov dword[rax - 4], 0
helio_LBB146_789:
        mov rax, 76828374990849
        mov qword[game+7816], rax
        mov edi, 35776
        call malloc
        mov rbx, rax
        mov qword[game+7832], rax
        mov eax, dword[voice_count]
        cmp eax, 15
        jb helio_LBB146_791
        xor edi, edi
        xor esi, esi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        xor r9d, r9d
        call helio_call
        mov eax, dword[voice_count]
helio_LBB146_791:
        lea ecx, [rax + 1]
        mov dword[voice_count], ecx
        mov dword[game+7824], eax
        mov eax, eax
        lea rax, [rax + 2*rax]
        mov qword[r13 + 8*rax], rbx
        movsd xmm0, qword[helio_LCPI146_71]
        movups dqword[r13 + 8*rax + 8], xmm0
        mov rax, 12884919776
        mov qword[rs_sgen_reg], rax
        mov edi, 214656
        call malloc
        mov qword[rs_sgen_reg+8], rax
        mov edi, 35776
        call malloc
        mov qword[rs_sgen_reg+16], rax
        mov rdi, qword[rs_sgen_reg+8]
        xor esi, esi
        mov edx, 214656
        call memset
        mov rdi, qword[rs_sgen_reg+16]
        xor esi, esi
        mov edx, 35776
        call memset
        movsxd rax, dword[rs_sgen_reg]
        test rax, rax
        movsd xmm1, qword[helio_LCPI146_16]
        movsd xmm2, qword[helio_LCPI146_66]
        jle helio_LBB146_794
        mov rcx, qword[rs_sgen_reg+8]
        lea edx, [rax + rax]
        mov esi, 8192000
        xor edi, edi
        align 16, 0x90
helio_LBB146_793:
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
        jne helio_LBB146_793
helio_LBB146_794:
        lea rdi, [phaser_alps_a1]
        xor ebx, ebx
        xor esi, esi
        mov edx, 24
        call memset
        lea rdi, [phaser_alps_zm1]
        xor esi, esi
        mov edx, 24
        call memset
        mov dword[phaser_sample_rate], 1194083328
        mov dword[phaser_fb], 1063675494
        mov dword[phaser_lfoPhase], 1094189056
        mov dword[phaser_depth], 1098907648
        mov dword[phaser_zm1], 0
        mov dword[phaser_dmin], 974818641
        mov dword[phaser_dmax], 1030847695
        mov dword[phaser_lfoInc], 965749498
        mov ecx, dword[rs_sgen_reg]
        lea eax, [rcx + 12]
        test eax, eax
        jle helio_LBB146_797
        mov rsi, qword[rs_sgen_reg+8]
        align 16, 0x90
helio_LBB146_796:
        mov eax, ebx
        cdq
        idiv ecx
        mov edi, edx
        lea eax, [rdi + 2*rcx]
        cdqe
        movss xmm0, dword[rsi + 4*rax]
        call phaser_update_sample
        mov rsi, qword[rs_sgen_reg+8]
        mov ecx, dword[rs_sgen_reg]
        mov eax, ebx
        cdq
        idiv ecx
        movss dword[rsi + 4*rdx], xmm0
        inc ebx
        lea eax, [rcx + 12]
        cmp ebx, eax
        jl helio_LBB146_796
helio_LBB146_797:
        movss xmm0, dword[helio_LCPI146_0]
        xor edi, edi
        call rs_sgen_func_normalize
        movss xmm1, dword[helio_LCPI146_14]
        movss xmm2, dword[helio_LCPI146_68]
        mov edi, 2
        xor esi, esi
        movss xmm0, dword[helio_LCPI146_0]
        call rs_sgen_func_highpass
        movss xmm0, dword[helio_LCPI146_5]
        mov edi, 2
        call rs_sgen_func_normalize
        movss xmm6, dword[helio_LCPI146_0]
        movsxd rax, dword[rs_sgen_reg]
        mov rsi, qword[rs_sgen_reg+16]
        test rax, rax
        movss xmm3, dword[helio_LCPI146_51]
        movss xmm4, dword[helio_LCPI146_52]
        movss xmm5, dword[helio_LCPI146_53]
        jle helio_LBB146_800
        mov rcx, qword[rs_sgen_reg+8]
        lea edx, [rax + rax]
        xor edi, edi
        align 16, 0x90
helio_LBB146_799:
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
        jne helio_LBB146_799
helio_LBB146_800:
        mov rdi, qword[game+7832]
        mov edx, 35776
        call memcpy
        mov rax, qword[game+7832]
        mov ecx, dword[game+7820]
        mov edx, dword[game+7824]
        lea rdx, [rdx + 2*rdx]
        mov qword[r13 + 8*rdx], rax
        mov dword[r13 + 8*rdx + 8], ecx
        mov dword[r13 + 8*rdx + 12], ecx
        mov qword[r13 + 8*rdx + 16], 0
        mov rax, qword[rs_sgen_reg+8]
        test rax, rax
        je helio_LBB146_802
        mov dword[rax - 4], 0
helio_LBB146_802:
        mov rax, qword[rs_sgen_reg+16]
        test rax, rax
        je helio_LBB146_804
        mov dword[rax - 4], 0
helio_LBB146_804:
        mov rax, 562949953421313
        mov qword[game+7864], rax
        mov edi, 262144
        call malloc
        mov qword[game+7880], rax
        mov ecx, dword[voice_count]
        cmp ecx, 15
        jb helio_LBB146_806
        xor edi, edi
        xor esi, esi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        xor r9d, r9d
        call helio_call
        mov ecx, dword[voice_count]
        mov rax, qword[game+7880]
helio_LBB146_806:
        lea edx, [rcx + 1]
        mov dword[voice_count], edx
        mov dword[game+7872], ecx
        xor edx, edx
        align 16, 0x90
helio_LBB146_807:
        mov esi, edx
        shr esi, 11
        mov edi, edx
        shr edi, 7
        or edi, esi
        mov esi, edx
        shr esi, 5
        or esi, edx
        or esi, edi
        movzx esi, sil
        imul esi, esi, 70
        mov word[rax + 2*rdx], si
        lea esi, [rdx + 1]
        mov edi, esi
        mov r8d, esi
        shr r8d, 5
        or r8d, esi
        shr esi, 11
        shr edi, 7
        or edi, esi
        or r8d, edi
        movzx esi, r8b
        imul esi, esi, 70
        mov word[rax + 2*rdx + 2], si
        add rdx, 2
        cmp rdx, 131072
        jne helio_LBB146_807
        mov ecx, ecx
        lea rcx, [rcx + 2*rcx]
        mov edx, dword[game+7868]
        mov qword[r13 + 8*rcx], rax
        mov dword[r13 + 8*rcx + 8], edx
        mov dword[r13 + 8*rcx + 20], 0
        mov qword[r13 + 8*rcx + 12], r12
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
helio_LBB146_114:
        xor edi, edi
        test dl, 1
        jne helio_LBB146_119
        jmp helio_LBB146_120
helio_LBB146_121:
        xor esi, esi
        test dl, 1
        jne helio_LBB146_126
        jmp helio_LBB146_127
helio_LBB146_169:
        xor edi, edi
        test dl, 1
        jne helio_LBB146_174
        jmp helio_LBB146_175
helio_LBB146_176:
        xor esi, esi
        test dl, 1
        jne helio_LBB146_181
        jmp helio_LBB146_182
helio_LBB146_224:
        xor edi, edi
        test dl, 1
        jne helio_LBB146_229
        jmp helio_LBB146_230
helio_LBB146_231:
        xor esi, esi
        test dl, 1
        jne helio_LBB146_236
        jmp helio_LBB146_237
helio_LBB146_279:
        xor edi, edi
        test dl, 1
        jne helio_LBB146_284
        jmp helio_LBB146_285
helio_LBB146_286:
        xor esi, esi
        test dl, 1
        jne helio_LBB146_291
        jmp helio_LBB146_292
        align 16, 0x90
GameTerm:
        push rbp
        mov rbp, rsp
        mov eax, 1392
        lea rcx, [game]
        jmp helio_LBB147_1
        align 16, 0x90
helio_LBB147_5:
        mov dword[rax + rcx - 16], 0
        add rax, 48
        cmp rax, 7536
        je helio_LBB147_6
helio_LBB147_1:
        mov rdx, qword[rax + rcx - 24]
        test rdx, rdx
        je helio_LBB147_3
        mov dword[rdx - 4], 0
helio_LBB147_3:
        mov dword[rax + rcx - 40], 0
        mov rdx, qword[rax + rcx]
        test rdx, rdx
        je helio_LBB147_5
        mov dword[rdx - 4], 0
        jmp helio_LBB147_5
helio_LBB147_6:
        mov rax, qword[game+24]
        test rax, rax
        je helio_LBB147_8
        mov dword[rax - 4], 0
helio_LBB147_8:
        mov rax, qword[game+7960]
        test rax, rax
        je helio_LBB147_10
        mov dword[rax - 4], 0
helio_LBB147_10:
        mov rax, qword[game+16]
        test rax, rax
        je helio_LBB147_12
        mov dword[rax - 4], 0
helio_LBB147_12:
        mov dword[game], 0
        mov rax, qword[game+48]
        test rax, rax
        je helio_LBB147_14
        mov dword[rax - 4], 0
helio_LBB147_14:
        mov dword[game+32], 0
        mov rax, qword[game+72]
        test rax, rax
        je helio_LBB147_16
        mov dword[rax - 4], 0
helio_LBB147_16:
        mov dword[game+56], 0
        mov rax, qword[game+96]
        test rax, rax
        je helio_LBB147_18
        mov dword[rax - 4], 0
helio_LBB147_18:
        mov dword[game+80], 0
        mov rax, qword[game+7512]
        test rax, rax
        je helio_LBB147_20
        mov dword[rax - 4], 0
helio_LBB147_20:
        mov dword[game+7496], 0
        mov rax, qword[game+216]
        test rax, rax
        je helio_LBB147_22
        mov dword[rax - 4], 0
helio_LBB147_22:
        mov dword[game+200], 0
        mov rax, qword[game+240]
        test rax, rax
        je helio_LBB147_24
        mov dword[rax - 4], 0
helio_LBB147_24:
        mov dword[game+224], 0
        mov rax, qword[game+264]
        test rax, rax
        je helio_LBB147_26
        mov dword[rax - 4], 0
helio_LBB147_26:
        mov dword[game+248], 0
        mov rax, qword[game+288]
        test rax, rax
        je helio_LBB147_28
        mov dword[rax - 4], 0
helio_LBB147_28:
        mov dword[game+272], 0
        mov rax, qword[game+312]
        test rax, rax
        je helio_LBB147_30
        mov dword[rax - 4], 0
helio_LBB147_30:
        mov dword[game+296], 0
        mov rax, qword[game+336]
        test rax, rax
        je helio_LBB147_32
        mov dword[rax - 4], 0
helio_LBB147_32:
        mov dword[game+320], 0
        mov rax, qword[game+360]
        test rax, rax
        je helio_LBB147_34
        mov dword[rax - 4], 0
helio_LBB147_34:
        mov dword[game+344], 0
        mov rax, qword[game+384]
        test rax, rax
        je helio_LBB147_36
        mov dword[rax - 4], 0
helio_LBB147_36:
        mov dword[game+368], 0
        mov dword[game+7840], 0
        mov rax, qword[game+7856]
        test rax, rax
        je helio_LBB147_38
        mov dword[rax - 4], 0
helio_LBB147_38:
        mov dword[game+7816], 0
        mov rax, qword[game+7832]
        test rax, rax
        je helio_LBB147_40
        mov dword[rax - 4], 0
helio_LBB147_40:
        mov dword[game+7864], 0
        mov rax, qword[game+7880]
        test rax, rax
        je helio_LBB147_42
        mov dword[rax - 4], 0
helio_LBB147_42:
        mov dword[game+7624], 0
        mov rax, qword[game+7640]
        test rax, rax
        je helio_LBB147_44
        mov dword[rax - 4], 0
helio_LBB147_44:
        mov dword[game+7648], 0
        mov rax, qword[game+7664]
        test rax, rax
        je helio_LBB147_46
        mov dword[rax - 4], 0
helio_LBB147_46:
        mov dword[game+7672], 0
        mov rax, qword[game+7688]
        test rax, rax
        je helio_LBB147_48
        mov dword[rax - 4], 0
helio_LBB147_48:
        mov dword[game+7696], 0
        mov rax, qword[game+7712]
        test rax, rax
        je helio_LBB147_50
        mov dword[rax - 4], 0
helio_LBB147_50:
        mov dword[game+7720], 0
        mov rax, qword[game+7736]
        test rax, rax
        je helio_LBB147_52
        mov dword[rax - 4], 0
helio_LBB147_52:
        mov dword[game+7744], 0
        mov rax, qword[game+7760]
        test rax, rax
        je helio_LBB147_54
        mov dword[rax - 4], 0
helio_LBB147_54:
        mov dword[game+7768], 0
        mov rax, qword[game+7784]
        test rax, rax
        je helio_LBB147_56
        mov dword[rax - 4], 0
helio_LBB147_56:
        mov dword[game+7792], 0
        mov rax, qword[game+7808]
        test rax, rax
        je helio_LBB147_58
        mov dword[rax - 4], 0
helio_LBB147_58:
        mov dword[game+7528], 0
        mov rax, qword[game+7544]
        test rax, rax
        je helio_LBB147_60
        mov dword[rax - 4], 0
helio_LBB147_60:
        mov dword[game+7552], 0
        mov rax, qword[game+7568]
        test rax, rax
        je helio_LBB147_62
        mov dword[rax - 4], 0
helio_LBB147_62:
        mov dword[game+7576], 0
        mov rax, qword[game+7592]
        test rax, rax
        je helio_LBB147_64
        mov dword[rax - 4], 0
helio_LBB147_64:
        mov dword[game+7600], 0
        mov rax, qword[game+7616]
        test rax, rax
        je helio_LBB147_66
        mov dword[rax - 4], 0
helio_LBB147_66:
        pop rbp
        ret
        align 16, 0x90
GameKeyDown:
        push rbp
        mov rbp, rsp
        cmp edi, 74
        jg helio_LBB148_5
        cmp edi, 30
        je helio_LBB148_9
        cmp edi, 57
        je helio_LBB148_11
        cmp edi, 72
        jne helio_LBB148_13
        or byte[game+7896], 4
        jmp helio_LBB148_13
helio_LBB148_5:
        cmp edi, 80
        je helio_LBB148_10
        cmp edi, 77
        je helio_LBB148_12
        cmp edi, 75
        jne helio_LBB148_13
        or byte[game+7896], 1
        jmp helio_LBB148_13
helio_LBB148_9:
        or byte[game+7896], 16
        mov dword[game+7928], 1
        jmp helio_LBB148_13
helio_LBB148_10:
        or byte[game+7896], 2
        jmp helio_LBB148_13
helio_LBB148_11:
        mov eax, dword[game+7848]
        lea rax, [rax + 2*rax]
        lea rcx, [voices]
        mov qword[rcx + 8*rax + 12], 0
        jmp helio_LBB148_13
helio_LBB148_12:
        or byte[game+7896], 8
helio_LBB148_13:
        mov eax, dword[game+7888]
        test eax, eax
        je helio_LBB148_20
helio_LBB148_14:
        xor eax, 1
        xor edi, 1
        or edi, eax
        jne helio_LBB148_19
        mov dword[game+7888], 0
        mov rax, -4294967292
        mov qword[game+7900], rax
        mov rax, qword[menu_titles+32]
        mov rdx, qword[rax]
        test rdx, rdx
        je helio_LBB148_19
        xor ecx, ecx
        align 16, 0x90
helio_LBB148_17:
        cmp byte[rdx], 32
        jne helio_LBB148_33
        inc ecx
        movsxd rdx, ecx
        mov rdx, qword[rax + 8*rdx]
        test rdx, rdx
        jne helio_LBB148_17
helio_LBB148_19:
        pop rbp
        ret
helio_LBB148_20:
        cmp edi, 74
        jg helio_LBB148_27
        cmp edi, 1
        je helio_LBB148_34
        cmp edi, 28
        je helio_LBB148_40
        cmp edi, 72
        jne helio_LBB148_19
        or byte[game+7896], 4
        mov ecx, dword[game+7904]
        movsxd rdx, dword[game+7900]
        lea rsi, [menu_titles]
        align 16, 0x90
helio_LBB148_25:
        sub ecx, 1
        jb helio_LBB148_14
        mov r8, qword[rsi + 8*rdx]
        movsxd r9, ecx
        mov r8, qword[r8 + 8*r9]
        cmp byte[r8], 32
        je helio_LBB148_25
        jmp helio_LBB148_39
helio_LBB148_27:
        cmp edi, 80
        je helio_LBB148_36
        cmp edi, 77
        je helio_LBB148_42
        cmp edi, 75
        jne helio_LBB148_19
        or byte[game+7896], 1
        cmp dword[game+7900], 1
        jne helio_LBB148_19
        cmp dword[game+7904], 1
        jne helio_LBB148_19
        mov edi, -1
        jmp helio_LBB148_45
helio_LBB148_33:
        mov dword[game+7904], ecx
        pop rbp
        ret
helio_LBB148_34:
        cmp dword[game+7900], 4
        jne helio_LBB148_46
        mov dword[game+7888], 1
        pop rbp
        ret
helio_LBB148_36:
        or byte[game+7896], 2
        mov ecx, dword[game+7904]
        movsxd rdx, dword[game+7900]
        lea rsi, [menu_titles]
        mov rdx, qword[rsi + 8*rdx]
        align 16, 0x90
helio_LBB148_37:
        inc ecx
        movsxd rsi, ecx
        mov rsi, qword[rdx + 8*rsi]
        test rsi, rsi
        je helio_LBB148_14
        cmp byte[rsi], 32
        je helio_LBB148_37
helio_LBB148_39:
        mov dword[game+7904], ecx
        mov ecx, dword[game+7608]
        lea rcx, [rcx + 2*rcx]
        lea rdx, [voices]
        mov qword[rdx + 8*rcx + 12], 0
        jmp helio_LBB148_14
helio_LBB148_40:
        movsxd r9, dword[game+7900]
        lea rdx, [menu_titles]
        mov rcx, qword[rdx + 8*r9]
        movsxd rsi, dword[game+7904]
        mov rcx, qword[rcx + 8*rsi]
        movsx rcx, byte[rcx]
        mov esi, dword[game+7584]
        lea r8, [rsi + 2*rsi]
        lea rsi, [voices]
        mov qword[rsi + 8*r8 + 12], 0
        cmp rcx, 58
        jl helio_LBB148_50
        lea rdx, [menu_actions]
        xor eax, eax
        pop rbp
        jmp qword[rdx + 8*rcx - 776]
helio_LBB148_42:
        or byte[game+7896], 8
        cmp dword[game+7900], 1
        jne helio_LBB148_19
        cmp dword[game+7904], 1
        jne helio_LBB148_19
        mov edi, 1
helio_LBB148_45:
        call game_change_window_scale
        mov eax, dword[game+7608]
        lea rax, [rax + 2*rax]
        lea rcx, [voices]
        mov qword[rcx + 8*rax + 12], 0
        pop rbp
        ret
helio_LBB148_46:
        mov rcx, -4294967296
        mov qword[game+7900], rcx
        mov rcx, qword[menu_titles]
        mov rsi, qword[rcx]
        test rsi, rsi
        je helio_LBB148_19
        xor edx, edx
        align 16, 0x90
helio_LBB148_48:
        cmp byte[rsi], 32
        jne helio_LBB148_58
        inc edx
        movsxd rsi, edx
        mov rsi, qword[rcx + 8*rsi]
        test rsi, rsi
        jne helio_LBB148_48
        jmp helio_LBB148_14
helio_LBB148_50:
        lea r8d, [rcx - 48]
        cmp r9d, 4
        sete r9b
        cmp r8d, 4
        setne r10b
        cmp r8d, 3
        je helio_LBB148_52
        and r9b, r10b
        je helio_LBB148_53
helio_LBB148_52:
        mov r9d, dword[game+7872]
        lea r9, [r9 + 2*r9]
        mov r10, 4294967296
        mov qword[rsi + 8*r9 + 12], r10
helio_LBB148_53:
        mov dword[game+7900], r8d
        mov dword[game+7904], -1
        mov rcx, qword[rdx + 8*rcx - 384]
        mov rsi, qword[rcx]
        test rsi, rsi
        je helio_LBB148_19
        xor edx, edx
        align 16, 0x90
helio_LBB148_55:
        cmp byte[rsi], 32
        jne helio_LBB148_58
        inc edx
        movsxd rsi, edx
        mov rsi, qword[rcx + 8*rsi]
        test rsi, rsi
        jne helio_LBB148_55
        jmp helio_LBB148_14
helio_LBB148_58:
        mov dword[game+7904], edx
        jmp helio_LBB148_14
        align 16, 0x90
GameKeyUp:
        push rbp
        mov rbp, rsp
        cmp edi, 74
        jle helio_LBB149_1
        cmp edi, 75
        je helio_LBB149_5
        cmp edi, 80
        je helio_LBB149_9
        cmp edi, 77
        jne helio_LBB149_12
        mov eax, -9
        jmp helio_LBB149_11
helio_LBB149_1:
        cmp edi, 30
        je helio_LBB149_10
        cmp edi, 72
        jne helio_LBB149_12
        mov eax, -5
        jmp helio_LBB149_11
helio_LBB149_5:
        mov eax, -2
        jmp helio_LBB149_11
helio_LBB149_9:
        mov eax, -3
        jmp helio_LBB149_11
helio_LBB149_10:
        mov eax, -17
helio_LBB149_11:
        and dword[game+7896], eax
helio_LBB149_12:
        pop rbp
        ret
        align 16, 0x90
GameMouseDown:
        push rbp
        mov rbp, rsp
        pop rbp
        ret
        align 16, 0x90
GameMouseUp:
        push rbp
        mov rbp, rsp
        pop rbp
        ret
        align 16, 0x90
rskos_get_screen_size:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov rbx, rsi
        mov r14, rdi
        mov edi, 13
        mov esi, 9
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        xor r9d, r9d
        call helio_call
        movzx ecx, ax
        mov edx, eax
        shr edx, 16
        cmp ecx, 341
        mov esi, 340
        cmovae esi, ecx
        cmp esi, 2900
        mov ecx, 2900
        cmovb ecx, esi
        mov dword[r14], ecx
        add edx, -4
        cmp eax, 13369344
        mov eax, 200
        cmovae eax, edx
        mov dword[rbx], eax
        pop rbx
        pop r14
        pop rbp
        ret
        align 16, 0x90
rskos_resize_window:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov r14d, esi
        mov r15d, edi
        xor ebx, ebx
        mov edi, 13
        mov esi, 9
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        xor r9d, r9d
        call helio_call
        movzx ecx, ax
        sub ecx, r15d
        shr eax, 16
        sub eax, r14d
        test ecx, ecx
        cmovle ecx, ebx
        cmp ecx, 100
        mov edx, 100
        cmovge ecx, edx
        add eax, -24
        test eax, eax
        cmovg ebx, eax
        cmp ebx, 100
        cmovge ebx, edx
        shl r14d, 16
        or r14d, r15d
        movsxd rdx, r14d
        shl ebx, 16
        or ebx, ecx
        mov edi, 13
        mov esi, 31
        mov rcx, rbx
        xor r8d, r8d
        xor r9d, r9d
        call helio_call
        test rax, rax
        js helio_LBB153_2
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
helio_LBB153_2:
        xor edi, edi
        xor esi, esi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        xor r9d, r9d
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        jmp helio_call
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
        jmp helio_call
        align 16, 0x90
rskos_get_time:
        push rbp
        mov rbp, rsp
        mov eax, dword[ticks]
        add eax, eax
        lea eax, [rax + 4*rax]
        pop rbp
        ret
        align 16, 0x90
helio_main:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 1944
        mov edi, 13
        mov esi, 57
        mov edx, 33554432
        xor ecx, ecx
        xor r8d, r8d
        xor r9d, r9d
        call helio_call
        test rax, rax
        jle helio_LBB156_48
        mov qword[heap], rax
        mov qword[rax], 0
        mov qword[rax + 8], 33554416
        xor edi, edi
        call wait_input
        shr rax, 32
        mov dword[ticks], eax
        call GameInit
        xor edi, edi
        call wait_input
        shr rax, 32
        mov qword[rbp - 56], rax
        mov dword[ticks], eax
        movaps xmm0, dqword[helio_L__const_show_fps_title]
        movaps dqword[rbp - 1984], xmm0
        mov rax, 9139662260565103
        mov qword[rbp - 1970], rax
        mov word[rbp - 1980], 12336
        mov byte[rbp - 1978], 48
        lea rdx, [rbp - 1984]
        mov edi, 13
        mov esi, 35
        mov ecx, 21
        xor r8d, r8d
        xor r9d, r9d
        call helio_call
        mov ebx, dword[ticks]
        lea r13, [voices]
        mov r14d, -32768
        mov r12d, 32767
        mov qword[rbp - 48], 0
        jmp helio_LBB156_2
        align 16, 0x90
helio_LBB156_47:
        mov ebx, eax
helio_LBB156_2:
        call GameProcess
        mov eax, dword[voice_count]
        lea rcx, [rax + 2*rax]
        lea rdx, [8*rcx]
        add rdx, r13
        xor esi, esi
        xor ecx, ecx
        jmp helio_LBB156_3
        align 16, 0x90
helio_LBB156_4:
        cmp r8d, -32767
        cmovl r8d, r14d
        cmp r8d, 32767
        cmovge r8d, r12d
        mov word[rbp + 2*rsi - 1980], r8w
        mov word[rbp + 2*rsi - 1982], r8w
        mov word[rbp + 2*rsi - 1984], r8w
        cmp rsi, 957
        mov rsi, rdi
        jae helio_LBB156_5
helio_LBB156_3:
        lea rdi, [rsi + 3]
        xor r8d, r8d
        test eax, eax
        je helio_LBB156_4
        mov r9, r13
        jmp helio_LBB156_21
        align 16, 0x90
helio_LBB156_25:
        mov ecx, edi
helio_LBB156_26:
        add r9, 24
        cmp r9, rdx
        jae helio_LBB156_4
helio_LBB156_21:
        mov r10d, dword[r9 + 8]
        mov r11d, dword[r9 + 12]
        cmp r11d, r10d
        jae helio_LBB156_26
        mov r15, qword[r9]
        lea ecx, [r11 + 1]
        mov dword[r9 + 12], ecx
        movsx r11d, word[r15 + 2*r11]
        add r8d, r11d
        cmp dword[r9 + 16], 0
        je helio_LBB156_25
        cmp ecx, r10d
        jne helio_LBB156_25
        mov dword[r9 + 12], 0
        jmp helio_LBB156_25
        align 16, 0x90
helio_LBB156_5:
        test ecx, ecx
        je helio_LBB156_18
        add ecx, ecx
        xor r15d, r15d
        mov edi, 13
        mov esi, 61
        mov r8d, 1
        lea rdx, [rbp - 1984]
        xor r9d, r9d
        call helio_call
        mov eax, dword[voice_count]
        lea rcx, [rax + 2*rax]
        lea rdx, [8*rcx]
        add rdx, r13
        xor ecx, ecx
        jmp helio_LBB156_7
        align 16, 0x90
helio_LBB156_15:
        cmp edi, -32767
        cmovl edi, r14d
        cmp edi, 32767
        cmovge edi, r12d
        mov word[rbp + 2*r15 - 1980], di
        mov word[rbp + 2*r15 - 1982], di
        mov word[rbp + 2*r15 - 1984], di
        cmp r15, 957
        mov r15, rsi
        jae helio_LBB156_16
helio_LBB156_7:
        lea rsi, [r15 + 3]
        xor edi, edi
        test eax, eax
        je helio_LBB156_15
        mov r8, r13
        jmp helio_LBB156_9
        align 16, 0x90
helio_LBB156_13:
        mov ecx, esi
helio_LBB156_14:
        add r8, 24
        cmp r8, rdx
        jae helio_LBB156_15
helio_LBB156_9:
        mov r9d, dword[r8 + 8]
        mov r10d, dword[r8 + 12]
        cmp r10d, r9d
        jae helio_LBB156_14
        mov r11, qword[r8]
        lea ecx, [r10 + 1]
        mov dword[r8 + 12], ecx
        movsx r10d, word[r11 + 2*r10]
        add edi, r10d
        cmp dword[r8 + 16], 0
        je helio_LBB156_13
        cmp ecx, r9d
        jne helio_LBB156_13
        mov dword[r8 + 12], 0
        jmp helio_LBB156_13
        align 16, 0x90
helio_LBB156_16:
        test ecx, ecx
        je helio_LBB156_18
        add ecx, ecx
        mov edi, 13
        mov esi, 61
        mov r8d, 1
        lea rdx, [rbp - 1984]
        xor r9d, r9d
        call helio_call
helio_LBB156_18:
        xor edi, edi
        call wait_input
        shr rax, 32
        mov dword[ticks], eax
        mov rdx, qword[rbp - 48]
        inc edx
        mov ecx, eax
        sub ecx, dword[rbp - 56]
        cmp ecx, 100
        jb helio_LBB156_19
        imul eax, edx, 100
        mov qword[rbp - 48], 0
        xor edx, edx
        div ecx
        movaps xmm0, dqword[helio_L__const_show_fps_title]
        movaps dqword[rbp - 1984], xmm0
        mov rcx, 9139662260565103
        mov qword[rbp - 1970], rcx
        imul rcx, rax, 1374389535
        shr rcx, 37
        imul rdx, rcx, 429496730
        shr rdx, 32
        add edx, edx
        lea edx, [rdx + 4*rdx]
        sub ecx, edx
        or cl, 48
        mov byte[rbp - 1980], cl
        mov rcx, rax
        mov edx, 3435973837
        imul rcx, rdx
        shr rcx, 35
        imul rdx, rcx, 429496730
        shr rdx, 32
        add edx, edx
        lea edx, [rdx + 4*rdx]
        mov esi, ecx
        sub esi, edx
        or sil, 48
        mov byte[rbp - 1979], sil
        add ecx, ecx
        lea ecx, [rcx + 4*rcx]
        sub eax, ecx
        or al, 48
        mov byte[rbp - 1978], al
        mov edi, 13
        mov esi, 35
        mov ecx, 21
        lea rdx, [rbp - 1984]
        xor r8d, r8d
        xor r9d, r9d
        call helio_call
        mov eax, dword[ticks]
        mov ecx, eax
        mov qword[rbp - 56], rcx
        jmp helio_LBB156_28
        align 16, 0x90
helio_LBB156_19:
        mov qword[rbp - 48], rdx
helio_LBB156_28:
        add ebx, 4
        jmp helio_LBB156_29
        align 16, 0x90
helio_LBB156_46:
        mov eax, dword[ticks]
        mov ecx, ebx
        sub ecx, eax
        test ecx, ecx
        jle helio_LBB156_47
helio_LBB156_29:
        mov edi, ebx
        sub edi, eax
        test edi, edi
        mov eax, 0
        cmovle edi, eax
        call wait_input
        mov r15, rax
        shr rax, 32
        mov dword[ticks], eax
        test r15b, 1
        je helio_LBB156_44
        call sample_key
        test al, al
        js helio_LBB156_31
        mov edi, eax
        call GameKeyDown
helio_LBB156_44:
        test r15b, 2
        je helio_LBB156_46
        call sample_pointer
        jmp helio_LBB156_46
        align 16, 0x90
helio_LBB156_31:
        and eax, 127
        cmp eax, 74
        jle helio_LBB156_32
        cmp eax, 75
        je helio_LBB156_36
        cmp eax, 80
        je helio_LBB156_40
        cmp eax, 77
        jne helio_LBB156_44
        mov eax, -9
        and dword[game+7896], eax
        jmp helio_LBB156_44
helio_LBB156_32:
        cmp eax, 30
        je helio_LBB156_41
        cmp eax, 72
        jne helio_LBB156_44
        mov eax, -5
        and dword[game+7896], eax
        jmp helio_LBB156_44
helio_LBB156_36:
        mov eax, -2
        and dword[game+7896], eax
        jmp helio_LBB156_44
helio_LBB156_40:
        mov eax, -3
        and dword[game+7896], eax
        jmp helio_LBB156_44
helio_LBB156_41:
        mov eax, -17
        and dword[game+7896], eax
        jmp helio_LBB156_44
helio_LBB156_48:
        add rsp, 1944
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
        align 16
helio_L__const_game_font_init_scales:
        dd 0x3ecccccd
        dd 0x3f19999a
        dd 0x3e4ccccd
        dd 0x40000000
        align 16
helio_L__const_game_font_init_pows:
        dd 0x41700000
        dd 0x41700000
        dd 0x41700000
        dd 0x41b00000
        align 16
helio_L__const_game_font_init_ks1:
        dd 0x3f800000
        dd 0x3f99999a
        dd 0x3f99999a
        dd 0x3f666666
        align 16
helio_L__const_game_font_init_pows1:
        dd 0x3fa66666
        dd 0x3f800000
        dd 0x3f800000
        dd 0x3f800000
        align 16
helio_L__const_game_font_init_pows2:
        dd 0x3f99999a
        dd 0x3f666666
        dd 0x3f800000
        dd 0x3f800000
        align 16
helio_L__const_game_font_init_clamp1:
        dd 0x3f333333
        dd 0x3f4a3d71
        dd 0x3f266666
        dd 0x3f5eb852
        align 16
helio_L__const_game_font_init_clamp2:
        dd 0x3f666666
        dd 0x3f59999a
        dd 0x3f59999a
        dd 0x3f6b851f
        align 16
helio_L__const_game_font_init_radiuses:
        dd 0x3f6e147b
        dd 0x3f6e147b
        dd 0x3f99999a
        dd 0x3f5eb852
        align 16
helio_L__const_game_font_init_colors_r:
        dd 0x3f800000
        dd 0x3e99999a
        dd 0x3f800000
        dd 0x3e99999a
        align 16
helio_L__const_game_font_init_colors_g:
        dd 0x3f800000
        dd 0x3f19999a
        dd 0x3f800000
        dd 0x3f19999a
        align 16
helio_L__const_game_font_init_colors_b:
        dd 0x3f800000
        dd 0x3f800000
        dd 0x3f800000
        dd 0x3f666666
helio_L_str:
        db 97,53,84,65,82,84,0
helio_L_str_1:
        db 49,53,69,84,84,73,78,71,53,0
helio_L_str_2:
        db 50,67,82,69,68,73,84,53,0
helio_L_str_3:
        db 98,81,85,73,84,0
helio_L_str_4:
        db 32,87,73,78,68,48,87,32,53,67,65,76,69,58,0
helio_L_str_5:
        db 32,0
helio_L_str_6:
        db 48,68,48,78,69,0
helio_L_str_7:
        db 32,68,69,86,69,76,48,80,69,68,32,66,89,0
helio_L_str_8:
        db 32,82,48,77,65,78,32,53,72,85,86,65,76,48,86,0
helio_L_str_9:
        db 48,66,65,67,75,0
helio_L_str_10:
        db 32,71,65,77,69,32,48,86,69,82,0
helio_L_str_11:
        db 32,89,48,85,82,32,53,67,48,82,69,58,0
helio_L_str_12:
        db 32,80,65,85,53,69,0
helio_L_str_13:
        db 100,82,69,53,85,77,69,32,80,76,65,89,73,78,71,0
helio_L_str_14:
        db 48,69,88,73,84,32,84,48,32,77,65,73,78,32,77,69,78,85,0
helio_L_str_15:
        db 72,69,76,73,48,84,72,82,89,88,0
helio_L_str_16:
        db 68,69,86,69,76,48,80,69,82,58,32,82,48,77,65,78,32,53,72,85,86,65,76,48,86,96,32,84,48,71,76,73,65,84,84,73,95,32,50,48,49,52,0
helio_L__const_game_draw_stage_str:
        db 53,84,65,71,69,32,120,120,0
helio_L_str_17:
        db 85,53,69,32,65,82,82,48,87,53,32,84,48,32,77,48,86,69,95,32,60,65,62,32,84,48,32,53,72,48,48,84,95,32,60,69,53,67,62,32,84,48,32,80,65,85,53,69,32,0
helio_L__const_game_draw_s_score:
        db 48,48,48,48,0
helio_L__const_game_draw_s_health:
        db 72,69,65,76,84,72,58,32,48,32,0
helio_L__const_game_draw_s_ammo:
        db 65,77,77,48,58,32,48,48,32,0
        align 16
helio_L__const_show_fps_title:
        db 70,112,115,58,48,48,48,32,124,32,72,101,108,105,111,116,104,114,121,120,32,0
align 16
helio_initial:
        align 4
        phaser_value_index = helio_rw + ($ - helio_initial)
        dd 4294967295
        align 16
        pp_seg = helio_rw + ($ - helio_initial)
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
        ch_seg = helio_rw + ($ - helio_initial)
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
        align 16
        game_colors = helio_rw + ($ - helio_initial)
        dd 0x00000000
        dd 0x00000000
        dd 0x00000000
        dd 0x3f800000
        dd 0x3f800000
        dd 0x3f800000
        dd 0x3f800000
        dd 0x3f800000
        dd 0x3f800000
        dd 0x3f666666
        dd 0x3e99999a
        dd 0x3f800000
        dd 0x3f800000
        dd 0x3ecccccd
        dd 0x3e99999a
        dd 0x3f800000
        dd 0x3f19999a
        dd 0x3f4ccccd
        dd 0x3f800000
        dd 0x3f800000
        dd 0x3f800000
        dd 0x3f4ccccd
        dd 0x3f19999a
        dd 0x3f800000
        dd 0x3f19999a
        dd 0x3f19999a
        dd 0x3f19999a
        dd 0x3f666666
        align 16
        menu_actions = helio_rw + ($ - helio_initial)
        dq menu_action_start
        dq menu_action_exit
        dq menu_action_change_window_scale
        dq menu_action_resume
        window_scale_str = helio_rw + ($ - helio_initial)
        db 99,60,32,50,88,32,62,0
        level_passed_score_str = helio_rw + ($ - helio_initial)
        db 32,48,48,48,48,32,32,32,0
        align 16
        menu_main_titles = helio_rw + ($ - helio_initial)
        dq helio_L_str
        dq helio_L_str_1
        dq helio_L_str_2
        dq helio_L_str_3
        dq 0
        align 16
        menu_settings_titles = helio_rw + ($ - helio_initial)
        dq helio_L_str_4
        dq window_scale_str
        dq helio_L_str_5
        dq helio_L_str_6
        dq 0
        align 16
        menu_about_titles = helio_rw + ($ - helio_initial)
        dq helio_L_str_7
        dq helio_L_str_8
        dq helio_L_str_5
        dq helio_L_str_9
        dq 0
        align 16
        menu_game_over_titles = helio_rw + ($ - helio_initial)
        dq helio_L_str_10
        dq helio_L_str_11
        dq level_passed_score_str
        dq helio_L_str_5
        dq helio_L_str_9
        dq 0
        align 16
        menu_pause_titles = helio_rw + ($ - helio_initial)
        dq helio_L_str_12
        dq helio_L_str_5
        dq helio_L_str_13
        dq helio_L_str_14
        dq 0
        align 16
        menu_titles = helio_rw + ($ - helio_initial)
        dq menu_main_titles
        dq menu_settings_titles
        dq menu_about_titles
        dq menu_game_over_titles
        dq menu_pause_titles
        dq 0
helio_initial_end:
align 8
helio_constructors:
helio_constructors_end:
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
        rb 7976
        align 4
next_rock_timer:
        dd 0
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
voices:
        rb 360
        align 4
voice_count:
        rb 4
align 16
helio_rw:
        rb helio_initial_end - helio_initial
end virtual
