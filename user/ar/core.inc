; Generated native x86-64 assembly.
        align 16
ar_LCPI0_0:
        db 16 dup 0
tool_main:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 232
        push 1
        pop r12
        xor eax, eax
        test rdi, rdi
        je ar_LBB0_24
        lea rcx, [arguments]
        lea rdx, [paths]
        xor esi, esi
ar_LBB0_2:
        mov r10b, byte[rdi]
        test r10b, r10b
        je ar_LBB0_23
        lea r8, [rcx + rsi]
        jmp ar_LBB0_5
ar_LBB0_4:
        mov r10b, byte[rdi + 1]
        inc rdi
ar_LBB0_5:
        cmp r10b, 9
        je ar_LBB0_4
        movzx r9d, r10b
        cmp r9d, 32
        je ar_LBB0_4
        test r9d, r9d
        je ar_LBB0_23
        xor r11d, r11d
        mov r9, rsi
ar_LBB0_9:
        test r10b, r10b
        je ar_LBB0_20
        test r11d, r11d
        je ar_LBB0_12
        cmp r10b, 34
        jne ar_LBB0_15
        jmp ar_LBB0_18
ar_LBB0_12:
        cmp r10b, 34
        je ar_LBB0_18
        movzx ebx, r10b
        cmp ebx, 9
        je ar_LBB0_20
        cmp ebx, 32
        je ar_LBB0_20
ar_LBB0_15:
        cmp r10b, 32
        jb ar_LBB0_38
        cmp r9, 4094
        jg ar_LBB0_38
        mov byte[r9 + rcx], r10b
        inc r9
        jmp ar_LBB0_19
ar_LBB0_18:
        xor r10d, r10d
        test r11d, r11d
        sete r10b
        mov r11d, r10d
ar_LBB0_19:
        mov r10b, byte[rdi + 1]
        inc rdi
        jmp ar_LBB0_9
ar_LBB0_20:
        test r11d, r11d
        jne ar_LBB0_38
        cmp r9, rsi
        je ar_LBB0_38
        mov byte[r9 + rcx], 0
        inc r9
        mov qword[rdx + 8*rax], r8
        inc rax
        mov rsi, r9
        jmp ar_LBB0_2
ar_LBB0_23:
        test eax, eax
        js ar_LBB0_38
ar_LBB0_24:
        mov r14d, eax
        lea rax, [8*r14]
        xor ecx, ecx
        lea rsi, [paths]
        lea r15, [expand_args.original]
ar_LBB0_25:
        cmp rax, rcx
        je ar_LBB0_27
        mov rdx, qword[rcx + rsi]
        mov qword[rcx + r15], rdx
        add rcx, 8
        jmp ar_LBB0_25
ar_LBB0_27:
        mov rbx, r14
        neg rbx
        push -1
        pop r13
ar_LBB0_28:
        lea rax, [rbx + r13]
        cmp rax, -1
        je ar_LBB0_30
        mov rdi, qword[r15]
        xor esi, esi
        call expand_arg
        inc r13
        add r15, 8
        test eax, eax
        je ar_LBB0_28
        jmp ar_LBB0_31
ar_LBB0_30:
        mov r13, r14
ar_LBB0_31:
        cmp r13, r14
        jb ar_LBB0_33
        mov ebx, dword[arg_count]
        jmp ar_LBB0_34
ar_LBB0_33:
        push -1
        pop rbx
ar_LBB0_34:
        test ebx, ebx
        js ar_LBB0_42
        je ar_LBB0_38
        mov r14, qword[paths]
        lea rsi, [ar_L_str]
        mov rdi, r14
        call same
        test eax, eax
        je ar_LBB0_39
        call usage
        jmp ar_LBB0_41
ar_LBB0_38:
        call usage
        jmp ar_LBB0_42
ar_LBB0_39:
        lea rsi, [ar_L_str_1]
        mov rdi, r14
        call same
        test eax, eax
        je ar_LBB0_43
        lea rdi, [ar_L_str_2]
        call print
ar_LBB0_41:
        xor r12d, r12d
ar_LBB0_42:
        mov eax, r12d
        add rsp, 232
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ar_LBB0_43:
        mov qword[rbp - 48], r14
        mov dword[rbp - 96], ebx
        mov eax, ebx
        mov qword[rbp - 176], rax
        mov rcx, rax
        neg rcx
        push 1
        pop rax
        xor r8d, r8d
        xor edx, edx
        mov qword[rbp - 128], rdx
        mov dword[rbp - 140], 0
        mov dword[rbp - 100], eax
        mov dword[rbp - 64], 0
        xor eax, eax
        mov qword[rbp - 80], rax
        xor eax, eax
        mov qword[rbp - 136], rax
        mov dword[rbp - 84], 0
        mov dword[rbp - 72], 0
        xor r11d, r11d
        mov dword[rbp - 112], 0
        mov qword[rbp - 184], rcx
ar_LBB0_44:
        lea r15, [rcx + r8]
        lea rax, [8*r8]
        mov qword[rbp - 120], rax
        xor ebx, ebx
        mov ecx, r11d
ar_LBB0_45:
        mov r12d, ecx
        mov rax, r15
        add rax, rbx
        je ar_LBB0_91
        mov rax, r8
        mov r13, qword[rbp - 48]
        add rax, rbx
        je ar_LBB0_49
        mov rax, qword[rbp - 120]
        lea rax, [rax + 8*rbx]
        lea rcx, [paths]
        mov r13, qword[rcx + rax]
        cmp byte[r13], 45
        jne ar_LBB0_90
        cmp byte[r13 + 1], 0
        je ar_LBB0_90
ar_LBB0_49:
        mov r14d, r12d
        mov r12, r8
        mov rdi, r13
        lea rsi, [ar_L_str_3]
        call same
        test eax, eax
        jne ar_LBB0_92
        mov rdi, r13
        lea rsi, [ar_L_str_4]
        call same
        inc rbx
        push 1
        pop rcx
        test eax, eax
        mov r8, r12
        jne ar_LBB0_45
        xor eax, eax
        cmp byte[r13], 45
        sete al
        add rax, r13
        add r8, rbx
        mov rcx, qword[rbp - 128]
        mov ecx, ecx
        add rcx, rbx
        mov qword[rbp - 128], rcx
        mov esi, dword[rbp - 100]
        mov edi, dword[rbp - 64]
        mov r9, qword[rbp - 136]
        mov r10d, dword[rbp - 140]
        mov r11d, r14d
        mov ebx, dword[rbp - 84]
        mov r14, qword[rbp - 80]
        mov r15d, dword[rbp - 72]
        mov r12d, dword[rbp - 112]
        push 1
        pop r13
ar_LBB0_52:
        movzx ecx, byte[rax]
        cmp ecx, 68
        je ar_LBB0_70
        cmp ecx, 80
        je ar_LBB0_72
        cmp ecx, 83
        je ar_LBB0_67
        cmp ecx, 84
        je ar_LBB0_68
        cmp ecx, 85
        je ar_LBB0_74
        cmp ecx, 99
        je ar_LBB0_66
        cmp ecx, 111
        je ar_LBB0_69
        cmp ecx, 115
        je ar_LBB0_73
        cmp ecx, 117
        je ar_LBB0_75
        cmp ecx, 118
        je ar_LBB0_71
        test ecx, ecx
        je ar_LBB0_89
        cmp cl, 77
        jne ar_LBB0_77
        test r15d, r15d
        jne ar_LBB0_77
        mov r15d, r13d
        jmp ar_LBB0_76
ar_LBB0_66:
        mov r10d, r13d
        jmp ar_LBB0_76
ar_LBB0_67:
        xor esi, esi
        jmp ar_LBB0_76
ar_LBB0_68:
        mov r11d, r13d
        jmp ar_LBB0_76
ar_LBB0_69:
        mov byte[preserve_dates], 1
        jmp ar_LBB0_76
ar_LBB0_70:
        push -1
        pop r12
        jmp ar_LBB0_76
ar_LBB0_71:
        mov dword[verbose], 1
        jmp ar_LBB0_76
ar_LBB0_72:
        mov byte[full_path], 1
        jmp ar_LBB0_76
ar_LBB0_73:
        mov edi, r13d
        jmp ar_LBB0_76
ar_LBB0_74:
        mov r12d, r13d
        jmp ar_LBB0_76
ar_LBB0_75:
        mov byte[newer_only], 1
ar_LBB0_76:
        inc rax
        jmp ar_LBB0_52
ar_LBB0_77:
        cmp cl, 78
        jne ar_LBB0_80
        test ebx, ebx
        jne ar_LBB0_80
        mov ebx, r13d
        jmp ar_LBB0_76
ar_LBB0_80:
        lea edx, [rcx - 97]
        cmp dl, 2
        jae ar_LBB0_83
        test r9b, r9b
        jne ar_LBB0_86
        mov r9d, ecx
        jmp ar_LBB0_76
ar_LBB0_83:
        cmp cl, 105
        jne ar_LBB0_86
        test r9b, r9b
        jne ar_LBB0_86
        mov r9b, 105
        jmp ar_LBB0_76
ar_LBB0_86:
        test r14b, r14b
        jne ar_LBB0_130
        mov edx, ecx
        add edx, -100
        cmp edx, 20
        ja ar_LBB0_130
        mov r14d, 1143297
        bt r14d, edx
        mov r14d, ecx
        jb ar_LBB0_76
        jmp ar_LBB0_130
ar_LBB0_89:
        mov dword[rbp - 112], r12d
        mov dword[rbp - 72], r15d
        mov qword[rbp - 80], r14
        mov dword[rbp - 84], ebx
        mov dword[rbp - 140], r10d
        mov qword[rbp - 136], r9
        mov dword[rbp - 64], edi
        mov dword[rbp - 100], esi
        mov rcx, qword[rbp - 184]
        jmp ar_LBB0_44
ar_LBB0_90:
        add r8d, ebx
        mov r15d, dword[rbp - 96]
        jmp ar_LBB0_93
ar_LBB0_91:
        mov r15d, dword[rbp - 96]
        mov r8d, r15d
        jmp ar_LBB0_93
ar_LBB0_92:
        mov rax, qword[rbp - 128]
        lea r8d, [rax + rbx]
        inc r8d
        mov r15d, dword[rbp - 96]
        mov r12d, r14d
ar_LBB0_93:
        mov al, byte[newer_only]
        cmp al, 1
        mov edx, dword[rbp - 64]
        mov rsi, qword[rbp - 80]
        mov ecx, dword[rbp - 112]
        jne ar_LBB0_96
        cmp sil, 114
        jne ar_LBB0_112
        test ecx, ecx
        js ar_LBB0_112
ar_LBB0_96:
        cmp byte[preserve_dates], 1
        jne ar_LBB0_99
        cmp sil, 120
        je ar_LBB0_99
        lea rdi, [ar_L_str_6]
        jmp ar_LBB0_113
ar_LBB0_99:
        test ecx, ecx
        setg cl
        or cl, al
        movzx eax, cl
        mov dword[real_dates], eax
        movsxd rax, r8d
        cmp dword[rbp - 72], 0
        je ar_LBB0_115
        test cl, cl
        jne ar_LBB0_130
        test sil, sil
        jne ar_LBB0_130
        test edx, edx
        jne ar_LBB0_130
        cmp dword[rbp - 100], 0
        je ar_LBB0_130
        cmp dword[rbp - 84], 0
        jne ar_LBB0_130
        cmp byte[rbp - 136], 0
        jne ar_LBB0_130
        cmp dword[rbp - 140], 0
        jne ar_LBB0_130
        test r12d, r12d
        jne ar_LBB0_130
        test byte[full_path], 1
        jne ar_LBB0_130
        cmp r8d, r15d
        jge ar_LBB0_128
        mov r14, r8
        lea rbx, [paths]
        mov rdi, qword[rbx + 8*rax]
        lea rsi, [ar_L_str_7]
        call same
        mov r8, r14
        test eax, eax
        je ar_LBB0_129
        inc r8d
        cmp r8d, r15d
        jne ar_LBB0_129
        jmp ar_LBB0_130
ar_LBB0_112:
        lea rdi, [ar_L_str_5]
ar_LBB0_113:
        xor esi, esi
ar_LBB0_114:
        call error
        jmp ar_LBB0_131
ar_LBB0_115:
        test edx, edx
        movzx edx, sil
        push 115
        pop r13
        cmove r13d, edx
        setne cl
        test sil, sil
        cmovne r13d, edx
        cmp dword[rbp - 100], 0
        sete dl
        test r13b, r13b
        je ar_LBB0_130
        cmp r8d, r15d
        jge ar_LBB0_130
        and dl, cl
        jne ar_LBB0_130
        lea ebx, [r8 + 1]
        cmp r13b, 115
        jne ar_LBB0_120
        cmp ebx, r15d
        jne ar_LBB0_130
ar_LBB0_120:
        movzx edx, r13b
        cmp byte[rbp - 136], 0
        je ar_LBB0_387
        cmp r13b, 114
        je ar_LBB0_123
        cmp edx, 109
        jne ar_LBB0_130
ar_LBB0_123:
        add r8d, 2
        cmp r8d, r15d
        jge ar_LBB0_130
        mov qword[rbp - 120], rdx
        lea rcx, [paths]
        mov r14, qword[rcx + 8*rax]
        cmp byte[full_path], 0
        jne ar_LBB0_126
        mov rdi, r14
        call base
        mov r14, rax
ar_LBB0_126:
        mov rdi, r14
        call length
        push 1
        pop rdx
        mov qword[rbp - 48], r14
        mov rdi, r14
        mov esi, eax
        mov r14d, edx
        call valid_member
        test eax, eax
        je ar_LBB0_413
        mov r8d, ebx
        mov rcx, qword[rbp - 48]
        mov rdx, qword[rbp - 120]
        jmp ar_LBB0_388
ar_LBB0_128:
        lea rbx, [paths]
ar_LBB0_129:
        lea eax, [r8 + 1]
        cmp eax, r15d
        jge ar_LBB0_132
ar_LBB0_130:
        call usage
ar_LBB0_131:
        push 1
        pop r12
        jmp ar_LBB0_42
ar_LBB0_132:
        cmp r8d, r15d
        jge ar_LBB0_135
        movsxd rax, r8d
        mov rax, qword[rbx + 8*rax]
        test rax, rax
        je ar_LBB0_135
        xor ebx, ebx
        cmp byte[rax], 60
        sete bl
        add rbx, rax
        lea rsi, [ar_L_str_8]
        mov rdi, rbx
        call same
        test eax, eax
        je ar_LBB0_410
ar_LBB0_135:
        and qword[rbp - 168], 0
        and dword[rbp - 156], 0
        lea rdi, [ar_L_str_30]
        call print
ar_LBB0_136:
        mov edi, 67108864
        call sparse
        mov qword[storage], rax
        test rax, rax
        je ar_LBB0_396
        xor eax, eax
        mov qword[rbp - 120], rax
        push 1
        pop r13
        mov rbx, qword[rbp - 168]
        lea r8, [mri_left]
        lea r9, [mri_right]
        mov rax, rbx
        mov qword[rbp - 64], rbx
        mov dword[rbp - 48], r13d
        xor r12d, r12d
        xor r15d, r15d
        xor r10d, r10d
ar_LBB0_138:
        mov byte[rbp - 49], 0
        mov r14d, r15d
        test rbx, rbx
        je ar_LBB0_141
        xor r13d, r13d
        cmp r10d, dword[rbp - 156]
        jne ar_LBB0_145
        xor eax, eax
        mov qword[rbp - 120], rax
        jmp ar_LBB0_151
ar_LBB0_141:
        mov r13d, r10d
        lea rdi, [rbp - 49]
        call ar_read
        test rax, rax
        js ar_LBB0_483
        sete cl
        movzx eax, byte[rbp - 49]
        cmp eax, 26
        sete dl
        cmp eax, 4
        sete sil
        cmp eax, 8
        je ar_LBB0_203
        cmp eax, 27
        lea r8, [mri_left]
        lea r9, [mri_right]
        je ar_LBB0_41
        mov r10d, r13d
        or cl, sil
        or dl, cl
        movzx ecx, dl
        jmp ar_LBB0_146
ar_LBB0_145:
        mov eax, r10d
        inc r10d
        mov al, byte[rbx + rax]
        mov byte[rbp - 49], al
        xor ecx, ecx
ar_LBB0_146:
        cmp dword[rbp - 120], 0
        je ar_LBB0_148
        xor edx, edx
        mov qword[rbp - 120], rdx
        cmp al, 10
        je ar_LBB0_138
ar_LBB0_148:
        xor edx, edx
        cmp al, 13
        sete dl
        mov qword[rbp - 120], rdx
        test ecx, ecx
        sete r13b
        je ar_LBB0_218
ar_LBB0_149:
        test rbx, rbx
        jne ar_LBB0_151
        lea rdi, [ar_L_str_17]
        mov ebx, r10d
        call print
        mov r10d, ebx
        lea r9, [mri_right]
        lea r8, [mri_left]
ar_LBB0_151:
        lea rdi, [line]
        mov r11d, r12d
        xor eax, eax
        xor ecx, ecx
ar_LBB0_152:
        cmp r14, rax
        je ar_LBB0_157
        movzx edx, byte[rax + rdi]
        xor esi, esi
        test ecx, ecx
        sete sil
        cmp edx, 34
        cmove ecx, esi
        test ecx, ecx
        jne ar_LBB0_156
        cmp edx, 42
        je ar_LBB0_158
        cmp edx, 59
        je ar_LBB0_158
ar_LBB0_156:
        inc rax
        jmp ar_LBB0_152
ar_LBB0_157:
        mov rax, r14
        jmp ar_LBB0_159
ar_LBB0_158:
        xor ecx, ecx
ar_LBB0_159:
        mov rdx, rax
        sub rax, 1
        jb ar_LBB0_166
        movzx esi, byte[rdx + rdi - 1]
        cmp esi, 32
        je ar_LBB0_159
        cmp esi, 9
        je ar_LBB0_159
        test ecx, ecx
        jne ar_LBB0_167
        lea eax, [rdx - 1]
        cmp byte[rax + rdi], 43
        jne ar_LBB0_167
        test r13b, r13b
        je ar_LBB0_419
        mov byte[rax + rdi], 32
        mov r15d, edx
        mov rbx, qword[rbp - 64]
        mov r12d, dword[rbp - 48]
        jmp ar_LBB0_381
ar_LBB0_166:
        xor edx, edx
ar_LBB0_167:
        test r11d, r11d
        sete al
        or al, r13b
        mov r12d, dword[rbp - 48]
        jne ar_LBB0_169
        cmp edx, r11d
        jbe ar_LBB0_419
ar_LBB0_169:
        mov eax, edx
        mov byte[rax + rdi], 0
        mov rax, rdi
        lea rcx, [arguments]
        xor r15d, r15d
ar_LBB0_170:
        movsxd rbx, r15d
        lea r14d, [rbx - 1]
ar_LBB0_171:
        mov sil, 1
        xor edi, edi
ar_LBB0_172:
        movzx edx, byte[rax]
        cmp edx, 9
        je ar_LBB0_174
        cmp edx, 32
        jne ar_LBB0_175
ar_LBB0_174:
        inc rax
        jmp ar_LBB0_172
ar_LBB0_175:
        test edx, edx
        je ar_LBB0_197
        cmp edx, 44
        jne ar_LBB0_180
        cmp rbx, 2
        setl dl
        or dl, dil
        test dl, 1
        jne ar_LBB0_405
        lea rdx, [paths]
        mov rdx, qword[rdx + 8*rbx - 8]
        cmp rdx, r8
        je ar_LBB0_405
        inc rax
        xor esi, esi
        mov dil, 1
        cmp rdx, r9
        jne ar_LBB0_172
        jmp ar_LBB0_405
ar_LBB0_180:
        cmp rbx, 2048
        je ar_LBB0_405
        mov edi, edx
        and dil, -2
        cmp dil, 40
        jne ar_LBB0_184
        test sil, 1
        je ar_LBB0_405
        inc rax
        cmp dl, 40
        mov rdx, r9
        cmove rdx, r8
        lea rsi, [paths]
        mov qword[rsi + 8*rbx], rdx
        inc rbx
        inc r14d
        inc r15d
        jmp ar_LBB0_171
ar_LBB0_184:
        mov r11d, r13d
        mov r13d, r12d
        xor edi, edi
        mov rsi, rcx
ar_LBB0_185:
        test dl, dl
        je ar_LBB0_194
        test edi, edi
        je ar_LBB0_188
        cmp dl, 34
        je ar_LBB0_190
        jmp ar_LBB0_192
ar_LBB0_188:
        cmp dl, 44
        ja ar_LBB0_192
        movzx r8d, dl
        cmp r8, 34
        jne ar_LBB0_191
ar_LBB0_190:
        xor edx, edx
        test edi, edi
        sete dl
        mov edi, edx
        jmp ar_LBB0_193
ar_LBB0_191:
        mov r9, 20895015895552
        bt r9, r8
        jb ar_LBB0_194
ar_LBB0_192:
        mov byte[rsi], dl
        inc rsi
ar_LBB0_193:
        mov dl, byte[rax + 1]
        inc rax
        jmp ar_LBB0_185
ar_LBB0_194:
        test edi, edi
        mov r12d, r13d
        lea r8, [mri_left]
        lea r9, [mri_right]
        jne ar_LBB0_405
        cmp rsi, rcx
        je ar_LBB0_405
        mov r13d, r11d
        mov byte[rsi], 0
        inc rsi
        lea r15, [rbx + 1]
        movsxd rdx, ebx
        lea rdi, [paths]
        mov qword[rdi + 8*rdx], rcx
        mov rcx, rsi
        jmp ar_LBB0_170
ar_LBB0_197:
        test ebx, ebx
        setns al
        test sil, al
        je ar_LBB0_405
        test ebx, ebx
        je ar_LBB0_379
        mov dword[rbp - 48], r12d
        mov r12d, r13d
        mov dword[rbp - 80], r10d
        mov r13, qword[paths]
        cmp ebx, 1
        jne ar_LBB0_205
        mov rdi, r13
        lea rsi, [ar_L_str_39]
        call folded
        test eax, eax
        jne ar_LBB0_41
        mov rdi, r13
        lea rsi, [ar_L_str_40]
        call folded
        test eax, eax
        je ar_LBB0_205
        xor eax, eax
        cmp dword[verbose], 0
        sete al
        mov dword[verbose], eax
        lea r8, [mri_left]
        lea r9, [mri_right]
        mov r10d, dword[rbp - 80]
        mov r13d, r12d
        mov r12d, dword[rbp - 48]
        jmp ar_LBB0_379
ar_LBB0_203:
        test r15d, r15d
        je ar_LBB0_230
        dec r15d
        lea rdi, [ar_L_str_32]
        call print
        xor ebx, ebx
        jmp ar_LBB0_231
ar_LBB0_205:
        mov dword[rbp - 112], r14d
        mov rdi, r13
        lea rsi, [ar_L_str_41]
        call folded
        mov r14d, eax
        mov qword[rbp - 64], r13
        mov rdi, r13
        lea rsi, [ar_L_str_42]
        call folded
        mov ecx, r14d
        or ecx, eax
        je ar_LBB0_226
        mov r9d, r14d
        mov r8, qword[target]
        mov dword[rbp - 112], eax
        test eax, eax
        lea rsi, [mri_left]
        lea rdi, [mri_right]
        mov r13d, r12d
        je ar_LBB0_208
        test r8, r8
        je ar_LBB0_486
ar_LBB0_208:
        cmp ebx, 1
        je ar_LBB0_406
        mov r14, qword[paths+8]
        cmp r14, rsi
        je ar_LBB0_406
        cmp r14, rdi
        je ar_LBB0_406
        push 2
        pop rcx
        mov eax, ecx
        mov r15d, ecx
        cmp ebx, 3
        jb ar_LBB0_252
        mov eax, ecx
        mov r15d, ecx
        cmp qword[paths+16], rsi
        jne ar_LBB0_252
        movsxd rax, ebx
        mov r15d, eax
        push 3
        pop rcx
ar_LBB0_214:
        cmp rcx, rax
        jge ar_LBB0_250
        lea rdx, [paths]
        mov rdx, qword[rdx + 8*rcx]
        cmp rdx, rdi
        je ar_LBB0_249
        cmp rdx, rsi
        je ar_LBB0_406
        inc rcx
        jmp ar_LBB0_214
ar_LBB0_218:
        cmp al, 10
        je ar_LBB0_149
        movzx ecx, al
        cmp ecx, 13
        je ar_LBB0_149
        mov dword[rbp - 80], r10d
        cmp al, 31
        ja ar_LBB0_222
        cmp al, 9
        jne ar_LBB0_501
ar_LBB0_222:
        inc r15d
        cmp r15d, 4096
        jae ar_LBB0_504
        lea rcx, [line]
        mov byte[r14 + rcx], al
        test rbx, rbx
        jne ar_LBB0_225
        lea rdi, [rbp - 49]
        push 1
        pop rsi
        call console_out
        xor ebx, ebx
ar_LBB0_225:
        lea r8, [mri_left]
        lea r9, [mri_right]
        mov r10d, dword[rbp - 80]
        jmp ar_LBB0_138
ar_LBB0_226:
        mov r8d, ebx
        mov r15d, r15d
        lea rax, [8*r15]
        xor ecx, ecx
        lea rsi, [mri_left]
        lea rdi, [mri_right]
ar_LBB0_227:
        cmp rax, rcx
        je ar_LBB0_232
        lea rdx, [paths]
        mov rdx, qword[rcx + rdx]
        cmp rdx, rsi
        je ar_LBB0_406
        add rcx, 8
        cmp rdx, rdi
        jne ar_LBB0_227
        jmp ar_LBB0_406
ar_LBB0_230:
        xor ebx, ebx
        xor r15d, r15d
ar_LBB0_231:
        lea r8, [mri_left]
        lea r9, [mri_right]
        mov r10d, r13d
        jmp ar_LBB0_138
ar_LBB0_232:
        mov qword[rbp - 96], r8
        mov dword[rbp - 72], r12d
        cmp ebx, 2
        jne ar_LBB0_240
        mov rdi, qword[rbp - 64]
        lea rsi, [ar_L_str_44]
        call folded
        mov r12d, eax
        test eax, eax
        jne ar_LBB0_235
        mov rdi, qword[rbp - 64]
        lea rsi, [ar_L_str_45]
        call folded
        test eax, eax
        je ar_LBB0_323
ar_LBB0_235:
        mov rbx, qword[paths+8]
        mov rdi, rbx
        lea rsi, [script_name]
        call same_output
        test eax, eax
        jne ar_LBB0_531
        mov rdi, rbx
        call base
        mov r14, rax
        mov rdi, rax
        call length
        mov rdi, r14
        mov esi, eax
        call safe_name
        test eax, eax
        je ar_LBB0_532
        mov rdi, rbx
        call length
        lea edx, [rax + 1]
        lea r14, [archive_name]
        mov rdi, r14
        mov rsi, rbx
        call copy
        and dword[thin_used], 0
        and dword[used], 0
        and dword[count], 0
        and dword[opened_thin], 0
        mov qword[target], r14
        lea rax, [names]
        xor ecx, ecx
        lea rdx, [members]
ar_LBB0_238:
        cmp rcx, 262144
        je ar_LBB0_243
        mov qword[rcx + rdx], rax
        add rcx, 64
        add rax, 256
        jmp ar_LBB0_238
ar_LBB0_240:
        cmp ebx, 1
        jne ar_LBB0_281
        mov rdi, qword[rbp - 64]
        lea rsi, [ar_L_str_46]
        call folded
        test eax, eax
        je ar_LBB0_318
        and dword[used], 0
        and dword[count], 0
        mov r12d, dword[rbp - 48]
        lea r8, [mri_left]
        lea r9, [mri_right]
        mov r10d, dword[rbp - 80]
        mov r13d, dword[rbp - 72]
        jmp ar_LBB0_379
ar_LBB0_243:
        test r12d, r12d
        je ar_LBB0_285
        xorps xmm0, xmm0
        movups dqword[ar_format], xmm0
        and qword[ar_format+16], 0
        push 34
        pop rdi
        mov rsi, rbx
        lea rdx, [rbp - 240]
        push 40
        pop rcx
        call ar_mutate
        cmp rax, -3
        je ar_LBB0_247
        test rax, rax
        jne ar_LBB0_295
        test byte[rbp - 240], 16
        jne ar_LBB0_295
ar_LBB0_247:
        xor ecx, ecx
        cmp rax, -3
        sete cl
        mov dword[creating], ecx
ar_LBB0_248:
        xor eax, eax
        jmp ar_LBB0_377
ar_LBB0_249:
        mov r15, rcx
ar_LBB0_250:
        cmp r15d, ebx
        je ar_LBB0_406
        lea eax, [r15 + 1]
        push 3
        pop rcx
ar_LBB0_252:
        test r9d, r9d
        mov dword[rbp - 100], ecx
        je ar_LBB0_255
        cmp eax, ebx
        jge ar_LBB0_255
        movsxd rcx, eax
        inc eax
        lea rdx, [paths]
        mov rcx, qword[rdx + 8*rcx]
        jmp ar_LBB0_256
ar_LBB0_255:
        xor ecx, ecx
ar_LBB0_256:
        mov qword[rbp - 96], rcx
        cmp eax, ebx
        mov rbx, qword[rbp - 96]
        jne ar_LBB0_406
        cmp rbx, rsi
        je ar_LBB0_406
        cmp rbx, rdi
        je ar_LBB0_406
        test rbx, rbx
        je ar_LBB0_263
        mov r12, r8
        mov rdi, rbx
        mov rsi, r14
        call same_output
        test eax, eax
        jne ar_LBB0_485
        mov rdi, rbx
        mov rsi, r12
        call same_output
        test eax, eax
        jne ar_LBB0_485
        mov rdi, rbx
        lea rsi, [script_name]
        call same_output
        test eax, eax
        jne ar_LBB0_485
ar_LBB0_263:
        cmp qword[input], 0
        jne ar_LBB0_265
        mov edi, 1310728
        call reserve
        mov qword[input], rax
        test rax, rax
        je ar_LBB0_510
