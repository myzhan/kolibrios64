; Generated native x86-64 assembly.
wv_grid_heights:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 408
        xor r8d, r8d
        test esi, esi
        cmovle esi, r8d
        imul rax, rsi, 104
        mov qword[rbp - 48], rax
        xor ecx, ecx
wvf_LBB0_1:
        cmp qword[rbp - 48], r8
        je wvf_LBB0_2
        mov r9d, dword[rdi + r8 + 92]
        add r9d, dword[rdi + r8 + 88]
        cmp ecx, r9d
        cmovle ecx, r9d
        add r8, 104
        jmp wvf_LBB0_1
wvf_LBB0_2:
        cmp ecx, 96
        jle wvf_LBB0_3
        xor eax, eax
        jmp wvf_LBB0_32
wvf_LBB0_3:
        xor r9d, r9d
        test ecx, ecx
        mov r8d, 0
        cmovg r8d, ecx
wvf_LBB0_4:
        cmp r8, r9
        je wvf_LBB0_5
        and dword[rbp + 4*r9 - 448], 0
        inc r9
        jmp wvf_LBB0_4
wvf_LBB0_5:
        xor r9d, r9d
        xor r10d, r10d
wvf_LBB0_6:
        cmp r10d, 2
        je wvf_LBB0_16
        xor r11d, r11d
wvf_LBB0_8:
        cmp r11, rsi
        je wvf_LBB0_9
        imul rbx, r11, 104
        mov r14d, dword[rdi + rbx + 92]
        xor r15d, r15d
        cmp r14d, 2
        setge r15b
        cmp r10d, r15d
        jne wvf_LBB0_15
        add rbx, rdi
        mov r15d, dword[rbx + 4]
        lea r12d, [r14 - 1]
        mov r13d, dword[rdx + 20]
        imul r13d, r12d
        sub r15d, r13d
        test r14d, r14d
        cmovle r14d, r9d
        xor r13d, r13d
wvf_LBB0_12:
        cmp r14d, r13d
        je wvf_LBB0_13
        movsxd rax, dword[rbx + 88]
        add rax, r13
        sub r15d, dword[rbp + 4*rax - 448]
        inc r13
        jmp wvf_LBB0_12
wvf_LBB0_13:
        test r15d, r15d
        jle wvf_LBB0_15
        add r12d, dword[rbx + 88]
        movsxd rax, r12d
        add dword[rbp + 4*rax - 448], r15d
wvf_LBB0_15:
        inc r11
        jmp wvf_LBB0_8
wvf_LBB0_9:
        inc r10d
        jmp wvf_LBB0_6
wvf_LBB0_16:
        xor r9d, r9d
        xor esi, esi
wvf_LBB0_17:
        cmp r8, r9
        je wvf_LBB0_18
        mov r10d, dword[rbp + 4*r9 - 448]
        mov dword[rbp + 4*r9 - 448], esi
        test r10d, r10d
        je wvf_LBB0_23
        add r10d, esi
        add r10d, dword[rdx + 20]
        mov esi, r10d
wvf_LBB0_23:
        inc r9
        jmp wvf_LBB0_17
wvf_LBB0_18:
        mov eax, ecx
        mov dword[rbp + 4*rax - 448], esi
        xor ecx, ecx
        xor r8d, r8d
wvf_LBB0_19:
        cmp qword[rbp - 48], r8
        je wvf_LBB0_20
        movsxd rax, dword[rdi + r8 + 88]
        movsxd r9, dword[rdi + r8 + 92]
        add r9, rax
        mov r9d, dword[rbp + 4*r9 - 448]
        mov r10d, dword[rbp + 4*rax - 448]
        mov eax, dword[rdx + 20]
        add eax, r10d
        add eax, dword[rdi + r8 + 4]
        sub r9d, eax
        test r9d, r9d
        jg wvf_LBB0_26
        xor r9d, r9d
wvf_LBB0_26:
        mov ebx, dword[rdx + 12]
        cmp ebx, 1
        jne wvf_LBB0_28
        shr r9d, 1
        add r9d, r10d
        mov dword[rdi + r8 + 8], r9d
        xor r11d, r11d
        jmp wvf_LBB0_30
wvf_LBB0_28:
        xor r11d, r11d
        cmp ebx, 2
        mov eax, 0
        cmove eax, r9d
        add eax, r10d
        mov dword[rdi + r8 + 8], eax
        test ebx, ebx
        jne wvf_LBB0_30
        cmp dword[rdi + r8 + 56], 0
        cmovne r9d, ecx
        mov r11d, r9d
wvf_LBB0_30:
        mov dword[rdi + r8 + 12], r11d
        add r8, 104
        jmp wvf_LBB0_19
wvf_LBB0_20:
        sub esi, dword[rdx + 20]
        xor eax, eax
        test esi, esi
        cmovg eax, esi
wvf_LBB0_32:
        add rsp, 408
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
wv_flex_css:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 104
        mov ebx, ecx
        mov qword[rbp - 48], rdi
        lea r15, [rbp - 112]
        mov qword[r15], rsi
        mov r12d, edx
        mov qword[rbp - 80], rsi
        add r12, rsi
        mov qword[r15 + 8], r12
        mov rdi, r15
        call fx_next
        mov r14, rax
        mov r13, rdx
        mov rdi, r15
        call fx_next
        mov qword[rbp - 88], rax
        mov qword[rbp - 96], rdx
        mov rdi, r15
        call fx_next
        mov qword[rbp - 128], rax
        mov qword[rbp - 120], rdx
        mov rdi, r14
        mov rsi, r13
        xor edx, edx
        call fx_number
        mov dword[rbp - 68], eax
        push 1
        pop r15
        mov qword[rbp - 64], r14
        mov rdi, r14
        mov qword[rbp - 56], r13
        mov rsi, r13
        mov edx, r15d
        call fx_number
        mov r13d, eax
        lea eax, [rbx - 16]
        cmp eax, 3
        jb wvf_LBB1_26
        cmp ebx, 21
        je wvf_LBB1_69
        cmp ebx, 1
        je wvf_LBB1_62
        cmp ebx, 2
        je wvf_LBB1_54
        cmp ebx, 3
        je wvf_LBB1_30
        cmp ebx, 4
        je wvf_LBB1_49
        cmp ebx, 5
        je wvf_LBB1_33
        cmp ebx, 6
        je wvf_LBB1_58
        cmp ebx, 7
        je wvf_LBB1_38
        cmp ebx, 8
        je wvf_LBB1_35
        cmp ebx, 9
        je wvf_LBB1_64
        cmp ebx, 10
        je wvf_LBB1_42
        cmp ebx, 11
        je wvf_LBB1_66
        cmp ebx, 12
        je wvf_LBB1_53
        cmp ebx, 13
        je wvf_LBB1_60
        cmp ebx, 14
        je wvf_LBB1_57
        cmp ebx, 15
        je wvf_LBB1_37
        cmp ebx, 19
        mov r14, qword[rbp - 64]
        je wvf_LBB1_51
        cmp ebx, 20
        je wvf_LBB1_43
        test ebx, ebx
        jne wvf_LBB1_127
        lea rdx, [wvf_L_str]
        mov r14, qword[rbp - 64]
        mov rdi, r14
        mov rbx, qword[rbp - 56]
        mov rsi, rbx
        call fx_equal
        test eax, eax
        jne wvf_LBB1_124
        lea rdx, [wvf_L_str_1]
        mov rdi, r14
        mov rsi, rbx
        call fx_equal
        test eax, eax
        jne wvf_LBB1_124
        lea rdx, [wvf_L_str_2]
        mov rdi, r14
        mov rsi, rbx
        call fx_equal
        push 2
        pop r15
        test eax, eax
        jne wvf_LBB1_124
        lea rdx, [wvf_L_str_3]
        mov rdi, r14
        mov rsi, rbx
        call fx_equal
        test eax, eax
        jne wvf_LBB1_124
        lea rdx, [wvf_L_str_4]
        mov rdi, r14
        mov rsi, rbx
        call fx_equal
        test eax, eax
        je wvf_LBB1_123
        push 3
        pop r15
        jmp wvf_LBB1_124
wvf_LBB1_26:
        mov rax, qword[rbp - 80]
        mov qword[rbp - 112], rax
        mov qword[rbp - 104], r12
        cmp ebx, 18
        je wvf_LBB1_100
        lea rdi, [rbp - 112]
        push 47
        pop rsi
        call grid_part
        lea rdi, [rbp - 144]
        mov qword[rdi], rax
        mov qword[rdi + 8], rdx
        call fx_next
        mov r14, rax
        mov r15, rdx
        xor r12d, r12d
        mov rdi, rax
        mov rsi, rdx
        xor edx, edx
        call fx_number
        test eax, eax
        cmovg r12d, eax
        mov rax, qword[rbp - 48]
        mov dword[rax + 88], r12d
        cmp ebx, 17
        je wvf_LBB1_127
        lea rdx, [wvf_L_str_23]
        mov rdi, r14
        mov rsi, r15
        call fx_equal
        test eax, eax
        je wvf_LBB1_98
        lea rdi, [rbp - 144]
        call fx_next
        mov rdi, rax
        mov rsi, rdx
        xor edx, edx
        call fx_number
        jmp wvf_LBB1_99
wvf_LBB1_30:
        lea rdx, [wvf_L_str_13]
        mov r15, qword[rbp - 64]
        mov rdi, r15
        mov r14, qword[rbp - 56]
        mov rsi, r14
        call fx_equal
        test eax, eax
        je wvf_LBB1_85
        push 1
wvf_LBB1_32:
        pop rbx
        jmp wvf_LBB1_118
wvf_LBB1_33:
        test r13d, r13d
        js wvf_LBB1_127
        mov rax, qword[rbp - 48]
        mov dword[rax + 16], r13d
        jmp wvf_LBB1_127
wvf_LBB1_35:
        mov ecx, dword[rbp - 68]
        test ecx, ecx
        js wvf_LBB1_127
        mov rax, qword[rbp - 48]
        mov dword[rax + 24], ecx
        jmp wvf_LBB1_127
wvf_LBB1_37:
        mov rax, qword[rbp - 48]
        mov rcx, qword[rbp - 64]
        mov qword[rax + 72], rcx
        mov rcx, qword[rbp - 56]
        mov qword[rax + 80], rcx
        jmp wvf_LBB1_127
wvf_LBB1_38:
        lea rdx, [wvf_L_str_21]
        mov r12, qword[rbp - 64]
        mov rdi, r12
        mov r15, qword[rbp - 56]
        mov rsi, r15
        call fx_equal
        mov ebx, eax
        test eax, eax
        jne wvf_LBB1_41
        lea rdx, [wvf_L_str_5]
        mov rdi, r12
        mov rsi, r15
        call fx_equal
        test eax, eax
        jne wvf_LBB1_41
        lea rdx, [wvf_L_str_22]
        mov rdi, r12
        mov rsi, r15
        call fx_equal
        test eax, eax
        je wvf_LBB1_111
wvf_LBB1_41:
        mov r14, qword[rbp - 48]
        mov dword[r14 + 24], ebx
        lea rdx, [wvf_L_str_5]
        mov rdi, r12
        mov rsi, r15
        call fx_equal
        xor eax, 1
        mov dword[r14 + 28], eax
        or dword[r14 + 32], -1
        jmp wvf_LBB1_127
