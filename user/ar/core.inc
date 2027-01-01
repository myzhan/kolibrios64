; Generated native x86-64 assembly.
tool_main:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 216
        test rdi, rdi
        je ar_LBB0_24
        push -1
        pop rbx
        xor eax, eax
        lea rcx, [arguments]
        lea rdx, [paths]
        xor esi, esi
ar_LBB0_2:
        mov r9b, byte[rdi]
        test r9b, r9b
        je ar_LBB0_23
        lea r8, [rcx + rsi]
        jmp ar_LBB0_5
ar_LBB0_4:
        mov r9b, byte[rdi + 1]
        inc rdi
ar_LBB0_5:
        cmp r9b, 9
        je ar_LBB0_4
        movzx r10d, r9b
        cmp r10d, 32
        je ar_LBB0_4
        test r10d, r10d
        je ar_LBB0_23
        xor r11d, r11d
        mov r10, rsi
ar_LBB0_9:
        test r9b, r9b
        je ar_LBB0_20
        test r11d, r11d
        je ar_LBB0_12
        cmp r9b, 34
        jne ar_LBB0_15
        jmp ar_LBB0_18
ar_LBB0_12:
        cmp r9b, 34
        je ar_LBB0_18
        movzx r14d, r9b
        cmp r14d, 9
        je ar_LBB0_20
        cmp r14d, 32
        je ar_LBB0_20
ar_LBB0_15:
        cmp r9b, 32
        jb ar_LBB0_25
        cmp r10, 4094
        jg ar_LBB0_25
        mov byte[r10 + rcx], r9b
        inc r10
        jmp ar_LBB0_19
ar_LBB0_18:
        xor r9d, r9d
        test r11d, r11d
        sete r9b
        mov r11d, r9d
ar_LBB0_19:
        mov r9b, byte[rdi + 1]
        inc rdi
        jmp ar_LBB0_9
ar_LBB0_20:
        test r11d, r11d
        jne ar_LBB0_25
        cmp r10, rsi
        je ar_LBB0_25
        mov byte[r10 + rcx], 0
        inc r10
        mov qword[rdx + 8*rax], r8
        inc rax
        mov rsi, r10
        jmp ar_LBB0_2
ar_LBB0_23:
        mov ebx, eax
        jmp ar_LBB0_25
ar_LBB0_24:
        xor ebx, ebx
ar_LBB0_25:
        call ar_is_ranlib
        mov dword[ranlib], eax
        push 1
        pop r13
        test ebx, ebx
        js ar_LBB0_62
        mov ebx, ebx
        lea rax, [8*rbx]
        xor ecx, ecx
        lea rsi, [paths]
        lea r14, [expand_args.original]
ar_LBB0_27:
        cmp rax, rcx
        je ar_LBB0_29
        mov rdx, qword[rcx + rsi]
        mov qword[rcx + r14], rdx
        add rcx, 8
        jmp ar_LBB0_27
ar_LBB0_29:
        mov r12, rbx
        neg r12
        push -1
        pop r15
ar_LBB0_30:
        lea rax, [r12 + r15]
        cmp rax, -1
        je ar_LBB0_32
        mov rdi, qword[r14]
        xor esi, esi
        call expand_arg
        inc r15
        add r14, 8
        test eax, eax
        je ar_LBB0_30
        jmp ar_LBB0_33
ar_LBB0_32:
        mov r15, rbx
ar_LBB0_33:
        cmp r15, rbx
        jb ar_LBB0_35
        mov r15d, dword[arg_count]
        jmp ar_LBB0_36
ar_LBB0_35:
        push -1
        pop r15
ar_LBB0_36:
        test r15d, r15d
        js ar_LBB0_463
        je ar_LBB0_62
        cmp dword[ranlib], 0
        mov r13d, r15d
        je ar_LBB0_63
        xor r14d, r14d
        push 1
        pop rbx
        xor eax, eax
        mov dword[rbp - 104], 0
        mov dword[rbp - 120], 0
        xor r15d, r15d
        lea rdx, [paths]
ar_LBB0_40:
        cmp r14, r13
        je ar_LBB0_65
        mov r12, qword[rdx + 8*r14]
        test eax, eax
        jne ar_LBB0_46
        cmp byte[r12], 45
        jne ar_LBB0_46
        cmp byte[r12 + 1], 0
        je ar_LBB0_46
        mov rdi, r12
        lea rsi, [ar_L_str_3]
        call same
        test eax, eax
        je ar_LBB0_48
        mov eax, ebx
        lea rdx, [paths]
        jmp ar_LBB0_47
ar_LBB0_46:
        movsxd rcx, r15d
        inc r15d
        mov qword[rdx + 8*rcx], r12
ar_LBB0_47:
        inc r14
        jmp ar_LBB0_40
ar_LBB0_48:
        mov rdi, r12
        lea rsi, [ar_L_str]
        call same
        test eax, eax
        jne ar_LBB0_64
        mov rdi, r12
        lea rsi, [ar_L_str_1]
        call same
        test eax, eax
        lea rax, [ar_L_str_36]
        cmovne r12, rax
        lea rdx, [paths]
ar_LBB0_50:
        inc r12
ar_LBB0_51:
        movzx eax, byte[r12]
        xor ecx, ecx
        cmp eax, 68
        je ar_LBB0_54
        cmp eax, 85
        jne ar_LBB0_55
        mov ecx, ebx
ar_LBB0_54:
        inc r12
        mov dword[rbp - 120], ecx
        jmp ar_LBB0_51
ar_LBB0_55:
        test eax, eax
        je ar_LBB0_61
        cmp eax, 72
        je ar_LBB0_64
        cmp eax, 86
        je ar_LBB0_96
        cmp eax, 104
        je ar_LBB0_64
        cmp eax, 116
        jne ar_LBB0_95
        mov dword[rbp - 104], ebx
        jmp ar_LBB0_50
ar_LBB0_61:
        xor eax, eax
        jmp ar_LBB0_47
ar_LBB0_62:
        call usage
        jmp ar_LBB0_463
ar_LBB0_63:
        mov rbx, qword[paths]
        lea rsi, [ar_L_str]
        mov rdi, rbx
        call same
        test eax, eax
        je ar_LBB0_93
ar_LBB0_64:
        call usage
        jmp ar_LBB0_98
ar_LBB0_65:
        test r15d, r15d
        je ar_LBB0_461
        mov dword[real_dates], 1
        xor r14d, r14d
        test r15d, r15d
        cmovle r15d, r14d
        lea r12, [rbp - 224]
        xor r13d, r13d
ar_LBB0_67:
        cmp r14, r15
        je ar_LBB0_463
        mov rdi, qword[rdx + 8*r14]
        mov qword[target], rdi
        mov rsi, r12
        lea rdx, [rbp - 152]
        call snapshot
        cmp eax, 1
        jne ar_LBB0_77
        mov dword[rbp - 48], r13d
        and dword[thin_used], 0
        cmp dword[rbp - 104], 0
        je ar_LBB0_78
        mov r12, qword[rbp - 224]
        mov r13d, dword[rbp - 152]
        mov rdi, r12
        mov esi, r13d
        lea rdx, [members]
        lea rcx, [names]
        lea r8, [count]
        lea r9, [ar_format]
        call parse
        test eax, eax
        je ar_LBB0_82
        cmp dword[ar_format+24], 0
        je ar_LBB0_87
        cmp dword[rbp - 120], 0
        je ar_LBB0_74
        call map_clock
        test eax, eax
        je ar_LBB0_89
ar_LBB0_74:
        lea rbx, [r12 + 24]
        mov rsi, qword[map_time]
        mov rdi, rbx
        call decimal
        mov eax, eax
ar_LBB0_75:
        cmp rax, 12
        jae ar_LBB0_83
        mov byte[r12 + rax + 24], 32
        inc rax
        jmp ar_LBB0_75
ar_LBB0_77:
        test eax, eax
        lea rdi, [ar_L_str_17]
        lea rax, [ar_L_str_23]
        cmove rdi, rax
        mov rsi, qword[target]
        call error
        push 1
        pop rbx
        jmp ar_LBB0_92
ar_LBB0_78:
        mov rdi, qword[target]
        mov r12, qword[rbp - 224]
        mov r13d, dword[rbp - 152]
        lea rax, [ar_format]
        mov qword[rsp], rax
        mov rsi, r12
        mov edx, r13d
        lea rcx, [members]
        lea r8, [names]
        lea r9, [count]
        call read_archive
        test eax, eax
        je ar_LBB0_88
        cmp dword[rbp - 120], 0
        je ar_LBB0_81
        call map_clock
        test eax, eax
        je ar_LBB0_89
ar_LBB0_81:
        push 1
        pop rdi
        xor esi, esi
        call rebuild
        mov ebx, eax
        jmp ar_LBB0_91
ar_LBB0_82:
        mov rsi, qword[target]
        lea rdi, [ar_L_str_38]
        jmp ar_LBB0_90
ar_LBB0_83:
        mov eax, dword[ar_format+32]
        test rax, rax
        je ar_LBB0_85
        lea rdi, [r12 + rax]
        add rdi, 16
        mov rsi, rbx
        push 12
        pop rdx
        call copy
ar_LBB0_85:
        mov rdi, qword[target]
        xor ebx, ebx
        mov rsi, r12
        mov edx, r13d
        xor ecx, ecx
        call publish
        test eax, eax
        jne ar_LBB0_91
        mov rsi, qword[target]
        lea rdi, [ar_L_str_41]
        jmp ar_LBB0_90
ar_LBB0_87:
        mov rsi, qword[target]
        lea rdi, [ar_L_str_39]
        jmp ar_LBB0_90
ar_LBB0_88:
        mov rsi, qword[target]
        lea rdi, [ar_L_str_18]
        jmp ar_LBB0_90
ar_LBB0_89:
        mov rsi, qword[target]
        lea rdi, [ar_L_str_40]
ar_LBB0_90:
        call error
        push 1
        pop rbx
ar_LBB0_91:
        mov rdi, r12
        call release
        sub dword[allocated], r13d
        mov r13d, dword[rbp - 48]
        lea r12, [rbp - 224]
ar_LBB0_92:
        or r13d, ebx
        inc r14
        lea rdx, [paths]
        jmp ar_LBB0_67
ar_LBB0_93:
        lea rsi, [ar_L_str_1]
        mov rdi, rbx
        call same
        test eax, eax
        je ar_LBB0_99
        lea rdi, [ar_L_str_2]
        jmp ar_LBB0_97
ar_LBB0_95:
        cmp eax, 118
        jne ar_LBB0_461
ar_LBB0_96:
        lea rdi, [ar_L_str_37]
ar_LBB0_97:
        call print
ar_LBB0_98:
        xor r13d, r13d
        jmp ar_LBB0_463
ar_LBB0_99:
        mov al, 1
        mov dword[rbp - 104], eax
        push 1
        pop r14
        xor r12d, r12d
        mov r9d, 0
        mov dword[rbp - 128], r14d
        mov edi, 0
        mov dword[rbp - 88], 0
        xor r8d, r8d
        mov dword[rbp - 76], 0
        mov dword[rbp - 136], 0
        xor r10d, r10d
        mov dword[rbp - 48], 0
        mov dword[rbp - 64], 0
        xor r11d, r11d
        mov dword[rbp - 112], 0
        lea rsi, [paths]
        mov dword[rbp - 120], r15d
        mov qword[rbp - 144], r13
ar_LBB0_100:
        mov dword[rbp - 72], r10d
        mov dword[rbp - 124], r9d
        mov dword[rbp - 160], r8d
        mov dword[rbp - 92], edi
ar_LBB0_101:
ar_LBB0_102:
        cmp r12d, r15d
        jge ar_LBB0_165
        movsxd rax, r12d
        mov rbx, qword[rsi + 8*rax]
        test byte[rbp - 104], 1
        jne ar_LBB0_106
        cmp byte[rbx], 45
        jne ar_LBB0_165
        cmp byte[rbx + 1], 0
        je ar_LBB0_165
ar_LBB0_106:
        mov r13d, r14d
        mov r15d, r11d
        mov r14, r12
        inc r12d
        mov rdi, rbx
        lea rsi, [ar_L_str_3]
        call same
        test eax, eax
        jne ar_LBB0_164
        mov rdi, rbx
        lea rsi, [ar_L_str_4]
        call same
        test eax, eax
        jne ar_LBB0_122
        mov rdi, rbx
        lea rsi, [ar_L_str_5]
        call same
        test eax, eax
        jne ar_LBB0_111
        mov rdi, rbx
        call length
        cmp eax, 9
        jb ar_LBB0_123
        mov rdi, rbx
        lea rsi, [ar_L_str_6]
        push 9
        pop rdx
        call equal
        test eax, eax
        je ar_LBB0_123
ar_LBB0_111:
        mov al, byte[rbx + 8]
        test al, al
        jne ar_LBB0_113
        cmp r12d, dword[rbp - 120]
        je ar_LBB0_461
ar_LBB0_113:
        test al, al
        je ar_LBB0_115
        add rbx, 9
        jmp ar_LBB0_116
ar_LBB0_115:
        add r14d, 2
        movsxd rax, r12d
        mov r12, r14
        lea rcx, [paths]
        mov rbx, qword[rcx + 8*rax]
ar_LBB0_116:
        mov rdi, rbx
        lea rsi, [ar_L_str_7]
        call same
        mov r14d, r13d
        mov ecx, r13d
        test eax, eax
        mov r13, qword[rbp - 144]
        jne ar_LBB0_120
        mov rdi, rbx
        lea rsi, [ar_L_str_8]
        call same
        test eax, eax
        je ar_LBB0_119
        mov dword[rbp - 64], r14d
        mov ecx, r15d
        jmp ar_LBB0_120
ar_LBB0_119:
        mov rdi, rbx
        lea rsi, [ar_L_str_9]
        call same
        mov dword[rbp - 64], r14d
        mov ecx, r15d
        test eax, eax
        je ar_LBB0_461
ar_LBB0_120:
        mov r11d, ecx
        test ecx, ecx
        lea rsi, [paths]
        mov r15d, dword[rbp - 120]
        je ar_LBB0_102
        mov r11d, ecx
        cmp dword[rbp - 64], 0
        je ar_LBB0_102
        jmp ar_LBB0_461
ar_LBB0_122:
        mov r14d, r13d
        mov dword[rbp - 72], r13d
        lea rsi, [paths]
        mov r11d, r15d
        mov r15d, dword[rbp - 120]
        mov r13, qword[rbp - 144]
        jmp ar_LBB0_101
ar_LBB0_123:
        xor eax, eax
        cmp byte[rbx], 45
        sete al
        add rax, rbx
        mov esi, dword[rbp - 128]
        mov edi, dword[rbp - 92]
        mov r8d, dword[rbp - 160]
        mov r9d, dword[rbp - 124]
        mov r10d, dword[rbp - 72]
        mov r11d, r15d
        mov r15d, dword[rbp - 120]
        mov r14d, r13d
        mov r13, qword[rbp - 144]
ar_LBB0_124:
        movzx ecx, byte[rax]
        cmp ecx, 68
        je ar_LBB0_149
        cmp ecx, 80
        je ar_LBB0_139
        cmp ecx, 83
        je ar_LBB0_140
        cmp ecx, 84
        je ar_LBB0_147
        cmp ecx, 85
        je ar_LBB0_142
        cmp ecx, 99
        je ar_LBB0_144
        cmp ecx, 102
        je ar_LBB0_143
        cmp ecx, 111
        je ar_LBB0_148
        cmp ecx, 115
        je ar_LBB0_141
        cmp ecx, 117
        je ar_LBB0_145
        cmp ecx, 118
        je ar_LBB0_146
        test ecx, ecx
        je ar_LBB0_163
        cmp cl, 77
        jne ar_LBB0_150
        cmp dword[rbp - 136], 0
        jne ar_LBB0_150
        mov dword[rbp - 136], r14d
        jmp ar_LBB0_162
ar_LBB0_139:
        mov byte[full_path], 1
        jmp ar_LBB0_162
ar_LBB0_140:
        xor esi, esi
        jmp ar_LBB0_162
ar_LBB0_141:
        mov edi, r14d
        jmp ar_LBB0_162
ar_LBB0_142:
        mov dword[rbp - 48], r14d
        jmp ar_LBB0_162
ar_LBB0_143:
        mov dword[rbp - 112], r14d
        jmp ar_LBB0_162
ar_LBB0_144:
        mov r9d, r14d
        jmp ar_LBB0_162
ar_LBB0_145:
        mov byte[newer_only], 1
        jmp ar_LBB0_162
ar_LBB0_146:
        mov dword[verbose], 1
        jmp ar_LBB0_162
ar_LBB0_147:
        mov r10d, r14d
        jmp ar_LBB0_162
ar_LBB0_148:
        mov byte[preserve_dates], 1
        jmp ar_LBB0_162
ar_LBB0_149:
        push -1
        pop rcx
        mov dword[rbp - 48], ecx
        jmp ar_LBB0_162
ar_LBB0_150:
        cmp cl, 78
        jne ar_LBB0_153
        cmp dword[rbp - 76], 0
        jne ar_LBB0_153
        mov dword[rbp - 76], r14d
        jmp ar_LBB0_162
ar_LBB0_153:
        lea edx, [rcx - 97]
        cmp dl, 2
        jae ar_LBB0_156
        test r8b, r8b
        jne ar_LBB0_159
        mov r8d, ecx
        jmp ar_LBB0_162
ar_LBB0_156:
        cmp cl, 105
        jne ar_LBB0_159
        test r8b, r8b
        jne ar_LBB0_159
        mov r8b, 105
        jmp ar_LBB0_162
ar_LBB0_159:
        cmp byte[rbp - 88], 0
        jne ar_LBB0_461
        mov edx, ecx
        add edx, -100
        cmp edx, 20
        ja ar_LBB0_461
        mov ebx, 1143297
        bt ebx, edx
        mov dword[rbp - 88], ecx
        jae ar_LBB0_461
ar_LBB0_162:
        inc rax
        jmp ar_LBB0_124
ar_LBB0_163:
        mov dword[rbp - 128], esi
        mov dword[rbp - 104], 0
        lea rsi, [paths]
        jmp ar_LBB0_100
ar_LBB0_164:
        lea rsi, [paths]
        mov r11d, r15d
        mov r15d, dword[rbp - 120]
        mov r13, qword[rbp - 144]
ar_LBB0_165:
        mov al, byte[newer_only]
        cmp al, 1
        jne ar_LBB0_168
        cmp byte[rbp - 88], 114
        jne ar_LBB0_443
        cmp dword[rbp - 48], 0
        js ar_LBB0_443
ar_LBB0_168:
        cmp byte[preserve_dates], 1
        jne ar_LBB0_171
        cmp byte[rbp - 88], 120
        je ar_LBB0_171
        lea rdi, [ar_L_str_11]
        jmp ar_LBB0_444
ar_LBB0_171:
        cmp dword[rbp - 48], 0
        setg cl
        or cl, al
        movzx eax, cl
        mov dword[real_dates], eax
        movsxd rax, r12d
        cmp dword[rbp - 136], 0
        je ar_LBB0_446
        cmp dword[rbp - 64], 0
        setne dl
        or cl, dl
        jne ar_LBB0_461
        test r11d, r11d
        jne ar_LBB0_461
        cmp dword[rbp - 112], 0
        jne ar_LBB0_461
        cmp byte[rbp - 88], 0
        jne ar_LBB0_461
        cmp dword[rbp - 92], 0
        jne ar_LBB0_461
        cmp dword[rbp - 128], 0
        je ar_LBB0_461
        cmp dword[rbp - 76], 0
        jne ar_LBB0_461
        cmp byte[rbp - 160], 0
        jne ar_LBB0_461
        cmp dword[rbp - 124], 0
        jne ar_LBB0_461
        cmp dword[rbp - 72], 0
        jne ar_LBB0_461
        test byte[full_path], 1
        jne ar_LBB0_461
        cmp r12d, r15d
        jge ar_LBB0_186
        mov rdi, qword[rsi + 8*rax]
        lea rsi, [ar_L_str_12]
        call same
        test eax, eax
        je ar_LBB0_186
        inc r12d
        cmp r12d, r15d
        je ar_LBB0_461
ar_LBB0_186:
        lea eax, [r12 + 1]
        cmp eax, r15d
        jl ar_LBB0_461
        cmp r12d, r15d
        jge ar_LBB0_190
        movsxd rax, r12d
        lea rcx, [paths]
        mov rax, qword[rcx + 8*rax]
        test rax, rax
        je ar_LBB0_190
        xor ebx, ebx
        cmp byte[rax], 60
        sete bl
        add rbx, rax
        lea rsi, [ar_L_str_13]
        mov rdi, rbx
        call same
        test eax, eax
        je ar_LBB0_495
ar_LBB0_190:
        and qword[rbp - 184], 0
        and dword[rbp - 164], 0
        lea rdi, [ar_L_str_51]
        call print
ar_LBB0_191:
        mov edi, 67108864
        call sparse
        mov qword[storage], rax
        test rax, rax
        je ar_LBB0_473
        xor eax, eax
        mov qword[rbp - 120], rax
        push 1
        pop r14
        mov r12, qword[rbp - 184]
        mov rax, r12
        mov qword[rbp - 144], r12
        mov dword[rbp - 48], 0
        xor r15d, r15d
        xor esi, esi
ar_LBB0_193:
        mov byte[rbp - 49], 0
        mov ebx, r15d
        test r12, r12
        je ar_LBB0_196
        xor r13d, r13d
        cmp esi, dword[rbp - 164]
        jne ar_LBB0_200
        mov dword[rbp - 104], esi
        xor eax, eax
        mov qword[rbp - 120], rax
        jmp ar_LBB0_206
ar_LBB0_196:
        mov r13d, esi
        lea rdi, [rbp - 49]
        call ar_read
        test rax, rax
        js ar_LBB0_509
        sete cl
        movzx eax, byte[rbp - 49]
        cmp eax, 26
        sete dl
        cmp eax, 4
        sete sil
        cmp eax, 8
        je ar_LBB0_258
        cmp eax, 27
        je ar_LBB0_98
        or cl, sil
        or dl, cl
        movzx ecx, dl
        mov esi, r13d
        jmp ar_LBB0_201
ar_LBB0_200:
        mov eax, esi
        inc esi
        mov al, byte[r12 + rax]
        mov byte[rbp - 49], al
        xor ecx, ecx
ar_LBB0_201:
        cmp dword[rbp - 120], 0
        je ar_LBB0_203
        xor edx, edx
        mov qword[rbp - 120], rdx
        cmp al, 10
        je ar_LBB0_193
ar_LBB0_203:
        xor edx, edx
        cmp al, 13
        sete dl
        mov qword[rbp - 120], rdx
        test ecx, ecx
        sete r13b
        mov dword[rbp - 104], esi
        je ar_LBB0_273
ar_LBB0_204:
        test r12, r12
        jne ar_LBB0_206
        lea rdi, [ar_L_str_25]
        call print
ar_LBB0_206:
        lea rdi, [line]
        mov r12d, r14d
        mov r8d, dword[rbp - 48]
        xor eax, eax
        xor ecx, ecx
ar_LBB0_207:
        cmp rbx, rax
        je ar_LBB0_212
        movzx edx, byte[rax + rdi]
        xor esi, esi
        test ecx, ecx
        sete sil
        cmp edx, 34
        cmove ecx, esi
        test ecx, ecx
        jne ar_LBB0_211
        cmp edx, 42
        je ar_LBB0_213
        cmp edx, 59
        je ar_LBB0_213
ar_LBB0_211:
        inc rax
        jmp ar_LBB0_207
ar_LBB0_212:
        mov rax, rbx
        jmp ar_LBB0_214
ar_LBB0_213:
        xor ecx, ecx
ar_LBB0_214:
        mov rdx, rax
        sub rax, 1
        jb ar_LBB0_221
        movzx esi, byte[rdx + rdi - 1]
        cmp esi, 32
        je ar_LBB0_214
        cmp esi, 9
        je ar_LBB0_214
        test ecx, ecx
        jne ar_LBB0_222
        mov ecx, r13d
        mov r13d, r12d
        lea eax, [rdx - 1]
        cmp byte[rax + rdi], 43
        jne ar_LBB0_293
        test cl, cl
        je ar_LBB0_508
        lea rcx, [line]
        mov byte[rax + rcx], 32
        mov r15d, edx
        mov r12d, r13d
        mov rax, qword[rbp - 144]
        jmp ar_LBB0_341
ar_LBB0_221:
        xor edx, edx
ar_LBB0_222:
        test r8d, r8d
        sete al
        or al, r13b
        jne ar_LBB0_224
        cmp edx, r8d
        jbe ar_LBB0_508
ar_LBB0_224:
        mov eax, edx
        mov byte[rax + rdi], 0
        mov rax, rdi
        lea rcx, [arguments]
        xor r14d, r14d
ar_LBB0_225:
        movsxd rbx, r14d
        lea r9d, [rbx - 1]
ar_LBB0_226:
        mov sil, 1
        xor edi, edi
ar_LBB0_227:
        movzx edx, byte[rax]
        cmp edx, 9
        je ar_LBB0_229
        cmp edx, 32
        jne ar_LBB0_230
ar_LBB0_229:
        inc rax
        jmp ar_LBB0_227
ar_LBB0_230:
        test edx, edx
        je ar_LBB0_252
        cmp edx, 44
        jne ar_LBB0_235
        cmp rbx, 2
        setl dl
        or dl, dil
        test dl, 1
        jne ar_LBB0_483
        lea rdx, [paths]
        mov rdx, qword[rdx + 8*rbx - 8]
        lea rsi, [mri_left]
        cmp rdx, rsi
        je ar_LBB0_483
        inc rax
        xor esi, esi
        mov dil, 1
        lea r8, [mri_right]
        cmp rdx, r8
        jne ar_LBB0_227
        jmp ar_LBB0_483
ar_LBB0_235:
        cmp rbx, 2048
        je ar_LBB0_483
        mov edi, edx
        and dil, -2
        cmp dil, 40
        jne ar_LBB0_239
        test sil, 1
        je ar_LBB0_483
        inc rax
        cmp dl, 40
        lea rdx, [mri_right]
        lea rsi, [mri_left]
        cmove rdx, rsi
        lea rsi, [paths]
        mov qword[rsi + 8*rbx], rdx
        inc rbx
        inc r9d
        inc r14d
        jmp ar_LBB0_226
ar_LBB0_239:
        mov r10d, r13d
        mov r13d, r12d
        xor edi, edi
        mov rsi, rcx
ar_LBB0_240:
        test dl, dl
        je ar_LBB0_249
        test edi, edi
        je ar_LBB0_243
        cmp dl, 34
        je ar_LBB0_245
        jmp ar_LBB0_247
ar_LBB0_243:
        cmp dl, 44
        ja ar_LBB0_247
        movzx r8d, dl
        cmp r8, 34
        jne ar_LBB0_246
ar_LBB0_245:
        xor edx, edx
        test edi, edi
        sete dl
        mov edi, edx
        jmp ar_LBB0_248
ar_LBB0_246:
        mov r9, 20895015895552
        bt r9, r8
        jb ar_LBB0_249
ar_LBB0_247:
        mov byte[rsi], dl
        inc rsi
ar_LBB0_248:
        mov dl, byte[rax + 1]
        inc rax
        jmp ar_LBB0_240
ar_LBB0_249:
        test edi, edi
        mov r12d, r13d
        jne ar_LBB0_483
        cmp rsi, rcx
        je ar_LBB0_483
        mov r13d, r10d
        mov byte[rsi], 0
        inc rsi
        lea r14, [rbx + 1]
        movsxd rdx, ebx
        lea rdi, [paths]
        mov qword[rdi + 8*rdx], rcx
        mov rcx, rsi
        jmp ar_LBB0_225
ar_LBB0_252:
        test ebx, ebx
        setns al
        test sil, al
        je ar_LBB0_483
        test ebx, ebx
        je ar_LBB0_339
        mov dword[rbp - 48], r9d
        mov r15, qword[paths]
        cmp ebx, 1
        jne ar_LBB0_260
        mov rdi, r15
        lea rsi, [ar_L_str_60]
        call folded
        test eax, eax
        jne ar_LBB0_98
        mov rdi, r15
        lea rsi, [ar_L_str_61]
        call folded
        test eax, eax
        je ar_LBB0_260
        xor eax, eax
        cmp dword[verbose], 0
        sete al
        mov dword[verbose], eax
        jmp ar_LBB0_339
ar_LBB0_258:
        test r15d, r15d
        je ar_LBB0_284
        dec r15d
        lea rdi, [ar_L_str_53]
        call print
        xor r12d, r12d
        mov esi, r13d
        jmp ar_LBB0_193
ar_LBB0_260:
        mov dword[rbp - 76], r13d
        mov dword[rbp - 64], r12d
        mov rdi, r15
        lea rsi, [ar_L_str_62]
        call folded
        mov r12d, eax
        mov r13, r15
        mov rdi, r15
        lea rsi, [ar_L_str_63]
        call folded
        mov ecx, r12d
        or ecx, eax
        je ar_LBB0_280
        mov r14, qword[target]
        mov dword[rbp - 144], eax
        test eax, eax
        je ar_LBB0_263
        test r14, r14
        je ar_LBB0_530
ar_LBB0_263:
        cmp ebx, 1
        lea rdi, [mri_left]
        lea rax, [mri_right]
        je ar_LBB0_484
        mov r15, qword[paths+8]
        cmp r15, rdi
        je ar_LBB0_484
        cmp r15, rax
        je ar_LBB0_484
        push 2
        pop rcx
        mov eax, ecx
        mov edx, ecx
        mov qword[rbp - 112], rdx
        mov dword[rbp - 88], ecx
        cmp ebx, 3
        jb ar_LBB0_306
        mov eax, ecx
        mov edx, ecx
        mov qword[rbp - 112], rdx
        mov dword[rbp - 88], ecx
        cmp qword[paths+16], rdi
        jne ar_LBB0_306
        movsxd rax, ebx
        mov ecx, eax
        mov qword[rbp - 112], rcx
        push 3
        pop rcx
        lea rsi, [paths]
        lea r8, [mri_right]
ar_LBB0_269:
        cmp rcx, rax
        jge ar_LBB0_304
        mov rdx, qword[rsi + 8*rcx]
        cmp rdx, r8
        je ar_LBB0_303
        cmp rdx, rdi
        je ar_LBB0_484
        inc rcx
        jmp ar_LBB0_269
ar_LBB0_273:
        cmp al, 10
        je ar_LBB0_204
        movzx ecx, al
        cmp ecx, 13
        je ar_LBB0_204
        cmp al, 31
        ja ar_LBB0_277
        cmp al, 9
        jne ar_LBB0_592
ar_LBB0_277:
        inc r15d
        cmp r15d, 4096
        jae ar_LBB0_595
        lea rcx, [line]
        mov byte[rbx + rcx], al
        test r12, r12
        jne ar_LBB0_345
        lea rdi, [rbp - 49]
        push 1
        pop rsi
        call console_out
        jmp ar_LBB0_344
ar_LBB0_280:
        mov eax, ebx
        mov qword[rbp - 144], rax
        mov r14d, r14d
        lea rax, [8*r14]
        xor ecx, ecx
        lea rsi, [paths]
        lea rdi, [mri_left]
        lea r8, [mri_right]
ar_LBB0_281:
        cmp rax, rcx
        je ar_LBB0_285
        mov rdx, qword[rcx + rsi]
        cmp rdx, rdi
        je ar_LBB0_484
        add rcx, 8
        cmp rdx, r8
        jne ar_LBB0_281
        jmp ar_LBB0_484
ar_LBB0_284:
        xor r12d, r12d
        xor r15d, r15d
        mov esi, r13d
        jmp ar_LBB0_193
ar_LBB0_285:
        cmp ebx, 2
        jne ar_LBB0_294
        mov rdi, r13
        lea rsi, [ar_L_str_65]
        call folded
        mov r12d, eax
        test eax, eax
        jne ar_LBB0_288
        mov rdi, r13
        lea rsi, [ar_L_str_66]
        call folded
        test eax, eax
        je ar_LBB0_387
ar_LBB0_288:
        mov rbx, qword[paths+8]
        mov rdi, rbx
        lea rsi, [script_name]
        call same_output
        test eax, eax
        jne ar_LBB0_597
        mov rdi, rbx
        call base
        mov r14, rax
        mov rdi, rax
        call length
        mov rdi, r14
        mov esi, eax
        call safe_name
        test eax, eax
        je ar_LBB0_598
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
ar_LBB0_291:
        cmp rcx, 262144
        je ar_LBB0_297
        mov qword[rcx + rdx], rax
        add rcx, 64
        add rax, 256
        jmp ar_LBB0_291