ar_LBB0_265:
        mov rdi, r14
        lea rsi, [rbp - 152]
        lea rdx, [rbp - 192]
        call snapshot
        cmp eax, 1
        mov r12d, dword[rbp - 48]
        jne ar_LBB0_276
        mov qword[rbp - 136], r15
        mov dword[rbp - 72], r13d
        and dword[thin_used], 0
        mov rsi, qword[rbp - 152]
        mov edx, dword[rbp - 192]
        mov rcx, qword[input]
        lea r8, [rcx + 262144]
        lea r9, [rcx + 1310720]
        lea rax, [rbp - 240]
        mov qword[rsp], rax
        mov rdi, r14
        mov qword[rbp - 184], rsi
        mov dword[rbp - 140], edx
        call read_archive
        test eax, eax
        je ar_LBB0_280
        cmp dword[rbp - 224], 0
        mov r12d, dword[rbp - 112]
        je ar_LBB0_277
        mov r15, qword[input]
        mov r13d, dword[r15 + 1310720]
        mov rax, qword[target]
        mov qword[rbp - 64], rax
        shl r13, 6
        xor ebx, ebx
ar_LBB0_269:
        cmp r13, rbx
        je ar_LBB0_277
        mov r14, qword[r15 + rbx + 40]
        test r14, r14
        jne ar_LBB0_272
        mov r14, qword[r15 + rbx]
ar_LBB0_272:
        mov rdi, r14
        mov rsi, qword[rbp - 96]
        call same_output
        test eax, eax
        jne ar_LBB0_283
        test r12d, r12d
        je ar_LBB0_275
        mov rdi, r14
        mov rsi, qword[rbp - 64]
        call same_output
        test eax, eax
        jne ar_LBB0_283
ar_LBB0_275:
        add rbx, 64
        jmp ar_LBB0_269
ar_LBB0_276:
        lea rdi, [ar_L_str_15]
        mov rsi, r14
        call error
        push 1
        pop rax
        jmp ar_LBB0_378
ar_LBB0_277:
        cmp qword[rbp - 96], 0
        je ar_LBB0_296
        mov edi, 67108864
        call sparse
        mov rcx, rax
        mov qword[rbp - 128], rax
        test rax, rax
        jne ar_LBB0_297
        lea rdi, [ar_L_str_21]
        xor esi, esi
        jmp ar_LBB0_375
ar_LBB0_280:
        lea rdi, [ar_L_str_56]
        jmp ar_LBB0_284
ar_LBB0_281:
        mov r14, qword[target]
        test r14, r14
        je ar_LBB0_486
        cmp ebx, 2
        jge ar_LBB0_324
        jmp ar_LBB0_406
ar_LBB0_283:
        lea rdi, [ar_L_str_57]
ar_LBB0_284:
        mov rsi, r14
        jmp ar_LBB0_375
ar_LBB0_285:
        and dword[creating], 0
        mov rdi, rbx
        lea rsi, [rbp - 240]
        lea rdx, [rbp - 152]
        call snapshot
        cmp eax, 1
        jne ar_LBB0_322
        mov rsi, qword[rbp - 240]
        mov r12d, dword[rbp - 152]
        lea rax, [ar_format]
        mov qword[rsp], rax
        mov rdi, rbx
        mov qword[rbp - 64], rsi
        mov edx, r12d
        lea rcx, [members]
        lea r8, [names]
        lea r9, [count]
        call read_archive
        test eax, eax
        je ar_LBB0_373
        mov eax, dword[ar_format+16]
        mov dword[opened_thin], eax
        test eax, eax
        je ar_LBB0_289
        xorps xmm0, xmm0
        movups dqword[ar_format], xmm0
        and qword[ar_format+16], 0
ar_LBB0_289:
        push -1
        pop r13
        lea rbx, [names]
        lea r15, [members]
ar_LBB0_290:
        mov eax, dword[count]
        inc r13
        cmp r13, rax
        jae ar_LBB0_384
        cmp dword[opened_thin], 0
        je ar_LBB0_293
        mov rdi, qword[r15]
        call base
        mov r14, rax
        mov rdi, rax
        call length
        lea edx, [rax + 1]
        mov rdi, rbx
        mov rsi, r14
        call copy
        mov qword[r15], rbx
        and qword[r15 + 40], 0
        and dword[r15 + 32], 0
ar_LBB0_293:
        lea r14, [r15 + 64]
        add rbx, 256
        mov rdi, qword[r15 + 8]
        mov esi, dword[r15 + 16]
        call retain
        mov qword[r15 + 8], rax
        mov r15, r14
        test rax, rax
        jne ar_LBB0_290
        mov rsi, qword[r14 - 64]
        lea rdi, [ar_L_str_60]
        jmp ar_LBB0_375
ar_LBB0_295:
        lea rdi, [ar_L_str_63]
        jmp ar_LBB0_374
ar_LBB0_296:
        xor eax, eax
        mov qword[rbp - 128], rax
ar_LBB0_297:
        and dword[rbp - 160], 0
        mov eax, dword[count]
        mov dword[rbp - 176], eax
        mov rax, qword[rbp - 136]
        mov dword[rbp - 84], eax
ar_LBB0_298:
        mov eax, dword[rbp - 100]
        cmp eax, dword[rbp - 136]
        jne ar_LBB0_300
        xor eax, eax
        jmp ar_LBB0_301
ar_LBB0_300:
        mov ecx, dword[rbp - 84]
        movsxd rax, ecx
        dec ecx
        mov dword[rbp - 84], ecx
        lea rcx, [paths]
        mov rdi, qword[rcx + 8*rax - 8]
        call base
ar_LBB0_301:
        mov qword[rbp - 64], rax
        xor r15d, r15d
        xor r12d, r12d
        xor r13d, r13d
ar_LBB0_302:
        mov rbx, qword[input]
        mov eax, dword[rbx + 1310720]
        cmp r12, rax
        jae ar_LBB0_310
        lea r14, [rbx + r15]
        cmp qword[rbp - 64], 0
        je ar_LBB0_305
        mov rdi, qword[r14]
        call base
        mov rdi, rax
        mov rsi, qword[rbp - 64]
        call same
        test eax, eax
        je ar_LBB0_309
ar_LBB0_305:
        cmp dword[rbp - 112], 0
        je ar_LBB0_307
        mov rdi, qword[rbx + r15]
        call base
        mov rsi, qword[rbx + r15 + 8]
        mov edx, dword[rbx + r15 + 16]
        mov rdi, rax
        call stage_member
        jmp ar_LBB0_308
ar_LBB0_307:
        mov rdi, r14
        mov rsi, qword[rbp - 128]
        lea rdx, [rbp - 160]
        call describe
ar_LBB0_308:
        push 1
        pop r13
        test eax, eax
        jne ar_LBB0_376
ar_LBB0_309:
        inc r12
        add r15, 64
        jmp ar_LBB0_302
ar_LBB0_310:
        cmp qword[rbp - 64], 0
        je ar_LBB0_312
        test r13d, r13d
        je ar_LBB0_385
ar_LBB0_312:
        mov eax, dword[rbp - 84]
        cmp eax, dword[rbp - 100]
        jg ar_LBB0_298
        cmp dword[rbp - 112], 0
        je ar_LBB0_315
        mov edi, dword[rbp - 176]
        call prepend_batch
ar_LBB0_315:
        cmp qword[rbp - 96], 0
        je ar_LBB0_317
        mov edx, dword[rbp - 160]
        mov rdi, qword[rbp - 96]
        mov rsi, qword[rbp - 128]
        xor ecx, ecx
        call publish
        test eax, eax
        je ar_LBB0_386
ar_LBB0_317:
        mov rdi, qword[rbp - 128]
        call release
        mov rdi, qword[rbp - 184]
        call release
        mov eax, dword[rbp - 140]
        sub dword[allocated], eax
        jmp ar_LBB0_248
ar_LBB0_318:
        cmp qword[target], 0
        je ar_LBB0_486
        mov rdi, qword[rbp - 64]
        lea rsi, [ar_L_str_47]
        call folded
        test eax, eax
        je ar_LBB0_368
        mov esi, dword[creating]
        push 1
        pop rdi
        call rebuild
        test eax, eax
        mov r12d, dword[rbp - 48]
        lea r8, [mri_left]
        lea r9, [mri_right]
        mov r10d, dword[rbp - 80]
        mov r13d, dword[rbp - 72]
        jne ar_LBB0_409
        and qword[target], 0
        and dword[used], 0
        and dword[count], 0
        jmp ar_LBB0_379
ar_LBB0_322:
        lea rdi, [ar_L_str_15]
        jmp ar_LBB0_374
ar_LBB0_323:
        mov r14, qword[target]
        test r14, r14
        je ar_LBB0_486
ar_LBB0_324:
        mov rdi, qword[rbp - 64]
        lea rsi, [ar_L_str_50]
        call folded
        test eax, eax
        je ar_LBB0_330
        cmp dword[opened_thin], 0
        jne ar_LBB0_545
        lea rax, [paths]
        lea r15, [rax + 8*r15]
        add r15, -8
        mov r14d, dword[rbp - 112]
        shl r14, 2
        xor r13d, r13d
ar_LBB0_327:
        cmp r14, r13
        je ar_LBB0_365
        mov rdi, qword[r15]
        call base
        mov rbx, rax
        mov rdi, rax
        push 1
        pop rsi
        call locate
        test eax, eax
        js ar_LBB0_484
        lea rcx, [extraction]
        mov dword[r13 + rcx], eax
        add r15, -8
        add r13, 4
        jmp ar_LBB0_327
ar_LBB0_330:
        mov r14, qword[rbp - 64]
        mov rdi, r14
        lea rsi, [ar_L_str_52]
        call folded
        mov ebx, eax
        mov rdi, r14
        lea rsi, [ar_L_str_53]
        call folded
        mov dword[rbp - 100], ebx
        mov dword[rbp - 112], eax
        or ebx, eax
        setne byte[rbp - 136]
        jne ar_LBB0_332
        mov rdi, qword[rbp - 64]
        lea rsi, [ar_L_str_54]
        call folded
        test eax, eax
        je ar_LBB0_406
ar_LBB0_332:
        mov eax, dword[count]
        mov dword[rbp - 84], eax
ar_LBB0_333:
        mov rcx, qword[rbp - 96]
        cmp ecx, 2
        jl ar_LBB0_366
        lea rax, [paths]
        mov rbx, qword[rax + 8*rcx - 8]
        dec rcx
        mov qword[rbp - 96], rcx
        mov rdi, rbx
        call base
        mov r12, rax
        cmp dword[rbp - 112], 0
        je ar_LBB0_344
        xor ebx, ebx
        mov r14d, dword[count]
        lea r13, [members]
        xor r15d, r15d
ar_LBB0_336:
        mov eax, r14d
        cmp rbx, rax
        jae ar_LBB0_342
        mov rsi, qword[r13]
        mov rdi, r12
        call matches
        test eax, eax
        jne ar_LBB0_341
        mov eax, r15d
        cmp rbx, rax
        je ar_LBB0_340
        mov edi, ebx
        mov esi, r15d
        call exchange
        mov r14d, dword[count]
ar_LBB0_340:
        inc r15d
ar_LBB0_341:
        inc rbx
        add r13, 64
        jmp ar_LBB0_336
ar_LBB0_342:
        cmp r15d, r14d
        je ar_LBB0_502
        mov dword[count], r15d
        jmp ar_LBB0_333
ar_LBB0_344:
        mov r14, r12
        mov rdi, r12
        call length
        mov rdi, r12
        mov esi, eax
        call safe_name
        test eax, eax
        je ar_LBB0_500
        mov rsi, qword[target]
        mov rdi, rbx
        call folded
        test eax, eax
        jne ar_LBB0_500
        mov rdi, rbx
        lea rsi, [rbp - 240]
        lea rdx, [rbp - 152]
        call snapshot
        cmp eax, 1
        jne ar_LBB0_533
        cmp dword[rbp - 100], 0
        je ar_LBB0_362
        mov r14d, dword[count]
        mov r15, r14
        shl r15, 6
        xor r13d, r13d
        xor ebx, ebx
        lea rcx, [members]
ar_LBB0_349:
        cmp r15, r13
        je ar_LBB0_353
        mov rdi, qword[r13 + rcx]
        mov rsi, r12
        call matches
        lea rcx, [members]
        test eax, eax
        je ar_LBB0_352
        and dword[r13 + rcx + 16], 0
        push 1
        pop rbx
ar_LBB0_352:
        add r13, 64
        jmp ar_LBB0_349
ar_LBB0_353:
        cmp r14d, 4096
        jne ar_LBB0_355
        test ebx, ebx
        je ar_LBB0_542
ar_LBB0_355:
        mov rdi, qword[rbp - 240]
        mov esi, dword[rbp - 152]
        mov qword[rbp - 128], rdi
        mov dword[rbp - 64], esi
        call retain
        test rax, rax
        je ar_LBB0_543
        mov r13, rax
        mov r15d, dword[count]
        test ebx, ebx
        je ar_LBB0_363
        lea r14, [members]
        xor ebx, ebx
ar_LBB0_358:
        mov eax, r15d
        cmp rbx, rax
        jae ar_LBB0_364
        mov rdi, qword[r14]
        mov rsi, r12
        call matches
        test eax, eax
        je ar_LBB0_361
        mov edi, ebx
        mov rsi, r12
        mov rdx, r13
        mov ecx, dword[rbp - 64]
        call mri_set
        mov r15d, dword[count]
ar_LBB0_361:
        inc rbx
        add r14, 64
        jmp ar_LBB0_358
ar_LBB0_362:
        mov rsi, qword[rbp - 240]
        mov edx, dword[rbp - 152]
        mov rdi, r12
        mov qword[rbp - 128], rsi
        mov dword[rbp - 64], edx
        call stage_member
        test eax, eax
        je ar_LBB0_364
        jmp ar_LBB0_408
ar_LBB0_363:
        lea eax, [r15 + 1]
        mov dword[count], eax
        mov edi, r15d
        mov rsi, r12
        mov rdx, r13
        mov ecx, dword[rbp - 64]
        call mri_set
ar_LBB0_364:
        mov rdi, qword[rbp - 128]
        call release
        mov eax, dword[rbp - 64]
        sub dword[allocated], eax
        jmp ar_LBB0_333
ar_LBB0_365:
        mov edi, dword[rbp - 112]
        lea rsi, [script_name]
        call extract
        test eax, eax
        mov r12d, dword[rbp - 48]
        mov r13d, dword[rbp - 72]
        jns ar_LBB0_378
        jmp ar_LBB0_41
ar_LBB0_366:
        cmp byte[rbp - 136], 0
        mov r12d, dword[rbp - 48]
        lea r8, [mri_left]
        lea r9, [mri_right]
        mov r10d, dword[rbp - 80]
        mov r13d, dword[rbp - 72]
        jne ar_LBB0_379
        mov edi, dword[rbp - 84]
        call prepend_batch
        mov r10d, dword[rbp - 80]
        lea r9, [mri_right]
        lea r8, [mri_left]
        jmp ar_LBB0_379
ar_LBB0_368:
        mov rdi, qword[rbp - 64]
        lea rsi, [ar_L_str_48]
        call folded
        test eax, eax
        je ar_LBB0_406
        lea rdi, [ar_L_str_49]
        call print
        mov rdi, qword[target]
        call print
        lea rdi, [ar_L_str_17]
        call print
        mov dword[verbose], 1
        push -1
        pop rbx
        lea rdi, [members]
ar_LBB0_370:
        mov r14d, dword[count]
        inc rbx
        cmp rbx, r14
        jae ar_LBB0_372
        lea r15, [rdi + 64]
        xor esi, esi
        xor edx, edx
        call describe
        mov rdi, r15
        test eax, eax
        je ar_LBB0_370
ar_LBB0_372:
        xor eax, eax
        cmp rbx, r14
        setb al
        jmp ar_LBB0_377
ar_LBB0_373:
        lea rdi, [ar_L_str_56]
ar_LBB0_374:
        mov rsi, rbx
ar_LBB0_375:
        call error
ar_LBB0_376:
        push 1
        pop rax
ar_LBB0_377:
        mov r12d, dword[rbp - 48]
        mov r13d, dword[rbp - 72]
ar_LBB0_378:
        test eax, eax
        lea r8, [mri_left]
        lea r9, [mri_right]
        mov r10d, dword[rbp - 80]
        jne ar_LBB0_409
ar_LBB0_379:
        test r13b, r13b
        je ar_LBB0_41
        xor r15d, r15d
        mov rbx, qword[rbp - 168]
ar_LBB0_381:
        inc r12d
        mov dword[rbp - 48], r12d
        test rbx, rbx
        je ar_LBB0_383
        mov rax, rbx
        mov qword[rbp - 64], rbx
        mov r12d, r15d
        jmp ar_LBB0_138
ar_LBB0_383:
        test r15d, r15d
        lea rdi, [ar_L_str_37]
        lea rax, [ar_L_str_30]
        cmove rdi, rax
        mov ebx, r10d
        call print
        mov r10d, ebx
        lea r9, [mri_right]
        lea r8, [mri_left]
        xor eax, eax
        mov qword[rbp - 64], rax
        xor ebx, ebx
        mov r12d, r15d
        jmp ar_LBB0_138
ar_LBB0_384:
        mov rdi, qword[rbp - 64]
        call release
        sub dword[allocated], r12d
        jmp ar_LBB0_248
ar_LBB0_385:
        lea rdi, [ar_L_str_51]
        mov rsi, qword[rbp - 64]
        jmp ar_LBB0_375
ar_LBB0_386:
        lea rdi, [ar_L_str_58]
        mov rsi, qword[rbp - 96]
        jmp ar_LBB0_375
ar_LBB0_387:
        xor ecx, ecx
ar_LBB0_388:
        cmp dword[rbp - 84], 0
        je ar_LBB0_397
        cmp r13b, 120
        je ar_LBB0_391
        cmp edx, 100
        jne ar_LBB0_130
ar_LBB0_391:
        lea eax, [r8 + 2]
        cmp eax, r15d
        jge ar_LBB0_130
        mov qword[rbp - 120], rdx
        mov qword[rbp - 48], rcx
        movsxd rax, r8d
        inc r8d
        lea rcx, [paths]
        mov rsi, qword[rcx + 8*rax]
        xor r14d, r14d
        mov rax, rsi
ar_LBB0_393:
        mov cl, byte[rax]
        test cl, cl
        je ar_LBB0_417
        lea edx, [rcx - 58]
        cmp dl, -11
        jbe ar_LBB0_418
        imul edx, r14d, 10
        add cl, -48
        movzx r14d, cl
        add r14d, edx
        inc rax
        cmp r14d, 4097
        jb ar_LBB0_393
        jmp ar_LBB0_418
ar_LBB0_396:
        lea rdi, [ar_L_str_21]
        jmp ar_LBB0_113
ar_LBB0_397:
        mov qword[rbp - 120], rdx
        mov qword[rbp - 48], rcx
        push 1
        pop r14
ar_LBB0_398:
        movsxd rax, r8d
        inc r8d
        mov qword[rbp - 112], r8
        lea rcx, [paths]
        mov rdi, qword[rcx + 8*rax]
        mov qword[target], rdi
        lea rsi, [rbp - 192]
        lea rdx, [rbp - 156]
        call snapshot
        test eax, eax
        js ar_LBB0_412
        mov ebx, eax
        je ar_LBB0_401
        mov rdi, qword[target]
        mov rsi, qword[rbp - 192]
        mov edx, dword[rbp - 156]
        lea rax, [ar_format]
        mov qword[rsp], rax
        lea rcx, [members]
        lea r8, [names]
        lea r9, [count]
        call read_archive
        test eax, eax
        je ar_LBB0_420
ar_LBB0_401:
        mov dword[rbp - 128], ebx
        lea ecx, [r13 - 113]
        mov eax, dword[ar_format+16]
        cmp cl, 1
        ja ar_LBB0_414
        mov ecx, dword[count]
        test ecx, ecx
        je ar_LBB0_421
        cmp eax, r12d
        je ar_LBB0_421
        mov rsi, qword[target]
        lea rdi, [ar_L_str_13]
        jmp ar_LBB0_427
ar_LBB0_405:
        lea rdi, [ar_L_str_38]
        xor esi, esi
        call error
        jmp ar_LBB0_409
ar_LBB0_406:
        lea rdi, [ar_L_str_38]
        mov rsi, qword[rbp - 64]
ar_LBB0_407:
        call error
ar_LBB0_408:
        mov r12d, dword[rbp - 48]
ar_LBB0_409:
        mov esi, r12d
        lea rbx, [rbp - 240]
        mov rdi, rbx
        call decimal
        mov r14d, eax
        lea rdi, [ar_L_str_36]
        call print
        mov rdi, rbx
        mov esi, r14d
        call output
        lea rdi, [ar_L_str_17]
        call print
        jmp ar_LBB0_131
ar_LBB0_410:
        lea r14, [rbp - 168]
        and qword[r14], 0
        lea r15, [rbp - 156]
        and dword[r15], 0
        mov rdi, rbx
        call length
        lea edx, [rax + 1]
        lea r13, [script_name]
        mov rdi, r13
        mov rsi, rbx
        call copy
        mov rdi, r13
        mov rsi, r14
        mov rdx, r15
        call snapshot
        cmp eax, 1
        je ar_LBB0_136
        lea rdi, [ar_L_str_29]
        lea rsi, [script_name]
        jmp ar_LBB0_114
ar_LBB0_412:
        mov rsi, qword[target]
        lea rdi, [ar_L_str_11]
        jmp ar_LBB0_427
ar_LBB0_413:
        lea rdi, [ar_L_str_9]
        mov rsi, qword[rbp - 48]
        call error
        mov r12d, r14d
        jmp ar_LBB0_42
ar_LBB0_414:
        cmp r13b, 120
        sete cl
        mov dword[rbp - 80], ecx
        jne ar_LBB0_424
        test eax, eax
        je ar_LBB0_424
        mov rsi, qword[target]
        lea rdi, [ar_L_str_14]
        jmp ar_LBB0_427
ar_LBB0_417:
        test r14d, r14d
        jne ar_LBB0_398
ar_LBB0_418:
        lea rdi, [ar_L_str_10]
        jmp ar_LBB0_114
ar_LBB0_419:
        lea rdi, [ar_L_str_35]
        jmp ar_LBB0_113
ar_LBB0_420:
        mov rsi, qword[target]
        lea rdi, [ar_L_str_12]
        jmp ar_LBB0_427
ar_LBB0_421:
        mov dword[rbp - 80], 0
        test ecx, ecx
        jne ar_LBB0_424
        cmp eax, r12d
        je ar_LBB0_424
        xorps xmm0, xmm0
        movups dqword[ar_format], xmm0
        mov dword[ar_format+16], r12d
        and dword[ar_format+20], 0
        mov dword[rbp - 80], 0
ar_LBB0_424:
        lea eax, [r13 - 115]
        cmp al, -3
        ja ar_LBB0_431
        cmp dword[rbp - 128], 0
        jne ar_LBB0_431
        mov rsi, qword[target]
        lea rdi, [ar_L_str_15]
ar_LBB0_427:
        call error
ar_LBB0_428:
        push 1
        pop rax
ar_LBB0_429:
        mov dword[rbp - 80], eax
ar_LBB0_430:
        mov r12d, dword[rbp - 80]
        jmp ar_LBB0_42
ar_LBB0_431:
        mov rax, qword[rbp - 120]
        add eax, -113
        cmp eax, 2
        jb ar_LBB0_436
        cmp dword[rbp - 120], 115
        je ar_LBB0_537
        cmp dword[rbp - 120], 109
        jne ar_LBB0_488
        mov eax, dword[rbp - 96]
        cmp dword[rbp - 112], eax
        jne ar_LBB0_436
        mov dword[rbp - 80], 0
        cmp dword[rbp - 64], 0
        je ar_LBB0_430
ar_LBB0_436:
        mov eax, dword[rbp - 140]
        or eax, dword[rbp - 128]
        jne ar_LBB0_438
        lea rdi, [ar_L_str_16]
        call print
        mov rdi, qword[target]
        call print
        lea rdi, [ar_L_str_17]
        call print
ar_LBB0_438:
        xor eax, eax
        cmp byte[rbp - 136], 97
        sete al
        mov dword[rbp - 120], eax
        movsxd rcx, dword[rbp - 112]
        movsx eax, r13b
        mov dword[rbp - 112], eax
        push 1
        pop rax
        mov dword[rbp - 80], eax
ar_LBB0_439:
        mov rax, rcx
        mov qword[rbp - 96], rcx
        cmp rcx, qword[rbp - 176]
        jge ar_LBB0_505
        cmp r13b, 109
        je ar_LBB0_458
        cmp dword[ar_format+16], 0
        je ar_LBB0_458
        lea rax, [paths]
        mov rcx, qword[rbp - 96]
        mov rdi, qword[rax + 8*rcx]
        mov qword[rbp - 72], rdi
        xor esi, esi
        call new_ref
        mov qword[rbp - 136], rax
        test rax, rax
        je ar_LBB0_540
        mov rdi, qword[rbp - 72]
        lea rsi, [rbp - 152]
        lea rdx, [rbp - 160]
        lea rcx, [rbp - 168]
        xor r8d, r8d
        call snapshot_date
        cmp eax, 1
        jne ar_LBB0_541
        mov eax, dword[rbp - 160]
        mov rbx, qword[rbp - 152]
        mov dword[rbp - 84], eax
        cmp eax, 8
        jb ar_LBB0_474
        mov rdi, rbx
        lea rsi, [magic]
        push 8
        pop rdx
        call equal
        test eax, eax
        jne ar_LBB0_447
        mov rdi, rbx
        lea rsi, [thin_magic]
        push 8
        pop rdx
        call equal
        test eax, eax
        je ar_LBB0_474
ar_LBB0_447:
        mov rax, qword[add_thin.source]
        test rax, rax
        jne ar_LBB0_449
        mov edi, 1310728
        call reserve
        mov qword[add_thin.source], rax
        test rax, rax
        je ar_LBB0_546
ar_LBB0_449:
        lea r8, [rax + 262144]
        lea r9, [rax + 1310720]
        lea rcx, [rbp - 240]
        mov qword[rsp], rcx
        mov rdi, qword[rbp - 72]
        mov rsi, rbx
        mov edx, dword[rbp - 84]
        mov rcx, rax
        call read_archive
        test eax, eax
        je ar_LBB0_546
        push -1
        pop r12
        push 32
        pop rbx
ar_LBB0_451:
        mov r15, qword[add_thin.source]
        mov eax, dword[r15 + 1310720]
        inc r12
        cmp r12, rax
        jae ar_LBB0_480
        cmp dword[rbp - 224], 0
        je ar_LBB0_456
        mov rdi, qword[r15 + rbx + 8]
        test rdi, rdi
        jne ar_LBB0_455
        mov rdi, qword[r15 + rbx - 32]
ar_LBB0_455:
        mov rsi, qword[rbp - 72]
        call new_ref
        mov rdi, rax
        mov eax, dword[rbp - 224]
        jmp ar_LBB0_457
ar_LBB0_456:
        xor eax, eax
        mov rdi, qword[rbp - 136]
ar_LBB0_457:
        lea r14, [rbx + 64]
        lea rcx, [r15 + rbx]
        test eax, eax
        lea rax, [r15 + rbx - 12]
        cmove rcx, rax
        mov edx, dword[rcx]
        mov rsi, qword[rax - 20]
        mov rcx, qword[rax - 12]
        mov r8d, dword[rax - 4]
        mov r9, qword[rax + 28]
        mov eax, dword[rbp - 120]
        mov dword[rsp + 16], eax
        mov rax, qword[rbp - 48]
        mov qword[rsp + 8], rax
        mov eax, dword[rbp - 112]
        mov dword[rsp], eax
        call add_ref
        mov rbx, r14
        test eax, eax
        je ar_LBB0_451
        jmp ar_LBB0_430
ar_LBB0_458:
        lea rax, [paths]
        mov rcx, qword[rbp - 96]
        mov rbx, qword[rax + 8*rcx]
        cmp byte[full_path], 0
        mov qword[rbp - 72], rbx
        jne ar_LBB0_460
        mov rdi, rbx
        call base
        mov qword[rbp - 72], rax
ar_LBB0_460:
        push -1
        pop r12
        cmp r13b, 113
        je ar_LBB0_465
        mov rdi, qword[rbp - 72]
        push 1
        pop rsi
        call locate
        mov r12d, eax
        cmp r13b, 109
        jne ar_LBB0_465
        test r12d, r12d
        js ar_LBB0_550
        mov edi, r12d
        push 109
        pop rsi
        mov rdx, qword[rbp - 48]
        mov ecx, dword[rbp - 120]
        call reposition
        cmp dword[verbose], 0
        je ar_LBB0_482
        push 109
        pop rdi
        jmp ar_LBB0_479
ar_LBB0_465:
        mov r14, qword[rbp - 72]
        mov rdi, r14
        call length
        mov rdi, r14
        mov esi, eax
        xor edx, edx
        call valid_member
        test eax, eax
        je ar_LBB0_511
        mov rsi, qword[target]
        mov rdi, rbx
        call same_path
        test eax, eax
        jne ar_LBB0_511
        mov eax, dword[count]
        test r12d, r12d
        jns ar_LBB0_469
        cmp eax, 4096
        je ar_LBB0_544
ar_LBB0_469:
        mov edx, r12d
        mov ecx, r12d
        test r12d, r12d
        jns ar_LBB0_471
        lea ecx, [rax + 1]
        mov dword[count], ecx
        mov ecx, eax
ar_LBB0_471:
        mov ebx, ecx
        mov r15, rbx
        shl r15, 6
        lea rcx, [members]
        lea r14, [rcx + r15]
        lea rax, [paths]
        mov rdx, qword[rbp - 96]
        mov rdi, qword[rax + 8*rdx]
        lea rsi, [r15 + rcx]
        add rsi, 8
        lea rdx, [r15 + rcx]
        add rdx, 16
        add rcx, r15
        add rcx, 48
        test r12d, r12d
        mov r8d, 0
        cmovns r8, r14
        cmp byte[newer_only], 0
        mov eax, 0
        cmove r8, rax
        call snapshot_date
        cmp eax, 1
        je ar_LBB0_475
        cmp eax, 2
        jne ar_LBB0_549
        lea rax, [members]
        mov dword[r15 + rax + 28], 1
        jmp ar_LBB0_482
ar_LBB0_474:
        mov r9, qword[rbp - 168]
        mov eax, dword[rbp - 120]
        mov dword[rsp + 16], eax
        mov rax, qword[rbp - 48]
        mov qword[rsp + 8], rax
        mov eax, dword[rbp - 112]
        mov dword[rsp], eax
        mov rdi, qword[rbp - 136]
        xor esi, esi
        xor edx, edx
        mov rcx, rbx
        mov r8d, dword[rbp - 84]
        call add_ref
        test eax, eax
        je ar_LBB0_481
        jmp ar_LBB0_430
