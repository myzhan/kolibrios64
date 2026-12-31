; Generated native x86-64 assembly.
textwidth:
        push rbp
        mov rbp, rsp
        xor eax, eax
        test esi, esi
        cmovle esi, eax
graph_LBB0_1:
        cmp rsi, rax
        je graph_LBB0_5
        cmp byte[rdi + rax], 0
        je graph_LBB0_4
        inc rax
        jmp graph_LBB0_1
graph_LBB0_4:
        mov esi, eax
graph_LBB0_5:
        imul eax, esi, 6
        cvtsi2sd xmm0, eax
        pop rbp
        ret
        align 8
graph_LCPI1_0:
        dq 0x4020000000000000
textheight:
        push rbp
        mov rbp, rsp
        movsd xmm0, qword[graph_LCPI1_0]
        pop rbp
        ret
isalpha:
        push rbp
        mov rbp, rsp
        cmp edi, 32
        ja graph_LBB2_3
        mov eax, edi
        mov rcx, 4294968832
        bt rcx, rax
        jae graph_LBB2_3
        push 1
        pop rax
        jmp graph_LBB2_4
graph_LBB2_3:
        xor eax, eax
        cmp dil, 13
        sete al
graph_LBB2_4:
        pop rbp
        ret
        align 8
graph_LCPI3_0:
        dq 0x42008e8d71c5999a
graph_LCPI3_1:
        dq 0xbff0000000000000
graph_LCPI3_2:
        dq 0x3ff0000000000000
graph_LCPI3_3:
        dq 0x42008e8d71c73333
graph_LCPI3_4:
        dq 0x4024000000000000
convert:
        xor eax, eax
        mov rdx, 4294977024
graph_LBB3_1:
        movzx ecx, byte[rdi + rax]
        cmp rcx, 32
        ja graph_LBB3_4
        bt rdx, rcx
        jae graph_LBB3_4
        inc rax
        jmp graph_LBB3_1
graph_LBB3_4:
        test rsi, rsi
        je graph_LBB3_6
        mov dword[rsi], eax
        mov cl, byte[rdi + rax]
graph_LBB3_6:
        push rbp
        mov rbp, rsp
        test cl, cl
        je graph_LBB3_7
        movzx ecx, cl
        cmp ecx, 45
        jne graph_LBB3_9
        inc eax
        movsd xmm1, qword[graph_LCPI3_1]
        jmp graph_LBB3_11
graph_LBB3_7:
        movsd xmm0, qword[graph_LCPI3_0]
        jmp graph_LBB3_28
graph_LBB3_9:
        movsd xmm1, qword[graph_LCPI3_2]
graph_LBB3_11:
        movsxd rcx, eax
        add rcx, rdi
        xorpd xmm2, xmm2
        movsd xmm3, qword[graph_LCPI3_4]
graph_LBB3_12:
        mov dl, byte[rcx]
        lea r8d, [rdx - 48]
        cmp r8b, 9
        ja graph_LBB3_14
        movsx edx, r8b
        cvtsi2sd xmm0, edx
        mulsd xmm2, xmm3
        addsd xmm2, xmm0
        inc rcx
        inc eax
        jmp graph_LBB3_12
graph_LBB3_14:
        test rsi, rsi
        je graph_LBB3_16
        mov dword[rsi], eax
        mov dl, byte[rcx]
graph_LBB3_16:
        movsd xmm0, qword[graph_LCPI3_3]
        cmp dl, 46
        ja graph_LBB3_28
        movzx ecx, dl
        mov rdx, 4294977025
        bt rdx, rcx
        jae graph_LBB3_18
graph_LBB3_27:
        mulsd xmm1, xmm2
        movapd xmm0, xmm1
graph_LBB3_28:
        pop rbp
        ret
graph_LBB3_18:
        mov rdx, 87960930222080
        bt rdx, rcx
        jae graph_LBB3_28
        lea ecx, [rax + 1]
        test rsi, rsi
        je graph_LBB3_21
        mov dword[rsi], ecx
graph_LBB3_21:
        movsxd rcx, ecx
        cmp byte[rdi + rcx], 0
        je graph_LBB3_27
        inc eax
        movsxd rcx, eax
        add rdi, rcx
        movsd xmm4, qword[graph_LCPI3_2]
        xorpd xmm0, xmm0
graph_LBB3_23:
        mov cl, byte[rdi]
        add cl, -48
        cmp cl, 9
        ja graph_LBB3_25
        mulsd xmm0, xmm3
        movsx ecx, cl
        cvtsi2sd xmm5, ecx
        addsd xmm0, xmm5
        mulsd xmm4, xmm3
        inc eax
        inc rdi
        jmp graph_LBB3_23
graph_LBB3_25:
        divsd xmm0, xmm4
        addsd xmm2, xmm0
        test rsi, rsi
        je graph_LBB3_27
        mov dword[rsi], eax
        jmp graph_LBB3_27
        align 16
graph_LCPI4_0:
        dq 0x7fffffffffffffff
        dq 0x7fffffffffffffff
        align 8
graph_LCPI4_1:
        dq 0x3eb0c6f7a0b5ed8d
isequal:
        push rbp
        mov rbp, rsp
        subsd xmm0, xmm1
        andpd xmm0, dqword[graph_LCPI4_0]
        movsd xmm1, qword[graph_LCPI4_1]
        xor eax, eax
        ucomisd xmm1, xmm0
        seta al
        pop rbp
        ret
        align 16
graph_LCPI5_0:
        dq 0x7fffffffffffffff
        dq 0x7fffffffffffffff
graph_fabs:
        push rbp
        mov rbp, rsp
        andps xmm0, dqword[graph_LCPI5_0]
        pop rbp
        ret
sin_p:
        push rbp
        mov rbp, rsp
        pop rbp
        jmp sin
cos_p:
        push rbp
        mov rbp, rsp
        pop rbp
        jmp cos
exp_p:
        push rbp
        mov rbp, rsp
        pop rbp
        jmp exp
        align 8
graph_LCPI9_0:
        dq 0x4005bf0a8b145769
exp:
        push rbp
        mov rbp, rsp
        movaps xmm1, xmm0
        movsd xmm0, qword[graph_LCPI9_0]
        pop rbp
        jmp positive_power
sqrt_p:
        push rbp
        mov rbp, rsp
        pop rbp
        jmp sqrt
log_p:
        push rbp
        mov rbp, rsp
        pop rbp
        jmp log
        align 8
graph_LCPI12_0:
        dq 0x3fe62e42fefa39ef
log:
        push rbp
        mov rbp, rsp
        call log2
        mulsd xmm0, qword[graph_LCPI12_0]
        pop rbp
        ret
tan_p:
        push rbp
        mov rbp, rsp
        sub rsp, 16
        movsd qword[rbp - 8], xmm0
        call sin
        movsd qword[rbp - 16], xmm0
        movsd xmm0, qword[rbp - 8]
        call cos
        movsd xmm1, qword[rbp - 16]
        divsd xmm1, xmm0
        movapd xmm0, xmm1
        add rsp, 16
        pop rbp
        ret
tan:
        push rbp
        mov rbp, rsp
        sub rsp, 16
        movsd qword[rbp - 8], xmm0
        call sin
        movsd qword[rbp - 16], xmm0
        movsd xmm0, qword[rbp - 8]
        call cos
        movsd xmm1, qword[rbp - 16]
        divsd xmm1, xmm0
        movapd xmm0, xmm1
        add rsp, 16
        pop rbp
        ret
        align 8
graph_LCPI15_0:
        dq 0x3ff0000000000000
ctg:
        push rbp
        mov rbp, rsp
        sub rsp, 16
        movsd qword[rbp - 8], xmm0
        call sin
        movsd qword[rbp - 16], xmm0
        movsd xmm0, qword[rbp - 8]
        call cos
        movsd xmm1, qword[rbp - 16]
        divsd xmm1, xmm0
        movsd xmm0, qword[graph_LCPI15_0]
        divsd xmm0, xmm1
        add rsp, 16
        pop rbp
        ret
asin_p:
        push rbp
        mov rbp, rsp
        pop rbp
        jmp asin
        align 8
graph_LCPI17_0:
        dq 0x3ff0000000000000
asin:
        push rbp
        mov rbp, rsp
        sub rsp, 16
        movapd xmm2, xmm0
        movsd qword[rbp - 8], xmm0
        movsd xmm0, qword[graph_LCPI17_0]
        movapd xmm1, xmm2
        addsd xmm1, xmm0
        subsd xmm0, xmm2
        mulsd xmm0, xmm1
        call sqrt
        movapd xmm1, xmm0
        movsd xmm0, qword[rbp - 8]
        add rsp, 16
        pop rbp
        jmp atan2
acos_p:
        push rbp
        mov rbp, rsp
        pop rbp
        jmp acos
        align 8
graph_LCPI19_0:
        dq 0x3ff0000000000000
acos:
        push rbp
        mov rbp, rsp
        sub rsp, 16
        movapd xmm2, xmm0
        movsd qword[rbp - 8], xmm0
        movsd xmm0, qword[graph_LCPI19_0]
        movapd xmm1, xmm2
        addsd xmm1, xmm0
        subsd xmm0, xmm2
        mulsd xmm0, xmm1
        call sqrt
        movsd xmm1, qword[rbp - 8]
        add rsp, 16
        pop rbp
        jmp atan2
atan_p:
        push rbp
        mov rbp, rsp
        pop rbp
        jmp atan
        align 8
graph_LCPI21_0:
        dq 0x3ff0000000000000
atan:
        push rbp
        mov rbp, rsp
        movsd xmm1, qword[graph_LCPI21_0]
        pop rbp
        jmp atan2
        align 16
graph_LCPI22_0:
        dq 0x7fffffffffffffff
        dq 0x7fffffffffffffff
fabs_p:
        push rbp
        mov rbp, rsp
        andps xmm0, dqword[graph_LCPI22_0]
        pop rbp
        ret
        align 8
graph_LCPI23_0:
        dq 0x3ff0000000000000
        dq 0xbff0000000000000
sgn:
        push rbp
        mov rbp, rsp
        xorpd xmm1, xmm1
        xor eax, eax
        ucomisd xmm1, xmm0
        seta al
        lea rcx, [graph_LCPI23_0]
        movsd xmm0, qword[rcx + 8*rax]
        pop rbp
        ret
        align 8
graph_LCPI24_0:
        dq 0x3ff0000000000000
arcctg:
        push rbp
        mov rbp, rsp
        movsd xmm1, qword[graph_LCPI24_0]
        divsd xmm1, xmm0
        movapd xmm0, xmm1
        pop rbp
        jmp atan
        align 8
graph_LCPI25_0:
        dq 0x3ff0000000000000
sec:
        push rbp
        mov rbp, rsp
        call sin
        movsd xmm1, qword[graph_LCPI25_0]
        divsd xmm1, xmm0
        movapd xmm0, xmm1
        pop rbp
        ret
        align 8
graph_LCPI26_0:
        dq 0x3ff0000000000000
cosec:
        push rbp
        mov rbp, rsp
        call cos
        movsd xmm1, qword[graph_LCPI26_0]
        divsd xmm1, xmm0
        movapd xmm0, xmm1
        pop rbp
        ret
log2_p:
        push rbp
        mov rbp, rsp
        pop rbp
        jmp log2
log10_p:
        push rbp
        mov rbp, rsp
        pop rbp
        jmp log10
        align 8
graph_LCPI29_0:
        dq 0x3fd34413509f79ff
log10:
        push rbp
        mov rbp, rsp
        call log2
        mulsd xmm0, qword[graph_LCPI29_0]
        pop rbp
        ret
        align 8
graph_LCPI30_0:
        dq 0x4008000000000000
log3:
        push rbp
        mov rbp, rsp
        sub rsp, 16
        call log
        movsd qword[rbp - 8], xmm0
        movsd xmm0, qword[graph_LCPI30_0]
        call log
        movsd xmm1, qword[rbp - 8]
        divsd xmm1, xmm0
        movapd xmm0, xmm1
        add rsp, 16
        pop rbp
        ret
isdelim:
        push rbp
        mov rbp, rsp
        mov rax, qword[delim]
        xor edx, edx
graph_LBB31_1:
        mov rcx, rdx
        cmp rdx, 14
        je graph_LBB31_3
        lea rdx, [rcx + 1]
        cmp byte[rax + rcx], dil
        jne graph_LBB31_1
graph_LBB31_3:
        xor eax, eax
        cmp rcx, 14
        setb al
        pop rbp
        ret
isdigit:
        push rbp
        mov rbp, rsp
        add dil, -48
        xor eax, eax
        cmp dil, 10
        setb al
        pop rbp
        ret
isalpha2:
        push rbp
        mov rbp, rsp
        and dil, -33
        add dil, -65
        xor eax, eax
        cmp dil, 26
        setb al
        pop rbp
        ret
iswhite:
        push rbp
        mov rbp, rsp
        cmp dil, 32
        sete al
        cmp dil, 9
        sete cl
        or cl, al
        movzx eax, cl
        pop rbp
        ret
serror:
        push rbp
        mov rbp, rsp
        pop rbp
        ret
set_exp:
        push rbp
        mov rbp, rsp
        mov qword[prog], rdi
        movsd qword[x_value], xmm0
        pop rbp
        ret
get_token:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        and dword[token_type], 0
        mov rbx, qword[prog]
        mov r14b, byte[rbx]
        test r14b, r14b
        je graph_LBB37_6
graph_LBB37_1:
        inc rbx
        cmp r14b, 32
        je graph_LBB37_3
        movzx eax, r14b
        cmp eax, 9
        jne graph_LBB37_4
graph_LBB37_3:
        mov qword[prog], rbx
        mov r14b, byte[rbx]
        jmp graph_LBB37_1
graph_LBB37_4:
        movsx edi, r14b
        call isdelim
        test eax, eax
        je graph_LBB37_11
        mov byte[token], r14b
        mov qword[prog], rbx
        mov byte[token+1], 0
        jmp graph_LBB37_7
graph_LBB37_6:
        mov byte[token], 0
graph_LBB37_7:
        push 1
graph_LBB37_8:
        pop rax
        mov dword[token_type], eax
graph_LBB37_10:
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
graph_LBB37_11:
        lea eax, [r14 - 58]
        cmp al, -10
        jae graph_LBB37_15
        mov eax, r14d
        and al, -33
        add al, -91
        lea r15, [token]
        cmp al, -26
        jb graph_LBB37_20
graph_LBB37_13:
        movsx edi, r14b
        call isdelim
        test eax, eax
        jne graph_LBB37_19
        mov qword[prog], rbx
        mov al, byte[rbx - 1]
        mov byte[r15], al
        inc r15
        mov r14b, byte[rbx]
        inc rbx
        jmp graph_LBB37_13
graph_LBB37_15:
        xor r15d, r15d
        lea r12, [token]
graph_LBB37_16:
        movsx edi, r14b
        call isdelim
        test eax, eax
        jne graph_LBB37_18
        lea rax, [rbx + r15]
        mov qword[prog], rax
        mov al, byte[rbx + r15 - 1]
        mov byte[r15 + r12], al
        mov r14b, byte[rbx + r15]
        inc r15
        jmp graph_LBB37_16
graph_LBB37_18:
        mov byte[r15 + r12], 0
        push 3
        jmp graph_LBB37_8
graph_LBB37_19:
        mov dword[token_type], 2
graph_LBB37_20:
        mov byte[r15], 0
        mov eax, dword[token_type]
        cmp eax, 2
        jne graph_LBB37_10
        lea rdi, [token]
        call look_up
        test eax, eax
        je graph_LBB37_23
        push 4
        jmp graph_LBB37_8
graph_LBB37_23:
        push 2
        pop rax
        jmp graph_LBB37_10
look_up:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov r14, rdi
        lea r15, [functions]
        xor ebx, ebx
        xor r12d, r12d
graph_LBB38_1:
        cmp r12, 26
        je graph_LBB38_5
        mov rdi, r14
        mov rsi, r15
        call strcmp
        test eax, eax
        je graph_LBB38_4
        inc r12
        add r15, 24
        jmp graph_LBB38_1
graph_LBB38_4:
        mov ebx, r12d
graph_LBB38_5:
        mov eax, ebx
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
sign:
        push rbp
        mov rbp, rsp
        xorpd xmm1, xmm1
        xor ecx, ecx
        ucomisd xmm1, xmm0
        seta cl
        neg ecx
        ucomisd xmm0, xmm1
        push 1
        pop rax
        cmovbe eax, ecx
        pop rbp
        ret
putback:
        push rbp
        mov rbp, rsp
        mov rax, qword[prog]
        dec rax
        lea rcx, [token]
graph_LBB40_1:
        cmp byte[rcx], 0
        je graph_LBB40_3
        mov qword[prog], rax
        inc rcx
        dec rax
        jmp graph_LBB40_1
graph_LBB40_3:
        pop rbp
        ret
get_exp:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
        and dword[code], 0
        call get_token
        cmp byte[token], 0
        je graph_LBB41_2
        mov rdi, rbx
        call level2
        call putback
graph_LBB41_2:
        xor eax, eax
        add rsp, 8
        pop rbx
        pop rbp
        ret
level2:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov rbx, rdi
        call level3
        lea r14, [rbp - 32]
graph_LBB42_1:
        movzx r15d, byte[token]
        cmp r15d, 45
        je graph_LBB42_3
        cmp r15d, 43
        jne graph_LBB42_4
graph_LBB42_3:
        call get_token
        mov rdi, r14
        call level3
        movsx edi, r15b
        mov rsi, rbx
        mov rdx, r14
        call arith
        jmp graph_LBB42_1
graph_LBB42_4:
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
level3:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        sub rsp, 16
        mov rbx, rdi
        call level4
        mov r15, 145272973819904
        lea r14, [rbp - 40]
graph_LBB43_1:
        movzx r12d, byte[token]
        cmp r12, 47
        ja graph_LBB43_4
        bt r15, r12
        jae graph_LBB43_4
        call get_token
        mov rdi, r14
        call level4
        movsx edi, r12b
        mov rsi, rbx
        mov rdx, r14
        call arith
        jmp graph_LBB43_1