wvf_LBB1_42:
        mov rdi, qword[rbp - 64]
        mov rsi, qword[rbp - 56]
        call fx_parse_basis
        mov rcx, qword[rbp - 48]
        mov dword[rcx + 32], eax
        jmp wvf_LBB1_127
wvf_LBB1_43:
        push 1
        pop rbx
        mov rsi, qword[rbp - 56]
        cmp r14, rsi
        jae wvf_LBB1_47
        movzx eax, byte[r14]
        cmp eax, 45
        je wvf_LBB1_46
        cmp eax, 43
        jne wvf_LBB1_47
wvf_LBB1_46:
        inc r14
        xor ecx, ecx
        cmp al, 45
        setne cl
        lea ebx, [2*rcx - 1]
wvf_LBB1_47:
        mov rdi, r14
        xor edx, edx
        call fx_number
        test eax, eax
        setns cl
        mov rdx, qword[rbp - 88]
        cmp rdx, qword[rbp - 96]
        sete dl
        and dl, cl
        cmp dl, 1
        jne wvf_LBB1_127
        imul eax, ebx
        mov rcx, qword[rbp - 48]
        mov dword[rcx + 100], eax
        jmp wvf_LBB1_127
wvf_LBB1_49:
        test r13d, r13d
        js wvf_LBB1_127
        push 1
        pop rdx
        mov rdi, qword[rbp - 88]
        mov rsi, qword[rbp - 96]
        call fx_number
        mov rcx, qword[rbp - 48]
        mov dword[rcx + 20], r13d
        test eax, eax
        cmovns r13d, eax
        mov dword[rcx + 16], r13d
        jmp wvf_LBB1_127
wvf_LBB1_51:
        lea rdx, [wvf_L_str_25]
        mov rdi, r14
        mov rbx, qword[rbp - 56]
        mov rsi, rbx
        call fx_equal
        test eax, eax
        je wvf_LBB1_89
        push 1
        pop rax
        jmp wvf_LBB1_90
wvf_LBB1_53:
        mov rax, qword[rbp - 48]
        mov rcx, qword[rbp - 80]
        mov qword[rax + 40], rcx
        mov qword[rax + 48], r12
        jmp wvf_LBB1_127
wvf_LBB1_54:
        lea rdx, [wvf_L_str_13]
        mov r14, qword[rbp - 64]
        mov rdi, r14
        mov rbx, qword[rbp - 56]
        mov rsi, rbx
        call fx_equal
        test eax, eax
        je wvf_LBB1_91
        push 1
        jmp wvf_LBB1_56
wvf_LBB1_57:
        mov rax, qword[rbp - 48]
        mov rcx, qword[rbp - 80]
        mov qword[rax + 56], rcx
        mov qword[rax + 64], r12
        jmp wvf_LBB1_127
wvf_LBB1_58:
        test r13d, r13d
        js wvf_LBB1_127
        mov rax, qword[rbp - 48]
        mov dword[rax + 20], r13d
        jmp wvf_LBB1_127
wvf_LBB1_60:
        lea rbx, [rbp - 112]
        mov rax, qword[rbp - 80]
        mov qword[rbx], rax
        mov qword[rbx + 8], r12
        push 47
        pop rsi
        mov rdi, rbx
        call grid_part
        mov rdi, qword[rbx]
        mov rsi, qword[rbx + 8]
        cmp rdi, rsi
        jae wvf_LBB1_127
        call grid_trim
        mov rcx, qword[rbp - 48]
        mov qword[rcx + 40], rax
        mov qword[rcx + 48], rdx
        jmp wvf_LBB1_127
wvf_LBB1_62:
        lea rdx, [wvf_L_str_6]
        mov r14, qword[rbp - 64]
        mov rdi, r14
        mov rbx, qword[rbp - 56]
        mov rsi, rbx
        call fx_equal
        test eax, eax
        je wvf_LBB1_93
        push 1
        pop rax
        jmp wvf_LBB1_94
wvf_LBB1_64:
        mov ecx, dword[rbp - 68]
        test ecx, ecx
        js wvf_LBB1_127
        mov rax, qword[rbp - 48]
        mov dword[rax + 28], ecx
        jmp wvf_LBB1_127
wvf_LBB1_66:
        lea rdx, [wvf_L_str_10]
        mov r14, qword[rbp - 64]
        mov rdi, r14
        mov rbx, qword[rbp - 56]
        mov rsi, rbx
        call fx_equal
        test eax, eax
        je wvf_LBB1_95
        push 1
        jmp wvf_LBB1_68
wvf_LBB1_69:
        mov rax, qword[rbp - 120]
        cmp qword[rbp - 128], rax
        jne wvf_LBB1_127
        push -1
        pop rbx
        push -2
        pop r14
        push 2
        pop r12
wvf_LBB1_71:
        mov eax, r12d
        sub r12d, 1
        jb wvf_LBB1_97
        cmp eax, 2
        mov r13, qword[rbp - 88]
        cmove r13, qword[rbp - 64]
        mov r15, qword[rbp - 96]
        cmove r15, qword[rbp - 56]
        cmp r13, r15
        je wvf_LBB1_97
        test ebx, ebx
        js wvf_LBB1_78
wvf_LBB1_74:
        cmp r14d, -2
        jne wvf_LBB1_127
        mov rdi, r13
        mov rsi, r15
        lea rdx, [wvf_L_str_9]
        call fx_equal
        test eax, eax
        jne wvf_LBB1_77
        mov rdi, r13
        mov rsi, r15
        lea rdx, [wvf_L_str_10]
        call fx_equal
        test eax, eax
        je wvf_LBB1_82
wvf_LBB1_77:
        mov rdi, r13
        mov rsi, r15
        lea rdx, [wvf_L_str_10]
        call fx_equal
        mov r14d, eax
        jmp wvf_LBB1_71
wvf_LBB1_78:
        mov rdi, r13
        mov rsi, r15
        lea rdx, [wvf_L_str_6]
        call fx_equal
        test eax, eax
        jne wvf_LBB1_81
        mov rdi, r13
        mov rsi, r15
        lea rdx, [wvf_L_str_7]
        call fx_equal
        test eax, eax
        jne wvf_LBB1_81
        mov rdi, r13
        mov rsi, r15
        lea rdx, [wvf_L_str_8]
        call fx_equal
        test eax, eax
        je wvf_LBB1_74
wvf_LBB1_81:
        mov rdi, r13
        mov rsi, r15
        lea rdx, [wvf_L_str_8]
        call fx_equal
        mov ebx, eax
        xor ebx, 1
        jmp wvf_LBB1_71
wvf_LBB1_82:
        mov rdi, r13
        mov rsi, r15
        lea rdx, [wvf_L_str_11]
        call fx_equal
        test eax, eax
        je wvf_LBB1_84
        push -1
        pop r14
        jmp wvf_LBB1_71
wvf_LBB1_84:
        mov rdi, r13
        mov rsi, r15
        lea rdx, [wvf_L_str_12]
        call fx_equal
        push -1
        pop r14
        test eax, eax
        jne wvf_LBB1_71
        jmp wvf_LBB1_127
wvf_LBB1_85:
        lea rdx, [wvf_L_str_17]
        mov rdi, r15
        mov rsi, r14
        call fx_equal
        push 2
        pop rbx
        test eax, eax
        jne wvf_LBB1_118
        lea rdx, [wvf_L_str_18]
        mov rdi, r15
        mov rsi, r14
        call fx_equal
        test eax, eax
        je wvf_LBB1_87
wvf_LBB1_118:
        mov rax, qword[rbp - 48]
        mov dword[rax + 12], ebx
        jmp wvf_LBB1_127
wvf_LBB1_89:
        lea rdx, [wvf_L_str_26]
        mov rdi, r14
        mov rsi, rbx
        call fx_equal
wvf_LBB1_90:
        mov rcx, qword[rbp - 48]
        mov dword[rcx + 96], eax
        jmp wvf_LBB1_127
wvf_LBB1_91:
        lea rdx, [wvf_L_str_14]
        mov rdi, r14
        mov rsi, rbx
        call fx_equal
        test eax, eax
        je wvf_LBB1_106
        push 2
        jmp wvf_LBB1_56
wvf_LBB1_93:
        lea rdx, [wvf_L_str_7]
        mov rdi, r14
        mov rsi, rbx
        call fx_equal
wvf_LBB1_94:
        mov rcx, qword[rbp - 48]
        mov dword[rcx + 4], eax
        jmp wvf_LBB1_127
wvf_LBB1_95:
        lea rdx, [wvf_L_str_11]
        mov rdi, r14
        mov rsi, rbx
        call fx_equal
        test eax, eax
        je wvf_LBB1_108
        push -1
wvf_LBB1_68:
        pop rax
wvf_LBB1_109:
        mov rcx, qword[rbp - 48]
        jmp wvf_LBB1_110
wvf_LBB1_97:
        xor eax, eax
        cmp ebx, 1
        sete al
        mov rcx, qword[rbp - 48]
        mov dword[rcx + 4], eax
        xor eax, eax
        cmp r14d, -2
        cmovne eax, r14d
wvf_LBB1_110:
        mov dword[rcx + 36], eax
        jmp wvf_LBB1_127
wvf_LBB1_98:
        push 1
        pop rax
wvf_LBB1_99:
        mov rcx, qword[rbp - 48]
        mov dword[rcx + 92], eax
wvf_LBB1_100:
        lea rdi, [rbp - 112]
        call fx_next
        mov rbx, rax
        mov r14, rdx
        lea rdx, [wvf_L_str_23]
        mov rdi, rax
        mov rsi, r14
        call fx_equal
        test eax, eax
        je wvf_LBB1_102
        lea rdi, [rbp - 112]
        call fx_next
        mov rdi, rax
        mov rsi, rdx
        xor edx, edx
        call fx_number
        mov rcx, qword[rbp - 48]
        mov dword[rcx + 92], eax
        jmp wvf_LBB1_127
wvf_LBB1_102:
        lea rdx, [wvf_L_str_24]
        mov rdi, rbx
        mov rsi, r14
        call fx_equal
        test eax, eax
        je wvf_LBB1_104
        mov rax, qword[rbp - 48]
        mov dword[rax + 92], 16
        jmp wvf_LBB1_127
wvf_LBB1_104:
        cmp rbx, r14
        jae wvf_LBB1_127
        mov rdi, rbx
        mov rsi, r14
        xor edx, edx
        call fx_number
        mov rsi, qword[rbp - 48]
        mov ecx, dword[rsi + 88]
        cmp ecx, 2
        push 1
        pop rdx
        cmovge edx, ecx
        sub eax, edx
        mov dword[rsi + 92], eax
        jmp wvf_LBB1_127
wvf_LBB1_106:
        lea rdx, [wvf_L_str_15]
        mov rdi, r14
        mov rsi, rbx
        call fx_equal
        test eax, eax
        je wvf_LBB1_115
        push 3
        jmp wvf_LBB1_56
wvf_LBB1_108:
        lea rdx, [wvf_L_str_12]
        mov rdi, r14
        mov rsi, rbx
        call fx_equal
        neg eax
        jmp wvf_LBB1_109
wvf_LBB1_87:
        lea rdx, [wvf_L_str_19]
        mov rdi, r15
        mov rsi, r14
        call fx_equal
        test eax, eax
        je wvf_LBB1_117
        push 3
        jmp wvf_LBB1_32
