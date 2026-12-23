; Generated native x86-64 assembly.
        align 16
px_demo_LCPI0_0:
        dd 32
        dd 0
        dd 32
        dd 16711680
px_demo_LCPI0_1:
        dd 542327876
        dd 124
        dd 384
        dd 640
px_demo_LCPI0_3:
        dq 0x3fefd31f94f867c6
        dq 0x3fefd31f94f867c6
px_demo_LCPI0_4:
        dq 0x3fbac2609b3c576c
        dq 0x3fbac2609b3c576c
px_demo_LCPI0_9:
        dq 0x4040000000000000
        dq 0x4040000000000000
px_demo_LCPI0_10:
        dd 2147483648
        dd 2147483648
        dd 2147483648
        dd 2147483648
px_demo_LCPI0_11:
        dd 2147483711
        dd 2147483711
        dd 2147483711
        dd 2147483711
px_demo_LCPI0_13:
        dq 0x3fe999999999999a
        dq 0x3fdeb851eb851eb8
px_demo_LCPI0_15:
        dq 0x3fefe6bf2e2660af
        dq 0x3fefe6bf2e2660af
px_demo_LCPI0_16:
        dq 0x3fb415e532398e4d
        dq 0x3fb415e532398e4d
px_demo_LCPI0_17:
        dq 0x3feffd886084cd0b
        dq 0x3feffd886084cd0b
px_demo_LCPI0_18:
        dq 0x3f992155f7a3662b
        dq 0x3f992155f7a3662b
        align 8
px_demo_LCPI0_2:
        dq 0x3ff0000000000000
px_demo_LCPI0_5:
        dq 0x401c000000000000
px_demo_LCPI0_6:
        dq 0x4034000000000000
px_demo_LCPI0_7:
        dq 0x405b000000000000
px_demo_LCPI0_8:
        dq 0x4070000000000000
px_demo_LCPI0_12:
        dq 0xbfd70a3d70a3d70a
px_demo_LCPI0_14:
        dq 0x4069000000000000
demo_main:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 264
        mov r14, rdi
        cmp esi, 2
        lea rax, [px_demo_L_str_1]
        lea rcx, [px_demo_L_str_2]
        cmove rcx, rax
        mov dword[rbp - 48], esi
        cmp esi, 1
        lea rbx, [px_demo_L_str]
        cmovne rbx, rcx
        xor eax, eax
px_demo_LBB0_1:
        mov r12d, eax
        inc eax
        cmp byte[rbx + r12], 0
        jne px_demo_LBB0_1
        cmp dword[rbp - 48], 3
        mov eax, 216
        mov esi, 320
        cmove esi, eax
        push 76
        pop rdx
        cmovne edx, eax
        mov eax, 13107400
        mov ecx, 6553700
        cmove rcx, rax
        mov qword[rbp - 112], rdx
        shl edx, 16
        mov r13, rsi
        or edx, esi
        push 13
        pop rdi
        push 31
        pop rsi
        xor r8d, r8d
        call native_call
        push 1
        pop r15
        test rax, rax
        js px_demo_LBB0_79
        mov edi, r15d
        call START
        test eax, eax
        je px_demo_LBB0_79
        push 13
        pop r15
        push 35
        pop rsi
        mov rdi, r15
        mov rdx, rbx
        mov rcx, r12
        xor r8d, r8d
        call native_call
        push 72
        pop rsi
        push 1
        pop rdx
        mov rdi, r15
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        cmp dword[rbp - 48], 3
        je px_demo_LBB0_6
        mov qword[rbp - 72], 0
        push 13
        pop rdi
        push 99
        pop rsi
        push 7
        pop rdx
        mov r8d, 5242980
        xor ecx, ecx
        call native_call
        mov dword[seed], -365387184
        mov byte[rbp - 41], 1
        mov qword[rbp - 80], 0
        mov qword[rbp - 96], 0
        mov r12, r13
        jmp px_demo_LBB0_18