graph_LBB43_4:
        add rsp, 16
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
arith:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov r14, rdx
        mov rbx, rsi
        cmp edi, 37
        je graph_LBB44_11
        cmp edi, 42
        je graph_LBB44_8
        cmp edi, 43
        je graph_LBB44_7
        cmp edi, 94
        je graph_LBB44_15
        cmp edi, 47
        je graph_LBB44_9
        cmp edi, 45
        jne graph_LBB44_17
        movsd xmm0, qword[rbx]
        subsd xmm0, qword[r14]
        jmp graph_LBB44_16
graph_LBB44_7:
        movsd xmm0, qword[rbx]
        jmp graph_LBB44_14
graph_LBB44_9:
        movsd xmm1, qword[r14]
        xorpd xmm0, xmm0
        ucomisd xmm1, xmm0
        jne graph_LBB44_10
        jnp graph_LBB44_17
graph_LBB44_10:
        movsd xmm0, qword[rbx]
        divsd xmm0, xmm1
        jmp graph_LBB44_16
graph_LBB44_15:
        movsd xmm0, qword[rbx]
        movsd xmm1, qword[r14]
        call pow
        jmp graph_LBB44_16
graph_LBB44_8:
        movsd xmm0, qword[rbx]
        mulsd xmm0, qword[r14]
        jmp graph_LBB44_16
graph_LBB44_11:
        movsd xmm1, qword[r14]
        xorpd xmm2, xmm2
        ucomisd xmm1, xmm2
        movsd xmm0, qword[rbx]
        jne graph_LBB44_12
        jnp graph_LBB44_13
graph_LBB44_12:
        call fmod
        xorpd xmm2, xmm2
        movsd qword[rbx], xmm0
graph_LBB44_13:
        ucomisd xmm2, xmm0
        jbe graph_LBB44_17
graph_LBB44_14:
        addsd xmm0, qword[r14]
graph_LBB44_16:
        movsd qword[rbx], xmm0
graph_LBB44_17:
        pop rbx
        pop r14
        pop rbp
        ret
level4:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        sub rsp, 16
        mov rbx, rdi
        call level5
        cmp byte[token], 94
        jne graph_LBB45_2
        call get_token
        lea r14, [rbp - 24]
        mov rdi, r14
        call level5
        movsd xmm0, qword[rbx]
        movsd xmm1, qword[r14]
        call pow
        movsd qword[rbx], xmm0
graph_LBB45_2:
        add rsp, 16
        pop rbx
        pop r14
        pop rbp
        ret
        align 16
graph_LCPI46_0:
        dq 0x8000000000000000
        dq 0x8000000000000000
level5:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov rbx, rdi
        cmp dword[token_type], 1
        sete al
        mov r14b, byte[token]
        cmp r14b, 43
        sete cl
        test al, cl
        jne graph_LBB46_2
        cmp r14b, 45
        je graph_LBB46_2
        mov rdi, rbx
        pop rbx
        pop r14
        pop rbp
        jmp level6
graph_LBB46_2:
        call get_token
        mov rdi, rbx
        call level6
        cmp r14b, 45
        jne graph_LBB46_4
        movsd xmm0, qword[rbx]
        xorps xmm0, dqword[graph_LCPI46_0]
        movlps qword[rbx], xmm0
graph_LBB46_4:
        pop rbx
        pop r14
        pop rbp
        ret
level6:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
        cmp byte[token], 40
        jne graph_LBB47_3
        cmp dword[token_type], 1
        jne graph_LBB47_3
        call get_token
        mov rdi, rbx
        call level2
        add rsp, 8
        pop rbx
        pop rbp
        jmp get_token
graph_LBB47_3:
        mov rdi, rbx
        add rsp, 8
        pop rbx
        pop rbp
        jmp primitive
        align 16
graph_LCPI48_0:
        dq 0x8000000000000000
        dq 0x8000000000000000
unary:
        cmp dil, 45
        jne graph_LBB48_2
        push rbp
        mov rbp, rsp
        movsd xmm0, qword[rsi]
        xorps xmm0, dqword[graph_LCPI48_0]
        movlps qword[rsi], xmm0
        pop rbp
graph_LBB48_2:
        ret
primitive:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
        mov eax, dword[token_type]
        cmp eax, 4
        je graph_LBB49_6
        cmp eax, 3
        je graph_LBB49_5
        cmp eax, 2
        jne graph_LBB49_7
        lea rdi, [token]
        call find_var
        jmp graph_LBB49_4
graph_LBB49_5:
        lea rdi, [token]
        xor esi, esi
        call convert
graph_LBB49_4:
        movsd qword[rbx], xmm0
        add rsp, 8
        pop rbx
        pop rbp
        jmp get_token
graph_LBB49_6:
        mov rdi, rbx
        add rsp, 8
        pop rbx
        pop rbp
        jmp calc_function
graph_LBB49_7:
        add rsp, 8
        pop rbx
        pop rbp
        ret
calc_function:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov rbx, rdi
        lea rdi, [token]
        call look_up
        mov r14d, eax
        call get_token
        call get_token
        mov rdi, rbx
        call level2
        call get_token
        movsxd rax, r14d
        imul r14, rax, 24
        lea r15, [functions]
        movsd xmm0, qword[rbx]
        call qword[r14 + r15 + 16]
        movsd xmm0, qword[rbx]
        call qword[r14 + r15 + 16]
        movsd qword[rbx], xmm0
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
find_var:
        push rbp
        mov rbp, rsp
        xorps xmm0, xmm0
        cmp byte[rdi + 1], 0
        jne graph_LBB51_3
        movzx eax, byte[rdi]
        or eax, 32
        cmp eax, 120
        jne graph_LBB51_3
        movsd xmm0, qword[x_value]
graph_LBB51_3:
        pop rbp
        ret
        align 8
graph_LCPI52_0:
        dq 0x3ff0000000000000
graph_LCPI52_1:
        dq 0x7ff0000000000000
graph_LCPI52_2:
        dq 0x7ff8000000000000
graph_LCPI52_4:
        dq 0x4000000000000000
graph_LCPI52_6:
        dq 0x0000000000000000
        align 16
graph_LCPI52_3:
        dq 0x7fffffffffffffff
        dq 0x7fffffffffffffff
graph_LCPI52_5:
        dq 0x8000000000000000
        dq 0x8000000000000000
pow:
        push rbp
        mov rbp, rsp
        sub rsp, 32
        movapd xmm3, xmm0
        movsd xmm0, qword[graph_LCPI52_0]
        ucomisd xmm3, xmm0
        jne graph_LBB52_1
        jnp graph_LBB52_11
graph_LBB52_1:
        xorpd xmm2, xmm2
        ucomisd xmm1, xmm2
        jne graph_LBB52_2
        jnp graph_LBB52_11
graph_LBB52_2:
        xorpd xmm0, xmm0
        ucomisd xmm3, xmm2
        jne graph_LBB52_4
        jnp graph_LBB52_3
graph_LBB52_4:
        ucomisd xmm0, xmm3
        movapd dqword[rbp - 32], xmm1
        movapd dqword[rbp - 16], xmm3
        jbe graph_LBB52_7
        movapd xmm0, xmm1
        call floor
        movapd xmm3, dqword[rbp - 16]
        movapd xmm1, dqword[rbp - 32]
        ucomisd xmm0, xmm1
        jne graph_LBB52_6
        jnp graph_LBB52_7
graph_LBB52_6:
        movsd xmm0, qword[graph_LCPI52_2]
        jmp graph_LBB52_11
graph_LBB52_7:
        movapd xmm0, dqword[graph_LCPI52_3]
        andpd xmm0, xmm3
        call positive_power
        xorpd xmm1, xmm1
        ucomisd xmm1, qword[rbp - 16]
        jbe graph_LBB52_11
        movapd dqword[rbp - 16], xmm0
        movapd xmm0, dqword[rbp - 32]
        andpd xmm0, dqword[graph_LCPI52_3]
        movsd xmm1, qword[graph_LCPI52_4]
        call fmod
        ucomisd xmm0, qword[graph_LCPI52_0]
        jne graph_LBB52_9
        jp graph_LBB52_9
        movapd xmm0, dqword[rbp - 16]
        xorpd xmm0, dqword[graph_LCPI52_5]
        jmp graph_LBB52_11
graph_LBB52_3:
        cmpltsd xmm1, xmm0
        movsd xmm0, qword[graph_LCPI52_1]
        andpd xmm0, xmm1
graph_LBB52_11:
        add rsp, 32
        pop rbp
        ret
graph_LBB52_9:
        movapd xmm0, dqword[rbp - 16]
        jmp graph_LBB52_11
strcmp:
        push rbp
        mov rbp, rsp
        xor ecx, ecx
graph_LBB53_1:
        movzx eax, byte[rdi + rcx]
        mov dl, byte[rsi + rcx]
        test eax, eax
        je graph_LBB53_4
        cmp al, dl
        jne graph_LBB53_4
        inc rcx
        jmp graph_LBB53_1
graph_LBB53_4:
        movzx ecx, dl
        sub eax, ecx
        pop rbp
        ret
coord:
        push rbp
        mov rbp, rsp
        pop rbp
        ret
mat2Graf:
        push rbp
        mov rbp, rsp
        unpcklpd xmm4, xmm5
        unpcklpd xmm2, xmm3
        subpd xmm4, xmm2
        movapd xmm3, dqword[rbp + 16]
        movapd xmm5, xmm3
        minsd xmm5, xmm0
        movapd xmm0, xmm6
        maxsd xmm0, xmm5
        movapd xmm5, xmm3
        shufpd xmm0, xmm3, 2
        unpckhpd xmm3, xmm3
        minsd xmm3, xmm1
        movapd xmm1, xmm6
        unpcklpd xmm1, xmm7
        maxsd xmm7, xmm3
        subpd xmm5, xmm1
        divpd xmm4, xmm5
        unpcklpd xmm6, xmm7
        subpd xmm0, xmm6
        mulpd xmm0, xmm4
        addpd xmm0, xmm2
        movapd xmm1, xmm0
        unpckhpd xmm1, xmm0
        pop rbp
        ret
DrawLine:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        sub rsp, 32
        mov ebx, edi
        movsd qword[rbp - 56], xmm3
        movsd qword[rbp - 48], xmm2
        movsd qword[rbp - 40], xmm1
        call roundi
        mov r14d, eax
        movsd xmm0, qword[rbp - 40]
        call roundi
        mov r15d, eax
        movsd xmm0, qword[rbp - 48]
        call roundi
        mov r12d, eax
        movsd xmm0, qword[rbp - 56]
        call roundi
        cmp r14d, 591
        ja graph_LBB56_11
        cmp r15d, 441
        ja graph_LBB56_11
        cmp r12d, 591
        ja graph_LBB56_11
        cmp eax, 441
        ja graph_LBB56_11
        mov edx, r15d
        sub edx, eax
        neg edx
        mov ecx, r15d
        sub ecx, eax
        cmovae ecx, edx
        mov esi, r14d
        sub esi, r12d
        neg esi
        mov edx, r14d
        sub edx, r12d
        cmovb edx, esi
        lea r8d, [rcx + rdx]
        lea rsi, [frame]
        xor edi, edi
graph_LBB56_5:
        cmp ebx, 16711680
        jne graph_LBB56_7
        cmp r14d, 571
        jg graph_LBB56_8
graph_LBB56_7:
        movsxd r9, r15d
        movsxd r10, r14d
        imul r9, r9, 2368
        add r9, rsi
        mov dword[r9 + 4*r10], ebx
graph_LBB56_8:
        cmp r14d, r12d
        jne graph_LBB56_10
        cmp r15d, eax
        je graph_LBB56_11
graph_LBB56_10:
        lea r9d, [r8 + r8]
        xor r10d, r10d
        cmp r14d, r12d
        setl r10b
        cmp r9d, ecx
        lea r10d, [r10 + r10 - 1]
        mov r11d, ecx
        cmovl r11d, edi
        cmovl r10d, edi
        add r11d, r8d
        add r14d, r10d
        xor r8d, r8d
        cmp r15d, eax
        setl r8b
        cmp r9d, edx
        lea r9d, [r8 + r8 - 1]
        cmovg r9d, edi
        mov r8d, edx
        cmovg r8d, edi
        add r15d, r9d
        add r8d, r11d
        jmp graph_LBB56_5
graph_LBB56_11:
        add rsp, 32
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
        align 8
graph_LCPI57_0:
        dq 0x3fe0000000000000
        align 16
graph_LCPI57_1:
        dq 0x8000000000000000
        dq 0x8000000000000000
roundi:
        push rbp
        mov rbp, rsp
        xorpd xmm1, xmm1
        ucomisd xmm1, xmm0
        jbe graph_LBB57_2
        movsd xmm1, qword[graph_LCPI57_0]
        subsd xmm1, xmm0
        movapd xmm0, xmm1
        call floor
        xorpd xmm0, dqword[graph_LCPI57_1]
        jmp graph_LBB57_3
graph_LBB57_2:
        addsd xmm0, qword[graph_LCPI57_0]
        call floor
graph_LBB57_3:
        cvttsd2si eax, xmm0
        pop rbp
        ret
DrawText:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        sub rsp, 16
        mov ebx, edx
        mov r14d, esi
        movsd qword[rbp - 40], xmm1
        mov r15, rdi
        call roundi
        mov r12d, eax
        movsd xmm0, qword[rbp - 40]
        call roundi
        mov rdi, r15
        mov esi, r12d
        mov edx, eax
        mov ecx, r14d
        mov r8d, ebx
        add rsp, 16
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        jmp _ksys_draw_text
_ksys_draw_text:
        cmp qword[lasterror_text], rdi
        jne text
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        lea rbx, [diagnostic]
        cmp byte[diagnostic], 0
        cmove rbx, rdi
        push 16
        pop rcx
        xor edi, edi
        mov esi, 196
        mov edx, 592
        mov r8d, 16777215
        call _ksys_draw_bar
        push 70
        pop rsi
        mov rdi, rbx
        mov edx, 196
        xor ecx, ecx
        mov r8d, -1879048192
        add rsp, 8
        pop rbx
        pop rbp
        jmp text
        align 8
graph_LCPI60_0:
        dq 0x4000000000000000
graph_LCPI60_1:
        dq 0x4024000000000000
delta_getoptsize:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov eax, edi
        push 3
        pop rcx
        cdq
        idiv ecx
        mov ebx, eax
        cvtsi2sd xmm1, edx
        movsd xmm0, qword[graph_LCPI60_0]
        call pow
        movsd qword[rbp - 16], xmm0
        cvtsi2sd xmm1, ebx
        movsd xmm0, qword[graph_LCPI60_1]
        call pow
        mulsd xmm0, qword[rbp - 16]
        add rsp, 8
        pop rbx
        pop rbp
        ret
        align 8
graph_LCPI61_0:
        dq 0x4008000000000000
graph_LCPI61_1:
        dq 0x4000000000000000
graph_LCPI61_2:
        dq 0x4024000000000000
graph_LCPI61_4:
        dq 0x3eb0c6f7a0b5ed8d
        align 16
graph_LCPI61_3:
        dq 0x7fffffffffffffff
        dq 0x7fffffffffffffff
delta_getn:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        sub rsp, 24
        movsd qword[rbp - 40], xmm0
        call log10
        mulsd xmm0, qword[graph_LCPI61_0]
        call floor
        cvttsd2si ebx, xmm0
        lea r14d, [rbx + 1]
        push 3
        pop rcx
        mov eax, r14d
        cdq
        idiv ecx
        mov r15d, eax
        cvtsi2sd xmm1, edx
        movsd xmm0, qword[graph_LCPI61_1]
        call pow
        movsd qword[rbp - 32], xmm0
        cvtsi2sd xmm1, r15d
        movsd xmm0, qword[graph_LCPI61_2]
        call pow
        movsd xmm1, qword[rbp - 40]
        mulsd xmm0, qword[rbp - 32]
        ucomisd xmm1, xmm0
        ja graph_LBB61_2
        subsd xmm0, xmm1
        andpd xmm0, dqword[graph_LCPI61_3]
        movsd xmm1, qword[graph_LCPI61_4]
        ucomisd xmm1, xmm0
        jbe graph_LBB61_3
graph_LBB61_2:
        mov ebx, r14d
graph_LBB61_3:
        mov eax, ebx
        add rsp, 24
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
        align 16
graph_LCPI62_0:
        dq 0x7fffffffffffffff
        dq 0x7fffffffffffffff
        align 8
graph_LCPI62_1:
        dq 0x4330000000000000
floor:
        push rbp
        mov rbp, rsp
        movapd xmm1, dqword[graph_LCPI62_0]
        andpd xmm1, xmm0
        movsd xmm2, qword[graph_LCPI62_1]
        ucomisd xmm2, xmm1
        jbe graph_LBB62_2
        cvttsd2si rax, xmm0
        cvtsi2sd xmm1, rax
        xor ecx, ecx
        ucomisd xmm1, xmm0
        seta cl
        sub rax, rcx
        cvtsi2sd xmm0, rax
graph_LBB62_2:
        pop rbp
        ret
        align 8
graph_LCPI63_0:
        dq 0x4000000000000000
graph_LCPI63_1:
        dq 0x4024000000000000
graph_LCPI63_2:
        dq 0x4034000000000000
graph_LCPI63_3:
        dq 0x4014000000000000
graph_LCPI63_4:
        dq 0x4020000000000000
graph_LCPI63_5:
        dq 0xc020000000000000
graph_LCPI63_6:
        dq 0x3fe0000000000000
graph_LCPI63_8:
        dq 0x4008000000000000
graph_LCPI63_9:
        dq 0xc010000000000000
graph_LCPI63_10:
        dq 0x4010000000000000
graph_LCPI63_11:
        dq 0x3ff0000000000000
graph_LCPI63_12:
        dq 0xbfe0000000000000
graph_LCPI63_13:
        dq 0x402e000000000000
graph_LCPI63_14:
        dq 0xc000000000000000
graph_LCPI63_15:
        dq 0x0000000000000000
        align 16
graph_LCPI63_7:
        dq 0x8000000000000000
        dq 0x8000000000000000