ar_LBB0_475:
        mov rax, qword[rbp - 72]
        mov qword[r14], rax
        lea rax, [members]
        and qword[r15 + rax + 56], 0
        mov dword[r15 + rax + 28], 1
        mov byte[replaced], 1
        cmp qword[rbp - 48], 0
        je ar_LBB0_477
        mov edi, ebx
        mov esi, dword[rbp - 112]
        mov rdx, qword[rbp - 48]
        mov ecx, dword[rbp - 120]
        call reposition
ar_LBB0_477:
        cmp dword[verbose], 0
        je ar_LBB0_482
        test r12d, r12d
        push 114
        pop rdi
        push 97
        pop rax
        cmovs edi, eax
ar_LBB0_479:
        mov rsi, qword[rbp - 72]
        call action
        jmp ar_LBB0_482
ar_LBB0_480:
        mov rbx, qword[rbp - 152]
ar_LBB0_481:
        mov rdi, rbx
        call release
        mov eax, dword[rbp - 84]
        sub dword[allocated], eax
ar_LBB0_482:
        mov rcx, qword[rbp - 96]
        inc rcx
        jmp ar_LBB0_439
ar_LBB0_483:
        lea rdi, [ar_L_str_31]
        jmp ar_LBB0_113
ar_LBB0_484:
        lea rdi, [ar_L_str_51]
        jmp ar_LBB0_534
ar_LBB0_485:
        lea rdi, [ar_L_str_55]
        jmp ar_LBB0_534
ar_LBB0_486:
        lea rdi, [ar_L_str_43]
ar_LBB0_487:
        xor esi, esi
        jmp ar_LBB0_407
ar_LBB0_488:
        movsxd r15, dword[rbp - 112]
        lea rax, [paths]
        lea r12, [rax + 8*r15]
ar_LBB0_489:
        cmp r15, qword[rbp - 176]
        jge ar_LBB0_492
        mov rbx, qword[r12]
        mov rdi, rbx
        mov esi, r14d
        call locate
        test eax, eax
        js ar_LBB0_499
        mov eax, eax
        shl rax, 6
        lea rcx, [members]
        mov dword[rax + rcx + 28], 1
        inc r15
        add r12, 8
        jmp ar_LBB0_489
ar_LBB0_492:
        cmp byte[rbp - 80], 0
        je ar_LBB0_512
        mov eax, dword[count]
        xor ecx, ecx
        lea rdx, [members+28]
        lea rsi, [extraction]
        xor edi, edi
ar_LBB0_494:
        cmp rax, rcx
        je ar_LBB0_530
        mov r8d, dword[rbp - 96]
        cmp dword[rbp - 112], r8d
        je ar_LBB0_497
        cmp dword[rdx], 0
        je ar_LBB0_498
ar_LBB0_497:
        mov r8d, edi
        inc edi
        mov dword[rsi + 4*r8], ecx
ar_LBB0_498:
        inc rcx
        add rdx, 64
        jmp ar_LBB0_494
ar_LBB0_499:
        lea rdi, [ar_L_str_51]
        mov rsi, rbx
        jmp ar_LBB0_427
ar_LBB0_500:
        lea rdi, [ar_L_str_88]
        jmp ar_LBB0_534
ar_LBB0_501:
        lea rdi, [ar_L_str_33]
        jmp ar_LBB0_113
ar_LBB0_502:
        lea rdi, [ar_L_str_51]
        jmp ar_LBB0_503
ar_LBB0_504:
        lea rdi, [ar_L_str_34]
        jmp ar_LBB0_113
ar_LBB0_505:
        cmp dword[rbp - 128], 0
        je ar_LBB0_539
        test byte[newer_only], 1
        je ar_LBB0_539
        test byte[replaced], 1
        jne ar_LBB0_539
        cmp dword[rbp - 64], 0
        jne ar_LBB0_539
        mov dword[rbp - 80], 0
        cmp dword[rbp - 100], 0
        jne ar_LBB0_430
        jmp ar_LBB0_539
ar_LBB0_510:
        lea rdi, [ar_L_str_21]
        jmp ar_LBB0_487
ar_LBB0_511:
        movsxd rax, dword[rbp - 96]
        lea rcx, [paths]
        mov rsi, qword[rcx + 8*rax]
        lea rdi, [ar_L_str_88]
        jmp ar_LBB0_548
ar_LBB0_512:
        mov eax, dword[rbp - 96]
        cmp dword[rbp - 112], eax
        sete al
        cmp r13b, 100
        setne bl
        and bl, al
        xor r12d, r12d
        push 1
        pop rax
        mov dword[rbp - 80], eax
        lea r15, [members]
        mov dword[rbp - 48], 0
ar_LBB0_513:
        mov eax, dword[count]
        cmp r12, rax
        jae ar_LBB0_535
        cmp dword[r15 + 28], 0
        setne al
        or al, bl
        je ar_LBB0_520
        mov eax, dword[verbose]
        cmp r13b, 112
        je ar_LBB0_524
        cmp dword[rbp - 120], 116
        jne ar_LBB0_527
        test eax, eax
        je ar_LBB0_519
        mov esi, dword[r15 + 16]
        lea r14, [rbp - 240]
        mov rdi, r14
        call decimal
        mov ecx, eax
        lea esi, [rax + 1]
        mov byte[rbp + rcx - 240], 32
        mov rdi, r14
        call output
        test eax, eax
        je ar_LBB0_430
ar_LBB0_519:
        mov rdi, qword[r15]
        call print
        lea rdi, [ar_L_str_17]
        call print
        jmp ar_LBB0_529
ar_LBB0_520:
        cmp r13b, 100
        jne ar_LBB0_529
        mov edi, dword[rbp - 48]
        cmp r12, rdi
        je ar_LBB0_523
        shl rdi, 6
        lea rax, [members]
        add rdi, rax
        mov rsi, r15
        push 64
        pop rdx
        call copy
ar_LBB0_523:
        inc dword[rbp - 48]
        jmp ar_LBB0_529
ar_LBB0_524:
        test eax, eax
        je ar_LBB0_526
        mov rsi, qword[r15]
        push 112
        pop rdi
        call action
ar_LBB0_526:
        mov rdi, qword[r15 + 8]
        mov esi, dword[r15 + 16]
        call output
        test eax, eax
        jne ar_LBB0_529
        jmp ar_LBB0_551
ar_LBB0_527:
        test eax, eax
        je ar_LBB0_529
        mov rsi, qword[r15]
        push 100
        pop rdi
        call action
ar_LBB0_529:
        inc r12
        add r15, 64
        jmp ar_LBB0_513
ar_LBB0_530:
        xor esi, esi
        call extract
        test eax, eax
        jne ar_LBB0_428
        jmp ar_LBB0_537
ar_LBB0_531:
        lea rdi, [ar_L_str_61]
        jmp ar_LBB0_534
ar_LBB0_532:
        lea rdi, [ar_L_str_62]
        jmp ar_LBB0_534
ar_LBB0_533:
        lea rdi, [ar_L_str_11]
ar_LBB0_534:
        mov rsi, rbx
        jmp ar_LBB0_407
ar_LBB0_535:
        cmp r13b, 100
        jne ar_LBB0_537
        mov eax, dword[rbp - 48]
        mov dword[count], eax
        jmp ar_LBB0_539
ar_LBB0_537:
        cmp r13b, 100
        je ar_LBB0_539
        mov dword[rbp - 80], 0
        cmp dword[rbp - 64], 0
        je ar_LBB0_430
ar_LBB0_539:
        xor esi, esi
        cmp dword[rbp - 128], 0
        sete sil
        mov edi, dword[rbp - 100]
        call rebuild
        jmp ar_LBB0_429
ar_LBB0_540:
        lea rdi, [ar_L_str_94]
        jmp ar_LBB0_547
ar_LBB0_541:
        lea rdi, [ar_L_str_11]
        jmp ar_LBB0_547
ar_LBB0_542:
        lea rdi, [ar_L_str_59]
        jmp ar_LBB0_487
ar_LBB0_543:
        lea rdi, [ar_L_str_60]
ar_LBB0_503:
        mov rsi, r12
        jmp ar_LBB0_407
ar_LBB0_544:
        lea rdi, [ar_L_str_59]
        xor esi, esi
        jmp ar_LBB0_548
ar_LBB0_545:
        lea rdi, [ar_L_str_14]
        mov rsi, r14
        jmp ar_LBB0_407
ar_LBB0_546:
        lea rdi, [ar_L_str_95]
ar_LBB0_547:
        mov rsi, qword[rbp - 72]
ar_LBB0_548:
        call error
        jmp ar_LBB0_430
ar_LBB0_549:
        lea rax, [paths]
        mov rcx, qword[rbp - 96]
        mov rsi, qword[rax + 8*rcx]
        lea rdi, [ar_L_str_11]
        jmp ar_LBB0_548
ar_LBB0_550:
        movsxd rax, dword[rbp - 96]
        lea rcx, [paths]
        mov rsi, qword[rcx + 8*rax]
        lea rdi, [ar_L_str_51]
        jmp ar_LBB0_548
ar_LBB0_551:
        mov rsi, qword[r15]
        lea rdi, [ar_L_str_64]
        jmp ar_LBB0_548
usage:
        push rbp
        mov rbp, rsp
        lea rdi, [ar_L_str_18]
        pop rbp
        jmp print
same:
        push rbp
        mov rbp, rsp
        xor eax, eax
ar_LBB2_1:
        mov cl, byte[rdi + rax]
        mov dl, byte[rsi + rax]
        test cl, cl
        je ar_LBB2_4
        cmp cl, dl
        jne ar_LBB2_4
        inc rax
        jmp ar_LBB2_1
ar_LBB2_4:
        xor eax, eax
        cmp cl, dl
        sete al
        pop rbp
        ret
print:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov rbx, rdi
        call length
        mov r14d, eax
ar_LBB3_1:
        test r14, r14
        je ar_LBB3_3
        mov rdi, rbx
        mov rsi, r14
        call console_out
        add rbx, rax
        sub r14, rax
        test rax, rax
        jg ar_LBB3_1
ar_LBB3_3:
        pop rbx
        pop r14
        pop rbp
        ret
error:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov rbx, rsi
        mov r14, rdi
        lea rdi, [ar_L_str_27]
        call print
        mov rdi, r14
        call print
        test rbx, rbx
        je ar_LBB4_2
        lea rdi, [ar_L_str_28]
        call print
        mov rdi, rbx
        call print
ar_LBB4_2:
        lea rdi, [ar_L_str_17]
        pop rbx
        pop r14
        pop rbp
        jmp print
base:
        push rbp
        mov rbp, rsp
        mov rax, rdi
        lea rcx, [rdi + 1]
ar_LBB5_1:
        movzx edx, byte[rcx - 1]
        cmp edx, 47
        je ar_LBB5_5
        cmp edx, 92
        je ar_LBB5_5
        test edx, edx
        jne ar_LBB5_6
        jmp ar_LBB5_4
ar_LBB5_5:
        mov rax, rcx
ar_LBB5_6:
        inc rcx
        jmp ar_LBB5_1
ar_LBB5_4:
        pop rbp
        ret
valid_member:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov dword[rbp - 44], edx
        mov r15d, esi
        lea eax, [r15 - 256]
        xor r14d, r14d
        cmp eax, -255
        jb ar_LBB6_21
        mov r12, rdi
        mov r13d, r15d
        cmp byte[rdi + r13 - 1], 47
        je ar_LBB6_21
        xor ebx, ebx
        cmp byte[r12], 47
        sete bl
        push 1
        pop r14
ar_LBB6_3:
        cmp ebx, r15d
        jae ar_LBB6_21
        mov edi, ebx
        xor esi, esi
        mov rax, rdi
ar_LBB6_5:
        cmp rax, r13
        jae ar_LBB6_15
        cmp byte[r12 + rax], 47
        je ar_LBB6_8
        inc rax
        inc esi
        jmp ar_LBB6_5
ar_LBB6_8:
        cmp esi, 1
        jne ar_LBB6_13
        cmp byte[r12 + rdi], 46
        jne ar_LBB6_12
ar_LBB6_10:
        mov ebx, eax
        jmp ar_LBB6_11
ar_LBB6_13:
        cmp dword[rbp - 44], 0
        je ar_LBB6_15
        cmp esi, 2
        jne ar_LBB6_15
        cmp byte[r12 + rdi], 46
        jne ar_LBB6_18
        movsxd rcx, ebx
        cmp byte[r12 + rcx + 1], 46
        je ar_LBB6_10
ar_LBB6_18:
        mov ebx, eax
        push 2
        pop rsi
        jmp ar_LBB6_19
ar_LBB6_15:
        mov ebx, eax
ar_LBB6_19:
        add rdi, r12
        call safe_name
        test eax, eax
        je ar_LBB6_20
ar_LBB6_11:
        inc ebx
        jmp ar_LBB6_3
ar_LBB6_12:
        mov ebx, eax
        mov esi, r14d
        jmp ar_LBB6_19
ar_LBB6_20:
        xor r14d, r14d
ar_LBB6_21:
        mov eax, r14d
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
length:
        push rbp
        mov rbp, rsp
        push -1
        pop rax
ar_LBB7_1:
        inc eax
        cmp byte[rdi + rax], 0
        jne ar_LBB7_1
        pop rbp
        ret
snapshot:
        push rbp
        mov rbp, rsp
        xor ecx, ecx
        xor r8d, r8d
        pop rbp
        jmp snapshot_date
read_archive:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 56
        mov rax, r9
        mov r14, rcx
        mov r15, rdi
        lea r9, [rbp - 96]
        mov rdi, rsi
        mov esi, edx
        mov rdx, rcx
        mov rcx, r8
        mov qword[rbp - 72], rax
        mov r8, rax
        call parse
        test eax, eax
        je ar_LBB9_1
        mov rax, qword[rbp + 16]
        test rax, rax
        je ar_LBB9_4
        mov rcx, qword[rbp - 80]
        mov qword[rax + 16], rcx
        movups xmm0, dqword[rbp - 96]
        movups dqword[rax], xmm0
ar_LBB9_4:
        cmp dword[rbp - 80], 0
        je ar_LBB9_30
        lea rdx, [read_archive.parent]
        xor ebx, ebx
        mov rdi, r15
        xor esi, esi
        call absolute_path
        test eax, eax
        je ar_LBB9_31
        lea rax, [rbp - 64]
        and qword[rax], 0
        lea rax, [rbp - 48]
        and dword[rax], 0
        xor eax, eax
        mov qword[rbp - 56], rax
        push -1
        pop r12
        xor r13d, r13d
        mov dword[rbp - 44], 0
ar_LBB9_7:
        mov rax, qword[rbp - 72]
        mov eax, dword[rax]
        inc r12
        cmp r12, rax
        jae ar_LBB9_29
        mov rdi, qword[r14]
        lea rbx, [read_archive.parent]
        mov rsi, rbx
        lea r15, [read_archive.filename]
        mov rdx, r15
        call absolute_path
        test eax, eax
        je ar_LBB9_1
        mov rdi, r15
        mov rsi, rbx
        call folded
        test eax, eax
        jne ar_LBB9_1
        mov r15, qword[rbp - 56]
        test r15, r15
        lea rbx, [read_archive.filename]
        je ar_LBB9_13
        lea rdi, [read_archive.last]
        mov rsi, rbx
        call same
        test eax, eax
        je ar_LBB9_13
        mov ecx, dword[rbp - 44]
        jmp ar_LBB9_15
ar_LBB9_13:
        mov rdi, r15
        call release
        sub dword[allocated], r13d
        mov rdi, rbx
        lea rsi, [rbp - 64]
        lea rdx, [rbp - 48]
        call snapshot
        cmp eax, 1
        jne ar_LBB9_1
        mov rdi, rbx
        call length
        lea edx, [rax + 1]
        lea rdi, [read_archive.last]
        mov rsi, rbx
        call copy
        xor ecx, ecx
        mov r15, qword[rbp - 64]
ar_LBB9_15:
        mov r13d, dword[rbp - 48]
        mov dword[r14 + 16], r13d
        mov edx, dword[r14 + 32]
        test edx, edx
        mov rax, r15
        mov qword[rbp - 56], r15
        je ar_LBB9_16
        test ecx, ecx
        jne ar_LBB9_25
        mov r15, qword[read_archive.nested]
        test r15, r15
        jne ar_LBB9_20
        mov edi, 1310728
        call reserve
        mov r15, rax
        mov qword[read_archive.nested], rax
ar_LBB9_20:
        test r15, r15
        je ar_LBB9_1
        cmp r13d, 8
        jb ar_LBB9_1
        mov dword[rbp - 44], r13d
        mov r13, qword[rbp - 56]
        mov rdi, r13
        lea rsi, [magic]
        push 8
        pop rdx
        call equal
        test eax, eax
        je ar_LBB9_1
        lea rcx, [r15 + 262144]
        lea r8, [r15 + 1310720]
        xor ebx, ebx
        mov rdi, r13
        mov r13d, dword[rbp - 44]
        mov esi, r13d
        mov rdx, r15
        xor r9d, r9d
        call parse
        test eax, eax
        je ar_LBB9_31
        mov edx, dword[r14 + 32]
ar_LBB9_25:
        mov rdi, qword[read_archive.nested]
        mov esi, dword[rdi + 1310720]
        call find_header
        test rax, rax
        je ar_LBB9_1
        mov rbx, rax
        mov rax, qword[r14]
        mov qword[r14 + 40], rax
        mov r15, qword[rbx]
        mov rdi, r15
        call length
        lea esi, [rax + 1]
        mov rdi, r15
        call thin_keep
        mov qword[r14], rax
        test rax, rax
        je ar_LBB9_1
        mov rdi, qword[rbx + 8]
        mov esi, dword[rbx + 16]
        mov dword[r14 + 16], esi
        push 1
        pop rax
        mov dword[rbp - 44], eax
        jmp ar_LBB9_28
ar_LBB9_16:
        mov dword[rbp - 44], ecx
        mov esi, r13d
        mov rdi, r15
ar_LBB9_28:
        lea rbx, [r14 + 64]
        call thin_keep
        mov qword[r14 + 8], rax
        mov r14, rbx
        mov ebx, 0
        test rax, rax
        jne ar_LBB9_7
        jmp ar_LBB9_31
ar_LBB9_1:
        xor ebx, ebx
        jmp ar_LBB9_31
ar_LBB9_29:
        mov rdi, qword[rbp - 56]
        call release
        sub dword[allocated], r13d
ar_LBB9_30:
        push 1
        pop rbx
ar_LBB9_31:
        mov eax, ebx
        add rsp, 56
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
rebuild:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 136
        mov dword[rbp - 116], esi
        mov dword[rbp - 68], edi
        lea rax, [rbp - 112]
        and qword[rax + 16], 0
        xorps xmm0, xmm0
        movaps dqword[rax], xmm0
        push 8
        pop r14
        xor r13d, r13d
        lea rbx, [members]
        xor eax, eax
        mov qword[rbp - 48], rax
ar_LBB10_1:
        mov eax, dword[count]
        cmp r13, rax
        jae ar_LBB10_21
        mov rdi, rbx
        lea rsi, [rbp - 112]
        call exports
        test eax, eax
        je ar_LBB10_3
        mov qword[rbp - 64], r14
        mov r14, qword[rbx]
        mov rdi, r14
        call length
        cmp dword[ar_format+16], 0
        je ar_LBB10_13
        test r13, r13
        je ar_LBB10_6
        mov rsi, qword[rbx - 24]
        mov r12, qword[rbx + 40]
        test r12, r12
        mov rdi, r12
        cmove rdi, r14
        test rsi, rsi
        jne ar_LBB10_10
        mov rsi, qword[rbx - 64]
ar_LBB10_10:
        call same
        test eax, eax
        je ar_LBB10_7
        mov eax, dword[rbx - 40]
        mov dword[rbx + 24], eax
        jmp ar_LBB10_12
ar_LBB10_13:
        mov r12d, eax
        cmp dword[ar_format], 0
        je ar_LBB10_17
        mov rdi, r14
        mov esi, r12d
        xor edx, edx
        call bsd_index
        test eax, eax
        jne ar_LBB10_15
        mov r14, qword[rbp - 64]
        push 4
        pop rcx
        sub ecx, r12d
        sub ecx, r14d
        and ecx, 7
        add ecx, r12d
        mov dword[rbx + 24], ecx
        mov eax, dword[ar_format+4]
        mov edx, dword[rbx + 16]
        mov esi, edx
        neg esi
        and esi, 7
        test eax, eax
        cmove esi, eax
        add esi, edx
        add esi, ecx
        mov eax, esi
        and eax, 1
        lea r15d, [rax + rsi]
        add r15d, 60
        jmp ar_LBB10_20
ar_LBB10_6:
        mov r12, qword[members+40]
ar_LBB10_7:
        mov r15, qword[rbp - 48]
        mov dword[rbx + 24], r15d
        test r12, r12
        cmovne r14, r12
        mov rdi, r14
        call length
        add r15d, eax
        add r15d, 2
        mov qword[rbp - 48], r15
ar_LBB10_12:
        push 60
        pop r15
ar_LBB10_19:
        mov r14, qword[rbp - 64]
ar_LBB10_20:
        mov eax, r15d
        add r14, rax
        inc r13
        add rbx, 64
        jmp ar_LBB10_1
ar_LBB10_17:
        mov eax, dword[rbx + 16]
        mov ecx, eax
        and ecx, 1
        lea r15d, [rax + rcx]
        add r15d, 60
        mov rdi, r14
        mov esi, r12d
        call gnu_long
        test eax, eax
        je ar_LBB10_19
        mov rax, qword[rbp - 48]
        mov dword[rbx + 24], eax
        add eax, r12d
        add eax, 2
        mov qword[rbp - 48], rax
        jmp ar_LBB10_19
ar_LBB10_21:
        lea rdi, [rbp - 112]
        call index_bytes
        mov ebx, eax
        cmp dword[rbp - 68], 0
        je ar_LBB10_22
        cmp dword[ar_format], 0
        mov r15, qword[rbp - 48]
        je ar_LBB10_25
        lea eax, [rbx + 7]
        and eax, -8
        add eax, 20
        jmp ar_LBB10_26
ar_LBB10_3:
        mov rdi, rbx
        call is_coff
        test eax, eax
        lea rax, [ar_L_str_100]
        lea rdi, [ar_L_str_99]
        cmove rdi, rax
        mov rsi, qword[rbx]
        jmp ar_LBB10_102
ar_LBB10_22:
        mov r15, qword[rbp - 48]
        jmp ar_LBB10_27
ar_LBB10_25:
        mov eax, ebx
        and eax, 1
        add eax, ebx
ar_LBB10_26:
        add eax, 60
        add r14, rax
ar_LBB10_27:
        mov r12d, r15d
        and r12d, 1
        test r15d, r15d
        lea eax, [r15 + r12 + 60]
        mov edi, eax
        cmove edi, r15d
        add rdi, r14
        cmp rdi, 67108865
        jb ar_LBB10_29
        mov rsi, qword[target]
        lea rdi, [ar_L_str_102]
        jmp ar_LBB10_102
ar_LBB10_29:
        mov dword[rbp - 64], eax
        mov qword[rbp - 176], rdi
        call sparse
        test rax, rax
        je ar_LBB10_30
        mov r14, rax
        mov qword[rbp - 128], rbx
        cmp dword[ar_format+16], 0
        lea rax, [magic]
        lea rsi, [thin_magic]
        cmove rsi, rax
        push 8
        pop rbx
        mov rdi, r14
        mov edx, ebx
        call copy
        cmp dword[rbp - 68], 0
        mov qword[rbp - 80], r14
        je ar_LBB10_39
        mov r13d, dword[ar_format+8]
        xor eax, eax
        test r13d, r13d
        setne al
        lea r15d, [4*rax + 4]
        mov ebx, dword[rbp - 112]
        call record_size
        mov rcx, r14
        mov r14d, eax
        imul r14d, ebx
        lea rdi, [rcx + 8]
        cmp dword[ar_format], 0
        mov dword[rbp - 88], r15d
        mov eax, r15d
        mov qword[rbp - 56], rax
        mov eax, r14d
        mov qword[rbp - 136], rax
        je ar_LBB10_37
        mov rax, qword[rbp - 128]
        lea ecx, [rax + 7]
        and ecx, -8
        cmp dword[ar_format+12], 0
        lea rax, [ar_L_str_91]
        lea rdx, [ar_L_str_90]
        cmove rdx, rax
        lea rax, [ar_L_str_93]
        lea rsi, [ar_L_str_92]
        cmove rsi, rax
        test r13d, r13d
        cmovne rsi, rdx
        push 20
        pop rdx
        mov r13, rcx
        call bsd_header
        mov r15, qword[rbp - 80]
        lea rbx, [r15 + 88]
        mov rdi, rbx
        mov esi, dword[rbp - 88]
        mov edx, r14d
        call store_word
        mov rax, qword[rbp - 56]
        add r15, rax
        add r15, 88
        mov r14, qword[rbp - 136]
        lea rdi, [r15 + r14]
        mov edx, dword[rbp - 108]
        mov esi, dword[rbp - 88]
        call store_word
        mov eax, dword[rbp - 128]
        mov rdx, qword[rbp - 56]
ar_LBB10_34:
        cmp rax, r13
        jae ar_LBB10_35
        mov byte[rbx + rax], 0
        inc rax
        jmp ar_LBB10_34
ar_LBB10_15:
        lea rdi, [ar_L_str_101]
        mov rsi, r14
        jmp ar_LBB10_102
ar_LBB10_35:
        mov qword[rbp - 104], r15
        lea rax, [rbx + 2*rdx]
        add rax, r14
        mov qword[rbp - 96], rax
        mov rbx, r13
        add ebx, 88
        mov r14, qword[rbp - 80]
        jmp ar_LBB10_38
ar_LBB10_37:
        test r13d, r13d
        lea rax, [ar_L_str_73]
        lea rsi, [ar_L_str_89]
        cmove rsi, rax
        mov r14, qword[rbp - 128]
        mov edx, r14d
        call header
        mov r15, qword[rbp - 80]
        lea rdi, [r15 + 68]
        mov esi, dword[rbp - 88]
        mov edx, ebx
        call store_word
        mov rax, qword[rbp - 56]
        add rax, r15
        add rax, 68
        mov qword[rbp - 104], rax
        mov rcx, qword[rbp - 136]
        add rcx, rax
        mov qword[rbp - 96], rcx
        mov eax, r14d
        and eax, 1
        lea ebx, [r14 + rax]
        add ebx, 68
        mov r14, r15
ar_LBB10_38:
        and qword[rbp - 112], 0
        mov r15, qword[rbp - 48]
ar_LBB10_39:
        mov edi, ebx
        add rdi, r14
        test r15d, r15d
        je ar_LBB10_40
        lea rsi, [ar_L_str_103]
        mov edx, r15d
        mov r13, rdi
        call header
        cmp dword[ar_format+16], 0
        je ar_LBB10_43
        lea rdi, [r13 + 48]
        add r12d, r15d
        mov rsi, r12
        call decimal
ar_LBB10_43:
        add r13, 60
        mov qword[rbp - 56], r13
        add ebx, dword[rbp - 64]
        jmp ar_LBB10_44
ar_LBB10_40:
        mov qword[rbp - 56], rdi
ar_LBB10_44:
        xor r12d, r12d
ar_LBB10_45:
        mov eax, dword[count]
        mov r13d, ebx
        cmp r12, rax
        mov qword[rbp - 64], rbx
        jae ar_LBB10_65
        mov qword[rbp - 48], r12
        shl r12, 6
        lea rax, [members]
        lea r15, [rax + r12]
        mov dword[r12 + rax + 20], ebx
        cmp dword[rbp - 68], 0
        je ar_LBB10_48
        mov rdi, r15
        lea rsi, [rbp - 112]
        call exports
        test eax, eax
        je ar_LBB10_104
ar_LBB10_48:
        add r13, r14
        cmp dword[ar_format+16], 0
        je ar_LBB10_54
        mov rdi, r13
        lea rsi, [ar_L_str_73]
        xor edx, edx
        call header
        mov rdi, r13
        mov rsi, r15
        call member_date
        lea rdi, [r13 + 48]
        lea r14, [members]
        mov esi, dword[r12 + r14 + 16]
        call decimal
        lea rdi, [r13 + 1]
        mov esi, dword[r12 + r14 + 24]
        call decimal
        cmp dword[r12 + r14 + 32], 0
        je ar_LBB10_51
        lea rcx, [r12 + r14]
        add rcx, 32
        lea edx, [rax + 1]
        add eax, 2
        mov byte[r13 + rdx], 58
        add rax, r13
        mov esi, dword[rcx]
        mov rdi, rax
        call decimal
ar_LBB10_51:
        mov rbx, qword[r12 + r14 + 40]
        test rbx, rbx
        jne ar_LBB10_53
        mov rbx, qword[r15]
ar_LBB10_53:
        lea r15, [r12 + r14]
        add r15, 24
        mov rdi, rbx
        call length
        mov r14d, eax
        mov edi, dword[r15]
        mov r12, qword[rbp - 56]
        add rdi, r12
        mov rsi, rbx
        mov edx, eax
        call copy
        mov eax, dword[r15]
        add rax, r12
        mov edi, r14d
        add rdi, rax
        lea rsi, [ar_L_str_105]
        push 2
        pop rdx
        call copy
        push 60
        pop rax
ar_LBB10_63:
        mov r14, qword[rbp - 80]
        mov rbx, qword[rbp - 64]
        mov r12, qword[rbp - 48]
        jmp ar_LBB10_64
ar_LBB10_54:
        cmp dword[ar_format], 0
        lea rbx, [members]
        je ar_LBB10_59
        mov eax, dword[ar_format+4]
        lea r14, [r12 + rbx]
        add r14, 16
        mov ecx, dword[r14]
        mov edx, dword[r14 + 8]
        mov ebx, ecx
        neg ebx
        and ebx, 7
        test eax, eax
        cmove ebx, eax
        mov rsi, qword[r15]
        add ecx, ebx
        mov rdi, r13
        call bsd_header
        mov rdi, r13
        mov rsi, r15
        call member_date
        mov eax, dword[r14 + 8]
        add rax, r13
        add rax, 60
        xor ecx, ecx
        mov r12, qword[rbp - 48]
ar_LBB10_56:
        cmp ebx, ecx
        je ar_LBB10_57
        mov edx, dword[r14]
        add edx, ecx
        mov byte[rax + rdx], 10
        inc ecx
        jmp ar_LBB10_56
ar_LBB10_57:
        add ebx, dword[r14 + 8]
        add ebx, dword[r14]
        mov eax, ebx
        and eax, 1
        add eax, ebx
        add eax, 60
        mov r14, qword[rbp - 80]
        mov rbx, qword[rbp - 64]
