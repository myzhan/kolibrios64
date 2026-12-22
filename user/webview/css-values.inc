; Generated native x86-64 assembly.
wv_values:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        sub rsp, 312
        mov rbx, rdx
        mov rax, rdi
        lea rdi, [rbp - 72]
        mov qword[rdi], rcx
        mov qword[rdi + 8], r8
        mov qword[rdi + 16], r9
        mov qword[rdi + 24], 4096
        lea rcx, [rbp - 336]
        mov qword[rdi + 32], rcx
        and dword[rdi + 40], 0
        mov ecx, dword[rbp + 16]
        mov dword[rdi + 44], ecx
        mov edx, esi
        add rdx, rax
        push 8
        pop rcx
        mov rsi, rax
        xor r8d, r8d
        call css_var_expand
        push -1
        pop r14
        test eax, eax
        je wvc_LBB0_3
        lea r15, [rbp - 72]
        movsxd rax, dword[r15 + 40]
        lea rdx, [rax + rbp]
        add rdx, -336
        mov qword[r15 + 32], rbx
        and dword[r15 + 40], 0
        lea rsi, [rbp - 336]
        push 1
        pop rcx
        mov rdi, r15
        mov r8d, ecx
        call css_var_expand
        mov ecx, dword[r15 + 40]
        test ecx, ecx
        setne dl
        and dl, al
        cmp dl, 1
        jne wvc_LBB0_3
        movsxd rax, ecx
        mov byte[rbx + rax], 0
        mov r14d, ecx
wvc_LBB0_3:
        mov eax, r14d
        add rsp, 312
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
css_var_expand:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 152
        mov qword[rbp - 88], rsi
        mov qword[rbp - 80], rdx
        test ecx, ecx
        je wvc_LBB1_100
        mov r15d, r8d
        mov r12, rdi
        dec ecx
        mov dword[rbp - 144], ecx
        push 1
        pop rax
        push 4
        pop r13
        mov dword[rbp - 52], eax
        mov qword[rbp - 120], rdi
        mov dword[rbp - 140], r8d
wvc_LBB1_2:
        mov qword[rbp - 48], rdx
wvc_LBB1_3:
        mov r14, rsi
wvc_LBB1_4:
        cmp r14, rdx
        jae wvc_LBB1_5
        movsxd rbx, dword[r12 + 40]
        cmp rbx, 254
        jg wvc_LBB1_100
        cmp dword[rbp - 52], 0
        je wvc_LBB1_86
        mov rdi, r14
        mov rsi, qword[rbp - 48]
        mov edx, r13d
        call wv_word
        test r15d, r15d
        jne wvc_LBB1_73
        cmp eax, 1986097704
        jne wvc_LBB1_73
        add r14, 4
        mov qword[rbp - 88], r14
        mov qword[rbp - 168], r14
        mov rcx, qword[rbp - 48]
        mov qword[rbp - 160], rcx
wvc_LBB1_11:
        cmp r14, rcx
        jae wvc_LBB1_15
        movzx eax, byte[r14]
        cmp eax, 41
        je wvc_LBB1_15
        cmp eax, 44
        je wvc_LBB1_15
        inc r14
        jmp wvc_LBB1_11
wvc_LBB1_15:
        mov qword[rbp - 88], r14
        mov qword[rbp - 160], r14
        lea rdi, [rbp - 168]
        call wv_trim
        mov rax, qword[rbp - 168]
        mov rcx, qword[rbp - 160]
        mov qword[rbp - 136], rax
        sub rcx, rax
        mov qword[rbp - 192], rcx
        cmp rcx, 3
        jl wvc_LBB1_100
        mov rax, qword[rbp - 136]
        cmp byte[rax], 45
        jne wvc_LBB1_100
        mov rax, qword[rbp - 136]
        cmp byte[rax + 1], 45
        jne wvc_LBB1_100
        mov rax, qword[r12 + 16]
        mov ecx, dword[rax + 20]
        add ecx, dword[rax + 16]
        mov dword[rbp - 100], ecx
        xor r15d, r15d
        mov qword[rbp - 128], 0
        mov qword[rbp - 96], 0
        mov qword[rbp - 152], rax