drawAxis:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 280
        movsd qword[rbp - 232], xmm7
        movsd qword[rbp - 88], xmm5
        movsd qword[rbp - 120], xmm4
        movsd qword[rbp - 160], xmm3
        movsd qword[rbp - 152], xmm2
        movsd qword[rbp - 104], xmm1
        movsd qword[rbp - 96], xmm0
        movsd qword[rbp - 224], xmm6
        movsd qword[rbp - 216], xmm6
        movsd qword[rbp - 208], xmm7
        xorps xmm0, xmm0
        lea rbx, [rbp - 304]
        movups dqword[rbx + 14], xmm0
        movaps dqword[rbx], xmm0
        movapd xmm0, xmm6
        subsd xmm0, xmm4
        movsd qword[rbp - 184], xmm0
        call delta_getn
        push 3
        pop r15
        cdq
        idiv r15d
        mov r14d, eax
        cvtsi2sd xmm1, edx
        movsd xmm0, qword[graph_LCPI63_0]
        call pow
        movsd qword[rbp - 64], xmm0
        cvtsi2sd xmm1, r14d
        movsd xmm0, qword[graph_LCPI63_1]
        call pow
        mulsd xmm0, qword[rbp - 64]
        divsd xmm0, qword[graph_LCPI63_2]
        movsd qword[rbp - 80], xmm0
        movsd xmm0, qword[rbp - 232]
        subsd xmm0, qword[rbp - 88]
        movsd qword[rbp - 176], xmm0
        call delta_getn
        cdq
        idiv r15d
        mov r14d, eax
        cvtsi2sd xmm1, edx
        movsd xmm0, qword[graph_LCPI63_0]
        call pow
        movsd qword[rbp - 64], xmm0
        cvtsi2sd xmm1, r14d
        movsd xmm0, qword[graph_LCPI63_1]
        call pow
        mulsd xmm0, qword[rbp - 64]
        divsd xmm0, qword[graph_LCPI63_2]
        movsd qword[rbp - 168], xmm0
        movups xmm0, dqword[rbp - 216]
        movups dqword[rsp], xmm0
        movsd xmm0, qword[rbp - 120]
        movsd xmm1, qword[rbp - 88]
        movsd xmm2, qword[rbp - 96]
        movsd xmm3, qword[rbp - 104]
        movsd xmm4, qword[rbp - 152]
        movsd xmm5, qword[rbp - 160]
        movaps xmm6, xmm0
        movaps xmm7, xmm1
        call mat2Graf
        movsd qword[rbp - 112], xmm0
        movsd qword[rbp - 144], xmm1
        movups xmm0, dqword[rbp - 216]
        movups dqword[rsp], xmm0
        movsd xmm0, qword[rbp - 224]
        movsd xmm1, qword[rbp - 232]
        movsd xmm2, qword[rbp - 96]
        movsd xmm3, qword[rbp - 104]
        movsd xmm4, qword[rbp - 152]
        movsd xmm5, qword[rbp - 160]
        movsd xmm6, qword[rbp - 120]
        movsd xmm7, qword[rbp - 88]
        call mat2Graf
        movsd qword[rbp - 72], xmm0
        movsd qword[rbp - 64], xmm1
        movups xmm0, dqword[rbp - 216]
        movups dqword[rsp], xmm0
        xorps xmm0, xmm0
        xorps xmm1, xmm1
        movsd xmm2, qword[rbp - 96]
        movsd xmm3, qword[rbp - 104]
        movsd xmm4, qword[rbp - 152]
        movsd xmm5, qword[rbp - 160]
        movsd xmm6, qword[rbp - 120]
        movsd xmm7, qword[rbp - 88]
        call mat2Graf
        movsd qword[rbp - 192], xmm0
        and dword[SysColor], 0
        movsd xmm0, qword[rbp - 112]
        movsd xmm2, qword[rbp - 72]
        movsd qword[rbp - 200], xmm1
        movaps xmm3, xmm1
        xor edi, edi
        call DrawLine
        mov edi, dword[SysColor]
        movsd xmm0, qword[rbp - 192]
        movsd xmm1, qword[rbp - 144]
        movaps xmm2, xmm0
        movsd xmm3, qword[rbp - 64]
        call DrawLine
        mov edi, dword[SysColor]
        movsd xmm0, qword[rbp - 112]
        movsd xmm1, qword[rbp - 144]
        movsd xmm2, qword[rbp - 72]
        movaps xmm3, xmm1
        call DrawLine
        mov edi, dword[SysColor]
        movsd xmm0, qword[rbp - 112]
        movsd xmm1, qword[rbp - 64]
        movsd xmm2, qword[rbp - 72]
        movaps xmm3, xmm1
        call DrawLine
        mov edi, dword[SysColor]
        movsd xmm0, qword[rbp - 112]
        movsd xmm1, qword[rbp - 144]
        movaps xmm2, xmm0
        movsd xmm3, qword[rbp - 64]
        call DrawLine
        mov edi, dword[SysColor]
        movsd xmm0, qword[rbp - 72]
        movsd xmm1, qword[rbp - 144]
        movaps xmm2, xmm0
        movsd xmm3, qword[rbp - 64]
        call DrawLine
        movsd xmm0, qword[grx1]
        movsd xmm1, qword[gry1]
        lea r14, [graph_L_str_4]
        mov rdi, rbx
        mov rsi, r14
        xor edx, edx
        mov al, 2
        call sprintf
        mov rdi, rbx
        call strlen
        movsd xmm1, qword[rbp - 144]
        addsd xmm1, qword[graph_LCPI63_4]
        movsd qword[rbp - 144], xmm1
        mov edx, dword[SysColor]
        mov rdi, rbx
        movsd xmm0, qword[rbp - 112]
        mov esi, eax
        call DrawText
        movsd xmm0, qword[grx1]
        movsd xmm1, qword[gry2]
        mov rdi, rbx
        mov rsi, r14
        xor edx, edx
        mov al, 2
        call sprintf
        mov rdi, rbx
        call strlen
        movsd xmm1, qword[rbp - 64]
        addsd xmm1, qword[graph_LCPI63_5]
        movsd qword[rbp - 64], xmm1
        mov edx, dword[SysColor]
        mov rdi, rbx
        movsd xmm0, qword[rbp - 112]
        mov esi, eax
        call DrawText
        movsd xmm0, qword[grx2]
        movsd xmm1, qword[gry1]
        mov rdi, rbx
        mov rsi, r14
        xor edx, edx
        mov al, 2
        call sprintf
        mov rdi, rbx
        call strlen
        mov r15, rax
        mov rdi, rbx
        mov esi, r15d
        call textwidth
        movsd xmm1, qword[rbp - 72]
        subsd xmm1, xmm0
        mov edx, dword[SysColor]
        mov rdi, rbx
        movapd xmm0, xmm1
        movsd xmm1, qword[rbp - 144]
        mov esi, r15d
        call DrawText
        movsd xmm0, qword[grx2]
        movsd xmm1, qword[gry2]
        mov rdi, rbx
        mov rsi, r14
        xor edx, edx
        mov al, 2
        call sprintf
        mov rdi, rbx
        call strlen
        mov r14, rax
        mov rdi, rbx
        mov esi, r14d
        call textwidth
        movsd xmm1, qword[rbp - 72]
        subsd xmm1, xmm0
        mov edx, dword[SysColor]
        mov rdi, rbx
        movapd xmm0, xmm1
        movsd xmm1, qword[rbp - 64]
        mov esi, r14d
        call DrawText
        movsd xmm0, qword[rbp - 120]
        divsd xmm0, qword[rbp - 80]
        xorpd xmm1, xmm1
        ucomisd xmm1, xmm0
        jbe graph_LBB63_2
        movsd xmm1, qword[graph_LCPI63_6]
        subsd xmm1, xmm0
        movapd xmm0, xmm1
        call floor
        xorpd xmm0, dqword[graph_LCPI63_7]
        jmp graph_LBB63_3
graph_LBB63_2:
        addsd xmm0, qword[graph_LCPI63_6]
        call floor
graph_LBB63_3:
        movapd dqword[rbp - 256], xmm0
        movsd xmm0, qword[rbp - 152]
        subsd xmm0, qword[rbp - 96]
        movsd qword[rbp - 64], xmm0
        movsd xmm0, qword[rbp - 88]
        divsd xmm0, qword[rbp - 168]
        xorpd xmm1, xmm1
        ucomisd xmm1, xmm0
        jbe graph_LBB63_5
        movsd xmm1, qword[graph_LCPI63_6]
        subsd xmm1, xmm0
        movapd xmm0, xmm1
        call floor
        xorpd xmm0, dqword[graph_LCPI63_7]
        jmp graph_LBB63_6
graph_LBB63_5:
        addsd xmm0, qword[graph_LCPI63_6]
        call floor
graph_LBB63_6:
        movapd dqword[rbp - 272], xmm0
        movsd xmm2, qword[rbp - 160]
        subsd xmm2, qword[rbp - 104]
        movsd xmm1, qword[grx1]
        mulsd xmm1, qword[grx2]
        movsd xmm0, qword[rbp - 184]
        divsd xmm0, qword[rbp - 64]
        movsd qword[rbp - 184], xmm0
        xorpd xmm0, xmm0
        ucomisd xmm0, xmm1
        jb graph_LBB63_9
        movsd xmm1, qword[gry1]
        mulsd xmm1, qword[gry2]
        ucomisd xmm0, xmm1
        jb graph_LBB63_9
        and dword[SysColor], 0
        lea rsi, [graph_L_str_5]
        mov rdi, rbx
        xor edx, edx
        mov al, 1
        movsd qword[rbp - 64], xmm2
        call sprintf
        mov rdi, rbx
        call strlen
        mov r14, rax
        mov rdi, rbx
        mov esi, r14d
        call textwidth
        movsd xmm2, qword[rbp - 192]
        subsd xmm2, xmm0
        movsd xmm1, qword[rbp - 200]
        addsd xmm1, qword[graph_LCPI63_4]
        mov edx, dword[SysColor]
        mov rdi, rbx
        movapd xmm0, xmm2
        mov esi, r14d
        call DrawText
        movsd xmm2, qword[rbp - 64]
graph_LBB63_9:
        movsd xmm0, qword[rbp - 176]
        divsd xmm0, xmm2
        movsd qword[rbp - 176], xmm0
        movsd xmm0, qword[rbp - 80]
        movapd xmm1, dqword[rbp - 256]
        mulsd xmm1, xmm0
        movapd dqword[rbp - 256], xmm1
        divsd xmm0, qword[rbp - 184]
        ucomisd xmm0, qword[graph_LCPI63_8]
        jbe graph_LBB63_17
        movsd xmm1, qword[graph_LCPI63_9]
        movsd xmm0, qword[rbp - 176]
        mulsd xmm1, xmm0
        movsd qword[rbp - 192], xmm1
        movsd xmm1, qword[graph_LCPI63_10]
        mulsd xmm1, xmm0
        movsd qword[rbp - 200], xmm1
        lea rbx, [graph_L_str_5]
        lea r14, [rbp - 304]
        movapd xmm1, dqword[rbp - 256]
graph_LBB63_11:
        movsd xmm0, qword[rbp - 224]
        ucomisd xmm0, xmm1
        jb graph_LBB63_17
        ucomisd xmm1, qword[graph_LCPI63_15]
        jne graph_LBB63_13
        jnp graph_LBB63_16
graph_LBB63_13:
        movups xmm0, dqword[rbp - 216]
        movups dqword[rsp], xmm0
        movapd xmm0, xmm1
        movsd qword[rbp - 64], xmm1
        movsd xmm1, qword[rbp - 192]
        movsd xmm2, qword[rbp - 96]
        movsd xmm3, qword[rbp - 104]
        movsd xmm4, qword[rbp - 152]
        movsd xmm5, qword[rbp - 160]
        movsd xmm6, qword[rbp - 120]
        movsd xmm7, qword[rbp - 88]
        call mat2Graf
        movsd qword[rbp - 72], xmm0
        movsd qword[rbp - 144], xmm1
        movups xmm0, dqword[rbp - 216]
        movups dqword[rsp], xmm0
        movsd xmm0, qword[rbp - 64]
        movsd xmm1, qword[rbp - 200]
        movsd xmm2, qword[rbp - 96]
        movsd xmm3, qword[rbp - 104]
        movsd xmm4, qword[rbp - 152]
        movsd xmm5, qword[rbp - 160]
        movsd xmm6, qword[rbp - 120]
        movsd xmm7, qword[rbp - 88]
        call mat2Graf
        movapd xmm2, xmm0
        movaps xmm3, xmm1
        and dword[SysColor], 0
        movsd xmm0, qword[rbp - 72]
        movsd xmm1, qword[rbp - 144]
        movsd qword[rbp - 112], xmm3
        xor edi, edi
        call DrawLine
        mov rdi, r14
        mov rsi, rbx
        movsd xmm0, qword[rbp - 64]
        xor edx, edx
        mov al, 1
        call sprintf
        mov rdi, r14
        call strlen
        movsd xmm1, qword[rbp - 64]
        movsd xmm0, qword[rbp - 144]
        ucomisd xmm0, qword[rbp - 104]
        jbe graph_LBB63_16
        mov r15, rax
        mov rdi, r14
        mov esi, r15d
        call textwidth
        movapd xmm1, xmm0
        addsd xmm1, qword[graph_LCPI63_11]
        mulsd xmm1, qword[rbp - 184]
        movsd xmm2, qword[rbp - 80]
        ucomisd xmm2, xmm1
        movsd xmm1, qword[rbp - 64]
        jbe graph_LBB63_16
        and dword[SysColor], 0
        mulsd xmm0, qword[graph_LCPI63_12]
        movsd xmm2, qword[rbp - 72]
        addsd xmm2, xmm0
        movsd xmm1, qword[rbp - 112]
        addsd xmm1, qword[graph_LCPI63_5]
        mov rdi, r14
        movapd xmm0, xmm2
        mov esi, r15d
        xor edx, edx
        call DrawText
        movsd xmm1, qword[rbp - 64]
graph_LBB63_16:
        addsd xmm1, qword[rbp - 80]
        jmp graph_LBB63_11
graph_LBB63_17:
        movsd xmm0, qword[rbp - 80]
        divsd xmm0, qword[graph_LCPI63_3]
        movsd qword[rbp - 80], xmm0
        movsd xmm0, qword[rbp - 168]
        movapd xmm1, dqword[rbp - 272]
        mulsd xmm1, xmm0
        movapd dqword[rbp - 272], xmm1
        divsd xmm0, qword[rbp - 176]
        ucomisd xmm0, qword[graph_LCPI63_8]
        jbe graph_LBB63_25
        movsd xmm1, qword[graph_LCPI63_9]
        movsd xmm0, qword[rbp - 184]
        mulsd xmm1, xmm0
        movsd qword[rbp - 112], xmm1
        movsd xmm1, qword[graph_LCPI63_10]
        mulsd xmm1, xmm0
        movsd qword[rbp - 192], xmm1
        movsd xmm0, qword[graph_LCPI63_4]
        mulsd xmm0, qword[rbp - 176]
        movsd qword[rbp - 200], xmm0
        lea rbx, [graph_L_str_5]
        lea r14, [rbp - 304]
        movapd xmm1, dqword[rbp - 272]
graph_LBB63_19:
        movsd xmm0, qword[rbp - 232]
        ucomisd xmm0, xmm1
        jb graph_LBB63_25
        ucomisd xmm1, qword[graph_LCPI63_15]
        jne graph_LBB63_21
        jnp graph_LBB63_24
graph_LBB63_21:
        movups xmm0, dqword[rbp - 216]
        movups dqword[rsp], xmm0
        movsd xmm0, qword[rbp - 112]
        movsd qword[rbp - 64], xmm1
        movsd xmm1, qword[rbp - 64]
        movsd xmm2, qword[rbp - 96]
        movsd xmm3, qword[rbp - 104]
        movsd xmm4, qword[rbp - 152]
        movsd xmm5, qword[rbp - 160]
        movsd xmm6, qword[rbp - 120]
        movsd xmm7, qword[rbp - 88]
        call mat2Graf
        movsd qword[rbp - 144], xmm0
        movsd qword[rbp - 72], xmm1
        movups xmm0, dqword[rbp - 216]
        movups dqword[rsp], xmm0
        movsd xmm0, qword[rbp - 192]
        movsd xmm1, qword[rbp - 64]
        movsd xmm2, qword[rbp - 96]
        movsd xmm3, qword[rbp - 104]
        movsd xmm4, qword[rbp - 152]
        movsd xmm5, qword[rbp - 160]
        movsd xmm6, qword[rbp - 120]
        movsd xmm7, qword[rbp - 88]
        call mat2Graf
        movaps xmm2, xmm0
        movaps xmm3, xmm1
        and dword[SysColor], 0
        movsd xmm0, qword[rbp - 144]
        movsd xmm1, qword[rbp - 72]
        movsd qword[rbp - 72], xmm3
        xor edi, edi
        call DrawLine
        mov rdi, r14
        mov rsi, rbx
        movsd xmm0, qword[rbp - 64]
        xor edx, edx
        mov al, 1
        call sprintf
        mov rdi, r14
        call strlen
        movsd xmm2, qword[rbp - 144]
        movsd xmm1, qword[rbp - 64]
        ucomisd xmm2, qword[rbp - 96]
        jbe graph_LBB63_24
        movsd xmm0, qword[rbp - 168]
        ucomisd xmm0, qword[rbp - 200]
        jbe graph_LBB63_24
        and dword[SysColor], 0
        addsd xmm2, qword[graph_LCPI63_13]
        movsd xmm1, qword[rbp - 72]
        addsd xmm1, qword[graph_LCPI63_9]
        mov rdi, r14
        movapd xmm0, xmm2
        mov esi, eax
        xor edx, edx
        call DrawText
        movsd xmm1, qword[rbp - 64]
graph_LBB63_24:
        addsd xmm1, qword[rbp - 168]
        jmp graph_LBB63_19
