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
        mov qword[rbp - 104], rdi
        mov r12d, dword[rdi]
        cmp r12, 8191
        ja wvs_LBB5_95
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
        jg wvs_LBB5_95
        mov r14, qword[rbp - 104]
        mov r13d, dword[r14 + 4]
        test r8d, r8d
        mov qword[rbp - 48], r9
        je wvs_LBB5_29
        lea rax, [r14 + 2064]
        mov qword[rbp - 64], rax
        xor ebx, ebx
wvs_LBB5_8:
        test r13d, r13d
        je wvs_LBB5_95
        cmp ebx, 63
        ja wvs_LBB5_95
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
        mov qword[rbp - 96], rcx
        test r13d, r13d
        mov qword[rbp - 128], rsi
        je wvs_LBB5_30
        mov qword[rbp - 64], r13
        mov r10, r13
        shl r10, 5
        mov r13d, dword[r14 + r10 + 2064]
        add r13, rsi
        mov qword[rbp - 112], r10
        movzx eax, word[r14 + r10 + 2068]
        mov rcx, r13
        sub rcx, rax
        mov qword[rbp - 72], rcx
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
        mov rdx, qword[rbp - 72]
        mov rcx, r13
        call sel_equal
        mov r9, qword[rbp - 48]
        test eax, eax
        jne wvs_LBB5_41
wvs_LBB5_36:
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
        mov rdi, qword[rbp - 72]
        mov rsi, r13
        call sel_equal
        test eax, eax
        mov r9, qword[rbp - 48]
        jne wvs_LBB5_41
        lea rdx, [wvs_L_str_5]
        lea rcx, [wvs_L_str_5+2]
        push 1
        pop r8
        mov rdi, qword[rbp - 72]
        mov rsi, r13
        call sel_equal
        mov r9, qword[rbp - 48]
        test eax, eax
        je wvs_LBB5_42
wvs_LBB5_41:
        lea rax, [r14 + 2064]
        mov rcx, qword[rbp - 112]
        movzx eax, word[rax + rcx + 6]
        mov qword[rbp - 64], rax
        jmp wvs_LBB5_42
wvs_LBB5_11:
        mov byte[r12 + 30], 1
        mov r8, qword[rbp - 48]
        mov rax, r8
        mov r10, r14
        sub rax, r14
        mov rcx, qword[rbp - 88]
        add rax, rcx
        cmp rax, 2
        mov r14, qword[rbp - 104]
        mov r11, r12
        jl wvs_LBB5_28
        cmp word[r11 + 10], 0
        jne wvs_LBB5_28
        mov eax, dword[r11 + 20]
        add rax, r10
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
        or byte[r11 + 31], 8
wvs_LBB5_28:
        mov r12, r14
        mov eax, dword[r14 + 8]
        lea ecx, [rax + 1]
        mov dword[r14 + 8], ecx
        sub r8d, r10d
        mov dword[r14 + 8*rax + 264240], r8d
        mov dword[r14 + 8*rax + 264244], r13d
        movzx eax, word[r11 + 6]
        jmp wvs_LBB5_94
wvs_LBB5_30:
        mov qword[rbp - 64], 0
        mov rbx, qword[rbp - 88]
wvs_LBB5_42:
        lea rax, [r14 + 2064]
        mov qword[rbp - 88], rax
        inc r12
        mov dword[r14], r12d
        shl r12, 5
        add r12, r14
        add r12, 2064
        mov eax, r9d
        mov rcx, qword[rbp - 128]
        sub eax, ecx
        mov dword[r12], eax
        mov rsi, qword[rbp - 96]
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
        mov qword[rbp - 72], r12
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
        mov rdx, qword[rbp - 72]
        mov word[rdx + 4], bx
        mov rdi, qword[rbp - 64]
        mov word[rdx + 6], di
        mov eax, edi
        shl rax, 5
        mov r8, qword[rbp - 88]
        movzx ecx, word[r8 + rax + 10]
        inc ecx
        mov word[r8 + rax + 10], cx
        mov word[rdx + 8], cx
        and word[rdx + 26], 0
        and word[rdx + 10], 0
        lea rcx, [r8 + rax]
        mov qword[rbp - 112], rcx
        movzx ecx, word[r8 + rax + 26]
        mov word[rdx + 24], cx
        mov ecx, dword[r14]
        mov dword[rbp - 116], ecx
        mov word[r8 + rax + 26], cx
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
        and ebx, 1023
        movzx r12d, word[r14 + 2*rbx + 16]
        mov word[rbp - 74], r12w
wvs_LBB5_48:
        test r12w, r12w
        je wvs_LBB5_52
        movzx r14d, r12w
        mov eax, r14d
        shl eax, 5
        lea r13, [r8 + rax]
        movzx eax, word[r8 + rax + 6]
        cmp edi, eax
        jne wvs_LBB5_51
        mov esi, dword[r13]
        add rsi, qword[rbp - 128]
        movzx eax, word[r13 + 4]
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
        jne wvs_LBB5_53
wvs_LBB5_51:
        movzx r12d, word[r13 + 18]
        jmp wvs_LBB5_48
wvs_LBB5_52:
        mov rsi, qword[rbp - 72]
        and word[rsi + 16], 0
        movzx eax, word[rbp - 74]
        mov word[rsi + 18], ax
        mov r12, qword[rbp - 104]
        mov eax, dword[rbp - 116]
        mov word[r12 + 2*rbx + 16], ax
        mov r14d, eax
        jmp wvs_LBB5_54
wvs_LBB5_53:
        mov eax, r12d
        mov r12, qword[rbp - 104]
        mov rsi, qword[rbp - 72]
wvs_LBB5_54:
        mov word[rsi + 12], ax
        mov ecx, r14d
        shl rcx, 5
        movzx eax, word[r8 + rcx + 16]
        lea edx, [rax + 1]
        mov word[r8 + rcx + 16], dx
        mov word[rsi + 14], dx
        mov rcx, qword[rbp - 112]
        movzx ecx, byte[rcx + 31]
        test cl, 16
        mov r14, rsi
        jne wvs_LBB5_58
        test cl, 32
        je wvs_LBB5_59
        test ax, ax
        je wvs_LBB5_57
wvs_LBB5_58:
        mov al, byte[rbp - 49]
        or al, 16
        mov byte[r14 + 31], al
wvs_LBB5_59:
        lea rdx, [wvs_L_str_8]
        lea rcx, [wvs_L_str_8+8]
        push 1
        pop r8
        mov rdi, r15
        mov rsi, r9
        mov rbx, r9
        call sel_equal
        test eax, eax
        je wvs_LBB5_62
        lea rdx, [wvs_L_str_9]
        lea rcx, [wvs_L_str_9+8]
        mov rdi, rbx
        mov rsi, qword[rbp - 96]
        call sel_attr
        test rax, rax
        je wvs_LBB5_62
        or byte[r14 + 31], 32
wvs_LBB5_62:
        lea rdx, [wvs_L_str_10]
        lea rcx, [wvs_L_str_10+8]
        push 1
        pop r8
        mov rdi, r15
        mov rsi, rbx
        call sel_equal
        test eax, eax
        je wvs_LBB5_65
        lea rdx, [wvs_L_str_9]
        lea rcx, [wvs_L_str_9+8]
        mov rdi, rbx
        mov rsi, qword[rbp - 96]
        call sel_attr
        test rax, rax
        je wvs_LBB5_65
        or byte[r14 + 31], 64
wvs_LBB5_65:
        mov rax, qword[rbp - 96]
        cmp rax, rbx
        mov rsi, rbx
        jbe wvs_LBB5_67
        cmp byte[rax - 1], 47
        je wvs_LBB5_86
wvs_LBB5_67:
        lea rdx, [wvs_L_str_11]
        lea rcx, [wvs_L_str_11+3]
        push 1
        pop r8
        mov rdi, r15
        call sel_equal
        mov rsi, qword[rbp - 48]
        test eax, eax
        jne wvs_LBB5_86
        lea rdx, [wvs_L_str_12]
        lea rcx, [wvs_L_str_12+2]
        push 1
        pop r8
        mov rdi, r15
        call sel_equal
        mov rsi, qword[rbp - 48]
        test eax, eax
        jne wvs_LBB5_86
        lea rdx, [wvs_L_str_13]
        lea rcx, [wvs_L_str_13+2]
        push 1
        pop r8
        mov rdi, r15
        call sel_equal
        mov rsi, qword[rbp - 48]
        test eax, eax
        jne wvs_LBB5_86
        lea rdx, [wvs_L_str_14]
        lea rcx, [wvs_L_str_14+5]
        push 1
        pop r8
        mov rdi, r15
        call sel_equal
        mov rsi, qword[rbp - 48]
        test eax, eax
        jne wvs_LBB5_86
        lea rdx, [wvs_L_str_15]
        lea rcx, [wvs_L_str_15+4]
        push 1
        pop r8
        mov rdi, r15
        call sel_equal
        mov rsi, qword[rbp - 48]
        test eax, eax
        jne wvs_LBB5_86
        lea rdx, [wvs_L_str_16]
        lea rcx, [wvs_L_str_16+4]
        push 1
        pop r8
        mov rdi, r15
        call sel_equal
        mov rsi, qword[rbp - 48]
        test eax, eax
        jne wvs_LBB5_86
        lea rdx, [wvs_L_str_17]
        lea rcx, [wvs_L_str_17+4]
        push 1
        pop r8
        mov rdi, r15
        call sel_equal
        mov rsi, qword[rbp - 48]
        test eax, eax
        jne wvs_LBB5_86
        lea rdx, [wvs_L_str_18]
        lea rcx, [wvs_L_str_18+4]
        push 1
        pop r8
        mov rdi, r15
        call sel_equal
        mov rsi, qword[rbp - 48]
        test eax, eax
        jne wvs_LBB5_86
        lea rdx, [wvs_L_str_19]
        lea rcx, [wvs_L_str_19+5]
        push 1
        pop r8
        mov rdi, r15
        call sel_equal
        mov rsi, qword[rbp - 48]
        test eax, eax
        jne wvs_LBB5_86
        lea rdx, [wvs_L_str_20]
        lea rcx, [wvs_L_str_20+3]
        push 1
        pop r8
        mov rdi, r15
        call sel_equal
        mov rsi, qword[rbp - 48]
        test eax, eax
        jne wvs_LBB5_86
        lea rdx, [wvs_L_str_21]
        lea rcx, [wvs_L_str_21+5]
        push 1
        pop r8
        mov rdi, r15
        call sel_equal
        mov rsi, qword[rbp - 48]
        test eax, eax
        jne wvs_LBB5_86
        lea rdx, [wvs_L_str_22]
        lea rcx, [wvs_L_str_22+6]
        push 1
        pop r8
        mov rdi, r15
        call sel_equal
        mov rsi, qword[rbp - 48]
        test eax, eax
        jne wvs_LBB5_86
        lea rdx, [wvs_L_str_23]
        lea rcx, [wvs_L_str_23+5]
        push 1
        pop r8
        mov rdi, r15
        call sel_equal
        mov rsi, qword[rbp - 48]
        test eax, eax
        jne wvs_LBB5_86
        lea rdx, [wvs_L_str_24]
        lea rcx, [wvs_L_str_24+3]
        push 1
        pop r8
        mov rdi, r15
        call sel_equal
        mov rsi, qword[rbp - 48]
        test eax, eax
        jne wvs_LBB5_86
        lea rdx, [wvs_L_str_25]
        lea rcx, [wvs_L_str_25+6]
        push 1
        pop r8
        mov rdi, r15
        call sel_equal
        mov rsi, qword[rbp - 48]
        test eax, eax
        jne wvs_LBB5_86
        lea rdx, [wvs_L_str_6]
        lea rcx, [wvs_L_str_6+5]
        push 1
        pop r8
        mov rdi, r15
        call sel_equal
        mov rsi, qword[rbp - 48]
        test eax, eax
        jne wvs_LBB5_86
        lea rdx, [wvs_L_str_26]
        lea rcx, [wvs_L_str_26+5]
        push 1
        pop r8
        mov rdi, r15
        call sel_equal
        mov rsi, qword[rbp - 48]
        test eax, eax
        jne wvs_LBB5_86
        lea rdx, [wvs_L_str_27]
        lea rcx, [wvs_L_str_27+6]
        push 1
        pop r8
        mov rdi, r15
        call sel_equal
        mov rsi, qword[rbp - 48]
        test eax, eax
        jne wvs_LBB5_86
        lea rdx, [wvs_L_str_28]
        lea rcx, [wvs_L_str_28+8]
        push 1
        pop r8
        mov rdi, r15
        call sel_equal
        mov rsi, qword[rbp - 48]
        test eax, eax
        je wvs_LBB5_93
