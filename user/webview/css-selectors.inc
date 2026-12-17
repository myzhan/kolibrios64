; Generated native x86-64 assembly.
wv_record_tag:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 88
        mov qword[rbp - 72], rdi
        mov r14d, dword[rdi]
        cmp r14, 8191
        ja wvs_LBB0_83
        mov r9, rdx
        xor edx, edx
wvs_LBB0_2:
        mov r10, rdx
        lea rax, [r9 + rdx]
        mov r15, rax
        cmp rax, rsi
        jbe wvs_LBB0_5
        test r8d, r8d
        setne al
        mov dl, byte[r9 + r10 - 1]
        cmp dl, 47
        sete dil
        cmp dl, 60
        je wvs_LBB0_5
        and al, dil
        lea rdx, [r10 - 1]
        test al, al
        je wvs_LBB0_2
wvs_LBB0_5:
        mov qword[rbp - 88], r10
        mov rax, r10
        neg rax
        cmp rax, 65535
        jg wvs_LBB0_83
        mov rax, qword[rbp - 72]
        mov r13d, dword[rax + 4]
        test r8d, r8d
        mov qword[rbp - 48], r9
        je wvs_LBB0_29
        add rax, 2064
        mov qword[rbp - 64], rax
        xor ebx, ebx
wvs_LBB0_8:
        test r13d, r13d
        je wvs_LBB0_83
        cmp ebx, 63
        ja wvs_LBB0_83
        mov eax, r13d
        shl rax, 5
        mov rdx, qword[rbp - 64]
        lea r12, [rdx + rax]
        mov ecx, dword[rdx + rax]
        mov r14, rsi
        add rcx, rsi
        movzx eax, word[rdx + rax + 4]
        mov rdx, rcx
        sub rdx, rax
        mov rdi, r15
        mov rsi, r9
        push 1
        pop r8
        call sel_equal
        test eax, eax
        jne wvs_LBB0_11
        movzx r13d, word[r12 + 6]
        inc ebx
        mov r9, qword[rbp - 48]
        mov rsi, r14
        jmp wvs_LBB0_8
wvs_LBB0_29:
        mov qword[rbp - 112], rcx
        mov qword[rbp - 104], r14
        test r13d, r13d
        mov qword[rbp - 120], rsi
        je wvs_LBB0_30
        mov qword[rbp - 64], r13
        mov r14, r13
        shl r14, 5
        mov rax, qword[rbp - 72]
        mov r12d, dword[rax + r14 + 2064]
        add r12, rsi
        movzx eax, word[rax + r14 + 2068]
        mov r13, r12
        sub r13, rax
        lea rdx, [wvs_L_str]
        lea rcx, [wvs_L_str+2]
        push 1
        pop r8
        mov rdi, r15
        mov rsi, r9
        call sel_equal
        mov r9, qword[rbp - 48]
        test eax, eax
        mov rbx, qword[rbp - 88]
        jne wvs_LBB0_35
        lea rdx, [wvs_L_str_1]
        lea rcx, [wvs_L_str_1+1]
        push 1
        pop r8
        mov rdi, r15
        mov rsi, r9
        call sel_equal
        mov r9, qword[rbp - 48]
        test eax, eax
        jne wvs_LBB0_35
        lea rdx, [wvs_L_str_2]
        lea rcx, [wvs_L_str_2+6]
        push 1
        pop r8
        mov rdi, r15
        mov rsi, r9
        call sel_equal
        mov r9, qword[rbp - 48]
        test eax, eax
        jne wvs_LBB0_35
        lea rdx, [wvs_L_str_3]
        lea rcx, [wvs_L_str_3+2]
        push 1
        pop r8
        mov rdi, r15
        mov rsi, r9
        call sel_equal
        mov r9, qword[rbp - 48]
        test eax, eax
        je wvs_LBB0_36
wvs_LBB0_35:
        push 1
        pop r8
        mov rdi, r15
        mov rsi, r9
        mov rdx, r13
        mov rcx, r12
        call sel_equal
        mov r9, qword[rbp - 48]
        test eax, eax
        jne wvs_LBB0_41
wvs_LBB0_36:
        mov qword[rbp - 96], r12
        lea rdx, [wvs_L_str_4]
        lea rcx, [wvs_L_str_4+2]
        push 1
        pop r8
        mov rdi, r15
        mov rsi, r9
        call sel_equal
        test eax, eax
        jne wvs_LBB0_39
        lea rdx, [wvs_L_str_5]
        lea rcx, [wvs_L_str_5+2]
        push 1
        pop r8
        mov rdi, r15
        mov rsi, qword[rbp - 48]
        call sel_equal
        test eax, eax
        je wvs_LBB0_38
wvs_LBB0_39:
        lea rdx, [wvs_L_str_4]
        lea rcx, [wvs_L_str_4+2]
        push 1
        pop r8
        mov r12, r13
        mov rdi, r13
        mov r13, qword[rbp - 96]
        mov rsi, r13
        call sel_equal
        test eax, eax
        mov r9, qword[rbp - 48]
        jne wvs_LBB0_41
        lea rdx, [wvs_L_str_5]
        lea rcx, [wvs_L_str_5+2]
        push 1
        pop r8
        mov rdi, r12
        mov rsi, r13
        call sel_equal
        mov r9, qword[rbp - 48]
        test eax, eax
        je wvs_LBB0_42
wvs_LBB0_41:
        mov rax, qword[rbp - 72]
        add rax, 2064
        movzx eax, word[rax + r14 + 6]
        mov qword[rbp - 64], rax
        jmp wvs_LBB0_42
wvs_LBB0_11:
        mov byte[r12 + 30], 1
        mov r8, qword[rbp - 48]
        mov rax, r8
        sub rax, r14
        mov rcx, qword[rbp - 88]
        add rax, rcx
        cmp rax, 2
        jl wvs_LBB0_28
        cmp word[r12 + 10], 0
        jne wvs_LBB0_28
        mov eax, dword[r12 + 20]
        add rax, r14
        inc rax
        lea rdx, [r8 + rcx]
        add rcx, r8
        add rcx, -2
wvs_LBB0_14:
        mov rsi, rdx
        sub rsi, rax
        lea rdi, [rsi - 2]
        cmp rdi, 7
        jl wvs_LBB0_26
        cmp byte[rax], 60
        jne wvs_LBB0_26
        cmp byte[rax + 1], 33
        jne wvs_LBB0_26
        cmp byte[rax + 2], 45
        jne wvs_LBB0_26
        cmp byte[rax + 3], 45
        jne wvs_LBB0_26
        add rax, 4
        add rsi, -6
wvs_LBB0_20:
        cmp rsi, 3
        jl wvs_LBB0_26
        cmp byte[rax], 45
        jne wvs_LBB0_24
        cmp byte[rax + 1], 45
        jne wvs_LBB0_24
        cmp byte[rax + 2], 62
        je wvs_LBB0_25
wvs_LBB0_24:
        inc rax
        dec rsi
        jmp wvs_LBB0_20
wvs_LBB0_25:
        add rax, 3
        jmp wvs_LBB0_14
wvs_LBB0_26:
        cmp rcx, rax
        jne wvs_LBB0_28
        or byte[r12 + 31], 8
wvs_LBB0_28:
        mov rbx, qword[rbp - 72]
        mov eax, dword[rbx + 8]
        lea ecx, [rax + 1]
        mov dword[rbx + 8], ecx
        sub r8d, r14d
        mov dword[rbx + 8*rax + 264240], r8d
        mov dword[rbx + 8*rax + 264244], r13d
        movzx r14d, word[r12 + 6]
        jmp wvs_LBB0_82
wvs_LBB0_30:
        mov qword[rbp - 64], 0
        mov rbx, qword[rbp - 88]
wvs_LBB0_42:
        mov rcx, qword[rbp - 72]
        lea rax, [rcx + 2064]
        mov qword[rbp - 88], rax
        mov r14, qword[rbp - 104]
        inc r14
        mov dword[rcx], r14d
        mov rax, r14
        shl rax, 5
        lea r12, [rcx + rax]
        add r12, 2064
        mov eax, r9d
        mov rcx, qword[rbp - 120]
        sub eax, ecx
        mov dword[r12], eax
        mov rsi, qword[rbp - 112]
        mov eax, esi
        sub eax, ecx
        mov dword[r12 + 20], eax
        mov byte[r12 + 30], 0
        and word[r12 + 28], 0
        lea rdx, [wvs_L_str_6]
        lea rcx, [wvs_L_str_6+5]
        mov rdi, r9
        call sel_attr
        test rax, rax
        setne byte[rbp - 49]
        setne byte[r12 + 31]
        je wvs_LBB0_45
        mov rdi, rax
        mov rsi, rdx
        call sel_has_table
        test eax, eax
        je wvs_LBB0_45
        mov rax, qword[rbp - 72]
        mov dword[rax + 12], 1
wvs_LBB0_45:
        neg ebx
        mov word[r12 + 4], bx
        mov rdi, qword[rbp - 64]
        mov word[r12 + 6], di
        mov eax, edi
        shl rax, 5
        mov r8, qword[rbp - 88]
        movzx ecx, word[r8 + rax + 10]
        inc ecx
        mov word[r8 + rax + 10], cx
        mov word[r12 + 8], cx
        and word[r12 + 26], 0
        and word[r12 + 10], 0
        movzx ecx, word[r8 + rax + 26]
        mov word[r12 + 24], cx
        mov word[r8 + rax + 26], r14w
        mov rax, r15
        mov ebx, edi
        mov r9, qword[rbp - 48]
wvs_LBB0_46:
        cmp rax, r9
        jae wvs_LBB0_47
        imul ecx, ebx, 33
        movzx edx, byte[rax]
        lea esi, [rdx - 65]
        lea ebx, [rdx + 32]
        cmp sil, 26
        cmovae ebx, edx
        add ebx, ecx
        inc rax
        jmp wvs_LBB0_46
wvs_LBB0_47:
        mov qword[rbp - 96], r12
        mov qword[rbp - 104], r14
        and ebx, 1023
        mov rax, qword[rbp - 72]
        movzx r13d, word[rax + 2*rbx + 16]
        mov word[rbp - 74], r13w
wvs_LBB0_48:
        test r13w, r13w
        je wvs_LBB0_53
        movzx r14d, r13w
        mov eax, r14d
        shl eax, 5
        lea r12, [r8 + rax]
        movzx eax, word[r8 + rax + 6]
        cmp edi, eax
        jne wvs_LBB0_52
        mov esi, dword[r12]
        add rsi, qword[rbp - 120]
        movzx eax, word[r12 + 4]
        mov rdi, rsi
        sub rdi, rax
        mov rdx, r15
        mov rcx, r9
        push 1
        pop r8
        call sel_equal
        mov r8, qword[rbp - 88]
        mov rdi, qword[rbp - 64]
        mov r9, qword[rbp - 48]
        test eax, eax
        jne wvs_LBB0_51
wvs_LBB0_52:
        movzx r13d, word[r12 + 18]
        jmp wvs_LBB0_48
wvs_LBB0_53:
        mov r12, qword[rbp - 96]
        and word[r12 + 16], 0
        movzx eax, word[rbp - 74]
        mov word[r12 + 18], ax
        mov rax, qword[rbp - 72]
        mov rcx, qword[rbp - 104]
        mov word[rax + 2*rbx + 16], cx
        mov rbx, rax
        mov r14, rcx
        mov r13d, ecx
        jmp wvs_LBB0_54
wvs_LBB0_51:
        mov rbx, qword[rbp - 72]
        mov r12, qword[rbp - 96]
wvs_LBB0_54:
        mov word[r12 + 12], r13w
        shl r14, 5
        movzx eax, word[r8 + r14 + 16]
        inc eax
        mov word[r8 + r14 + 16], ax
        mov word[r12 + 14], ax
        mov rax, qword[rbp - 112]
        cmp rax, r9
        mov r14, qword[rbp - 104]
        jbe wvs_LBB0_56
        cmp byte[rax - 1], 47
        je wvs_LBB0_75