ar_LBB0_293:
        mov r12d, r13d
        lea rdi, [line]
        mov r13d, ecx
        mov r8d, dword[rbp - 48]
        jmp ar_LBB0_222
ar_LBB0_294:
        cmp ebx, 1
        jne ar_LBB0_346
        mov rdi, r13
        lea rsi, [ar_L_str_67]
        call folded
        test eax, eax
        je ar_LBB0_382
        and dword[used], 0
        and dword[count], 0
        mov r12d, dword[rbp - 64]
        mov r13d, dword[rbp - 76]
        jmp ar_LBB0_339
ar_LBB0_297:
        test r12d, r12d
        je ar_LBB0_349
        xorps xmm0, xmm0
        movups dqword[ar_format+16], xmm0
        movups dqword[ar_format], xmm0
        and dword[ar_format+32], 0
        push 34
        pop rdi
        mov rsi, rbx
        lea rdx, [rbp - 224]
        push 40
        pop rcx
        call ar_mutate
        cmp rax, -3
        je ar_LBB0_301
        test rax, rax
        jne ar_LBB0_359
        test byte[rbp - 224], 16
        jne ar_LBB0_359
ar_LBB0_301:
        xor ecx, ecx
        cmp rax, -3
        sete cl
        mov dword[creating], ecx
ar_LBB0_302:
        xor eax, eax
        jmp ar_LBB0_338
ar_LBB0_303:
        mov qword[rbp - 112], rcx
ar_LBB0_304:
        cmp dword[rbp - 112], ebx
        je ar_LBB0_484
        mov rax, qword[rbp - 112]
        inc eax
        push 3
        pop rcx
        mov dword[rbp - 88], ecx
ar_LBB0_306:
        test r12d, r12d
        je ar_LBB0_309
        cmp eax, ebx
        jge ar_LBB0_309
        movsxd rcx, eax
        inc eax
        lea rdx, [paths]
        mov rcx, qword[rdx + 8*rcx]
        jmp ar_LBB0_310
ar_LBB0_309:
        xor ecx, ecx
ar_LBB0_310:
        mov qword[rbp - 136], rcx
        cmp eax, ebx
        lea rax, [mri_left]
        lea rcx, [mri_right]
        mov rbx, qword[rbp - 136]
        jne ar_LBB0_484
        cmp rbx, rax
        je ar_LBB0_484
        cmp rbx, rcx
        je ar_LBB0_484
        test rbx, rbx
        je ar_LBB0_317
        mov rdi, rbx
        mov rsi, r15
        call same_output
        test eax, eax
        jne ar_LBB0_529
        mov rdi, rbx
        mov rsi, r14
        call same_output
        test eax, eax
        jne ar_LBB0_529
        mov rdi, rbx
        lea rsi, [script_name]
        call same_output
        test eax, eax
        jne ar_LBB0_529
ar_LBB0_317:
        cmp qword[input], 0
        jne ar_LBB0_319
        mov edi, 1310728
        call reserve
        mov qword[input], rax
        test rax, rax
        je ar_LBB0_596
ar_LBB0_319:
        mov rdi, r15
        lea rsi, [rbp - 152]
        lea rdx, [rbp - 232]
        call snapshot
        cmp eax, 1
        jne ar_LBB0_330
        and dword[thin_used], 0
        mov rsi, qword[rbp - 152]
        mov edx, dword[rbp - 232]
        mov rcx, qword[input]
        lea r8, [rcx + 262144]
        lea r9, [rcx + 1310720]
        lea rax, [rbp - 224]
        mov qword[rsp], rax
        mov rdi, r15
        mov qword[rbp - 160], rsi
        mov dword[rbp - 128], edx
        call read_archive
        test eax, eax
        je ar_LBB0_334
        cmp dword[rbp - 208], 0
        je ar_LBB0_331
        mov r14, qword[input]
        mov r15d, dword[r14 + 1310720]
        mov rbx, qword[target]
        shl r15, 6
        xor r13d, r13d
ar_LBB0_323:
        cmp r15, r13
        je ar_LBB0_331
        mov r12, qword[r14 + r13 + 40]
        test r12, r12
        jne ar_LBB0_326
        mov r12, qword[r14 + r13]
ar_LBB0_326:
        mov rdi, r12
        mov rsi, qword[rbp - 136]
        call same_output
        test eax, eax
        jne ar_LBB0_348
        cmp dword[rbp - 144], 0
        je ar_LBB0_329
        mov rdi, r12
        mov rsi, rbx
        call same_output
        test eax, eax
        jne ar_LBB0_348
ar_LBB0_329:
        add r13, 64
        jmp ar_LBB0_323
ar_LBB0_330:
        lea rdi, [ar_L_str_23]
        jmp ar_LBB0_335
ar_LBB0_331:
        cmp qword[rbp - 136], 0
        je ar_LBB0_360
        mov edi, 67108864
        call sparse
        mov rcx, rax
        mov qword[rbp - 72], rax
        test rax, rax
        jne ar_LBB0_361
        lea rdi, [ar_L_str_30]
        xor esi, esi
        jmp ar_LBB0_336
ar_LBB0_334:
        lea rdi, [ar_L_str_38]
ar_LBB0_335:
        mov rsi, r15
ar_LBB0_336:
        call error
ar_LBB0_337:
        push 1
        pop rax
ar_LBB0_338:
        test eax, eax
        mov r12d, dword[rbp - 64]
        mov r13d, dword[rbp - 76]
        jne ar_LBB0_487
ar_LBB0_339:
        test r13b, r13b
        je ar_LBB0_98
        xor r15d, r15d
        mov rax, qword[rbp - 184]
ar_LBB0_341:
        inc r12d
        mov r14d, r12d
        test rax, rax
        mov dword[rbp - 48], r15d
        je ar_LBB0_343
        mov rcx, rax
        mov qword[rbp - 144], rax
        mov r12, rax
        jmp ar_LBB0_345
ar_LBB0_343:
        test r15d, r15d
        lea rdi, [ar_L_str_58]
        lea rax, [ar_L_str_51]
        cmove rdi, rax
        call print
        xor eax, eax
        mov qword[rbp - 144], rax
ar_LBB0_344:
        xor r12d, r12d
ar_LBB0_345:
        mov esi, dword[rbp - 104]
        jmp ar_LBB0_193
ar_LBB0_346:
        mov r12, qword[target]
        test r12, r12
        je ar_LBB0_530
        cmp ebx, 2
        jge ar_LBB0_388
        jmp ar_LBB0_484
ar_LBB0_348:
        lea rdi, [ar_L_str_77]
        mov rsi, r12
        jmp ar_LBB0_336
ar_LBB0_349:
        and dword[creating], 0
        mov rdi, rbx
        lea rsi, [rbp - 224]
        lea rdx, [rbp - 152]
        call snapshot
        cmp eax, 1
        jne ar_LBB0_386
        mov r15, qword[rbp - 224]
        mov edx, dword[rbp - 152]
        lea rax, [ar_format]
        mov qword[rsp], rax
        mov rdi, rbx
        mov rsi, r15
        mov dword[rbp - 48], edx
        lea rcx, [members]
        lea r8, [names]
        lea r9, [count]
        call read_archive
        test eax, eax
        je ar_LBB0_437
        mov eax, dword[ar_format+16]
        mov dword[opened_thin], eax
        test eax, eax
        je ar_LBB0_353
        xorps xmm0, xmm0
        movups dqword[ar_format+16], xmm0
        movups dqword[ar_format], xmm0
        and dword[ar_format+32], 0
ar_LBB0_353:
        push -1
        pop r14
        lea rbx, [names]
        lea r13, [members]
ar_LBB0_354:
        mov eax, dword[count]
        inc r14
        cmp r14, rax
        jae ar_LBB0_439
        cmp dword[opened_thin], 0
        je ar_LBB0_357
        mov rdi, qword[r13]
        call base
        mov r12, rax
        mov rdi, rax
        call length
        lea edx, [rax + 1]
        mov rdi, rbx
        mov rsi, r12
        call copy
        mov qword[r13], rbx
        and qword[r13 + 40], 0
        and dword[r13 + 32], 0
ar_LBB0_357:
        lea r12, [r13 + 64]
        add rbx, 256
        mov rdi, qword[r13 + 8]
        mov esi, dword[r13 + 16]
        call retain
        mov qword[r13 + 8], rax
        mov r13, r12
        test rax, rax
        jne ar_LBB0_354
        mov rsi, qword[r12 - 64]
        lea rdi, [ar_L_str_80]
        jmp ar_LBB0_336
ar_LBB0_359:
        lea rdi, [ar_L_str_83]
        jmp ar_LBB0_438
ar_LBB0_360:
        xor eax, eax
        mov qword[rbp - 72], rax
ar_LBB0_361:
        and dword[rbp - 168], 0
        mov eax, dword[count]
        mov dword[rbp - 124], eax
        mov rax, qword[rbp - 112]
        mov dword[rbp - 92], eax
ar_LBB0_362:
        mov eax, dword[rbp - 88]
        cmp eax, dword[rbp - 112]
        jne ar_LBB0_364
        xor eax, eax
        jmp ar_LBB0_365
ar_LBB0_364:
        mov ecx, dword[rbp - 92]
        movsxd rax, ecx
        dec ecx
        mov dword[rbp - 92], ecx
        lea rcx, [paths]
        mov rdi, qword[rcx + 8*rax - 8]
        call base
ar_LBB0_365:
        mov qword[rbp - 48], rax
        xor r15d, r15d
        xor ebx, ebx
        xor r13d, r13d
ar_LBB0_366:
        mov r12, qword[input]
        mov eax, dword[r12 + 1310720]
        cmp rbx, rax
        jae ar_LBB0_374
        lea r14, [r12 + r15]
        cmp qword[rbp - 48], 0
        je ar_LBB0_369
        mov rdi, qword[r14]
        call base
        mov rdi, rax
        mov rsi, qword[rbp - 48]
        call same
        test eax, eax
        je ar_LBB0_373
ar_LBB0_369:
        cmp dword[rbp - 144], 0
        je ar_LBB0_371
        mov rdi, qword[r12 + r15]
        call base
        mov rsi, qword[r12 + r15 + 8]
        mov edx, dword[r12 + r15 + 16]
        mov rdi, rax
        call stage_member
        jmp ar_LBB0_372
ar_LBB0_371:
        mov rdi, r14
        mov rsi, qword[rbp - 72]
        lea rdx, [rbp - 168]
        call describe
ar_LBB0_372:
        push 1
        pop r13
        test eax, eax
        jne ar_LBB0_337
ar_LBB0_373:
        inc rbx
        add r15, 64
        jmp ar_LBB0_366
ar_LBB0_374:
        cmp qword[rbp - 48], 0
        je ar_LBB0_376
        test r13d, r13d
        je ar_LBB0_441
ar_LBB0_376:
        mov eax, dword[rbp - 92]
        cmp eax, dword[rbp - 88]
        jg ar_LBB0_362
        cmp dword[rbp - 144], 0
        je ar_LBB0_379
        mov edi, dword[rbp - 124]
        call prepend_batch
ar_LBB0_379:
        cmp qword[rbp - 136], 0
        je ar_LBB0_381
        mov edx, dword[rbp - 168]
        mov rdi, qword[rbp - 136]
        mov rsi, qword[rbp - 72]
        xor ecx, ecx
        call publish
        test eax, eax
        je ar_LBB0_442
ar_LBB0_381:
        mov rdi, qword[rbp - 72]
        call release
        mov rdi, qword[rbp - 160]
        call release
        mov eax, dword[rbp - 128]
        jmp ar_LBB0_440
ar_LBB0_382:
        cmp qword[target], 0
        je ar_LBB0_530
        mov rdi, r13
        lea rsi, [ar_L_str_68]
        call folded
        test eax, eax
        je ar_LBB0_432
        mov esi, dword[creating]
        push 1
        pop rdi
        call rebuild
        test eax, eax
        mov r12d, dword[rbp - 64]
        mov r13d, dword[rbp - 76]
        jne ar_LBB0_487
        and qword[target], 0
        and dword[used], 0
        and dword[count], 0
        jmp ar_LBB0_339
ar_LBB0_386:
        lea rdi, [ar_L_str_23]
        jmp ar_LBB0_438
ar_LBB0_387:
        mov r12, qword[target]
        test r12, r12
        je ar_LBB0_530
ar_LBB0_388:
        mov rdi, r13
        lea rsi, [ar_L_str_71]
        call folded
        test eax, eax
        je ar_LBB0_394
        cmp dword[opened_thin], 0
        jne ar_LBB0_615
        lea rax, [paths]
        lea r14, [rax + 8*r14]
        add r14, -8
        mov r12d, dword[rbp - 48]
        shl r12, 2
        xor r13d, r13d
ar_LBB0_391:
        cmp r12, r13
        je ar_LBB0_429
        mov rdi, qword[r14]
        call base
        mov rbx, rax
        mov rdi, rax
        push 1
        pop rsi
        call locate
        test eax, eax
        js ar_LBB0_525
        lea rcx, [extraction]
        mov dword[r13 + rcx], eax
        add r14, -8
        add r13, 4
        jmp ar_LBB0_391
ar_LBB0_394:
        mov r14, r13
        mov rdi, r13
        lea rsi, [ar_L_str_73]
        call folded
        mov ebx, eax
        mov rdi, r13
        lea rsi, [ar_L_str_74]
        call folded
        mov dword[rbp - 88], ebx
        mov dword[rbp - 136], eax
        or ebx, eax
        setne byte[rbp - 72]
        jne ar_LBB0_396
        mov rdi, r13
        lea rsi, [ar_L_str_75]
        call folded
        test eax, eax
        je ar_LBB0_484
ar_LBB0_396:
        mov eax, dword[count]
        mov dword[rbp - 92], eax
ar_LBB0_397:
        cmp dword[rbp - 144], 2
        jl ar_LBB0_430
        lea rax, [paths]
        mov rcx, qword[rbp - 144]
        mov rbx, qword[rax + 8*rcx - 8]
        dec rcx
        mov qword[rbp - 144], rcx
        mov rdi, rbx
        call base
        mov r14, rax
        cmp dword[rbp - 136], 0
        je ar_LBB0_408
        xor ebx, ebx
        mov r13d, dword[count]
        lea r12, [members]
        xor r15d, r15d
ar_LBB0_400:
        mov eax, r13d
        cmp rbx, rax
        jae ar_LBB0_406
        mov rsi, qword[r12]
        mov rdi, r14
        call matches
        test eax, eax
        jne ar_LBB0_405
        mov eax, r15d
        cmp rbx, rax
        je ar_LBB0_404
        mov edi, ebx
        mov esi, r15d
        call exchange
        mov r13d, dword[count]
ar_LBB0_404:
        inc r15d
ar_LBB0_405:
        inc rbx
        add r12, 64
        jmp ar_LBB0_400
ar_LBB0_406:
        cmp r15d, r13d
        je ar_LBB0_593
        mov dword[count], r15d
        jmp ar_LBB0_397
ar_LBB0_408:
        mov rdi, r14
        call length
        mov rdi, r14
        mov esi, eax
        call safe_name
        test eax, eax
        je ar_LBB0_591
        mov rsi, qword[target]
        mov rdi, rbx
        call folded
        test eax, eax
        jne ar_LBB0_591
        mov rdi, rbx
        lea rsi, [rbp - 224]
        lea rdx, [rbp - 152]
        call snapshot
        cmp eax, 1
        jne ar_LBB0_603
        cmp dword[rbp - 88], 0
        je ar_LBB0_426
        mov ebx, dword[count]
        mov r15, rbx
        shl r15, 6
        xor r13d, r13d
        xor r12d, r12d
ar_LBB0_413:
        cmp r15, r13
        je ar_LBB0_417
        lea rax, [members]
        mov rdi, qword[r13 + rax]
        mov rsi, r14
        call matches
        lea rcx, [members]
        test eax, eax
        je ar_LBB0_416
        and dword[r13 + rcx + 16], 0
        push 1
        pop r12
ar_LBB0_416:
        add r13, 64
        jmp ar_LBB0_413
ar_LBB0_417:
        cmp ebx, 4096
        jne ar_LBB0_419
        test r12d, r12d
        je ar_LBB0_605
ar_LBB0_419:
        mov rdi, qword[rbp - 224]
        mov esi, dword[rbp - 152]
        mov qword[rbp - 112], rdi
        mov dword[rbp - 48], esi
        call retain
        test rax, rax
        je ar_LBB0_606
        mov r15, rax
        mov ebx, dword[count]
        test r12d, r12d
        je ar_LBB0_427
        lea r13, [members]
        xor r12d, r12d
ar_LBB0_422:
        mov eax, ebx
        cmp r12, rax
        jae ar_LBB0_428
        mov rdi, qword[r13]
        mov rsi, r14
        call matches
        test eax, eax
        je ar_LBB0_425
        mov edi, r12d
        mov rsi, r14
        mov rdx, r15
        mov ecx, dword[rbp - 48]
        call mri_set
        mov ebx, dword[count]
ar_LBB0_425:
        inc r12
        add r13, 64
        jmp ar_LBB0_422
ar_LBB0_426:
        mov rsi, qword[rbp - 224]
        mov edx, dword[rbp - 152]
        mov rdi, r14
        mov qword[rbp - 112], rsi
        mov dword[rbp - 48], edx
        call stage_member
        test eax, eax
        je ar_LBB0_428
        jmp ar_LBB0_486
ar_LBB0_427:
        lea eax, [rbx + 1]
        mov dword[count], eax
        mov edi, ebx
        mov rsi, r14
        mov rdx, r15
        mov ecx, dword[rbp - 48]
        call mri_set
ar_LBB0_428:
        mov rdi, qword[rbp - 112]
        call release
        mov eax, dword[rbp - 48]
        sub dword[allocated], eax
        jmp ar_LBB0_397
ar_LBB0_429:
        mov edi, dword[rbp - 48]
        lea rsi, [script_name]
        call extract
        test eax, eax
        jns ar_LBB0_338
        jmp ar_LBB0_98
ar_LBB0_430:
        cmp byte[rbp - 72], 0
        mov r12d, dword[rbp - 64]
        mov r13d, dword[rbp - 76]
        jne ar_LBB0_339
        mov edi, dword[rbp - 92]
        call prepend_batch
        jmp ar_LBB0_339
ar_LBB0_432:
        mov rdi, r13
        lea rsi, [ar_L_str_69]
        call folded
        test eax, eax
        je ar_LBB0_484
        lea rdi, [ar_L_str_70]
        call print
        mov rdi, qword[target]
        call print
        lea rdi, [ar_L_str_25]
        call print
        mov dword[verbose], 1
        push -1
        pop rbx
        lea rdi, [members]
ar_LBB0_434:
        mov r14d, dword[count]
        inc rbx
        cmp rbx, r14
        jae ar_LBB0_436
        lea r15, [rdi + 64]
        xor esi, esi
        xor edx, edx
        call describe
        mov rdi, r15
        test eax, eax
        je ar_LBB0_434
ar_LBB0_436:
        xor eax, eax
        cmp rbx, r14
        setb al
        jmp ar_LBB0_338
ar_LBB0_437:
        lea rdi, [ar_L_str_38]
ar_LBB0_438:
        mov rsi, rbx
        jmp ar_LBB0_336
ar_LBB0_439:
        mov rdi, r15
        call release
        mov eax, dword[rbp - 48]
ar_LBB0_440:
        sub dword[allocated], eax
        jmp ar_LBB0_302
ar_LBB0_441:
        lea rdi, [ar_L_str_72]
        mov rsi, qword[rbp - 48]
        jmp ar_LBB0_336
ar_LBB0_442:
        lea rdi, [ar_L_str_78]
        mov rsi, qword[rbp - 136]
        jmp ar_LBB0_336
ar_LBB0_443:
        lea rdi, [ar_L_str_10]
ar_LBB0_444:
        xor esi, esi
ar_LBB0_445:
        call error
        jmp ar_LBB0_462
ar_LBB0_446:
        cmp dword[rbp - 92], 0
        mov edx, dword[rbp - 88]
        movzx ecx, dl
        push 115
        pop rdi
        cmove edi, ecx
        test dl, dl
        cmovne edi, ecx
        cmp dword[rbp - 112], 0
        je ar_LBB0_451
        cmp byte[full_path], 0
        jne ar_LBB0_464
        cmp dword[rbp - 72], 0
        jne ar_LBB0_464
        cmp dword[rbp - 64], 0
        jne ar_LBB0_464
        mov byte[traditional_op], dil
        jmp ar_LBB0_455
ar_LBB0_451:
        cmp dword[rbp - 64], 0
        je ar_LBB0_455
        cmp dword[rbp - 72], 0
        jne ar_LBB0_461
        cmp dword[rbp - 128], 0
        je ar_LBB0_461
        lea ecx, [rdi - 116]
        mov r8b, 1
        cmp cl, -4
        ja ar_LBB0_456
        jmp ar_LBB0_461
ar_LBB0_455:
        xor r8d, r8d
ar_LBB0_456:
        cmp dword[rbp - 92], 0
        setne cl
        cmp dword[rbp - 128], 0
        sete dl
        test dil, dil
        je ar_LBB0_461
        cmp r12d, r15d
        jge ar_LBB0_461
        and dl, cl
        jne ar_LBB0_461
        lea ebx, [r12 + 1]
        cmp dil, 115
        jne ar_LBB0_465
        cmp ebx, r15d
        je ar_LBB0_465
ar_LBB0_461:
        call usage
ar_LBB0_462:
        push 1
        pop r13
ar_LBB0_463:
        mov eax, r13d
        add rsp, 216
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ar_LBB0_464:
        lea rdi, [ar_L_str_14]
        jmp ar_LBB0_444
ar_LBB0_465:
        mov r9, r12
        movzx r12d, dil
        cmp byte[rbp - 160], 0
        mov qword[rbp - 104], rdi
        mov dword[rbp - 136], r8d
        mov r14d, r11d
        je ar_LBB0_474
        cmp dil, 114
        je ar_LBB0_468
        cmp r12d, 109
        jne ar_LBB0_461
ar_LBB0_468:
        add r9d, 2
        cmp r9d, r15d
        jge ar_LBB0_461
        mov rax, qword[rsi + 8*rax]
        mov qword[rbp - 64], rax
        cmp byte[full_path], 0
        jne ar_LBB0_471
        mov rdi, qword[rbp - 64]
        call base
        mov qword[rbp - 64], rax
ar_LBB0_471:
        mov r15, qword[rbp - 64]
        mov rdi, r15
        call length
        push 1
        pop rdx
        mov rdi, r15
        mov esi, eax
        mov r15d, edx
        call valid_member
        test eax, eax
        je ar_LBB0_498
        mov r9d, ebx
        jmp ar_LBB0_475
ar_LBB0_473:
        lea rdi, [ar_L_str_30]
        jmp ar_LBB0_444
ar_LBB0_474:
        xor eax, eax
        mov qword[rbp - 64], rax
ar_LBB0_475:
        cmp dword[rbp - 76], 0
        je ar_LBB0_488
        cmp byte[rbp - 104], 120
        je ar_LBB0_478
        cmp r12d, 100
        jne ar_LBB0_461
ar_LBB0_478:
        lea eax, [r9 + 2]
        cmp eax, dword[rbp - 120]
        jge ar_LBB0_461
        movsxd rax, r9d
        inc r9d
        lea rcx, [paths]
        mov rsi, qword[rcx + 8*rax]
        xor edi, edi
        mov rax, rsi
ar_LBB0_480:
        mov cl, byte[rax]
        test cl, cl
        je ar_LBB0_521
        lea edx, [rcx - 58]
        cmp dl, -11
        jbe ar_LBB0_522
        imul edx, edi, 10
        add cl, -48
        movzx edi, cl
        add edi, edx
        inc rax
        cmp edi, 4097
        jb ar_LBB0_480
        jmp ar_LBB0_522
ar_LBB0_483:
        lea rdi, [ar_L_str_59]
        xor esi, esi
        call error
        jmp ar_LBB0_487
ar_LBB0_484:
        lea rdi, [ar_L_str_59]
        mov rsi, r13
ar_LBB0_485:
        call error
ar_LBB0_486:
        mov r12d, dword[rbp - 64]
ar_LBB0_487:
        mov esi, r12d
        lea rbx, [rbp - 224]
        mov rdi, rbx
        call decimal
        mov r14d, eax
        lea rdi, [ar_L_str_57]
        call print
        mov rdi, rbx
        mov esi, r14d
        call output
        lea rdi, [ar_L_str_25]
        call print
        jmp ar_LBB0_462
ar_LBB0_488:
        push 1
        pop rax
        mov dword[rbp - 48], eax
ar_LBB0_489:
        movsxd rax, r9d
        inc r9d
        mov qword[rbp - 112], r9
        lea rcx, [paths]
        mov rdi, qword[rcx + 8*rax]
        mov qword[target], rdi
        lea rsi, [rbp - 232]
        lea rdx, [rbp - 164]
        call snapshot
        mov dword[rbp - 76], eax
        test eax, eax
        js ar_LBB0_497
        je ar_LBB0_492
        mov rdi, qword[target]
        mov rsi, qword[rbp - 232]
        mov edx, dword[rbp - 164]
        lea rax, [ar_format]
        mov qword[rsp], rax
        lea rcx, [members]
        lea r8, [names]
        lea r9, [count]
        call read_archive
        test eax, eax
        je ar_LBB0_523
ar_LBB0_492:
        test r14d, r14d
        je ar_LBB0_499
        mov eax, dword[ar_format]
        or eax, dword[ar_format+28]
        je ar_LBB0_499
ar_LBB0_494:
        mov rsi, qword[target]
        lea rdi, [ar_L_str_19]
        jmp ar_LBB0_535
ar_LBB0_495:
        lea r14, [rbp - 184]
        and qword[r14], 0
        lea r15, [rbp - 164]
        and dword[r15], 0
        mov rdi, rbx
        call length
        lea edx, [rax + 1]
        lea r12, [script_name]
        mov rdi, r12
        mov rsi, rbx
        call copy
        mov rdi, r12
        mov rsi, r14
        mov rdx, r15
        call snapshot
        cmp eax, 1
        je ar_LBB0_191
        lea rdi, [ar_L_str_50]
        lea rsi, [script_name]
        jmp ar_LBB0_445
ar_LBB0_497:
        mov rsi, qword[target]
        lea rdi, [ar_L_str_17]
        jmp ar_LBB0_535
ar_LBB0_498:
        lea rdi, [ar_L_str_15]
        mov rsi, qword[rbp - 64]
        call error
        mov r13d, r15d
        jmp ar_LBB0_463
ar_LBB0_499:
        cmp byte[traditional_op], 0
        mov eax, dword[ar_format+16]
        mov dword[rbp - 88], eax
        je ar_LBB0_510
        cmp dword[rbp - 88], 0
        jne ar_LBB0_524
        cmp dword[ar_format], 0
        jne ar_LBB0_524
        cmp dword[ar_format+28], 0
        jne ar_LBB0_524
        mov r15d, dword[count]
        shl r15, 6
        add r15, 64
        xor ecx, ecx
ar_LBB0_504:
        lea rbx, [rcx + 64]
        cmp r15, rbx
        je ar_LBB0_510
        lea rax, [members]
        mov r14, qword[rcx + rax]
        mov rdi, r14
        call base
        mov rcx, rbx
        cmp rax, r14
        je ar_LBB0_504
        lea rdi, [ar_L_str_21]
ar_LBB0_507:
        mov rsi, r14
        jmp ar_LBB0_535
ar_LBB0_508:
        lea rdi, [ar_L_str_56]
        jmp ar_LBB0_444
ar_LBB0_509:
        lea rdi, [ar_L_str_52]
        jmp ar_LBB0_444
ar_LBB0_510:
        cmp byte[rbp - 136], 0
        je ar_LBB0_515
        cmp dword[rbp - 88], 0
        jne ar_LBB0_494
        cmp dword[ar_format], 0
        jne ar_LBB0_494
        cmp dword[ar_format+8], 0
        jne ar_LBB0_494
        mov dword[ar_format+28], 1
ar_LBB0_515:
        mov rax, qword[rbp - 104]
        add eax, -113
        cmp al, 1
        ja ar_LBB0_526
        mov eax, dword[count]
        test eax, eax
        je ar_LBB0_518
        mov ecx, dword[rbp - 88]
        cmp ecx, dword[rbp - 72]
        jne ar_LBB0_494
ar_LBB0_518:
        mov dword[rbp - 172], 0
        test eax, eax
        jne ar_LBB0_539
        mov eax, dword[rbp - 88]
        cmp eax, dword[rbp - 72]
        je ar_LBB0_539
        xorps xmm0, xmm0
        movups dqword[ar_format], xmm0
        mov eax, dword[rbp - 72]
        mov dword[ar_format+16], eax
        movups dqword[ar_format+20], xmm0
        mov dword[rbp - 172], 0
        jmp ar_LBB0_539
ar_LBB0_521:
        mov dword[rbp - 48], edi
        test edi, edi
        jne ar_LBB0_489
ar_LBB0_522:
        lea rdi, [ar_L_str_16]
        jmp ar_LBB0_445
ar_LBB0_523:
        mov rsi, qword[target]
        lea rdi, [ar_L_str_18]
        jmp ar_LBB0_535
ar_LBB0_524:
        mov rsi, qword[target]
        lea rdi, [ar_L_str_20]
        jmp ar_LBB0_535
ar_LBB0_525:
        lea rdi, [ar_L_str_72]
        jmp ar_LBB0_604
ar_LBB0_526:
        cmp byte[rbp - 104], 120
        sete cl
        mov dword[rbp - 172], ecx
        cmp dword[rbp - 88], 0
        je ar_LBB0_532
        cmp byte[rbp - 104], 120
        jne ar_LBB0_532
        mov rsi, qword[target]
        lea rdi, [ar_L_str_22]
        jmp ar_LBB0_535
ar_LBB0_529:
        lea rdi, [ar_L_str_76]
        jmp ar_LBB0_604
ar_LBB0_530:
        lea rdi, [ar_L_str_64]
ar_LBB0_531:
        xor esi, esi
        jmp ar_LBB0_485
ar_LBB0_532:
        cmp al, 2
        jb ar_LBB0_539
        cmp dword[rbp - 76], 0
        jne ar_LBB0_539
        mov rsi, qword[target]
        lea rdi, [ar_L_str_23]
ar_LBB0_535:
        call error
ar_LBB0_536:
        push 1
        pop rax
ar_LBB0_537:
        mov dword[rbp - 48], eax
ar_LBB0_538:
        mov r13d, dword[rbp - 48]
        jmp ar_LBB0_463
ar_LBB0_539:
        lea eax, [r12 - 113]
        cmp eax, 2
        jb ar_LBB0_544
        cmp r12d, 115
        je ar_LBB0_639
        cmp r12d, 109
        jne ar_LBB0_599
        mov rax, qword[rbp - 112]
        cmp eax, dword[rbp - 120]
        jne ar_LBB0_544
        mov dword[rbp - 48], 0
        cmp dword[rbp - 92], 0
        je ar_LBB0_538
ar_LBB0_544:
        mov eax, dword[rbp - 76]
        or dword[rbp - 124], eax
        jne ar_LBB0_546
        lea rdi, [ar_L_str_24]
        call print
        mov rdi, qword[target]
        call print
        lea rdi, [ar_L_str_25]
        call print
ar_LBB0_546:
        xor eax, eax
        cmp byte[rbp - 160], 97
        sete al
        mov dword[rbp - 120], eax
        movsxd rax, dword[rbp - 112]
        mov qword[rbp - 88], rax
        movsx eax, byte[rbp - 104]
        mov dword[rbp - 112], eax
        push 1
        pop rax
        mov dword[rbp - 48], eax
ar_LBB0_547:
        cmp qword[rbp - 88], r13
        jge ar_LBB0_616
        cmp byte[rbp - 104], 109
        je ar_LBB0_566
        cmp dword[ar_format+16], 0
        je ar_LBB0_566
        lea rax, [paths]
        mov rcx, qword[rbp - 88]
        mov rdi, qword[rax + 8*rcx]
        mov qword[rbp - 72], rdi
        xor esi, esi
        call new_ref
        mov qword[rbp - 160], rax
        test rax, rax
        je ar_LBB0_642
        mov rdi, qword[rbp - 72]
        lea rsi, [rbp - 152]
        lea rdx, [rbp - 168]
        lea rcx, [rbp - 184]
        xor r8d, r8d
        call snapshot_date
        cmp eax, 1
        jne ar_LBB0_643
        mov eax, dword[rbp - 168]
        mov rbx, qword[rbp - 152]
        mov dword[rbp - 124], eax
        cmp eax, 8
        jb ar_LBB0_582
        mov rdi, rbx
        lea rsi, [magic]
        push 8
        pop rdx
        call equal
        test eax, eax
        jne ar_LBB0_555
        mov rdi, rbx
        lea rsi, [thin_magic]
        push 8
        pop rdx
        call equal
        test eax, eax
        je ar_LBB0_582