px_demo_LBB0_6:
        mov qword[rbp - 64], r14
        mov dword[seed], -365387184
        push 1
        pop r15
        mov edi, 640
        mov esi, 384
        mov edx, 537036936
        mov ecx, r15d
        call CreatePixmap
        mov r12, rax
        push 64
        pop rbx
        mov edi, ebx
        mov esi, ebx
        mov edx, 537036936
        mov ecx, r15d
        call CreatePixmap
        mov r14, rax
        mov edi, ebx
        mov esi, ebx
        mov edx, 537036936
        mov ecx, r15d
        call CreatePixmap
        mov rdx, rax
        mov qword[rbp - 72], r12
        test r12, r12
        setne al
        mov qword[rbp - 80], r14
        test r14, r14
        setne cl
        and cl, al
        mov qword[rbp - 96], rdx
        test rdx, rdx
        setne al
        and al, cl
        cmp al, 1
        jne px_demo_LBB0_73
        mov r12, r13
        mov rax, qword[rbp - 64]
        test rax, rax
        je px_demo_LBB0_9
        cmp byte[rax], 0
        lea rsi, [px_demo_L_str_3]
        cmovne rsi, rax
        jmp px_demo_LBB0_10
px_demo_LBB0_9:
        lea rsi, [px_demo_L_str_3]
px_demo_LBB0_10:
        push 4
        pop rdi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js px_demo_LBB0_17
        mov r14, rax
        lea rsi, [rbp - 304]
        mov edx, 128
        mov rdi, rax
        call read_all
        mov byte[rbp - 41], 1
        test eax, eax
        je px_demo_LBB0_16
        movaps xmm0, dqword[rbp - 304]
        movaps xmm1, dqword[rbp - 288]
        movaps xmm2, dqword[rbp - 240]
        movaps xmm3, dqword[rbp - 224]
        shufps xmm1, xmm0, 48
        shufps xmm2, xmm3, 19
        shufps xmm2, xmm3, 232
        pcmpeqd xmm2, dqword[px_demo_LCPI0_0]
        shufps xmm0, xmm1, 36
        pcmpeqd xmm0, dqword[px_demo_LCPI0_1]
        packssdw xmm0, xmm2
        packsswb xmm0, xmm0
        pmovmskb eax, xmm0
        not eax
        test al, al
        jne px_demo_LBB0_16
        cmp dword[rbp - 208], 65280
        jne px_demo_LBB0_16
        cmp dword[rbp - 204], 255
        jne px_demo_LBB0_16
        mov r15, qword[rbp - 72]
        mov rdi, r15
        call LockPixmap
        mov edx, 983040
        mov rdi, r14
        mov rsi, rax
        call read_all
        mov ebx, eax
        mov rdi, r15
        call UnlockPixmap
        test ebx, ebx
        sete byte[rbp - 41]
px_demo_LBB0_16:
        push 6
        pop rdi
        mov rsi, r14
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        jmp px_demo_LBB0_18
px_demo_LBB0_17:
        mov byte[rbp - 41], 1
px_demo_LBB0_18:
        xor r13d, r13d
        push 1
        pop rax
        push 10
        pop rcx
        push -1
        pop r15
        pxor xmm0, xmm0
        movhps xmm0, qword[px_demo_LCPI0_2]
        movaps dqword[rbp - 176], xmm0
        movapd xmm0, dqword[px_demo_LCPI0_18]
        shufpd xmm0, xmm0, 1
        movapd dqword[rbp - 160], xmm0
        mov ebx, eax
        xor esi, esi
px_demo_LBB0_19:
        mov eax, esi
        xor edx, edx
        div ecx
        mov edi, edx
        mov r8d, eax
        mov dword[rbp - 84], esi
        mov eax, esi
        cdq
        idiv ecx
        shl r8d, 6
        mov dword[rbp - 116], r8d
        shl edi, 6
        mov qword[rbp - 144], rdi
        shl edx, 6
        mov dword[rbp - 120], edx
        shl eax, 6
        mov dword[rbp - 124], eax
        mov dword[rbp - 52], 0
px_demo_LBB0_20:
        mov rdi, r15
        call LockPixmap
        test ebx, ebx
        je px_demo_LBB0_23
        mov rdi, r15
        mov esi, -2830136
        call ClearPixmap
        cmp qword[rbp - 80], 0
        je px_demo_LBB0_23
        mov rdi, qword[rbp - 80]
        xor esi, esi
        xor edx, edx
        mov rcx, r15
        xor r8d, r8d
        xor r9d, r9d
        push 64
        pop rax
        push rax
        push rax
        call Blit
        pop rcx
        pop rdx