wvf_LBB1_111:
        mov eax, dword[rbp - 68]
        test eax, eax
        js wvf_LBB1_119
        mov r12d, eax
        xor ebx, ebx
        mov r15, qword[rbp - 88]
        mov rdi, r15
        mov r14, qword[rbp - 96]
        mov rsi, r14
        xor edx, edx
        call fx_number
        mov rdx, qword[rbp - 48]
        mov dword[rdx + 24], r12d
        test eax, eax
        push 1
        pop rcx
        cmovns ecx, eax
        mov rdi, qword[rbp - 128]
        cmovs rdi, r15
        mov dword[rdx + 28], ecx
        mov rsi, qword[rbp - 120]
        cmovs rsi, r14
        cmp rdi, rsi
        je wvf_LBB1_114
        call fx_parse_basis
        mov ebx, eax
wvf_LBB1_114:
        mov rax, qword[rbp - 48]
        mov dword[rax + 32], ebx
        jmp wvf_LBB1_127
wvf_LBB1_115:
        lea rdx, [wvf_L_str_16]
        mov rdi, r14
        mov rsi, rbx
        call fx_equal
        test eax, eax
        je wvf_LBB1_121
        push 4
        jmp wvf_LBB1_56
wvf_LBB1_117:
        lea rdx, [wvf_L_str_20]
        mov rdi, r15
        mov rsi, r14
        call fx_equal
        lea ebx, [rax + 2*rax]
        jmp wvf_LBB1_118
wvf_LBB1_119:
        mov rdi, r12
        mov rsi, r15
        call fx_parse_basis
        cmp eax, -1
        je wvf_LBB1_127
        mov rax, 4294967297
        mov rbx, qword[rbp - 48]
        mov qword[rbx + 24], rax
        mov rdi, qword[rbp - 64]
        mov rsi, qword[rbp - 56]
        call fx_parse_basis
        mov dword[rbx + 32], eax
        jmp wvf_LBB1_127
wvf_LBB1_121:
        lea rdx, [wvf_L_str_17]
        mov rdi, r14
        mov rsi, rbx
        call fx_equal
        test eax, eax
        je wvf_LBB1_125
        push 5
wvf_LBB1_56:
        pop rax
wvf_LBB1_126:
        mov rcx, qword[rbp - 48]
        mov dword[rcx + 8], eax
        jmp wvf_LBB1_127
wvf_LBB1_123:
        lea rdx, [wvf_L_str_5]
        mov rdi, r14
        mov rsi, rbx
        call fx_equal
        mov r15d, eax
        neg r15d
wvf_LBB1_124:
        mov rax, qword[rbp - 48]
        mov dword[rax], r15d
wvf_LBB1_127:
        add rsp, 104
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
wvf_LBB1_125:
        lea rdx, [wvf_L_str_18]
        mov rdi, r14
        mov rsi, rbx
        call fx_equal
        lea eax, [rax + 4*rax]
        jmp wvf_LBB1_126
fx_next:
        push rbp
        mov rbp, rsp
        mov rax, qword[rdi]
        mov rcx, qword[rdi + 8]
wvf_LBB2_1:
        cmp rax, rcx
        jae wvf_LBB2_2
        cmp byte[rax], 33
        jae wvf_LBB2_2
        inc rax
        mov qword[rdi], rax
        jmp wvf_LBB2_1
wvf_LBB2_2:
        mov rdx, rax
wvf_LBB2_3:
        cmp rdx, rcx
        jae wvf_LBB2_8
        cmp byte[rdx], 33
        jb wvf_LBB2_8
        inc rdx
        mov qword[rdi], rdx
        jmp wvf_LBB2_3
wvf_LBB2_8:
        pop rbp
        ret
fx_number:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov r14d, edx
        mov rbx, rsi
        xor ecx, ecx
        push -1
        pop rax
        xor r12d, r12d
wvf_LBB3_1:
        lea r15, [rdi + rcx]
        cmp r15, rbx
        jae wvf_LBB3_4
        movzx edx, byte[r15]
        add edx, -48
        cmp edx, 9
        ja wvf_LBB3_4
        imul esi, r12d, 10
        add edx, esi
        inc rcx
        mov r12d, edx
        cmp edx, 32768
        jle wvf_LBB3_1
        jmp wvf_LBB3_13
wvf_LBB3_4:
        test rcx, rcx
        je wvf_LBB3_13
        test r14d, r14d
        je wvf_LBB3_12
        lea rdx, [wvf_L_str_33]
        mov rdi, r15
        mov rsi, rbx
        call fx_equal
        test eax, eax
        je wvf_LBB3_8
        mov ecx, r12d
        shl ecx, 4
        cmp r12d, 2049
        push -1
        pop rax
        cmovl eax, ecx
        jmp wvf_LBB3_13
wvf_LBB3_8:
        lea rdx, [wvf_L_str_34]
        mov rdi, r15
        mov rsi, rbx
        call fx_equal
        test eax, eax
        je wvf_LBB3_10
        mov eax, r12d
        jmp wvf_LBB3_13
wvf_LBB3_10:
        test r12d, r12d
        je wvf_LBB3_11
wvf_LBB3_12:
        xor ecx, ecx
        mov eax, r12d
        neg eax
        sbb ecx, ecx
        or ecx, r12d
        test r14d, r14d
        cmove ecx, r12d
        cmp r15, rbx
        push -1
        pop rax
        cmove eax, ecx
wvf_LBB3_13:
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
wvf_LBB3_11:
        lea rdx, [wvf_L_str_35]
        mov rdi, r15
        mov rsi, rbx
        call fx_equal
        mov ecx, eax
        xor eax, eax
        test ecx, ecx
        je wvf_LBB3_12
        jmp wvf_LBB3_13
fx_equal:
        push rbp
        mov rbp, rsp
wvf_LBB4_1:
        cmp rdi, rsi
        jae wvf_LBB4_5
        movsx eax, byte[rdx]
        test eax, eax
        je wvf_LBB4_5
        movzx ecx, byte[rdi]
        or ecx, 32
        cmp ecx, eax
        jne wvf_LBB4_5
        inc rdi
        inc rdx
        jmp wvf_LBB4_1
wvf_LBB4_5:
        xor eax, eax
        cmp rdi, rsi
        jne wvf_LBB4_7
        xor eax, eax
        cmp byte[rdx], 0
        sete al
wvf_LBB4_7:
        pop rbp
        ret
fx_parse_basis:
        cmp rdi, rsi
        jae wvf_LBB5_3
        cmp byte[rsi - 1], 37
        jne wvf_LBB5_3
        push rbp
        mov rbp, rsp
        dec rsi
        xor edx, edx
        call fx_number
        xor ecx, ecx
        test eax, eax
        setg cl
        neg ecx
        xor eax, ecx
        pop rbp
        ret
wvf_LBB5_3:
        push 1
        pop rdx
        jmp fx_number
grid_part:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov r14d, esi
        mov rbx, rdi
        mov rdi, qword[rdi]
        mov rsi, qword[rbx + 8]
        call grid_trim
        mov qword[rbx], rax
        mov qword[rbx + 8], rdx
        xor ecx, ecx
        mov rsi, rax
wvf_LBB6_1:
        cmp rsi, rdx
        jae wvf_LBB6_6
        movzx edi, byte[rsi]
        test ecx, ecx
        jne wvf_LBB6_8
        test r14d, r14d
        je wvf_LBB6_7
        cmp r14d, edi
        je wvf_LBB6_5
        jmp wvf_LBB6_8
wvf_LBB6_7:
        cmp dil, 33
        jb wvf_LBB6_5
wvf_LBB6_8:
        xor r8d, r8d
        cmp edi, 40
        sete r8b
        xor r9d, r9d
        cmp edi, 41
        sete r9b
        add ecx, r8d
        sub ecx, r9d
        inc rsi
        mov qword[rbx], rsi
        jmp wvf_LBB6_1
wvf_LBB6_5:
        lea rcx, [rsi + 1]
        mov qword[rbx], rcx
wvf_LBB6_6:
        mov rdi, rax
        pop rbx
        pop r14
        pop rbp
        jmp grid_trim
grid_trim:
        push rbp
        mov rbp, rsp
        mov rax, rdi
wvf_LBB7_1:
        cmp rax, rsi
        jae wvf_LBB7_4
        cmp byte[rax], 33
        jae wvf_LBB7_4
        inc rax
        jmp wvf_LBB7_1
wvf_LBB7_5:
        lea rsi, [rdx - 1]
        cmp byte[rdx - 1], 33
        jae wvf_LBB7_6
wvf_LBB7_4:
        mov rdx, rsi
        cmp rsi, rax
        ja wvf_LBB7_5
wvf_LBB7_6:
        pop rbp
        ret
wv_flex_rows:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 520
        mov r12d, edx
        mov rbx, rdi
        mov qword[rbp - 88], rsi
        movsxd rax, esi
        lea rsi, [rdi + 56]
        push 1
        pop r14
        push 1
        pop r8
        xor edx, edx
wvf_LBB8_1:
        cmp r8, rax
        jge wvf_LBB8_3
        mov edi, dword[rsi]
        cmp edi, dword[rsi + 104]
        lea rsi, [rsi + 104]
        cmovg r14d, edx
        inc r8
        jmp wvf_LBB8_1
wvf_LBB8_3:
        test r14d, r14d
        mov qword[rbp - 72], rcx
        jne wvf_LBB8_5
        mov rdi, rbx
        mov rsi, qword[rbp - 88]
        xor edx, edx
        call fx_sort
        mov rcx, qword[rbp - 72]
wvf_LBB8_5:
        mov dword[rbp - 44], r14d
        cmp r12d, 2
        push 1
        pop r13
        cmovl r12d, r13d
        cmp dword[rcx], 2
        mov eax, r12d
        mov qword[rbp - 104], rax
        mov qword[rbp - 56], rbx
        mov qword[rbp - 80], r12
        jne wvf_LBB8_44
        mov edi, dword[rcx + 16]
        mov rax, qword[rcx + 40]
        mov rdx, qword[rcx + 48]
        lea rsi, [rbp - 176]
        mov qword[rsi], rax
        mov qword[rsi + 8], rdx
        mov qword[rbp - 144], rdi
        lea esi, [rdi + r12]
        mov dword[rbp - 132], esi
        lea r15, [rbp - 120]
        xor r14d, r14d
wvf_LBB8_7:
        cmp r14d, 15
        jg wvf_LBB8_66
        cmp rax, rdx
        jae wvf_LBB8_66
        lea rdi, [rbp - 176]
        xor esi, esi
        call grid_part
        mov qword[rbp - 120], rax
        mov qword[rbp - 112], rdx
        cmp rax, rdx
        je wvf_LBB8_65
        mov rdi, r15
        lea rsi, [wvf_L_str_36]
        call grid_function
        test eax, eax
        je wvf_LBB8_15
        mov rdi, r15
        push 44
        pop rsi
        call grid_part
        mov r12, rax
        mov r15, rdx
        mov rdi, rax
        mov rsi, rdx
        lea rdx, [wvf_L_str_37]
        call fx_equal
        push -1
        pop r13
        test eax, eax
        sete bl
        jne wvf_LBB8_14
        mov rdi, r12
        mov rsi, r15
        lea rdx, [wvf_L_str_38]
        call fx_equal
        test eax, eax
        jne wvf_LBB8_14
        mov rdi, r12
        mov rsi, r15
        xor edx, edx
        call fx_number
        mov r13d, eax
