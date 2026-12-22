; Generated native x86-64 assembly.
wv_comment_end:
        push rbp
        mov rbp, rsp
        mov rax, rsi
        mov rcx, rsi
        sub rcx, rdi
wvs_LBB0_1:
        cmp rdi, rax
        jae wvs_LBB0_8
        cmp rcx, 3
        jb wvs_LBB0_8
        cmp byte[rdi], 45
        jne wvs_LBB0_4
        cmp byte[rdi + 1], 45
        jne wvs_LBB0_4
        cmp byte[rdi + 2], 62
        je wvs_LBB0_7
wvs_LBB0_4:
        dec rcx
        inc rdi
        jmp wvs_LBB0_1
wvs_LBB0_7:
        add rdi, 2
        mov rax, rdi
wvs_LBB0_8:
        pop rbp
        ret
wv_tag_name:
        push rbp
        mov rbp, rsp
        push rbx
        xor r8d, r8d
        mov r9, 5764748260522590208
wvs_LBB1_1:
        lea rax, [rdi + r8]
        cmp rax, rsi
        jae wvs_LBB1_8
        mov r10b, byte[rax]
        cmp r10b, 33
        jb wvs_LBB1_8
        movzx r11d, r10b
        cmp r10b, 62
        ja wvs_LBB1_5
        bt r9, r11
        jb wvs_LBB1_8
wvs_LBB1_5:
        lea rax, [r8 + 1]
        cmp rax, rcx
        jae wvs_LBB1_7
        lea ebx, [r10 - 65]
        or r10b, 32
        cmp bl, 26
        movzx r10d, r10b
        cmovb r11d, r10d
        mov byte[rdx + r8], r11b
wvs_LBB1_7:
        mov r8, rax
        jmp wvs_LBB1_1
wvs_LBB1_8:
        test rcx, rcx
        je wvs_LBB1_10
        xor esi, esi
        cmp r8, rcx
        cmovb rsi, r8
        mov byte[rsi + rdx], 0
wvs_LBB1_10:
        pop rbx
        pop rbp
        ret
wv_tag_end:
        push rbp
        mov rbp, rsp
        push rbx
        mov rax, rdi
        xor ecx, ecx
        mov rdi, 5764607523034234881
        xor r11d, r11d
        xor r9d, r9d
        xor r8d, r8d
wvs_LBB2_1:
        cmp rax, rsi
        jae wvs_LBB2_2
        mov r10b, byte[rax]
        test r11b, r11b
        je wvs_LBB2_6
        cmp r10b, r11b
        movzx r10d, r11b
        cmove r10d, ecx
        jmp wvs_LBB2_16
wvs_LBB2_6:
        movzx r11d, r10b
        cmp r11d, 62
        ja wvs_LBB2_8
        mov ebx, r11d
        bt rdi, rbx
        jb wvs_LBB2_3
wvs_LBB2_8:
        cmp r10b, 33
        jae wvs_LBB2_10
        xor r10d, r10d
        xor r8d, r8d
        jmp wvs_LBB2_16
wvs_LBB2_10:
        test edx, edx
        jne wvs_LBB2_12
        test r9b, r9b
        jne wvs_LBB2_12
        xor r10b, 61
        xor r11d, r11d
        or r10b, r8b
        sete r9b
        movzx r8d, r8b
        cmove r8d, r11d
        xor r10d, r10d
        jmp wvs_LBB2_16
wvs_LBB2_12:
        xor r9d, r9d
        cmp r11d, 34
        je wvs_LBB2_16
        cmp r11d, 39
        je wvs_LBB2_16
        mov r8b, 1
        xor r10d, r10d
        xor r9d, r9d
wvs_LBB2_16:
        inc rax
        mov r11d, r10d
        jmp wvs_LBB2_1
wvs_LBB2_2:
        mov rax, rsi
wvs_LBB2_3:
        pop rbx
        pop rbp
        ret
wv_attr_span:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 16
        and qword[r8], 0
        test rcx, rcx
        jne wvs_LBB3_4
        mov rcx, rdx
wvs_LBB3_2:
        cmp byte[rcx], 0
        lea rcx, [rcx + 1]
        jne wvs_LBB3_2
        dec rcx
wvs_LBB3_4:
        mov r9, rcx
        sub r9, rdx
        jbe wvs_LBB3_5
        lea rax, [rsi - 1]
        mov qword[rbp - 48], rax
        lea rax, [rcx + 1]
        mov qword[rbp - 56], rax
wvs_LBB3_7:
        cmp rdi, rsi
        jae wvs_LBB3_5
        mov rbx, rdi
        mov al, byte[rdi]
        cmp al, 33
        jb wvs_LBB3_11
        cmp al, 47
        je wvs_LBB3_11
        movzx eax, al
        mov r14, rbx
        cmp eax, 61
        jne wvs_LBB3_12
wvs_LBB3_11:
        inc rbx
        mov rdi, rbx
        jmp wvs_LBB3_7
wvs_LBB3_20:
        inc r14
wvs_LBB3_12:
        cmp r14, rsi
        jae wvs_LBB3_13
        mov al, byte[r14]
        cmp al, 33
        jb wvs_LBB3_14
        cmp al, 47
        je wvs_LBB3_14
        movzx eax, al
        cmp eax, 61
        je wvs_LBB3_14
        jmp wvs_LBB3_20
wvs_LBB3_13:
        mov r14, rsi
wvs_LBB3_14:
        cmp r14, rsi
        mov rdi, rsi
        cmova rdi, r14
        mov rax, r14
wvs_LBB3_15:
        cmp rax, rsi
        jae wvs_LBB3_16
        mov r15b, byte[rax]
        cmp r15b, 32
        ja wvs_LBB3_23
        inc rax
        jmp wvs_LBB3_15
wvs_LBB3_16:
        mov rax, rdi
wvs_LBB3_41:
        mov r15, rdi
        jmp wvs_LBB3_42
wvs_LBB3_23:
        cmp r15b, 61
        jne wvs_LBB3_24
wvs_LBB3_25:
        lea r12, [rax + 1]
        cmp r12, rsi
        jae wvs_LBB3_26
        movzx edi, byte[rax + 1]
        mov rax, r12
        cmp edi, 33
        jb wvs_LBB3_25
        cmp edi, 34
        je wvs_LBB3_33
        cmp edi, 39
        jne wvs_LBB3_27
wvs_LBB3_33:
        lea rax, [r12 + 1]
        mov r13, qword[rbp - 48]
        mov r15, rax
wvs_LBB3_34:
        cmp r15, rsi
        jae wvs_LBB3_37
        cmp byte[r15], dil
        je wvs_LBB3_37
        inc r15
        dec r13
        jmp wvs_LBB3_34
wvs_LBB3_24:
        mov rdi, rax
        mov r15, rax
        jmp wvs_LBB3_42
wvs_LBB3_26:
        mov r12, rsi
wvs_LBB3_27:
        mov rdi, r12
wvs_LBB3_28:
        cmp rdi, rsi
        jae wvs_LBB3_29
        cmp byte[rdi], 33
        jb wvs_LBB3_40
        inc rdi
        jmp wvs_LBB3_28
wvs_LBB3_29:
        mov rdi, rsi
        mov rax, r12
        mov r15, rsi
        jmp wvs_LBB3_42
wvs_LBB3_40:
        mov rax, r12
        jmp wvs_LBB3_41
wvs_LBB3_37:
        cmp r13, r12
        je wvs_LBB3_5
        lea rdi, [r15 + 1]
wvs_LBB3_42:
        sub r14, rbx
        cmp r14, r9
        jne wvs_LBB3_7
        mov r14, rdx
wvs_LBB3_44:
        cmp r14, rcx
        jae wvs_LBB3_47
        movzx r12d, byte[rbx]
        inc rbx
        movzx r13d, byte[r14]
        lea r10d, [r12 - 65]
        mov r11d, r12d
        or r11b, 32
        cmp r10b, 26
        movzx r10d, r11b
        cmovae r10d, r12d
        lea r11d, [r13 - 65]
        mov r12d, r13d
        or r12b, 32
        cmp r11b, 26
        movzx r11d, r12b
        cmovae r11d, r13d
        inc r14
        cmp r10b, r11b
        je wvs_LBB3_44
        cmp qword[rbp - 56], r14
        jne wvs_LBB3_7
wvs_LBB3_47:
        sub r15, rax
        mov qword[r8], r15
        jmp wvs_LBB3_48
wvs_LBB3_5:
        xor eax, eax
wvs_LBB3_48:
        add rsp, 16
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
wv_attribute:
        push rbp
        mov rbp, rsp
        push rbx
        sub rsp, 24
        lea rbx, [rbp - 16]
        xor ecx, ecx
        mov r8, rbx
        call wv_attr_span
        mov rdx, qword[rbx]
        add rsp, 24
        pop rbx
        pop rbp
        ret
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
        mov r12d, dword[rdi]
        cmp r12, 8191
        ja wvs_LBB5_83
        mov r9, rdx
        xor edx, edx
wvs_LBB5_2:
        mov r10, rdx
        lea rax, [r9 + rdx]
        mov r15, rax
        cmp rax, rsi
        jbe wvs_LBB5_5
        test r8d, r8d
        setne al
        mov dl, byte[r9 + r10 - 1]
        cmp dl, 47
        sete dil
        cmp dl, 60
        je wvs_LBB5_5
        and al, dil
        lea rdx, [r10 - 1]
        test al, al
        je wvs_LBB5_2
wvs_LBB5_5:
        mov qword[rbp - 88], r10
        mov rax, r10
        neg rax
        cmp rax, 65535
        jg wvs_LBB5_83
        mov rax, qword[rbp - 72]
        mov r13d, dword[rax + 4]
        test r8d, r8d
        mov qword[rbp - 48], r9
        je wvs_LBB5_29
        add rax, 2064
        mov qword[rbp - 64], rax
        xor ebx, ebx
wvs_LBB5_8:
        test r13d, r13d
        je wvs_LBB5_83
        cmp ebx, 63
        ja wvs_LBB5_83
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
        jne wvs_LBB5_11
        movzx r13d, word[r12 + 6]
        inc ebx
        mov r9, qword[rbp - 48]
        mov rsi, r14
        jmp wvs_LBB5_8
wvs_LBB5_29:
        mov qword[rbp - 112], rcx
        test r13d, r13d
        mov qword[rbp - 120], rsi
        je wvs_LBB5_30
        mov qword[rbp - 64], r13
        shl r13, 5
        mov rax, qword[rbp - 72]
        mov r14d, dword[rax + r13 + 2064]
        add r14, rsi
        mov qword[rbp - 104], r13
        movzx eax, word[rax + r13 + 2068]
        mov r13, r14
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
        jne wvs_LBB5_35
        lea rdx, [wvs_L_str_1]
        lea rcx, [wvs_L_str_1+1]
        push 1
        pop r8
        mov rdi, r15
        mov rsi, r9
        call sel_equal
        mov r9, qword[rbp - 48]
        test eax, eax
        jne wvs_LBB5_35
        lea rdx, [wvs_L_str_2]
        lea rcx, [wvs_L_str_2+6]
        push 1
        pop r8
        mov rdi, r15
        mov rsi, r9
        call sel_equal
        mov r9, qword[rbp - 48]
        test eax, eax
        jne wvs_LBB5_35
        lea rdx, [wvs_L_str_3]
        lea rcx, [wvs_L_str_3+2]
        push 1
        pop r8
        mov rdi, r15
        mov rsi, r9
        call sel_equal
        mov r9, qword[rbp - 48]
        test eax, eax
        je wvs_LBB5_36