wvc_LBB1_19:
        mov r13d, dword[r12 + 24]
        cmp r15d, dword[rbp - 100]
        ja wvc_LBB1_56
        mov qword[rbp - 112], r15
        test r13d, r13d
        je wvc_LBB1_100
        dec r13d
        mov dword[r12 + 24], r13d
        mov r15, qword[rbp - 112]
        cmp r15d, dword[rbp - 100]
        jae wvc_LBB1_22
        mov eax, r15d
        mov rcx, qword[rbp - 152]
        sub eax, dword[rcx + 16]
        jae wvc_LBB1_28
        mov rbx, qword[r12 + 8]
        mov eax, r15d
        imul rax, rax, 28
        cmp dword[rbx + rax + 4], 5
        jne wvc_LBB1_55
        add rbx, rax
        mov r12, qword[r12]
        mov esi, dword[rbx]
        cmp byte[r12 + rsi], 58
        jne wvc_LBB1_26
        add rsi, r12
        lea rdi, [rsi + 1]
        add rsi, 5
        push 4
        pop rdx
        call wv_word
        cmp eax, 1919905652
        je wvc_LBB1_29
wvc_LBB1_26:
        mov r12, qword[rbp - 120]
        jmp wvc_LBB1_55
wvc_LBB1_22:
        mov rax, qword[rbp - 152]
        mov r15, qword[rax]
        mov rbx, qword[rax + 8]
        jmp wvc_LBB1_30
wvc_LBB1_28:
        mov rbx, qword[rcx + 8*rax + 24]
        mov r12, qword[r12]
wvc_LBB1_29:
        mov r15d, dword[rbx + 8]
        mov ebx, dword[rbx + 12]
        add r15, r12
        add rbx, r12
        mov r12, qword[rbp - 120]
wvc_LBB1_30:
        test r15, r15
        je wvc_LBB1_54
wvc_LBB1_31:
        cmp r15, rbx
        jae wvc_LBB1_54
        sub r13d, 1
        jb wvc_LBB1_100
        mov dword[r12 + 24], r13d
        mov qword[rbp - 72], r15
        mov qword[rbp - 64], rbx
wvc_LBB1_34:
        cmp r15, rbx
        jae wvc_LBB1_37
        mov al, byte[r15]
        and al, -2
        cmp al, 58
        je wvc_LBB1_37
        inc r15
        jmp wvc_LBB1_34
wvc_LBB1_37:
        mov qword[rbp - 64], r15
        cmp r15, rbx
        je wvc_LBB1_54
        movzx eax, byte[r15]
        cmp eax, 58
        je wvc_LBB1_41
        cmp eax, 59
        jne wvc_LBB1_54
        inc r15
        jmp wvc_LBB1_31
wvc_LBB1_41:
        inc r15
        mov qword[rbp - 184], r15
        mov qword[rbp - 176], rbx
wvc_LBB1_42:
        cmp r15, rbx
        jae wvc_LBB1_45
        cmp byte[r15], 59
        je wvc_LBB1_45
        inc r15
        jmp wvc_LBB1_42
wvc_LBB1_45:
        mov qword[rbp - 176], r15
        cmp r15, rbx
        je wvc_LBB1_47
        xor eax, eax
        cmp byte[r15], 59
        sete al
        add r15, rax
wvc_LBB1_47:
        lea rdi, [rbp - 72]
        call wv_trim
        mov rax, qword[rbp - 72]
        mov rcx, qword[rbp - 64]
        mov rdx, rcx
        sub rdx, rax
        cmp rdx, qword[rbp - 192]
        jne wvc_LBB1_31
        mov rdx, qword[rbp - 136]
wvc_LBB1_49:
        cmp rax, rcx
        jae wvc_LBB1_52
        mov sil, byte[rax]
        cmp sil, byte[rdx]
        jne wvc_LBB1_52
        inc rax
        inc rdx
        jmp wvc_LBB1_49
wvc_LBB1_52:
        cmp rax, rcx
        jne wvc_LBB1_31
        lea rdi, [rbp - 184]
        call wv_trim
        mov rax, qword[rbp - 184]
        mov qword[rbp - 96], rax
        mov rax, qword[rbp - 176]
        mov qword[rbp - 128], rax
        jmp wvc_LBB1_31
wvc_LBB1_54:
        mov r15, qword[rbp - 112]
wvc_LBB1_55:
        inc r15d
        jmp wvc_LBB1_19
