; Generated native x86-64 assembly.
lib_init:
        push rbp
        mov rbp, rsp
        xor eax, eax
        pop rbp
        ret
NNP_Destroy:
        test rdi, rdi
        je pointslib_LBB1_4
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
        mov rdi, qword[rdi + 8]
        test rdi, rdi
        je pointslib_LBB1_3
        call release
pointslib_LBB1_3:
        xorps xmm0, xmm0
        movups dqword[rbx + 48], xmm0
        movups dqword[rbx + 32], xmm0
        movups dqword[rbx + 16], xmm0
        movups dqword[rbx], xmm0
        add rsp, 8
        pop rbx
        pop rbp
pointslib_LBB1_4:
        ret
        align 8
pointslib_LCPI2_0:
        dq 0x3ef0000000000000
pointslib_LCPI2_1:
        dq 0xbff0000000000000
NNP_Reset:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        mov eax, dword[rdi + 16]
        xor ecx, ecx
        movsd xmm0, qword[pointslib_LCPI2_0]
        movsd xmm1, qword[pointslib_LCPI2_1]
pointslib_LBB2_1:
        cmp rcx, rax
        jae pointslib_LBB2_9
        mov r10, qword[rdi + 8]
        mov r11, rcx
        shl r11, 5
        mov edx, dword[r10 + r11]
        mov esi, dword[r10 + r11 + 4]
        mov r8, qword[r10 + r11 + 8]
        mov r9, qword[r10 + r11 + 16]
        mov r10, qword[r10 + r11 + 24]
        xor r11d, r11d
pointslib_LBB2_3:
        cmp r11, rdx
        je pointslib_LBB2_4
        and qword[r8 + 8*r11], 0
        imul ebx, dword[rdi + 20], 22695477
        inc ebx
        mov dword[rdi + 20], ebx
        movzx r14d, bx
        cvtsi2sd xmm2, r14d
        mulsd xmm2, xmm0
        addsd xmm2, xmm2
        addsd xmm2, xmm1
        movsd qword[r9 + 8*r11], xmm2
        xor r14d, r14d
pointslib_LBB2_6:
        cmp rsi, r14
        je pointslib_LBB2_7
        imul ebx, ebx, 22695477
        inc ebx
        mov dword[rdi + 20], ebx
        movzx r15d, bx
        cvtsi2sd xmm2, r15d
        mulsd xmm2, xmm0
        addsd xmm2, xmm2
        addsd xmm2, xmm1
        mov r15, qword[r10 + 8*r11]
        movsd qword[r15 + 8*r14], xmm2
        inc r14
        jmp pointslib_LBB2_6
pointslib_LBB2_7:
        inc r11
        jmp pointslib_LBB2_3
pointslib_LBB2_4:
        inc rcx
        jmp pointslib_LBB2_1
pointslib_LBB2_9:
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
NNP_Create:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 40
        push -1
        pop r15
        test rdi, rdi
        je pointslib_LBB3_18
        mov r13, rcx
        movq rax, xmm0
        btr rax, 63
        mov rcx, 9218868437227405311
        cmp rax, rcx
        jg pointslib_LBB3_18
        cmp r8d, 2
        jb pointslib_LBB3_18
        test r13, r13
        je pointslib_LBB3_18
        mov rbx, rdi
        cmp qword[rdi + 8], 0
        jne pointslib_LBB3_18
        mov r14d, r8d
        mov rax, r14
        shl rax, 5
        mov rcx, r14
        neg rcx
        xor r12d, r12d
        push 1
        pop r11
pointslib_LBB3_6:
        lea rdi, [rcx + r11]
        cmp rdi, 1
        je pointslib_LBB3_13
        xor edi, edi
        cmp r11, r14
        jae pointslib_LBB3_9
        mov edi, dword[r13 + 4*r11]
pointslib_LBB3_9:
        mov r10d, dword[r13 + 4*r11 - 4]
        lea r9d, [r10 - 89478486]
        cmp r9d, -89478485
        jb pointslib_LBB3_18
        cmp edi, 89478485
        ja pointslib_LBB3_18
        lea edi, [8*rdi + 24]
        imul rdi, r10
        add rax, rdi
        cmp rax, 2147483647
        ja pointslib_LBB3_18
        cmp r10d, r12d
        cmova r12d, r10d
        inc r11
        jmp pointslib_LBB3_6
pointslib_LBB3_13:
        mov ecx, r12d
        imul rdi, rcx, 24
        add rdi, rax
        cmp rdi, 2147483647
        ja pointslib_LBB3_18
        mov qword[rbp - 56], rcx
        mov qword[rbp - 64], rdx
        mov qword[rbp - 72], rsi
        movq qword[rbp - 80], xmm0
        mov dword[rbp - 44], r8d
        call allocate
        test rax, rax
        je pointslib_LBB3_18
        mov rcx, r14
        shl rcx, 5
        add rcx, rax
        xor edx, edx
        mov r10, qword[rbp - 72]
        mov r11, qword[rbp - 64]
pointslib_LBB3_16:
        cmp rdx, r14
        je pointslib_LBB3_17
        mov rdi, rdx
        shl rdi, 5
        mov esi, dword[r13 + 4*rdx]
        mov dword[rax + rdi], esi
        inc rdx
        xor r9d, r9d
        cmp rdx, r14
        jae pointslib_LBB3_21
        mov r9d, dword[r13 + 4*rdx]
pointslib_LBB3_21:
        add rdi, rax
        mov dword[rdi + 4], r9d
        mov qword[rdi + 8], rcx
        lea rcx, [rcx + 8*rsi]
        mov qword[rdi + 16], rcx
        lea r8, [rcx + 8*rsi]
        mov qword[rdi + 24], r8
        lea rcx, [r8 + 8*rsi]
        mov edi, r9d
        shl rdi, 3
        xor r9d, r9d
