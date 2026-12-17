; Generated native x86-64 assembly.
qsi:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov r14d, esi
        mov rbx, rdi
qs_LBB0_1:
        mov eax, r14d
qs_LBB0_2:
        cmp eax, 2
        jl qs_LBB0_18
        lea ecx, [rax - 1]
        mov edx, ecx
        shr edx, 1
        mov esi, dword[rbx + 4*rdx]
        xor edx, edx
qs_LBB0_4:
        movsxd rdi, edx
        dec rdi
qs_LBB0_5:
        mov r8d, dword[rbx + 4*rdi + 4]
        inc edx
        inc rdi
        cmp r8d, esi
        jl qs_LBB0_5
        movsxd r9, ecx
        inc r9
qs_LBB0_7:
        mov r10d, dword[rbx + 4*r9 - 4]
        dec ecx
        dec r9
        cmp esi, r10d
        jl qs_LBB0_7
        cmp rdi, r9
        jle qs_LBB0_10
        dec edx
        inc ecx
        jmp qs_LBB0_11
qs_LBB0_10:
        mov dword[rbx + 4*rdi], r10d
        mov dword[rbx + 4*r9], r8d
qs_LBB0_11:
        cmp edx, ecx
        jle qs_LBB0_4
        lea r15d, [rcx + 1]
        mov r14d, eax
        sub r14d, edx
        movsxd r12, edx
        cmp r15d, r14d
        jl qs_LBB0_13
        mov eax, r15d
        cmp r14d, 2
        jl qs_LBB0_2
        lea rdi, [rbx + 4*r12]
        mov esi, r14d
        call qsi
        mov eax, r15d
        jmp qs_LBB0_2
qs_LBB0_13:
        test ecx, ecx
        jle qs_LBB0_15
        mov rdi, rbx
        mov esi, r15d
        call qsi
qs_LBB0_15:
        lea rbx, [rbx + 4*r12]
        jmp qs_LBB0_1
qs_LBB0_18:
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
qss:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov r14d, esi
        mov rbx, rdi
qs_LBB1_1:
        mov eax, r14d
qs_LBB1_2:
        cmp eax, 2
        jl qs_LBB1_18
        lea ecx, [rax - 1]
        mov edx, ecx
        and edx, -2
        movzx esi, word[rbx + rdx]
        xor edx, edx
qs_LBB1_4:
        movsxd rdi, edx
        dec rdi
qs_LBB1_5:
        movzx r8d, word[rbx + 2*rdi + 2]
        inc edx
        inc rdi
        cmp r8w, si
        jl qs_LBB1_5
        movsxd r9, ecx
        inc r9
qs_LBB1_7:
        movzx r10d, word[rbx + 2*r9 - 2]
        dec ecx
        dec r9
        cmp si, r10w
        jl qs_LBB1_7
        cmp rdi, r9
        jle qs_LBB1_10
        dec edx
        inc ecx
        jmp qs_LBB1_11
qs_LBB1_10:
        mov word[rbx + 2*rdi], r10w
        mov word[rbx + 2*r9], r8w
qs_LBB1_11:
        cmp edx, ecx
        jle qs_LBB1_4
        lea r15d, [rcx + 1]
        mov r14d, eax
        sub r14d, edx
        movsxd r12, edx
        cmp r15d, r14d
        jl qs_LBB1_13
        mov eax, r15d
        cmp r14d, 2
        jl qs_LBB1_2
        lea rdi, [rbx + 2*r12]
        mov esi, r14d
        call qss
        mov eax, r15d
        jmp qs_LBB1_2
qs_LBB1_13:
        test ecx, ecx
        jle qs_LBB1_15
        mov rdi, rbx
        mov esi, r15d
        call qss
qs_LBB1_15:
        lea rbx, [rbx + 2*r12]
        jmp qs_LBB1_1
qs_LBB1_18:
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
qsc:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov r14d, esi
        mov rbx, rdi
qs_LBB2_1:
        mov eax, r14d
qs_LBB2_2:
        cmp eax, 2
        jl qs_LBB2_18
        lea ecx, [rax - 1]
        mov edx, ecx
        shr edx, 1
        mov sil, byte[rbx + rdx]
        xor edx, edx