wvs_LBB5_86:
        lea rdx, [wvs_L_str_25]
        lea rcx, [wvs_L_str_25+6]
        push 1
        pop r8
        mov rdi, r15
        mov rbx, rsi
        call sel_equal
        test eax, eax
        jne wvs_LBB5_87
        lea rdx, [wvs_L_str_6]
        lea rcx, [wvs_L_str_6+5]
        push 1
        pop r8
        mov rdi, r15
        mov rsi, rbx
        call sel_equal
        test eax, eax
        jne wvs_LBB5_87
        lea rdx, [wvs_L_str_26]
        lea rcx, [wvs_L_str_26+5]
        push 1
        pop r8
        mov rdi, r15
        mov rsi, rbx
        call sel_equal
        test eax, eax
        jne wvs_LBB5_87
        lea rdx, [wvs_L_str_28]
        lea rcx, [wvs_L_str_28+8]
        push 1
        pop r8
        mov rdi, r15
        mov rsi, rbx
        call sel_equal
        test eax, eax
        jne wvs_LBB5_87
        lea rdx, [wvs_L_str_27]
        lea rcx, [wvs_L_str_27+6]
        push 1
        pop r8
        mov rdi, r15
        mov rsi, rbx
        call sel_equal
        test eax, eax
        jne wvs_LBB5_87
        or byte[r14 + 31], 8
wvs_LBB5_87:
        mov rax, qword[rbp - 64]
wvs_LBB5_94:
        mov dword[r12 + 4], eax
wvs_LBB5_95:
        add rsp, 88
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
wvs_LBB5_57:
        lea rdx, [wvs_L_str_7]
        lea rcx, [wvs_L_str_7+6]
        push 1
        pop r8
        mov rdi, r15
        mov rsi, r9
        call sel_equal
        mov r9, qword[rbp - 48]
        test eax, eax
        je wvs_LBB5_58
        jmp wvs_LBB5_59
wvs_LBB5_38:
        mov r9, qword[rbp - 48]
        jmp wvs_LBB5_42
wvs_LBB5_93:
        mov eax, dword[r12]
        jmp wvs_LBB5_94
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
wv_inactive:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov rbx, rsi
        mov r14, rdi
        sub edx, ebx
        mov esi, edx
        call sel_index
        test rax, rax
        je wvs_LBB9_1
        mov ecx, dword[rax]
        add rbx, rcx
        movzx ecx, word[rax + 4]
        mov rdx, rbx
        sub rdx, rcx
        mov rdi, r14
        mov rsi, rax
        mov rcx, rbx
        pop rbx
        pop r14
        pop rbp
        jmp sel_inactive
wvs_LBB9_1:
        xor eax, eax
        pop rbx
        pop r14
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
sel_inactive:
        test rsi, rsi
        je wvs_LBB11_1
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov r14, rcx
        mov r15, rdx
        mov rbx, rsi
        mov r12, rdi
        lea rdx, [wvs_L_str_2]
        lea rcx, [wvs_L_str_2+6]
        push 1
        pop r8
        mov rdi, r15
        mov rsi, r14
        call sel_equal
        test eax, eax
        je wvs_LBB11_5
        movzx eax, word[rbx + 6]
        shl eax, 5
        mov al, byte[r12 + rax + 2095]
        shr al, 6
wvs_LBB11_8:
        and al, 1
        jmp wvs_LBB11_9
wvs_LBB11_1:
        xor eax, eax
        jmp wvs_LBB11_2
wvs_LBB11_5:
        lea rdx, [wvs_L_str_10]
        lea rcx, [wvs_L_str_10+8]
        push 1
        pop r8
        mov rdi, r15
        mov rsi, r14
        call sel_equal
        test eax, eax
        je wvs_LBB11_7
        xor eax, eax
wvs_LBB11_9:
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
wvs_LBB11_2:
        movzx eax, al
        ret
wvs_LBB11_7:
        mov al, byte[rbx + 31]
        shr al, 4
        jmp wvs_LBB11_8
wv_checked:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov ebx, edx
        call sel_index
        test rax, rax
        je wvs_LBB12_2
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
wvs_LBB12_2:
        add rsp, 8
        pop rbx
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
wvs_LBB13_1:
        cmp r14, rax
        jae wvs_LBB13_2
        mov dil, byte[r14]
        test r8b, r8b
        je wvs_LBB13_11
        cmp dil, r8b
        movzx edi, r8b
        cmove edi, ecx
        jmp wvs_LBB13_23
wvs_LBB13_11:
        movzx r8d, dil
        cmp r8d, 34
        je wvs_LBB13_23
        cmp r8d, 39
        je wvs_LBB13_23
        cmp r8d, 40
        jne wvs_LBB13_15
        inc edx
        jmp wvs_LBB13_22
wvs_LBB13_15:
        cmp dil, 41
        sete r8b
        test edx, edx
        setne r9b
        and r9b, r8b
        cmp r9b, 1
        jne wvs_LBB13_17
        dec edx
        jmp wvs_LBB13_22
wvs_LBB13_17:
        cmp dil, 91
        jne wvs_LBB13_19
        inc esi
        jmp wvs_LBB13_22
wvs_LBB13_19:
        cmp dil, 93
        sete r8b
        test esi, esi
        setne r9b
        and r9b, r8b
        cmp r9b, 1
        jne wvs_LBB13_21
        dec esi
        jmp wvs_LBB13_22
wvs_LBB13_21:
        test esi, esi
        setne r8b
        test edx, edx
        setne r9b
        cmp dil, 44
        setne dil
        or r9b, r8b
        or r9b, dil
        cmp r9b, 1
        jne wvs_LBB13_3
wvs_LBB13_22:
        xor edi, edi
wvs_LBB13_23:
        inc r14
        mov r8d, edi
        jmp wvs_LBB13_1
wvs_LBB13_2:
        mov r14, rax
wvs_LBB13_3:
        mov rax, r14
wvs_LBB13_4:
        mov rcx, rax
        mov rdx, rax
        sub rdx, rbx
        jbe wvs_LBB13_6
        lea rax, [rcx - 1]
        cmp byte[rcx - 1], 33
        jb wvs_LBB13_4
wvs_LBB13_6:
        mov r12, -4294967296
        mov qword[rbp - 48], rbx
        mov qword[rbp - 40], rcx
        mov rsi, rbx
        mov rax, r12
        cmp rdx, 255
        jg wvs_LBB13_8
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
wvs_LBB13_8:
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
        mov r14, rsi
        mov r15, rdi
        test rsi, rsi
        je wvs_LBB14_2
        movsxd rax, dword[r14 + 48]
        jmp wvs_LBB14_3
wvs_LBB14_2:
        push -1
        pop rax
wvs_LBB14_3:
        mov qword[rbp - 144], rax
        mov rax, qword[r15]
        mov qword[rbp - 208], rax
        xor ebx, ebx
wvs_LBB14_4:
        cmp rbx, qword[rbp - 144]
        jg wvs_LBB14_6
        mov rdi, r14
        mov esi, ebx
        call sel_html
        test rax, rax
        setne byte[r13 + rbx]
        inc rbx
        jmp wvs_LBB14_4
wvs_LBB14_6:
        mov rax, qword[rbp - 160]
        dec eax
        mov dword[rbp - 148], eax
        push -1
        pop rax
        mov dword[rbp - 136], eax
        mov dword[rbp - 132], 0
        mov qword[rbp - 112], r13
        mov qword[rbp - 120], r14
        mov qword[rbp - 72], r15
wvs_LBB14_7:
        mov rdi, r15
        call sel_space
        xor r12d, r12d
        push 6
        pop r14
wvs_LBB14_8:
        mov rax, qword[r15]
        mov rcx, qword[r15 + 8]
wvs_LBB14_9:
        inc r12d
        cmp rax, rcx
        jae wvs_LBB14_236
        mov dl, byte[rax]
        cmp dl, 33
        jb wvs_LBB14_236
        movzx esi, dl
        cmp dl, 62
        ja wvs_LBB14_13
        mov rdi, 4611714605729710080
        bt rdi, rsi
        jb wvs_LBB14_236
wvs_LBB14_13:
        cmp esi, 126
        je wvs_LBB14_236
        cmp dl, 35
        je wvs_LBB14_21
        cmp esi, 46
        je wvs_LBB14_22
        cmp esi, 91
        je wvs_LBB14_25
        cmp esi, 58
        je wvs_LBB14_29
        cmp r12d, 1
        jne wvs_LBB14_268
        cmp dl, 42
        jne wvs_LBB14_36
        inc rax
        mov qword[r15], rax
        jmp wvs_LBB14_9
wvs_LBB14_21:
        mov dword[rbp - 100], r12d
        mov ebx, 65536
        push 2
        jmp wvs_LBB14_23
wvs_LBB14_22:
        mov dword[rbp - 100], r12d
        mov ebx, 256
        push 1