pointslib_LBB3_22:
        cmp rsi, r9
        je pointslib_LBB3_16
        mov qword[r8 + 8*r9], rcx
        inc r9
        add rcx, rdi
        jmp pointslib_LBB3_22
pointslib_LBB3_17:
        movq xmm0, r11
        movq xmm1, r10
        punpcklqdq xmm1, xmm0
        pxor xmm0, xmm0
        pcmpeqd xmm0, xmm1
        pshufd xmm2, xmm0, 177
        pand xmm2, xmm0
        mov rdx, qword[rbp - 56]
        lea rdx, [rcx + 8*rdx]
        add r12d, r12d
        lea rsi, [rcx + 8*r12]
        movsd xmm0, qword[rbp - 80]
        movsd qword[rbx], xmm0
        mov qword[rbx + 8], rax
        mov eax, dword[rbp - 44]
        mov dword[rbx + 16], eax
        and dword[rbx + 20], 0
        lea rax, [dsigmoid]
        movq xmm0, rax
        lea rax, [sigmoid]
        movq xmm3, rax
        punpcklqdq xmm3, xmm0
        pand xmm3, xmm2
        pandn xmm2, xmm1
        por xmm2, xmm3
        movdqu dqword[rbx + 24], xmm2
        mov qword[rbx + 40], rcx
        mov qword[rbx + 48], rdx
        mov qword[rbx + 56], rsi
        mov rdi, rbx
        call NNP_Reset
        xor r15d, r15d
pointslib_LBB3_18:
        mov eax, r15d
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
        align 8
pointslib_LCPI4_0:
        dq 0x3ff0000000000000
dsigmoid:
        push rbp
        mov rbp, rsp
        movsd xmm1, qword[pointslib_LCPI4_0]
        subsd xmm1, xmm0
        mulsd xmm0, xmm1
        pop rbp
        ret
NNP_FeedForward:
        test rdi, rdi
        je pointslib_LBB5_1
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov rbx, rdi
        mov r14, qword[rdi + 8]
        test r14, r14
        sete al
        test rsi, rsi
        sete cl
        or cl, al
        jne pointslib_LBB5_4
        mov eax, dword[r14]
        xor ecx, ecx
pointslib_LBB5_6:
        cmp rax, rcx
        je pointslib_LBB5_7
        movsd xmm0, qword[rsi + 8*rcx]
        mov rdx, qword[r14 + 8]
        movsd qword[rdx + 8*rcx], xmm0
        inc rcx
        jmp pointslib_LBB5_6
pointslib_LBB5_1:
        xor eax, eax
        ret
pointslib_LBB5_4:
        xor eax, eax
        jmp pointslib_LBB5_16
pointslib_LBB5_7:
        push 1
        pop r15
pointslib_LBB5_8:
        cmp r15d, dword[rbx + 16]
        jae pointslib_LBB5_15
        xor r12d, r12d
pointslib_LBB5_10:
        mov eax, dword[r14 + 4]
        cmp r12, rax
        jae pointslib_LBB5_18
        mov eax, dword[r14]
        xorpd xmm0, xmm0
        xor ecx, ecx
pointslib_LBB5_12:
        cmp rax, rcx
        je pointslib_LBB5_13
        mov rdx, qword[r14 + 8]
        mov rsi, qword[r14 + 24]
        movsd xmm1, qword[rdx + 8*rcx]
        mov rdx, qword[rsi + 8*rcx]
        mulsd xmm1, qword[rdx + 8*r12]
        addsd xmm0, xmm1
        inc rcx
        jmp pointslib_LBB5_12
pointslib_LBB5_13:
        mov rax, qword[r14 + 48]
        addsd xmm0, qword[rax + 8*r12]
        call qword[rbx + 24]
        mov rax, qword[r14 + 40]
        movsd qword[rax + 8*r12], xmm0
        inc r12
        jmp pointslib_LBB5_10
pointslib_LBB5_18:
        inc r15d
        add r14, 32
        jmp pointslib_LBB5_8
pointslib_LBB5_15:
        mov rax, qword[r14 + 8]
pointslib_LBB5_16:
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
NNP_BackPropagation:
        test rdi, rdi
        je pointslib_LBB6_16
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov rbx, rdi
        mov rcx, qword[rdi + 8]
        test rcx, rcx
        sete al
        test rsi, rsi
        sete dl
        or dl, al
        jne pointslib_LBB6_15
        mov edx, dword[rbx + 16]
        shl rdx, 5
        lea rax, [rcx + rdx]
        lea r14, [rcx + rdx]
        add r14, -32
        mov edx, dword[r14]
        xor edi, edi
pointslib_LBB6_3:
        cmp rdx, rdi
        je pointslib_LBB6_6
        movsd xmm0, qword[rsi + 8*rdi]
        mov r8, qword[rax - 24]
        subsd xmm0, qword[r8 + 8*rdi]
        mov r8, qword[rbx + 40]
        movsd qword[r8 + 8*rdi], xmm0
        inc rdi
        jmp pointslib_LBB6_3
pointslib_LBB6_7:
        xor r15d, r15d
pointslib_LBB6_8:
        mov ecx, dword[r14 - 28]
        cmp r15, rcx
        jae pointslib_LBB6_9
        mov rax, qword[r14 + 8]
        movsd xmm0, qword[rax + 8*r15]
        call qword[rbx + 32]
        mov rax, qword[rbx + 40]
        mov rcx, qword[rbx + 56]
        mulsd xmm0, qword[rax + 8*r15]
        mulsd xmm0, qword[rbx]
        movsd qword[rcx + 8*r15], xmm0
        mov rax, qword[r14 + 16]
        addsd xmm0, qword[rax + 8*r15]
        movsd qword[rax + 8*r15], xmm0
        inc r15
        jmp pointslib_LBB6_8