wvf_LBB8_14:
        mov rdi, qword[rbp - 120]
        mov rsi, qword[rbp - 112]
        call grid_trim
        mov qword[rbp - 120], rax
        mov qword[rbp - 112], rdx
        mov r12, qword[rbp - 80]
        lea r15, [rbp - 120]
        jmp wvf_LBB8_16
wvf_LBB8_15:
        mov bl, 1
        push 1
        pop r13
wvf_LBB8_16:
        mov rdi, r15
        lea rsi, [wvf_L_str_39]
        call grid_function
        test eax, eax
        je wvf_LBB8_21
        mov rdi, r15
        push 44
        pop rsi
        call grid_part
        mov rdi, rax
        mov rsi, rdx
        push 1
        pop rdx
        call fx_number
        mov r12d, eax
        test eax, eax
        mov r15d, 0
        cmovg r15d, eax
        setle al
        mov dword[rbp - 96], eax
        mov rdi, qword[rbp - 120]
        mov rsi, qword[rbp - 112]
        call grid_trim
        mov rdi, rax
        mov rsi, rdx
        test r13d, r13d
        jns wvf_LBB8_20
        test r12d, r12d
        jle wvf_LBB8_125
        mov rax, qword[rbp - 144]
        lea ecx, [r15 + rax]
        mov eax, dword[rbp - 132]
        cdq
        idiv ecx
        cmp eax, 2
        push 1
        pop rcx
        cmovl eax, ecx
        mov rcx, qword[rbp - 88]
        cmp eax, ecx
        mov r13d, ecx
        cmovl r13d, eax
        test bl, bl
        cmovne r13d, eax
        mov rax, qword[rbp - 80]
        cmp eax, r15d
        cmovl r15d, eax
        mov dword[rbp - 96], 0
wvf_LBB8_20:
        mov rbx, rdi
        jmp wvf_LBB8_23
wvf_LBB8_21:
        test r13d, r13d
        js wvf_LBB8_64
        mov rbx, qword[rbp - 120]
        mov rsi, qword[rbp - 112]
        mov dword[rbp - 96], 0
        xor r15d, r15d
wvf_LBB8_23:
        mov qword[rbp - 64], rsi
        mov rdi, rbx
        call fx_parse_basis
        mov r8, qword[rbp - 64]
        mov r12d, eax
        mov qword[rbp - 160], rbx
        mov rax, r8
        mov qword[rbp - 128], rbx
        sub rax, rbx
        xor ebx, ebx
        cmp rax, 3
        jl wvf_LBB8_31
        mov al, byte[r8 - 2]
        and al, -33
        cmp al, 70
        jne wvf_LBB8_31
        mov al, byte[r8 - 1]
        and al, -33
        cmp al, 82
        mov rcx, qword[rbp - 72]
        jne wvf_LBB8_32
        lea rax, [r8 - 2]
        mov qword[rbp - 152], rax
        lea rdi, [rbp - 160]
        push 46
        pop rsi
        call grid_part
        mov r8, qword[rbp - 64]
        mov rcx, qword[rbp - 72]
        mov rdi, rax
        xor esi, esi
        mov eax, 0
        cmp rdi, rdx
        je wvf_LBB8_28
        xor ebx, ebx
        mov rsi, rdx
        xor edx, edx
        call fx_number
        xor esi, esi
        mov r8, qword[rbp - 64]
        mov rcx, qword[rbp - 72]
        test eax, eax
        js wvf_LBB8_32
wvf_LBB8_28:
        mov rdx, qword[rbp - 160]
        cmp rdx, qword[rbp - 152]
        jae wvf_LBB8_30
        movzx esi, byte[rdx]
        add esi, -48
        cmp esi, 10
        mov edx, 0
        cmovae esi, edx
wvf_LBB8_30:
        imul ebx, eax, 10
        add ebx, esi
        jmp wvf_LBB8_32
wvf_LBB8_31:
        mov rcx, qword[rbp - 72]
wvf_LBB8_32:
        cmp r12d, -2
        jg wvf_LBB8_34
        not r12d
        imul r12, qword[rbp - 104]
        mov rax, r12
        xor edx, edx
        push 100
        pop rsi
        div rsi
        mov r12, rax
wvf_LBB8_34:
        cmp r12d, -1
        jne wvf_LBB8_39
        test ebx, ebx
        jne wvf_LBB8_39
        mov rdi, qword[rbp - 128]
        mov rsi, r8
        lea rdx, [wvf_L_str_21]
        call fx_equal
        mov rsi, qword[rbp - 64]
        mov rcx, qword[rbp - 72]
        test eax, eax
        jne wvf_LBB8_39
        mov rdi, qword[rbp - 128]
        lea rdx, [wvf_L_str_40]
        call fx_equal
        mov rsi, qword[rbp - 64]
        mov rcx, qword[rbp - 72]
        test eax, eax
        jne wvf_LBB8_39
        mov rdi, qword[rbp - 128]
        lea rdx, [wvf_L_str_41]
        call fx_equal
        mov rcx, qword[rbp - 72]
        test eax, eax
        je wvf_LBB8_199
wvf_LBB8_39:
        test r12d, r12d
        mov eax, 0
        cmovg eax, r12d
        movzx edi, byte[rbp - 96]
        not r12d
        xor edx, edx
        or r12d, ebx
        sete dl
        movsxd r14, r14d
        imul rsi, r14, 24
        lea r8, [rbp - 540]
        add rsi, r8
        mov r12, qword[rbp - 80]
wvf_LBB8_40:
        test r13d, r13d
        jle wvf_LBB8_43
        cmp r14, 15
        jg wvf_LBB8_43
        mov dword[rsi - 20], eax
        mov dword[rsi - 16], ebx
        mov dword[rsi - 4], edx
        mov dword[rsi - 12], r15d
        and dword[rsi - 8], 0
        dec r13d
        inc r14
        mov dword[rsi], edi
        add rsi, 24
        jmp wvf_LBB8_40
wvf_LBB8_43:
        mov rax, qword[rbp - 176]
        mov rdx, qword[rbp - 168]
        mov rbx, qword[rbp - 56]
        lea r15, [rbp - 120]
        jmp wvf_LBB8_7
wvf_LBB8_44:
        mov rax, rbx
        xor ebx, ebx
        mov rdx, qword[rbp - 88]
        test edx, edx
        mov r14d, 0
        cmovg r14d, edx
        lea r15, [rax + 4]
        xor r11d, r11d
        xor esi, esi
        xor edi, edi
        mov qword[rbp - 64], r14
wvf_LBB8_45:
        mov r8d, r11d
        cmp r14, rbx
        je wvf_LBB8_62
        and dword[r15 + 40], 0
        and qword[r15 + 44], 0
        mov eax, dword[r15]
        cmp eax, -2
        jg wvf_LBB8_48
        not eax
        imul rax, qword[rbp - 104]
        xor edx, edx
        push 100
        pop r9
        div r9
        mov dword[r15], eax
wvf_LBB8_48:
        cmp dword[r15 + 56], 0
        mov edx, r13d
        push 16
        pop r9
        cmove edx, r9d
        mov r10d, dword[r15 + 8]
        mov r9d, dword[r15 + 4]
        add r9d, r10d
        cmp edx, r9d
        cmovg r9d, edx
        cmp r12d, r9d
        cmovl r9d, r12d
        mov dword[r15 + 4], r9d
        lea edx, [r10 + rax]
        cmp r9d, edx
        cmovg edx, r9d
        cmp r12d, edx
        cmovl edx, r12d
        mov dword[r15 + 32], edx
        test eax, eax
        jne wvf_LBB8_51
        cmp dword[r15 + 24], 0
        je wvf_LBB8_51
        cmp r10d, 17
        push 16
        pop rax
        cmovl r10d, eax
        cmp r12d, r10d
        cmovl r10d, r12d
        mov dword[r15 + 32], r10d
        mov edx, r10d
wvf_LBB8_51:
        cmp edx, r9d
        mov r12d, r9d
        cmovg r12d, edx
        cmp dword[r15 + 28], 0
        cmovne r12d, r9d
        mov eax, dword[r15 + 16]
        add eax, dword[r15 + 12]
        add r12d, eax
        cmp rbx, r8
        jbe wvf_LBB8_57
        mov r14d, r13d
        mov r9d, dword[rcx + 16]
        lea r10d, [r12 + rdi]
        add r10d, r9d
        mov r13, qword[rbp - 80]
        cmp r10d, r13d
        jg wvf_LBB8_55
        cmp dword[rcx + 4], 0
        je wvf_LBB8_56
        add edx, esi
        add eax, r9d
        add eax, edx
        mov r13, qword[rbp - 80]
        cmp eax, r13d
        jle wvf_LBB8_56
wvf_LBB8_55:
        imul rdi, r8, 104
        add rdi, qword[rbp - 56]
        mov esi, ebx
        sub esi, r11d
        mov edx, r13d
        call fx_line
        mov rcx, qword[rbp - 72]
        xor esi, esi
        mov r8, rbx
        mov r11d, ebx
        xor edi, edi
wvf_LBB8_56:
        mov r13d, r14d
        mov r14, qword[rbp - 64]
wvf_LBB8_57:
        cmp rbx, r8
        jbe wvf_LBB8_59
        add esi, dword[rcx + 16]
wvf_LBB8_59:
        add esi, dword[r15 + 32]
        add esi, dword[r15 + 12]
        add esi, dword[r15 + 16]
        xor eax, eax
        cmp rbx, r8
        jbe wvf_LBB8_61
        mov eax, dword[rcx + 16]
wvf_LBB8_61:
        add edi, r12d
        add edi, eax
        inc rbx
        add r15, 104
        mov r12, qword[rbp - 80]
        jmp wvf_LBB8_45
wvf_LBB8_62:
        mov rax, qword[rbp - 88]
        mov esi, eax
        sub esi, r11d
        jle wvf_LBB8_134
        imul rdi, r8, 104
        add rdi, qword[rbp - 56]
        mov edx, r12d
        call fx_line
        jmp wvf_LBB8_134
wvf_LBB8_64:
        xor r14d, r14d
        mov rbx, qword[rbp - 56]
wvf_LBB8_65:
        mov rcx, qword[rbp - 72]
wvf_LBB8_66:
        mov rdi, qword[rcx + 56]
        test rdi, rdi
        je wvf_LBB8_103
        mov r12, qword[rcx + 64]
        xor eax, eax
        mov rcx, qword[rbp - 88]
        test ecx, ecx
        mov r15d, 0
        cmovg r15d, ecx
        imul r13, r15, 104
wvf_LBB8_68:
        cmp r13, rax
        je wvf_LBB8_70
        or dword[rbx + rax + 88], -1
        add rax, 104
        jmp wvf_LBB8_68
wvf_LBB8_70:
        mov qword[rbp - 104], 0
        mov qword[rbp - 96], 0
wvf_LBB8_71:
        cmp rdi, r12
        jae wvf_LBB8_126
        cmp dword[rbp - 96], 96
        jae wvf_LBB8_126
        mov rsi, r12
        call grid_trim
        cmp rax, rdx
        je wvf_LBB8_126
        mov r12, rdx
        movzx ecx, byte[rax]
        cmp ecx, 39
        je wvf_LBB8_76
        cmp ecx, 34
        jne wvf_LBB8_133