wvs_LBB0_56:
        lea rdx, [wvs_L_str_7]
        lea rcx, [wvs_L_str_7+3]
        push 1
        pop r8
        mov rdi, r15
        mov rsi, r9
        call sel_equal
        mov r9, qword[rbp - 48]
        test eax, eax
        jne wvs_LBB0_75
        lea rdx, [wvs_L_str_8]
        lea rcx, [wvs_L_str_8+2]
        push 1
        pop r8
        mov rdi, r15
        mov rsi, r9
        call sel_equal
        mov r9, qword[rbp - 48]
        test eax, eax
        jne wvs_LBB0_75
        lea rdx, [wvs_L_str_9]
        lea rcx, [wvs_L_str_9+2]
        push 1
        pop r8
        mov rdi, r15
        mov rsi, r9
        call sel_equal
        mov r9, qword[rbp - 48]
        test eax, eax
        jne wvs_LBB0_75
        lea rdx, [wvs_L_str_10]
        lea rcx, [wvs_L_str_10+5]
        push 1
        pop r8
        mov rdi, r15
        mov rsi, r9
        call sel_equal
        mov r9, qword[rbp - 48]
        test eax, eax
        jne wvs_LBB0_75
        lea rdx, [wvs_L_str_11]
        lea rcx, [wvs_L_str_11+4]
        push 1
        pop r8
        mov rdi, r15
        mov rsi, r9
        call sel_equal
        mov r9, qword[rbp - 48]
        test eax, eax
        jne wvs_LBB0_75
        lea rdx, [wvs_L_str_12]
        lea rcx, [wvs_L_str_12+4]
        push 1
        pop r8
        mov rdi, r15
        mov rsi, r9
        call sel_equal
        mov r9, qword[rbp - 48]
        test eax, eax
        jne wvs_LBB0_75
        lea rdx, [wvs_L_str_13]
        lea rcx, [wvs_L_str_13+4]
        push 1
        pop r8
        mov rdi, r15
        mov rsi, r9
        call sel_equal
        mov r9, qword[rbp - 48]
        test eax, eax
        jne wvs_LBB0_75
        lea rdx, [wvs_L_str_14]
        lea rcx, [wvs_L_str_14+4]
        push 1
        pop r8
        mov rdi, r15
        mov rsi, r9
        call sel_equal
        mov r9, qword[rbp - 48]
        test eax, eax
        jne wvs_LBB0_75
        lea rdx, [wvs_L_str_15]
        lea rcx, [wvs_L_str_15+5]
        push 1
        pop r8
        mov rdi, r15
        mov rsi, r9
        call sel_equal
        mov r9, qword[rbp - 48]
        test eax, eax
        jne wvs_LBB0_75
        lea rdx, [wvs_L_str_16]
        lea rcx, [wvs_L_str_16+3]
        push 1
        pop r8
        mov rdi, r15
        mov rsi, r9
        call sel_equal
        mov r9, qword[rbp - 48]
        test eax, eax
        jne wvs_LBB0_75
        lea rdx, [wvs_L_str_17]
        lea rcx, [wvs_L_str_17+5]
        push 1
        pop r8
        mov rdi, r15
        mov rsi, r9
        call sel_equal
        mov r9, qword[rbp - 48]
        test eax, eax
        jne wvs_LBB0_75
        lea rdx, [wvs_L_str_18]
        lea rcx, [wvs_L_str_18+6]
        push 1
        pop r8
        mov rdi, r15
        mov rsi, r9
        call sel_equal
        mov r9, qword[rbp - 48]
        test eax, eax
        jne wvs_LBB0_75
        lea rdx, [wvs_L_str_19]
        lea rcx, [wvs_L_str_19+5]
        push 1
        pop r8
        mov rdi, r15
        mov rsi, r9
        call sel_equal
        mov r9, qword[rbp - 48]
        test eax, eax
        jne wvs_LBB0_75
        lea rdx, [wvs_L_str_20]
        lea rcx, [wvs_L_str_20+3]
        push 1
        pop r8
        mov rdi, r15
        mov rsi, r9
        call sel_equal
        mov r9, qword[rbp - 48]
        test eax, eax
        jne wvs_LBB0_75
        lea rdx, [wvs_L_str_21]
        lea rcx, [wvs_L_str_21+6]
        push 1
        pop r8
        mov rdi, r15
        mov rsi, r9
        call sel_equal
        mov r9, qword[rbp - 48]
        test eax, eax
        jne wvs_LBB0_75
        lea rdx, [wvs_L_str_6]
        lea rcx, [wvs_L_str_6+5]
        push 1
        pop r8
        mov rdi, r15
        mov rsi, r9
        call sel_equal
        mov r9, qword[rbp - 48]
        test eax, eax
        jne wvs_LBB0_75
        lea rdx, [wvs_L_str_22]
        lea rcx, [wvs_L_str_22+5]
        push 1
        pop r8
        mov rdi, r15
        mov rsi, r9
        call sel_equal
        mov r9, qword[rbp - 48]
        test eax, eax
        jne wvs_LBB0_75
        lea rdx, [wvs_L_str_23]
        lea rcx, [wvs_L_str_23+6]
        push 1
        pop r8
        mov rdi, r15
        mov rsi, r9
        call sel_equal
        mov r9, qword[rbp - 48]
        test eax, eax
        jne wvs_LBB0_75
        lea rdx, [wvs_L_str_24]
        lea rcx, [wvs_L_str_24+8]
        push 1
        pop r8
        mov rdi, r15
        mov rsi, r9
        call sel_equal
        mov r9, qword[rbp - 48]
        test eax, eax
        je wvs_LBB0_82
wvs_LBB0_75:
        lea rdx, [wvs_L_str_21]
        lea rcx, [wvs_L_str_21+6]
        push 1
        pop r8
        mov rdi, r15
        mov rsi, r9
        mov r14, r9
        call sel_equal
        test eax, eax
        jne wvs_LBB0_81
        lea rdx, [wvs_L_str_6]
        lea rcx, [wvs_L_str_6+5]
        push 1
        pop r8
        mov rdi, r15
        mov rsi, r14
        call sel_equal
        test eax, eax
        jne wvs_LBB0_81
        lea rdx, [wvs_L_str_22]
        lea rcx, [wvs_L_str_22+5]
        push 1
        pop r8
        mov rdi, r15
        mov rsi, r14
        call sel_equal
        test eax, eax
        jne wvs_LBB0_81
        lea rdx, [wvs_L_str_24]
        lea rcx, [wvs_L_str_24+8]
        push 1
        pop r8
        mov rdi, r15
        mov rsi, r14
        call sel_equal
        test eax, eax
        jne wvs_LBB0_81
        lea rdx, [wvs_L_str_23]
        lea rcx, [wvs_L_str_23+6]
        push 1
        pop r8
        mov rdi, r15
        mov rsi, r14
        call sel_equal
        test eax, eax
        jne wvs_LBB0_81
        mov al, byte[rbp - 49]
        or al, 8
        mov byte[r12 + 31], al
wvs_LBB0_81:
        mov rax, qword[rbp - 64]
        mov r14d, eax
wvs_LBB0_82:
        mov dword[rbx + 4], r14d
wvs_LBB0_83:
        add rsp, 88
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
wvs_LBB0_38:
        mov r9, qword[rbp - 48]
        jmp wvs_LBB0_42
sel_equal:
        xor eax, eax
        test rdi, rdi
        je wvs_LBB1_9
        mov r9, rsi
        sub r9, rdi
        sub rcx, rdx
        cmp r9, rcx
        jne wvs_LBB1_9
        push rbp
        mov rbp, rsp
        push rbx
        push 1
        pop rcx
wvs_LBB1_3:
        cmp rdi, rsi
        jae wvs_LBB1_4
        movzx r10d, byte[rdi]
        inc rdi
        movzx r9d, byte[rdx]
        inc rdx
        cmp r10b, r9b
        je wvs_LBB1_3
        test r8d, r8d
        je wvs_LBB1_8
        lea r11d, [r10 - 65]
        lea ebx, [r10 + 32]
        cmp r11b, 26
        cmovae ebx, r10d
        lea r10d, [r9 - 65]
        lea r11d, [r9 + 32]
        cmp r10b, 26
        cmovae r11d, r9d
        cmp ebx, r11d
        je wvs_LBB1_3
        jmp wvs_LBB1_8
wvs_LBB1_4:
        mov eax, ecx
wvs_LBB1_8:
        pop rbx
        pop rbp
wvs_LBB1_9:
        ret
sel_attr:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 40
        mov qword[rbp - 72], rcx
        mov qword[rbp - 64], rdx
        mov r12, rdi
        lea r15, [rbp - 56]
        mov qword[r15], rdi
        mov qword[r15 + 8], rsi
wvs_LBB2_1:
        cmp r12, rsi
        jae wvs_LBB2_2
        mov rdi, r15
        call sel_space
        mov r12, qword[rbp - 56]
        mov rsi, qword[rbp - 48]
        mov r13, r12
        cmp r12, rsi
        jae wvs_LBB2_8
        movzx eax, byte[r12]
        cmp eax, 61
        je wvs_LBB2_7
        mov r13, r12
        cmp eax, 47
        jne wvs_LBB2_8
wvs_LBB2_7:
        inc r12
        mov qword[rbp - 56], r12
        jmp wvs_LBB2_1
wvs_LBB2_8:
        cmp r13, rsi
        jae wvs_LBB2_13
        mov al, byte[r13]
        cmp al, 33
        jb wvs_LBB2_13
        cmp al, 47
        je wvs_LBB2_13
        movzx eax, al
        cmp eax, 61
        je wvs_LBB2_13
        inc r13
        jmp wvs_LBB2_8
wvs_LBB2_13:
        mov qword[rbp - 56], r13
        mov rdi, r15
        call sel_space
        mov r14, qword[rbp - 56]
        cmp r14, qword[rbp - 48]
        jae wvs_LBB2_14
        cmp byte[r14], 61
        jne wvs_LBB2_14
        inc r14
        mov qword[rbp - 56], r14
        mov rdi, r15
        call sel_space
        mov r14, qword[rbp - 56]
        mov rax, qword[rbp - 48]
        mov rbx, r14
        cmp r14, rax
        jae wvs_LBB2_20
        movzx ecx, byte[r14]
        cmp ecx, 39
        je wvs_LBB2_19
        mov rbx, r14
        cmp ecx, 34
        jne wvs_LBB2_20
wvs_LBB2_19:
        mov rdi, r15
        call sel_quoted
        mov r14, rax
        mov rbx, rdx
        jmp wvs_LBB2_24
wvs_LBB2_20:
        cmp rbx, rax
        jae wvs_LBB2_23
        cmp byte[rbx], 33
        jb wvs_LBB2_23
        inc rbx
        jmp wvs_LBB2_20
wvs_LBB2_14:
        mov rbx, r14
wvs_LBB2_24:
        mov rdi, r12
        mov rsi, r13
        mov rdx, qword[rbp - 64]
        mov rcx, qword[rbp - 72]
        push 1
        pop r8
        call sel_equal
        test eax, eax
        jne wvs_LBB2_3
        mov r12, qword[rbp - 56]
        mov rsi, qword[rbp - 48]
        jmp wvs_LBB2_1
wvs_LBB2_23:
        mov qword[rbp - 56], rbx
        jmp wvs_LBB2_24
wvs_LBB2_2:
        xor r14d, r14d
        xor ebx, ebx
wvs_LBB2_3:
        mov rax, r14
        mov rdx, rbx
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
sel_has_table:
        push rbp
        mov rbp, rsp
        sub rsi, rdi
        add rdi, 4
        push 1
        pop rax