graph_LBB63_25:
        movsd xmm0, qword[rbp - 168]
        divsd xmm0, qword[graph_LCPI63_3]
        movsd qword[rbp - 168], xmm0
        movsd xmm0, qword[rbp - 120]
        divsd xmm0, qword[rbp - 80]
        xorpd xmm1, xmm1
        ucomisd xmm1, xmm0
        jbe graph_LBB63_27
        movsd xmm1, qword[graph_LCPI63_6]
        subsd xmm1, xmm0
        movapd xmm0, xmm1
        call floor
        xorpd xmm0, dqword[graph_LCPI63_7]
        jmp graph_LBB63_28
graph_LBB63_27:
        addsd xmm0, qword[graph_LCPI63_6]
        call floor
graph_LBB63_28:
        movapd dqword[rbp - 144], xmm0
        movsd xmm0, qword[rbp - 88]
        divsd xmm0, qword[rbp - 168]
        xorpd xmm1, xmm1
        ucomisd xmm1, xmm0
        jbe graph_LBB63_30
        movsd xmm1, qword[graph_LCPI63_6]
        subsd xmm1, xmm0
        movapd xmm0, xmm1
        call floor
        movapd xmm2, xmm0
        xorpd xmm2, dqword[graph_LCPI63_7]
        jmp graph_LBB63_31
graph_LBB63_30:
        addsd xmm0, qword[graph_LCPI63_6]
        call floor
        movapd xmm2, xmm0
graph_LBB63_31:
        movsd xmm0, qword[rbp - 80]
        divsd xmm0, qword[rbp - 184]
        ucomisd xmm0, qword[graph_LCPI63_8]
        push 10
        pop r13
        movapd xmm0, dqword[rbp - 144]
        jbe graph_LBB63_41
        movsd xmm1, qword[rbp - 80]
        mulsd xmm0, xmm1
        movapd dqword[rbp - 144], xmm0
        subsd xmm0, qword[rbp - 256]
        divsd xmm0, xmm1
        movapd dqword[rbp - 64], xmm2
        call roundi
        movapd xmm4, dqword[rbp - 144]
        movapd xmm2, dqword[rbp - 64]
        mov ebx, eax
        movsd xmm1, qword[graph_LCPI63_14]
        movsd xmm0, qword[rbp - 176]
        mulsd xmm1, xmm0
        movsd qword[rbp - 200], xmm1
        addsd xmm0, xmm0
        movsd qword[rbp - 256], xmm0
        lea r14, [graph_L_str_5]
        lea r15, [rbp - 304]
graph_LBB63_33:
        movsd xmm0, qword[rbp - 224]
        ucomisd xmm0, xmm4
        jb graph_LBB63_41
        mov eax, ebx
        cdq
        idiv r13d
        test edx, edx
        je graph_LBB63_35
        movups xmm0, dqword[rbp - 216]
        movups dqword[rsp], xmm0
        movapd xmm0, xmm4
        movsd xmm1, qword[rbp - 200]
        movsd xmm2, qword[rbp - 96]
        movapd dqword[rbp - 144], xmm4
        movsd xmm3, qword[rbp - 104]
        movsd xmm4, qword[rbp - 152]
        movsd xmm5, qword[rbp - 160]
        movsd xmm6, qword[rbp - 120]
        movsd xmm7, qword[rbp - 88]
        call mat2Graf
        movsd qword[rbp - 112], xmm0
        movsd qword[rbp - 72], xmm1
        movups xmm0, dqword[rbp - 216]
        movups dqword[rsp], xmm0
        movapd xmm0, dqword[rbp - 144]
        movsd xmm1, qword[rbp - 256]
        movsd xmm2, qword[rbp - 96]
        movsd xmm3, qword[rbp - 104]
        movsd xmm4, qword[rbp - 152]
        movsd xmm5, qword[rbp - 160]
        movsd xmm6, qword[rbp - 120]
        movsd xmm7, qword[rbp - 88]
        call mat2Graf
        movapd xmm2, xmm0
        movaps xmm3, xmm1
        and dword[SysColor], 0
        movsd xmm0, qword[rbp - 112]
        movsd xmm1, qword[rbp - 72]
        movsd qword[rbp - 192], xmm3
        xor edi, edi
        call DrawLine
        mov rdi, r15
        mov rsi, r14
        movaps xmm0, dqword[rbp - 144]
        xor edx, edx
        mov al, 1
        call sprintf
        mov rdi, r15
        call strlen
        movsd xmm0, qword[rbp - 72]
        ucomisd xmm0, qword[rbp - 104]
        jbe graph_LBB63_39
        mov r12, rax
        mov rdi, r15
        mov esi, r12d
        call textwidth
        movsd xmm1, qword[rbp - 184]
        mulsd xmm1, xmm0
        movsd xmm2, qword[rbp - 80]
        ucomisd xmm2, xmm1
        jbe graph_LBB63_39
        and dword[SysColor], 0
        mulsd xmm0, qword[graph_LCPI63_12]
        movsd xmm2, qword[rbp - 112]
        addsd xmm2, xmm0
        movsd xmm1, qword[rbp - 192]
        addsd xmm1, qword[graph_LCPI63_5]
        mov rdi, r15
        movapd xmm0, xmm2
        mov esi, r12d
        xor edx, edx
        call DrawText
graph_LBB63_39:
        movapd xmm2, dqword[rbp - 64]
        movapd xmm4, dqword[rbp - 144]
        jmp graph_LBB63_40
graph_LBB63_35:
        xor ebx, ebx
graph_LBB63_40:
        addsd xmm4, qword[rbp - 80]
        inc ebx
        jmp graph_LBB63_33
graph_LBB63_41:
        movsd xmm0, qword[rbp - 168]
        divsd xmm0, qword[rbp - 176]
        ucomisd xmm0, qword[graph_LCPI63_8]
        jbe graph_LBB63_51
        movsd xmm1, qword[rbp - 168]
        mulsd xmm2, xmm1
        movapd dqword[rbp - 64], xmm2
        subsd xmm2, qword[rbp - 272]
        divsd xmm2, xmm1
        movapd xmm0, xmm2
        call roundi
        movapd xmm1, dqword[rbp - 64]
        mov ebx, eax
        movsd xmm2, qword[graph_LCPI63_14]
        movsd xmm0, qword[rbp - 184]
        mulsd xmm2, xmm0
        movsd qword[rbp - 224], xmm2
        addsd xmm0, xmm0
        movsd qword[rbp - 184], xmm0
        movsd xmm0, qword[rbp - 176]
        mulsd xmm0, qword[graph_LCPI63_4]
        movsd qword[rbp - 176], xmm0
        lea r14, [graph_L_str_5]
        lea r15, [rbp - 304]
graph_LBB63_43:
        movsd xmm0, qword[rbp - 232]
        ucomisd xmm0, xmm1
        jb graph_LBB63_51
        mov eax, ebx
        cdq
        idiv r13d
        test edx, edx
        je graph_LBB63_45
        movups xmm0, dqword[rbp - 216]
        movups dqword[rsp], xmm0
        movsd xmm0, qword[rbp - 224]
        movapd dqword[rbp - 64], xmm1
        movsd xmm2, qword[rbp - 96]
        movsd xmm3, qword[rbp - 104]
        movsd xmm4, qword[rbp - 152]
        movsd xmm5, qword[rbp - 160]
        movsd xmm6, qword[rbp - 120]
        movsd xmm7, qword[rbp - 88]
        call mat2Graf
        movsd qword[rbp - 80], xmm0
        movsd qword[rbp - 144], xmm1
        movups xmm0, dqword[rbp - 216]
        movups dqword[rsp], xmm0
        movsd xmm0, qword[rbp - 184]
        movaps xmm1, dqword[rbp - 64]
        movsd xmm2, qword[rbp - 96]
        movsd xmm3, qword[rbp - 104]
        movsd xmm4, qword[rbp - 152]
        movsd xmm5, qword[rbp - 160]
        movsd xmm6, qword[rbp - 120]
        movsd xmm7, qword[rbp - 88]
        call mat2Graf
        movaps xmm2, xmm0
        movaps xmm3, xmm1
        and dword[SysColor], 0
        movsd xmm0, qword[rbp - 80]
        movsd xmm1, qword[rbp - 144]
        xor edi, edi
        call DrawLine
        mov rdi, r15
        mov rsi, r14
        movapd xmm0, dqword[rbp - 64]
        xor edx, edx
        mov al, 1
        call sprintf
        mov rdi, r15
        call strlen
        movsd xmm2, qword[rbp - 80]
        ucomisd xmm2, qword[rbp - 96]
        jbe graph_LBB63_49
        movsd xmm0, qword[rbp - 168]
        ucomisd xmm0, qword[rbp - 176]
        jbe graph_LBB63_49
        and dword[SysColor], 0
        addsd xmm2, qword[graph_LCPI63_13]
        movsd xmm1, qword[rbp - 144]
        addsd xmm1, qword[graph_LCPI63_9]
        mov rdi, r15
        movapd xmm0, xmm2
        mov esi, eax
        xor edx, edx
        call DrawText
graph_LBB63_49:
        movapd xmm1, dqword[rbp - 64]
        jmp graph_LBB63_50
graph_LBB63_45:
        xor ebx, ebx
graph_LBB63_50:
        addsd xmm1, qword[rbp - 168]
        inc ebx
        jmp graph_LBB63_43
graph_LBB63_51:
        add rsp, 280
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
        align 16
graph_LCPI64_0:
        dq 0x8000000000000000
        dq 0x8000000000000000
        align 8
graph_LCPI64_1:
        dq 0x416312d000000000
graph_LCPI64_2:
        dq 0x3f847ae147ae147b
graph_LCPI64_3:
        dq 0x4024000000000000
graph_LCPI64_4:
        dq 0x3ff0000000000000
graph_LCPI64_5:
        dq 0x4059000000000000
graph_LCPI64_6:
        dq 0x3fe0000000000000
graph_LCPI64_7:
        dq 0x0000000000000000
sprintf:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 216
        mov r14, rsi
        lea rsi, [rbp - 256]
        mov qword[rsi + 16], rdx
        mov qword[rsi + 24], rcx
        mov qword[rsi + 32], r8
        mov qword[rsi + 40], r9
        test al, al
        je graph_LBB64_41
        movapd dqword[rbp - 208], xmm0
        movapd dqword[rbp - 192], xmm1
        movaps dqword[rbp - 176], xmm2
        movaps dqword[rbp - 160], xmm3
        movaps dqword[rbp - 144], xmm4
        movaps dqword[rbp - 128], xmm5
        movaps dqword[rbp - 112], xmm6
        movaps dqword[rbp - 96], xmm7
graph_LBB64_41:
        mov qword[rbp - 48], rsi
        lea rax, [rbp + 16]
        mov qword[rbp - 56], rax
        mov rax, 206158430224
        mov qword[rbp - 64], rax
        movsd xmm2, qword[graph_LCPI64_3]
        push 100
        pop r13
        push 10
        pop rbx
        mov rax, rdi
        mov qword[rbp - 72], rdi
graph_LBB64_1:
        movzx eax, byte[r14]
        cmp eax, 37
        je graph_LBB64_4
        test eax, eax
        je graph_LBB64_39
        mov byte[rdi], al
        jmp graph_LBB64_37
graph_LBB64_4:
        lea r15, [r14 + 1]
        movzx eax, byte[r14 + 1]
        cmp eax, 117
        je graph_LBB64_6
        cmp eax, 100
        jne graph_LBB64_10
graph_LBB64_6:
        mov ecx, dword[rbp - 64]
        cmp rcx, 40
        ja graph_LBB64_8
        mov rax, rcx
        add rax, qword[rbp - 48]
        add ecx, 8
        mov dword[rbp - 64], ecx
        jmp graph_LBB64_9
graph_LBB64_8:
        mov rax, qword[rbp - 56]
        lea rcx, [rax + 8]
        mov qword[rbp - 56], rcx
graph_LBB64_9:
        mov esi, dword[rax]
        call decimal
        mov rdi, rax
        mov al, byte[r15]
        movsd xmm2, qword[graph_LCPI64_3]
graph_LBB64_10:
        cmp al, 46
        jne graph_LBB64_11
        mov ecx, dword[rbp - 60]
        cmp rcx, 160
        ja graph_LBB64_14
        mov rax, rcx
        add rax, qword[rbp - 48]
        add ecx, 16
        mov dword[rbp - 60], ecx
        jmp graph_LBB64_15
graph_LBB64_11:
        mov r14, r15
        jmp graph_LBB64_32
graph_LBB64_14:
        mov rax, qword[rbp - 56]
        lea rcx, [rax + 8]
        mov qword[rbp - 56], rcx
graph_LBB64_15:
        movsd xmm0, qword[rax]
        xorpd xmm1, xmm1
        ucomisd xmm1, xmm0
        jbe graph_LBB64_17
        mov byte[rdi], 45
        inc rdi
        xorpd xmm0, dqword[graph_LCPI64_0]
graph_LBB64_17:
        ucomisd xmm0, qword[graph_LCPI64_1]
        jae graph_LBB64_20
        xor r15d, r15d
        ucomisd xmm0, qword[graph_LCPI64_7]
        jne graph_LBB64_19
        jnp graph_LBB64_25
graph_LBB64_19:
        movsd xmm1, qword[graph_LCPI64_2]
        ucomisd xmm1, xmm0
        jbe graph_LBB64_25
graph_LBB64_20:
        xor r15d, r15d
        movsd xmm1, qword[graph_LCPI64_4]
graph_LBB64_21:
        ucomisd xmm0, xmm2
        jb graph_LBB64_23
        divsd xmm0, xmm2
        inc r15d
        jmp graph_LBB64_21
graph_LBB64_24:
        mulsd xmm0, xmm2
        dec r15d
graph_LBB64_23:
        ucomisd xmm1, xmm0
        ja graph_LBB64_24
graph_LBB64_25:
        mulsd xmm0, qword[graph_LCPI64_5]
        addsd xmm0, qword[graph_LCPI64_6]
        cvttsd2si r12, xmm0
        mov eax, r12d
        xor edx, edx
        div r13d
        mov esi, eax
        call decimal
        mov rdi, rax
        mov byte[rax], 46
        mov eax, r12d
        xor edx, edx
        div ebx
        mov ecx, edx
        xor edx, edx
        div ebx
        or dl, 48
        mov byte[rdi + 1], dl
        or cl, 48
        mov byte[rdi + 2], cl
        test r15d, r15d
        je graph_LBB64_26
        mov byte[rdi + 3], 101
        js graph_LBB64_29
        add rdi, 4
        jmp graph_LBB64_30
graph_LBB64_26:
        add rdi, 3
        jmp graph_LBB64_31
graph_LBB64_29:
        mov byte[rdi + 4], 45
        add rdi, 5
        neg r15d
graph_LBB64_30:
        mov esi, r15d
        call decimal
        mov rdi, rax
graph_LBB64_31:
        mov al, byte[r14 + 3]
        add r14, 3
        movsd xmm2, qword[graph_LCPI64_3]
graph_LBB64_32:
        cmp al, 99
        jne graph_LBB64_38
        mov ecx, dword[rbp - 64]
        cmp rcx, 40
        ja graph_LBB64_35
        mov rax, rcx
        add rax, qword[rbp - 48]
        add ecx, 8
        mov dword[rbp - 64], ecx
        jmp graph_LBB64_36
graph_LBB64_35:
        mov rax, qword[rbp - 56]
        lea rcx, [rax + 8]
        mov qword[rbp - 56], rcx
graph_LBB64_36:
        mov al, byte[rax]
        mov byte[rdi], al
graph_LBB64_37:
        inc rdi
graph_LBB64_38:
        inc r14
        jmp graph_LBB64_1
graph_LBB64_39:
        mov byte[rdi], 0
        sub edi, dword[rbp - 72]
        mov eax, edi
        add rsp, 216
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
strlen:
        push rbp
        mov rbp, rsp
        push -1
        pop rax
graph_LBB65_1:
        cmp byte[rdi + rax + 1], 0
        lea rax, [rax + 1]
        jne graph_LBB65_1
        pop rbp
        ret
        align 8
graph_LCPI66_0:
        dq 0x3fe0000000000000
        align 16
graph_LCPI66_1:
        dq 0x8000000000000000
        dq 0x8000000000000000
round:
        xorpd xmm1, xmm1
        ucomisd xmm1, xmm0
        jbe graph_LBB66_2
        push rbp
        mov rbp, rsp
        movsd xmm1, qword[graph_LCPI66_0]
        subsd xmm1, xmm0
        movapd xmm0, xmm1
        call floor
        xorpd xmm0, dqword[graph_LCPI66_1]
        pop rbp
        ret
graph_LBB66_2:
        addsd xmm0, qword[graph_LCPI66_0]
        jmp floor
binsearchRB_xInPoints:
        push rbp
        mov rbp, rsp
        push -1
        pop rcx
        push 2
        pop r8
graph_LBB67_1:
        mov eax, esi
        sub eax, ecx
        cmp eax, 2
        jl graph_LBB67_3
        lea eax, [rcx + rsi]
        cdq
        idiv r8d
        lea edx, [rax + rax]
        movsxd rdx, edx
        ucomisd xmm0, qword[rdi + 8*rdx]
        cmovb esi, eax
        cmovb eax, ecx
        mov ecx, eax
        jmp graph_LBB67_1
graph_LBB67_3:
        mov eax, ecx
        pop rbp
        ret
calcFunct:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        sub rsp, 16
        mov rbx, rdi
        mov rax, qword[functs]
        movsxd rcx, dword[calcFunct_idx]
        mov rcx, qword[rax + 8*rcx]
        cmp byte[rcx], 1
        jne graph_LBB68_2
        mov rax, qword[rcx + 8]
        mov qword[prog], rax
        movsd qword[x_value], xmm0
        mov rdi, rbx
        call get_exp
graph_LBB68_5:
        xor eax, eax
        jmp graph_LBB68_6