pointslib_LBB6_9:
        lea rax, [r14 - 32]
        mov edx, dword[r14 - 32]
        xor esi, esi
pointslib_LBB6_10:
        cmp rsi, rdx
        je pointslib_LBB6_5
        xorpd xmm0, xmm0
        xor edi, edi
pointslib_LBB6_12:
        cmp rcx, rdi
        je pointslib_LBB6_13
        mov r8, qword[r14 - 24]
        mov r9, qword[r14 - 8]
        mov r9, qword[r9 + 8*rsi]
        movsd xmm1, qword[r9 + 8*rdi]
        mov r10, qword[rbx + 40]
        mov r11, qword[rbx + 56]
        movsd xmm2, qword[r10 + 8*rdi]
        mulsd xmm2, xmm1
        movsd xmm3, qword[r11 + 8*rdi]
        mulsd xmm3, qword[r8 + 8*rsi]
        addsd xmm0, xmm2
        addsd xmm3, xmm1
        movsd qword[r9 + 8*rdi], xmm3
        inc rdi
        jmp pointslib_LBB6_12
pointslib_LBB6_13:
        mov rdi, qword[rbx + 48]
        movsd qword[rdi + 8*rsi], xmm0
        inc rsi
        jmp pointslib_LBB6_10
pointslib_LBB6_5:
        movdqu xmm0, dqword[rbx + 40]
        pshufd xmm0, xmm0, 78
        movdqu dqword[rbx + 40], xmm0
        mov rcx, qword[rbx + 8]
        mov r14, rax
pointslib_LBB6_6:
        cmp r14, rcx
        ja pointslib_LBB6_7
pointslib_LBB6_15:
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
pointslib_LBB6_16:
        ret
NNP_GetMemData:
        push -1
        pop rax
        test rdi, rdi
        je pointslib_LBB7_26
        cmp esi, 1852797802
        jne pointslib_LBB7_26
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 56
        mov r15, rdi
        cmp qword[rdi + 8], 0
        je pointslib_LBB7_25
        test rdx, rdx
        sete dil
        test rcx, rcx
        setne sil
        test dil, sil
        jne pointslib_LBB7_25
        lea r12, [rbp - 72]
        mov qword[rbp - 88], rdx
        mov qword[r12], rdx
        and qword[r12 + 8], 0
        mov qword[rbp - 80], rcx
        mov qword[r12 + 16], rcx
        and qword[r12 + 24], 0
        lea rsi, [pointslib_L_str]
        mov rdi, r12
        call literal
        movsd xmm0, qword[r15]
        mov rdi, r12
        call number
        lea rsi, [pointslib_L_str_1]
        mov rdi, r12
        call literal
        mov esi, dword[r15 + 16]
        mov rdi, r12
        call integer
        lea rsi, [pointslib_L_str_2]
        mov rdi, r12
        call literal
        xor r14d, r14d
        lea r13, [pointslib_L_str_8]
        mov qword[rbp - 96], r15
pointslib_LBB7_5:
        mov eax, dword[r15 + 16]
        cmp r14, rax
        jae pointslib_LBB7_6
        mov rbx, r14
        shl rbx, 5
        add rbx, qword[r15 + 8]
        test r14, r14
        je pointslib_LBB7_14
        mov rax, qword[rbp - 64]
        cmp rax, qword[rbp - 56]
        jae pointslib_LBB7_13
        mov rcx, qword[rbp - 72]
        mov byte[rcx + rax], 44
pointslib_LBB7_13:
        inc rax
        mov qword[rbp - 64], rax
pointslib_LBB7_14:
        mov rdi, r12
        lea rsi, [pointslib_L_str_3]
        call literal
        mov esi, dword[rbx]
        mov rdi, r12
        call integer
        mov rdi, r12
        lea rsi, [pointslib_L_str_4]
        call literal
        mov esi, dword[rbx + 4]
        mov rdi, r12
        call integer
        mov rdi, r12
        lea rsi, [pointslib_L_str_5]
        call literal
        mov rsi, qword[rbx + 8]
        mov edx, dword[rbx]
        mov rdi, r12
        call vector
        mov rdi, r12
        lea rsi, [pointslib_L_str_6]
        call literal
        mov rsi, qword[rbx + 16]
        mov edx, dword[rbx]
        mov rdi, r12
        call vector
        mov rdi, r12
        lea rsi, [pointslib_L_str_7]
        call literal
        cmp dword[rbx + 4], 0
        je pointslib_LBB7_22
        xor r15d, r15d
pointslib_LBB7_16:
        mov eax, dword[rbx]
        cmp r15, rax
        jae pointslib_LBB7_22
        test r15, r15
        je pointslib_LBB7_21
        mov rax, qword[rbp - 64]
        cmp rax, qword[rbp - 56]
        jae pointslib_LBB7_20
        mov rcx, qword[rbp - 72]
        mov byte[rcx + rax], 44
pointslib_LBB7_20:
        inc rax
        mov qword[rbp - 64], rax
pointslib_LBB7_21:
        mov rdi, r12
        mov rsi, r13
        call literal
        mov rax, qword[rbx + 24]
        mov rsi, qword[rax + 8*r15]
        mov edx, dword[rbx + 4]
        mov rdi, r12
        call vector
        inc r15
        jmp pointslib_LBB7_16
pointslib_LBB7_22:
        mov rdi, r12
        lea rsi, [pointslib_L_str_9]
        call literal
        inc r14
        mov r15, qword[rbp - 96]
        jmp pointslib_LBB7_5