qs_LBB2_4:
        movsxd rdi, edx
        dec rdi
qs_LBB2_5:
        mov r8b, byte[rbx + rdi + 1]
        inc edx
        inc rdi
        cmp r8b, sil
        jl qs_LBB2_5
        movsxd r9, ecx
        inc r9
qs_LBB2_7:
        mov r10b, byte[rbx + r9 - 1]
        dec ecx
        dec r9
        cmp sil, r10b
        jl qs_LBB2_7
        cmp rdi, r9
        jle qs_LBB2_10
        dec edx
        inc ecx
        jmp qs_LBB2_11
qs_LBB2_10:
        mov byte[rbx + rdi], r10b
        mov byte[rbx + r9], r8b
qs_LBB2_11:
        cmp edx, ecx
        jle qs_LBB2_4
        lea r15d, [rcx + 1]
        mov r14d, eax
        sub r14d, edx
        movsxd r12, edx
        cmp r15d, r14d
        jl qs_LBB2_13
        mov eax, r15d
        cmp r14d, 2
        jl qs_LBB2_2
        add r12, rbx
        mov rdi, r12
        mov esi, r14d
        call qsc
        mov eax, r15d
        jmp qs_LBB2_2
qs_LBB2_13:
        test ecx, ecx
        jle qs_LBB2_15
        mov rdi, rbx
        mov esi, r15d
        call qsc
qs_LBB2_15:
        add rbx, r12
        jmp qs_LBB2_1
qs_LBB2_18:
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
qsui:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov r14d, esi
        mov rbx, rdi
qs_LBB3_1:
        mov eax, r14d
qs_LBB3_2:
        cmp eax, 2
        jl qs_LBB3_18
        lea ecx, [rax - 1]
        mov edx, ecx
        shr edx, 1
        mov esi, dword[rbx + 4*rdx]
        xor edx, edx
qs_LBB3_4:
        movsxd rdi, edx
        dec rdi
qs_LBB3_5:
        mov r8d, dword[rbx + 4*rdi + 4]
        inc edx
        inc rdi
        cmp r8d, esi
        jb qs_LBB3_5
        movsxd r9, ecx
        inc r9
qs_LBB3_7:
        mov r10d, dword[rbx + 4*r9 - 4]
        dec ecx
        dec r9
        cmp esi, r10d
        jb qs_LBB3_7
        cmp rdi, r9
        jle qs_LBB3_10
        dec edx
        inc ecx
        jmp qs_LBB3_11
qs_LBB3_10:
        mov dword[rbx + 4*rdi], r10d
        mov dword[rbx + 4*r9], r8d
qs_LBB3_11:
        cmp edx, ecx
        jle qs_LBB3_4
        lea r15d, [rcx + 1]
        mov r14d, eax
        sub r14d, edx
        movsxd r12, edx
        cmp r15d, r14d
        jl qs_LBB3_13
        mov eax, r15d
        cmp r14d, 2
        jl qs_LBB3_2
        lea rdi, [rbx + 4*r12]
        mov esi, r14d
        call qsui
        mov eax, r15d
        jmp qs_LBB3_2
qs_LBB3_13:
        test ecx, ecx
        jle qs_LBB3_15
        mov rdi, rbx
        mov esi, r15d
        call qsui
qs_LBB3_15:
        lea rbx, [rbx + 4*r12]
        jmp qs_LBB3_1
qs_LBB3_18:
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
qsus:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov r14d, esi
        mov rbx, rdi
qs_LBB4_1:
        mov eax, r14d
qs_LBB4_2:
        cmp eax, 2
        jl qs_LBB4_18
        lea ecx, [rax - 1]
        mov edx, ecx
        and edx, -2
        movzx esi, word[rbx + rdx]
        xor edx, edx
qs_LBB4_4:
        movsxd rdi, edx
        dec rdi
qs_LBB4_5:
        movzx r8d, word[rbx + 2*rdi + 2]
        inc edx
        inc rdi
        cmp r8w, si
        jb qs_LBB4_5
        movsxd r9, ecx
        inc r9