ar_LBB0_555:
        mov rax, qword[add_thin.source]
        test rax, rax
        jne ar_LBB0_557
        mov edi, 1310728
        call reserve
        mov qword[add_thin.source], rax
        test rax, rax
        je ar_LBB0_645
ar_LBB0_557:
        lea r8, [rax + 262144]
        lea r9, [rax + 1310720]
        lea rcx, [rbp - 224]
        mov qword[rsp], rcx
        mov rdi, qword[rbp - 72]
        mov rsi, rbx
        mov edx, dword[rbp - 124]
        mov rcx, rax
        call read_archive
        test eax, eax
        je ar_LBB0_645
        push -1
        pop r14
        push 32
        pop r12
ar_LBB0_559:
        mov r15, qword[add_thin.source]
        mov eax, dword[r15 + 1310720]
        inc r14
        cmp r14, rax
        jae ar_LBB0_588
        cmp dword[rbp - 208], 0
        je ar_LBB0_564
        mov rdi, qword[r15 + r12 + 8]
        test rdi, rdi
        jne ar_LBB0_563
        mov rdi, qword[r15 + r12 - 32]
ar_LBB0_563:
        mov rsi, qword[rbp - 72]
        call new_ref
        mov rdi, rax
        mov eax, dword[rbp - 208]
        jmp ar_LBB0_565
ar_LBB0_564:
        xor eax, eax
        mov rdi, qword[rbp - 160]
ar_LBB0_565:
        lea rbx, [r12 + 64]
        lea rcx, [r15 + r12]
        test eax, eax
        lea rax, [r15 + r12 - 12]
        cmove rcx, rax
        mov edx, dword[rcx]
        mov rsi, qword[rax - 20]
        mov rcx, qword[rax - 12]
        mov r8d, dword[rax - 4]
        mov r9, qword[rax + 28]
        mov eax, dword[rbp - 120]
        mov dword[rsp + 16], eax
        mov rax, qword[rbp - 64]
        mov qword[rsp + 8], rax
        mov eax, dword[rbp - 112]
        mov dword[rsp], eax
        call add_ref
        mov r12, rbx
        test eax, eax
        je ar_LBB0_559
        jmp ar_LBB0_538
ar_LBB0_566:
        lea rax, [paths]
        mov rcx, qword[rbp - 88]
        mov rbx, qword[rax + 8*rcx]
        cmp byte[full_path], 0
        mov qword[rbp - 72], rbx
        jne ar_LBB0_568
        mov rdi, rbx
        call base
        mov qword[rbp - 72], rax
ar_LBB0_568:
        push -1
        pop r12
        cmp byte[rbp - 104], 113
        je ar_LBB0_573
        mov rdi, qword[rbp - 72]
        push 1
        pop rsi
        call locate
        mov r12d, eax
        cmp byte[rbp - 104], 109
        jne ar_LBB0_573
        test r12d, r12d
        js ar_LBB0_649
        mov edi, r12d
        push 109
        pop rsi
        mov rdx, qword[rbp - 64]
        mov ecx, dword[rbp - 120]
        call reposition
        cmp dword[verbose], 0
        je ar_LBB0_590
        push 109
        pop rdi
        jmp ar_LBB0_587
ar_LBB0_573:
        mov r14, qword[rbp - 72]
        mov rdi, r14
        call length
        mov rdi, r14
        mov esi, eax
        xor edx, edx
        call valid_member
        test eax, eax
        je ar_LBB0_617
        mov rsi, qword[target]
        mov rdi, rbx
        call same_path
        test eax, eax
        jne ar_LBB0_617
        mov eax, dword[count]
        test r12d, r12d
        jns ar_LBB0_577
        cmp eax, 4096
        je ar_LBB0_644
ar_LBB0_577:
        mov edx, r12d
        mov ecx, r12d
        test r12d, r12d
        jns ar_LBB0_579
        lea ecx, [rax + 1]
        mov dword[count], ecx
        mov ecx, eax
ar_LBB0_579:
        mov ebx, ecx
        mov r14, rbx
        shl r14, 6
        lea r8, [members]
        lea r15, [r8 + r14]
        lea rax, [paths]
        mov rcx, qword[rbp - 88]
        mov rdi, qword[rax + 8*rcx]
        lea rsi, [r14 + r8]
        add rsi, 8
        lea rdx, [r14 + r8]
        add rdx, 16
        lea rcx, [r14 + r8]
        add rcx, 48
        test r12d, r12d
        mov r8d, 0
        cmovns r8, r15
        cmp byte[newer_only], 0
        mov eax, 0
        cmove r8, rax
        call snapshot_date
        cmp eax, 1
        je ar_LBB0_583
        cmp eax, 2
        jne ar_LBB0_648
        lea rax, [members]
        mov dword[r14 + rax + 28], 1
        jmp ar_LBB0_590
ar_LBB0_582:
        mov r9, qword[rbp - 184]
        mov eax, dword[rbp - 120]
        mov dword[rsp + 16], eax
        mov rax, qword[rbp - 64]
        mov qword[rsp + 8], rax
        mov eax, dword[rbp - 112]
        mov dword[rsp], eax
        mov rdi, qword[rbp - 160]
        xor esi, esi
        xor edx, edx
        mov rcx, rbx
        mov r8d, dword[rbp - 124]
        call add_ref
        test eax, eax
        je ar_LBB0_589
        jmp ar_LBB0_538
ar_LBB0_583:
        mov rax, qword[rbp - 72]
        mov qword[r15], rax
        lea rax, [members]
        and qword[r14 + rax + 56], 0
        mov dword[r14 + rax + 28], 1
        mov byte[replaced], 1
        cmp qword[rbp - 64], 0
        je ar_LBB0_585
        mov edi, ebx
        mov esi, dword[rbp - 112]
        mov rdx, qword[rbp - 64]
        mov ecx, dword[rbp - 120]
        call reposition
ar_LBB0_585:
        cmp dword[verbose], 0
        je ar_LBB0_590
        test r12d, r12d
        push 114
        pop rdi
        push 97
        pop rax
        cmovs edi, eax
ar_LBB0_587:
        mov rsi, qword[rbp - 72]
        call action
        jmp ar_LBB0_590
ar_LBB0_588:
        mov rbx, qword[rbp - 152]
ar_LBB0_589:
        mov rdi, rbx
        call release
        mov eax, dword[rbp - 124]
        sub dword[allocated], eax
ar_LBB0_590:
        inc qword[rbp - 88]
        jmp ar_LBB0_547
ar_LBB0_591:
        lea rdi, [ar_L_str_108]
        jmp ar_LBB0_604
ar_LBB0_592:
        lea rdi, [ar_L_str_54]
        jmp ar_LBB0_444
ar_LBB0_593:
        lea rdi, [ar_L_str_72]
        jmp ar_LBB0_594
ar_LBB0_595:
        lea rdi, [ar_L_str_55]
        jmp ar_LBB0_444
ar_LBB0_596:
        lea rdi, [ar_L_str_30]
        jmp ar_LBB0_531
ar_LBB0_597:
        lea rdi, [ar_L_str_81]
        jmp ar_LBB0_604
ar_LBB0_598:
        lea rdi, [ar_L_str_82]
        jmp ar_LBB0_604
ar_LBB0_599:
        movsxd rcx, dword[rbp - 112]
        lea rax, [paths]
        mov rbx, rcx
        lea rax, [rax + 8*rcx]
        mov qword[rbp - 64], rax
ar_LBB0_600:
        cmp rbx, r13
        jge ar_LBB0_607
        mov rax, qword[rbp - 64]
        mov r14, qword[rax]
        mov rdi, r14
        mov esi, dword[rbp - 48]
        call locate
        test eax, eax
        js ar_LBB0_614
        mov eax, eax
        shl rax, 6
        lea rcx, [members]
        mov dword[rax + rcx + 28], 1
        inc rbx
        add qword[rbp - 64], 8
        jmp ar_LBB0_600
ar_LBB0_603:
        lea rdi, [ar_L_str_17]
ar_LBB0_604:
        mov rsi, rbx
        jmp ar_LBB0_485
ar_LBB0_605:
        lea rdi, [ar_L_str_79]
        jmp ar_LBB0_531
ar_LBB0_606:
        lea rdi, [ar_L_str_80]
ar_LBB0_594:
        mov rsi, r14
        jmp ar_LBB0_485
ar_LBB0_607:
        cmp byte[rbp - 172], 0
        je ar_LBB0_618
        mov eax, dword[count]
        xor ecx, ecx
        lea rdx, [members+28]
        lea rsi, [extraction]
        xor edi, edi
ar_LBB0_609:
        cmp rax, rcx
        je ar_LBB0_636
        mov r8, qword[rbp - 112]
        cmp r8d, dword[rbp - 120]
        je ar_LBB0_612
        cmp dword[rdx], 0
        je ar_LBB0_613
ar_LBB0_612:
        mov r8d, edi
        inc edi
        mov dword[rsi + 4*r8], ecx
ar_LBB0_613:
        inc rcx
        add rdx, 64
        jmp ar_LBB0_609
ar_LBB0_614:
        lea rdi, [ar_L_str_72]
        jmp ar_LBB0_507
ar_LBB0_615:
        lea rdi, [ar_L_str_22]
        mov rsi, r12
        jmp ar_LBB0_485
ar_LBB0_616:
        cmp dword[rbp - 76], 0
        sete al
        cmp dword[rbp - 128], 0
        sete cl
        cmp dword[rbp - 92], 0
        setne dl
        mov sil, byte[newer_only]
        xor sil, 1
        or sil, al
        or sil, byte[replaced]
        or dl, cl
        mov eax, dword[rbp - 136]
        or al, dl
        or al, sil
        mov dword[rbp - 48], 0
        test al, 1
        je ar_LBB0_538
        jmp ar_LBB0_641
ar_LBB0_617:
        movsxd rax, dword[rbp - 88]
        lea rcx, [paths]
        mov rsi, qword[rcx + 8*rax]
        lea rdi, [ar_L_str_108]
        jmp ar_LBB0_647
ar_LBB0_618:
        mov rax, qword[rbp - 112]
        cmp eax, dword[rbp - 120]
        sete al
        cmp byte[rbp - 104], 100
        setne r14b
        and r14b, al
        xor r15d, r15d
        push 1
        pop rax
        mov dword[rbp - 48], eax
        lea rbx, [members]
        xor r13d, r13d
ar_LBB0_619:
        mov eax, dword[count]
        cmp r15, rax
        jae ar_LBB0_637
        cmp dword[rbx + 28], 0
        setne al
        or al, r14b
        je ar_LBB0_626
        mov eax, dword[verbose]
        cmp byte[rbp - 104], 112
        je ar_LBB0_630
        cmp r12d, 116
        jne ar_LBB0_633
        test eax, eax
        je ar_LBB0_625
        mov esi, dword[rbx + 16]
        lea rdi, [rbp - 224]
        call decimal
        mov ecx, eax
        lea esi, [rax + 1]
        mov byte[rbp + rcx - 224], 32
        lea rdi, [rbp - 224]
        call output
        test eax, eax
        je ar_LBB0_538
ar_LBB0_625:
        mov rdi, qword[rbx]
        call print
        lea rdi, [ar_L_str_25]
        call print
        jmp ar_LBB0_635
ar_LBB0_626:
        cmp byte[rbp - 104], 100
        jne ar_LBB0_635
        mov edi, r13d
        cmp r15, rdi
        je ar_LBB0_629
        shl rdi, 6
        lea rax, [members]
        add rdi, rax
        mov rsi, rbx
        push 64
        pop rdx
        call copy
ar_LBB0_629:
        inc r13d
        jmp ar_LBB0_635
ar_LBB0_630:
        test eax, eax
        je ar_LBB0_632
        mov rsi, qword[rbx]
        push 112
        pop rdi
        call action
ar_LBB0_632:
        mov rdi, qword[rbx + 8]
        mov esi, dword[rbx + 16]
        call output
        test eax, eax
        jne ar_LBB0_635
        jmp ar_LBB0_650
ar_LBB0_633:
        test eax, eax
        je ar_LBB0_635
        mov rsi, qword[rbx]
        push 100
        pop rdi
        call action
ar_LBB0_635:
        inc r15
        add rbx, 64
        jmp ar_LBB0_619
ar_LBB0_636:
        xor esi, esi
        call extract
        test eax, eax
        jne ar_LBB0_536
        jmp ar_LBB0_639
ar_LBB0_637:
        cmp byte[rbp - 104], 100
        jne ar_LBB0_639
        mov dword[count], r13d
        jmp ar_LBB0_641
ar_LBB0_639:
        cmp byte[rbp - 104], 100
        je ar_LBB0_641
        mov dword[rbp - 48], 0
        cmp dword[rbp - 92], 0
        je ar_LBB0_538
ar_LBB0_641:
        xor esi, esi
        cmp dword[rbp - 76], 0
        sete sil
        mov edi, dword[rbp - 128]
        call rebuild
        jmp ar_LBB0_537
ar_LBB0_642:
        lea rdi, [ar_L_str_109]
        jmp ar_LBB0_646
ar_LBB0_643:
        lea rdi, [ar_L_str_17]
        jmp ar_LBB0_646
ar_LBB0_644:
        lea rdi, [ar_L_str_79]
        xor esi, esi
        jmp ar_LBB0_647
ar_LBB0_645:
        lea rdi, [ar_L_str_110]
ar_LBB0_646:
        mov rsi, qword[rbp - 72]
ar_LBB0_647:
        call error
        jmp ar_LBB0_538
ar_LBB0_648:
        lea rax, [paths]
        mov rcx, qword[rbp - 88]
        mov rsi, qword[rax + 8*rcx]
        lea rdi, [ar_L_str_17]
        jmp ar_LBB0_647
ar_LBB0_649:
        movsxd rax, dword[rbp - 88]
        lea rcx, [paths]
        mov rsi, qword[rcx + 8*rax]
        lea rdi, [ar_L_str_72]
        jmp ar_LBB0_647
ar_LBB0_650:
        mov rsi, qword[rbx]
        lea rdi, [ar_L_str_84]
        jmp ar_LBB0_647
usage:
        push rbp
        mov rbp, rsp
        cmp dword[ranlib], 0
        lea rax, [ar_L_str_27]
        lea rdi, [ar_L_str_26]
        cmove rdi, rax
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
length:
        push rbp
        mov rbp, rsp
        push -1
        pop rax
ar_LBB4_1:
        inc eax
        cmp byte[rdi + rax], 0
        jne ar_LBB4_1
        pop rbp
        ret
equal:
        push rbp
        mov rbp, rsp
        mov ecx, edx
        xor edx, edx
        push 1
        pop rax
ar_LBB5_1:
        cmp ecx, edx
        je ar_LBB5_4
        mov r8b, byte[rdi + rdx]
        lea r9, [rdx + 1]
        cmp r8b, byte[rsi + rdx]
        mov rdx, r9
        je ar_LBB5_1
        xor eax, eax
ar_LBB5_4:
        pop rbp
        ret
error:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov rbx, rsi
        mov r14, rdi
        cmp dword[ranlib], 0
        lea rax, [ar_L_str_48]
        lea rdi, [ar_L_str_47]
        cmove rdi, rax
        call print
        cmp dword[ranlib], 0
        je ar_LBB6_4
        mov rdi, qword[target]
        test rdi, rdi
        je ar_LBB6_4
        cmp rdi, rbx
        je ar_LBB6_4
        call print
        lea rdi, [ar_L_str_49]
        call print
ar_LBB6_4:
        mov rdi, r14
        call print
        test rbx, rbx
        je ar_LBB6_6
        lea rdi, [ar_L_str_49]
        call print
        mov rdi, rbx
        call print
ar_LBB6_6:
        lea rdi, [ar_L_str_25]
        pop rbx
        pop r14
        pop rbp
        jmp print
base:
        push rbp
        mov rbp, rsp
        mov rax, rdi
        lea rcx, [rdi + 1]
ar_LBB7_1:
        movzx edx, byte[rcx - 1]
        cmp edx, 47
        je ar_LBB7_5
        cmp edx, 92
        je ar_LBB7_5
        test edx, edx
        jne ar_LBB7_6
        jmp ar_LBB7_4
ar_LBB7_5:
        mov rax, rcx
ar_LBB7_6:
        inc rcx
        jmp ar_LBB7_1
ar_LBB7_4:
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
        jb ar_LBB8_21
        mov r12, rdi
        mov r13d, r15d
        cmp byte[rdi + r13 - 1], 47
        je ar_LBB8_21
        xor ebx, ebx
        cmp byte[r12], 47
        sete bl
        push 1
        pop r14
ar_LBB8_3:
        cmp ebx, r15d
        jae ar_LBB8_21
        mov edi, ebx
        xor esi, esi
        mov rax, rdi
ar_LBB8_5:
        cmp rax, r13
        jae ar_LBB8_15
        cmp byte[r12 + rax], 47
        je ar_LBB8_8
        inc rax
        inc esi
        jmp ar_LBB8_5
ar_LBB8_8:
        cmp esi, 1
        jne ar_LBB8_13
        cmp byte[r12 + rdi], 46
        jne ar_LBB8_12
ar_LBB8_10:
        mov ebx, eax
        jmp ar_LBB8_11
ar_LBB8_13:
        cmp dword[rbp - 44], 0
        je ar_LBB8_15
        cmp esi, 2
        jne ar_LBB8_15
        cmp byte[r12 + rdi], 46
        jne ar_LBB8_18
        movsxd rcx, ebx
        cmp byte[r12 + rcx + 1], 46
        je ar_LBB8_10
ar_LBB8_18:
        mov ebx, eax
        push 2
        pop rsi
        jmp ar_LBB8_19
ar_LBB8_15:
        mov ebx, eax
ar_LBB8_19:
        add rdi, r12
        call safe_name
        test eax, eax
        je ar_LBB8_20
ar_LBB8_11:
        inc ebx
        jmp ar_LBB8_3
ar_LBB8_12:
        mov ebx, eax
        mov esi, r14d
        jmp ar_LBB8_19
ar_LBB8_20:
        xor r14d, r14d
ar_LBB8_21:
        mov eax, r14d
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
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
        sub rsp, 72
        mov rax, r9
        mov r14, rcx
        mov r15, rdi
        lea r9, [rbp - 108]
        mov rdi, rsi
        mov esi, edx
        mov rdx, rcx
        mov rcx, r8
        mov qword[rbp - 72], rax
        mov r8, rax
        call parse
        test eax, eax
        je ar_LBB10_1
        mov rax, qword[rbp + 16]
        test rax, rax
        je ar_LBB10_4
        mov ecx, dword[rbp - 76]
        mov dword[rax + 32], ecx
        movups xmm0, dqword[rbp - 108]
        movups xmm1, dqword[rbp - 92]
        movups dqword[rax + 16], xmm1
        movups dqword[rax], xmm0
ar_LBB10_4:
        cmp dword[rbp - 92], 0
        je ar_LBB10_5
        lea rdx, [read_archive.parent]
        xor ebx, ebx
        mov rdi, r15
        xor esi, esi
        call absolute_path
        test eax, eax
        je ar_LBB10_33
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
ar_LBB10_8:
        mov rax, qword[rbp - 72]
        mov eax, dword[rax]
        inc r12
        cmp r12, rax
        jae ar_LBB10_9
        mov rdi, qword[r14]
        lea rbx, [read_archive.parent]
        mov rsi, rbx
        lea r15, [read_archive.filename]
        mov rdx, r15
        call absolute_path
        test eax, eax
        je ar_LBB10_11
        mov rdi, r15
        mov rsi, rbx
        call folded
        test eax, eax
        jne ar_LBB10_11
        mov r15, qword[rbp - 56]
        test r15, r15
        lea rbx, [read_archive.filename]
        je ar_LBB10_16
        lea rdi, [read_archive.last]
        mov rsi, rbx
        call same
        test eax, eax
        je ar_LBB10_16
        mov ecx, dword[rbp - 44]
        jmp ar_LBB10_18
ar_LBB10_16:
        mov rdi, r15
        call release
        sub dword[allocated], r13d
        mov rdi, rbx
        lea rsi, [rbp - 64]
        lea rdx, [rbp - 48]
        call snapshot
        cmp eax, 1
        jne ar_LBB10_1
        mov rdi, rbx
        call length
        lea edx, [rax + 1]
        lea rdi, [read_archive.last]
        mov rsi, rbx
        call copy
        xor ecx, ecx
        mov r15, qword[rbp - 64]
ar_LBB10_18:
        mov r13d, dword[rbp - 48]
        mov dword[r14 + 16], r13d
        mov edx, dword[r14 + 32]
        test edx, edx
        mov rax, r15
        mov qword[rbp - 56], r15
        je ar_LBB10_19
        test ecx, ecx
        jne ar_LBB10_28
        mov r15, qword[read_archive.nested]
        test r15, r15
        jne ar_LBB10_23
        mov edi, 1310728
        call reserve
        mov r15, rax
        mov qword[read_archive.nested], rax
ar_LBB10_23:
        test r15, r15
        je ar_LBB10_11
        cmp r13d, 8
        jb ar_LBB10_11
        mov dword[rbp - 44], r13d
        mov r13, qword[rbp - 56]
        mov rdi, r13
        lea rsi, [magic]
        push 8
        pop rdx
        call equal
        test eax, eax
        je ar_LBB10_11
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
        je ar_LBB10_32
        mov edx, dword[r14 + 32]
ar_LBB10_28:
        mov rdi, qword[read_archive.nested]
        mov esi, dword[rdi + 1310720]
        call find_header
        test rax, rax
        je ar_LBB10_11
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
        je ar_LBB10_11
        mov rdi, qword[rbx + 8]
        mov esi, dword[rbx + 16]
        mov dword[r14 + 16], esi
        push 1
        pop r15
        mov dword[rbp - 44], r15d
        jmp ar_LBB10_31
ar_LBB10_19:
        mov dword[rbp - 44], ecx
        mov esi, r13d
        mov rdi, r15
ar_LBB10_31:
        lea rbx, [r14 + 64]
        call thin_keep
        mov qword[r14 + 8], rax
        mov r14, rbx
        mov ebx, 0
        test rax, rax
        jne ar_LBB10_8
        jmp ar_LBB10_32
ar_LBB10_1:
        xor ebx, ebx
        jmp ar_LBB10_33
ar_LBB10_5:
        push 1
        pop rbx
        jmp ar_LBB10_33
ar_LBB10_11:
        xor ebx, ebx
        jmp ar_LBB10_32
ar_LBB10_9:
        push 1
        pop rax
        mov ebx, eax
ar_LBB10_32:
        mov rdi, qword[rbp - 64]
        call release
        mov eax, dword[rbp - 48]
        sub dword[allocated], eax
ar_LBB10_33:
        mov eax, ebx
        add rsp, 72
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
        sub rsp, 152
        mov dword[rbp - 136], esi
        mov dword[rbp - 52], edi
        lea rax, [rbp - 128]
        and qword[rax + 16], 0
        xorps xmm0, xmm0
        movaps dqword[rax], xmm0
        push 8
        pop r12
        xor ebx, ebx
        lea r15, [members]
        xor eax, eax
        mov qword[rbp - 48], rax
ar_LBB11_1:
        mov r14d, dword[count]
        cmp rbx, r14
        jae ar_LBB11_26
        mov rdi, r15
        lea rsi, [rbp - 128]
        call exports
        test eax, eax
        je ar_LBB11_29
        mov r14, qword[r15]
        mov rdi, r14
        call stored_length
        mov r13d, eax
        cmp byte[traditional_op], 0
        je ar_LBB11_7
        mov rdi, r14
        mov esi, r13d
        call safe_name
        test eax, eax
        je ar_LBB11_32
        mov eax, r13d
        mov al, byte[r14 + rax]
        and al, -64
        cmp al, -128
        je ar_LBB11_32
        mov rdi, r14
        mov esi, r13d
        call gnu_long
        test eax, eax
        jne ar_LBB11_31
ar_LBB11_7:
        cmp dword[ar_format+16], 0
        je ar_LBB11_15
        test rbx, rbx
        je ar_LBB11_18
        mov r14, qword[r15 + 40]
        mov rdi, r14
        test r14, r14
        jne ar_LBB11_11
        mov rdi, qword[r15]
ar_LBB11_11:
        mov rsi, qword[r15 - 24]
        test rsi, rsi
        jne ar_LBB11_13
        mov rsi, qword[r15 - 64]
ar_LBB11_13:
        call same
        test eax, eax
        je ar_LBB11_19
        mov eax, dword[r15 - 40]
        mov dword[r15 + 24], eax
        jmp ar_LBB11_22
ar_LBB11_15:
        cmp dword[ar_format], 0
        je ar_LBB11_24
        mov r14, qword[r15]
        mov rdi, r14
        mov esi, r13d
        xor edx, edx
        call bsd_index
        test eax, eax
        jne ar_LBB11_47
        push 4
        pop rcx
        sub ecx, r13d
        sub ecx, r12d
        and ecx, 7
        add ecx, r13d
        mov dword[r15 + 24], ecx
        mov eax, dword[ar_format+4]
        mov edx, dword[r15 + 16]
        mov esi, edx
        neg esi
        and esi, 7
        test eax, eax
        cmove esi, eax
        add esi, edx
        add esi, ecx
        mov eax, esi
        and eax, 1
        lea r14d, [rax + rsi]
        add r14d, 60
        jmp ar_LBB11_23
ar_LBB11_18:
        mov r14, qword[members+40]
ar_LBB11_19:
        mov r13, qword[rbp - 48]
        mov dword[r15 + 24], r13d
        test r14, r14
        jne ar_LBB11_21
        mov r14, qword[r15]
ar_LBB11_21:
        mov rdi, r14
        call length
        add r13d, eax
        add r13d, 2
        mov qword[rbp - 48], r13
ar_LBB11_22:
        push 60
        pop r14
ar_LBB11_23:
        mov eax, r14d
        add r12, rax
        inc rbx
        add r15, 64
        jmp ar_LBB11_1
ar_LBB11_24:
        mov eax, dword[r15 + 16]
        mov ecx, eax
        and ecx, 1
        lea r14d, [rax + rcx]
        add r14d, 60
        mov rdi, qword[r15]
        mov esi, r13d
        call gnu_long
        test eax, eax
        je ar_LBB11_23
        mov rax, qword[rbp - 48]
        mov dword[r15 + 24], eax
        cmp dword[ar_format+28], 1
        adc r13d, eax
        inc r13d
        mov qword[rbp - 48], r13
        jmp ar_LBB11_23
ar_LBB11_26:
        lea rdi, [rbp - 128]
        call index_bytes
        mov edx, eax
        xor ebx, ebx
        cmp dword[rbp - 52], 0
        je ar_LBB11_39
        cmp dword[ar_format], 0
        je ar_LBB11_36
        lea eax, [rdx + 7]
        and eax, -8
        add eax, 20
        jmp ar_LBB11_37
ar_LBB11_29:
        mov rdi, r15
        call coff_machine
        cmp eax, 332
        jne ar_LBB11_34
        lea rdi, [ar_L_str_114]
        jmp ar_LBB11_53
ar_LBB11_31:
        mov r14, qword[r15]
ar_LBB11_32:
        lea rdi, [ar_L_str_118]
ar_LBB11_33:
        mov rsi, r14
        jmp ar_LBB11_54
ar_LBB11_34:
        mov rdi, r15
        call is_coff
        test eax, eax
        je ar_LBB11_48
        lea rdi, [ar_L_str_115]
        jmp ar_LBB11_53
ar_LBB11_36:
        mov eax, edx
        and eax, 1
        add eax, edx
ar_LBB11_37:
        add eax, 60
        add r12, rax
        cmp dword[ar_format+28], 0
        je ar_LBB11_39
        mov eax, dword[rbp - 128]
        mov ecx, dword[rbp - 124]
        add eax, eax
        lea eax, [rax + 4*r14]
        lea ebx, [rcx + rax]
        add ebx, 8
        add eax, ecx
        and ecx, 1
        add eax, ecx
        add eax, 68
        add r12, rax
ar_LBB11_39:
        mov rax, qword[rbp - 48]
        mov r15d, eax
        and r15d, 1
        test eax, eax
        lea r14d, [rax + r15 + 60]
        mov edi, r14d
        cmove edi, eax
        add rdi, r12
        cmp rdi, 67108865
        jb ar_LBB11_41
        mov rsi, qword[target]
        lea rdi, [ar_L_str_120]
        jmp ar_LBB11_54
ar_LBB11_41:
        mov qword[rbp - 144], rdx
        mov qword[rbp - 176], rdi
        call sparse
        test rax, rax
        je ar_LBB11_111
        mov r13, rax
        mov dword[rbp - 96], r14d
        cmp dword[ar_format+16], 0
        lea rax, [magic]
        lea rsi, [thin_magic]
        cmove rsi, rax
        push 8
        pop r14
        mov rdi, r13
        mov edx, r14d
        call copy
        cmp dword[rbp - 52], 0
        mov qword[rbp - 72], r13
        mov dword[rbp - 92], ebx
        je ar_LBB11_51
        mov ecx, dword[ar_format+8]
        xor eax, eax
        mov dword[rbp - 80], ecx
        test ecx, ecx
        setne al
        lea ebx, [4*rax + 4]
        mov r12d, dword[rbp - 128]
        call record_size
        mov r14d, eax
        imul r14d, r12d
        lea rdi, [r13 + 8]
        cmp dword[ar_format], 0
        mov dword[rbp - 88], ebx
        mov eax, ebx
        mov qword[rbp - 64], rax
        mov ebx, r14d
        je ar_LBB11_56
        mov rax, qword[rbp - 144]
        add eax, 7
        and eax, -8
        mov rcx, rax
        mov qword[rbp - 104], rax
        cmp dword[ar_format+12], 0
        lea rax, [ar_L_str_44]
        lea rdx, [ar_L_str_43]
        cmove rdx, rax
        lea rax, [ar_L_str_46]
        lea rsi, [ar_L_str_45]
        cmove rsi, rax
        cmp dword[rbp - 80], 0
        cmovne rsi, rdx
        push 20
        pop rdx
        call bsd_header
        mov r12, qword[rbp - 72]
        lea r13, [r12 + 88]
        mov rdi, r13
        mov esi, dword[rbp - 88]
        mov edx, r14d
        call store_word
        mov rax, qword[rbp - 64]
        lea r14, [r12 + rax]
        add r14, 88
        mov qword[rbp - 80], rbx
        lea rdi, [r14 + rbx]
        mov edx, dword[rbp - 124]
        mov esi, dword[rbp - 88]
        call store_word
        mov rdi, qword[rbp - 104]
        mov eax, dword[rbp - 144]
        mov ebx, dword[rbp - 92]
ar_LBB11_45:
        cmp rax, rdi
        jae ar_LBB11_50
        mov byte[r13 + rax], 0
        inc rax
        jmp ar_LBB11_45
ar_LBB11_47:
        lea rdi, [ar_L_str_119]
        jmp ar_LBB11_33
ar_LBB11_48:
        cmp dword[r15 + 16], 5
        jb ar_LBB11_52
        mov rax, qword[r15 + 8]
        cmp byte[rax + 4], 1
        lea rax, [ar_L_str_116]
        lea rdi, [ar_L_str_117]
        cmove rdi, rax
        jmp ar_LBB11_53
ar_LBB11_50:
        mov qword[rbp - 120], r14
        mov rax, qword[rbp - 64]
        lea rax, [2*rax]
        add rax, r13
        add rax, qword[rbp - 80]
        mov qword[rbp - 112], rax
        add edi, 88
        mov r13, qword[rbp - 72]
        jmp ar_LBB11_57
ar_LBB11_51:
        xor eax, eax
        mov qword[rbp - 152], rax
        mov rdi, r14
        jmp ar_LBB11_65
ar_LBB11_52:
        lea rdi, [ar_L_str_117]
ar_LBB11_53:
        mov rsi, qword[r15]
ar_LBB11_54:
        call error
        push 1
        pop rax
ar_LBB11_55:
        add rsp, 152
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ar_LBB11_56:
        cmp dword[rbp - 80], 0
        lea rax, [ar_L_str_93]
        lea rsi, [ar_L_str_42]
        cmove rsi, rax
        mov r14, qword[rbp - 144]
        mov edx, r14d
        call header
        mov r13, qword[rbp - 72]
        lea rdi, [r13 + 68]
        mov esi, dword[rbp - 88]
        mov edx, r12d
        call store_word
        mov rax, qword[rbp - 64]
        add rax, r13
        add rax, 68
        mov qword[rbp - 120], rax
        add rbx, rax
        mov qword[rbp - 112], rbx
        mov eax, r14d
        and eax, 1
        lea edi, [r14 + rax]
        add edi, 68
        mov ebx, dword[rbp - 92]
