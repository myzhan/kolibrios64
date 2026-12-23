; Generated native x86-64 assembly.
ttUSHORT:
        push rbp
        mov rbp, rsp
        movzx eax, word[rdi]
        rol ax, 8
        pop rbp
        ret
ttSHORT:
        push rbp
        mov rbp, rsp
        movzx eax, word[rdi]
        rol ax, 8
        pop rbp
        ret
ttULONG:
        push rbp
        mov rbp, rsp
        mov eax, dword[rdi]
        bswap eax
        pop rbp
        ret
ttLONG:
        push rbp
        mov rbp, rsp
        mov eax, dword[rdi]
        bswap eax
        pop rbp
        ret
stbtt_FindGlyphIndex:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov rdx, qword[rdi + 8]
        mov ecx, dword[rdi + 48]
        lea r14, [rdx + rcx]
        movzx r8d, word[rdx + rcx]
        rol r8w, 8
        xor eax, eax
        cmp r8w, 6
        je ttlib_LBB4_6
        movzx edi, r8w
        cmp edi, 2
        je ttlib_LBB4_30
        cmp edi, 4
        je ttlib_LBB4_9
        test edi, edi
        jne ttlib_LBB4_21
        movzx ecx, word[r14 + 2]
        rol cx, 8
        movzx ecx, cx
        add ecx, -6
        cmp esi, ecx
        jge ttlib_LBB4_30
        movsxd rax, esi
        movzx eax, byte[r14 + rax + 6]
        jmp ttlib_LBB4_30
ttlib_LBB4_9:
        cmp esi, 65535
        jg ttlib_LBB4_10
        movzx eax, word[r14 + 6]
        rol ax, 8
        movzx edi, ax
        mov eax, edi
        shr eax, 1
        lea ebx, [rcx + 14]
        movzx r10d, byte[rdx + rcx + 12]
        shl r10d, 8
        movzx r8d, word[rdx + rcx + 10]
        rol r8w, 8
        movzx r9d, word[rdx + rcx + 8]
        rol r9w, 8
        movzx r11d, byte[rdx + rcx + 13]
        and r11d, -2
        or r11, r10
        add rbx, rdx
        movzx r10d, word[rbx + r11]
        rol r10w, 8
        movzx ebx, r10w
        xor r10d, r10d
        cmp esi, ebx
        cmovl r11d, r10d
        lea ebx, [rcx + r11]
        add ebx, 12
ttlib_LBB4_12:
        sub r8w, 1
        jb ttlib_LBB4_16
        movzx r9d, r9w
        shr r9d, 1
        mov r11d, ebx
        add r11, rdx
        mov r10d, r9d
        and r10d, -2
        movzx r11d, word[r10 + r11]
        rol r11w, 8
        movzx r11d, r11w
        cmp esi, r11d
        jg ttlib_LBB4_15
        xor r10d, r10d
ttlib_LBB4_15:
        add r10d, ebx
        mov ebx, r10d
        jmp ttlib_LBB4_12
ttlib_LBB4_6:
        movzx ecx, word[r14 + 6]
        rol cx, 8
        movzx edx, cx
        mov ecx, esi
        sub ecx, edx
        jb ttlib_LBB4_30
        movzx edi, word[r14 + 8]
        rol di, 8
        movzx edi, di
        add edi, edx
        cmp esi, edi
        jae ttlib_LBB4_30
        add ecx, ecx
        movzx eax, word[r14 + rcx + 10]
        rol ax, 8
        movzx eax, ax
        jmp ttlib_LBB4_30
ttlib_LBB4_21:
        mov ecx, r8d
        and ecx, 65534
        cmp cx, 12
        jne ttlib_LBB4_30
        mov dword[rbp - 48], r8d
        mov dword[rbp - 44], esi
        lea rdi, [r14 + 12]
        call ttULONG
        mov r12d, eax
        add r14, 16
        mov qword[rbp - 56], r14
        xor ebx, ebx
ttlib_LBB4_23:
        mov r14d, r12d
ttlib_LBB4_24:
        mov r12d, r14d
        sub r14d, ebx
        jle ttlib_LBB4_25
        sar r14d, 1
        add r14d, ebx
        imul eax, r14d, 12
        movsxd r15, eax
        add r15, qword[rbp - 56]
        mov rdi, r15
        call ttULONG
        mov r13d, dword[rbp - 44]
        sub r13d, eax
        jb ttlib_LBB4_24
        lea rdi, [r15 + 4]
        call ttULONG
        cmp dword[rbp - 44], eax
        jbe ttlib_LBB4_29
        inc r14d
        mov ebx, r14d
        jmp ttlib_LBB4_23
ttlib_LBB4_16:
        sub ebx, ecx
        add ebx, 131060
        and edi, -2
        add rdi, r14
        add rdi, 14
        and ebx, 131070
        movzx edi, word[rbx + rdi + 2]
        rol di, 8
        movzx r8d, di
        mov edi, esi
        sub edi, r8d
        jge ttlib_LBB4_17
ttlib_LBB4_10:
        xor eax, eax
ttlib_LBB4_20:
        movzx eax, ax
        jmp ttlib_LBB4_30
ttlib_LBB4_25:
        xor eax, eax
ttlib_LBB4_30:
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ttlib_LBB4_17:
        add r14, 14
        mov r8d, eax
        imul rax, r8, 6
        lea r9, [r14 + rax]
        movzx r9d, word[rbx + r9 + 2]
        rol r9w, 8
        test r9w, r9w
        je ttlib_LBB4_18
        movzx r8d, r9w
        add rdx, r8
        add edi, edi
        movsxd rdi, edi
        add rdi, rdx
        add rcx, rax
        add rcx, rdi
        movzx eax, word[rbx + rcx + 16]
        rol ax, 8
        movzx eax, ax
        jmp ttlib_LBB4_20
ttlib_LBB4_18:
        lea rax, [r14 + 4*r8]
        movzx eax, word[rbx + rax + 2]
        rol ax, 8
        movzx eax, ax
        add eax, esi
        jmp ttlib_LBB4_20
ttlib_LBB4_29:
        add r15, 8
        mov rdi, r15
        call ttULONG
        mov ecx, eax
        xor eax, eax
        cmp word[rbp - 48], 12
        cmove eax, r13d
        add eax, ecx
        jmp ttlib_LBB4_30
stbtt_FlattenCurves:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 56
        mov qword[rbp - 80], r8
        mov rbx, rcx
        mov qword[rbp - 56], rdx
        movss dword[rbp - 48], xmm0
        mov r12, rdi
        xor eax, eax
        test esi, esi
        cmovle esi, eax
        imul rsi, rsi, 10
        xor ecx, ecx
ttlib_LBB5_1:
        cmp rsi, rax
        je ttlib_LBB5_3
        xor edx, edx
        cmp byte[r12 + rax + 8], 1
        sete dl
        add ecx, edx
        add rax, 10
        jmp ttlib_LBB5_1
ttlib_LBB5_3:
        mov dword[rbx], ecx
        test ecx, ecx
        je ttlib_LBB5_4
        mov qword[rbp - 64], rsi
        movsxd rsi, ecx
        shl rsi, 2
        mov rdi, qword[rbp - 80]
        call reserve
        mov rcx, qword[rbp - 56]
        mov qword[rcx], rax
        test rax, rax
        je ttlib_LBB5_27
        mov qword[rbp - 88], rbx
        movss xmm0, dword[rbp - 48]
        mulss xmm0, xmm0
        movss dword[rbp - 48], xmm0
        xor eax, eax
        xor r13d, r13d
        xor r15d, r15d
        xor ebx, ebx
        mov rdi, qword[rbp - 64]
ttlib_LBB5_8:
        cmp ebx, 1
        je ttlib_LBB5_10
        cmp ebx, 2
        je ttlib_LBB5_5
        jmp ttlib_LBB5_11
ttlib_LBB5_10:
        movsxd rsi, eax
        shl rsi, 3
        mov rdi, qword[rbp - 80]
        call reserve
        mov rdi, qword[rbp - 64]
        mov r13, rax
        test rax, rax
        je ttlib_LBB5_26
ttlib_LBB5_11:
        mov dword[rbp - 68], ebx
        and dword[rbp - 44], 0
        xorps xmm0, xmm0
        xor r14d, r14d
        push -1
        pop rbx
ttlib_LBB5_12:
        cmp rdi, r14
        je ttlib_LBB5_25
        movzx eax, byte[r12 + r14 + 8]
        cmp eax, 3
        je ttlib_LBB5_22
        cmp eax, 2
        je ttlib_LBB5_20
        cmp eax, 1
        jne ttlib_LBB5_23
        mov eax, dword[rbp - 44]
        test ebx, ebx
        js ttlib_LBB5_18
        mov ecx, eax
        sub ecx, r15d
        mov rdx, qword[rbp - 56]
        mov rdx, qword[rdx]
        mov esi, ebx
        mov dword[rdx + 4*rsi], ecx
ttlib_LBB5_18:
        inc ebx
        lea ecx, [rax + 1]
        movd xmm0, dword[r12 + r14]
        pshuflw xmm0, xmm0, 96
        psrad xmm0, 16
        cvtdq2ps xmm0, xmm0
        mov dword[rbp - 44], ecx
        test r13, r13
        je ttlib_LBB5_24
        movsxd rcx, eax
        movlps qword[r13 + 8*rcx], xmm0
        jmp ttlib_LBB5_24
ttlib_LBB5_20:
        movsxd rax, dword[rbp - 44]
        lea ecx, [rax + 1]
        movd xmm0, dword[r12 + r14]
        pshuflw xmm0, xmm0, 96
        psrad xmm0, 16
        cvtdq2ps xmm0, xmm0
        mov dword[rbp - 44], ecx
        test r13, r13
        je ttlib_LBB5_23
        movlps qword[r13 + 8*rax], xmm0
        jmp ttlib_LBB5_23
ttlib_LBB5_22:
        movsx eax, word[r12 + r14 + 4]
        cvtsi2ss xmm2, eax
        movsx eax, word[r12 + r14 + 6]
        cvtsi2ss xmm3, eax
        movsx eax, word[r12 + r14]
        cvtsi2ss xmm4, eax
        movsx eax, word[r12 + r14 + 2]
        cvtsi2ss xmm5, eax
        movaps xmm1, xmm0
        shufps xmm1, xmm0, 85
        mov rdi, r13
        lea rsi, [rbp - 44]
        movss xmm6, dword[rbp - 48]
        xor edx, edx
        call stbtt__tesselate_curve
        mov rdi, qword[rbp - 64]
        movd xmm0, dword[r12 + r14]
        pshuflw xmm0, xmm0, 96
        psrad xmm0, 16
        cvtdq2ps xmm0, xmm0
ttlib_LBB5_23:
        mov eax, r15d
ttlib_LBB5_24:
        add r14, 10
        mov r15d, eax
        jmp ttlib_LBB5_12
ttlib_LBB5_25:
        mov eax, dword[rbp - 44]
        mov ecx, eax
        sub ecx, r15d
        mov rdx, qword[rbp - 56]
        mov rdx, qword[rdx]
        movsxd rsi, ebx
        mov dword[rdx + 4*rsi], ecx
        mov ebx, dword[rbp - 68]
        inc ebx
        jmp ttlib_LBB5_8
ttlib_LBB5_26:
        mov rax, qword[rbp - 56]
        and qword[rax], 0
        mov rbx, qword[rbp - 88]
ttlib_LBB5_27:
        and dword[rbx], 0
ttlib_LBB5_4:
        xor r13d, r13d
ttlib_LBB5_5:
        mov rax, r13
        add rsp, 56
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
reserve:
        test rdi, rdi
        je ttlib_LBB6_1
        mov rcx, qword[rdi + 40]
        mov eax, 524288
        sub rax, rcx
        cmp rsi, rax
        ja ttlib_LBB6_5
        lea rax, [rdi + rcx]
        add rax, 48
        add rsi, 7
        and rsi, -8
        add rsi, rcx
        mov qword[rdi + 40], rsi
        ret
ttlib_LBB6_1:
        xor eax, eax
        ret
ttlib_LBB6_5:
        push rbp
        mov rbp, rsp
        mov rbp, qword[rdi]
        mov rax, qword[rdi + 8]
        mov rsp, qword[rdi + 16]
        jmp rax
        align 16
ttlib_LCPI7_0:
        dd 0x3e800000
        dd 0x3e800000
        db 4 dup 0
        db 4 dup 0
ttlib_LCPI7_1:
        dd 0x3f000000
        dd 0x3f000000
        db 4 dup 0
        db 4 dup 0
        align 4
ttlib_LCPI7_2:
        dd 0x3f000000
stbtt__tesselate_curve:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        sub rsp, 104
        mov r14d, edx
        movss dword[rbp - 28], xmm6
        movaps xmm7, xmm2
        mov rbx, rsi
        mov r15, rdi
        movaps xmm2, xmm0
        unpcklps xmm2, xmm1
        unpcklps xmm7, xmm3
        movaps dqword[rbp - 48], xmm4
        movaps xmm9, xmm4
        movaps dqword[rbp - 64], xmm5
        unpcklps xmm9, xmm5
        movaps xmm3, dqword[ttlib_LCPI7_1]
        movaps dqword[rbp - 80], xmm9