wvs_LBB3_1:
        cmp rsi, 5
        jl wvs_LBB3_2
        movzx ecx, byte[rdi - 4]
        lea edx, [rcx - 65]
        lea r8d, [rcx + 32]
        cmp dl, 26
        cmovae r8d, ecx
        cmp r8d, 116
        jne wvs_LBB3_9
        movzx ecx, byte[rdi - 3]
        lea edx, [rcx - 65]
        lea r8d, [rcx + 32]
        cmp dl, 26
        cmovae r8d, ecx
        cmp r8d, 97
        jne wvs_LBB3_9
        movzx ecx, byte[rdi - 2]
        lea edx, [rcx - 65]
        lea r8d, [rcx + 32]
        cmp dl, 26
        cmovae r8d, ecx
        cmp r8d, 98
        jne wvs_LBB3_9
        movzx ecx, byte[rdi - 1]
        lea edx, [rcx - 65]
        lea r8d, [rcx + 32]
        cmp dl, 26
        cmovae r8d, ecx
        cmp r8d, 108
        jne wvs_LBB3_9
        movzx ecx, byte[rdi]
        lea edx, [rcx - 65]
        lea r8d, [rcx + 32]
        cmp dl, 26
        cmovae r8d, ecx
        cmp r8d, 101
        je wvs_LBB3_3
wvs_LBB3_9:
        inc rdi
        dec rsi
        jmp wvs_LBB3_1
wvs_LBB3_2:
        xor eax, eax
wvs_LBB3_3:
        pop rbp
        ret
wv_checked:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov ebx, edx
        call sel_index
        test rax, rax
        je wvs_LBB4_2
        mov cl, byte[rax + 31]
        and cl, -7
        test ebx, ebx
        setne dl
        shl dl, 2
        or dl, 2
        xor esi, esi
        cmp ebx, 2
        movzx edx, dl
        cmove edx, esi
        or dl, cl
        mov byte[rax + 31], dl
wvs_LBB4_2:
        add rsp, 8
        pop rbx
        pop rbp
        ret
sel_index:
        push rbp
        mov rbp, rsp
        mov ecx, dword[rdi]
        add rdi, 2064
        push 1
        pop rdx
        xor eax, eax
wvs_LBB5_1:
        cmp edx, ecx
        ja wvs_LBB5_4
        lea r8d, [rdx + rcx]
        shr r8d, 1
        mov r9, r8
        shl r9, 5
        mov r10d, dword[rdi + r9]
        cmp r10d, esi
        je wvs_LBB5_3
        jb wvs_LBB5_6
        dec r8d
        mov ecx, r8d
        jmp wvs_LBB5_1
wvs_LBB5_6:
        inc r8d
        mov edx, r8d
        jmp wvs_LBB5_1
wvs_LBB5_3:
        add rdi, r9
        mov rax, rdi
wvs_LBB5_4:
        pop rbp
        ret
wv_selector_rank:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        sub rsp, 24
        mov eax, esi
        add rax, rdi
        xor ecx, ecx
        xor r14d, r14d
        xor r9d, r9d
        xor edx, edx
        xor esi, esi
wvs_LBB6_1:
        lea r8, [rdi + r14]
        cmp r8, rax
        jae wvs_LBB6_17
        movzx r8d, byte[r8]
        test r9d, r9d
        je wvs_LBB6_5
        cmp r9d, r8d
        cmove r9d, ecx
        mov r8d, r9d
        jmp wvs_LBB6_4
wvs_LBB6_5:
        cmp r8d, 34
        je wvs_LBB6_4
        cmp r8d, 39
        je wvs_LBB6_4
        cmp r8d, 40
        jne wvs_LBB6_10
        inc esi
        jmp wvs_LBB6_9
wvs_LBB6_10:
        cmp r8d, 41
        sete r9b
        test esi, esi
        setne r10b
        and r10b, r9b
        cmp r10b, 1
        jne wvs_LBB6_12
        dec esi
        jmp wvs_LBB6_9
wvs_LBB6_12:
        cmp r8d, 91
        jne wvs_LBB6_14
        inc edx
        jmp wvs_LBB6_9
wvs_LBB6_14:
        cmp r8d, 93
        sete r9b
        test edx, edx
        setne r10b
        and r10b, r9b
        cmp r10b, 1
        jne wvs_LBB6_16
        dec edx
wvs_LBB6_9:
        xor r8d, r8d
wvs_LBB6_4:
        inc r14
        mov r9d, r8d
        jmp wvs_LBB6_1
wvs_LBB6_16:
        xor r8d, 44
        or r8d, esi
        or r8d, edx
        mov r8d, 0
        jne wvs_LBB6_4
wvs_LBB6_17:
        mov rax, r14
wvs_LBB6_18:
        mov rdx, rax
        lea rcx, [rdi + rax]
        cmp rcx, rdi
        jbe wvs_LBB6_20
        lea rax, [rdx - 1]
        cmp byte[rdi + rdx - 1], 33
        jb wvs_LBB6_18
wvs_LBB6_20:
        mov r15, -4294967296
        mov qword[rbp - 40], rdi
        mov qword[rbp - 32], rcx
        mov rax, r15
        cmp rdx, 255
        jg wvs_LBB6_22
        lea rbx, [rbp - 40]
        push 6
        pop rcx
        mov rdi, rbx
        xor esi, esi
        xor edx, edx
        call sel_complex
        shl rax, 32
        mov rdi, qword[rbx]
        mov rcx, qword[rbx + 8]
wvs_LBB6_22:
        cmp rdi, rcx
        cmove r15, rax
        mov eax, r14d
        or rax, r15
        add rsp, 24
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
sel_complex:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 312
        mov qword[rbp - 160], rcx
        mov r13, rdx
        mov r12, rsi
        mov r14, rdi
        test rsi, rsi
        je wvs_LBB7_2
        movsxd rax, dword[r12 + 48]
        jmp wvs_LBB7_3
wvs_LBB7_2:
        push -1
        pop rax
wvs_LBB7_3:
        mov qword[rbp - 144], rax
        mov rax, qword[r14]
        mov qword[rbp - 192], rax
        xor ebx, ebx
wvs_LBB7_4:
        cmp rbx, qword[rbp - 144]
        jg wvs_LBB7_6
        mov rdi, r12
        mov esi, ebx
        call sel_html
        test rax, rax
        setne byte[r13 + rbx]
        inc rbx
        jmp wvs_LBB7_4
wvs_LBB7_6:
        mov rax, qword[rbp - 160]
        dec eax
        mov dword[rbp - 148], eax
        push 4
        pop r15
        mov dword[rbp - 108], 0
        mov qword[rbp - 136], r13
        mov qword[rbp - 120], r14
wvs_LBB7_7:
        mov rdi, r14
        call sel_space
        xor ebx, ebx
wvs_LBB7_8:
        mov rax, qword[r14]
        mov rcx, qword[r14 + 8]
wvs_LBB7_9:
        inc ebx
        cmp rax, rcx
        jae wvs_LBB7_193
        mov dl, byte[rax]
        cmp dl, 33
        jb wvs_LBB7_193
        movzx esi, dl
        cmp dl, 62
        ja wvs_LBB7_13
        mov rdi, 4611714605729710080
        bt rdi, rsi
        jb wvs_LBB7_193
wvs_LBB7_13:
        cmp esi, 126
        je wvs_LBB7_193
        cmp dl, 35
        mov dword[rbp - 64], ebx
        je wvs_LBB7_21
        cmp esi, 46
        je wvs_LBB7_22
        cmp esi, 91
        je wvs_LBB7_25
        cmp esi, 58
        je wvs_LBB7_29
        cmp ebx, 1
        jne wvs_LBB7_225
        cmp dl, 42
        jne wvs_LBB7_33
        inc rax
        mov qword[r14], rax
        jmp wvs_LBB7_9
wvs_LBB7_21:
        mov ebx, 65536
        push 2
        jmp wvs_LBB7_23
wvs_LBB7_22:
        mov ebx, 256
        push 1
wvs_LBB7_23:
        pop rcx
        mov r15d, ecx
        inc rax
        mov qword[r14], rax
        jmp wvs_LBB7_34
wvs_LBB7_25:
        inc rax
        mov qword[r14], rax
        mov rdi, r14
        call sel_space
        mov rdi, r14
        call sel_name
        cmp rax, rdx
        je wvs_LBB7_225
        mov rbx, rax
        mov r15, rdx
        mov rdi, r14
        call sel_space
        mov rax, qword[r14]
        mov rcx, qword[r14 + 8]
        mov dword[rbp - 52], 0
        cmp rax, rcx
        jae wvs_LBB7_45
        mov dl, byte[rax]
        cmp dl, 93
        jne wvs_LBB7_41
        mov qword[rbp - 72], r15
        mov qword[rbp - 80], rbx
        inc rax
        mov qword[r14], rax
        mov ebx, 256
        mov cl, 1
        mov qword[rbp - 96], 0
        push 1
        pop rax
        mov dword[rbp - 44], eax
        mov qword[rbp - 88], 0
        mov qword[rbp - 104], 0
        mov dword[rbp - 48], 0
        mov dword[rbp - 52], 0
        jmp wvs_LBB7_63
wvs_LBB7_29:
        inc rax
        mov qword[r14], rax
        mov rdi, r14
        call sel_name
        mov rbx, rax
        mov qword[rbp - 72], rdx
        mov rax, qword[r14]
        cmp rax, qword[r14 + 8]
        mov qword[rbp - 80], rbx
        jae wvs_LBB7_36
        cmp byte[rax], 40
        jne wvs_LBB7_36
        inc rax
        mov qword[r14], rax
        mov rdi, rbx
        mov r13, qword[rbp - 72]
        mov rsi, r13
        lea rdx, [wvs_L_str_30]
        lea rcx, [wvs_L_str_30+11]
        push 1
        pop rbx
        mov r8d, ebx
        call sel_equal
        test eax, eax
        je wvs_LBB7_67
        mov dword[rbp - 128], 0
        mov ebx, r15d
        jmp wvs_LBB7_76
wvs_LBB7_33:
        xor r15d, r15d
        push 1
        pop rbx
wvs_LBB7_34:
        mov rdi, r14
        call sel_name
        mov qword[rbp - 80], rax
        mov qword[rbp - 72], rdx
        cmp rax, rdx
        je wvs_LBB7_225
        mov cl, 1
        mov qword[rbp - 96], 0
        push 1
        pop rax
        mov dword[rbp - 44], eax
        mov qword[rbp - 88], 0
        mov qword[rbp - 104], 0
        mov dword[rbp - 48], 0
        mov dword[rbp - 52], 0
        jmp wvs_LBB7_82
wvs_LBB7_36:
        mov rdi, rbx
        mov r13, qword[rbp - 72]
        mov rsi, r13
        lea rdx, [wvs_L_str_40]
        lea rcx, [wvs_L_str_40+13]
        push 1
        pop r8
        call sel_equal
        mov r14, rbx
        mov ebx, 256
        test eax, eax
        je wvs_LBB7_39
        mov qword[rbp - 96], 0
        push 1
        pop rax
        mov dword[rbp - 44], eax
        mov qword[rbp - 88], 0
        mov qword[rbp - 104], 0
        xor ecx, ecx
wvs_LBB7_38:
        mov dword[rbp - 48], 0
        mov dword[rbp - 52], 0
        jmp wvs_LBB7_82
wvs_LBB7_39:
        mov rdi, r14
        mov rsi, r13
        lea rdx, [wvs_L_str_41]
        lea rcx, [wvs_L_str_41+12]
        push 1
        pop r8
        call sel_equal
        test eax, eax
        je wvs_LBB7_65
        mov qword[rbp - 96], 0
        push 1
        pop rax
        mov dword[rbp - 44], eax
        mov qword[rbp - 88], 0
        mov qword[rbp - 104], 0
        xor ecx, ecx
        mov dword[rbp - 48], 0
        mov dword[rbp - 52], 0
        push 5
        jmp wvs_LBB7_64