ar_LBB11_57:
        mov rsi, qword[map_time]
        test rsi, rsi
        je ar_LBB11_59
        mov r14, rdi
        lea rdi, [r13 + 24]
        call decimal
        mov rdi, r14
ar_LBB11_59:
        test ebx, ebx
        je ar_LBB11_63
        mov r14, rdi
        mov r12d, edi
        add r12, r13
        lea rsi, [ar_L_str_93]
        mov rdi, r12
        mov edx, ebx
        call header
        mov rsi, qword[map_time]
        test rsi, rsi
        je ar_LBB11_62
        lea rdi, [r12 + 16]
        call decimal
ar_LBB11_62:
        add r12, 60
        mov qword[rbp - 152], r12
        mov eax, ebx
        and eax, 1
        add eax, ebx
        mov rdi, r14
        lea edi, [r14 + rax]
        add edi, 60
        jmp ar_LBB11_64
ar_LBB11_63:
        xor eax, eax
        mov qword[rbp - 152], rax
ar_LBB11_64:
        and qword[rbp - 128], 0
ar_LBB11_65:
        mov r14, qword[rbp - 48]
        mov r12d, edi
        add r12, r13
        test r14d, r14d
        je ar_LBB11_69
        mov rbx, rdi
        lea rsi, [ar_L_str_121]
        mov rdi, r12
        mov edx, r14d
        call header
        cmp dword[ar_format+16], 0
        je ar_LBB11_68
        lea rdi, [r12 + 48]
        add r15d, r14d
        mov rsi, r15
        call decimal
ar_LBB11_68:
        add r12, 60
        mov qword[rbp - 64], r12
        mov eax, dword[rbp - 96]
        add eax, ebx
        mov edi, eax
        jmp ar_LBB11_70
ar_LBB11_69:
        mov qword[rbp - 64], r12
ar_LBB11_70:
        xor r12d, r12d
        lea r14, [members]
ar_LBB11_71:
        mov eax, dword[count]
        mov ebx, edi
        cmp r12, rax
        jae ar_LBB11_92
        mov qword[rbp - 48], r12
        shl r12, 6
        lea r15, [r14 + r12]
        mov dword[r12 + r14 + 20], edi
        cmp dword[rbp - 52], 0
        je ar_LBB11_74
        mov r14, rdi
        mov rdi, r15
        lea rsi, [rbp - 128]
        call exports
        mov rdi, r14
        lea r14, [members]
        test eax, eax
        je ar_LBB11_99
ar_LBB11_74:
        add rbx, r13
        cmp dword[ar_format+16], 0
        je ar_LBB11_80
        mov r13, rdi
        mov rdi, rbx
        lea rsi, [ar_L_str_93]
        xor edx, edx
        call header
        mov rdi, rbx
        mov rsi, r15
        call member_date
        lea rdi, [rbx + 48]
        mov esi, dword[r12 + r14 + 16]
        call decimal
        lea rdi, [rbx + 1]
        mov esi, dword[r12 + r14 + 24]
        call decimal
        cmp dword[r12 + r14 + 32], 0
        je ar_LBB11_77
        lea rcx, [r12 + r14]
        add rcx, 32
        lea edx, [rax + 1]
        add eax, 2
        mov byte[rbx + rdx], 58
        add rax, rbx
        mov esi, dword[rcx]
        mov rdi, rax
        call decimal
ar_LBB11_77:
        mov rbx, qword[r12 + r14 + 40]
        test rbx, rbx
        jne ar_LBB11_79
        mov rbx, qword[r15]
ar_LBB11_79:
        lea r15, [r12 + r14]
        add r15, 24
        mov rdi, rbx
        call length
        mov r14d, eax
        mov edi, dword[r15]
        mov r12, qword[rbp - 64]
        add rdi, r12
        mov rsi, rbx
        mov edx, eax
        call copy
        mov eax, dword[r15]
        add rax, r12
        mov edi, r14d
        lea r14, [members]
        add rdi, rax
        lea rsi, [ar_L_str_123]
        push 2
        pop rdx
        call copy
        push 60
        pop rax
        mov rdi, r13
        mov r13, qword[rbp - 72]
        jmp ar_LBB11_91
ar_LBB11_80:
        mov qword[rbp - 104], rdi
        cmp dword[ar_format], 0
        je ar_LBB11_85
        mov eax, dword[ar_format+4]
        add r12, r14
        add r12, 16
        mov ecx, dword[r12]
        mov edx, dword[r12 + 8]
        mov r14d, ecx
        neg r14d
        and r14d, 7
        test eax, eax
        cmove r14d, eax
        mov rsi, qword[r15]
        add ecx, r14d
        mov rdi, rbx
        call bsd_header
        mov rdi, rbx
        mov rsi, r15
        call member_date
        mov eax, dword[r12 + 8]
        add rax, rbx
        add rax, 60
        xor ecx, ecx
        mov rdi, qword[rbp - 104]
ar_LBB11_82:
        cmp r14d, ecx
        je ar_LBB11_84
        mov edx, dword[r12]
        add edx, ecx
        mov byte[rax + rdx], 10
        inc ecx
        jmp ar_LBB11_82
ar_LBB11_84:
        add r14d, dword[r12 + 8]
        add r14d, dword[r12]
        mov eax, r14d
        and eax, 1
        add eax, r14d
        add eax, 60
        lea r14, [members]
        jmp ar_LBB11_91
ar_LBB11_85:
        mov edx, dword[r12 + r14 + 16]
        mov rdi, rbx
        lea rsi, [ar_L_str_124]
        call header
        mov rdi, rbx
        mov rsi, r15
        call member_date
        mov r13, qword[r15]
        mov rdi, r13
        call stored_length
        mov r14d, eax
        mov rdi, r13
        mov esi, eax
        call gnu_long
        mov r13d, r14d
        test eax, eax
        je ar_LBB11_88
        mov qword[rbp - 88], r13
        mov byte[rbx], 47
        inc rbx
        lea r13, [members]
        mov esi, dword[r12 + r13 + 24]
        mov rdi, rbx
        call decimal
        mov edi, dword[r12 + r13 + 24]
        mov rbx, qword[rbp - 64]
        add rdi, rbx
        mov rsi, qword[r15]
        mov edx, r14d
        call copy
        cmp dword[ar_format+28], 0
        mov eax, dword[r12 + r13 + 24]
        je ar_LBB11_89
        add eax, r14d
        mov byte[rbx + rax], 0
        jmp ar_LBB11_90
ar_LBB11_88:
        mov rsi, qword[r15]
        mov rdi, rbx
        mov edx, r14d
        call copy
        mov byte[rbx + r13], 47
        jmp ar_LBB11_90
ar_LBB11_89:
        add rax, rbx
        mov rdi, qword[rbp - 88]
        add rdi, rax
        lea rsi, [ar_L_str_123]
        push 2
        pop rdx
        call copy
ar_LBB11_90:
        mov r13, qword[rbp - 72]
        lea r14, [members]
        lea rax, [r12 + r14]
        add rax, 16
        mov eax, dword[rax]
        mov ecx, eax
        and ecx, 1
        add eax, ecx
        add eax, 60
        mov rdi, qword[rbp - 104]
ar_LBB11_91:
        add edi, eax
        mov r12, qword[rbp - 48]
        inc r12
        jmp ar_LBB11_71
ar_LBB11_92:
        cmp dword[rbp - 52], 0
        je ar_LBB11_101
        cmp dword[ar_format+12], 0
        je ar_LBB11_101
        mov r14d, dword[rbp - 128]
        cmp r14, 2
        jb ar_LBB11_101
        mov qword[rbp - 104], rdi
        call record_size
        mov rdi, qword[rbp - 120]
        mov rsi, qword[rbp - 112]
        xor r8d, r8d
        cmp dword[ar_format+20], 0
        sete r8b
        mov qword[rbp - 184], rdi
        mov qword[rbp - 80], rsi
        mov edx, r14d
        mov dword[rbp - 132], eax
        mov ecx, eax
        call sort_records
        mov edi, dword[rbp - 124]
        call reserve
        mov qword[rbp - 168], rax
        test rax, rax
        je ar_LBB11_110
        mov eax, dword[rbp - 132]
        shr eax, 1
        mov dword[rbp - 156], eax
        xor eax, eax
        xor r15d, r15d
ar_LBB11_97:
        sub r14, 1
        jb ar_LBB11_100
        mov r13d, eax
        add r13, qword[rbp - 184]
        xor edx, edx
        cmp dword[ar_format+20], 0
        sete dl
        mov rdi, r13
        mov qword[rbp - 64], r15
        mov r15d, dword[rbp - 156]
        mov esi, r15d
        mov dword[rbp - 88], eax
        call ar_word
        mov r12d, eax
        add r12, qword[rbp - 80]
        mov rdi, r12
        call length
        mov qword[rbp - 48], r14
        mov r14d, eax
        lea eax, [r14 + 1]
        mov dword[rbp - 96], eax
        mov rdi, r13
        mov r13, qword[rbp - 72]
        mov esi, r15d
        mov r15, qword[rbp - 64]
        mov edx, r15d
        call store_word
        mov edi, r15d
        add rdi, qword[rbp - 168]
        mov rsi, r12
        mov edx, dword[rbp - 96]
        call copy
        mov eax, dword[rbp - 88]
        add r15d, r14d
        inc r15d
        mov r14, qword[rbp - 48]
        add eax, dword[rbp - 132]
        jmp ar_LBB11_97
ar_LBB11_99:
        mov rdi, r13
        call release
        mov rsi, qword[r15]
        lea rdi, [ar_L_str_122]
        jmp ar_LBB11_54
ar_LBB11_100:
        mov rdi, qword[rbp - 80]
        mov r14, qword[rbp - 168]
        mov rsi, r14
        mov edx, r15d
        call copy
        mov rdi, r14
        call release
        mov rdi, qword[rbp - 104]
ar_LBB11_101:
        cmp qword[rbp - 176], rbx
        jne ar_LBB11_109
        cmp dword[rbp - 52], 0
        je ar_LBB11_104
        mov rbx, rdi
        lea rdi, [rbp - 128]
        call index_bytes
        mov rdi, rbx
        cmp dword[rbp - 144], eax
        jne ar_LBB11_109
ar_LBB11_104:
        mov r12, rdi
        mov r8, qword[rbp - 152]
        test r8, r8
        je ar_LBB11_106
        lea rdi, [r13 + 68]
        mov edx, dword[count]
        lea rsi, [members]
        xor ecx, ecx
        mov r9d, dword[rbp - 92]
        call windows_map
        test eax, eax
        je ar_LBB11_116
ar_LBB11_106:
        cmp dword[ar_format+16], 0
        mov rdi, qword[target]
        je ar_LBB11_112
        mov rsi, r13
        mov edx, r12d
        mov ecx, dword[rbp - 136]
        call publish
ar_LBB11_108:
        mov ebx, eax
        jmp ar_LBB11_114
ar_LBB11_109:
        mov rdi, r13
        call release
        mov rsi, qword[target]
        lea rdi, [ar_L_str_125]
        jmp ar_LBB11_54
ar_LBB11_110:
        mov rdi, r13
        call release
ar_LBB11_111:
        lea rdi, [ar_L_str_30]
        xor esi, esi
        jmp ar_LBB11_54
ar_LBB11_112:
        call response_alias
        xor ebx, ebx
        test eax, eax
        jne ar_LBB11_114
        mov rsi, qword[target]
        mov edx, dword[rbp - 136]
        xor ebx, ebx
        push 6
        pop rdi
        xor ecx, ecx
        call ar_mutate
        test rax, rax
        je ar_LBB11_117
ar_LBB11_114:
        mov rdi, r13
        call release
        xor eax, eax
        test ebx, ebx
        jne ar_LBB11_55
        mov rsi, qword[target]
        lea rdi, [ar_L_str_41]
        jmp ar_LBB11_54
ar_LBB11_116:
        mov rdi, r13
        call release
        mov rsi, qword[target]
        lea rdi, [ar_L_str_126]
        jmp ar_LBB11_54
ar_LBB11_117:
        xor ebx, ebx
        lea r14, [members+24]
        xor ecx, ecx
ar_LBB11_118:
        mov eax, dword[count]
        mov edi, ecx
        cmp rbx, rax
        jae ar_LBB11_129
        cmp dword[ar_format], 0
        je ar_LBB11_121
        mov eax, dword[r14]
        jmp ar_LBB11_122
ar_LBB11_121:
        xor eax, eax
ar_LBB11_122:
        mov r15d, dword[r14 - 4]
        add r15d, 60
        add r15d, eax
        mov esi, r15d
        sub esi, ecx
        jb ar_LBB11_128
        mov eax, r12d
        sub eax, r15d
        jb ar_LBB11_128
        cmp dword[r14 - 8], eax
        ja ar_LBB11_128
        add rdi, r13
        call append_bytes
        test eax, eax
        je ar_LBB11_128
        mov rdi, qword[r14 - 16]
        mov esi, dword[r14 - 8]
        call append_bytes
        test eax, eax
        je ar_LBB11_128
        add r15d, dword[r14 - 8]
        inc rbx
        add r14, 64
        mov ecx, r15d
        jmp ar_LBB11_118
ar_LBB11_128:
        xor edi, edi
        jmp ar_LBB11_130
ar_LBB11_129:
        mov rax, r13
        add rax, rdi
        sub r12d, ecx
        mov rdi, rax
        mov esi, r12d
        call append_bytes
        mov edi, eax
ar_LBB11_130:
        call finish_write
        jmp ar_LBB11_108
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
        jne ar_LBB12_52
        cmp byte[r12 + 1], 0
        je ar_LBB12_52
        lea rbx, [r12 + 1]
        cmp esi, 32
        je ar_LBB12_8
        cmp dword[response_count], 1999
        je ar_LBB12_8
        mov dword[rbp - 44], esi
        mov eax, esi
        mov qword[rbp - 72], rax
        lea r15, [8*rax]
        xor r13d, r13d
        lea r14, [active]
ar_LBB12_5:
        cmp r15, r13
        je ar_LBB12_11
        mov rdi, qword[r13 + r14]
        mov rsi, rbx
        call same_path
        add r13, 8
        test eax, eax
        je ar_LBB12_5
        lea rdi, [ar_L_str_29]
        jmp ar_LBB12_9
ar_LBB12_8:
        lea rdi, [ar_L_str_28]
ar_LBB12_9:
        mov rsi, rbx
        jmp ar_LBB12_10
ar_LBB12_11:
        mov r13, qword[response_text]
        test r13, r13
        jne ar_LBB12_15
        mov edi, 1050575
        call sparse
        mov r13, rax
        mov qword[response_text], rax
        test rax, rax
        je ar_LBB12_13
ar_LBB12_15:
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
        jne ar_LBB12_16
ar_LBB12_52:
        mov eax, dword[arg_count]
        cmp rax, 2048
        jne ar_LBB12_54
        lea rdi, [ar_L_str_35]
ar_LBB12_14:
        xor esi, esi
ar_LBB12_10:
        call error
        push 1
        pop r12
        jmp ar_LBB12_56
ar_LBB12_54:
        lea ecx, [rax + 1]
        mov dword[arg_count], ecx
        lea rcx, [paths]
        mov qword[rcx + 8*rax], r12
ar_LBB12_55:
        xor r12d, r12d
ar_LBB12_56:
        mov eax, r12d
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ar_LBB12_16:
        test rax, rax
        js ar_LBB12_17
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
ar_LBB12_19:
        cmp rax, rcx
        je ar_LBB12_20
        cmp byte[r13 + rcx], 0
        lea rcx, [rcx + 1]
        jne ar_LBB12_19
        lea rdi, [ar_L_str_32]
        jmp ar_LBB12_9
ar_LBB12_17:
        lea rdi, [ar_L_str_31]
        jmp ar_LBB12_9
ar_LBB12_13:
        lea rdi, [ar_L_str_30]
        jmp ar_LBB12_14
ar_LBB12_20:
        inc esi
        mov r13, 4294983168
        push 1
        pop r12
ar_LBB12_21:
        mov cl, byte[r15]
        test cl, cl
        je ar_LBB12_55
        mov rax, r15
ar_LBB12_23:
        movzx edx, cl
        lea edi, [rdx - 9]
        cmp edi, 5
        jae ar_LBB12_24
ar_LBB12_37:
        mov cl, byte[r15 + 1]
        inc r15
        inc rax
        jmp ar_LBB12_23
ar_LBB12_24:
        cmp edx, 32
        je ar_LBB12_37
        test edx, edx
        je ar_LBB12_55
        xor r9d, r9d
        mov r14, r15
        mov rdx, r15
ar_LBB12_27:
        test cl, cl
        je ar_LBB12_47
        movzx r8d, cl
        test r9b, r9b
        jne ar_LBB12_31
        cmp cl, 32
        ja ar_LBB12_31
        bt r13, r8
        jb ar_LBB12_47
ar_LBB12_31:
        lea rdi, [r14 + 1]
        cmp cl, 92
        jne ar_LBB12_38
        mov cl, byte[rdi]
        test cl, cl
        je ar_LBB12_33
        add r14, 2
        mov rdi, r14
        jmp ar_LBB12_45
ar_LBB12_38:
        cmp r9b, cl
        jne ar_LBB12_40
        xor r9d, r9d
        jmp ar_LBB12_46
ar_LBB12_40:
        test r9b, r9b
        je ar_LBB12_41
ar_LBB12_45:
        mov byte[rdx], cl
        inc rdx
ar_LBB12_46:
        mov cl, byte[rdi]
        mov r14, rdi
        jmp ar_LBB12_27
ar_LBB12_41:
        cmp cl, 34
        je ar_LBB12_42
        cmp r8d, 39
        jne ar_LBB12_45
ar_LBB12_42:
        mov r9d, ecx
        jmp ar_LBB12_46
ar_LBB12_47:
        test r9b, r9b
        jne ar_LBB12_50
        cmp r15, rdx
        je ar_LBB12_50
        mov rdi, rdx
        sub rdi, rax
        cmp rdi, 4096
        jge ar_LBB12_50
        cmp cl, 1
        sbb r14, -1
        mov byte[rdx], 0
        mov rdi, r15
        mov r15d, esi
        call expand_arg
        mov esi, r15d
        mov r15, r14
        test eax, eax
        je ar_LBB12_21
        jmp ar_LBB12_56
ar_LBB12_33:
        lea rdi, [ar_L_str_33]
ar_LBB12_34:
        mov rsi, rbx
        call error
        jmp ar_LBB12_56
ar_LBB12_50:
        lea rdi, [ar_L_str_34]
        jmp ar_LBB12_34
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
        jne ar_LBB13_2
        xor eax, eax
        cmp byte[r14 + 1], 58
        sete al
        lea r14, [r14 + 2*rax]
ar_LBB13_2:
        cmp byte[rbx], 48
        jne ar_LBB13_4
        xor eax, eax
        cmp byte[rbx + 1], 58
        sete al
        lea rbx, [rbx + 2*rax]
ar_LBB13_4:
        mov rdi, r14
        call base
        mov r15, rax
        mov rdi, rbx
        call base
        mov rdi, r15
        mov rsi, rax
        call folded
        test eax, eax
        je ar_LBB13_5
        lea rdx, [same_path.first]
        mov rdi, r14
        xor esi, esi
        call absolute_path
        push 1
        pop r14
        test eax, eax
        je ar_LBB13_9
        lea rdx, [same_path.second]
        mov rdi, rbx
        xor esi, esi
        call absolute_path
        test eax, eax
        je ar_LBB13_9
        lea rdi, [same_path.first]
        lea rsi, [same_path.second]
        call folded
        xor r14d, r14d
        test eax, eax
        setne r14b
        jmp ar_LBB13_9
ar_LBB13_5:
        xor r14d, r14d
ar_LBB13_9:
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
ar_LBB15_1:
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
        je ar_LBB15_4
        cmp r9b, r10b
        jne ar_LBB15_4
        inc r8
        jmp ar_LBB15_1
ar_LBB15_4:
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
        je ar_LBB16_11
        mov r13, rsi
        mov qword[rbp - 48], rbx
        cmp byte[working_dir], 0
        jne ar_LBB16_4
        lea rdi, [working_dir]
        mov esi, 4096
        call ar_getcwd
        xor ebx, ebx
        test rax, rax
        js ar_LBB16_34
        cmp byte[working_dir], 0
        je ar_LBB16_34
ar_LBB16_4:
        lea r12, [working_dir]
        test r13, r13
        cmovne r12, r13
        je ar_LBB16_6
        mov rdi, r13
        call base
        mov r15, rax
        sub r15d, r13d
        jmp ar_LBB16_7
ar_LBB16_6:
        lea rdi, [working_dir]
        call length
        mov r15d, eax
ar_LBB16_7:
        test r15d, r15d
        mov rbx, qword[rbp - 48]
        je ar_LBB16_8
        lea eax, [r15 - 1]
        cmp byte[r12 + rax], 47
        cmove r15d, eax
        jmp ar_LBB16_10
ar_LBB16_8:
        xor r15d, r15d
ar_LBB16_10:
        mov rdi, rbx
        mov rsi, r12
        mov edx, r15d
        call copy
ar_LBB16_11:
        mov rcx, r14
ar_LBB16_12:
        mov r14, rcx
ar_LBB16_13:
        movzx eax, byte[r14]
        cmp eax, 47
        jne ar_LBB16_14
        inc r14
        jmp ar_LBB16_13
ar_LBB16_14:
        mov r13d, r15d
        test eax, eax
        je ar_LBB16_33
        xor r12d, r12d
        mov ecx, eax
ar_LBB16_16:
        test cl, cl
        je ar_LBB16_19
        movzx ecx, cl
        cmp ecx, 47
        je ar_LBB16_19
        mov cl, byte[r14 + r12 + 1]
        inc r12
        jmp ar_LBB16_16
ar_LBB16_19:
        cmp r12d, 1
        jne ar_LBB16_20
        lea rcx, [r14 + r12]
        cmp al, 46
        je ar_LBB16_12
        jmp ar_LBB16_29
ar_LBB16_20:
        cmp r12d, 2
        jne ar_LBB16_29
        cmp al, 46
        jne ar_LBB16_29
        cmp byte[r14 + 1], 46
        jne ar_LBB16_29
        test r15d, r15d
        je ar_LBB16_24
        dec r13
ar_LBB16_26:
        mov rcx, r13
        add r13, -1
        setb al
        dec r15d
        cmp byte[rbx + rcx], 47
        je ar_LBB16_32
        test al, al
        jne ar_LBB16_26
        jmp ar_LBB16_32
ar_LBB16_29:
        mov qword[rbp - 48], rbx
        inc r15d
        lea rax, [r15 + r12]
        xor ebx, ebx
        cmp eax, 4095
        ja ar_LBB16_34
        mov qword[rbp - 56], rax
        mov rdi, r14
        mov esi, r12d
        call safe_name
        test eax, eax
        je ar_LBB16_34
        mov rbx, qword[rbp - 48]
        mov byte[rbx + r13], 47
        mov edi, r15d
        add rdi, rbx
        mov rsi, r14
        mov edx, r12d
        call copy
        mov r15, qword[rbp - 56]
ar_LBB16_32:
        add r14, r12
        jmp ar_LBB16_11
ar_LBB16_33:
        mov byte[rbx + r13], 0
        mov rax, rbx
        xor ebx, ebx
        cmp byte[rax], 0
        setne bl
ar_LBB16_34:
        mov eax, ebx
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ar_LBB16_24:
        xor ebx, ebx
        jmp ar_LBB16_34
copy:
        push rbp
        mov rbp, rsp
        mov eax, edx
        xor ecx, ecx
ar_LBB17_1:
        cmp eax, ecx
        je ar_LBB17_3
        mov dl, byte[rsi + rcx]
        mov byte[rdi + rcx], dl
        inc rcx
        jmp ar_LBB17_1
ar_LBB17_3:
        pop rbp
        ret
safe_name:
        push rbp
        mov rbp, rsp
        lea ecx, [rsi - 256]
        xor eax, eax
        cmp ecx, -255
        jb ar_LBB18_11
        mov ecx, esi
        movzx edx, byte[rdi + rcx - 1]
        cmp edx, 32
        je ar_LBB18_11
        cmp edx, 46
        je ar_LBB18_11
        xor edx, edx
        mov rax, 35184372090881
ar_LBB18_4:
        cmp rcx, rdx
        je ar_LBB18_10
        mov sil, byte[rdi + rdx]
        cmp sil, 32
        jb ar_LBB18_10
        movzx esi, sil
        lea r8d, [rsi - 47]
        cmp r8d, 45
        ja ar_LBB18_7
        bt rax, r8
        jb ar_LBB18_10
ar_LBB18_7:
        cmp esi, 127
        je ar_LBB18_10
        inc rdx
        jmp ar_LBB18_4
ar_LBB18_10:
        xor eax, eax
        cmp rdx, rcx
        setae al
ar_LBB18_11:
        pop rbp
        ret
parse:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 248
        xor ebx, ebx
        cmp esi, 8
        jb ar_LBB19_124
        mov r14, r9
        mov r15, rdx
        mov r13d, esi
        mov r12, rdi
        mov qword[rbp - 264], rcx
        mov qword[rbp - 272], r8
        xorps xmm0, xmm0
        movaps dqword[rbp - 160], xmm0
        movaps dqword[rbp - 144], xmm0
        and dword[rbp - 128], 0
        mov dword[rbp - 156], 1
        lea rsi, [thin_magic]
        push 8
        pop rbx
        mov edx, ebx
        call equal
        mov dword[rbp - 144], eax
        test eax, eax
        jne ar_LBB19_3
        lea rsi, [magic]
        push 8
        pop rdx
        mov rdi, r12
        call equal
        test eax, eax
        je ar_LBB19_123
ar_LBB19_3:
        mov qword[rbp - 176], r15
        mov qword[rbp - 240], r14
        lea rax, [r12 + 2]
        mov qword[rbp - 256], rax
        lea rax, [r12 + 16]
        mov qword[rbp - 248], rax
        lea rax, [r12 + 60]
        mov qword[rbp - 232], rax
        mov dl, 10
        xor eax, eax
        mov qword[rbp - 80], rax
        mov dword[rbp - 112], 0
        mov dword[rbp - 180], 0
        xor ecx, ecx
        mov qword[rbp - 96], rcx
        xor ecx, ecx
        mov qword[rbp - 72], rcx
        mov dword[rbp - 44], 0
        mov qword[rbp - 216], r12
        mov dword[rbp - 192], r13d
ar_LBB19_4:
        mov ecx, edx
        neg cl
        mov ecx, 0
        sbb ecx, ecx
        mov dword[rbp - 200], ecx
        mov ecx, ebx
        mov dword[rbp - 84], edx
ar_LBB19_5:
        mov ebx, r13d
        sub ebx, ecx
        jbe ar_LBB19_125
        mov qword[rbp - 64], rcx
        cmp ebx, 60
        jb ar_LBB19_123
        mov ecx, dword[rbp - 64]
        mov rax, qword[rbp - 216]
        mov qword[rbp - 104], rcx
        lea r12, [rax + rcx]
        cmp byte[r12 + 58], 96
        jne ar_LBB19_123
        cmp byte[r12 + 59], 10
        jne ar_LBB19_123
        lea rdi, [r12 + 16]
        push 12
        pop rsi
        push 10
        pop rdx
        xor ecx, ecx
        call numeric
        test eax, eax
        je ar_LBB19_123
        lea rdi, [r12 + 28]
        mov qword[rbp - 280], rdi
        push 6
        pop rsi
        push 10
        pop rdx
        xor ecx, ecx
        call numeric
        test eax, eax
        je ar_LBB19_123
        lea rdi, [r12 + 34]
        push 6
        pop rsi
        push 10
        pop rdx
        xor ecx, ecx
        call numeric
        test eax, eax
        je ar_LBB19_123
        lea rdi, [r12 + 40]
        push 8
        pop rdx
        mov esi, edx
        xor ecx, ecx
        call numeric
        test eax, eax
        je ar_LBB19_123
        lea rdi, [r12 + 48]
        push 10
        pop rdx
        mov esi, edx
        lea rcx, [rbp - 52]
        call numeric
        test eax, eax
        je ar_LBB19_123
        mov r8d, dword[rbp - 144]
        test r8d, r8d
        je ar_LBB19_18
        cmp byte[r12], 47
        jne ar_LBB19_18
        mov al, byte[r12 + 1]
        add al, -48
        cmp al, 9
        ja ar_LBB19_18
        lea rax, [r12 + 60]
        mov qword[rbp - 168], rax
        mov al, 1
        mov dword[rbp - 48], eax
        push 1
        pop rcx
        jmp ar_LBB19_22
ar_LBB19_18:
        mov eax, dword[rbp - 52]
        mov ecx, eax
        and ecx, 1
        lea edx, [rcx + rax]
        add ebx, -60
        cmp edx, ebx
        ja ar_LBB19_123
        lea rdx, [r12 + 60]
        mov dword[rbp - 48], 0
        test ecx, ecx
        mov qword[rbp - 168], rdx
        jne ar_LBB19_21
        xor ecx, ecx
        jmp ar_LBB19_22
ar_LBB19_21:
        mov dword[rbp - 48], 0
        cmp byte[rdx + rax], 10
        mov ecx, 0
        jne ar_LBB19_123
ar_LBB19_22:
        lea rdx, [r12 + 59]
        push 14
        pop rax
        push 16
        pop rbx
ar_LBB19_23:
        mov r14, rbx
        sub rbx, 1
        jb ar_LBB19_123
        mov r15d, eax
        mov eax, ebx
        mov r13b, byte[r12 + rax]
        lea eax, [r15 - 1]
        cmp r13b, 32
        je ar_LBB19_23
        mov qword[rbp - 224], rdx
        mov dword[rbp - 196], ecx
        cmp r14d, 1
        jne ar_LBB19_27
        cmp byte[r12], 47
        je ar_LBB19_85
ar_LBB19_27:
        mov rdi, r12
        mov esi, r14d
        lea rdx, [ar_L_str_42]
        mov dword[rbp - 108], r8d
        call ar_label
        mov r8d, dword[rbp - 108]
        test eax, eax
        jne ar_LBB19_85
        cmp r14d, 2
        jne ar_LBB19_31
        cmp byte[r12], 47
        jne ar_LBB19_31
        cmp byte[r12 + 1], 47
        je ar_LBB19_96
ar_LBB19_31:
        test r8d, r8d
        setne al
        and dword[rbp - 120], 0
        and dword[rbp - 116], 0
        mov ecx, dword[rbp - 48]
        xor cl, 1
        test al, cl
        jne ar_LBB19_123
        mov sil, byte[r12]
        cmp r14d, 3
        mov byte[rbp - 108], sil
        jb ar_LBB19_46
        cmp sil, 35
        jne ar_LBB19_46
        cmp byte[r12 + 1], 49
        jne ar_LBB19_51
        cmp byte[r12 + 2], 47
        jne ar_LBB19_51
        cmp qword[rbp - 96], 0
        jne ar_LBB19_123
        cmp qword[rbp - 72], 0
        je ar_LBB19_39
        cmp dword[rbp - 160], 0
        je ar_LBB19_123
ar_LBB19_39:
        lea rdi, [r12 + 3]
        lea esi, [r14 - 3]
        push 10
        pop rdx
        lea rcx, [rbp - 120]
        call numeric
        test eax, eax
        je ar_LBB19_123
        mov r15d, dword[rbp - 120]
        test r15d, r15d
        je ar_LBB19_123
        cmp r15d, 262
        ja ar_LBB19_123
        mov eax, dword[rbp - 52]
        cmp r15d, eax
        ja ar_LBB19_123
        mov rcx, r15
        mov rdx, qword[rbp - 224]
ar_LBB19_44:
        mov r14, rcx
        sub rcx, 1
        jb ar_LBB19_71
        cmp byte[rdx + r14], 0
        je ar_LBB19_44
        jmp ar_LBB19_72
ar_LBB19_46:
        cmp sil, 47
        jne ar_LBB19_51
        mov eax, r14d
        mov rcx, qword[rbp - 256]
        mov rdx, qword[rbp - 104]
        lea rdi, [rcx + rdx]
        push 1
        pop rbx
        mov r14d, dword[rbp - 84]
        mov r13d, dword[rbp - 112]
ar_LBB19_48:
        cmp rbx, rax
        jae ar_LBB19_59
        cmp byte[rdi - 1], 58
        je ar_LBB19_56
        inc rbx
        inc rdi
        dec r15d
        jmp ar_LBB19_48