wvs_LBB5_35:
        push 1
        pop r8
        mov rdi, r15
        mov rsi, r9
        mov rdx, r13
        mov rcx, r14
        call sel_equal
        mov r9, qword[rbp - 48]
        test eax, eax
        jne wvs_LBB5_41
wvs_LBB5_36:
        mov qword[rbp - 96], r14
        lea rdx, [wvs_L_str_4]
        lea rcx, [wvs_L_str_4+2]
        push 1
        pop r8
        mov rdi, r15
        mov rsi, r9
        call sel_equal
        test eax, eax
        jne wvs_LBB5_39
        lea rdx, [wvs_L_str_5]
        lea rcx, [wvs_L_str_5+2]
        push 1
        pop r8
        mov rdi, r15
        mov rsi, qword[rbp - 48]
        call sel_equal
        test eax, eax
        je wvs_LBB5_38
wvs_LBB5_39:
        lea rdx, [wvs_L_str_4]
        lea rcx, [wvs_L_str_4+2]
        push 1
        pop r8
        mov r14, r13
        mov rdi, r13
        mov r13, qword[rbp - 96]
        mov rsi, r13
        call sel_equal
        test eax, eax
        mov r9, qword[rbp - 48]
        jne wvs_LBB5_41
        lea rdx, [wvs_L_str_5]
        lea rcx, [wvs_L_str_5+2]
        push 1
        pop r8
        mov rdi, r14
        mov rsi, r13
        call sel_equal
        mov r9, qword[rbp - 48]
        test eax, eax
        je wvs_LBB5_42
wvs_LBB5_41:
        mov rax, qword[rbp - 72]
        add rax, 2064
        mov rcx, qword[rbp - 104]
        movzx eax, word[rax + rcx + 6]
        mov qword[rbp - 64], rax
        jmp wvs_LBB5_42
wvs_LBB5_11:
        mov byte[r12 + 30], 1
        mov r8, qword[rbp - 48]
        mov rax, r8
        sub rax, r14
        mov rcx, qword[rbp - 88]
        add rax, rcx
        cmp rax, 2
        jl wvs_LBB5_28
        cmp word[r12 + 10], 0
        jne wvs_LBB5_28
        mov eax, dword[r12 + 20]
        add rax, r14
        inc rax
        lea rdx, [r8 + rcx]
        add rcx, r8
        add rcx, -2
wvs_LBB5_14:
        mov rsi, rdx
        sub rsi, rax
        lea rdi, [rsi - 2]
        cmp rdi, 7
        jl wvs_LBB5_26
        cmp byte[rax], 60
        jne wvs_LBB5_26
        cmp byte[rax + 1], 33
        jne wvs_LBB5_26
        cmp byte[rax + 2], 45
        jne wvs_LBB5_26
        cmp byte[rax + 3], 45
        jne wvs_LBB5_26
        add rax, 4
        add rsi, -6
wvs_LBB5_20:
        cmp rsi, 3
        jl wvs_LBB5_26
        cmp byte[rax], 45
        jne wvs_LBB5_24
        cmp byte[rax + 1], 45
        jne wvs_LBB5_24
        cmp byte[rax + 2], 62
        je wvs_LBB5_25
wvs_LBB5_24:
        inc rax
        dec rsi
        jmp wvs_LBB5_20
wvs_LBB5_25:
        add rax, 3
        jmp wvs_LBB5_14
wvs_LBB5_26:
        cmp rcx, rax
        jne wvs_LBB5_28
        or byte[r12 + 31], 8
wvs_LBB5_28:
        mov rbx, qword[rbp - 72]
        mov eax, dword[rbx + 8]
        lea ecx, [rax + 1]
        mov dword[rbx + 8], ecx
        sub r8d, r14d
        mov dword[rbx + 8*rax + 264240], r8d
        mov dword[rbx + 8*rax + 264244], r13d
        movzx r14d, word[r12 + 6]
        jmp wvs_LBB5_82
wvs_LBB5_30:
        mov qword[rbp - 64], 0
        mov rbx, qword[rbp - 88]
wvs_LBB5_42:
        mov r14, qword[rbp - 72]
        lea rax, [r14 + 2064]
        mov qword[rbp - 88], rax
        inc r12
        mov dword[r14], r12d
        shl r12, 5
        add r12, r14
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
        je wvs_LBB5_45
        mov rdi, rax
        mov rsi, rdx
        call sel_has_table
        test eax, eax
        je wvs_LBB5_45
        mov dword[r14 + 12], 1
wvs_LBB5_45:
        neg ebx
        mov word[r12 + 4], bx
        mov rdi, qword[rbp - 64]
        mov word[r12 + 6], di
        mov eax, edi
        shl rax, 5
        mov r10, qword[rbp - 88]
        movzx ecx, word[r10 + rax + 10]
        inc ecx
        mov word[r10 + rax + 10], cx
        mov word[r12 + 8], cx
        and word[r12 + 26], 0
        and word[r12 + 10], 0
        movzx ecx, word[r10 + rax + 26]
        mov word[r12 + 24], cx
        mov r8d, dword[r14]
        mov word[r10 + rax + 26], r8w
        mov rax, r15
        mov ebx, edi
        mov r9, qword[rbp - 48]
wvs_LBB5_46:
        cmp rax, r9
        jae wvs_LBB5_47
        imul ecx, ebx, 33
        movzx edx, byte[rax]
        lea esi, [rdx - 65]
        mov ebx, edx
        or ebx, 32
        cmp sil, 26
        cmovae ebx, edx
        add ebx, ecx
        inc rax
        jmp wvs_LBB5_46
wvs_LBB5_47:
        mov dword[rbp - 104], r8d
        mov qword[rbp - 96], r12
        and ebx, 1023
        mov rax, qword[rbp - 72]
        movzx r13d, word[rax + 2*rbx + 16]
        mov word[rbp - 74], r13w
wvs_LBB5_48:
        test r13w, r13w
        je wvs_LBB5_52
        movzx r12d, r13w
        mov eax, r12d
        shl eax, 5
        lea r14, [r10 + rax]
        movzx eax, word[r10 + rax + 6]
        cmp edi, eax
        jne wvs_LBB5_51
        mov esi, dword[r14]
        add rsi, qword[rbp - 120]
        movzx eax, word[r14 + 4]
        mov rdi, rsi
        sub rdi, rax
        mov rdx, r15
        mov rcx, r9
        push 1
        pop r8
        call sel_equal
        mov r10, qword[rbp - 88]
        mov rdi, qword[rbp - 64]
        mov r9, qword[rbp - 48]
        test eax, eax
        jne wvs_LBB5_53
wvs_LBB5_51:
        movzx r13d, word[r14 + 18]
        jmp wvs_LBB5_48
wvs_LBB5_52:
        mov rdx, qword[rbp - 96]
        and word[rdx + 16], 0
        movzx eax, word[rbp - 74]
        mov word[rdx + 18], ax
        mov rax, qword[rbp - 72]
        mov r12d, dword[rbp - 104]
        mov word[rax + 2*rbx + 16], r12w
        mov rbx, rax
        mov r13d, r12d
        jmp wvs_LBB5_54
wvs_LBB5_53:
        mov rbx, qword[rbp - 72]
        mov rdx, qword[rbp - 96]
wvs_LBB5_54:
        mov word[rdx + 12], r13w
        mov eax, r12d
        shl rax, 5
        movzx ecx, word[r10 + rax + 16]
        inc ecx
        mov word[r10 + rax + 16], cx
        mov word[rdx + 14], cx
        mov rax, qword[rbp - 112]
        cmp rax, r9
        mov r12, rdx
        mov r14d, dword[rbp - 104]
        jbe wvs_LBB5_56
        cmp byte[rax - 1], 47
        je wvs_LBB5_75
wvs_LBB5_56:
        lea rdx, [wvs_L_str_7]
        lea rcx, [wvs_L_str_7+3]
        push 1
        pop r8
        mov rdi, r15
        mov rsi, r9
        call sel_equal
        mov r9, qword[rbp - 48]
        test eax, eax
        jne wvs_LBB5_75
        lea rdx, [wvs_L_str_8]
        lea rcx, [wvs_L_str_8+2]
        push 1
        pop r8
        mov rdi, r15
        mov rsi, r9
        call sel_equal
        mov r9, qword[rbp - 48]
        test eax, eax
        jne wvs_LBB5_75
        lea rdx, [wvs_L_str_9]
        lea rcx, [wvs_L_str_9+2]
        push 1
        pop r8
        mov rdi, r15
        mov rsi, r9
        call sel_equal
        mov r9, qword[rbp - 48]
        test eax, eax
        jne wvs_LBB5_75
        lea rdx, [wvs_L_str_10]
        lea rcx, [wvs_L_str_10+5]
        push 1
        pop r8
        mov rdi, r15
        mov rsi, r9
        call sel_equal
        mov r9, qword[rbp - 48]
        test eax, eax
        jne wvs_LBB5_75
        lea rdx, [wvs_L_str_11]
        lea rcx, [wvs_L_str_11+4]
        push 1
        pop r8
        mov rdi, r15
        mov rsi, r9
        call sel_equal
        mov r9, qword[rbp - 48]
        test eax, eax
        jne wvs_LBB5_75
        lea rdx, [wvs_L_str_12]
        lea rcx, [wvs_L_str_12+4]
        push 1
        pop r8
        mov rdi, r15
        mov rsi, r9
        call sel_equal
        mov r9, qword[rbp - 48]
        test eax, eax
        jne wvs_LBB5_75
        lea rdx, [wvs_L_str_13]
        lea rcx, [wvs_L_str_13+4]
        push 1
        pop r8
        mov rdi, r15
        mov rsi, r9
        call sel_equal
        mov r9, qword[rbp - 48]
        test eax, eax
        jne wvs_LBB5_75
        lea rdx, [wvs_L_str_14]
        lea rcx, [wvs_L_str_14+4]
        push 1
        pop r8
        mov rdi, r15
        mov rsi, r9
        call sel_equal
        mov r9, qword[rbp - 48]
        test eax, eax
        jne wvs_LBB5_75
        lea rdx, [wvs_L_str_15]
        lea rcx, [wvs_L_str_15+5]
        push 1
        pop r8
        mov rdi, r15
        mov rsi, r9
        call sel_equal
        mov r9, qword[rbp - 48]
        test eax, eax
        jne wvs_LBB5_75
        lea rdx, [wvs_L_str_16]
        lea rcx, [wvs_L_str_16+3]
        push 1
        pop r8
        mov rdi, r15
        mov rsi, r9
        call sel_equal
        mov r9, qword[rbp - 48]
        test eax, eax
        jne wvs_LBB5_75
        lea rdx, [wvs_L_str_17]
        lea rcx, [wvs_L_str_17+5]
        push 1
        pop r8
        mov rdi, r15
        mov rsi, r9
        call sel_equal
        mov r9, qword[rbp - 48]
        test eax, eax
        jne wvs_LBB5_75
        lea rdx, [wvs_L_str_18]
        lea rcx, [wvs_L_str_18+6]
        push 1
        pop r8
        mov rdi, r15
        mov rsi, r9
        call sel_equal
        mov r9, qword[rbp - 48]
        test eax, eax
        jne wvs_LBB5_75
        lea rdx, [wvs_L_str_19]
        lea rcx, [wvs_L_str_19+5]
        push 1
        pop r8
        mov rdi, r15
        mov rsi, r9
        call sel_equal
        mov r9, qword[rbp - 48]
        test eax, eax
        jne wvs_LBB5_75
        lea rdx, [wvs_L_str_20]
        lea rcx, [wvs_L_str_20+3]
        push 1
        pop r8
        mov rdi, r15
        mov rsi, r9
        call sel_equal
        mov r9, qword[rbp - 48]
        test eax, eax
        jne wvs_LBB5_75
        lea rdx, [wvs_L_str_21]
        lea rcx, [wvs_L_str_21+6]
        push 1
        pop r8
        mov rdi, r15
        mov rsi, r9
        call sel_equal
        mov r9, qword[rbp - 48]
        test eax, eax
        jne wvs_LBB5_75
        lea rdx, [wvs_L_str_6]
        lea rcx, [wvs_L_str_6+5]
        push 1
        pop r8
        mov rdi, r15
        mov rsi, r9
        call sel_equal
        mov r9, qword[rbp - 48]
        test eax, eax
        jne wvs_LBB5_75
        lea rdx, [wvs_L_str_22]
        lea rcx, [wvs_L_str_22+5]
        push 1
        pop r8
        mov rdi, r15
        mov rsi, r9
        call sel_equal
        mov r9, qword[rbp - 48]
        test eax, eax
        jne wvs_LBB5_75
        lea rdx, [wvs_L_str_23]
        lea rcx, [wvs_L_str_23+6]
        push 1
        pop r8
        mov rdi, r15
        mov rsi, r9
        call sel_equal
        mov r9, qword[rbp - 48]
        test eax, eax
        jne wvs_LBB5_75
        lea rdx, [wvs_L_str_24]
        lea rcx, [wvs_L_str_24+8]
        push 1
        pop r8
        mov rdi, r15
        mov rsi, r9
        call sel_equal
        mov r9, qword[rbp - 48]
        test eax, eax
        je wvs_LBB5_82