wvs_LBB14_23:
        pop rcx
        mov r12d, ecx
        inc rax
        mov qword[r15], rax
        jmp wvs_LBB14_37
wvs_LBB14_25:
        inc rax
        mov qword[r15], rax
        mov rdi, r15
        call sel_space
        mov rdi, r15
        call sel_name
        cmp rax, rdx
        je wvs_LBB14_268
        mov rbx, rax
        mov r14, rdx
        mov rdi, r15
        call sel_space
        mov rax, qword[r15]
        mov rcx, qword[r15 + 8]
        mov dword[rbp - 52], 0
        cmp rax, rcx
        jae wvs_LBB14_48
        mov dl, byte[rax]
        cmp dl, 93
        jne wvs_LBB14_44
        mov qword[rbp - 96], r14
        mov qword[rbp - 80], rbx
        mov dword[rbp - 100], r12d
        inc rax
        mov qword[r15], rax
        mov ebx, 256
        mov cl, 1
        xor r15d, r15d
        push 1
        pop rax
        mov dword[rbp - 44], eax
        mov qword[rbp - 64], 0
        mov qword[rbp - 88], 0
        mov dword[rbp - 48], 0
        mov dword[rbp - 52], 0
        jmp wvs_LBB14_67
wvs_LBB14_29:
        inc rax
        mov qword[r15], rax
        mov rdi, r15
        call sel_name
        mov rbx, rax
        mov qword[rbp - 96], rdx
        mov rax, qword[r15]
        cmp rax, qword[r15 + 8]
        mov dword[rbp - 100], r12d
        mov qword[rbp - 80], rbx
        jae wvs_LBB14_39
        cmp byte[rax], 40
        jne wvs_LBB14_39
        inc rax
        mov qword[r15], rax
        mov rdi, rbx
        mov rsi, qword[rbp - 96]
        lea rdx, [wvs_L_str_34]
        lea rcx, [wvs_L_str_34+4]
        push 1
        pop rbx
        mov r8d, ebx
        call sel_equal
        test eax, eax
        je wvs_LBB14_148
        mov rdi, r15
        call sel_space
        mov rax, qword[r15]
        cmp rax, qword[r15 + 8]
        jae wvs_LBB14_142
        movzx eax, byte[rax]
        cmp eax, 39
        je wvs_LBB14_35
        cmp eax, 34
        jne wvs_LBB14_142
wvs_LBB14_35:
        mov rdi, r15
        call sel_quoted
        jmp wvs_LBB14_143
wvs_LBB14_36:
        mov dword[rbp - 100], r12d
        xor r12d, r12d
        push 1
        pop rbx
wvs_LBB14_37:
        mov rdi, r15
        call sel_name
        mov qword[rbp - 80], rax
        cmp rax, rdx
        je wvs_LBB14_268
        mov qword[rbp - 96], rdx
        mov cl, 1
        xor r15d, r15d
        push 1
        pop rax
        mov dword[rbp - 44], eax
        mov qword[rbp - 64], 0
        mov qword[rbp - 88], 0
        mov dword[rbp - 48], 0
        mov dword[rbp - 52], 0
        jmp wvs_LBB14_69
wvs_LBB14_39:
        mov rdi, rbx
        mov r15, qword[rbp - 96]
        mov rsi, r15
        lea rdx, [wvs_L_str_45]
        lea rcx, [wvs_L_str_45+13]
        push 1
        pop r8
        call sel_equal
        mov r14, rbx
        mov ebx, 256
        test eax, eax
        je wvs_LBB14_42
        xor r15d, r15d
        push 1
        pop rax
        mov dword[rbp - 44], eax
        mov qword[rbp - 64], 0
        mov qword[rbp - 88], 0
        xor ecx, ecx
wvs_LBB14_41:
        mov dword[rbp - 48], 0
        mov dword[rbp - 52], 0
        push 6
        jmp wvs_LBB14_68
wvs_LBB14_42:
        mov rdi, r14
        mov rsi, r15
        lea rdx, [wvs_L_str_46]
        lea rcx, [wvs_L_str_46+12]
        push 1
        pop r8
        call sel_equal
        test eax, eax
        je wvs_LBB14_140
        xor r15d, r15d
        push 1
        pop rax
        mov dword[rbp - 44], eax
        mov qword[rbp - 64], 0
        mov qword[rbp - 88], 0
        xor ecx, ecx
        mov dword[rbp - 48], 0
        mov dword[rbp - 52], 0
        push 7
        jmp wvs_LBB14_68
wvs_LBB14_44:
        movzx esi, dl
        mov dword[rbp - 52], esi
        and esi, -3
        cmp esi, 124
        je wvs_LBB14_47
        movzx edx, dl
        add edx, -36
        cmp edx, 58
        ja wvs_LBB14_48
        mov rsi, 288230376151711809
        bt rsi, rdx
        jae wvs_LBB14_48
wvs_LBB14_47:
        inc rax
        mov qword[r15], rax
wvs_LBB14_48:
        cmp rax, rcx
        jae wvs_LBB14_268
        cmp byte[rax], 61
        jne wvs_LBB14_268
        inc rax
        mov qword[r15], rax
        mov rdi, r15
        call sel_space
        mov rax, qword[r15]
        cmp rax, qword[r15 + 8]
        jae wvs_LBB14_54
        movzx eax, byte[rax]
        cmp eax, 39
        je wvs_LBB14_53
        cmp eax, 34
        jne wvs_LBB14_54
wvs_LBB14_53:
        mov rdi, r15
        call sel_quoted
        mov qword[rbp - 64], rdx
        jmp wvs_LBB14_56
wvs_LBB14_54:
        mov rdi, r15
        call sel_name
        mov rcx, rax
        mov qword[rbp - 64], rdx
        cmp rcx, rdx
        je wvs_LBB14_268
        mov rax, rcx
wvs_LBB14_56:
        test rax, rax
        je wvs_LBB14_268
        mov qword[rbp - 88], rax
        mov rdi, r15
        call sel_space
        mov rax, qword[r15]
        mov dword[rbp - 48], 0
        cmp rax, qword[r15 + 8]
        jae wvs_LBB14_64
        movzx ecx, byte[rax]
        push 1
        pop rdx
        cmp ecx, 73
        je wvs_LBB14_63
        cmp ecx, 115
        je wvs_LBB14_62
        cmp ecx, 105
        je wvs_LBB14_63
        cmp ecx, 83
        jne wvs_LBB14_64
wvs_LBB14_62:
        xor edx, edx
wvs_LBB14_63:
        inc rax
        mov qword[r15], rax
        mov dword[rbp - 48], edx
wvs_LBB14_64:
        mov rdi, r15
        call sel_space
        mov rax, qword[r15]
        cmp rax, qword[r15 + 8]
        jae wvs_LBB14_268
        cmp byte[rax], 93
        jne wvs_LBB14_268
        mov qword[rbp - 96], r14
        mov qword[rbp - 80], rbx
        mov dword[rbp - 100], r12d
        inc rax
        mov qword[r15], rax
        mov ebx, 256
        mov cl, 1
        xor r15d, r15d
        push 1
        pop rax
        mov dword[rbp - 44], eax
wvs_LBB14_67:
        push 3
wvs_LBB14_68:
        pop rax
        mov r12d, eax
wvs_LBB14_69:
        add dword[rbp - 132], ebx
        mov eax, r15d
        neg eax
        mov qword[rbp - 176], r15
        cmovs eax, r15d
        mov dword[rbp - 164], eax
        test cl, cl
        push 12
        pop rcx
        push 6
        pop rax
        cmovne rcx, rax
        mov qword[rbp - 200], rcx
        push 16
        pop rcx
        push 10
        pop rax
        cmovne rcx, rax
        mov qword[rbp - 192], rcx
        push 14
        pop rcx
        push 8
        pop rax
        cmovne rcx, rax
        mov qword[rbp - 184], rcx
        xor r14d, r14d
        mov r15, qword[rbp - 120]
wvs_LBB14_70:
        cmp r14, qword[rbp - 144]
        jg wvs_LBB14_222
        cmp byte[r13 + r14], 0
        je wvs_LBB14_135
        mov rdi, r15
        mov esi, r14d
        call sel_node
        mov rbx, rax
        lea eax, [r12 - 6]
        cmp eax, 3
        jb wvs_LBB14_83
        cmp r12d, 12
        je wvs_LBB14_114
        cmp r12d, 1
        je wvs_LBB14_86
        cmp r12d, 2
        je wvs_LBB14_117
        cmp r12d, 4
        je wvs_LBB14_89
        cmp r12d, 5
        mov r15, qword[rbp - 120]
        je wvs_LBB14_104
        cmp r12d, 9
        je wvs_LBB14_87
        cmp r12d, 10
        je wvs_LBB14_96
        cmp r12d, 11
        je wvs_LBB14_100
        test r12d, r12d
        jne wvs_LBB14_118
        mov rdi, qword[rbx]
        mov rsi, qword[rbx + 8]
        mov rdx, qword[rbp - 80]
        mov rcx, qword[rbp - 96]
        jmp wvs_LBB14_98
wvs_LBB14_83:
        mov rax, qword[rbx + 56]
        test rax, rax
        je wvs_LBB14_116
        mov rcx, qword[rbp - 200]
        movzx ecx, word[rax + rcx]
        shl ecx, 5
        add rcx, qword[r15 + 40]
        mov rdx, qword[rbp - 192]
        movzx ecx, word[rdx + rcx + 2064]
        mov rdx, qword[rbp - 184]
        movzx edx, word[rax + rdx]
        mov eax, ecx
        sub eax, edx
        inc eax
        cmp r12d, 7
        cmovne eax, edx
        cmp r12d, 8
        jne wvs_LBB14_119
        xor eax, eax
        cmp cx, 1
        sete al
        jmp wvs_LBB14_134
wvs_LBB14_86:
        mov rdi, qword[rbx + 32]
        mov rsi, qword[rbx + 40]
        push 126
        pop rdx
        mov rcx, qword[rbp - 80]
        mov r8, qword[rbp - 96]
        xor r9d, r9d
        jmp wvs_LBB14_131
wvs_LBB14_87:
        mov rdi, qword[rbx]
        mov rsi, qword[rbx + 8]
        lea rdx, [wvs_L_str_57]
        lea rcx, [wvs_L_str_57+1]
        push 1
        pop r8
        call sel_equal
        test eax, eax
        je wvs_LBB14_116
        mov rdi, r15
        mov esi, r14d
        call sel_html
        mov rdi, rax
        mov rsi, rdx
        lea rdx, [wvs_L_str_58]
        lea rcx, [wvs_L_str_58+4]
        jmp wvs_LBB14_124
wvs_LBB14_89:
        mov rdi, qword[rbp - 120]
        mov esi, r14d
        call sel_html
        mov r13, rax
        mov r15, rdx
        mov rbx, qword[rbx + 56]