ar_LBB10_64:
        add ebx, eax
        inc r12
        jmp ar_LBB10_45
ar_LBB10_59:
        mov edx, dword[r12 + rbx + 16]
        mov rdi, r13
        lea rsi, [ar_L_str_106]
        call header
        mov rdi, r13
        mov rsi, r15
        call member_date
        mov r14, qword[r15]
        mov rdi, r14
        call length
        mov ebx, eax
        mov rdi, r14
        mov esi, eax
        call gnu_long
        mov r14d, ebx
        test eax, eax
        je ar_LBB10_61
        mov byte[r13], 47
        inc r13
        lea rax, [members]
        mov esi, dword[r12 + rax + 24]
        mov rdi, r13
        call decimal
        lea rax, [members]
        mov edi, dword[r12 + rax + 24]
        mov r13, qword[rbp - 56]
        add rdi, r13
        mov rsi, qword[r15]
        mov edx, ebx
        call copy
        lea rbx, [members]
        mov eax, dword[r12 + rbx + 24]
        add rax, r13
        add r14, rax
        mov rdi, r14
        lea rsi, [ar_L_str_105]
        push 2
        pop rdx
        call copy
        mov rax, rbx
        jmp ar_LBB10_62
ar_LBB10_61:
        mov rsi, qword[r15]
        mov rdi, r13
        mov edx, ebx
        call copy
        mov byte[r13 + r14], 47
        lea rax, [members]
ar_LBB10_62:
        add rax, r12
        add rax, 16
        mov eax, dword[rax]
        mov ecx, eax
        and ecx, 1
        add eax, ecx
        add eax, 60
        jmp ar_LBB10_63
ar_LBB10_65:
        cmp dword[rbp - 68], 0
        je ar_LBB10_77
        cmp dword[ar_format+12], 0
        je ar_LBB10_77
        mov eax, dword[rbp - 112]
        mov qword[rbp - 56], rax
        cmp rax, 2
        jb ar_LBB10_77
        call record_size
        mov dword[rbp - 48], eax
        mov rax, qword[rbp - 56]
        mov r14d, eax
        shr r14d, 1
        dec r14d
        lea r15, [rbp - 112]
ar_LBB10_69:
        cmp r14d, -1
        je ar_LBB10_70
        mov rdi, r15
        mov esi, r14d
        mov rdx, qword[rbp - 56]
        mov ecx, dword[rbp - 48]
        call ranlib_sift
        dec r14d
        jmp ar_LBB10_69
ar_LBB10_104:
        mov rsi, qword[r15]
        lea rdi, [ar_L_str_104]
        jmp ar_LBB10_102
ar_LBB10_70:
        lea rax, [rbp - 112]
        mov rax, qword[rax + 8]
        mov qword[rbp - 88], rax
        mov rax, qword[rbp - 56]
        lea r12d, [rax - 1]
        mov ebx, dword[rbp - 48]
        imul ebx, r12d
        mov r15d, r12d
        mov r14d, dword[rbp - 48]
ar_LBB10_71:
        sub r15d, 1
        jb ar_LBB10_73
        mov esi, ebx
        mov rdi, qword[rbp - 88]
        add rsi, rdi
        mov edx, r14d
        call ranlib_swap
        lea rdi, [rbp - 112]
        xor esi, esi
        mov edx, r12d
        mov ecx, r14d
        call ranlib_sift
        sub ebx, r14d
        mov r12d, r15d
        jmp ar_LBB10_71
ar_LBB10_73:
        mov edi, dword[rbp - 108]
        call reserve
        mov qword[rbp - 168], rax
        test rax, rax
        je ar_LBB10_30
        mov eax, dword[rbp - 48]
        shr eax, 1
        mov dword[rbp - 140], eax
        xor ecx, ecx
        mov rax, qword[rbp - 96]
        mov qword[rbp - 160], rax
        xor r14d, r14d
ar_LBB10_75:
        sub qword[rbp - 56], 1
        jb ar_LBB10_76
        mov r12d, ecx
        add r12, qword[rbp - 88]
        xor edx, edx
        cmp dword[ar_format+20], 0
        sete dl
        mov rdi, r12
        mov qword[rbp - 136], r14
        mov r14d, dword[rbp - 140]
        mov esi, r14d
        mov dword[rbp - 148], ecx
        call ar_word
        mov r15d, eax
        add r15, qword[rbp - 160]
        mov rdi, r15
        call length
        mov ebx, eax
        lea eax, [rbx + 1]
        mov dword[rbp - 144], eax
        mov rdi, r12
        mov esi, r14d
        mov r14, qword[rbp - 136]
        mov edx, r14d
        call store_word
        mov edi, r14d
        add rdi, qword[rbp - 168]
        mov rsi, r15
        mov edx, dword[rbp - 144]
        call copy
        mov ecx, dword[rbp - 148]
        add r14d, ebx
        inc r14d
        add ecx, dword[rbp - 48]
        jmp ar_LBB10_75
ar_LBB10_30:
        lea rdi, [ar_L_str_21]
        xor esi, esi
        jmp ar_LBB10_102
ar_LBB10_76:
        mov rdi, qword[rbp - 160]
        mov rbx, qword[rbp - 168]
        mov rsi, rbx
        mov edx, r14d
        call copy
        mov rdi, rbx
        call release
        mov r14, qword[rbp - 80]
        mov rbx, qword[rbp - 64]
ar_LBB10_77:
        cmp qword[rbp - 176], r13
        jne ar_LBB10_80
        cmp dword[rbp - 68], 0
        je ar_LBB10_82
        lea rdi, [rbp - 112]
        call index_bytes
        cmp dword[rbp - 128], eax
        jne ar_LBB10_80
ar_LBB10_82:
        cmp dword[ar_format+16], 0
        mov rdi, qword[target]
        je ar_LBB10_84
        mov rsi, r14
        mov edx, ebx
        mov ecx, dword[rbp - 116]
        call publish
ar_LBB10_99:
        mov ebx, eax
        jmp ar_LBB10_100
ar_LBB10_80:
        mov rsi, qword[target]
        lea rdi, [ar_L_str_107]
ar_LBB10_102:
        call error
        push 1
        pop rax
ar_LBB10_103:
        add rsp, 136
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ar_LBB10_84:
        mov r12, rbx
        call response_alias
        xor ebx, ebx
        test eax, eax
        jne ar_LBB10_100
        mov rsi, qword[target]
        mov edx, dword[rbp - 116]
        xor ebx, ebx
        push 6
        pop rdi
        xor ecx, ecx
        call ar_mutate
        test rax, rax
        jne ar_LBB10_100
        xor ebx, ebx
        lea r14, [members+24]
        xor ecx, ecx
ar_LBB10_87:
        mov eax, dword[count]
        mov edi, ecx
        cmp rbx, rax
        jae ar_LBB10_98
        cmp dword[ar_format], 0
        je ar_LBB10_89
        mov eax, dword[r14]
        jmp ar_LBB10_91
ar_LBB10_89:
        xor eax, eax
ar_LBB10_91:
        mov r15d, dword[r14 - 4]
        add r15d, 60
        add r15d, eax
        mov esi, r15d
        sub esi, ecx
        jb ar_LBB10_96
        mov eax, r12d
        sub eax, r15d
        jb ar_LBB10_96
        cmp dword[r14 - 8], eax
        ja ar_LBB10_96
        add rdi, qword[rbp - 80]
        call append_bytes
        test eax, eax
        je ar_LBB10_96
        mov rdi, qword[r14 - 16]
        mov esi, dword[r14 - 8]
        call append_bytes
        test eax, eax
        je ar_LBB10_96
        add r15d, dword[r14 - 8]
        inc rbx
        add r14, 64
        mov ecx, r15d
        jmp ar_LBB10_87
ar_LBB10_96:
        xor edi, edi
        call finish_write
        mov ebx, eax
        mov r14, qword[rbp - 80]
ar_LBB10_100:
        mov rdi, r14
        call release
        xor eax, eax
        test ebx, ebx
        jne ar_LBB10_103
        mov rsi, qword[target]
        lea rdi, [ar_L_str_108]
        jmp ar_LBB10_102
ar_LBB10_98:
        mov r14, qword[rbp - 80]
        mov rax, r14
        add rax, rdi
        mov rsi, r12
        sub esi, ecx
        mov rdi, rax
        call append_bytes
        mov edi, eax
        call finish_write
        jmp ar_LBB10_99
expand_arg:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 40
        mov r12, rdi
        cmp byte[rdi], 64
        jne ar_LBB11_52
        cmp byte[r12 + 1], 0
        je ar_LBB11_52
        lea rbx, [r12 + 1]
        cmp esi, 32
        je ar_LBB11_8
        cmp dword[response_count], 1999
        je ar_LBB11_8
        mov dword[rbp - 44], esi
        mov eax, esi
        mov qword[rbp - 72], rax
        lea r15, [8*rax]
        xor r13d, r13d
        lea r14, [active]
ar_LBB11_5:
        cmp r15, r13
        je ar_LBB11_11
        mov rdi, qword[r13 + r14]
        mov rsi, rbx
        call same_path
        add r13, 8
        test eax, eax
        je ar_LBB11_5
        lea rdi, [ar_L_str_20]
        jmp ar_LBB11_9
ar_LBB11_8:
        lea rdi, [ar_L_str_19]
ar_LBB11_9:
        mov rsi, rbx
        jmp ar_LBB11_10
ar_LBB11_11:
        mov r13, qword[response_text]
        test r13, r13
        jne ar_LBB11_15
        mov edi, 1050575
        call sparse
        mov r13, rax
        mov qword[response_text], rax
        test rax, rax
        je ar_LBB11_13
ar_LBB11_15:
        mov eax, dword[response_bytes]
        lea r15, [rax + r13]
        mov ecx, dword[response_count]
        mov qword[rbp - 56], rcx
        add r15, rcx
        mov edx, 1048576
        mov qword[rbp - 64], rax
        sub edx, eax
        mov rdi, rbx
        mov rsi, r15
        call load_bounded
        cmp rax, -3
        mov esi, dword[rbp - 44]
        jne ar_LBB11_16
ar_LBB11_52:
        mov eax, dword[arg_count]
        cmp rax, 2048
        jne ar_LBB11_54
        lea rdi, [ar_L_str_26]
ar_LBB11_14:
        xor esi, esi
ar_LBB11_10:
        call error
        push 1
        pop r12
        jmp ar_LBB11_56
ar_LBB11_54:
        lea ecx, [rax + 1]
        mov dword[arg_count], ecx
        lea rcx, [paths]
        mov qword[rcx + 8*rax], r12
ar_LBB11_55:
        xor r12d, r12d
ar_LBB11_56:
        mov eax, r12d
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ar_LBB11_16:
        test rax, rax
        js ar_LBB11_17
        mov rcx, qword[rbp - 72]
        mov qword[r14 + 8*rcx], rbx
        mov ecx, dword[response_count]
        lea edx, [rcx + 1]
        mov dword[response_count], edx
        lea rdx, [responses]
        mov qword[rdx + 8*rcx], rbx
        add dword[response_bytes], eax
        mov byte[r15 + rax], 0
        mov rcx, qword[rbp - 64]
        add rcx, qword[rbp - 56]
        add r13, rcx
        xor ecx, ecx
ar_LBB11_19:
        cmp rax, rcx
        je ar_LBB11_20
        cmp byte[r13 + rcx], 0
        lea rcx, [rcx + 1]
        jne ar_LBB11_19
        lea rdi, [ar_L_str_23]
        jmp ar_LBB11_9
ar_LBB11_17:
        lea rdi, [ar_L_str_22]
        jmp ar_LBB11_9
ar_LBB11_13:
        lea rdi, [ar_L_str_21]
        jmp ar_LBB11_14
ar_LBB11_20:
        inc esi
        mov r13, 4294983168
        push 1
        pop r12
ar_LBB11_21:
        mov cl, byte[r15]
        test cl, cl
        je ar_LBB11_55
        mov rax, r15
ar_LBB11_23:
        movzx edx, cl
        lea edi, [rdx - 9]
        cmp edi, 5
        jae ar_LBB11_24
ar_LBB11_37:
        mov cl, byte[r15 + 1]
        inc r15
        inc rax
        jmp ar_LBB11_23
ar_LBB11_24:
        cmp edx, 32
        je ar_LBB11_37
        test edx, edx
        je ar_LBB11_55
        xor r9d, r9d
        mov r14, r15
        mov rdx, r15
ar_LBB11_27:
        test cl, cl
        je ar_LBB11_47
        movzx r8d, cl
        test r9b, r9b
        jne ar_LBB11_31
        cmp cl, 32
        ja ar_LBB11_31
        bt r13, r8
        jb ar_LBB11_47
ar_LBB11_31:
        lea rdi, [r14 + 1]
        cmp cl, 92
        jne ar_LBB11_38
        mov cl, byte[rdi]
        test cl, cl
        je ar_LBB11_33
        add r14, 2
        mov rdi, r14
        jmp ar_LBB11_45
ar_LBB11_38:
        cmp r9b, cl
        jne ar_LBB11_40
        xor r9d, r9d
        jmp ar_LBB11_46
ar_LBB11_40:
        test r9b, r9b
        je ar_LBB11_41
ar_LBB11_45:
        mov byte[rdx], cl
        inc rdx
ar_LBB11_46:
        mov cl, byte[rdi]
        mov r14, rdi
        jmp ar_LBB11_27
ar_LBB11_41:
        cmp cl, 34
        je ar_LBB11_42
        cmp r8d, 39
        jne ar_LBB11_45
ar_LBB11_42:
        mov r9d, ecx
        jmp ar_LBB11_46
ar_LBB11_47:
        test r9b, r9b
        jne ar_LBB11_50
        cmp r15, rdx
        je ar_LBB11_50
        mov rdi, rdx
        sub rdi, rax
        cmp rdi, 4096
        jge ar_LBB11_50
        cmp cl, 1
        sbb r14, -1
        mov byte[rdx], 0
        mov rdi, r15
        mov r15d, esi
        call expand_arg
        mov esi, r15d
        mov r15, r14
        test eax, eax
        je ar_LBB11_21
        jmp ar_LBB11_56
ar_LBB11_33:
        lea rdi, [ar_L_str_24]
ar_LBB11_34:
        mov rsi, rbx
        call error
        jmp ar_LBB11_56
ar_LBB11_50:
        lea rdi, [ar_L_str_25]
        jmp ar_LBB11_34
same_path:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov rbx, rsi
        mov r14, rdi
        cmp byte[rdi], 48
        jne ar_LBB12_2
        xor eax, eax
        cmp byte[r14 + 1], 58
        sete al
        lea r14, [r14 + 2*rax]
ar_LBB12_2:
        cmp byte[rbx], 48
        jne ar_LBB12_4
        xor eax, eax
        cmp byte[rbx + 1], 58
        sete al
        lea rbx, [rbx + 2*rax]
ar_LBB12_4:
        mov rdi, r14
        call base
        mov r15, rax
        mov rdi, rbx
        call base
        mov rdi, r15
        mov rsi, rax
        call folded
        test eax, eax
        je ar_LBB12_5
        lea rdx, [same_path.first]
        mov rdi, r14
        xor esi, esi
        call absolute_path
        push 1
        pop r14
        test eax, eax
        je ar_LBB12_9
        lea rdx, [same_path.second]
        mov rdi, rbx
        xor esi, esi
        call absolute_path
        test eax, eax
        je ar_LBB12_9
        lea rdi, [same_path.first]
        lea rsi, [same_path.second]
        call folded
        xor r14d, r14d
        test eax, eax
        setne r14b
        jmp ar_LBB12_9
ar_LBB12_5:
        xor r14d, r14d
ar_LBB12_9:
        mov eax, r14d
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
sparse:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov esi, edi
        xor ebx, ebx
        push 92
        pop rdi
        xor edx, edx
        xor ecx, ecx
        call process_call
        test rax, rax
        cmovs rax, rbx
        add rsp, 8
        pop rbx
        pop rbp
        ret
folded:
        push rbp
        mov rbp, rsp
        push rbx
        xor ecx, ecx
        push 1
        pop rdx
        xor r8d, r8d
ar_LBB14_1:
        movzx r10d, byte[rdi + r8]
        movzx r11d, byte[rsi + r8]
        lea r9d, [r10 - 97]
        lea ebx, [r10 - 32]
        cmp r9b, 26
        movzx r9d, bl
        cmovae r9d, r10d
        lea r10d, [r11 - 97]
        lea ebx, [r11 - 32]
        cmp r10b, 26
        movzx r10d, bl
        cmovae r10d, r11d
        test r9b, r9b
        cmove eax, edx
        cmp r9b, r10b
        cmovne eax, ecx
        test r9b, r9b
        je ar_LBB14_4
        cmp r9b, r10b
        jne ar_LBB14_4
        inc r8
        jmp ar_LBB14_1
ar_LBB14_4:
        pop rbx
        pop rbp
        ret
absolute_path:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov rbx, rdx
        mov r14, rdi
        xor r15d, r15d
        cmp byte[rdi], 47
        je ar_LBB15_11
        mov r13, rsi
        mov qword[rbp - 48], rbx
        cmp byte[working_dir], 0
        jne ar_LBB15_4
        lea rdi, [working_dir]
        mov esi, 4096
        call ar_getcwd
        xor ebx, ebx
        test rax, rax
        js ar_LBB15_34
        cmp byte[working_dir], 0
        je ar_LBB15_34
ar_LBB15_4:
        lea r12, [working_dir]
        test r13, r13
        cmovne r12, r13
        je ar_LBB15_6
        mov rdi, r13
        call base
        mov r15, rax
        sub r15d, r13d
        jmp ar_LBB15_7
ar_LBB15_6:
        lea rdi, [working_dir]
        call length
        mov r15d, eax
ar_LBB15_7:
        test r15d, r15d
        mov rbx, qword[rbp - 48]
        je ar_LBB15_8
        lea eax, [r15 - 1]
        cmp byte[r12 + rax], 47
        cmove r15d, eax
        jmp ar_LBB15_10
ar_LBB15_8:
        xor r15d, r15d
ar_LBB15_10:
        mov rdi, rbx
        mov rsi, r12
        mov edx, r15d
        call copy
ar_LBB15_11:
        mov rcx, r14
ar_LBB15_12:
        mov r14, rcx
ar_LBB15_13:
        movzx eax, byte[r14]
        cmp eax, 47
        jne ar_LBB15_14
        inc r14
        jmp ar_LBB15_13
ar_LBB15_14:
        mov r13d, r15d
        test eax, eax
        je ar_LBB15_33
        xor r12d, r12d
        mov ecx, eax
ar_LBB15_16:
        test cl, cl
        je ar_LBB15_19
        movzx ecx, cl
        cmp ecx, 47
        je ar_LBB15_19
        mov cl, byte[r14 + r12 + 1]
        inc r12
        jmp ar_LBB15_16
ar_LBB15_19:
        cmp r12d, 1
        jne ar_LBB15_20
        lea rcx, [r14 + r12]
        cmp al, 46
        je ar_LBB15_12
        jmp ar_LBB15_29
ar_LBB15_20:
        cmp r12d, 2
        jne ar_LBB15_29
        cmp al, 46
        jne ar_LBB15_29
        cmp byte[r14 + 1], 46
        jne ar_LBB15_29
        test r15d, r15d
        je ar_LBB15_24
        dec r13
ar_LBB15_26:
        mov rcx, r13
        add r13, -1
        setb al
        dec r15d
        cmp byte[rbx + rcx], 47
        je ar_LBB15_32
        test al, al
        jne ar_LBB15_26
        jmp ar_LBB15_32
ar_LBB15_29:
        mov qword[rbp - 48], rbx
        inc r15d
        lea rax, [r15 + r12]
        xor ebx, ebx
        cmp eax, 4095
        ja ar_LBB15_34
        mov qword[rbp - 56], rax
        mov rdi, r14
        mov esi, r12d
        call safe_name
        test eax, eax
        je ar_LBB15_34
        mov rbx, qword[rbp - 48]
        mov byte[rbx + r13], 47
        mov edi, r15d
        add rdi, rbx
        mov rsi, r14
        mov edx, r12d
        call copy
        mov r15, qword[rbp - 56]
ar_LBB15_32:
        add r14, r12
        jmp ar_LBB15_11
ar_LBB15_33:
        mov byte[rbx + r13], 0
        mov rax, rbx
        xor ebx, ebx
        cmp byte[rax], 0
        setne bl
ar_LBB15_34:
        mov eax, ebx
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ar_LBB15_24:
        xor ebx, ebx
        jmp ar_LBB15_34
copy:
        push rbp
        mov rbp, rsp
        mov eax, edx
        xor ecx, ecx
ar_LBB16_1:
        cmp eax, ecx
        je ar_LBB16_3
        mov dl, byte[rsi + rcx]
        mov byte[rdi + rcx], dl
        inc rcx
        jmp ar_LBB16_1
ar_LBB16_3:
        pop rbp
        ret
safe_name:
        push rbp
        mov rbp, rsp
        lea ecx, [rsi - 256]
        xor eax, eax
        cmp ecx, -255
        jb ar_LBB17_11
        mov ecx, esi
        movzx edx, byte[rdi + rcx - 1]
        cmp edx, 32
        je ar_LBB17_11
        cmp edx, 46
        je ar_LBB17_11
        xor edx, edx
        mov rax, 35184372090881
ar_LBB17_4:
        cmp rcx, rdx
        je ar_LBB17_10
        mov sil, byte[rdi + rdx]
        cmp sil, 32
        jb ar_LBB17_10
        movzx esi, sil
        lea r8d, [rsi - 47]
        cmp r8d, 45
        ja ar_LBB17_7
        bt rax, r8
        jb ar_LBB17_10
ar_LBB17_7:
        cmp esi, 127
        je ar_LBB17_10
        inc rdx
        jmp ar_LBB17_4
ar_LBB17_10:
        xor eax, eax
        cmp rdx, rcx
        setae al
ar_LBB17_11:
        pop rbp
        ret
decimal:
        push rbp
        mov rbp, rsp
        sub rsp, 32
        xor ecx, ecx
        push 10
        pop r8
ar_LBB18_1:
        mov rax, rsi
        xor edx, edx
        div r8
        or dl, 48
        mov r9d, ecx
        inc ecx
        mov byte[rbp + r9 - 32], dl
        cmp rsi, 9
        mov rsi, rax
        ja ar_LBB18_1
        mov eax, ecx
        lea edx, [rcx - 1]
        xor esi, esi
ar_LBB18_3:
        cmp rax, rsi
        je ar_LBB18_4
        mov r8d, edx
        mov r8b, byte[rbp + r8 - 32]
        mov byte[rdi + rsi], r8b
        inc rsi
        dec edx
        jmp ar_LBB18_3
ar_LBB18_4:
        mov eax, ecx
        add rsp, 32
        pop rbp
        ret
output:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov ebx, esi
        mov r14, rdi
        push 1
        pop r15
        mov r12d, 512
ar_LBB19_1:
        test ebx, ebx
        je ar_LBB19_2
        cmp ebx, r12d
        mov esi, 512
        cmovb esi, ebx
        mov rdi, r14
        call console_out
        mov rcx, rax
        xor eax, eax
        test rcx, rcx
        jle ar_LBB19_5
        add r14, rcx
        mov edx, ebx
        sub ebx, ecx
        cmp rcx, rdx
        jle ar_LBB19_1
        jmp ar_LBB19_5
ar_LBB19_2:
        mov eax, r15d
ar_LBB19_5:
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
describe:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 280
        mov rbx, rdx
        mov r14, rsi
        mov r12, rdi
        cmp dword[verbose], 0
        je ar_LBB20_1
        mov esi, dword[r12 + 16]
        lea rdi, [rbp - 320]
        call decimal
        mov r15d, eax
        mov eax, eax
        inc r15d
        mov byte[rbp + rax - 320], 32
        jmp ar_LBB20_3
ar_LBB20_1:
        xor r15d, r15d
ar_LBB20_3:
        mov r12, qword[r12]
        mov rdi, r12
        call length
        mov r13d, eax
        mov eax, r15d
        lea rdi, [rax + rbp]
        add rdi, -320
        mov rsi, r12
        mov edx, r13d
        call copy
        lea eax, [r15 + r13]
        add r15d, r13d
        inc r15d
        test r14, r14
        je ar_LBB20_4
        mov byte[rbp + rax - 320], 10
        mov eax, dword[rbx]
        mov ecx, 67108864
        sub ecx, eax
        cmp r15d, ecx
        jbe ar_LBB20_9
        lea rdi, [ar_L_str_65]
        jmp ar_LBB20_6
ar_LBB20_4:
        mov byte[rbp + rax - 320], 13
        lea esi, [rax + 2]
        mov eax, r15d
        mov byte[rbp + rax - 320], 10
        lea rdi, [rbp - 320]
        call output
        mov ecx, eax
        xor eax, eax
        test ecx, ecx
        jne ar_LBB20_10
        lea rdi, [ar_L_str_64]
ar_LBB20_6:
        xor esi, esi
        call error
        push 1
        pop rax
        jmp ar_LBB20_10
ar_LBB20_9:
        add r14, rax
        lea rsi, [rbp - 320]
        mov rdi, r14
        mov edx, r15d
        call copy
        add dword[rbx], r15d
        xor eax, eax
ar_LBB20_10:
        add rsp, 280
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
locate:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov ebx, esi
        mov r14, rdi
        mov r12d, dword[count]
        lea r15, [members]
        xor r13d, r13d
ar_LBB21_1:
        cmp r12, r13
        je ar_LBB21_2
        cmp dword[r15 + 28], 0
        jne ar_LBB21_6
        mov rdi, qword[r15]
        mov rsi, r14
        call matches
        test eax, eax
        je ar_LBB21_6
        dec ebx
        je ar_LBB21_7
ar_LBB21_6:
        inc r13
        add r15, 64
        jmp ar_LBB21_1
ar_LBB21_2:
        push -1
        pop rax
ar_LBB21_8:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ar_LBB21_7:
        mov eax, r13d
        jmp ar_LBB21_8
extract:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 56
        mov rbx, rsi
        mov eax, edi
        mov qword[rbp - 56], rax
        xor r15d, r15d
        lea rax, [extraction]
        mov qword[rbp - 72], rax
        lea rcx, [members]
        push 1
        pop rax
        mov dword[rbp - 44], eax
        xor r14d, r14d
        mov qword[rbp - 88], rsi
ar_LBB22_1:
        cmp r14, qword[rbp - 56]
        je ar_LBB22_2
        lea rax, [extraction]
        mov eax, dword[rax + 4*r14]
        shl rax, 6
        mov r13, qword[rax + rcx]
        cmp byte[preserve_dates], 1
        jne ar_LBB22_8
        mov rdi, qword[rax + rcx + 48]
        lea rsi, [rbp - 92]
        call fat_stamp
        test eax, eax
        je ar_LBB22_7
ar_LBB22_8:
        mov rdi, r13
        call base
        mov r12, rax
        mov rdi, qword[target]
        call base
        mov rdi, r12
        mov rsi, rax
        call folded
        test eax, eax
        jne ar_LBB22_9
        test rbx, rbx
        je ar_LBB22_13
        mov rdi, rbx
        call base
        mov rdi, r12
        mov rsi, rax
        call folded
        test eax, eax
        jne ar_LBB22_12
ar_LBB22_13:
        mov rdi, r13
        call response_alias
        test eax, eax
        jne ar_LBB22_14
        mov rdi, r13
        push 1
        pop rsi
        call extract_path
        test rax, rax
        je ar_LBB22_16
        mov qword[rbp - 80], r14
        xor r14d, r14d
ar_LBB22_18:
        movsx ecx, byte[rax]
        test ecx, ecx
        je ar_LBB22_20
        imul edx, r14d, 31
        lea esi, [rcx - 97]
        lea edi, [rcx - 32]
        cmp sil, 26
        movzx r14d, dil
        cmovae r14d, ecx
        add r14d, edx
        inc rax
        jmp ar_LBB22_18
ar_LBB22_20:
        lea rax, [extract.hash]
        mov rcx, qword[rbp - 80]
        mov dword[rax + 4*rcx], r14d
        xor ebx, ebx
ar_LBB22_21:
        cmp r15, rbx
        je ar_LBB22_28
        lea rax, [extract.hash]
        cmp r14d, dword[rbx + rax]
        jne ar_LBB22_41
        lea rax, [extraction]
        mov eax, dword[rbx + rax]
        shl rax, 6
        lea rcx, [members]
        mov r12, qword[rax + rcx]
        mov rdi, r13
        mov rsi, r12
        call same
        test eax, eax
        jne ar_LBB22_41
        mov rdi, r13
        mov rsi, r12
        call same_path
        test eax, eax
        jne ar_LBB22_25
ar_LBB22_41:
        add rbx, 4
        jmp ar_LBB22_21
ar_LBB22_28:
        mov r14, qword[rbp - 80]
        inc r14
        add r15, 4
        lea rcx, [members]
        mov rbx, qword[rbp - 88]
        jmp ar_LBB22_1
ar_LBB22_25:
        lea rdi, [ar_L_str_70]
ar_LBB22_26:
        mov rsi, r13
        call error
ar_LBB22_27:
        mov eax, dword[rbp - 44]
        add rsp, 56
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ar_LBB22_2:
        xor ebx, ebx
ar_LBB22_3:
        cmp qword[rbp - 56], rbx
        je ar_LBB22_4
        mov rax, qword[rbp - 72]
        mov r14d, dword[rax]
        shl r14, 6
        lea r15, [members]
        lea r13, [r15 + r14]
        mov rdi, qword[r14 + r15]
        xor esi, esi
        call extract_path
        test rax, rax
        je ar_LBB22_31
        mov r12, rax
        mov rsi, qword[r14 + r15 + 8]
        mov edx, dword[r14 + r15 + 16]
        mov rdi, rax
        xor ecx, ecx
        call publish
        test eax, eax
        je ar_LBB22_31
        cmp byte[preserve_dates], 1
        jne ar_LBB22_38
        lea rax, [members]
        mov rdi, qword[r14 + rax + 48]
        lea rsi, [rbp - 60]
        call fat_stamp
        test eax, eax
        je ar_LBB22_35
        mov edx, dword[rbp - 60]
        push 16
        pop rdi
        mov rsi, r12
        xor ecx, ecx
        call ar_mutate
        test rax, rax
        jne ar_LBB22_35
ar_LBB22_38:
        cmp dword[verbose], 0
        je ar_LBB22_40
        mov rsi, qword[r13]
        push 120
        pop rdi
        call action