wvs_LBB5_75:
        lea rdx, [wvs_L_str_21]
        lea rcx, [wvs_L_str_21+6]
        push 1
        pop r8
        mov rdi, r15
        mov rsi, r9
        mov r14, r9
        call sel_equal
        test eax, eax
        jne wvs_LBB5_81
        lea rdx, [wvs_L_str_6]
        lea rcx, [wvs_L_str_6+5]
        push 1
        pop r8
        mov rdi, r15
        mov rsi, r14
        call sel_equal
        test eax, eax
        jne wvs_LBB5_81
        lea rdx, [wvs_L_str_22]
        lea rcx, [wvs_L_str_22+5]
        push 1
        pop r8
        mov rdi, r15
        mov rsi, r14
        call sel_equal
        test eax, eax
        jne wvs_LBB5_81
        lea rdx, [wvs_L_str_24]
        lea rcx, [wvs_L_str_24+8]
        push 1
        pop r8
        mov rdi, r15
        mov rsi, r14
        call sel_equal
        test eax, eax
        jne wvs_LBB5_81
        lea rdx, [wvs_L_str_23]
        lea rcx, [wvs_L_str_23+6]
        push 1
        pop r8
        mov rdi, r15
        mov rsi, r14
        call sel_equal
        test eax, eax
        jne wvs_LBB5_81
        mov al, byte[rbp - 49]
        or al, 8
        mov byte[r12 + 31], al
wvs_LBB5_81:
        mov rax, qword[rbp - 64]
        mov r14d, eax
wvs_LBB5_82:
        mov dword[rbx + 4], r14d
wvs_LBB5_83:
        add rsp, 88
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
wvs_LBB5_38:
        mov r9, qword[rbp - 48]
        jmp wvs_LBB5_42
sel_equal:
        xor eax, eax
        test rdi, rdi
        je wvs_LBB6_9
        mov r9, rsi
        sub r9, rdi
        sub rcx, rdx
        cmp r9, rcx
        jne wvs_LBB6_9
        push rbp
        mov rbp, rsp
        push rbx
        push 1
        pop rcx
wvs_LBB6_3:
        cmp rdi, rsi
        jae wvs_LBB6_4
        movzx r10d, byte[rdi]
        inc rdi
        movzx r9d, byte[rdx]
        inc rdx
        cmp r10b, r9b
        je wvs_LBB6_3
        test r8d, r8d
        je wvs_LBB6_8
        lea r11d, [r10 - 65]
        mov ebx, r10d
        or ebx, 32
        cmp r11b, 26
        cmovae ebx, r10d
        lea r10d, [r9 - 65]
        mov r11d, r9d
        or r11d, 32
        cmp r10b, 26
        cmovae r11d, r9d
        cmp ebx, r11d
        je wvs_LBB6_3
        jmp wvs_LBB6_8
wvs_LBB6_4:
        mov eax, ecx
wvs_LBB6_8:
        pop rbx
        pop rbp
wvs_LBB6_9:
        ret
sel_attr:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        lea rbx, [rbp - 16]
        mov r8, rbx
        call wv_attr_span
        mov rdx, qword[rbx]
        add rdx, rax
        add rsp, 8
        pop rbx
        pop rbp
        ret
sel_has_table:
        push rbp
        mov rbp, rsp
        sub rsi, rdi
        add rdi, 4
        push 1
        pop rax
wvs_LBB8_1:
        cmp rsi, 5
        jl wvs_LBB8_2
        movzx ecx, byte[rdi - 4]
        lea edx, [rcx - 65]
        mov r8d, ecx
        or r8d, 32
        cmp dl, 26
        cmovae r8d, ecx
        cmp r8d, 116
        jne wvs_LBB8_9
        movzx ecx, byte[rdi - 3]
        lea edx, [rcx - 65]
        mov r8d, ecx
        or r8d, 32
        cmp dl, 26
        cmovae r8d, ecx
        cmp r8d, 97
        jne wvs_LBB8_9
        movzx ecx, byte[rdi - 2]
        lea edx, [rcx - 65]
        mov r8d, ecx
        or r8d, 32
        cmp dl, 26
        cmovae r8d, ecx
        cmp r8d, 98
        jne wvs_LBB8_9
        movzx ecx, byte[rdi - 1]
        lea edx, [rcx - 65]
        mov r8d, ecx
        or r8d, 32
        cmp dl, 26
        cmovae r8d, ecx
        cmp r8d, 108
        jne wvs_LBB8_9
        movzx ecx, byte[rdi]
        lea edx, [rcx - 65]
        mov r8d, ecx
        or r8d, 32
        cmp dl, 26
        cmovae r8d, ecx
        cmp r8d, 101
        je wvs_LBB8_3
wvs_LBB8_9:
        inc rdi
        dec rsi
        jmp wvs_LBB8_1
wvs_LBB8_2:
        xor eax, eax
wvs_LBB8_3:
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
        je wvs_LBB9_2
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
wvs_LBB9_2:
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
wvs_LBB10_1:
        cmp edx, ecx
        ja wvs_LBB10_4
        lea r8d, [rdx + rcx]
        shr r8d, 1
        mov r9, r8
        shl r9, 5
        mov r10d, dword[rdi + r9]
        cmp r10d, esi
        je wvs_LBB10_3
        jb wvs_LBB10_6
        dec r8d
        mov ecx, r8d
        jmp wvs_LBB10_1
wvs_LBB10_6:
        inc r8d
        mov edx, r8d
        jmp wvs_LBB10_1
wvs_LBB10_3:
        add rdi, r9
        mov rax, rdi
wvs_LBB10_4:
        pop rbp
        ret
wv_selector_rank:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        sub rsp, 16
        mov rbx, rdi
        mov eax, esi
        add rax, rdi
        xor ecx, ecx
        mov r14, rdi
        xor edx, edx
        xor esi, esi
        xor r8d, r8d
wvs_LBB11_1:
        cmp r14, rax
        jae wvs_LBB11_2
        mov dil, byte[r14]
        test r8b, r8b
        je wvs_LBB11_11
        cmp dil, r8b
        movzx edi, r8b
        cmove edi, ecx
        jmp wvs_LBB11_23
wvs_LBB11_11:
        movzx r8d, dil
        cmp r8d, 34
        je wvs_LBB11_23
        cmp r8d, 39
        je wvs_LBB11_23
        cmp r8d, 40
        jne wvs_LBB11_15
        inc edx
        jmp wvs_LBB11_22
wvs_LBB11_15:
        cmp dil, 41
        sete r8b
        test edx, edx
        setne r9b
        and r9b, r8b
        cmp r9b, 1
        jne wvs_LBB11_17
        dec edx
        jmp wvs_LBB11_22
wvs_LBB11_17:
        cmp dil, 91
        jne wvs_LBB11_19
        inc esi
        jmp wvs_LBB11_22
wvs_LBB11_19:
        cmp dil, 93
        sete r8b
        test esi, esi
        setne r9b
        and r9b, r8b
        cmp r9b, 1
        jne wvs_LBB11_21
        dec esi
        jmp wvs_LBB11_22
wvs_LBB11_21:
        test esi, esi
        setne r8b
        test edx, edx
        setne r9b
        cmp dil, 44
        setne dil
        or r9b, r8b
        or r9b, dil
        cmp r9b, 1
        jne wvs_LBB11_3
wvs_LBB11_22:
        xor edi, edi
wvs_LBB11_23:
        inc r14
        mov r8d, edi
        jmp wvs_LBB11_1
wvs_LBB11_2:
        mov r14, rax
wvs_LBB11_3:
        mov rax, r14
wvs_LBB11_4:
        mov rcx, rax
        mov rdx, rax
        sub rdx, rbx
        jbe wvs_LBB11_6
        lea rax, [rcx - 1]
        cmp byte[rcx - 1], 33
        jb wvs_LBB11_4
wvs_LBB11_6:
        mov r12, -4294967296
        mov qword[rbp - 48], rbx
        mov qword[rbp - 40], rcx
        mov rsi, rbx
        mov rax, r12
        cmp rdx, 255
        jg wvs_LBB11_8
        lea r15, [rbp - 48]
        push 6
        pop rcx
        mov rdi, r15
        xor esi, esi
        xor edx, edx
        call sel_complex
        shl rax, 32
        mov rsi, qword[r15]
        mov rcx, qword[r15 + 8]
wvs_LBB11_8:
        sub r14d, ebx
        cmp rsi, rcx
        cmove r12, rax
        or r14, r12
        mov rax, r14
        add rsp, 16
        pop rbx
        pop r12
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
        sub rsp, 328
        mov qword[rbp - 160], rcx
        mov r13, rdx
        mov r12, rsi
        test rsi, rsi
        je wvs_LBB12_2
        movsxd r14, dword[r12 + 48]
        jmp wvs_LBB12_3