qs_LBB4_7:
        movzx r10d, word[rbx + 2*r9 - 2]
        dec ecx
        dec r9
        cmp si, r10w
        jb qs_LBB4_7
        cmp rdi, r9
        jle qs_LBB4_10
        dec edx
        inc ecx
        jmp qs_LBB4_11
qs_LBB4_10:
        mov word[rbx + 2*rdi], r10w
        mov word[rbx + 2*r9], r8w
qs_LBB4_11:
        cmp edx, ecx
        jle qs_LBB4_4
        lea r15d, [rcx + 1]
        mov r14d, eax
        sub r14d, edx
        movsxd r12, edx
        cmp r15d, r14d
        jl qs_LBB4_13
        mov eax, r15d
        cmp r14d, 2
        jl qs_LBB4_2
        lea rdi, [rbx + 2*r12]
        mov esi, r14d
        call qsus
        mov eax, r15d
        jmp qs_LBB4_2
qs_LBB4_13:
        test ecx, ecx
        jle qs_LBB4_15
        mov rdi, rbx
        mov esi, r15d
        call qsus
qs_LBB4_15:
        lea rbx, [rbx + 2*r12]
        jmp qs_LBB4_1
qs_LBB4_18:
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
qsuc:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov r14d, esi
        mov rbx, rdi
qs_LBB5_1:
        mov eax, r14d
qs_LBB5_2:
        cmp eax, 2
        jl qs_LBB5_18
        lea ecx, [rax - 1]
        mov edx, ecx
        shr edx, 1
        mov sil, byte[rbx + rdx]
        xor edx, edx
qs_LBB5_4:
        movsxd rdi, edx
        dec rdi
qs_LBB5_5:
        mov r8b, byte[rbx + rdi + 1]
        inc edx
        inc rdi
        cmp r8b, sil
        jb qs_LBB5_5
        movsxd r9, ecx
        inc r9
qs_LBB5_7:
        mov r10b, byte[rbx + r9 - 1]
        dec ecx
        dec r9
        cmp sil, r10b
        jb qs_LBB5_7
        cmp rdi, r9
        jle qs_LBB5_10
        dec edx
        inc ecx
        jmp qs_LBB5_11
qs_LBB5_10:
        mov byte[rbx + rdi], r10b
        mov byte[rbx + r9], r8b
qs_LBB5_11:
        cmp edx, ecx
        jle qs_LBB5_4
        lea r15d, [rcx + 1]
        mov r14d, eax
        sub r14d, edx
        movsxd r12, edx
        cmp r15d, r14d
        jl qs_LBB5_13
        mov eax, r15d
        cmp r14d, 2
        jl qs_LBB5_2
        add r12, rbx
        mov rdi, r12
        mov esi, r14d
        call qsuc
        mov eax, r15d
        jmp qs_LBB5_2
qs_LBB5_13:
        test ecx, ecx
        jle qs_LBB5_15
        mov rdi, rbx
        mov esi, r15d
        call qsuc
qs_LBB5_15:
        add rbx, r12
        jmp qs_LBB5_1
qs_LBB5_18:
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
qsf:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov r14d, esi
        mov rbx, rdi
        xorps xmm5, xmm5
qs_LBB6_1:
        mov eax, r14d
qs_LBB6_2:
        cmp eax, 2
        jl qs_LBB6_20
        lea ecx, [rax - 1]
        mov edx, ecx
        shr edx, 1
        movss xmm0, dword[rbx + 4*rdx]
        xor edx, edx
        movaps xmm1, xmm0
        cmpordss xmm1, xmm5
qs_LBB6_4:
        movsxd rsi, edx
        dec rsi
qs_LBB6_5:
        movss xmm2, dword[rbx + 4*rsi + 4]
        inc edx
        inc rsi
        ucomiss xmm0, xmm2
        ja qs_LBB6_5
        movaps xmm3, xmm2
        cmpunordss xmm3, xmm5
        orps xmm3, xmm1
        movd edi, xmm3
        test dil, 1
        je qs_LBB6_5
        movsxd rdi, ecx
        inc rdi