ttlib_LBB7_1:
        movaps xmm8, xmm7
        addps xmm8, xmm7
        addps xmm8, xmm2
        addps xmm8, xmm9
        mulps xmm8, dqword[ttlib_LCPI7_0]
        cmp r14d, 16
        jg ttlib_LBB7_7
        addps xmm2, xmm9
        mulps xmm2, xmm3
        subps xmm2, xmm8
        mulps xmm2, xmm2
        movaps xmm3, xmm2
        shufps xmm3, xmm2, 85
        addss xmm3, xmm2
        movss xmm6, dword[rbp - 28]
        ucomiss xmm3, xmm6
        jbe ttlib_LBB7_4
        movaps xmm2, xmm8
        shufps xmm2, xmm8, 85
        movaps xmm5, xmm2
        movaps dqword[rbp - 112], xmm2
        movaps xmm2, xmm0
        addss xmm2, xmm7
        movss xmm3, dword[ttlib_LCPI7_2]
        movaps xmm4, xmm8
        movaps dqword[rbp - 96], xmm8
        movaps xmm8, xmm3
        mulss xmm2, xmm3
        movaps xmm3, xmm7
        shufps xmm3, xmm7, 85
        addss xmm3, xmm1
        mulss xmm3, xmm8
        inc r14d
        mov rdi, r15
        mov rsi, rbx
        mov edx, r14d
        movaps dqword[rbp - 128], xmm7
        call stbtt__tesselate_curve
        movaps xmm3, dqword[ttlib_LCPI7_1]
        movaps xmm9, dqword[rbp - 80]
        movaps xmm7, dqword[rbp - 128]
        addps xmm7, xmm9
        mulps xmm7, xmm3
        movaps xmm2, dqword[rbp - 96]
        movaps xmm0, xmm2
        movaps xmm1, dqword[rbp - 112]
        jmp ttlib_LBB7_1
ttlib_LBB7_4:
        test r15, r15
        je ttlib_LBB7_6
        movsxd rax, dword[rbx]
        movaps xmm0, dqword[rbp - 48]
        movss dword[r15 + 8*rax], xmm0
        movaps xmm0, dqword[rbp - 64]
        movss dword[r15 + 8*rax + 4], xmm0
ttlib_LBB7_6:
        inc dword[rbx]
ttlib_LBB7_7:
        add rsp, 104
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
START:
        push rbp
        mov rbp, rsp
        push 1
        pop rax
        pop rbp
        ret
version:
        push rbp
        mov rbp, rsp
        push 1
        pop rax
        pop rbp
        ret
version_min:
        push rbp
        mov rbp, rsp
        xor eax, eax
        pop rbp
        ret
init_font:
        test rdi, rdi
        je ttlib_LBB11_1
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 104
        mov r12, rdx
        mov r14, rsi
        mov rbx, rdi
        xorps xmm0, xmm0
        movups dqword[rdi + 48], xmm0
        movups dqword[rdi + 32], xmm0
        movups dqword[rdi + 16], xmm0
        movups dqword[rdi], xmm0
        and qword[rbp - 144], 0
        test rsi, rsi
        sete al
        lea rcx, [rdx - 2147483648]
        cmp rcx, -2147483636
        setb cl
        xor r9d, r9d
        or cl, al
        jne ttlib_LBB11_95
        xor r9d, r9d
        cmp byte[r14], 116
        mov eax, 0
        jne ttlib_LBB11_11
        cmp byte[r14 + 1], 116
        jne ttlib_LBB11_11
        cmp byte[r14 + 2], 99
        jne ttlib_LBB11_11
        cmp byte[r14 + 3], 102
        jne ttlib_LBB11_11
        cmp r12, 16
        jb ttlib_LBB11_95
        lea rdi, [r14 + 8]
        call be32
        test eax, eax
        je ttlib_LBB11_9
        lea rdi, [r14 + 12]
        call be32
        xor r9d, r9d
ttlib_LBB11_11:
        mov r8d, eax
        lea rcx, [r12 - 12]
        sub rcx, r8
        jae ttlib_LBB11_12
ttlib_LBB11_95:
        add rsp, 104
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp ttlib_LBB11_96
ttlib_LBB11_1:
        xor r9d, r9d
ttlib_LBB11_96:
        mov eax, r9d
        ret
ttlib_LBB11_12:
        movzx edx, byte[r14 + r8]
        test edx, edx
        je ttlib_LBB11_23
        cmp edx, 116
        je ttlib_LBB11_17
        cmp edx, 79
        je ttlib_LBB11_20
        cmp edx, 49
        jne ttlib_LBB11_95
        cmp byte[r14 + r8 + 1], 0
        jne ttlib_LBB11_95
        jmp ttlib_LBB11_24
ttlib_LBB11_17:
        cmp byte[r14 + r8 + 1], 121
        jne ttlib_LBB11_95
        cmp byte[r14 + r8 + 2], 112
        jne ttlib_LBB11_95
        cmp byte[r14 + r8 + 3], 49
        jne ttlib_LBB11_95
        jmp ttlib_LBB11_26
ttlib_LBB11_20:
        cmp byte[r14 + r8 + 1], 84
        jne ttlib_LBB11_95
        cmp byte[r14 + r8 + 2], 84
        jne ttlib_LBB11_95
        cmp byte[r14 + r8 + 3], 79
        jne ttlib_LBB11_95
        jmp ttlib_LBB11_26
ttlib_LBB11_23:
        cmp byte[r14 + r8 + 1], 1
        jne ttlib_LBB11_95
ttlib_LBB11_24:
        cmp byte[r14 + r8 + 2], 0
        jne ttlib_LBB11_95
        cmp byte[r14 + r8 + 3], 0
        jne ttlib_LBB11_95
ttlib_LBB11_26:
        movzx edx, byte[r14 + r8 + 4]
        shl edx, 8
        movzx esi, byte[r14 + r8 + 5]
        lea rdi, [rdx + rsi]
        shr rcx, 4
        cmp rcx, rdi
        jb ttlib_LBB11_95
        mov dword[rbp - 48], eax
        mov qword[rbp - 56], r14
        lea r15, [r8 + r14]
        add r15, 24
        lea r14, [rdx + rsi]
        inc r14
ttlib_LBB11_28:
        dec r14
        je ttlib_LBB11_31
        lea rdi, [r15 - 4]
        call be32
        mov eax, eax
        mov r13, r12
        sub r13, rax
        jb ttlib_LBB11_9
        lea rax, [r15 + 16]
        mov qword[rbp - 64], rax
        mov rdi, r15
        call be32
        mov eax, eax
        mov r15, qword[rbp - 64]
        cmp r13, rax
        jb ttlib_LBB11_9
        jmp ttlib_LBB11_28
ttlib_LBB11_31:
        lea r15, [ttlib_L_str_1]
        mov r14, qword[rbp - 56]
        mov rdi, r14
        mov r12d, dword[rbp - 48]
        mov esi, r12d
        mov rdx, r15
        call stbtt__find_table
        mov qword[rbp - 64], rax
        mov rdi, r14
        mov esi, r12d
        mov rdx, r15
        call table_size
        mov r13d, eax
        lea rdx, [ttlib_L_str_2]
        mov rdi, r14
        mov esi, r12d
        call table_size
        cmp eax, 54
        jb ttlib_LBB11_9
        lea rdx, [ttlib_L_str_3]
        mov rdi, r14
        mov esi, r12d
        call table_size
        cmp eax, 6
        jb ttlib_LBB11_9
        lea rdx, [ttlib_L_str_4]
        mov rdi, r14
        mov esi, r12d
        call table_size
        cmp eax, 36
        setb al
        cmp r13d, 4
        setb cl
        or cl, al
        jne ttlib_LBB11_9
        mov edi, dword[rbp - 64]
        movzx r15d, byte[r14 + rdi + 2]
        mov eax, r15d
        shl eax, 8
        movzx edx, byte[r14 + rdi + 3]
        or eax, edx
        lea ecx, [r13 - 4]
        shr ecx, 3
        cmp ecx, eax
        jb ttlib_LBB11_9
        mov qword[rbp - 80], rdx
        add rdi, r14
        add rdi, 8
        mov r14d, eax
        inc r14
ttlib_LBB11_36:
        dec r14
        je ttlib_LBB11_38
        lea r12, [rdi + 8]
        call be32
        mov rdi, r12
        cmp eax, r13d
        jb ttlib_LBB11_36
ttlib_LBB11_9:
        xor r9d, r9d
        jmp ttlib_LBB11_95
ttlib_LBB11_38:
        mov r14, qword[rbp - 56]
        mov qword[rbp - 136], r14
        mov r12d, dword[rbp - 48]
        mov dword[rbp - 128], r12d
        lea rdx, [ttlib_L_str_6]
        mov rdi, r14
        mov esi, r12d
        call stbtt__find_table
        mov dword[rbp - 44], eax
        mov dword[rbp - 120], eax
        lea rdx, [ttlib_L_str_2]
        mov rdi, r14
        mov esi, r12d
        call stbtt__find_table
        mov dword[rbp - 72], eax
        mov dword[rbp - 116], eax
        lea rdx, [ttlib_L_str_7]
        mov rdi, r14
        mov esi, r12d
        call stbtt__find_table
        mov dword[rbp - 88], eax
        mov dword[rbp - 112], eax
        lea rdx, [ttlib_L_str_4]
        mov rdi, r14
        mov esi, r12d
        call stbtt__find_table
        mov dword[rbp - 68], eax
        mov dword[rbp - 108], eax
        lea rdx, [ttlib_L_str_5]
        mov rdi, r14
        mov esi, r12d
        call stbtt__find_table
        mov dword[rbp - 84], eax
        mov dword[rbp - 104], eax
        lea rdx, [ttlib_L_str_10]
        mov rdi, r14
        mov esi, r12d
        call stbtt__find_table
        mov dword[rbp - 100], eax
        cmp dword[rbp - 64], 0
        sete al
        cmp dword[rbp - 44], 0
        sete cl
        or cl, al
        cmp dword[rbp - 72], 0
        sete al
        cmp dword[rbp - 88], 0
        sete dl
        or dl, al
        or dl, cl
        cmp dword[rbp - 68], 0
        sete al
        cmp dword[rbp - 84], 0
        sete cl
        or cl, al
        or cl, dl
        mov r9d, 0
        jne ttlib_LBB11_95
        lea rdx, [ttlib_L_str_3]
        mov rdi, r14
        mov esi, dword[rbp - 48]
        call stbtt__find_table
        test eax, eax
        je ttlib_LBB11_40
        mov eax, eax
        mov rcx, qword[rbp - 56]
        movzx eax, word[rcx + rax + 4]
        rol ax, 8
        movzx eax, ax
        mov dword[rbp - 44], eax
        jmp ttlib_LBB11_42
ttlib_LBB11_40:
        mov dword[rbp - 44], 65535
ttlib_LBB11_42:
        mov eax, dword[rbp - 44]
        mov dword[rbp - 124], eax
        shl r15d, 8
        add r15, qword[rbp - 80]
        mov rax, qword[rbp - 64]
        lea r12d, [rax + 4]
        xor eax, eax
        mov r14, qword[rbp - 56]
ttlib_LBB11_43:
        sub r15, 1
        jb ttlib_LBB11_50
        mov ecx, r12d
        lea rdi, [r14 + rcx]
        movzx ecx, word[r14 + rcx]
        rol cx, 8
        test cx, cx
        je ttlib_LBB11_48
        movzx ecx, cx
        cmp ecx, 3
        jne ttlib_LBB11_49
        movzx ecx, word[rdi + 2]
        rol cx, 8
        cmp cx, 10
        je ttlib_LBB11_48
        movzx ecx, cx
        cmp ecx, 1
        jne ttlib_LBB11_49
ttlib_LBB11_48:
        add rdi, 4
        call ttULONG
        add eax, dword[rbp - 64]
ttlib_LBB11_49:
        add r12d, 8
        jmp ttlib_LBB11_43
ttlib_LBB11_50:
        mov dword[rbp - 96], eax
        test eax, eax
        je ttlib_LBB11_9
        movsxd rcx, dword[rbp - 72]
        mov rdx, qword[rbp - 56]
        movzx ecx, word[rdx + rcx + 50]
        rol cx, 8
        movzx ecx, cx
        mov dword[rbp - 80], ecx
        mov dword[rbp - 92], ecx
        add r13d, dword[rbp - 64]
        sub r13d, eax
        cmp r13d, 6
        jb ttlib_LBB11_9
        movsxd rcx, eax
        mov rax, qword[rbp - 56]
        lea r12, [rax + rcx]
        movzx edx, word[r12]
        rol dx, 8
        mov eax, edx
        and eax, 65534
        cmp ax, 12
        jne ttlib_LBB11_56
        cmp r13d, 16
        jb ttlib_LBB11_9
        lea rdi, [r12 + 4]
        call be32
        mov r15d, eax
        cmp eax, r13d
        seta al
        cmp r15d, 16
        setb cl
        or cl, al
        jne ttlib_LBB11_9
        add r12, 12
        mov rdi, r12
        call be32
        mov ecx, eax
        add r15d, -16
        xor r9d, r9d
        push 12
        pop rsi
        mov eax, r15d
        xor edx, edx
        div esi
        cmp ecx, eax
        ja ttlib_LBB11_95
        jmp ttlib_LBB11_62