wvf_LBB8_76:
        inc rax
        mov qword[rbp - 160], rax
        mov rdx, rax
wvf_LBB8_77:
        cmp rdx, r12
        jae wvf_LBB8_80
        cmp byte[rdx], cl
        je wvf_LBB8_80
        inc rdx
        jmp wvf_LBB8_77
wvf_LBB8_80:
        cmp rdx, r12
        je wvf_LBB8_133
        lea rcx, [rdx + 1]
        mov qword[rbp - 128], rcx
        mov qword[rbp - 152], rdx
        mov rcx, qword[rbp - 96]
        inc ecx
        mov dword[rbp - 64], ecx
        xor ebx, ebx
wvf_LBB8_82:
        cmp rax, rdx
        jae wvf_LBB8_101
        lea rdi, [rbp - 160]
        call fx_next
        cmp rax, rdx
        je wvf_LBB8_101
        cmp ebx, 16
        je wvf_LBB8_133
        cmp byte[rax], 46
        jne wvf_LBB8_88
        inc ebx
        mov ecx, ebx
wvf_LBB8_87:
        mov rax, qword[rbp - 160]
        mov rdx, qword[rbp - 152]
        mov ebx, ecx
        jmp wvf_LBB8_82
wvf_LBB8_88:
        sub rdx, rax
        lea ecx, [rbx + 1]
        xor esi, esi
wvf_LBB8_89:
        cmp rsi, r15
        je wvf_LBB8_87
        imul rdi, rsi, 104
        mov r8, qword[rbp - 56]
        mov r8, qword[r8 + rdi + 64]
        test r8, r8
        je wvf_LBB8_100
        add rdi, qword[rbp - 56]
        mov r9, qword[rdi + 72]
        mov r10, r9
        sub r10, r8
        cmp r10, rdx
        jne wvf_LBB8_100
        mov r10, rax
wvf_LBB8_93:
        cmp r8, r9
        jae wvf_LBB8_95
        mov r11b, byte[r8]
        inc r8
        cmp r11b, byte[r10]
        lea r10, [r10 + 1]
        je wvf_LBB8_93
        jmp wvf_LBB8_100
wvf_LBB8_95:
        mov r8d, dword[rdi + 88]
        test r8d, r8d
        js wvf_LBB8_97
        mov r9d, dword[rdi + 80]
        jmp wvf_LBB8_98
wvf_LBB8_97:
        mov r8, qword[rbp - 96]
        mov dword[rdi + 88], r8d
        mov dword[rdi + 80], ebx
        mov r9d, ebx
wvf_LBB8_98:
        cmp ebx, r9d
        jl wvf_LBB8_133
        mov r10d, ecx
        sub r10d, r9d
        mov dword[rdi + 84], r10d
        mov r9d, dword[rbp - 64]
        sub r9d, r8d
        mov dword[rdi + 92], r9d
wvf_LBB8_100:
        inc rsi
        jmp wvf_LBB8_89
wvf_LBB8_101:
        cmp dword[rbp - 96], 0
        sete al
        cmp ebx, dword[rbp - 104]
        sete cl
        or cl, al
        cmp cl, 1
        jne wvf_LBB8_133
        mov qword[rbp - 104], rbx
        mov eax, dword[rbp - 64]
        mov qword[rbp - 96], rax
        mov rbx, qword[rbp - 56]
        mov rdi, qword[rbp - 128]
        jmp wvf_LBB8_71
wvf_LBB8_103:
        test r14d, r14d
        je wvf_LBB8_133
        xor eax, eax
        mov rcx, qword[rbp - 88]
        test ecx, ecx
        mov r15d, 0
        cmovg r15d, ecx
        imul rcx, r15, 104
        xor esi, esi
wvf_LBB8_105:
        cmp rcx, rax
        je wvf_LBB8_109
        mov edx, dword[rbx + rax + 96]
        test edx, edx
        je wvf_LBB8_108
        add edx, dword[rbx + rax + 16]
        add edx, dword[rbx + rax + 20]
        add edx, dword[rbx + rax + 12]
        cmp esi, edx
        cmovle esi, edx
wvf_LBB8_108:
        add rax, 104
        jmp wvf_LBB8_105
wvf_LBB8_109:
        xor eax, eax
        test r14d, r14d
        mov edx, 0
        cmovg edx, r14d
        imul rdx, rdx, 24
wvf_LBB8_110:
        cmp rdx, rax
        je wvf_LBB8_112
        mov edi, dword[rbp + rax - 556]
        test edi, edi
        cmove esi, edi
        add rax, 24
        jmp wvf_LBB8_110
wvf_LBB8_112:
        test esi, esi
        je wvf_LBB8_114
        add esi, dword[rbp - 144]
        mov eax, dword[rbp - 132]
        cdq
        idiv esi
        cmp eax, 2
        push 1
        pop rdx
        cmovge edx, eax
        cmp r14d, edx
        cmovl edx, r14d
        mov r14d, edx
wvf_LBB8_114:
        xor eax, eax
        push 1
        pop rdx
        xor esi, esi
        xor r8d, r8d
wvf_LBB8_115:
        cmp rcx, rax
        je wvf_LBB8_145
        mov r10d, dword[rbx + rax + 80]
        mov edi, dword[rbx + rax + 84]
        cmp r14d, edi
        cmovl edi, r14d
        cmp edi, 2
        cmovl edi, edx
        test r10d, r10d
        jle wvf_LBB8_118
        cmp r14d, r10d
        cmovl r10d, r14d
        lea r9d, [r10 - 1]
        cmp r10d, r8d
        setle r10b
        jmp wvf_LBB8_120
wvf_LBB8_118:
        lea r10d, [rdi + r8]
        xor r9d, r9d
        cmp r10d, r14d
        setg r10b
        jg wvf_LBB8_120
        mov r9d, r8d
wvf_LBB8_120:
        mov dword[rbx + rax + 80], r9d
        mov r8d, r14d
        sub r8d, r9d
        cmp edi, r8d
        jl wvf_LBB8_122
        mov edi, r8d
wvf_LBB8_122:
        movzx r8d, r10b
        add esi, r8d
        mov dword[rbx + rax + 84], edi
        mov dword[rbx + rax + 88], esi
        mov dword[rbx + rax + 92], 1
        add r9d, edi
        xor r8d, r8d
        xor edi, edi
        cmp r9d, r14d
        setge r10b
        jge wvf_LBB8_124
        mov r8d, r9d
wvf_LBB8_124:
        mov dil, r10b
        add esi, edi
        add rax, 104
        jmp wvf_LBB8_115
wvf_LBB8_125:
        xor r14d, r14d
        mov rbx, qword[rbp - 56]
        mov rcx, qword[rbp - 72]
        jmp wvf_LBB8_200
wvf_LBB8_126:
        add r13, 104
        xor eax, eax
        mov r12, qword[rbp - 80]
wvf_LBB8_127:
        lea rcx, [rax + 104]
        cmp r13, rcx
        je wvf_LBB8_129
        cmp dword[rbx + rax + 88], 0
        mov rax, rcx
        jns wvf_LBB8_127
        jmp wvf_LBB8_133
wvf_LBB8_129:
        mov rax, qword[rbp - 104]
        test eax, eax
        je wvf_LBB8_133
        movsxd r14, r14d
        cdqe
        imul rcx, r14, 24
        lea rdx, [rbp - 560]
        add rcx, rdx
        add rcx, 20
wvf_LBB8_131:
        cmp r14, rax
        jge wvf_LBB8_145
        and qword[rcx - 12], 0
        and qword[rcx - 20], 0
        inc r14
        mov qword[rcx - 4], 1
        add rcx, 24
        jmp wvf_LBB8_131
wvf_LBB8_133:
        xor r13d, r13d
wvf_LBB8_134:
        mov r14d, dword[rbp - 44]
wvf_LBB8_135:
        test r14d, r14d
        setne al
        test r13d, r13d
        sete cl
        or cl, al
        jne wvf_LBB8_144
        xor eax, eax
        mov rcx, qword[rbp - 88]
        test ecx, ecx
        mov ebx, 0
        cmovg ebx, ecx
        mov rdi, qword[rbp - 72]
        cmp dword[rdi], 2
        je wvf_LBB8_141
        imul rcx, rbx, 104
        xor edx, edx
        mov rsi, qword[rbp - 56]
wvf_LBB8_138:
        cmp rcx, rdx
        je wvf_LBB8_140
        mov dword[rsi + rdx + 88], eax
        mov dword[rsi + rdx + 92], 1
        add eax, dword[rsi + rdx + 44]
        add rdx, 104
        jmp wvf_LBB8_138
wvf_LBB8_140:
        mov dword[rdi], 2
wvf_LBB8_141:
        push 1
        pop rdx
        mov r14, qword[rbp - 56]
        mov rdi, r14
        mov r15, qword[rbp - 88]
        mov esi, r15d
        call fx_sort
        dec r15d
        imul rax, rbx, 104
        imul rcx, r15, 104
        xor edx, edx
wvf_LBB8_142:
        cmp rax, rdx
        je wvf_LBB8_144
        xor esi, esi
        cmp rcx, rdx
        sete sil
        mov dword[r14 + rdx + 44], esi
        add rdx, 104
        jmp wvf_LBB8_142
wvf_LBB8_144:
        mov eax, r13d
        add rsp, 520
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
wvf_LBB8_145:
        imul rax, r15, 104
        xor ecx, ecx
wvf_LBB8_146:
        cmp rax, rcx
        je wvf_LBB8_155
        cmp dword[rbx + rcx + 84], 1
        jne wvf_LBB8_154
        movsxd rdx, dword[rbx + rcx + 80]
        imul rdx, rdx, 24
        add rdx, rbp
        add rdx, -560
        mov esi, dword[rbx + rcx + 16]
        add esi, dword[rbx + rcx + 12]
        add esi, dword[rbx + rcx + 20]
        cmp dword[rdx + 20], 0
        jne wvf_LBB8_151
        cmp dword[rbx + rcx + 100], 0
        jne wvf_LBB8_151
        mov edi, dword[rdx + 8]
        mov r8d, dword[rbx + rcx + 8]
        add r8d, esi
        cmp edi, r8d
        cmovg r8d, edi
        mov dword[rdx + 8], r8d
wvf_LBB8_151:
        mov r8d, dword[rdx + 8]
        mov edi, dword[rdx + 12]
        add esi, dword[rbx + rcx + 4]
        cmp esi, r8d
        cmovle esi, r8d
        cmp edi, esi
        jg wvf_LBB8_153
        mov edi, esi
wvf_LBB8_153:
        mov dword[rdx + 12], edi
wvf_LBB8_154:
        add rcx, 104
        jmp wvf_LBB8_146
wvf_LBB8_155:
        lea eax, [r14 - 1]
        imul eax, dword[rbp - 144]
        sub r12d, eax
        xor eax, eax
        test r14d, r14d
        mov ecx, 0
        cmovg ecx, r14d
        imul rcx, rcx, 24
        xor esi, esi
        xor edi, edi
        xor r8d, r8d
        xor r9d, r9d