wvs_LBB14_90:
        mov rdi, r13
        mov rsi, r15
        lea rdx, [wvs_L_str_64]
        lea rcx, [wvs_L_str_64+8]
        call sel_attr
        test rax, rax
        jne wvs_LBB14_122
        mov rdi, r13
        mov rsi, r15
        lea rdx, [wvs_L_str_34]
        lea rcx, [wvs_L_str_34+4]
        call sel_attr
        test rax, rax
        jne wvs_LBB14_122
        test rbx, rbx
        je wvs_LBB14_122
        movzx eax, word[rbx + 6]
        test rax, rax
        mov r13, qword[rbp - 112]
        mov rsi, qword[rbp - 120]
        je wvs_LBB14_127
        mov rcx, qword[rsi + 56]
        mov edx, dword[rcx]
        test edx, edx
        je wvs_LBB14_128
        dec edx
        mov dword[rcx], edx
        mov rcx, qword[rsi]
        mov rdx, qword[rsi + 40]
        shl eax, 5
        lea rbx, [rdx + rax]
        add rbx, 2064
        mov r13d, dword[rbx]
        mov r15d, dword[rbx + 20]
        add r13, rcx
        add r15, rcx
        jmp wvs_LBB14_90
wvs_LBB14_96:
        mov r15, qword[rbx]
        mov rbx, qword[rbx + 8]
        mov rdi, r15
        mov rsi, rbx
        lea rdx, [wvs_L_str_29]
        lea rcx, [wvs_L_str_29+4]
        push 1
        pop r8
        call sel_equal
        mov ecx, eax
        push 1
        pop rax
        test ecx, ecx
        jne wvs_LBB14_134
        mov rdi, r15
        mov rsi, rbx
        lea rdx, [wvs_L_str_31]
        lea rcx, [wvs_L_str_31+4]
wvs_LBB14_98:
        push 1
        pop r8
        jmp wvs_LBB14_99
wvs_LBB14_100:
        mov rdi, qword[rbx]
        mov rsi, qword[rbx + 8]
        lea rdx, [wvs_L_str_14]
        lea rcx, [wvs_L_str_14+5]
        push 1
        pop r8
        call sel_equal
        test eax, eax
        je wvs_LBB14_123
        mov rax, qword[rbx + 56]
        test rax, rax
        je wvs_LBB14_103
        movzx eax, byte[rax + 31]
        test al, 2
        jne wvs_LBB14_136
wvs_LBB14_103:
        mov rdi, r15
        mov esi, r14d
        call sel_html
        mov rdi, rax
        mov rsi, rdx
        lea rdx, [wvs_L_str_54]
        lea rcx, [wvs_L_str_54+7]
        jmp wvs_LBB14_124
wvs_LBB14_104:
        mov r13, qword[rbx]
        mov rsi, qword[rbx + 8]
        mov rdi, r13
        mov qword[rbp - 128], rsi
        lea rdx, [wvs_L_str_14]
        lea rcx, [wvs_L_str_14+5]
        push 1
        pop r8
        call sel_equal
        test eax, eax
        jne wvs_LBB14_111
        mov rdi, r13
        mov rsi, qword[rbp - 128]
        lea rdx, [wvs_L_str_56]
        lea rcx, [wvs_L_str_56+6]
        push 1
        pop r8
        call sel_equal
        test eax, eax
        jne wvs_LBB14_111
        mov rdi, r13
        mov rsi, qword[rbp - 128]
        lea rdx, [wvs_L_str_32]
        lea rcx, [wvs_L_str_32+6]
        push 1
        pop r8
        call sel_equal
        test eax, eax
        jne wvs_LBB14_111
        mov rdi, r13
        mov rsi, qword[rbp - 128]
        lea rdx, [wvs_L_str_28]
        lea rcx, [wvs_L_str_28+8]
        push 1
        pop r8
        call sel_equal
        test eax, eax
        jne wvs_LBB14_111
        mov rdi, r13
        mov rsi, qword[rbp - 128]
        lea rdx, [wvs_L_str_8]
        lea rcx, [wvs_L_str_8+8]
        push 1
        pop r8
        call sel_equal
        test eax, eax
        jne wvs_LBB14_111
        mov rdi, r13
        mov rsi, qword[rbp - 128]
        lea rdx, [wvs_L_str_2]
        lea rcx, [wvs_L_str_2+6]
        push 1
        pop r8
        call sel_equal
        test eax, eax
        jne wvs_LBB14_111
        mov rdi, r13
        mov rsi, qword[rbp - 128]
        lea rdx, [wvs_L_str_10]
        lea rcx, [wvs_L_str_10+8]
        push 1
        pop r8
        call sel_equal
        test eax, eax
        je wvs_LBB14_138
wvs_LBB14_111:
        mov rdi, qword[r15 + 40]
        mov rsi, qword[rbx + 56]
        mov rdx, r13
        mov rcx, qword[rbp - 128]
        call sel_inactive
        push 1
        pop r13
        mov ebx, r13d
        test eax, eax
        jne wvs_LBB14_113
        mov rdi, r15
        mov esi, r14d
        call sel_html
        mov rdi, rax
        mov rsi, rdx
        lea rdx, [wvs_L_str_9]
        lea rcx, [wvs_L_str_9+8]
        call sel_attr
        xor ebx, ebx
        test rax, rax
        setne bl
wvs_LBB14_113:
        mov rdi, qword[rbp - 80]
        mov rsi, qword[rbp - 96]
        lea rdx, [wvs_L_str_9]
        lea rcx, [wvs_L_str_9+8]
        mov r8d, r13d
        call sel_equal
        mov ecx, eax
        xor eax, eax
        cmp ebx, ecx
        sete al
wvs_LBB14_139:
        mov r13, qword[rbp - 112]
        jmp wvs_LBB14_134
wvs_LBB14_114:
        mov rax, qword[rbx + 56]
        test rax, rax
        je wvs_LBB14_116
        movzx eax, byte[rax + 31]
        shr eax, 3
        jmp wvs_LBB14_137
wvs_LBB14_116:
        xor eax, eax
        jmp wvs_LBB14_134
wvs_LBB14_117:
        mov rdi, qword[rbx + 16]
        mov rsi, qword[rbx + 24]
        mov rdx, qword[rbp - 80]
        mov rcx, qword[rbp - 96]
        xor r8d, r8d
wvs_LBB14_99:
        call sel_equal
        jmp wvs_LBB14_134
wvs_LBB14_118:
        mov rdi, r15
        mov esi, r14d
        call sel_html
        mov rdi, rax
        mov rsi, rdx
        mov rdx, qword[rbp - 80]
        mov rcx, qword[rbp - 96]
        call sel_attr
        mov rdi, rax
        mov rsi, rdx
        mov edx, dword[rbp - 52]
        mov rcx, qword[rbp - 88]
        mov r8, qword[rbp - 64]
        mov r9d, dword[rbp - 48]
        jmp wvs_LBB14_131
wvs_LBB14_119:
        mov rdx, qword[rbp - 176]
        test edx, edx
        je wvs_LBB14_125
        mov esi, dword[rbp - 44]
        mov ecx, esi
        sub ecx, eax
        sub eax, esi
        test edx, edx
        cmovle eax, ecx
        test eax, eax
        js wvs_LBB14_132
        xor edx, edx
        div dword[rbp - 164]
        test edx, edx
        jmp wvs_LBB14_126
wvs_LBB14_122:
        mov r13, qword[rbp - 112]
        mov rsi, qword[rbp - 120]
        jmp wvs_LBB14_129
wvs_LBB14_123:
        mov rdi, r15
        mov esi, r14d
        call sel_html
        mov rdi, rax
        mov rsi, rdx
        lea rdx, [wvs_L_str_59]
        lea rcx, [wvs_L_str_59+8]
wvs_LBB14_124:
        call sel_attr
        mov rcx, rax
        xor eax, eax
        test rcx, rcx
        setne al
        jmp wvs_LBB14_134
wvs_LBB14_125:
        cmp eax, dword[rbp - 44]
wvs_LBB14_126:
        sete al
        jmp wvs_LBB14_133
wvs_LBB14_127:
        xor eax, eax
        jmp wvs_LBB14_129
wvs_LBB14_128:
        xor eax, eax
        xor edx, edx
wvs_LBB14_129:
        mov rcx, qword[rsi + 56]
        cmp dword[rcx], 0
        je wvs_LBB14_268
        mov rdi, rax
        mov rsi, rdx
        push 124
        pop rdx
        mov rcx, qword[rbp - 88]
        mov r8, qword[rbp - 64]
        push 1
        pop r9
wvs_LBB14_131:
        call css_match_attr
        jmp wvs_LBB14_134
wvs_LBB14_132:
        xor eax, eax
wvs_LBB14_133:
        movzx eax, al
        jmp wvs_LBB14_134
wvs_LBB14_136:
        shr eax, 2
wvs_LBB14_137:
        and eax, 1
wvs_LBB14_134:
        mov byte[r13 + r14], al
        mov r15, qword[rbp - 120]
wvs_LBB14_135:
        inc r14
        jmp wvs_LBB14_70
wvs_LBB14_138:
        xor eax, eax
        jmp wvs_LBB14_139
wvs_LBB14_140:
        mov rdi, r14
        mov rsi, r15
        lea rdx, [wvs_L_str_47]
        lea rcx, [wvs_L_str_47+12]
        push 1
        pop r8
        call sel_equal
        test eax, eax
        je wvs_LBB14_150
        xor r15d, r15d
        push 1
        pop rax
        mov dword[rbp - 44], eax
        mov qword[rbp - 64], 0
        mov qword[rbp - 88], 0
        xor ecx, ecx
        mov dword[rbp - 48], 0
        mov dword[rbp - 52], 0
        push 8
        jmp wvs_LBB14_68
wvs_LBB14_142:
        mov rdi, r15
        call sel_name
wvs_LBB14_143:
        mov qword[rbp - 64], rdx
        test rax, rax
        je wvs_LBB14_268
        cmp rax, qword[rbp - 64]
        je wvs_LBB14_268
        mov qword[rbp - 88], rax
        mov rdi, r15
        call sel_space
        mov rax, qword[r15]
        cmp rax, qword[r15 + 8]
        jae wvs_LBB14_268
        cmp byte[rax], 41
        jne wvs_LBB14_268
        inc rax
        mov qword[r15], rax
        mov ebx, 256
        mov cl, 1
        xor r15d, r15d
        push 1
        pop rax
        mov dword[rbp - 44], eax
        mov dword[rbp - 48], 0
        mov dword[rbp - 52], 0
        push 4
        jmp wvs_LBB14_68