ttlib_LBB11_56:
        movzx esi, word[r12 + 2]
        rol si, 8
        movzx eax, si
        cmp r13d, eax
        jb ttlib_LBB11_9
        movzx edi, dx
        cmp edi, 6
        je ttlib_LBB11_60
        test edi, edi
        jne ttlib_LBB11_74
        cmp si, 5
        jbe ttlib_LBB11_9
        jmp ttlib_LBB11_62
ttlib_LBB11_60:
        cmp si, 10
        jb ttlib_LBB11_9
        movzx ecx, word[r12 + 8]
        rol cx, 8
        movzx ecx, cx
        add eax, -10
        shr eax, 1
        cmp eax, ecx
        jb ttlib_LBB11_9
ttlib_LBB11_62:
        cmp dword[rbp - 44], 0
        je ttlib_LBB11_9
        movsxd r15, dword[rbp - 68]
        mov rax, qword[rbp - 56]
        movzx eax, word[rax + r15 + 34]
        rol ax, 8
        test ax, ax
        je ttlib_LBB11_9
        movzx r14d, ax
        cmp dword[rbp - 44], r14d
        jb ttlib_LBB11_9
        lea rdx, [ttlib_L_str_5]
        mov rdi, qword[rbp - 56]
        mov esi, dword[rbp - 48]
        call table_size
        add r14d, dword[rbp - 44]
        add r14d, r14d
        cmp eax, r14d
        jb ttlib_LBB11_9
        cmp dword[rbp - 80], 1
        ja ttlib_LBB11_9
        lea rdx, [ttlib_L_str_6]
        mov rdi, qword[rbp - 56]
        mov esi, dword[rbp - 48]
        call table_size
        mov edx, dword[rbp - 44]
        inc edx
        cmp dword[rbp - 80], 1
        mov cl, 2
        sbb cl, 0
        mov r12d, edx
        shl edx, cl
        cmp eax, edx
        jb ttlib_LBB11_9
        mov rdi, qword[rbp - 56]
        movzx eax, word[rdi + r15 + 4]
        movzx ecx, word[rdi + r15 + 6]
        rol ax, 8
        rol cx, 8
        mov r9d, 0
        cmp ax, cx
        jle ttlib_LBB11_95
        lea rdx, [ttlib_L_str_7]
        mov esi, dword[rbp - 48]
        call table_size
        mov r14d, eax
        xor r15d, r15d
        xor r13d, r13d
ttlib_LBB11_70:
        cmp r12d, r13d
        je ttlib_LBB11_94
        lea rdi, [rbp - 144]
        mov esi, r13d
        call location
        cmp eax, r15d
        jb ttlib_LBB11_9
        cmp eax, r14d
        ja ttlib_LBB11_9
        test r13d, r13d
        sete cl
        mov edx, eax
        sub edx, r15d
        sete sil
        or sil, cl
        cmp edx, 10
        setae cl
        or cl, sil
        inc r13d
        mov r15d, eax
        test cl, cl
        mov r9d, 0
        jne ttlib_LBB11_70
        jmp ttlib_LBB11_95
ttlib_LBB11_74:
        cmp dx, 4
        jne ttlib_LBB11_9
        cmp si, 24
        jb ttlib_LBB11_9
        movzx edx, word[r12 + 6]
        rol dx, 8
        cmp dx, 2
        jb ttlib_LBB11_9
        movzx edx, dx
        shr edx, 1
        lea esi, [rax - 16]
        shr esi, 3
        cmp esi, edx
        jb ttlib_LBB11_9
        push 1
        pop r8
        push -1
        pop rdi
ttlib_LBB11_79:
        mov esi, r8d
        lea r8d, [rsi + rsi]
        inc edi
        cmp r8d, edx
        jbe ttlib_LBB11_79
        movzx r9d, word[r12 + 8]
        rol r9w, 8
        movzx r9d, r9w
        cmp r8d, r9d
        jne ttlib_LBB11_9
        movzx r8d, word[r12 + 10]
        rol r8w, 8
        movzx r8d, r8w
        cmp r8d, edi
        jne ttlib_LBB11_9
        movzx edi, word[r12 + 12]
        rol di, 8
        movzx edi, di
        mov r8d, edx
        sub r8d, esi
        add r8d, r8d
        cmp r8d, edi
        jne ttlib_LBB11_9
        mov esi, edx
        imul edi, edx, 6
        movzx edx, dx
        mov r9, qword[rbp - 56]
        lea r8, [rdi + r9]
        add edi, 18
        add r8, rcx
        add r8, 17
        lea rsi, [r9 + 2*rsi]
        lea r9, [rcx + rsi]
        add r9, 17
        xor ecx, ecx
        xor esi, esi
ttlib_LBB11_84:
        cmp rdx, rcx
        je ttlib_LBB11_85
        movzx r10d, byte[r9 + 2*rcx - 1]
        shl r10d, 8
        movzx r11d, byte[r9 + 2*rcx]
        lea r14d, [r10 + r11]
        test rcx, rcx
        je ttlib_LBB11_90
        movzx r15d, r14w
        cmp esi, r15d
        jae ttlib_LBB11_86
ttlib_LBB11_90:
        movzx esi, word[r12 + 2*rcx + 14]
        rol si, 8
        movzx esi, si
        cmp r14w, si
        ja ttlib_LBB11_86
        movzx r14d, word[r8 + 2*rcx - 1]
        rol r14w, 8
        test r14w, r14w
        je ttlib_LBB11_93
        movzx r14d, r14w
        lea r14d, [r14 + 2*rsi]
        movzx r11d, r11w
        add r11d, r10d
        movzx r10d, r11w
        add r10d, r10d
        sub r14d, r10d
        add r14d, edi
        cmp r14d, eax
        ja ttlib_LBB11_86
ttlib_LBB11_93:
        inc rcx
        add edi, 2
        jmp ttlib_LBB11_84
ttlib_LBB11_94:
        lea rsi, [rbp - 144]
        push 56
        pop rdx
        mov rdi, rbx
        call memcpy
        push 1
        pop r9
        jmp ttlib_LBB11_95
ttlib_LBB11_85:
        mov rcx, rdx
ttlib_LBB11_86:
        cmp rcx, rdx
        jb ttlib_LBB11_9
        cmp esi, 65535
        mov r9d, 0
        jne ttlib_LBB11_95
        jmp ttlib_LBB11_62
get_length:
        push rbp
        mov rbp, rsp
        test ecx, ecx
        js ttlib_LBB12_1
        pop rbp
        jmp measure
ttlib_LBB12_1:
        push -1
        pop rax
        pop rbp
        ret
        align 4
ttlib_LCPI13_0:
        dd 0x4e800000
measure:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 88
        push -1
        pop rbx
        test rdi, rdi
        je ttlib_LBB13_12
        mov r14d, ecx
        mov r15, rdi
        lea rdi, [rbp - 120]
        lea rcx, [rbp - 60]
        call prepare
        test eax, eax
        je ttlib_LBB13_12
        xor ebx, ebx
        xorps xmm0, xmm0
        movss xmm1, dword[rbp - 60]
        movss dword[rbp - 44], xmm1
        lea r13, [rbp - 120]
ttlib_LBB13_3:
        mov edi, ebx
        cmp byte[r15 + rdi], 0
        je ttlib_LBB13_11
        movss dword[rbp - 48], xmm0
        add rdi, r15
        lea rsi, [rbp - 56]
        call utf8_cell
        mov r12d, eax
        mov esi, dword[rbp - 56]
        mov rdi, r13
        call glyph_for
        mov rdi, r13
        mov esi, eax
        lea rdx, [rbp - 52]
        call stbtt_GetGlyphHMetrics
        cmp ebx, 1073741824
        ja ttlib_LBB13_5
        mov eax, dword[rbp - 52]
        test eax, eax
        js ttlib_LBB13_5
        cvtsi2ss xmm0, eax
        mulss xmm0, dword[rbp - 44]
        movss xmm1, dword[rbp - 48]
        addss xmm1, xmm0
        ucomiss xmm1, dword[ttlib_LCPI13_0]
        ja ttlib_LBB13_5
        movaps xmm0, xmm1
        test r14d, r14d
        js ttlib_LBB13_10
        cvttss2si eax, xmm0
        cmp r14d, eax
        jl ttlib_LBB13_12
ttlib_LBB13_10:
        add ebx, r12d
        jmp ttlib_LBB13_3
ttlib_LBB13_11:
        cvttss2si eax, xmm0
        test r14d, r14d
        cmovs ebx, eax
        jmp ttlib_LBB13_12
ttlib_LBB13_5:
        push -1
        pop rbx
ttlib_LBB13_12:
        mov eax, ebx
        add rsp, 88
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
get_width:
        push rbp
        mov rbp, rsp
        push -1
        pop rcx
        pop rbp
        jmp measure
        align 4
ttlib_LCPI15_0:
        dd 0x3eb33333
ttlib_LCPI15_1:
        dd 0x3f800000
ttlib_LCPI15_2:
        dd 0x3f000000
ttlib_LCPI15_3:
        dd 0x44800000
ttlib_LCPI15_4:
        dd 0xc4800000
truetype:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 792
        mov r14d, ecx
        test rdi, rdi
        sete al
        test rdx, rdx
        sete cl
        or cl, al
        lea eax, [r14 - 32769]
        cmp eax, -32768
        setb al
        or al, cl
        push -1
        pop rcx
        jne ttlib_LBB15_110
        mov ebx, r8d
        mov r15, rdx
        mov r12, rdi
        mov r13d, ecx
        lea rdi, [rbp - 320]
        lea rcx, [rbp - 160]
        mov edx, r8d
        call prepare
        test eax, eax
        je ttlib_LBB15_2
        mov edi, 524336
        call alloc
        test rax, rax
        mov ecx, r13d
        je ttlib_LBB15_110
        mov qword[rbp - 112], r12
        mov qword[rbp - 216], rbx
        mov ecx, ebx
        mov qword[rbp - 208], r14
        imul ecx, r14d
        movsxd rdx, ecx
        mov qword[rbp - 240], r15
        mov rbx, rax
        mov rdi, r15
        xor esi, esi
        call memset
        movss xmm0, dword[rbp - 160]
        movss dword[rbp - 48], xmm0
        mov qword[rbx], rbp
        mov qword[rbx + 16], rsp
        lea rax, [ttlib_LBB15_111]
        mov qword[rbp - 104], rbx
        mov qword[rbx + 8], rax
        xor eax, eax
        jmp ttlib_LBB15_6
ttlib_LBB15_2:
        mov ecx, r13d
        jmp ttlib_LBB15_110
ttlib_LBB15_111:
        mov eax, 1
ttlib_LBB15_6:
        mov r12, qword[rbp - 112]
        push -1
        pop rcx
        mov dword[rbp - 68], ecx
        test eax, eax
        mov rax, qword[rbp - 216]
        mov rcx, qword[rbp - 208]
        mov rdi, qword[rbp - 104]
        movss xmm0, dword[rbp - 48]
        jne ttlib_LBB15_109
        lea r14, [rbp - 320]
        cvtsi2ss xmm1, ecx
        movss dword[rbp - 148], xmm1
        mov qword[r14], rdi
        lea eax, [rax + 2*rax]
        push 4
        pop rcx
        cdq
        idiv ecx
        mov dword[rbp - 136], eax
        movss xmm1, dword[ttlib_LCPI15_0]
        divss xmm1, xmm0
        movss dword[rbp - 132], xmm1
        xorps xmm2, xmm2