ar_LBB19_51:
        and dword[rbp - 156], 0
        xor r15d, r15d
        cmp r13b, 47
        jne ar_LBB19_53
        mov r14d, ebx
        jmp ar_LBB19_55
ar_LBB19_53:
        mov rax, qword[rbp - 72]
        or rax, qword[rbp - 96]
        jne ar_LBB19_55
        mov dword[rbp - 160], 1
ar_LBB19_55:
        mov rdi, r12
        jmp ar_LBB19_74
ar_LBB19_56:
        cmp byte[rbp - 48], 0
        je ar_LBB19_123
        mov esi, r15d
        push 10
        pop rdx
        lea rcx, [rbp - 116]
        call numeric
        test eax, eax
        je ar_LBB19_123
        cmp dword[rbp - 116], 0
        je ar_LBB19_123
ar_LBB19_59:
        cmp dword[rbp - 160], 0
        jne ar_LBB19_123
        lea rdi, [r12 + 1]
        dec ebx
        mov esi, ebx
        push 10
        pop rdx
        lea rcx, [rbp - 204]
        call numeric
        test eax, eax
        je ar_LBB19_123
        mov eax, dword[rbp - 204]
        cmp eax, r13d
        jae ar_LBB19_123
        test rax, rax
        je ar_LBB19_64
        lea ecx, [rax - 1]
        mov rdx, qword[rbp - 96]
        cmp byte[rdx + rcx], r14b
        jne ar_LBB19_123
ar_LBB19_64:
        cmp r13d, eax
        mov esi, eax
        cmova esi, r13d
        mov r9, qword[rbp - 96]
        lea rdi, [r9 + rax]
        lea ecx, [rax - 1]
        xor r10d, r10d
ar_LBB19_65:
        mov edx, r10d
        cmp eax, r13d
        jae ar_LBB19_67
        lea r10d, [rdx - 1]
        inc ecx
        lea r8, [rax + 1]
        cmp byte[r9 + rax], r14b
        mov rax, r8
        jne ar_LBB19_65
        jmp ar_LBB19_68
ar_LBB19_67:
        mov ecx, esi
ar_LBB19_68:
        test edx, edx
        je ar_LBB19_123
        cmp ecx, r13d
        je ar_LBB19_123
        mov eax, dword[rbp - 200]
        mov r14d, eax
        sub r14d, edx
        xor r15d, r15d
        jmp ar_LBB19_74
ar_LBB19_71:
        xor r14d, r14d
ar_LBB19_72:
        mov dword[rbp - 160], 1
        mov rdx, qword[rbp - 64]
        lea ecx, [r15 + rdx]
        add ecx, 60
        add eax, edx
        add eax, 60
        or eax, ecx
        test al, 7
        mov rdi, qword[rbp - 168]
        je ar_LBB19_74
        and dword[rbp - 156], 0
ar_LBB19_74:
        mov r13, rdi
        mov esi, r14d
        mov edx, dword[rbp - 196]
        call valid_member
        test eax, eax
        je ar_LBB19_123
        cmp byte[rbp - 108], 47
        je ar_LBB19_79
        mov rdi, r13
        mov esi, r14d
        lea rdx, [rbp - 160]
        call bsd_index
        test eax, eax
        je ar_LBB19_79
        cmp dword[rbp - 64], 8
        jne ar_LBB19_123
        mov eax, r15d
        add rax, r12
        add rax, 60
        mov qword[rbp - 72], rax
        mov eax, dword[rbp - 52]
        mov ecx, eax
        and ecx, 1
        add ecx, eax
        add ecx, 68
        sub eax, r15d
        mov qword[rbp - 80], rax
        mov r13d, dword[rbp - 192]
        jmp ar_LBB19_5
ar_LBB19_79:
        cmp dword[rbp - 44], 4096
        je ar_LBB19_123
        mov r15d, dword[rbp - 44]
        mov rbx, r15
        shl rbx, 8
        add rbx, qword[rbp - 264]
        mov rdi, rbx
        mov rsi, r13
        mov edx, r14d
        call copy
        mov eax, r14d
        mov byte[rax + rbx], 0
        shl r15, 6
        mov rdi, qword[rbp - 176]
        lea rax, [rdi + r15]
        add rax, 48
        mov qword[rax - 48], rbx
        and dword[rax - 20], 0
        mov ecx, dword[rbp - 116]
        mov dword[rax - 16], ecx
        and qword[rax - 8], 0
        mov r8, qword[rbp - 64]
        mov dword[rax - 28], r8d
        mov ecx, dword[rbp - 120]
        lea rdx, [r12 + rcx]
        add rdx, 60
        mov qword[rax - 40], rdx
        mov ebx, dword[rbp - 52]
        mov edx, ebx
        sub edx, ecx
        mov dword[rax - 32], edx
        and qword[rax], 0
        inc dword[rbp - 44]
        mov r9, qword[rbp - 104]
        add r9, qword[rbp - 248]
        push -12
        pop rcx
        xor edx, edx
ar_LBB19_81:
        test rcx, rcx
        je ar_LBB19_84
        movzx esi, byte[r9 + rcx + 12]
        cmp rsi, 32
        je ar_LBB19_84
        imul rdx, rdx, 10
        add rdx, rsi
        add rdx, -48
        mov qword[rax], rdx
        inc rcx
        jmp ar_LBB19_81
ar_LBB19_84:
        mov rax, qword[rbp - 280]
        mov qword[rdi + r15 + 56], rax
        jmp ar_LBB19_94
ar_LBB19_85:
        cmp dword[rbp - 64], 8
        jne ar_LBB19_87
        xor eax, eax
        cmp r14d, 1
        setne al
        mov dword[rbp - 152], eax
        mov ebx, dword[rbp - 52]
        mov eax, ebx
        mov qword[rbp - 80], rax
        mov rax, qword[rbp - 168]
        mov qword[rbp - 72], rax
        mov edx, dword[rbp - 84]
ar_LBB19_122:
        mov r8, qword[rbp - 64]
        jmp ar_LBB19_95
ar_LBB19_87:
        cmp r14d, 1
        jne ar_LBB19_123
        cmp qword[rbp - 72], 0
        je ar_LBB19_123
        cmp dword[rbp - 160], 0
        jne ar_LBB19_123
        or r8d, dword[rbp - 152]
        jne ar_LBB19_123
        cmp dword[rbp - 128], 0
        jne ar_LBB19_123
        mov rcx, qword[rbp - 80]
        mov eax, ecx
        and eax, 1
        add eax, ecx
        add eax, 68
        cmp dword[rbp - 64], eax
        jne ar_LBB19_123
        mov r8, qword[rbp - 64]
        mov dword[rbp - 128], r8d
        mov dword[rbp - 132], 1
        mov ebx, dword[rbp - 52]
        mov eax, ebx
        mov dword[rbp - 180], ebx
ar_LBB19_94:
        mov edx, dword[rbp - 84]
ar_LBB19_95:
        mov eax, ebx
        and eax, 1
        add ebx, eax
        add ebx, 60
        cmp byte[rbp - 48], 0
        push 60
        pop rcx
        cmovne ebx, ecx
        add ebx, r8d
        mov r13d, dword[rbp - 192]
        jmp ar_LBB19_4
ar_LBB19_96:
        cmp qword[rbp - 96], 0
        jne ar_LBB19_123
        cmp dword[rbp - 44], 0
        jne ar_LBB19_123
        cmp dword[rbp - 160], 0
        jne ar_LBB19_123
        mov ebx, dword[rbp - 52]
        add r12, 60
        xor eax, eax
        mov edx, dword[rbp - 84]
        mov rsi, qword[rbp - 104]
ar_LBB19_100:
        cmp rbx, rax
        je ar_LBB19_106
        movzx ecx, byte[r12 + rax]
        cmp ecx, 10
        je ar_LBB19_106
        test ecx, ecx
        je ar_LBB19_104
        inc rax
        jmp ar_LBB19_100
ar_LBB19_104:
        mov eax, dword[rbp - 152]
        or eax, r8d
        jne ar_LBB19_123
        mov dword[rbp - 132], 1
        xor edx, edx
        mov rsi, qword[rbp - 104]
ar_LBB19_106:
        mov dword[rbp - 44], 0
        mov r15d, edx
        mov eax, edx
        neg al
        mov r9d, 0
        sbb r9d, r9d
        add rsi, qword[rbp - 232]
        mov qword[rbp - 104], rsi
        xor r13d, r13d
ar_LBB19_107:
        cmp r13d, ebx
        jae ar_LBB19_120
        lea eax, [r13 + 1]
        mov r13d, r13d
        cmp eax, ebx
        jne ar_LBB19_111
        mov al, byte[r12 + r13]
        cmp al, 10
        mov edx, r15d
        je ar_LBB19_121
        cmp al, dl
        je ar_LBB19_120
ar_LBB19_111:
        mov rax, qword[rbp - 104]
        add rax, r13
        xor r14d, r14d
ar_LBB19_112:
        lea rcx, [r14 + r13]
        cmp rcx, rbx
        jae ar_LBB19_123
        cmp byte[rax + r14], r15b
        je ar_LBB19_115
        inc r14
        jmp ar_LBB19_112
ar_LBB19_115:
        lea eax, [r14 + r13]
        cmp ebx, eax
        jbe ar_LBB19_123
        test r14d, r14d
        je ar_LBB19_123
        test r15b, r15b
        je ar_LBB19_119
        lea eax, [r14 + r13]
        dec eax
        cmp byte[r12 + rax], 47
        jne ar_LBB19_123
ar_LBB19_119:
        lea rdi, [r12 + r13]
        lea esi, [r9 + r14]
        mov edx, r8d
        mov qword[rbp - 96], r9
        call valid_member
        mov r9, qword[rbp - 96]
        mov r8d, dword[rbp - 108]
        xor ecx, ecx
        test eax, eax
        setne cl
        add r13d, r14d
        add r13d, ecx
        test eax, eax
        jne ar_LBB19_107
        jmp ar_LBB19_123
ar_LBB19_120:
        mov eax, ebx
        mov dword[rbp - 112], ebx
        mov rax, qword[rbp - 168]
        mov qword[rbp - 96], rax
        mov edx, r15d
        jmp ar_LBB19_122
ar_LBB19_121:
        mov eax, ebx
        mov dword[rbp - 112], ebx
        mov rax, qword[rbp - 168]
        mov qword[rbp - 96], rax
        jmp ar_LBB19_122
ar_LBB19_123:
        xor ebx, ebx
ar_LBB19_124:
        mov eax, ebx
        add rsp, 248
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ar_LBB19_125:
        mov eax, dword[rbp - 44]
        mov rcx, qword[rbp - 272]
        mov dword[rcx], eax
        mov rdi, qword[rbp - 72]
        test rdi, rdi
        je ar_LBB19_130
        mov r14d, dword[rbp - 152]
        xor eax, eax
        test r14d, r14d
        setne al
        lea r8d, [4*rax + 4]
        cmp dword[rbp - 160], 0
        je ar_LBB19_134
        push 1
        pop r9
        mov rsi, qword[rbp - 80]
        mov rdx, qword[rbp - 176]
        mov ecx, dword[rbp - 44]
        mov ebx, r8d
        call check_ranlib
        mov rdi, qword[rbp - 72]
        test eax, eax
        jne ar_LBB19_130
        mov r8d, ebx
        xor ebx, ebx
        mov rsi, qword[rbp - 80]
        mov rdx, qword[rbp - 176]
        mov ecx, dword[rbp - 44]
        xor r9d, r9d
        call check_ranlib
        mov rdi, qword[rbp - 72]
        test eax, eax
        je ar_LBB19_124
        mov dword[rbp - 140], 1
ar_LBB19_130:
        mov eax, dword[rbp - 128]
        test rax, rax
        je ar_LBB19_132
        mov rcx, qword[rbp - 216]
        add rcx, rax
        add rcx, 60
        xor ebx, ebx
        mov rdi, qword[rbp - 72]
        mov rsi, qword[rbp - 176]
        mov edx, dword[rbp - 44]
        xor r8d, r8d
        mov r9d, dword[rbp - 180]
        call windows_map
        mov rdi, qword[rbp - 72]
        test eax, eax
        je ar_LBB19_124
ar_LBB19_132:
        xor eax, eax
        test rdi, rdi
        setne al
        mov dword[rbp - 136], eax
        push 1
        pop rbx
        mov rcx, qword[rbp - 240]
        test rcx, rcx
        je ar_LBB19_124
        mov eax, dword[rbp - 128]
        mov dword[rcx + 32], eax
        movaps xmm0, dqword[rbp - 160]
        mov rax, qword[rbp - 144]
        mov qword[rcx + 16], rax
        mov eax, dword[rbp - 136]
        mov dword[rcx + 24], eax
        mov eax, dword[rbp - 132]
        mov dword[rcx + 28], eax
        movups dqword[rcx], xmm0
        jmp ar_LBB19_124
ar_LBB19_134:
        xor ebx, ebx
        mov rax, qword[rbp - 80]
        mov r15d, eax
        sub r15d, r8d
        jb ar_LBB19_124
        xor ebx, ebx
        mov esi, r8d
        xor edx, edx
        mov dword[rbp - 64], r8d
        call ar_word
        mov esi, dword[rbp - 64]
        cmp r14d, 1
        push 3
        pop rcx
        sbb ecx, 0
        mov dword[rbp - 104], ecx
        shr r15d, cl
        mov dword[rbp - 48], eax
        cmp eax, r15d
        ja ar_LBB19_124
        mov r12d, dword[rbp - 80]
        mov r13d, dword[rbp - 48]
        mov ecx, dword[rbp - 104]
        shl r13d, cl
        mov rdi, qword[rbp - 72]
        add r13d, esi
        mov eax, esi
        add rax, rdi
        mov qword[rbp - 192], rax
        xor r15d, r15d
ar_LBB19_137:
        mov r14d, r13d
        cmp r15d, dword[rbp - 48]
        je ar_LBB19_148
        mov edi, r15d
        mov ecx, dword[rbp - 104]
        shl edi, cl
        add rdi, qword[rbp - 192]
        xor ebx, ebx
        xor edx, edx
        call ar_word
        mov rdi, qword[rbp - 176]
        mov esi, dword[rbp - 44]
        mov edx, eax
        call find_header
        test rax, rax
        je ar_LBB19_124
        cmp r13d, dword[rbp - 80]
        jae ar_LBB19_124
        mov rdi, qword[rbp - 72]
        cmp byte[rdi + r14], 0
        je ar_LBB19_124
        mov rax, qword[rbp - 80]
        cmp r13d, eax
        cmovbe r13d, eax
        mov esi, dword[rbp - 64]
ar_LBB19_142:
        cmp r12, r14
        je ar_LBB19_146
        cmp byte[rdi + r14], 0
        je ar_LBB19_145
        inc r14
        jmp ar_LBB19_142
ar_LBB19_145:
        mov r13d, r14d
ar_LBB19_146:
        cmp r13d, r12d
        je ar_LBB19_124
        inc r13d
        inc r15d
        jmp ar_LBB19_137
ar_LBB19_148:
        cmp r13d, dword[rbp - 80]
        je ar_LBB19_130
        inc r13d
        xor ebx, ebx
        cmp r13d, dword[rbp - 80]
        jne ar_LBB19_124
        cmp byte[rdi + r14], 0
        jne ar_LBB19_124
        jmp ar_LBB19_130
map_clock:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        xor r13d, r13d
        push 3
        pop rbx
        lea r14, [map_time]
ar_LBB20_1:
        cmp r13d, 3
        je ar_LBB20_7
        xor edi, edi
        call ar_clock
        mov r15, rax
        mov rdi, rbx
        call ar_clock
        test r15, r15
        jle ar_LBB20_6
        mov r12, rax
        test rax, rax
        js ar_LBB20_6
        xor edi, edi
        call ar_clock
        cmp r15, rax
        jne ar_LBB20_6
        shl r15, 32
        mov edi, r12d
        or rdi, r15
        mov rsi, r14
        call file_seconds
        test eax, eax
        jne ar_LBB20_7
ar_LBB20_6:
        inc r13d
        jmp ar_LBB20_1
ar_LBB20_7:
        xor eax, eax
        cmp r13d, 3
        setb al
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
decimal:
        push rbp
        mov rbp, rsp
        sub rsp, 32
        xor ecx, ecx
        push 10
        pop r8
ar_LBB21_1:
        mov rax, rsi
        xor edx, edx
        div r8
        or dl, 48
        mov r9d, ecx
        inc ecx
        mov byte[rbp + r9 - 32], dl
        cmp rsi, 9
        mov rsi, rax
        ja ar_LBB21_1
        mov eax, ecx
        lea edx, [rcx - 1]
        xor esi, esi
ar_LBB21_3:
        cmp rax, rsi
        je ar_LBB21_4
        mov r8d, edx
        mov r8b, byte[rbp + r8 - 32]
        mov byte[rdi + rsi], r8b
        inc rsi
        dec edx
        jmp ar_LBB21_3
ar_LBB21_4:
        mov eax, ecx
        add rsp, 32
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
        jne ar_LBB22_2
        mov edx, r12d
        push 6
        pop rdi
        mov rsi, r15
        xor ecx, ecx
        call ar_mutate
        test rax, rax
        je ar_LBB22_3
ar_LBB22_2:
        xor eax, eax
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
ar_LBB22_3:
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
        je ar_LBB23_1
        mov rsi, rdi
        push 49
        pop rdi
        xor edx, edx
        xor ecx, ecx
        pop rbp
        jmp process_call
ar_LBB23_1:
        pop rbp
        ret
numeric:
        push rbp
        mov rbp, rsp
        mov eax, edx
        mov esi, esi
        xor r9d, r9d
        xor r8d, r8d
ar_LBB24_1:
        cmp rsi, r9
        je ar_LBB24_6
        movzx r10d, byte[rdi + r9]
        add r10d, -48
        cmp r10d, edx
        jae ar_LBB24_7
        mov r11, r8
        imul r11, rax
        inc r9
        mov r8d, r10d
        add r8, r11
        test rcx, rcx
        je ar_LBB24_1
        cmp r8, 67108864
        jbe ar_LBB24_1
        xor eax, eax
        jmp ar_LBB24_14
ar_LBB24_6:
        mov r9d, esi
ar_LBB24_7:
        xor eax, eax
        test rcx, rcx
        je ar_LBB24_9
        test r9d, r9d
        je ar_LBB24_14
ar_LBB24_9:
        mov edx, r9d
ar_LBB24_10:
        cmp rdx, rsi
        jae ar_LBB24_12
        cmp byte[rdi + rdx], 32
        lea rdx, [rdx + 1]
        je ar_LBB24_10
        jmp ar_LBB24_14
ar_LBB24_12:
        push 1
        pop rax
        test rcx, rcx
        je ar_LBB24_14
        mov dword[rcx], r8d
ar_LBB24_14:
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
        jne ar_LBB25_1
        mov rdi, r15
        mov rsi, r14
        mov edx, ebx
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        jmp equal
ar_LBB25_1:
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
        lea rbx, [ar_L_str_45]
ar_LBB26_1:
        cmp r12d, 2
        je ar_LBB26_7
        xor r13d, r13d
ar_LBB26_3:
        cmp r13d, 2
        je ar_LBB26_9
        test r13d, r13d
        lea rax, [ar_L_str_43]
        lea rcx, [ar_L_str_44]
        cmove rax, rcx
        mov rdx, rbx
        lea rcx, [ar_L_str_46]
        cmove rdx, rcx
        test r12d, r12d
        cmovne rdx, rax
        mov rdi, r15
        mov esi, r14d
        call ar_label
        test eax, eax
        jne ar_LBB26_5
        inc r13d
        jmp ar_LBB26_3
ar_LBB26_9:
        inc r12d
        jmp ar_LBB26_1
ar_LBB26_5:
        cmp qword[rbp - 48], 0
        je ar_LBB26_7
        mov rax, qword[rbp - 48]
        mov dword[rax], 1
        mov dword[rax + 8], r12d
        mov dword[rax + 12], r13d
ar_LBB26_7:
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
windows_map:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 88
        mov ebx, r9d
        mov qword[rbp - 64], r8
        mov r15, rcx
        mov r13d, edx
        mov r14, rsi
        mov qword[rbp - 88], rdi
        call be32
        lea edx, [4*r13 + 8]
        xor r12d, r12d
        mov ecx, ebx
        sub ecx, edx
        jae ar_LBB27_1
ar_LBB27_32:
        mov eax, r12d
        add rsp, 88
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ar_LBB27_1:
        shr ecx, 1
        cmp eax, ecx
        ja ar_LBB27_32
        cmp eax, 8388608
        ja ar_LBB27_32
        lea r8d, [4*r13]
        mov rsi, qword[rbp - 64]
        test rsi, rsi
        je ar_LBB27_13
        mov qword[rbp - 56], rdx
        mov qword[rbp - 48], rax
        mov dword[rsi], r13d
        mov eax, r13d
        shl rax, 2
        lea rcx, [r14 + 20]
        xor edx, edx
        mov r9, qword[rbp - 64]
ar_LBB27_5:
        cmp rax, rdx
        je ar_LBB27_6
        mov esi, edx
        and esi, -4
        mov edi, dword[rcx]
        mov dword[r9 + rsi + 4], edi
        mov rsi, qword[rbp - 64]
        add rdx, 4
        add rcx, 64
        jmp ar_LBB27_5
ar_LBB27_6:
        mov qword[rbp - 120], r8
        mov eax, r8d
        mov rcx, qword[rbp - 48]
        mov dword[rsi + rax + 4], ecx
ar_LBB27_7:
        mov rax, qword[rbp - 48]
        lea edi, [8*rax]
        call reserve
        mov r12d, 0
        mov qword[rbp - 80], rax
        test rax, rax
        je ar_LBB27_32
        mov dword[rbp - 68], ebx
        mov qword[rbp - 96], r15
        mov rcx, qword[rbp - 48]
        lea ebx, [4*rcx + 4]
        mov rax, qword[rbp - 56]
        lea eax, [rax + 2*rcx]
        mov dword[rbp - 108], eax
        mov rax, qword[rbp - 88]
        lea r15, [rax + 4]
        mov eax, ecx
        mov qword[rbp - 104], rax
        xor r12d, r12d
ar_LBB27_9:
        cmp r12, qword[rbp - 104]
        je ar_LBB27_19
        lea edi, [4*r12]
        add rdi, r15
        call be32
        mov rdi, r14
        mov esi, r13d
        mov edx, eax
        call find_header
        test rax, rax
        je ar_LBB27_11
        lea ecx, [8*r12]
        mov edx, ebx
        shr edx, 24
        mov rsi, qword[rbp - 80]
        mov byte[rsi + rcx], dl
        mov edx, ebx
        shr edx, 16
        mov byte[rsi + rcx + 1], dl
        mov byte[rsi + rcx + 2], bh
        mov byte[rsi + rcx + 3], bl
        sub rax, r14
        shr rax, 6
        inc eax
        mov edx, eax
        shr edx, 24
        mov byte[rsi + rcx + 4], dl
        mov edx, eax
        shr edx, 16
        mov byte[rsi + rcx + 5], dl
        mov byte[rsi + rcx + 6], ah
        mov byte[rsi + rcx + 7], al
        mov edi, ebx
        add rdi, qword[rbp - 88]
        call length
        add ebx, eax
        inc ebx
        inc r12
        jmp ar_LBB27_9
ar_LBB27_13:
        cmp dword[r15], r13d
        jne ar_LBB27_32
        mov r9, r15
        mov ecx, r8d
        cmp dword[r15 + rcx + 4], eax
        jne ar_LBB27_32
        mov qword[rbp - 56], rdx
        mov qword[rbp - 48], rax
        mov qword[rbp - 120], r8
        mov eax, r13d
        lea rax, [4*rax + 4]
        lea rcx, [r14 + 20]
        xor edx, edx
        xor r12d, r12d
ar_LBB27_16:
        lea rsi, [rdx + 4]
        cmp rax, rsi
        je ar_LBB27_7
        lea rdi, [rcx + 64]
        and edx, -4
        mov r8d, dword[r9 + rdx + 4]
        mov rdx, rsi
        cmp r8d, dword[rcx]
        mov rcx, rdi
        je ar_LBB27_16
        jmp ar_LBB27_32
ar_LBB27_19:
        push 8
        pop rcx
        xor r12d, r12d
        mov rdi, qword[rbp - 80]
        mov rsi, qword[rbp - 88]
        mov rdx, qword[rbp - 48]
        xor r8d, r8d
        call sort_records
        mov eax, dword[rbp - 56]
        add rax, qword[rbp - 96]
        mov qword[rbp - 128], rax
        mov rbx, qword[rbp - 120]
        add ebx, 9
        shl qword[rbp - 104], 3
        mov r15d, dword[rbp - 108]
ar_LBB27_20:
        mov edx, r15d
        cmp qword[rbp - 104], r12
        je ar_LBB27_27
        mov qword[rbp - 48], rdx
        mov qword[rbp - 56], r12
        mov eax, r12d
        and eax, -8
        mov rcx, qword[rbp - 80]
        lea r12, [rcx + rax]
        lea rdi, [rcx + rax]
        add rdi, 4
        call be32
        mov r14d, eax
        mov rdi, r12
        call be32
        mov r13d, eax
        add r13, qword[rbp - 88]
        mov rdi, r13
        call length
        mov ecx, r15d
        mov r12d, eax
        inc r12d
        mov eax, dword[rbp - 68]
        sub eax, r15d
        cmp r12d, eax
        ja ar_LBB27_11
        mov rcx, qword[rbp - 64]
        test rcx, rcx
        je ar_LBB27_24
        lea eax, [rbx - 1]
        mov edx, r14d
        mov byte[rcx + rax], dl
        mov eax, ebx
        mov byte[rcx + rax], dh
        mov rdi, qword[rbp - 48]
        add rdi, rcx
        mov rsi, r13
        mov edx, r12d
        call copy
        jmp ar_LBB27_26
ar_LBB27_24:
        mov rax, qword[rbp - 128]
        movzx eax, word[rax]
        cmp r14d, eax
        jne ar_LBB27_11
        mov rdi, qword[rbp - 48]
        add rdi, qword[rbp - 96]
        mov rsi, r13
        mov edx, r12d
        call equal
        test eax, eax
        je ar_LBB27_11
ar_LBB27_26:
        add r15d, r12d
        add ebx, 2
        mov r12, qword[rbp - 56]
        add r12, 8
        add qword[rbp - 128], 2
        jmp ar_LBB27_20
ar_LBB27_27:
        mov ecx, dword[rbp - 68]
        cmp ecx, r15d
        sete al
        cmp qword[rbp - 64], 0
        jne ar_LBB27_31
        cmp ecx, r15d
        je ar_LBB27_31
        inc r15d
        cmp r15d, ecx
        jne ar_LBB27_11
        mov rax, qword[rbp - 96]
        cmp byte[rax + rdx], 0
        sete al
        jmp ar_LBB27_31
ar_LBB27_11:
        xor eax, eax
ar_LBB27_31:
        movzx r12d, al
        mov rdi, qword[rbp - 80]
        call release
        jmp ar_LBB27_32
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
        jb ar_LBB28_18
        mov r13, rdi
        mov qword[rbp - 96], rdx
        mov dword[rbp - 60], ecx
        mov esi, r14d
        mov dword[rbp - 44], r9d
        mov edx, r9d
        call ar_word
        sub r15d, eax
        jb ar_LBB28_18
        mov ecx, eax
        xor r12d, r12d
        xor edx, edx
        div ebx
        test edx, edx
        je ar_LBB28_3
ar_LBB28_18:
        mov eax, r12d
        add rsp, 56
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ar_LBB28_3:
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
        jb ar_LBB28_18
        cmp eax, 7
        ja ar_LBB28_18
        mov eax, ebx
        add r13, rax
        mov rdx, qword[rbp - 56]
        add rdx, r13
        test esi, esi
        je ar_LBB28_7
        lea eax, [rsi - 1]
        cmp byte[rdx + rax], 0
        jne ar_LBB28_18
ar_LBB28_7:
        mov eax, esi
        mov ecx, r15d
ar_LBB28_8:
        cmp rax, rcx
        jae ar_LBB28_9
        cmp byte[rdx + rax], 0
        lea rax, [rax + 1]
        je ar_LBB28_8
        jmp ar_LBB28_18
ar_LBB28_9:
        mov qword[rbp - 80], rsi
        mov qword[rbp - 56], rdx
        xor ecx, ecx
ar_LBB28_10:
        mov r12d, ecx
        cmp ecx, dword[rbp - 48]
        jae ar_LBB28_16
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
        jae ar_LBB28_16
        mov ecx, r15d
        mov rdx, qword[rbp - 56]
        cmp byte[rdx + rcx], 0
        je ar_LBB28_16
        test r15d, r15d
        je ar_LBB28_15
        dec r15d
        mov rcx, qword[rbp - 56]
        cmp byte[rcx + r15], 0
        jne ar_LBB28_16
ar_LBB28_15:
        mov rdi, qword[rbp - 96]
        mov esi, dword[rbp - 60]
        mov edx, eax
        call find_header
        lea ecx, [r12 + rbx]
        test rax, rax
        jne ar_LBB28_10
ar_LBB28_16:
        mov rax, r12
        xor r12d, r12d
        cmp eax, dword[rbp - 48]
        setae r12b
        jmp ar_LBB28_18
ar_word:
        push rbp
        mov rbp, rsp
        cmp esi, 8
        jne ar_LBB29_3
        xor eax, eax
        test edx, edx
        setne al
        cmp dword[rdi + 4*rax], 0
        je ar_LBB29_3
        push -1
        pop rax
        jmp ar_LBB29_5
ar_LBB29_3:
        test edx, edx
        je ar_LBB29_6
        mov eax, dword[rdi]
ar_LBB29_5:
        pop rbp
        ret
ar_LBB29_6:
        mov eax, esi
        add rdi, rax
        add rdi, -4
        pop rbp
        jmp be32
find_header:
        push rbp
        mov rbp, rsp
        xor eax, eax
        mov ecx, esi
ar_LBB30_1:
        cmp eax, ecx
        jae ar_LBB30_5
        lea r8d, [rax + rcx]
        shr r8d, 1
        mov r9, r8
        shl r9, 6
        cmp dword[rdi + r9 + 20], edx
        jb ar_LBB30_3
        mov ecx, r8d
        jmp ar_LBB30_1
ar_LBB30_3:
        inc r8d
        mov eax, r8d
        jmp ar_LBB30_1
ar_LBB30_5:
        cmp eax, esi
        jae ar_LBB30_6
        mov ecx, eax
        shl rcx, 6
        lea rsi, [rdi + rcx]
        xor eax, eax
        cmp dword[rdi + rcx + 20], edx
        cmove rax, rsi
        jmp ar_LBB30_8
ar_LBB30_6:
        xor eax, eax
ar_LBB30_8:
        pop rbp
        ret
be32:
        push rbp
        mov rbp, rsp
        mov eax, dword[rdi]
        bswap eax
        pop rbp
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
sort_records:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov dword[rbp - 44], r8d
        mov qword[rbp - 56], rsi
        cmp edx, 2
        jae ar_LBB33_1
ar_LBB33_6:
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ar_LBB33_1:
        mov r14d, ecx
        mov r15d, edx
        mov r12, rdi
        mov r13d, edx
        shr r13d, 1
ar_LBB33_2:
        dec r13d
        cmp r13d, -1
        je ar_LBB33_3
        mov rdi, r12
        mov rsi, qword[rbp - 56]
        mov edx, r13d
        mov ecx, r15d
        mov r8d, r14d
        mov r9d, dword[rbp - 44]
        call ranlib_sift
        jmp ar_LBB33_2
ar_LBB33_3:
        dec r15d
        mov r13d, r14d
        imul r13d, r15d
        mov ebx, r15d
ar_LBB33_4:
        sub ebx, 1
        jb ar_LBB33_6
        mov esi, r13d
        add rsi, r12
        mov rdi, r12
        mov edx, r14d
        call ranlib_swap
        mov rdi, r12
        mov rsi, qword[rbp - 56]
        xor edx, edx
        mov ecx, r15d
        mov r8d, r14d
        mov r9d, dword[rbp - 44]
        call ranlib_sift
        sub r13d, r14d
        mov r15d, ebx
        jmp ar_LBB33_4
ranlib_sift:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov dword[rbp - 48], r9d
        mov r14d, r8d
        mov dword[rbp - 52], ecx
        mov r12d, edx
        mov qword[rbp - 64], rsi
        mov r13, rdi
        mov eax, r8d
        shr eax, 1
        mov dword[rbp - 44], eax