wvf_LBB8_156:
        cmp rcx, rax
        je wvf_LBB8_162
        cmp dword[rbp + rax - 544], 0
        je wvf_LBB8_159
        inc edi
        mov edx, dword[rbp + rax - 548]
        mov dword[rbp + rax - 560], edx
        add r8d, edx
        sub r8d, dword[rbp + rax - 552]
wvf_LBB8_159:
        mov edx, dword[rbp + rax - 556]
        test edx, edx
        je wvf_LBB8_161
        add r9d, dword[rbp + rax - 552]
wvf_LBB8_161:
        sub r12d, dword[rbp + rax - 560]
        add esi, edx
        add rax, 24
        jmp wvf_LBB8_156
wvf_LBB8_162:
        mov qword[rbp - 64], rdi
        mov qword[rbp - 80], rcx
        sub r9d, r12d
        cmp r8d, r9d
        cmovl r9d, r8d
        movsxd r10, r14d
        lea r11, [rbp - 560]
        xor ebx, ebx
wvf_LBB8_163:
        cmp rbx, r10
        jge wvf_LBB8_169
        test r9d, r9d
        jle wvf_LBB8_169
        test r8d, r8d
        je wvf_LBB8_169
        cmp dword[r11 + 16], 0
        je wvf_LBB8_168
        mov rdi, r12
        movsxd r12, dword[r11]
        movsxd rax, dword[r11 + 8]
        mov r13, r12
        sub r13, rax
        mov eax, r9d
        imul rax, r13
        movsxd rcx, r8d
        cqo
        idiv rcx
        sub r12d, eax
        mov dword[r11], r12d
        mov r12, rdi
        add r12d, eax
        sub r9d, eax
        sub r8d, r13d
wvf_LBB8_168:
        inc rbx
        add r11, 24
        jmp wvf_LBB8_163
wvf_LBB8_169:
        test esi, esi
        je wvf_LBB8_193
        mov rbx, qword[rbp - 56]
wvf_LBB8_171:
        lea rax, [rbp - 552]
wvf_LBB8_172:
        movsxd rdi, r12d
        movsxd r8, esi
        xor r9d, r9d
        mov rdx, rax
wvf_LBB8_173:
        cmp r9d, r14d
        jge wvf_LBB8_179
        test esi, esi
        je wvf_LBB8_179
        movsxd r10, dword[rdx - 4]
        test r10, r10
        je wvf_LBB8_177
        mov rcx, r10
        imul rcx, rdi
        movsxd r11, dword[rdx]
        mov rbx, r11
        imul rbx, r8
        cmp rcx, rbx
        mov rbx, qword[rbp - 56]
        jl wvf_LBB8_178
wvf_LBB8_177:
        inc r9d
        add rdx, 24
        jmp wvf_LBB8_173
wvf_LBB8_178:
        mov dword[rdx - 8], r11d
        sub r12d, r11d
        sub esi, r10d
        and dword[rdx - 4], 0
        jmp wvf_LBB8_172
wvf_LBB8_179:
        xor edi, edi
        mov r14d, dword[rbp - 44]
        mov rcx, qword[rbp - 80]
wvf_LBB8_180:
        cmp rcx, rdi
        je wvf_LBB8_184
        movsxd r8, dword[rbp + rdi - 556]
        test r8, r8
        je wvf_LBB8_183
        movsxd r12, r12d
        mov rax, r8
        imul rax, r12
        movsxd rsi, esi
        cqo
        idiv rsi
        mov dword[rbp + rdi - 560], eax
        sub r12d, eax
        sub esi, r8d
wvf_LBB8_183:
        add rdi, 24
        jmp wvf_LBB8_180
wvf_LBB8_184:
        mov r12, qword[rbp - 144]
        mov eax, r12d
        neg eax
        mov rcx, qword[rbp - 88]
        dec ecx
        xor edx, edx
        push 1
        pop r13
        xor esi, esi
wvf_LBB8_185:
        cmp rsi, r15
        je wvf_LBB8_135
        imul r8, rsi, 104
        lea rdi, [rbx + r8]
        movsxd r9, dword[rbx + r8 + 80]
        xor r10d, r10d
        test r9d, r9d
        mov r8d, 0
        cmovg r8d, r9d
        imul r11, r8, 24
        xor r8d, r8d
wvf_LBB8_187:
        cmp r11, r10
        je wvf_LBB8_189
        add r8d, r12d
        add r8d, dword[rbp + r10 - 560]
        add r10, 24
        jmp wvf_LBB8_187
wvf_LBB8_189:
        mov r11d, dword[rdi + 84]
        test r11d, r11d
        cmovle r11d, edx
        imul r9, r9, 24
        lea r10, [r9 + rbp]
        add r10, -560
        imul r11, r11, 24
        xor ebx, ebx
        mov r9d, eax
wvf_LBB8_190:
        cmp r11, rbx
        je wvf_LBB8_192
        add r9d, r12d
        add r9d, dword[r10 + rbx]
        add rbx, 24
        jmp wvf_LBB8_190
wvf_LBB8_192:
        mov r10d, dword[rdi + 16]
        add r8d, r10d
        mov dword[rdi + 40], r8d
        add r10d, dword[rdi + 20]
        sub r9d, r10d
        cmp r9d, 2
        cmovl r9d, r13d
        mov dword[rdi + 36], r9d
        xor r8d, r8d
        cmp rsi, rcx
        sete r8b
        mov dword[rdi + 44], r8d
        and qword[rdi + 48], 0
        inc rsi
        mov rbx, qword[rbp - 56]
        jmp wvf_LBB8_185
wvf_LBB8_193:
        lea r8, [rbp - 560]
        xor r9d, r9d
        mov rbx, qword[rbp - 56]
        mov rcx, qword[rbp - 64]
wvf_LBB8_194:
        cmp r9, r10
        jge wvf_LBB8_171
        test r12d, r12d
        jle wvf_LBB8_171
        cmp dword[r8 + 16], 0
        je wvf_LBB8_198
        mov eax, r12d
        cdq
        idiv ecx
        add dword[r8], eax
        dec ecx
        sub r12d, eax
wvf_LBB8_198:
        inc r9
        add r8, 24
        jmp wvf_LBB8_194
wvf_LBB8_199:
        xor r14d, r14d
        mov rbx, qword[rbp - 56]
wvf_LBB8_200:
        mov r12, qword[rbp - 80]
        jmp wvf_LBB8_66
fx_sort:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        lea rax, [rdi + 104]
        push 1
        pop rcx
        push -104
        pop r8
wvf_LBB9_1:
        mov r9, rax
        mov r10, rcx
        cmp esi, ecx
        jle wvf_LBB9_11
wvf_LBB9_2:
        test r10, r10
        jle wvf_LBB9_5
        imul r11, r10, 104
        add r11, rdi
        test edx, edx
        je wvf_LBB9_6
        mov ebx, dword[r11 - 104]
        cmp ebx, dword[r11]
        jle wvf_LBB9_5
        jmp wvf_LBB9_7
wvf_LBB9_6:
        mov ebx, dword[r11 - 48]
        cmp ebx, dword[r11 + 56]
        jle wvf_LBB9_5
wvf_LBB9_7:
        mov r11, r8
wvf_LBB9_8:
        test r11, r11
        je wvf_LBB9_10
        mov bl, byte[r9 + r11]
        mov r14b, byte[r9 + r11 + 104]
        mov byte[r9 + r11], r14b
        mov byte[r9 + r11 + 104], bl
        inc r11
        jmp wvf_LBB9_8
wvf_LBB9_10:
        dec r10
        add r9, -104
        jmp wvf_LBB9_2
wvf_LBB9_5:
        inc rcx
        add rax, 104
        jmp wvf_LBB9_1
wvf_LBB9_11:
        pop rbx
        pop r14
        pop rbp
        ret
wv_position_css:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 72
        mov r12d, ecx
        mov rax, rsi
        mov rbx, rdi
        mov qword[rbp - 112], rsi
        mov esi, edx
        add rsi, rax
        mov qword[rbp - 104], rsi
        mov rdi, rax
        call grid_trim
        mov qword[rbp - 56], rax
        mov qword[rbp - 48], rdx
        cmp r12d, 7
        je wvf_LBB10_18
        mov r15, rax
        mov r14, rdx
        cmp r12d, 1
        je wvf_LBB10_15
        cmp r12d, 2
        je wvf_LBB10_17
        cmp r12d, 3
        je wvf_LBB10_16
        cmp r12d, 4
        je wvf_LBB10_11
        cmp r12d, 5
        je wvf_LBB10_13
        cmp r12d, 6
        je wvf_LBB10_12
        test r12d, r12d
        jne wvf_LBB10_33
        lea rdx, [wvf_L_str_27]
        mov rdi, r15
        mov rsi, r14
        call fx_equal
        test eax, eax
        je wvf_LBB10_27
        push 1
        jmp wvf_LBB10_10
wvf_LBB10_11:
        mov rdi, r15
        mov rsi, r14
        call pos_length
        mov dword[rbx + 16], eax
        jmp wvf_LBB10_33
wvf_LBB10_12:
        mov rdi, r15
        mov rsi, r14
        call pos_length
        mov dword[rbx + 28], eax
        jmp wvf_LBB10_33
wvf_LBB10_13:
        lea rsi, [wvf_L_str_30]
        lea rdi, [rbp - 56]
        call grid_function
        test eax, eax
        je wvf_LBB10_25
        lea r14, [rbp - 56]
        push 44
        pop rsi
        mov rdi, r14
        call grid_part
        mov rdi, rax
        mov rsi, rdx
        call pos_length
        mov dword[rbx + 20], eax
        mov rdi, qword[r14]
        mov rsi, qword[r14 + 8]
        call pos_length
        mov dword[rbx + 24], eax
        jmp wvf_LBB10_33
wvf_LBB10_15:
        mov rdi, r15
        mov rsi, r14
        call pos_length
        mov dword[rbx + 4], eax
        jmp wvf_LBB10_33
wvf_LBB10_16:
        mov rdi, r15
        mov rsi, r14
        call pos_length
        mov dword[rbx + 12], eax
        jmp wvf_LBB10_33
wvf_LBB10_17:
        mov rdi, r15
        mov rsi, r14
        call pos_length
        mov dword[rbx + 8], eax
        jmp wvf_LBB10_33
wvf_LBB10_18:
        lea r14, [rbp - 112]
        mov rdi, r14
        call fx_next
        mov r13, rax
        mov qword[rbp - 64], rdx
        mov rdi, r14
        call fx_next
        mov r15, rax
        mov r12, rdx
        mov rdi, r14
        call fx_next
        mov qword[rbp - 80], rax
        mov qword[rbp - 72], rdx
        mov rdi, r14
        call fx_next
        mov qword[rbp - 96], rax
        mov qword[rbp - 88], rdx
        mov rdi, r13
        mov rsi, qword[rbp - 64]
        call pos_length
        mov r14d, eax
        mov dword[rbx + 4], eax
        mov r13d, eax
        cmp r15, r12
        je wvf_LBB10_20
        mov rdi, r15
        mov rsi, r12
        call pos_length
        mov r13d, eax
wvf_LBB10_20:
        mov dword[rbx + 8], r13d
        mov rdi, qword[rbp - 80]
        mov rsi, qword[rbp - 72]
        cmp rdi, rsi
        je wvf_LBB10_22
        call pos_length
        mov r14d, eax