wvs_LBB12_2:
        push -1
        pop r14
wvs_LBB12_3:
        mov qword[rbp - 112], rdi
        mov rax, qword[rdi]
        mov qword[rbp - 208], rax
        xor ebx, ebx
wvs_LBB12_4:
        cmp rbx, r14
        jg wvs_LBB12_6
        mov rdi, r12
        mov esi, ebx
        call sel_html
        test rax, rax
        setne byte[r13 + rbx]
        inc rbx
        jmp wvs_LBB12_4
wvs_LBB12_6:
        mov rax, qword[rbp - 160]
        dec eax
        mov dword[rbp - 148], eax
        push -1
        pop rax
        mov dword[rbp - 120], eax
        mov dword[rbp - 116], 0
        mov qword[rbp - 136], r13
        mov qword[rbp - 104], r14
wvs_LBB12_7:
        mov rbx, qword[rbp - 112]
        mov rdi, rbx
        call sel_space
        xor r15d, r15d
wvs_LBB12_8:
        mov rax, qword[rbx]
        mov rcx, qword[rbx + 8]
wvs_LBB12_9:
        inc r15d
        cmp rax, rcx
        jae wvs_LBB12_202
        mov dl, byte[rax]
        cmp dl, 33
        jb wvs_LBB12_202
        movzx esi, dl
        cmp dl, 62
        ja wvs_LBB12_13
        mov rdi, 4611714605729710080
        bt rdi, rsi
        jb wvs_LBB12_202
wvs_LBB12_13:
        cmp esi, 126
        je wvs_LBB12_202
        cmp dl, 35
        je wvs_LBB12_21
        cmp esi, 46
        je wvs_LBB12_22
        cmp esi, 91
        je wvs_LBB12_25
        cmp esi, 58
        je wvs_LBB12_29
        cmp r15d, 1
        jne wvs_LBB12_235
        cmp dl, 42
        jne wvs_LBB12_33
        inc rax
        mov qword[rbx], rax
        jmp wvs_LBB12_9
wvs_LBB12_21:
        mov dword[rbp - 92], r15d
        mov ebx, 65536
        push 2
        jmp wvs_LBB12_23
wvs_LBB12_22:
        mov dword[rbp - 92], r15d
        mov ebx, 256
        push 1
wvs_LBB12_23:
        pop rcx
        mov r15d, ecx
        inc rax
        mov rdi, qword[rbp - 112]
        mov qword[rdi], rax
        jmp wvs_LBB12_34
wvs_LBB12_25:
        inc rax
        mov qword[rbx], rax
        mov rdi, rbx
        call sel_space
        mov rdi, rbx
        call sel_name
        mov qword[rbp - 64], rax
        mov qword[rbp - 88], rdx
        cmp rax, rdx
        je wvs_LBB12_235
        mov rdi, rbx
        call sel_space
        mov rax, qword[rbx]
        mov rcx, qword[rbx + 8]
        mov dword[rbp - 52], 0
        cmp rax, rcx
        jae wvs_LBB12_45
        mov dl, byte[rax]
        cmp dl, 93
        jne wvs_LBB12_41
        mov dword[rbp - 92], r15d
        inc rax
        mov qword[rbx], rax
        mov ebx, 256
        mov cl, 1
        xor r13d, r13d
        push 1
        pop rax
        mov dword[rbp - 44], eax
        mov qword[rbp - 72], 0
        mov qword[rbp - 80], 0
        mov dword[rbp - 48], 0
        mov dword[rbp - 52], 0
        jmp wvs_LBB12_67
wvs_LBB12_29:
        inc rax
        mov qword[rbx], rax
        mov rdi, rbx
        call sel_name
        mov qword[rbp - 64], rax
        mov qword[rbp - 88], rdx
        mov rax, qword[rbx]
        cmp rax, qword[rbx + 8]
        mov dword[rbp - 92], r15d
        jae wvs_LBB12_36
        cmp byte[rax], 40
        jne wvs_LBB12_36
        inc rax
        mov qword[rbx], rax
        mov rdi, qword[rbp - 64]
        mov r13, qword[rbp - 88]
        mov rsi, r13
        lea rdx, [wvs_L_str_30]
        lea rcx, [wvs_L_str_30+11]
        push 1
        pop r14
        mov r8d, r14d
        call sel_equal
        test eax, eax
        mov qword[rbp - 128], r12
        je wvs_LBB12_73
        mov dword[rbp - 144], 0
        push 4
        pop r12
        mov r15d, r12d
        jmp wvs_LBB12_79
wvs_LBB12_33:
        mov dword[rbp - 92], r15d
        xor r15d, r15d
        mov rdi, rbx
        push 1
        pop rbx
wvs_LBB12_34:
        call sel_name
        mov qword[rbp - 64], rax
        mov qword[rbp - 88], rdx
        cmp rax, rdx
        je wvs_LBB12_235
        mov cl, 1
        xor r13d, r13d
        push 1
        pop rax
        mov dword[rbp - 44], eax
        mov qword[rbp - 72], 0
        mov qword[rbp - 80], 0
        mov dword[rbp - 48], 0
        mov dword[rbp - 52], 0
        jmp wvs_LBB12_85
wvs_LBB12_36:
        mov r13, qword[rbp - 64]
        mov rdi, r13
        mov rbx, qword[rbp - 88]
        mov rsi, rbx
        lea rdx, [wvs_L_str_40]
        lea rcx, [wvs_L_str_40+13]
        push 1
        pop r15
        mov r8d, r15d
        call sel_equal
        test eax, eax
        je wvs_LBB12_39
        xor r13d, r13d
        mov dword[rbp - 44], r15d
        mov qword[rbp - 72], 0
        mov qword[rbp - 80], 0
        xor ecx, ecx
wvs_LBB12_38:
        mov dword[rbp - 48], 0
        mov dword[rbp - 52], 0
        push 4
        jmp wvs_LBB12_70
wvs_LBB12_39:
        mov rdi, r13
        mov rsi, rbx
        lea rdx, [wvs_L_str_41]
        lea rcx, [wvs_L_str_41+12]
        mov r8d, r15d
        call sel_equal
        test eax, eax
        je wvs_LBB12_68
        xor r13d, r13d
        mov dword[rbp - 44], r15d
        mov qword[rbp - 72], 0
        mov qword[rbp - 80], 0
        xor ecx, ecx
        mov dword[rbp - 48], 0
        mov dword[rbp - 52], 0
        push 5
        jmp wvs_LBB12_70
wvs_LBB12_41:
        movzx esi, dl
        mov dword[rbp - 52], esi
        and esi, -3
        cmp esi, 124
        je wvs_LBB12_44
        movzx edx, dl
        add edx, -36
        cmp edx, 58
        ja wvs_LBB12_45
        mov rsi, 288230376151711809
        bt rsi, rdx
        jae wvs_LBB12_45
wvs_LBB12_44:
        inc rax
        mov qword[rbx], rax
wvs_LBB12_45:
        cmp rax, rcx
        jae wvs_LBB12_235
        cmp byte[rax], 61
        jne wvs_LBB12_235
        inc rax
        mov qword[rbx], rax
        mov rdi, rbx
        call sel_space
        mov r13, qword[rbx]
        mov rax, qword[rbx + 8]
        cmp r13, rax
        jae wvs_LBB12_54
        movzx ecx, byte[r13]
        cmp ecx, 39
        je wvs_LBB12_50
        cmp ecx, 34
        jne wvs_LBB12_54
wvs_LBB12_50:
        inc r13
        mov rdx, r13
wvs_LBB12_51:
        mov qword[rbx], rdx
        cmp rdx, rax
        jae wvs_LBB12_235
        lea rsi, [rdx + 1]
        cmp byte[rdx], cl
        mov rdx, rsi
        jne wvs_LBB12_51
        mov qword[rbx], rsi
        dec rsi
        mov qword[rbp - 72], rsi
        jmp wvs_LBB12_57
wvs_LBB12_54:
        mov rdi, rbx
        call sel_name
        cmp rax, rdx
        je wvs_LBB12_235
        mov r13, rax
        test rax, rax
        je wvs_LBB12_235
        mov qword[rbp - 72], rdx
wvs_LBB12_57:
        mov rdi, rbx
        call sel_space
        mov rax, qword[rbx]
        mov dword[rbp - 48], 0
        cmp rax, qword[rbx + 8]
        jae wvs_LBB12_64
        movzx ecx, byte[rax]
        push 1
        pop rdx
        cmp ecx, 73
        je wvs_LBB12_63
        cmp ecx, 115
        je wvs_LBB12_62
        cmp ecx, 105
        je wvs_LBB12_63
        cmp ecx, 83
        jne wvs_LBB12_64
wvs_LBB12_62:
        xor edx, edx
wvs_LBB12_63:
        inc rax
        mov qword[rbx], rax
        mov dword[rbp - 48], edx
wvs_LBB12_64:
        mov rdi, rbx
        call sel_space
        mov rax, qword[rbx]
        cmp rax, qword[rbx + 8]
        jae wvs_LBB12_235
        cmp byte[rax], 93
        jne wvs_LBB12_235
        mov qword[rbp - 80], r13
        mov dword[rbp - 92], r15d
        inc rax
        mov qword[rbx], rax
        mov ebx, 256
        mov cl, 1
        xor r13d, r13d
        push 1
        pop rax
        mov dword[rbp - 44], eax
wvs_LBB12_67:
        push 3
        pop rax
        mov r15d, eax
        jmp wvs_LBB12_85
wvs_LBB12_68:
        mov rdi, r13
        mov rsi, rbx
        lea rdx, [wvs_L_str_42]
        lea rcx, [wvs_L_str_42+12]
        mov r8d, r15d
        call sel_equal
        test eax, eax
        je wvs_LBB12_75
        xor r13d, r13d
        mov dword[rbp - 44], r15d
        mov qword[rbp - 72], 0
        mov qword[rbp - 80], 0
        xor ecx, ecx
        mov dword[rbp - 48], 0
        mov dword[rbp - 52], 0
        push 6
wvs_LBB12_70:
        pop rax
        mov r15d, eax
wvs_LBB12_72:
        mov ebx, 256
        jmp wvs_LBB12_85
wvs_LBB12_73:
        mov rdi, qword[rbp - 64]
        mov rsi, r13
        lea rdx, [wvs_L_str_31]
        lea rcx, [wvs_L_str_31+16]
        mov r8d, r14d
        call sel_equal
        test eax, eax
        je wvs_LBB12_77
        mov dword[rbp - 144], 0
        jmp wvs_LBB12_78
wvs_LBB12_75:
        mov rdi, r13
        mov rsi, rbx
        lea rdx, [wvs_L_str_43]
        lea rcx, [wvs_L_str_43+11]
        mov r8d, r15d
        call sel_equal
        mov cl, 1
        test eax, eax
        je wvs_LBB12_141
        xor r13d, r13d
        mov dword[rbp - 44], r15d
        mov qword[rbp - 72], 0
        mov qword[rbp - 80], 0
        jmp wvs_LBB12_38