wvc_LBB1_56:
        test r13d, r13d
        je wvc_LBB1_100
        mov rbx, qword[rbp - 48]
        cmp r14, rbx
        je wvc_LBB1_68
        cmp byte[r14], 44
        jne wvc_LBB1_68
        inc r14
        mov qword[rbp - 88], r14
        mov qword[rbp - 72], r14
        mov qword[rbp - 64], rbx
        xor eax, eax
wvc_LBB1_60:
        cmp r14, rbx
        jae wvc_LBB1_66
        mov sil, byte[r14]
        xor ecx, ecx
        cmp sil, 40
        sete dl
        cmp sil, 41
        jne wvc_LBB1_62
        test eax, eax
        je wvc_LBB1_66
        dec eax
        jmp wvc_LBB1_65
wvc_LBB1_62:
        mov cl, dl
        add eax, ecx
wvc_LBB1_65:
        inc r14
        jmp wvc_LBB1_60
wvc_LBB1_66:
        mov qword[rbp - 88], r14
        mov qword[rbp - 64], r14
        lea rdi, [rbp - 72]
        call wv_trim
        cmp qword[rbp - 96], 0
        jne wvc_LBB1_68
        mov rax, qword[rbp - 64]
        mov qword[rbp - 128], rax
        mov rax, qword[rbp - 72]
        mov qword[rbp - 96], rax
wvc_LBB1_68:
        cmp r14, rbx
        je wvc_LBB1_100
        cmp byte[r14], 41
        jne wvc_LBB1_100
        inc r14
        mov qword[rbp - 88], r14
        cmp qword[rbp - 96], 0
        je wvc_LBB1_100
        mov rdi, r12
        mov rsi, qword[rbp - 96]
        mov rdx, qword[rbp - 128]
        mov ecx, dword[rbp - 144]
        xor r8d, r8d
        call css_var_expand
        test eax, eax
        je wvc_LBB1_100
        mov r15d, dword[rbp - 140]
        push 4
        pop r13
        mov rdx, qword[rbp - 48]
        jmp wvc_LBB1_4
wvc_LBB1_73:
        mov rcx, qword[rbp - 48]
        sub rcx, r14
        cmp rcx, 5
        jl wvc_LBB1_86
        test r15d, r15d
        je wvc_LBB1_86
        cmp eax, 1667329123
        jne wvc_LBB1_86
        cmp byte[r14 + 4], 40
        je wvc_LBB1_77
wvc_LBB1_86:
        lea rsi, [r14 + 1]
        mov qword[rbp - 88], rsi
        movzx eax, byte[r14]
        lea ecx, [rbx + 1]
        mov rdx, qword[r12 + 32]
        mov dword[r12 + 40], ecx
        mov byte[rdx + rbx], al
        cmp eax, 39
        je wvc_LBB1_89
        cmp eax, 34
        jne wvc_LBB1_88
wvc_LBB1_89:
        mov rdx, qword[rbp - 48]
wvc_LBB1_90:
        cmp rsi, rdx
        jae wvc_LBB1_91
        movsxd rcx, dword[r12 + 40]
        cmp rcx, 254
        jg wvc_LBB1_100
        mov r9b, byte[rsi]
        mov rdi, qword[r12 + 32]
        lea r8d, [rcx + 1]
        mov dword[r12 + 40], r8d
        mov byte[rdi + rcx], r9b
        lea rcx, [rsi + 1]
        cmp byte[rsi], al
        mov rsi, rcx
        jne wvc_LBB1_90
        jmp wvc_LBB1_94
wvc_LBB1_88:
        mov rdx, qword[rbp - 48]
        jmp wvc_LBB1_95
wvc_LBB1_91:
        mov rcx, rsi
wvc_LBB1_94:
        mov qword[rbp - 88], rcx
        mov rsi, rcx
wvc_LBB1_95:
        mov ecx, eax
        or cl, 32
        add cl, -97
        lea edi, [rax - 48]
        mov dword[rbp - 52], 0
        cmp dil, 10
        jb wvc_LBB1_3
        cmp cl, 26
        jb wvc_LBB1_3
        cmp eax, 45
        je wvc_LBB1_3
        cmp eax, 95
        je wvc_LBB1_3
        xor ecx, ecx
        test al, al
        setns cl
        mov dword[rbp - 52], ecx
        jmp wvc_LBB1_3