wvf_LBB10_22:
        mov dword[rbx + 12], r14d
        mov rdi, qword[rbp - 96]
        mov rsi, qword[rbp - 88]
        cmp rdi, rsi
        je wvf_LBB10_24
        call pos_length
        mov r13d, eax
wvf_LBB10_24:
        mov dword[rbx + 16], r13d
        jmp wvf_LBB10_33
wvf_LBB10_25:
        lea rsi, [wvf_L_str_31]
        lea rdi, [rbp - 56]
        call grid_function
        test eax, eax
        je wvf_LBB10_29
        mov rdi, qword[rbp - 56]
        mov rsi, qword[rbp - 48]
        call pos_length
        mov dword[rbx + 20], eax
        and dword[rbx + 24], 0
        jmp wvf_LBB10_33
wvf_LBB10_27:
        lea rdx, [wvf_L_str_28]
        mov rdi, r15
        mov rsi, r14
        call fx_equal
        test eax, eax
        je wvf_LBB10_31
        push 2
wvf_LBB10_10:
        pop rax
wvf_LBB10_32:
        mov dword[rbx], eax
wvf_LBB10_33:
        add rsp, 72
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
wvf_LBB10_29:
        lea rsi, [wvf_L_str_32]
        lea r14, [rbp - 56]
        mov rdi, r14
        call grid_function
        mov rdi, qword[r14]
        mov rsi, qword[r14 + 8]
        test eax, eax
        je wvf_LBB10_34
        call pos_length
        mov dword[rbx + 24], eax
        and dword[rbx + 20], 0
        jmp wvf_LBB10_33
wvf_LBB10_31:
        lea rdx, [wvf_L_str_29]
        mov rdi, r15
        mov rsi, r14
        call fx_equal
        lea eax, [rax + 2*rax]
        jmp wvf_LBB10_32
wvf_LBB10_34:
        lea rdx, [wvf_L_str_5]
        call fx_equal
        test eax, eax
        je wvf_LBB10_33
        and qword[rbx + 20], 0
        jmp wvf_LBB10_33
pos_length:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        call grid_trim
        cmp rax, rdx
        je wvf_LBB11_1
        movzx ecx, byte[rax]
        push 1
        pop rbx
        cmp ecx, 43
        je wvf_LBB11_5
        cmp ecx, 45
        jne wvf_LBB11_6
        inc rax
        push -1
        pop rbx
        jmp wvf_LBB11_6
wvf_LBB11_1:
        xor eax, eax
        jmp wvf_LBB11_10
wvf_LBB11_5:
        inc rax
wvf_LBB11_6:
        cmp rax, rdx
        jae wvf_LBB11_9
        cmp byte[rdx - 1], 37
        jne wvf_LBB11_9
        dec rdx
        xor r14d, r14d
        mov rdi, rax
        mov rsi, rdx
        xor edx, edx
        call fx_number
        mov ecx, eax
        lea eax, [rcx + 1048576]
        imul eax, ebx
        test ecx, ecx
        cmovs eax, r14d
        jmp wvf_LBB11_10
wvf_LBB11_9:
        push 1
        pop rcx
        mov rdi, rax
        mov rsi, rdx
        mov edx, ecx
        call fx_number
        mov ecx, eax
        lea edx, [rcx + 65536]
        imul edx, ebx
        xor eax, eax
        test ecx, ecx
        cmovns eax, edx
wvf_LBB11_10:
        pop rbx
        pop r14
        pop rbp
        ret
grid_function:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov r14, rdi
        mov rdi, qword[rdi]
        mov rax, qword[r14 + 8]
        xor ebx, ebx
        cmp rdi, rax
        jae wvf_LBB12_9
        cmp byte[rax - 1], 41
        jne wvf_LBB12_9
        mov rdx, rsi
        lea r12, [rax - 1]
        mov r15, rdi
wvf_LBB12_3:
        cmp r15, rax
        jae wvf_LBB12_6
        cmp byte[r15], 40
        je wvf_LBB12_6
        inc r15
        jmp wvf_LBB12_3
wvf_LBB12_6:
        cmp r15, rax
        je wvf_LBB12_9
        mov rsi, r15
        call fx_equal
        test eax, eax
        je wvf_LBB12_9
        inc r15
        mov qword[r14], r15
        mov qword[r14 + 8], r12
        push 1
        pop rbx
wvf_LBB12_9:
        mov eax, ebx
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
wv_position_height:
        push rbp
        mov rbp, rsp
        mov edi, dword[rdi + 28]
        pop rbp
        jmp pos_value
pos_value:
        push rbp
        mov rbp, rsp
        test edi, edi
        je wvf_LBB14_1
        mov ecx, edi
        sar ecx, 31
        or ecx, 1
        mov eax, edi
        neg eax
        cmovs eax, edi
        cmp eax, 1048576
        jb wvf_LBB14_4
        movsxd rdx, esi
        add eax, -1048576
        imul rax, rdx
        push 100
        pop rsi
        cqo
        idiv rsi
        jmp wvf_LBB14_5
wvf_LBB14_1:
        xor eax, eax
        jmp wvf_LBB14_6
wvf_LBB14_4:
        add eax, -65536
wvf_LBB14_5:
        imul eax, ecx
wvf_LBB14_6:
        pop rbp
        ret
wv_position_rect:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 72
        mov dword[rbp - 84], ecx
        mov r15, rsi
        mov r14, rdi
        mov eax, dword[rdx]
        mov dword[rbp - 48], eax
        mov qword[rbp - 72], rdx
        mov eax, dword[rdx + 4]
        mov dword[rbp - 44], eax
        mov ebx, dword[rdi + 16]
        mov r13d, dword[rsi + 8]
        mov edi, ebx
        mov esi, r13d
        call pos_value
        mov qword[rbp - 96], rax
        mov r12d, dword[r14 + 8]
        mov edi, r12d
        mov esi, r13d
        call pos_value
        mov qword[rbp - 64], rax
        mov edi, dword[r14 + 4]
        mov qword[rbp - 112], r15
        mov r15d, dword[r15 + 12]
        mov dword[rbp - 52], edi
        mov esi, r15d
        call pos_value
        mov qword[rbp - 104], rax
        mov edi, dword[r14 + 12]
        mov dword[rbp - 88], edi
        mov esi, r15d
        call pos_value
        mov ecx, dword[r14]
        cmp ecx, 2
        jl wvf_LBB15_14
        mov esi, dword[rbp - 84]
        test sil, 1
        sete cl
        mov dword[rbp - 76], ebx
        test ebx, ebx
        sete dl
        or dl, cl
        mov dword[rbp - 80], r12d
        test r12d, r12d
        sete cl
        or cl, dl
        push 1
        pop rcx
        mov r10, qword[rbp - 96]
        mov rbx, qword[rbp - 72]
        jne wvf_LBB15_3
        mov rdx, qword[rbp - 64]
        add edx, r10d
        sub r13d, edx
        cmp r13d, 2
        cmovl r13d, ecx
        mov dword[rbx + 8], r13d
wvf_LBB15_3:
        test sil, 2
        sete dl
        mov r9d, dword[rbp - 52]
        test r9d, r9d
        sete sil
        mov r11d, dword[rbp - 88]
        test r11d, r11d
        sete dil
        test r15d, r15d
        sete r8b
        or r8b, dl
        or dil, sil
        or dil, r8b
        mov rsi, qword[rbp - 104]
        jne wvf_LBB15_5
        sub r15d, esi
        sub r15d, eax
        cmp r15d, 2
        cmovge ecx, r15d
        mov dword[rbx + 12], ecx
wvf_LBB15_5:
        cmp dword[rbp - 76], 0
        mov rdx, qword[rbp - 112]
        mov ecx, dword[rbp - 80]
        je wvf_LBB15_7
        add r10d, dword[rdx]
        mov r15d, r10d
        mov r12d, dword[rbp - 44]
        jmp wvf_LBB15_9
wvf_LBB15_14:
        cmp ecx, 1
        jne wvf_LBB15_15
        mov rcx, qword[rbp - 64]
        neg ecx
        neg eax
        test ebx, ebx
        mov rdx, qword[rbp - 96]
        cmove edx, ecx
        add edx, dword[rbp - 48]
        cmp dword[rbp - 52], 0
        mov rcx, qword[rbp - 104]
        cmove ecx, eax
        add ecx, dword[rbp - 44]
        mov r12d, ecx
        mov r15d, edx
        jmp wvf_LBB15_17
wvf_LBB15_15:
        mov r12d, dword[rbp - 44]
        mov r15d, dword[rbp - 48]
wvf_LBB15_17:
        mov rbx, qword[rbp - 72]
        jmp wvf_LBB15_18
wvf_LBB15_7:
        test ecx, ecx
        mov r12d, dword[rbp - 44]
        mov r15d, dword[rbp - 48]
        je wvf_LBB15_9
        mov r15d, dword[rdx]
        add r15d, dword[rdx + 8]
        mov rcx, qword[rbp - 64]
        add ecx, dword[rbx + 8]
        sub r15d, ecx
wvf_LBB15_9:
        test r9d, r9d
        je wvf_LBB15_11
        add esi, dword[rdx + 4]
        mov r12d, esi
wvf_LBB15_18:
        mov edi, dword[r14 + 20]
        mov esi, dword[rbx + 8]
        call pos_value
        add eax, r15d
        xor r15d, r15d
        test eax, eax
        cmovle eax, r15d
        mov ecx, 65534
        cmp eax, ecx
        cmovge eax, ecx
        mov dword[rbx], eax
        mov edi, dword[r14 + 24]
        mov esi, dword[rbx + 12]
        call pos_value
        add eax, r12d
        test eax, eax
        cmovle eax, r15d
        mov dword[rbx + 4], eax
        add rsp, 72
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
wvf_LBB15_11:
        test r11d, r11d
        je wvf_LBB15_18
        mov ecx, dword[rdx + 12]
        test ecx, ecx
        je wvf_LBB15_18
        add ecx, dword[rdx + 4]
        add eax, dword[rbx + 12]
        sub ecx, eax
        mov r12d, ecx
        jmp wvf_LBB15_18
wv_position_vertical:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov r14d, r9d
        mov ebx, r8d
        mov r12d, ecx
        mov r15d, edx
        test edi, edi
        je wvf_LBB16_2
        mov esi, ebx
        call pos_value
        mov ebx, eax
        jmp wvf_LBB16_3
wvf_LBB16_2:
        mov edi, esi
        mov esi, ebx
        call pos_value
        add eax, r14d
        sub ebx, eax
wvf_LBB16_3:
        add ebx, r12d
        mov edi, r15d
        mov esi, r14d
        call pos_value
        add eax, ebx
        xor ecx, ecx
        test eax, eax
        cmovle eax, ecx
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
fx_line:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 48
        lea r8d, [rsi - 1]
        mov qword[rbp - 88], rcx
        mov eax, dword[rcx + 16]
        mov dword[rbp - 76], eax
        mov dword[rbp - 44], r8d
        imul eax, r8d
        mov dword[rbp - 80], edx
        mov r11d, edx
        sub r11d, eax
        xor eax, eax
        test esi, esi
        mov ecx, 0
        mov qword[rbp - 56], rsi
        cmovg ecx, esi
        imul r15, rcx, 104
        xor esi, esi
        xor r9d, r9d