pointslib_LBB7_6:
        lea rsi, [pointslib_L_str_10]
        lea rbx, [rbp - 72]
        mov rdi, rbx
        call literal
        cmp dword[rbx + 24], 0
        mov rsi, qword[rbp - 88]
        mov rdi, qword[rbp - 80]
        jne pointslib_LBB7_8
        test rsi, rsi
        sete cl
        mov rax, qword[rbp - 64]
        cmp rdi, rax
        seta dl
        or dl, cl
        je pointslib_LBB7_8
        test rsi, rsi
        je pointslib_LBB7_25
        mov byte[rsi + rax], 0
        jmp pointslib_LBB7_25
pointslib_LBB7_8:
        push -1
        pop rax
        test rdi, rdi
        je pointslib_LBB7_25
        mov byte[rsi], 0
pointslib_LBB7_25:
        add rsp, 56
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
pointslib_LBB7_26:
        ret
literal:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov rbx, rsi
        mov r14, rdi
pointslib_LBB8_1:
        mov al, byte[rbx]
        test al, al
        je pointslib_LBB8_3
        inc rbx
        movsx esi, al
        mov rdi, r14
        call put
        jmp pointslib_LBB8_1
pointslib_LBB8_3:
        pop rbx
        pop r14
        pop rbp
        ret
        align 16
pointslib_LCPI9_0:
        dq 0x8000000000000000
        dq 0x8000000000000000
        align 4
pointslib_LCPI9_1:
        dd 0x41200000
pointslib_LCPI9_3:
        dd 0x3f000000
pointslib_LCPI9_4:
        dd 0x5f000000
        align 8
pointslib_LCPI9_2:
        dq 0x4341c37937e08000
number:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 56
        mov rbx, rdi
        movq rax, xmm0
        btr rax, 63
        mov rcx, 9218868437227405312
        cmp rax, rcx
        jl pointslib_LBB9_2
        mov dword[rbx + 24], 1
pointslib_LBB9_23:
        add rsp, 56
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
pointslib_LBB9_2:
        xorpd xmm1, xmm1
        ucomisd xmm0, xmm1
        jne pointslib_LBB9_3
        jp pointslib_LBB9_3
        push 48
        pop rsi
        mov rdi, rbx
        add rsp, 56
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp put
pointslib_LBB9_3:
        ucomisd xmm1, xmm0
        jbe pointslib_LBB9_5
        push 45
        pop rsi
        mov rdi, rbx
        movaps dqword[rbp - 80], xmm0
        call put
        movapd xmm0, dqword[rbp - 80]
        xorpd xmm0, dqword[pointslib_LCPI9_0]
pointslib_LBB9_5:
        movsd qword[rbp - 96], xmm0
        xor r15d, r15d
        fld qword[rbp - 96]
        fld dword[pointslib_LCPI9_1]
pointslib_LBB9_6:
        fxch st1
        fucomi st1
        jb pointslib_LBB9_7
        fdiv dword[pointslib_LCPI9_1]
        dec r15d
        fxch st1
        jmp pointslib_LBB9_6
pointslib_LBB9_7:
        fstp st1
        fld1
pointslib_LBB9_8:
        fucomi st1
        jbe pointslib_LBB9_10
        fxch st1
        fmul dword[pointslib_LCPI9_1]
        inc r15d
        fxch st1
        jmp pointslib_LBB9_8
pointslib_LBB9_10:
        fstp st0
        fmul qword[pointslib_LCPI9_2]
        fadd dword[pointslib_LCPI9_3]
        fld dword[pointslib_LCPI9_4]
        xor ecx, ecx
        fxch st1
        fucomi st1
        setae cl
        fldz
        fcmovnb st0, st2
        fstp st2
        fsubrp st1, st0
        fnstcw word[rbp - 42]
        movzx eax, word[rbp - 42]
        or eax, 3072
        mov word[rbp - 44], ax
        fldcw word[rbp - 44]
        fistp qword[rbp - 88]
        fldcw word[rbp - 42]
        shl rcx, 63
        xor rcx, qword[rbp - 88]
        mov rsi, 100000000000000000
        cmp rcx, rsi
        mov rax, 10000000000000000
        cmovne rax, rcx
        push 16
        pop rdi
        push 10
        pop r8
pointslib_LBB9_11:
        test edi, edi
        js pointslib_LBB9_12
        xor edx, edx
        div r8
        or dl, 48
        mov r9d, edi
        mov byte[rbp + r9 - 64], dl
        dec edi
        jmp pointslib_LBB9_11
pointslib_LBB9_12:
        xor r12d, r12d
        cmp rcx, rsi
        sete r12b
        mov ecx, r12d
        sub ecx, r15d
        push 16
        pop rax
        mov dword[rbp - 80], ecx
pointslib_LBB9_13:
        mov r13, rax
        sub rax, 1
        jb pointslib_LBB9_16
        cmp byte[rbp + r13 - 64], 48
        je pointslib_LBB9_13
        movsx esi, byte[rbp - 64]
        mov rdi, rbx
        call put
        push 46
        pop rsi
        jmp pointslib_LBB9_17
pointslib_LBB9_16:
        movsx esi, byte[rbp - 64]
pointslib_LBB9_17:
        mov rdi, rbx
        call put
        xor r14d, r14d
pointslib_LBB9_18:
        cmp r13, r14
        je pointslib_LBB9_19
        movsx esi, byte[rbp + r14 - 63]
        mov rdi, rbx
        call put
        inc r14
        jmp pointslib_LBB9_18
pointslib_LBB9_19:
        cmp r12d, r15d
        je pointslib_LBB9_23
        push 101
        pop rsi
        mov rdi, rbx
        call put
        mov esi, dword[rbp - 80]
        test esi, esi
        jns pointslib_LBB9_22
        push 45
        pop rsi
        mov rdi, rbx
        call put
        sub r15d, r12d
        mov esi, r15d
pointslib_LBB9_22:
        mov rdi, rbx
        call integer
        jmp pointslib_LBB9_23
integer:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        sub rsp, 16
        mov rbx, rdi
        xor ecx, ecx
        push 10
        pop rdi