wvs_LBB12_77:
        mov r15, qword[rbp - 64]
        mov rdi, r15
        mov rsi, r13
        lea rdx, [wvs_L_str_32]
        lea rcx, [wvs_L_str_32+9]
        mov r8d, r14d
        call sel_equal
        mov cl, 1
        mov dword[rbp - 144], ecx
        test eax, eax
        je wvs_LBB12_143
wvs_LBB12_78:
        push 5
        pop rax
        mov r15d, eax
        push 4
        pop r12
wvs_LBB12_79:
        mov rdi, qword[rbp - 64]
        mov rsi, qword[rbp - 88]
        lea rdx, [wvs_L_str_32]
        lea rcx, [wvs_L_str_32+9]
        mov r8d, r14d
        call sel_equal
        test eax, eax
        cmovne r15d, r12d
        mov rdi, rbx
        call sel_space
        mov rax, qword[rbx]
        mov rcx, qword[rbx + 8]
        mov qword[rbp - 288], rcx
        mov qword[rbp - 296], rax
        lea rdi, [rbp - 296]
        call sel_name
        mov r12, rax
        mov r8d, r14d
        mov r14, rdx
        mov rdi, rax
        mov rsi, rdx
        lea rdx, [wvs_L_str_54]
        lea rcx, [wvs_L_str_54+3]
        call sel_equal
        mov dword[rbp - 44], eax
        test eax, eax
        jne wvs_LBB12_81
        mov rdi, r12
        mov rsi, r14
        lea rdx, [wvs_L_str_55]
        lea rcx, [wvs_L_str_55+4]
        push 1
        pop r8
        call sel_equal
        test eax, eax
        je wvs_LBB12_131
wvs_LBB12_81:
        mov rax, qword[rbp - 296]
        mov rcx, qword[rbp - 288]
        mov qword[rbx + 8], rcx
        mov qword[rbx], rax
        push 2
        pop rax
        mov r13d, eax
        mov r14, qword[rbp - 104]
        mov r12, qword[rbp - 128]
wvs_LBB12_82:
        mov rdi, rbx
        call sel_space
        mov rax, qword[rbx]
        cmp rax, qword[rbx + 8]
        jae wvs_LBB12_235
        cmp byte[rax], 41
        jne wvs_LBB12_235
        inc rax
        mov rcx, qword[rbp - 112]
        mov qword[rcx], rax
        mov ebx, 256
        mov qword[rbp - 72], 0
        mov qword[rbp - 80], 0
        mov dword[rbp - 48], 0
        mov dword[rbp - 52], 0
        mov ecx, dword[rbp - 144]
wvs_LBB12_85:
        add dword[rbp - 116], ebx
        mov eax, r13d
        neg eax
        mov qword[rbp - 184], r13
        cmovs eax, r13d
        mov dword[rbp - 164], eax
        test cl, cl
        push 12
        pop rcx
        push 6
        pop rax
        cmovne rcx, rax
        mov qword[rbp - 144], rcx
        push 16
        pop rcx
        push 10
        pop rax
        cmovne rcx, rax
        mov qword[rbp - 200], rcx
        push 14
        pop rcx
        push 8
        pop rax
        cmovne rcx, rax
        mov qword[rbp - 192], rcx
        xor ebx, ebx
        mov r13, qword[rbp - 136]
wvs_LBB12_86:
        cmp rbx, r14
        jg wvs_LBB12_130
        cmp byte[r13 + rbx], 0
        je wvs_LBB12_127
        mov rdi, r12
        mov esi, ebx
        call sel_node
        mov r14, rax
        lea eax, [r15 - 4]
        cmp eax, 3
        jb wvs_LBB12_97
        cmp r15d, 10
        je wvs_LBB12_110
        cmp r15d, 1
        je wvs_LBB12_115
        cmp r15d, 2
        je wvs_LBB12_114
        cmp r15d, 7
        je wvs_LBB12_100
        cmp r15d, 8
        je wvs_LBB12_106
        cmp r15d, 9
        je wvs_LBB12_102
        test r15d, r15d
        jne wvs_LBB12_113
        mov rdi, qword[r14]
        mov rsi, qword[r14 + 8]
        mov rdx, qword[rbp - 64]
        mov rcx, qword[rbp - 88]
        jmp wvs_LBB12_108
wvs_LBB12_97:
        mov rax, qword[r14 + 56]
        test rax, rax
        je wvs_LBB12_112
        mov rcx, qword[rbp - 144]
        movzx ecx, word[rax + rcx]
        shl ecx, 5
        add rcx, qword[r12 + 40]
        mov rdx, qword[rbp - 200]
        movzx ecx, word[rdx + rcx + 2064]
        mov rdx, qword[rbp - 192]
        movzx edx, word[rax + rdx]
        mov eax, ecx
        sub eax, edx
        inc eax
        cmp r15d, 5
        cmovne eax, edx
        cmp r15d, 6
        jne wvs_LBB12_117
        xor eax, eax
        cmp cx, 1
        sete al
        jmp wvs_LBB12_126
wvs_LBB12_100:
        mov rdi, qword[r14]
        mov rsi, qword[r14 + 8]
        lea rdx, [wvs_L_str_51]
        lea rcx, [wvs_L_str_51+1]
        push 1
        pop r8
        call sel_equal
        test eax, eax
        je wvs_LBB12_112
        mov rdi, r12
        mov esi, ebx
        call sel_html
        mov rdi, rax
        mov rsi, rdx
        lea rdx, [wvs_L_str_52]
        lea rcx, [wvs_L_str_52+4]
        jmp wvs_LBB12_121
wvs_LBB12_102:
        mov rdi, qword[r14]
        mov rsi, qword[r14 + 8]
        lea rdx, [wvs_L_str_10]
        lea rcx, [wvs_L_str_10+5]
        push 1
        pop r8
        call sel_equal
        test eax, eax
        je wvs_LBB12_120
        mov rax, qword[r14 + 56]
        test rax, rax
        je wvs_LBB12_105
        movzx eax, byte[rax + 31]
        test al, 2
        jne wvs_LBB12_128
wvs_LBB12_105:
        mov rdi, r12
        mov esi, ebx
        call sel_html
        mov rdi, rax
        mov rsi, rdx
        lea rdx, [wvs_L_str_49]
        lea rcx, [wvs_L_str_49+7]
        jmp wvs_LBB12_121
wvs_LBB12_106:
        mov r13, qword[r14]
        mov rsi, qword[r14 + 8]
        mov rdi, r13
        mov qword[rbp - 176], rsi
        lea rdx, [wvs_L_str_25]
        lea rcx, [wvs_L_str_25+4]
        mov r14, r12
        push 1
        pop r12
        mov r8d, r12d
        call sel_equal
        mov ecx, eax
        mov eax, r12d
        mov r12, r14
        test ecx, ecx
        jne wvs_LBB12_126
        mov rdi, r13
        mov rsi, qword[rbp - 176]
        lea rdx, [wvs_L_str_27]
        lea rcx, [wvs_L_str_27+4]
wvs_LBB12_108:
        push 1
        pop r8
        jmp wvs_LBB12_109
wvs_LBB12_110:
        mov rax, qword[r14 + 56]
        test rax, rax
        je wvs_LBB12_112
        movzx eax, byte[rax + 31]
        shr eax, 3
        jmp wvs_LBB12_129
wvs_LBB12_112:
        xor eax, eax
        jmp wvs_LBB12_126
wvs_LBB12_113:
        mov rdi, r12
        mov esi, ebx
        call sel_html
        mov rdi, rax
        mov rsi, rdx
        mov rdx, qword[rbp - 64]
        mov rcx, qword[rbp - 88]
        call sel_attr
        mov rdi, rax
        mov rsi, rdx
        mov edx, dword[rbp - 52]
        mov rcx, qword[rbp - 80]
        mov r8, qword[rbp - 72]
        mov r9d, dword[rbp - 48]
        jmp wvs_LBB12_116
wvs_LBB12_114:
        mov rdi, qword[r14 + 16]
        mov rsi, qword[r14 + 24]
        mov rdx, qword[rbp - 64]
        mov rcx, qword[rbp - 88]
        xor r8d, r8d
wvs_LBB12_109:
        call sel_equal
        jmp wvs_LBB12_126
wvs_LBB12_115:
        mov rdi, qword[r14 + 32]
        mov rsi, qword[r14 + 40]
        push 126
        pop rdx
        mov rcx, qword[rbp - 64]
        mov r8, qword[rbp - 88]
        xor r9d, r9d
wvs_LBB12_116:
        call css_match_attr
        jmp wvs_LBB12_126
wvs_LBB12_117:
        mov rdx, qword[rbp - 184]
        test edx, edx
        je wvs_LBB12_122
        mov esi, dword[rbp - 44]
        mov ecx, esi
        sub ecx, eax
        sub eax, esi
        test edx, edx
        cmovle eax, ecx
        test eax, eax
        js wvs_LBB12_124
        xor edx, edx
        div dword[rbp - 164]
        test edx, edx
        jmp wvs_LBB12_123
wvs_LBB12_120:
        mov rdi, r12
        mov esi, ebx
        call sel_html
        mov rdi, rax
        mov rsi, rdx
        lea rdx, [wvs_L_str_53]
        lea rcx, [wvs_L_str_53+8]
wvs_LBB12_121:
        call sel_attr
        mov rcx, rax
        xor eax, eax
        test rcx, rcx
        setne al
        jmp wvs_LBB12_126
wvs_LBB12_122:
        cmp eax, dword[rbp - 44]
wvs_LBB12_123:
        sete al
        jmp wvs_LBB12_125
wvs_LBB12_124:
        xor eax, eax
wvs_LBB12_125:
        movzx eax, al
        jmp wvs_LBB12_126
wvs_LBB12_128:
        shr eax, 2
wvs_LBB12_129:
        and eax, 1
wvs_LBB12_126:
        mov r13, qword[rbp - 136]
        mov byte[r13 + rbx], al
        mov r14, qword[rbp - 104]
wvs_LBB12_127:
        inc rbx
        jmp wvs_LBB12_86
wvs_LBB12_130:
        mov rbx, qword[rbp - 112]
        mov r15d, dword[rbp - 92]
        jmp wvs_LBB12_8
wvs_LBB12_131:
        mov rcx, qword[rbx]
        mov rdx, qword[rbx + 8]
        cmp rcx, rdx
        jae wvs_LBB12_135
        movzx esi, byte[rcx]
        push -1
        pop rax
        cmp esi, 45
        mov r14, qword[rbp - 104]
        mov r12, qword[rbp - 128]
        je wvs_LBB12_134
        push 1
        pop rax
        cmp esi, 43
        jne wvs_LBB12_136
wvs_LBB12_134:
        inc rcx
        mov qword[rbx], rcx
        jmp wvs_LBB12_136
wvs_LBB12_135:
        push 1
        pop rax
        mov r14, qword[rbp - 104]
        mov r12, qword[rbp - 128]
wvs_LBB12_136:
        xor esi, esi
        xor r13d, r13d