px_demo_LBB0_23:
        cmp dword[rbp - 48], 1
        jne px_demo_LBB0_28
        cmp dword[rbp - 52], 0
        jne px_demo_LBB0_28
        push 24
        pop r14
px_demo_LBB0_26:
        sub r14d, 1
        jb px_demo_LBB0_28
        mov esi, dword[seed]
        imul eax, esi, 69069
        inc eax
        xor edx, edx
        mov ecx, 255
        div ecx
        mov edi, edx
        imul eax, esi, 475559465
        add eax, 69070
        xor edx, edx
        div ecx
        mov ebx, edx
        imul eax, esi, -1493191723
        add eax, 475628535
        xor edx, edx
        div ecx
        mov r9d, edx
        imul eax, esi, 1790562961
        add eax, -1017563188
        xor edx, edx
        div r12d
        mov r11d, edx
        imul eax, esi, -1190135011
        add eax, 772999773
        xor edx, edx
        mov r8, qword[rbp - 112]
        div r8d
        mov r10d, edx
        imul eax, esi, -55996615
        add eax, -417135238
        xor edx, edx
        div r12d
        mov ecx, edx
        imul eax, esi, 2135332261
        add eax, -473131853
        mov dword[seed], eax
        xor edx, edx
        div r8d
        mov r15d, r11d
        sub r15d, ecx
        mov esi, ecx
        cmovb esi, r11d
        mov r8d, r10d
        sub r8d, edx
        mov eax, edx
        cmovl eax, r10d
        sub ecx, r11d
        cmovb ecx, r15d
        inc ecx
        sub edx, r10d
        cmovge r8d, edx
        shl edi, 16
        shl ebx, 8
        or ebx, edi
        mov r10d, -16777216
        or r9d, r10d
        or r9d, ebx
        inc r8d
        sub rsp, 8
        push -1
        pop rdi
        mov edx, eax
        push r10
        call DrawRect
        pop rcx
        pop rdx
        jmp px_demo_LBB0_26
px_demo_LBB0_28:
        mov qword[rbp - 104], r12
        cmp dword[rbp - 48], 2
        jne px_demo_LBB0_32
        mov rcx, qword[rbp - 104]
        lea eax, [rcx - 40]
        cdq
        push 3
        pop rsi
        idiv esi
        mov r15d, eax
        mov rsi, qword[rbp - 112]
        lea eax, [rsi - 30]
        cdq
        push 2
        pop rdi
        idiv edi
        mov r8d, eax
        imul eax, r15d, -3
        add eax, ecx
        add eax, -20
        cdq
        idiv edi
        mov dword[rbp - 132], eax
        mov dword[rbp - 64], r15d
        add r15d, 10
        mov dword[rbp - 128], r15d
        lea eax, [r8 + r8]
        neg eax
        add eax, esi
        add eax, -10
        cdq
        idiv edi
        mov r14d, eax
        mov r15, r8
        mov r12d, r8d
        add r12d, 10
        xor ebx, ebx
px_demo_LBB0_30:
        cmp rbx, 6
        je px_demo_LBB0_32
        lea rax, [hatches.order]
        movzx edi, byte[rbx + rax]
        push -1
        pop rsi
        mov edx, -16777216
        call CreateHatch
        mov rsi, rbx
        sub rsi, 3
        cmovb esi, ebx
        mov edx, 0
        cmovae edx, r12d
        mov r13, rax
        imul esi, dword[rbp - 128]
        add esi, dword[rbp - 132]
        add edx, r14d
        sub rsp, 8
        push -1
        pop rdi
        mov ecx, dword[rbp - 64]
        mov r8d, r15d
        mov r9, rax
        push -16777216
        call FillRect
        pop rcx
        pop rdx
        mov rdi, r13
        xor r13d, r13d
        call DestroyBrush
        inc rbx
        jmp px_demo_LBB0_30