ttlib_LBB15_8:
        cmp byte[r12], 0
        je ttlib_LBB15_9
        movss xmm0, dword[rbp - 148]
        ucomiss xmm0, xmm2
        jbe ttlib_LBB15_9
        movss dword[rbp - 92], xmm2
        mov rdi, r12
        lea rsi, [rbp - 188]
        call utf8_cell
        mov r15d, eax
        mov esi, dword[rbp - 188]
        mov rdi, r14
        call glyph_for
        mov ebx, eax
        mov dword[rbp - 184], 128
        mov rdi, r14
        mov esi, eax
        xor edx, edx
        lea rcx, [rbp - 184]
        call valid_shape
        test eax, eax
        je ttlib_LBB15_108
        mov rdi, r14
        mov esi, ebx
        lea rdx, [rbp - 180]
        call stbtt_GetGlyphHMetrics
        mov eax, dword[rbp - 180]
        mov dword[rbp - 156], eax
        test eax, eax
        js ttlib_LBB15_108
        mov rdi, r14
        mov esi, ebx
        movss xmm0, dword[rbp - 48]
        movaps xmm1, xmm0
        lea rdx, [rbp - 176]
        lea rcx, [rbp - 172]
        lea r8, [rbp - 168]
        lea r9, [rbp - 164]
        call stbtt_GetGlyphBitmapBoxSubpixel
        mov eax, dword[rbp - 168]
        mov esi, dword[rbp - 176]
        mov ecx, eax
        sub ecx, esi
        mov dword[rbp - 56], ecx
        cmp ecx, 2048
        ja ttlib_LBB15_108
        mov ecx, dword[rbp - 164]
        mov edx, dword[rbp - 172]
        mov r13d, ecx
        sub r13d, edx
        cmp r13d, 2048
        ja ttlib_LBB15_108
        mov qword[rbp - 112], r12
        mov dword[rbp - 152], r15d
        cmp eax, esi
        setne al
        mov qword[rbp - 248], rdx
        cmp ecx, edx
        setne cl
        and cl, al
        cmp cl, 1
        movss xmm1, dword[rbp - 48]
        movss xmm2, dword[rbp - 92]
        jne ttlib_LBB15_107
        mov dword[rbp - 144], esi
        mov rdi, qword[rbp - 104]
        and qword[rdi + 40], 0
        mov r14d, r13d
        mov r12d, dword[rbp - 56]
        imul r14d, r12d
        mov rsi, r14
        call reserve
        mov qword[rbp - 232], rax
        mov rdi, rax
        xor esi, esi
        mov rdx, r14
        call memset
        lea r15, [rbp - 320]
        mov rdi, r15
        mov esi, ebx
        lea rdx, [rbp - 256]
        call stbtt_GetGlyphShape
        mov r14d, eax
        mov rdi, r15
        mov esi, ebx
        movss xmm0, dword[rbp - 48]
        movaps xmm1, xmm0
        lea rdx, [rbp - 196]
        lea rcx, [rbp - 192]
        xor r8d, r8d
        xor r9d, r9d
        call stbtt_GetGlyphBitmapBoxSubpixel
        mov rdi, qword[rbp - 256]
        mov eax, dword[rbp - 196]
        mov dword[rbp - 96], eax
        mov eax, dword[rbp - 192]
        mov dword[rbp - 140], eax
        mov r8, qword[rbp - 320]
        mov esi, r14d
        movss xmm0, dword[rbp - 132]
        lea rdx, [rbp - 264]
        lea rcx, [rbp - 200]
        mov qword[rbp - 128], r8
        call stbtt_FlattenCurves
        mov rcx, rax
        mov dword[rbp - 120], r13d
        mov eax, r13d
        mov qword[rbp - 224], rax
        mov eax, r12d
        mov qword[rbp - 80], rax
        test rcx, rcx
        je ttlib_LBB15_98
        mov r12, rcx
        mov r15, qword[rbp - 264]
        mov r14d, dword[rbp - 200]
        xor eax, eax
        test r14d, r14d
        cmovle r14d, eax
        xor ecx, ecx
        mov edx, dword[rbp - 120]
ttlib_LBB15_18:
        cmp r14, rax
        je ttlib_LBB15_20
        add ecx, dword[r15 + 4*rax]
        inc rax
        jmp ttlib_LBB15_18
ttlib_LBB15_20:
        cmp edx, 8
        push 5
        pop rbx
        push 15
        pop rax
        cmovb ebx, eax
        inc ecx
        movsxd rax, ecx
        imul rsi, rax, 20
        mov rdi, qword[rbp - 128]
        call reserve
        test rax, rax
        je ttlib_LBB15_98
        mov r13, rax
        cvtsi2ss xmm4, ebx
        lea rax, [r12 + 4]
        mov qword[rbp - 64], rax
        xor ecx, ecx
        xor edx, edx
        mov dword[rbp - 44], 0
        movss xmm2, dword[rbp - 48]
        mov dword[rbp - 72], ebx
ttlib_LBB15_22:
        cmp rcx, r14
        je ttlib_LBB15_23
        movsxd rax, edx
        lea rdi, [r12 + 8*rax]
        mov esi, dword[r15 + 4*rcx]
        lea r11d, [rsi - 1]
        mov r8, qword[rbp - 64]
        lea r8, [r8 + 8*rax]
        mov r10d, esi
        xor r9d, r9d
ttlib_LBB15_28:
        movsxd rax, r10d
        cmp r9, rax
        jge ttlib_LBB15_35
        movsxd r11, r11d
        movss xmm0, dword[rdi + 8*r11 + 4]
        ucomiss xmm0, dword[r8 + 8*r9]
        jne ttlib_LBB15_30
        jnp ttlib_LBB15_34
ttlib_LBB15_30:
        movsxd rax, dword[rbp - 44]
        imul rax, rax, 20
        lea r10, [rax + r13]
        and dword[r13 + rax + 16], 0
        movss xmm0, dword[rdi + 8*r11 + 4]
        ucomiss xmm0, dword[r8 + 8*r9]
        jbe ttlib_LBB15_31
        mov dword[r10 + 16], 1
        mov rax, r11
        mov r11, r9
        jmp ttlib_LBB15_33
ttlib_LBB15_31:
        mov rax, r9
ttlib_LBB15_33:
        movss xmm0, dword[rdi + 8*rax]
        mulss xmm0, xmm2
        xorps xmm3, xmm3
        addss xmm0, xmm3
        movss dword[r10], xmm0
        movss xmm0, dword[rdi + 8*rax + 4]
        mulss xmm0, xmm2
        xorps xmm1, xmm1
        subss xmm1, xmm0
        mulss xmm1, xmm4
        movss dword[r10 + 4], xmm1
        movss xmm0, dword[rdi + 8*r11]
        mulss xmm0, xmm2
        addss xmm0, xmm3
        movss dword[r10 + 8], xmm0
        movss xmm0, dword[rdi + 8*r11 + 4]
        mulss xmm0, xmm2
        xorps xmm1, xmm1
        subss xmm1, xmm0
        mulss xmm1, xmm4
        movss dword[r10 + 12], xmm1
        inc dword[rbp - 44]
        mov r10d, dword[r15 + 4*rcx]
ttlib_LBB15_34:
        mov r11d, r9d
        inc r9
        jmp ttlib_LBB15_28
ttlib_LBB15_35:
        add esi, edx
        inc rcx
        mov edx, esi
        jmp ttlib_LBB15_22
ttlib_LBB15_23:
        mov eax, dword[rbp - 44]
ttlib_LBB15_24:
        mov ecx, eax
        cdq
        push 2
        pop rsi
        idiv esi
        inc ecx
        cmp ecx, 3
        jb ttlib_LBB15_43
        imul ecx, eax, 20
        xor edx, edx
        mov esi, ecx
        mov edi, eax
ttlib_LBB15_26:
        mov r8d, edx
        mov r9d, esi
        mov r11d, edi
        cmp edi, dword[rbp - 44]
        jge ttlib_LBB15_24
ttlib_LBB15_37:
        mov r10d, r11d
        sub r10d, eax
        jl ttlib_LBB15_42
        imul r14d, r10d, 20
        imul r11d, r11d, 20
        movss xmm0, dword[r13 + r14 + 4]
        ucomiss xmm0, dword[r13 + r11 + 4]
        jbe ttlib_LBB15_42
        mov r11d, r9d
        add r11, r13
        mov r14d, r8d
        add r14, r13
        xor r15d, r15d
ttlib_LBB15_40:
        cmp r15, 20
        je ttlib_LBB15_36
        mov r12b, byte[r14 + r15]
        mov bl, byte[r11 + r15]
        mov byte[r14 + r15], bl
        mov byte[r11 + r15], r12b
        inc r15
        jmp ttlib_LBB15_40
ttlib_LBB15_36:
        sub r9d, ecx
        sub r8d, ecx
        mov r11d, r10d
        jmp ttlib_LBB15_37
ttlib_LBB15_42:
        inc edi
        add esi, 20
        add edx, 20
        jmp ttlib_LBB15_26
ttlib_LBB15_43:
        and qword[rbp - 88], 0
        mov al, -1
        movzx eax, al
        div byte[rbp - 72]
        mov r15d, eax
        lea r14, [rbp - 832]
        cmp dword[rbp - 56], 513
        jb ttlib_LBB15_45
        mov rdi, qword[rbp - 128]
        mov rsi, qword[rbp - 80]
        movss dword[rbp - 64], xmm4
        call reserve
        movss xmm4, dword[rbp - 64]
        mov r14, rax
ttlib_LBB15_45:
        movzx eax, r15b
        mov dword[rbp - 64], eax
        mov ecx, dword[rbp - 140]
        mov eax, ecx
        imul eax, dword[rbp - 72]
        mov dword[rbp - 52], eax
        mov eax, dword[rbp - 120]
        add eax, ecx
        cvtsi2ss xmm0, eax
        mulss xmm4, xmm0
        addss xmm4, dword[ttlib_LCPI15_1]
        movsxd rax, dword[rbp - 44]
        imul rax, rax, 20
        movss dword[r13 + rax + 4], xmm4
        shl dword[rbp - 96], 10
        xor ebx, ebx
        xor r12d, r12d
ttlib_LBB15_46:
        cmp rbx, qword[rbp - 224]
        je ttlib_LBB15_98
        mov qword[rbp - 120], rbx
        xor ebx, ebx
        mov rdi, r14
        xor esi, esi
        mov rdx, qword[rbp - 80]
        call memset
        mov eax, dword[rbp - 52]
ttlib_LBB15_48:
        cmp ebx, dword[rbp - 72]
        je ttlib_LBB15_97
        mov dword[rbp - 52], ebx
        mov ebx, eax
        cvtsi2ss xmm4, eax
        addss xmm4, dword[ttlib_LCPI15_2]
        lea rax, [rbp - 88]
ttlib_LBB15_50:
        test r12, r12
        je ttlib_LBB15_51
        ucomiss xmm4, dword[r12 + 8]
        jae ttlib_LBB15_57
        mov ecx, dword[r12 + 4]
        add dword[r12], ecx
        mov rax, qword[rax]
        add rax, 16
        jmp ttlib_LBB15_59
ttlib_LBB15_57:
        mov rcx, qword[r12 + 16]
        mov qword[rax], rcx
        and dword[r12 + 24], 0
ttlib_LBB15_59:
        mov r12, qword[rax]
        jmp ttlib_LBB15_50
ttlib_LBB15_51:
        xor eax, eax
        lea r8, [rbp - 88]
        mov rcx, r8
        push 1
        pop r9
ttlib_LBB15_52:
        mov rsi, qword[rcx]
        test rsi, rsi
        je ttlib_LBB15_62
        mov rdx, qword[rsi + 16]
        test rdx, rdx
        je ttlib_LBB15_62
        mov edi, dword[rsi]
        cmp edi, dword[rdx]
        jle ttlib_LBB15_55
        mov rax, qword[rdx + 16]
        mov qword[rsi + 16], rax
        mov qword[rdx + 16], rsi
        mov qword[rcx], rdx
        mov eax, r9d
        jmp ttlib_LBB15_61
ttlib_LBB15_62:
        mov rcx, r8
        test eax, eax
        mov eax, 0
        jne ttlib_LBB15_52
        jmp ttlib_LBB15_63
ttlib_LBB15_55:
        mov rdx, rsi
ttlib_LBB15_61:
        add rdx, 16
        mov rcx, rdx
        jmp ttlib_LBB15_52
ttlib_LBB15_63:
        mov r12, qword[rbp - 88]
        movss dword[rbp - 44], xmm4
ttlib_LBB15_64:
        ucomiss xmm4, dword[r13 + 4]
        jb ttlib_LBB15_79
        movss xmm0, dword[r13 + 12]
        ucomiss xmm0, xmm4
        jbe ttlib_LBB15_78
        mov rdi, qword[rbp - 128]
        push 32
        pop rsi
        call reserve
        movss xmm4, dword[rbp - 44]
        test rax, rax
        je ttlib_LBB15_71
        movss xmm0, dword[r13 + 8]
        movss xmm1, dword[r13 + 12]
        subss xmm0, dword[r13]
        subss xmm1, dword[r13 + 4]
        divss xmm0, xmm1
        xorps xmm1, xmm1
        ucomiss xmm1, xmm0
        jbe ttlib_LBB15_69
        movaps xmm1, xmm0
        mulss xmm1, dword[ttlib_LCPI15_4]
        cvttss2si edx, xmm1
        cvttps2dq xmm2, xmm1
        cvtdq2ps xmm2, xmm2
        xor ecx, ecx
        ucomiss xmm2, xmm1
        seta cl
        sub ecx, edx
        movss xmm3, dword[ttlib_LCPI15_3]
        jmp ttlib_LBB15_70
ttlib_LBB15_69:
        movaps xmm1, xmm0
        movss xmm3, dword[ttlib_LCPI15_3]
        mulss xmm1, xmm3
        cvttss2si ecx, xmm1
        cvttps2dq xmm2, xmm1
        cvtdq2ps xmm2, xmm2
        xor edx, edx
        ucomiss xmm2, xmm1
        seta dl
        sub ecx, edx