wvs_LBB12_137:
        cmp rcx, rdx
        jae wvs_LBB12_165
        movzx edi, byte[rcx]
        lea r8d, [rdi - 48]
        cmp r8b, 9
        ja wvs_LBB12_154
        cmp r13d, 100000
        jg wvs_LBB12_235
        imul edi, r13d, 10
        lea r8, [rcx + 1]
        mov rbx, qword[rbp - 112]
        mov qword[rbx], r8
        movzx ecx, byte[rcx]
        lea r13d, [rdi + rcx]
        add r13d, -48
        dec esi
        mov rcx, r8
        jmp wvs_LBB12_137
wvs_LBB12_141:
        mov rdi, r13
        mov rsi, rbx
        lea rdx, [wvs_L_str_44]
        lea rcx, [wvs_L_str_44+10]
        mov r8d, r15d
        call sel_equal
        test eax, eax
        je wvs_LBB12_168
        xor r13d, r13d
        mov dword[rbp - 44], r15d
        mov qword[rbp - 72], 0
        mov qword[rbp - 80], 0
        mov dword[rbp - 48], 0
        mov dword[rbp - 52], 0
        push 5
        jmp wvs_LBB12_170
wvs_LBB12_143:
        mov rdi, r15
        mov rsi, r13
        lea rdx, [wvs_L_str_33]
        lea rcx, [wvs_L_str_33+14]
        mov r8d, r14d
        call sel_equal
        push 5
        pop rcx
        mov r15d, ecx
        test eax, eax
        push 4
        pop r12
        jne wvs_LBB12_79
        mov r12, qword[rbp - 64]
        mov rdi, r12
        mov r13, qword[rbp - 88]
        mov rsi, r13
        lea rdx, [wvs_L_str_34]
        lea rcx, [wvs_L_str_34+5]
        mov r8d, r14d
        call sel_equal
        mov ebx, eax
        mov rdi, r12
        mov rsi, r13
        lea rdx, [wvs_L_str_35]
        lea rcx, [wvs_L_str_35+3]
        mov r8d, r14d
        call sel_equal
        mov r15d, r14d
        mov r14d, eax
        mov eax, ebx
        or eax, r14d
        jne wvs_LBB12_148
        mov rdi, r12
        mov rsi, r13
        lea rdx, [wvs_L_str_36]
        lea rcx, [wvs_L_str_36+2]
        mov r8d, r15d
        call sel_equal
        test eax, eax
        jne wvs_LBB12_148
        mov rdi, r12
        mov rsi, r13
        lea rdx, [wvs_L_str_37]
        lea rcx, [wvs_L_str_37+7]
        mov r8d, r15d
        call sel_equal
        test eax, eax
        jne wvs_LBB12_148
        mov rdi, r12
        mov rsi, r13
        lea rdx, [wvs_L_str_38]
        lea rcx, [wvs_L_str_38+11]
        mov r8d, r15d
        call sel_equal
        test eax, eax
        je wvs_LBB12_191
wvs_LBB12_148:
        cmp dword[rbp - 160], 0
        mov r12, qword[rbp - 128]
        je wvs_LBB12_235
wvs_LBB12_149:
        push -1
        pop r15
        test r12, r12
        je wvs_LBB12_151
        movsxd r15, dword[r12 + 48]
wvs_LBB12_151:
        xor eax, eax
wvs_LBB12_152:
        cmp rax, r15
        jg wvs_LBB12_172
        mov byte[rbp + rax - 296], 0
        inc rax
        jmp wvs_LBB12_152
wvs_LBB12_154:
        or edi, 32
        cmp edi, 110
        jne wvs_LBB12_165
        inc rcx
        mov qword[rbx], rcx
        test esi, esi
        push 1
        pop rcx
        cmove r13d, ecx
        imul r13d, eax
        mov rdi, rbx
        call sel_space
        mov rax, qword[rbx]
        mov dword[rbp - 44], 0
        cmp rax, qword[rbx + 8]
        jae wvs_LBB12_82
        movzx ecx, byte[rax]
        cmp ecx, 45
        je wvs_LBB12_158
        cmp ecx, 43
        jne wvs_LBB12_82
wvs_LBB12_158:
        lea rcx, [rax + 1]
        mov qword[rbx], rcx
        mov r14, rbx
        mov bl, byte[rax]
        mov rdi, r14
        call sel_space
        mov rcx, qword[r14]
        mov rax, qword[r14 + 8]
        mov r14, qword[rbp - 104]
        cmp rcx, rax
        jae wvs_LBB12_235
        movzx edx, byte[rcx]
        add edx, -58
        cmp edx, -10
        jb wvs_LBB12_235
        xor edx, edx
wvs_LBB12_161:
        cmp rcx, rax
        jae wvs_LBB12_187
        mov sil, byte[rcx]
        add sil, -48
        cmp sil, 9
        ja wvs_LBB12_187
        cmp edx, 100000
        jg wvs_LBB12_235
        imul edx, edx, 10
        lea rsi, [rcx + 1]
        mov rdi, qword[rbp - 112]
        mov qword[rdi], rsi
        movzx ecx, byte[rcx]
        add edx, ecx
        add edx, -48
        mov rcx, rsi
        jmp wvs_LBB12_161
wvs_LBB12_165:
        test esi, esi
        je wvs_LBB12_235
        mov ecx, r13d
        imul ecx, eax
        mov dword[rbp - 44], ecx
        xor r13d, r13d
wvs_LBB12_167:
        mov rbx, qword[rbp - 112]
        jmp wvs_LBB12_82
wvs_LBB12_168:
        mov rdi, r13
        mov rsi, rbx
        lea rdx, [wvs_L_str_45]
        lea rcx, [wvs_L_str_45+10]
        mov r8d, r15d
        call sel_equal
        test eax, eax
        je wvs_LBB12_184
        xor r13d, r13d
        mov dword[rbp - 44], r15d
        mov qword[rbp - 72], 0
        mov qword[rbp - 80], 0
        mov dword[rbp - 48], 0
        mov dword[rbp - 52], 0
        push 6
wvs_LBB12_170:
        pop rax
        mov r15d, eax
        mov cl, 1
        jmp wvs_LBB12_72
wvs_LBB12_172:
        xor r13d, r13d
        mov rdi, qword[rbp - 112]
wvs_LBB12_173:
        mov rsi, r12
        lea rdx, [rbp - 368]
        mov ecx, dword[rbp - 148]
        call sel_complex
        test eax, eax
        js wvs_LBB12_235
        xor ecx, ecx
wvs_LBB12_175:
        cmp rcx, r15
        jg wvs_LBB12_177
        mov dl, byte[rbp + rcx - 368]
        or byte[rbp + rcx - 296], dl
        inc rcx
        jmp wvs_LBB12_175
wvs_LBB12_177:
        cmp eax, r13d
        cmovg r13d, eax
        mov rcx, qword[rbp - 112]
        mov rax, qword[rcx]
        cmp rax, qword[rcx + 8]
        jae wvs_LBB12_235
        movzx ecx, byte[rax]
        cmp ecx, 44
        jne wvs_LBB12_180
        inc rax
        mov rdi, qword[rbp - 112]
        mov qword[rdi], rax
        jmp wvs_LBB12_173
wvs_LBB12_180:
        cmp ecx, 41
        jne wvs_LBB12_235
        inc rax
        mov rcx, qword[rbp - 112]
        mov qword[rcx], rax
        xor eax, eax
wvs_LBB12_182:
        cmp rax, r15
        jg wvs_LBB12_188
        mov cl, byte[rbp + rax - 296]
        xor cl, r14b
        mov rdx, qword[rbp - 136]
        and byte[rdx + rax], cl
        inc rax
        jmp wvs_LBB12_182
wvs_LBB12_184:
        mov rdi, qword[rbp - 64]
        mov rsi, qword[rbp - 88]
        lea rdx, [wvs_L_str_11]
        lea rcx, [wvs_L_str_11+4]
        mov r8d, r15d
        call sel_equal
        test eax, eax
        mov ebx, 256
        jne wvs_LBB12_186
        mov rdi, qword[rbp - 64]
        mov rsi, qword[rbp - 88]
        lea rdx, [wvs_L_str_46]
        lea rcx, [wvs_L_str_46+8]
        mov r8d, r15d
        call sel_equal
        test eax, eax
        je wvs_LBB12_189
wvs_LBB12_186:
        xor r13d, r13d
        mov dword[rbp - 44], r15d
        mov qword[rbp - 72], 0
        mov qword[rbp - 80], 0
        mov dword[rbp - 48], 0
        mov dword[rbp - 52], 0
        push 7
        pop rax
        mov r15d, eax
wvs_LBB12_201:
        mov cl, 1
        jmp wvs_LBB12_85
wvs_LBB12_187:
        mov eax, edx
        neg eax
        cmp bl, 45
        cmovne eax, edx
        mov dword[rbp - 44], eax
        jmp wvs_LBB12_167
wvs_LBB12_188:
        test ebx, ebx
        mov eax, 0
        cmovne r13d, eax
        add dword[rbp - 116], r13d
        mov r13, qword[rbp - 136]
        mov rbx, qword[rbp - 112]
        mov r14, qword[rbp - 104]
        mov r15d, dword[rbp - 92]
        jmp wvs_LBB12_8
wvs_LBB12_189:
        mov rdi, qword[rbp - 64]
        mov rsi, qword[rbp - 88]
        lea rdx, [wvs_L_str_47]
        lea rcx, [wvs_L_str_47+4]
        mov r8d, r15d
        call sel_equal
        test eax, eax
        je wvs_LBB12_193
        xor r13d, r13d
        push 1
        pop rax
        mov dword[rbp - 44], eax
        mov qword[rbp - 72], 0
        mov qword[rbp - 80], 0
        mov dword[rbp - 48], 0
        mov dword[rbp - 52], 0
        push 8
        jmp wvs_LBB12_199
wvs_LBB12_191:
        mov rdi, r12
        mov r12, qword[rbp - 128]
        mov rsi, r13
        lea rdx, [wvs_L_str_39]
        lea rcx, [wvs_L_str_39+8]
        mov r8d, r15d
        call sel_equal
        test eax, eax
        je wvs_LBB12_235
        cmp dword[rbp - 160], 0
        je wvs_LBB12_235
        jmp wvs_LBB12_149
wvs_LBB12_193:
        mov rdi, qword[rbp - 64]
        mov rsi, qword[rbp - 88]
        lea rdx, [wvs_L_str_48]
        lea rcx, [wvs_L_str_48+5]
        push 1
        pop r8
        call sel_equal
        test eax, eax
        je wvs_LBB12_195
        xor r13d, r13d
        push 1
        pop rax
        mov dword[rbp - 44], eax
        mov qword[rbp - 72], 0
        mov qword[rbp - 80], 0
        mov dword[rbp - 48], 0
        mov dword[rbp - 52], 0
        push 10
        jmp wvs_LBB12_199
wvs_LBB12_195:
        mov rdi, qword[rbp - 64]
        mov rsi, qword[rbp - 88]
        lea rdx, [wvs_L_str_49]
        lea rcx, [wvs_L_str_49+7]
        push 1
        pop r8
        call sel_equal
        test eax, eax
        je wvs_LBB12_197
        xor r13d, r13d
        push 1
        pop rax
        mov dword[rbp - 44], eax
        mov qword[rbp - 72], 0
        mov qword[rbp - 80], 0
        mov dword[rbp - 48], 0
        mov dword[rbp - 52], 0
        push 9
        jmp wvs_LBB12_199