px_demo_LBB0_32:
        cmp dword[rbp - 48], 3
        push -1
        pop r15
        jne px_demo_LBB0_54
        cmp byte[rbp - 41], 0
        mov r12, qword[rbp - 72]
        je px_demo_LBB0_53
        mov rdi, r12
        call GetPixmapPitch
        cdq
        push 4
        pop rcx
        idiv ecx
        mov r15d, eax
        mov qword[rbp - 72], r12
        mov rdi, r12
        call LockPixmap
        mov ecx, dword[rbp - 116]
        imul ecx, r15d
        lea rax, [rax + 4*rcx]
        mov rcx, qword[rbp - 144]
        lea rcx, [rax + 4*rcx]
        xor eax, eax
        lea r14, [depth]
        mov rdx, r14
        xor esi, esi
        movapd xmm12, dqword[rbp - 176]
        movapd xmm13, dqword[px_demo_LCPI0_17]
        movapd xmm14, dqword[rbp - 160]
        movsd xmm15, qword[px_demo_LCPI0_5]
        movapd xmm3, dqword[px_demo_LCPI0_3]
        movapd xmm4, dqword[px_demo_LCPI0_4]
px_demo_LBB0_35:
        cmp rsi, 64
        je px_demo_LBB0_40
        xor edi, edi
px_demo_LBB0_37:
        cmp rdi, 64
        je px_demo_LBB0_39
        lea r8d, [rax + rdi]
        mov dword[rcx + 4*r8], -16777216
        mov word[rdx + 2*rdi], -32768
        inc rdi
        jmp px_demo_LBB0_37
px_demo_LBB0_39:
        inc rsi
        sub rdx, -128
        add rax, r15
        jmp px_demo_LBB0_35
px_demo_LBB0_40:
        mov eax, dword[rbp - 84]
        movapd xmm0, xmm12
px_demo_LBB0_41:
        movapd xmm1, xmm0
        shufpd xmm1, xmm0, 1
        sub eax, 1
        jb px_demo_LBB0_43
        mulpd xmm0, xmm3
        movapd xmm2, xmm4
        shufpd xmm2, xmm4, 1
        mulpd xmm1, xmm2
        movapd xmm2, xmm0
        addpd xmm2, xmm1
        subpd xmm0, xmm1
        movsd xmm0, xmm2
        jmp px_demo_LBB0_41
px_demo_LBB0_43:
        movapd xmm2, xmm0
        unpckhpd xmm2, xmm0
        xor esi, esi
        movapd xmm3, xmm12
px_demo_LBB0_44:
        cmp esi, 256
        je px_demo_LBB0_52
        movapd xmm4, xmm3
        unpckhpd xmm4, xmm3
        push 80
        pop rdi
        movapd xmm5, xmm12
px_demo_LBB0_46:
        sub edi, 1
        jb px_demo_LBB0_51
        movapd xmm6, xmm5
        unpckhpd xmm6, xmm5
        movapd xmm8, xmm6
        mulsd xmm8, xmm15
        addsd xmm8, qword[px_demo_LCPI0_6]
        movapd xmm9, xmm3
        mulsd xmm9, xmm8
        movapd xmm10, xmm2
        mulsd xmm10, xmm9
        movapd xmm7, xmm5
        mulsd xmm7, xmm15
        movapd xmm11, xmm0
        mulsd xmm11, xmm7
        subsd xmm10, xmm11
        mulsd xmm9, xmm0
        mulsd xmm7, xmm2
        addsd xmm7, xmm9
        movsd xmm11, qword[px_demo_LCPI0_7]
        movapd xmm9, xmm11
        subsd xmm9, xmm7
        divsd xmm11, xmm9
        mulsd xmm8, xmm4
        unpcklpd xmm10, xmm8
        unpcklpd xmm11, xmm11
        mulpd xmm11, xmm10
        addpd xmm11, dqword[px_demo_LCPI0_9]
        cvttpd2dq xmm8, xmm11
        pshufd xmm9, xmm8, 80
        pxor xmm9, dqword[px_demo_LCPI0_10]
        pcmpgtd xmm9, dqword[px_demo_LCPI0_11]
        movmskpd eax, xmm9
        mulsd xmm7, qword[px_demo_LCPI0_8]
        xor eax, 3
        cmp eax, 3
        jne px_demo_LBB0_50
        cvttsd2si r8d, xmm7
        movd r10d, xmm8
        mov r9d, r10d
        shl r9d, 6
        pshufd xmm7, xmm8, 85
        movd r11d, xmm7
        or r9d, r11d
        movsx eax, word[r14 + 2*r9]
        cmp eax, r8d
        jge px_demo_LBB0_50
        movapd xmm7, xmm3
        mulsd xmm7, xmm6
        movapd xmm8, xmm5
        unpcklpd xmm8, xmm5
        mulpd xmm8, xmm1
        mulsd xmm6, qword[px_demo_LCPI0_12]
        mulsd xmm6, xmm4
        unpcklpd xmm7, xmm7
        mulpd xmm7, xmm0
        movapd xmm9, xmm7
        addpd xmm9, xmm8
        subpd xmm7, xmm8
        movsd xmm7, xmm9
        mulpd xmm7, dqword[px_demo_LCPI0_13]
        movapd xmm8, xmm7
        unpckhpd xmm8, xmm7
        subsd xmm6, xmm8
        addsd xmm6, xmm7
        xorpd xmm7, xmm7
        ucomisd xmm7, xmm6
        mulsd xmm6, qword[px_demo_LCPI0_14]
        cvttsd2si rax, xmm6
        cmovae eax, r13d
        imul ebx, eax, 192
        mov r14d, eax
        shl r14d, 16
        add r14d, 3145728
        and ebx, 16776960
        add ebx, 6144
        xor edx, edx
        push 3
        pop r12
        div r12d
        add eax, 12
        or ebx, r14d
        lea r14, [depth]
        or ebx, eax
        or ebx, -16777216
        imul r10d, r15d
        add r10d, r11d
        mov dword[rcx + 4*r10], ebx
        mov word[r14 + 2*r9], r8w
