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
        lea r15, [rbp - 128]
        mov qword[r15], rsi
        mov r13d, edx
        mov qword[rbp - 96], rsi
        add r13, rsi
        mov qword[r15 + 8], r13
        mov rdi, r15
        call fx_next
        mov r14, rax
        mov r12, rdx
        mov rdi, r15
        call fx_next
        mov qword[rbp - 80], rax
        mov qword[rbp - 88], rdx
        mov rdi, r15
        call fx_next
        mov qword[rbp - 112], rax
        mov qword[rbp - 104], rdx
        mov rdi, r14
        mov rsi, r12
        xor edx, edx
        call fx_number
        mov dword[rbp - 68], eax
        push 1
        pop r15
        mov qword[rbp - 64], r14
        mov rdi, r14
        mov qword[rbp - 56], r12
        mov rsi, r12
        mov edx, r15d
        call fx_number
        mov r12d, eax
        lea eax, [rbx - 16]
        cmp eax, 3
        jb wvf_LBB1_22
        cmp ebx, 21
        je wvf_LBB1_64
        cmp ebx, 1
        je wvf_LBB1_58
        cmp ebx, 2
        je wvf_LBB1_51
        cmp ebx, 3
        je wvf_LBB1_26
        cmp ebx, 4
        je wvf_LBB1_44
        cmp ebx, 5
        je wvf_LBB1_28
        cmp ebx, 6
        je wvf_LBB1_54
        cmp ebx, 7
        je wvf_LBB1_33
        cmp ebx, 8
        je wvf_LBB1_30
        cmp ebx, 9
        je wvf_LBB1_60
        cmp ebx, 10
        je wvf_LBB1_37
        cmp ebx, 11
        je wvf_LBB1_62
        cmp ebx, 12
        je wvf_LBB1_50
        cmp ebx, 13
        je wvf_LBB1_56
        cmp ebx, 14
        je wvf_LBB1_53
        cmp ebx, 15
        je wvf_LBB1_32
        cmp ebx, 19
        mov r12, qword[rbp - 64]
        je wvf_LBB1_48
        cmp ebx, 20
        je wvf_LBB1_38
        test ebx, ebx
        jne wvf_LBB1_127
        lea rdx, [wvf_L_str]
        mov r12, qword[rbp - 64]
        mov rdi, r12
        mov r14, qword[rbp - 56]
        mov rsi, r14
        call fx_equal
        test eax, eax
        je wvf_LBB1_86
        mov rbx, qword[rbp - 48]
        jmp wvf_LBB1_124
wvf_LBB1_22:
        mov rax, qword[rbp - 96]
        mov qword[rbp - 128], rax
        mov qword[rbp - 120], r13
        cmp ebx, 18
        mov r13, qword[rbp - 48]
        je wvf_LBB1_101
        lea rdi, [rbp - 128]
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
        mov dword[r13 + 88], r12d
        cmp ebx, 17
        je wvf_LBB1_127
        lea rdx, [wvf_L_str_23]
        mov rdi, r14
        mov rsi, r15
        call fx_equal
        test eax, eax
        je wvf_LBB1_99
        lea rdi, [rbp - 144]
        call fx_next
        mov rdi, rax
        mov rsi, rdx
        xor edx, edx
        call fx_number
        jmp wvf_LBB1_100
wvf_LBB1_26:
        lea rdx, [wvf_L_str_13]
        mov r12, qword[rbp - 64]
        mov rdi, r12
        mov r15, qword[rbp - 56]
        mov rsi, r15
        call fx_equal
        test eax, eax
        je wvf_LBB1_80
        push 1
        pop rbx
        mov r14, qword[rbp - 48]
        jmp wvf_LBB1_118
wvf_LBB1_28:
        test r12d, r12d
        js wvf_LBB1_127
        mov rax, qword[rbp - 48]
        mov dword[rax + 16], r12d
        jmp wvf_LBB1_127
wvf_LBB1_30:
        mov ecx, dword[rbp - 68]
        test ecx, ecx
        js wvf_LBB1_127
        mov rax, qword[rbp - 48]
        mov dword[rax + 24], ecx
        jmp wvf_LBB1_127
wvf_LBB1_32:
        mov rax, qword[rbp - 48]
        mov rcx, qword[rbp - 64]
        mov qword[rax + 72], rcx
        mov rcx, qword[rbp - 56]
        mov qword[rax + 80], rcx
        jmp wvf_LBB1_127
wvf_LBB1_33:
        lea rdx, [wvf_L_str_21]
        mov r12, qword[rbp - 64]
        mov rdi, r12
        mov r15, qword[rbp - 56]
        mov rsi, r15
        call fx_equal
        mov ebx, eax
        test eax, eax
        jne wvf_LBB1_36
        lea rdx, [wvf_L_str_5]
        mov rdi, r12
        mov rsi, r15
        call fx_equal
        test eax, eax
        jne wvf_LBB1_36
        lea rdx, [wvf_L_str_22]
        mov rdi, r12
        mov rsi, r15
        call fx_equal
        test eax, eax
        je wvf_LBB1_111
wvf_LBB1_36:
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
wvf_LBB1_37:
        mov rdi, qword[rbp - 64]
        mov rsi, qword[rbp - 56]
        call fx_parse_basis
        mov rcx, qword[rbp - 48]
        mov dword[rcx + 32], eax
        jmp wvf_LBB1_127
wvf_LBB1_38:
        push 1
        pop rbx
        mov rsi, qword[rbp - 56]
        cmp r12, rsi
        jae wvf_LBB1_42
        movzx eax, byte[r12]
        cmp eax, 45
        je wvf_LBB1_41
        cmp eax, 43
        jne wvf_LBB1_42
wvf_LBB1_41:
        inc r12
        xor ecx, ecx
        cmp al, 45
        setne cl
        lea ebx, [2*rcx - 1]
wvf_LBB1_42:
        mov rdi, r12
        xor edx, edx
        call fx_number
        test eax, eax
        setns cl
        mov rdx, qword[rbp - 80]
        cmp rdx, qword[rbp - 88]
        sete dl
        and dl, cl
        cmp dl, 1
        jne wvf_LBB1_127
        imul eax, ebx
        mov rcx, qword[rbp - 48]
        mov dword[rcx + 100], eax
        jmp wvf_LBB1_127
wvf_LBB1_44:
        test r12d, r12d
        js wvf_LBB1_127
        push 1
        pop rdx
        mov rdi, qword[rbp - 80]
        mov rsi, qword[rbp - 88]
        call fx_number
        mov rcx, qword[rbp - 104]
        cmp qword[rbp - 112], rcx
        jne wvf_LBB1_127
        mov rcx, qword[rbp - 80]
        cmp rcx, qword[rbp - 88]
        setne cl
        test eax, eax
        sets dl
        test cl, dl
        jne wvf_LBB1_127
        test eax, eax
        mov rcx, qword[rbp - 48]
        mov dword[rcx + 20], r12d
        cmovns r12d, eax
        mov dword[rcx + 16], r12d
        jmp wvf_LBB1_127
wvf_LBB1_48:
        lea rdx, [wvf_L_str_25]
        mov rdi, r12
        mov r14, qword[rbp - 56]
        mov rsi, r14
        call fx_equal
        test eax, eax
        mov rbx, qword[rbp - 48]
        je wvf_LBB1_84
        push 1
        pop rax
        jmp wvf_LBB1_85