ar_LBB34_1:
        lea r15d, [2*r12 + 1]
        cmp r15d, dword[rbp - 52]
        jae ar_LBB34_7
        lea ebx, [r12 + r12]
        add ebx, 2
        cmp ebx, dword[rbp - 52]
        jae ar_LBB34_5
        mov edi, r15d
        imul edi, r14d
        add rdi, r13
        mov esi, ebx
        imul esi, r14d
        add rsi, r13
        mov rdx, qword[rbp - 64]
        mov ecx, dword[rbp - 44]
        mov r8d, dword[rbp - 48]
        call ranlib_less
        test eax, eax
        je ar_LBB34_5
        mov r15d, ebx
ar_LBB34_5:
        imul r12d, r14d
        add r12, r13
        mov ebx, r15d
        imul ebx, r14d
        add rbx, r13
        mov rdi, r12
        mov rsi, rbx
        mov rdx, qword[rbp - 64]
        mov ecx, dword[rbp - 44]
        mov r8d, dword[rbp - 48]
        call ranlib_less
        test eax, eax
        je ar_LBB34_7
        mov rdi, r12
        mov rsi, rbx
        mov edx, r14d
        call ranlib_swap
        mov r12d, r15d
        jmp ar_LBB34_1
ar_LBB34_7:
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
        mov r14d, r8d
        mov r15d, ecx
        mov rbx, rdx
        mov r12, rsi
        mov esi, ecx
        mov edx, r8d
        call ar_word
        mov r13d, eax
        mov rdi, r12
        mov esi, r15d
        mov edx, r14d
        call ar_word
        mov ecx, r13d
        mov eax, eax
ar_LBB36_1:
        mov dl, byte[rbx + rcx]
        mov sil, byte[rbx + rax]
        test dl, dl
        je ar_LBB36_4
        cmp dl, sil
        jne ar_LBB36_4
        inc rbx
        jmp ar_LBB36_1
ar_LBB36_4:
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
file_seconds:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        test rdi, rdi
        je ar_LBB37_1
        mov rbx, rdi
        mov eax, 255
        mov r14, rdi
        shr r14, 32
        xor r12d, r12d
        and r14d, eax
        je ar_LBB37_12
        mov r15, rbx
        shr r15, 48
        cmp r15d, 1970
        jb ar_LBB37_12
        mov r13, rbx
        shr r13, 40
        and r13d, eax
        lea eax, [r13 - 1]
        cmp eax, 11
        ja ar_LBB37_12
        mov qword[rbp - 56], rsi
        mov edi, r15d
        mov esi, r13d
        call month_days
        mov ecx, ebx
        and ecx, 252
        cmp ecx, 59
        ja ar_LBB37_12
        mov ecx, ebx
        shr ecx, 8
        mov esi, 255
        and ecx, esi
        cmp ecx, 59
        ja ar_LBB37_12
        mov edx, ebx
        shr edx, 16
        and edx, esi
        cmp edx, 23
        ja ar_LBB37_12
        cmp r14d, eax
        ja ar_LBB37_12
        mov dword[rbp - 44], edx
        mov dword[rbp - 48], ecx
        mov edi, r15d
        call year_start
        add r14d, eax
        dec r14d
        push 1
        pop r12
ar_LBB37_10:
        cmp r13d, r12d
        je ar_LBB37_11
        mov edi, r15d
        mov esi, r12d
        call month_days
        mov eax, eax
        add r14, rax
        inc r12d
        jmp ar_LBB37_10
ar_LBB37_1:
        and qword[rsi], 0
        push 1
        pop r12
        jmp ar_LBB37_12
ar_LBB37_11:
        imul rax, r14, 86400
        imul ecx, dword[rbp - 44], 3600
        imul edx, dword[rbp - 48], 60
        add rdx, rax
        movzx eax, bl
        add rax, rcx
        add rax, rdx
        mov rcx, qword[rbp - 56]
        mov qword[rcx], rax
        shr rax, 12
        xor r12d, r12d
        cmp rax, 244140625
        setb r12b
ar_LBB37_12:
        mov eax, r12d
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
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
        jne ar_LBB38_5
        mov edx, edi
        and edx, 3
        jne ar_LBB38_5
        push 100
        pop rsi
        mov eax, edi
        xor edx, edx
        div esi
        test edx, edx
        je ar_LBB38_4
        push 1
        pop rax
        jmp ar_LBB38_5
ar_LBB38_4:
        mov esi, 400
        mov eax, edi
        xor edx, edx
        div esi
        xor eax, eax
        test edx, edx
        sete al
ar_LBB38_5:
        add eax, ecx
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
ar_LBB40_1:
        mov r15, rcx
        mov r12d, dword[response_count]
        cmp rcx, r12
        jae ar_LBB40_3
        mov rsi, qword[r14]
        mov rdi, rbx
        call same_path
        lea rcx, [r15 + 1]
        add r14, 8
        test eax, eax
        je ar_LBB40_1
ar_LBB40_3:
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
        je ar_LBB41_3
        push 8
        pop rdi
        xor esi, esi
        xor edx, edx
        xor ecx, ecx
        call ar_mutate
        test rax, rax
        je ar_LBB41_2
ar_LBB41_3:
        xor ebx, ebx
        push 9
        pop rdi
        xor esi, esi
        xor edx, edx
        xor ecx, ecx
        call ar_mutate
        jmp ar_LBB41_4
ar_LBB41_2:
        push 1
        pop rbx
ar_LBB41_4:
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
ar_LBB42_1:
        test ebx, ebx
        je ar_LBB42_2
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
        je ar_LBB42_1
        jmp ar_LBB42_4
ar_LBB42_2:
        push 1
        pop rax
        mov r12d, eax
ar_LBB42_4:
        mov eax, r12d
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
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
ar_LBB43_1:
        test ebx, ebx
        je ar_LBB43_2
        cmp ebx, r12d
        mov esi, 512
        cmovb esi, ebx
        mov rdi, r14
        call console_out
        mov rcx, rax
        xor eax, eax
        test rcx, rcx
        jle ar_LBB43_5
        add r14, rcx
        mov edx, ebx
        sub ebx, ecx
        cmp rcx, rdx
        jle ar_LBB43_1
        jmp ar_LBB43_5
ar_LBB43_2:
        mov eax, r15d
ar_LBB43_5:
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
        je ar_LBB44_1
        mov esi, dword[r12 + 16]
        lea rdi, [rbp - 320]
        call decimal
        mov r15d, eax
        mov eax, eax
        inc r15d
        mov byte[rbp + rax - 320], 32
        jmp ar_LBB44_3
ar_LBB44_1:
        xor r15d, r15d
ar_LBB44_3:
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
        je ar_LBB44_4
        mov byte[rbp + rax - 320], 10
        mov eax, dword[rbx]
        mov ecx, 67108864
        sub ecx, eax
        cmp r15d, ecx
        jbe ar_LBB44_9
        lea rdi, [ar_L_str_85]
        jmp ar_LBB44_6
ar_LBB44_4:
        mov byte[rbp + rax - 320], 13
        lea esi, [rax + 2]
        mov eax, r15d
        mov byte[rbp + rax - 320], 10
        lea rdi, [rbp - 320]
        call output
        mov ecx, eax
        xor eax, eax
        test ecx, ecx
        jne ar_LBB44_10
        lea rdi, [ar_L_str_84]
ar_LBB44_6:
        xor esi, esi
        call error
        push 1
        pop rax
        jmp ar_LBB44_10
ar_LBB44_9:
        add r14, rax
        lea rsi, [rbp - 320]
        mov rdi, r14
        mov edx, r15d
        call copy
        add dword[rbx], r15d
        xor eax, eax
ar_LBB44_10:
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
ar_LBB45_1:
        cmp r12, r13
        je ar_LBB45_2
        cmp dword[r15 + 28], 0
        jne ar_LBB45_6
        mov rdi, qword[r15]
        mov rsi, r14
        call matches
        test eax, eax
        je ar_LBB45_6
        dec ebx
        je ar_LBB45_7
ar_LBB45_6:
        inc r13
        add r15, 64
        jmp ar_LBB45_1
ar_LBB45_2:
        push -1
        pop rax
ar_LBB45_8:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ar_LBB45_7:
        mov eax, r13d
        jmp ar_LBB45_8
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
ar_LBB46_1:
        cmp r14, qword[rbp - 56]
        je ar_LBB46_2
        lea rax, [extraction]
        mov eax, dword[rax + 4*r14]
        shl rax, 6
        mov r13, qword[rax + rcx]
        cmp byte[preserve_dates], 1
        jne ar_LBB46_8
        mov rdi, qword[rax + rcx + 48]
        lea rsi, [rbp - 92]
        call fat_stamp
        test eax, eax
        je ar_LBB46_7
ar_LBB46_8:
        mov rdi, r13
        call base
        mov r12, rax
        mov rdi, qword[target]
        call base
        mov rdi, r12
        mov rsi, rax
        call folded
        test eax, eax
        jne ar_LBB46_9
        test rbx, rbx
        je ar_LBB46_13
        mov rdi, rbx
        call base
        mov rdi, r12
        mov rsi, rax
        call folded
        test eax, eax
        jne ar_LBB46_12
ar_LBB46_13:
        mov rdi, r13
        call response_alias
        test eax, eax
        jne ar_LBB46_14
        mov rdi, r13
        push 1
        pop rsi
        call extract_path
        test rax, rax
        je ar_LBB46_16
        mov qword[rbp - 80], r14
        xor r14d, r14d
ar_LBB46_18:
        movsx ecx, byte[rax]
        test ecx, ecx
        je ar_LBB46_20
        imul edx, r14d, 31
        lea esi, [rcx - 97]
        lea edi, [rcx - 32]
        cmp sil, 26
        movzx r14d, dil
        cmovae r14d, ecx
        add r14d, edx
        inc rax
        jmp ar_LBB46_18
ar_LBB46_20:
        lea rax, [extract.hash]
        mov rcx, qword[rbp - 80]
        mov dword[rax + 4*rcx], r14d
        xor ebx, ebx
ar_LBB46_21:
        cmp r15, rbx
        je ar_LBB46_28
        lea rax, [extract.hash]
        cmp r14d, dword[rbx + rax]
        jne ar_LBB46_41
        lea rax, [extraction]
        mov eax, dword[rbx + rax]
        shl rax, 6
        lea rcx, [members]
        mov r12, qword[rax + rcx]
        mov rdi, r13
        mov rsi, r12
        call same
        test eax, eax
        jne ar_LBB46_41
        mov rdi, r13
        mov rsi, r12
        call same_path
        test eax, eax
        jne ar_LBB46_25
ar_LBB46_41:
        add rbx, 4
        jmp ar_LBB46_21
ar_LBB46_28:
        mov r14, qword[rbp - 80]
        inc r14
        add r15, 4
        lea rcx, [members]
        mov rbx, qword[rbp - 88]
        jmp ar_LBB46_1
ar_LBB46_25:
        lea rdi, [ar_L_str_90]
ar_LBB46_26:
        mov rsi, r13
        call error
ar_LBB46_27:
        mov eax, dword[rbp - 44]
        add rsp, 56
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ar_LBB46_2:
        xor ebx, ebx
ar_LBB46_3:
        cmp qword[rbp - 56], rbx
        je ar_LBB46_4
        mov rax, qword[rbp - 72]
        mov r14d, dword[rax]
        shl r14, 6
        lea r15, [members]
        lea r13, [r15 + r14]
        mov rdi, qword[r14 + r15]
        xor esi, esi
        call extract_path
        test rax, rax
        je ar_LBB46_31
        mov r12, rax
        mov rsi, qword[r14 + r15 + 8]
        mov edx, dword[r14 + r15 + 16]
        mov rdi, rax
        xor ecx, ecx
        call publish
        test eax, eax
        je ar_LBB46_31
        cmp byte[preserve_dates], 1
        jne ar_LBB46_38
        lea rax, [members]
        mov rdi, qword[r14 + rax + 48]
        lea rsi, [rbp - 60]
        call fat_stamp
        test eax, eax
        je ar_LBB46_35
        mov edx, dword[rbp - 60]
        push 16
        pop rdi
        mov rsi, r12
        xor ecx, ecx
        call ar_mutate
        test rax, rax
        jne ar_LBB46_35
ar_LBB46_38:
        cmp dword[verbose], 0
        je ar_LBB46_40
        mov rsi, qword[r13]
        push 120
        pop rdi
        call action
ar_LBB46_40:
        inc rbx
        add qword[rbp - 72], 4
        jmp ar_LBB46_3
ar_LBB46_9:
        lea rdi, [ar_L_str_87]
        jmp ar_LBB46_26
ar_LBB46_14:
        lea rdi, [ar_L_str_88]
        jmp ar_LBB46_26
ar_LBB46_16:
        lea rdi, [ar_L_str_89]
        jmp ar_LBB46_26
ar_LBB46_12:
        lea rdi, [ar_L_str_81]
        jmp ar_LBB46_26
ar_LBB46_31:
        cmp rbx, qword[rbp - 56]
        setb bl
        mov rsi, qword[r13]
        lea rdi, [ar_L_str_91]
        jmp ar_LBB46_36
ar_LBB46_7:
        lea rdi, [ar_L_str_86]
        jmp ar_LBB46_26
ar_LBB46_4:
        xor ebx, ebx
        jmp ar_LBB46_37
ar_LBB46_35:
        cmp rbx, qword[rbp - 56]
        setb bl
        mov rsi, qword[r13]
        lea rdi, [ar_L_str_92]
ar_LBB46_36:
        call error
ar_LBB46_37:
        movzx eax, bl
        mov dword[rbp - 44], eax
        jmp ar_LBB46_27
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
        je ar_LBB48_4
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov rbx, rsi
        test rsi, rsi
        je ar_LBB48_3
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
ar_LBB48_3:
        pop rbx
        pop r14
        pop rbp
ar_LBB48_4:
        ret
stage_member:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        cmp dword[count], 4096
        jne ar_LBB49_3
        lea rdi, [ar_L_str_79]
        xor esi, esi
        jmp ar_LBB49_2
ar_LBB49_3:
        mov r14d, edx
        mov rbx, rdi
        mov rdi, rsi
        mov esi, edx
        call retain
        test rax, rax
        je ar_LBB49_4
        mov edi, dword[count]
        lea ecx, [rdi + 1]
        mov dword[count], ecx
        mov rsi, rbx
        mov rdx, rax
        mov ecx, r14d
        call mri_set
        xor eax, eax
        jmp ar_LBB49_6
ar_LBB49_4:
        lea rdi, [ar_L_str_80]
        mov rsi, rbx
ar_LBB49_2:
        call error
        push 1
        pop rax
ar_LBB49_6:
        pop rbx
        pop r14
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
        jae ar_LBB50_1
        mov eax, dword[count]
        shl rax, 6
        xor r15d, r15d
        lea rcx, [members]
        xor edx, edx
        mov esi, r14d
ar_LBB50_3:
        cmp rax, rdx
        je ar_LBB50_6
        mov edi, dword[rdx + rcx + 16]
        mov r8d, 67108864
        sub r8d, esi
        cmp edi, r8d
        ja ar_LBB50_12
        add esi, edi
        add rdx, 64
        jmp ar_LBB50_3
ar_LBB50_1:
        mov r12, qword[storage]
        jmp ar_LBB50_11
ar_LBB50_6:
        mov qword[rbp - 56], r9
        mov edi, 67108864
        call sparse
        xor r15d, r15d
        test rax, rax
        je ar_LBB50_12
        mov r12, rax
        mov dword[rbp - 44], r14d
        and dword[used], 0
        lea r14, [members+16]
        xor ebx, ebx
ar_LBB50_8:
        mov eax, dword[count]
        cmp rbx, rax
        jae ar_LBB50_10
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
        jmp ar_LBB50_8
ar_LBB50_10:
        mov rdi, qword[storage]
        call release
        mov qword[storage], r12
        mov ebx, dword[used]
        mov r14d, dword[rbp - 44]
        mov r9, qword[rbp - 56]
ar_LBB50_11:
        mov r15d, ebx
        add r15, r12
        mov rdi, r15
        mov rsi, r9
        mov edx, r14d
        call copy
        add ebx, r14d
        mov dword[used], ebx
ar_LBB50_12:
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
        je ar_LBB51_2
        mov r15, rsi
        mov rdi, rsi
        mov dword[rbp - 44], ecx
        call length
        lea edx, [rax + 1]
        mov rdi, r12
        mov rsi, r15
        call copy
        mov ecx, dword[rbp - 44]
ar_LBB51_2:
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
matches:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov r14, rsi
        cmp byte[full_path], 1
        je ar_LBB52_3
        call base
        mov rbx, rax
        mov rdi, r14
        call base
        mov r14, rax
        mov r12b, byte[traditional_op]
        test r12b, r12b
        je ar_LBB52_2
        mov rdi, r14
        call stored_length
        mov r15d, eax
        mov rdi, rbx
        cmp r12b, 114
        jne ar_LBB52_6
        call stored_length
        jmp ar_LBB52_7
ar_LBB52_2:
        mov rdi, rbx
ar_LBB52_3:
        mov rsi, r14
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        jmp same
ar_LBB52_6:
        call length
ar_LBB52_7:
        cmp eax, r15d
        jne ar_LBB52_8
        mov rdi, rbx
        mov rsi, r14
        mov edx, r15d
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        jmp equal
ar_LBB52_8:
        xor eax, eax
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
stored_length:
        push rbp
        mov rbp, rsp
        call length
        cmp eax, 15
        push 15
        pop rcx
        cmovb ecx, eax
        cmp byte[traditional_op], 0
        cmovne eax, ecx
        pop rbp
        ret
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
        je ar_LBB54_1
        mov ecx, 86400
        mov rax, rdi
        xor edx, edx
        div rcx
        mov r14, rax
        xor eax, eax
        lea rcx, [rdi - 315532800]
        shr rcx, 7
        cmp rcx, 31556924
        ja ar_LBB54_10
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
ar_LBB54_4:
        lea edi, [r15 + 2]
        call year_start
        add r12d, 33554432
        inc r15d
        cmp eax, r14d
        jbe ar_LBB54_4
        mov edi, r15d
        call year_start
        mov eax, eax
        sub r14, rax
        mov ebx, 2097152
ar_LBB54_6:
        mov qword[rbp - 48], r14
        mov edi, r15d
        mov esi, r13d
        call month_days
        mov eax, eax
        sub r14, rax
        jb ar_LBB54_8
        inc r13d
        add ebx, 2097152
        jmp ar_LBB54_6
ar_LBB54_1:
        xor ecx, ecx
        jmp ar_LBB54_9
ar_LBB54_8:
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
ar_LBB54_9:
        mov dword[rsi], ecx
        push 1
        pop rax
ar_LBB54_10:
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
        jne ar_LBB55_3
ar_LBB55_1:
        xor r14d, r14d
        jmp ar_LBB55_2
ar_LBB55_3:
        mov r15d, esi
        lea rbx, [extract_path.buf+2]
        xor r14d, r14d
        xor esi, esi
        mov rdx, rbx
        call absolute_path
        test eax, eax
        je ar_LBB55_2
        lea r12, [working_dir]
        lea rsi, [ar_L_str_93]
        mov rdi, r12
        call same
        test eax, eax
        je ar_LBB55_5
        mov word[extract_path.buf], 14896
        lea rax, [extract_path.buf]
        mov qword[rbp - 56], rax
        push 1
        pop r13
        jmp ar_LBB55_7
ar_LBB55_5:
        mov qword[rbp - 56], rbx
        lea rdi, [working_dir]
        lea rsi, [ar_L_str_94]
        call same
        mov r13d, eax
ar_LBB55_7:
        test r15d, r15d
        je ar_LBB55_8
        mov r14, qword[rbp - 56]
        mov rdi, r14
        call length
        cmp eax, 4095
        ja ar_LBB55_1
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
        lea rsi, [ar_L_str_93]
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
ar_LBB55_11:
        cmp r15, qword[rbp - 72]
        ja ar_LBB55_8
        movzx ebx, byte[r15]
        cmp ebx, 47
        je ar_LBB55_14
        test ebx, ebx
        jne ar_LBB55_43
ar_LBB55_14:
        mov byte[r15], 0
        test r13d, r13d
        mov r13, qword[rbp - 56]
        je ar_LBB55_35
        mov rdi, r12
        lea rsi, [ar_L_str_95]
        call folded
        test eax, eax
        jne ar_LBB55_2
        mov rdi, r12
        lea rsi, [ar_L_str_96]
        call folded
        test eax, eax
        jne ar_LBB55_2
        mov rdi, r12
        lea rsi, [ar_L_str_97]
        call folded
        test eax, eax
        jne ar_LBB55_2
        mov rdi, r12
        call length
        mov eax, eax
        mov rcx, qword[rbp - 64]
        lea rdx, [rcx + rax]
        xor ecx, ecx
ar_LBB55_19:
        cmp rax, rcx
        je ar_LBB55_20
        mov sil, byte[rdx]
        add sil, -48
        inc rcx
        dec rdx
        cmp sil, 10
        jb ar_LBB55_19
        mov edx, eax
        sub edx, ecx
        inc edx
        jmp ar_LBB55_23
ar_LBB55_20:
        xor edx, edx
ar_LBB55_23:
        cmp edx, eax
        je ar_LBB55_35
        mov r13d, edx
        mov al, byte[r12 + r13]
        mov byte[rbp - 41], al
        mov byte[r12 + r13], 0
        mov rdi, r12
        lea rsi, [ar_L_str_98]
        call folded
        test eax, eax
        jne ar_LBB55_33
        mov rdi, r12
        lea rsi, [ar_L_str_99]
        call folded
        test eax, eax
        jne ar_LBB55_33
        mov rdi, r12
        lea rsi, [ar_L_str_100]
        call folded
        test eax, eax
        jne ar_LBB55_33
        mov rdi, r12
        lea rsi, [ar_L_str_101]
        call folded
        test eax, eax
        jne ar_LBB55_33
        mov rdi, r12
        lea rsi, [ar_L_str_102]
        call folded
        test eax, eax
        jne ar_LBB55_33
        mov rdi, r12
        lea rsi, [ar_L_str_103]
        call folded
        test eax, eax
        jne ar_LBB55_33
        mov rdi, r12
        lea rsi, [ar_L_str_104]
        call folded
        test eax, eax
        jne ar_LBB55_33
        mov rdi, r12
        lea rsi, [ar_L_str_105]
        call folded
        test eax, eax
        jne ar_LBB55_33
        mov rdi, r12
        lea rsi, [ar_L_str_106]
        call folded
        test eax, eax
        jne ar_LBB55_33
        mov rdi, r12
        lea rsi, [ar_L_str_107]
        call folded
        mov cl, byte[rbp - 41]
        mov byte[r12 + r13], cl
        test eax, eax
        mov r13, qword[rbp - 56]
        jne ar_LBB55_2
ar_LBB55_35:
        push 19
        pop rdi
        mov rsi, r13
        xor edx, edx
        xor ecx, ecx
        call ar_mutate
        test rax, rax
        jns ar_LBB55_2
        push 34
        pop rdi
        mov rsi, r13
        lea rdx, [rbp - 112]
        push 40
        pop rcx
        call ar_mutate
        test bl, bl
        je ar_LBB55_39
        test rax, rax
        jne ar_LBB55_1
        test byte[rbp - 112], 16
        jne ar_LBB55_42
        jmp ar_LBB55_1
ar_LBB55_39:
        cmp rax, -3
        je ar_LBB55_42
        test rax, rax
        jne ar_LBB55_1
        test byte[rbp - 112], 16
        jne ar_LBB55_1
ar_LBB55_42:
        mov byte[r15], bl
        xor r13d, r13d
ar_LBB55_43:
        inc r15
        jmp ar_LBB55_11
ar_LBB55_8:
        mov r14, qword[rbp - 56]
ar_LBB55_2:
        mov rax, r14
        add rsp, 72
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ar_LBB55_33:
        mov al, byte[rbp - 41]
        mov byte[r12 + r13], al
        jmp ar_LBB55_1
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
        lea rdi, [ar_L_str_25]
        call print
        add rsp, 8
        pop rbx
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
ar_LBB58_1:
        cmp r15d, r14d
        je ar_LBB58_2
        mov edi, r14d
        mov esi, ebx
        call exchange
        inc r14d
        dec ebx
        jmp ar_LBB58_1
ar_LBB58_2:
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
        sub rsp, 72
        mov qword[rbp - 48], r8
        mov r13, rcx
        mov r15, rdx
        mov r14, rsi
        mov r12, rdi
        push 34
        pop rdi
        lea rdx, [rbp - 112]
        push 40
        pop rcx
        mov rsi, r12
        call ar_mutate
        push -1
        pop rbx
        test rax, rax
        je ar_LBB59_3
        cmp rax, -3
        jne ar_LBB59_20
        xor ebx, ebx
        cmp qword[rbp - 48], 0
        setne bl
        add ebx, ebx
        jmp ar_LBB59_20
ar_LBB59_3:
        mov qword[rbp - 64], r14
        test byte[rbp - 112], 16
        jne ar_LBB59_20
        test r13, r13
        je ar_LBB59_12
        and qword[rbp - 56], 0
        cmp dword[real_dates], 0
        je ar_LBB59_8
        mov rdi, qword[rbp - 88]
        lea rsi, [rbp - 56]
        call file_seconds
        test eax, eax
        je ar_LBB59_20
        mov rax, qword[rbp - 56]
        jmp ar_LBB59_9
ar_LBB59_8:
        xor eax, eax
ar_LBB59_9:
        mov rcx, qword[rbp - 48]
        test rcx, rcx
        je ar_LBB59_11
        cmp rax, qword[rcx + 48]
        jbe ar_LBB59_17
ar_LBB59_11:
        mov qword[r13], rax
ar_LBB59_12:
        mov r14, qword[rbp - 80]
        cmp r14, 67108864
        ja ar_LBB59_20
        mov eax, 134217728
        sub eax, dword[allocated]
        cmp r14, rax
        ja ar_LBB59_20
        mov edi, r14d
        call reserve
        test rax, rax
        je ar_LBB59_20
        mov r13, rax
        mov rdi, r12
        mov rsi, rax
        mov rdx, r14
        call load_bounded
        cmp rax, r14
        jne ar_LBB59_19
        add dword[allocated], r14d
        mov rax, qword[rbp - 64]
        mov qword[rax], r13
        mov dword[r15], r14d
        push 1
        jmp ar_LBB59_18
ar_LBB59_17:
        push 2
ar_LBB59_18:
        pop rbx
        jmp ar_LBB59_20
ar_LBB59_19:
        mov rdi, r13
        call release
ar_LBB59_20:
        mov eax, ebx
        add rsp, 72
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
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
        jne ar_LBB60_3
        mov edi, 67108864
        call sparse
        mov rbx, rax
        mov qword[thin_store], rax
        test rax, rax
        je ar_LBB60_2
ar_LBB60_3:
        mov r12d, dword[thin_used]
        mov eax, 67108864
        sub eax, r12d
        cmp eax, r14d
        jae ar_LBB60_4
ar_LBB60_2:
        xor ebx, ebx
        jmp ar_LBB60_5
ar_LBB60_4:
        add rbx, r12
        mov rdi, rbx
        mov rsi, r15
        mov edx, r14d
        call copy
        add r14d, r12d
        mov dword[thin_used], r14d
ar_LBB60_5:
        mov rax, rbx
        pop rbx
        pop r12
        pop r14
        pop r15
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
        je ar_LBB61_9
        mov r15d, ecx
        mov qword[rbp - 56], r13
        mov r14, r13
        shl r14, 6
        mov qword[rbp - 48], rsi
        mov r12, rsi
        shl r12, 6
        mov qword[rbp - 72], r12
        xor r13d, r13d
ar_LBB61_2:
        cmp r14, r13
        je ar_LBB61_3
        cmp al, 109
        jne ar_LBB61_6
        cmp qword[rbp - 72], r13
        je ar_LBB61_15
ar_LBB61_6:
        lea rcx, [members]
        mov rdi, qword[r13 + rcx]
        mov rsi, qword[rbp - 64]
        mov r12d, eax
        call matches
        test eax, eax
        mov eax, r12d
        jne ar_LBB61_7
ar_LBB61_15:
        inc r15d
        add r13, 64
        jmp ar_LBB61_2
ar_LBB61_3:
        mov r13, qword[rbp - 56]
        jmp ar_LBB61_8
ar_LBB61_7:
        mov r13d, r15d
ar_LBB61_8:
        mov rsi, qword[rbp - 48]
ar_LBB61_9:
        cmp ebx, r13d
        sbb r13d, 0
        cmp r13d, ebx
        je ar_LBB61_14
        shl rsi, 6
        lea r15, [members]
        add rsi, r15
        lea rdi, [rbp - 136]
        push 64
        pop r14
        mov edx, r14d
        call copy
ar_LBB61_11:
        cmp ebx, r13d
        je ar_LBB61_13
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
        jmp ar_LBB61_11
ar_LBB61_13:
        mov eax, r13d
        shl rax, 6
        add r15, rax
        lea rsi, [rbp - 136]
        push 64
        pop rdx
        mov rdi, r15
        call copy
ar_LBB61_14:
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
        je ar_LBB62_17
        test r14, r14
        je ar_LBB62_2
        lea r15, [new_ref.parent]
        xor ebx, ebx
        mov rdi, r14
        xor esi, esi
        mov rdx, r15
        call absolute_path
        test eax, eax
        jne ar_LBB62_4
        jmp ar_LBB62_17
ar_LBB62_2:
        xor r15d, r15d
ar_LBB62_4:
        lea rdx, [new_ref.file]
        mov rdi, r12
        mov rsi, r15
        call absolute_path
        test eax, eax
        je ar_LBB62_5
        lea r15, [new_ref.dest]
        lea r14, [new_ref.file]
        mov rdi, r15
        mov rsi, r14
        call folded
        xor ebx, ebx
        test eax, eax
        jne ar_LBB62_17
        cmp byte[r12], 47
        je ar_LBB62_15
        push 1
        pop r13
        push 2
        pop rax
        lea r14, [new_ref.file]
ar_LBB62_9:
        lea edx, [rax - 1]
        mov cl, byte[rdx + r14]
        test cl, cl
        je ar_LBB62_11
        cmp cl, byte[rdx + r15]
        jne ar_LBB62_11
        cmp cl, 47
        cmove r13d, eax
        inc eax
        jmp ar_LBB62_9
ar_LBB62_11:
        xor ebx, ebx
        mov r12d, r13d
ar_LBB62_12:
        mov eax, r12d
        movzx eax, byte[rax + r15]
        cmp eax, 47
        je ar_LBB62_18
        test eax, eax
        jne ar_LBB62_20
        jmp ar_LBB62_14
ar_LBB62_18:
        cmp ebx, 252
        ja ar_LBB62_5
        mov eax, ebx
        lea rdi, [rax + rbp]
        add rdi, -304
        lea rsi, [ar_L_str_111]
        push 3
        pop rdx
        call copy
        add ebx, 3
ar_LBB62_20:
        inc r12d
        jmp ar_LBB62_12
ar_LBB62_14:
        mov eax, r13d
        add r14, rax
ar_LBB62_15:
        mov rdi, r14
        call length
        lea r15d, [rax + rbx]
        cmp r15d, 255
        jbe ar_LBB62_16
ar_LBB62_5:
        xor ebx, ebx
ar_LBB62_17:
        mov rax, rbx
        add rsp, 264
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ar_LBB62_16:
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
        jmp ar_LBB62_17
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
        je ar_LBB63_1
        mov r12, rcx
        mov r13d, edx
        mov r14, rdi
        mov dword[rbp - 44], r8d
        mov qword[rbp - 56], r9
        mov rbx, rdi
        test edx, edx
        je ar_LBB63_7
        mov r15, rsi
        mov rdi, rsi
        call length
        lea esi, [rax + 1]
        mov rdi, r15
        call thin_keep
        mov rbx, rax
        test rax, rax
        je ar_LBB63_6
ar_LBB63_7:
        cmp byte[rbp + 16], 113
        jne ar_LBB63_12
        push -1
        pop r15
ar_LBB63_9:
        mov eax, dword[count]
        test r15d, r15d
        jns ar_LBB63_16
        cmp eax, 4096
        jne ar_LBB63_16
        lea rdi, [ar_L_str_79]
        jmp ar_LBB63_2
ar_LBB63_1:
        lea rdi, [ar_L_str_112]
ar_LBB63_2:
        xor esi, esi
        jmp ar_LBB63_3
ar_LBB63_12:
        push 1
        pop rsi
        mov rdi, rbx
        call locate
        mov r15d, eax
        cmp byte[newer_only], 1
        jne ar_LBB63_9
        test r15d, r15d
        js ar_LBB63_9
        mov eax, r15d
        shl rax, 6
        lea rcx, [members]
        mov rdx, qword[rbp - 56]
        cmp qword[rax + rcx + 48], rdx
        jb ar_LBB63_9
        mov dword[rax + rcx + 28], 1
        xor r12d, r12d
        jmp ar_LBB63_23