graph_LBB68_2:
        mov r14, qword[rcx + 8]
        movsd xmm1, qword[r14]
        push 1
        pop rax
        ucomisd xmm1, xmm0
        jae graph_LBB68_6
        mov esi, dword[rcx + 20]
        lea ecx, [2*rsi - 2]
        ucomisd xmm0, qword[r14 + 8*rcx]
        jae graph_LBB68_6
        mov rdi, r14
        movsd qword[rbp - 24], xmm0
        call binsearchRB_xInPoints
        lea ecx, [rax + rax]
        movsxd rcx, ecx
        lea eax, [2*rax + 2]
        cdqe
        movupd xmm0, dqword[r14 + 8*rcx]
        movsd xmm2, qword[rbp - 24]
        subsd xmm2, xmm0
        movupd xmm1, dqword[r14 + 8*rax]
        subpd xmm1, xmm0
        divsd xmm2, xmm1
        unpckhpd xmm1, xmm1
        mulsd xmm1, xmm2
        unpckhpd xmm0, xmm0
        addsd xmm0, xmm1
        movsd qword[rbx], xmm0
        jmp graph_LBB68_5
graph_LBB68_6:
        add rsp, 16
        pop rbx
        pop r14
        pop rbp
        ret
drawFunction:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        sub rsp, 144
        movsd qword[rbp - 56], xmm5
        movsd qword[rbp - 96], xmm3
        movsd qword[rbp - 80], xmm1
        movsd qword[rbp - 152], xmm6
        movsd qword[rbp - 112], xmm7
        movsd qword[rbp - 144], xmm7
        mov dword[SysColor], edi
        movsd qword[rbp - 128], xmm6
        subsd xmm6, xmm4
        movsd qword[rbp - 88], xmm2
        movapd xmm1, xmm2
        movsd qword[rbp - 72], xmm0
        subsd xmm1, xmm0
        divsd xmm6, xmm1
        movsd qword[rbp - 120], xmm6
        xorpd xmm3, xmm3
        push 1
        pop r14
        lea rbx, [rbp - 136]
        movsd qword[rbp - 104], xmm4
        mov r15d, r14d
        xorpd xmm0, xmm0
        movsd qword[rbp - 40], xmm0
graph_LBB69_1:
        movsd xmm0, qword[rbp - 128]
        ucomisd xmm0, xmm4
        jbe graph_LBB69_9
        movsd qword[rbp - 48], xmm3
        movsd qword[rbp - 64], xmm4
        movapd xmm0, xmm4
        mov rdi, rbx
        call calcFunct
        test eax, eax
        je graph_LBB69_4
graph_LBB69_3:
        mov r12d, r14d
        movsd xmm3, qword[rbp - 48]
        movsd xmm2, qword[rbp - 40]
graph_LBB69_8:
        movsd xmm4, qword[rbp - 64]
        addsd xmm4, qword[rbp - 120]
        mov r15d, r12d
        movsd qword[rbp - 40], xmm2
        jmp graph_LBB69_1
graph_LBB69_4:
        movsd xmm1, qword[rbp - 136]
        ucomisd xmm1, qword[rbp - 56]
        jbe graph_LBB69_3
        movsd xmm0, qword[rbp - 112]
        ucomisd xmm0, xmm1
        jbe graph_LBB69_3
        movups xmm0, dqword[rbp - 152]
        movups dqword[rsp], xmm0
        movsd xmm0, qword[rbp - 64]
        movsd xmm2, qword[rbp - 72]
        movsd xmm3, qword[rbp - 80]
        movsd xmm4, qword[rbp - 88]
        movsd xmm5, qword[rbp - 96]
        movsd xmm6, qword[rbp - 104]
        movsd xmm7, qword[rbp - 56]
        call mat2Graf
        movapd xmm2, xmm0
        movapd xmm3, xmm1
        xor r12d, r12d
        test r15d, r15d
        jne graph_LBB69_8
        mov edi, dword[SysColor]
        movsd xmm0, qword[rbp - 40]
        movsd xmm1, qword[rbp - 48]
        movsd qword[rbp - 48], xmm2
        movsd xmm2, qword[rbp - 48]
        movsd qword[rbp - 40], xmm3
        movsd xmm3, qword[rbp - 40]
        call DrawLine
        movsd xmm2, qword[rbp - 48]
        movsd xmm3, qword[rbp - 40]
        jmp graph_LBB69_8
graph_LBB69_9:
        add rsp, 144
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
        align 16
graph_LCPI70_0:
        dq 0x7fffffffffffffff
        dq 0x7fffffffffffffff
        align 8
graph_LCPI70_1:
        dq 0x3eb0c6f7a0b5ed8d
pointsCompare:
        push rbp
        mov rbp, rsp
        movsd xmm0, qword[rdi]
        movsd xmm1, qword[rsi]
        xor eax, eax
        ucomisd xmm1, xmm0
        subsd xmm0, xmm1
        andpd xmm0, dqword[graph_LCPI70_0]
        setbe al
        xor ecx, ecx
        movsd xmm1, qword[graph_LCPI70_1]
        ucomisd xmm1, xmm0
        lea eax, [rax + rax - 1]
        cmova eax, ecx
        pop rbp
        ret
freeMemoryForGraphs:
        mov eax, dword[functs_count]
        test eax, eax
        je graph_LBB71_4
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        xor ebx, ebx
graph_LBB71_2:
        mov eax, eax
        mov rdi, qword[functs]
        cmp rbx, rax
        jae graph_LBB71_3
        mov rax, qword[rdi + 8*rbx]
        movzx ecx, byte[rax]
        cmp ecx, 1
        je graph_LBB71_7
        test ecx, ecx
        jne graph_LBB71_8
graph_LBB71_7:
        mov rdi, qword[rax + 8]
        call free
graph_LBB71_8:
        mov rax, qword[functs]
        mov rdi, qword[rax + 8*rbx]
        call free
        inc rbx
        mov eax, dword[functs_count]
        jmp graph_LBB71_2
graph_LBB71_3:
        call free
        and qword[functs], 0
        and dword[functs_maxlen], 0
        and dword[functs_count], 0
        add rsp, 8
        pop rbx
        pop rbp
graph_LBB71_4:
        ret
free:
        push rbp
        mov rbp, rsp
        test rdi, rdi
        je graph_LBB72_1
        mov rdx, rdi
        push 10
        pop rdi
        push 49
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        pop rbp
        jmp native_call
graph_LBB72_1:
        pop rbp
        ret
functsSizeChecker:
        push rbp
        mov rbp, rsp
        mov esi, dword[functs_maxlen]
        mov eax, dword[functs_count]
        inc eax
        cmp esi, eax
        ja graph_LBB73_5
        test esi, esi
        je graph_LBB73_2
        add esi, esi
        mov dword[functs_maxlen], esi
        mov rdi, qword[functs]
        shl rsi, 3
        call realloc
        jmp graph_LBB73_4
graph_LBB73_2:
        mov dword[functs_maxlen], 1
        push 8
        pop rdi
        call malloc
graph_LBB73_4:
        mov qword[functs], rax
        test rax, rax
        je graph_LBB73_6
graph_LBB73_5:
        pop rbp
        ret
graph_LBB73_6:
        push 3
        pop rdi
        call exit
malloc:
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
realloc:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rcx, rsi
        mov rdx, rdi
        xor ebx, ebx
        push 10
        pop rdi
        push 50
        pop rsi
        xor r8d, r8d
        call native_call
        test rax, rax
        cmovs rax, rbx
        add rsp, 8
        pop rbx
        pop rbp
        ret
exit:
        push rbp
        mov rbp, rsp
        movsxd rsi, edi
        xor edi, edi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        align 8
graph_LCPI77_0:
        dq 0x4081900000000000
graph_LCPI77_2:
        dq 0x3eb0c6f7a0b5ed8d
graph_LCPI77_3:
        dq 0x42008e8d71c73333
graph_LCPI77_4:
        dq 0x42008e8d71c5999a
graph_LCPI77_5:
        dq 0x7ff0000000000000
        align 16
graph_LCPI77_1:
        dq 0x7fffffffffffffff
        dq 0x7fffffffffffffff
load_points3:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 184
        call freeMemoryForGraphs
        mov byte[diagnostic], 0
        mov byte[replacement], 1
        lea rdi, [edit_path]
        lea r12, [raw]
        mov rsi, r12
        mov edx, 131072
        call load_bounded
        test eax, eax
        js graph_LBB77_98
        mov eax, eax
        lea r8, [r12 + rax]
        mov byte[rax + r12], 0
        lea rbx, [normalized]
        xor edi, edi
        push 4
        pop r9
        movapd xmm5, dqword[graph_LCPI77_1]
        push 1
        pop r10
        lea r11, [graph_L_str_17]
        mov rdx, 4294977024
        xor ecx, ecx
        xor eax, eax
graph_LBB77_2:
        xor esi, esi
graph_LBB77_3:
        mov qword[rbp - 48], rsi
graph_LBB77_4:
        mov rsi, rbx
        mov r13, r12
graph_LBB77_5:
        lea rbx, [rsi + 1]
        xor r15d, r15d
graph_LBB77_6:
        lea r14, [r15 + r13]
        cmp r14, r8
        jae graph_LBB77_88
        movzx r12d, byte[r14]
        cmp r12, 32
        ja graph_LBB77_10
        bt rdx, r12
        jae graph_LBB77_10
        mov byte[rsi + r15], r12b
        inc r15
        inc rbx
        jmp graph_LBB77_6
graph_LBB77_10:
        mov dword[rbp - 64], eax
        lea eax, [r12 - 43]
        ror al, 1
        cmp al, 8
        jne graph_LBB77_11
        cmp dword[rbp - 64], 4
        jne graph_LBB77_25
        mov rax, qword[rbp - 48]
        and eax, 1
        jne graph_LBB77_25
        add r13, r15
        inc r13
        add rsi, r15
        inc rsi
        mov byte[rsi - 1], r12b
        xor eax, eax
        mov qword[rbp - 48], rax
        mov eax, r9d
        jmp graph_LBB77_5
graph_LBB77_11:
        movzx eax, al
        cmp eax, 2
        jae graph_LBB77_12
        mov dword[rbp - 52], ecx
        mov qword[rbp - 80], rdi
        mov qword[rbp - 72], r8
        mov qword[rbp - 88], rsi
        lea r14, [r15 + r13]
        inc r14
        jmp graph_LBB77_69
graph_LBB77_12:
        cmp eax, 9
        je graph_LBB77_13
        mov dword[rbp - 52], ecx
        mov qword[rbp - 80], rdi
        mov qword[rbp - 72], r8
        mov qword[rbp - 88], rsi
graph_LBB77_69:
        mov rdi, r14
        call number_end
        cmp rax, r14
        je graph_LBB77_25
        lea rcx, [r14 + 1]
        cmp rax, rcx
        jne graph_LBB77_72
        mov cl, byte[r14]
        add cl, -58
        cmp cl, -11
        jbe graph_LBB77_25
graph_LBB77_72:
        mov rdx, rax
        movzx eax, byte[rax]
        cmp rax, 61
        mov rcx, 2882303765812094465
        ja graph_LBB77_74
        bt rcx, rax
        jae graph_LBB77_74
        mov rdi, qword[rbp - 88]
        add rdi, r15
        xor eax, eax
        cmp r12b, 43
        sete al
        add r13, r15
        add r13, rax
        mov r12, rdx
graph_LBB77_77:
        cmp r13, r12
        jae graph_LBB77_79
        mov al, byte[r13]
        inc r13
        mov byte[rbx - 1], al
        inc rbx
        jmp graph_LBB77_77
graph_LBB77_79:
        mov byte[rbx - 1], 32
        xor esi, esi
        call convert
        movapd xmm1, xmm0
        movapd xmm5, dqword[graph_LCPI77_1]
        andpd xmm1, xmm5
        movsd xmm2, qword[graph_LCPI77_5]
        ucomisd xmm1, xmm2
        movsd xmm1, qword[graph_LCPI77_3]
        movsd xmm2, qword[graph_LCPI77_4]
        je graph_LBB77_22
        ucomisd xmm0, xmm1
        jne graph_LBB77_81
        jnp graph_LBB77_22
graph_LBB77_81:
        ucomisd xmm0, xmm2
        jne graph_LBB77_82
        jnp graph_LBB77_22
graph_LBB77_82:
        mov eax, dword[rbp - 64]
        cmp eax, 3
        jg graph_LBB77_84
        movsxd rax, dword[rbp - 64]
        inc dword[rbp - 64]
        movsd qword[rbp + 8*rax - 144], xmm0
        mov eax, dword[rbp - 64]
        mov rdx, 4294977024
        mov r8, qword[rbp - 72]
        mov rdi, qword[rbp - 80]
        push 4
        pop r9
        push 1
        pop r10
        lea r11, [graph_L_str_17]
        mov ecx, dword[rbp - 52]
        jmp graph_LBB77_4
graph_LBB77_84:
        mov rsi, qword[rbp - 48]
        test esi, esi
        mov rdx, 4294977024
        mov r8, qword[rbp - 72]
        mov rdi, qword[rbp - 80]
        push 4
        pop r9
        push 1
        pop r10
        lea r11, [graph_L_str_17]
        mov ecx, dword[rbp - 52]
        je graph_LBB77_85
        lea eax, [rsi + 1]
        cmp esi, 32768
        mov qword[rbp - 48], rax
        mov eax, dword[rbp - 64]
        jl graph_LBB77_4
        jmp graph_LBB77_22
graph_LBB77_85:
        cmp ecx, 127
        jg graph_LBB77_22
        inc ecx
        mov esi, r10d
        jmp graph_LBB77_3
graph_LBB77_13:
        cmp dword[rbp - 48], 0
        mov rax, 576460752303423489
        jne graph_LBB77_25
        cmp dword[rbp - 64], 4
        jne graph_LBB77_25
        cmp ecx, 128
        jge graph_LBB77_25
        add rsi, r15
        add r13, r15
        inc ecx
        mov dword[rbp - 52], ecx
        mov byte[rsi], r12b
        xor r14d, r14d
        mov ecx, r10d
        mov dword[rbp - 48], 0
        mov rbx, rsi
        mov r12, r13
graph_LBB77_17:
        inc r12
        inc rbx
graph_LBB77_18:
        movzx r15d, byte[r12]
        cmp r15, 59
        ja graph_LBB77_21
        bt rdx, r15
        jae graph_LBB77_20
        inc r12
        jmp graph_LBB77_18
graph_LBB77_20:
        bt rax, r15
        jb graph_LBB77_66
graph_LBB77_21:
        cmp edi, 2048
        jge graph_LBB77_22
        inc edi
        test ecx, ecx
        je graph_LBB77_29
        cmp dword[rbp - 48], 0
        jne graph_LBB77_39
        cmp r15d, 45
        je graph_LBB77_38
        cmp r15d, 43
        je graph_LBB77_38
graph_LBB77_39:
        mov dword[rbp - 64], r14d
        lea eax, [r15 - 58]
        cmp al, -10
        jae graph_LBB77_40
        mov r14, r12
        mov eax, r15d
        and al, -33
        add al, -91
        cmp al, -26
        jb graph_LBB77_46
        xor r12d, r12d
graph_LBB77_48:
        lea eax, [r15 - 58]
        cmp al, -11
        ja graph_LBB77_50
        mov eax, r15d
        and al, -33
        add al, -91
        cmp al, -26
        jb graph_LBB77_52
graph_LBB77_50:
        cmp r12, 79
        je graph_LBB77_63
        mov byte[rbp + r12 - 224], r15b
        mov byte[rbx + r12], r15b
        mov r15b, byte[r14 + r12 + 1]
        inc r12
        jmp graph_LBB77_48
graph_LBB77_40:
        mov r13, rdi
        mov r14, r8
        mov r15, rdx
        mov rdi, r12
        call number_end
        mov rdi, r12
        cmp r12, rax
        je graph_LBB77_75
        movapd xmm5, dqword[graph_LCPI77_1]
        mov rdx, r15
        mov r8, r14
        push 4
        pop r9
        push 1
        pop r10
        lea r11, [graph_L_str_17]
        mov r12, rdi
        mov r14d, dword[rbp - 64]
graph_LBB77_42:
        cmp r12, rax
        jae graph_LBB77_43
        movzx ecx, byte[r12]
        cmp cl, 44
        push 46
        pop rsi
        cmove ecx, esi
        mov byte[rbx], cl
        inc rbx
        inc r12
        jmp graph_LBB77_42
graph_LBB77_43:
        xor ecx, ecx
        mov rax, 576460752303423489
        mov rdi, r13
        jmp graph_LBB77_18
graph_LBB77_52:
        mov byte[rbp + r12 - 224], 0
        cmp r12, 1
        jne graph_LBB77_54
        mov al, byte[rbp - 224]
        and al, -33
        cmp al, 88
        jne graph_LBB77_54
        add rbx, r12
        add r14, r12
        mov r12, r14
        xor ecx, ecx
        mov rax, 576460752303423489
        mov r14d, dword[rbp - 64]
        jmp graph_LBB77_18
graph_LBB77_29:
        mov qword[rbp - 64], r12
        mov r12, r11
        mov r13d, r10d
        mov qword[rbp - 80], rdi
        mov qword[rbp - 72], r8
        cmp r15b, 41
        jne graph_LBB77_33
        test r14d, r14d
        jle graph_LBB77_33
        dec r14d
        xor ecx, ecx
        jmp graph_LBB77_32
graph_LBB77_38:
        mov byte[rbx], r15b
        mov ecx, r10d
        mov dword[rbp - 48], r10d
        mov rax, 576460752303423489
        jmp graph_LBB77_17
graph_LBB77_33:
        movsx esi, r15b
        mov rdi, r12
        call strchr
        mov dword[rbp - 48], 0
        mov ecx, r13d
        test rax, rax
        je graph_LBB77_34
graph_LBB77_32:
        mov byte[rbx], r15b
        movapd xmm5, dqword[graph_LCPI77_1]
        mov rdx, 4294977024
        mov r8, qword[rbp - 72]
        mov rdi, qword[rbp - 80]
        push 4
        pop r9
        mov r10d, r13d
        mov r11, r12
        mov rax, 576460752303423489
        mov r12, qword[rbp - 64]
        jmp graph_LBB77_17
graph_LBB77_46:
        mov qword[rbp - 80], rdi
        mov qword[rbp - 72], r8
        mov r13, rdx
        jmp graph_LBB77_59
graph_LBB77_54:
        mov qword[rbp - 72], r8
        mov rax, rdi
        lea rdi, [rbp - 224]
        mov r13, rdx
        mov qword[rbp - 80], rax
        call look_up
        test eax, eax
        je graph_LBB77_63
        mov rcx, r13
        add rbx, r12
        add r14, r12
        mov rdx, r14