wvc_LBB1_77:
        add r14, 5
        mov qword[rbp - 88], r14
        mov ecx, dword[r12 + 44]
        lea rdi, [rbp - 88]
        mov esi, r13d
        lea rdx, [rbp - 72]
        call css_calc_one
        cmp ebx, 246
        jg wvc_LBB1_100
        test eax, eax
        je wvc_LBB1_100
        mov rax, qword[rbp - 72]
        test rax, rax
        js wvc_LBB1_100
        xor edx, edx
        mov ecx, 10000
        div rcx
        mov rsi, rax
        xor edx, edx
        push 10
        pop r9
        div r9d
        push 1
        pop rcx
wvc_LBB1_81:
        cmp ecx, eax
        ja wvc_LBB1_83
        imul ecx, ecx, 10
        jmp wvc_LBB1_81
wvc_LBB1_84:
        mov eax, esi
        xor edx, edx
        div ecx
        add al, 48
        mov rsi, qword[r12 + 32]
        movsxd rdi, dword[r12 + 40]
        lea r8d, [rdi + 1]
        mov dword[r12 + 40], r8d
        mov byte[rsi + rdi], al
        mov esi, edx
        mov eax, ecx
        xor edx, edx
        div r9d
        mov ecx, eax
wvc_LBB1_83:
        test ecx, ecx
        jne wvc_LBB1_84
        mov rax, qword[r12 + 32]
        movsxd rcx, dword[r12 + 40]
        lea edx, [rcx + 1]
        mov dword[r12 + 40], edx
        mov byte[rax + rcx], 112
        mov rax, qword[r12 + 32]
        movsxd rcx, dword[r12 + 40]
        lea edx, [rcx + 1]
        mov dword[r12 + 40], edx
        mov byte[rax + rcx], 120
        mov rsi, qword[rbp - 88]
        mov rdx, qword[rbp - 80]
        jmp wvc_LBB1_2
wvc_LBB1_100:
        xor eax, eax
wvc_LBB1_101:
        add rsp, 152
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
wvc_LBB1_5:
        push 1
        pop rax
        jmp wvc_LBB1_101
wv_hide_indent:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        sub rsp, 32
        mov qword[rbp - 32], rdi
        mov r14d, esi
        add r14, rdi
        mov qword[rbp - 24], r14
        test esi, esi
        je wvc_LBB2_1
        lea rdi, [rbp - 32]
        lea rdx, [rbp - 40]
        xor ebx, ebx
        xor esi, esi
        xor ecx, ecx
        call css_calc_value
        test eax, eax
        je wvc_LBB2_6
        mov rax, qword[rbp - 32]
        cmp rax, qword[rbp - 24]
        jne wvc_LBB2_6
        mov al, byte[r14 - 1]
        add al, -48
        cmp al, 10
        jb wvc_LBB2_6
        mov rax, -10000000
        add rax, qword[rbp - 40]
        xor ebx, ebx
        cmp rax, -19999999
        setb bl
        jmp wvc_LBB2_6
wvc_LBB2_1:
        xor ebx, ebx
wvc_LBB2_6:
        mov eax, ebx
        add rsp, 32
        pop rbx
        pop r14
        pop rbp
        ret
css_calc_value:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 40
        mov qword[rbp - 72], rcx
        mov r14, rdx
        mov ebx, esi
        mov r15, rdi
        call wv_space
        mov r12, qword[r15]
        mov r13, qword[r15 + 8]
        cmp r12, r13
        je wvc_LBB3_1
        movzx eax, byte[r12]
        cmp eax, 45
        setne r8b
        je wvc_LBB3_4
        cmp eax, 43
        jne wvc_LBB3_1
wvc_LBB3_4:
        inc r12
        mov qword[r15], r12
        jmp wvc_LBB3_5
wvc_LBB3_1:
        mov r8b, 1
wvc_LBB3_5:
        and qword[rbp - 56], 0
        cmp r12, r13
        je wvc_LBB3_7
        cmp byte[r12], 40
        jne wvc_LBB3_7
        mov qword[rbp - 64], r14
        inc r12
        mov qword[r15], r12
        xor r14d, r14d
        test ebx, ebx
        je wvc_LBB3_38
        mov r12d, r8d
        dec ebx
        lea rdx, [rbp - 56]
        mov rdi, r15
        mov esi, ebx
        mov rcx, qword[rbp - 72]
        call css_calc_one
        test eax, eax
        je wvc_LBB3_38
        mov rbx, qword[rbp - 56]
        mov edx, r12d
        jmp wvc_LBB3_36