px_demo_LBB0_50:
        movapd xmm6, xmm5
        mulpd xmm6, dqword[px_demo_LCPI0_15]
        movapd xmm7, dqword[px_demo_LCPI0_16]
        shufpd xmm7, xmm7, 1
        shufpd xmm5, xmm5, 1
        mulpd xmm5, xmm7
        movapd xmm7, xmm6
        addpd xmm7, xmm5
        subpd xmm6, xmm5
        movsd xmm6, xmm7
        movapd xmm5, xmm6
        jmp px_demo_LBB0_46
px_demo_LBB0_51:
        movapd xmm4, xmm3
        mulpd xmm4, xmm13
        shufpd xmm3, xmm3, 1
        mulpd xmm3, xmm14
        movapd xmm5, xmm4
        addpd xmm5, xmm3
        subpd xmm4, xmm3
        movsd xmm4, xmm5
        inc esi
        movapd xmm3, xmm4
        jmp px_demo_LBB0_44
px_demo_LBB0_52:
        mov r12, qword[rbp - 72]
        mov rdi, r12
        call UnlockPixmap
        push -1
        pop r15
px_demo_LBB0_53:
        mov rbx, qword[rbp - 96]
        mov rdi, rbx
        xor esi, esi
        xor edx, edx
        mov rcx, qword[rbp - 80]
        xor r8d, r8d
        xor r9d, r9d
        push 64
        pop r14
        push r14
        push r14
        call Blit
        pop rcx
        pop rdx
        sub rsp, 8
        mov rdi, rbx
        xor esi, esi
        xor edx, edx
        mov rcx, r12
        mov r8d, dword[rbp - 120]
        mov r9d, dword[rbp - 124]
        push -16777216
        push r14
        push r14
        call TransparentBlit
        add rsp, 32
        mov rdi, r15
        xor esi, esi
        xor edx, edx
        mov rcx, rbx
        xor r8d, r8d
        xor r9d, r9d
        push r14
        push r14
        call Blit
        pop rcx
        pop rdx
px_demo_LBB0_54:
        cmp dword[rbp - 52], 0
        setne bl
        cmp dword[rbp - 48], 2
        sete r14b
        mov rdi, r15
        call UnlockPixmap
        or r14b, bl
        movzx edx, r14b
        neg rdx
        or rdx, 2
        xor r15d, r15d
        mov esi, 6161
        push 15
        pop rdi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov r12, rax
        mov rax, -9223372036854775792
        test r12, rax
        jne px_demo_LBB0_73
        test r12b, 1
        jne px_demo_LBB0_57
        push 10
        pop rcx
        push 13
        pop rdi
        push 99
        pop rsi
        push 8
        pop r14
        jmp px_demo_LBB0_58