graph_LBB77_56:
        movzx eax, byte[rdx]
        cmp rax, 32
        ja graph_LBB77_58
        bt rcx, rax
        jae graph_LBB77_58
        inc rdx
        jmp graph_LBB77_56
graph_LBB77_58:
        mov r14, rdx
        mov r15b, byte[rdx]
graph_LBB77_59:
        cmp r15b, 40
        jne graph_LBB77_61
        cmp dword[rbp - 64], 64
        jge graph_LBB77_61
        mov esi, dword[rbp - 64]
        inc esi
        mov byte[rbx], 40
        push 1
        pop r10
        mov ecx, r10d
        mov dword[rbp - 48], 0
        movapd xmm5, dqword[graph_LCPI77_1]
        mov rdx, r13
        mov r8, qword[rbp - 72]
        mov rdi, qword[rbp - 80]
        push 4
        pop r9
        lea r11, [graph_L_str_17]
        mov rax, 576460752303423489
        mov r12, r14
        mov r14d, esi
        jmp graph_LBB77_17
graph_LBB77_66:
        or ecx, r14d
        mov eax, r9d
        mov ecx, dword[rbp - 52]
        je graph_LBB77_2
graph_LBB77_22:
        mov rdi, r12
        jmp graph_LBB77_75
graph_LBB77_88:
        cmp eax, 4
        jne graph_LBB77_61
        test ecx, ecx
        je graph_LBB77_61
        mov rax, qword[rbp - 48]
        and eax, 1
        jne graph_LBB77_61
        xor eax, eax
        movsd xmm0, qword[graph_LCPI77_0]
        movsd xmm6, qword[graph_LCPI77_2]
graph_LBB77_92:
        cmp rax, 2
        ja graph_LBB77_102
        movsd xmm1, qword[rbp + 8*rax - 144]
        movsd xmm3, qword[rbp + 8*rax - 136]
        ucomisd xmm1, xmm3
        jae graph_LBB77_97
        movapd xmm2, xmm3
        subsd xmm2, xmm1
        divsd xmm2, xmm0
        movapd xmm4, xmm3
        subsd xmm4, xmm2
        ucomisd xmm4, xmm3
        jne graph_LBB77_95
        jnp graph_LBB77_97
graph_LBB77_95:
        movapd xmm4, xmm1
        subsd xmm4, xmm3
        andpd xmm4, xmm5
        ucomisd xmm6, xmm4
        ja graph_LBB77_97
        addsd xmm2, xmm1
        add rax, 2
        ucomisd xmm2, xmm1
        jne graph_LBB77_92
        jp graph_LBB77_92
graph_LBB77_97:
        lea rdi, [diagnostic]
        lea rsi, [er_invalid_graph_size]
        call strcpy
        jmp graph_LBB77_98
graph_LBB77_102:
        lea rax, [normalized]
        sub esi, eax
        add rsi, r15
        lea edi, [rsi + 1]
        mov rbx, rsi
        call malloc
        test rax, rax
        je graph_LBB77_182
        mov r15d, ebx
        lea rsi, [normalized]
        mov qword[rbp - 48], rax
        mov rdi, qword[rbp - 48]
        mov rdx, r15
        call memcpy
        mov rdi, qword[rbp - 48]
        mov byte[rdi + r15], 0
        push 1
        pop r9
        xor r8d, r8d
        xor r10d, r10d
        xor r14d, r14d
        xor r11d, r11d
        mov rdx, 4294977024
        mov rsi, rbx
graph_LBB77_104:
        mov r15d, dword[functs_count]
        movsxd r12, r11d
        lea rbx, [rdi + r12]
        mov ecx, r12d
        inc r12d
        xor r13d, r13d
graph_LBB77_105:
        lea eax, [rcx + r13]
        cmp esi, eax
        jbe graph_LBB77_130
        movzx eax, byte[rbx + r13]
        cmp rax, 59
        ja graph_LBB77_113
        jne graph_LBB77_108
        test r14d, r14d
        je graph_LBB77_112
        inc r15d
        mov dword[functs_count], r15d
graph_LBB77_112:
        inc r13
        inc r12d
        xor r14d, r14d
        jmp graph_LBB77_105
graph_LBB77_108:
        bt rdx, rax
        jae graph_LBB77_113
        xor ecx, ecx
        cmp al, 10
        sete cl
        lea r11d, [r11 + r13 + 1]
        cmove r8d, r11d
        add r9d, ecx
        jmp graph_LBB77_104
graph_LBB77_113:
        mov qword[rbp - 72], rcx
        mov dword[rbp - 52], r9d
        mov qword[rbp - 64], r8
        mov qword[rbp - 88], rsi
        cmp r10d, 4
        jne graph_LBB77_123
        cmp al, 61
        jne graph_LBB77_123
        test r14d, r14d
        jne graph_LBB77_123
        call functsSizeChecker
        push 16
        pop rdi
        call malloc
        mov rcx, qword[functs]
        mov edx, dword[functs_count]
        mov qword[rcx + 8*rdx], rax
        mov rax, qword[functs]
        mov rax, qword[rax + 8*rdx]
        test rax, rax
        je graph_LBB77_182
        mov byte[rax], 1
        mov rax, qword[functs]
        mov ecx, dword[functs_count]
        mov r14, qword[rax + 8*rcx]
        movsxd rax, r12d
        add rax, qword[rbp - 48]
        xor r15d, r15d
graph_LBB77_118:
        movzx ecx, byte[rax + r15]
        test ecx, ecx
        je graph_LBB77_121
        cmp ecx, 59
        je graph_LBB77_121
        inc r15
        jmp graph_LBB77_118
graph_LBB77_123:
        mov r12, r11
        mov dword[rbp - 80], r10d
        add rbx, r13
        mov rdi, rbx
        lea rsi, [rbp - 224]
        call convert
        ucomisd xmm0, qword[graph_LCPI77_3]
        jne graph_LBB77_128
        jnp graph_LBB77_124
graph_LBB77_128:
        ucomisd xmm0, qword[graph_LCPI77_4]
        mov r8, qword[rbp - 64]
        mov r9d, dword[rbp - 52]
        jne graph_LBB77_137
        jnp graph_LBB77_129
graph_LBB77_137:
        mov r11d, dword[rbp - 224]
        mov r10d, dword[rbp - 80]
        cmp r10d, 3
        mov rdi, qword[rbp - 48]
        jg graph_LBB77_155
        lea rax, [grx1]
        test r10d, r10d
        movapd xmm2, dqword[graph_LCPI77_1]
        mov rdx, 4294977024
        mov rsi, qword[rbp - 88]
        movsd xmm3, qword[graph_LCPI77_2]
        mov rcx, qword[rbp - 72]
        je graph_LBB77_153
        cmp r10d, 3
        je graph_LBB77_143
        cmp r10d, 2
        je graph_LBB77_152
        cmp r10d, 1
        jne graph_LBB77_154
        lea rax, [grx2]
        jmp graph_LBB77_153
graph_LBB77_155:
        test r14d, r14d
        je graph_LBB77_156
        mov rax, qword[functs]
        mov ecx, r15d
        mov r15, qword[rax + 8*rcx]
        mov esi, dword[r15 + 16]
        mov ecx, dword[r15 + 20]
        lea rbx, [r15 + 20]
        lea edx, [rcx + 1]
        cmp esi, edx
        jbe graph_LBB77_160
        mov rax, qword[r15 + 8]
        mov rsi, qword[rbp - 88]
        jmp graph_LBB77_165
graph_LBB77_121:
        lea rax, [r15 + 1]
        mov r12, rax
        mov edi, eax
        call malloc
        mov qword[r14 + 8], rax
        test rax, rax
        je graph_LBB77_182
        lea rsi, [rbx + r13]
        inc rsi
        mov ebx, r15d
        mov rdi, rax
        mov rdx, rbx
        call strncpy
        mov rax, qword[r14 + 8]
        mov byte[rax + rbx], 0
        push 4
        pop r10
        push 2
        pop r14
        mov rdx, 4294977024
        mov rsi, qword[rbp - 88]
        mov rdi, qword[rbp - 48]
        mov r8, qword[rbp - 64]
        mov r9d, dword[rbp - 52]
        mov rcx, qword[rbp - 72]
        mov r11, r12
        jmp graph_LBB77_166
graph_LBB77_156:
        movsd qword[rbp - 96], xmm0
        mov qword[rbp - 104], r11
        call functsSizeChecker
        push 24
        pop rdi
        call malloc
        mov rcx, qword[functs]
        mov edx, dword[functs_count]
        mov qword[rcx + 8*rdx], rax
        mov rax, qword[functs]
        mov rax, qword[rax + 8*rdx]
        test rax, rax
        je graph_LBB77_182
        mov byte[rax], 0
        mov rax, qword[functs]
        mov ecx, dword[functs_count]
        mov rdx, qword[rax + 8*rcx]
        and qword[rdx + 8], 0
        mov r15, qword[rax + 8*rcx]
        and qword[r15 + 16], 0
        lea rbx, [r15 + 20]
        push 1
        pop r14
        jmp graph_LBB77_161
graph_LBB77_160:
        movsd qword[rbp - 96], xmm0
        mov qword[rbp - 104], r11
        test esi, esi
        je graph_LBB77_161
        add esi, esi
        mov dword[r15 + 16], esi
        mov rdi, qword[r15 + 8]
        shl rsi, 3
        call realloc
        jmp graph_LBB77_163
graph_LBB77_161:
        mov dword[r15 + 16], 16
        mov edi, 128
        call malloc
graph_LBB77_163:
        mov qword[r15 + 8], rax
        test rax, rax
        mov rsi, qword[rbp - 88]
        mov rdi, qword[rbp - 48]
        mov r8, qword[rbp - 64]
        mov r9d, dword[rbp - 52]
        mov r10d, dword[rbp - 80]
        mov r11, qword[rbp - 104]
        movsd xmm0, qword[rbp - 96]
        je graph_LBB77_182
        mov ecx, dword[rbx]
        lea edx, [rcx + 1]
graph_LBB77_165:
        mov dword[rbx], edx
        mov ecx, ecx
        movsd qword[rax + 8*rcx], xmm0
        mov rdx, 4294977024
        mov rcx, qword[rbp - 72]
        jmp graph_LBB77_166
graph_LBB77_143:
        movsd qword[gry2], xmm0
        movsd xmm4, qword[grx1]
        movsd xmm1, qword[grx2]
        ucomisd xmm4, xmm1
        ja graph_LBB77_147
        subsd xmm4, xmm1
        andpd xmm4, xmm2
        ucomisd xmm3, xmm4
        ja graph_LBB77_147
        movsd xmm1, qword[gry1]
        ucomisd xmm1, xmm0
        ja graph_LBB77_147
        subsd xmm1, xmm0
        andpd xmm1, xmm2
        ucomisd xmm3, xmm1
        jbe graph_LBB77_154
        jmp graph_LBB77_147
graph_LBB77_152:
        lea rax, [gry1]
graph_LBB77_153:
        movsd qword[rax], xmm0
graph_LBB77_154:
        inc r10d
graph_LBB77_166:
        add r13d, r11d
        add r13d, ecx
        mov r11d, r13d
        jmp graph_LBB77_104
graph_LBB77_25:
        add r13, r15
        mov rdi, r13
        jmp graph_LBB77_75
graph_LBB77_124:
        sub r12d, dword[rbp - 64]
        lea ecx, [r12 + r13]
        inc ecx
        lea rdi, [debuf]
        lea rsi, [er_wrong_syntax]
        mov edx, dword[rbp - 52]
        xor eax, eax
        call sprintf
        mov rdi, qword[lasterror_text]
        test rdi, rdi
        je graph_LBB77_126
        call free
graph_LBB77_126:
        lea rdi, [debuf]
        call strlen
        lea rdi, [rax + 1]
        call malloc
        mov qword[lasterror_text], rax
        test rax, rax
        je graph_LBB77_182
        lea rsi, [debuf]
        mov rdi, rax
        call strcpy
        mov dword[lasterror_color], -1862336512
        mov rdi, qword[rbp - 48]
        call free
        call freeMemoryForGraphs
        jmp graph_LBB77_151
graph_LBB77_129:
        mov rdi, qword[rbp - 48]
graph_LBB77_130:
        call free
        mov ebx, dword[functs_count]
        test r14d, r14d
        je graph_LBB77_132
        inc ebx
        mov dword[functs_count], ebx
graph_LBB77_132:
        xor r12d, r12d
        lea r14, [pointsCompare]
        push 16
        pop r15
graph_LBB77_133:
        mov eax, ebx
        cmp r12, rax
        jae graph_LBB77_134
        mov rax, qword[functs]
        mov rax, qword[rax + 8*r12]
        cmp byte[rax], 0
        jne graph_LBB77_169
        mov esi, dword[rax + 20]
        shr esi, 1
        mov dword[rax + 20], esi
        mov rdi, qword[rax + 8]
        mov rdx, r15
        mov rcx, r14
        call qsort
        mov ebx, dword[functs_count]
graph_LBB77_169:
        inc r12
        jmp graph_LBB77_133
graph_LBB77_134:
        lea rdi, [edit_path]
        call strlen
        lea r15d, [rax + 9]
        cmp ebx, 1
        jne graph_LBB77_171
        mov r14, rax
        mov rax, qword[functs]
        mov rax, qword[rax]
        cmp byte[rax], 0
        je graph_LBB77_136
        mov rdi, qword[rax + 8]
        call strlen
        lea r15d, [r14 + rax]
        add r15d, 22
        jmp graph_LBB77_173
graph_LBB77_171:
        lea r14, [debuf]
        lea rsi, [graph_L_str_9]
        mov rdi, r14
        mov edx, ebx
        xor eax, eax
        call sprintf
        mov rdi, r14
        jmp graph_LBB77_172
graph_LBB77_136:
        mov edx, dword[rax + 20]
        lea rbx, [debuf]
        lea rsi, [graph_L_str_8]
        mov rdi, rbx
        xor eax, eax
        call sprintf
        mov rdi, rbx
graph_LBB77_172:
        call strlen
        add r15d, eax
graph_LBB77_173:
        mov rbx, qword[full_head]
        cmp r15d, dword[full_head_size]
        jle graph_LBB77_175
        mov rdi, rbx
        call free
        mov dword[full_head_size], r15d
        movsxd rdi, r15d
        call malloc
        mov rbx, rax
        mov qword[full_head], rax
        test rax, rax
        je graph_LBB77_182
graph_LBB77_175:
        lea rsi, [STR_PROGRAM_TITLENAME]
        mov rdi, rbx
        call strcpy
        lea rdi, [rbx + 5]
        lea rsi, [graph_L_str_10]
        call strcpy
        lea rdi, [rbx + 8]
        lea r14, [edit_path]
        mov rsi, r14
        call strcpy
        mov rdi, r14
        call strlen
        add rbx, rax
        add rbx, 8
        cmp dword[functs_count], 1
        jne graph_LBB77_178
        mov rax, qword[functs]
        mov rax, qword[rax]
        cmp byte[rax], 0
        je graph_LBB77_178
        lea rsi, [f_str]
        mov rdi, rbx
        call strcpy
        add rbx, 13
        mov rax, qword[functs]
        mov rax, qword[rax]
        mov rsi, qword[rax + 8]
        jmp graph_LBB77_179
graph_LBB77_178:
        lea rsi, [debuf]
graph_LBB77_179:
        mov rdi, rbx
        call strcpy
        mov rdi, qword[lasterror_text]
        push 1
        pop rbx
        test rdi, rdi
        je graph_LBB77_181
        call free
        and qword[lasterror_text], 0
        jmp graph_LBB77_181
graph_LBB77_147:
        mov rdi, qword[lasterror_text]
        test rdi, rdi
        je graph_LBB77_149
        call free
graph_LBB77_149:
        push 71
        pop rdi
        call malloc
        mov qword[lasterror_text], rax
        test rax, rax
        je graph_LBB77_182
        lea rsi, [er_invalid_graph_size]
        mov rdi, rax
        call strcpy
        mov dword[lasterror_color], -1862336512
        mov rdi, qword[rbp - 48]
        call free
        jmp graph_LBB77_151
graph_LBB77_63:
        add r14, r12
graph_LBB77_61:
        mov rdi, r14
graph_LBB77_75:
        call syntax_at
graph_LBB77_98:
        mov rdi, qword[lasterror_text]
        test rdi, rdi
        je graph_LBB77_100
        call free
graph_LBB77_100:
        push 20
        pop rdi
        call malloc
        mov qword[lasterror_text], rax
        test rax, rax
        je graph_LBB77_182
        lea rsi, [er_file_not_found]
        mov rdi, rax
        call strcpy
        mov dword[lasterror_color], -1879048192
graph_LBB77_151:
        xor ebx, ebx
graph_LBB77_181:
        mov eax, ebx
        add rsp, 184
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
graph_LBB77_74:
        mov rdi, rdx
        jmp graph_LBB77_75
graph_LBB77_182:
        push 3
        pop rdi
        call exit
graph_LBB77_34:
        mov rdi, qword[rbp - 64]
        jmp graph_LBB77_75
strcpy:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov rbx, rsi
        mov r14, rdi
        mov rdi, rsi
        call strlen
        lea rdx, [rax + 1]
        mov rdi, r14
        mov rsi, rbx
        pop rbx
        pop r14
        pop rbp
        jmp memcpy
strncpy:
        push rbp
        mov rbp, rsp
        mov rax, rdi
        xor ecx, ecx
graph_LBB79_1:
        cmp rdx, rcx
        je graph_LBB79_2
        mov dil, byte[rsi]
        cmp dil, 1
        sbb rsi, -1
        mov byte[rax + rcx], dil
        inc rcx
        jmp graph_LBB79_1
graph_LBB79_2:
        pop rbp
        ret
qsort:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 56
        mov qword[rbp - 96], rcx
        mov r14, rdx
        mov rbx, rsi
        mov r12, rdi
        mov rax, rdx
        neg rax
        mov qword[rbp - 48], rax
        mov qword[rbp - 56], rsi