ttlib_LBB15_70:
        mov dword[rax + 4], ecx
        movaps xmm1, xmm4
        subss xmm1, dword[r13 + 4]
        mulss xmm0, xmm1
        addss xmm0, dword[r13]
        mulss xmm0, xmm3
        cvttss2si ecx, xmm0
        cvttps2dq xmm1, xmm0
        cvtdq2ps xmm1, xmm1
        xor edx, edx
        ucomiss xmm1, xmm0
        seta dl
        sub ecx, dword[rbp - 96]
        sub ecx, edx
        mov dword[rax], ecx
        movss xmm0, dword[r13 + 12]
        movss dword[rax + 8], xmm0
        and qword[rax + 16], 0
        xor ecx, ecx
        cmp dword[r13 + 16], 1
        setae cl
        lea ecx, [2*rcx - 1]
        mov dword[rax + 24], ecx
ttlib_LBB15_71:
        test r12, r12
        je ttlib_LBB15_72
        mov ecx, dword[rax]
        mov rdx, r12
        cmp ecx, dword[r12]
        jge ttlib_LBB15_75
        mov qword[rax + 16], r12
ttlib_LBB15_72:
        mov qword[rbp - 88], rax
        mov r12, rax
        jmp ttlib_LBB15_78
ttlib_LBB15_75:
        mov rsi, rdx
        mov rdx, qword[rdx + 16]
        test rdx, rdx
        je ttlib_LBB15_77
        cmp dword[rdx], ecx
        jl ttlib_LBB15_75
ttlib_LBB15_77:
        mov qword[rax + 16], rdx
        mov qword[rsi + 16], rax
ttlib_LBB15_78:
        add r13, 20
        jmp ttlib_LBB15_64
ttlib_LBB15_79:
        test r12, r12
        je ttlib_LBB15_96
        xor eax, eax
        xor edi, edi
        mov rcx, r12
ttlib_LBB15_81:
        test rcx, rcx
        je ttlib_LBB15_96
        mov esi, dword[rcx]
        mov edx, dword[rcx + 24]
        test edi, edi
        je ttlib_LBB15_83
        add edx, edi
        jne ttlib_LBB15_88
        mov edi, eax
        sar edi, 10
        mov r8d, esi
        sar r8d, 10
        cmp edi, dword[rbp - 56]
        setl dl
        test r8d, r8d
        setns r9b
        and r9b, dl
        xor edx, edx
        cmp r9b, 1
        jne ttlib_LBB15_88
        mov r9d, edi
        cmp edi, r8d
        jne ttlib_LBB15_89
        sub esi, eax
        imul esi, dword[rbp - 64]
        shr esi, 10
        add byte[r14 + r9], sil
        jmp ttlib_LBB15_88
ttlib_LBB15_83:
        mov eax, esi
ttlib_LBB15_88:
        mov rcx, qword[rcx + 16]
        mov edi, edx
        jmp ttlib_LBB15_81
ttlib_LBB15_89:
        test edi, edi
        js ttlib_LBB15_90
        mov r10d, eax
        and r10d, 1023
        mov r11d, 1024
        sub r11d, r10d
        imul r11d, dword[rbp - 64]
        shr r11d, 10
        add byte[r14 + r9], r11b
        inc edi
        jmp ttlib_LBB15_92
ttlib_LBB15_90:
        xor edi, edi
ttlib_LBB15_92:
        mov r9, qword[rbp - 80]
        cmp r8d, dword[rbp - 56]
        jge ttlib_LBB15_94
        mov r9d, r8d
        and esi, 1023
        imul esi, dword[rbp - 64]
        shr esi, 10
        add byte[r14 + r9], sil
        jmp ttlib_LBB15_94
ttlib_LBB15_95:
        add byte[r14 + rdi], r15b
        inc rdi
ttlib_LBB15_94:
        cmp rdi, r9
        jae ttlib_LBB15_88
        jmp ttlib_LBB15_95
ttlib_LBB15_96:
        mov eax, ebx
        inc eax
        mov ebx, dword[rbp - 52]
        inc ebx
        jmp ttlib_LBB15_48
ttlib_LBB15_97:
        mov dword[rbp - 52], eax
        mov rbx, qword[rbp - 120]
        mov rdi, rbx
        mov rdx, qword[rbp - 80]
        imul rdi, rdx
        add rdi, qword[rbp - 232]
        mov rsi, r14
        call memcpy
        inc rbx
        jmp ttlib_LBB15_46
ttlib_LBB15_98:
        movss xmm2, dword[rbp - 92]
        cvttss2si eax, xmm2
        mov ecx, dword[rbp - 144]
        add ecx, eax
        mov rdx, qword[rbp - 248]
        add edx, dword[rbp - 136]
        movsxd rax, ecx
        mov rcx, qword[rbp - 240]
        add rcx, rax
        mov r15, qword[rbp - 208]
        mov esi, r15d
        mov r12, rdx
        imul esi, edx
        mov edi, eax
        xor r8d, r8d
        xor r9d, r9d
        mov r14, qword[rbp - 216]
        movss xmm1, dword[rbp - 48]
ttlib_LBB15_99:
        cmp r9, qword[rbp - 224]
        je ttlib_LBB15_107
        lea eax, [r12 + r9]
        cmp eax, r14d
        jae ttlib_LBB15_106
        movsxd r10, esi
        add r10, rcx
        xor r11d, r11d
ttlib_LBB15_102:
        cmp qword[rbp - 80], r11
        je ttlib_LBB15_106
        lea eax, [rdi + r11]
        cmp eax, r15d
        jae ttlib_LBB15_105
        lea eax, [r8 + r11]
        cdqe
        mov rdx, qword[rbp - 232]
        movzx edx, byte[rdx + rax]
        movzx ebx, byte[r10 + r11]
        mov eax, ebx
        xor eax, 255
        imul eax, edx
        add eax, 127
        xor edx, edx
        mov r13w, 255
        div r13w
        add al, bl
        mov byte[r10 + r11], al
ttlib_LBB15_105:
        inc r11
        jmp ttlib_LBB15_102
ttlib_LBB15_106:
        inc r9
        add esi, r15d
        add r8, qword[rbp - 80]
        jmp ttlib_LBB15_99
ttlib_LBB15_107:
        cvtsi2ss xmm0, dword[rbp - 156]
        mov eax, dword[rbp - 152]
        mov r12, qword[rbp - 112]
        add r12, rax
        mulss xmm0, xmm1
        addss xmm2, xmm0
        mov rdi, qword[rbp - 104]
        lea r14, [rbp - 320]
        jmp ttlib_LBB15_8
ttlib_LBB15_108:
        mov rdi, qword[rbp - 104]
        jmp ttlib_LBB15_109
ttlib_LBB15_9:
        mov dword[rbp - 68], 0
ttlib_LBB15_109:
        call release
        mov ecx, dword[rbp - 68]
ttlib_LBB15_110:
        mov eax, ecx
        add rsp, 792
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
prepare:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov rbx, rcx
        mov r15d, edx
        test rsi, rsi
        sete al
        lea ecx, [r15 - 1025]
        cmp ecx, -1023
        setb cl
        xor r12d, r12d
        or cl, al
        jne ttlib_LBB16_3
        mov r14, rdi
        push 56
        pop rdx
        call memcpy
        mov rax, qword[r14 + 8]
        test rax, rax
        je ttlib_LBB16_3
        lea ecx, [r15 + 2*r15]
        shr ecx, 2
        cvtsi2ss xmm0, ecx
        movsxd rcx, dword[r14 + 36]
        movzx edx, byte[rax + rcx + 4]
        shl edx, 8
        movzx esi, byte[rax + rcx + 5]
        movsx edx, dx
        or edx, esi
        movzx esi, byte[rax + rcx + 6]
        shl esi, 8
        movzx eax, byte[rax + rcx + 7]
        movsx ecx, si
        or ecx, eax
        sub edx, ecx
        cvtsi2ss xmm1, edx
        divss xmm0, xmm1
        movss dword[rbx], xmm0
        push 1
        pop r12
ttlib_LBB16_3:
        mov eax, r12d
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
alloc:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rdx, rdi
        xor ebx, ebx
        push 10
        pop rdi
        push 48
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        cmovs rax, rbx
        add rsp, 8
        pop rbx
        pop rbp
        ret
release:
        push rbp
        mov rbp, rsp
        test rdi, rdi
        je ttlib_LBB18_1
        mov rdx, rdi
        push 10
        pop rdi
        push 49
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        pop rbp
        jmp native_call
ttlib_LBB18_1:
        pop rbp
        ret
text_out_mem:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 40
        mov ebx, r8d
        mov r14d, ecx
        mov r13d, edx
        mov r15, rsi
        mov qword[rbp - 72], rdi
        call get_width
        cmp eax, 32768
        ja ttlib_LBB19_1
        mov r12d, eax
        mov qword[rbp - 64], r15
        mov r15d, eax
        imul r15d, r13d
        movsxd rax, r15d
        lea rdi, [rax + 2*rax]
        add rdi, 8
        call alloc
        test rax, rax
        je ttlib_LBB19_1
        mov dword[rax], r12d
        mov dword[rax + 4], r13d
        test r15d, r15d
        je ttlib_LBB19_2
        mov qword[rbp - 56], r15
        lea ecx, [r15 + r15]
        movsxd rcx, ecx
        lea r15, [rax + rcx]
        add r15, 8
        mov qword[rbp - 48], rax
        mov rdi, qword[rbp - 72]
        mov rsi, qword[rbp - 64]
        mov rdx, r15
        mov ecx, r12d
        mov r8d, r13d
        call truetype
        test eax, eax
        je ttlib_LBB19_6
        mov rdi, qword[rbp - 48]
        call release
ttlib_LBB19_1:
        xor eax, eax
ttlib_LBB19_2:
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ttlib_LBB19_6:
        mov rsi, qword[rbp - 48]
        add rsi, 8
        xor edi, edi
        mov r8, qword[rbp - 56]
        test r8d, r8d
        cmovle r8d, edi
        mov r9d, 255
        mov r10, 4294967296
        xor r11d, r11d
        mov qword[rbp - 80], r15
ttlib_LBB19_7:
        cmp r11, r8
        je ttlib_LBB19_8
        movzx r15d, byte[r15 + r11]
        mov r12d, r15d
        xor r12d, 255
        xor ecx, ecx
        mov r13, rdi
ttlib_LBB19_10:
        cmp rcx, 24
        je ttlib_LBB19_11
        mov edx, r14d
        sar edx, cl
        and edx, r9d
        imul edx, r15d
        mov eax, ebx
        sar eax, cl
        and eax, r9d
        imul eax, r12d
        add eax, edx
        xor edx, edx
        div r9d
        mov rdx, r13
        sar rdx, 32
        mov byte[rsi + rdx], al
        add r13, r10
        add rcx, 8
        jmp ttlib_LBB19_10
ttlib_LBB19_11:
        inc r11
        mov rax, 12884901888
        add rdi, rax
        mov r15, qword[rbp - 80]
        jmp ttlib_LBB19_7
ttlib_LBB19_8:
        mov rax, qword[rbp - 48]
        jmp ttlib_LBB19_2
free_picture:
        push rbp
        mov rbp, rsp
        pop rbp
        jmp release
text_out:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 56
        mov r12d, r9d
        mov r14d, edx
        call text_out_mem
        push -1
        pop r13
        test rax, rax
        je ttlib_LBB21_9
        mov rbx, rax
        mov eax, dword[rax]
        mov r15d, eax
        imul r15d, r14d
        test r15d, r15d
        je ttlib_LBB21_2
        mov dword[rbp - 44], eax
        mov dword[rbp - 48], r12d
        movsxd rdi, r15d
        shl rdi, 2
        call alloc
        test rax, rax
        je ttlib_LBB21_8
        mov r12, rax
        mov eax, dword[rbp + 16]
        xor ecx, ecx
        test r15d, r15d
        cmovle r15d, ecx
        mov rdx, 12884901888
        xor esi, esi
ttlib_LBB21_5:
        cmp r15, rsi
        je ttlib_LBB21_6
        mov rdi, rcx
        sar rdi, 32
        movzx r8d, word[rbx + rdi + 8]
        movzx edi, byte[rbx + rdi + 10]
        shl edi, 16
        or edi, r8d
        mov dword[r12 + 4*rsi], edi
        inc rsi
        add rcx, rdx
        jmp ttlib_LBB21_5
ttlib_LBB21_6:
        lea rcx, [rbp - 96]
        mov edx, dword[rbp - 48]
        mov dword[rcx], edx
        mov dword[rcx + 4], eax
        mov eax, dword[rbp - 44]
        mov dword[rcx + 8], eax
        mov dword[rcx + 12], r14d
        and qword[rcx + 16], 0
        mov dword[rcx + 24], eax
        mov dword[rcx + 28], r14d
        mov qword[rcx + 32], r12
        shl eax, 2
        mov dword[rcx + 40], eax
        and dword[rcx + 44], 0
        xor r13d, r13d
        push 13
        pop rdi
        mov esi, 155
        mov edx, 536870912
        xor r8d, r8d
        call native_call
        mov r14, rax
        mov rdi, r12
        call release
        mov rdi, rbx
        call release
        neg r14
        sbb r13d, r13d
        jmp ttlib_LBB21_9