ar_LBB22_40:
        inc rbx
        add qword[rbp - 72], 4
        jmp ar_LBB22_3
ar_LBB22_9:
        lea rdi, [ar_L_str_67]
        jmp ar_LBB22_26
ar_LBB22_14:
        lea rdi, [ar_L_str_68]
        jmp ar_LBB22_26
ar_LBB22_16:
        lea rdi, [ar_L_str_69]
        jmp ar_LBB22_26
ar_LBB22_12:
        lea rdi, [ar_L_str_61]
        jmp ar_LBB22_26
ar_LBB22_31:
        cmp rbx, qword[rbp - 56]
        setb bl
        mov rsi, qword[r13]
        lea rdi, [ar_L_str_71]
        jmp ar_LBB22_36
ar_LBB22_7:
        lea rdi, [ar_L_str_66]
        jmp ar_LBB22_26
ar_LBB22_4:
        xor ebx, ebx
        jmp ar_LBB22_37
ar_LBB22_35:
        cmp rbx, qword[rbp - 56]
        setb bl
        mov rsi, qword[r13]
        lea rdi, [ar_L_str_72]
ar_LBB22_36:
        call error
ar_LBB22_37:
        movzx eax, bl
        mov dword[rbp - 44], eax
        jmp ar_LBB22_27
prepend_batch:
        push rbp
        mov rbp, rsp
        call reverse_members
        mov edi, dword[count]
        pop rbp
        jmp reverse_members
same_output:
        xor eax, eax
        test rdi, rdi
        je ar_LBB24_4
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov rbx, rsi
        test rsi, rsi
        je ar_LBB24_3
        call base
        mov r14, rax
        mov rdi, rbx
        call base
        mov rdi, r14
        mov rsi, rax
        call folded
        mov ecx, eax
        xor eax, eax
        test ecx, ecx
        setne al
ar_LBB24_3:
        pop rbx
        pop r14
        pop rbp
ar_LBB24_4:
        ret
reserve:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov esi, edi
        cmp edi, 1
        adc esi, 0
        xor ebx, ebx
        push 48
        pop rdi
        xor edx, edx
        xor ecx, ecx
        call process_call
        test rax, rax
        cmovs rax, rbx
        add rsp, 8
        pop rbx
        pop rbp
        ret
stage_member:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        cmp dword[count], 4096
        jne ar_LBB26_3
        lea rdi, [ar_L_str_59]
        xor esi, esi
        jmp ar_LBB26_2
ar_LBB26_3:
        mov r14d, edx
        mov rbx, rdi
        mov rdi, rsi
        mov esi, edx
        call retain
        test rax, rax
        je ar_LBB26_4
        mov edi, dword[count]
        lea ecx, [rdi + 1]
        mov dword[count], ecx
        mov rsi, rbx
        mov rdx, rax
        mov ecx, r14d
        call mri_set
        xor eax, eax
        jmp ar_LBB26_6
ar_LBB26_4:
        lea rdi, [ar_L_str_60]
        mov rsi, rbx
ar_LBB26_2:
        call error
        push 1
        pop rax
ar_LBB26_6:
        pop rbx
        pop r14
        pop rbp
        ret
publish:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov r12d, ecx
        mov ebx, edx
        mov r14, rsi
        mov r15, rdi
        call response_alias
        test eax, eax
        jne ar_LBB27_2
        mov edx, r12d
        push 6
        pop rdi
        mov rsi, r15
        xor ecx, ecx
        call ar_mutate
        test rax, rax
        je ar_LBB27_3
ar_LBB27_2:
        xor eax, eax
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
ar_LBB27_3:
        mov rdi, r14
        mov esi, ebx
        call append_bytes
        mov edi, eax
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        jmp finish_write
release:
        push rbp
        mov rbp, rsp
        test rdi, rdi
        je ar_LBB28_1
        mov rsi, rdi
        push 49
        pop rdi
        xor edx, edx
        xor ecx, ecx
        pop rbp
        jmp process_call
ar_LBB28_1:
        pop rbp
        ret
retain:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov r14d, esi
        mov r9, rdi
        mov ebx, dword[used]
        mov eax, 67108864
        sub eax, ebx
        cmp eax, esi
        jae ar_LBB29_1
        mov eax, dword[count]
        shl rax, 6
        xor r15d, r15d
        lea rcx, [members]
        xor edx, edx
        mov esi, r14d
ar_LBB29_3:
        cmp rax, rdx
        je ar_LBB29_6
        mov edi, dword[rdx + rcx + 16]
        mov r8d, 67108864
        sub r8d, esi
        cmp edi, r8d
        ja ar_LBB29_12
        add esi, edi
        add rdx, 64
        jmp ar_LBB29_3
ar_LBB29_1:
        mov r12, qword[storage]
        jmp ar_LBB29_11
ar_LBB29_6:
        mov qword[rbp - 56], r9
        mov edi, 67108864
        call sparse
        xor r15d, r15d
        test rax, rax
        je ar_LBB29_12
        mov r12, rax
        mov dword[rbp - 44], r14d
        and dword[used], 0
        lea r14, [members+16]
        xor ebx, ebx
ar_LBB29_8:
        mov eax, dword[count]
        cmp rbx, rax
        jae ar_LBB29_10
        mov r13d, r15d
        add r13, r12
        mov rsi, qword[r14 - 8]
        mov edx, dword[r14]
        mov rdi, r13
        call copy
        mov qword[r14 - 8], r13
        add r15d, dword[r14]
        mov dword[used], r15d
        inc rbx
        add r14, 64
        jmp ar_LBB29_8
ar_LBB29_10:
        mov rdi, qword[storage]
        call release
        mov qword[storage], r12
        mov ebx, dword[used]
        mov r14d, dword[rbp - 44]
        mov r9, qword[rbp - 56]
ar_LBB29_11:
        mov r15d, ebx
        add r15, r12
        mov rdi, r15
        mov rsi, r9
        mov edx, r14d
        call copy
        add ebx, r14d
        mov dword[used], ebx
ar_LBB29_12:
        mov rax, r15
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
mri_set:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov r14, rdx
        mov r13d, edi
        shl r13, 6
        lea rbx, [members]
        mov r12, qword[r13 + rbx]
        cmp r12, rsi
        je ar_LBB30_2
        mov r15, rsi
        mov rdi, rsi
        mov dword[rbp - 44], ecx
        call length
        lea edx, [rax + 1]
        mov rdi, r12
        mov rsi, r15
        call copy
        mov ecx, dword[rbp - 44]
ar_LBB30_2:
        mov qword[r13 + rbx + 8], r14
        mov dword[r13 + rbx + 16], ecx
        and dword[r13 + rbx + 28], 0
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
response_alias:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov rbx, rdi
        lea r14, [responses]
        xor ecx, ecx
ar_LBB31_1:
        mov r15, rcx
        mov r12d, dword[response_count]
        cmp rcx, r12
        jae ar_LBB31_3
        mov rsi, qword[r14]
        mov rdi, rbx
        call same_path
        lea rcx, [r15 + 1]
        add r14, 8
        test eax, eax
        je ar_LBB31_1
ar_LBB31_3:
        xor eax, eax
        cmp r15, r12
        setb al
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
finish_write:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        test edi, edi
        je ar_LBB32_3
        push 8
        pop rdi
        xor esi, esi
        xor edx, edx
        xor ecx, ecx
        call ar_mutate
        test rax, rax
        je ar_LBB32_2
ar_LBB32_3:
        xor ebx, ebx
        push 9
        pop rdi
        xor esi, esi
        xor edx, edx
        xor ecx, ecx
        call ar_mutate
        jmp ar_LBB32_4
ar_LBB32_2:
        push 1
        pop rbx
ar_LBB32_4:
        mov eax, ebx
        add rsp, 8
        pop rbx
        pop rbp
        ret
append_bytes:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov ebx, esi
        mov r14, rdi
        push 7
        pop r15
ar_LBB33_1:
        test ebx, ebx
        je ar_LBB33_2
        mov eax, 16384
        cmp ebx, eax
        mov r13d, 16384
        cmovb r13d, ebx
        xor r12d, r12d
        mov rdi, r15
        mov rsi, r14
        mov rdx, r13
        xor ecx, ecx
        call ar_mutate
        add r14, r13
        sub ebx, r13d
        test rax, rax
        je ar_LBB33_1
        jmp ar_LBB33_4
ar_LBB33_2:
        push 1
        pop rax
        mov r12d, eax
ar_LBB33_4:
        mov eax, r12d
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
matches:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov rbx, rsi
        cmp byte[full_path], 1
        jne ar_LBB34_3
        mov rsi, rbx
        jmp ar_LBB34_2
ar_LBB34_3:
        call base
        mov r14, rax
        mov rdi, rbx
        call base
        mov rdi, r14
        mov rsi, rax
ar_LBB34_2:
        pop rbx
        pop r14
        pop rbp
        jmp same
fat_stamp:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        test rdi, rdi
        je ar_LBB35_1
        mov ecx, 86400
        mov rax, rdi
        xor edx, edx
        div rcx
        mov r14, rax
        xor eax, eax
        lea rcx, [rdi - 315532800]
        shr rcx, 7
        cmp rcx, 31556924
        ja ar_LBB35_10
        mov qword[rbp - 56], rdx
        mov qword[rbp - 64], rsi
        push 1
        pop r13
        imul eax, r14d, 86400
        sub edi, eax
        mov ecx, 3600
        mov eax, edi
        xor edx, edx
        div ecx
        mov r12d, eax
        shl r12d, 11
        add r12d, -33554432
        mov r15d, 1979
ar_LBB35_4:
        lea edi, [r15 + 2]
        call year_start
        add r12d, 33554432
        inc r15d
        cmp eax, r14d
        jbe ar_LBB35_4
        mov edi, r15d
        call year_start
        mov eax, eax
        sub r14, rax
        mov ebx, 2097152
ar_LBB35_6:
        mov qword[rbp - 48], r14
        mov edi, r15d
        mov esi, r13d
        call month_days
        mov eax, eax
        sub r14, rax
        jb ar_LBB35_8
        inc r13d
        add ebx, 2097152
        jmp ar_LBB35_6
ar_LBB35_1:
        xor ecx, ecx
        jmp ar_LBB35_9
ar_LBB35_8:
        push 60
        pop rsi
        mov rax, qword[rbp - 56]
        xor edx, edx
        div esi
        mov ecx, edx
        or r12d, ebx
        mov rdx, qword[rbp - 48]
        shl edx, 16
        add edx, 65536
        or r12d, edx
        xor edx, edx
        div esi
        shl edx, 5
        shr ecx, 1
        or ecx, r12d
        or ecx, edx
        mov rsi, qword[rbp - 64]
ar_LBB35_9:
        mov dword[rsi], ecx
        push 1
        pop rax
ar_LBB35_10:
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
extract_path:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 72
        cmp byte[rdi], 47
        jne ar_LBB36_3
ar_LBB36_1:
        xor r14d, r14d
        jmp ar_LBB36_2
ar_LBB36_3:
        mov r15d, esi
        lea rbx, [extract_path.buf+2]
        xor r14d, r14d
        xor esi, esi
        mov rdx, rbx
        call absolute_path
        test eax, eax
        je ar_LBB36_2
        lea r12, [working_dir]
        lea rsi, [ar_L_str_73]
        mov rdi, r12
        call same
        test eax, eax
        je ar_LBB36_5
        mov word[extract_path.buf], 14896
        lea rax, [extract_path.buf]
        mov qword[rbp - 56], rax
        push 1
        pop r13
        jmp ar_LBB36_7
ar_LBB36_5:
        mov qword[rbp - 56], rbx
        lea rdi, [working_dir]
        lea rsi, [ar_L_str_74]
        call same
        mov r13d, eax
ar_LBB36_7:
        test r15d, r15d
        je ar_LBB36_8
        mov r14, qword[rbp - 56]
        mov rdi, r14
        call length
        cmp eax, 4095
        ja ar_LBB36_1
        mov eax, eax
        add rax, r14
        mov qword[rbp - 72], rax
        mov rdi, r12
        call length
        mov r15d, eax
        lea eax, [r15 - 1]
        xor ebx, ebx
        cmp byte[rax + r12], 47
        setne bl
        lea eax, [r15 + rbx]
        mov dword[rbp - 64], eax
        lea rsi, [ar_L_str_73]
        mov rdi, r12
        call same
        test eax, eax
        lea eax, [r15 + rbx + 2]
        cmove eax, dword[rbp - 64]
        lea r12, [r14 + rax]
        add rax, r14
        dec rax
        mov qword[rbp - 64], rax
        xor r14d, r14d
        mov r15, r12
ar_LBB36_11:
        cmp r15, qword[rbp - 72]
        ja ar_LBB36_8
        movzx ebx, byte[r15]
        cmp ebx, 47
        je ar_LBB36_14
        test ebx, ebx
        jne ar_LBB36_43
ar_LBB36_14:
        mov byte[r15], 0
        test r13d, r13d
        mov r13, qword[rbp - 56]
        je ar_LBB36_35
        mov rdi, r12
        lea rsi, [ar_L_str_75]
        call folded
        test eax, eax
        jne ar_LBB36_2
        mov rdi, r12
        lea rsi, [ar_L_str_76]
        call folded
        test eax, eax
        jne ar_LBB36_2
        mov rdi, r12
        lea rsi, [ar_L_str_77]
        call folded
        test eax, eax
        jne ar_LBB36_2
        mov rdi, r12
        call length
        mov eax, eax
        mov rcx, qword[rbp - 64]
        lea rdx, [rcx + rax]
        xor ecx, ecx
ar_LBB36_19:
        cmp rax, rcx
        je ar_LBB36_20
        mov sil, byte[rdx]
        add sil, -48
        inc rcx
        dec rdx
        cmp sil, 10
        jb ar_LBB36_19
        mov edx, eax
        sub edx, ecx
        inc edx
        jmp ar_LBB36_23
ar_LBB36_20:
        xor edx, edx
ar_LBB36_23:
        cmp edx, eax
        je ar_LBB36_35
        mov r13d, edx
        mov al, byte[r12 + r13]
        mov byte[rbp - 41], al
        mov byte[r12 + r13], 0
        mov rdi, r12
        lea rsi, [ar_L_str_78]
        call folded
        test eax, eax
        jne ar_LBB36_33
        mov rdi, r12
        lea rsi, [ar_L_str_79]
        call folded
        test eax, eax
        jne ar_LBB36_33
        mov rdi, r12
        lea rsi, [ar_L_str_80]
        call folded
        test eax, eax
        jne ar_LBB36_33
        mov rdi, r12
        lea rsi, [ar_L_str_81]
        call folded
        test eax, eax
        jne ar_LBB36_33
        mov rdi, r12
        lea rsi, [ar_L_str_82]
        call folded
        test eax, eax
        jne ar_LBB36_33
        mov rdi, r12
        lea rsi, [ar_L_str_83]
        call folded
        test eax, eax
        jne ar_LBB36_33
        mov rdi, r12
        lea rsi, [ar_L_str_84]
        call folded
        test eax, eax
        jne ar_LBB36_33
        mov rdi, r12
        lea rsi, [ar_L_str_85]
        call folded
        test eax, eax
        jne ar_LBB36_33
        mov rdi, r12
        lea rsi, [ar_L_str_86]
        call folded
        test eax, eax
        jne ar_LBB36_33
        mov rdi, r12
        lea rsi, [ar_L_str_87]
        call folded
        mov cl, byte[rbp - 41]
        mov byte[r12 + r13], cl
        test eax, eax
        mov r13, qword[rbp - 56]
        jne ar_LBB36_2
ar_LBB36_35:
        push 19
        pop rdi
        mov rsi, r13
        xor edx, edx
        xor ecx, ecx
        call ar_mutate
        test rax, rax
        jns ar_LBB36_2
        push 34
        pop rdi
        mov rsi, r13
        lea rdx, [rbp - 112]
        push 40
        pop rcx
        call ar_mutate
        test bl, bl
        je ar_LBB36_39
        test rax, rax
        jne ar_LBB36_1
        test byte[rbp - 112], 16
        jne ar_LBB36_42
        jmp ar_LBB36_1
ar_LBB36_39:
        cmp rax, -3
        je ar_LBB36_42
        test rax, rax
        jne ar_LBB36_1
        test byte[rbp - 112], 16
        jne ar_LBB36_1
ar_LBB36_42:
        mov byte[r15], bl
        xor r13d, r13d
ar_LBB36_43:
        inc r15
        jmp ar_LBB36_11
ar_LBB36_8:
        mov r14, qword[rbp - 56]
ar_LBB36_2:
        mov rax, r14
        add rsp, 72
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ar_LBB36_33:
        mov al, byte[rbp - 41]
        mov byte[r12 + r13], al
        jmp ar_LBB36_1
action:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rsi
        lea rax, [rbp - 13]
        mov byte[rax], dil
        mov dword[rax + 1], 2108704
        mov rdi, rax
        call print
        mov rdi, rbx
        call print
        lea rdi, [ar_L_str_17]
        call print
        add rsp, 8
        pop rbx
        pop rbp
        ret
year_start:
        push rbp
        mov rbp, rsp
        lea ecx, [rdi - 1]
        imul edi, ecx, 365
        mov r8d, ecx
        shr r8d, 2
        push 100
        pop rsi
        mov eax, ecx
        xor edx, edx
        div esi
        mov esi, eax
        mov r9d, 400
        mov eax, ecx
        xor edx, edx
        div r9d
        add r8d, edi
        sub r8d, esi
        add eax, r8d
        add eax, -719162
        pop rbp
        ret
month_days:
        push rbp
        mov rbp, rsp
        lea eax, [rsi - 1]
        lea rcx, [month_days.days]
        movzx ecx, byte[rax + rcx]
        xor eax, eax
        cmp esi, 2
        jne ar_LBB39_5
        mov edx, edi
        and edx, 3
        jne ar_LBB39_5
        push 100
        pop rsi
        mov eax, edi
        xor edx, edx
        div esi
        test edx, edx
        je ar_LBB39_4
        push 1
        pop rax
        jmp ar_LBB39_5
ar_LBB39_4:
        mov esi, 400
        mov eax, edi
        xor edx, edx
        div esi
        xor eax, eax
        test edx, edx
        sete al
ar_LBB39_5:
        add eax, ecx
        pop rbp
        ret
exchange:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 72
        mov ebx, esi
        mov r14d, edi
        shl r14, 6
        lea r13, [members]
        add r14, r13
        lea r15, [rbp - 104]
        push 64
        pop r12
        mov rdi, r15
        mov rsi, r14
        mov edx, r12d
        call copy
        mov ebx, ebx
        shl rbx, 6
        add rbx, r13
        mov rdi, r14
        mov rsi, rbx
        mov edx, r12d
        call copy
        mov rdi, rbx
        mov rsi, r15
        mov edx, r12d
        call copy
        add rsp, 72
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
reverse_members:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov ebx, edi
        mov r15d, edi
        shr r15d, 1
        dec ebx
        xor r14d, r14d
ar_LBB41_1:
        cmp r15d, r14d
        je ar_LBB41_2
        mov edi, r14d
        mov esi, ebx
        call exchange
        inc r14d
        dec ebx
        jmp ar_LBB41_1
ar_LBB41_2:
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
snapshot_date:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 104
        mov qword[rbp - 88], r8
        mov r13, rcx
        mov r15, rdx
        mov r14, rsi
        mov r12, rdi
        push 34
        pop rdi
        lea rdx, [rbp - 144]
        push 40
        pop rcx
        mov rsi, r12
        call ar_mutate
        push -1
        pop rbx
        test rax, rax
        je ar_LBB42_3
        cmp rax, -3
        jne ar_LBB42_28
        xor ebx, ebx
        cmp qword[rbp - 88], 0
        setne bl
        add ebx, ebx
        jmp ar_LBB42_28
ar_LBB42_3:
        mov qword[rbp - 80], r13
        test byte[rbp - 144], 16
        jne ar_LBB42_28
        mov rcx, qword[rbp - 80]
        test rcx, rcx
        je ar_LBB42_21
        cmp dword[real_dates], 0
        je ar_LBB42_17
        mov rdx, qword[rbp - 120]
        test rdx, rdx
        je ar_LBB42_17
        mov qword[rbp - 48], r15
        mov r15d, 255
        mov rsi, rdx
        shr rsi, 32
        and esi, r15d
        je ar_LBB42_28
        mov rax, rdx
        shr rax, 48
        mov qword[rbp - 56], rax
        cmp eax, 1970
        jb ar_LBB42_28
        mov rcx, rdx
        shr rcx, 40
        and ecx, r15d
        lea eax, [rcx - 1]
        cmp eax, 11
        ja ar_LBB42_28
        mov qword[rbp - 104], rsi
        mov rdi, qword[rbp - 56]
        mov r13, rcx
        mov rsi, rcx
        mov qword[rbp - 72], rdx
        call month_days
        mov rdx, qword[rbp - 72]
        mov ecx, edx
        and ecx, 252
        cmp ecx, 59
        ja ar_LBB42_28
        mov esi, edx
        shr esi, 8
        and esi, r15d
        cmp esi, 59
        ja ar_LBB42_28
        shr edx, 16
        and edx, r15d
        cmp edx, 23
        ja ar_LBB42_28
        mov rcx, qword[rbp - 104]
        cmp ecx, eax
        ja ar_LBB42_28
        mov dword[rbp - 60], edx
        mov dword[rbp - 64], esi
        mov qword[rbp - 96], r14
        push 1
        pop r15
        mov rdi, qword[rbp - 56]
        mov r14, rcx
        call year_start
        add r14d, eax
        dec r14d
ar_LBB42_15:
        mov rax, r13
        cmp eax, r15d
        je ar_LBB42_29
        mov rdi, qword[rbp - 56]
        mov esi, r15d
        call month_days
        mov eax, eax
        add r14, rax
        inc r15d
        jmp ar_LBB42_15
ar_LBB42_17:
        xor eax, eax
ar_LBB42_18:
        mov rdx, qword[rbp - 88]
        test rdx, rdx
        je ar_LBB42_20
        cmp rax, qword[rdx + 48]
        jbe ar_LBB42_26
ar_LBB42_20:
        mov qword[rcx], rax
ar_LBB42_21:
        mov r13, r14
        mov r14, qword[rbp - 112]
        cmp r14, 67108864
        ja ar_LBB42_28
        mov eax, 134217728
        sub eax, dword[allocated]
        cmp r14, rax
        ja ar_LBB42_28
        mov qword[rbp - 48], r15
        mov edi, r14d
        call reserve
        test rax, rax
        je ar_LBB42_28
        mov r15, rax
        mov rdi, r12
        mov rsi, rax
        mov rdx, r14
        call load_bounded
        cmp rax, r14
        jne ar_LBB42_28
        add dword[allocated], r14d
        mov qword[r13], r15
        mov rax, qword[rbp - 48]
        mov dword[rax], r14d
        push 1
        jmp ar_LBB42_27
ar_LBB42_26:
        push 2
ar_LBB42_27:
        pop rbx
ar_LBB42_28:
        mov eax, ebx
        add rsp, 104
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ar_LBB42_29:
        imul rax, r14, 86400
        imul ecx, dword[rbp - 60], 3600
        imul edx, dword[rbp - 64], 60
        add rdx, rax
        movzx eax, byte[rbp - 72]
        add rax, rcx
        add rax, rdx
        mov rcx, rax
        shr rcx, 12
        cmp rcx, 244140624
        mov r15, qword[rbp - 48]
        mov r14, qword[rbp - 96]
        mov rcx, qword[rbp - 80]
        jbe ar_LBB42_18
        jmp ar_LBB42_28
        align 16
ar_LCPI43_0:
        dd 0
        dd 1
        dd 0
        dd 0
parse:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 200
        xor r15d, r15d
        cmp esi, 8
        jb ar_LBB43_129
        mov rbx, r9
        mov r14, rdx
        mov r13d, esi
        mov r12, rdi
        mov qword[rbp - 224], rcx
        mov qword[rbp - 232], r8
        movaps xmm0, dqword[ar_LCPI43_0]
        movaps dqword[rbp - 144], xmm0
        lea rsi, [thin_magic]
        push 8
        pop r15
        mov edx, r15d
        call equal
        mov dword[rbp - 128], eax
        and dword[rbp - 124], 0
        test eax, eax
        jne ar_LBB43_3
        lea rsi, [magic]
        push 8
        pop rdx
        mov rdi, r12
        call equal
        test eax, eax
        je ar_LBB43_77
ar_LBB43_3:
        mov qword[rbp - 152], r14
        mov qword[rbp - 200], rbx
        lea rax, [r12 + 2]
        mov qword[rbp - 216], rax
        lea rax, [r12 + 16]
        mov qword[rbp - 192], rax
        lea rax, [r12 + 60]
        mov qword[rbp - 184], rax
        xor eax, eax
        mov qword[rbp - 88], rax
        mov dword[rbp - 108], 0
        xor ecx, ecx
        mov qword[rbp - 96], rcx
        xor ecx, ecx
        mov qword[rbp - 64], rcx
        mov dword[rbp - 44], 0
        mov dword[rbp - 80], r13d
        mov qword[rbp - 168], r12
ar_LBB43_4:
        mov ecx, r15d
ar_LBB43_5:
        mov r14d, r13d
        sub r14d, ecx
        jbe ar_LBB43_105
        mov qword[rbp - 72], rcx
        cmp r14d, 60
        jb ar_LBB43_77
        mov ecx, dword[rbp - 72]
        mov rax, qword[rbp - 168]
        mov qword[rbp - 104], rcx
        lea r13, [rax + rcx]
        cmp byte[r13 + 58], 96
        jne ar_LBB43_77
        cmp byte[r13 + 59], 10
        jne ar_LBB43_77
        lea rdi, [r13 + 16]
        push 12
        pop rsi
        push 10
        pop rdx
        xor ecx, ecx
        call numeric
        test eax, eax
        je ar_LBB43_77
        lea rdi, [r13 + 28]
        mov qword[rbp - 240], rdi
        push 6
        pop rsi
        push 10
        pop rdx
        xor ecx, ecx
        call numeric
        test eax, eax
        je ar_LBB43_77
        lea rdi, [r13 + 34]
        push 6
        pop rsi
        push 10
        pop rdx
        xor ecx, ecx
        call numeric
        test eax, eax
        je ar_LBB43_77
        lea rdi, [r13 + 40]
        push 8
        pop rdx
        mov esi, edx
        xor ecx, ecx
        call numeric
        test eax, eax
        je ar_LBB43_77
        lea rdi, [r13 + 48]
        push 10
        pop rdx
        mov esi, edx
        lea rcx, [rbp - 52]
        call numeric
        test eax, eax
        je ar_LBB43_77
        mov esi, dword[rbp - 128]
        test esi, esi
        je ar_LBB43_18
        cmp byte[r13], 47
        jne ar_LBB43_18
        mov al, byte[r13 + 1]
        add al, -48
        cmp al, 9
        ja ar_LBB43_18
        lea rax, [r13 + 60]
        mov qword[rbp - 160], rax
        mov al, 1
        mov dword[rbp - 48], eax
        push 1
        pop rcx
        jmp ar_LBB43_22
ar_LBB43_18:
        mov eax, dword[rbp - 52]
        mov ecx, eax
        and ecx, 1
        lea edx, [rcx + rax]
        add r14d, -60
        cmp edx, r14d
        ja ar_LBB43_77
        lea rdx, [r13 + 60]
        mov dword[rbp - 48], 0
        test ecx, ecx
        mov qword[rbp - 160], rdx
        jne ar_LBB43_21
        xor ecx, ecx
        jmp ar_LBB43_22
ar_LBB43_21:
        mov dword[rbp - 48], 0
        cmp byte[rdx + rax], 10
        mov ecx, 0
        jne ar_LBB43_77
ar_LBB43_22:
        lea rax, [r13 + 59]
        mov qword[rbp - 208], rax
        push 14
        pop rax
        push 16
        pop r12
ar_LBB43_23:
        mov rbx, r12
        sub r12, 1
        jb ar_LBB43_77
        mov r15d, eax
        mov eax, r12d
        mov r14b, byte[r13 + rax]
        lea eax, [r15 - 1]
        cmp r14b, 32
        je ar_LBB43_23
        mov dword[rbp - 76], esi
        mov dword[rbp - 172], ecx
        cmp ebx, 1
        jne ar_LBB43_27
        cmp byte[r13], 47
        je ar_LBB43_28
ar_LBB43_27:
        mov rdi, r13
        mov esi, ebx
        lea rdx, [ar_L_str_89]
        call ar_label
        test eax, eax
        jne ar_LBB43_28
        cmp ebx, 2
        jne ar_LBB43_50
        cmp byte[r13], 47
        jne ar_LBB43_50
        cmp byte[r13 + 1], 47
        je ar_LBB43_33
ar_LBB43_50:
        cmp dword[rbp - 76], 0
        setne al
        and dword[rbp - 116], 0
        and dword[rbp - 112], 0
        mov ecx, dword[rbp - 48]
        xor cl, 1
        test al, cl
        jne ar_LBB43_77
        mov sil, byte[r13]
        cmp ebx, 3
        mov byte[rbp - 76], sil
        jb ar_LBB43_68
        cmp sil, 35
        jne ar_LBB43_68
        cmp byte[r13 + 1], 49
        jne ar_LBB43_88
        cmp byte[r13 + 2], 47
        jne ar_LBB43_88
        cmp qword[rbp - 96], 0
        jne ar_LBB43_77
        cmp qword[rbp - 64], 0
        je ar_LBB43_58
        cmp dword[rbp - 144], 0
        je ar_LBB43_77
ar_LBB43_58:
        lea rdi, [r13 + 3]
        lea esi, [rbx - 3]
        push 10
        pop rdx
        lea rcx, [rbp - 116]
        call numeric
        test eax, eax
        je ar_LBB43_77
        mov r15d, dword[rbp - 116]
        test r15d, r15d
        je ar_LBB43_77
        cmp r15d, 262
        ja ar_LBB43_77
        mov eax, dword[rbp - 52]
        cmp r15d, eax
        ja ar_LBB43_77
        mov rcx, r15
        mov rdx, qword[rbp - 208]
ar_LBB43_63:
        mov rbx, rcx
        sub rcx, 1
        jb ar_LBB43_64
        cmp byte[rdx + rbx], 0
        je ar_LBB43_63
        jmp ar_LBB43_66