graph_LBB80_1:
        cmp rbx, 2
        jb graph_LBB80_11
        shr rbx, 1
        mov rax, qword[rbp - 48]
        imul rax, rbx
        mov qword[rbp - 88], rax
        mov rax, r14
        imul rax, rbx
        mov qword[rbp - 80], rax
        mov r15, r12
        mov rax, rbx
graph_LBB80_3:
        mov qword[rbp - 72], r15
        mov rsi, rax
        mov qword[rbp - 64], rax
        cmp rax, qword[rbp - 56]
        jae graph_LBB80_1
graph_LBB80_5:
        mov r13, rsi
        sub r13, rbx
        jb graph_LBB80_10
        mov rdi, r13
        imul rdi, r14
        add rdi, r12
        imul rsi, r14
        add rsi, r12
        call qword[rbp - 96]
        test eax, eax
        jle graph_LBB80_10
        mov rax, qword[rbp - 80]
        add rax, r15
        xor ecx, ecx
graph_LBB80_8:
        cmp r14, rcx
        je graph_LBB80_4
        mov dl, byte[r15 + rcx]
        mov sil, byte[rax + rcx]
        mov byte[r15 + rcx], sil
        mov byte[rax + rcx], dl
        inc rcx
        jmp graph_LBB80_8
graph_LBB80_4:
        add r15, qword[rbp - 88]
        mov rsi, r13
        jmp graph_LBB80_5
graph_LBB80_10:
        mov rax, qword[rbp - 64]
        inc rax
        mov r15, qword[rbp - 72]
        add r15, r14
        jmp graph_LBB80_3
graph_LBB80_11:
        add rsp, 56
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
        align 8
graph_LCPI81_0:
        dq 0x4024000000000000
graph_LCPI81_1:
        dq 0x4034000000000000
graph_LCPI81_2:
        dq 0x4081e00000000000
graph_LCPI81_3:
        dq 0x4077400000000000
draw_window:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        sub rsp, 32
        mov rbx, qword[full_head]
        mov rdi, rbx
        call strlen
        cmp rax, 63
        push 63
        pop rcx
        cmovb rcx, rax
        xor r14d, r14d
        push 13
        pop rdi
        push 35
        pop rsi
        mov rdx, rbx
        xor r8d, r8d
        call native_call
        xor edi, edi
        xor esi, esi
        mov edx, 592
        mov ecx, 442
        mov r8d, 16777215
        call _ksys_draw_bar
        mov dword[mybox+8], 392
        mov eax, 512
        sub eax, dword[mybox+4]
        mov dword[mybox], eax
        cmp dword[functs_count], 0
        je graph_LBB81_1
        movsd xmm4, qword[grx1]
        movsd xmm5, qword[gry1]
        movsd xmm6, qword[grx2]
        movsd xmm7, qword[gry2]
        movsd xmm0, qword[graph_LCPI81_0]
        movsd xmm1, qword[graph_LCPI81_1]
        movsd xmm2, qword[graph_LCPI81_2]
        movsd xmm3, qword[graph_LCPI81_3]
        movsd qword[rbp - 48], xmm4
        movsd qword[rbp - 40], xmm5
        movsd qword[rbp - 32], xmm6
        movsd qword[rbp - 24], xmm7
        call drawAxis
graph_LBB81_5:
        mov dword[calcFunct_idx], r14d
        cmp r14d, dword[functs_count]
        jae graph_LBB81_2
        movsd xmm0, qword[graph_LCPI81_0]
        movsd xmm1, qword[graph_LCPI81_1]
        movsd xmm2, qword[graph_LCPI81_2]
        movsd xmm3, qword[graph_LCPI81_3]
        movsd xmm4, qword[rbp - 48]
        movsd xmm5, qword[rbp - 40]
        movsd xmm6, qword[rbp - 32]
        movsd xmm7, qword[rbp - 24]
        mov edi, 16711680
        call drawFunction
        mov r14d, dword[calcFunct_idx]
        inc r14d
        jmp graph_LBB81_5
graph_LBB81_1:
        lea rbx, [empty_text]
        mov rdi, rbx
        call strlen
        shl rax, 3
        mov esi, 592
        sub rsi, rax
        shr rsi, 1
        push 52
        pop rcx
        mov rdi, rbx
        mov edx, 196
        mov r8d, -1879048192
        call _ksys_draw_text
graph_LBB81_2:
        mov ebx, dword[mybox+8]
        add ebx, 4
        lea r14, [str_filename]
        mov rdi, r14
        call strlen
        push 15
        pop rsi
        mov rdi, r14
        mov edx, ebx
        mov ecx, eax
        mov r8d, -1879048192
        call _ksys_draw_text
        call edit_box_draw
        mov ebx, dword[mybox+8]
        push 50
        pop rdx
        push 21
        pop rcx
        mov edi, 522
        mov esi, ebx
        mov r8d, 7368816
        call _ksys_draw_bar
        inc ebx
        push 48
        pop rdx
        push 19
        pop rcx
        mov edi, 523
        mov esi, ebx
        mov r8d, 12632256
        call _ksys_draw_bar
        mov edx, dword[mybox+8]
        add edx, 4
        lea rdi, [str_editfile]
        mov esi, 532
        xor ecx, ecx
        mov r8d, -1879048192
        call _ksys_draw_text
        cmp qword[lasterror_text], 0
        je graph_LBB81_7
        push 10
        pop rbx
        push 20
        pop rcx
        mov edi, ebx
        mov esi, ebx
        mov edx, 200
        mov r8d, 16777215
        call _ksys_draw_bar
        mov r14, qword[lasterror_text]
        mov rdi, r14
        call strlen
        mov r8d, dword[lasterror_color]
        mov rdi, r14
        mov esi, ebx
        mov edx, ebx
        mov ecx, eax
        add rsp, 32
        pop rbx
        pop r14
        pop rbp
        jmp _ksys_draw_text
graph_LBB81_7:
        add rsp, 32
        pop rbx
        pop r14
        pop rbp
        ret
edit_box_draw:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov r9d, dword[mybox]
        lea eax, [r9 - 8]
        push 8
        pop rcx
        cdq
        idiv ecx
        mov ebx, eax
        mov eax, dword[mybox+56]
        mov esi, dword[mybox+60]
        cmp eax, esi
        mov ecx, esi
        cmovb ecx, eax
        lea edx, [rcx + rbx]
        cmp eax, esi
        jb graph_LBB82_2
        cmp eax, edx
        jbe graph_LBB82_3
graph_LBB82_2:
        mov esi, eax
        sub esi, ebx
        cmp eax, edx
        cmova ecx, esi
        mov dword[mybox+60], ecx
graph_LBB82_3:
        cmp dword[mybox+52], ebx
        jae graph_LBB82_5
        and dword[mybox+60], 0
graph_LBB82_5:
        mov edi, dword[mybox+4]
        mov esi, dword[mybox+8]
        mov r8d, dword[mybox+24]
        push 21
        pop rcx
        mov edx, r9d
        call _ksys_draw_bar
        mov edi, dword[mybox+4]
        inc edi
        mov esi, dword[mybox+8]
        inc esi
        mov edx, dword[mybox]
        add edx, -2
        mov r8d, dword[mybox+12]
        push 19
        pop rcx
        call _ksys_draw_bar
        mov edi, dword[mybox+60]
        add rdi, qword[mybox+40]
        mov esi, dword[mybox+4]
        add esi, 4
        mov edx, dword[mybox+8]
        add edx, 3
        mov r8d, dword[mybox+28]
        mov ecx, ebx
        call text
        mov eax, dword[mybox+4]
        mov ecx, dword[mybox+56]
        sub ecx, dword[mybox+60]
        lea edi, [rax + 8*rcx]
        add edi, 4
        mov esi, dword[mybox+8]
        add esi, 3
        push 1
        pop rdx
        push 16
        pop rcx
        xor r8d, r8d
        add rsp, 8
        pop rbx
        pop rbp
        jmp _ksys_draw_bar
_ksys_draw_bar:
        push rbp
        mov rbp, rsp
        xor eax, eax
        test esi, esi
        mov r9d, 0
        cmovg r9d, esi
        add ecx, esi
        mov esi, 442
        cmp ecx, esi
        cmovge ecx, esi
        test edi, edi
        cmovg eax, edi
        add edx, edi
        mov esi, 592
        cmp edx, esi
        cmovge edx, esi
        movsxd rdx, edx
        movsxd rcx, ecx
        imul rsi, r9, 2368
        lea rdi, [rsi + 4*rax]
        lea rsi, [frame]
        add rsi, rdi
graph_LBB83_1:
        mov rdi, rsi
        mov r10, rax
        cmp r9, rcx
        jl graph_LBB83_2
        jmp graph_LBB83_5
graph_LBB83_4:
        mov dword[rdi], r8d
        inc r10
        add rdi, 4
graph_LBB83_2:
        cmp r10, rdx
        jl graph_LBB83_4
        inc r9
        add rsi, 2368
        jmp graph_LBB83_1
graph_LBB83_5:
        pop rbp
        ret
consoleInit:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        lea rbx, [STR_PROGRAM_TITLENAME]
        mov rdi, rbx
        call con_set_title
        xor edi, edi
        xor esi, esi
        mov edx, 592
        mov ecx, 442
        mov r8d, 16777215
        call _ksys_draw_bar
        mov dword[console_x], 16
        mov dword[console_y], 24
        mov rdi, rbx
        add rsp, 8
        pop rbx
        pop rbp
        jmp con_set_title
con_set_title:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
        call strlen
        push 13
        pop rdi
        push 35
        pop rsi
        mov rdx, rbx
        mov rcx, rax
        xor r8d, r8d
        add rsp, 8
        pop rbx
        pop rbp
        jmp native_call
consoleExit:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov edi, 592
        mov esi, 442
        call present
        push 15
        pop rbx
        push 1
        pop r14
        push -1
        pop r15
graph_LBB86_1:
        mov rdi, rbx
        mov rsi, r14
        mov rdx, r15
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test al, 1
        je graph_LBB86_1
        call key_event
        test ax, ax
        js graph_LBB86_1
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
main:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov rbx, rsi
        mov r14d, edi
        mov dword[full_head_size], 6
        push 6
        pop rdi
        call malloc
        mov qword[full_head], rax
        test rax, rax
        je graph_LBB87_1
        lea rsi, [STR_PROGRAM_TITLENAME]
        mov rdi, rax
        call strcpy
        cmp r14d, 2
        jne graph_LBB87_8
        mov r14, qword[rbx + 8]
        lea rsi, [graph_L_str_13]
        mov rdi, r14
        call strcmp
        test eax, eax
        je graph_LBB87_5
        lea rsi, [graph_L_str_14]
        mov rdi, r14
        call strcmp
        test eax, eax
        jne graph_LBB87_12
graph_LBB87_5:
        call consoleInit
        mov rsi, qword[rbx]
        lea rdi, [STR_MSG_HELP_USAGE]
        xor ebx, ebx
        xor eax, eax
        call printf
        lea r14, [STR_MSG_HELP]
        xor r15d, r15d
graph_LBB87_6:
        cmp r15, 24
        je graph_LBB87_10
        mov rdi, qword[r15 + r14]
        call puts
        add r15, 8
        jmp graph_LBB87_6
graph_LBB87_1:
        push 3
        pop rbx
        jmp graph_LBB87_11
graph_LBB87_8:
        jle graph_LBB87_13
        call consoleInit
        mov rsi, qword[rbx]
        lea rdi, [STR_MSG_HELP_USAGE]
        xor eax, eax
        call printf
        push 1
        pop rbx
graph_LBB87_10:
        call consoleExit
graph_LBB87_11:
        mov eax, ebx
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
graph_LBB87_12:
        lea rbx, [edit_path]
        mov rdi, rbx
        mov rsi, r14
        call strcpy
        mov rdi, rbx
        call strlen
        mov dword[mybox+56], eax
        mov dword[mybox+52], eax
        call load_points3
graph_LBB87_13:
        push 13
        pop rdi
        push 72
        pop rsi
        push 1
        pop rdx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        push 15
        pop rbx
        push -1
        pop r14
        mov r15, -9223372036854775792
        push 3
        pop r12
graph_LBB87_14:
        cmp byte[first_draw], 0
        je graph_LBB87_15
        mov edi, 592
        mov esi, 442
        call present
graph_LBB87_17:
        mov esi, 2067
        mov rdi, rbx
        mov rdx, r14
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, r15
        jne graph_LBB87_22
        mov r13, rax
        test r13b, 1
        jne graph_LBB87_19
        test r13b, 2
        jne graph_LBB87_24
graph_LBB87_29:
        shr r13d, 11
        and r13d, 1
        mov ecx, r13d
        jmp graph_LBB87_30
graph_LBB87_19:
        call key_event
        mov word[key], ax
        mov ecx, r12d
        test ax, ax
        js graph_LBB87_30
        jmp graph_LBB87_20
graph_LBB87_24:
        call click_event
        mov edx, eax
        sar edx, 16
        sub edx, dword[mybox+8]
        mov ecx, r12d
        cmp edx, 20
        jbe graph_LBB87_25
graph_LBB87_30:
        cmp ecx, 1
        jne graph_LBB87_17
        jmp graph_LBB87_31
graph_LBB87_25:
        movzx ecx, ax
        lea eax, [rcx - 522]
        cmp eax, 50
        jb graph_LBB87_63
        mov edx, dword[mybox+4]
        mov eax, ecx
        sub eax, edx
        jl graph_LBB87_29
        add edx, dword[mybox]
        cmp ecx, edx
        jge graph_LBB87_29
        cdq
        push 8
        pop rcx
        idiv ecx
        add eax, dword[mybox+60]
        mov ecx, dword[mybox+52]
        cmp ecx, eax
        cmovb eax, ecx
        mov dword[mybox+56], eax
        mov byte[replacement], 0
        call edit_box_draw
        mov edi, 592
        mov esi, 442
        call present
        jmp graph_LBB87_29
graph_LBB87_15:
        mov byte[first_draw], 1
graph_LBB87_31:
        call draw_window
        jmp graph_LBB87_14
graph_LBB87_20:
        shr eax, 8
        and eax, 127
        cmp eax, 63
        je graph_LBB87_32
        cmp eax, 1
        jne graph_LBB87_33
        jmp graph_LBB87_22
graph_LBB87_32:
        mov byte[key], 13
graph_LBB87_33:
        movzx esi, word[key]
        movzx edi, sil
        cmp di, 13
        jne graph_LBB87_36
        call load_points3
        test eax, eax
        jne graph_LBB87_31
        mov rdi, qword[full_head]
        lea rsi, [STR_PROGRAM_TITLENAME]
        call strcpy
        jmp graph_LBB87_31
graph_LBB87_36:
        movzx r8d, si
        shr r8d, 8
        mov eax, dword[mybox+52]
        cmp r8b, 71
        je graph_LBB87_37
        mov ecx, dword[mybox+56]
        cmp r8d, 75
        je graph_LBB87_61
        cmp r8d, 77
        je graph_LBB87_42
        cmp r8d, 79
        jne graph_LBB87_43
        mov ecx, eax
        jmp graph_LBB87_62
graph_LBB87_63:
        cmp byte[edit_path], 0
        je graph_LBB87_14
        push 10
        pop rdi
        push 26
        pop rsi
        lea rdx, [graph_L_str_15]
        lea rcx, [edit_path]
        xor r8d, r8d
        call native_call
        test rax, rax
        jns graph_LBB87_14
        lea rdi, [er_file_not_found]
        push 70
        pop rsi
        mov edx, 196
        xor ecx, ecx
        mov r8d, -1879048192
        call text
        jmp graph_LBB87_14
graph_LBB87_61:
        sub ecx, 1
        mov edx, 0
        cmovb ecx, edx
        jmp graph_LBB87_62
graph_LBB87_42:
        cmp ecx, eax
        adc ecx, 0
        jmp graph_LBB87_62
graph_LBB87_37:
        xor ecx, ecx
graph_LBB87_62:
        mov dword[mybox+52], eax
        mov dword[mybox+56], ecx
        mov byte[replacement], 0
        call edit_box_draw
        jmp graph_LBB87_14
graph_LBB87_43:
        mov rdx, qword[mybox+40]
        cmp r8w, 83
        je graph_LBB87_45
        cmp di, 8
        je graph_LBB87_45
        movzx edi, di
        add edi, -32
        cmp di, 94
        ja graph_LBB87_14
        cmp byte[replacement], 1
        jne graph_LBB87_56
        mov byte[rdx], 0
        xor ecx, ecx
        xor eax, eax
graph_LBB87_56:
        cmp eax, dword[mybox+32]
        je graph_LBB87_14
        inc eax
        mov edi, ecx
        mov r8, rax
graph_LBB87_58:
        cmp r8, rdi
        jbe graph_LBB87_59
        lea r9, [r8 - 1]
        mov r10d, r9d
        mov r10b, byte[rdx + r10]
        mov byte[rdx + r8], r10b
        mov r8, r9
        jmp graph_LBB87_58
graph_LBB87_45:
        cmp di, 8
        jne graph_LBB87_48
        test ecx, ecx
        je graph_LBB87_14
        dec ecx
graph_LBB87_48:
        cmp ecx, eax
        jae graph_LBB87_62
        mov esi, ecx
graph_LBB87_50:
        cmp rax, rsi
        je graph_LBB87_51
        mov dil, byte[rdx + rsi + 1]
        mov byte[rdx + rsi], dil
        inc rsi
        jmp graph_LBB87_50
graph_LBB87_51:
        dec eax
        jmp graph_LBB87_62
graph_LBB87_59:
        inc ecx
        mov byte[rdx + rdi], sil
        jmp graph_LBB87_62
graph_LBB87_22:
        xor edi, edi
        call exit
printf:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        sub rsp, 240
        mov rbx, rdi
        lea rdi, [rbp - 272]
        mov qword[rdi + 8], rsi
        mov qword[rdi + 16], rdx
        mov qword[rdi + 24], rcx
        mov qword[rdi + 32], r8
        mov qword[rdi + 40], r9
        test al, al
        je graph_LBB88_14
        movaps dqword[rbp - 224], xmm0
        movaps dqword[rbp - 208], xmm1
        movaps dqword[rbp - 192], xmm2
        movaps dqword[rbp - 176], xmm3
        movaps dqword[rbp - 160], xmm4
        movaps dqword[rbp - 144], xmm5
        movaps dqword[rbp - 128], xmm6
        movaps dqword[rbp - 112], xmm7