wvf_LBB1_50:
        mov rax, qword[rbp - 48]
        mov rcx, qword[rbp - 96]
        mov qword[rax + 40], rcx
        mov qword[rax + 48], r13
        jmp wvf_LBB1_127
wvf_LBB1_51:
        lea rdx, [wvf_L_str_13]
        mov r15, qword[rbp - 64]
        mov rdi, r15
        mov r14, qword[rbp - 56]
        mov rsi, r14
        call fx_equal
        test eax, eax
        je wvf_LBB1_91
        push 1
        pop rax
        mov rbx, qword[rbp - 48]
        jmp wvf_LBB1_126
wvf_LBB1_53:
        mov rax, qword[rbp - 48]
        mov rcx, qword[rbp - 96]
        mov qword[rax + 56], rcx
        mov qword[rax + 64], r13
        jmp wvf_LBB1_127
wvf_LBB1_54:
        test r12d, r12d
        js wvf_LBB1_127
        mov rax, qword[rbp - 48]
        mov dword[rax + 20], r12d
        jmp wvf_LBB1_127
wvf_LBB1_56:
        lea rbx, [rbp - 128]
        mov rax, qword[rbp - 96]
        mov qword[rbx], rax
        mov qword[rbx + 8], r13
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
wvf_LBB1_58:
        lea rdx, [wvf_L_str_6]
        mov r15, qword[rbp - 64]
        mov rdi, r15
        mov r14, qword[rbp - 56]
        mov rsi, r14
        call fx_equal
        test eax, eax
        mov rbx, qword[rbp - 48]
        je wvf_LBB1_94
        push 1
        pop rax
        jmp wvf_LBB1_95
wvf_LBB1_60:
        mov ecx, dword[rbp - 68]
        test ecx, ecx
        js wvf_LBB1_127
        mov rax, qword[rbp - 48]
        mov dword[rax + 28], ecx
        jmp wvf_LBB1_127
wvf_LBB1_62:
        lea rdx, [wvf_L_str_10]
        mov r15, qword[rbp - 64]
        mov rdi, r15
        mov r14, qword[rbp - 56]
        mov rsi, r14
        call fx_equal
        test eax, eax
        je wvf_LBB1_96
        push 1
        pop rax
        mov rbx, qword[rbp - 48]
        jmp wvf_LBB1_110
wvf_LBB1_64:
        mov rax, qword[rbp - 104]
        cmp qword[rbp - 112], rax
        jne wvf_LBB1_127
        push -1
        pop r14
        push -2
        pop r15
        push 2
        pop r12
wvf_LBB1_66:
        mov eax, r12d
        sub r12d, 1
        jb wvf_LBB1_98
        cmp eax, 2
        mov rbx, qword[rbp - 80]
        cmove rbx, qword[rbp - 64]
        mov r13, qword[rbp - 88]
        cmove r13, qword[rbp - 56]
        cmp rbx, r13
        je wvf_LBB1_98
        test r14d, r14d
        js wvf_LBB1_73
wvf_LBB1_69:
        cmp r15d, -2
        jne wvf_LBB1_127
        mov rdi, rbx
        mov rsi, r13
        lea rdx, [wvf_L_str_9]
        call fx_equal
        test eax, eax
        jne wvf_LBB1_72
        mov rdi, rbx
        mov rsi, r13
        lea rdx, [wvf_L_str_10]
        call fx_equal
        test eax, eax
        je wvf_LBB1_77
wvf_LBB1_72:
        mov rdi, rbx
        mov rsi, r13
        lea rdx, [wvf_L_str_10]
        call fx_equal
        mov r15d, eax
        jmp wvf_LBB1_66
wvf_LBB1_73:
        mov rdi, rbx
        mov rsi, r13
        lea rdx, [wvf_L_str_6]
        call fx_equal
        test eax, eax
        jne wvf_LBB1_76
        mov rdi, rbx
        mov rsi, r13
        lea rdx, [wvf_L_str_7]
        call fx_equal
        test eax, eax
        jne wvf_LBB1_76
        mov rdi, rbx
        mov rsi, r13
        lea rdx, [wvf_L_str_8]
        call fx_equal
        test eax, eax
        je wvf_LBB1_69
wvf_LBB1_76:
        mov rdi, rbx
        mov rsi, r13
        lea rdx, [wvf_L_str_8]
        call fx_equal
        mov r14d, eax
        xor r14d, 1
        jmp wvf_LBB1_66
wvf_LBB1_77:
        mov rdi, rbx
        mov rsi, r13
        lea rdx, [wvf_L_str_11]
        call fx_equal
        test eax, eax
        je wvf_LBB1_79
        push -1
        pop r15
        jmp wvf_LBB1_66
wvf_LBB1_79:
        mov rdi, rbx
        mov rsi, r13
        lea rdx, [wvf_L_str_12]
        call fx_equal
        push -1
        pop r15
        test eax, eax
        jne wvf_LBB1_66
        jmp wvf_LBB1_127
wvf_LBB1_80:
        lea rdx, [wvf_L_str_17]
        mov rdi, r12
        mov rsi, r15
        call fx_equal
        push 2
        pop rbx
        test eax, eax
        mov r14, qword[rbp - 48]
        jne wvf_LBB1_118
        lea rdx, [wvf_L_str_18]
        mov rdi, r12
        mov rsi, r15
        call fx_equal
        test eax, eax
        jne wvf_LBB1_118
        lea rdx, [wvf_L_str_19]
        mov rdi, r12
        mov rsi, r15
        call fx_equal
        test eax, eax
        je wvf_LBB1_117
        push 3
        pop rbx
        jmp wvf_LBB1_118
wvf_LBB1_84:
        lea rdx, [wvf_L_str_26]
        mov rdi, r12
        mov rsi, r14
        call fx_equal
wvf_LBB1_85:
        mov dword[rbx + 96], eax
        jmp wvf_LBB1_127
wvf_LBB1_86:
        lea rdx, [wvf_L_str_1]
        mov rdi, r12
        mov rsi, r14
        call fx_equal
        test eax, eax
        mov rbx, qword[rbp - 48]
        jne wvf_LBB1_124
        lea rdx, [wvf_L_str_2]
        mov rdi, r12
        mov rsi, r14
        call fx_equal
        push 2
        pop r15
        test eax, eax
        jne wvf_LBB1_124
        lea rdx, [wvf_L_str_3]
        mov rdi, r12
        mov rsi, r14
        call fx_equal
        test eax, eax
        jne wvf_LBB1_124
        lea rdx, [wvf_L_str_4]
        mov rdi, r12
        mov rsi, r14
        call fx_equal
        test eax, eax
        je wvf_LBB1_123
        push 3
        pop r15
        jmp wvf_LBB1_124
wvf_LBB1_91:
        lea rdx, [wvf_L_str_14]
        mov rdi, r15
        mov rsi, r14
        call fx_equal
        test eax, eax
        mov rbx, qword[rbp - 48]
        je wvf_LBB1_107
        push 2
        jmp wvf_LBB1_93
wvf_LBB1_94:
        lea rdx, [wvf_L_str_7]
        mov rdi, r15
        mov rsi, r14
        call fx_equal
wvf_LBB1_95:
        mov dword[rbx + 4], eax
        jmp wvf_LBB1_127