pointslib_LBB10_1:
        mov eax, esi
        xor edx, edx
        div edi
        or dl, 48
        mov r8d, ecx
        inc ecx
        mov byte[rbp + r8 - 26], dl
        cmp esi, 9
        mov esi, eax
        ja pointslib_LBB10_1
        mov eax, ecx
        mov r14, rax
pointslib_LBB10_3:
        sub r14, 1
        jb pointslib_LBB10_5
        movsx esi, byte[rbp + rax - 27]
        mov rdi, rbx
        call put
        mov rax, r14
        jmp pointslib_LBB10_3
pointslib_LBB10_5:
        add rsp, 16
        pop rbx
        pop r14
        pop rbp
        ret
put:
        mov rax, qword[rdi + 8]
        cmp rax, qword[rdi + 16]
        jae pointslib_LBB11_2
        push rbp
        mov rbp, rsp
        mov rcx, qword[rdi]
        mov byte[rcx + rax], sil
        mov rax, qword[rdi + 8]
        pop rbp
pointslib_LBB11_2:
        inc rax
        mov qword[rdi + 8], rax
        ret
vector:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov r15d, edx
        mov r14, rsi
        mov rbx, rdi
        push 91
        pop rsi
        call put
        mov r12d, r15d
        xor r13d, r13d
        lea r15, [pointslib_L_str_12]
pointslib_LBB12_1:
        cmp r12, r13
        je pointslib_LBB12_5
        test r13, r13
        je pointslib_LBB12_4
        mov rdi, rbx
        mov rsi, r15
        call literal
pointslib_LBB12_4:
        movsd xmm0, qword[r14 + 8*r13]
        mov rdi, rbx
        call number
        inc r13
        jmp pointslib_LBB12_1
pointslib_LBB12_5:
        push 93
        pop rsi
        mov rdi, rbx
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp put
NNP_SetMemData:
        lea rax, [pointslib_L_str_11]
        test rdi, rdi
        je pointslib_LBB13_11
        cmp rcx, 2147483647
        ja pointslib_LBB13_11
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        sub rsp, 32
        mov r14, rdx
        test rdx, rdx
        je pointslib_LBB13_10
        cmp esi, 1852797802
        jne pointslib_LBB13_10
        mov rbx, rdi
        cmp qword[rdi + 8], 0
        je pointslib_LBB13_10
        test rcx, rcx
        je pointslib_LBB13_6
        cmp byte[r14 + rcx - 1], 1
        sbb rcx, 0
        jmp pointslib_LBB13_8
pointslib_LBB13_6:
        xor ecx, ecx
pointslib_LBB13_8:
        lea rdi, [rbp - 40]
        mov qword[rdi], r14
        add rcx, r14
        mov qword[rdi + 8], rcx
        and qword[rdi + 16], 0
        mov rsi, rbx
        call read_model
        test rax, rax
        jne pointslib_LBB13_10
        lea rdi, [rbp - 40]
        mov qword[rdi], r14
        mov dword[rdi + 16], 1
        mov rsi, rbx
        call read_model
pointslib_LBB13_10:
        add rsp, 32
        pop rbx
        pop r14
        pop rbp
pointslib_LBB13_11:
        ret
read_model:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov r14, rsi
        mov r15, rdi
        lea rsi, [pointslib_L_str_13]
        call take
        mov r12d, eax
        lea rsi, [pointslib_L_str_14]
        mov rdi, r15
        call take
        lea rbx, [pointslib_L_str_16]
        test eax, eax
        je pointslib_LBB14_52
        lea rsi, [pointslib_L_str_15]
        mov rdi, r15
        call take
        test eax, eax
        je pointslib_LBB14_52
        lea rsi, [rbp - 64]
        mov rdi, r15
        call read_number
        test eax, eax
        je pointslib_LBB14_52
        lea rsi, [pointslib_L_str_17]
        mov rdi, r15
        call take
        lea rbx, [pointslib_L_str_19]
        test eax, eax
        je pointslib_LBB14_52
        mov edx, dword[r14 + 16]
        lea rsi, [pointslib_L_str_18]
        mov rdi, r15
        call dimension
        test eax, eax
        je pointslib_LBB14_52
        lea rsi, [pointslib_L_str_17]
        mov rdi, r15
        call take
        lea rbx, [pointslib_L_str_22]
        test eax, eax
        je pointslib_LBB14_52
        lea rsi, [pointslib_L_str_20]
        mov rdi, r15
        call take
        test eax, eax
        je pointslib_LBB14_52
        lea rsi, [pointslib_L_str_15]
        mov rdi, r15
        call take
        test eax, eax
        je pointslib_LBB14_52
        lea rsi, [pointslib_L_str_21]
        mov rdi, r15
        call take
        test eax, eax
        je pointslib_LBB14_52
        xor r13d, r13d
        lea rbx, [pointslib_L_str_25]
pointslib_LBB14_10:
        mov eax, dword[r14 + 16]
        cmp r13, rax
        jae pointslib_LBB14_42
        mov rax, r13
        shl rax, 5
        add rax, qword[r14 + 8]
        mov qword[rbp - 48], rax
        test r13, r13
        je pointslib_LBB14_13
        mov rdi, r15
        lea rsi, [pointslib_L_str_17]
        call take
        test eax, eax
        je pointslib_LBB14_52