ttlib_LBB21_2:
        mov rdi, rbx
        call release
        xor r13d, r13d
        jmp ttlib_LBB21_9
ttlib_LBB21_8:
        mov rdi, rbx
        call release
ttlib_LBB21_9:
        mov eax, r13d
        add rsp, 56
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
be32:
        push rbp
        mov rbp, rsp
        mov eax, dword[rdi]
        bswap eax
        pop rbp
        ret
stbtt__find_table:
        push rbp
        mov rbp, rsp
        mov eax, esi
        movzx eax, word[rdi + rax + 4]
        rol ax, 8
        movzx ecx, ax
        add esi, 12
ttlib_LBB23_1:
        sub rcx, 1
        jb ttlib_LBB23_7
        mov eax, esi
        movzx r8d, byte[rdi + rax]
        movsx r9d, byte[rdx]
        cmp r8d, r9d
        jne ttlib_LBB23_6
        add rax, rdi
        movzx r8d, byte[rax + 1]
        movsx r9d, byte[rdx + 1]
        cmp r8d, r9d
        jne ttlib_LBB23_6
        movzx r8d, byte[rax + 2]
        movsx r9d, byte[rdx + 2]
        cmp r8d, r9d
        jne ttlib_LBB23_6
        movzx r8d, byte[rax + 3]
        movsx r9d, byte[rdx + 3]
        cmp r8d, r9d
        je ttlib_LBB23_8
ttlib_LBB23_6:
        add esi, 16
        jmp ttlib_LBB23_1
ttlib_LBB23_7:
        xor eax, eax
        pop rbp
        ret
ttlib_LBB23_8:
        add rax, 8
        mov rdi, rax
        pop rbp
        jmp ttULONG
table_size:
        push rbp
        mov rbp, rsp
        mov eax, esi
        add rdi, rax
        add rdi, 24
        movzx eax, word[rdi - 20]
        rol ax, 8
        movzx eax, ax
ttlib_LBB24_1:
        sub eax, 1
        jb ttlib_LBB24_7
        movzx ecx, byte[rdi - 12]
        movsx esi, byte[rdx]
        cmp ecx, esi
        jne ttlib_LBB24_6
        movzx ecx, byte[rdi - 11]
        movsx esi, byte[rdx + 1]
        cmp ecx, esi
        jne ttlib_LBB24_6
        movzx ecx, byte[rdi - 10]
        movsx esi, byte[rdx + 2]
        cmp ecx, esi
        jne ttlib_LBB24_6
        movzx ecx, byte[rdi - 9]
        movsx esi, byte[rdx + 3]
        cmp ecx, esi
        je ttlib_LBB24_8
ttlib_LBB24_6:
        add rdi, 16
        jmp ttlib_LBB24_1
ttlib_LBB24_7:
        xor eax, eax
        pop rbp
        ret
ttlib_LBB24_8:
        pop rbp
        jmp be32
location:
        push rbp
        mov rbp, rsp
        mov rax, rdi
        movsxd rdi, dword[rdi + 24]
        add rdi, qword[rax + 8]
        cmp dword[rax + 52], 0
        je ttlib_LBB25_1
        shl esi, 2
        add rdi, rsi
        pop rbp
        jmp be32
ttlib_LBB25_1:
        add esi, esi
        movzx eax, byte[rdi + rsi]
        movzx ecx, byte[rdi + rsi + 1]
        shl eax, 9
        lea eax, [rax + 2*rcx]
        pop rbp
        ret
utf8_cell:
        push rbp
        mov rbp, rsp
        mov dword[rsi], 63
        movzx r8d, byte[rdi]
        test r8d, r8d
        je ttlib_LBB26_1
        test r8b, r8b
        js ttlib_LBB26_4
        push 1
        pop rcx
        mov edx, r8d
ttlib_LBB26_14:
        mov dword[rsi], edx
        mov eax, ecx
        jmp ttlib_LBB26_15
ttlib_LBB26_1:
        xor eax, eax
        jmp ttlib_LBB26_15
ttlib_LBB26_4:
        lea ecx, [r8 + 11]
        push 1
        pop rax
        cmp cl, -51
        jb ttlib_LBB26_15
        cmp r8b, -16
        push 4
        pop rdx
        sbb edx, 0
        cmp r8b, -32
        push 2
        pop rcx
        cmovae ecx, edx
        push 127
        pop rdx
        shr edx, cl
        and edx, r8d
        push 1
        pop r9
ttlib_LBB26_6:
        cmp r9, rcx
        jae ttlib_LBB26_9
        movzx r10d, byte[rdi + r9]
        mov r11d, r10d
        and r11d, -64
        cmp r11d, 128
        jne ttlib_LBB26_15
        shl edx, 6
        and r10d, 63
        or edx, r10d
        inc r9
        jmp ttlib_LBB26_6
ttlib_LBB26_9:
        and r8b, -16
        cmp r8b, -32
        jne ttlib_LBB26_11
        cmp edx, 2048
        jb ttlib_LBB26_15
ttlib_LBB26_11:
        cmp ecx, 4
        jne ttlib_LBB26_13
        cmp edx, 65536
        jb ttlib_LBB26_15
ttlib_LBB26_13:
        mov edi, edx
        and edi, -2048
        cmp edi, 55296
        sete dil
        cmp edx, 1114112
        setae r8b
        or r8b, dil
        je ttlib_LBB26_14
ttlib_LBB26_15:
        pop rbp
        ret
stbtt_GetGlyphHMetrics:
        push rbp
        mov rbp, rsp
        mov rax, qword[rdi + 8]
        movsxd rcx, dword[rdi + 36]
        movzx ecx, word[rax + rcx + 34]
        rol cx, 8
        movzx ecx, cx
        movsxd rdi, dword[rdi + 40]
        add rdi, rax
        lea eax, [4*rsi]
        cdqe
        lea r8, [rdi + rax]
        cmp esi, ecx
        lea rsi, [rdi + 4*rcx - 4]
        lea rcx, [rdi + 4*rcx - 3]
        lea rax, [rax + rdi + 1]
        cmovge rax, rcx
        cmovl rsi, r8
        movzx ecx, byte[rsi]
        shl ecx, 8
        movzx eax, byte[rax]
        movsx ecx, cx
        or ecx, eax
        mov dword[rdx], ecx
        pop rbp
        ret
glyph_for:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
        call stbtt_FindGlyphIndex
        xor ecx, ecx
        cmp eax, dword[rbx + 20]
        cmovae eax, ecx
        add rsp, 8
        pop rbx
        pop rbp
        ret
valid_shape:
        xor eax, eax
        cmp edx, 12
        jg ttlib_LBB29_35
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov ebx, esi
        mov r13, rdi
        cmp esi, dword[rdi + 20]
        jae ttlib_LBB29_34
        dec dword[rcx]
        js ttlib_LBB29_34
        mov r12d, edx
        mov qword[rbp - 56], rcx
        mov rdi, r13
        mov esi, ebx
        call location
        mov r15d, eax
        inc ebx
        mov rdi, r13
        mov esi, ebx
        call location
        push 1
        pop rcx
        sub eax, r15d
        jne ttlib_LBB29_5
        mov eax, ecx
        jmp ttlib_LBB29_34
ttlib_LBB29_5:
        mov rdx, qword[r13 + 8]
        movsxd rdi, dword[r13 + 32]
        lea r10, [rdx + rdi]
        mov r8d, r15d
        movzx ecx, byte[r8 + r10]
        shl ecx, 8
        movzx esi, byte[r8 + r10 + 1]
        movsx ebx, cx
        or ebx, esi
        test bx, bx
        je ttlib_LBB29_6
        add r10, r8
        test cx, cx
        mov dword[rbp - 44], eax
        js ttlib_LBB29_8
        mov esi, ebx
        lea rcx, [rsi + rsi]
        lea r9d, [rcx + 12]
        cmp r9d, eax
        mov eax, 0
        ja ttlib_LBB29_34
        mov r12, r10
        add rdi, r8
        lea r8, [rdx + rdi]
        add r8, 11
        xor r10d, r10d
        push -12
        pop r9
        xor edi, edi
ttlib_LBB29_20:
        movzx r11d, byte[r8 + 2*r10 - 1]
        shl r11d, 8
        movzx edx, byte[r8 + 2*r10]
        or edx, r11d
        cmp esi, r10d
        je ttlib_LBB29_24
        cmp edi, edx
        ja ttlib_LBB29_22
        inc edx
        add r9d, -2
        inc r10
        mov edi, edx
        jmp ttlib_LBB29_20
ttlib_LBB29_8:
        inc r12d
        push 10
        pop r15
ttlib_LBB29_9:
        lea ecx, [r15 + 4]
        cmp ecx, eax
        ja ttlib_LBB29_22
        mov eax, r15d
        movzx ebx, byte[r10 + rax + 1]
        test bl, 2
        je ttlib_LBB29_22
        movzx esi, byte[r10 + rax + 2]
        shl esi, 8
        test si, si
        js ttlib_LBB29_22
        mov r14, r10
        movzx eax, byte[r10 + rax + 3]
        or esi, eax
        mov rdi, r13
        mov edx, r12d
        mov rcx, qword[rbp - 56]
        call valid_shape
        test eax, eax
        je ttlib_LBB29_22
        push 2
        pop rax
        test bl, 8
        jne ttlib_LBB29_16
        push 4
        pop rax
        test bl, 64
        jne ttlib_LBB29_16
        mov eax, ebx
        shr eax, 4
        and eax, -8
ttlib_LBB29_16:
        mov ecx, ebx
        and ecx, 1
        lea ecx, [2*rcx + 6]
        add r15d, ecx
        add r15d, eax
        mov eax, dword[rbp - 44]
        cmp r15d, eax
        ja ttlib_LBB29_22
        mov r10, r14
        test bl, 32
        jne ttlib_LBB29_9
ttlib_LBB29_6:
        push 1
        pop rax
        jmp ttlib_LBB29_34
ttlib_LBB29_22:
        xor eax, eax
        jmp ttlib_LBB29_34
ttlib_LBB29_24:
        mov r13d, ebx
        sub edx, r9d
        lea r8d, [rdi - 2]
        xor esi, esi
        push 1
        pop r9
        xor r10d, r10d
        mov eax, dword[rbp - 44]
ttlib_LBB29_25:
        mov ebx, edi
        sub ebx, r10d
        seta r14b
        jbe ttlib_LBB29_26
        cmp edx, eax
        jae ttlib_LBB29_26
        mov r15d, edx
        movzx r11d, byte[r12 + r15]
        inc r15
        test r11b, 8
        jne ttlib_LBB29_30
        mov edx, r15d
        mov r15d, r9d
        jmp ttlib_LBB29_37
ttlib_LBB29_30:
        cmp r15d, dword[rbp - 44]
        jae ttlib_LBB29_31
        add edx, 2
        movzx r15d, byte[r12 + r15]
        inc r15d
ttlib_LBB29_37:
        mov r14b, 1
        cmp r15d, ebx
        ja ttlib_LBB29_38
        add r10d, r15d
        test r11b, 1
        jne ttlib_LBB29_44
        cmp r10d, edi
        jne ttlib_LBB29_44
        cmp edi, 1
        je ttlib_LBB29_38
        cmp r13w, 2
        jl ttlib_LBB29_44
        movzx ebx, word[r12 + rcx + 6]
        rol bx, 8
        movzx ebx, bx
        cmp r8d, ebx
        je ttlib_LBB29_38
ttlib_LBB29_44:
        mov ebx, r11d
        not ebx
        mov r14d, ebx
        shr r14d, 3
        and r14d, 2
        test r11b, 2
        cmovne r14d, r9d
        shr ebx, 4
        and ebx, 2
        test r11b, 4
        cmovne ebx, r9d
        add ebx, r14d
        imul r15d, ebx
        add esi, r15d
        jmp ttlib_LBB29_25
ttlib_LBB29_38:
        mov r15d, edx
        jmp ttlib_LBB29_32
ttlib_LBB29_26:
        mov r15d, edx
        jmp ttlib_LBB29_33
ttlib_LBB29_31:
        mov r14b, 1
ttlib_LBB29_32:
        mov eax, dword[rbp - 44]
ttlib_LBB29_33:
        sub eax, r15d
        cmp esi, eax
        setbe al
        not r14b
        and r14b, al
        movzx eax, r14b
ttlib_LBB29_34:
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
ttlib_LBB29_35:
        ret
        align 16
ttlib_LCPI30_0:
        dd 0x80000000
        dd 0x80000000
        dd 0x80000000
        dd 0x80000000