ar_LBB43_68:
        cmp sil, 47
        jne ar_LBB43_88
        mov eax, ebx
        mov rcx, qword[rbp - 216]
        mov rdx, qword[rbp - 104]
        lea rdi, [rcx + rdx]
        push 1
        pop rbx
        mov r14d, dword[rbp - 108]
ar_LBB43_70:
        cmp rbx, rax
        jae ar_LBB43_78
        cmp byte[rdi - 1], 58
        je ar_LBB43_73
        inc rbx
        inc rdi
        dec r15d
        jmp ar_LBB43_70
ar_LBB43_88:
        and dword[rbp - 140], 0
        xor r15d, r15d
        cmp r14b, 47
        jne ar_LBB43_90
        mov ebx, r12d
        jmp ar_LBB43_92
ar_LBB43_90:
        mov rax, qword[rbp - 64]
        or rax, qword[rbp - 96]
        jne ar_LBB43_92
        mov dword[rbp - 144], 1
ar_LBB43_92:
        mov rdi, r13
        jmp ar_LBB43_93
ar_LBB43_78:
        cmp dword[rbp - 144], 0
        mov r12, qword[rbp - 96]
        je ar_LBB43_79
        jmp ar_LBB43_77
ar_LBB43_73:
        cmp byte[rbp - 48], 0
        mov r12, qword[rbp - 96]
        je ar_LBB43_77
        mov esi, r15d
        push 10
        pop rdx
        lea rcx, [rbp - 112]
        call numeric
        test eax, eax
        je ar_LBB43_77
        cmp dword[rbp - 112], 0
        je ar_LBB43_77
        cmp dword[rbp - 144], 0
        jne ar_LBB43_77
ar_LBB43_79:
        lea rdi, [r13 + 1]
        dec ebx
        mov esi, ebx
        push 10
        pop rdx
        lea rcx, [rbp - 176]
        call numeric
        test eax, eax
        je ar_LBB43_77
        mov eax, dword[rbp - 176]
        cmp eax, r14d
        jae ar_LBB43_77
        test eax, eax
        je ar_LBB43_83
        lea ecx, [rax - 1]
        cmp byte[r12 + rcx], 10
        jne ar_LBB43_77
ar_LBB43_83:
        lea rdi, [r12 + rax]
        push 1
        pop rcx
ar_LBB43_84:
        mov ebx, ecx
        cmp eax, r14d
        jae ar_LBB43_86
        mov edx, eax
        lea ecx, [rbx - 1]
        inc eax
        cmp byte[r12 + rdx], 10
        jne ar_LBB43_84
ar_LBB43_86:
        cmp ebx, 1
        je ar_LBB43_77
        neg ebx
        xor r15d, r15d
        jmp ar_LBB43_93
ar_LBB43_64:
        xor ebx, ebx
ar_LBB43_66:
        mov dword[rbp - 144], 1
        mov rdx, qword[rbp - 72]
        lea ecx, [r15 + rdx]
        add ecx, 60
        add eax, edx
        add eax, 60
        or eax, ecx
        test al, 7
        mov rdi, qword[rbp - 160]
        je ar_LBB43_93
        and dword[rbp - 140], 0
ar_LBB43_93:
        mov r12, rdi
        mov esi, ebx
        mov edx, dword[rbp - 172]
        call valid_member
        test eax, eax
        je ar_LBB43_77
        cmp byte[rbp - 76], 47
        je ar_LBB43_98
        mov rdi, r12
        mov esi, ebx
        lea rdx, [rbp - 144]
        call bsd_index
        test eax, eax
        je ar_LBB43_98
        cmp dword[rbp - 72], 8
        jne ar_LBB43_77
        mov eax, r15d
        add rax, r13
        add rax, 60
        mov qword[rbp - 64], rax
        mov eax, dword[rbp - 52]
        mov ecx, eax
        and ecx, 1
        add ecx, eax
        add ecx, 68
        sub eax, r15d
        mov qword[rbp - 88], rax
        mov r13d, dword[rbp - 80]
        jmp ar_LBB43_5
ar_LBB43_98:
        cmp dword[rbp - 44], 4096
        je ar_LBB43_77
        mov r15d, dword[rbp - 44]
        mov r14, r15
        shl r14, 8
        add r14, qword[rbp - 224]
        mov rdi, r14
        mov rsi, r12
        mov edx, ebx
        call copy
        mov eax, ebx
        mov byte[rax + r14], 0
        shl r15, 6
        mov rax, qword[rbp - 152]
        add rax, r15
        add rax, 48
        mov qword[rax - 48], r14
        and dword[rax - 20], 0
        mov ecx, dword[rbp - 112]
        mov dword[rax - 16], ecx
        and qword[rax - 8], 0
        mov rdi, qword[rbp - 72]
        mov dword[rax - 28], edi
        mov ecx, dword[rbp - 116]
        lea rdx, [rcx + r13]
        add rdx, 60
        mov qword[rax - 40], rdx
        mov r12d, dword[rbp - 52]
        mov edx, r12d
        sub edx, ecx
        mov dword[rax - 32], edx
        and qword[rax], 0
        inc dword[rbp - 44]
        mov r8, qword[rbp - 104]
        add r8, qword[rbp - 192]
        push -12
        pop rcx
        xor edx, edx
        mov r13d, dword[rbp - 80]
ar_LBB43_100:
        test rcx, rcx
        je ar_LBB43_103
        movzx esi, byte[r8 + rcx + 12]
        cmp rsi, 32
        je ar_LBB43_103
        imul rdx, rdx, 10
        add rdx, rsi
        add rdx, -48
        mov qword[rax], rdx
        inc rcx
        jmp ar_LBB43_100
ar_LBB43_103:
        mov rax, qword[rbp - 152]
        mov rcx, qword[rbp - 240]
        mov qword[rax + r15 + 56], rcx
        jmp ar_LBB43_104
ar_LBB43_28:
        cmp dword[rbp - 72], 8
        jne ar_LBB43_77
        xor eax, eax
        cmp ebx, 1
        setne al
        mov dword[rbp - 136], eax
        mov r12d, dword[rbp - 52]
        mov eax, r12d
        mov qword[rbp - 88], rax
        mov rax, qword[rbp - 160]
        mov qword[rbp - 64], rax
ar_LBB43_39:
        mov r13d, dword[rbp - 80]
        mov rdi, qword[rbp - 72]
ar_LBB43_104:
        mov eax, r12d
        and eax, 1
        lea r15d, [r12 + rax]
        add r15d, 60
        cmp byte[rbp - 48], 0
        push 60
        pop rcx
        cmovne r15d, ecx
        add r15d, edi
        jmp ar_LBB43_4
ar_LBB43_33:
        cmp qword[rbp - 96], 0
        mov edx, dword[rbp - 76]
        jne ar_LBB43_77
        cmp dword[rbp - 44], 0
        jne ar_LBB43_77
        cmp dword[rbp - 144], 0
        jne ar_LBB43_77
        mov r12d, dword[rbp - 52]
        add r13, 60
        mov rax, qword[rbp - 104]
        add rax, qword[rbp - 184]
        mov qword[rbp - 104], rax
        mov dword[rbp - 44], 0
        xor ebx, ebx
ar_LBB43_37:
        cmp ebx, r12d
        jae ar_LBB43_38
        lea eax, [rbx + 1]
        mov ebx, ebx
        cmp eax, r12d
        jne ar_LBB43_42
        cmp byte[r13 + rbx], 10
        je ar_LBB43_38
ar_LBB43_42:
        mov rax, qword[rbp - 104]
        add rax, rbx
        xor r14d, r14d
ar_LBB43_43:
        lea rcx, [rbx + r14]
        cmp rcx, r12
        jae ar_LBB43_77
        cmp byte[rax + r14], 10
        je ar_LBB43_46
        inc r14
        jmp ar_LBB43_43
ar_LBB43_46:
        lea eax, [rbx + r14]
        cmp r12d, eax
        jbe ar_LBB43_77
        test r14d, r14d
        je ar_LBB43_77
        lea eax, [rbx + r14]
        dec eax
        cmp byte[r13 + rax], 47
        jne ar_LBB43_77
        lea rdi, [rbx + r13]
        lea esi, [r14 - 1]
        call valid_member
        mov edx, dword[rbp - 76]
        xor ecx, ecx
        test eax, eax
        setne cl
        add ebx, r14d
        add ebx, ecx
        test eax, eax
        jne ar_LBB43_37
        jmp ar_LBB43_77
ar_LBB43_38:
        mov eax, r12d
        mov dword[rbp - 108], r12d
        mov rax, qword[rbp - 160]
        mov qword[rbp - 96], rax
        jmp ar_LBB43_39
ar_LBB43_77:
        xor r15d, r15d
ar_LBB43_129:
        mov eax, r15d
        add rsp, 200
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ar_LBB43_105:
        mov eax, dword[rbp - 44]
        mov rcx, qword[rbp - 232]
        mov dword[rcx], eax
        cmp qword[rbp - 64], 0
        je ar_LBB43_127
        mov ebx, dword[rbp - 136]
        xor eax, eax
        test ebx, ebx
        setne al
        lea r8d, [4*rax + 4]
        cmp dword[rbp - 144], 0
        je ar_LBB43_110
        push 1
        pop r9
        mov rdi, qword[rbp - 64]
        mov rsi, qword[rbp - 88]
        mov rdx, qword[rbp - 152]
        mov ecx, dword[rbp - 44]
        mov ebx, r8d
        call check_ranlib
        test eax, eax
        jne ar_LBB43_127
        xor r15d, r15d
        mov rdi, qword[rbp - 64]
        mov rsi, qword[rbp - 88]
        mov rdx, qword[rbp - 152]
        mov ecx, dword[rbp - 44]
        mov r8d, ebx
        xor r9d, r9d
        call check_ranlib
        test eax, eax
        je ar_LBB43_129
        mov dword[rbp - 124], 1
ar_LBB43_127:
        push 1
        pop r15
        mov rcx, qword[rbp - 200]
        test rcx, rcx
        je ar_LBB43_129
        mov rax, qword[rbp - 128]
        mov qword[rcx + 16], rax
        movaps xmm0, dqword[rbp - 144]
        movups dqword[rcx], xmm0
        jmp ar_LBB43_129
ar_LBB43_110:
        xor r15d, r15d
        mov rax, qword[rbp - 88]
        mov r14d, eax
        sub r14d, r8d
        jb ar_LBB43_129
        xor r15d, r15d
        mov rdi, qword[rbp - 64]
        mov esi, r8d
        xor edx, edx
        mov dword[rbp - 72], r8d
        call ar_word
        mov esi, dword[rbp - 72]
        cmp ebx, 1
        push 3
        pop rcx
        sbb ecx, 0
        mov dword[rbp - 48], ecx
        shr r14d, cl
        mov dword[rbp - 168], eax
        cmp eax, r14d
        ja ar_LBB43_129
        mov r14d, dword[rbp - 88]
        mov r13d, dword[rbp - 168]
        mov ecx, dword[rbp - 48]
        shl r13d, cl
        add r13d, esi
        mov eax, esi
        add rax, qword[rbp - 64]
        mov qword[rbp - 104], rax
        xor r12d, r12d
        xor r15d, r15d
ar_LBB43_113:
        mov ebx, r13d
        cmp r12d, dword[rbp - 168]
        je ar_LBB43_124
        mov edi, r12d
        mov ecx, dword[rbp - 48]
        shl edi, cl
        add rdi, qword[rbp - 104]
        xor edx, edx
        call ar_word
        mov rdi, qword[rbp - 152]
        mov esi, dword[rbp - 44]
        mov edx, eax
        call find_header
        test rax, rax
        je ar_LBB43_129
        cmp r13d, dword[rbp - 88]
        jae ar_LBB43_129
        mov rax, qword[rbp - 64]
        cmp byte[rax + rbx], 0
        je ar_LBB43_129
        mov rax, qword[rbp - 88]
        cmp r13d, eax
        cmovbe r13d, eax
        mov esi, dword[rbp - 72]
ar_LBB43_118:
        cmp r14, rbx
        je ar_LBB43_122
        mov rax, qword[rbp - 64]
        cmp byte[rax + rbx], 0
        je ar_LBB43_121
        inc rbx
        jmp ar_LBB43_118
ar_LBB43_121:
        mov r13d, ebx
ar_LBB43_122:
        cmp r13d, r14d
        je ar_LBB43_129
        inc r13d
        inc r12d
        jmp ar_LBB43_113
ar_LBB43_124:
        cmp r13d, dword[rbp - 88]
        je ar_LBB43_127
        inc r13d
        xor r15d, r15d
        cmp r13d, dword[rbp - 88]
        jne ar_LBB43_129
        mov rax, qword[rbp - 64]
        cmp byte[rax + rbx], 0
        jne ar_LBB43_129
        jmp ar_LBB43_127
equal:
        push rbp
        mov rbp, rsp
        mov ecx, edx
        xor edx, edx
        push 1
        pop rax
ar_LBB44_1:
        cmp ecx, edx
        je ar_LBB44_4
        mov r8b, byte[rdi + rdx]
        lea r9, [rdx + 1]
        cmp r8b, byte[rsi + rdx]
        mov rdx, r9
        je ar_LBB44_1
        xor eax, eax
ar_LBB44_4:
        pop rbp
        ret
find_header:
        push rbp
        mov rbp, rsp
        xor eax, eax
        mov ecx, esi
ar_LBB45_1:
        cmp eax, ecx
        jae ar_LBB45_5
        lea r8d, [rax + rcx]
        shr r8d, 1
        mov r9, r8
        shl r9, 6
        cmp dword[rdi + r9 + 20], edx
        jb ar_LBB45_3
        mov ecx, r8d
        jmp ar_LBB45_1
ar_LBB45_3:
        inc r8d
        mov eax, r8d
        jmp ar_LBB45_1
ar_LBB45_5:
        cmp eax, esi
        jae ar_LBB45_6
        mov ecx, eax
        shl rcx, 6
        lea rsi, [rdi + rcx]
        xor eax, eax
        cmp dword[rdi + rcx + 20], edx
        cmove rax, rsi
        jmp ar_LBB45_8
ar_LBB45_6:
        xor eax, eax
ar_LBB45_8:
        pop rbp
        ret
thin_keep:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov r14d, esi
        mov r15, rdi
        mov rbx, qword[thin_store]
        test rbx, rbx
        jne ar_LBB46_3
        mov edi, 67108864
        call sparse
        mov rbx, rax
        mov qword[thin_store], rax
        test rax, rax
        je ar_LBB46_2
ar_LBB46_3:
        mov r12d, dword[thin_used]
        mov eax, 67108864
        sub eax, r12d
        cmp eax, r14d
        jae ar_LBB46_4
ar_LBB46_2:
        xor ebx, ebx
        jmp ar_LBB46_5
ar_LBB46_4:
        add rbx, r12
        mov rdi, rbx
        mov rsi, r15
        mov edx, r14d
        call copy
        add r14d, r12d
        mov dword[thin_used], r14d
ar_LBB46_5:
        mov rax, rbx
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
numeric:
        push rbp
        mov rbp, rsp
        mov eax, edx
        mov esi, esi
        xor r9d, r9d
        xor r8d, r8d
ar_LBB47_1:
        cmp rsi, r9
        je ar_LBB47_6
        movzx r10d, byte[rdi + r9]
        add r10d, -48
        cmp r10d, edx
        jae ar_LBB47_7
        mov r11, r8
        imul r11, rax
        inc r9
        mov r8d, r10d
        add r8, r11
        test rcx, rcx
        je ar_LBB47_1
        cmp r8, 67108864
        jbe ar_LBB47_1
        xor eax, eax
        jmp ar_LBB47_14
ar_LBB47_6:
        mov r9d, esi
ar_LBB47_7:
        xor eax, eax
        test rcx, rcx
        je ar_LBB47_9
        test r9d, r9d
        je ar_LBB47_14
ar_LBB47_9:
        mov edx, r9d
ar_LBB47_10:
        cmp rdx, rsi
        jae ar_LBB47_12
        cmp byte[rdi + rdx], 32
        lea rdx, [rdx + 1]
        je ar_LBB47_10
        jmp ar_LBB47_14
ar_LBB47_12:
        push 1
        pop rax
        test rcx, rcx
        je ar_LBB47_14
        mov dword[rcx], r8d
ar_LBB47_14:
        pop rbp
        ret
ar_label:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov r14, rdx
        mov ebx, esi
        mov r15, rdi
        mov rdi, rdx
        call length
        cmp eax, ebx
        jne ar_LBB48_1
        mov rdi, r15
        mov rsi, r14
        mov edx, ebx
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        jmp equal
ar_LBB48_1:
        xor eax, eax
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
bsd_index:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov qword[rbp - 48], rdx
        mov r14d, esi
        mov r15, rdi
        xor r12d, r12d
        lea rbx, [ar_L_str_92]
ar_LBB49_1:
        cmp r12d, 2
        je ar_LBB49_7
        xor r13d, r13d
ar_LBB49_3:
        cmp r13d, 2
        je ar_LBB49_9
        test r13d, r13d
        lea rax, [ar_L_str_90]
        lea rcx, [ar_L_str_91]
        cmove rax, rcx
        mov rdx, rbx
        lea rcx, [ar_L_str_93]
        cmove rdx, rcx
        test r12d, r12d
        cmovne rdx, rax
        mov rdi, r15
        mov esi, r14d
        call ar_label
        test eax, eax
        jne ar_LBB49_5
        inc r13d
        jmp ar_LBB49_3
ar_LBB49_9:
        inc r12d
        jmp ar_LBB49_1
ar_LBB49_5:
        cmp qword[rbp - 48], 0
        je ar_LBB49_7
        mov rax, qword[rbp - 48]
        mov dword[rax], 1
        mov dword[rax + 8], r12d
        mov dword[rax + 12], r13d
ar_LBB49_7:
        xor eax, eax
        cmp r12d, 2
        setb al
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
check_ranlib:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 56
        mov r14d, r8d
        mov r15d, esi
        lea ebx, [r14 + r14]
        xor r12d, r12d
        sub r15d, ebx
        jb ar_LBB50_18
        mov r13, rdi
        mov qword[rbp - 96], rdx
        mov dword[rbp - 60], ecx
        mov esi, r14d
        mov dword[rbp - 44], r9d
        mov edx, r9d
        call ar_word
        sub r15d, eax
        jb ar_LBB50_18
        mov ecx, eax
        xor r12d, r12d
        xor edx, edx
        div ebx
        test edx, edx
        je ar_LBB50_3
ar_LBB50_18:
        mov eax, r12d
        add rsp, 56
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ar_LBB50_3:
        mov eax, r14d
        add rax, r13
        mov dword[rbp - 48], ecx
        mov ecx, ecx
        mov qword[rbp - 88], rax
        mov qword[rbp - 56], rcx
        lea rdi, [rax + rcx]
        mov esi, r14d
        mov edx, dword[rbp - 44]
        call ar_word
        mov esi, eax
        mov eax, r15d
        sub eax, esi
        jb ar_LBB50_18
        cmp eax, 7
        ja ar_LBB50_18
        mov eax, ebx
        add r13, rax
        mov rdx, qword[rbp - 56]
        add rdx, r13
        test esi, esi
        je ar_LBB50_7
        lea eax, [rsi - 1]
        cmp byte[rdx + rax], 0
        jne ar_LBB50_18
ar_LBB50_7:
        mov eax, esi
        mov ecx, r15d
ar_LBB50_8:
        cmp rax, rcx
        jae ar_LBB50_9
        cmp byte[rdx + rax], 0
        lea rax, [rax + 1]
        je ar_LBB50_8
        jmp ar_LBB50_18
ar_LBB50_9:
        mov qword[rbp - 80], rsi
        mov qword[rbp - 56], rdx
        xor ecx, ecx
ar_LBB50_10:
        mov r12d, ecx
        cmp ecx, dword[rbp - 48]
        jae ar_LBB50_16
        mov qword[rbp - 72], r12
        mov r12d, dword[rbp - 72]
        mov rax, qword[rbp - 88]
        lea rdi, [rax + r12]
        mov esi, r14d
        mov edx, dword[rbp - 44]
        call ar_word
        mov r15d, eax
        add r12, r13
        mov rdi, r12
        mov r12, qword[rbp - 72]
        mov esi, r14d
        mov edx, dword[rbp - 44]
        call ar_word
        cmp r15d, dword[rbp - 80]
        jae ar_LBB50_16
        mov ecx, r15d
        mov rdx, qword[rbp - 56]
        cmp byte[rdx + rcx], 0
        je ar_LBB50_16
        test r15d, r15d
        je ar_LBB50_15
        dec r15d
        mov rcx, qword[rbp - 56]
        cmp byte[rcx + r15], 0
        jne ar_LBB50_16
ar_LBB50_15:
        mov rdi, qword[rbp - 96]
        mov esi, dword[rbp - 60]
        mov edx, eax
        call find_header
        lea ecx, [r12 + rbx]
        test rax, rax
        jne ar_LBB50_10
ar_LBB50_16:
        mov rax, r12
        xor r12d, r12d
        cmp eax, dword[rbp - 48]
        setae r12b
        jmp ar_LBB50_18
ar_word:
        push rbp
        mov rbp, rsp
        cmp esi, 8
        jne ar_LBB51_3
        xor eax, eax
        test edx, edx
        setne al
        cmp dword[rdi + 4*rax], 0
        je ar_LBB51_3
        push -1
        pop rax
        jmp ar_LBB51_6
ar_LBB51_3:
        test edx, edx
        je ar_LBB51_5
        mov eax, dword[rdi]
        jmp ar_LBB51_6
ar_LBB51_5:
        mov eax, esi
        mov eax, dword[rdi + rax - 4]
        bswap eax
ar_LBB51_6:
        pop rbp
        ret
reposition:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 104
        mov eax, esi
        mov ebx, edi
        mov r13d, dword[count]
        mov esi, edi
        mov qword[rbp - 64], rdx
        test rdx, rdx
        je ar_LBB52_9
        mov r15d, ecx
        mov qword[rbp - 56], r13
        mov r14, r13
        shl r14, 6
        mov qword[rbp - 48], rsi
        mov r12, rsi
        shl r12, 6
        mov qword[rbp - 72], r12
        xor r13d, r13d
ar_LBB52_2:
        cmp r14, r13
        je ar_LBB52_3
        cmp al, 109
        jne ar_LBB52_6
        cmp qword[rbp - 72], r13
        je ar_LBB52_15
ar_LBB52_6:
        lea rcx, [members]
        mov rdi, qword[r13 + rcx]
        mov rsi, qword[rbp - 64]
        mov r12d, eax
        call matches
        test eax, eax
        mov eax, r12d
        jne ar_LBB52_7
ar_LBB52_15:
        inc r15d
        add r13, 64
        jmp ar_LBB52_2
ar_LBB52_3:
        mov r13, qword[rbp - 56]
        jmp ar_LBB52_8
ar_LBB52_7:
        mov r13d, r15d
ar_LBB52_8:
        mov rsi, qword[rbp - 48]
ar_LBB52_9:
        cmp ebx, r13d
        sbb r13d, 0
        cmp r13d, ebx
        je ar_LBB52_14
        shl rsi, 6
        lea r15, [members]
        add rsi, r15
        lea rdi, [rbp - 136]
        push 64
        pop r14
        mov edx, r14d
        call copy
ar_LBB52_11:
        cmp ebx, r13d
        je ar_LBB52_13
        mov r12d, 0
        adc r12d, -1
        or r12d, 1
        add r12d, ebx
        mov edi, ebx
        shl rdi, 6
        add rdi, r15
        mov rsi, r12
        shl rsi, 6
        add rsi, r15
        mov edx, r14d
        call copy
        mov ebx, r12d
        jmp ar_LBB52_11
ar_LBB52_13:
        mov eax, r13d
        shl rax, 6
        add r15, rax
        lea rsi, [rbp - 136]
        push 64
        pop rdx
        mov rdi, r15
        call copy
ar_LBB52_14:
        add rsp, 104
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
new_ref:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 264
        mov r14, rsi
        mov r12, rdi
        mov rdi, qword[target]
        lea rdx, [new_ref.dest]
        xor ebx, ebx
        xor esi, esi
        call absolute_path
        test eax, eax
        je ar_LBB53_17
        test r14, r14
        je ar_LBB53_2
        lea r15, [new_ref.parent]
        xor ebx, ebx
        mov rdi, r14
        xor esi, esi
        mov rdx, r15
        call absolute_path
        test eax, eax
        jne ar_LBB53_4
        jmp ar_LBB53_17
ar_LBB53_2:
        xor r15d, r15d
ar_LBB53_4:
        lea rdx, [new_ref.file]
        mov rdi, r12
        mov rsi, r15
        call absolute_path
        test eax, eax
        je ar_LBB53_5
        lea r15, [new_ref.dest]
        lea r14, [new_ref.file]
        mov rdi, r15
        mov rsi, r14
        call folded
        xor ebx, ebx
        test eax, eax
        jne ar_LBB53_17
        cmp byte[r12], 47
        je ar_LBB53_15
        push 1
        pop r13
        push 2
        pop rax
        lea r14, [new_ref.file]
ar_LBB53_9:
        lea edx, [rax - 1]
        mov cl, byte[rdx + r14]
        test cl, cl
        je ar_LBB53_11
        cmp cl, byte[rdx + r15]
        jne ar_LBB53_11
        cmp cl, 47
        cmove r13d, eax
        inc eax
        jmp ar_LBB53_9
ar_LBB53_11:
        xor ebx, ebx
        mov r12d, r13d
ar_LBB53_12:
        mov eax, r12d
        movzx eax, byte[rax + r15]
        cmp eax, 47
        je ar_LBB53_18
        test eax, eax
        jne ar_LBB53_20
        jmp ar_LBB53_14
ar_LBB53_18:
        cmp ebx, 252
        ja ar_LBB53_5
        mov eax, ebx
        lea rdi, [rax + rbp]
        add rdi, -304
        lea rsi, [ar_L_str_96]
        push 3
        pop rdx
        call copy
        add ebx, 3
ar_LBB53_20:
        inc r12d
        jmp ar_LBB53_12
ar_LBB53_14:
        mov eax, r13d
        add r14, rax
ar_LBB53_15:
        mov rdi, r14
        call length
        lea r15d, [rax + rbx]
        cmp r15d, 255
        jbe ar_LBB53_16
ar_LBB53_5:
        xor ebx, ebx
ar_LBB53_17:
        mov rax, rbx
        add rsp, 264
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ar_LBB53_16:
        mov ecx, ebx
        lea rdi, [rcx + rbp]
        add rdi, -304
        inc eax
        mov rsi, r14
        mov edx, eax
        call copy
        inc r15d
        lea rdi, [rbp - 304]
        mov esi, r15d
        call thin_keep
        mov rbx, rax
        jmp ar_LBB53_17
add_ref:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        test rdi, rdi
        je ar_LBB54_1
        mov r12, rcx
        mov r13d, edx
        mov r14, rdi
        mov dword[rbp - 44], r8d
        mov qword[rbp - 56], r9
        mov rbx, rdi
        test edx, edx
        je ar_LBB54_7
        mov r15, rsi
        mov rdi, rsi
        call length
        lea esi, [rax + 1]
        mov rdi, r15
        call thin_keep
        mov rbx, rax
        test rax, rax
        je ar_LBB54_6
ar_LBB54_7:
        cmp byte[rbp + 16], 113
        jne ar_LBB54_12
        push -1
        pop r15
ar_LBB54_9:
        mov eax, dword[count]
        test r15d, r15d
        jns ar_LBB54_16
        cmp eax, 4096
        jne ar_LBB54_16
        lea rdi, [ar_L_str_59]
        jmp ar_LBB54_2
ar_LBB54_1:
        lea rdi, [ar_L_str_97]
ar_LBB54_2:
        xor esi, esi
        jmp ar_LBB54_3
ar_LBB54_12:
        push 1
        pop rsi
        mov rdi, rbx
        call locate
        mov r15d, eax
        cmp byte[newer_only], 1
        jne ar_LBB54_9
        test r15d, r15d
        js ar_LBB54_9
        mov eax, r15d
        shl rax, 6
        lea rcx, [members]
        mov rdx, qword[rbp - 56]
        cmp qword[rax + rcx + 48], rdx
        jb ar_LBB54_9
        mov dword[rax + rcx + 28], 1
        xor r12d, r12d
        jmp ar_LBB54_23
ar_LBB54_16:
        mov rdi, r12
        mov ecx, r15d
        test r15d, r15d
        jns ar_LBB54_18
        lea ecx, [rax + 1]
        mov dword[count], ecx
        mov ecx, eax
ar_LBB54_18:
        mov r12d, ecx
        mov esi, dword[rbp - 44]
        call thin_keep
        mov rcx, r12
        shl rcx, 6
        lea rsi, [members]
        mov qword[rcx + rsi + 8], rax
        test rax, rax
        je ar_LBB54_6
        mov rdi, r12
        xor r12d, r12d
        test r13d, r13d
        cmove r14, r12
        mov qword[rcx + rsi], rbx
        mov qword[rcx + rsi + 40], r14
        mov dword[rcx + rsi + 32], r13d
        mov eax, dword[rbp - 44]
        mov dword[rcx + rsi + 16], eax
        mov rax, qword[rbp - 56]
        mov qword[rcx + rsi + 48], rax
        and qword[rcx + rsi + 56], 0
        mov rdx, qword[rbp + 24]
        mov dword[rcx + rsi + 28], 1
        mov byte[replaced], 1
        test rdx, rdx
        je ar_LBB54_21
        mov ecx, dword[rbp + 32]
        movsx esi, byte[rbp + 16]
        call reposition
ar_LBB54_21:
        cmp dword[verbose], 0
        je ar_LBB54_23
        test r15d, r15d
        push 97
        pop rax
        push 114
        pop rdi
        cmovs edi, eax
        mov rsi, rbx
        call action
        jmp ar_LBB54_23
ar_LBB54_6:
        lea rdi, [ar_L_str_98]
        mov rsi, r14
ar_LBB54_3:
        call error
        push 1
        pop r12
ar_LBB54_23:
        mov eax, r12d
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
exports:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 136
        mov r12, rsi
        mov r15, rdi
        call is_coff
        mov rbx, qword[r15 + 8]
        mov r14d, dword[r15 + 16]
        test eax, eax
        je ar_LBB55_180
        xor r13d, r13d
        cmp r14d, 20
        jb ar_LBB55_274
        mov qword[rbp - 112], r12
        movzx r12d, word[rbx]
        test r12w, r12w
        je ar_LBB55_3
        cmp word[rbx + 16], 0
        jne ar_LBB55_274
        movzx eax, word[rbx + 18]
        test ax, 8194
        jne ar_LBB55_274
        movzx eax, word[rbx + 2]
        cmp ax, -257
        ja ar_LBB55_274
        push 20
        pop r9
        lea rcx, [rbx + 12]
        lea rsi, [rbx + 8]
        movzx r8d, ax
        push 18
        pop r10
        mov dword[rbp - 64], 65534