pointslib_LBB14_13:
        mov rdi, r15
        lea rsi, [pointslib_L_str_13]
        call take
        test eax, eax
        je pointslib_LBB14_52
        mov rax, qword[rbp - 48]
        mov edx, dword[rax]
        mov rdi, r15
        lea rsi, [pointslib_L_str_23]
        call dimension
        test eax, eax
        je pointslib_LBB14_52
        mov rdi, r15
        lea rsi, [pointslib_L_str_17]
        call take
        test eax, eax
        je pointslib_LBB14_52
        mov rax, qword[rbp - 48]
        mov edx, dword[rax + 4]
        mov rdi, r15
        lea rsi, [pointslib_L_str_24]
        call dimension
        test eax, eax
        je pointslib_LBB14_52
        mov rdi, r15
        lea rsi, [pointslib_L_str_17]
        call take
        test eax, eax
        je pointslib_LBB14_18
        mov rdi, r15
        lea rsi, [pointslib_L_str_26]
        call take
        test eax, eax
        je pointslib_LBB14_18
        mov rdi, r15
        lea rsi, [pointslib_L_str_15]
        call take
        test eax, eax
        je pointslib_LBB14_18
        mov rax, qword[rbp - 48]
        mov rsi, qword[rax + 8]
        mov edx, dword[rax]
        mov rdi, r15
        call read_vector
        test eax, eax
        je pointslib_LBB14_18
        mov rdi, r15
        lea rsi, [pointslib_L_str_17]
        call take
        test eax, eax
        je pointslib_LBB14_23
        mov rdi, r15
        lea rsi, [pointslib_L_str_28]
        call take
        test eax, eax
        je pointslib_LBB14_23
        mov rdi, r15
        lea rsi, [pointslib_L_str_15]
        call take
        test eax, eax
        je pointslib_LBB14_23
        mov rax, qword[rbp - 48]
        mov rsi, qword[rax + 16]
        mov edx, dword[rax]
        mov rdi, r15
        call read_vector
        test eax, eax
        je pointslib_LBB14_23
        mov rdi, r15
        lea rsi, [pointslib_L_str_17]
        call take
        test eax, eax
        je pointslib_LBB14_28
        mov rdi, r15
        lea rsi, [pointslib_L_str_30]
        call take
        test eax, eax
        je pointslib_LBB14_28
        mov rdi, r15
        lea rsi, [pointslib_L_str_15]
        call take
        test eax, eax
        je pointslib_LBB14_28
        mov rdi, r15
        lea rsi, [pointslib_L_str_21]
        call take
        test eax, eax
        je pointslib_LBB14_28
        mov qword[rbp - 56], r13
        mov rcx, qword[rbp - 48]
        cmp dword[rcx + 4], 0
        je pointslib_LBB14_39
        xor r13d, r13d
pointslib_LBB14_34:
        mov eax, dword[rcx]
        cmp r13, rax
        jae pointslib_LBB14_39
        test r13, r13
        je pointslib_LBB14_38
        mov rdi, r15
        lea rsi, [pointslib_L_str_17]
        call take
        mov rcx, qword[rbp - 48]
        test eax, eax
        je pointslib_LBB14_37
pointslib_LBB14_38:
        mov rax, qword[rcx + 24]
        mov rsi, qword[rax + 8*r13]
        mov edx, dword[rcx + 4]
        mov rdi, r15
        call read_vector
        mov rcx, qword[rbp - 48]
        inc r13
        test eax, eax
        jne pointslib_LBB14_34
        jmp pointslib_LBB14_37
pointslib_LBB14_39:
        mov rdi, r15
        lea rsi, [pointslib_L_str_33]
        call take
        test eax, eax
        je pointslib_LBB14_40
        mov rdi, r15
        lea rsi, [pointslib_L_str_34]
        call take
        mov r13, qword[rbp - 56]
        inc r13
        test eax, eax
        jne pointslib_LBB14_10
pointslib_LBB14_40:
        lea rbx, [pointslib_L_str_35]
        jmp pointslib_LBB14_52
pointslib_LBB14_37:
        lea rbx, [pointslib_L_str_32]
        jmp pointslib_LBB14_52
pointslib_LBB14_18:
        lea rbx, [pointslib_L_str_27]
        jmp pointslib_LBB14_52
pointslib_LBB14_23:
        lea rbx, [pointslib_L_str_29]
        jmp pointslib_LBB14_52
pointslib_LBB14_28:
        lea rbx, [pointslib_L_str_31]
pointslib_LBB14_52:
        mov rax, rbx
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
pointslib_LBB14_42:
        test r12d, r12d
        jne pointslib_LBB14_44
        lea rsi, [pointslib_L_str_17]
        mov rdi, r15
        call take
pointslib_LBB14_44:
        lea rsi, [pointslib_L_str_33]
        mov rdi, r15
        call take
        lea rbx, [pointslib_L_str_36]
        test eax, eax
        je pointslib_LBB14_52
        test r12d, r12d
        je pointslib_LBB14_47
        lea rsi, [pointslib_L_str_34]
        mov rdi, r15
        call take
        test eax, eax
        je pointslib_LBB14_52
pointslib_LBB14_47:
        mov rdi, r15
        call space
        mov rax, qword[r15]
        cmp rax, qword[r15 + 8]
        je pointslib_LBB14_49
        lea rbx, [pointslib_L_str_37]
        jmp pointslib_LBB14_52
pointslib_LBB14_49:
        cmp dword[r15 + 16], 0
        je pointslib_LBB14_51
        movsd xmm0, qword[rbp - 64]
        movsd qword[r14], xmm0
pointslib_LBB14_51:
        xor ebx, ebx
        jmp pointslib_LBB14_52
take:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov r14, rsi
        mov rbx, rdi
        call space
        mov rcx, qword[rbx]
pointslib_LBB15_1:
        mov dl, byte[r14]
        test dl, dl
        je pointslib_LBB15_4
        xor eax, eax
        cmp rcx, qword[rbx + 8]
        je pointslib_LBB15_5
        inc r14
        cmp byte[rcx], dl
        lea rcx, [rcx + 1]
        je pointslib_LBB15_1
        jmp pointslib_LBB15_5
pointslib_LBB15_4:
        mov qword[rbx], rcx
        push 1
        pop rax