wvs_LBB7_41:
        movzx esi, dl
        mov dword[rbp - 52], esi
        and esi, -3
        cmp esi, 124
        je wvs_LBB7_44
        movzx edx, dl
        add edx, -36
        cmp edx, 58
        ja wvs_LBB7_45
        mov rsi, 288230376151711809
        bt rsi, rdx
        jae wvs_LBB7_45
wvs_LBB7_44:
        inc rax
        mov qword[r14], rax
wvs_LBB7_45:
        cmp rax, rcx
        jae wvs_LBB7_225
        cmp byte[rax], 61
        jne wvs_LBB7_225
        inc rax
        mov qword[r14], rax
        mov rdi, r14
        call sel_space
        mov rax, qword[r14]
        cmp rax, qword[r14 + 8]
        jae wvs_LBB7_51
        movzx eax, byte[rax]
        cmp eax, 39
        je wvs_LBB7_50
        cmp eax, 34
        jne wvs_LBB7_51
wvs_LBB7_50:
        mov rdi, r14
        call sel_quoted
        mov r13, rax
        mov qword[rbp - 88], rdx
        jmp wvs_LBB7_52
wvs_LBB7_51:
        mov rdi, r14
        call sel_name
        mov r13, rax
        mov qword[rbp - 88], rdx
        cmp rax, rdx
        je wvs_LBB7_225
wvs_LBB7_52:
        push -1
        pop rax
        test r13, r13
        je wvs_LBB7_226
        mov rdi, r14
        call sel_space
        mov rax, qword[r14]
        mov dword[rbp - 48], 0
        cmp rax, qword[r14 + 8]
        jae wvs_LBB7_60
        movzx ecx, byte[rax]
        push 1
        pop rdx
        cmp ecx, 73
        je wvs_LBB7_59
        cmp ecx, 115
        je wvs_LBB7_58
        cmp ecx, 105
        je wvs_LBB7_59
        cmp ecx, 83
        jne wvs_LBB7_60
wvs_LBB7_58:
        xor edx, edx
wvs_LBB7_59:
        inc rax
        mov qword[r14], rax
        mov dword[rbp - 48], edx
wvs_LBB7_60:
        mov rdi, r14
        call sel_space
        mov rax, qword[r14]
        cmp rax, qword[r14 + 8]
        jae wvs_LBB7_225
        cmp byte[rax], 93
        jne wvs_LBB7_225
        mov qword[rbp - 104], r13
        mov qword[rbp - 72], r15
        mov qword[rbp - 80], rbx
        inc rax
        mov qword[r14], rax
        mov ebx, 256
        mov cl, 1
        mov qword[rbp - 96], 0
        push 1
        pop rax
        mov dword[rbp - 44], eax
wvs_LBB7_63:
        push 3
wvs_LBB7_64:
        pop rax
        mov r15d, eax
wvs_LBB7_82:
        add dword[rbp - 108], ebx
        test cl, cl
        push 12
        pop rcx
        push 6
        pop rax
        cmovne rcx, rax
        mov qword[rbp - 128], rcx
        push 16
        pop rcx
        push 10
        pop rax
        cmovne rcx, rax
        mov qword[rbp - 184], rcx
        push 14
        pop rcx
        push 8
        pop rax
        cmovne rcx, rax
        mov qword[rbp - 176], rcx
        xor r14d, r14d
        mov r13, qword[rbp - 136]
        mov ebx, dword[rbp - 64]
wvs_LBB7_83:
        cmp r14, qword[rbp - 144]
        jg wvs_LBB7_127
        cmp byte[r13 + r14], 0
        je wvs_LBB7_126
        mov rdi, r12
        mov esi, r14d
        call sel_node
        mov rbx, rax
        lea eax, [r15 - 4]
        cmp eax, 3
        jb wvs_LBB7_94
        cmp r15d, 10
        je wvs_LBB7_106
        cmp r15d, 1
        je wvs_LBB7_111
        cmp r15d, 2
        je wvs_LBB7_109
        cmp r15d, 7
        je wvs_LBB7_98
        cmp r15d, 8
        je wvs_LBB7_104
        cmp r15d, 9
        je wvs_LBB7_100
        test r15d, r15d
        jne wvs_LBB7_108
        mov rdi, qword[rbx]
        mov rsi, qword[rbx + 8]
        mov rdx, qword[rbp - 80]
        mov rcx, qword[rbp - 72]
        push 1
        pop r8
        jmp wvs_LBB7_110
wvs_LBB7_94:
        mov rax, qword[rbx + 56]
        xor ecx, ecx
        test rax, rax
        je wvs_LBB7_124
        mov rdx, qword[rbp - 128]
        movzx edx, word[rax + rdx]
        shl edx, 5
        add rdx, qword[r12 + 40]
        mov rsi, qword[rbp - 184]
        movzx edx, word[rsi + rdx + 2064]
        mov rsi, qword[rbp - 176]
        movzx esi, word[rax + rsi]
        mov eax, edx
        sub eax, esi
        inc eax
        cmp r15d, 5
        cmovne eax, esi
        cmp r15d, 6
        mov ebx, dword[rbp - 64]
        jne wvs_LBB7_114
        xor ecx, ecx
        cmp dx, 1
        jmp wvs_LBB7_97
wvs_LBB7_98:
        mov rdi, qword[rbx]
        mov rsi, qword[rbx + 8]
        lea rdx, [wvs_L_str_51]
        lea rcx, [wvs_L_str_51+1]
        push 1
        pop r8
        call sel_equal
        test eax, eax
        je wvs_LBB7_118
        mov rdi, r12
        mov esi, r14d
        call sel_html
        mov rdi, rax
        mov rsi, rdx
        lea rdx, [wvs_L_str_52]
        lea rcx, [wvs_L_str_52+4]
        jmp wvs_LBB7_120
wvs_LBB7_100:
        mov rdi, qword[rbx]
        mov rsi, qword[rbx + 8]
        lea rdx, [wvs_L_str_10]
        lea rcx, [wvs_L_str_10+5]
        push 1
        pop r8
        call sel_equal
        test eax, eax
        je wvs_LBB7_119
        mov rax, qword[rbx + 56]
        test rax, rax
        je wvs_LBB7_103
        movzx ecx, byte[rax + 31]
        test cl, 2
        jne wvs_LBB7_122
wvs_LBB7_103:
        mov rdi, r12
        mov esi, r14d
        call sel_html
        mov rdi, rax
        mov rsi, rdx
        lea rdx, [wvs_L_str_49]
        lea rcx, [wvs_L_str_49+7]
        jmp wvs_LBB7_120
wvs_LBB7_104:
        mov r13, qword[rbx]
        mov rsi, qword[rbx + 8]
        mov rdi, r13
        mov qword[rbp - 168], rsi
        lea rdx, [wvs_L_str_25]
        lea rcx, [wvs_L_str_25+4]
        mov rbx, r12
        push 1
        pop r12
        mov r8d, r12d
        call sel_equal
        mov ecx, r12d
        mov r12, rbx
        test eax, eax
        mov ebx, dword[rbp - 64]
        jne wvs_LBB7_125
        mov rdi, r13
        mov rsi, qword[rbp - 168]
        lea rdx, [wvs_L_str_27]
        lea rcx, [wvs_L_str_27+4]
        push 1
        pop r8
        call sel_equal
        jmp wvs_LBB7_117
wvs_LBB7_106:
        mov rax, qword[rbx + 56]
        test rax, rax
        je wvs_LBB7_118
        movzx ecx, byte[rax + 31]
        shr ecx, 3
        jmp wvs_LBB7_123
wvs_LBB7_108:
        mov rdi, r12
        mov esi, r14d
        call sel_html
        mov rdi, rax
        mov rsi, rdx
        mov rdx, qword[rbp - 80]
        mov rcx, qword[rbp - 72]
        call sel_attr
        mov rdi, rax
        mov rsi, rdx
        mov edx, dword[rbp - 52]
        mov rcx, qword[rbp - 104]
        mov r8, qword[rbp - 88]
        mov r9d, dword[rbp - 48]
        jmp wvs_LBB7_112
wvs_LBB7_109:
        mov rdi, qword[rbx + 16]
        mov rsi, qword[rbx + 24]
        mov rdx, qword[rbp - 80]
        mov rcx, qword[rbp - 72]
        xor r8d, r8d
wvs_LBB7_110:
        call sel_equal
        jmp wvs_LBB7_113
wvs_LBB7_111:
        mov rdi, qword[rbx + 32]
        mov rsi, qword[rbx + 40]
        push 126
        pop rdx
        mov rcx, qword[rbp - 80]
        mov r8, qword[rbp - 72]
        xor r9d, r9d
wvs_LBB7_112:
        call sel_test
wvs_LBB7_113:
        mov ecx, eax
        jmp wvs_LBB7_124
wvs_LBB7_114:
        mov rsi, qword[rbp - 96]
        test esi, esi
        je wvs_LBB7_121
        sub eax, dword[rbp - 44]
        cdq
        idiv esi
        test edx, edx
        jne wvs_LBB7_125
        not eax
        shr eax, 31
wvs_LBB7_117:
        mov ecx, eax
        jmp wvs_LBB7_125
wvs_LBB7_118:
        xor ecx, ecx
        jmp wvs_LBB7_124
wvs_LBB7_119:
        mov rdi, r12
        mov esi, r14d
        call sel_html
        mov rdi, rax
        mov rsi, rdx
        lea rdx, [wvs_L_str_53]
        lea rcx, [wvs_L_str_53+8]
wvs_LBB7_120:
        call sel_attr
        xor ecx, ecx
        test rax, rax
        setne cl
        jmp wvs_LBB7_124
wvs_LBB7_121:
        xor ecx, ecx
        cmp eax, dword[rbp - 44]
wvs_LBB7_97:
        sete cl
        jmp wvs_LBB7_125
wvs_LBB7_122:
        shr ecx, 2
wvs_LBB7_123:
        and ecx, 1
wvs_LBB7_124:
        mov ebx, dword[rbp - 64]
wvs_LBB7_125:
        mov r13, qword[rbp - 136]
        mov byte[r13 + r14], cl
wvs_LBB7_126:
        inc r14
        jmp wvs_LBB7_83
wvs_LBB7_127:
        mov r14, qword[rbp - 120]
        push 4
        pop r15
        jmp wvs_LBB7_8
wvs_LBB7_65:
        mov rdi, r14
        mov rsi, r13
        lea rdx, [wvs_L_str_42]
        lea rcx, [wvs_L_str_42+12]
        push 1
        pop r8
        call sel_equal
        test eax, eax
        je wvs_LBB7_69
        mov qword[rbp - 96], 0
        push 1
        pop rax
        mov dword[rbp - 44], eax
        mov qword[rbp - 88], 0
        mov qword[rbp - 104], 0
        xor ecx, ecx
        mov dword[rbp - 48], 0
        mov dword[rbp - 52], 0
        push 6
        jmp wvs_LBB7_64
wvs_LBB7_67:
        mov rdi, qword[rbp - 80]
        mov rsi, r13
        lea rdx, [wvs_L_str_31]
        lea rcx, [wvs_L_str_31+16]
        mov r8d, ebx
        call sel_equal
        test eax, eax
        je wvs_LBB7_71
        mov dword[rbp - 128], 0
        mov ebx, r15d
        push 5
        pop rax
        mov r15d, eax
        jmp wvs_LBB7_76