wvf_LBB1_96:
        lea rdx, [wvf_L_str_11]
        mov rdi, r15
        mov rsi, r14
        call fx_equal
        test eax, eax
        mov rbx, qword[rbp - 48]
        je wvf_LBB1_109
        push -1
        pop rax
        jmp wvf_LBB1_110
wvf_LBB1_98:
        xor eax, eax
        cmp r14d, 1
        sete al
        mov rcx, qword[rbp - 48]
        mov dword[rcx + 4], eax
        xor eax, eax
        cmp r15d, -2
        cmovne eax, r15d
        mov dword[rcx + 36], eax
        jmp wvf_LBB1_127
wvf_LBB1_99:
        push 1
        pop rax
wvf_LBB1_100:
        mov dword[r13 + 92], eax
wvf_LBB1_101:
        lea rdi, [rbp - 128]
        call fx_next
        mov rbx, rax
        mov r14, rdx
        lea rdx, [wvf_L_str_23]
        mov rdi, rax
        mov rsi, r14
        call fx_equal
        test eax, eax
        je wvf_LBB1_103
        lea rdi, [rbp - 128]
        call fx_next
        mov rdi, rax
        mov rsi, rdx
        xor edx, edx
        call fx_number
        mov dword[r13 + 92], eax
        jmp wvf_LBB1_127
wvf_LBB1_103:
        lea rdx, [wvf_L_str_24]
        mov rdi, rbx
        mov rsi, r14
        call fx_equal
        test eax, eax
        je wvf_LBB1_105
        mov dword[r13 + 92], 16
        jmp wvf_LBB1_127
wvf_LBB1_105:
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
wvf_LBB1_107:
        lea rdx, [wvf_L_str_15]
        mov rdi, r15
        mov rsi, r14
        call fx_equal
        test eax, eax
        je wvf_LBB1_115
        push 3
        jmp wvf_LBB1_93
wvf_LBB1_109:
        lea rdx, [wvf_L_str_12]
        mov rdi, r15
        mov rsi, r14
        call fx_equal
        neg eax
wvf_LBB1_110:
        mov dword[rbx + 36], eax
        jmp wvf_LBB1_127
wvf_LBB1_111:
        mov r13d, dword[rbp - 68]
        test r13d, r13d
        mov r14, qword[rbp - 48]
        js wvf_LBB1_119
        xor ebx, ebx
        mov r12, qword[rbp - 80]
        mov rdi, r12
        mov r15, qword[rbp - 88]
        mov rsi, r15
        xor edx, edx
        call fx_number
        mov dword[r14 + 24], r13d
        test eax, eax
        push 1
        pop rcx
        cmovns ecx, eax
        mov rdi, qword[rbp - 112]
        cmovs rdi, r12
        mov dword[r14 + 28], ecx
        mov rsi, qword[rbp - 104]
        cmovs rsi, r15
        cmp rdi, rsi
        je wvf_LBB1_114
        call fx_parse_basis
        mov ebx, eax
wvf_LBB1_114:
        mov dword[r14 + 32], ebx
        jmp wvf_LBB1_127
wvf_LBB1_115:
        lea rdx, [wvf_L_str_16]
        mov rdi, r15
        mov rsi, r14
        call fx_equal
        test eax, eax
        je wvf_LBB1_121
        push 4
        jmp wvf_LBB1_93
wvf_LBB1_117:
        lea rdx, [wvf_L_str_20]
        mov rdi, r12
        mov rsi, r15
        call fx_equal
        lea ebx, [rax + 2*rax]
wvf_LBB1_118:
        mov dword[r14 + 12], ebx
        jmp wvf_LBB1_127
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
        mov rdi, r15
        mov rsi, r14
        call fx_equal
        test eax, eax
        je wvf_LBB1_125
        push 5
wvf_LBB1_93:
        pop rax
wvf_LBB1_126:
        mov dword[rbx + 8], eax
        jmp wvf_LBB1_127
wvf_LBB1_123:
        lea rdx, [wvf_L_str_5]
        mov rdi, r12
        mov rsi, r14
        call fx_equal
        mov r15d, eax
        neg r15d
wvf_LBB1_124:
        mov dword[rbx], r15d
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
        mov rdi, r15
        mov rsi, r14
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
        push r13
        push r12
        push rbx
        push rax
        mov r14, rsi
        mov r15, rdi
        inc r15
        xor eax, eax
        push -1
        pop rbx
        xor r13d, r13d
wvf_LBB3_1:
        lea r12, [r15 - 1]
        cmp r12, r14
        jae wvf_LBB3_4
        movzx esi, byte[r12]
        lea ecx, [rsi - 48]
        cmp ecx, 9
        ja wvf_LBB3_5
        imul esi, r13d, 10
        add ecx, esi
        inc r15
        dec rax
        mov r13d, ecx
        cmp ecx, 32768
        jle wvf_LBB3_1
        jmp wvf_LBB3_24
wvf_LBB3_4:
        test edx, edx
        setne dl
        jmp wvf_LBB3_14
wvf_LBB3_5:
        test edx, edx
        je wvf_LBB3_13
        mov dl, 1
        cmp sil, 46
        jne wvf_LBB3_14
        cmp r15, r14
        je wvf_LBB3_24
        movzx eax, byte[r15]
        add eax, -58
        cmp eax, -10
        jb wvf_LBB3_24
        push 1
        pop r12
        xor edx, edx
wvf_LBB3_10:
        cmp r15, r14
        jae wvf_LBB3_20
        movzx eax, byte[r15]
        add eax, -48
        cmp eax, 9
        ja wvf_LBB3_20
        imul ecx, edx, 10
        add eax, ecx
        imul ecx, r12d, 10
        cmp r12d, 10000
        cmovl edx, eax
        cmovl r12d, ecx
        inc r15
        jmp wvf_LBB3_10
wvf_LBB3_13:
        xor edx, edx
wvf_LBB3_14:
        test rax, rax
        je wvf_LBB3_24
        test dl, dl
        je wvf_LBB3_23
        mov ebx, edx
        lea rdx, [wvf_L_str_33]
        mov rdi, r12
        mov rsi, r14
        call fx_equal
        test eax, eax
        je wvf_LBB3_18
        mov eax, r13d
        shl eax, 4
        cmp r13d, 2049
        push -1
        pop rbx
        cmovl ebx, eax
        jmp wvf_LBB3_24
wvf_LBB3_18:
        lea rdx, [wvf_L_str_34]
        mov rdi, r12
        mov rsi, r14
        call fx_equal
        test eax, eax
        je wvf_LBB3_22
        mov ebx, r13d
        jmp wvf_LBB3_24
wvf_LBB3_20:
        mov dword[rbp - 44], edx
        lea rdx, [wvf_L_str_33]
        mov rdi, r15
        mov rsi, r14
        call fx_equal
        test eax, eax
        je wvf_LBB3_25
        push 16
        jmp wvf_LBB3_27
wvf_LBB3_22:
        test r13d, r13d
        mov edx, ebx
        je wvf_LBB3_32
wvf_LBB3_23:
        xor eax, eax
        mov ecx, r13d
        neg ecx
        sbb eax, eax
        or eax, r13d
        test dl, dl
        cmove eax, r13d
        cmp r12, r14
        push -1
        pop rbx
        cmove ebx, eax