ar_LBB55_45:
        test r8d, r8d
        je ar_LBB55_274
        mov eax, r14d
        sub eax, r9d
        xor r13d, r13d
        push 40
        pop rdi
        xor edx, edx
        div edi
        cmp r8d, eax
        ja ar_LBB55_274
        mov eax, dword[rsi]
        mov esi, dword[rcx]
        mov qword[rbp - 56], rax
        test rax, rax
        jne ar_LBB55_49
        test esi, esi
        jne ar_LBB55_274
ar_LBB55_49:
        imul ecx, r8d, 40
        add ecx, r9d
        mov rdx, qword[rbp - 56]
        test rdx, rdx
        je ar_LBB55_50
        lea eax, [r14 - 4]
        xor r13d, r13d
        cmp edx, eax
        ja ar_LBB55_274
        mov dword[rbp - 100], ecx
        cmp edx, ecx
        jb ar_LBB55_274
        mov ecx, r14d
        mov rdi, qword[rbp - 56]
        sub ecx, edi
        lea eax, [rcx - 4]
        xor r13d, r13d
        xor edx, edx
        div r10d
        cmp esi, eax
        ja ar_LBB55_274
        lea rdx, [rbx + rdi]
        mov eax, esi
        imul eax, r10d
        mov edi, dword[rax + rdx]
        cmp edi, 4
        jb ar_LBB55_274
        sub ecx, eax
        cmp edi, ecx
        ja ar_LBB55_274
        add rdx, rax
        cmp edi, 4
        mov qword[rbp - 152], rdx
        jne ar_LBB55_58
        push 4
        pop rax
        mov qword[rbp - 136], rax
        jmp ar_LBB55_59
ar_LBB55_180:
        push 1
        pop r13
        mov rax, 282584257676671
        mov qword[rbp - 168], rax
        cmp r14d, 4
        jb ar_LBB55_181
        lea rsi, [rbp - 168]
        push 4
        pop rdx
        mov rdi, rbx
        call equal
        test eax, eax
        je ar_LBB55_181
        xor r13d, r13d
        cmp r14d, 64
        jb ar_LBB55_274
        lea rsi, [rbp - 168]
        push 7
        pop rdx
        mov rdi, rbx
        call equal
        test eax, eax
        je ar_LBB55_274
        cmp word[rbx + 16], 1
        jne ar_LBB55_274
        cmp word[rbx + 18], 62
        jne ar_LBB55_274
        cmp dword[rbx + 20], 1
        jne ar_LBB55_274
        cmp word[rbx + 52], 64
        jne ar_LBB55_274
        cmp word[rbx + 58], 64
        jne ar_LBB55_274
        mov rsi, qword[rbx + 40]
        mov rax, r14
        sub rax, rsi
        setb cl
        cmp rsi, 64
        jb ar_LBB55_274
        test cl, cl
        jne ar_LBB55_274
        cmp rax, 64
        jb ar_LBB55_274
        mov qword[rbp - 112], r12
        add rsi, rbx
        movzx r12d, word[rbx + 60]
        movzx edi, word[rbx + 62]
        test r12, r12
        je ar_LBB55_194
        cmp r12w, -257
        ja ar_LBB55_274
        cmp qword[rsi + 32], 0
        jne ar_LBB55_274
        jmp ar_LBB55_197
ar_LBB55_181:
ar_LBB55_274:
        mov eax, r13d
        add rsp, 136
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ar_LBB55_3:
        cmp word[rbx + 6], -31132
        jne ar_LBB55_274
        movzx eax, word[rbx + 4]
        test ax, ax
        je ar_LBB55_5
        cmp r14d, 56
        jb ar_LBB55_274
        cmp ax, 1
        je ar_LBB55_274
        lea rdi, [rbx + 12]
        lea rsi, [coff_exports.big_uuid]
        push 16
        pop rdx
        call equal
        test eax, eax
        je ar_LBB55_274
        cmp dword[rbx + 28], 0
        jne ar_LBB55_274
        cmp dword[rbx + 32], 0
        jne ar_LBB55_274
        cmp dword[rbx + 36], 0
        jne ar_LBB55_274
        cmp dword[rbx + 40], 0
        jne ar_LBB55_274
        mov r8d, dword[rbx + 44]
        lea rsi, [rbx + 48]
        lea rcx, [rbx + 52]
        push 56
        pop r9
        push 20
        pop r10
        push -2
        pop rax
        mov dword[rbp - 64], eax
        jmp ar_LBB55_45
ar_LBB55_5:
        mov eax, dword[rbx + 12]
        lea ecx, [r14 - 20]
        cmp eax, ecx
        ja ar_LBB55_274
        add rax, 20
        cmp r14d, eax
        jbe ar_LBB55_12
        test r14b, 7
        jne ar_LBB55_274
        mov ecx, r14d
        sub ecx, eax
        cmp ecx, 7
        ja ar_LBB55_274
        mov rcx, rax
ar_LBB55_10:
        cmp r14, rcx
        je ar_LBB55_12
        cmp byte[rbx + rcx], 10
        lea rcx, [rcx + 1]
        je ar_LBB55_10
        jmp ar_LBB55_274
ar_LBB55_12:
        movzx edx, word[rbx + 18]
        cmp edx, 19
        ja ar_LBB55_274
        mov r12d, edx
        and r12d, 3
        cmp r12d, 3
        je ar_LBB55_274
        cmp dx, 3
        ja ar_LBB55_16
        cmp word[rbx + 16], 0
        je ar_LBB55_274
ar_LBB55_16:
        and edx, -4
        xor ecx, ecx
        cmp edx, 16
        sete cl
        or ecx, 2
        mov esi, eax
        xor r14d, r14d
        push 20
        pop rdi
        xor edx, edx
ar_LBB55_17:
        cmp edx, ecx
        je ar_LBB55_18
        mov r9d, edi
        cmp edi, eax
        mov r8d, eax
        cmova r8d, edi
ar_LBB55_25:
        cmp r9, rsi
        jae ar_LBB55_29
        cmp byte[rbx + r9], 0
        je ar_LBB55_28
        inc r9
        jmp ar_LBB55_25
ar_LBB55_28:
        mov r8d, r9d
ar_LBB55_29:
        mov r9d, r8d
        sub r9d, edi
        je ar_LBB55_30
        cmp r8d, eax
        je ar_LBB55_30
        test edx, edx
        cmove r14d, r9d
        inc r8d
        inc edx
        mov edi, r8d
        jmp ar_LBB55_17
ar_LBB55_50:
        mov dword[rbp - 100], ecx
        xor eax, eax
        mov qword[rbp - 136], rax
        xor eax, eax
        mov qword[rbp - 152], rax
ar_LBB55_59:
        mov rax, qword[coff_marks]
        test rax, rax
        mov dword[rbp - 104], r8d
        mov dword[rbp - 116], r9d
        mov dword[rbp - 128], r10d
        jne ar_LBB55_61
        mov edi, 12116878
        mov r13, rsi
        call sparse
        mov rsi, r13
        mov qword[coff_marks], rax
        test rax, rax
        je ar_LBB55_273
ar_LBB55_61:
        lea edi, [r14 + 7]
        shr edi, 3
        xor ecx, ecx
        mov edx, dword[rbp - 100]
ar_LBB55_62:
        cmp rdi, rcx
        je ar_LBB55_63
        mov byte[rax + rcx], 0
        inc rcx
        jmp ar_LBB55_62
ar_LBB55_63:
        mov qword[rbp - 88], rax
        mov qword[rbp - 80], rsi
        xor r13d, r13d
        mov edi, r14d
        xor esi, esi
        call claim
        test eax, eax
        je ar_LBB55_274
        mov rax, qword[rbp - 80]
        mov edx, eax
        imul edx, dword[rbp - 128]
        add edx, dword[rbp - 136]
        mov edi, r14d
        mov rsi, qword[rbp - 56]
        call claim
        mov r11d, dword[rbp - 128]
        test eax, eax
        mov r10, qword[rbp - 88]
        mov r8d, dword[rbp - 104]
        mov ecx, dword[rbp - 116]
        je ar_LBB55_274
        mov rdi, qword[rbp - 56]
        add rdi, rbx
        mov esi, r11d
        xor r9d, r9d
        mov qword[rbp - 56], rdi
        mov qword[rbp - 144], rsi
ar_LBB55_66:
        mov rax, qword[rbp - 80]
        mov edx, eax
        sub edx, r9d
        jbe ar_LBB55_67
        mov eax, r9d
        imul eax, r11d
        add rax, rdi
        mov ecx, r8d
        test r12w, r12w
        je ar_LBB55_76
        movzx r8d, word[rax + 12]
        jmp ar_LBB55_78
ar_LBB55_76:
        mov r8d, dword[rax + 12]
ar_LBB55_78:
        mov dword[rbp - 48], r8d
        movzx r8d, byte[rax + rsi - 1]
        xor r13d, r13d
        mov r11, r8
        mov qword[rbp - 96], r8
        cmp edx, r8d
        jbe ar_LBB55_274
        movzx esi, byte[rax + rsi - 2]
        mov edx, dword[rax + 8]
        mov r8d, dword[rbp - 48]
        cmp r8d, ecx
        jbe ar_LBB55_81
        mov ecx, r8d
        cmp r8d, dword[rbp - 64]
        jb ar_LBB55_274
ar_LBB55_81:
        mov edi, r9d
        mov byte[r10 + rdi + 8388608], 1
        mov qword[rbp - 72], r9
        lea r8d, [r9 + 1]
        xor r9d, r9d
ar_LBB55_82:
        cmp qword[rbp - 96], r9
        je ar_LBB55_83
        lea r10d, [r8 + r9]
        mov r11, qword[rbp - 88]
        mov byte[r11 + r10 + 8388608], 0
        mov r10, qword[rbp - 88]
        inc r9
        jmp ar_LBB55_82
ar_LBB55_83:
        mov r8d, dword[rax]
        mov rcx, rax
        test r8d, r8d
        mov r11d, dword[rbp - 128]
        jne ar_LBB55_87
        mov r8d, dword[rax + 4]
        cmp r8, 4
        jb ar_LBB55_274
        cmp r8d, dword[rbp - 136]
        jae ar_LBB55_274
        mov r9, qword[rbp - 152]
        lea rcx, [r9 + r8]
        mov r8b, byte[r9 + r8]
ar_LBB55_87:
        mov qword[rbp - 160], rcx
        test r8b, r8b
        mov ecx, dword[rbp - 116]
        mov r9, qword[rbp - 72]
        je ar_LBB55_274
        cmp esi, 105
        jne ar_LBB55_95
        cmp dword[rbp - 48], 0
        jne ar_LBB55_95
        test edx, edx
        jne ar_LBB55_95
        cmp dword[rbp - 96], 1
        mov r8d, dword[rbp - 104]
        jne ar_LBB55_274
        mov rsi, qword[rbp - 80]
        mov r9, qword[rbp - 144]
        cmp dword[rax + r9], esi
        jae ar_LBB55_274
        mov esi, dword[rax + r9 + 4]
        add esi, -5
        cmp esi, -4
        mov r9, qword[rbp - 72]
        jb ar_LBB55_274
        mov byte[r10 + rdi + 8388608], 2
ar_LBB55_107:
        mov esi, dword[rbp - 48]
        or edx, esi
        setne dl
        cmp esi, dword[rbp - 64]
        je ar_LBB55_118
        test dl, dl
        je ar_LBB55_118
        mov rdi, qword[rbp - 160]
        cmp rdi, rax
        je ar_LBB55_110
        mov r13, rdi
        call length
        mov rdx, r13
        mov ecx, eax
        jmp ar_LBB55_117
ar_LBB55_95:
        cmp esi, 3
        mov r8d, dword[rbp - 104]
        jne ar_LBB55_104
        cmp dword[rbp - 48], 0
        je ar_LBB55_104
        cmp dword[rbp - 48], r8d
        ja ar_LBB55_118
        cmp byte[rbp - 96], 1
        jne ar_LBB55_118
        mov rdx, qword[rbp - 144]
        cmp byte[rax + rdx + 14], 5
        jne ar_LBB55_118
        mov rsi, qword[rbp - 144]
        movzx edx, word[rax + rsi + 12]
        test r12w, r12w
        jne ar_LBB55_102
        movzx eax, word[rax + rsi + 16]
        shl eax, 16
        or eax, edx
        mov edx, eax
ar_LBB55_102:
        lea eax, [rdx - 1]
        cmp eax, r8d
        jae ar_LBB55_274
        cmp edx, dword[rbp - 48]
        jne ar_LBB55_118
        jmp ar_LBB55_274
ar_LBB55_104:
        cmp esi, 2
        je ar_LBB55_107
        cmp esi, 127
        je ar_LBB55_107
        cmp esi, 105
        je ar_LBB55_107
        jmp ar_LBB55_118
ar_LBB55_110:
        xor ecx, ecx
ar_LBB55_111:
        cmp rcx, 8
        je ar_LBB55_112
        cmp byte[rax + rcx], 0
        je ar_LBB55_113
        inc rcx
        jmp ar_LBB55_111
ar_LBB55_112:
        push 8
        pop rax
        mov ecx, eax
ar_LBB55_113:
        mov rdx, qword[rbp - 160]
ar_LBB55_117:
        xor r13d, r13d
        mov rdi, qword[rbp - 112]
        mov rsi, r15
        xor r8d, r8d
        call add_symbol
        test eax, eax
        mov r10, qword[rbp - 88]
        mov r8d, dword[rbp - 104]
        mov ecx, dword[rbp - 116]
        mov r11d, dword[rbp - 128]
        mov r9, qword[rbp - 72]
        je ar_LBB55_274
ar_LBB55_118:
        mov rax, qword[rbp - 96]
        add r9d, eax
        inc r9d
        mov rdi, qword[rbp - 56]
        mov rsi, qword[rbp - 144]
        jmp ar_LBB55_66
ar_LBB55_18:
        mov edx, ecx
        jmp ar_LBB55_19
ar_LBB55_30:
        mov edi, r8d
ar_LBB55_19:
        xor r13d, r13d
        cmp edx, ecx
        jb ar_LBB55_274
        cmp edi, eax
        jne ar_LBB55_274
        add rbx, 20
        push 1
        pop r8
        mov rdi, qword[rbp - 112]
        mov rsi, r15
        mov rdx, rbx
        mov ecx, r14d
        call add_symbol
        test eax, eax
        je ar_LBB55_274
        push 1
        pop rax
        mov r13d, eax
        cmp r12d, 1
        je ar_LBB55_274
        mov rdi, qword[rbp - 112]
        mov rsi, r15
        mov rdx, rbx
        mov ecx, r14d
        xor r8d, r8d
        add rsp, 136
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp add_symbol
ar_LBB55_58:
        mov qword[rbp - 136], rdi
        lea eax, [rdi - 1]
        cmp byte[rdx + rax], 0
        jne ar_LBB55_274
        jmp ar_LBB55_59
ar_LBB55_194:
        mov r12, qword[rsi + 32]
        cmp r12, 65280
        jb ar_LBB55_274
ar_LBB55_197:
        shr rax, 6
        cmp r12, rax
        ja ar_LBB55_274
        cmp edi, 65535
        je ar_LBB55_199
        cmp di, -257
        ja ar_LBB55_274
        cmp dword[rsi + 40], 0
        jne ar_LBB55_274
        jmp ar_LBB55_202
ar_LBB55_67:
        mov r9d, ecx
        xor eax, eax
ar_LBB55_68:
        cmp rax, qword[rbp - 80]
        je ar_LBB55_121
        cmp byte[r10 + rax + 8388608], 2
        jne ar_LBB55_120
        mov ecx, eax
        mov edx, eax
ar_LBB55_71:
        mov edx, edx
        movzx esi, byte[r10 + rdx + 8388608]
        cmp esi, 2
        jne ar_LBB55_72
        mov byte[r10 + rdx + 8388608], 3
        inc edx
        imul edx, r11d
        mov edx, dword[rdi + rdx]
        jmp ar_LBB55_71
ar_LBB55_72:
        cmp esi, 1
        jne ar_LBB55_273
ar_LBB55_73:
        mov ecx, ecx
        cmp byte[r10 + rcx + 8388608], 3
        jne ar_LBB55_120
        mov byte[r10 + rcx + 8388608], 1
        inc ecx
        imul ecx, r11d
        mov ecx, dword[rdi + rcx]
        jmp ar_LBB55_73
ar_LBB55_120:
        inc rax
        jmp ar_LBB55_68
ar_LBB55_199:
        mov edi, dword[rsi + 40]
        cmp edi, 65280
        jb ar_LBB55_274
ar_LBB55_202:
        cmp dword[rsi + 4], 0
        jne ar_LBB55_274
        cmp edi, r12d
        jae ar_LBB55_274
        xor r13d, r13d
        test edi, edi
        je ar_LBB55_205
        mov eax, edi
        mov rcx, rax
        shl rcx, 6
        cmp dword[rsi + rcx + 4], 3
        jne ar_LBB55_274
        jmp ar_LBB55_207
ar_LBB55_121:
        mov ecx, r9d
        add rcx, rbx
        mov eax, r8d
        mov qword[rbp - 72], rax
        lea rax, [rbx + 4]
        mov qword[rbp - 128], rax
        xor eax, eax
        mov qword[rbp - 48], rax
        mov qword[rbp - 64], rcx
        mov qword[rbp - 112], rcx
ar_LBB55_122:
        mov rax, qword[rbp - 48]
        cmp rax, qword[rbp - 72]
        je ar_LBB55_123
        imul rcx, qword[rbp - 48], 40
        mov rax, qword[rbp - 64]
        mov qword[rbp - 56], rcx
        mov al, byte[rax + rcx]
        test al, al
        je ar_LBB55_124
        mov rcx, qword[rbp - 64]
        mov rdx, qword[rbp - 56]
        mov r15d, dword[rcx + rdx + 36]
        mov ecx, r15d
        and ecx, 15728640
        cmp ecx, 15728640
        je ar_LBB55_124
        mov rcx, qword[rbp - 64]
        mov rdx, qword[rbp - 56]
        mov esi, dword[rcx + rdx + 16]
        mov dword[rbp - 96], esi
        mov esi, dword[rcx + rdx + 20]
        cmp al, 47
        jne ar_LBB55_136
        xor eax, eax
        push 1
        pop rcx
ar_LBB55_129:
        cmp rcx, 8
        je ar_LBB55_133
        mov rdx, qword[rbp - 112]
        movzx edx, byte[rdx + rcx]
        test edx, edx
        je ar_LBB55_133
        lea edi, [rdx - 58]
        cmp dil, -10
        jb ar_LBB55_124
        imul eax, eax, 10
        add eax, edx
        add eax, -48
        inc rcx
        jmp ar_LBB55_129
ar_LBB55_133:
        cmp eax, 4
        jb ar_LBB55_124
        cmp eax, dword[rbp - 136]
        jae ar_LBB55_124
        mov eax, eax
        mov rcx, qword[rbp - 152]
        cmp byte[rcx + rax], 0
        je ar_LBB55_124
ar_LBB55_136:
        test esi, esi
        jne ar_LBB55_138
        mov ecx, r15d
        mov eax, r15d
        and ecx, 128
        jne ar_LBB55_140
ar_LBB55_138:
        mov edi, r14d
        mov edx, dword[rbp - 96]
        call claim
        test eax, eax
        je ar_LBB55_124
        mov rax, qword[rbp - 64]
        mov rcx, qword[rbp - 56]
        mov eax, dword[rax + rcx + 36]
ar_LBB55_140:
        mov rcx, qword[rbp - 64]
        mov rdx, qword[rbp - 56]
        mov esi, dword[rcx + rdx + 24]
        movzx r13d, word[rcx + rdx + 32]
        bt eax, 24
        jb ar_LBB55_141
        mov r12d, esi
        test r13d, r13d
        jne ar_LBB55_149
        xor r13d, r13d
        mov r12d, esi
        jmp ar_LBB55_155
ar_LBB55_141:
        mov eax, r14d
        sub eax, esi
        setb cl
        cmp r13d, 65535
        jne ar_LBB55_124
        cmp esi, dword[rbp - 100]
        jb ar_LBB55_124
        test cl, cl
        jne ar_LBB55_124
        cmp eax, 10
        jb ar_LBB55_124
        mov r13d, dword[rbx + rsi]
        cmp r13d, 65536
        jb ar_LBB55_124
        cmp dword[rbx + rsi + 4], 0
        jne ar_LBB55_124
        cmp word[rbx + rsi + 8], 0
        jne ar_LBB55_124
        dec r13d
        lea r12d, [rsi + 10]
ar_LBB55_149:
        cmp r12d, dword[rbp - 100]
        jb ar_LBB55_124
        cmp r14d, r12d
        jb ar_LBB55_124
        test r15b, r15b
        setns cl
        mov eax, r14d
        sub eax, r12d
        xor edx, edx
        push 10
        pop rdi
        div edi
        test r13d, r13d
        sete dl
        cmp r13d, eax
        ja ar_LBB55_124
        or dl, cl
        je ar_LBB55_124
ar_LBB55_155:
        shr r15d, 24
        and r15d, 1
        add r15d, r13d
        imul edx, r15d, 10
        mov edi, r14d
        call claim
        test eax, eax
        je ar_LBB55_124
        mov eax, r12d
        add rax, rbx
        mov ecx, r13d
        imul rcx, rcx, 10
        xor edx, edx
ar_LBB55_157:
        cmp rcx, rdx
        je ar_LBB55_172
        mov r9d, edx
        and r9d, -2
        movzx r8d, word[rax + r9 + 8]
        test r8d, r8d
        je ar_LBB55_171
        mov edi, dword[rax + r9]
        mov esi, dword[rax + r9 + 4]
        push 8
        pop r10
        cmp r8d, 1
        je ar_LBB55_166
        cmp r8d, 10
        je ar_LBB55_165
        cmp r8d, 15
        jne ar_LBB55_164
        test rdx, rdx
        je ar_LBB55_124
        cmp word[rax + r9 - 2], 14
        je ar_LBB55_171
        jmp ar_LBB55_124
ar_LBB55_165:
        push 2
        pop r10
        jmp ar_LBB55_166
ar_LBB55_164:
        xor r9d, r9d
        cmp r8w, 12
        setne r9b
        lea r10d, [r9 + 2*r9]
        inc r10d
ar_LBB55_166:
        cmp r8w, 16
        ja ar_LBB55_124
        cmp esi, dword[rbp - 80]
        jae ar_LBB55_124
        mov r8d, dword[rbp - 96]
        sub r8d, edi
        setb dil
        mov r9, qword[rbp - 88]
        cmp byte[r9 + rsi + 8388608], 0
        je ar_LBB55_124
        test dil, dil
        jne ar_LBB55_124
        cmp r10d, r8d
        ja ar_LBB55_124
ar_LBB55_171:
        add rdx, 10
        jmp ar_LBB55_157
ar_LBB55_172:
        mov rax, qword[rbp - 64]
        mov rcx, qword[rbp - 56]
        movzx r12d, word[rax + rcx + 34]
        mov r15d, dword[rax + rcx + 28]
        imul edx, r12d, 6
        mov edi, r14d
        mov esi, r15d
        call claim
        test eax, eax
        je ar_LBB55_124
        add r15, qword[rbp - 128]
        imul rax, r12, 6
        xor ecx, ecx
ar_LBB55_174:
        cmp rax, rcx
        je ar_LBB55_179
        cmp word[r15 + rcx], 0
        jne ar_LBB55_178
        mov edx, dword[r15 + rcx - 4]
        cmp edx, dword[rbp - 80]
        jae ar_LBB55_124
        mov rsi, qword[rbp - 88]
        cmp byte[rsi + rdx + 8388608], 0
        je ar_LBB55_124
ar_LBB55_178:
        add rcx, 6
        jmp ar_LBB55_174
ar_LBB55_179:
        inc qword[rbp - 48]
        add qword[rbp - 112], 40
        jmp ar_LBB55_122
ar_LBB55_205:
        xor eax, eax
ar_LBB55_207:
        shl rax, 6
        add rax, rsi
        add rax, 32
        mov qword[rbp - 48], rax
        mov eax, r12d
        mov qword[rbp - 56], rax
        push 1
        pop rax
        mov qword[rbp - 64], rax
        xor eax, eax
        mov qword[rbp - 72], rax
        xor eax, eax
        mov qword[rbp - 80], rax
ar_LBB55_208:
        mov rax, qword[rbp - 64]
        cmp rax, qword[rbp - 56]
        jae ar_LBB55_244
        mov r11, qword[rbp - 64]
        shl r11, 6
        mov eax, dword[rsi + r11 + 4]
        cmp eax, 8
        je ar_LBB55_212
        xor r13d, r13d
        mov rcx, r14
        sub rcx, qword[rsi + r11 + 24]
        jb ar_LBB55_274
        cmp qword[rsi + r11 + 32], rcx
        ja ar_LBB55_274
ar_LBB55_212:
        lea rcx, [rsi + r11]
        test edi, edi
        je ar_LBB55_214
        mov edx, dword[rcx]
        mov r8, qword[rbp - 48]
        cmp qword[r8], rdx
        jbe ar_LBB55_273
ar_LBB55_214:
        cmp eax, 2
        je ar_LBB55_222
        cmp eax, 18
        je ar_LBB55_230
        cmp eax, 4
        je ar_LBB55_236
        cmp eax, 9
        je ar_LBB55_236
        cmp eax, 3
        jne ar_LBB55_235
        mov rax, qword[rsi + r11 + 32]
        xor r13d, r13d
        test rax, rax
        je ar_LBB55_274
        mov rcx, qword[rsi + r11 + 24]
        cmp byte[rbx + rcx], 0
        jne ar_LBB55_274
        add rcx, rbx
        cmp byte[rcx + rax - 1], 0
        je ar_LBB55_235
        jmp ar_LBB55_274
ar_LBB55_236:
        xor ecx, ecx
        cmp eax, 4
        sete al
        mov r8d, dword[rsi + r11 + 40]
        xor r13d, r13d
        cmp r8d, r12d
        jae ar_LBB55_274
        shl r8, 6
        cmp dword[rsi + r8 + 4], 2
        jne ar_LBB55_274
        cmp dword[rsi + r11 + 44], r12d
        jae ar_LBB55_274
        mov cl, al
        lea ecx, [8*rcx + 16]
        mov r9, qword[rsi + r11 + 56]
        mov rax, rcx
        mov qword[rbp - 88], rcx
        mov eax, ecx
        cmp r9, rax
        jne ar_LBB55_274
        mov rcx, qword[rsi + r11 + 32]
        xor r13d, r13d
        mov rax, rcx
        xor edx, edx
        div r9
        test rdx, rdx
        jne ar_LBB55_274
        lea rax, [rsi + r11]
        add rax, 24
        mov qword[rbp - 96], rax
        add r8, rsi
        add r8, 32
        xor edx, edx
ar_LBB55_242:
        mov r9d, edx
        cmp rcx, r9
        jbe ar_LBB55_235
        mov rax, qword[rbp - 96]
        mov rax, qword[rax]
        add rax, rbx
        mov r10d, dword[r9 + rax + 12]
        mov rax, qword[r8]
        xor r13d, r13d
        xor edx, edx
        push 24
        pop r11
        div r11
        mov rdx, qword[rbp - 88]
        add edx, r9d
        cmp rax, r10
        ja ar_LBB55_242
        jmp ar_LBB55_274
ar_LBB55_230:
        xor r13d, r13d
        cmp qword[rbp - 72], 0
        jne ar_LBB55_274
        cmp qword[rsi + r11 + 8], 0
        jne ar_LBB55_274
        cmp dword[rsi + r11 + 44], 0
        jne ar_LBB55_274
        cmp qword[rsi + r11 + 56], 4
        jne ar_LBB55_274
        test byte[rsi + r11 + 24], 3
        mov qword[rbp - 72], rcx
        je ar_LBB55_235
        jmp ar_LBB55_274
ar_LBB55_222:
        xor r13d, r13d
        cmp qword[rbp - 80], 0
        jne ar_LBB55_274
        mov eax, dword[rsi + r11 + 40]
        test rax, rax
        je ar_LBB55_274
        cmp eax, r12d
        jae ar_LBB55_274
        shl rax, 6
        cmp dword[rsi + rax + 4], 3
        jne ar_LBB55_274
        mov rax, qword[rsi + r11 + 32]
        test rax, rax
        je ar_LBB55_274
        xor r13d, r13d
        xor edx, edx
        push 24
        pop r8
        div r8
        test rdx, rdx
        jne ar_LBB55_274
        cmp qword[rsi + r11 + 56], 24
        jne ar_LBB55_274
        mov edx, dword[rsi + r11 + 44]
        mov qword[rbp - 80], rcx
        cmp rax, rdx
        jb ar_LBB55_274
ar_LBB55_235:
        inc qword[rbp - 64]
        jmp ar_LBB55_208
ar_LBB55_244:
        cmp qword[rbp - 80], 0
        je ar_LBB55_245
        mov rax, qword[rbp - 80]
        mov rax, qword[rax + 32]
        xor r13d, r13d
        xor edx, edx
        push 24
        pop rcx
        div rcx
        mov qword[rbp - 48], rax
        cmp qword[rbp - 72], 0
        je ar_LBB55_249
        mov rax, qword[rbp - 72]
        mov eax, dword[rax + 40]
        mov rcx, qword[rbp - 80]
        sub rcx, rsi
        sar rcx, 6
        cmp rcx, rax
        jne ar_LBB55_274
        mov rax, qword[rbp - 48]
        lea eax, [4*rax]
        mov rcx, qword[rbp - 72]
        cmp qword[rcx + 32], rax
        jne ar_LBB55_274
ar_LBB55_249:
        mov rcx, qword[rbp - 80]
        mov eax, dword[rcx + 40]
        mov rcx, qword[rcx + 24]
        add rcx, rbx
        mov qword[rbp - 96], rcx
        shl rax, 6
        add rax, rsi
        add rax, 32
        mov qword[rbp - 56], rax
        mov dword[rbp - 64], 0
        mov dword[rbp - 88], 0
ar_LBB55_250:
        mov eax, dword[rbp - 88]
        cmp dword[rbp - 48], eax
        je ar_LBB55_251
        mov edx, 0
        cmp qword[rbp - 72], 0
        je ar_LBB55_254
        mov rax, qword[rbp - 72]
        mov rax, qword[rax + 24]
        add rax, rbx
        mov ecx, dword[rbp - 64]
        mov edx, dword[rcx + rax]