wvc_LBB3_7:
        xor eax, eax
        xor ecx, ecx
wvc_LBB3_8:
        cmp r12, r13
        jae wvc_LBB3_16
        mov dl, byte[r12]
        add dl, -48
        cmp dl, 9
        ja wvc_LBB3_16
        imul rax, rax, 10
        lea rdx, [r12 + 1]
        mov qword[r15], rdx
        movzx esi, byte[r12]
        add rax, rsi
        add rax, -48
        cmp rax, 1000000
        jg wvc_LBB3_11
        inc ecx
        mov r12, rdx
        jmp wvc_LBB3_8
wvc_LBB3_16:
        imul rbx, rax, 10000
        mov qword[rbp - 56], rbx
        cmp r12, r13
        mov qword[rbp - 64], r14
        je wvc_LBB3_23
        cmp byte[r12], 46
        jne wvc_LBB3_23
        inc r12
        mov qword[r15], r12
        mov eax, 10000
        push 10
        pop rsi
wvc_LBB3_19:
        cmp r12, r13
        jae wvc_LBB3_22
        mov dl, byte[r12]
        add dl, -48
        cmp dl, 9
        ja wvc_LBB3_22
        cqo
        idiv rsi
        lea rdx, [r12 + 1]
        mov qword[r15], rdx
        movzx edi, byte[r12]
        add rdi, -48
        imul rdi, rax
        add rbx, rdi
        inc ecx
        mov r12, rdx
        jmp wvc_LBB3_19
wvc_LBB3_22:
        mov qword[rbp - 56], rbx
wvc_LBB3_23:
        xor r14d, r14d
        test ecx, ecx
        je wvc_LBB3_38
        mov byte[rbp - 41], r8b
        push 2
        pop rdx
        mov rdi, r12
        mov rsi, r13
        call wv_word
        cmp eax, 25965
        je wvc_LBB3_28
        cmp eax, 28792
        je wvc_LBB3_26
        push 3
        pop rdx
        mov rdi, r12
        mov rsi, r13
        call wv_word
        cmp eax, 7497069
        jne wvc_LBB3_31
        imul rbx, rbx, 14
        add r12, 3
        jmp wvc_LBB3_27
wvc_LBB3_28:
        imul rbx, rbx, 14
wvc_LBB3_26:
        add r12, 2
wvc_LBB3_27:
        mov qword[r15], r12
wvc_LBB3_35:
        mov dl, byte[rbp - 41]
wvc_LBB3_36:
        mov rax, -10000000001
        add rax, rbx
        mov rcx, -20000000001
        cmp rax, rcx
        mov rcx, qword[rbp - 64]
        jae wvc_LBB3_37
wvc_LBB3_11:
        xor r14d, r14d
        jmp wvc_LBB3_38
wvc_LBB3_37:
        mov rax, rbx
        neg rax
        test dl, dl
        cmovne rax, rbx
        mov qword[rcx], rax
        push 1
        pop r14
wvc_LBB3_38:
        mov eax, r14d
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
wvc_LBB3_31:
        cmp r12, r13
        mov dl, byte[rbp - 41]
        je wvc_LBB3_36
        cmp byte[r12], 37
        jne wvc_LBB3_36
        inc r12
        mov qword[r15], r12
        mov rcx, qword[rbp - 72]
        lea eax, [rcx - 65536]
        cmp eax, -65535
        jb wvc_LBB3_38
        mov eax, ecx
        imul rbx, rax
        push 100
        pop rcx
        mov rax, rbx
        cqo
        idiv rcx
        mov rbx, rax
        jmp wvc_LBB3_35
wv_word:
        push rbp
        mov rbp, rsp
        xor eax, eax
wvc_LBB4_1:
        add edx, -1
        jae wvc_LBB4_4
        cmp rdi, rsi
        jae wvc_LBB4_4
        shl eax, 8
        movzx ecx, byte[rdi]
        inc rdi
        or ecx, eax
        or ecx, 32
        mov eax, ecx
        jmp wvc_LBB4_1