wvs_LBB14_148:
        mov rdi, qword[rbp - 80]
        mov r15, qword[rbp - 96]
        mov rsi, r15
        lea rdx, [wvs_L_str_35]
        lea rcx, [wvs_L_str_35+11]
        mov r8d, ebx
        call sel_equal
        test eax, eax
        je wvs_LBB14_152
        mov dword[rbp - 128], 0
        mov r12d, r14d
        jmp wvs_LBB14_158
wvs_LBB14_150:
        mov rdi, r14
        mov rsi, r15
        lea rdx, [wvs_L_str_48]
        lea rcx, [wvs_L_str_48+11]
        push 1
        pop r8
        call sel_equal
        mov cl, 1
        test eax, eax
        je wvs_LBB14_154
        xor r15d, r15d
        push 1
        pop rax
        mov dword[rbp - 44], eax
        mov qword[rbp - 64], 0
        mov qword[rbp - 88], 0
        jmp wvs_LBB14_41
wvs_LBB14_152:
        mov rdi, qword[rbp - 80]
        mov rsi, r15
        lea rdx, [wvs_L_str_36]
        lea rcx, [wvs_L_str_36+16]
        mov r8d, ebx
        call sel_equal
        test eax, eax
        je wvs_LBB14_156
        mov dword[rbp - 128], 0
        jmp wvs_LBB14_157
wvs_LBB14_154:
        mov rdi, r14
        mov rsi, r15
        lea rdx, [wvs_L_str_49]
        lea rcx, [wvs_L_str_49+10]
        push 1
        pop r8
        call sel_equal
        test eax, eax
        je wvs_LBB14_175
        xor r15d, r15d
        push 1
        pop rax
        mov dword[rbp - 44], eax
        mov qword[rbp - 64], 0
        mov qword[rbp - 88], 0
        mov dword[rbp - 48], 0
        mov dword[rbp - 52], 0
        push 7
        jmp wvs_LBB14_205
wvs_LBB14_156:
        mov rdi, qword[rbp - 80]
        mov rsi, r15
        lea rdx, [wvs_L_str_37]
        lea rcx, [wvs_L_str_37+9]
        mov r8d, ebx
        call sel_equal
        mov cl, 1
        mov dword[rbp - 128], ecx
        test eax, eax
        je wvs_LBB14_177
wvs_LBB14_157:
        push 7
        pop rax
        mov r12d, eax
wvs_LBB14_158:
        mov rdi, qword[rbp - 80]
        mov rsi, qword[rbp - 96]
        lea rdx, [wvs_L_str_37]
        lea rcx, [wvs_L_str_37+9]
        push 1
        pop r8
        call sel_equal
        test eax, eax
        cmovne r12d, r14d
        mov rbx, qword[rbp - 72]
        mov rdi, rbx
        call sel_space
        mov rax, qword[rbx]
        mov rcx, qword[rbx + 8]
        mov qword[rbp - 288], rcx
        mov qword[rbp - 296], rax
        lea rdi, [rbp - 296]
        call sel_name
        mov r14, rdx
        mov r15, rax
        mov rdi, rax
        mov rsi, rdx
        lea rdx, [wvs_L_str_60]
        lea rcx, [wvs_L_str_60+3]
        push 1
        pop r8
        call sel_equal
        mov dword[rbp - 44], eax
        test eax, eax
        jne wvs_LBB14_160
        mov rdi, r15
        mov rsi, r14
        lea rdx, [wvs_L_str_61]
        lea rcx, [wvs_L_str_61+4]
        push 1
        pop r8
        call sel_equal
        test eax, eax
        je wvs_LBB14_164
wvs_LBB14_160:
        mov rax, qword[rbp - 296]
        mov rcx, qword[rbp - 288]
        mov qword[rbx + 8], rcx
        mov qword[rbx], rax
        push 2
        pop rax
        mov r15d, eax
wvs_LBB14_161:
        mov rdi, rbx
        call sel_space
        mov rax, qword[rbx]
        cmp rax, qword[rbx + 8]
        jae wvs_LBB14_268
        cmp byte[rax], 41
        jne wvs_LBB14_268
        inc rax
        mov rcx, qword[rbp - 72]
        mov qword[rcx], rax
        mov ebx, 256
        mov qword[rbp - 64], 0
        mov qword[rbp - 88], 0
        mov dword[rbp - 48], 0
        mov dword[rbp - 52], 0
        mov ecx, dword[rbp - 128]
        jmp wvs_LBB14_69
wvs_LBB14_164:
        mov rcx, qword[rbx]
        mov rdx, qword[rbx + 8]
        cmp rcx, rdx
        jae wvs_LBB14_169
        movzx esi, byte[rcx]
        push -1
        pop rax
        cmp esi, 45
        je wvs_LBB14_168
        cmp esi, 43
        jne wvs_LBB14_169
        push 1
        pop rax
wvs_LBB14_168:
        inc rcx
        mov rsi, qword[rbp - 72]
        mov qword[rsi], rcx
        jmp wvs_LBB14_170
wvs_LBB14_169:
        push 1
        pop rax
wvs_LBB14_170:
        xor esi, esi
        xor r15d, r15d
wvs_LBB14_171:
        cmp rcx, rdx
        jae wvs_LBB14_199
        movzx edi, byte[rcx]
        lea r8d, [rdi - 48]
        cmp r8b, 9
        ja wvs_LBB14_188
        cmp r15d, 100000
        jg wvs_LBB14_268
        imul edi, r15d, 10
        lea r8, [rcx + 1]
        mov r9, qword[rbp - 72]
        mov qword[r9], r8
        movzx ecx, byte[rcx]
        lea r15d, [rdi + rcx]
        add r15d, -48
        dec esi
        mov rcx, r8
        jmp wvs_LBB14_171
wvs_LBB14_175:
        mov rdi, r14
        mov rsi, r15
        lea rdx, [wvs_L_str_50]
        lea rcx, [wvs_L_str_50+10]
        push 1
        pop r8
        call sel_equal
        test eax, eax
        je wvs_LBB14_202
        xor r15d, r15d
        push 1
        pop rax
        mov dword[rbp - 44], eax
        mov qword[rbp - 64], 0
        mov qword[rbp - 88], 0
        mov dword[rbp - 48], 0
        mov dword[rbp - 52], 0
        push 8
        jmp wvs_LBB14_205
wvs_LBB14_177:
        mov rdi, qword[rbp - 80]
        mov rsi, r15
        lea rdx, [wvs_L_str_38]
        lea rcx, [wvs_L_str_38+14]
        mov r8d, ebx
        call sel_equal
        push 7
        pop rcx
        mov r12d, ecx
        test eax, eax
        jne wvs_LBB14_158
        mov r12, qword[rbp - 80]
        mov rdi, r12
        mov rbx, qword[rbp - 96]
        mov rsi, rbx
        lea rdx, [wvs_L_str_39]
        lea rcx, [wvs_L_str_39+5]
        push 1
        pop r14
        mov r8d, r14d
        call sel_equal
        mov r15d, eax
        mov rdi, r12
        mov rsi, rbx
        lea rdx, [wvs_L_str_40]
        lea rcx, [wvs_L_str_40+3]
        mov r8d, r14d
        call sel_equal
        mov r14d, eax
        mov dword[rbp - 64], r15d
        or r15d, eax
        jne wvs_LBB14_182
        mov rdi, r12
        mov rsi, rbx
        lea rdx, [wvs_L_str_41]
        lea rcx, [wvs_L_str_41+2]
        push 1
        pop r8
        call sel_equal
        test eax, eax
        jne wvs_LBB14_182
        mov rdi, r12
        mov rsi, rbx
        lea rdx, [wvs_L_str_42]
        lea rcx, [wvs_L_str_42+7]
        push 1
        pop r8
        call sel_equal
        test eax, eax
        jne wvs_LBB14_182
        mov rdi, r12
        mov rsi, rbx
        lea rdx, [wvs_L_str_43]
        lea rcx, [wvs_L_str_43+11]
        push 1
        pop r8
        call sel_equal
        test eax, eax
        je wvs_LBB14_227
wvs_LBB14_182:
        cmp dword[rbp - 160], 0
        je wvs_LBB14_268
wvs_LBB14_183:
        push -1
        pop r15
        cmp qword[rbp - 120], 0
        je wvs_LBB14_185
        mov rax, qword[rbp - 120]
        movsxd r15, dword[rax + 48]
wvs_LBB14_185:
        xor eax, eax
wvs_LBB14_186:
        cmp rax, r15
        jg wvs_LBB14_208
        mov byte[rbp + rax - 296], 0
        inc rax
        jmp wvs_LBB14_186
wvs_LBB14_188:
        or edi, 32
        cmp edi, 110
        jne wvs_LBB14_199
        inc rcx
        mov rbx, qword[rbp - 72]
        mov qword[rbx], rcx
        test esi, esi
        push 1
        pop rcx
        cmove r15d, ecx
        imul r15d, eax
        mov rdi, rbx
        call sel_space
        mov rax, qword[rbx]
        mov dword[rbp - 44], 0
        cmp rax, qword[rbx + 8]
        jae wvs_LBB14_201
        movzx ecx, byte[rax]
        cmp ecx, 45
        je wvs_LBB14_192
        cmp ecx, 43
        jne wvs_LBB14_201
wvs_LBB14_192:
        lea rcx, [rax + 1]
        mov r14, qword[rbp - 72]
        mov qword[r14], rcx
        mov bl, byte[rax]
        mov rdi, r14
        call sel_space
        mov rcx, qword[r14]
        mov rax, qword[r14 + 8]
        cmp rcx, rax
        jae wvs_LBB14_268
        movzx edx, byte[rcx]
        add edx, -58
        cmp edx, -10
        jb wvs_LBB14_268
        xor edx, edx
wvs_LBB14_195:
        cmp rcx, rax
        jae wvs_LBB14_220
        mov sil, byte[rcx]
        add sil, -48
        cmp sil, 9
        ja wvs_LBB14_220
        cmp edx, 100000
        jg wvs_LBB14_268
        imul edx, edx, 10
        lea rsi, [rcx + 1]
        mov rdi, qword[rbp - 72]
        mov qword[rdi], rsi
        movzx ecx, byte[rcx]
        add edx, ecx
        add edx, -48
        mov rcx, rsi
        jmp wvs_LBB14_195
wvs_LBB14_199:
        test esi, esi
        je wvs_LBB14_268
        mov ecx, r15d
        imul ecx, eax
        mov dword[rbp - 44], ecx
        xor r15d, r15d
wvs_LBB14_201:
        mov rbx, qword[rbp - 72]
        jmp wvs_LBB14_161
wvs_LBB14_202:
        mov rdi, qword[rbp - 80]
        mov rsi, r15
        lea rdx, [wvs_L_str_15]
        lea rcx, [wvs_L_str_15+4]
        push 1
        pop r8
        call sel_equal
        test eax, eax
        jne wvs_LBB14_204
        mov rdi, qword[rbp - 80]
        mov rsi, r15
        lea rdx, [wvs_L_str_51]
        lea rcx, [wvs_L_str_51+8]
        push 1
        pop r8
        call sel_equal
        test eax, eax
        je wvs_LBB14_223