wvs_LBB7_69:
        mov rdi, r14
        mov rsi, r13
        lea rdx, [wvs_L_str_43]
        lea rcx, [wvs_L_str_43+11]
        push 1
        pop r8
        call sel_equal
        mov cl, 1
        test eax, eax
        je wvs_LBB7_73
        mov qword[rbp - 96], 0
        push 1
        pop rax
        mov dword[rbp - 44], eax
        mov qword[rbp - 88], 0
        mov qword[rbp - 104], 0
        jmp wvs_LBB7_38
wvs_LBB7_71:
        mov rdi, qword[rbp - 80]
        mov rsi, r13
        lea rdx, [wvs_L_str_32]
        lea rcx, [wvs_L_str_32+9]
        mov r8d, ebx
        call sel_equal
        mov cl, 1
        mov dword[rbp - 128], ecx
        test eax, eax
        je wvs_LBB7_75
        push 5
        pop rax
        mov r15d, eax
        push 4
        pop rbx
        jmp wvs_LBB7_76
wvs_LBB7_73:
        mov rdi, r14
        mov rsi, r13
        lea rdx, [wvs_L_str_44]
        lea rcx, [wvs_L_str_44+10]
        push 1
        pop r8
        call sel_equal
        test eax, eax
        je wvs_LBB7_152
        mov qword[rbp - 96], 0
        push 1
        pop rax
        mov dword[rbp - 44], eax
        mov qword[rbp - 88], 0
        mov qword[rbp - 104], 0
        mov dword[rbp - 48], 0
        mov dword[rbp - 52], 0
        push 5
        jmp wvs_LBB7_179
wvs_LBB7_75:
        mov rdi, qword[rbp - 80]
        mov rsi, r13
        lea rdx, [wvs_L_str_33]
        lea rcx, [wvs_L_str_33+14]
        mov r8d, ebx
        call sel_equal
        push 5
        pop rcx
        mov r15d, ecx
        test eax, eax
        push 4
        pop rbx
        je wvs_LBB7_154
wvs_LBB7_76:
        mov rdi, qword[rbp - 80]
        mov rsi, qword[rbp - 72]
        lea rdx, [wvs_L_str_32]
        lea rcx, [wvs_L_str_32+9]
        push 1
        pop r8
        call sel_equal
        test eax, eax
        cmovne r15d, ebx
        mov rdi, r14
        call sel_space
        mov rax, qword[r14]
        mov rcx, qword[r14 + 8]
        mov qword[rbp - 272], rcx
        mov qword[rbp - 280], rax
        lea rdi, [rbp - 280]
        call sel_name
        mov rbx, rax
        mov rdi, rax
        mov r13, rdx
        mov rsi, rdx
        lea rdx, [wvs_L_str_54]
        lea rcx, [wvs_L_str_54+3]
        push 1
        pop r8
        call sel_equal
        mov dword[rbp - 44], eax
        test eax, eax
        jne wvs_LBB7_78
        mov rdi, rbx
        mov rsi, r13
        lea rdx, [wvs_L_str_55]
        lea rcx, [wvs_L_str_55+4]
        push 1
        pop r8
        call sel_equal
        test eax, eax
        je wvs_LBB7_128
wvs_LBB7_78:
        mov rax, qword[rbp - 280]
        mov rcx, qword[rbp - 272]
        mov qword[r14 + 8], rcx
        mov qword[r14], rax
        push 2
        pop rax
        mov r13d, eax
wvs_LBB7_79:
        mov rdi, r14
        call sel_space
        mov rax, qword[r14]
        cmp rax, qword[r14 + 8]
        jae wvs_LBB7_225
        cmp byte[rax], 41
        jne wvs_LBB7_225
        mov qword[rbp - 96], r13
        inc rax
        mov qword[r14], rax
        mov ebx, 256
        mov qword[rbp - 88], 0
        mov qword[rbp - 104], 0
        mov dword[rbp - 48], 0
        mov dword[rbp - 52], 0
        mov ecx, dword[rbp - 128]
        jmp wvs_LBB7_82
wvs_LBB7_128:
        mov rcx, qword[r14]
        mov rdx, qword[r14 + 8]
        cmp rcx, rdx
        jae wvs_LBB7_133
        movzx esi, byte[rcx]
        push -1
        pop rax
        cmp esi, 45
        je wvs_LBB7_132
        cmp esi, 43
        jne wvs_LBB7_133
        push 1
        pop rax
wvs_LBB7_132:
        inc rcx
        mov qword[r14], rcx
        jmp wvs_LBB7_134
wvs_LBB7_133:
        push 1
        pop rax
wvs_LBB7_134:
        xor esi, esi
        xor r13d, r13d
wvs_LBB7_135:
        cmp rcx, rdx
        jae wvs_LBB7_150
        movzx edi, byte[rcx]
        lea r8d, [rdi - 48]
        cmp r8b, 9
        ja wvs_LBB7_139
        cmp r13d, 100000
        jg wvs_LBB7_225
        imul edi, r13d, 10
        lea r8, [rcx + 1]
        mov qword[r14], r8
        movzx ecx, byte[rcx]
        lea r13d, [rdi + rcx]
        add r13d, -48
        dec esi
        mov rcx, r8
        jmp wvs_LBB7_135
wvs_LBB7_139:
        or edi, 32
        cmp edi, 110
        jne wvs_LBB7_150
        inc rcx
        mov qword[r14], rcx
        test esi, esi
        push 1
        pop rcx
        cmove r13d, ecx
        imul r13d, eax
        mov rdi, r14
        call sel_space
        mov rax, qword[r14]
        mov dword[rbp - 44], 0
        cmp rax, qword[r14 + 8]
        jae wvs_LBB7_79
        movzx ecx, byte[rax]
        cmp ecx, 45
        je wvs_LBB7_143
        cmp ecx, 43
        jne wvs_LBB7_79
wvs_LBB7_143:
        lea rcx, [rax + 1]
        mov qword[r14], rcx
        mov bl, byte[rax]
        mov rdi, r14
        call sel_space
        mov rcx, qword[r14]
        mov rax, qword[r14 + 8]
        cmp rcx, rax
        jae wvs_LBB7_225
        movzx edx, byte[rcx]
        add edx, -58
        cmp edx, -10
        jb wvs_LBB7_225
        xor edx, edx
wvs_LBB7_146:
        cmp rcx, rax
        jae wvs_LBB7_181
        mov sil, byte[rcx]
        add sil, -48
        cmp sil, 9
        ja wvs_LBB7_181
        cmp edx, 100000
        jg wvs_LBB7_225
        imul edx, edx, 10
        lea rsi, [rcx + 1]
        mov qword[r14], rsi
        movzx ecx, byte[rcx]
        add edx, ecx
        add edx, -48
        mov rcx, rsi
        jmp wvs_LBB7_146
wvs_LBB7_150:
        test esi, esi
        je wvs_LBB7_225
        mov ecx, r13d
        imul ecx, eax
        mov dword[rbp - 44], ecx
        xor r13d, r13d
        jmp wvs_LBB7_79
wvs_LBB7_152:
        mov rdi, r14
        mov rsi, r13
        lea rdx, [wvs_L_str_45]
        lea rcx, [wvs_L_str_45+10]
        push 1
        pop r8
        call sel_equal
        test eax, eax
        je wvs_LBB7_176
        mov qword[rbp - 96], 0
        push 1
        pop rax
        mov dword[rbp - 44], eax
        mov qword[rbp - 88], 0
        mov qword[rbp - 104], 0
        mov dword[rbp - 48], 0
        mov dword[rbp - 52], 0
        push 6
        jmp wvs_LBB7_179
wvs_LBB7_154:
        mov r15, qword[rbp - 80]
        mov rdi, r15
        mov r14, qword[rbp - 72]
        mov rsi, r14
        lea rdx, [wvs_L_str_34]
        lea rcx, [wvs_L_str_34+5]
        push 1
        pop rbx
        mov r8d, ebx
        call sel_equal
        mov r13d, eax
        mov rdi, r15
        mov rsi, r14
        lea rdx, [wvs_L_str_35]
        lea rcx, [wvs_L_str_35+3]
        mov r8d, ebx
        call sel_equal
        mov r14d, eax
        mov dword[rbp - 128], r13d
        or r13d, eax
        mov r13, qword[rbp - 136]
        jne wvs_LBB7_158
        mov rdi, r15
        mov rsi, qword[rbp - 72]
        lea rdx, [wvs_L_str_36]
        lea rcx, [wvs_L_str_36+2]
        push 1
        pop r8
        call sel_equal
        test eax, eax
        jne wvs_LBB7_158
        mov rdi, r15
        mov rsi, qword[rbp - 72]
        lea rdx, [wvs_L_str_37]
        lea rcx, [wvs_L_str_37+7]
        push 1
        pop r8
        call sel_equal
        test eax, eax
        jne wvs_LBB7_158
        mov rdi, r15
        mov rsi, qword[rbp - 72]
        lea rdx, [wvs_L_str_38]
        lea rcx, [wvs_L_str_38+11]
        push 1
        pop r8
        call sel_equal
        test eax, eax
        je wvs_LBB7_185
wvs_LBB7_158:
        cmp dword[rbp - 160], 0
        je wvs_LBB7_225
wvs_LBB7_159:
        push -1
        pop rbx
        test r12, r12
        je wvs_LBB7_161
        movsxd rbx, dword[r12 + 48]
wvs_LBB7_161:
        xor eax, eax
wvs_LBB7_162:
        cmp rax, rbx
        jg wvs_LBB7_164
        mov byte[rbp + rax - 280], 0
        inc rax
        jmp wvs_LBB7_162
wvs_LBB7_164:
        xor r15d, r15d
        mov rdi, qword[rbp - 120]
wvs_LBB7_165:
        mov rsi, r12
        lea rdx, [rbp - 352]
        mov ecx, dword[rbp - 148]
        call sel_complex
        test eax, eax
        js wvs_LBB7_225
        xor ecx, ecx
wvs_LBB7_167:
        cmp rcx, rbx
        jg wvs_LBB7_169
        mov dl, byte[rbp + rcx - 352]
        or byte[rbp + rcx - 280], dl
        inc rcx
        jmp wvs_LBB7_167
wvs_LBB7_169:
        cmp eax, r15d
        cmovg r15d, eax
        mov rcx, qword[rbp - 120]
        mov rax, qword[rcx]
        cmp rax, qword[rcx + 8]
        jae wvs_LBB7_225
        movzx ecx, byte[rax]
        cmp ecx, 44
        jne wvs_LBB7_172
        inc rax
        mov rdi, qword[rbp - 120]
        mov qword[rdi], rax
        jmp wvs_LBB7_165
wvs_LBB7_172:
        cmp ecx, 41
        jne wvs_LBB7_225
        inc rax
        mov rcx, qword[rbp - 120]
        mov qword[rcx], rax
        xor eax, eax
wvs_LBB7_174:
        cmp rax, rbx
        jg wvs_LBB7_182
        mov cl, byte[rbp + rax - 280]
        xor cl, r14b
        and byte[r13 + rax], cl
        inc rax
        jmp wvs_LBB7_174
wvs_LBB7_176:
        mov rdi, qword[rbp - 80]
        mov rsi, r13
        lea rdx, [wvs_L_str_11]
        lea rcx, [wvs_L_str_11+4]
        push 1
        pop r8
        call sel_equal
        test eax, eax
        jne wvs_LBB7_178
        mov rdi, qword[rbp - 80]
        mov rsi, r13
        lea rdx, [wvs_L_str_46]
        lea rcx, [wvs_L_str_46+8]
        push 1
        pop r8
        call sel_equal
        test eax, eax
        je wvs_LBB7_183
wvs_LBB7_178:
        mov qword[rbp - 96], 0
        push 1
        pop rax
        mov dword[rbp - 44], eax
        mov qword[rbp - 88], 0
        mov qword[rbp - 104], 0
        mov dword[rbp - 48], 0
        mov dword[rbp - 52], 0
        push 7