wvf_LBB17_1:
        cmp r15, rax
        je wvf_LBB17_2
        mov ecx, dword[rdi + rax + 36]
        add ecx, dword[rdi + rax + 16]
        mov edx, dword[rdi + rax + 24]
        add ecx, dword[rdi + rax + 20]
        sub r11d, ecx
        add r9d, dword[rdi + rax + 28]
        mov ecx, edx
        and ecx, 1
        bt edx, 1
        adc esi, ecx
        add rax, 104
        jmp wvf_LBB17_1
wvf_LBB17_2:
        xor edx, edx
        push -1
        pop rax
        mov qword[rbp - 64], rsi
wvf_LBB17_3:
        cmp edx, dword[rbp - 56]
        jge wvf_LBB17_5
        test r9d, r9d
        je wvf_LBB17_5
        movsxd rcx, edx
        imul rcx, rcx, 104
        mov r8d, dword[rdi + rcx + 8]
        mov ebx, r8d
        sub ebx, dword[rdi + rcx + 36]
        jle wvf_LBB17_33
        add rcx, rdi
        movsxd r12, r11d
        movsxd r14, dword[rcx + 28]
        imul r12, r14
        movsxd r13, r9d
        imul r13, rbx
        cmp r12, r13
        jge wvf_LBB17_33
        sub r11d, ebx
        mov dword[rcx + 36], r8d
        sub r9d, r14d
        and dword[rcx + 28], 0
        mov edx, eax
wvf_LBB17_33:
        inc edx
        jmp wvf_LBB17_3
wvf_LBB17_5:
        movsxd r12, dword[rbp - 56]
        test r11d, r11d
        jle wvf_LBB17_10
        test r9d, r9d
        je wvf_LBB17_10
        lea r8, [rdi + 36]
        xor ebx, ebx
wvf_LBB17_8:
        cmp rbx, r12
        jge wvf_LBB17_10
        test r9d, r9d
        je wvf_LBB17_10
        movsxd r11, r11d
        movsxd rcx, dword[r8 - 8]
        mov rax, rcx
        imul rax, r11
        movsxd r14, r9d
        cqo
        idiv r14
        add dword[r8], eax
        sub r9d, ecx
        sub r11d, eax
        inc rbx
        add r8, 104
        jmp wvf_LBB17_8
wvf_LBB17_10:
        lea rbx, [rdi + 36]
wvf_LBB17_11:
        mov r9d, r11d
        test r11d, r11d
        jns wvf_LBB17_19
        xor eax, eax
        xor r14d, r14d
wvf_LBB17_13:
        cmp r15, rax
        je wvf_LBB17_14
        movsxd rcx, dword[rbx + rax]
        cmp ecx, dword[rbx + rax - 28]
        jle wvf_LBB17_37
        movsxd rdx, dword[rbx + rax - 4]
        imul rdx, rcx
        add r14, rdx
wvf_LBB17_37:
        add rax, 104
        jmp wvf_LBB17_13
wvf_LBB17_14:
        test r14, r14
        je wvf_LBB17_19
        mov r13, rbx
        xor r8d, r8d
        mov r11d, r9d
wvf_LBB17_16:
        cmp r8, r12
        jge wvf_LBB17_18
        test r14, r14
        je wvf_LBB17_18
        movsxd rcx, dword[r13]
        mov eax, dword[r13 - 28]
        cmp ecx, eax
        jle wvf_LBB17_40
        movsxd r10, dword[r13 - 4]
        imul r10, rcx
        mov esi, ecx
        sub esi, eax
        mov eax, r11d
        neg eax
        cdqe
        imul rax, r10
        cqo
        idiv r14
        cmp esi, eax
        cmovge esi, eax
        sub r14, r10
        sub ecx, esi
        mov dword[r13], ecx
        add r11d, esi
wvf_LBB17_40:
        inc r8
        add r13, 104
        jmp wvf_LBB17_16
wvf_LBB17_18:
        cmp r11d, r9d
        jne wvf_LBB17_11
wvf_LBB17_19:
        xor eax, eax
        mov r10, qword[rbp - 64]
wvf_LBB17_20:
        cmp r15, rax
        je wvf_LBB17_21
        mov ecx, dword[rdi + rax + 88]
        test ecx, ecx
        jle wvf_LBB17_44
        add ecx, dword[rdi + rax + 12]
        mov esi, dword[rdi + rax + 8]
        mov edx, dword[rdi + rax + 36]
        cmp esi, ecx
        cmovg ecx, esi
        cmp edx, ecx
        jle wvf_LBB17_44
        add edx, r9d
        sub edx, ecx
        mov dword[rdi + rax + 36], ecx
        mov r9d, edx
wvf_LBB17_44:
        add rax, 104
        jmp wvf_LBB17_20
wvf_LBB17_21:
        test r9d, r9d
        jle wvf_LBB17_45
        test r10d, r10d
        je wvf_LBB17_45
        xor r8d, r8d
wvf_LBB17_24:
        cmp r15, r8
        je wvf_LBB17_45
        mov ecx, dword[rdi + r8 + 24]
        test cl, 1
        je wvf_LBB17_27
        mov eax, r9d
        cdq
        idiv r10d
        lea edx, [r10 - 1]
        mov dword[rdi + r8 + 16], eax
        sub r9d, eax
        mov r10d, edx
wvf_LBB17_27:
        test cl, 2
        je wvf_LBB17_29
        mov eax, r9d
        cdq
        idiv r10d
        lea ecx, [r10 - 1]
        mov dword[rdi + r8 + 20], eax
        sub r9d, eax
        mov r10d, ecx
wvf_LBB17_29:
        add r8, 104
        jmp wvf_LBB17_24
wvf_LBB17_45:
        xor r12d, r12d
        test r9d, r9d
        cmovle r9d, r12d
        mov eax, r9d
        shr eax, 1
        mov dword[rbp - 64], eax
        mov rax, qword[rbp - 56]
        lea ecx, [rax + 1]
        mov dword[rbp - 72], ecx
        add eax, eax
        mov dword[rbp - 68], eax
        lea ebx, [r9 + r9]
        mov r10d, r9d
        xor r11d, r11d
        xor r14d, r14d
wvf_LBB17_46:
        cmp r15, r12
        je wvf_LBB17_62
        cmp dword[rbp - 56], 2
        setl al
        mov rcx, qword[rbp - 88]
        mov r8d, dword[rcx + 8]
        cmp r8d, 2
        setne cl
        or cl, al
        jne wvf_LBB17_49
        mov eax, r11d
        cdq
        idiv dword[rbp - 44]
        jmp wvf_LBB17_55
wvf_LBB17_49:
        mov eax, dword[rbp - 64]
        cmp r8d, 1
        je wvf_LBB17_51
        xor eax, eax
wvf_LBB17_51:
        cmp r8d, 4
        je wvf_LBB17_54
        cmp r8d, 3
        jne wvf_LBB17_56
        mov eax, r10d
        cdq
        idiv dword[rbp - 68]
        jmp wvf_LBB17_55
wvf_LBB17_54:
        lea eax, [r9 + r11]
        cdq
        idiv dword[rbp - 72]
wvf_LBB17_55:
wvf_LBB17_56:
        cmp r8d, 5
        cmove eax, r9d
        mov r8d, dword[rdi + r12 + 16]
        mov edx, dword[rdi + r12 + 36]
        add eax, r8d
        add eax, r14d
        mov r13d, dword[rbp - 80]
        mov ecx, r13d
        sub ecx, eax
        sub ecx, edx
        mov rsi, qword[rbp - 88]
        cmp dword[rsi + 36], 0
        cmove ecx, eax
        sub r13d, edx
        cmp ecx, r13d
        jl wvf_LBB17_58
        mov ecx, r13d
wvf_LBB17_58:
        test ecx, ecx
        jg wvf_LBB17_60
        xor ecx, ecx
wvf_LBB17_60:
        mov dword[rdi + r12 + 40], ecx
        add r14d, dword[rbp - 76]
        add r14d, r8d
        add r14d, edx
        add r14d, dword[rdi + r12 + 20]
        add r11d, r9d
        add r10d, ebx
        add r12, 104
        jmp wvf_LBB17_46
wvf_LBB17_62:
        movsxd rax, dword[rbp - 44]
        imul rax, rax, 104
        mov dword[rdi + rax + 44], 1
        add rsp, 48
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
wvf_L_str:
        db 102,108,101,120,0
wvf_L_str_1:
        db 105,110,108,105,110,101,45,102,108,101,120,0
wvf_L_str_2:
        db 103,114,105,100,0
wvf_L_str_3:
        db 105,110,108,105,110,101,45,103,114,105,100,0
wvf_L_str_4:
        db 99,111,110,116,101,110,116,115,0
wvf_L_str_5:
        db 110,111,110,101,0
wvf_L_str_6:
        db 119,114,97,112,0
wvf_L_str_7:
        db 119,114,97,112,45,114,101,118,101,114,115,101,0
wvf_L_str_8:
        db 110,111,119,114,97,112,0
wvf_L_str_9:
        db 114,111,119,0
wvf_L_str_10:
        db 114,111,119,45,114,101,118,101,114,115,101,0
wvf_L_str_11:
        db 99,111,108,117,109,110,0
wvf_L_str_12:
        db 99,111,108,117,109,110,45,114,101,118,101,114,115,101,0
wvf_L_str_13:
        db 99,101,110,116,101,114,0
wvf_L_str_14:
        db 115,112,97,99,101,45,98,101,116,119,101,101,110,0
wvf_L_str_15:
        db 115,112,97,99,101,45,97,114,111,117,110,100,0
wvf_L_str_16:
        db 115,112,97,99,101,45,101,118,101,110,108,121,0
wvf_L_str_17:
        db 102,108,101,120,45,101,110,100,0
wvf_L_str_18:
        db 101,110,100,0
wvf_L_str_19:
        db 102,108,101,120,45,115,116,97,114,116,0
wvf_L_str_20:
        db 115,116,97,114,116,0
wvf_L_str_21:
        db 97,117,116,111,0
wvf_L_str_22:
        db 105,110,105,116,105,97,108,0
wvf_L_str_23:
        db 115,112,97,110,0
wvf_L_str_24:
        db 45,49,0
wvf_L_str_25:
        db 104,105,100,100,101,110,0
wvf_L_str_26:
        db 99,108,105,112,0
wvf_L_str_27:
        db 114,101,108,97,116,105,118,101,0
wvf_L_str_28:
        db 97,98,115,111,108,117,116,101,0
wvf_L_str_29:
        db 102,105,120,101,100,0
wvf_L_str_30:
        db 116,114,97,110,115,108,97,116,101,0
wvf_L_str_31:
        db 116,114,97,110,115,108,97,116,101,120,0
wvf_L_str_32:
        db 116,114,97,110,115,108,97,116,101,121,0
wvf_L_str_33:
        db 114,101,109,0
wvf_L_str_34:
        db 112,120,0
wvf_L_str_35:
        db 37,0
wvf_L_str_36:
        db 114,101,112,101,97,116,0
wvf_L_str_37:
        db 97,117,116,111,45,102,105,116,0
wvf_L_str_38:
        db 97,117,116,111,45,102,105,108,108,0
wvf_L_str_39:
        db 109,105,110,109,97,120,0
wvf_L_str_40:
        db 109,105,110,45,99,111,110,116,101,110,116,0
wvf_L_str_41:
        db 109,97,120,45,99,111,110,116,101,110,116,0
virtual at 0

end virtual