wvf_LBB3_24:
        mov eax, ebx
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
wvf_LBB3_25:
        lea rdx, [wvf_L_str_34]
        mov rdi, r15
        mov rsi, r14
        call fx_equal
        test eax, eax
        je wvf_LBB3_24
        push 1
wvf_LBB3_27:
        pop rax
        bsf ecx, eax
        mov edx, 32768
        shr edx, cl
        cmp r13d, edx
        jg wvf_LBB3_24
        mov edx, dword[rbp - 44]
        jne wvf_LBB3_31
        test edx, edx
        jne wvf_LBB3_24
wvf_LBB3_31:
        imul r13d, eax
        imul edx, eax
        push 2
        pop rcx
        mov eax, r12d
        mov esi, edx
        cdq
        idiv ecx
        add eax, esi
        cdq
        idiv r12d
        mov ebx, eax
        add ebx, r13d
        jmp wvf_LBB3_24
wvf_LBB3_32:
        lea rdx, [wvf_L_str_35]
        mov rdi, r12
        mov rsi, r14
        call fx_equal
        mov edx, ebx
        xor ebx, ebx
        test eax, eax
        je wvf_LBB3_23
        jmp wvf_LBB3_24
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
        sub rsp, 616
        mov ebx, edx
        mov r15d, esi
        mov r14, rdi
        movsxd rax, esi
        lea rsi, [rdi + 56]
        push 1
        pop r9
        push 1
        pop r8
        xor edx, edx
wvf_LBB8_1:
        cmp r8, rax
        jge wvf_LBB8_2
        mov edi, dword[rsi]
        cmp edi, dword[rsi + 104]
        lea rsi, [rsi + 104]
        cmovg r9d, edx
        inc r8
        jmp wvf_LBB8_1
wvf_LBB8_2:
        mov dword[rbp - 192], r9d
        test r9d, r9d
        mov qword[rbp - 112], rcx
        jne wvf_LBB8_4
        mov rdi, r14
        mov esi, r15d
        xor edx, edx
        call fx_sort
        mov rcx, qword[rbp - 112]
wvf_LBB8_4:
        cmp ebx, 2
        push 1
        pop r13
        cmovl ebx, r13d
        cmp dword[rcx], 2
        mov eax, ebx
        mov qword[rbp - 120], rax
        mov qword[rbp - 56], r14
        mov qword[rbp - 144], r15
        mov qword[rbp - 88], rbx
        jne wvf_LBB8_5
        mov r15d, dword[rcx + 16]
        mov rax, qword[rcx + 40]
        mov rdx, qword[rcx + 48]
        lea rsi, [rbp - 160]
        mov qword[rsi], rax
        and qword[rbp - 200], 0
        mov qword[rsi + 8], rdx
        and qword[rbp - 208], 0
        lea eax, [r15 + rbx]
        mov dword[rbp - 164], eax
        xor r13d, r13d
        xor edx, edx
        xor eax, eax
wvf_LBB8_10:
        mov dword[rbp - 104], edx
        movsxd rbx, edx
        imul r14, rbx, 28
        mov r12d, eax
wvf_LBB8_11:
        cmp r12d, 15
        jg wvf_LBB8_39
        mov rdi, qword[rbp - 160]
        mov rdx, qword[rbp - 152]
wvf_LBB8_13:
        cmp rdi, rdx
        je wvf_LBB8_14
        mov rsi, rdx
        call grid_trim
        cmp rax, rdx
        jae wvf_LBB8_32
        cmp byte[rax], 91
        jne wvf_LBB8_32
        mov rcx, qword[rbp - 112]
wvf_LBB8_28:
        cmp rax, rdx
        jae wvf_LBB8_31
        cmp byte[rax], 93
        je wvf_LBB8_31
        inc rax
        jmp wvf_LBB8_28
wvf_LBB8_31:
        lea rdi, [rax + 1]
        cmp rax, rdx
        jne wvf_LBB8_13
        jmp wvf_LBB8_16
wvf_LBB8_14:
        test r13d, r13d
        je wvf_LBB8_39
        cmp dword[rbp - 104], r12d
        je wvf_LBB8_16
        movsxd rax, r12d
wvf_LBB8_18:
        dec r13d
        je wvf_LBB8_24
        cmp r12d, 15
        jg wvf_LBB8_24
        movsxd r12, r12d
        imul r9, r12, 28
        lea rdx, [rbp - 656]
        mov rsi, rbx
wvf_LBB8_21:
        cmp rsi, rax
        jge wvf_LBB8_18
        cmp r12, 15
        jg wvf_LBB8_18
        mov edi, dword[rdx + r14 + 24]
        mov dword[rdx + r9 + 24], edi
        mov rdi, qword[rdx + r14 + 16]
        mov qword[rdx + r9 + 16], rdi
        mov rdi, qword[rdx + r14]
        mov r8, qword[rdx + r14 + 8]
        mov qword[rdx + r9 + 8], r8
        mov qword[rdx + r9], rdi
        inc r12
        inc rsi
        add rdx, 28
        jmp wvf_LBB8_21
wvf_LBB8_24:
        mov rax, qword[rbp - 208]
        mov rdx, qword[rbp - 200]
        mov qword[rbp - 152], rdx
        mov qword[rbp - 160], rax
        xor r13d, r13d
        jmp wvf_LBB8_11
wvf_LBB8_32:
        mov qword[rbp - 160], rax
        mov qword[rbp - 152], rdx
        lea rdi, [rbp - 160]
        xor esi, esi
        call grid_part
        mov qword[rbp - 136], rax
        mov qword[rbp - 128], rdx
        cmp rax, rdx
        je wvf_LBB8_33
        lea r14, [rbp - 136]
        mov rdi, r14
        lea rsi, [wvf_L_str_36]
        call grid_function
        test eax, eax
        mov dword[rbp - 72], eax
        je wvf_LBB8_35
        test r13d, r13d
        jne wvf_LBB8_37
        mov rdi, r14
        push 44
        pop rsi
        call grid_part
        mov r14, rax
        mov r13, rdx
        mov rdi, rax
        mov rsi, rdx
        lea rdx, [wvf_L_str_37]
        call fx_equal
        test eax, eax
        sete bl
        jne wvf_LBB8_54
        mov rdi, r14
        mov rsi, r13
        lea rdx, [wvf_L_str_38]
        call fx_equal
        test eax, eax
        je wvf_LBB8_51
wvf_LBB8_54:
        mov byte[rbp - 96], bl
        mov rdi, qword[rbp - 136]
        mov rsi, qword[rbp - 128]
        call grid_trim
        mov qword[rbp - 136], rax
        mov qword[rbp - 128], rdx
        xor r13d, r13d
        push -1
        pop rbx
        lea r14, [rbp - 136]
        jmp wvf_LBB8_55
wvf_LBB8_35:
        mov byte[rbp - 96], 1
        push 1
        pop rbx
wvf_LBB8_55:
        mov rdi, r14
        lea rsi, [wvf_L_str_39]
        call grid_function
        mov dword[rbp - 188], eax
        test eax, eax
        je wvf_LBB8_58
        mov rdi, r14
        push 44
        pop rsi
        call grid_part
        mov rdi, rax
        mov rsi, rdx
        push 1
        pop rdx
        call fx_number
        test eax, eax
        mov ecx, 0
        mov dword[rbp - 60], eax
        cmovg ecx, eax
        mov qword[rbp - 48], rcx
        setle r14b
        mov rdi, qword[rbp - 136]
        mov rsi, qword[rbp - 128]
        call grid_trim
        mov rsi, rdx
        mov qword[rbp - 80], rax
        mov qword[rbp - 136], rax
        mov qword[rbp - 128], rdx
        cmp dword[rbp - 72], 0
        je wvf_LBB8_57
        xor ecx, ecx
        push 1
        pop r14
        mov edx, r14d
        cmp dword[rbp - 60], 0
        jle wvf_LBB8_60
        jmp wvf_LBB8_61