wvs_LBB14_204:
        xor r15d, r15d
        push 1
        pop rax
        mov dword[rbp - 44], eax
        mov qword[rbp - 64], 0
        mov qword[rbp - 88], 0
        mov dword[rbp - 48], 0
        mov dword[rbp - 52], 0
        push 9
wvs_LBB14_205:
        pop rax
        mov r12d, eax
wvs_LBB14_207:
        mov cl, 1
        jmp wvs_LBB14_69
wvs_LBB14_208:
        xor r12d, r12d
        mov rdi, qword[rbp - 72]
wvs_LBB14_209:
        mov rsi, qword[rbp - 120]
        lea rdx, [rbp - 368]
        mov ecx, dword[rbp - 148]
        call sel_complex
        test eax, eax
        js wvs_LBB14_268
        xor ecx, ecx
wvs_LBB14_211:
        cmp rcx, r15
        jg wvs_LBB14_213
        mov dl, byte[rbp + rcx - 368]
        or byte[rbp + rcx - 296], dl
        inc rcx
        jmp wvs_LBB14_211
wvs_LBB14_213:
        cmp eax, r12d
        cmovg r12d, eax
        mov rcx, qword[rbp - 72]
        mov rax, qword[rcx]
        cmp rax, qword[rcx + 8]
        jae wvs_LBB14_268
        movzx ecx, byte[rax]
        cmp ecx, 44
        jne wvs_LBB14_216
        inc rax
        mov rdi, qword[rbp - 72]
        mov qword[rdi], rax
        jmp wvs_LBB14_209
wvs_LBB14_216:
        cmp ecx, 41
        jne wvs_LBB14_268
        inc rax
        mov rcx, qword[rbp - 72]
        mov qword[rcx], rax
        xor eax, eax
wvs_LBB14_218:
        cmp rax, r15
        jg wvs_LBB14_221
        mov cl, byte[rbp + rax - 296]
        xor cl, r14b
        and byte[r13 + rax], cl
        inc rax
        jmp wvs_LBB14_218
wvs_LBB14_220:
        mov eax, edx
        neg eax
        cmp bl, 45
        cmovne eax, edx
        mov dword[rbp - 44], eax
        jmp wvs_LBB14_201
wvs_LBB14_221:
        cmp dword[rbp - 64], 0
        mov eax, 0
        cmovne r12d, eax
        add dword[rbp - 132], r12d
wvs_LBB14_222:
        mov r15, qword[rbp - 72]
        push 6
        pop r14
        mov r12d, dword[rbp - 100]
        jmp wvs_LBB14_8
wvs_LBB14_223:
        mov rdi, qword[rbp - 80]
        mov rsi, qword[rbp - 96]
        lea rdx, [wvs_L_str_52]
        lea rcx, [wvs_L_str_52+4]
        push 1
        pop r8
        call sel_equal
        test eax, eax
        je wvs_LBB14_225
        xor r15d, r15d
        push 1
        pop rax
        mov dword[rbp - 44], eax
        mov qword[rbp - 64], 0
        mov qword[rbp - 88], 0
        mov dword[rbp - 48], 0
        mov dword[rbp - 52], 0
        push 10
        jmp wvs_LBB14_234
wvs_LBB14_225:
        mov rdi, qword[rbp - 80]
        mov rsi, qword[rbp - 96]
        lea rdx, [wvs_L_str_53]
        lea rcx, [wvs_L_str_53+5]
        push 1
        pop r8
        call sel_equal
        test eax, eax
        je wvs_LBB14_229
        xor r15d, r15d
        push 1
        pop rax
        mov dword[rbp - 44], eax
        mov qword[rbp - 64], 0
        mov qword[rbp - 88], 0
        mov dword[rbp - 48], 0
        mov dword[rbp - 52], 0
        push 12
        jmp wvs_LBB14_234
wvs_LBB14_227:
        mov rdi, r12
        mov rsi, rbx
        lea rdx, [wvs_L_str_44]
        lea rcx, [wvs_L_str_44+8]
        push 1
        pop r8
        call sel_equal
        test eax, eax
        je wvs_LBB14_268
        cmp dword[rbp - 160], 0
        mov r13, qword[rbp - 112]
        je wvs_LBB14_268
        jmp wvs_LBB14_183
wvs_LBB14_229:
        mov rdi, qword[rbp - 80]
        mov rsi, qword[rbp - 96]
        lea rdx, [wvs_L_str_54]
        lea rcx, [wvs_L_str_54+7]
        push 1
        pop r8
        call sel_equal
        test eax, eax
        je wvs_LBB14_231
        xor r15d, r15d
        push 1
        pop rax
        mov dword[rbp - 44], eax
        mov qword[rbp - 64], 0
        mov qword[rbp - 88], 0
        mov dword[rbp - 48], 0
        mov dword[rbp - 52], 0
        push 11
        jmp wvs_LBB14_234
wvs_LBB14_231:
        mov rdi, qword[rbp - 80]
        mov rsi, qword[rbp - 96]
        lea rdx, [wvs_L_str_9]
        lea rcx, [wvs_L_str_9+8]
        push 1
        pop r8
        call sel_equal
        test eax, eax
        jne wvs_LBB14_233
        mov rdi, qword[rbp - 80]
        mov rsi, qword[rbp - 96]
        lea rdx, [wvs_L_str_55]
        lea rcx, [wvs_L_str_55+7]
        push 1
        pop r8
        call sel_equal
        test eax, eax
        je wvs_LBB14_268
wvs_LBB14_233:
        xor r15d, r15d
        push 1
        pop rax
        mov dword[rbp - 44], eax
        mov qword[rbp - 64], 0
        mov qword[rbp - 88], 0
        mov dword[rbp - 48], 0
        mov dword[rbp - 52], 0
        push 5
wvs_LBB14_234:
        pop rax
        mov r12d, eax
        mov r13, qword[rbp - 112]
        jmp wvs_LBB14_207
wvs_LBB14_236:
        cmp r12d, 1
        je wvs_LBB14_268
        mov rdi, r15
        call sel_space
        mov r14, qword[r15]
        mov rcx, qword[r15 + 8]
        cmp r14, rcx
        je wvs_LBB14_267
        movzx eax, byte[r14]
        cmp eax, 41
        je wvs_LBB14_267
        cmp eax, 44
        je wvs_LBB14_267
        cmp r14, rcx
        setb dl
        cmp eax, 43
        sete sil
        test dl, sil
        je wvs_LBB14_256
wvs_LBB14_241:
        lea rax, [r14 + 1]
        mov rcx, qword[rbp - 72]
        mov qword[rcx], rax
        cmp dword[rbp - 160], 0
        je wvs_LBB14_268
        mov r15b, byte[r14]
        xor ebx, ebx
wvs_LBB14_243:
        cmp rbx, qword[rbp - 144]
        jg wvs_LBB14_266
        mov byte[r13 + rbx], 0
        mov rdi, qword[rbp - 120]
        mov esi, ebx
        call sel_html
        test rax, rax
        je wvs_LBB14_255
        mov rdi, qword[rbp - 120]
        mov esi, ebx
        call sel_node
        mov rax, qword[rax + 56]
wvs_LBB14_246:
        test rax, rax
        je wvs_LBB14_255
        movzx r12d, word[rax + 24]
        test r12, r12
        je wvs_LBB14_255
        mov rdx, qword[rbp - 120]
        mov rax, qword[rdx + 56]
        mov ecx, dword[rax]
        test ecx, ecx
        je wvs_LBB14_268
        dec ecx
        mov dword[rax], ecx
        mov r13, qword[rdx + 40]
        shl r12d, 5
        push 64
        pop rcx
        lea r8, [rbp - 368]
        mov rdi, r8
        mov rsi, rdx
        rep movsb
        mov dword[rbp - 320], ebx
        mov rax, qword[rdx]
        mov ecx, dword[r13 + r12 + 2064]
        mov edx, dword[r13 + r12 + 2084]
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
        js wvs_LBB14_268
        cmp byte[rbp + rbx - 296], 0
        jne wvs_LBB14_253
        cmp r15b, 43
        je wvs_LBB14_254
        lea rax, [r12 + r13]
        add rax, 2064
        mov r13, qword[rbp - 112]
        jmp wvs_LBB14_246
wvs_LBB14_253:
        mov rax, qword[rbp - 112]
        mov byte[rax + rbx], 1
wvs_LBB14_254:
        mov r13, qword[rbp - 112]
wvs_LBB14_255:
        inc rbx
        jmp wvs_LBB14_243
wvs_LBB14_256:
        mov r15b, 1
        cmp r14, rcx
        jae wvs_LBB14_260
        cmp eax, 62
        je wvs_LBB14_259
        cmp eax, 126
        je wvs_LBB14_241
        jmp wvs_LBB14_260
wvs_LBB14_259:
        inc r14
        mov rax, qword[rbp - 72]
        mov qword[rax], r14
        xor r15d, r15d
wvs_LBB14_260:
        xor ebx, ebx
        xor r14d, r14d
wvs_LBB14_261:
        cmp rbx, qword[rbp - 144]
        jg wvs_LBB14_266
        movzx r12d, byte[r13 + rbx]
        test r14d, r14d
        je wvs_LBB14_264
        mov rdi, qword[rbp - 120]
        mov esi, ebx
        call sel_html
        test rax, rax
        setne al
        jmp wvs_LBB14_265
wvs_LBB14_264:
        xor eax, eax
wvs_LBB14_265:
        mov byte[r13 + rbx], al
        test r15b, r15b
        mov eax, 0
        cmove r14d, eax
        or r14d, r12d
        inc rbx
        jmp wvs_LBB14_261
wvs_LBB14_266:
        mov r15, qword[rbp - 72]
        jmp wvs_LBB14_7
wvs_LBB14_267:
        mov eax, dword[rbp - 132]
        mov dword[rbp - 136], eax
wvs_LBB14_268:
        mov eax, dword[rbp - 136]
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
        je wvs_LBB15_1
wvs_LBB15_7:
        mov eax, r13d
        add rsp, 168
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
wvs_LBB15_1:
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
wvs_LBB15_2:
        sub r12, 1
        jb wvs_LBB15_7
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
        js wvs_LBB15_6
        cmp byte[rbp + rbx - 202], 0
        je wvs_LBB15_6
        mov eax, r13d
        inc r13d
        mov rcx, qword[rbp - 48]
        mov qword[rcx + 8*rax], r14
wvs_LBB15_6:
        add r14, 28
        jmp wvs_LBB15_2
wv_table_needed:
        push rbp
        mov rbp, rsp
        cmp dword[rdi], 0
        je wvs_LBB16_1
        cmp dword[rdi + 12], 0
        je wvs_LBB16_5
        push 1
        pop rax
        jmp wvs_LBB16_4