wvs_LBB12_197:
        mov rdi, qword[rbp - 64]
        mov rsi, qword[rbp - 88]
        lea rdx, [wvs_L_str_50]
        lea rcx, [wvs_L_str_50+8]
        push 1
        pop r8
        call sel_equal
        test eax, eax
        je wvs_LBB12_235
        xor r13d, r13d
        push 1
        pop rax
        mov dword[rbp - 44], eax
        mov qword[rbp - 72], 0
        mov qword[rbp - 80], 0
        mov dword[rbp - 48], 0
        mov dword[rbp - 52], 0
        push 3
wvs_LBB12_199:
        pop rax
        mov r15d, eax
        mov r14, qword[rbp - 104]
        jmp wvs_LBB12_201
wvs_LBB12_202:
        cmp r15d, 1
        je wvs_LBB12_235
        mov rdi, rbx
        call sel_space
        mov r14, qword[rbx]
        mov rcx, qword[rbx + 8]
        cmp r14, rcx
        je wvs_LBB12_234
        movzx eax, byte[r14]
        cmp eax, 41
        je wvs_LBB12_234
        cmp eax, 44
        je wvs_LBB12_234
        cmp r14, rcx
        setb dl
        cmp eax, 43
        sete sil
        test dl, sil
        je wvs_LBB12_222
wvs_LBB12_207:
        lea rax, [r14 + 1]
        mov qword[rbx], rax
        cmp dword[rbp - 160], 0
        je wvs_LBB12_235
        mov al, byte[r14]
        mov byte[rbp - 64], al
        xor ebx, ebx
wvs_LBB12_209:
        cmp rbx, qword[rbp - 104]
        jg wvs_LBB12_233
        mov byte[r13 + rbx], 0
        mov rdi, r12
        mov esi, ebx
        call sel_html
        test rax, rax
        je wvs_LBB12_221
        mov rdi, r12
        mov esi, ebx
        call sel_node
        mov rax, qword[rax + 56]
wvs_LBB12_212:
        test rax, rax
        je wvs_LBB12_221
        movzx r13d, word[rax + 24]
        test r13, r13
        je wvs_LBB12_221
        mov rax, qword[r12 + 56]
        mov ecx, dword[rax]
        test ecx, ecx
        je wvs_LBB12_235
        dec ecx
        mov dword[rax], ecx
        mov rax, r12
        mov r12, qword[r12 + 40]
        shl r13d, 5
        push 64
        pop rcx
        lea r8, [rbp - 368]
        mov rdi, r8
        mov rsi, rax
        rep movsb
        mov dword[rbp - 320], ebx
        mov r15, rax
        mov rax, qword[rax]
        mov ecx, dword[r12 + r13 + 2064]
        mov edx, dword[r12 + r13 + 2084]
        add rcx, rax
        add rdx, rax
        mov qword[rbp - 352], rcx
        mov qword[rbp - 344], rdx
        mov rax, qword[rbp - 208]
        mov qword[rbp - 224], rax
        mov qword[rbp - 216], r14
        lea rdi, [rbp - 224]
        mov rsi, r8
        lea rdx, [rbp - 296]
        mov ecx, dword[rbp - 148]
        call sel_complex
        test eax, eax
        js wvs_LBB12_235
        cmp byte[rbp + rbx - 296], 0
        jne wvs_LBB12_219
        cmp byte[rbp - 64], 43
        je wvs_LBB12_220
        lea rax, [r12 + r13]
        add rax, 2064
        mov r12, r15
        jmp wvs_LBB12_212
wvs_LBB12_219:
        mov rax, qword[rbp - 136]
        mov byte[rax + rbx], 1
wvs_LBB12_220:
        mov r12, r15
wvs_LBB12_221:
        inc rbx
        mov r13, qword[rbp - 136]
        jmp wvs_LBB12_209
wvs_LBB12_222:
        mov r15b, 1
        cmp r14, rcx
        jae wvs_LBB12_226
        cmp eax, 62
        je wvs_LBB12_225
        cmp eax, 126
        je wvs_LBB12_207
        jmp wvs_LBB12_226
wvs_LBB12_225:
        inc r14
        mov qword[rbx], r14
        xor r15d, r15d
wvs_LBB12_226:
        mov qword[rbp - 128], r12
        xor ebx, ebx
        xor r14d, r14d
wvs_LBB12_227:
        cmp rbx, qword[rbp - 104]
        jg wvs_LBB12_232
        movzx r12d, byte[r13 + rbx]
        test r14d, r14d
        je wvs_LBB12_230
        mov rdi, qword[rbp - 128]
        mov esi, ebx
        call sel_html
        test rax, rax
        setne al
        jmp wvs_LBB12_231
wvs_LBB12_230:
        xor eax, eax
wvs_LBB12_231:
        mov byte[r13 + rbx], al
        test r15b, r15b
        mov eax, 0
        cmove r14d, eax
        or r14d, r12d
        inc rbx
        jmp wvs_LBB12_227
wvs_LBB12_232:
        mov r12, qword[rbp - 128]
wvs_LBB12_233:
        mov r14, qword[rbp - 104]
        jmp wvs_LBB12_7
wvs_LBB12_234:
        mov eax, dword[rbp - 116]
        mov dword[rbp - 120], eax
wvs_LBB12_235:
        mov eax, dword[rbp - 120]
        add rsp, 328
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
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
        je wvs_LBB13_1
wvs_LBB13_7:
        mov eax, r13d
        add rsp, 168
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
wvs_LBB13_1:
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
wvs_LBB13_2:
        sub r12, 1
        jb wvs_LBB13_7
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
        js wvs_LBB13_6
        cmp byte[rbp + rbx - 202], 0
        je wvs_LBB13_6
        mov eax, r13d
        inc r13d
        mov rcx, qword[rbp - 48]
        mov qword[rcx + 8*rax], r14
wvs_LBB13_6:
        add r14, 28
        jmp wvs_LBB13_2
wv_table_needed:
        push rbp
        mov rbp, rsp
        cmp dword[rdi], 0
        je wvs_LBB14_1
        cmp dword[rdi + 12], 0
        je wvs_LBB14_5
        push 1
        pop rax
        jmp wvs_LBB14_4
wvs_LBB14_1:
        xor eax, eax
wvs_LBB14_4:
        pop rbp
        ret
wvs_LBB14_5:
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
        je wvs_LBB15_2
        mov eax, r13d
        shl rax, 5
        mov byte[rdi + rax + 2092], r8b
wvs_LBB15_2:
        mov r8d, dword[rdi]
        mov qword[rbp - 112], rdi
        lea rbx, [rdi + 2064]
        lea eax, [r13 + 1]
        push 1
        pop r15
        mov qword[rbp - 120], r8
wvs_LBB15_3:
        inc r13d
        cmp r13d, r8d
        ja wvs_LBB15_38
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
        jne wvs_LBB15_11
        mov rdi, r12
        mov rsi, r14
        lea rdx, [wvs_L_str_3]
        lea rcx, [wvs_L_str_3+2]
        push 1
        pop r8
        call sel_equal
        mov r15b, 21
        test eax, eax
        jne wvs_LBB15_11
        mov rdi, r12
        mov rsi, r14
        lea rdx, [wvs_L_str_5]
        lea rcx, [wvs_L_str_5+2]
        push 1
        pop r8
        call sel_equal
        mov r15b, 22
        test eax, eax
        jne wvs_LBB15_11
        mov rdi, r12
        mov rsi, r14
        lea rdx, [wvs_L_str_4]
        lea rcx, [wvs_L_str_4+2]
        push 1
        pop r8
        call sel_equal
        test eax, eax
        jne wvs_LBB15_11
        mov rdi, r12
        mov rsi, r14
        lea rdx, [wvs_L_str_59]
        lea rcx, [wvs_L_str_59+5]
        push 1
        pop r8
        call sel_equal
        mov r15b, 39
        test eax, eax
        jne wvs_LBB15_11
        mov rdi, r12
        mov rsi, r14
        lea rdx, [wvs_L_str_60]
        lea rcx, [wvs_L_str_60+5]
        push 1
        pop r8
        call sel_equal
        test eax, eax
        jne wvs_LBB15_11
        mov rdi, r12
        mov rsi, r14
        lea rdx, [wvs_L_str_61]
        lea rcx, [wvs_L_str_61+5]
        push 1
        pop r8
        call sel_equal
        test eax, eax
        je wvs_LBB15_13
wvs_LBB15_11:
        mov rax, qword[rbp - 64]
        mov byte[rax + 28], r15b
wvs_LBB15_12:
        push 1
        pop r15
wvs_LBB15_16:
        mov rax, qword[rbp - 104]
        inc eax
        mov r8, qword[rbp - 120]
        jmp wvs_LBB15_3
wvs_LBB15_13:
        mov rax, qword[rbp - 64]
        mov byte[rax + 28], 0
        cmp byte[rax + 30], 0
        push 1
        pop r15
        je wvs_LBB15_16
        cmp dword[rbp - 80], 0
        jne wvs_LBB15_17
        mov rax, qword[rbp - 64]
        test byte[rax + 31], 1
        je wvs_LBB15_16
wvs_LBB15_17:
        mov rdi, r12
        mov rsi, r14
        lea rdx, [wvs_L_str_25]
        lea rcx, [wvs_L_str_25+4]
        mov r8d, r15d
        call sel_equal
        test eax, eax
        jne wvs_LBB15_16
        mov rdi, r12
        mov rsi, r14
        lea rdx, [wvs_L_str_26]
        lea rcx, [wvs_L_str_26+4]
        mov r8d, r15d
        call sel_equal
        test eax, eax
        jne wvs_LBB15_16
        mov rdi, r12
        mov rsi, r14
        lea rdx, [wvs_L_str_27]
        lea rcx, [wvs_L_str_27+4]
        mov r8d, r15d
        call sel_equal
        test eax, eax
        jne wvs_LBB15_16
        mov rdi, r12
        mov rsi, r14
        lea rdx, [wvs_L_str_6]
        lea rcx, [wvs_L_str_6+5]
        mov r8d, r15d
        call sel_equal
        test eax, eax
        jne wvs_LBB15_16
        mov rdi, r12
        mov rsi, r14
        lea rdx, [wvs_L_str_21]
        lea rcx, [wvs_L_str_21+6]
        mov r8d, r15d
        call sel_equal
        test eax, eax
        jne wvs_LBB15_16
        mov rdi, r12
        mov rsi, r14
        lea rdx, [wvs_L_str_22]
        lea rcx, [wvs_L_str_22+5]
        mov r8d, r15d
        call sel_equal
        test eax, eax
        jne wvs_LBB15_16
        mov rdi, r12
        mov rsi, r14
        lea rdx, [wvs_L_str_24]
        lea rcx, [wvs_L_str_24+8]
        mov r8d, r15d
        call sel_equal
        test eax, eax
        jne wvs_LBB15_16
        mov rdi, r12
        mov rsi, r14
        lea rdx, [wvs_L_str_28]
        lea rcx, [wvs_L_str_28+6]
        mov r8d, r15d
        call sel_equal
        test eax, eax
        jne wvs_LBB15_16
        mov rdi, r12
        mov rsi, r14
        lea rdx, [wvs_L_str_29]
        lea rcx, [wvs_L_str_29+4]
        mov r8d, r15d
        call sel_equal
        test eax, eax
        jne wvs_LBB15_16
        mov rax, qword[rbp - 64]
        movzx eax, word[rax + 6]
        mov rcx, qword[rbp - 72]
        and qword[rcx], 0
        and qword[rcx + 8], 0
        mov r12, qword[rbp - 104]
        mov qword[rbp - 48], 0