graph_LBB88_14:
        mov qword[rbp - 48], rdi
        lea rax, [rbp + 16]
        mov qword[rbp - 56], rax
        mov rax, 206158430216
        mov qword[rbp - 64], rax
        xor r12d, r12d
        push 31
        pop rax
graph_LBB88_1:
        movzx ecx, byte[rbx + r12]
        test ecx, ecx
        je graph_LBB88_5
        cmp ecx, 37
        je graph_LBB88_5
        cmp r12, 31
        je graph_LBB88_6
        mov byte[rbp + r12 - 96], cl
        inc r12
        jmp graph_LBB88_1
graph_LBB88_5:
        mov rax, r12
graph_LBB88_6:
        mov eax, eax
        mov byte[rbp + rax - 96], 0
        lea rdi, [rbp - 96]
        call output
        mov r14d, eax
        cmp byte[rbx + r12], 37
        jne graph_LBB88_12
        cmp byte[rbx + r12 + 1], 115
        jne graph_LBB88_12
        mov ecx, dword[rbp - 64]
        cmp rcx, 40
        ja graph_LBB88_10
        mov rax, rcx
        add rax, qword[rbp - 48]
        add ecx, 8
        mov dword[rbp - 64], ecx
        jmp graph_LBB88_11
graph_LBB88_10:
        mov rax, qword[rbp - 56]
        lea rcx, [rax + 8]
        mov qword[rbp - 56], rcx
graph_LBB88_11:
        mov rdi, qword[rax]
        call output
        mov r15d, eax
        lea rdi, [rbx + r12]
        add rdi, 2
        call output
        add r14d, eax
        add r14d, r15d
graph_LBB88_12:
        mov eax, r14d
        add rsp, 240
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
puts:
        push rbp
        mov rbp, rsp
        call output
        lea rdi, [graph_L_str_12]
        pop rbp
        jmp output
memset:
        push rbp
        mov rbp, rsp
        mov rax, rdi
        xor ecx, ecx
graph_LBB90_1:
        cmp rdx, rcx
        je graph_LBB90_2
        mov byte[rax + rcx], sil
        inc rcx
        jmp graph_LBB90_1
graph_LBB90_2:
        pop rbp
        ret
memcpy:
        push rbp
        mov rbp, rsp
        mov rax, rdi
        xor ecx, ecx
graph_LBB91_1:
        cmp rdx, rcx
        je graph_LBB91_2
        mov dil, byte[rsi + rcx]
        mov byte[rax + rcx], dil
        inc rcx
        jmp graph_LBB91_1
graph_LBB91_2:
        pop rbp
        ret
decimal:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov ebx, esi
        push 10
        pop r14
        cmp esi, 10
        jb graph_LBB92_2
        mov eax, ebx
        xor edx, edx
        div r14d
        mov esi, eax
        call decimal
        mov rdi, rax
graph_LBB92_2:
        mov eax, ebx
        xor edx, edx
        div r14d
        or dl, 48
        mov byte[rdi], dl
        inc rdi
        mov rax, rdi
        pop rbx
        pop r14
        pop rbp
        ret
strchr:
        push rbp
        mov rbp, rsp
        dec rdi
graph_LBB93_1:
        movsx ecx, byte[rdi + 1]
        inc rdi
        test ecx, ecx
        je graph_LBB93_3
        cmp ecx, esi
        jne graph_LBB93_1
graph_LBB93_3:
        xor eax, eax
        cmp ecx, esi
        cmove rax, rdi
        pop rbp
        ret
output:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov r14, rdi
        xor ebx, ebx
        push 16
        pop r13
        push 32
        pop r15
graph_LBB94_1:
        movzx eax, byte[r14 + rbx]
        cmp eax, 10
        je graph_LBB94_4
        test eax, eax
        je graph_LBB94_11
        mov esi, dword[console_x]
        cmp esi, 585
        jl graph_LBB94_5
graph_LBB94_4:
        mov dword[console_x], 16
        add dword[console_y], 18
        mov esi, r13d
graph_LBB94_5:
        cmp eax, 9
        je graph_LBB94_6
        cmp eax, 10
        je graph_LBB94_10
        lea r12, [r14 + rbx]
        mov edx, dword[console_y]
        mov rdi, r12
        push 1
        pop rcx
        mov r8d, -1879048192
        call text
        cmp byte[r12], 9
        mov esi, dword[console_x]
        push 8
        pop rax
        cmove eax, r15d
        jmp graph_LBB94_9
graph_LBB94_6:
        mov eax, r15d
graph_LBB94_9:
        add esi, eax
        mov dword[console_x], esi
graph_LBB94_10:
        inc rbx
        jmp graph_LBB94_1
graph_LBB94_11:
        mov eax, ebx
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
graph_start:
        push rbp
        mov rbp, rsp
        push rbx
        sub rsp, 24
        mov rbx, rdi
        lea rax, [graph_L_str_16]
        mov qword[rbp - 32], rax
        mov qword[rbp - 24], rdi
        and qword[rbp - 16], 0
        cmp byte[rdi], 34
        jne graph_LBB95_4
        mov rdi, rbx
        call strlen
        cmp rax, 2
        jb graph_LBB95_4
        cmp byte[rbx + rax - 1], 34
        jne graph_LBB95_4
        mov byte[rbx + rax - 1], 0
        inc rbx
        mov qword[rbp - 24], rbx
graph_LBB95_4:
        mov rdi, rbx
        call strlen
        cmp rax, 255
        jbe graph_LBB95_6
        push 1
        pop rax
        jmp graph_LBB95_7
graph_LBB95_6:
        cmp byte[rbx], 1
        push 2
        pop rdi
        sbb edi, 0
        lea rsi, [rbp - 32]
        call main
graph_LBB95_7:
        add rsp, 24
        pop rbx
        pop rbp
        ret
syntax_at:
        push rbp
        mov rbp, rsp
        lea rax, [raw]
        push 1
        pop rsi
        mov edx, esi
        mov ecx, esi
graph_LBB96_1:
        cmp rax, rdi
        jae graph_LBB96_3
        inc ecx
        xor r8d, r8d
        cmp byte[rax], 10
        sete r8b
        cmove ecx, esi
        add edx, r8d
        inc rax
        jmp graph_LBB96_1
graph_LBB96_3:
        lea rdi, [diagnostic]
        lea rsi, [er_wrong_syntax]
        xor eax, eax
        pop rbp
        jmp sprintf
number_end:
        push rbp
        mov rbp, rsp
        mov rax, rdi
        lea rcx, [rdi - 1]
graph_LBB97_1:
        movzx edx, byte[rcx + 1]
        inc rcx
        lea esi, [rdx - 58]
        cmp sil, -11
        ja graph_LBB97_1
        or edx, 2
        cmp edx, 46
        jne graph_LBB97_4
graph_LBB97_3:
        mov dl, byte[rcx + 1]
        inc rcx
        add dl, -58
        cmp dl, -11
        ja graph_LBB97_3
graph_LBB97_4:
        mov rdx, rcx
        sub rdx, rax
        cmp rdx, 80
        cmovb rax, rcx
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
        sub rsp, 24
        mov ebx, r8d
        mov qword[rbp - 48], rcx
        mov r14d, edx
        mov r12d, esi
        mov qword[rbp - 64], rdi
        mov eax, r8d
        and eax, 268435456
        mov r15d, eax
        shr r15d, 27
        push 9
        pop rcx
        push 16
        pop r13
        test eax, eax
        cmove r13d, ecx
        jne graph_LBB98_2
        lea rax, [font6]
        jmp graph_LBB98_3
graph_LBB98_2:
        call glyphs
graph_LBB98_3:
        mov qword[rbp - 56], rax
        add r15, 6
        cmp dword[rbp - 48], 0
        jne graph_LBB98_5
        mov rdi, qword[rbp - 64]
        call strlen
        mov qword[rbp - 48], rax
graph_LBB98_5:
        and ebx, 16777215
        movsxd rdx, r14d
        movsxd rax, r12d
        mov ecx, r13d
        imul rdx, rdx, 2368
        lea rsi, [rdx + 4*rax]
        lea rdx, [frame]
        add rdx, rsi
        lea esi, [4*r15]
        mov edi, eax
        xor r8d, r8d
graph_LBB98_6:
        cmp r8d, dword[rbp - 48]
        je graph_LBB98_20
        mov r9d, r8d
        mov r10, qword[rbp - 64]
        movzx r9d, byte[r10 + r9]
        test r9, r9
        je graph_LBB98_20
        cmp rax, 592
        jge graph_LBB98_20
        imul r9, rcx
        add r9, qword[rbp - 56]
        mov r10, rdx
        xor r11d, r11d
graph_LBB98_10:
        cmp r11, rcx
        je graph_LBB98_11
        lea r13d, [r11 + r14]
        cmp r13d, 441
        ja graph_LBB98_19
        xor r13d, r13d
graph_LBB98_14:
        cmp r15, r13
        je graph_LBB98_19
        lea r12d, [rdi + r13]
        cmp r12d, 591
        ja graph_LBB98_18
        movzx r12d, byte[r9 + r11]
        bt r12d, r13d
        jae graph_LBB98_18
        mov dword[r10 + 4*r13], ebx
graph_LBB98_18:
        inc r13
        jmp graph_LBB98_14
graph_LBB98_19:
        inc r11
        add r10, 2368
        jmp graph_LBB98_10
graph_LBB98_11:
        inc r8d
        add rax, r15
        add rdx, rsi
        add rdi, r15
        jmp graph_LBB98_6
graph_LBB98_20:
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
graph_L_str:
        db 43,45,42,94,47,37,61,59,40,41,44,62,60,0
STR_PROGRAM_TITLENAME:
        db 71,114,97,112,104,0
        align 16
empty_text:
        db 78,111,32,102,117,110,99,116,105,111,110,32,108,111,97,100,101,100,46,32,84,121,112,101,32,102,105,108,101,32,110,97,109,101,32,97,110,100,32,112,114,101,115,115,32,69,110,116,101,114,46,32,0
        align 16
er_file_not_found:
        db 67,111,117,108,100,110,39,116,32,111,112,101,110,32,102,105,108,101,46,0
        align 16
er_wrong_syntax:
        db 83,121,110,116,97,120,32,101,114,114,111,114,32,105,110,32,102,105,108,101,58,32,97,116,32,108,105,110,101,32,37,100,44,32,97,116,32,98,121,116,101,32,37,100,46,0
        align 16
er_invalid_graph_size:
        db 73,110,118,97,108,105,100,32,103,114,97,112,104,32,115,105,122,101,32,40,108,111,111,107,32,97,116,32,112,97,115,115,101,100,32,120,49,44,120,50,44,121,49,44,121,50,32,103,114,97,112,104,39,115,32,98,111,114,100,101,114,32,99,111,111,114,100,115,41,46,0
str_filename:
        db 70,105,108,101,110,97,109,101,58,0
str_editfile:
        db 69,100,105,116,0
f_str:
        db 46,32,70,117,110,99,116,105,111,110,32,121,61,0
        align 16
STR_ERR_CONSOLEINIT:
        db 85,110,97,98,108,101,32,116,111,32,105,110,105,116,105,97,108,105,122,101,32,99,111,110,115,111,108,101,46,0
        align 16
STR_MSG_HELP_USAGE:
        db 85,115,97,103,101,58,32,37,115,32,91,79,80,84,73,79,78,93,32,91,70,73,76,69,78,65,77,69,93,46,46,46,10,0
graph_L_str_1:
        db 68,114,97,119,115,32,97,32,103,114,97,112,104,32,98,121,32,99,97,108,99,117,108,97,116,105,110,103,32,109,97,116,104,101,109,97,116,105,99,97,108,32,102,117,110,99,116,105,111,110,32,111,114,32,117,115,105,110,103,32,108,105,115,116,32,111,102,32,112,111,105,110,116,115,46,10,10,0
graph_L_str_2:
        db 9,45,45,104,101,108,112,9,9,100,105,115,112,108,97,121,32,116,104,105,115,32,104,101,108,112,32,97,110,100,32,101,120,105,116,10,10,0
graph_L_str_3:
        db 89,111,117,32,99,97,110,32,112,114,111,118,105,100,101,32,112,97,116,104,32,116,111,32,102,105,108,101,32,105,102,32,121,111,117,32,119,97,110,116,32,105,116,32,116,111,32,98,101,32,111,112,101,110,101,100,32,105,109,109,101,100,105,97,116,101,108,121,46,10,0
graph_L_str_4:
        db 40,37,46,50,102,44,32,37,46,50,102,41,37,99,0
graph_L_str_5:
        db 37,46,50,102,37,99,0
graph_L_str_8:
        db 46,32,78,117,109,98,101,114,32,111,102,32,112,111,105,110,116,115,58,32,37,117,46,0
graph_L_str_9:
        db 46,32,70,117,110,99,116,105,111,110,115,32,108,111,97,100,101,100,58,32,37,117,46,0
graph_L_str_10:
        db 32,45,32,0
graph_L_str_12:
        db 10,0
graph_L_str_13:
        db 45,45,104,101,108,112,0
graph_L_str_14:
        db 45,104,0
graph_L_str_15:
        db 47,115,121,115,47,100,101,118,101,108,111,112,47,99,101,100,105,116,0
graph_L_str_16:
        db 103,114,97,112,104,0
graph_L_str_17:
        db 43,45,42,47,37,94,0
align 16
graph_initial:
        align 16
        functions = graph_rw + ($ - graph_initial)
        db 24 dup 0
        db 115,105,110,0,0,0,0,0,0,0
        db 6 dup 0
        dq sin_p
        db 99,111,115,0,0,0,0,0,0,0
        db 6 dup 0
        dq cos_p
        db 101,120,112,0,0,0,0,0,0,0
        db 6 dup 0
        dq exp_p
        db 115,113,114,116,0,0,0,0,0,0
        db 6 dup 0
        dq sqrt_p
        db 108,111,103,0,0,0,0,0,0,0
        db 6 dup 0
        dq log_p
        db 116,103,0,0,0,0,0,0,0,0
        db 6 dup 0
        dq tan_p
        db 116,97,110,0,0,0,0,0,0,0
        db 6 dup 0
        dq tan_p
        db 99,116,103,0,0,0,0,0,0,0
        db 6 dup 0
        dq ctg
        db 99,111,116,0,0,0,0,0,0,0
        db 6 dup 0
        dq ctg
        db 97,114,99,115,105,110,0,0,0,0
        db 6 dup 0
        dq asin_p
        db 97,114,99,99,111,115,0,0,0,0
        db 6 dup 0
        dq acos_p
        db 97,114,99,116,103,0,0,0,0,0
        db 6 dup 0
        dq atan_p
        db 97,114,99,116,97,110,0,0,0,0
        db 6 dup 0
        dq atan_p
        db 97,98,115,0,0,0,0,0,0,0
        db 6 dup 0
        dq fabs_p
        db 115,103,110,0,0,0,0,0,0,0
        db 6 dup 0
        dq sgn
        db 97,114,99,99,116,103,0,0,0,0
        db 6 dup 0
        dq arcctg
        db 97,114,99,99,111,116,0,0,0,0
        db 6 dup 0
        dq arcctg
        db 115,101,99,0,0,0,0,0,0,0
        db 6 dup 0
        dq sec
        db 99,111,115,101,99,0,0,0,0,0
        db 6 dup 0
        dq cosec
        db 108,98,0,0,0,0,0,0,0,0
        db 6 dup 0
        dq log2_p
        db 108,111,103,50,0,0,0,0,0,0
        db 6 dup 0
        dq log2_p
        db 108,103,0,0,0,0,0,0,0,0
        db 6 dup 0
        dq log10_p
        db 108,111,103,49,48,0,0,0,0,0
        db 6 dup 0
        dq log10_p
        db 108,111,103,51,0,0,0,0,0,0
        db 6 dup 0
        dq log3
        db 108,110,0,0,0,0,0,0,0,0
        db 6 dup 0
        dq log_p
        align 8
        delim = graph_rw + ($ - graph_initial)
        dq graph_L_str
        align 16
        STR_MSG_HELP = graph_rw + ($ - graph_initial)
        dq graph_L_str_1
        dq graph_L_str_2
        dq graph_L_str_3
        align 8
        mybox = graph_rw + ($ - graph_initial)
        dd 200
        dd 92
        dd 422
        dd 16777215
        dd 9744078
        dd 0
        dd 8421504
        dd 268435456
        dd 255
        db 4 dup 0
        dq edit_path
        dd 0
        dd 0
        dd 0
        dd 0
graph_initial_end:
align 8
graph_constructors:
graph_constructors_end:
virtual at graph_bss
        align 16
debuf:
        rb 50
        align 8
prog:
        dq 0
        align 8
x_value:
        dq 0x0000000000000000
        align 4
token_type:
        dd 0
        align 16
token:
        rb 80
        align 4
code:
        dd 0
        align 4
SysColor:
        dd 0
        align 4
functs_maxlen:
        dd 0
        align 4
functs_count:
        dd 0
        align 16
edit_path:
        rb 256
        align 8
lasterror_text:
        dq 0
        align 8
grx1:
        dq 0x0000000000000000
        align 8
gry1:
        dq 0x0000000000000000
        align 8
gry2:
        dq 0x0000000000000000
        align 8
grx2:
        dq 0x0000000000000000
        align 8
functs:
        dq 0
        align 4
calcFunct_idx:
        dd 0
        align 4
lasterror_color:
        dd 0
        align 4
full_head_size:
        dd 0
        align 8
full_head:
        dq 0
        align 16
diagnostic:
        rb 96
        align 4
replacement:
        rb 1
        align 16
raw:
        rb 131073
        align 16
normalized:
        rb 262145
        align 2
key:
        rb 2
        align 4
first_draw:
        rb 1
        align 4
console_x:
        rb 4
        align 4
console_y:
        rb 4
align 16
graph_rw:
        rb graph_initial_end - graph_initial
end virtual