wvs_LBB16_1:
        xor eax, eax
wvs_LBB16_4:
        pop rbp
        ret
wvs_LBB16_5:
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
        je wvs_LBB17_2
        mov eax, r13d
        shl rax, 5
        mov byte[rdi + rax + 2092], r8b
wvs_LBB17_2:
        mov r8d, dword[rdi]
        mov qword[rbp - 112], rdi
        lea rbx, [rdi + 2064]
        lea eax, [r13 + 1]
        push 1
        pop r15
        mov qword[rbp - 120], r8
wvs_LBB17_3:
        inc r13d
        cmp r13d, r8d
        ja wvs_LBB17_38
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
        lea rdx, [wvs_L_str_65]
        lea rcx, [wvs_L_str_65+5]
        mov r8d, r15d
        call sel_equal
        mov r15b, 20
        test eax, eax
        jne wvs_LBB17_11
        mov rdi, r12
        mov rsi, r14
        lea rdx, [wvs_L_str_3]
        lea rcx, [wvs_L_str_3+2]
        push 1
        pop r8
        call sel_equal
        mov r15b, 21
        test eax, eax
        jne wvs_LBB17_11
        mov rdi, r12
        mov rsi, r14
        lea rdx, [wvs_L_str_5]
        lea rcx, [wvs_L_str_5+2]
        push 1
        pop r8
        call sel_equal
        mov r15b, 22
        test eax, eax
        jne wvs_LBB17_11
        mov rdi, r12
        mov rsi, r14
        lea rdx, [wvs_L_str_4]
        lea rcx, [wvs_L_str_4+2]
        push 1
        pop r8
        call sel_equal
        test eax, eax
        jne wvs_LBB17_11
        mov rdi, r12
        mov rsi, r14
        lea rdx, [wvs_L_str_66]
        lea rcx, [wvs_L_str_66+5]
        push 1
        pop r8
        call sel_equal
        mov r15b, 39
        test eax, eax
        jne wvs_LBB17_11
        mov rdi, r12
        mov rsi, r14
        lea rdx, [wvs_L_str_67]
        lea rcx, [wvs_L_str_67+5]
        push 1
        pop r8
        call sel_equal
        test eax, eax
        jne wvs_LBB17_11
        mov rdi, r12
        mov rsi, r14
        lea rdx, [wvs_L_str_68]
        lea rcx, [wvs_L_str_68+5]
        push 1
        pop r8
        call sel_equal
        test eax, eax
        je wvs_LBB17_13
wvs_LBB17_11:
        mov rax, qword[rbp - 64]
        mov byte[rax + 28], r15b
wvs_LBB17_12:
        push 1
        pop r15
wvs_LBB17_16:
        mov rax, qword[rbp - 104]
        inc eax
        mov r8, qword[rbp - 120]
        jmp wvs_LBB17_3
wvs_LBB17_13:
        mov rax, qword[rbp - 64]
        mov byte[rax + 28], 0
        cmp byte[rax + 30], 0
        push 1
        pop r15
        je wvs_LBB17_16
        cmp dword[rbp - 80], 0
        jne wvs_LBB17_17
        mov rax, qword[rbp - 64]
        test byte[rax + 31], 1
        je wvs_LBB17_16
wvs_LBB17_17:
        mov rdi, r12
        mov rsi, r14
        lea rdx, [wvs_L_str_29]
        lea rcx, [wvs_L_str_29+4]
        mov r8d, r15d
        call sel_equal
        test eax, eax
        jne wvs_LBB17_16
        mov rdi, r12
        mov rsi, r14
        lea rdx, [wvs_L_str_30]
        lea rcx, [wvs_L_str_30+4]
        mov r8d, r15d
        call sel_equal
        test eax, eax
        jne wvs_LBB17_16
        mov rdi, r12
        mov rsi, r14
        lea rdx, [wvs_L_str_31]
        lea rcx, [wvs_L_str_31+4]
        mov r8d, r15d
        call sel_equal
        test eax, eax
        jne wvs_LBB17_16
        mov rdi, r12
        mov rsi, r14
        lea rdx, [wvs_L_str_6]
        lea rcx, [wvs_L_str_6+5]
        mov r8d, r15d
        call sel_equal
        test eax, eax
        jne wvs_LBB17_16
        mov rdi, r12
        mov rsi, r14
        lea rdx, [wvs_L_str_25]
        lea rcx, [wvs_L_str_25+6]
        mov r8d, r15d
        call sel_equal
        test eax, eax
        jne wvs_LBB17_16
        mov rdi, r12
        mov rsi, r14
        lea rdx, [wvs_L_str_26]
        lea rcx, [wvs_L_str_26+5]
        mov r8d, r15d
        call sel_equal
        test eax, eax
        jne wvs_LBB17_16
        mov rdi, r12
        mov rsi, r14
        lea rdx, [wvs_L_str_28]
        lea rcx, [wvs_L_str_28+8]
        mov r8d, r15d
        call sel_equal
        test eax, eax
        jne wvs_LBB17_16
        mov rdi, r12
        mov rsi, r14
        lea rdx, [wvs_L_str_32]
        lea rcx, [wvs_L_str_32+6]
        mov r8d, r15d
        call sel_equal
        test eax, eax
        jne wvs_LBB17_16
        mov rdi, r12
        mov rsi, r14
        lea rdx, [wvs_L_str_33]
        lea rcx, [wvs_L_str_33+4]
        mov r8d, r15d
        call sel_equal
        test eax, eax
        jne wvs_LBB17_16
        mov rax, qword[rbp - 64]
        movzx eax, word[rax + 6]
        mov rcx, qword[rbp - 72]
        and qword[rcx], 0
        and qword[rcx + 8], 0
        mov r12, qword[rbp - 104]
        mov qword[rbp - 48], 0
wvs_LBB17_27:
        test ax, ax
        je wvs_LBB17_33
        cmp qword[rbp - 48], 63
        ja wvs_LBB17_33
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
        lea rdx, [wvs_L_str_29]
        lea rcx, [wvs_L_str_29+4]
        push 1
        pop r8
        call sel_equal
        test eax, eax
        jne wvs_LBB17_30
        mov rdi, r15
        mov rsi, qword[rbp - 96]
        lea rdx, [wvs_L_str_31]
        lea rcx, [wvs_L_str_31+4]
        push 1
        pop r8
        call sel_equal
        test eax, eax
        jne wvs_LBB17_34
        mov rcx, qword[rbp - 48]
        mov eax, dword[rbp - 76]
        mov dword[rbp + 4*rcx - 384], eax
        inc rcx
        mov qword[rbp - 48], rcx
        mov rax, qword[rbp - 88]
        movzx eax, word[rax + 6]
        mov rcx, 4294967296
        add r12, rcx
        jmp wvs_LBB17_27
wvs_LBB17_33:
        cmp qword[rbp - 48], 64
        jne wvs_LBB17_34
        jmp wvs_LBB17_12
wvs_LBB17_38:
        xor r12d, r12d
        push 1
        pop rax
wvs_LBB17_39:
        cmp rax, r8
        ja wvs_LBB17_40
        mov rcx, rax
        shl rcx, 5
        cmp byte[rbx + rcx + 28], 22
        jne wvs_LBB17_55
        add rcx, rbx
        movzx esi, word[rcx + 6]
        shl esi, 5
        lea rdx, [rbx + rsi]
        mov sil, byte[rbx + rsi + 28]
        cmp sil, 21
        jne wvs_LBB17_50
        movzx esi, word[rdx + 6]
        shl esi, 5
        lea rdx, [rbx + rsi]
        mov sil, byte[rbx + rsi + 28]
wvs_LBB17_50:
        cmp sil, 39
        jne wvs_LBB17_52
        movzx esi, word[rdx + 6]
        shl esi, 5
        lea rdx, [rbx + rsi]
        mov sil, byte[rbx + rsi + 28]
wvs_LBB17_52:
        cmp sil, 20
        jne wvs_LBB17_55
wvs_LBB17_53:
        cmp rcx, rdx
        je wvs_LBB17_54
        mov sil, byte[rcx + 28]
        mov byte[rcx + 29], sil
        movzx ecx, word[rcx + 6]
        shl ecx, 5
        add rcx, rbx
        jmp wvs_LBB17_53
wvs_LBB17_54:
        mov byte[rdx + 29], 20
        inc r12d
wvs_LBB17_55:
        inc rax
        jmp wvs_LBB17_39
wvs_LBB17_40:
        test r12d, r12d
        mov rsi, qword[rbp - 112]
        je wvs_LBB17_56
        lea rax, [rsi + 2125]
        push 1
        pop rcx
wvs_LBB17_42:
        cmp rcx, r8
        ja wvs_LBB17_56
        cmp byte[rax - 1], 27
        jne wvs_LBB17_46
        movzx edx, word[rax - 23]
        shl edx, 5
        cmp byte[rsi + rdx + 2093], 20
        jne wvs_LBB17_46
        mov byte[rax], 27
wvs_LBB17_46:
        inc rcx
        add rax, 32
        jmp wvs_LBB17_42
wvs_LBB17_56:
        shl r12, 32
wvs_LBB17_57:
        mov rax, r12
        add rsp, 344
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
wvs_LBB17_30:
        mov rax, qword[rbp - 88]
        mov eax, dword[rax + 20]
        add rax, qword[rbp - 56]
        mov rcx, qword[rbp - 72]
        mov rdx, qword[rbp - 96]
        mov qword[rcx], rdx
        mov qword[rcx + 8], rax
wvs_LBB17_34:
        mov rax, qword[rbp - 72]
        add rax, 24
        dec qword[rbp - 48]
        mov rsi, qword[rbp - 56]
wvs_LBB17_35:
        cmp qword[rbp - 48], -1
        je wvs_LBB17_36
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
        jmp wvs_LBB17_35
wvs_LBB17_36:
        mov rax, qword[rbp - 64]
        mov eax, dword[rax + 20]
        mov rcx, qword[rbp - 56]
        add rcx, rax
        mov rax, qword[rbp - 72]
        mov qword[rax + 1040], r14
        mov qword[rax + 1048], rcx
        jmp wvs_LBB17_57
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
wvs_LBB18_1:
        cmp r10d, r9d
        jae wvs_LBB18_6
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
        je wvs_LBB18_3
        jb wvs_LBB18_9
        mov r9d, ebx
        mov r11d, r10d
wvs_LBB18_9:
        mov r10d, r11d
        jmp wvs_LBB18_1
wvs_LBB18_3:
        test edx, edx
        je wvs_LBB18_5
        mov r11d, dword[rdi + 8*rbx + 264244]
wvs_LBB18_5:
        shl r11, 5
        movzx eax, byte[rdi + r11 + 2093]