pointslib_LBB15_5:
        pop rbx
        pop r14
        pop rbp
        ret
        align 4
pointslib_LCPI16_0:
        dd 0x41200000
read_number:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 56
        mov r14, rsi
        mov r15, rdi
        call space
        lea rsi, [pointslib_L_str_38]
        mov rdi, r15
        call take
        mov r12d, eax
        mov rdi, r15
        call digit
        test eax, eax
        je pointslib_LBB16_1
        mov rbx, qword[r15]
        inc rbx
        fldz
pointslib_LBB16_3:
        fmul dword[pointslib_LCPI16_0]
        mov qword[r15], rbx
        movsx eax, byte[rbx - 1]
        add eax, -48
        mov dword[rbp - 68], eax
        fiadd dword[rbp - 68]
        fstp tbyte[rbp - 60]
        mov rdi, r15
        call digit
        fld tbyte[rbp - 60]
        inc rbx
        test eax, eax
        jne pointslib_LBB16_3
        fstp st0
        lea rsi, [pointslib_L_str_39]
        mov rdi, r15
        call take
        test eax, eax
        je pointslib_LBB16_5
        mov rdi, r15
        call digit
        test eax, eax
        je pointslib_LBB16_1
        mov dword[rbp - 44], r12d
        mov r13, qword[r15]
        inc r13
        xor r12d, r12d
        xor ebx, ebx
pointslib_LBB16_8:
        cmp ebx, -999
        jl pointslib_LBB16_26
        dec ebx
        fld tbyte[rbp - 60]
        fmul dword[pointslib_LCPI16_0]
        mov qword[r15], r13
        movsx eax, byte[r13 - 1]
        add eax, -48
        mov dword[rbp - 64], eax
        fiadd dword[rbp - 64]
        fstp tbyte[rbp - 60]
        mov rdi, r15
        call digit
        inc r13
        test eax, eax
        jne pointslib_LBB16_8
        jmp pointslib_LBB16_10
pointslib_LBB16_5:
        mov dword[rbp - 44], r12d
        xor ebx, ebx
pointslib_LBB16_10:
        lea rsi, [pointslib_L_str_40]
        mov rdi, r15
        call take
        test eax, eax
        jne pointslib_LBB16_12
        lea rsi, [pointslib_L_str_41]
        mov rdi, r15
        call take
        test eax, eax
        je pointslib_LBB16_19
pointslib_LBB16_12:
        lea rsi, [pointslib_L_str_38]
        mov rdi, r15
        call take
        mov r12d, eax
        test eax, eax
        jne pointslib_LBB16_14
        lea rsi, [pointslib_L_str_42]
        mov rdi, r15
        call take
pointslib_LBB16_14:
        mov rdi, r15
        call digit
        test eax, eax
        je pointslib_LBB16_1
        mov dword[rbp - 48], r12d
        mov qword[rbp - 80], r14
        mov r14, qword[r15]
        inc r14
        xor r12d, r12d
        xor r13d, r13d
pointslib_LBB16_16:
        imul eax, r13d, 10
        mov qword[r15], r14
        movsx ecx, byte[r14 - 1]
        lea r13d, [rax + rcx]
        add r13d, -48
        cmp r13d, 1000
        jg pointslib_LBB16_26
        mov rdi, r15
        call digit
        inc r14
        test eax, eax
        jne pointslib_LBB16_16
        mov eax, r13d
        neg eax
        cmp dword[rbp - 48], 0
        cmove eax, r13d
        add ebx, eax
        mov r14, qword[rbp - 80]
pointslib_LBB16_19:
        mov eax, ebx
        mov ecx, dword[rbp - 44]
        fld tbyte[rbp - 60]
pointslib_LBB16_20:
        test eax, eax
        jns pointslib_LBB16_21
        fdiv dword[pointslib_LCPI16_0]
        inc eax
        jmp pointslib_LBB16_20
pointslib_LBB16_21:
        xor eax, eax
        test ebx, ebx
        cmovg eax, ebx
pointslib_LBB16_22:
        test eax, eax
        jle pointslib_LBB16_24
        fmul dword[pointslib_LCPI16_0]
        dec eax
        jmp pointslib_LBB16_22
pointslib_LBB16_24:
        test ecx, ecx
        fld st0
        fchs
        fcmove st0, st1
        fstp st1
        fstp qword[rbp - 88]
        movq xmm0, qword[rbp - 88]
        movq rax, xmm0
        btr rax, 63
        mov rcx, 9218868437227405311
        cmp rax, rcx
        jle pointslib_LBB16_25
pointslib_LBB16_1:
        xor r12d, r12d
pointslib_LBB16_26:
        mov eax, r12d
        add rsp, 56
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
pointslib_LBB16_25:
        movq qword[r14], xmm0
        push 1
        pop r12
        jmp pointslib_LBB16_26
dimension:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov r14d, edx
        mov r15, rdi
        call take
        xor ebx, ebx
        test eax, eax
        je pointslib_LBB17_4
        lea rsi, [pointslib_L_str_15]
        mov rdi, r15
        call take
        test eax, eax
        je pointslib_LBB17_4
        lea rsi, [rbp - 32]
        mov rdi, r15
        call read_number
        test eax, eax
        je pointslib_LBB17_4
        mov eax, r14d
        cvtsi2sd xmm0, rax
        cmpeqsd xmm0, qword[rbp - 32]
        movq rbx, xmm0
        and ebx, 1
pointslib_LBB17_4:
        mov eax, ebx
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
read_vector:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov r15d, edx
        mov r14, rsi
        mov rbx, rdi
        lea rsi, [pointslib_L_str_21]
        call take
        test eax, eax
        je pointslib_LBB18_10
        mov r13d, r15d
        xor r12d, r12d
        lea r15, [rbp - 48]