wvs_LBB7_179:
        pop rax
        mov r15d, eax
        mov cl, 1
        jmp wvs_LBB7_82
wvs_LBB7_181:
        mov eax, edx
        neg eax
        cmp bl, 45
        cmovne eax, edx
        mov dword[rbp - 44], eax
        jmp wvs_LBB7_79
wvs_LBB7_182:
        cmp dword[rbp - 128], 0
        mov eax, 0
        cmovne r15d, eax
        add dword[rbp - 108], r15d
        mov r14, qword[rbp - 120]
        push 4
        pop r15
        mov ebx, dword[rbp - 64]
        jmp wvs_LBB7_8
wvs_LBB7_183:
        mov rdi, qword[rbp - 80]
        mov rsi, qword[rbp - 72]
        lea rdx, [wvs_L_str_47]
        lea rcx, [wvs_L_str_47+4]
        push 1
        pop r8
        call sel_equal
        test eax, eax
        je wvs_LBB7_187
        mov qword[rbp - 96], 0
        push 1
        pop rax
        mov dword[rbp - 44], eax
        mov qword[rbp - 88], 0
        mov qword[rbp - 104], 0
        mov dword[rbp - 48], 0
        mov dword[rbp - 52], 0
        push 8
        jmp wvs_LBB7_179
wvs_LBB7_185:
        mov rdi, r15
        mov rsi, qword[rbp - 72]
        lea rdx, [wvs_L_str_39]
        lea rcx, [wvs_L_str_39+8]
        push 1
        pop r8
        call sel_equal
        test eax, eax
        je wvs_LBB7_225
        cmp dword[rbp - 160], 0
        mov r13, qword[rbp - 136]
        jne wvs_LBB7_159
        jmp wvs_LBB7_225
wvs_LBB7_187:
        mov rdi, qword[rbp - 80]
        mov rsi, qword[rbp - 72]
        lea rdx, [wvs_L_str_48]
        lea rcx, [wvs_L_str_48+5]
        push 1
        pop r8
        call sel_equal
        test eax, eax
        je wvs_LBB7_189
        mov qword[rbp - 96], 0
        push 1
        pop rax
        mov dword[rbp - 44], eax
        mov qword[rbp - 88], 0
        mov qword[rbp - 104], 0
        mov dword[rbp - 48], 0
        mov dword[rbp - 52], 0
        push 10
        jmp wvs_LBB7_179
wvs_LBB7_189:
        mov rdi, qword[rbp - 80]
        mov rsi, qword[rbp - 72]
        lea rdx, [wvs_L_str_49]
        lea rcx, [wvs_L_str_49+7]
        push 1
        pop r8
        call sel_equal
        test eax, eax
        je wvs_LBB7_191
        mov qword[rbp - 96], 0
        push 1
        pop rax
        mov dword[rbp - 44], eax
        mov qword[rbp - 88], 0
        mov qword[rbp - 104], 0
        mov dword[rbp - 48], 0
        mov dword[rbp - 52], 0
        push 9
        jmp wvs_LBB7_179
wvs_LBB7_191:
        mov rdi, qword[rbp - 80]
        mov rsi, qword[rbp - 72]
        lea rdx, [wvs_L_str_50]
        lea rcx, [wvs_L_str_50+8]
        push 1
        pop r8
        call sel_equal
        test eax, eax
        je wvs_LBB7_225
        mov qword[rbp - 96], 0
        push 1
        pop rax
        mov dword[rbp - 44], eax
        mov qword[rbp - 88], 0
        mov qword[rbp - 104], 0
        mov dword[rbp - 48], 0
        mov dword[rbp - 52], 0
        push 3
        jmp wvs_LBB7_179
wvs_LBB7_193:
        cmp ebx, 1
        je wvs_LBB7_225
        mov rdi, r14
        call sel_space
        mov rax, r14
        mov r14, qword[r14]
        mov rcx, qword[rax + 8]
        cmp r14, rcx
        je wvs_LBB7_227
        movzx eax, byte[r14]
        cmp eax, 41
        je wvs_LBB7_227
        cmp eax, 44
        je wvs_LBB7_227
        cmp r14, rcx
        setb dl
        cmp eax, 43
        sete sil
        test dl, sil
        je wvs_LBB7_213
wvs_LBB7_198:
        lea rax, [r14 + 1]
        mov rcx, qword[rbp - 120]
        mov qword[rcx], rax
        cmp dword[rbp - 160], 0
        je wvs_LBB7_225
        mov al, byte[r14]
        mov byte[rbp - 64], al
        xor ebx, ebx
        push 4
        pop r15
wvs_LBB7_200:
        cmp rbx, qword[rbp - 144]
        jg wvs_LBB7_224
        mov byte[r13 + rbx], 0
        mov rdi, r12
        mov esi, ebx
        call sel_html
        test rax, rax
        je wvs_LBB7_212
        mov rdi, r12
        mov esi, ebx
        call sel_node
        mov rax, qword[rax + 56]
wvs_LBB7_203:
        test rax, rax
        je wvs_LBB7_212
        movzx r13d, word[rax + 24]
        test r13, r13
        je wvs_LBB7_212
        mov rax, qword[r12 + 56]
        mov ecx, dword[rax]
        test ecx, ecx
        je wvs_LBB7_225
        dec ecx
        mov dword[rax], ecx
        mov rax, r12
        mov r12, qword[r12 + 40]
        shl r13d, 5
        push 64
        pop rcx
        lea r8, [rbp - 352]
        mov rdi, r8
        mov rsi, rax
        rep movsb
        mov dword[rbp - 304], ebx
        mov r15, rax
        mov rax, qword[rax]
        mov ecx, dword[r12 + r13 + 2064]
        mov edx, dword[r12 + r13 + 2084]
        add rcx, rax
        add rdx, rax
        mov qword[rbp - 336], rcx
        mov qword[rbp - 328], rdx
        mov rax, qword[rbp - 192]
        mov qword[rbp - 208], rax
        mov qword[rbp - 200], r14
        lea rdi, [rbp - 208]
        mov rsi, r8
        lea rdx, [rbp - 280]
        mov ecx, dword[rbp - 148]
        call sel_complex
        test eax, eax
        js wvs_LBB7_225
        cmp byte[rbp + rbx - 280], 0
        jne wvs_LBB7_210
        cmp byte[rbp - 64], 43
        je wvs_LBB7_211
        lea rax, [r12 + r13]
        add rax, 2064
        mov r12, r15
        push 4
        pop r15
        jmp wvs_LBB7_203
wvs_LBB7_210:
        mov rax, qword[rbp - 136]
        mov byte[rax + rbx], 1
wvs_LBB7_211:
        mov r12, r15
        push 4
        pop r15
wvs_LBB7_212:
        inc rbx
        mov r13, qword[rbp - 136]
        jmp wvs_LBB7_200
wvs_LBB7_213:
        mov r15b, 1
        cmp r14, rcx
        jae wvs_LBB7_217
        cmp eax, 62
        je wvs_LBB7_216
        cmp eax, 126
        je wvs_LBB7_198
        jmp wvs_LBB7_217
wvs_LBB7_216:
        inc r14
        mov rax, qword[rbp - 120]
        mov qword[rax], r14
        xor r15d, r15d
wvs_LBB7_217:
        mov qword[rbp - 64], r12
        xor ebx, ebx
        xor r14d, r14d
wvs_LBB7_218:
        cmp rbx, qword[rbp - 144]
        jg wvs_LBB7_223
        movzx r12d, byte[r13 + rbx]
        test r14d, r14d
        je wvs_LBB7_221
        mov rdi, qword[rbp - 64]
        mov esi, ebx
        call sel_html
        test rax, rax
        setne al
        jmp wvs_LBB7_222
wvs_LBB7_221:
        xor eax, eax
wvs_LBB7_222:
        mov byte[r13 + rbx], al
        test r15b, r15b
        mov eax, 0
        cmove r14d, eax
        or r14d, r12d
        inc rbx
        jmp wvs_LBB7_218
wvs_LBB7_223:
        mov r12, qword[rbp - 64]
        mov r14, qword[rbp - 120]
        push 4
        pop r15
        jmp wvs_LBB7_7
wvs_LBB7_224:
        mov r14, qword[rbp - 120]
        jmp wvs_LBB7_7
wvs_LBB7_225:
        push -1
        pop rax
wvs_LBB7_226:
        add rsp, 312
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
wvs_LBB7_227:
        mov eax, dword[rbp - 108]
        jmp wvs_LBB7_226
wv_select:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 168
        mov qword[rbp - 48], rdx
        cmp r9d, 65
        setae al
        mov r12, r9
        shr r12, 32
        cmp r12d, 257
        setae dl
        xor r13d, r13d
        or dl, al
        je wvs_LBB8_1
wvs_LBB8_7:
        mov eax, r13d
        add rsp, 168
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
wvs_LBB8_1:
        mov r14, rsi
        mov r15, rdi
        lea rdx, [r8 + 1056]
        mov rsi, qword[r8 + 5280]
        lea rax, [rbp - 52]
        mov dword[rax], 8192
        lea r10, [rbp - 136]
        mov qword[r10], rcx
        mov qword[r10 + 8], r8
        mov rcx, qword[r8 + 1040]
        mov rdi, qword[r8 + 1048]
        mov qword[r10 + 16], rcx
        mov qword[r10 + 24], rdi
        mov qword[r10 + 32], rdx
        mov qword[r10 + 40], rsi
        mov ecx, r9d
        and ecx, 127
        shl ecx, 4
        mov rcx, qword[r8 + rcx]
        xor edx, edx
        cmp rcx, qword[r8 + 1040]
        setne dl
        mov ebx, r9d
        add rbx, rdx
        mov dword[r10 + 48], ebx
        and dword[r10 + 52], 0
        mov qword[r10 + 56], rax
        xor r13d, r13d
wvs_LBB8_2:
        sub r12, 1
        jb wvs_LBB8_7
        mov eax, dword[r14]
        add rax, r15
        mov qword[rbp - 72], rax
        mov ecx, dword[r14 + 4]
        add rcx, rax
        mov qword[rbp - 64], rcx
        lea rdi, [rbp - 72]
        lea rsi, [rbp - 136]
        lea rdx, [rbp - 202]
        push 6
        pop rcx
        call sel_complex
        test eax, eax
        js wvs_LBB8_6
        cmp byte[rbp + rbx - 202], 0
        je wvs_LBB8_6
        mov eax, r13d
        inc r13d
        mov rcx, qword[rbp - 48]
        mov qword[rcx + 8*rax], r14
wvs_LBB8_6:
        add r14, 28
        jmp wvs_LBB8_2
wv_table_needed:
        push rbp
        mov rbp, rsp
        cmp dword[rdi], 0
        je wvs_LBB9_1
        cmp dword[rdi + 12], 0
        je wvs_LBB9_5
        push 1
        pop rax
        jmp wvs_LBB9_4
wvs_LBB9_1:
        xor eax, eax
wvs_LBB9_4:
        pop rbp
        ret
wvs_LBB9_5:
        mov eax, edx
        add rax, rsi
        mov rdi, rsi
        mov rsi, rax
        pop rbp
        jmp sel_has_table
wv_table_node:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 344
        mov dword[rbp - 80], r9d
        mov r13d, ecx
        mov qword[rbp - 72], rdx
        mov qword[rbp - 56], rsi
        test ecx, ecx
        je wvs_LBB10_2
        mov eax, r13d
        shl rax, 5
        mov byte[rdi + rax + 2092], r8b
wvs_LBB10_2:
        mov r8d, dword[rdi]
        mov qword[rbp - 112], rdi
        lea rbx, [rdi + 2064]
        lea eax, [r13 + 1]
        push 1
        pop r15
        mov qword[rbp - 120], r8