qs_LBB6_8:
        movss xmm3, dword[rbx + 4*rdi - 4]
        dec ecx
        dec rdi
        ucomiss xmm3, xmm0
        movaps xmm4, xmm3
        cmpunordss xmm4, xmm5
        andps xmm4, xmm1
        movd r8d, xmm4
        ja qs_LBB6_8
        test r8b, 1
        jne qs_LBB6_8
        cmp rsi, rdi
        jle qs_LBB6_12
        dec edx
        inc ecx
        jmp qs_LBB6_13
qs_LBB6_12:
        movss dword[rbx + 4*rsi], xmm3
        movss dword[rbx + 4*rdi], xmm2
qs_LBB6_13:
        cmp edx, ecx
        jle qs_LBB6_4
        lea r15d, [rcx + 1]
        mov r14d, eax
        sub r14d, edx
        movsxd r12, edx
        cmp r15d, r14d
        jl qs_LBB6_15
        mov eax, r15d
        cmp r14d, 2
        jl qs_LBB6_2
        lea rdi, [rbx + 4*r12]
        mov esi, r14d
        call qsf
        xorps xmm5, xmm5
        mov eax, r15d
        jmp qs_LBB6_2
qs_LBB6_15:
        test ecx, ecx
        jle qs_LBB6_17
        mov rdi, rbx
        mov esi, r15d
        call qsf
        xorps xmm5, xmm5
qs_LBB6_17:
        lea rbx, [rbx + 4*r12]
        jmp qs_LBB6_1
qs_LBB6_20:
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
qsd:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov r14d, esi
        mov rbx, rdi
        xorpd xmm5, xmm5
qs_LBB7_1:
        mov eax, r14d
qs_LBB7_2:
        cmp eax, 2
        jl qs_LBB7_20
        lea ecx, [rax - 1]
        mov edx, ecx
        shr edx, 1
        movsd xmm0, qword[rbx + 8*rdx]
        xor edx, edx
        movapd xmm1, xmm0
        cmpordsd xmm1, xmm5
qs_LBB7_4:
        movsxd rsi, edx
        dec rsi
qs_LBB7_5:
        movsd xmm2, qword[rbx + 8*rsi + 8]
        inc edx
        inc rsi
        ucomisd xmm0, xmm2
        ja qs_LBB7_5
        movapd xmm3, xmm2
        cmpunordsd xmm3, xmm5
        orpd xmm3, xmm1
        movd edi, xmm3
        test dil, 1
        je qs_LBB7_5
        movsxd rdi, ecx
        inc rdi
qs_LBB7_8:
        movsd xmm3, qword[rbx + 8*rdi - 8]
        dec ecx
        dec rdi
        ucomisd xmm3, xmm0
        movapd xmm4, xmm3
        cmpunordsd xmm4, xmm5
        andpd xmm4, xmm1
        movd r8d, xmm4
        ja qs_LBB7_8
        test r8b, 1
        jne qs_LBB7_8
        cmp rsi, rdi
        jle qs_LBB7_12
        dec edx
        inc ecx
        jmp qs_LBB7_13
qs_LBB7_12:
        movsd qword[rbx + 8*rsi], xmm3
        movsd qword[rbx + 8*rdi], xmm2
qs_LBB7_13:
        cmp edx, ecx
        jle qs_LBB7_4
        lea r15d, [rcx + 1]
        mov r14d, eax
        sub r14d, edx
        movsxd r12, edx
        cmp r15d, r14d
        jl qs_LBB7_15
        mov eax, r15d
        cmp r14d, 2
        jl qs_LBB7_2
        lea rdi, [rbx + 8*r12]
        mov esi, r14d
        call qsd
        xorpd xmm5, xmm5
        mov eax, r15d
        jmp qs_LBB7_2
qs_LBB7_15:
        test ecx, ecx
        jle qs_LBB7_17
        mov rdi, rbx
        mov esi, r15d
        call qsd
        xorpd xmm5, xmm5
qs_LBB7_17:
        lea rbx, [rbx + 8*r12]
        jmp qs_LBB7_1
qs_LBB7_20:
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