stbtt_GetGlyphBitmapBoxSubpixel:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 40
        mov rbx, r9
        mov r14, r8
        mov r15, rcx
        mov r12, rdx
        movaps dqword[rbp - 64], xmm1
        movaps dqword[rbp - 80], xmm0
        mov r13, rdi
        call stbtt__GetGlyfOffset
        test eax, eax
        js ttlib_LBB30_1
        mov rsi, qword[r13 + 8]
        mov edi, eax
        movzx r8d, word[rsi + rdi + 2]
        rol r8w, 8
        movzx ecx, byte[rsi + rdi + 4]
        movzx eax, byte[rsi + rdi + 5]
        movzx edx, byte[rsi + rdi + 6]
        movzx r9d, byte[rsi + rdi + 8]
        shl r9d, 8
        movzx r10d, byte[rsi + rdi + 9]
        movsx r9d, r9w
        or r9d, r10d
        movsx r8d, r8w
        cvtsi2ss xmm0, r8d
        neg r9d
        cvtsi2ss xmm1, r9d
        movzx esi, byte[rsi + rdi + 7]
        unpcklps xmm1, xmm0
        movaps xmm4, dqword[rbp - 64]
        movaps xmm0, xmm4
        movaps xmm3, dqword[rbp - 80]
        unpcklps xmm0, xmm3
        mulps xmm0, xmm1
        xorps xmm1, xmm1
        addps xmm1, xmm0
        cvttps2dq xmm1, xmm1
        cvtdq2ps xmm2, xmm1
        cmpltps xmm0, xmm2
        unpcklps xmm0, xmm0
        movmskpd edi, xmm0
        mov r8d, edi
        shr r8b, 1
        pshufd xmm0, xmm1, 85
        movd r9d, xmm0
        movzx r8d, r8b
        sub r9d, r8d
        mov dword[r12], r9d
        movd r8d, xmm1
        and edi, 1
        sub r8d, edi
        mov dword[r15], r8d
        test r14, r14
        movaps xmm2, xmm4
        je ttlib_LBB30_6
        movzx edx, dx
        shl edx, 8
        movzx esi, si
        or esi, edx
        movsx edx, si
        cvtsi2ss xmm0, edx
        mulss xmm3, xmm0
        xorps xmm0, xmm0
        addss xmm0, xmm3
        xorps xmm0, dqword[ttlib_LCPI30_0]
        cvttss2si edx, xmm0
        cvttps2dq xmm1, xmm0
        cvtdq2ps xmm1, xmm1
        xor esi, esi
        ucomiss xmm1, xmm0
        seta sil
        sub esi, edx
        mov dword[r14], esi
ttlib_LBB30_6:
        test rbx, rbx
        je ttlib_LBB30_9
        shl ecx, 8
        movsx ecx, cx
        or ecx, eax
        neg ecx
        cvtsi2ss xmm0, ecx
        mulss xmm2, xmm0
        xorps xmm0, xmm0
        addss xmm0, xmm2
        xorps xmm0, dqword[ttlib_LCPI30_0]
        cvttss2si ecx, xmm0
        cvttps2dq xmm1, xmm0
        cvtdq2ps xmm1, xmm1
        xor eax, eax
        ucomiss xmm1, xmm0
        seta al
        sub eax, ecx
        jmp ttlib_LBB30_8
ttlib_LBB30_1:
        and dword[r12], 0
        and dword[r15], 0
        test r14, r14
        je ttlib_LBB30_3
        and dword[r14], 0
ttlib_LBB30_3:
        xor eax, eax
        test rbx, rbx
        je ttlib_LBB30_9
ttlib_LBB30_8:
        mov dword[rbx], eax
ttlib_LBB30_9:
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
stbtt__GetGlyfOffset:
        push -1
        pop rax
        cmp esi, dword[rdi + 20]
        jge ttlib_LBB31_6
        mov ecx, dword[rdi + 52]
        cmp ecx, 1
        jg ttlib_LBB31_6
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        movsxd r15, dword[rdi + 24]
        add r15, qword[rdi + 8]
        mov r14d, dword[rdi + 32]
        test ecx, ecx
        je ttlib_LBB31_3
        shl esi, 2
        movsxd r12, esi
        lea rdi, [r15 + r12]
        call ttULONG
        mov ebx, eax
        lea rdi, [r15 + r12]
        add rdi, 4
        call ttULONG
        jmp ttlib_LBB31_5
ttlib_LBB31_3:
        add esi, esi
        movsxd rax, esi
        movzx ecx, byte[r15 + rax]
        movzx edx, byte[r15 + rax + 1]
        shl ecx, 9
        lea ebx, [rcx + 2*rdx]
        movzx ecx, byte[r15 + rax + 2]
        movzx eax, byte[r15 + rax + 3]
        shl ecx, 9
        lea eax, [rcx + 2*rax]
ttlib_LBB31_5:
        add r14d, ebx
        cmp ebx, eax
        push -1
        pop rax
        cmovne eax, r14d
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
ttlib_LBB31_6:
        ret
        align 16
ttlib_LCPI32_0:
        db 0
        db 255
        db 255
        db 255
        db 255
        db 255
        db 255
        db 255
        db 255
        db 255
        db 255
        db 255
        db 255
        db 255
        db 255
        db 255
ttlib_LCPI32_1:
        db 255
        db 0
        db 255
        db 255
        db 255
        db 255
        db 255
        db 255
        db 255
        db 255
        db 255
        db 255
        db 255
        db 255
        db 255
        db 255
ttlib_LCPI32_3:
        dd 0x38800000
        dd 0x38800000
        db 4 dup 0
        db 4 dup 0
ttlib_LCPI32_4:
        dd 0x3f800000
        dd 0x3f800000
        db 4 dup 0
        db 4 dup 0
ttlib_LCPI32_5:
        dw 255
        dw 255
        dw 255
        dw 255
        dw 255
        dw 255
        dw 255
        dw 255
ttlib_LCPI32_6:
        db 255
        db 0
        db 255
        db 0
        db 0
        db 0
        db 0
        db 0
        db 0
        db 0
        db 0
        db 0
        db 0
        db 0
        db 0
        db 0
        align 4
ttlib_LCPI32_2:
        dd 0x38800000
stbtt_GetGlyphShape:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 168
        mov r14, rdx
        mov r15, rdi
        mov rbx, qword[rdi + 8]
        call stbtt__GetGlyfOffset
        mov qword[rbp - 192], r14
        and qword[r14], 0
        xor ecx, ecx
        test eax, eax
        js ttlib_LBB32_77
        mov eax, eax
        lea r14, [rbx + rax]
        movzx eax, word[rbx + rax]
        rol ax, 8
        test ax, ax
        jle ttlib_LBB32_47
        movzx eax, ax
        lea r12d, [rax + rax]
        movzx ebx, byte[r14 + r12 + 10]
        mov rdx, r15
        mov r15, r14
        movzx r14d, byte[r14 + r12 + 11]
        movzx ecx, word[r15 + r12 + 8]
        rol cx, 8
        movzx r13d, cx
        lea eax, [r13 + 2*rax]
        imul esi, eax, 10
        mov rdi, qword[rdx]
        add esi, 10
        call reserve
        xor ecx, ecx
        test rax, rax
        je ttlib_LBB32_77
        mov rdi, rax
        lea rax, [r15 + r12]
        add rax, 10
        add r15, 10
        mov qword[rbp - 152], r15
        shl ebx, 8
        add rbx, rax
        lea rax, [r14 + rbx]
        add rax, 2
        lea ecx, [r13 + 1]
        imul rdx, r12, 10
        lea rsi, [rdx + rdi]
        add rsi, 8
        xor r9d, r9d
        mov r10, rcx
        xor r8d, r8d
ttlib_LBB32_4:
        sub r10, 1
        jb ttlib_LBB32_5
        test r9b, r9b
        je ttlib_LBB32_17
        dec r9b
        jmp ttlib_LBB32_21
ttlib_LBB32_17:
        mov r8b, byte[rax]
        test r8b, 8
        jne ttlib_LBB32_19
        inc rax
        xor r9d, r9d
        jmp ttlib_LBB32_21
ttlib_LBB32_19:
        mov r9b, byte[rax + 1]
        add rax, 2
ttlib_LBB32_21:
        mov byte[rsi], r8b
        add rsi, 10
        jmp ttlib_LBB32_4
ttlib_LBB32_5:
        lea rsi, [rdx + rdi]
        add rsi, 8
        xor ebx, ebx
        mov r8, rcx
        mov qword[rbp - 56], rdi
ttlib_LBB32_6:
        sub r8, 1
        jb ttlib_LBB32_7
        movzx r9d, byte[rsi]
        test r9b, 2
        jne ttlib_LBB32_23
        test r9b, 16
        jne ttlib_LBB32_26
        movzx r9d, word[rax]
        rol r9w, 8
        add ebx, r9d
        add rax, 2
        jmp ttlib_LBB32_26
ttlib_LBB32_23:
        movzx r10d, byte[rax]
        inc rax
        mov r11d, r10d
        neg r11d
        test r9b, 16
        cmovne r11d, r10d
        add ebx, r11d
        mov rdi, qword[rbp - 56]
ttlib_LBB32_26:
        mov word[rsi - 8], bx
        add rsi, 10
        jmp ttlib_LBB32_6
ttlib_LBB32_7:
        add rdx, rdi
        add rdx, 8
        xor esi, esi
ttlib_LBB32_8:
        sub rcx, 1
        jb ttlib_LBB32_9
        movzx r10d, byte[rdx]
        test r10b, 4
        jne ttlib_LBB32_28
        test r10b, 32
        jne ttlib_LBB32_31
        movzx r8d, word[rax]
        rol r8w, 8
        add esi, r8d
        add rax, 2
        jmp ttlib_LBB32_31
ttlib_LBB32_28:
        movzx r8d, byte[rax]
        inc rax
        mov r9d, r8d
        neg r9d
        test r10b, 32
        cmovne r9d, r8d
        add esi, r9d
ttlib_LBB32_31:
        mov word[rdx - 6], si
        add rdx, 10
        jmp ttlib_LBB32_8
ttlib_LBB32_9:
        xor edx, edx
        xor ecx, ecx
        mov qword[rbp - 112], 0
        mov qword[rbp - 96], 0
        xor r8d, r8d
        xor r9d, r9d
        mov qword[rbp - 48], 0
        mov qword[rbp - 128], 0
        xor r11d, r11d
        mov qword[rbp - 176], 0
        xor eax, eax
        xor esi, esi
        mov qword[rbp - 80], r12
        mov qword[rbp - 144], r13
ttlib_LBB32_10:
        cmp eax, r13d
        jg ttlib_LBB32_75
        lea r10d, [rax + r12]
        movsxd r10, r10d
        imul r15, r10, 10
        movzx r14d, byte[rdi + r15 + 8]
        movzx r10d, word[rdi + r15]
        movzx ebx, word[rdi + r15 + 2]
        movsx r13d, r10w
        movsx r12d, bx
        cmp r11d, eax
        jne ttlib_LBB32_36
        mov ebx, r11d
        test r11d, r11d
        je ttlib_LBB32_14
        push qword[rbp - 96]
        push qword[rbp - 112]
        push qword[rbp - 128]
        push qword[rbp - 48]
        call stbtt__close_shape
        add rsp, 32
        mov esi, eax
ttlib_LBB32_14:
        and r14d, 1
        je ttlib_LBB32_32
        mov r8d, r13d
        mov r9d, r12d
        mov r13, qword[rbp - 48]
        mov r12, qword[rbp - 128]
        mov rdi, qword[rbp - 56]
        jmp ttlib_LBB32_35
ttlib_LBB32_36:
        mov r15d, r11d
        movsxd r11, esi
        test r14b, 1
        jne ttlib_LBB32_41
        test edx, edx
        je ttlib_LBB32_38
        inc esi
        imul rdx, r11, 10
        mov rbx, qword[rbp - 112]
        lea r11d, [rbx + r13]
        shr r11d, 1
        mov r14, qword[rbp - 96]
        lea r10d, [r14 + r12]
        shr r10d, 1
        mov rdi, qword[rbp - 56]
        mov byte[rdi + rdx + 8], 3
        mov word[rdi + rdx], r11w
        mov word[rdi + rdx + 2], r10w
        mov word[rdi + rdx + 4], bx
        mov word[rdi + rdx + 6], r14w
        push 1
        pop rdx
        mov qword[rbp - 112], r13
        mov qword[rbp - 96], r12
        jmp ttlib_LBB32_39
ttlib_LBB32_41:
        imul r11, r11, 10
        add r11, qword[rbp - 56]
        test edx, edx
        je ttlib_LBB32_43
        mov byte[r11 + 8], 3
        mov word[r11], r10w
        mov word[r11 + 2], bx
        mov rdx, qword[rbp - 112]
        mov word[r11 + 4], dx
        mov rdx, qword[rbp - 96]
        jmp ttlib_LBB32_44
ttlib_LBB32_32:
        mov rdi, qword[rbp - 56]
        add r15, rdi
        movsx r8d, word[r15 + 10]
        test byte[r15 + 18], 1
        jne ttlib_LBB32_34
        add r8d, r13d
        sar r8d, 1
        movsx r9d, word[r15 + 12]
        add r9d, r12d
        sar r9d, 1
        jmp ttlib_LBB32_35