ar_LBB63_16:
        mov rdi, r12
        mov ecx, r15d
        test r15d, r15d
        jns ar_LBB63_18
        lea ecx, [rax + 1]
        mov dword[count], ecx
        mov ecx, eax
ar_LBB63_18:
        mov r12d, ecx
        mov esi, dword[rbp - 44]
        call thin_keep
        mov rcx, r12
        shl rcx, 6
        lea rsi, [members]
        mov qword[rcx + rsi + 8], rax
        test rax, rax
        je ar_LBB63_6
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
        je ar_LBB63_21
        mov ecx, dword[rbp + 32]
        movsx esi, byte[rbp + 16]
        call reposition
ar_LBB63_21:
        cmp dword[verbose], 0
        je ar_LBB63_23
        test r15d, r15d
        push 97
        pop rax
        push 114
        pop rdi
        cmovs edi, eax
        mov rsi, rbx
        call action
        jmp ar_LBB63_23
ar_LBB63_6:
        lea rdi, [ar_L_str_113]
        mov rsi, r14
ar_LBB63_3:
        call error
        push 1
        pop r12
ar_LBB63_23:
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
        sub rsp, 520
        mov r13, rsi
        mov r15, rdi
        call is_coff
        mov rbx, qword[r15 + 8]
        mov r14d, dword[r15 + 16]
        test eax, eax
        je ar_LBB64_21
        xor r12d, r12d
        cmp r14d, 20
        jb ar_LBB64_45
        mov qword[rbp - 96], r13
        mov rdi, r15
        call coff_machine
        mov r13d, eax
        cmp r13w, -31132
        je ar_LBB64_4
        movzx eax, r13w
        cmp eax, 332
        jne ar_LBB64_45
ar_LBB64_4:
        movzx ecx, word[rbx]
        test cx, cx
        je ar_LBB64_35
        cmp word[rbx + 16], 0
        jne ar_LBB64_45
        movzx eax, word[rbx + 18]
        test ax, 8194
        jne ar_LBB64_45
        movzx eax, word[rbx + 2]
        cmp ax, -257
        ja ar_LBB64_45
        mov word[rbp - 64], cx
        push 20
        pop r9
        lea rcx, [rbx + 12]
        lea rsi, [rbx + 8]
        movzx r8d, ax
        push 18
        pop r10
        mov dword[rbp - 88], 65534
ar_LBB64_9:
        test r8d, r8d
        je ar_LBB64_45
        mov eax, r14d
        sub eax, r9d
        xor r12d, r12d
        push 40
        pop rdi
        xor edx, edx
        div edi
        cmp r8d, eax
        ja ar_LBB64_45
        mov eax, dword[rsi]
        mov esi, dword[rcx]
        mov qword[rbp - 56], rax
        test rax, rax
        jne ar_LBB64_13
        test esi, esi
        jne ar_LBB64_45
ar_LBB64_13:
        imul ecx, r8d, 40
        add ecx, r9d
        mov rdx, qword[rbp - 56]
        test rdx, rdx
        je ar_LBB64_87
        lea eax, [r14 - 4]
        xor r12d, r12d
        cmp edx, eax
        ja ar_LBB64_45
        mov dword[rbp - 124], ecx
        cmp edx, ecx
        jb ar_LBB64_45
        mov ecx, r14d
        mov rdi, qword[rbp - 56]
        sub ecx, edi
        lea eax, [rcx - 4]
        xor r12d, r12d
        xor edx, edx
        div r10d
        cmp esi, eax
        ja ar_LBB64_45
        lea rdx, [rbx + rdi]
        mov eax, esi
        imul eax, r10d
        mov edi, dword[rax + rdx]
        cmp edi, 4
        jb ar_LBB64_45
        sub ecx, eax
        cmp edi, ecx
        ja ar_LBB64_45
        add rdx, rax
        cmp edi, 4
        mov qword[rbp - 160], rdx
        jne ar_LBB64_142
        push 4
        pop rax
        mov qword[rbp - 144], rax
        jmp ar_LBB64_88
ar_LBB64_21:
        push 1
        pop r12
        cmp r14d, 4
        jb ar_LBB64_45
        lea rsi, [ar_L_str_127]
        push 4
        pop rdx
        mov rdi, rbx
        call equal
        test eax, eax
        je ar_LBB64_45
        xor r12d, r12d
        cmp r14d, 7
        jb ar_LBB64_45
        cmp byte[rbx + 5], 1
        jne ar_LBB64_45
        cmp byte[rbx + 6], 1
        jne ar_LBB64_45
        mov cl, byte[rbx + 4]
        cmp cl, 1
        sete al
        jne ar_LBB64_66
        cmp r14d, 52
        jb ar_LBB64_45
        cmp word[rbx + 16], 1
        jne ar_LBB64_45
        cmp word[rbx + 18], 3
        jne ar_LBB64_45
        cmp dword[rbx + 20], 1
        jne ar_LBB64_45
        cmp word[rbx + 40], 52
        jne ar_LBB64_45
        cmp word[rbx + 46], 40
        jne ar_LBB64_45
        mov byte[rbp - 96], cl
        mov ecx, dword[rbx + 32]
        cmp rcx, 52
        jb ar_LBB64_45
        mov r8, rcx
        lea rdx, [rbx + 48]
        lea rdi, [rbx + 50]
        jmp ar_LBB64_75
ar_LBB64_35:
        movzx eax, word[rbx + 4]
        test ax, ax
        je ar_LBB64_44
        cmp r14d, 56
        jb ar_LBB64_45
        cmp ax, 1
        je ar_LBB64_45
        mov word[rbp - 64], cx
        lea rdi, [rbx + 12]
        lea rsi, [coff_exports.big_uuid]
        push 16
        pop rdx
        call equal
        test eax, eax
        je ar_LBB64_45
        cmp dword[rbx + 28], 0
        jne ar_LBB64_45
        cmp dword[rbx + 32], 0
        jne ar_LBB64_45
        cmp dword[rbx + 36], 0
        jne ar_LBB64_45
        cmp dword[rbx + 40], 0
        jne ar_LBB64_45
        mov r8d, dword[rbx + 44]
        lea rsi, [rbx + 48]
        lea rcx, [rbx + 52]
        push 56
        pop r9
        push 20
        pop r10
        push -2
        pop rax
        mov dword[rbp - 88], eax
        jmp ar_LBB64_9
ar_LBB64_44:
        mov eax, dword[rbx + 12]
        lea ecx, [r14 - 20]
        cmp eax, ecx
        jbe ar_LBB64_46
ar_LBB64_45:
        mov eax, r12d
        add rsp, 520
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ar_LBB64_46:
        add rax, 20
        cmp r14d, eax
        jbe ar_LBB64_52
        test r14b, 7
        jne ar_LBB64_45
        mov ecx, r14d
        sub ecx, eax
        cmp ecx, 7
        ja ar_LBB64_45
        mov rcx, rax
ar_LBB64_50:
        cmp r14, rcx
        je ar_LBB64_52
        cmp byte[rbx + rcx], 10
        lea rcx, [rcx + 1]
        je ar_LBB64_50
        jmp ar_LBB64_45
ar_LBB64_52:
        movzx edx, word[rbx + 18]
        cmp edx, 19
        ja ar_LBB64_45
        mov r13d, edx
        and r13d, 3
        cmp r13d, 3
        je ar_LBB64_45
        cmp dx, 3
        ja ar_LBB64_56
        cmp word[rbx + 16], 0
        je ar_LBB64_45
ar_LBB64_56:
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
ar_LBB64_57:
        cmp edx, ecx
        je ar_LBB64_80
        mov r9d, edi
        cmp edi, eax
        mov r8d, eax
        cmova r8d, edi
ar_LBB64_59:
        cmp r9, rsi
        jae ar_LBB64_63
        cmp byte[rbx + r9], 0
        je ar_LBB64_62
        inc r9
        jmp ar_LBB64_59
ar_LBB64_62:
        mov r8d, r9d
ar_LBB64_63:
        mov r9d, r8d
        sub r9d, edi
        je ar_LBB64_81
        cmp r8d, eax
        je ar_LBB64_81
        test edx, edx
        cmove r14d, r9d
        inc r8d
        inc edx
        mov edi, r8d
        jmp ar_LBB64_57
ar_LBB64_66:
        cmp r14d, 64
        jb ar_LBB64_45
        cmp cl, 2
        jne ar_LBB64_45
        cmp word[rbx + 16], 1
        jne ar_LBB64_45
        cmp word[rbx + 18], 62
        jne ar_LBB64_45
        cmp dword[rbx + 20], 1
        jne ar_LBB64_45
        cmp word[rbx + 52], 64
        jne ar_LBB64_45
        cmp word[rbx + 58], 64
        jne ar_LBB64_45
        mov byte[rbp - 96], cl
        mov rcx, qword[rbx + 40]
        cmp rcx, 64
        jb ar_LBB64_45
        mov r8, rcx
        lea rdx, [rbx + 60]
        lea rdi, [rbx + 62]
ar_LBB64_75:
        mov rcx, r14
        sub rcx, r8
        jb ar_LBB64_45
        cmp byte[rbp - 96], 1
        push 40
        pop rsi
        push 64
        pop r9
        cmove r9, rsi
        mov qword[rbp - 48], rcx
        mov qword[rbp - 64], r9
        cmp rcx, r9
        jb ar_LBB64_45
        xor ecx, ecx
        mov cl, al
        movzx eax, word[rdx]
        mov qword[rbp - 72], rax
        movzx eax, word[rdi]
        mov dword[rbp - 88], eax
        mov rsi, r8
        add rsi, rbx
        lea rdi, [rbp - 368]
        xor r12d, r12d
        mov qword[rbp - 80], rsi
        xor edx, edx
        mov dword[rbp - 56], ecx
        call elf_section
        cmp qword[rbp - 72], 0
        je ar_LBB64_223
        cmp word[rbp - 72], -257
        ja ar_LBB64_45
        cmp qword[rbp - 336], 0
        je ar_LBB64_224
        jmp ar_LBB64_45
ar_LBB64_80:
        mov edx, ecx
        jmp ar_LBB64_82
ar_LBB64_81:
        mov edi, r8d
ar_LBB64_82:
        xor r12d, r12d
        cmp edx, ecx
        jb ar_LBB64_45
        cmp edi, eax
        jne ar_LBB64_45
        add rbx, 20
        push 1
        pop r8
        mov rdi, qword[rbp - 96]
        mov rsi, r15
        mov rdx, rbx
        mov ecx, r14d
        call add_symbol
        test eax, eax
        je ar_LBB64_45
        push 1
        pop rax
        mov r12d, eax
        cmp r13d, 1
        je ar_LBB64_45
        mov rdi, qword[rbp - 96]
        mov rsi, r15
        mov rdx, rbx
        mov ecx, r14d
        xor r8d, r8d
        add rsp, 520
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp add_symbol
ar_LBB64_87:
        mov dword[rbp - 124], ecx
        xor eax, eax
        mov qword[rbp - 144], rax
        xor eax, eax
        mov qword[rbp - 160], rax
ar_LBB64_88:
        mov rax, qword[coff_marks]
        test rax, rax
        mov dword[rbp - 112], r8d
        mov dword[rbp - 164], r9d
        mov dword[rbp - 136], r10d
        jne ar_LBB64_90
        mov edi, 12116878
        mov r12, rsi
        call sparse
        mov rsi, r12
        mov qword[coff_marks], rax
        test rax, rax
        je ar_LBB64_273
ar_LBB64_90:
        lea edi, [r14 + 7]
        shr edi, 3
        xor ecx, ecx
        mov edx, dword[rbp - 124]
ar_LBB64_91:
        cmp rdi, rcx
        je ar_LBB64_93
        mov byte[rax + rcx], 0
        inc rcx
        jmp ar_LBB64_91
ar_LBB64_93:
        mov qword[rbp - 72], rax
        mov qword[rbp - 104], rsi
        xor r12d, r12d
        mov edi, r14d
        xor esi, esi
        call claim
        test eax, eax
        je ar_LBB64_45
        mov rax, qword[rbp - 104]
        mov edx, eax
        imul edx, dword[rbp - 136]
        add edx, dword[rbp - 144]
        mov edi, r14d
        mov rsi, qword[rbp - 56]
        call claim
        mov r11d, dword[rbp - 136]
        mov r8, qword[rbp - 104]
        test eax, eax
        mov r10, qword[rbp - 72]
        je ar_LBB64_45
        mov rdi, qword[rbp - 56]
        add rdi, rbx
        mov esi, r11d
        xor r12d, r12d
        mov qword[rbp - 56], rdi
        mov qword[rbp - 152], rsi
ar_LBB64_96:
        mov edx, r8d
        sub edx, r12d
        jbe ar_LBB64_143
        mov eax, r12d
        imul eax, r11d
        add rax, rdi
        movzx ecx, word[rbp - 64]
        test cx, cx
        mov qword[rbp - 80], r12
        je ar_LBB64_99
        movzx r9d, word[rax + 12]
        jmp ar_LBB64_100
ar_LBB64_99:
        mov r9d, dword[rax + 12]
ar_LBB64_100:
        movzx ecx, byte[rax + rsi - 1]
        xor r12d, r12d
        mov r8, rcx
        mov qword[rbp - 48], rcx
        cmp edx, ecx
        jbe ar_LBB64_45
        movzx esi, byte[rax + rsi - 2]
        mov edi, dword[rax + 8]
        mov ecx, r9d
        cmp r9d, dword[rbp - 112]
        jbe ar_LBB64_103
        cmp ecx, dword[rbp - 88]
        jb ar_LBB64_45
ar_LBB64_103:
        mov r11, qword[rbp - 80]
        mov edx, r11d
        mov qword[rbp - 240], rdx
        mov byte[r10 + rdx + 8388608], 1
        lea r8d, [r11 + 1]
        xor r9d, r9d
ar_LBB64_104:
        cmp qword[rbp - 48], r9
        je ar_LBB64_106
        lea r10d, [r8 + r9]
        mov r11, qword[rbp - 72]
        mov byte[r11 + r10 + 8388608], 0
        mov r10, qword[rbp - 72]
        inc r9
        jmp ar_LBB64_104
ar_LBB64_106:
        mov r8d, dword[rax]
        mov qword[rbp - 120], rax
        test r8d, r8d
        mov r11d, dword[rbp - 136]
        jne ar_LBB64_110
        mov r8d, dword[rax + 4]
        cmp r8, 4
        jb ar_LBB64_45
        cmp r8d, dword[rbp - 144]
        jae ar_LBB64_45
        mov edx, edi
        mov edi, r11d
        mov r9, qword[rbp - 160]
        lea r11, [r9 + r8]
        mov qword[rbp - 120], r11
        mov r8b, byte[r9 + r8]
        mov r11d, edi
        mov edi, edx
ar_LBB64_110:
        test r8b, r8b
        mov r8, qword[rbp - 104]
        je ar_LBB64_45
        cmp esi, 105
        mov r9d, dword[rbp - 112]
        jne ar_LBB64_122
        test ecx, ecx
        jne ar_LBB64_122
        test edi, edi
        jne ar_LBB64_122
        cmp dword[rbp - 48], 1
        jne ar_LBB64_45
        mov rdx, qword[rbp - 152]
        cmp dword[rax + rdx], r8d
        jae ar_LBB64_45
        mov esi, dword[rax + rdx + 4]
        add esi, -5
        cmp esi, -4
        jb ar_LBB64_45
        mov rdx, qword[rbp - 240]
        mov byte[r10 + rdx + 8388608], 2
ar_LBB64_118:
        or edi, ecx
        setne dl
        cmp ecx, dword[rbp - 88]
        je ar_LBB64_141
        test dl, dl
        je ar_LBB64_141
        mov rdx, qword[rbp - 120]
        cmp rdx, rax
        je ar_LBB64_134
        mov rdi, rdx
        call length
        mov rdx, qword[rbp - 120]
        jmp ar_LBB64_139
ar_LBB64_122:
        cmp esi, 3
        jne ar_LBB64_131
        test ecx, ecx
        je ar_LBB64_131
        cmp ecx, r9d
        ja ar_LBB64_141
        cmp byte[rbp - 48], 1
        jne ar_LBB64_141
        mov rdx, qword[rbp - 152]
        cmp byte[rax + rdx + 14], 5
        jne ar_LBB64_141
        mov rsi, qword[rbp - 152]
        movzx edx, word[rax + rsi + 12]
        cmp word[rbp - 64], 0
        jne ar_LBB64_129
        movzx eax, word[rax + rsi + 16]
        shl eax, 16
        or eax, edx
        mov edx, eax
ar_LBB64_129:
        lea eax, [rdx - 1]
        cmp eax, r9d
        jae ar_LBB64_45
        cmp edx, ecx
        jne ar_LBB64_141
        jmp ar_LBB64_45
ar_LBB64_131:
        cmp esi, 2
        je ar_LBB64_118
        cmp esi, 127
        je ar_LBB64_118
        cmp esi, 105
        je ar_LBB64_118
        jmp ar_LBB64_141
ar_LBB64_134:
        xor ecx, ecx
ar_LBB64_135:
        cmp rcx, 8
        je ar_LBB64_138
        cmp byte[rax + rcx], 0
        je ar_LBB64_140
        inc rcx
        jmp ar_LBB64_135
ar_LBB64_138:
        push 8
        pop rax
ar_LBB64_139:
        mov ecx, eax
ar_LBB64_140:
        xor r12d, r12d
        mov rdi, qword[rbp - 96]
        mov rsi, r15
        xor r8d, r8d
        call add_symbol
        test eax, eax
        mov r8, qword[rbp - 104]
        mov r10, qword[rbp - 72]
        mov r11d, dword[rbp - 136]
        je ar_LBB64_45
ar_LBB64_141:
        mov r12, qword[rbp - 80]
        mov rax, qword[rbp - 48]
        add r12d, eax
        inc r12d
        mov rdi, qword[rbp - 56]
        mov rsi, qword[rbp - 152]
        jmp ar_LBB64_96
ar_LBB64_142:
        mov qword[rbp - 144], rdi
        lea eax, [rdi - 1]
        cmp byte[rdx + rax], 0
        jne ar_LBB64_45
        jmp ar_LBB64_88
ar_LBB64_143:
        xor eax, eax
ar_LBB64_144:
        cmp rax, r8
        je ar_LBB64_153
        cmp byte[r10 + rax + 8388608], 2
        jne ar_LBB64_152
        mov ecx, eax
        mov edx, eax
ar_LBB64_147:
        mov edx, edx
        movzx esi, byte[r10 + rdx + 8388608]
        cmp esi, 2
        jne ar_LBB64_149
        mov byte[r10 + rdx + 8388608], 3
        inc edx
        imul edx, r11d
        mov edx, dword[rdi + rdx]
        jmp ar_LBB64_147
ar_LBB64_149:
        cmp esi, 1
        jne ar_LBB64_273
ar_LBB64_150:
        mov ecx, ecx
        cmp byte[r10 + rcx + 8388608], 3
        jne ar_LBB64_152
        mov byte[r10 + rcx + 8388608], 1
        inc ecx
        imul ecx, r11d
        mov ecx, dword[rdi + rcx]
        jmp ar_LBB64_150
ar_LBB64_152:
        inc rax
        jmp ar_LBB64_144
ar_LBB64_153:
        mov ecx, dword[rbp - 164]
        add rcx, rbx
        mov eax, dword[rbp - 112]
        mov qword[rbp - 112], rax
        lea rax, [rbx + 4]
        mov qword[rbp - 136], rax
        xor eax, eax
        mov qword[rbp - 56], rax
        mov qword[rbp - 48], rcx
        mov qword[rbp - 96], rcx
ar_LBB64_154:
        mov rax, qword[rbp - 56]
        cmp rax, qword[rbp - 112]
        je ar_LBB64_274
        imul rcx, qword[rbp - 56], 40
        mov rax, qword[rbp - 48]
        mov qword[rbp - 64], rcx
        mov al, byte[rax + rcx]
        test al, al
        je ar_LBB64_275
        mov rcx, qword[rbp - 48]
        mov rdx, qword[rbp - 64]
        mov r12d, dword[rcx + rdx + 36]
        mov ecx, r12d
        and ecx, 15728640
        cmp ecx, 15728640
        je ar_LBB64_275
        mov rcx, qword[rbp - 48]
        mov rdx, qword[rbp - 64]
        mov esi, dword[rcx + rdx + 16]
        mov dword[rbp - 88], esi
        mov esi, dword[rcx + rdx + 20]
        cmp al, 47
        jne ar_LBB64_166
        xor eax, eax
        push 1
        pop rcx
ar_LBB64_159:
        cmp rcx, 8
        je ar_LBB64_163
        mov rdx, qword[rbp - 96]
        movzx edx, byte[rdx + rcx]
        test edx, edx
        je ar_LBB64_163
        lea edi, [rdx - 58]
        cmp dil, -10
        jb ar_LBB64_275
        imul eax, eax, 10
        add eax, edx
        add eax, -48
        inc rcx
        jmp ar_LBB64_159
ar_LBB64_163:
        cmp eax, 4
        jb ar_LBB64_275
        cmp eax, dword[rbp - 144]
        jae ar_LBB64_275
        mov eax, eax
        mov rcx, qword[rbp - 160]
        cmp byte[rcx + rax], 0
        je ar_LBB64_275
ar_LBB64_166:
        test esi, esi
        jne ar_LBB64_168
        mov ecx, r12d
        mov eax, r12d
        and ecx, 128
        jne ar_LBB64_170
ar_LBB64_168:
        mov edi, r14d
        mov edx, dword[rbp - 88]
        call claim
        test eax, eax
        je ar_LBB64_275
        mov rax, qword[rbp - 48]
        mov rcx, qword[rbp - 64]
        mov eax, dword[rax + rcx + 36]
ar_LBB64_170:
        mov rcx, qword[rbp - 48]
        mov rdx, qword[rbp - 64]
        mov esi, dword[rcx + rdx + 24]
        movzx r15d, word[rcx + rdx + 32]
        bt eax, 24
        jb ar_LBB64_173
        mov eax, esi
        mov dword[rbp - 80], esi
        test r15d, r15d
        jne ar_LBB64_181
        xor r15d, r15d
        mov eax, esi
        mov dword[rbp - 80], esi
        jmp ar_LBB64_185
ar_LBB64_173:
        mov eax, r14d
        sub eax, esi
        setb cl
        cmp r15d, 65535
        jne ar_LBB64_275
        cmp esi, dword[rbp - 124]
        jb ar_LBB64_275
        test cl, cl
        jne ar_LBB64_275
        cmp eax, 10
        jb ar_LBB64_275
        mov r15d, dword[rbx + rsi]
        cmp r15d, 65536
        jb ar_LBB64_275
        cmp dword[rbx + rsi + 4], 0
        jne ar_LBB64_275
        cmp word[rbx + rsi + 8], 0
        jne ar_LBB64_275
        dec r15d
        lea eax, [rsi + 10]
        mov dword[rbp - 80], eax
ar_LBB64_181:
        mov eax, dword[rbp - 80]
        cmp eax, dword[rbp - 124]
        jb ar_LBB64_275
        cmp r14d, dword[rbp - 80]
        jb ar_LBB64_275
        test r12b, r12b
        setns cl
        mov eax, r14d
        sub eax, dword[rbp - 80]
        xor edx, edx
        push 10
        pop rdi
        div edi
        test r15d, r15d
        sete dl
        cmp r15d, eax
        ja ar_LBB64_275
        or dl, cl
        je ar_LBB64_275
ar_LBB64_185:
        shr r12d, 24
        and r12d, 1
        add r12d, r15d
        imul edx, r12d, 10
        mov edi, r14d
        call claim
        test eax, eax
        je ar_LBB64_275
        mov eax, dword[rbp - 80]
        add rax, rbx
        mov ecx, r15d
        imul rcx, rcx, 10
        xor edx, edx
ar_LBB64_187:
        cmp rcx, rdx
        je ar_LBB64_215
        mov r9d, edx
        and r9d, -2
        movzx edi, word[rax + r9 + 8]
        test edi, edi
        je ar_LBB64_214
        mov r8d, dword[rax + r9]
        mov esi, dword[rax + r9 + 4]
        cmp r13d, 332
        je ar_LBB64_193
        cmp di, 15
        jne ar_LBB64_193
        test rdx, rdx
        je ar_LBB64_275
        cmp word[rax + r9 - 2], 14
        je ar_LBB64_214
        jmp ar_LBB64_275
ar_LBB64_193:
        cmp r13d, 332
        jne ar_LBB64_198
        cmp edi, 20
        ja ar_LBB64_204
        mov r9d, 591366
        bt r9d, edi
        jb ar_LBB64_201
        mov r9d, 1185984
        bt r9d, edi
        jae ar_LBB64_203
        push 4
        jmp ar_LBB64_202
ar_LBB64_198:
        xor r9d, r9d
        cmp di, 16
        ja ar_LBB64_206
        push 8
        pop r9
        cmp edi, 1
        je ar_LBB64_206
        cmp edi, 10
        jne ar_LBB64_205
ar_LBB64_201:
        push 2
ar_LBB64_202:
        pop r9
ar_LBB64_206:
        mov r10d, dword[rbp - 88]
        sub r10d, r8d
        setb r8b
        test r9d, r9d
        je ar_LBB64_275
        test r8b, r8b
        jne ar_LBB64_275
        cmp r9d, r10d
        ja ar_LBB64_275
        cmp r13d, 332
        jne ar_LBB64_212
        cmp di, 20
        jne ar_LBB64_212
        cmp esi, -1
        je ar_LBB64_214
ar_LBB64_212:
        cmp esi, dword[rbp - 104]
        jae ar_LBB64_275
        mov rdi, qword[rbp - 72]
        cmp byte[rdi + rsi + 8388608], 0
        je ar_LBB64_275
ar_LBB64_214:
        add rdx, 10
        jmp ar_LBB64_187
ar_LBB64_203:
        mov r9d, 303104
        bt r9d, edi
        push 1
        pop r9
        jb ar_LBB64_206
ar_LBB64_204:
        xor r9d, r9d
        jmp ar_LBB64_206
ar_LBB64_205:
        xor r9d, r9d
        cmp edi, 12
        setne r9b
        lea r9d, [r9 + 2*r9]
        inc r9d
        jmp ar_LBB64_206
ar_LBB64_215:
        mov rax, qword[rbp - 48]
        mov rcx, qword[rbp - 64]
        movzx r12d, word[rax + rcx + 34]
        mov r15d, dword[rax + rcx + 28]
        imul edx, r12d, 6
        mov edi, r14d
        mov esi, r15d
        call claim
        test eax, eax
        je ar_LBB64_275
        add r15, qword[rbp - 136]
        imul rax, r12, 6
        xor ecx, ecx
ar_LBB64_217:
        cmp rax, rcx
        je ar_LBB64_222
        cmp word[r15 + rcx], 0
        jne ar_LBB64_221
        mov edx, dword[r15 + rcx - 4]
        cmp edx, dword[rbp - 104]
        jae ar_LBB64_275
        mov rsi, qword[rbp - 72]
        cmp byte[rsi + rdx + 8388608], 0
        je ar_LBB64_275
ar_LBB64_221:
        add rcx, 6
        jmp ar_LBB64_217
ar_LBB64_222:
        inc qword[rbp - 56]
        add qword[rbp - 96], 40
        jmp ar_LBB64_154
ar_LBB64_223:
        mov rcx, qword[rbp - 336]
        mov rax, rcx
        mov qword[rbp - 72], rcx
        cmp rcx, 65280
        jb ar_LBB64_45
ar_LBB64_224:
        xor r12d, r12d
        mov rax, qword[rbp - 48]
        xor edx, edx
        div qword[rbp - 64]
        cmp qword[rbp - 72], rax
        ja ar_LBB64_45
        cmp dword[rbp - 88], 65535
        je ar_LBB64_228
        cmp word[rbp - 88], -257
        ja ar_LBB64_45
        cmp dword[rbp - 328], 0
        je ar_LBB64_229
        jmp ar_LBB64_45
ar_LBB64_228:
        mov eax, dword[rbp - 328]
        mov dword[rbp - 88], eax
        cmp eax, 65280
        jb ar_LBB64_45
ar_LBB64_229:
        cmp dword[rbp - 364], 0
        jne ar_LBB64_45
        mov eax, dword[rbp - 88]
        cmp eax, dword[rbp - 72]
        jae ar_LBB64_45
        lea rdi, [rbp - 432]
        mov rsi, qword[rbp - 80]
        mov r12d, dword[rbp - 88]
        mov edx, r12d
        mov ecx, dword[rbp - 56]
        call elf_section
        test r12d, r12d
        je ar_LBB64_233
        xor r12d, r12d
        cmp dword[rbp - 428], 3
        jne ar_LBB64_45
ar_LBB64_233:
        xor eax, eax
        cmp byte[rbp - 96], 1
        setne al
        mov rcx, qword[rbp - 400]
        mov qword[rbp - 136], rcx
        lea rax, [8*rax + 16]
        mov qword[rbp - 112], rax
        xor eax, eax
        mov qword[rbp - 104], rax
        push 1
        pop rax
        mov dword[rbp - 64], eax
        mov dword[rbp - 120], 0
ar_LBB64_234:
        mov eax, dword[rbp - 64]
        cmp eax, dword[rbp - 72]
        je ar_LBB64_277
        lea rdi, [rbp - 228]
        mov rsi, qword[rbp - 80]
        mov edx, dword[rbp - 64]
        mov ecx, dword[rbp - 56]
        call elf_section
        mov eax, dword[rbp - 224]
        cmp eax, 8
        je ar_LBB64_238
        mov rcx, r14
        sub rcx, qword[rbp - 204]
        jb ar_LBB64_273
        cmp qword[rbp - 196], rcx
        ja ar_LBB64_273
ar_LBB64_238:
        cmp dword[rbp - 88], 0
        je ar_LBB64_240
        mov ecx, dword[rbp - 228]
        cmp qword[rbp - 136], rcx
        jbe ar_LBB64_273
ar_LBB64_240:
        cmp eax, 2
        je ar_LBB64_264
        cmp eax, 18
        je ar_LBB64_259
        cmp eax, 4
        je ar_LBB64_248
        cmp eax, 9
        je ar_LBB64_248
        cmp eax, 3
        jne ar_LBB64_272
        mov rax, qword[rbp - 196]
        test rax, rax
        je ar_LBB64_273
        mov rcx, qword[rbp - 204]
        cmp byte[rbx + rcx], 0
        jne ar_LBB64_273
        add rcx, rbx
        cmp byte[rcx + rax - 1], 0
        je ar_LBB64_272
        jmp ar_LBB64_273
ar_LBB64_248:
        xor ecx, ecx
        cmp eax, 4
        sete cl
        cmp byte[rbp - 96], 1
        lea eax, [4*rcx + 8]
        lea r12d, [8*rcx + 16]
        cmove r12d, eax
        mov ecx, dword[rbp - 188]
        cmp ecx, dword[rbp - 72]
        jae ar_LBB64_273
        mov rax, qword[rbp - 72]
        cmp dword[rbp - 184], eax
        jae ar_LBB64_273
        mov rsi, qword[rbp - 172]
        mov eax, r12d
        cmp rsi, rax
        jne ar_LBB64_273
        mov rax, qword[rbp - 196]
        mov qword[rbp - 48], rax
        xor edx, edx
        div rsi
        test rdx, rdx
        jne ar_LBB64_273
        lea rdi, [rbp - 304]
        mov rsi, qword[rbp - 80]
        mov edx, ecx
        mov ecx, dword[rbp - 56]
        call elf_section
        cmp dword[rbp - 300], 2
        jne ar_LBB64_273
        mov rax, qword[rbp - 272]
        xor ecx, ecx
        xor edx, edx
        div qword[rbp - 112]
        mov rdx, qword[rbp - 204]
        add rdx, rbx
ar_LBB64_254:
        mov ecx, ecx
        cmp qword[rbp - 48], rcx
        jbe ar_LBB64_272
        cmp byte[rbp - 96], 1
        jne ar_LBB64_257
        mov esi, dword[rdx + rcx + 4]
        shr esi, 8
        jmp ar_LBB64_258
ar_LBB64_257:
        mov esi, dword[rdx + rcx + 12]
ar_LBB64_258:
        mov esi, esi
        add ecx, r12d
        cmp rax, rsi
        ja ar_LBB64_254
        jmp ar_LBB64_273
ar_LBB64_259:
        cmp dword[rbp - 104], 0
        jne ar_LBB64_273
        cmp qword[rbp - 220], 0
        jne ar_LBB64_273
        cmp dword[rbp - 184], 0
        jne ar_LBB64_273
        cmp qword[rbp - 172], 4
        jne ar_LBB64_273
        test byte[rbp - 204], 3
        mov eax, dword[rbp - 64]
        mov qword[rbp - 104], rax
        je ar_LBB64_272
        jmp ar_LBB64_273