wvf_LBB8_58:
        xor edx, edx
        mov rax, qword[rbp - 136]
        mov qword[rbp - 80], rax
        mov rsi, qword[rbp - 128]
        mov eax, 0
        mov qword[rbp - 48], rax
        cmp dword[rbp - 72], 0
        push 1
        pop r14
        je wvf_LBB8_62
wvf_LBB8_60:
        mov dword[rbp - 60], edx
        mov rdi, qword[rbp - 80]
        mov edx, r14d
        mov rbx, rsi
        call fx_number
        mov rsi, rbx
        mov ecx, dword[rbp - 60]
        mov qword[rbp - 48], rax
        test eax, eax
        jle wvf_LBB8_37
wvf_LBB8_61:
        mov rdi, qword[rbp - 48]
        lea r8d, [rdi + r15]
        mov eax, dword[rbp - 164]
        cdq
        idiv r8d
        cmp eax, 2
        cmovl eax, r14d
        mov rdx, qword[rbp - 144]
        cmp eax, edx
        mov ebx, edx
        cmovl ebx, eax
        cmp byte[rbp - 96], 0
        cmovne ebx, eax
        mov rax, qword[rbp - 88]
        cmp eax, edi
        cmovl edi, eax
        mov qword[rbp - 48], rdi
        mov edx, ecx
        jmp wvf_LBB8_62
wvf_LBB8_57:
        xor edx, edx
        mov dl, r14b
wvf_LBB8_62:
        mov qword[rbp - 72], rsi
        mov dword[rbp - 60], edx
        mov r14, qword[rbp - 80]
        mov rdi, r14
        call fx_parse_basis
        mov rsi, qword[rbp - 72]
        mov r10d, eax
        mov qword[rbp - 184], r14
        mov rax, rsi
        sub rax, r14
        xor r14d, r14d
        cmp rax, 3
        jl wvf_LBB8_70
        mov al, byte[rsi - 2]
        and al, -33
        cmp al, 70
        jne wvf_LBB8_70
        mov al, byte[rsi - 1]
        and al, -33
        cmp al, 82
        jne wvf_LBB8_70
        lea rax, [rsi - 2]
        mov qword[rbp - 176], rax
        lea rdi, [rbp - 184]
        push 46
        pop rsi
        mov qword[rbp - 96], r10
        call grid_part
        mov r10, qword[rbp - 96]
        mov rsi, qword[rbp - 72]
        mov rdi, rax
        xor r8d, r8d
        mov eax, 0
        cmp rdi, rdx
        je wvf_LBB8_67
        xor r14d, r14d
        mov rsi, rdx
        xor edx, edx
        call fx_number
        xor r8d, r8d
        mov r10, qword[rbp - 96]
        mov rsi, qword[rbp - 72]
        test eax, eax
        js wvf_LBB8_70
wvf_LBB8_67:
        mov rcx, qword[rbp - 184]
        cmp rcx, qword[rbp - 176]
        jae wvf_LBB8_69
        movzx r8d, byte[rcx]
        add r8d, -48
        cmp r8d, 10
        mov ecx, 0
        cmovae r8d, ecx
wvf_LBB8_69:
        imul r14d, eax, 10
        add r14d, r8d
wvf_LBB8_70:
        cmp r10d, -2
        jg wvf_LBB8_72
        not r10d
        imul r10, qword[rbp - 120]
        mov rax, r10
        xor edx, edx
        push 100
        pop rcx
        div rcx
        mov r10, rax
wvf_LBB8_72:
        cmp r10d, -1
        jne wvf_LBB8_77
        test r14d, r14d
        jne wvf_LBB8_77
        mov rdi, qword[rbp - 80]
        lea rdx, [wvf_L_str_21]
        mov qword[rbp - 96], r10
        call fx_equal
        mov r10, qword[rbp - 96]
        mov rsi, qword[rbp - 72]
        test eax, eax
        jne wvf_LBB8_77
        mov rdi, qword[rbp - 80]
        lea rdx, [wvf_L_str_40]
        call fx_equal
        mov r10, qword[rbp - 96]
        mov rsi, qword[rbp - 72]
        test eax, eax
        jne wvf_LBB8_77
        mov rdi, qword[rbp - 80]
        lea rdx, [wvf_L_str_41]
        call fx_equal
        mov r10, qword[rbp - 96]
        test eax, eax
        je wvf_LBB8_37
wvf_LBB8_77:
        movsxd rax, r12d
        test r10d, r10d
        setns cl
        and cl, byte[rbp - 188]
        movzx r8d, cl
        mov esi, r10d
        not esi
        xor edx, edx
        or esi, r14d
        sete dl
        test r8b, r8b
        mov esi, 0
        mov r9, qword[rbp - 48]
        cmovne esi, r9d
        cmp esi, r10d
        cmovle esi, r10d
        imul rdi, rax, 28
        lea rcx, [rbp - 632]
        add rdi, rcx
        mov rcx, qword[rbp - 112]
        mov r10d, dword[rbp - 60]
wvf_LBB8_78:
        test ebx, ebx
        jle wvf_LBB8_79
        cmp rax, 15
        jg wvf_LBB8_79
        mov dword[rdi], r8d
        mov dword[rdi - 24], esi
        mov dword[rdi - 20], r14d
        mov dword[rdi - 8], edx
        mov dword[rdi - 16], r9d
        and dword[rdi - 12], 0
        dec ebx
        inc rax
        mov dword[rdi - 4], r10d
        add rdi, 28
        jmp wvf_LBB8_78
wvf_LBB8_79:
        mov edx, dword[rbp - 104]
        mov r12d, edx
wvf_LBB8_53:
        mov edx, r12d
        jmp wvf_LBB8_10
wvf_LBB8_51:
        xor ebx, ebx
        mov rdi, r14
        mov rsi, r13
        xor edx, edx
        call fx_number
        test eax, eax
        jle wvf_LBB8_38
        mov r13d, eax
        mov rax, qword[rbp - 160]
        mov rcx, qword[rbp - 152]
        mov qword[rbp - 200], rcx
        mov qword[rbp - 208], rax
        mov rdi, qword[rbp - 136]
        mov rsi, qword[rbp - 128]
        call grid_trim
        mov qword[rbp - 160], rax
        mov qword[rbp - 152], rdx
        mov eax, r12d
        mov rcx, qword[rbp - 112]
        jmp wvf_LBB8_53
wvf_LBB8_5:
        xor ebx, ebx
        test r15d, r15d
        mov rax, r14
        mov r14d, 0
        cmovg r14d, r15d
        lea r15, [rax + 4]
        xor r11d, r11d
        xor esi, esi
        xor edi, edi
        mov qword[rbp - 48], r14