wvs_LBB10_3:
        inc r13d
        cmp r13d, r8d
        ja wvs_LBB10_38
        mov eax, eax
        mov qword[rbp - 104], rax
        mov eax, r13d
        shl rax, 5
        lea rcx, [rbx + rax]
        mov qword[rbp - 64], rcx
        mov r14d, dword[rbx + rax]
        add r14, qword[rbp - 56]
        movzx ecx, word[rbx + rax + 4]
        mov r12, r14
        sub r12, rcx
        mov byte[rbx + rax + 29], 0
        mov rdi, r12
        mov rsi, r14
        lea rdx, [wvs_L_str_58]
        lea rcx, [wvs_L_str_58+5]
        mov r8d, r15d
        call sel_equal
        mov r15b, 20
        test eax, eax
        jne wvs_LBB10_11
        mov rdi, r12
        mov rsi, r14
        lea rdx, [wvs_L_str_3]
        lea rcx, [wvs_L_str_3+2]
        push 1
        pop r8
        call sel_equal
        mov r15b, 21
        test eax, eax
        jne wvs_LBB10_11
        mov rdi, r12
        mov rsi, r14
        lea rdx, [wvs_L_str_5]
        lea rcx, [wvs_L_str_5+2]
        push 1
        pop r8
        call sel_equal
        mov r15b, 22
        test eax, eax
        jne wvs_LBB10_11
        mov rdi, r12
        mov rsi, r14
        lea rdx, [wvs_L_str_4]
        lea rcx, [wvs_L_str_4+2]
        push 1
        pop r8
        call sel_equal
        test eax, eax
        jne wvs_LBB10_11
        mov rdi, r12
        mov rsi, r14
        lea rdx, [wvs_L_str_59]
        lea rcx, [wvs_L_str_59+5]
        push 1
        pop r8
        call sel_equal
        mov r15b, 39
        test eax, eax
        jne wvs_LBB10_11
        mov rdi, r12
        mov rsi, r14
        lea rdx, [wvs_L_str_60]
        lea rcx, [wvs_L_str_60+5]
        push 1
        pop r8
        call sel_equal
        test eax, eax
        jne wvs_LBB10_11
        mov rdi, r12
        mov rsi, r14
        lea rdx, [wvs_L_str_61]
        lea rcx, [wvs_L_str_61+5]
        push 1
        pop r8
        call sel_equal
        test eax, eax
        je wvs_LBB10_13
wvs_LBB10_11:
        mov rax, qword[rbp - 64]
        mov byte[rax + 28], r15b
wvs_LBB10_12:
        push 1
        pop r15
wvs_LBB10_16:
        mov rax, qword[rbp - 104]
        inc eax
        mov r8, qword[rbp - 120]
        jmp wvs_LBB10_3
wvs_LBB10_13:
        mov rax, qword[rbp - 64]
        mov byte[rax + 28], 0
        cmp byte[rax + 30], 0
        push 1
        pop r15
        je wvs_LBB10_16
        cmp dword[rbp - 80], 0
        jne wvs_LBB10_17
        mov rax, qword[rbp - 64]
        test byte[rax + 31], 1
        je wvs_LBB10_16
wvs_LBB10_17:
        mov rdi, r12
        mov rsi, r14
        lea rdx, [wvs_L_str_25]
        lea rcx, [wvs_L_str_25+4]
        mov r8d, r15d
        call sel_equal
        test eax, eax
        jne wvs_LBB10_16
        mov rdi, r12
        mov rsi, r14
        lea rdx, [wvs_L_str_26]
        lea rcx, [wvs_L_str_26+4]
        mov r8d, r15d
        call sel_equal
        test eax, eax
        jne wvs_LBB10_16
        mov rdi, r12
        mov rsi, r14
        lea rdx, [wvs_L_str_27]
        lea rcx, [wvs_L_str_27+4]
        mov r8d, r15d
        call sel_equal
        test eax, eax
        jne wvs_LBB10_16
        mov rdi, r12
        mov rsi, r14
        lea rdx, [wvs_L_str_6]
        lea rcx, [wvs_L_str_6+5]
        mov r8d, r15d
        call sel_equal
        test eax, eax
        jne wvs_LBB10_16
        mov rdi, r12
        mov rsi, r14
        lea rdx, [wvs_L_str_21]
        lea rcx, [wvs_L_str_21+6]
        mov r8d, r15d
        call sel_equal
        test eax, eax
        jne wvs_LBB10_16
        mov rdi, r12
        mov rsi, r14
        lea rdx, [wvs_L_str_22]
        lea rcx, [wvs_L_str_22+5]
        mov r8d, r15d
        call sel_equal
        test eax, eax
        jne wvs_LBB10_16
        mov rdi, r12
        mov rsi, r14
        lea rdx, [wvs_L_str_24]
        lea rcx, [wvs_L_str_24+8]
        mov r8d, r15d
        call sel_equal
        test eax, eax
        jne wvs_LBB10_16
        mov rdi, r12
        mov rsi, r14
        lea rdx, [wvs_L_str_28]
        lea rcx, [wvs_L_str_28+6]
        mov r8d, r15d
        call sel_equal
        test eax, eax
        jne wvs_LBB10_16
        mov rdi, r12
        mov rsi, r14
        lea rdx, [wvs_L_str_29]
        lea rcx, [wvs_L_str_29+4]
        mov r8d, r15d
        call sel_equal
        test eax, eax
        jne wvs_LBB10_16
        mov rax, qword[rbp - 64]
        movzx eax, word[rax + 6]
        mov rcx, qword[rbp - 72]
        and qword[rcx], 0
        and qword[rcx + 8], 0
        mov r12, qword[rbp - 104]
        mov qword[rbp - 48], 0
wvs_LBB10_27:
        test ax, ax
        je wvs_LBB10_33
        cmp qword[rbp - 48], 63
        ja wvs_LBB10_33
        movzx eax, ax
        mov dword[rbp - 76], eax
        shl eax, 5
        lea rcx, [rbx + rax]
        mov qword[rbp - 88], rcx
        mov esi, dword[rbx + rax]
        add rsi, qword[rbp - 56]
        movzx eax, word[rbx + rax + 4]
        mov rdi, rsi
        sub rdi, rax
        mov r15, rdi
        mov qword[rbp - 96], rsi
        lea rdx, [wvs_L_str_25]
        lea rcx, [wvs_L_str_25+4]
        push 1
        pop r8
        call sel_equal
        test eax, eax
        jne wvs_LBB10_30
        mov rdi, r15
        mov rsi, qword[rbp - 96]
        lea rdx, [wvs_L_str_27]
        lea rcx, [wvs_L_str_27+4]
        push 1
        pop r8
        call sel_equal
        test eax, eax
        jne wvs_LBB10_34
        mov rcx, qword[rbp - 48]
        mov eax, dword[rbp - 76]
        mov dword[rbp + 4*rcx - 384], eax
        inc rcx
        mov qword[rbp - 48], rcx
        mov rax, qword[rbp - 88]
        movzx eax, word[rax + 6]
        mov rcx, 4294967296
        add r12, rcx
        jmp wvs_LBB10_27
wvs_LBB10_33:
        cmp qword[rbp - 48], 64
        jne wvs_LBB10_34
        jmp wvs_LBB10_12
wvs_LBB10_38:
        xor r12d, r12d
        push 1
        pop rax
wvs_LBB10_39:
        cmp rax, r8
        ja wvs_LBB10_40
        mov rcx, rax
        shl rcx, 5
        cmp byte[rbx + rcx + 28], 22
        jne wvs_LBB10_55
        add rcx, rbx
        movzx esi, word[rcx + 6]
        shl esi, 5
        lea rdx, [rbx + rsi]
        mov sil, byte[rbx + rsi + 28]
        cmp sil, 21
        jne wvs_LBB10_50
        movzx esi, word[rdx + 6]
        shl esi, 5
        lea rdx, [rbx + rsi]
        mov sil, byte[rbx + rsi + 28]
wvs_LBB10_50:
        cmp sil, 39
        jne wvs_LBB10_52
        movzx esi, word[rdx + 6]
        shl esi, 5
        lea rdx, [rbx + rsi]
        mov sil, byte[rbx + rsi + 28]
wvs_LBB10_52:
        cmp sil, 20
        jne wvs_LBB10_55
wvs_LBB10_53:
        cmp rcx, rdx
        je wvs_LBB10_54
        mov sil, byte[rcx + 28]
        mov byte[rcx + 29], sil
        movzx ecx, word[rcx + 6]
        shl ecx, 5
        add rcx, rbx
        jmp wvs_LBB10_53
wvs_LBB10_54:
        mov byte[rdx + 29], 20
        inc r12d
wvs_LBB10_55:
        inc rax
        jmp wvs_LBB10_39
wvs_LBB10_40:
        test r12d, r12d
        mov rsi, qword[rbp - 112]
        je wvs_LBB10_56
        lea rax, [rsi + 2125]
        push 1
        pop rcx
wvs_LBB10_42:
        cmp rcx, r8
        ja wvs_LBB10_56
        cmp byte[rax - 1], 27
        jne wvs_LBB10_46
        movzx edx, word[rax - 23]
        shl edx, 5
        cmp byte[rsi + rdx + 2093], 20
        jne wvs_LBB10_46
        mov byte[rax], 27
wvs_LBB10_46:
        inc rcx
        add rax, 32
        jmp wvs_LBB10_42
wvs_LBB10_56:
        shl r12, 32
wvs_LBB10_57:
        mov rax, r12
        add rsp, 344
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
wvs_LBB10_30:
        mov rax, qword[rbp - 88]
        mov eax, dword[rax + 20]
        add rax, qword[rbp - 56]
        mov rcx, qword[rbp - 72]
        mov rdx, qword[rbp - 96]
        mov qword[rcx], rdx
        mov qword[rcx + 8], rax
wvs_LBB10_34:
        mov rax, qword[rbp - 72]
        add rax, 24
        dec qword[rbp - 48]
        mov rsi, qword[rbp - 56]
wvs_LBB10_35:
        cmp qword[rbp - 48], -1
        je wvs_LBB10_36
        mov rdi, qword[rbp - 48]
        mov ecx, edi
        mov ecx, dword[rbp + 4*rcx - 384]
        shl rcx, 5
        mov edx, dword[rbx + rcx]
        mov ecx, dword[rbx + rcx + 20]
        add rdx, rsi
        add rcx, rsi
        mov qword[rax - 8], rdx
        mov qword[rax], rcx
        dec rdi
        mov qword[rbp - 48], rdi
        add rax, 16
        jmp wvs_LBB10_35
wvs_LBB10_36:
        mov rax, qword[rbp - 64]
        mov eax, dword[rax + 20]
        mov rcx, qword[rbp - 56]
        add rcx, rax
        mov rax, qword[rbp - 72]
        mov qword[rax + 1040], r14
        mov qword[rax + 1048], rcx
        jmp wvs_LBB10_57
wv_table_tag:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        xor eax, eax
        test edx, edx
        setne al
        mov r9d, dword[rdi + 8*rax]
        lea rcx, [rdi + 264240]
        lea r8, [rdi + 2064]
        xor eax, eax
        xor r10d, r10d
wvs_LBB11_1:
        cmp r10d, r9d
        jae wvs_LBB11_6
        lea ebx, [r10 + r9]
        shr ebx, 1
        lea r11, [rbx + 1]
        mov r14, r11
        shl r14, 5
        add r14, r8
        test edx, edx
        lea r15, [rcx + 8*rbx]
        cmove r15, r14
        cmp dword[r15], esi
        je wvs_LBB11_3
        jb wvs_LBB11_9
        mov r9d, ebx
        mov r11d, r10d
wvs_LBB11_9:
        mov r10d, r11d
        jmp wvs_LBB11_1
wvs_LBB11_3:
        test edx, edx
        je wvs_LBB11_5
        mov r11d, dword[rdi + 8*rbx + 264244]