ar_LBB64_264:
        cmp dword[rbp - 120], 0
        jne ar_LBB64_273
        mov edx, dword[rbp - 188]
        test edx, edx
        je ar_LBB64_273
        cmp edx, dword[rbp - 72]
        jae ar_LBB64_273
        lea rdi, [rbp - 496]
        mov rsi, qword[rbp - 80]
        mov ecx, dword[rbp - 56]
        call elf_section
        cmp dword[rbp - 492], 3
        jne ar_LBB64_273
        mov rax, qword[rbp - 196]
        test rax, rax
        je ar_LBB64_273
        mov rcx, qword[rbp - 112]
        cmp qword[rbp - 172], rcx
        jne ar_LBB64_273
        xor edx, edx
        div qword[rbp - 112]
        test rdx, rdx
        jne ar_LBB64_273
        mov ecx, dword[rbp - 184]
        mov edx, dword[rbp - 64]
        mov dword[rbp - 120], edx
        cmp rax, rcx
        jb ar_LBB64_273
ar_LBB64_272:
        inc dword[rbp - 64]
        jmp ar_LBB64_234
ar_LBB64_273:
        xor r12d, r12d
        jmp ar_LBB64_45
ar_LBB64_274:
        mov rax, qword[rbp - 112]
        mov qword[rbp - 56], rax
ar_LBB64_275:
        xor r12d, r12d
        mov rax, qword[rbp - 56]
        cmp rax, qword[rbp - 112]
ar_LBB64_276:
        setae r12b
        jmp ar_LBB64_45
ar_LBB64_277:
        cmp dword[rbp - 120], 0
        je ar_LBB64_306
        lea rdi, [rbp - 228]
        mov r14, qword[rbp - 80]
        mov rsi, r14
        mov edx, dword[rbp - 120]
        mov r12d, dword[rbp - 56]
        mov ecx, r12d
        call elf_section
        lea rdi, [rbp - 304]
        mov rsi, r14
        mov r14, qword[rbp - 104]
        mov edx, r14d
        mov ecx, r12d
        call elf_section
        lea rax, [rbp - 228]
        mov rax, qword[rax + 32]
        xor r12d, r12d
        xor edx, edx
        div qword[rbp - 112]
        mov qword[rbp - 48], rax
        test r14d, r14d
        je ar_LBB64_281
        mov eax, dword[rbp - 120]
        cmp dword[rbp - 264], eax
        jne ar_LBB64_45
        mov rax, qword[rbp - 48]
        lea eax, [4*rax]
        cmp qword[rbp - 272], rax
        jne ar_LBB64_45
ar_LBB64_281:
        mov edx, dword[rbp - 188]
        lea r14, [rbp - 560]
        mov rdi, r14
        mov rsi, qword[rbp - 80]
        mov ecx, dword[rbp - 56]
        call elf_section
        mov r12, qword[rbp - 204]
        add r12, rbx
        mov rax, qword[rbp - 280]
        add rax, rbx
        mov qword[rbp - 56], rax
        mov rax, qword[r14 + 32]
        mov qword[rbp - 88], rax
        add rbx, qword[r14 + 24]
        mov eax, dword[rbp - 48]
        mov qword[rbp - 64], rax
        xor eax, eax
        mov qword[rbp - 48], rax
ar_LBB64_282:
        mov rax, qword[rbp - 48]
        cmp rax, qword[rbp - 64]
        je ar_LBB64_307
        cmp byte[rbp - 96], 1
        jne ar_LBB64_285
        mov rcx, qword[rbp - 48]
        shl rcx, 4
        lea rsi, [r12 + rcx]
        lea rax, [r12 + rcx]
        add rax, 12
        add rcx, r12
        add rcx, 14
        jmp ar_LBB64_286
ar_LBB64_285:
        imul rcx, qword[rbp - 48], 24
        lea rsi, [r12 + rcx]
        lea rax, [r12 + rcx]
        add rax, 4
        add rcx, r12
        add rcx, 6
ar_LBB64_286:
        cmp dword[rbp - 104], 0
        je ar_LBB64_288
        mov rdx, qword[rbp - 48]
        lea edx, [4*rdx]
        mov rdi, qword[rbp - 56]
        mov edx, dword[rdi + rdx]
        jmp ar_LBB64_289
ar_LBB64_288:
        xor edx, edx
ar_LBB64_289:
        mov r14d, dword[rsi]
        cmp qword[rbp - 88], r14
        jbe ar_LBB64_307
        movzx eax, byte[rax]
        movzx ecx, word[rcx]
        cmp qword[rbp - 48], 0
        jne ar_LBB64_292
        test cx, cx
        jne ar_LBB64_307
ar_LBB64_292:
        cmp ecx, 65535
        je ar_LBB64_297
        test edx, edx
        jne ar_LBB64_307
        lea edx, [rcx + 13]
        cmp dx, -3
        ja ar_LBB64_299
        cmp cx, -257
        ja ar_LBB64_307
        cmp ecx, dword[rbp - 72]
        jb ar_LBB64_299
        jmp ar_LBB64_307
ar_LBB64_297:
        cmp edx, 65280
        jb ar_LBB64_307
        cmp edx, dword[rbp - 72]
        jae ar_LBB64_307
ar_LBB64_299:
        test ecx, ecx
        je ar_LBB64_305
        test r14d, r14d
        je ar_LBB64_305
        mov ecx, eax
        shr ecx, 4
        lea edx, [rcx - 3]
        cmp edx, -2
        setb dl
        cmp ecx, 10
        setne cl
        test cl, dl
        jne ar_LBB64_305
        and eax, 15
        add eax, -3
        cmp eax, 2
        jb ar_LBB64_305
        cmp byte[rbx + r14], 0
        je ar_LBB64_305
        add r14, rbx
        mov rdi, r14
        call length
        mov rdi, r13
        mov rsi, r15
        mov rdx, r14
        mov ecx, eax
        xor r8d, r8d
        call add_symbol
        test eax, eax
        je ar_LBB64_307
ar_LBB64_305:
        inc qword[rbp - 48]
        jmp ar_LBB64_282
ar_LBB64_306:
        xor r12d, r12d
        cmp dword[rbp - 104], 0
        sete r12b
        jmp ar_LBB64_45
ar_LBB64_307:
        xor r12d, r12d
        mov rax, qword[rbp - 48]
        cmp rax, qword[rbp - 64]
        jmp ar_LBB64_276
coff_machine:
        mov ecx, dword[rdi + 16]
        cmp ecx, 2
        jae ar_LBB65_3
        xor ecx, ecx
        jmp ar_LBB65_2
ar_LBB65_3:
        push rbp
        mov rbp, rsp
        mov rax, qword[rdi + 8]
        cmp ecx, 8
        jb ar_LBB65_6
        mov ecx, dword[rax]
        cmp ecx, -65536
        jne ar_LBB65_7
        add rax, 6
ar_LBB65_6:
        movzx ecx, word[rax]
ar_LBB65_7:
        pop rbp
ar_LBB65_2:
        movzx eax, cx
        ret
is_coff:
        mov ecx, dword[rdi + 16]
        xor eax, eax
        cmp ecx, 2
        jb ar_LBB66_6
        push rbp
        mov rbp, rsp
        mov rdx, qword[rdi + 8]
        movzx esi, word[rdx]
        push 1
        pop rax
        cmp esi, 332
        je ar_LBB66_5
        cmp esi, 34404
        je ar_LBB66_5
        mov eax, 0
        cmp ecx, 4
        jb ar_LBB66_5
        xor eax, eax
        cmp dword[rdx], -65536
        sete al
ar_LBB66_5:
        pop rbp
ar_LBB66_6:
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
        ja ar_LBB67_6
        mov r14d, esi
        mov r15, rdi
        call base
        cmp rax, r15
        jne ar_LBB67_6
        cmp r14d, 2
        jne ar_LBB67_5
        cmp byte[r15], 35
        jne ar_LBB67_5
        cmp byte[r15 + 1], 49
        je ar_LBB67_6
ar_LBB67_5:
        mov rdi, r15
        mov esi, r14d
        xor edx, edx
        call bsd_index
        xor ebx, ebx
        test eax, eax
        setne bl
ar_LBB67_6:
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
        lea rsi, [ar_L_str_128]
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
ar_LBB70_1:
        cmp rax, r14
        jae ar_LBB70_2
        lea ecx, [rax + 60]
        mov byte[rbx + rcx], 0
        inc rax
        jmp ar_LBB70_1
ar_LBB70_2:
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
        je ar_LBB71_4
        cmp dword[ar_format+20], 0
        jne ar_LBB71_4
        mov dword[rdi], edx
        cmp esi, 8
        jne ar_LBB71_7
        and dword[rdi + 4], 0
        jmp ar_LBB71_7
ar_LBB71_4:
        cmp esi, 8
        jne ar_LBB71_6
        and dword[rdi], 0
ar_LBB71_6:
        mov eax, esi
        bswap edx
        mov dword[rdi + rax - 4], edx
ar_LBB71_7:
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
ar_LBB72_1:
        cmp rax, 58
        je ar_LBB72_2
        mov byte[r14 + rax], 32
        inc rax
        jmp ar_LBB72_1
ar_LBB72_2:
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
        lea rsi, [ar_L_str_129]
        push 6
        pop rdx
        call copy
        lea rdi, [r14 + 48]
        mov esi, ebx
        call decimal
        mov word[r14 + 58], 2656
        test bl, 1
        je ar_LBB72_4
        add ebx, 60
        mov byte[r14 + rbx], 10
ar_LBB72_4:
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
        je ar_LBB73_2
        mov r14, rsi
        mov rbx, rdi
        add rdi, 16
        mov rsi, qword[rsi + 48]
        call decimal
        mov rsi, qword[r14 + 56]
        test rsi, rsi
        je ar_LBB73_2
        add rbx, 28
        push 20
        pop rdx
        mov rdi, rbx
        pop rbx
        pop r14
        pop rbp
        jmp copy
ar_LBB73_2:
        pop rbx
        pop r14
        pop rbp
        ret
elf_section:
        push rbp
        mov rbp, rsp
        mov rax, rdi
        mov edx, edx
        test ecx, ecx
        je ar_LBB74_1
        imul rcx, rdx, 40
        mov rdx, qword[rsi + rcx]
        mov qword[rax], rdx
        movsd xmm0, qword[rsi + rcx + 8]
        xorps xmm1, xmm1
        unpcklps xmm0, xmm1
        movups dqword[rax + 8], xmm0
        movsd xmm0, qword[rsi + rcx + 16]
        unpcklps xmm0, xmm1
        movups dqword[rax + 24], xmm0
        mov rdx, qword[rsi + rcx + 24]
        mov qword[rax + 40], rdx
        movsd xmm0, qword[rsi + rcx + 32]
        unpcklps xmm0, xmm1
        movups dqword[rax + 48], xmm0
        pop rbp
        ret
ar_LBB74_1:
        shl rdx, 6
        movups xmm0, dqword[rsi + rdx]
        movups xmm1, dqword[rsi + rdx + 16]
        movups xmm2, dqword[rsi + rdx + 32]
        movups xmm3, dqword[rsi + rdx + 48]
        movups dqword[rax + 48], xmm3
        movups dqword[rax + 32], xmm2
        movups dqword[rax + 16], xmm1
        movups dqword[rax], xmm0
        pop rbp
        ret
        align 16
ar_LCPI75_0:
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
        je ar_LBB75_9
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
        ja ar_LBB75_9
        lea r12d, [r14 + rbx]
        inc r12d
        mov r13, qword[r15 + 8]
        test r13, r13
        mov rbx, r15
        je ar_LBB75_8
        xor eax, eax
        mov cl, byte[rbp - 41]
        mov al, cl
        lea r15d, [4*rax + 4]
        mov eax, dword[rbx]
        mov rcx, qword[rbp - 56]
        imul eax, ecx
        add r13, rax
        cmp dword[ar_format], 0
        je ar_LBB75_5
        mov edx, dword[rbx + 4]
        mov rdi, r13
        mov esi, r15d
        call store_word
        mov rcx, qword[rbp - 56]
ar_LBB75_5:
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
        je ar_LBB75_7
        lea rsi, [add_symbol.prefix]
        push 6
        pop rdx
        mov rdi, r15
        call copy
        add r15, 6
ar_LBB75_7:
        mov rdi, r15
        mov rsi, qword[rbp - 64]
        mov edx, r14d
        call copy
        mov eax, r14d
        mov byte[r15 + rax], 0
ar_LBB75_8:
        movq xmm0, qword[rbx]
        movd xmm1, r12d
        movdqa xmm2, dqword[ar_LCPI75_0]
        punpckldq xmm2, xmm1
        paddd xmm2, xmm0
        movq qword[rbx], xmm2
        push 1
        pop r13
ar_LBB75_9:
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
        je ar_LBB76_3
        sub edi, esi
        jb ar_LBB76_2
        cmp edi, edx
        jb ar_LBB76_2
        push rbp
        mov rbp, rsp
        push rbx
        mov r9, qword[coff_marks]
        push 8
        pop r10
        push -1
        pop r11
ar_LBB76_6:
        test edx, edx
        je ar_LBB76_9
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
        jne ar_LBB76_8
        or bl, r8b
        mov byte[r9 + rcx], bl
        add esi, edi
        sub edx, edi
        jmp ar_LBB76_6
ar_LBB76_2:
        xor eax, eax
ar_LBB76_3:
        ret
ar_LBB76_8:
        xor eax, eax
ar_LBB76_9:
        pop rbx
        pop rbp
        ret
ar_L_str:
        db 45,45,104,101,108,112,0
ar_L_str_1:
        db 45,45,118,101,114,115,105,111,110,0
ar_L_str_2:
        db 75,111,108,105,98,114,105,79,83,54,52,32,97,114,32,40,105,51,56,54,32,69,76,70,51,50,44,32,120,56,54,45,54,52,32,69,76,70,54,52,44,32,105,51,56,54,32,97,110,100,32,65,77,68,54,52,32,67,79,70,70,41,13,10,0
ar_L_str_3:
        db 45,45,0
ar_L_str_4:
        db 45,45,116,104,105,110,0
ar_L_str_5:
        db 45,45,116,97,114,103,101,116,0
ar_L_str_6:
        db 45,45,116,97,114,103,101,116,61,0
ar_L_str_7:
        db 101,108,102,54,52,45,120,56,54,45,54,52,0
ar_L_str_8:
        db 112,101,45,120,56,54,45,54,52,0
ar_L_str_9:
        db 112,101,45,105,51,56,54,0
ar_L_str_10:
        db 117,32,114,101,113,117,105,114,101,115,32,114,32,119,105,116,104,111,117,116,32,68,0
ar_L_str_11:
        db 111,32,114,101,113,117,105,114,101,115,32,120,0
ar_L_str_12:
        db 60,0
ar_L_str_13:
        db 45,0
ar_L_str_14:
        db 102,32,114,101,113,117,105,114,101,115,32,97,32,114,101,103,117,108,97,114,32,71,78,85,32,97,114,99,104,105,118,101,32,119,105,116,104,111,117,116,32,80,0
ar_L_str_15:
        db 105,110,118,97,108,105,100,32,112,111,115,105,116,105,111,110,0
ar_L_str_16:
        db 105,110,118,97,108,105,100,32,111,99,99,117,114,114,101,110,99,101,0
ar_L_str_17:
        db 99,97,110,110,111,116,32,114,101,97,100,0
ar_L_str_18:
        db 105,110,118,97,108,105,100,32,97,114,99,104,105,118,101,32,111,114,32,109,105,115,115,105,110,103,32,109,101,109,98,101,114,0
ar_L_str_19:
        db 99,97,110,110,111,116,32,99,104,97,110,103,101,32,97,114,99,104,105,118,101,32,102,111,114,109,97,116,0
ar_L_str_20:
        db 102,32,114,101,113,117,105,114,101,115,32,97,32,114,101,103,117,108,97,114,32,71,78,85,32,97,114,99,104,105,118,101,0
ar_L_str_21:
        db 102,32,99,97,110,110,111,116,32,115,104,111,114,116,101,110,32,115,116,111,114,101,100,32,112,97,116,104,115,0
ar_L_str_22:
        db 99,97,110,110,111,116,32,101,120,116,114,97,99,116,32,102,114,111,109,32,97,32,116,104,105,110,32,97,114,99,104,105,118,101,0
ar_L_str_23:
        db 99,97,110,110,111,116,32,111,112,101,110,0
ar_L_str_24:
        db 97,114,58,32,99,114,101,97,116,105,110,103,32,0
ar_L_str_25:
        db 13,10,0
ar_L_str_26:
        db 85,115,97,103,101,58,32,114,97,110,108,105,98,32,91,45,68,85,116,93,32,91,64,102,105,108,101,93,32,91,45,45,93,32,97,114,99,104,105,118,101,46,46,46,13,10,32,71,101,110,101,114,97,116,101,32,97,110,32,97,114,99,104,105,118,101,32,105,110,100,101,120,46,32,45,116,32,99,104,97,110,103,101,115,32,111,110,108,121,32,105,116,115,32,116,105,109,101,115,116,97,109,112,46,13,10,32,45,68,32,122,101,114,111,32,116,105,109,101,115,116,97,109,112,32,40,100,101,102,97,117,108,116,41,32,32,32,45,85,32,99,117,114,114,101,110,116,32,116,105,109,101,13,10,32,45,104,44,32,45,72,44,32,45,45,104,101,108,112,32,32,32,45,118,44,32,45,86,44,32,45,45,118,101,114,115,105,111,110,13,10,0
ar_L_str_27:
        db 85,115,97,103,101,58,32,97,114,32,91,45,93,111,112,91,97,98,105,102,78,80,99,115,83,118,68,85,84,117,111,93,32,91,112,111,115,124,99,111,117,110,116,93,32,97,114,99,104,105,118,101,32,91,102,105,108,101,115,46,46,46,93,13,10,32,114,32,114,101,112,108,97,99,101,32,32,113,32,97,112,112,101,110,100,32,32,109,32,109,111,118,101,32,32,100,32,100,101,108,101,116,101,32,32,116,32,108,105,115,116,32,32,120,32,101,120,116,114,97,99,116,32,32,112,32,112,114,105,110,116,13,10,32,114,47,109,58,32,97,32,97,102,116,101,114,32,112,111,115,44,32,98,47,105,32,98,101,102,111,114,101,32,112,111,115,32,32,32,100,47,120,58,32,78,32,105,110,115,116,97,110,99,101,32,99,111,117,110,116,13,10,32,115,32,105,110,100,101,120,32,32,83,32,111,109,105,116,32,105,110,100,101,120,32,32,99,32,113,117,105,101,116,32,99,114,101,97,116,101,32,32,118,32,118,101,114,98,111,115,101,32,32,68,32,100,101,116,101,114,109,105,110,105,115,116,105,99,13,10,32,85,32,115,116,111,114,101,32,100,97,116,101,115,32,32,32,114,117,32,114,101,112,108,97,99,101,32,111,110,108,121,32,110,101,119,101,114,32,102,105,108,101,115,32,32,32,120,111,32,114,101,115,116,111,114,101,32,100,97,116,101,115,13,10,32,84,32,111,114,32,45,45,116,104,105,110,58,32,101,120,116,101,114,110,97,108,32,109,101,109,98,101,114,115,32,32,32,80,58,32,115,116,111,114,101,32,97,110,100,32,109,97,116,99,104,32,102,117,108,108,32,112,97,116,104,115,13,10,32,102,58,32,116,114,97,100,105,116,105,111,110,97,108,32,83,121,115,116,101,109,32,86,32,109,101,109,98,101,114,32,110,97,109,101,115,32,40,102,105,114,115,116,32,49,53,32,98,121,116,101,115,41,13,10,32,45,45,116,97,114,103,101,116,61,101,108,102,54,52,45,120,56,54,45,54,52,58,32,71,78,85,32,97,114,99,104,105,118,101,32,102,111,114,32,116,104,101,32,110,97,116,105,118,101,32,116,111,111,108,99,104,97,105,110,13,10,32,45,45,116,97,114,103,101,116,61,112,101,45,105,51,56,54,32,111,114,32,112,101,45,120,56,54,45,54,52,58,32,119,114,105,116,101,32,87,105,110,100,111,119,115,32,108,105,110,107,101,114,32,109,101,109,98,101,114,115,32,119,105,116,104,32,114,44,32,113,32,111,114,32,115,13,10,32,64,102,105,108,101,58,32,114,101,97,100,32,97,114,103,117,109,101,110,116,115,32,102,114,111,109,32,97,32,114,101,115,112,111,110,115,101,32,102,105,108,101,13,10,32,97,114,32,45,77,32,91,115,99,114,105,112,116,93,32,32,32,77,82,73,32,108,105,98,114,97,114,105,97,110,32,99,111,109,109,97,110,100,115,32,102,114,111,109,32,97,32,102,105,108,101,32,111,114,32,115,116,100,105,110,13,10,0
ar_L_str_28:
        db 116,111,111,32,109,97,110,121,32,114,101,115,112,111,110,115,101,32,102,105,108,101,115,0
ar_L_str_29:
        db 114,101,99,117,114,115,105,118,101,32,114,101,115,112,111,110,115,101,32,102,105,108,101,0
ar_L_str_30:
        db 111,117,116,32,111,102,32,109,101,109,111,114,121,0
ar_L_str_31:
        db 117,110,114,101,97,100,97,98,108,101,32,111,114,32,111,118,101,114,115,105,122,101,100,32,114,101,115,112,111,110,115,101,32,102,105,108,101,0
ar_L_str_32:
        db 78,85,76,32,105,110,32,114,101,115,112,111,110,115,101,32,102,105,108,101,0
ar_L_str_33:
        db 100,97,110,103,108,105,110,103,32,114,101,115,112,111,110,115,101,32,101,115,99,97,112,101,0
ar_L_str_34:
        db 105,110,118,97,108,105,100,32,114,101,115,112,111,110,115,101,32,97,114,103,117,109,101,110,116,0
ar_L_str_35:
        db 116,111,111,32,109,97,110,121,32,97,114,103,117,109,101,110,116,115,0
ar_L_str_36:
        db 45,86,0
ar_L_str_37:
        db 75,111,108,105,98,114,105,79,83,54,52,32,114,97,110,108,105,98,32,40,105,51,56,54,32,69,76,70,51,50,44,32,120,56,54,45,54,52,32,69,76,70,54,52,44,32,105,51,56,54,32,97,110,100,32,65,77,68,54,52,32,67,79,70,70,41,13,10,0
ar_L_str_38:
        db 105,110,118,97,108,105,100,32,97,114,99,104,105,118,101,0
ar_L_str_39:
        db 110,111,32,97,114,99,104,105,118,101,32,109,97,112,32,116,111,32,117,112,100,97,116,101,0
ar_L_str_40:
        db 99,97,110,110,111,116,32,114,101,97,100,32,99,108,111,99,107,0
ar_L_str_41:
        db 99,97,110,110,111,116,32,99,111,109,109,105,116,32,97,114,99,104,105,118,101,0
thin_magic:
        db 33,60,116,104,105,110,62,10,0
magic:
        db 33,60,97,114,99,104,62,10,0
ar_L_str_42:
        db 47,83,89,77,54,52,47,0
ar_L_str_43:
        db 95,95,46,83,89,77,68,69,70,95,54,52,32,83,79,82,84,69,68,0
ar_L_str_44:
        db 95,95,46,83,89,77,68,69,70,95,54,52,0
ar_L_str_45:
        db 95,95,46,83,89,77,68,69,70,32,83,79,82,84,69,68,0
ar_L_str_46:
        db 95,95,46,83,89,77,68,69,70,0
month_days.days:
        db 31,28,31,30,31,30,31,31,30,31,30,31
ar_L_str_47:
        db 114,97,110,108,105,98,58,32,0
ar_L_str_48:
        db 97,114,58,32,0
ar_L_str_49:
        db 58,32,0
ar_L_str_50:
        db 99,97,110,110,111,116,32,114,101,97,100,32,115,99,114,105,112,116,0
ar_L_str_51:
        db 65,82,32,62,0
ar_L_str_52:
        db 99,111,110,115,111,108,101,32,114,101,97,100,32,102,97,105,108,101,100,0
ar_L_str_53:
        db 8,32,8,0
ar_L_str_54:
        db 105,110,118,97,108,105,100,32,77,82,73,32,99,104,97,114,97,99,116,101,114,0
ar_L_str_55:
        db 77,82,73,32,108,105,110,101,32,116,111,111,32,108,111,110,103,0
ar_L_str_56:
        db 117,110,102,105,110,105,115,104,101,100,32,77,82,73,32,99,111,110,116,105,110,117,97,116,105,111,110,0
ar_L_str_57:
        db 97,114,58,32,77,82,73,32,108,105,110,101,32,0
ar_L_str_58:
        db 32,32,32,62,0
ar_L_str_59:
        db 105,110,118,97,108,105,100,32,77,82,73,32,115,121,110,116,97,120,0
ar_L_str_60:
        db 69,78,68,0
ar_L_str_61:
        db 86,69,82,66,79,83,69,0
ar_L_str_62:
        db 68,73,82,69,67,84,79,82,89,0
ar_L_str_63:
        db 65,68,68,76,73,66,0
ar_L_str_64:
        db 110,111,32,111,112,101,110,32,97,114,99,104,105,118,101,0
mri_left:
        db 40,0
mri_right:
        db 41,0
ar_L_str_65:
        db 67,82,69,65,84,69,0
ar_L_str_66:
        db 79,80,69,78,0
ar_L_str_67:
        db 67,76,69,65,82,0
ar_L_str_68:
        db 83,65,86,69,0
ar_L_str_69:
        db 76,73,83,84,0
ar_L_str_70:
        db 67,117,114,114,101,110,116,32,111,112,101,110,32,97,114,99,104,105,118,101,32,105,115,32,0
ar_L_str_71:
        db 69,88,84,82,65,67,84,0
ar_L_str_72:
        db 110,111,32,115,117,99,104,32,109,101,109,98,101,114,0
ar_L_str_73:
        db 82,69,80,76,65,67,69,0
ar_L_str_74:
        db 68,69,76,69,84,69,0
ar_L_str_75:
        db 65,68,68,77,79,68,0
ar_L_str_76:
        db 117,110,115,97,102,101,32,100,105,114,101,99,116,111,114,121,32,111,117,116,112,117,116,0
ar_L_str_77:
        db 119,111,117,108,100,32,111,118,101,114,119,114,105,116,101,32,116,104,105,110,32,109,101,109,98,101,114,0
ar_L_str_78:
        db 99,97,110,110,111,116,32,119,114,105,116,101,32,100,105,114,101,99,116,111,114,121,0
ar_L_str_79:
        db 116,111,111,32,109,97,110,121,32,109,101,109,98,101,114,115,0
ar_L_str_80:
        db 99,97,110,110,111,116,32,115,116,97,103,101,32,109,101,109,98,101,114,0
ar_L_str_81:
        db 119,111,117,108,100,32,114,101,112,108,97,99,101,32,115,99,114,105,112,116,0
ar_L_str_82:
        db 105,110,118,97,108,105,100,32,97,114,99,104,105,118,101,32,110,97,109,101,0
ar_L_str_83:
        db 99,97,110,110,111,116,32,99,114,101,97,116,101,0
ar_L_str_84:
        db 99,111,110,115,111,108,101,32,119,114,105,116,101,32,102,97,105,108,101,100,0
ar_L_str_85:
        db 100,105,114,101,99,116,111,114,121,32,116,111,111,32,108,97,114,103,101,0
ar_L_str_86:
        db 100,97,116,101,32,111,117,116,115,105,100,101,32,70,65,84,32,114,97,110,103,101,0
ar_L_str_87:
        db 119,111,117,108,100,32,114,101,112,108,97,99,101,32,97,114,99,104,105,118,101,0
ar_L_str_88:
        db 119,111,117,108,100,32,114,101,112,108,97,99,101,32,114,101,115,112,111,110,115,101,32,102,105,108,101,0
ar_L_str_89:
        db 117,110,115,97,102,101,32,101,120,116,114,97,99,116,105,111,110,0
ar_L_str_90:
        db 99,111,110,102,108,105,99,116,105,110,103,32,111,117,116,112,117,116,115,0
ar_L_str_91:
        db 99,97,110,110,111,116,32,101,120,116,114,97,99,116,0
ar_L_str_92:
        db 99,97,110,110,111,116,32,115,101,116,32,101,120,116,114,97,99,116,101,100,32,100,97,116,101,0
ar_L_str_93:
        db 47,0
ar_L_str_94:
        db 48,58,47,0
ar_L_str_95:
        db 114,100,0
ar_L_str_96:
        db 107,0
ar_L_str_97:
        db 107,111,108,105,98,114,105,111,115,0
ar_L_str_98:
        db 104,100,0
ar_L_str_99:
        db 115,100,0
ar_L_str_100:
        db 118,98,108,107,0
ar_L_str_101:
        db 110,118,109,101,0
ar_L_str_102:
        db 109,109,99,0
ar_L_str_103:
        db 117,115,98,104,100,0
ar_L_str_104:
        db 116,109,112,0
ar_L_str_105:
        db 118,100,0
ar_L_str_106:
        db 99,100,0
ar_L_str_107:
        db 115,114,0
ar_L_str_108:
        db 105,110,118,97,108,105,100,32,105,110,112,117,116,32,110,97,109,101,0
ar_L_str_109:
        db 105,110,118,97,108,105,100,32,116,104,105,110,32,105,110,112,117,116,0
ar_L_str_110:
        db 105,110,118,97,108,105,100,32,105,110,112,117,116,32,97,114,99,104,105,118,101,0
ar_L_str_111:
        db 46,46,47,0
ar_L_str_112:
        db 105,110,118,97,108,105,100,32,116,104,105,110,32,114,101,102,101,114,101,110,99,101,0
ar_L_str_113:
        db 116,104,105,110,32,105,110,112,117,116,32,116,111,111,32,108,97,114,103,101,0
ar_L_str_114:
        db 105,110,118,97,108,105,100,32,105,51,56,54,32,67,79,70,70,32,111,98,106,101,99,116,32,111,114,32,111,118,101,114,115,105,122,101,100,32,105,110,100,101,120,0
ar_L_str_115:
        db 105,110,118,97,108,105,100,32,65,77,68,54,52,32,67,79,70,70,32,111,98,106,101,99,116,32,111,114,32,111,118,101,114,115,105,122,101,100,32,105,110,100,101,120,0
ar_L_str_116:
        db 105,110,118,97,108,105,100,32,69,76,70,51,50,32,111,98,106,101,99,116,32,111,114,32,111,118,101,114,115,105,122,101,100,32,105,110,100,101,120,0
ar_L_str_117:
        db 105,110,118,97,108,105,100,32,69,76,70,54,52,32,111,98,106,101,99,116,32,111,114,32,111,118,101,114,115,105,122,101,100,32,105,110,100,101,120,0
ar_L_str_118:
        db 105,110,118,97,108,105,100,32,116,114,97,100,105,116,105,111,110,97,108,32,109,101,109,98,101,114,32,110,97,109,101,0
ar_L_str_119:
        db 114,101,115,101,114,118,101,100,32,66,83,68,32,109,101,109,98,101,114,32,110,97,109,101,0
ar_L_str_120:
        db 97,114,99,104,105,118,101,32,116,111,111,32,108,97,114,103,101,0
ar_L_str_121:
        db 47,47,0
ar_L_str_122:
        db 99,97,110,110,111,116,32,105,110,100,101,120,0
ar_L_str_123:
        db 47,10,0
ar_L_str_124:
        db 1 dup 0
ar_L_str_125:
        db 97,114,99,104,105,118,101,32,108,97,121,111,117,116,32,101,114,114,111,114,0
ar_L_str_126:
        db 99,97,110,110,111,116,32,98,117,105,108,100,32,67,79,70,70,32,108,105,110,107,101,114,32,109,101,109,98,101,114,115,0
ar_L_str_127:
        db 127,69,76,70,0
        align 16
coff_exports.big_uuid:
        db 199,161,186,209,238,186,169,75,175,32,250,246,106,164,220,184
add_symbol.prefix:
        db 95,95,105,109,112,95,0
ar_L_str_128:
        db 35,49,47,0
ar_L_str_129:
        db 49,48,48,54,52,52,0
virtual at tool_bss
        align 4
ranlib:
        rb 4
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
        align 1
traditional_op:
        rb 1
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
        rb 36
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
        align 4
thin_used:
        rb 4
        align 8
map_time:
        rb 8
        align 4
allocated:
        rb 4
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