px_demo_LBB0_57:
        xor ebx, ebx
        mov r14d, dword[rbp - 52]
        test r14d, r14d
        sete bl
        call read_scan
        cmp eax, 57
        cmove r14d, ebx
        mov dword[rbp - 52], r14d
        cmp eax, 1
        push 10
        pop rcx
        push 13
        pop rdi
        push 99
        pop rsi
        push 8
        pop r14
        je px_demo_LBB0_73
px_demo_LBB0_58:
        cmp dword[rbp - 48], 3
        je px_demo_LBB0_65
        mov eax, r12d
        and eax, 4096
        push -1
        pop r15
        je px_demo_LBB0_64
        mov r15, rdi
        mov rdx, r14
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        jle px_demo_LBB0_66
        mov rbx, rax
        mov qword[rbp - 64], 0
        mov rdi, r15
        push 99
        pop rsi
        mov rdx, r14
        xor ecx, ecx
        mov r8, rax
        call native_call
        cmp rax, rbx
        push 10
        pop rcx
        push -1
        pop r15
        jne px_demo_LBB0_68
        push 1
        pop r14
        mov edi, r14d
        call START
        test eax, eax
        je px_demo_LBB0_72
        movzx eax, bx
        mov qword[rbp - 104], rax
        shr rbx, 16
        mov eax, r14d
        mov qword[rbp - 64], rax
        mov qword[rbp - 112], rbx
        push 10
        pop rcx
        jmp px_demo_LBB0_68
px_demo_LBB0_64:
        mov qword[rbp - 64], 0
        jmp px_demo_LBB0_68
px_demo_LBB0_65:
        mov qword[rbp - 64], 0
        jmp px_demo_LBB0_67
px_demo_LBB0_66:
        mov qword[rbp - 64], 0
        push 10
        pop rcx
px_demo_LBB0_67:
        push -1
        pop r15
px_demo_LBB0_68:
        test r12, r12
        mov r12, qword[rbp - 104]
        mov rbx, qword[rbp - 64]
        jne px_demo_LBB0_20
        cmp dword[rbp - 48], 3
        jne px_demo_LBB0_20
        cmp dword[rbp - 52], 0
        jne px_demo_LBB0_20
        mov eax, dword[rbp - 84]
        inc eax
        cdq
        push 60
        pop rsi
        idiv esi
        mov esi, edx
        jmp px_demo_LBB0_19
px_demo_LBB0_72:
        mov r15d, r14d
px_demo_LBB0_73:
        mov rdi, qword[rbp - 96]
        test rdi, rdi
        mov rbx, qword[rbp - 72]
        je px_demo_LBB0_75
        call DestroyPixmap
px_demo_LBB0_75:
        mov rdi, qword[rbp - 80]
        test rdi, rdi
        je px_demo_LBB0_77
        call DestroyPixmap
px_demo_LBB0_77:
        test rbx, rbx
        je px_demo_LBB0_79
        mov rdi, rbx
        call DestroyPixmap
px_demo_LBB0_79:
        mov eax, r15d
        add rsp, 264
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
read_all:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov rbx, rdx
        mov r14, rsi
        mov r15, rdi
        push 5
        pop r12
px_demo_LBB1_1:
        test rbx, rbx
        jle px_demo_LBB1_2
        xor r13d, r13d
        mov rdi, r12
        mov rsi, r15
        mov rdx, r14
        mov rcx, rbx
        xor r8d, r8d
        call native_call
        add r14, rax
        sub rbx, rax
        test rax, rax
        jg px_demo_LBB1_1
        jmp px_demo_LBB1_4
px_demo_LBB1_2:
        push 1
        pop rax
        mov r13d, eax
px_demo_LBB1_4:
        mov eax, r13d
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
px_demo_L_str:
        db 68,114,97,119,32,114,101,99,116,32,100,101,109,111,0
px_demo_L_str_1:
        db 72,97,116,99,104,101,115,0
px_demo_L_str_2:
        db 84,114,97,110,115,112,97,114,101,110,116,32,98,108,105,116,0
px_demo_L_str_3:
        db 100,111,110,117,116,46,100,100,115,0
hatches.order:
        db 2,4,0,3,5,1
virtual at 0x100600000
        align 4
seed:
        rb 4
        align 16
depth:
        rb 8192
assert $-0x100600000<=16384
end virtual