wvf_LBB8_6:
        mov r8d, r11d
        cmp r14, rbx
        je wvf_LBB8_7
        and dword[r15 + 40], 0
        and qword[r15 + 44], 0
        mov eax, dword[r15]
        cmp eax, -2
        jg wvf_LBB8_203
        not eax
        imul rax, qword[rbp - 120]
        xor edx, edx
        push 100
        pop r9
        div r9
        mov dword[r15], eax
wvf_LBB8_203:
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
        mov r12, qword[rbp - 88]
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
        jne wvf_LBB8_206
        cmp dword[r15 + 24], 0
        je wvf_LBB8_206
        cmp r10d, 17
        push 16
        pop rax
        cmovl r10d, eax
        mov rax, qword[rbp - 88]
        cmp eax, r10d
        cmovl r10d, eax
        mov dword[r15 + 32], r10d
        mov edx, r10d
wvf_LBB8_206:
        cmp edx, r9d
        mov r12d, r9d
        cmovg r12d, edx
        cmp dword[r15 + 28], 0
        cmovne r12d, r9d
        mov eax, dword[r15 + 16]
        add eax, dword[r15 + 12]
        add r12d, eax
        cmp rbx, r8
        jbe wvf_LBB8_212
        mov r14d, r13d
        mov r9d, dword[rcx + 16]
        lea r10d, [r12 + rdi]
        add r10d, r9d
        mov r13, qword[rbp - 88]
        cmp r10d, r13d
        jg wvf_LBB8_210
        cmp dword[rcx + 4], 0
        je wvf_LBB8_211
        add edx, esi
        add eax, r9d
        add eax, edx
        mov r13, qword[rbp - 88]
        cmp eax, r13d
        jle wvf_LBB8_211
wvf_LBB8_210:
        imul rdi, r8, 104
        add rdi, qword[rbp - 56]
        mov esi, ebx
        sub esi, r11d
        mov edx, r13d
        call fx_line
        mov rcx, qword[rbp - 112]
        xor esi, esi
        mov r8, rbx
        mov r11d, ebx
        xor edi, edi
wvf_LBB8_211:
        mov r13d, r14d
        mov r14, qword[rbp - 48]
wvf_LBB8_212:
        cmp rbx, r8
        jbe wvf_LBB8_214
        add esi, dword[rcx + 16]
wvf_LBB8_214:
        add esi, dword[r15 + 32]
        add esi, dword[r15 + 12]
        add esi, dword[r15 + 16]
        xor eax, eax
        cmp rbx, r8
        jbe wvf_LBB8_216
        mov eax, dword[rcx + 16]
wvf_LBB8_216:
        add edi, r12d
        add edi, eax
        inc rbx
        add r15, 104
        jmp wvf_LBB8_6
wvf_LBB8_7:
        mov r15, qword[rbp - 144]
        mov esi, r15d
        sub esi, r11d
        jle wvf_LBB8_8
        imul rdi, r8, 104
        mov r14, qword[rbp - 56]
        add rdi, r14
        mov rdx, qword[rbp - 88]
        call fx_line
        jmp wvf_LBB8_218
wvf_LBB8_16:
        xor r12d, r12d
wvf_LBB8_39:
        mov rdi, qword[rcx + 56]
        test rdi, rdi
        mov r13, qword[rbp - 88]
        je wvf_LBB8_117
        mov r14, qword[rcx + 64]
        xor eax, eax
        mov rcx, qword[rbp - 144]
        test ecx, ecx
        mov edx, 0
        cmovg edx, ecx
        mov qword[rbp - 120], rdx
        imul rbx, rdx, 104
        mov rcx, qword[rbp - 56]
wvf_LBB8_41:
        cmp rbx, rax
        je wvf_LBB8_42
        or dword[rcx + rax + 88], -1
        add rax, 104
        jmp wvf_LBB8_41
wvf_LBB8_42:
        mov qword[rbp - 80], 0
        mov qword[rbp - 104], 0
wvf_LBB8_43:
        cmp rdi, r14
        jae wvf_LBB8_45
        cmp dword[rbp - 104], 96
        jae wvf_LBB8_45
        mov rsi, r14
        call grid_trim
        cmp rax, rdx
        je wvf_LBB8_45
        mov r14, rdx
        movzx ecx, byte[rax]
        cmp ecx, 39
        je wvf_LBB8_86
        cmp ecx, 34
        jne wvf_LBB8_199
wvf_LBB8_86:
        inc rax
        mov qword[rbp - 184], rax
        mov rdx, rax
wvf_LBB8_87:
        cmp rdx, r14
        jae wvf_LBB8_90
        cmp byte[rdx], cl
        je wvf_LBB8_90
        inc rdx
        jmp wvf_LBB8_87
wvf_LBB8_90:
        cmp rdx, r14
        je wvf_LBB8_199
        lea rcx, [rdx + 1]
        mov qword[rbp - 72], rcx
        mov qword[rbp - 176], rdx
        mov rcx, qword[rbp - 104]
        inc ecx
        mov dword[rbp - 48], ecx
        xor r13d, r13d
wvf_LBB8_92:
        cmp rax, rdx
        jae wvf_LBB8_111
        lea rdi, [rbp - 184]
        call fx_next
        cmp rax, rdx
        je wvf_LBB8_111
        cmp r13d, 16
        je wvf_LBB8_199
        cmp byte[rax], 46
        jne wvf_LBB8_98
        inc r13d
        mov ecx, r13d
wvf_LBB8_97:
        mov rax, qword[rbp - 184]
        mov rdx, qword[rbp - 176]
        mov r13d, ecx
        jmp wvf_LBB8_92
wvf_LBB8_98:
        sub rdx, rax
        lea ecx, [r13 + 1]
        xor esi, esi
wvf_LBB8_99:
        cmp rsi, qword[rbp - 120]
        je wvf_LBB8_97
        imul rdi, rsi, 104
        mov r8, qword[rbp - 56]
        mov r8, qword[r8 + rdi + 64]
        test r8, r8
        je wvf_LBB8_110
        add rdi, qword[rbp - 56]
        mov r9, qword[rdi + 72]
        mov r10, r9
        sub r10, r8
        cmp r10, rdx
        jne wvf_LBB8_110
        mov r10, rax
wvf_LBB8_103:
        cmp r8, r9
        jae wvf_LBB8_105
        mov r11b, byte[r8]
        inc r8
        cmp r11b, byte[r10]
        lea r10, [r10 + 1]
        je wvf_LBB8_103
        jmp wvf_LBB8_110
wvf_LBB8_105:
        mov r8d, dword[rdi + 88]
        test r8d, r8d
        js wvf_LBB8_107
        mov r9d, dword[rdi + 80]
        jmp wvf_LBB8_108
wvf_LBB8_107:
        mov r8, qword[rbp - 104]
        mov dword[rdi + 88], r8d
        mov dword[rdi + 80], r13d
        mov r9d, r13d
wvf_LBB8_108:
        cmp r13d, r9d
        jl wvf_LBB8_199
        mov r10d, ecx
        sub r10d, r9d
        mov dword[rdi + 84], r10d
        mov r9d, dword[rbp - 48]
        sub r9d, r8d
        mov dword[rdi + 92], r9d
wvf_LBB8_110:
        inc rsi
        jmp wvf_LBB8_99