ttlib_LBB32_38:
        push 1
        pop rdx
        mov qword[rbp - 112], r13
        mov qword[rbp - 96], r12
        mov rdi, qword[rbp - 56]
ttlib_LBB32_39:
        mov r12, qword[rbp - 80]
        mov r13, qword[rbp - 144]
        jmp ttlib_LBB32_45
ttlib_LBB32_43:
        mov byte[r11 + 8], 2
        mov word[r11], r10w
        mov word[r11 + 2], bx
        and word[r11 + 4], 0
        xor edx, edx
ttlib_LBB32_44:
        mov r12, qword[rbp - 80]
        mov r13, qword[rbp - 144]
        mov word[r11 + 6], dx
        inc esi
        xor edx, edx
        mov rdi, qword[rbp - 56]
ttlib_LBB32_45:
        mov r11d, r15d
        jmp ttlib_LBB32_46
ttlib_LBB32_34:
        movsx r9d, word[r15 + 12]
        inc ebx
ttlib_LBB32_35:
        mov eax, ebx
        xor r14d, 1
        movsxd rcx, esi
        imul rcx, rcx, 10
        mov byte[rdi + rcx + 8], 1
        mov word[rdi + rcx], r8w
        mov word[rdi + rcx + 2], r9w
        and dword[rdi + rcx + 4], 0
        mov r10, qword[rbp - 176]
        lea ecx, [r10 + r10]
        movsxd rcx, ecx
        mov rdx, qword[rbp - 152]
        movzx ecx, word[rdx + rcx]
        rol cx, 8
        inc esi
        movzx r11d, cx
        inc r11d
        inc r10d
        mov qword[rbp - 176], r10
        xor edx, edx
        mov ecx, r14d
        mov qword[rbp - 48], r13
        mov qword[rbp - 128], r12
        mov r12, qword[rbp - 80]
        mov r13, qword[rbp - 144]
ttlib_LBB32_46:
        inc eax
        jmp ttlib_LBB32_10
ttlib_LBB32_75:
        push qword[rbp - 96]
        push qword[rbp - 112]
        push qword[rbp - 128]
        push qword[rbp - 48]
        call stbtt__close_shape
        mov rdx, qword[rbp - 56]
        add rsp, 32
        mov qword[rbp - 48], rax
        jmp ttlib_LBB32_76
ttlib_LBB32_47:
        cmp ax, -1
        je ttlib_LBB32_49
        mov qword[rbp - 48], 0
        xor edx, edx
ttlib_LBB32_76:
        mov rax, qword[rbp - 192]
        mov qword[rax], rdx
        mov rcx, qword[rbp - 48]
ttlib_LBB32_77:
        mov eax, ecx
        add rsp, 168
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ttlib_LBB32_49:
        add r14, 10
        mov qword[rbp - 48], 0
        push 1
        pop r12
        movdqa xmm0, dqword[ttlib_LCPI32_3]
        punpcklqdq xmm0, xmm0
        movdqa dqword[rbp - 208], xmm0
        xor edx, edx
        mov qword[rbp - 184], r15
ttlib_LBB32_50:
        test r12d, r12d
        je ttlib_LBB32_76
        and qword[rbp - 160], 0
        movzx r12d, byte[r14 + 1]
        lea rax, [r14 + 4]
        pxor xmm0, xmm0
        test r12b, 2
        je ttlib_LBB32_55
        movzx eax, byte[rax]
        test r12b, 1
        jne ttlib_LBB32_53
        shl eax, 8
        pinsrw xmm0, eax, 1
        movzx eax, byte[r14 + 5]
        shl eax, 8
        pinsrw xmm0, eax, 3
        psrad xmm0, 24
        cvtdq2ps xmm0, xmm0
        lea rax, [r14 + 6]
        jmp ttlib_LBB32_55
ttlib_LBB32_53:
        movzx ecx, word[r14 + 5]
        movd xmm0, ecx
        movd xmm1, eax
        movdqa xmm3, dqword[ttlib_LCPI32_0]
        movdqa xmm2, xmm3
        pandn xmm2, xmm1
        movdqa xmm1, xmm0
        pand xmm1, xmm3
        por xmm1, xmm2
        movdqa xmm3, dqword[ttlib_LCPI32_1]
        pand xmm0, xmm3
        movzx eax, byte[r14 + 7]
        movd xmm2, eax
        psllw xmm2, 8
        pandn xmm3, xmm2
        por xmm3, xmm0
        punpcklbw xmm3, xmm1
        punpcklwd xmm0, xmm3
        psrad xmm0, 16
        cvtdq2ps xmm0, xmm0
        lea rax, [r14 + 8]
ttlib_LBB32_55:
        movzx ecx, word[r14 + 2]
        test r12b, 8
        mov qword[rbp - 56], rdx
        movaps dqword[rbp - 144], xmm0
        jne ttlib_LBB32_56
        test r12b, 64
        jne ttlib_LBB32_59
        pxor xmm1, xmm1
        test r12b, r12b
        js ttlib_LBB32_62
        mov r14, rax
        movaps xmm2, dqword[ttlib_LCPI32_4]
        jmp ttlib_LBB32_64
ttlib_LBB32_56:
        movzx edx, word[rax]
        rol dx, 8
        movsx edx, dx
        cvtsi2ss xmm2, edx
        mulss xmm2, dword[ttlib_LCPI32_2]
        add rax, 2
        shufps xmm2, xmm2, 0
        jmp ttlib_LBB32_57
ttlib_LBB32_59:
        movd xmm0, dword[rax]
        movdqa xmm1, xmm0
        psllw xmm1, 8
        punpcklbw xmm0, xmm1
        psrad xmm0, 16
        cvtdq2ps xmm2, xmm0
        mulps xmm2, dqword[ttlib_LCPI32_3]
        add rax, 4
ttlib_LBB32_57:
        pxor xmm1, xmm1
ttlib_LBB32_63:
        mov r14, rax
ttlib_LBB32_64:
        movaps dqword[rbp - 112], xmm2
        rol cx, 8
        movzx ebx, cx
        mulps xmm2, xmm2
        movaps dqword[rbp - 80], xmm2
        movdqa dqword[rbp - 176], xmm1
        movdqa xmm0, xmm1
        mulps xmm0, xmm1
        movaps dqword[rbp - 128], xmm0
        shufps xmm0, xmm0, 85
        addss xmm0, xmm2
        call sqrtf
        movaps dqword[rbp - 96], xmm0
        movaps xmm0, dqword[rbp - 80]
        shufps xmm0, xmm0, 85
        addss xmm0, dword[rbp - 128]
        call sqrtf
        movaps dqword[rbp - 128], xmm0
        mov rdi, r15
        mov esi, ebx
        lea rdx, [rbp - 160]
        call stbtt_GetGlyphShape
        test eax, eax
        jle ttlib_LBB32_65
        mov ebx, eax
        mov dword[rbp - 80], r12d
        movaps xmm2, dqword[rbp - 144]
        movlhps xmm2, xmm2
        movaps xmm3, dqword[rbp - 112]
        movlhps xmm3, xmm3
        mov r13, qword[rbp - 160]
        mov eax, eax
        movaps xmm5, dqword[rbp - 96]
        unpcklps xmm5, dqword[rbp - 128]
        movlhps xmm5, xmm5
        imul r12, rax, 10
        xor eax, eax
        mov rcx, qword[rbp - 48]
        movaps xmm4, dqword[rbp - 176]
ttlib_LBB32_67:
        cmp r12, rax
        je ttlib_LBB32_69
        movq xmm0, qword[r13 + rax]
        punpcklwd xmm0, xmm0
        psrad xmm0, 16
        cvtdq2ps xmm0, xmm0
        movaps xmm1, xmm3
        mulps xmm1, xmm0
        shufps xmm0, xmm0, 177
        mulps xmm0, xmm4
        addps xmm0, xmm1
        addps xmm0, xmm2
        mulps xmm0, xmm5
        cvttps2dq xmm0, xmm0
        packssdw xmm0, xmm0
        movq qword[r13 + rax], xmm0
        add rax, 10
        jmp ttlib_LBB32_67
ttlib_LBB32_69:
        mov qword[rbp - 152], r14
        mov rdi, qword[r15]
        add ebx, ecx
        movsxd rax, ebx
        imul rsi, rax, 10
        mov r15, rcx
        call reserve
        test rax, rax
        je ttlib_LBB32_74
        mov r14, rax
        test r15d, r15d
        jle ttlib_LBB32_72
        mov eax, r15d
        imul rdx, rax, 10
        mov rdi, r14
        mov rsi, qword[rbp - 56]
        call memcpy
        mov r15, qword[rbp - 48]
ttlib_LBB32_72:
        movsxd rax, r15d
        imul rax, rax, 10
        mov rdi, r14
        add rdi, rax
        mov rsi, r13
        mov rdx, r12
        call memcpy
        mov eax, ebx
        mov qword[rbp - 48], rax
        mov rdx, r14
        mov r14, qword[rbp - 152]
        mov r15, qword[rbp - 184]
        mov r12d, dword[rbp - 80]
        jmp ttlib_LBB32_73
ttlib_LBB32_65:
        mov rdx, qword[rbp - 56]
ttlib_LBB32_73:
        and r12d, 32
        jmp ttlib_LBB32_50
ttlib_LBB32_62:
        movq xmm0, qword[rax]
        movdqa xmm1, xmm0
        pand xmm1, dqword[ttlib_LCPI32_5]
        pshuflw xmm2, xmm1, 236
        psllw xmm2, 8
        punpcklbw xmm0, xmm0
        pshufd xmm3, xmm0, 236
        pshuflw xmm3, xmm3, 237
        movd xmm4, dword[ttlib_LCPI32_6]
        pand xmm3, xmm4
        por xmm3, xmm2
        punpcklwd xmm2, xmm3
        psrad xmm2, 16
        cvtdq2ps xmm2, xmm2
        pshuflw xmm1, xmm1, 230
        psllw xmm1, 8
        pshufd xmm0, xmm0, 230
        pshuflw xmm0, xmm0, 237
        pand xmm0, xmm4
        por xmm0, xmm1
        punpcklwd xmm0, xmm0
        psrad xmm0, 16
        cvtdq2ps xmm1, xmm0
        mulps xmm2, dqword[ttlib_LCPI32_3]
        add rax, 8
        movlhps xmm1, xmm1
        mulps xmm1, dqword[rbp - 208]
        jmp ttlib_LBB32_63
ttlib_LBB32_74:
        xor ecx, ecx
        jmp ttlib_LBB32_77
stbtt__close_shape:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov eax, esi
        mov esi, dword[rbp + 40]
        mov r11d, dword[rbp + 32]
        test ecx, ecx
        je ttlib_LBB33_4
        mov ecx, dword[rbp + 24]
        mov ebx, dword[rbp + 16]
        test edx, edx
        je ttlib_LBB33_3
        movsxd rdx, eax
        inc eax
        imul rdx, rdx, 10
        lea r10d, [r11 + rbx]
        shr r10d, 1
        lea r14d, [rsi + rcx]
        shr r14d, 1
        mov byte[rdi + rdx + 8], 3
        mov word[rdi + rdx], r10w
        mov word[rdi + rdx + 2], r14w
        mov word[rdi + rdx + 4], r11w
        mov word[rdi + rdx + 6], si
ttlib_LBB33_3:
        movsxd r10, eax
        imul rdx, r10, 10
        mov byte[rdi + rdx + 8], 3
        mov word[rdi + rdx], r8w
        mov word[rdi + rdx + 2], r9w
        mov word[rdi + rdx + 4], bx
        jmp ttlib_LBB33_7
ttlib_LBB33_4:
        movsxd r10, eax
        imul rcx, r10, 10
        add rcx, rdi
        test edx, edx
        je ttlib_LBB33_6
        mov byte[rcx + 8], 3
        mov word[rcx], r8w
        mov word[rcx + 2], r9w
        mov word[rcx + 4], r11w
        mov ecx, esi
        jmp ttlib_LBB33_7
ttlib_LBB33_6:
        mov byte[rcx + 8], 2
        mov word[rcx], r8w
        mov word[rcx + 2], r9w
        and word[rcx + 4], 0
        xor ecx, ecx
ttlib_LBB33_7:
        imul rdx, r10, 10
        mov word[rdi + rdx + 6], cx
        inc eax
        pop rbx
        pop r14
        pop rbp
        ret
ttlib_L_str_1:
        db 99,109,97,112,0
ttlib_L_str_2:
        db 104,101,97,100,0
ttlib_L_str_3:
        db 109,97,120,112,0
ttlib_L_str_4:
        db 104,104,101,97,0
ttlib_L_str_5:
        db 104,109,116,120,0
ttlib_L_str_6:
        db 108,111,99,97,0
ttlib_L_str_7:
        db 103,108,121,102,0
ttlib_L_str_10:
        db 107,101,114,110,0