wvs_LBB11_5:
        shl r11, 5
        movzx eax, byte[rdi + r11 + 2093]
wvs_LBB11_6:
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
sel_space:
        push rbp
        mov rbp, rsp
        mov rax, qword[rdi]
        mov rcx, qword[rdi + 8]
wvs_LBB12_1:
        cmp rax, rcx
        jae wvs_LBB12_4
        cmp byte[rax], 32
        ja wvs_LBB12_4
        inc rax
        mov qword[rdi], rax
        jmp wvs_LBB12_1
wvs_LBB12_4:
        pop rbp
        ret
sel_quoted:
        push rbp
        mov rbp, rsp
        mov rdx, qword[rdi]
        mov rcx, qword[rdi + 8]
        lea rax, [rdx + 1]
        mov qword[rdi], rax
        mov sil, byte[rdx]
        mov r8, rax
wvs_LBB13_1:
        mov rdx, r8
        cmp r8, rcx
        jae wvs_LBB13_2
        lea r8, [rdx + 1]
        cmp byte[rdx], sil
        mov qword[rdi], r8
        jne wvs_LBB13_1
        jmp wvs_LBB13_4
wvs_LBB13_2:
        xor eax, eax
wvs_LBB13_4:
        pop rbp
        ret
sel_html:
        push rbp
        mov rbp, rsp
        cmp esi, dword[rdi + 48]
        jne wvs_LBB14_2
        lea rax, [rdi + 16]
        add rdi, 24
        jmp wvs_LBB14_3
wvs_LBB14_2:
        mov rcx, qword[rdi + 8]
        movsxd rdx, esi
        shl rdx, 4
        lea rax, [rcx + rdx]
        lea rdi, [rcx + rdx]
        add rdi, 8
wvs_LBB14_3:
        mov rdx, qword[rdi]
        mov rax, qword[rax]
        pop rbp
        ret
sel_name:
        push rbp
        mov rbp, rsp
        mov rax, qword[rdi]
        mov rcx, qword[rdi + 8]
        mov rdx, rax
wvs_LBB15_1:
        cmp rdx, rcx
        jae wvs_LBB15_7
        movzx r8d, byte[rdx]
        lea r9d, [r8 - 65]
        lea esi, [r8 + 32]
        cmp r9b, 26
        cmovae esi, r8d
        cmp esi, 127
        ja wvs_LBB15_6
        cmp esi, 45
        je wvs_LBB15_6
        cmp esi, 95
        je wvs_LBB15_6
        lea r8d, [rsi - 97]
        cmp r8d, 26
        setb r8b
        add esi, -48
        cmp esi, 10
        setb sil
        or sil, r8b
        cmp sil, 1
        jne wvs_LBB15_7
wvs_LBB15_6:
        inc rdx
        mov qword[rdi], rdx
        jmp wvs_LBB15_1
wvs_LBB15_7:
        pop rbp
        ret
sel_node:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov r14, rdi
        mov r13, qword[rdi + 32]
        movsxd rsi, esi
        mov r12, rsi
        shl r12, 6
        lea rbx, [r12 + r13]
        call sel_html
        cmp rax, qword[r13 + r12 + 48]
        je wvs_LBB16_6
        mov r15, rax
        mov rsi, rdx
        mov qword[rbx + 48], rax
        mov qword[rbx], rax
        mov qword[rbx + 8], rax
        mov rax, qword[r14]
        mov rcx, r15
wvs_LBB16_2:
        dec rcx
        lea rdx, [rcx + 1]
        cmp rdx, rax
        jbe wvs_LBB16_5
        cmp byte[rcx], 60
        je wvs_LBB16_5
        mov qword[rbx], rcx
        jmp wvs_LBB16_2
wvs_LBB16_5:
        lea rdx, [wvs_L_str_56]
        lea rcx, [wvs_L_str_56+2]
        mov rdi, r15
        mov r12, rsi
        call sel_attr
        mov qword[rbx + 16], rax
        mov qword[rbx + 24], rdx
        lea rdx, [wvs_L_str_57]
        lea rcx, [wvs_L_str_57+5]
        mov rdi, r15
        mov rsi, r12
        call sel_attr
        mov qword[rbx + 32], rax
        mov qword[rbx + 40], rdx
        mov rdi, qword[r14 + 40]
        mov eax, dword[r14]
        sub r15d, eax
        mov esi, r15d
        call sel_index
        mov qword[rbx + 56], rax
wvs_LBB16_6:
        mov rax, rbx
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
sel_test:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 40
        mov qword[rbp - 80], rdi
        mov qword[rbp - 72], rsi
        xor r12d, r12d
        test rdi, rdi
        je wvs_LBB17_25
        mov r14d, edx
        push 1
        pop rax
        test r14b, r14b
        je wvs_LBB17_2
        mov rbx, rsi
        mov r13, rdi
        cmp r14d, 61
        jne wvs_LBB17_4
        mov rdi, r13
        mov rsi, rbx
        mov rdx, rcx
        mov rcx, r8
        mov r8d, r9d
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp sel_equal
wvs_LBB17_2:
        mov r12d, eax
        jmp wvs_LBB17_25
wvs_LBB17_4:
        mov rdx, r8
        sub rdx, rcx
        test edx, edx
        je wvs_LBB17_25
        mov dword[rbp - 44], r9d
        mov rax, rbx
        sub rax, r13
        movsxd r15, edx
        cmp rax, r15
        jl wvs_LBB17_25
        cmp r14b, 36
        mov qword[rbp - 64], r8
        mov qword[rbp - 56], rcx
        je wvs_LBB17_19
        movzx edx, r14b
        cmp edx, 124
        je wvs_LBB17_17
        cmp edx, 126
        jne wvs_LBB17_20
        lea r14, [rbp - 80]
        mov r15d, dword[rbp - 44]
wvs_LBB17_10:
        cmp r13, rbx
        jae wvs_LBB17_25
        mov rdi, r14
        call sel_space
        mov rdi, qword[rbp - 80]
        mov rbx, qword[rbp - 72]
        mov r13, rdi
        mov rcx, qword[rbp - 64]
        mov rdx, qword[rbp - 56]
wvs_LBB17_12:
        cmp r13, rbx
        jae wvs_LBB17_15
        cmp byte[r13], 33
        jb wvs_LBB17_15
        inc r13
        jmp wvs_LBB17_12
wvs_LBB17_15:
        mov qword[rbp - 80], r13
        mov rsi, r13
        mov r8d, r15d
        call sel_equal
        test eax, eax
        je wvs_LBB17_10
wvs_LBB17_16:
        push 1
        pop r12
        jmp wvs_LBB17_25
wvs_LBB17_17:
        cmp rax, r15
        jle wvs_LBB17_20
        cmp byte[r13 + r15], 45
        je wvs_LBB17_20
        jmp wvs_LBB17_24
wvs_LBB17_19:
        mov r13, rbx
        sub r13, r15
wvs_LBB17_20:
        mov r12, r13
        not r12
        add r12, rbx
wvs_LBB17_21:
        lea rsi, [r15 + r13]
        mov rdi, r13
        mov rdx, rcx
        mov rcx, r8
        mov r8d, dword[rbp - 44]
        call sel_equal
        test eax, eax
        jne wvs_LBB17_16
        cmp r14d, 42
        jne wvs_LBB17_24
        inc r13
        cmp r12, r15
        lea r12, [r12 - 1]
        mov r8, qword[rbp - 64]
        mov rcx, qword[rbp - 56]
        jge wvs_LBB17_21
wvs_LBB17_24:
        xor r12d, r12d
wvs_LBB17_25:
        mov eax, r12d
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
wvs_L_str:
        db 108,105,0
wvs_L_str_1:
        db 112,0
wvs_L_str_2:
        db 111,112,116,105,111,110,0
wvs_L_str_3:
        db 116,114,0
wvs_L_str_4:
        db 116,100,0
wvs_L_str_5:
        db 116,104,0
wvs_L_str_6:
        db 115,116,121,108,101,0
wvs_L_str_7:
        db 105,109,103,0
wvs_L_str_8:
        db 98,114,0
wvs_L_str_9:
        db 104,114,0
wvs_L_str_10:
        db 105,110,112,117,116,0
wvs_L_str_11:
        db 108,105,110,107,0
wvs_L_str_12:
        db 109,101,116,97,0
wvs_L_str_13:
        db 98,97,115,101,0
wvs_L_str_14:
        db 97,114,101,97,0
wvs_L_str_15:
        db 101,109,98,101,100,0
wvs_L_str_16:
        db 99,111,108,0
wvs_L_str_17:
        db 112,97,114,97,109,0
wvs_L_str_18:
        db 115,111,117,114,99,101,0
wvs_L_str_19:
        db 116,114,97,99,107,0
wvs_L_str_20:
        db 119,98,114,0
wvs_L_str_21:
        db 115,99,114,105,112,116,0
wvs_L_str_22:
        db 116,105,116,108,101,0
wvs_L_str_23:
        db 105,102,114,97,109,101,0
wvs_L_str_24:
        db 116,101,120,116,97,114,101,97,0
wvs_L_str_25:
        db 98,111,100,121,0
wvs_L_str_26:
        db 104,101,97,100,0
wvs_L_str_27:
        db 104,116,109,108,0
wvs_L_str_28:
        db 115,101,108,101,99,116,0
wvs_L_str_29:
        db 102,111,114,109,0
wvs_L_str_30:
        db 110,116,104,45,111,102,45,116,121,112,101,0
wvs_L_str_31:
        db 110,116,104,45,108,97,115,116,45,111,102,45,116,121,112,101,0
wvs_L_str_32:
        db 110,116,104,45,99,104,105,108,100,0
wvs_L_str_33:
        db 110,116,104,45,108,97,115,116,45,99,104,105,108,100,0
wvs_L_str_34:
        db 119,104,101,114,101,0
wvs_L_str_35:
        db 110,111,116,0
wvs_L_str_36:
        db 105,115,0
wvs_L_str_37:
        db 109,97,116,99,104,101,115,0
wvs_L_str_38:
        db 45,119,101,98,107,105,116,45,97,110,121,0
wvs_L_str_39:
        db 45,109,111,122,45,97,110,121,0
wvs_L_str_40:
        db 102,105,114,115,116,45,111,102,45,116,121,112,101,0
wvs_L_str_41:
        db 108,97,115,116,45,111,102,45,116,121,112,101,0
wvs_L_str_42:
        db 111,110,108,121,45,111,102,45,116,121,112,101,0
wvs_L_str_43:
        db 102,105,114,115,116,45,99,104,105,108,100,0
wvs_L_str_44:
        db 108,97,115,116,45,99,104,105,108,100,0
wvs_L_str_45:
        db 111,110,108,121,45,99,104,105,108,100,0
wvs_L_str_46:
        db 97,110,121,45,108,105,110,107,0
wvs_L_str_47:
        db 114,111,111,116,0
wvs_L_str_48:
        db 101,109,112,116,121,0
wvs_L_str_49:
        db 99,104,101,99,107,101,100,0
wvs_L_str_50:
        db 100,105,115,97,98,108,101,100,0
wvs_L_str_51:
        db 97,0
wvs_L_str_52:
        db 104,114,101,102,0
wvs_L_str_53:
        db 115,101,108,101,99,116,101,100,0
wvs_L_str_54:
        db 111,100,100,0
wvs_L_str_55:
        db 101,118,101,110,0
wvs_L_str_56:
        db 105,100,0
wvs_L_str_57:
        db 99,108,97,115,115,0
wvs_L_str_58:
        db 116,97,98,108,101,0
wvs_L_str_59:
        db 116,98,111,100,121,0
wvs_L_str_60:
        db 116,104,101,97,100,0
wvs_L_str_61:
        db 116,102,111,111,116,0
virtual at 0

end virtual