wvf_LBB8_111:
        cmp dword[rbp - 104], 0
        sete al
        cmp r13d, dword[rbp - 80]
        sete cl
        or cl, al
        cmp cl, 1
        jne wvf_LBB8_199
        mov qword[rbp - 80], r13
        mov eax, dword[rbp - 48]
        mov qword[rbp - 104], rax
        mov r13, qword[rbp - 88]
        mov rdi, qword[rbp - 72]
        jmp wvf_LBB8_43
wvf_LBB8_8:
        mov r14, qword[rbp - 56]
        jmp wvf_LBB8_218
wvf_LBB8_117:
        test r12d, r12d
        je wvf_LBB8_199
        xor eax, eax
        mov rcx, qword[rbp - 144]
        test ecx, ecx
        mov edx, 0
        cmovg edx, ecx
        mov qword[rbp - 120], rdx
        imul rcx, rdx, 104
        xor esi, esi
        mov r14, qword[rbp - 56]
wvf_LBB8_119:
        cmp rcx, rax
        je wvf_LBB8_120
        mov edx, dword[r14 + rax + 96]
        test edx, edx
        je wvf_LBB8_130
        add edx, dword[r14 + rax + 16]
        add edx, dword[r14 + rax + 20]
        add edx, dword[r14 + rax + 12]
        cmp esi, edx
        cmovle esi, edx
wvf_LBB8_130:
        add rax, 104
        jmp wvf_LBB8_119
wvf_LBB8_199:
        xor r13d, r13d
        mov r14, qword[rbp - 56]
wvf_LBB8_200:
        mov r15, qword[rbp - 144]
wvf_LBB8_218:
        cmp dword[rbp - 192], 0
        setne al
        test r13d, r13d
        sete cl
        or cl, al
        jne wvf_LBB8_226
        xor eax, eax
        test r15d, r15d
        mov ebx, 0
        cmovg ebx, r15d
        mov rsi, qword[rbp - 112]
        cmp dword[rsi], 2
        je wvf_LBB8_223
        imul rcx, rbx, 104
        xor edx, edx
wvf_LBB8_221:
        cmp rcx, rdx
        je wvf_LBB8_222
        mov dword[r14 + rdx + 88], eax
        mov dword[r14 + rdx + 92], 1
        add eax, dword[r14 + rdx + 44]
        add rdx, 104
        jmp wvf_LBB8_221
wvf_LBB8_222:
        mov dword[rsi], 2
wvf_LBB8_223:
        push 1
        pop rdx
        mov rdi, r14
        mov esi, r15d
        call fx_sort
        dec r15d
        imul rax, rbx, 104
        imul rcx, r15, 104
        xor edx, edx
wvf_LBB8_224:
        cmp rax, rdx
        je wvf_LBB8_226
        xor esi, esi
        cmp rcx, rdx
        sete sil
        mov dword[r14 + rdx + 44], esi
        add rdx, 104
        jmp wvf_LBB8_224
wvf_LBB8_226:
        mov eax, r13d
        add rsp, 616
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
wvf_LBB8_120:
        xor eax, eax
        test r12d, r12d
        mov edx, 0
        cmovg edx, r12d
        imul rdx, rdx, 28
wvf_LBB8_121:
        cmp rdx, rax
        je wvf_LBB8_122
        mov edi, dword[rbp + rax - 652]
        test edi, edi
        cmove esi, edi
        add rax, 28
        jmp wvf_LBB8_121
wvf_LBB8_122:
        test esi, esi
        je wvf_LBB8_124
        add esi, r15d
        mov eax, dword[rbp - 164]
        cdq
        idiv esi
        cmp eax, 2
        push 1
        pop rdx
        cmovge edx, eax
        cmp r12d, edx
        cmovl edx, r12d
        mov r12d, edx
wvf_LBB8_124:
        xor eax, eax
        push 1
        pop rdx
        xor esi, esi
        xor r8d, r8d
wvf_LBB8_125:
        cmp rcx, rax
        je wvf_LBB8_139
        mov r10d, dword[r14 + rax + 80]
        mov edi, dword[r14 + rax + 84]
        cmp r12d, edi
        cmovl edi, r12d
        cmp edi, 2
        cmovl edi, edx
        test r10d, r10d
        jle wvf_LBB8_132
        cmp r12d, r10d
        cmovl r10d, r12d
        lea r9d, [r10 - 1]
        cmp r10d, r8d
        setle r10b
        jmp wvf_LBB8_134
wvf_LBB8_132:
        lea r10d, [rdi + r8]
        xor r9d, r9d
        cmp r10d, r12d
        setg r10b
        jg wvf_LBB8_134
        mov r9d, r8d
wvf_LBB8_134:
        mov dword[r14 + rax + 80], r9d
        mov r8d, r12d
        sub r8d, r9d
        cmp edi, r8d
        jl wvf_LBB8_136
        mov edi, r8d
wvf_LBB8_136:
        movzx r8d, r10b
        add esi, r8d
        mov dword[r14 + rax + 84], edi
        mov dword[r14 + rax + 88], esi
        mov dword[r14 + rax + 92], 1
        add r9d, edi
        xor r8d, r8d
        xor edi, edi
        cmp r9d, r12d
        setge r10b
        jge wvf_LBB8_138
        mov r8d, r9d
wvf_LBB8_138:
        mov dil, r10b
        add esi, edi
        add rax, 104
        jmp wvf_LBB8_125
wvf_LBB8_45:
        add rbx, 104
        xor eax, eax
        mov r14, qword[rbp - 56]
wvf_LBB8_46:
        lea rcx, [rax + 104]
        cmp rbx, rcx
        je wvf_LBB8_113
        cmp dword[r14 + rax + 88], 0
        mov rax, rcx
        jns wvf_LBB8_46
        jmp wvf_LBB8_48
wvf_LBB8_33:
        mov ebx, r12d
        jmp wvf_LBB8_38
wvf_LBB8_37:
        xor ebx, ebx
wvf_LBB8_38:
        mov r12d, ebx
        mov rcx, qword[rbp - 112]
        jmp wvf_LBB8_39
wvf_LBB8_113:
        mov rax, qword[rbp - 80]
        test eax, eax
        je wvf_LBB8_48
        movsxd r12, r12d
        cdqe
        imul rcx, r12, 28
        lea rdx, [rbp - 656]
        add rcx, rdx
        add rcx, 24
wvf_LBB8_115:
        cmp r12, rax
        jge wvf_LBB8_139
        and dword[rcx], 0
        and qword[rcx - 16], 0
        and qword[rcx - 24], 0
        inc r12
        mov qword[rcx - 8], 1
        add rcx, 28
        jmp wvf_LBB8_115
wvf_LBB8_139:
        imul rax, qword[rbp - 120], 104
        xor ecx, ecx
wvf_LBB8_140:
        cmp rax, rcx
        je wvf_LBB8_141
        cmp dword[r14 + rcx + 84], 1
        jne wvf_LBB8_163
        movsxd rdx, dword[r14 + rcx + 80]
        imul rdx, rdx, 28
        add rdx, rbp
        add rdx, -656
        mov esi, dword[r14 + rcx + 16]
        add esi, dword[r14 + rcx + 12]
        add esi, dword[r14 + rcx + 20]
        cmp dword[rdx + 24], 0
        jne wvf_LBB8_160
        cmp dword[rdx + 20], 0
        jne wvf_LBB8_160
        cmp dword[r14 + rcx + 100], 0
        jne wvf_LBB8_160
        mov edi, dword[rdx + 8]
        mov r8d, dword[r14 + rcx + 8]
        add r8d, esi
        cmp edi, r8d
        cmovg r8d, edi
        mov dword[rdx + 8], r8d