wvc_LBB4_4:
        pop rbp
        ret
wv_trim:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
        call wv_space
        mov rax, qword[rbx]
        mov rcx, qword[rbx + 8]
wvc_LBB5_1:
        dec rcx
        lea rdx, [rcx + 1]
        cmp rdx, rax
        jbe wvc_LBB5_4
        cmp byte[rcx], 32
        ja wvc_LBB5_4
        mov qword[rbx + 8], rcx
        jmp wvc_LBB5_1
wvc_LBB5_4:
        add rsp, 8
        pop rbx
        pop rbp
        ret
css_calc_one:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 40
        mov r12d, ecx
        mov qword[rbp - 64], rdx
        mov r13d, esi
        mov r15, rdi
        lea rdx, [rbp - 56]
        xor ebx, ebx
        mov dword[rbp - 44], 0
wvc_LBB6_1:
        mov rdi, r15
        mov esi, r13d
        mov ecx, r12d
        call css_calc_value
        test eax, eax
        je wvc_LBB6_13
        mov qword[rbp - 72], rbx
        mov rdi, r15
        call wv_space
        mov rbx, qword[rbp - 56]
wvc_LBB6_3:
        mov rsi, qword[r15]
        mov rcx, qword[r15 + 8]
        cmp rsi, rcx
        jae wvc_LBB6_16
        movzx edx, byte[rsi]
        cmp edx, 47
        je wvc_LBB6_6
        cmp edx, 42
        jne wvc_LBB6_16
wvc_LBB6_6:
        lea rcx, [rsi + 1]
        mov qword[r15], rcx
        mov r14b, byte[rsi]
        mov rdi, r15
        mov esi, r13d
        lea rdx, [rbp - 80]
        mov ecx, r12d
        call css_calc_value
        test eax, eax
        je wvc_LBB6_13
        mov rcx, qword[rbp - 80]
        cmp r14b, 47
        jne wvc_LBB6_10
        test rcx, rcx
        je wvc_LBB6_13
        imul rax, rbx, 10000
        cqo
        jmp wvc_LBB6_12
wvc_LBB6_10:
        imul rbx, rcx
        jo wvc_LBB6_13
        mov rax, rbx
        cqo
        mov ecx, 10000
wvc_LBB6_12:
        idiv rcx
        mov rbx, rax
        mov rax, -10000000001
        add rax, rbx
        mov rcx, -20000000001
        cmp rax, rcx
        jb wvc_LBB6_13
        mov rdi, r15
        call wv_space
        jmp wvc_LBB6_3
wvc_LBB6_16:
        mov rdx, rbx
        neg rdx
        cmp dword[rbp - 44], 0
        cmove rdx, rbx
        mov rbx, qword[rbp - 72]
        add rbx, rdx
        mov rax, -10000000001
        lea rdx, [rbx + rax]
        mov rax, -20000000001
        cmp rdx, rax
        jb wvc_LBB6_13
        cmp rsi, rcx
        je wvc_LBB6_13
        movzx ecx, byte[rsi]
        cmp ecx, 43
        je wvc_LBB6_22
        push 1
        pop rax
        cmp ecx, 45
        jne wvc_LBB6_20
        jmp wvc_LBB6_23
wvc_LBB6_22:
        xor eax, eax
wvc_LBB6_23:
        mov dword[rbp - 44], eax
        inc rsi
        mov qword[r15], rsi
        lea rdx, [rbp - 56]
        jmp wvc_LBB6_1
wvc_LBB6_13:
        xor eax, eax
wvc_LBB6_14:
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
wvc_LBB6_20:
        cmp ecx, 41
        mov eax, 0
        jne wvc_LBB6_14
        inc rsi
        mov qword[r15], rsi
        mov rax, qword[rbp - 64]
        mov qword[rax], rbx
        push 1
        pop rax
        jmp wvc_LBB6_14
wv_space:
        push rbp
        mov rbp, rsp
        mov rax, qword[rdi]
        mov rcx, qword[rdi + 8]
wvc_LBB7_1:
        cmp rax, rcx
        jae wvc_LBB7_4
        cmp byte[rax], 32
        ja wvc_LBB7_4
        inc rax
        mov qword[rdi], rax
        jmp wvc_LBB7_1
wvc_LBB7_4:
        pop rbp
        ret
virtual at 0

end virtual