wvs_LBB18_6:
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
sel_html:
        push rbp
        mov rbp, rsp
        cmp esi, dword[rdi + 48]
        jne wvs_LBB19_2
        lea rax, [rdi + 16]
        add rdi, 24
        jmp wvs_LBB19_3
wvs_LBB19_2:
        mov rcx, qword[rdi + 8]
        movsxd rdx, esi
        shl rdx, 4
        lea rax, [rcx + rdx]
        lea rdi, [rcx + rdx]
        add rdi, 8
wvs_LBB19_3:
        mov rdx, qword[rdi]
        mov rax, qword[rax]
        pop rbp
        ret
sel_space:
        push rbp
        mov rbp, rsp
        mov rax, qword[rdi]
        mov rcx, qword[rdi + 8]
wvs_LBB20_1:
        cmp rax, rcx
        jae wvs_LBB20_4
        cmp byte[rax], 32
        ja wvs_LBB20_4
        inc rax
        mov qword[rdi], rax
        jmp wvs_LBB20_1
wvs_LBB20_4:
        pop rbp
        ret
sel_name:
        push rbp
        mov rbp, rsp
        mov rax, qword[rdi]
        mov rcx, qword[rdi + 8]
        mov rdx, rax
wvs_LBB21_1:
        cmp rdx, rcx
        jae wvs_LBB21_7
        movzx r8d, byte[rdx]
        lea r9d, [r8 - 65]
        mov esi, r8d
        or esi, 32
        cmp r9b, 26
        cmovae esi, r8d
        cmp esi, 127
        ja wvs_LBB21_6
        cmp esi, 45
        je wvs_LBB21_6
        cmp esi, 95
        je wvs_LBB21_6
        lea r8d, [rsi - 97]
        cmp r8d, 26
        setb r8b
        add esi, -48
        cmp esi, 10
        setb sil
        or sil, r8b
        cmp sil, 1
        jne wvs_LBB21_7
wvs_LBB21_6:
        inc rdx
        mov qword[rdi], rdx
        jmp wvs_LBB21_1
wvs_LBB21_7:
        pop rbp
        ret
sel_quoted:
        push rbp
        mov rbp, rsp
        mov rax, qword[rdi]
        mov rcx, qword[rdi + 8]
        mov sil, byte[rax]
        inc rax
        mov r8, rax
wvs_LBB22_1:
        mov rdx, r8
        mov qword[rdi], r8
        cmp r8, rcx
        jae wvs_LBB22_2
        lea r8, [rdx + 1]
        cmp byte[rdx], sil
        jne wvs_LBB22_1
        mov qword[rdi], r8
        jmp wvs_LBB22_5
wvs_LBB22_2:
        xor eax, eax
wvs_LBB22_5:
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
        je wvs_LBB23_6
        mov r15, rax
        mov rsi, rdx
        mov qword[rbx + 48], rax
        mov qword[rbx], rax
        mov qword[rbx + 8], rax
        mov rax, qword[r14]
        mov rcx, r15
wvs_LBB23_2:
        dec rcx
        lea rdx, [rcx + 1]
        cmp rdx, rax
        jbe wvs_LBB23_5
        cmp byte[rcx], 60
        je wvs_LBB23_5
        mov qword[rbx], rcx
        jmp wvs_LBB23_2
wvs_LBB23_5:
        lea rdx, [wvs_L_str_62]
        lea rcx, [wvs_L_str_62+2]
        mov rdi, r15
        mov r12, rsi
        call sel_attr
        mov qword[rbx + 16], rax
        mov qword[rbx + 24], rdx
        lea rdx, [wvs_L_str_63]
        lea rcx, [wvs_L_str_63+5]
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
wvs_LBB23_6:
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
        je wvs_LBB24_25
        mov r14d, edx
        push 1
        pop rax
        test r14b, r14b
        je wvs_LBB24_2
        mov rbx, rsi
        mov r13, rdi
        cmp r14d, 61
        jne wvs_LBB24_4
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
wvs_LBB24_2:
        mov r12d, eax
        jmp wvs_LBB24_25
wvs_LBB24_4:
        mov rdx, r8
        sub rdx, rcx
        test edx, edx
        je wvs_LBB24_25
        mov dword[rbp - 44], r9d
        mov rax, rbx
        sub rax, r13
        movsxd r15, edx
        cmp rax, r15
        jl wvs_LBB24_25
        cmp r14b, 36
        mov qword[rbp - 64], r8
        mov qword[rbp - 56], rcx
        je wvs_LBB24_19
        movzx edx, r14b
        cmp edx, 124
        je wvs_LBB24_17
        cmp edx, 126
        jne wvs_LBB24_20
        lea r14, [rbp - 80]
        mov r15d, dword[rbp - 44]
wvs_LBB24_10:
        cmp r13, rbx
        jae wvs_LBB24_25
        mov rdi, r14
        call sel_space
        mov rdi, qword[rbp - 80]
        mov rbx, qword[rbp - 72]
        mov r13, rdi
        mov rcx, qword[rbp - 64]
        mov rdx, qword[rbp - 56]
wvs_LBB24_12:
        cmp r13, rbx
        jae wvs_LBB24_15
        cmp byte[r13], 33
        jb wvs_LBB24_15
        inc r13
        jmp wvs_LBB24_12
wvs_LBB24_15:
        mov qword[rbp - 80], r13
        mov rsi, r13
        mov r8d, r15d
        call sel_equal
        test eax, eax
        je wvs_LBB24_10
wvs_LBB24_16:
        push 1
        pop r12
        jmp wvs_LBB24_25
wvs_LBB24_17:
        cmp rax, r15
        jle wvs_LBB24_20
        cmp byte[r13 + r15], 45
        je wvs_LBB24_20
        jmp wvs_LBB24_24
wvs_LBB24_19:
        mov r13, rbx
        sub r13, r15
wvs_LBB24_20:
        mov r12, r13
        not r12
        add r12, rbx
wvs_LBB24_21:
        lea rsi, [r15 + r13]
        mov rdi, r13
        mov rdx, rcx
        mov rcx, r8
        mov r8d, dword[rbp - 44]
        call sel_equal
        test eax, eax
        jne wvs_LBB24_16
        cmp r14d, 42
        jne wvs_LBB24_24
        inc r13
        cmp r12, r15
        lea r12, [r12 - 1]
        mov r8, qword[rbp - 64]
        mov rcx, qword[rbp - 56]
        jge wvs_LBB24_21
wvs_LBB24_24:
        xor r12d, r12d
wvs_LBB24_25:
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
        db 108,101,103,101,110,100,0
wvs_L_str_8:
        db 102,105,101,108,100,115,101,116,0
wvs_L_str_9:
        db 100,105,115,97,98,108,101,100,0
wvs_L_str_10:
        db 111,112,116,103,114,111,117,112,0
wvs_L_str_11:
        db 105,109,103,0
wvs_L_str_12:
        db 98,114,0
wvs_L_str_13:
        db 104,114,0
wvs_L_str_14:
        db 105,110,112,117,116,0
wvs_L_str_15:
        db 108,105,110,107,0
wvs_L_str_16:
        db 109,101,116,97,0
wvs_L_str_17:
        db 98,97,115,101,0
wvs_L_str_18:
        db 97,114,101,97,0
wvs_L_str_19:
        db 101,109,98,101,100,0
wvs_L_str_20:
        db 99,111,108,0
wvs_L_str_21:
        db 112,97,114,97,109,0
wvs_L_str_22:
        db 115,111,117,114,99,101,0
wvs_L_str_23:
        db 116,114,97,99,107,0
wvs_L_str_24:
        db 119,98,114,0
wvs_L_str_25:
        db 115,99,114,105,112,116,0
wvs_L_str_26:
        db 116,105,116,108,101,0
wvs_L_str_27:
        db 105,102,114,97,109,101,0
wvs_L_str_28:
        db 116,101,120,116,97,114,101,97,0
wvs_L_str_29:
        db 98,111,100,121,0
wvs_L_str_30:
        db 104,101,97,100,0
wvs_L_str_31:
        db 104,116,109,108,0
wvs_L_str_32:
        db 115,101,108,101,99,116,0
wvs_L_str_33:
        db 102,111,114,109,0
wvs_L_str_34:
        db 108,97,110,103,0
wvs_L_str_35:
        db 110,116,104,45,111,102,45,116,121,112,101,0
wvs_L_str_36:
        db 110,116,104,45,108,97,115,116,45,111,102,45,116,121,112,101,0
wvs_L_str_37:
        db 110,116,104,45,99,104,105,108,100,0
wvs_L_str_38:
        db 110,116,104,45,108,97,115,116,45,99,104,105,108,100,0
wvs_L_str_39:
        db 119,104,101,114,101,0
wvs_L_str_40:
        db 110,111,116,0
wvs_L_str_41:
        db 105,115,0
wvs_L_str_42:
        db 109,97,116,99,104,101,115,0
wvs_L_str_43:
        db 45,119,101,98,107,105,116,45,97,110,121,0
wvs_L_str_44:
        db 45,109,111,122,45,97,110,121,0
wvs_L_str_45:
        db 102,105,114,115,116,45,111,102,45,116,121,112,101,0
wvs_L_str_46:
        db 108,97,115,116,45,111,102,45,116,121,112,101,0
wvs_L_str_47:
        db 111,110,108,121,45,111,102,45,116,121,112,101,0
wvs_L_str_48:
        db 102,105,114,115,116,45,99,104,105,108,100,0
wvs_L_str_49:
        db 108,97,115,116,45,99,104,105,108,100,0
wvs_L_str_50:
        db 111,110,108,121,45,99,104,105,108,100,0
wvs_L_str_51:
        db 97,110,121,45,108,105,110,107,0
wvs_L_str_52:
        db 114,111,111,116,0
wvs_L_str_53:
        db 101,109,112,116,121,0
wvs_L_str_54:
        db 99,104,101,99,107,101,100,0
wvs_L_str_55:
        db 101,110,97,98,108,101,100,0
wvs_L_str_56:
        db 98,117,116,116,111,110,0
wvs_L_str_57:
        db 97,0
wvs_L_str_58:
        db 104,114,101,102,0
wvs_L_str_59:
        db 115,101,108,101,99,116,101,100,0
wvs_L_str_60:
        db 111,100,100,0
wvs_L_str_61:
        db 101,118,101,110,0
wvs_L_str_62:
        db 105,100,0
wvs_L_str_63:
        db 99,108,97,115,115,0
wvs_L_str_64:
        db 120,109,108,58,108,97,110,103,0
wvs_L_str_65:
        db 116,97,98,108,101,0
wvs_L_str_66:
        db 116,98,111,100,121,0
wvs_L_str_67:
        db 116,104,101,97,100,0
wvs_L_str_68:
        db 116,102,111,111,116,0
virtual at 0

end virtual