wvf_LBB8_160:
        mov r8d, dword[rdx + 8]
        mov edi, dword[rdx + 12]
        add esi, dword[r14 + rcx + 4]
        cmp esi, r8d
        cmovle esi, r8d
        cmp edi, esi
        jg wvf_LBB8_162
        mov edi, esi
wvf_LBB8_162:
        mov dword[rdx + 12], edi
wvf_LBB8_163:
        add rcx, 104
        jmp wvf_LBB8_140
wvf_LBB8_141:
        lea eax, [r12 - 1]
        imul eax, r15d
        sub r13d, eax
        xor eax, eax
        test r12d, r12d
        mov ecx, 0
        cmovg ecx, r12d
        imul rcx, rcx, 28
        xor esi, esi
        xor edi, edi
        xor r8d, r8d
        xor r9d, r9d
wvf_LBB8_142:
        cmp rcx, rax
        je wvf_LBB8_143
        cmp dword[rbp + rax - 640], 0
        je wvf_LBB8_166
        inc edi
        mov edx, dword[rbp + rax - 644]
        mov dword[rbp + rax - 656], edx
        add r8d, edx
        sub r8d, dword[rbp + rax - 648]
wvf_LBB8_166:
        mov edx, dword[rbp + rax - 652]
        test edx, edx
        je wvf_LBB8_168
        add r9d, dword[rbp + rax - 648]
wvf_LBB8_168:
        sub r13d, dword[rbp + rax - 656]
        add esi, edx
        add rax, 28
        jmp wvf_LBB8_142
wvf_LBB8_143:
        mov qword[rbp - 48], rdi
        mov qword[rbp - 88], rcx
        movsxd r10, r12d
        lea rax, [rbp - 656]
        xor edx, edx
wvf_LBB8_144:
        cmp rdx, r10
        jge wvf_LBB8_146
        mov r11d, r9d
        sub r11d, r13d
        jle wvf_LBB8_146
        cmp dword[rax + 24], 0
        je wvf_LBB8_171
        mov ebx, dword[rax]
        mov r14d, ebx
        sub r14d, dword[rax + 8]
        cmp r11d, r14d
        cmovl r14d, r11d
        sub ebx, r14d
        mov dword[rax], ebx
        add r13d, r14d
        mov r14, qword[rbp - 56]
wvf_LBB8_171:
        inc rdx
        add rax, 28
        jmp wvf_LBB8_144
wvf_LBB8_146:
        sub r9d, r13d
        cmp r8d, r9d
        cmovl r9d, r8d
        lea r11, [rbp - 656]
        xor ebx, ebx
wvf_LBB8_147:
        cmp rbx, r10
        jge wvf_LBB8_150
        test r9d, r9d
        jle wvf_LBB8_150
        test r8d, r8d
        je wvf_LBB8_150
        cmp dword[r11 + 16], 0
        je wvf_LBB8_174
        movsxd r14, dword[r11]
        movsxd rax, dword[r11 + 8]
        mov rdi, r13
        mov r13, r14
        sub r13, rax
        mov eax, r9d
        imul rax, r13
        movsxd rcx, r8d
        cqo
        idiv rcx
        sub r14d, eax
        mov dword[r11], r14d
        mov r14, qword[rbp - 56]
        add edi, eax
        sub r9d, eax
        sub r8d, r13d
        mov r13, rdi
wvf_LBB8_174:
        inc rbx
        add r11, 28
        jmp wvf_LBB8_147
wvf_LBB8_150:
        test esi, esi
        je wvf_LBB8_151
wvf_LBB8_154:
        lea rax, [rbp - 648]
wvf_LBB8_193:
        movsxd rdi, r13d
        movsxd r8, esi
        xor r9d, r9d
        mov rdx, rax
wvf_LBB8_178:
        cmp r9d, r12d
        jge wvf_LBB8_180
        test esi, esi
        je wvf_LBB8_180
        movsxd r10, dword[rdx - 4]
        test r10, r10
        je wvf_LBB8_191
        mov rcx, r10
        imul rcx, rdi
        movsxd r11, dword[rdx]
        mov rbx, r11
        imul rbx, r8
        cmp rcx, rbx
        jl wvf_LBB8_192
wvf_LBB8_191:
        inc r9d
        add rdx, 28
        jmp wvf_LBB8_178
wvf_LBB8_192:
        mov dword[rdx - 8], r11d
        sub r13d, r11d
        sub esi, r10d
        and dword[rdx - 4], 0
        jmp wvf_LBB8_193
wvf_LBB8_180:
        xor edi, edi
        mov rcx, qword[rbp - 88]
wvf_LBB8_181:
        cmp rcx, rdi
        je wvf_LBB8_182
        movsxd r8, dword[rbp + rdi - 652]
        test r8, r8
        je wvf_LBB8_196
        movsxd r13, r13d
        mov rax, r8
        imul rax, r13
        movsxd rsi, esi
        cqo
        idiv rsi
        mov dword[rbp + rdi - 656], eax
        sub r13d, eax
        sub esi, r8d
wvf_LBB8_196:
        add rdi, 28
        jmp wvf_LBB8_181
wvf_LBB8_182:
        mov eax, r15d
        neg eax
        mov rcx, qword[rbp - 144]
        dec ecx
        xor edx, edx
        push 1
        pop r13
        xor esi, esi
wvf_LBB8_183:
        cmp rsi, qword[rbp - 120]
        je wvf_LBB8_200
        imul r8, rsi, 104
        lea rdi, [r14 + r8]
        movsxd r9, dword[r14 + r8 + 80]
        xor r10d, r10d
        test r9d, r9d
        mov r8d, 0
        cmovg r8d, r9d
        imul r11, r8, 28
        xor r8d, r8d
wvf_LBB8_185:
        cmp r11, r10
        je wvf_LBB8_186
        add r8d, r15d
        add r8d, dword[rbp + r10 - 656]
        add r10, 28
        jmp wvf_LBB8_185
wvf_LBB8_186:
        mov r11d, dword[rdi + 84]
        test r11d, r11d
        cmovle r11d, edx
        imul r9, r9, 28
        lea r10, [r9 + rbp]
        add r10, -656
        imul r11, r11, 28
        xor ebx, ebx
        mov r9d, eax
wvf_LBB8_187:
        cmp r11, rbx
        je wvf_LBB8_188
        add r9d, r15d
        add r9d, dword[r10 + rbx]
        add rbx, 28
        jmp wvf_LBB8_187
wvf_LBB8_188:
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
        jmp wvf_LBB8_183
wvf_LBB8_151:
        lea r8, [rbp - 656]
        xor r9d, r9d
        mov rcx, qword[rbp - 48]
wvf_LBB8_152:
        cmp r9, r10
        jge wvf_LBB8_154
        test r13d, r13d
        jle wvf_LBB8_154
        cmp dword[r8 + 16], 0
        je wvf_LBB8_177
        mov eax, r13d
        cdq
        idiv ecx
        add dword[r8], eax
        dec ecx
        sub r13d, eax
wvf_LBB8_177:
        inc r9
        add r8, 28
        jmp wvf_LBB8_152
wvf_LBB8_48:
        xor r13d, r13d
        jmp wvf_LBB8_200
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