ar_LBB55_254:
        mov eax, dword[rbp - 88]
        imul rsi, rax, 24
        mov rax, qword[rbp - 96]
        add rax, rsi
        mov eax, dword[rax]
        mov rcx, qword[rbp - 56]
        cmp qword[rcx], rax
        jbe ar_LBB55_273
        mov rdi, qword[rbp - 96]
        movzx ecx, byte[rdi + rsi + 4]
        movzx esi, word[rdi + rsi + 6]
        cmp dword[rbp - 88], 0
        je ar_LBB55_256
        cmp si, -1
        je ar_LBB55_265
        movzx r13d, si
        jmp ar_LBB55_257
ar_LBB55_256:
        xor r13d, r13d
        test si, si
        mov esi, 0
        jne ar_LBB55_274
ar_LBB55_257:
        test edx, edx
        jne ar_LBB55_273
        lea edx, [rsi + 15]
        cmp dx, 2
        jb ar_LBB55_267
        cmp si, -257
        ja ar_LBB55_273
        cmp r13d, r12d
        mov r13d, 0
        jae ar_LBB55_274
        test rax, rax
        je ar_LBB55_272
        test si, si
        jne ar_LBB55_268
        jmp ar_LBB55_272
ar_LBB55_265:
        cmp edx, 65280
        jb ar_LBB55_273
        mov r13d, 0
        cmp edx, r12d
        jae ar_LBB55_274
ar_LBB55_267:
        test rax, rax
        je ar_LBB55_272
ar_LBB55_268:
        mov edx, ecx
        shr edx, 4
        lea esi, [rdx - 3]
        cmp esi, -2
        setb sil
        cmp edx, 10
        setne dl
        test dl, sil
        jne ar_LBB55_272
        and ecx, 15
        add ecx, -3
        cmp ecx, 2
        jb ar_LBB55_272
        mov rcx, qword[rbp - 56]
        mov r14, qword[rcx - 8]
        add r14, rbx
        cmp byte[rax + r14], 0
        je ar_LBB55_272
        add r14, rax
        mov rdi, r14
        call length
        xor r13d, r13d
        mov rdi, qword[rbp - 112]
        mov rsi, r15
        mov rdx, r14
        mov ecx, eax
        xor r8d, r8d
        call add_symbol
        test eax, eax
        je ar_LBB55_274
ar_LBB55_272:
        inc dword[rbp - 88]
        add dword[rbp - 64], 4
        jmp ar_LBB55_250
ar_LBB55_273:
        xor r13d, r13d
        jmp ar_LBB55_274
ar_LBB55_123:
        mov rax, qword[rbp - 72]
        mov qword[rbp - 48], rax
ar_LBB55_124:
        xor r13d, r13d
        mov rax, qword[rbp - 48]
        cmp rax, qword[rbp - 72]
        setae r13b
        jmp ar_LBB55_274
ar_LBB55_245:
        xor r13d, r13d
        cmp qword[rbp - 72], 0
        sete r13b
        jmp ar_LBB55_274
ar_LBB55_251:
        push 1
        pop rax
        mov r13d, eax
        jmp ar_LBB55_274
is_coff:
        mov edx, dword[rdi + 16]
        xor eax, eax
        cmp edx, 2
        jb ar_LBB56_6
        push rbp
        mov rbp, rsp
        mov rcx, qword[rdi + 8]
        cmp word[rcx], -31132
        jne ar_LBB56_3
        push 1
        pop rax
        jmp ar_LBB56_5
ar_LBB56_3:
        cmp edx, 4
        jb ar_LBB56_5
        xor eax, eax
        cmp dword[rcx], -65536
        sete al
ar_LBB56_5:
        pop rbp
ar_LBB56_6:
        ret
gnu_long:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        push 1
        pop rbx
        cmp esi, 15
        ja ar_LBB57_6
        mov r14d, esi
        mov r15, rdi
        call base
        cmp rax, r15
        jne ar_LBB57_6
        cmp r14d, 2
        jne ar_LBB57_5
        cmp byte[r15], 35
        jne ar_LBB57_5
        cmp byte[r15 + 1], 49
        je ar_LBB57_6
ar_LBB57_5:
        mov rdi, r15
        mov esi, r14d
        xor edx, edx
        call bsd_index
        xor ebx, ebx
        test eax, eax
        setne bl
ar_LBB57_6:
        mov eax, ebx
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
index_bytes:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov rbx, rdi
        mov r14d, dword[rdi]
        inc r14d
        call record_size
        imul eax, r14d
        add eax, dword[rbx + 4]
        pop rbx
        pop r14
        pop rbp
        ret
record_size:
        push rbp
        mov rbp, rsp
        cmp dword[ar_format+8], 0
        sete cl
        cmp dword[ar_format], 1
        push 2
        pop rax
        sbb eax, 0
        xor cl, 3
        shl eax, cl
        pop rbp
        ret
bsd_header:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov r14d, edx
        mov r15, rsi
        mov rbx, rdi
        lea edx, [rcx + r14]
        lea rsi, [ar_L_str_109]
        call header
        lea rdi, [rbx + 3]
        mov r14d, r14d
        mov rsi, r14
        call decimal
        mov rdi, r15
        call length
        mov r12d, eax
        lea rdi, [rbx + 60]
        mov rsi, r15
        mov edx, eax
        call copy
        mov eax, r12d
ar_LBB60_1:
        cmp rax, r14
        jae ar_LBB60_2
        lea ecx, [rax + 60]
        mov byte[rbx + rcx], 0
        inc rax
        jmp ar_LBB60_1
ar_LBB60_2:
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
store_word:
        push rbp
        mov rbp, rsp
        cmp dword[ar_format], 0
        je ar_LBB61_4
        cmp dword[ar_format+20], 0
        jne ar_LBB61_4
        mov dword[rdi], edx
        cmp esi, 8
        jne ar_LBB61_7
        and dword[rdi + 4], 0
        jmp ar_LBB61_7
ar_LBB61_4:
        cmp esi, 8
        jne ar_LBB61_6
        and dword[rdi], 0
ar_LBB61_6:
        mov eax, esi
        bswap edx
        mov dword[rdi + rax - 4], edx
ar_LBB61_7:
        pop rbp
        ret
header:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov ebx, edx
        mov r15, rsi
        mov r14, rdi
        xor eax, eax
ar_LBB62_1:
        cmp rax, 58
        je ar_LBB62_2
        mov byte[r14 + rax], 32
        inc rax
        jmp ar_LBB62_1
ar_LBB62_2:
        mov rdi, r15
        call length
        mov rdi, r14
        mov rsi, r15
        mov edx, eax
        call copy
        mov al, 48
        mov byte[r14 + 34], al
        mov byte[r14 + 28], al
        mov byte[r14 + 16], al
        lea rdi, [r14 + 40]
        lea rsi, [ar_L_str_110]
        push 6
        pop rdx
        call copy
        lea rdi, [r14 + 48]
        mov esi, ebx
        call decimal
        mov word[r14 + 58], 2656
        test bl, 1
        je ar_LBB62_4
        add ebx, 60
        mov byte[r14 + rbx], 10
ar_LBB62_4:
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
member_date:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        cmp dword[real_dates], 0
        je ar_LBB63_2
        mov r14, rsi
        mov rbx, rdi
        add rdi, 16
        mov rsi, qword[rsi + 48]
        call decimal
        mov rsi, qword[r14 + 56]
        test rsi, rsi
        je ar_LBB63_2
        add rbx, 28
        push 20
        pop rdx
        mov rdi, rbx
        pop rbx
        pop r14
        pop rbp
        jmp copy
ar_LBB63_2:
        pop rbx
        pop r14
        pop rbp
        ret
        align 16
ar_LCPI64_0:
        dd 1
        db 4 dup 0
        db 4 dup 0
        db 4 dup 0
add_symbol:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 40
        mov r12d, r8d
        mov r14d, ecx
        mov rbx, rdx
        mov qword[rbp - 72], rsi
        mov r15, rdi
        call record_size
        cmp dword[ar_format+8], 0
        setne cl
        xor r13d, r13d
        test r14d, r14d
        je ar_LBB64_9
        mov byte[rbp - 41], cl
        mov qword[rbp - 64], rbx
        test r12d, r12d
        push 6
        pop rbx
        mov dword[rbp - 48], r12d
        cmove ebx, r12d
        lea ecx, [r14 + rbx]
        mov qword[rbp - 56], rax
        lea r12d, [rax + rcx]
        inc r12d
        mov rdi, r15
        call index_bytes
        mov ecx, 67108864
        sub ecx, eax
        cmp r12d, ecx
        ja ar_LBB64_9
        lea r12d, [r14 + rbx]
        inc r12d
        mov r13, qword[r15 + 8]
        test r13, r13
        mov rbx, r15
        je ar_LBB64_8
        xor eax, eax
        mov cl, byte[rbp - 41]
        mov al, cl
        lea r15d, [4*rax + 4]
        mov eax, dword[rbx]
        mov rcx, qword[rbp - 56]
        imul eax, ecx
        add r13, rax
        cmp dword[ar_format], 0
        je ar_LBB64_5
        mov edx, dword[rbx + 4]
        mov rdi, r13
        mov esi, r15d
        call store_word
        mov rcx, qword[rbp - 56]
ar_LBB64_5:
        mov eax, ecx
        add r13, rax
        mov eax, r15d
        sub r13, rax
        mov rax, qword[rbp - 72]
        mov edx, dword[rax + 20]
        mov rdi, r13
        mov esi, r15d
        call store_word
        mov r15d, dword[rbx + 4]
        add r15, qword[rbx + 16]
        cmp dword[rbp - 48], 0
        je ar_LBB64_7
        lea rsi, [add_symbol.prefix]
        push 6
        pop rdx
        mov rdi, r15
        call copy
        add r15, 6
ar_LBB64_7:
        mov rdi, r15
        mov rsi, qword[rbp - 64]
        mov edx, r14d
        call copy
        mov eax, r14d
        mov byte[r15 + rax], 0
ar_LBB64_8:
        movq xmm0, qword[rbx]
        movd xmm1, r12d
        movdqa xmm2, dqword[ar_LCPI64_0]
        punpckldq xmm2, xmm1
        paddd xmm2, xmm0
        movq qword[rbx], xmm2
        push 1
        pop r13
ar_LBB64_9:
        mov eax, r13d
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
claim:
        push 1
        pop rax
        test edx, edx
        je ar_LBB65_3
        sub edi, esi
        jb ar_LBB65_2
        cmp edi, edx
        jb ar_LBB65_2
        push rbp
        mov rbp, rsp
        push rbx
        mov r9, qword[coff_marks]
        push 8
        pop r10
        push -1
        pop r11
ar_LBB65_6:
        test edx, edx
        je ar_LBB65_9
        mov r8d, esi
        and r8d, 7
        mov edi, r10d
        sub edi, r8d
        cmp edi, edx
        cmovae edi, edx
        mov ebx, r11d
        mov ecx, edi
        shl ebx, cl
        not ebx
        mov ecx, r8d
        shl ebx, cl
        mov ecx, esi
        shr ecx, 3
        movzx r8d, byte[r9 + rcx]
        test ebx, r8d
        jne ar_LBB65_8
        or bl, r8b
        mov byte[r9 + rcx], bl
        add esi, edi
        sub edx, edi
        jmp ar_LBB65_6
ar_LBB65_2:
        xor eax, eax
ar_LBB65_3:
        ret
ar_LBB65_8:
        xor eax, eax
ar_LBB65_9:
        pop rbx
        pop rbp
        ret
ranlib_sift:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov ebx, ecx
        mov dword[rbp - 48], edx
        mov r13d, esi
        mov qword[rbp - 64], rdi
        mov rax, qword[rdi + 8]
        mov qword[rbp - 56], rax
        mov eax, ecx
        shr eax, 1
        mov dword[rbp - 44], eax
ar_LBB66_1:
        lea r14d, [2*r13 + 1]
        cmp r14d, dword[rbp - 48]
        jae ar_LBB66_7
        lea r12d, [2*r13]
        add r12d, 2
        mov rax, qword[rbp - 64]
        mov r15, qword[rax + 16]
        cmp r12d, dword[rbp - 48]
        jae ar_LBB66_5
        mov edi, r14d
        imul edi, ebx
        mov rax, qword[rbp - 56]
        add rdi, rax
        mov esi, r12d
        imul esi, ebx
        add rsi, rax
        mov rdx, r15
        mov ecx, dword[rbp - 44]
        call ranlib_less
        test eax, eax
        je ar_LBB66_5
        mov r14d, r12d
ar_LBB66_5:
        imul r13d, ebx
        mov rax, qword[rbp - 56]
        add r13, rax
        mov r12d, r14d
        imul r12d, ebx
        add r12, rax
        mov rdi, r13
        mov rsi, r12
        mov rdx, r15
        mov ecx, dword[rbp - 44]
        call ranlib_less
        test eax, eax
        je ar_LBB66_7
        mov rdi, r13
        mov rsi, r12
        mov edx, ebx
        call ranlib_swap
        mov r13d, r14d
        jmp ar_LBB66_1
ar_LBB66_7:
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ranlib_swap:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        sub rsp, 16
        mov ebx, edx
        mov r14, rsi
        mov r15, rdi
        lea r12, [rbp - 48]
        mov rdi, r12
        mov rsi, r15
        call copy
        mov rdi, r15
        mov rsi, r14
        mov edx, ebx
        call copy
        mov rdi, r14
        mov rsi, r12
        mov edx, ebx
        call copy
        add rsp, 16
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
ranlib_less:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov r14d, ecx
        mov rbx, rdx
        mov r15, rsi
        xor r12d, r12d
        cmp dword[ar_format+20], 0
        sete r12b
        mov esi, ecx
        mov edx, r12d
        call ar_word
        mov r13d, eax
        mov rdi, r15
        mov esi, r14d
        mov edx, r12d
        call ar_word
        mov ecx, r13d
        mov eax, eax
ar_LBB68_1:
        mov dl, byte[rbx + rcx]
        mov sil, byte[rbx + rax]
        test dl, dl
        je ar_LBB68_4
        cmp dl, sil
        jne ar_LBB68_4
        inc rbx
        jmp ar_LBB68_1
ar_LBB68_4:
        xor edi, edi
        cmp ecx, eax
        setb dil
        xor eax, eax
        cmp dl, sil
        setb al
        cmovne edi, eax
        movzx eax, dil
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ar_L_str:
        db 45,45,104,101,108,112,0
ar_L_str_1:
        db 45,45,118,101,114,115,105,111,110,0
ar_L_str_2:
        db 75,111,108,105,98,114,105,79,83,54,52,32,97,114,32,40,69,76,70,54,52,44,32,65,77,68,54,52,32,67,79,70,70,41,13,10,0
ar_L_str_3:
        db 45,45,0
ar_L_str_4:
        db 45,45,116,104,105,110,0
ar_L_str_5:
        db 117,32,114,101,113,117,105,114,101,115,32,114,32,119,105,116,104,111,117,116,32,68,0
ar_L_str_6:
        db 111,32,114,101,113,117,105,114,101,115,32,120,0
ar_L_str_7:
        db 60,0
ar_L_str_8:
        db 45,0
ar_L_str_9:
        db 105,110,118,97,108,105,100,32,112,111,115,105,116,105,111,110,0
ar_L_str_10:
        db 105,110,118,97,108,105,100,32,111,99,99,117,114,114,101,110,99,101,0
ar_L_str_11:
        db 99,97,110,110,111,116,32,114,101,97,100,0
ar_L_str_12:
        db 105,110,118,97,108,105,100,32,97,114,99,104,105,118,101,32,111,114,32,109,105,115,115,105,110,103,32,109,101,109,98,101,114,0
ar_L_str_13:
        db 99,97,110,110,111,116,32,99,104,97,110,103,101,32,97,114,99,104,105,118,101,32,102,111,114,109,97,116,0
ar_L_str_14:
        db 99,97,110,110,111,116,32,101,120,116,114,97,99,116,32,102,114,111,109,32,97,32,116,104,105,110,32,97,114,99,104,105,118,101,0
ar_L_str_15:
        db 99,97,110,110,111,116,32,111,112,101,110,0
ar_L_str_16:
        db 97,114,58,32,99,114,101,97,116,105,110,103,32,0
ar_L_str_17:
        db 13,10,0
ar_L_str_18:
        db 85,115,97,103,101,58,32,97,114,32,91,45,93,111,112,91,97,98,105,78,80,99,115,83,118,68,85,84,117,111,93,32,91,112,111,115,124,99,111,117,110,116,93,32,97,114,99,104,105,118,101,32,91,102,105,108,101,115,46,46,46,93,13,10,32,114,32,114,101,112,108,97,99,101,32,32,113,32,97,112,112,101,110,100,32,32,109,32,109,111,118,101,32,32,100,32,100,101,108,101,116,101,32,32,116,32,108,105,115,116,32,32,120,32,101,120,116,114,97,99,116,32,32,112,32,112,114,105,110,116,13,10,32,114,47,109,58,32,97,32,97,102,116,101,114,32,112,111,115,44,32,98,47,105,32,98,101,102,111,114,101,32,112,111,115,32,32,32,100,47,120,58,32,78,32,105,110,115,116,97,110,99,101,32,99,111,117,110,116,13,10,32,115,32,105,110,100,101,120,32,32,83,32,111,109,105,116,32,105,110,100,101,120,32,32,99,32,113,117,105,101,116,32,99,114,101,97,116,101,32,32,118,32,118,101,114,98,111,115,101,32,32,68,32,100,101,116,101,114,109,105,110,105,115,116,105,99,13,10,32,85,32,115,116,111,114,101,32,100,97,116,101,115,32,32,32,114,117,32,114,101,112,108,97,99,101,32,111,110,108,121,32,110,101,119,101,114,32,102,105,108,101,115,32,32,32,120,111,32,114,101,115,116,111,114,101,32,100,97,116,101,115,13,10,32,84,32,111,114,32,45,45,116,104,105,110,58,32,101,120,116,101,114,110,97,108,32,109,101,109,98,101,114,115,32,32,32,80,58,32,115,116,111,114,101,32,97,110,100,32,109,97,116,99,104,32,102,117,108,108,32,112,97,116,104,115,13,10,32,64,102,105,108,101,58,32,114,101,97,100,32,97,114,103,117,109,101,110,116,115,32,102,114,111,109,32,97,32,114,101,115,112,111,110,115,101,32,102,105,108,101,13,10,32,97,114,32,45,77,32,91,115,99,114,105,112,116,93,32,32,32,77,82,73,32,108,105,98,114,97,114,105,97,110,32,99,111,109,109,97,110,100,115,32,102,114,111,109,32,97,32,102,105,108,101,32,111,114,32,115,116,100,105,110,13,10,0
ar_L_str_19:
        db 116,111,111,32,109,97,110,121,32,114,101,115,112,111,110,115,101,32,102,105,108,101,115,0
ar_L_str_20:
        db 114,101,99,117,114,115,105,118,101,32,114,101,115,112,111,110,115,101,32,102,105,108,101,0
ar_L_str_21:
        db 111,117,116,32,111,102,32,109,101,109,111,114,121,0
ar_L_str_22:
        db 117,110,114,101,97,100,97,98,108,101,32,111,114,32,111,118,101,114,115,105,122,101,100,32,114,101,115,112,111,110,115,101,32,102,105,108,101,0
ar_L_str_23:
        db 78,85,76,32,105,110,32,114,101,115,112,111,110,115,101,32,102,105,108,101,0
ar_L_str_24:
        db 100,97,110,103,108,105,110,103,32,114,101,115,112,111,110,115,101,32,101,115,99,97,112,101,0
ar_L_str_25:
        db 105,110,118,97,108,105,100,32,114,101,115,112,111,110,115,101,32,97,114,103,117,109,101,110,116,0
ar_L_str_26:
        db 116,111,111,32,109,97,110,121,32,97,114,103,117,109,101,110,116,115,0
ar_L_str_27:
        db 97,114,58,32,0
ar_L_str_28:
        db 58,32,0
ar_L_str_29:
        db 99,97,110,110,111,116,32,114,101,97,100,32,115,99,114,105,112,116,0
ar_L_str_30:
        db 65,82,32,62,0
ar_L_str_31:
        db 99,111,110,115,111,108,101,32,114,101,97,100,32,102,97,105,108,101,100,0
ar_L_str_32:
        db 8,32,8,0
ar_L_str_33:
        db 105,110,118,97,108,105,100,32,77,82,73,32,99,104,97,114,97,99,116,101,114,0
ar_L_str_34:
        db 77,82,73,32,108,105,110,101,32,116,111,111,32,108,111,110,103,0
ar_L_str_35:
        db 117,110,102,105,110,105,115,104,101,100,32,77,82,73,32,99,111,110,116,105,110,117,97,116,105,111,110,0
ar_L_str_36:
        db 97,114,58,32,77,82,73,32,108,105,110,101,32,0
ar_L_str_37:
        db 32,32,32,62,0
ar_L_str_38:
        db 105,110,118,97,108,105,100,32,77,82,73,32,115,121,110,116,97,120,0
ar_L_str_39:
        db 69,78,68,0
ar_L_str_40:
        db 86,69,82,66,79,83,69,0
ar_L_str_41:
        db 68,73,82,69,67,84,79,82,89,0
ar_L_str_42:
        db 65,68,68,76,73,66,0
ar_L_str_43:
        db 110,111,32,111,112,101,110,32,97,114,99,104,105,118,101,0
mri_left:
        db 40,0
mri_right:
        db 41,0
ar_L_str_44:
        db 67,82,69,65,84,69,0
ar_L_str_45:
        db 79,80,69,78,0
ar_L_str_46:
        db 67,76,69,65,82,0
ar_L_str_47:
        db 83,65,86,69,0
ar_L_str_48:
        db 76,73,83,84,0
ar_L_str_49:
        db 67,117,114,114,101,110,116,32,111,112,101,110,32,97,114,99,104,105,118,101,32,105,115,32,0
ar_L_str_50:
        db 69,88,84,82,65,67,84,0
ar_L_str_51:
        db 110,111,32,115,117,99,104,32,109,101,109,98,101,114,0
ar_L_str_52:
        db 82,69,80,76,65,67,69,0
ar_L_str_53:
        db 68,69,76,69,84,69,0
ar_L_str_54:
        db 65,68,68,77,79,68,0
ar_L_str_55:
        db 117,110,115,97,102,101,32,100,105,114,101,99,116,111,114,121,32,111,117,116,112,117,116,0
ar_L_str_56:
        db 105,110,118,97,108,105,100,32,97,114,99,104,105,118,101,0
ar_L_str_57:
        db 119,111,117,108,100,32,111,118,101,114,119,114,105,116,101,32,116,104,105,110,32,109,101,109,98,101,114,0
ar_L_str_58:
        db 99,97,110,110,111,116,32,119,114,105,116,101,32,100,105,114,101,99,116,111,114,121,0
ar_L_str_59:
        db 116,111,111,32,109,97,110,121,32,109,101,109,98,101,114,115,0
ar_L_str_60:
        db 99,97,110,110,111,116,32,115,116,97,103,101,32,109,101,109,98,101,114,0
ar_L_str_61:
        db 119,111,117,108,100,32,114,101,112,108,97,99,101,32,115,99,114,105,112,116,0
ar_L_str_62:
        db 105,110,118,97,108,105,100,32,97,114,99,104,105,118,101,32,110,97,109,101,0
ar_L_str_63:
        db 99,97,110,110,111,116,32,99,114,101,97,116,101,0
ar_L_str_64:
        db 99,111,110,115,111,108,101,32,119,114,105,116,101,32,102,97,105,108,101,100,0
ar_L_str_65:
        db 100,105,114,101,99,116,111,114,121,32,116,111,111,32,108,97,114,103,101,0
ar_L_str_66:
        db 100,97,116,101,32,111,117,116,115,105,100,101,32,70,65,84,32,114,97,110,103,101,0
ar_L_str_67:
        db 119,111,117,108,100,32,114,101,112,108,97,99,101,32,97,114,99,104,105,118,101,0
ar_L_str_68:
        db 119,111,117,108,100,32,114,101,112,108,97,99,101,32,114,101,115,112,111,110,115,101,32,102,105,108,101,0
ar_L_str_69:
        db 117,110,115,97,102,101,32,101,120,116,114,97,99,116,105,111,110,0
ar_L_str_70:
        db 99,111,110,102,108,105,99,116,105,110,103,32,111,117,116,112,117,116,115,0
ar_L_str_71:
        db 99,97,110,110,111,116,32,101,120,116,114,97,99,116,0
ar_L_str_72:
        db 99,97,110,110,111,116,32,115,101,116,32,101,120,116,114,97,99,116,101,100,32,100,97,116,101,0
month_days.days:
        db 31,28,31,30,31,30,31,31,30,31,30,31
ar_L_str_73:
        db 47,0
ar_L_str_74:
        db 48,58,47,0
ar_L_str_75:
        db 114,100,0
ar_L_str_76:
        db 107,0
ar_L_str_77:
        db 107,111,108,105,98,114,105,111,115,0
ar_L_str_78:
        db 104,100,0
ar_L_str_79:
        db 115,100,0
ar_L_str_80:
        db 118,98,108,107,0
ar_L_str_81:
        db 110,118,109,101,0
ar_L_str_82:
        db 109,109,99,0
ar_L_str_83:
        db 117,115,98,104,100,0
ar_L_str_84:
        db 116,109,112,0
ar_L_str_85:
        db 118,100,0
ar_L_str_86:
        db 99,100,0
ar_L_str_87:
        db 115,114,0
ar_L_str_88:
        db 105,110,118,97,108,105,100,32,105,110,112,117,116,32,110,97,109,101,0
magic:
        db 33,60,97,114,99,104,62,10,0
thin_magic:
        db 33,60,116,104,105,110,62,10,0
ar_L_str_89:
        db 47,83,89,77,54,52,47,0
ar_L_str_90:
        db 95,95,46,83,89,77,68,69,70,95,54,52,32,83,79,82,84,69,68,0
ar_L_str_91:
        db 95,95,46,83,89,77,68,69,70,95,54,52,0
ar_L_str_92:
        db 95,95,46,83,89,77,68,69,70,32,83,79,82,84,69,68,0
ar_L_str_93:
        db 95,95,46,83,89,77,68,69,70,0
ar_L_str_94:
        db 105,110,118,97,108,105,100,32,116,104,105,110,32,105,110,112,117,116,0
ar_L_str_95:
        db 105,110,118,97,108,105,100,32,105,110,112,117,116,32,97,114,99,104,105,118,101,0
ar_L_str_96:
        db 46,46,47,0
ar_L_str_97:
        db 105,110,118,97,108,105,100,32,116,104,105,110,32,114,101,102,101,114,101,110,99,101,0
ar_L_str_98:
        db 116,104,105,110,32,105,110,112,117,116,32,116,111,111,32,108,97,114,103,101,0
ar_L_str_99:
        db 105,110,118,97,108,105,100,32,65,77,68,54,52,32,67,79,70,70,32,111,98,106,101,99,116,32,111,114,32,111,118,101,114,115,105,122,101,100,32,105,110,100,101,120,0
ar_L_str_100:
        db 105,110,118,97,108,105,100,32,69,76,70,54,52,32,111,98,106,101,99,116,32,111,114,32,111,118,101,114,115,105,122,101,100,32,105,110,100,101,120,0
ar_L_str_101:
        db 114,101,115,101,114,118,101,100,32,66,83,68,32,109,101,109,98,101,114,32,110,97,109,101,0
ar_L_str_102:
        db 97,114,99,104,105,118,101,32,116,111,111,32,108,97,114,103,101,0
ar_L_str_103:
        db 47,47,0
ar_L_str_104:
        db 99,97,110,110,111,116,32,105,110,100,101,120,0
ar_L_str_105:
        db 47,10,0
ar_L_str_106:
        db 1 dup 0
ar_L_str_107:
        db 97,114,99,104,105,118,101,32,108,97,121,111,117,116,32,101,114,114,111,114,0
ar_L_str_108:
        db 99,97,110,110,111,116,32,99,111,109,109,105,116,32,97,114,99,104,105,118,101,0
        align 16
coff_exports.big_uuid:
        db 199,161,186,209,238,186,169,75,175,32,250,246,106,164,220,184
add_symbol.prefix:
        db 95,95,105,109,112,95,0
ar_L_str_109:
        db 35,49,47,0
ar_L_str_110:
        db 49,48,48,54,52,52,0
virtual at tool_bss
        align 16
paths:
        rb 16384
        align 4
verbose:
        rb 4
        align 4
full_path:
        rb 1
        align 4
newer_only:
        rb 1
        align 4
preserve_dates:
        rb 1
        align 4
real_dates:
        rb 4
        align 8
target:
        rb 8
        align 16
members:
        rb 262144
        align 16
names:
        rb 1048576
        align 4
count:
        rb 4
        align 4
ar_format:
        rb 24
        align 4
replaced:
        rb 1
        align 16
arguments:
        rb 4096
        align 16
expand_args.original:
        rb 16384
        align 4
arg_count:
        rb 4
        align 4
response_count:
        rb 4
        align 16
active:
        rb 256
        align 8
response_text:
        rb 8
        align 4
response_bytes:
        rb 4
        align 16
responses:
        rb 15992
        align 16
same_path.first:
        rb 4096
        align 16
same_path.second:
        rb 4096
        align 16
working_dir:
        rb 4096
        align 16
script_name:
        rb 4096
        align 8
storage:
        rb 8
        align 16
line:
        rb 4096
        align 4
used:
        rb 4
        align 4
creating:
        rb 4
        align 4
opened_thin:
        rb 4
        align 16
extraction:
        rb 16384
        align 8
input:
        rb 8
        align 4
thin_used:
        rb 4
        align 4
allocated:
        rb 4
        align 16
archive_name:
        rb 4096
        align 16
extract.hash:
        rb 16384
        align 16
extract_path.buf:
        rb 4098
        align 16
read_archive.parent:
        rb 4096
        align 16
read_archive.filename:
        rb 4096
        align 16
read_archive.last:
        rb 4096
        align 8
read_archive.nested:
        rb 8
        align 8
thin_store:
        rb 8
        align 8
add_thin.source:
        rb 8
        align 16
new_ref.dest:
        rb 4096
        align 16
new_ref.file:
        rb 4096
        align 16
new_ref.parent:
        rb 4096
        align 8
coff_marks:
        rb 8
end virtual