wvs_LBB15_27:
        test ax, ax
        je wvs_LBB15_33
        cmp qword[rbp - 48], 63
        ja wvs_LBB15_33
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
        jne wvs_LBB15_30
        mov rdi, r15
        mov rsi, qword[rbp - 96]
        lea rdx, [wvs_L_str_27]
        lea rcx, [wvs_L_str_27+4]
        push 1
        pop r8
        call sel_equal
        test eax, eax
        jne wvs_LBB15_34
        mov rcx, qword[rbp - 48]
        mov eax, dword[rbp - 76]
        mov dword[rbp + 4*rcx - 384], eax
        inc rcx
        mov qword[rbp - 48], rcx
        mov rax, qword[rbp - 88]
        movzx eax, word[rax + 6]
        mov rcx, 4294967296
        add r12, rcx
        jmp wvs_LBB15_27
wvs_LBB15_33:
        cmp qword[rbp - 48], 64
        jne wvs_LBB15_34
        jmp wvs_LBB15_12
wvs_LBB15_38:
        xor r12d, r12d
        push 1
        pop rax
wvs_LBB15_39:
        cmp rax, r8
        ja wvs_LBB15_40
        mov rcx, rax
        shl rcx, 5
        cmp byte[rbx + rcx + 28], 22
        jne wvs_LBB15_55
        add rcx, rbx
        movzx esi, word[rcx + 6]
        shl esi, 5
        lea rdx, [rbx + rsi]
        mov sil, byte[rbx + rsi + 28]
        cmp sil, 21
        jne wvs_LBB15_50
        movzx esi, word[rdx + 6]
        shl esi, 5
        lea rdx, [rbx + rsi]
        mov sil, byte[rbx + rsi + 28]
wvs_LBB15_50:
        cmp sil, 39
        jne wvs_LBB15_52
        movzx esi, word[rdx + 6]
        shl esi, 5
        lea rdx, [rbx + rsi]
        mov sil, byte[rbx + rsi + 28]
wvs_LBB15_52:
        cmp sil, 20
        jne wvs_LBB15_55
wvs_LBB15_53:
        cmp rcx, rdx
        je wvs_LBB15_54
        mov sil, byte[rcx + 28]
        mov byte[rcx + 29], sil
        movzx ecx, word[rcx + 6]
        shl ecx, 5
        add rcx, rbx
        jmp wvs_LBB15_53
wvs_LBB15_54:
        mov byte[rdx + 29], 20
        inc r12d
wvs_LBB15_55:
        inc rax
        jmp wvs_LBB15_39
wvs_LBB15_40:
        test r12d, r12d
        mov rsi, qword[rbp - 112]
        je wvs_LBB15_56
        lea rax, [rsi + 2125]
        push 1
        pop rcx
wvs_LBB15_42:
        cmp rcx, r8
        ja wvs_LBB15_56
        cmp byte[rax - 1], 27
        jne wvs_LBB15_46
        movzx edx, word[rax - 23]
        shl edx, 5
        cmp byte[rsi + rdx + 2093], 20
        jne wvs_LBB15_46
        mov byte[rax], 27
wvs_LBB15_46:
        inc rcx
        add rax, 32
        jmp wvs_LBB15_42
wvs_LBB15_56:
        shl r12, 32
wvs_LBB15_57:
        mov rax, r12
        add rsp, 344
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
wvs_LBB15_30:
        mov rax, qword[rbp - 88]
        mov eax, dword[rax + 20]
        add rax, qword[rbp - 56]
        mov rcx, qword[rbp - 72]
        mov rdx, qword[rbp - 96]
        mov qword[rcx], rdx
        mov qword[rcx + 8], rax
wvs_LBB15_34:
        mov rax, qword[rbp - 72]
        add rax, 24
        dec qword[rbp - 48]
        mov rsi, qword[rbp - 56]
wvs_LBB15_35:
        cmp qword[rbp - 48], -1
        je wvs_LBB15_36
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
        jmp wvs_LBB15_35
wvs_LBB15_36:
        mov rax, qword[rbp - 64]
        mov eax, dword[rax + 20]
        mov rcx, qword[rbp - 56]
        add rcx, rax
        mov rax, qword[rbp - 72]
        mov qword[rax + 1040], r14
        mov qword[rax + 1048], rcx
        jmp wvs_LBB15_57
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
wvs_LBB16_1:
        cmp r10d, r9d
        jae wvs_LBB16_6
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
        je wvs_LBB16_3
        jb wvs_LBB16_9
        mov r9d, ebx
        mov r11d, r10d
wvs_LBB16_9:
        mov r10d, r11d
        jmp wvs_LBB16_1
wvs_LBB16_3:
        test edx, edx
        je wvs_LBB16_5
        mov r11d, dword[rdi + 8*rbx + 264244]
wvs_LBB16_5:
        shl r11, 5
        movzx eax, byte[rdi + r11 + 2093]
wvs_LBB16_6:
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
sel_html:
        push rbp
        mov rbp, rsp
        cmp esi, dword[rdi + 48]
        jne wvs_LBB17_2
        lea rax, [rdi + 16]
        add rdi, 24
        jmp wvs_LBB17_3
wvs_LBB17_2:
        mov rcx, qword[rdi + 8]
        movsxd rdx, esi
        shl rdx, 4
        lea rax, [rcx + rdx]
        lea rdi, [rcx + rdx]
        add rdi, 8
wvs_LBB17_3:
        mov rdx, qword[rdi]
        mov rax, qword[rax]
        pop rbp
        ret
sel_space:
        push rbp
        mov rbp, rsp
        mov rax, qword[rdi]
        mov rcx, qword[rdi + 8]
wvs_LBB18_1:
        cmp rax, rcx
        jae wvs_LBB18_4
        cmp byte[rax], 32
        ja wvs_LBB18_4
        inc rax
        mov qword[rdi], rax
        jmp wvs_LBB18_1
wvs_LBB18_4:
        pop rbp
        ret
sel_name:
        push rbp
        mov rbp, rsp
        mov rax, qword[rdi]
        mov rcx, qword[rdi + 8]
        mov rdx, rax
wvs_LBB19_1:
        cmp rdx, rcx
        jae wvs_LBB19_7
        movzx r8d, byte[rdx]
        lea r9d, [r8 - 65]
        mov esi, r8d
        or esi, 32
        cmp r9b, 26
        cmovae esi, r8d
        cmp esi, 127
        ja wvs_LBB19_6
        cmp esi, 45
        je wvs_LBB19_6
        cmp esi, 95
        je wvs_LBB19_6
        lea r8d, [rsi - 97]
        cmp r8d, 26
        setb r8b
        add esi, -48
        cmp esi, 10
        setb sil
        or sil, r8b
        cmp sil, 1
        jne wvs_LBB19_7
wvs_LBB19_6:
        inc rdx
        mov qword[rdi], rdx
        jmp wvs_LBB19_1
wvs_LBB19_7:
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
        je wvs_LBB20_6
        mov r15, rax
        mov rsi, rdx
        mov qword[rbx + 48], rax
        mov qword[rbx], rax
        mov qword[rbx + 8], rax
        mov rax, qword[r14]
        mov rcx, r15
wvs_LBB20_2:
        dec rcx
        lea rdx, [rcx + 1]
        cmp rdx, rax
        jbe wvs_LBB20_5
        cmp byte[rcx], 60
        je wvs_LBB20_5
        mov qword[rbx], rcx
        jmp wvs_LBB20_2
wvs_LBB20_5:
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
wvs_LBB20_6:
        mov rax, rbx
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
css_match_attr:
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
        je wvs_LBB21_25
        mov r14d, edx
        push 1
        pop rax
        test r14b, r14b
        je wvs_LBB21_2
        mov rbx, rsi
        mov r13, rdi
        cmp r14d, 61
        jne wvs_LBB21_4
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
wvs_LBB21_2:
        mov r12d, eax
        jmp wvs_LBB21_25
wvs_LBB21_4:
        mov rdx, r8
        sub rdx, rcx
        test edx, edx
        je wvs_LBB21_25
        mov dword[rbp - 44], r9d
        mov rax, rbx
        sub rax, r13
        movsxd r15, edx
        cmp rax, r15
        jl wvs_LBB21_25
        cmp r14b, 36
        mov qword[rbp - 64], r8
        mov qword[rbp - 56], rcx
        je wvs_LBB21_19
        movzx edx, r14b
        cmp edx, 124
        je wvs_LBB21_17
        cmp edx, 126
        jne wvs_LBB21_20
        lea r14, [rbp - 80]
        mov r15d, dword[rbp - 44]
wvs_LBB21_10:
        cmp r13, rbx
        jae wvs_LBB21_25
        mov rdi, r14
        call sel_space
        mov rdi, qword[rbp - 80]
        mov rbx, qword[rbp - 72]
        mov r13, rdi
        mov rcx, qword[rbp - 64]
        mov rdx, qword[rbp - 56]
wvs_LBB21_12:
        cmp r13, rbx
        jae wvs_LBB21_15
        cmp byte[r13], 33
        jb wvs_LBB21_15
        inc r13
        jmp wvs_LBB21_12
wvs_LBB21_15:
        mov qword[rbp - 80], r13
        mov rsi, r13
        mov r8d, r15d
        call sel_equal
        test eax, eax
        je wvs_LBB21_10
wvs_LBB21_16:
        push 1
        pop r12
        jmp wvs_LBB21_25
wvs_LBB21_17:
        cmp rax, r15
        jle wvs_LBB21_20
        cmp byte[r13 + r15], 45
        je wvs_LBB21_20
        jmp wvs_LBB21_24
wvs_LBB21_19:
        mov r13, rbx
        sub r13, r15
wvs_LBB21_20:
        mov r12, r13
        not r12
        add r12, rbx
wvs_LBB21_21:
        lea rsi, [r15 + r13]
        mov rdi, r13
        mov rdx, rcx
        mov rcx, r8
        mov r8d, dword[rbp - 44]
        call sel_equal
        test eax, eax
        jne wvs_LBB21_16
        cmp r14d, 42
        jne wvs_LBB21_24
        inc r13
        cmp r12, r15
        lea r12, [r12 - 1]
        mov r8, qword[rbp - 64]
        mov rcx, qword[rbp - 56]
        jge wvs_LBB21_21
wvs_LBB21_24:
        xor r12d, r12d
wvs_LBB21_25:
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