pointslib_LBB18_2:
        cmp r13, r12
        je pointslib_LBB18_9
        test r12, r12
        je pointslib_LBB18_5
        mov rdi, rbx
        lea rsi, [pointslib_L_str_17]
        call take
        test eax, eax
        je pointslib_LBB18_10
pointslib_LBB18_5:
        mov rdi, rbx
        mov rsi, r15
        call read_number
        test eax, eax
        je pointslib_LBB18_10
        cmp dword[rbx + 16], 0
        je pointslib_LBB18_8
        movsd xmm0, qword[rbp - 48]
        movsd qword[r14 + 8*r12], xmm0
pointslib_LBB18_8:
        inc r12
        jmp pointslib_LBB18_2
pointslib_LBB18_10:
        xor eax, eax
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
pointslib_LBB18_9:
        lea rsi, [pointslib_L_str_33]
        mov rdi, rbx
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp take
space:
        push rbp
        mov rbp, rsp
        mov rax, qword[rdi]
        mov rcx, qword[rdi + 8]
        mov rdx, 4294977024
pointslib_LBB19_1:
        cmp rax, rcx
        jae pointslib_LBB19_5
        movzx esi, byte[rax]
        cmp rsi, 32
        ja pointslib_LBB19_5
        bt rdx, rsi
        jae pointslib_LBB19_5
        inc rax
        mov qword[rdi], rax
        jmp pointslib_LBB19_1
pointslib_LBB19_5:
        pop rbp
        ret
digit:
        mov rcx, qword[rdi]
        xor eax, eax
        cmp rcx, qword[rdi + 8]
        jae pointslib_LBB20_4
        push rbp
        mov rbp, rsp
        mov cl, byte[rcx]
        cmp cl, 48
        jl pointslib_LBB20_3
        xor eax, eax
        cmp cl, 58
        setb al
pointslib_LBB20_3:
        pop rbp
pointslib_LBB20_4:
        ret
pointslib_L_str:
        db 123,34,108,101,97,114,110,105,110,103,82,97,116,101,34,58,32,0
pointslib_L_str_1:
        db 44,10,34,108,97,121,101,114,115,95,108,101,110,103,116,104,34,58,32,0
pointslib_L_str_2:
        db 44,10,34,108,97,121,101,114,115,34,58,32,91,0
pointslib_L_str_3:
        db 10,9,123,34,99,95,115,105,122,101,34,58,32,0
pointslib_L_str_4:
        db 44,10,9,34,110,95,115,105,122,101,34,58,32,0
pointslib_L_str_5:
        db 44,10,9,34,110,101,117,114,111,110,115,34,58,32,0
pointslib_L_str_6:
        db 44,10,9,34,98,105,97,115,101,115,34,58,32,0
pointslib_L_str_7:
        db 44,10,9,34,119,101,105,103,104,116,115,34,58,32,91,0
pointslib_L_str_8:
        db 10,9,9,0
pointslib_L_str_9:
        db 93,125,0
pointslib_L_str_10:
        db 10,93,125,10,0
pointslib_L_str_11:
        db 73,110,118,97,108,105,100,32,109,111,100,101,108,32,105,110,112,117,116,0
pointslib_L_str_12:
        db 44,32,0
pointslib_L_str_13:
        db 123,0
pointslib_L_str_14:
        db 34,108,101,97,114,110,105,110,103,82,97,116,101,34,0
pointslib_L_str_15:
        db 58,0
pointslib_L_str_16:
        db 77,105,115,115,105,110,103,32,108,101,97,114,110,105,110,103,32,114,97,116,101,0
pointslib_L_str_17:
        db 44,0
pointslib_L_str_18:
        db 34,108,97,121,101,114,115,95,108,101,110,103,116,104,34,0
pointslib_L_str_19:
        db 87,114,111,110,103,32,108,97,121,101,114,32,99,111,117,110,116,0
pointslib_L_str_20:
        db 34,108,97,121,101,114,115,34,0
pointslib_L_str_21:
        db 91,0
pointslib_L_str_22:
        db 77,105,115,115,105,110,103,32,108,97,121,101,114,115,0
pointslib_L_str_23:
        db 34,99,95,115,105,122,101,34,0
pointslib_L_str_24:
        db 34,110,95,115,105,122,101,34,0
pointslib_L_str_25:
        db 87,114,111,110,103,32,108,97,121,101,114,32,100,105,109,101,110,115,105,111,110,115,0
pointslib_L_str_26:
        db 34,110,101,117,114,111,110,115,34,0
pointslib_L_str_27:
        db 73,110,118,97,108,105,100,32,110,101,117,114,111,110,115,0
pointslib_L_str_28:
        db 34,98,105,97,115,101,115,34,0
pointslib_L_str_29:
        db 73,110,118,97,108,105,100,32,98,105,97,115,101,115,0
pointslib_L_str_30:
        db 34,119,101,105,103,104,116,115,34,0
pointslib_L_str_31:
        db 77,105,115,115,105,110,103,32,119,101,105,103,104,116,115,0
pointslib_L_str_32:
        db 73,110,118,97,108,105,100,32,119,101,105,103,104,116,115,0
pointslib_L_str_33:
        db 93,0
pointslib_L_str_34:
        db 125,0
pointslib_L_str_35:
        db 84,114,117,110,99,97,116,101,100,32,108,97,121,101,114,0
pointslib_L_str_36:
        db 73,110,99,111,109,112,108,101,116,101,32,109,111,100,101,108,0
pointslib_L_str_37:
        db 84,114,97,105,108,105,110,103,32,100,97,116,97,0
pointslib_L_str_38:
        db 45,0
pointslib_L_str_39:
        db 46,0
pointslib_L_str_40:
        db 101,0
pointslib_L_str_41:
        db 69,0
pointslib_L_str_42:
        db 43,0
