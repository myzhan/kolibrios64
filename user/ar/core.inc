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
        mov r14d, dword[arg_count]
        jmp ar_LBB0_36
ar_LBB0_35:
        push -1
        pop r14
ar_LBB0_36:
        test r14d, r14d
        js ar_LBB0_437
        je ar_LBB0_62
        cmp dword[ranlib], 0
        mov ebx, r14d
        je ar_LBB0_63
        xor r14d, r14d
        push 1
        pop r13
        xor eax, eax
        mov dword[rbp - 60], 0
        mov dword[rbp - 96], 0
        xor r15d, r15d
        lea rdx, [paths]
ar_LBB0_40:
        cmp r14, rbx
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
        mov eax, r13d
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
        lea rax, [ar_L_str_28]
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
        mov ecx, r13d
ar_LBB0_54:
        inc r12
        mov dword[rbp - 96], ecx
        jmp ar_LBB0_51
ar_LBB0_55:
        test eax, eax
        je ar_LBB0_61
        cmp eax, 72
        je ar_LBB0_64
        cmp eax, 86
        je ar_LBB0_94
        cmp eax, 104
        je ar_LBB0_64
        cmp eax, 116
        jne ar_LBB0_93
        mov dword[rbp - 60], r13d
        jmp ar_LBB0_50
ar_LBB0_61:
        xor eax, eax
        jmp ar_LBB0_47
ar_LBB0_62:
        call usage
        jmp ar_LBB0_437
ar_LBB0_63:
        mov r15, qword[paths]
        lea rsi, [ar_L_str]
        mov rdi, r15
        call same
        test eax, eax
        je ar_LBB0_91
ar_LBB0_64:
        call usage
        jmp ar_LBB0_96
ar_LBB0_65:
        test r15d, r15d
        je ar_LBB0_435
        xor r14d, r14d
        test r15d, r15d
        cmovle r15d, r14d
        mov dword[real_dates], 1
        lea r12, [rbp - 208]
        xor r13d, r13d
ar_LBB0_67:
        cmp r14, r15
        je ar_LBB0_437
        mov rdi, qword[rdx + 8*r14]
        mov qword[target], rdi
        mov rsi, r12
        lea rdx, [rbp - 144]
        call snapshot
        cmp eax, 1
        jne ar_LBB0_77
        mov dword[rbp - 80], r13d
        and dword[thin_used], 0
        cmp dword[rbp - 60], 0
        je ar_LBB0_78
        mov r12, qword[rbp - 208]
        mov r13d, dword[rbp - 144]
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
        je ar_LBB0_85
        cmp dword[rbp - 96], 0
        je ar_LBB0_74
        call map_clock
        test eax, eax
        je ar_LBB0_87
ar_LBB0_74:
        lea rdi, [r12 + 24]
        mov rsi, qword[map_time]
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
        lea rdi, [ar_L_str_11]
        lea rax, [ar_L_str_15]
        cmove rdi, rax
        mov rsi, qword[target]
        call error
        push 1
        pop rbx
        jmp ar_LBB0_90
ar_LBB0_78:
        mov rdi, qword[target]
        mov r12, qword[rbp - 208]
        mov r13d, dword[rbp - 144]
        lea rax, [ar_format]
        mov qword[rsp], rax
        mov rsi, r12
        mov edx, r13d
        lea rcx, [members]
        lea r8, [names]
        lea r9, [count]
        call read_archive
        test eax, eax
        je ar_LBB0_86
        cmp dword[rbp - 96], 0
        je ar_LBB0_81
        call map_clock
        test eax, eax
        je ar_LBB0_87
ar_LBB0_81:
        push 1
        pop rdi
        xor esi, esi
        call rebuild
        mov ebx, eax
        jmp ar_LBB0_89
ar_LBB0_82:
        mov rsi, qword[target]
        lea rdi, [ar_L_str_30]
        jmp ar_LBB0_88
ar_LBB0_83:
        mov rdi, qword[target]
        xor ebx, ebx
        mov rsi, r12
        mov edx, r13d
        xor ecx, ecx
        call publish
        test eax, eax
        jne ar_LBB0_89
        mov rsi, qword[target]
        lea rdi, [ar_L_str_33]
        jmp ar_LBB0_88
ar_LBB0_85:
        mov rsi, qword[target]
        lea rdi, [ar_L_str_31]
        jmp ar_LBB0_88
ar_LBB0_86:
        mov rsi, qword[target]
        lea rdi, [ar_L_str_12]
        jmp ar_LBB0_88
ar_LBB0_87:
        mov rsi, qword[target]
        lea rdi, [ar_L_str_32]
ar_LBB0_88:
        call error
        push 1
        pop rbx
ar_LBB0_89:
        mov rdi, r12
        call release
        sub dword[allocated], r13d
        mov r13d, dword[rbp - 80]
        lea r12, [rbp - 208]
ar_LBB0_90:
        or r13d, ebx
        inc r14
        lea rdx, [paths]
        jmp ar_LBB0_67
ar_LBB0_91:
        lea rsi, [ar_L_str_1]
        mov rdi, r15
        call same
        test eax, eax
        je ar_LBB0_97
        lea rdi, [ar_L_str_2]
        jmp ar_LBB0_95
ar_LBB0_93:
        cmp eax, 118
        jne ar_LBB0_435
ar_LBB0_94:
        lea rdi, [ar_L_str_29]
ar_LBB0_95:
        call print
ar_LBB0_96:
        xor r13d, r13d
        jmp ar_LBB0_437
ar_LBB0_97:
        mov qword[rbp - 96], r15
        mov dword[rbp - 48], r14d
        mov qword[rbp - 168], rbx
        neg rbx
        push 1
        pop rax
        xor r9d, r9d
        xor ecx, ecx
        mov qword[rbp - 112], rcx
        mov dword[rbp - 132], 0
        mov dword[rbp - 100], eax
        mov dword[rbp - 60], 0
        xor eax, eax
        mov qword[rbp - 56], rax
        xor eax, eax
        mov qword[rbp - 128], rax
        mov dword[rbp - 84], 0
        mov dword[rbp - 120], 0
        xor r12d, r12d
        mov dword[rbp - 72], 0
        lea rdi, [paths]
        mov qword[rbp - 216], rbx
ar_LBB0_98:
        lea r14, [rbx + r9]
        lea rax, [8*r9]
        mov qword[rbp - 80], rax
        xor r15d, r15d
        mov ecx, r12d
ar_LBB0_99:
        mov esi, ecx
        mov rax, r14
        add rax, r15
        je ar_LBB0_146
        mov rax, r9
        mov r13, qword[rbp - 96]
        add rax, r15
        je ar_LBB0_103
        mov rax, qword[rbp - 80]
        lea rax, [rax + 8*r15]
        mov r13, qword[rdi + rax]
        cmp byte[r13], 45
        jne ar_LBB0_145
        cmp byte[r13 + 1], 0
        je ar_LBB0_145
ar_LBB0_103:
        mov ebx, esi
        mov r12, r9
        mov rdi, r13
        lea rsi, [ar_L_str_3]
        call same
        test eax, eax
        jne ar_LBB0_147
        mov rdi, r13
        lea rsi, [ar_L_str_4]
        call same
        inc r15
        push 1
        pop rcx
        test eax, eax
        lea rdi, [paths]
        mov r9, r12
        jne ar_LBB0_99
        xor eax, eax
        cmp byte[r13], 45
        sete al
        add rax, r13
        add r9, r15
        mov rcx, qword[rbp - 112]
        mov ecx, ecx
        add rcx, r15
        mov qword[rbp - 112], rcx
        mov esi, dword[rbp - 100]
        mov r8d, dword[rbp - 60]
        mov r10, qword[rbp - 128]
        mov r11d, dword[rbp - 132]
        mov r12d, ebx
        mov ebx, dword[rbp - 84]
        mov r14, qword[rbp - 56]
        mov r15d, dword[rbp - 120]
        mov r13d, dword[rbp - 72]
ar_LBB0_106:
        movzx ecx, byte[rax]
        cmp ecx, 68
        je ar_LBB0_124
        cmp ecx, 80
        je ar_LBB0_127
        cmp ecx, 83
        je ar_LBB0_121
        cmp ecx, 84
        je ar_LBB0_122
        cmp ecx, 85
        je ar_LBB0_129
        cmp ecx, 99
        je ar_LBB0_120
        cmp ecx, 111
        je ar_LBB0_123
        cmp ecx, 115
        je ar_LBB0_128
        cmp ecx, 117
        je ar_LBB0_130
        cmp ecx, 118
        je ar_LBB0_126
        test ecx, ecx
        je ar_LBB0_144
        cmp cl, 77
        jne ar_LBB0_132
        test r15d, r15d
        jne ar_LBB0_132
        push 1
        pop r15
        jmp ar_LBB0_131
ar_LBB0_120:
        push 1
        pop r11
        jmp ar_LBB0_131
ar_LBB0_121:
        xor esi, esi
        jmp ar_LBB0_131
ar_LBB0_122:
        push 1
        pop r12
        jmp ar_LBB0_131
ar_LBB0_123:
        mov byte[preserve_dates], 1
        jmp ar_LBB0_131
ar_LBB0_124:
        push -1
        jmp ar_LBB0_125
ar_LBB0_126:
        mov dword[verbose], 1
        jmp ar_LBB0_131
ar_LBB0_127:
        mov byte[full_path], 1
        jmp ar_LBB0_131
ar_LBB0_128:
        push 1
        pop r8
        jmp ar_LBB0_131
ar_LBB0_129:
        push 1
ar_LBB0_125:
        pop r13
        jmp ar_LBB0_131
ar_LBB0_130:
        mov byte[newer_only], 1
ar_LBB0_131:
        inc rax
        jmp ar_LBB0_106
ar_LBB0_132:
        cmp cl, 78
        jne ar_LBB0_135
        test ebx, ebx
        jne ar_LBB0_135
        push 1
        pop rbx
        jmp ar_LBB0_131
ar_LBB0_135:
        lea edx, [rcx - 97]
        cmp dl, 2
        jae ar_LBB0_138
        test r10b, r10b
        jne ar_LBB0_141
        mov r10d, ecx
        jmp ar_LBB0_131
ar_LBB0_138:
        cmp cl, 105
        jne ar_LBB0_141
        test r10b, r10b
        jne ar_LBB0_141
        mov r10b, 105
        jmp ar_LBB0_131
ar_LBB0_141:
        test r14b, r14b
        jne ar_LBB0_435
        mov edx, ecx
        add edx, -100
        cmp edx, 20
        ja ar_LBB0_435
        mov r14d, 1143297
        bt r14d, edx
        mov r14d, ecx
        jb ar_LBB0_131
        jmp ar_LBB0_435
ar_LBB0_144:
        mov dword[rbp - 72], r13d
        mov dword[rbp - 120], r15d
        mov qword[rbp - 56], r14
        mov dword[rbp - 84], ebx
        mov dword[rbp - 132], r11d
        mov qword[rbp - 128], r10
        mov dword[rbp - 60], r8d
        mov dword[rbp - 100], esi
        mov rbx, qword[rbp - 216]
        jmp ar_LBB0_98
ar_LBB0_145:
        add r9d, r15d
        mov r15d, dword[rbp - 48]
        jmp ar_LBB0_148
ar_LBB0_146:
        mov r15d, dword[rbp - 48]
        mov r9d, r15d
        jmp ar_LBB0_148
ar_LBB0_147:
        mov rax, qword[rbp - 112]
        lea r9d, [rax + r15]
        inc r9d
        lea rdi, [paths]
        mov r15d, dword[rbp - 48]
        mov esi, ebx
ar_LBB0_148:
        mov al, byte[newer_only]
        cmp al, 1
        mov edx, dword[rbp - 60]
        mov r8, qword[rbp - 56]
        mov ecx, dword[rbp - 72]
        jne ar_LBB0_151
        cmp r8b, 114
        jne ar_LBB0_427
        test ecx, ecx
        js ar_LBB0_427
ar_LBB0_151:
        cmp byte[preserve_dates], 1
        jne ar_LBB0_154
        cmp r8b, 120
        je ar_LBB0_154
        lea rdi, [ar_L_str_6]
        jmp ar_LBB0_428
ar_LBB0_154:
        test ecx, ecx
        setg cl
        or cl, al
        movzx eax, cl
        mov dword[real_dates], eax
        movsxd rax, r9d
        cmp dword[rbp - 120], 0
        je ar_LBB0_430
        test cl, cl
        jne ar_LBB0_435
        test r8b, r8b
        jne ar_LBB0_435
        test edx, edx
        jne ar_LBB0_435
        cmp dword[rbp - 100], 0
        je ar_LBB0_435
        cmp dword[rbp - 84], 0
        jne ar_LBB0_435
        cmp byte[rbp - 128], 0
        jne ar_LBB0_435
        cmp dword[rbp - 132], 0
        jne ar_LBB0_435
        test esi, esi
        jne ar_LBB0_435
        test byte[full_path], 1
        jne ar_LBB0_435
        cmp r9d, r15d
        jge ar_LBB0_167
        mov rbx, r9
        mov rdi, qword[rdi + 8*rax]
        lea rsi, [ar_L_str_7]
        call same
        mov r9, rbx
        test eax, eax
        je ar_LBB0_167
        inc r9d
        cmp r9d, r15d
        je ar_LBB0_435
ar_LBB0_167:
        lea eax, [r9 + 1]
        cmp eax, r15d
        jl ar_LBB0_435
        cmp r9d, r15d
        jge ar_LBB0_171
        movsxd rax, r9d
        lea rcx, [paths]
        mov rax, qword[rcx + 8*rax]
        test rax, rax
        je ar_LBB0_171
        xor ebx, ebx
        cmp byte[rax], 60
        sete bl
        add rbx, rax
        lea rsi, [ar_L_str_8]
        mov rdi, rbx
        call same
        test eax, eax
        je ar_LBB0_469
ar_LBB0_171:
        and qword[rbp - 160], 0
        and dword[rbp - 148], 0
        lea rdi, [ar_L_str_43]
        call print
ar_LBB0_172:
        mov edi, 67108864
        call sparse
        mov qword[storage], rax
        test rax, rax
        je ar_LBB0_455
        xor eax, eax
        mov qword[rbp - 96], rax
        push 1
        pop r13
        mov r12, qword[rbp - 160]
        mov rax, r12
        mov qword[rbp - 56], r12
        mov dword[rbp - 80], r13d
        xor r14d, r14d
        xor r15d, r15d
        xor esi, esi
        lea r8, [paths]
ar_LBB0_174:
        mov byte[rbp - 41], 0
        mov ebx, r15d
        test r12, r12
        je ar_LBB0_177
        xor r13d, r13d
        cmp esi, dword[rbp - 148]
        jne ar_LBB0_181
        mov dword[rbp - 60], esi
        xor eax, eax
        mov qword[rbp - 96], rax
        jmp ar_LBB0_187
ar_LBB0_177:
        mov r13d, esi
        lea rdi, [rbp - 41]
        call ar_read
        test rax, rax
        js ar_LBB0_542
        sete cl
        movzx eax, byte[rbp - 41]
        cmp eax, 26
        sete dl
        cmp eax, 4
        sete sil
        cmp eax, 8
        je ar_LBB0_240
        cmp eax, 27
        je ar_LBB0_96
        or cl, sil
        or dl, cl
        movzx ecx, dl
        lea r8, [paths]
        mov esi, r13d
        jmp ar_LBB0_182
ar_LBB0_181:
        mov eax, esi
        inc esi
        mov al, byte[r12 + rax]
        mov byte[rbp - 41], al
        xor ecx, ecx
ar_LBB0_182:
        cmp dword[rbp - 96], 0
        je ar_LBB0_184
        xor edx, edx
        mov qword[rbp - 96], rdx
        cmp al, 10
        je ar_LBB0_174
ar_LBB0_184:
        xor edx, edx
        cmp al, 13
        sete dl
        mov qword[rbp - 96], rdx
        test ecx, ecx
        sete r13b
        mov dword[rbp - 60], esi
        je ar_LBB0_255
ar_LBB0_185:
        test r12, r12
        jne ar_LBB0_187
        lea rdi, [ar_L_str_17]
        call print
        lea r8, [paths]
ar_LBB0_187:
        lea rdi, [line]
        xor eax, eax
        xor ecx, ecx
ar_LBB0_188:
        cmp rbx, rax
        je ar_LBB0_193
        movzx edx, byte[rax + rdi]
        xor esi, esi
        test ecx, ecx
        sete sil
        cmp edx, 34
        cmove ecx, esi
        test ecx, ecx
        jne ar_LBB0_192
        cmp edx, 42
        je ar_LBB0_194
        cmp edx, 59
        je ar_LBB0_194
ar_LBB0_192:
        inc rax
        jmp ar_LBB0_188
ar_LBB0_193:
        mov rax, rbx
        jmp ar_LBB0_195
ar_LBB0_194:
        xor ecx, ecx
ar_LBB0_195:
        mov rdx, rax
        sub rax, 1
        jb ar_LBB0_202
        movzx esi, byte[rdx + rdi - 1]
        cmp esi, 32
        je ar_LBB0_195
        cmp esi, 9
        je ar_LBB0_195
        test ecx, ecx
        jne ar_LBB0_203
        mov ecx, r13d
        mov esi, dword[rbp - 80]
        lea eax, [rdx - 1]
        cmp byte[rax + rdi], 43
        jne ar_LBB0_277
        test cl, cl
        je ar_LBB0_478
        lea rcx, [line]
        mov byte[rax + rcx], 32
        mov r14d, edx
        lea r8, [paths]
        mov r12, qword[rbp - 56]
        jmp ar_LBB0_326
ar_LBB0_202:
        xor edx, edx
ar_LBB0_203:
        test r14d, r14d
        sete al
        or al, r13b
        jne ar_LBB0_205
        cmp edx, r14d
        jbe ar_LBB0_478
ar_LBB0_205:
        mov eax, edx
        mov byte[rax + rdi], 0
        mov rax, rdi
        lea rcx, [arguments]
        xor r14d, r14d
ar_LBB0_206:
        movsxd rbx, r14d
        lea r15d, [rbx - 1]
ar_LBB0_207:
        mov sil, 1
        xor edi, edi
ar_LBB0_208:
        movzx edx, byte[rax]
        cmp edx, 9
        je ar_LBB0_210
        cmp edx, 32
        jne ar_LBB0_211
ar_LBB0_210:
        inc rax
        jmp ar_LBB0_208
ar_LBB0_211:
        test edx, edx
        je ar_LBB0_233
        cmp edx, 44
        jne ar_LBB0_216
        cmp rbx, 2
        setl dl
        or dl, dil
        test dl, 1
        jne ar_LBB0_464
        mov rdx, qword[r8 + 8*rbx - 8]
        lea rsi, [mri_left]
        cmp rdx, rsi
        je ar_LBB0_464
        inc rax
        xor esi, esi
        mov dil, 1
        lea r9, [mri_right]
        cmp rdx, r9
        jne ar_LBB0_208
        jmp ar_LBB0_464
ar_LBB0_216:
        cmp rbx, 2048
        je ar_LBB0_464
        mov edi, edx
        and dil, -2
        cmp dil, 40
        jne ar_LBB0_220
        test sil, 1
        je ar_LBB0_464
        inc rax
        cmp dl, 40
        lea rdx, [mri_right]
        lea rsi, [mri_left]
        cmove rdx, rsi
        mov qword[r8 + 8*rbx], rdx
        inc rbx
        inc r15d
        inc r14d
        jmp ar_LBB0_207
ar_LBB0_220:
        mov r10d, r13d
        xor edi, edi
        mov rsi, rcx
ar_LBB0_221:
        test dl, dl
        je ar_LBB0_230
        test edi, edi
        je ar_LBB0_224
        cmp dl, 34
        je ar_LBB0_226
        jmp ar_LBB0_228
ar_LBB0_224:
        cmp dl, 44
        ja ar_LBB0_228
        movzx r8d, dl
        cmp r8, 34
        jne ar_LBB0_227
ar_LBB0_226:
        xor edx, edx
        test edi, edi
        sete dl
        mov edi, edx
        jmp ar_LBB0_229
ar_LBB0_227:
        mov r9, 20895015895552
        bt r9, r8
        jb ar_LBB0_230
ar_LBB0_228:
        mov byte[rsi], dl
        inc rsi
ar_LBB0_229:
        mov dl, byte[rax + 1]
        inc rax
        jmp ar_LBB0_221
ar_LBB0_230:
        test edi, edi
        lea r8, [paths]
        jne ar_LBB0_464
        cmp rsi, rcx
        je ar_LBB0_464
        mov r13d, r10d
        mov byte[rsi], 0
        inc rsi
        lea r14, [rbx + 1]
        movsxd rdx, ebx
        mov qword[r8 + 8*rdx], rcx
        mov rcx, rsi
        jmp ar_LBB0_206
ar_LBB0_233:
        test ebx, ebx
        setns al
        test sil, al
        je ar_LBB0_464
        test ebx, ebx
        je ar_LBB0_324
        mov r12, qword[paths]
        cmp ebx, 1
        jne ar_LBB0_242
        mov rdi, r12
        lea rsi, [ar_L_str_52]
        call folded
        test eax, eax
        jne ar_LBB0_96
        mov rdi, r12
        lea rsi, [ar_L_str_53]
        call folded
        test eax, eax
        je ar_LBB0_242
        xor eax, eax
        cmp dword[verbose], 0
        sete al
        mov dword[verbose], eax
ar_LBB0_239:
        lea r8, [paths]
        jmp ar_LBB0_324
ar_LBB0_240:
        test r15d, r15d
        je ar_LBB0_267
        dec r15d
        lea rdi, [ar_L_str_45]
        call print
        xor r12d, r12d
        jmp ar_LBB0_268
ar_LBB0_242:
        mov rdi, r12
        lea rsi, [ar_L_str_54]
        call folded
        mov rdi, r12
        mov r12d, eax
        mov qword[rbp - 72], rdi
        lea rsi, [ar_L_str_55]
        call folded
        mov ecx, r12d
        or ecx, eax
        mov dword[rbp - 48], r13d
        je ar_LBB0_263
        mov r13, qword[target]
        mov dword[rbp - 56], eax
        test eax, eax
        je ar_LBB0_245
        test r13, r13
        je ar_LBB0_545
ar_LBB0_245:
        cmp ebx, 1
        lea rsi, [paths]
        lea rdi, [mri_left]
        lea r8, [mri_right]
        je ar_LBB0_466
        mov r15, qword[paths+8]
        cmp r15, rdi
        je ar_LBB0_466
        cmp r15, r8
        je ar_LBB0_466
        push 2
        pop rcx
        mov eax, ecx
        mov r9d, ecx
        cmp ebx, 3
        jb ar_LBB0_291
        mov eax, ecx
        mov r9d, ecx
        cmp qword[paths+16], rdi
        jne ar_LBB0_291
        movsxd rax, ebx
        mov r9d, eax
        push 3
        pop rcx
ar_LBB0_251:
        cmp rcx, rax
        jge ar_LBB0_287
        mov rdx, qword[rsi + 8*rcx]
        cmp rdx, r8
        je ar_LBB0_288
        cmp rdx, rdi
        je ar_LBB0_466
        inc rcx
        jmp ar_LBB0_251
ar_LBB0_255:
        cmp al, 10
        je ar_LBB0_185
        movzx ecx, al
        cmp ecx, 13
        je ar_LBB0_185
        cmp al, 31
        ja ar_LBB0_259
        cmp al, 9
        jne ar_LBB0_559
ar_LBB0_259:
        inc r15d
        cmp r15d, 4096
        jae ar_LBB0_561
        lea rcx, [line]
        mov byte[rbx + rcx], al
        test r12, r12
        jne ar_LBB0_262
        lea rdi, [rbp - 41]
        push 1
        pop rsi
        call console_out
        xor r12d, r12d
ar_LBB0_262:
        lea r8, [paths]
        mov esi, dword[rbp - 60]
        jmp ar_LBB0_174
ar_LBB0_263:
        mov eax, ebx
        mov qword[rbp - 56], rax
        mov r14d, r14d
        lea rax, [8*r14]
        xor ecx, ecx
        lea rsi, [paths]
        lea rdi, [mri_left]
        lea r8, [mri_right]
ar_LBB0_264:
        cmp rax, rcx
        je ar_LBB0_269
        mov rdx, qword[rcx + rsi]
        cmp rdx, rdi
        je ar_LBB0_466
        add rcx, 8
        cmp rdx, r8
        jne ar_LBB0_264
        jmp ar_LBB0_466
ar_LBB0_267:
        xor r12d, r12d
        xor r15d, r15d
ar_LBB0_268:
        lea r8, [paths]
        mov esi, r13d
        jmp ar_LBB0_174
ar_LBB0_269:
        cmp ebx, 2
        jne ar_LBB0_278
        mov rdi, qword[rbp - 72]
        lea rsi, [ar_L_str_57]
        call folded
        mov r12d, eax
        test eax, eax
        jne ar_LBB0_272
        mov rdi, qword[rbp - 72]
        lea rsi, [ar_L_str_58]
        call folded
        test eax, eax
        je ar_LBB0_371
ar_LBB0_272:
        mov rbx, qword[paths+8]
        mov rdi, rbx
        lea rsi, [script_name]
        call same_output
        test eax, eax
        jne ar_LBB0_588
        mov rdi, rbx
        call base
        mov r14, rax
        mov rdi, rax
        call length
        mov rdi, r14
        mov esi, eax
        call safe_name
        test eax, eax
        je ar_LBB0_589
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
ar_LBB0_275:
        cmp rcx, 262144
        je ar_LBB0_281
        mov qword[rcx + rdx], rax
        add rcx, 64
        add rax, 256
        jmp ar_LBB0_275
ar_LBB0_277:
        lea r8, [paths]
        lea rdi, [line]
        mov r13d, ecx
        jmp ar_LBB0_203
ar_LBB0_278:
        cmp ebx, 1
        jne ar_LBB0_330
        mov rdi, qword[rbp - 72]
        lea rsi, [ar_L_str_59]
        call folded
        test eax, eax
        je ar_LBB0_366
        and dword[used], 0
        and dword[count], 0
        lea r8, [paths]
        mov r13d, dword[rbp - 48]
        jmp ar_LBB0_324
ar_LBB0_281:
        test r12d, r12d
        je ar_LBB0_333
        xorps xmm0, xmm0
        movups dqword[ar_format+12], xmm0
        movups dqword[ar_format], xmm0
        push 34
        pop rdi
        mov rsi, rbx
        lea rdx, [rbp - 208]
        push 40
        pop rcx
        call ar_mutate
        cmp rax, -3
        je ar_LBB0_285
        test rax, rax
        jne ar_LBB0_343
        test byte[rbp - 208], 16
        jne ar_LBB0_343
ar_LBB0_285:
        xor ecx, ecx
        cmp rax, -3
        sete cl
        mov dword[creating], ecx
ar_LBB0_286:
        xor eax, eax
        jmp ar_LBB0_323
ar_LBB0_287:
        mov eax, dword[rbp - 80]
        jmp ar_LBB0_289
ar_LBB0_288:
        mov eax, dword[rbp - 80]
        mov r9, rcx
ar_LBB0_289:
        mov dword[rbp - 80], eax
        cmp r9d, ebx
        je ar_LBB0_466
        lea eax, [r9 + 1]
        push 3
        pop rcx
ar_LBB0_291:
        mov dword[rbp - 100], ecx
        mov qword[rbp - 128], r9
        test r12d, r12d
        je ar_LBB0_294
        cmp eax, ebx
        jge ar_LBB0_294
        movsxd rcx, eax
        inc eax
        lea rdx, [paths]
        mov r14, qword[rdx + 8*rcx]
        jmp ar_LBB0_295
ar_LBB0_294:
        xor r14d, r14d
ar_LBB0_295:
        cmp eax, ebx
        lea rax, [mri_left]
        lea rcx, [mri_right]
        jne ar_LBB0_466
        cmp r14, rax
        je ar_LBB0_466
        cmp r14, rcx
        je ar_LBB0_466
        test r14, r14
        je ar_LBB0_302
        mov rdi, r14
        mov rsi, r15
        call same_output
        test eax, eax
        jne ar_LBB0_544
        mov rdi, r14
        mov rsi, r13
        call same_output
        test eax, eax
        jne ar_LBB0_544
        mov rdi, r14
        lea rsi, [script_name]
        call same_output
        test eax, eax
        jne ar_LBB0_544
ar_LBB0_302:
        mov qword[rbp - 120], r14
        cmp qword[input], 0
        jne ar_LBB0_304
        mov edi, 1310728
        call reserve
        mov qword[input], rax
        test rax, rax
        je ar_LBB0_567
ar_LBB0_304:
        mov rdi, r15
        lea rsi, [rbp - 144]
        lea rdx, [rbp - 224]
        call snapshot
        cmp eax, 1
        jne ar_LBB0_315
        and dword[thin_used], 0
        mov rsi, qword[rbp - 144]
        mov edx, dword[rbp - 224]
        mov rcx, qword[input]
        lea r8, [rcx + 262144]
        lea r9, [rcx + 1310720]
        lea rax, [rbp - 208]
        mov qword[rsp], rax
        mov rdi, r15
        mov qword[rbp - 216], rsi
        mov dword[rbp - 132], edx
        call read_archive
        test eax, eax
        je ar_LBB0_319
        cmp dword[rbp - 192], 0
        je ar_LBB0_316
        mov r14, qword[input]
        mov r15d, dword[r14 + 1310720]
        mov rbx, qword[target]
        shl r15, 6
        xor r13d, r13d
ar_LBB0_308:
        cmp r15, r13
        je ar_LBB0_316
        mov r12, qword[r14 + r13 + 40]
        test r12, r12
        jne ar_LBB0_311
        mov r12, qword[r14 + r13]
ar_LBB0_311:
        mov rdi, r12
        mov rsi, qword[rbp - 120]
        call same_output
        test eax, eax
        jne ar_LBB0_332
        cmp dword[rbp - 56], 0
        je ar_LBB0_314
        mov rdi, r12
        mov rsi, rbx
        call same_output
        test eax, eax
        jne ar_LBB0_332
ar_LBB0_314:
        add r13, 64
        jmp ar_LBB0_308
ar_LBB0_315:
        lea rdi, [ar_L_str_15]
        jmp ar_LBB0_320
ar_LBB0_316:
        cmp qword[rbp - 120], 0
        je ar_LBB0_344
        mov edi, 67108864
        call sparse
        mov rcx, rax
        mov qword[rbp - 112], rax
        test rax, rax
        jne ar_LBB0_345
        lea rdi, [ar_L_str_22]
        xor esi, esi
        jmp ar_LBB0_321
ar_LBB0_319:
        lea rdi, [ar_L_str_30]
ar_LBB0_320:
        mov rsi, r15
ar_LBB0_321:
        call error
ar_LBB0_322:
        push 1
        pop rax
ar_LBB0_323:
        test eax, eax
        lea r8, [paths]
        mov r13d, dword[rbp - 48]
        jne ar_LBB0_468
ar_LBB0_324:
        test r13b, r13b
        je ar_LBB0_96
        xor r14d, r14d
        mov r12, qword[rbp - 160]
        mov esi, dword[rbp - 80]
ar_LBB0_326:
        inc esi
        test r12, r12
        mov dword[rbp - 80], esi
        je ar_LBB0_328
        mov rax, r12
        mov qword[rbp - 56], r12
        jmp ar_LBB0_329
ar_LBB0_328:
        test r14d, r14d
        lea rdi, [ar_L_str_50]
        lea rax, [ar_L_str_43]
        cmove rdi, rax
        call print
        lea r8, [paths]
        xor eax, eax
        mov qword[rbp - 56], rax
        xor r12d, r12d
ar_LBB0_329:
        mov r15d, r14d
        mov esi, dword[rbp - 60]
        jmp ar_LBB0_174
ar_LBB0_330:
        mov r12, qword[target]
        test r12, r12
        je ar_LBB0_545
        cmp ebx, 2
        jge ar_LBB0_372
        jmp ar_LBB0_466
ar_LBB0_332:
        lea rdi, [ar_L_str_69]
        mov rsi, r12
        jmp ar_LBB0_321
ar_LBB0_333:
        and dword[creating], 0
        mov rdi, rbx
        lea rsi, [rbp - 208]
        lea rdx, [rbp - 144]
        call snapshot
        cmp eax, 1
        jne ar_LBB0_370
        mov r15, qword[rbp - 208]
        mov edx, dword[rbp - 144]
        lea rax, [ar_format]
        mov qword[rsp], rax
        mov rdi, rbx
        mov rsi, r15
        mov dword[rbp - 56], edx
        lea rcx, [members]
        lea r8, [names]
        lea r9, [count]
        call read_archive
        test eax, eax
        je ar_LBB0_421
        mov eax, dword[ar_format+16]
        mov dword[opened_thin], eax
        test eax, eax
        je ar_LBB0_337
        xorps xmm0, xmm0
        movups dqword[ar_format+12], xmm0
        movups dqword[ar_format], xmm0
ar_LBB0_337:
        push -1
        pop r14
        lea rbx, [names]
        lea r13, [members]
ar_LBB0_338:
        mov eax, dword[count]
        inc r14
        cmp r14, rax
        jae ar_LBB0_423
        cmp dword[opened_thin], 0
        je ar_LBB0_341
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
ar_LBB0_341:
        lea r12, [r13 + 64]
        add rbx, 256
        mov rdi, qword[r13 + 8]
        mov esi, dword[r13 + 16]
        call retain
        mov qword[r13 + 8], rax
        mov r13, r12
        test rax, rax
        jne ar_LBB0_338
        mov rsi, qword[r12 - 64]
        lea rdi, [ar_L_str_72]
        jmp ar_LBB0_321
ar_LBB0_343:
        lea rdi, [ar_L_str_75]
        jmp ar_LBB0_422
ar_LBB0_344:
        xor eax, eax
        mov qword[rbp - 112], rax
ar_LBB0_345:
        and dword[rbp - 152], 0
        mov eax, dword[count]
        mov dword[rbp - 168], eax
        mov rax, qword[rbp - 128]
        mov dword[rbp - 84], eax
ar_LBB0_346:
        mov eax, dword[rbp - 100]
        cmp eax, dword[rbp - 128]
        jne ar_LBB0_348
        xor eax, eax
        jmp ar_LBB0_349
ar_LBB0_348:
        mov ecx, dword[rbp - 84]
        movsxd rax, ecx
        dec ecx
        mov dword[rbp - 84], ecx
        lea rcx, [paths]
        mov rdi, qword[rcx + 8*rax - 8]
        call base
ar_LBB0_349:
        mov qword[rbp - 72], rax
        xor r15d, r15d
        xor ebx, ebx
        xor r13d, r13d
        mov ecx, dword[rbp - 56]
ar_LBB0_350:
        mov r12, qword[input]
        mov eax, dword[r12 + 1310720]
        cmp rbx, rax
        jae ar_LBB0_358
        lea r14, [r12 + r15]
        cmp qword[rbp - 72], 0
        je ar_LBB0_353
        mov rdi, qword[r14]
        call base
        mov rdi, rax
        mov rsi, qword[rbp - 72]
        call same
        mov ecx, dword[rbp - 56]
        test eax, eax
        je ar_LBB0_357
ar_LBB0_353:
        test ecx, ecx
        je ar_LBB0_355
        mov rdi, qword[r12 + r15]
        call base
        mov rsi, qword[r12 + r15 + 8]
        mov edx, dword[r12 + r15 + 16]
        mov rdi, rax
        call stage_member
        jmp ar_LBB0_356
ar_LBB0_355:
        mov rdi, r14
        mov rsi, qword[rbp - 112]
        lea rdx, [rbp - 152]
        call describe
ar_LBB0_356:
        push 1
        pop r13
        test eax, eax
        mov ecx, dword[rbp - 56]
        jne ar_LBB0_322
ar_LBB0_357:
        inc rbx
        add r15, 64
        jmp ar_LBB0_350
ar_LBB0_358:
        cmp qword[rbp - 72], 0
        je ar_LBB0_360
        test r13d, r13d
        je ar_LBB0_425
ar_LBB0_360:
        mov eax, dword[rbp - 84]
        cmp eax, dword[rbp - 100]
        jg ar_LBB0_346
        cmp dword[rbp - 56], 0
        je ar_LBB0_363
        mov edi, dword[rbp - 168]
        call prepend_batch
ar_LBB0_363:
        cmp qword[rbp - 120], 0
        je ar_LBB0_365
        mov edx, dword[rbp - 152]
        mov rdi, qword[rbp - 120]
        mov rsi, qword[rbp - 112]
        xor ecx, ecx
        call publish
        test eax, eax
        je ar_LBB0_426
ar_LBB0_365:
        mov rdi, qword[rbp - 112]
        call release
        mov rdi, qword[rbp - 216]
        call release
        mov eax, dword[rbp - 132]
        jmp ar_LBB0_424
ar_LBB0_366:
        cmp qword[target], 0
        je ar_LBB0_545
        mov rdi, qword[rbp - 72]
        lea rsi, [ar_L_str_60]
        call folded
        test eax, eax
        je ar_LBB0_416
        mov esi, dword[creating]
        push 1
        pop rdi
        call rebuild
        test eax, eax
        lea r8, [paths]
        mov r13d, dword[rbp - 48]
        jne ar_LBB0_468
        and qword[target], 0
        and dword[used], 0
        and dword[count], 0
        jmp ar_LBB0_324
ar_LBB0_370:
        lea rdi, [ar_L_str_15]
        jmp ar_LBB0_422
ar_LBB0_371:
        mov r12, qword[target]
        test r12, r12
        je ar_LBB0_545
ar_LBB0_372:
        mov rdi, qword[rbp - 72]
        lea rsi, [ar_L_str_63]
        call folded
        test eax, eax
        je ar_LBB0_378
        cmp dword[opened_thin], 0
        jne ar_LBB0_603
        lea rax, [paths]
        lea r14, [rax + 8*r14]
        add r14, -8
        mov r12d, r15d
        shl r12, 2
        xor r13d, r13d
ar_LBB0_375:
        cmp r12, r13
        je ar_LBB0_413
        mov rdi, qword[r14]
        call base
        mov rbx, rax
        mov rdi, rax
        push 1
        pop rsi
        call locate
        test eax, eax
        js ar_LBB0_543
        lea rcx, [extraction]
        mov dword[r13 + rcx], eax
        add r14, -8
        add r13, 4
        jmp ar_LBB0_375
ar_LBB0_378:
        mov r14, qword[rbp - 72]
        mov rdi, r14
        lea rsi, [ar_L_str_65]
        call folded
        mov ebx, eax
        mov rdi, r14
        lea rsi, [ar_L_str_66]
        call folded
        mov dword[rbp - 100], ebx
        mov dword[rbp - 120], eax
        or ebx, eax
        setne byte[rbp - 128]
        jne ar_LBB0_380
        mov rdi, qword[rbp - 72]
        lea rsi, [ar_L_str_67]
        call folded
        test eax, eax
        je ar_LBB0_466
ar_LBB0_380:
        mov eax, dword[count]
        mov dword[rbp - 84], eax
ar_LBB0_381:
        cmp dword[rbp - 56], 2
        jl ar_LBB0_414
        lea rax, [paths]
        mov rcx, qword[rbp - 56]
        mov rbx, qword[rax + 8*rcx - 8]
        dec rcx
        mov qword[rbp - 56], rcx
        mov rdi, rbx
        call base
        mov r14, rax
        cmp dword[rbp - 120], 0
        je ar_LBB0_392
        xor ebx, ebx
        mov r13d, dword[count]
        lea r12, [members]
        xor r15d, r15d
ar_LBB0_384:
        mov eax, r13d
        cmp rbx, rax
        jae ar_LBB0_390
        mov rsi, qword[r12]
        mov rdi, r14
        call matches
        test eax, eax
        jne ar_LBB0_389
        mov eax, r15d
        cmp rbx, rax
        je ar_LBB0_388
        mov edi, ebx
        mov esi, r15d
        call exchange
        mov r13d, dword[count]
ar_LBB0_388:
        inc r15d
ar_LBB0_389:
        inc rbx
        add r12, 64
        jmp ar_LBB0_384
ar_LBB0_390:
        cmp r15d, r13d
        je ar_LBB0_560
        mov dword[count], r15d
        jmp ar_LBB0_381
ar_LBB0_392:
        mov rdi, r14
        call length
        mov rdi, r14
        mov esi, eax
        call safe_name
        test eax, eax
        je ar_LBB0_558
        mov rsi, qword[target]
        mov rdi, rbx
        call folded
        test eax, eax
        jne ar_LBB0_558
        mov rdi, rbx
        lea rsi, [rbp - 208]
        lea rdx, [rbp - 144]
        call snapshot
        cmp eax, 1
        jne ar_LBB0_590
        cmp dword[rbp - 100], 0
        je ar_LBB0_410
        mov ebx, dword[count]
        mov r15, rbx
        shl r15, 6
        xor r13d, r13d
        xor r12d, r12d
        lea rcx, [members]
ar_LBB0_397:
        cmp r15, r13
        je ar_LBB0_401
        mov rdi, qword[r13 + rcx]
        mov rsi, r14
        call matches
        lea rcx, [members]
        test eax, eax
        je ar_LBB0_400
        and dword[r13 + rcx + 16], 0
        push 1
        pop r12
ar_LBB0_400:
        add r13, 64
        jmp ar_LBB0_397
ar_LBB0_401:
        cmp ebx, 4096
        jne ar_LBB0_403
        test r12d, r12d
        je ar_LBB0_599
ar_LBB0_403:
        mov rdi, qword[rbp - 208]
        mov esi, dword[rbp - 144]
        mov qword[rbp - 112], rdi
        mov dword[rbp - 72], esi
        call retain
        test rax, rax
        je ar_LBB0_600
        mov r15, rax
        mov ebx, dword[count]
        test r12d, r12d
        je ar_LBB0_411
        lea r13, [members]
        xor r12d, r12d
ar_LBB0_406:
        mov eax, ebx
        cmp r12, rax
        jae ar_LBB0_412
        mov rdi, qword[r13]
        mov rsi, r14
        call matches
        test eax, eax
        je ar_LBB0_409
        mov edi, r12d
        mov rsi, r14
        mov rdx, r15
        mov ecx, dword[rbp - 72]
        call mri_set
        mov ebx, dword[count]
ar_LBB0_409:
        inc r12
        add r13, 64
        jmp ar_LBB0_406
ar_LBB0_410:
        mov rsi, qword[rbp - 208]
        mov edx, dword[rbp - 144]
        mov rdi, r14
        mov qword[rbp - 112], rsi
        mov dword[rbp - 72], edx
        call stage_member
        test eax, eax
        je ar_LBB0_412
        jmp ar_LBB0_468
ar_LBB0_411:
        lea eax, [rbx + 1]
        mov dword[count], eax
        mov edi, ebx
        mov rsi, r14
        mov rdx, r15
        mov ecx, dword[rbp - 72]
        call mri_set
ar_LBB0_412:
        mov rdi, qword[rbp - 112]
        call release
        mov eax, dword[rbp - 72]
        sub dword[allocated], eax
        jmp ar_LBB0_381
ar_LBB0_413:
        mov edi, r15d
        lea rsi, [script_name]
        call extract
        test eax, eax
        jns ar_LBB0_323
        jmp ar_LBB0_96
ar_LBB0_414:
        cmp byte[rbp - 128], 0
        lea r8, [paths]
        mov r13d, dword[rbp - 48]
        jne ar_LBB0_324
        mov edi, dword[rbp - 84]
        call prepend_batch
        jmp ar_LBB0_239
ar_LBB0_416:
        mov rdi, qword[rbp - 72]
        lea rsi, [ar_L_str_61]
        call folded
        test eax, eax
        je ar_LBB0_466
        lea rdi, [ar_L_str_62]
        call print
        mov rdi, qword[target]
        call print
        lea rdi, [ar_L_str_17]
        call print
        mov dword[verbose], 1
        push -1
        pop rbx
        lea rdi, [members]
ar_LBB0_418:
        mov r14d, dword[count]
        inc rbx
        cmp rbx, r14
        jae ar_LBB0_420
        lea r15, [rdi + 64]
        xor esi, esi
        xor edx, edx
        call describe
        mov rdi, r15
        test eax, eax
        je ar_LBB0_418
ar_LBB0_420:
        xor eax, eax
        cmp rbx, r14
        setb al
        jmp ar_LBB0_323
ar_LBB0_421:
        lea rdi, [ar_L_str_30]
ar_LBB0_422:
        mov rsi, rbx
        jmp ar_LBB0_321
ar_LBB0_423:
        mov rdi, r15
        call release
        mov eax, dword[rbp - 56]
ar_LBB0_424:
        sub dword[allocated], eax
        jmp ar_LBB0_286
ar_LBB0_425:
        lea rdi, [ar_L_str_64]
        mov rsi, qword[rbp - 72]
        jmp ar_LBB0_321
ar_LBB0_426:
        lea rdi, [ar_L_str_70]
        mov rsi, qword[rbp - 120]
        jmp ar_LBB0_321
ar_LBB0_427:
        lea rdi, [ar_L_str_5]
ar_LBB0_428:
        xor esi, esi
ar_LBB0_429:
        call error
        jmp ar_LBB0_436
ar_LBB0_430:
        test edx, edx
        movzx edx, r8b
        push 115
        pop r13
        cmove r13d, edx
        setne cl
        test r8b, r8b
        cmovne r13d, edx
        cmp dword[rbp - 100], 0
        sete dl
        test r13b, r13b
        je ar_LBB0_435
        cmp r9d, r15d
        jge ar_LBB0_435
        and dl, cl
        jne ar_LBB0_435
        lea r14d, [r9 + 1]
        cmp r13b, 115
        jne ar_LBB0_438
        cmp r14d, r15d
        je ar_LBB0_438
ar_LBB0_435:
        call usage
ar_LBB0_436:
        push 1
        pop r13
ar_LBB0_437:
        mov eax, r13d
        add rsp, 216
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ar_LBB0_438:
        movzx ebx, r13b
        cmp byte[rbp - 128], 0
        je ar_LBB0_446
        cmp r13b, 114
        je ar_LBB0_441
        cmp ebx, 109
        jne ar_LBB0_435
ar_LBB0_441:
        add r9d, 2
        cmp r9d, r15d
        jge ar_LBB0_435
        mov qword[rbp - 96], rbx
        mov ebx, esi
        mov r12, qword[rdi + 8*rax]
        cmp byte[full_path], 0
        jne ar_LBB0_444
        mov rdi, r12
        call base
        mov r12, rax
ar_LBB0_444:
        mov rdi, r12
        call length
        push 1
        pop rdx
        mov rdi, r12
        mov esi, eax
        mov r15d, edx
        call valid_member
        test eax, eax
        je ar_LBB0_472
        mov r9d, r14d
        lea rdi, [paths]
        mov r15d, dword[rbp - 48]
        mov esi, ebx
        mov rbx, qword[rbp - 96]
        jmp ar_LBB0_447
ar_LBB0_446:
        xor r12d, r12d
ar_LBB0_447:
        cmp dword[rbp - 84], 0
        je ar_LBB0_456
        cmp r13b, 120
        je ar_LBB0_450
        cmp ebx, 100
        jne ar_LBB0_435
ar_LBB0_450:
        lea eax, [r9 + 2]
        cmp eax, r15d
        jge ar_LBB0_435
        mov qword[rbp - 96], r12
        mov r15d, esi
        movsxd rax, r9d
        inc r9d
        mov rsi, qword[rdi + 8*rax]
        xor r14d, r14d
        mov rax, rsi
ar_LBB0_452:
        mov cl, byte[rax]
        test cl, cl
        je ar_LBB0_476
        lea edx, [rcx - 58]
        cmp dl, -11
        jbe ar_LBB0_477
        imul edx, r14d, 10
        add cl, -48
        movzx r14d, cl
        add r14d, edx
        inc rax
        cmp r14d, 4097
        jb ar_LBB0_452
        jmp ar_LBB0_477
ar_LBB0_455:
        lea rdi, [ar_L_str_22]
        jmp ar_LBB0_428
ar_LBB0_456:
        mov qword[rbp - 96], r12
        mov r15d, esi
        push 1
        pop r14
ar_LBB0_457:
        movsxd rax, r9d
        inc r9d
        mov qword[rbp - 56], r9
        mov rdi, qword[rdi + 8*rax]
        mov qword[target], rdi
        lea rsi, [rbp - 224]
        lea rdx, [rbp - 148]
        call snapshot
        mov dword[rbp - 72], eax
        test eax, eax
        js ar_LBB0_471
        je ar_LBB0_460
        mov rdi, qword[target]
        mov rsi, qword[rbp - 224]
        mov edx, dword[rbp - 148]
        lea rax, [ar_format]
        mov qword[rsp], rax
        lea rcx, [members]
        lea r8, [names]
        lea r9, [count]
        call read_archive
        test eax, eax
        je ar_LBB0_479
ar_LBB0_460:
        lea ecx, [r13 - 113]
        mov eax, dword[ar_format+16]
        cmp cl, 1
        ja ar_LBB0_473
        mov ecx, dword[count]
        test ecx, ecx
        je ar_LBB0_480
        cmp eax, r15d
        je ar_LBB0_480
        mov rsi, qword[target]
        lea rdi, [ar_L_str_13]
        jmp ar_LBB0_486
ar_LBB0_464:
        lea rdi, [ar_L_str_51]
ar_LBB0_465:
        xor esi, esi
        jmp ar_LBB0_467
ar_LBB0_466:
        lea rdi, [ar_L_str_51]
        mov rsi, qword[rbp - 72]
ar_LBB0_467:
        call error
ar_LBB0_468:
        mov esi, dword[rbp - 80]
        lea rbx, [rbp - 208]
        mov rdi, rbx
        call decimal
        mov r14d, eax
        lea rdi, [ar_L_str_49]
        call print
        mov rdi, rbx
        mov esi, r14d
        call output
        lea rdi, [ar_L_str_17]
        call print
        jmp ar_LBB0_436
ar_LBB0_469:
        lea r14, [rbp - 160]
        and qword[r14], 0
        lea r15, [rbp - 148]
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
        je ar_LBB0_172
        lea rdi, [ar_L_str_42]
        lea rsi, [script_name]
        jmp ar_LBB0_429
ar_LBB0_471:
        mov rsi, qword[target]
        lea rdi, [ar_L_str_11]
        jmp ar_LBB0_486
ar_LBB0_472:
        lea rdi, [ar_L_str_9]
        mov rsi, r12
        call error
        mov r13d, r15d
        jmp ar_LBB0_437
ar_LBB0_473:
        cmp r13b, 120
        sete cl
        mov dword[rbp - 80], ecx
        jne ar_LBB0_483
        test eax, eax
        je ar_LBB0_483
        mov rsi, qword[target]
        lea rdi, [ar_L_str_14]
        jmp ar_LBB0_486
ar_LBB0_476:
        test r14d, r14d
        lea rdi, [paths]
        jne ar_LBB0_457
ar_LBB0_477:
        lea rdi, [ar_L_str_10]
        jmp ar_LBB0_429
ar_LBB0_478:
        lea rdi, [ar_L_str_48]
        jmp ar_LBB0_428
ar_LBB0_479:
        mov rsi, qword[target]
        lea rdi, [ar_L_str_12]
        jmp ar_LBB0_486
ar_LBB0_480:
        mov dword[rbp - 80], 0
        test ecx, ecx
        jne ar_LBB0_483
        cmp eax, r15d
        je ar_LBB0_483
        xorps xmm0, xmm0
        movups dqword[ar_format], xmm0
        mov dword[ar_format+16], r15d
        and qword[ar_format+20], 0
        mov dword[rbp - 80], 0
ar_LBB0_483:
        lea eax, [r13 - 115]
        cmp al, -3
        ja ar_LBB0_490
        cmp dword[rbp - 72], 0
        jne ar_LBB0_490
        mov rsi, qword[target]
        lea rdi, [ar_L_str_15]
ar_LBB0_486:
        call error
ar_LBB0_487:
        push 1
        pop rax
ar_LBB0_488:
        mov dword[rbp - 80], eax
ar_LBB0_489:
        mov r13d, dword[rbp - 80]
        jmp ar_LBB0_437
ar_LBB0_490:
        lea eax, [rbx - 113]
        cmp eax, 2
        jb ar_LBB0_495
        cmp ebx, 115
        je ar_LBB0_594
        cmp ebx, 109
        jne ar_LBB0_546
        mov eax, dword[rbp - 48]
        cmp dword[rbp - 56], eax
        jne ar_LBB0_495
        mov dword[rbp - 80], 0
        cmp dword[rbp - 60], 0
        je ar_LBB0_489
ar_LBB0_495:
        mov eax, dword[rbp - 132]
        or eax, dword[rbp - 72]
        jne ar_LBB0_497
        lea rdi, [ar_L_str_16]
        call print
        mov rdi, qword[target]
        call print
        lea rdi, [ar_L_str_17]
        call print
ar_LBB0_497:
        xor eax, eax
        cmp byte[rbp - 128], 97
        sete al
        mov dword[rbp - 48], eax
        movsxd rax, dword[rbp - 56]
        mov qword[rbp - 112], rax
        movsx eax, r13b
        mov dword[rbp - 120], eax
        push 1
        pop rax
        mov dword[rbp - 80], eax
ar_LBB0_498:
        mov rax, qword[rbp - 112]
        cmp rax, qword[rbp - 168]
        jge ar_LBB0_562
        cmp r13b, 109
        je ar_LBB0_517
        cmp dword[ar_format+16], 0
        je ar_LBB0_517
        lea rax, [paths]
        mov rcx, qword[rbp - 112]
        mov rdi, qword[rax + 8*rcx]
        mov rbx, rdi
        xor esi, esi
        call new_ref
        mov qword[rbp - 128], rax
        test rax, rax
        je ar_LBB0_597
        mov rdi, rbx
        lea rsi, [rbp - 144]
        lea rdx, [rbp - 152]
        lea rcx, [rbp - 160]
        xor r8d, r8d
        call snapshot_date
        cmp eax, 1
        jne ar_LBB0_598
        mov eax, dword[rbp - 152]
        mov r14, qword[rbp - 144]
        mov dword[rbp - 84], eax
        cmp eax, 8
        jb ar_LBB0_533
        mov rdi, r14
        lea rsi, [magic]
        push 8
        pop rdx
        call equal
        test eax, eax
        jne ar_LBB0_506
        mov rdi, r14
        lea rsi, [thin_magic]
        push 8
        pop rdx
        call equal
        test eax, eax
        je ar_LBB0_533
ar_LBB0_506:
        mov rax, qword[add_thin.source]
        test rax, rax
        jne ar_LBB0_508
        mov edi, 1310728
        call reserve
        mov qword[add_thin.source], rax
        test rax, rax
        je ar_LBB0_604
ar_LBB0_508:
        lea r8, [rax + 262144]
        lea r9, [rax + 1310720]
        lea rcx, [rbp - 208]
        mov qword[rsp], rcx
        mov rdi, rbx
        mov rsi, r14
        mov edx, dword[rbp - 84]
        mov rcx, rax
        call read_archive
        test eax, eax
        je ar_LBB0_604
        push -1
        pop r14
        push 32
        pop r15
ar_LBB0_510:
        mov r12, qword[add_thin.source]
        mov eax, dword[r12 + 1310720]
        inc r14
        cmp r14, rax
        jae ar_LBB0_539
        cmp dword[rbp - 192], 0
        je ar_LBB0_515
        mov rdi, qword[r12 + r15 + 8]
        test rdi, rdi
        jne ar_LBB0_514
        mov rdi, qword[r12 + r15 - 32]
ar_LBB0_514:
        mov rsi, rbx
        call new_ref
        mov rdi, rax
        mov eax, dword[rbp - 192]
        jmp ar_LBB0_516
ar_LBB0_515:
        xor eax, eax
        mov rdi, qword[rbp - 128]
ar_LBB0_516:
        lea rcx, [r15 + 64]
        mov qword[rbp - 56], rcx
        lea rcx, [r12 + r15]
        test eax, eax
        lea rax, [r12 + r15 - 12]
        cmove rcx, rax
        mov edx, dword[rcx]
        mov rsi, qword[rax - 20]
        mov rcx, qword[rax - 12]
        mov r8d, dword[rax - 4]
        mov r9, qword[rax + 28]
        mov eax, dword[rbp - 48]
        mov dword[rsp + 16], eax
        mov rax, qword[rbp - 96]
        mov qword[rsp + 8], rax
        mov eax, dword[rbp - 120]
        mov dword[rsp], eax
        call add_ref
        mov r15, qword[rbp - 56]
        test eax, eax
        je ar_LBB0_510
        jmp ar_LBB0_489
ar_LBB0_517:
        lea rax, [paths]
        mov rcx, qword[rbp - 112]
        mov r12, qword[rax + 8*rcx]
        cmp byte[full_path], 0
        mov qword[rbp - 56], r12
        jne ar_LBB0_519
        mov rdi, r12
        call base
        mov qword[rbp - 56], rax
ar_LBB0_519:
        push -1
        pop rbx
        cmp r13b, 113
        je ar_LBB0_524
        mov rdi, qword[rbp - 56]
        push 1
        pop rsi
        call locate
        mov ebx, eax
        cmp r13b, 109
        jne ar_LBB0_524
        test ebx, ebx
        js ar_LBB0_608
        mov edi, ebx
        push 109
        pop rsi
        mov rdx, qword[rbp - 96]
        mov ecx, dword[rbp - 48]
        call reposition
        cmp dword[verbose], 0
        je ar_LBB0_541
        push 109
        pop rdi
        jmp ar_LBB0_538
ar_LBB0_524:
        mov r14, qword[rbp - 56]
        mov rdi, r14
        call length
        mov rdi, r14
        mov esi, eax
        xor edx, edx
        call valid_member
        test eax, eax
        je ar_LBB0_568
        mov rsi, qword[target]
        mov rdi, r12
        call same_path
        test eax, eax
        jne ar_LBB0_568
        mov eax, dword[count]
        test ebx, ebx
        jns ar_LBB0_528
        cmp eax, 4096
        je ar_LBB0_602
ar_LBB0_528:
        mov edx, ebx
        mov ecx, ebx
        test ebx, ebx
        jns ar_LBB0_530
        lea ecx, [rax + 1]
        mov dword[count], ecx
        mov ecx, eax
ar_LBB0_530:
        mov r12d, ecx
        mov r14, r12
        shl r14, 6
        lea rcx, [members]
        lea r15, [rcx + r14]
        lea rax, [paths]
        mov rdx, qword[rbp - 112]
        mov rdi, qword[rax + 8*rdx]
        lea rsi, [r14 + rcx]
        add rsi, 8
        lea rdx, [r14 + rcx]
        add rdx, 16
        add rcx, r14
        add rcx, 48
        test ebx, ebx
        mov r8d, 0
        cmovns r8, r15
        cmp byte[newer_only], 0
        mov eax, 0
        cmove r8, rax
        call snapshot_date
        cmp eax, 1
        je ar_LBB0_534
        cmp eax, 2
        jne ar_LBB0_607
        lea rax, [members]
        mov dword[r14 + rax + 28], 1
        jmp ar_LBB0_541
ar_LBB0_533:
        mov r9, qword[rbp - 160]
        mov eax, dword[rbp - 48]
        mov dword[rsp + 16], eax
        mov rax, qword[rbp - 96]
        mov qword[rsp + 8], rax
        mov eax, dword[rbp - 120]
        mov dword[rsp], eax
        mov rdi, qword[rbp - 128]
        xor esi, esi
        xor edx, edx
        mov rcx, r14
        mov r8d, dword[rbp - 84]
        call add_ref
        test eax, eax
        je ar_LBB0_540
        jmp ar_LBB0_489
ar_LBB0_534:
        mov rax, qword[rbp - 56]
        mov qword[r15], rax
        lea rax, [members]
        and qword[r14 + rax + 56], 0
        mov dword[r14 + rax + 28], 1
        mov byte[replaced], 1
        cmp qword[rbp - 96], 0
        je ar_LBB0_536
        mov edi, r12d
        mov esi, dword[rbp - 120]
        mov rdx, qword[rbp - 96]
        mov ecx, dword[rbp - 48]
        call reposition
ar_LBB0_536:
        cmp dword[verbose], 0
        je ar_LBB0_541
        test ebx, ebx
        push 114
        pop rdi
        push 97
        pop rax
        cmovs edi, eax
ar_LBB0_538:
        mov rsi, qword[rbp - 56]
        call action
        jmp ar_LBB0_541
ar_LBB0_539:
        mov r14, qword[rbp - 144]
ar_LBB0_540:
        mov rdi, r14
        call release
        mov eax, dword[rbp - 84]
        sub dword[allocated], eax
ar_LBB0_541:
        inc qword[rbp - 112]
        jmp ar_LBB0_498
ar_LBB0_542:
        lea rdi, [ar_L_str_44]
        jmp ar_LBB0_428
ar_LBB0_543:
        lea rdi, [ar_L_str_64]
        jmp ar_LBB0_591
ar_LBB0_544:
        lea rdi, [ar_L_str_68]
        jmp ar_LBB0_601
ar_LBB0_545:
        lea rdi, [ar_L_str_56]
        jmp ar_LBB0_465
ar_LBB0_546:
        movsxd r15, dword[rbp - 56]
        lea rax, [paths]
        lea rax, [rax + 8*r15]
        mov qword[rbp - 96], rax
ar_LBB0_547:
        cmp r15, qword[rbp - 168]
        jge ar_LBB0_550
        mov rax, qword[rbp - 96]
        mov rdi, qword[rax]
        mov r12, rdi
        mov esi, r14d
        call locate
        test eax, eax
        js ar_LBB0_557
        mov eax, eax
        shl rax, 6
        lea rcx, [members]
        mov dword[rax + rcx + 28], 1
        inc r15
        add qword[rbp - 96], 8
        jmp ar_LBB0_547
ar_LBB0_550:
        cmp byte[rbp - 80], 0
        je ar_LBB0_569
        mov eax, dword[count]
        xor ecx, ecx
        lea rdx, [members+28]
        lea rsi, [extraction]
        xor edi, edi
ar_LBB0_552:
        cmp rax, rcx
        je ar_LBB0_587
        mov r8d, dword[rbp - 48]
        cmp dword[rbp - 56], r8d
        je ar_LBB0_555
        cmp dword[rdx], 0
        je ar_LBB0_556
ar_LBB0_555:
        mov r8d, edi
        inc edi
        mov dword[rsi + 4*r8], ecx
ar_LBB0_556:
        inc rcx
        add rdx, 64
        jmp ar_LBB0_552
ar_LBB0_557:
        lea rdi, [ar_L_str_64]
        mov rsi, r12
        jmp ar_LBB0_486
ar_LBB0_558:
        lea rdi, [ar_L_str_100]
        jmp ar_LBB0_591
ar_LBB0_559:
        lea rdi, [ar_L_str_46]
        jmp ar_LBB0_428
ar_LBB0_560:
        lea rdi, [ar_L_str_64]
        jmp ar_LBB0_601
ar_LBB0_561:
        lea rdi, [ar_L_str_47]
        jmp ar_LBB0_428
ar_LBB0_562:
        cmp dword[rbp - 72], 0
        je ar_LBB0_596
        test byte[newer_only], 1
        je ar_LBB0_596
        test byte[replaced], 1
        jne ar_LBB0_596
        cmp dword[rbp - 60], 0
        jne ar_LBB0_596
        mov dword[rbp - 80], 0
        cmp dword[rbp - 100], 0
        jne ar_LBB0_489
        jmp ar_LBB0_596
ar_LBB0_567:
        lea rdi, [ar_L_str_22]
        jmp ar_LBB0_465
ar_LBB0_568:
        movsxd rax, dword[rbp - 112]
        lea rcx, [paths]
        mov rsi, qword[rcx + 8*rax]
        lea rdi, [ar_L_str_100]
        jmp ar_LBB0_606
ar_LBB0_569:
        mov eax, dword[rbp - 48]
        cmp dword[rbp - 56], eax
        sete al
        cmp r13b, 100
        setne r14b
        and r14b, al
        xor r12d, r12d
        push 1
        pop rax
        mov dword[rbp - 80], eax
        lea r15, [members]
        mov dword[rbp - 96], 0
ar_LBB0_570:
        mov eax, dword[count]
        cmp r12, rax
        jae ar_LBB0_592
        cmp dword[r15 + 28], 0
        setne al
        or al, r14b
        je ar_LBB0_577
        mov eax, dword[verbose]
        cmp r13b, 112
        je ar_LBB0_581
        cmp ebx, 116
        jne ar_LBB0_584
        test eax, eax
        je ar_LBB0_576
        mov esi, dword[r15 + 16]
        lea rdi, [rbp - 208]
        call decimal
        mov ecx, eax
        lea esi, [rax + 1]
        mov byte[rbp + rcx - 208], 32
        lea rdi, [rbp - 208]
        call output
        test eax, eax
        je ar_LBB0_489
ar_LBB0_576:
        mov rdi, qword[r15]
        call print
        lea rdi, [ar_L_str_17]
        call print
        jmp ar_LBB0_586
ar_LBB0_577:
        cmp r13b, 100
        jne ar_LBB0_586
        mov edi, dword[rbp - 96]
        cmp r12, rdi
        je ar_LBB0_580
        shl rdi, 6
        lea rax, [members]
        add rdi, rax
        mov rsi, r15
        push 64
        pop rdx
        call copy
ar_LBB0_580:
        inc dword[rbp - 96]
        jmp ar_LBB0_586
ar_LBB0_581:
        test eax, eax
        je ar_LBB0_583
        mov rsi, qword[r15]
        push 112
        pop rdi
        call action
ar_LBB0_583:
        mov rdi, qword[r15 + 8]
        mov esi, dword[r15 + 16]
        call output
        test eax, eax
        jne ar_LBB0_586
        jmp ar_LBB0_609
ar_LBB0_584:
        test eax, eax
        je ar_LBB0_586
        mov rsi, qword[r15]
        push 100
        pop rdi
        call action
ar_LBB0_586:
        inc r12
        add r15, 64
        jmp ar_LBB0_570
ar_LBB0_587:
        xor esi, esi
        call extract
        test eax, eax
        jne ar_LBB0_487
        jmp ar_LBB0_594
ar_LBB0_588:
        lea rdi, [ar_L_str_73]
        jmp ar_LBB0_591
ar_LBB0_589:
        lea rdi, [ar_L_str_74]
        jmp ar_LBB0_591
ar_LBB0_590:
        lea rdi, [ar_L_str_11]
ar_LBB0_591:
        mov rsi, rbx
        jmp ar_LBB0_467
ar_LBB0_592:
        cmp r13b, 100
        jne ar_LBB0_594
        mov eax, dword[rbp - 96]
        mov dword[count], eax
        jmp ar_LBB0_596
ar_LBB0_594:
        cmp r13b, 100
        je ar_LBB0_596
        mov dword[rbp - 80], 0
        cmp dword[rbp - 60], 0
        je ar_LBB0_489
ar_LBB0_596:
        xor esi, esi
        cmp dword[rbp - 72], 0
        sete sil
        mov edi, dword[rbp - 100]
        call rebuild
        jmp ar_LBB0_488
ar_LBB0_597:
        lea rdi, [ar_L_str_101]
        jmp ar_LBB0_605
ar_LBB0_598:
        lea rdi, [ar_L_str_11]
        jmp ar_LBB0_605
ar_LBB0_599:
        lea rdi, [ar_L_str_71]
        jmp ar_LBB0_465
ar_LBB0_600:
        lea rdi, [ar_L_str_72]
ar_LBB0_601:
        mov rsi, r14
        jmp ar_LBB0_467
ar_LBB0_602:
        lea rdi, [ar_L_str_71]
        xor esi, esi
        jmp ar_LBB0_606
ar_LBB0_603:
        lea rdi, [ar_L_str_14]
        mov rsi, r12
        jmp ar_LBB0_467
ar_LBB0_604:
        lea rdi, [ar_L_str_102]
ar_LBB0_605:
        mov rsi, rbx
ar_LBB0_606:
        call error
        jmp ar_LBB0_489
ar_LBB0_607:
        lea rax, [paths]
        mov rcx, qword[rbp - 112]
        mov rsi, qword[rax + 8*rcx]
        lea rdi, [ar_L_str_11]
        jmp ar_LBB0_606
ar_LBB0_608:
        movsxd rax, dword[rbp - 112]
        lea rcx, [paths]
        mov rsi, qword[rcx + 8*rax]
        lea rdi, [ar_L_str_64]
        jmp ar_LBB0_606
ar_LBB0_609:
        mov rsi, qword[r15]
        lea rdi, [ar_L_str_76]
        jmp ar_LBB0_606
usage:
        push rbp
        mov rbp, rsp
        cmp dword[ranlib], 0
        lea rax, [ar_L_str_19]
        lea rdi, [ar_L_str_18]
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
error:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov rbx, rsi
        mov r14, rdi
        cmp dword[ranlib], 0
        lea rax, [ar_L_str_40]
        lea rdi, [ar_L_str_39]
        cmove rdi, rax
        call print
        cmp dword[ranlib], 0
        je ar_LBB4_4
        mov rdi, qword[target]
        test rdi, rdi
        je ar_LBB4_4
        cmp rdi, rbx
        je ar_LBB4_4
        call print
        lea rdi, [ar_L_str_41]
        call print
ar_LBB4_4:
        mov rdi, r14
        call print
        test rbx, rbx
        je ar_LBB4_6
        lea rdi, [ar_L_str_41]
        call print
        mov rdi, rbx
        call print
ar_LBB4_6:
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
        sub rsp, 72
        mov rax, r9
        mov r14, rcx
        mov r15, rdi
        lea r9, [rbp - 100]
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
        movups xmm0, dqword[rbp - 100]
        movups xmm1, dqword[rbp - 88]
        movups dqword[rax + 12], xmm1
        movups dqword[rax], xmm0
ar_LBB9_4:
        cmp dword[rbp - 84], 0
        je ar_LBB9_5
        lea rdx, [read_archive.parent]
        xor ebx, ebx
        mov rdi, r15
        xor esi, esi
        call absolute_path
        test eax, eax
        je ar_LBB9_33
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
ar_LBB9_8:
        mov rax, qword[rbp - 72]
        mov eax, dword[rax]
        inc r12
        cmp r12, rax
        jae ar_LBB9_9
        mov rdi, qword[r14]
        lea rbx, [read_archive.parent]
        mov rsi, rbx
        lea r15, [read_archive.filename]
        mov rdx, r15
        call absolute_path
        test eax, eax
        je ar_LBB9_11
        mov rdi, r15
        mov rsi, rbx
        call folded
        test eax, eax
        jne ar_LBB9_11
        mov r15, qword[rbp - 56]
        test r15, r15
        lea rbx, [read_archive.filename]
        je ar_LBB9_16
        lea rdi, [read_archive.last]
        mov rsi, rbx
        call same
        test eax, eax
        je ar_LBB9_16
        mov ecx, dword[rbp - 44]
        jmp ar_LBB9_18
ar_LBB9_16:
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
ar_LBB9_18:
        mov r13d, dword[rbp - 48]
        mov dword[r14 + 16], r13d
        mov edx, dword[r14 + 32]
        test edx, edx
        mov rax, r15
        mov qword[rbp - 56], r15
        je ar_LBB9_19
        test ecx, ecx
        jne ar_LBB9_28
        mov r15, qword[read_archive.nested]
        test r15, r15
        jne ar_LBB9_23
        mov edi, 1310728
        call reserve
        mov r15, rax
        mov qword[read_archive.nested], rax
ar_LBB9_23:
        test r15, r15
        je ar_LBB9_11
        cmp r13d, 8
        jb ar_LBB9_11
        mov dword[rbp - 44], r13d
        mov r13, qword[rbp - 56]
        mov rdi, r13
        lea rsi, [magic]
        push 8
        pop rdx
        call equal
        test eax, eax
        je ar_LBB9_11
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
        je ar_LBB9_32
        mov edx, dword[r14 + 32]
ar_LBB9_28:
        mov rdi, qword[read_archive.nested]
        mov esi, dword[rdi + 1310720]
        call find_header
        test rax, rax
        je ar_LBB9_11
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
        je ar_LBB9_11
        mov rdi, qword[rbx + 8]
        mov esi, dword[rbx + 16]
        mov dword[r14 + 16], esi
        push 1
        pop r15
        mov dword[rbp - 44], r15d
        jmp ar_LBB9_31
ar_LBB9_19:
        mov dword[rbp - 44], ecx
        mov esi, r13d
        mov rdi, r15
ar_LBB9_31:
        lea rbx, [r14 + 64]
        call thin_keep
        mov qword[r14 + 8], rax
        mov r14, rbx
        mov ebx, 0
        test rax, rax
        jne ar_LBB9_8
        jmp ar_LBB9_32
ar_LBB9_1:
        xor ebx, ebx
        jmp ar_LBB9_33
ar_LBB9_5:
        push 1
        pop rbx
        jmp ar_LBB9_33
ar_LBB9_11:
        xor ebx, ebx
        jmp ar_LBB9_32
ar_LBB9_9:
        push 1
        pop rax
        mov ebx, eax
ar_LBB9_32:
        mov rdi, qword[rbp - 64]
        call release
        mov eax, dword[rbp - 48]
        sub dword[allocated], eax
ar_LBB9_33:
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
        sub rsp, 136
        mov dword[rbp - 116], esi
        mov dword[rbp - 76], edi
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
        cmp dword[rbp - 76], 0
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
        lea rax, [ar_L_str_107]
        lea rdi, [ar_L_str_106]
        cmove rdi, rax
        mov rsi, qword[rbx]
        jmp ar_LBB10_105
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
        lea rdi, [ar_L_str_109]
        jmp ar_LBB10_105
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
        cmp dword[rbp - 76], 0
        mov qword[rbp - 72], r14
        je ar_LBB10_41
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
        lea rax, [ar_L_str_36]
        lea rdx, [ar_L_str_35]
        cmove rdx, rax
        lea rax, [ar_L_str_38]
        lea rsi, [ar_L_str_37]
        cmove rsi, rax
        test r13d, r13d
        cmovne rsi, rdx
        push 20
        pop rdx
        mov r13, rcx
        call bsd_header
        mov r15, qword[rbp - 72]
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
        lea rdi, [ar_L_str_108]
        mov rsi, r14
        jmp ar_LBB10_105
ar_LBB10_35:
        mov qword[rbp - 104], r15
        lea rax, [rbx + 2*rdx]
        add rax, r14
        mov qword[rbp - 96], rax
        mov rbx, r13
        add ebx, 88
        mov r14, qword[rbp - 72]
        jmp ar_LBB10_38
ar_LBB10_37:
        test r13d, r13d
        lea rax, [ar_L_str_85]
        lea rsi, [ar_L_str_34]
        cmove rsi, rax
        mov r14, qword[rbp - 128]
        mov edx, r14d
        call header
        mov r15, qword[rbp - 72]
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
        mov rsi, qword[map_time]
        test rsi, rsi
        mov r15, qword[rbp - 48]
        je ar_LBB10_40
        lea rdi, [r14 + 24]
        call decimal
ar_LBB10_40:
        and qword[rbp - 112], 0
ar_LBB10_41:
        mov edi, ebx
        add rdi, r14
        test r15d, r15d
        je ar_LBB10_42
        lea rsi, [ar_L_str_110]
        mov edx, r15d
        mov r13, rdi
        call header
        cmp dword[ar_format+16], 0
        je ar_LBB10_45
        lea rdi, [r13 + 48]
        add r12d, r15d
        mov rsi, r12
        call decimal
ar_LBB10_45:
        add r13, 60
        mov qword[rbp - 56], r13
        add ebx, dword[rbp - 64]
        jmp ar_LBB10_46
ar_LBB10_42:
        mov qword[rbp - 56], rdi
ar_LBB10_46:
        xor r12d, r12d
ar_LBB10_47:
        mov eax, dword[count]
        mov r13d, ebx
        cmp r12, rax
        mov qword[rbp - 64], rbx
        jae ar_LBB10_67
        mov qword[rbp - 48], r12
        shl r12, 6
        lea rax, [members]
        lea r15, [rax + r12]
        mov dword[r12 + rax + 20], ebx
        cmp dword[rbp - 76], 0
        je ar_LBB10_50
        mov rdi, r15
        lea rsi, [rbp - 112]
        call exports
        test eax, eax
        je ar_LBB10_107
ar_LBB10_50:
        add r13, r14
        cmp dword[ar_format+16], 0
        je ar_LBB10_56
        mov rdi, r13
        lea rsi, [ar_L_str_85]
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
        je ar_LBB10_53
        lea rcx, [r12 + r14]
        add rcx, 32
        lea edx, [rax + 1]
        add eax, 2
        mov byte[r13 + rdx], 58
        add rax, r13
        mov esi, dword[rcx]
        mov rdi, rax
        call decimal
ar_LBB10_53:
        mov rbx, qword[r12 + r14 + 40]
        test rbx, rbx
        jne ar_LBB10_55
        mov rbx, qword[r15]
ar_LBB10_55:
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
        lea rsi, [ar_L_str_112]
        push 2
        pop rdx
        call copy
        push 60
        pop rax
ar_LBB10_65:
        mov r14, qword[rbp - 72]
        mov rbx, qword[rbp - 64]
        mov r12, qword[rbp - 48]
        jmp ar_LBB10_66
ar_LBB10_56:
        cmp dword[ar_format], 0
        lea rbx, [members]
        je ar_LBB10_61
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
ar_LBB10_58:
        cmp ebx, ecx
        je ar_LBB10_59
        mov edx, dword[r14]
        add edx, ecx
        mov byte[rax + rdx], 10
        inc ecx
        jmp ar_LBB10_58
ar_LBB10_59:
        add ebx, dword[r14 + 8]
        add ebx, dword[r14]
        mov eax, ebx
        and eax, 1
        add eax, ebx
        add eax, 60
        mov r14, qword[rbp - 72]
        mov rbx, qword[rbp - 64]
ar_LBB10_66:
        add ebx, eax
        inc r12
        jmp ar_LBB10_47
ar_LBB10_61:
        mov edx, dword[r12 + rbx + 16]
        mov rdi, r13
        lea rsi, [ar_L_str_113]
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
        je ar_LBB10_63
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
        lea rsi, [ar_L_str_112]
        push 2
        pop rdx
        call copy
        mov rax, rbx
        jmp ar_LBB10_64
ar_LBB10_63:
        mov rsi, qword[r15]
        mov rdi, r13
        mov edx, ebx
        call copy
        mov byte[r13 + r14], 47
        lea rax, [members]
ar_LBB10_64:
        add rax, r12
        add rax, 16
        mov eax, dword[rax]
        mov ecx, eax
        and ecx, 1
        add eax, ecx
        add eax, 60
        jmp ar_LBB10_65
ar_LBB10_67:
        cmp dword[rbp - 76], 0
        je ar_LBB10_79
        cmp dword[ar_format+12], 0
        je ar_LBB10_79
        mov eax, dword[rbp - 112]
        mov qword[rbp - 56], rax
        cmp rax, 2
        jb ar_LBB10_79
        call record_size
        mov dword[rbp - 48], eax
        mov rax, qword[rbp - 56]
        mov r14d, eax
        shr r14d, 1
        dec r14d
        lea r15, [rbp - 112]
ar_LBB10_71:
        cmp r14d, -1
        je ar_LBB10_72
        mov rdi, r15
        mov esi, r14d
        mov rdx, qword[rbp - 56]
        mov ecx, dword[rbp - 48]
        call ranlib_sift
        dec r14d
        jmp ar_LBB10_71
ar_LBB10_107:
        mov rdi, r14
        call release
        mov rsi, qword[r15]
        lea rdi, [ar_L_str_111]
        jmp ar_LBB10_105
ar_LBB10_72:
        lea rax, [rbp - 112]
        mov rax, qword[rax + 8]
        mov qword[rbp - 88], rax
        mov rax, qword[rbp - 56]
        lea r12d, [rax - 1]
        mov ebx, dword[rbp - 48]
        imul ebx, r12d
        mov r15d, r12d
        mov r14d, dword[rbp - 48]
ar_LBB10_73:
        sub r15d, 1
        jb ar_LBB10_75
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
        jmp ar_LBB10_73
ar_LBB10_75:
        mov edi, dword[rbp - 108]
        call reserve
        mov qword[rbp - 168], rax
        test rax, rax
        je ar_LBB10_84
        mov eax, dword[rbp - 48]
        shr eax, 1
        mov dword[rbp - 140], eax
        xor ecx, ecx
        mov rax, qword[rbp - 96]
        mov qword[rbp - 160], rax
        xor r14d, r14d
ar_LBB10_77:
        sub qword[rbp - 56], 1
        jb ar_LBB10_78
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
        jmp ar_LBB10_77
ar_LBB10_78:
        mov rdi, qword[rbp - 160]
        mov rbx, qword[rbp - 168]
        mov rsi, rbx
        mov edx, r14d
        call copy
        mov rdi, rbx
        call release
        mov r14, qword[rbp - 72]
        mov rbx, qword[rbp - 64]
ar_LBB10_79:
        cmp qword[rbp - 176], r13
        jne ar_LBB10_82
        cmp dword[rbp - 76], 0
        je ar_LBB10_85
        lea rdi, [rbp - 112]
        call index_bytes
        cmp dword[rbp - 128], eax
        jne ar_LBB10_82
ar_LBB10_85:
        cmp dword[ar_format+16], 0
        mov rdi, qword[target]
        je ar_LBB10_87
        mov rsi, r14
        mov edx, ebx
        mov ecx, dword[rbp - 116]
        call publish
ar_LBB10_102:
        mov ebx, eax
        jmp ar_LBB10_103
ar_LBB10_82:
        mov rdi, r14
        call release
        mov rsi, qword[target]
        lea rdi, [ar_L_str_114]
        jmp ar_LBB10_105
ar_LBB10_87:
        mov r12, rbx
        call response_alias
        xor ebx, ebx
        test eax, eax
        jne ar_LBB10_103
        mov rsi, qword[target]
        mov edx, dword[rbp - 116]
        xor ebx, ebx
        push 6
        pop rdi
        xor ecx, ecx
        call ar_mutate
        test rax, rax
        jne ar_LBB10_103
        xor ebx, ebx
        lea r14, [members+24]
        xor ecx, ecx
ar_LBB10_90:
        mov eax, dword[count]
        mov edi, ecx
        cmp rbx, rax
        jae ar_LBB10_101
        cmp dword[ar_format], 0
        je ar_LBB10_92
        mov eax, dword[r14]
        jmp ar_LBB10_94
ar_LBB10_92:
        xor eax, eax
ar_LBB10_94:
        mov r15d, dword[r14 - 4]
        add r15d, 60
        add r15d, eax
        mov esi, r15d
        sub esi, ecx
        jb ar_LBB10_99
        mov eax, r12d
        sub eax, r15d
        jb ar_LBB10_99
        cmp dword[r14 - 8], eax
        ja ar_LBB10_99
        add rdi, qword[rbp - 72]
        call append_bytes
        test eax, eax
        je ar_LBB10_99
        mov rdi, qword[r14 - 16]
        mov esi, dword[r14 - 8]
        call append_bytes
        test eax, eax
        je ar_LBB10_99
        add r15d, dword[r14 - 8]
        inc rbx
        add r14, 64
        mov ecx, r15d
        jmp ar_LBB10_90
ar_LBB10_84:
        mov rdi, qword[rbp - 72]
        call release
ar_LBB10_30:
        lea rdi, [ar_L_str_22]
        xor esi, esi
ar_LBB10_105:
        call error
        push 1
        pop rax
ar_LBB10_106:
        add rsp, 136
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ar_LBB10_99:
        xor edi, edi
        call finish_write
        mov ebx, eax
        mov r14, qword[rbp - 72]
ar_LBB10_103:
        mov rdi, r14
        call release
        xor eax, eax
        test ebx, ebx
        jne ar_LBB10_106
        mov rsi, qword[target]
        lea rdi, [ar_L_str_33]
        jmp ar_LBB10_105
ar_LBB10_101:
        mov r14, qword[rbp - 72]
        mov rax, r14
        add rax, rdi
        mov rsi, r12
        sub esi, ecx
        mov rdi, rax
        call append_bytes
        mov edi, eax
        call finish_write
        jmp ar_LBB10_102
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
        lea rdi, [ar_L_str_21]
        jmp ar_LBB11_9
ar_LBB11_8:
        lea rdi, [ar_L_str_20]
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
        lea rdi, [ar_L_str_27]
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
        lea rdi, [ar_L_str_24]
        jmp ar_LBB11_9
ar_LBB11_17:
        lea rdi, [ar_L_str_23]
        jmp ar_LBB11_9
ar_LBB11_13:
        lea rdi, [ar_L_str_22]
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
        lea rdi, [ar_L_str_25]
ar_LBB11_34:
        mov rsi, rbx
        call error
        jmp ar_LBB11_56
ar_LBB11_50:
        lea rdi, [ar_L_str_26]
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
        align 16
ar_LCPI18_0:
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
        jb ar_LBB18_128
        mov rbx, r9
        mov r14, rdx
        mov r13d, esi
        mov r12, rdi
        mov qword[rbp - 224], rcx
        mov qword[rbp - 232], r8
        movaps xmm0, dqword[ar_LCPI18_0]
        movaps dqword[rbp - 144], xmm0
        lea rsi, [thin_magic]
        push 8
        pop r15
        mov edx, r15d
        call equal
        mov dword[rbp - 128], eax
        and qword[rbp - 124], 0
        test eax, eax
        jne ar_LBB18_3
        lea rsi, [magic]
        push 8
        pop rdx
        mov rdi, r12
        call equal
        test eax, eax
        je ar_LBB18_77
ar_LBB18_3:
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
ar_LBB18_4:
        mov ecx, r15d
ar_LBB18_5:
        mov r14d, r13d
        sub r14d, ecx
        jbe ar_LBB18_104
        mov qword[rbp - 72], rcx
        cmp r14d, 60
        jb ar_LBB18_77
        mov ecx, dword[rbp - 72]
        mov rax, qword[rbp - 168]
        mov qword[rbp - 104], rcx
        lea r13, [rax + rcx]
        cmp byte[r13 + 58], 96
        jne ar_LBB18_77
        cmp byte[r13 + 59], 10
        jne ar_LBB18_77
        lea rdi, [r13 + 16]
        push 12
        pop rsi
        push 10
        pop rdx
        xor ecx, ecx
        call numeric
        test eax, eax
        je ar_LBB18_77
        lea rdi, [r13 + 28]
        mov qword[rbp - 240], rdi
        push 6
        pop rsi
        push 10
        pop rdx
        xor ecx, ecx
        call numeric
        test eax, eax
        je ar_LBB18_77
        lea rdi, [r13 + 34]
        push 6
        pop rsi
        push 10
        pop rdx
        xor ecx, ecx
        call numeric
        test eax, eax
        je ar_LBB18_77
        lea rdi, [r13 + 40]
        push 8
        pop rdx
        mov esi, edx
        xor ecx, ecx
        call numeric
        test eax, eax
        je ar_LBB18_77
        lea rdi, [r13 + 48]
        push 10
        pop rdx
        mov esi, edx
        lea rcx, [rbp - 52]
        call numeric
        test eax, eax
        je ar_LBB18_77
        mov esi, dword[rbp - 128]
        test esi, esi
        je ar_LBB18_18
        cmp byte[r13], 47
        jne ar_LBB18_18
        mov al, byte[r13 + 1]
        add al, -48
        cmp al, 9
        ja ar_LBB18_18
        lea rax, [r13 + 60]
        mov qword[rbp - 160], rax
        mov al, 1
        mov dword[rbp - 48], eax
        push 1
        pop rcx
        jmp ar_LBB18_22
ar_LBB18_18:
        mov eax, dword[rbp - 52]
        mov ecx, eax
        and ecx, 1
        lea edx, [rcx + rax]
        add r14d, -60
        cmp edx, r14d
        ja ar_LBB18_77
        lea rdx, [r13 + 60]
        mov dword[rbp - 48], 0
        test ecx, ecx
        mov qword[rbp - 160], rdx
        jne ar_LBB18_21
        xor ecx, ecx
        jmp ar_LBB18_22
ar_LBB18_21:
        mov dword[rbp - 48], 0
        cmp byte[rdx + rax], 10
        mov ecx, 0
        jne ar_LBB18_77
ar_LBB18_22:
        lea rax, [r13 + 59]
        mov qword[rbp - 208], rax
        push 14
        pop rax
        push 16
        pop r15
ar_LBB18_23:
        mov rbx, r15
        sub r15, 1
        jb ar_LBB18_77
        mov r12d, eax
        mov eax, r15d
        mov r14b, byte[r13 + rax]
        lea eax, [r12 - 1]
        cmp r14b, 32
        je ar_LBB18_23
        mov dword[rbp - 76], esi
        mov dword[rbp - 172], ecx
        cmp ebx, 1
        jne ar_LBB18_27
        cmp byte[r13], 47
        je ar_LBB18_28
ar_LBB18_27:
        mov rdi, r13
        mov esi, ebx
        lea rdx, [ar_L_str_34]
        call ar_label
        test eax, eax
        jne ar_LBB18_28
        cmp ebx, 2
        jne ar_LBB18_50
        cmp byte[r13], 47
        jne ar_LBB18_50
        cmp byte[r13 + 1], 47
        je ar_LBB18_33
ar_LBB18_50:
        cmp dword[rbp - 76], 0
        setne al
        and dword[rbp - 116], 0
        and dword[rbp - 112], 0
        mov ecx, dword[rbp - 48]
        xor cl, 1
        test al, cl
        jne ar_LBB18_77
        mov sil, byte[r13]
        cmp ebx, 3
        mov byte[rbp - 76], sil
        jb ar_LBB18_68
        cmp sil, 35
        jne ar_LBB18_68
        cmp byte[r13 + 1], 49
        jne ar_LBB18_87
        cmp byte[r13 + 2], 47
        jne ar_LBB18_87
        cmp qword[rbp - 96], 0
        jne ar_LBB18_77
        cmp qword[rbp - 64], 0
        je ar_LBB18_58
        cmp dword[rbp - 144], 0
        je ar_LBB18_77
ar_LBB18_58:
        lea rdi, [r13 + 3]
        lea esi, [rbx - 3]
        push 10
        pop rdx
        lea rcx, [rbp - 116]
        call numeric
        test eax, eax
        je ar_LBB18_77
        mov r12d, dword[rbp - 116]
        test r12d, r12d
        je ar_LBB18_77
        cmp r12d, 262
        ja ar_LBB18_77
        mov eax, dword[rbp - 52]
        cmp r12d, eax
        ja ar_LBB18_77
        mov rcx, r12
        mov rdx, qword[rbp - 208]
ar_LBB18_63:
        mov rbx, rcx
        sub rcx, 1
        jb ar_LBB18_64
        cmp byte[rdx + rbx], 0
        je ar_LBB18_63
        jmp ar_LBB18_66
ar_LBB18_68:
        cmp sil, 47
        jne ar_LBB18_87
        mov eax, ebx
        mov rcx, qword[rbp - 216]
        mov rdx, qword[rbp - 104]
        lea rdi, [rcx + rdx]
        push 1
        pop rbx
        mov r14d, dword[rbp - 108]
ar_LBB18_70:
        cmp rbx, rax
        jae ar_LBB18_76
        cmp byte[rdi - 1], 58
        je ar_LBB18_73
        inc rbx
        inc rdi
        dec r12d
        jmp ar_LBB18_70
ar_LBB18_87:
        and dword[rbp - 140], 0
        xor r12d, r12d
        cmp r14b, 47
        jne ar_LBB18_89
        mov ebx, r15d
        jmp ar_LBB18_91
ar_LBB18_89:
        mov rax, qword[rbp - 64]
        or rax, qword[rbp - 96]
        jne ar_LBB18_91
        mov dword[rbp - 144], 1
ar_LBB18_91:
        mov rdi, r13
        jmp ar_LBB18_92
ar_LBB18_73:
        cmp byte[rbp - 48], 0
        je ar_LBB18_77
        mov esi, r12d
        push 10
        pop rdx
        lea rcx, [rbp - 112]
        call numeric
        test eax, eax
        je ar_LBB18_77
        cmp dword[rbp - 112], 0
        je ar_LBB18_77
ar_LBB18_76:
        cmp dword[rbp - 144], 0
        jne ar_LBB18_77
        lea rdi, [r13 + 1]
        dec ebx
        mov esi, ebx
        push 10
        pop rdx
        lea rcx, [rbp - 176]
        call numeric
        test eax, eax
        je ar_LBB18_77
        mov eax, dword[rbp - 176]
        cmp eax, r14d
        jae ar_LBB18_77
        test eax, eax
        je ar_LBB18_82
        lea ecx, [rax - 1]
        mov rdx, qword[rbp - 96]
        cmp byte[rdx + rcx], 10
        jne ar_LBB18_77
ar_LBB18_82:
        mov rsi, qword[rbp - 96]
        lea rdi, [rsi + rax]
        push 1
        pop rcx
ar_LBB18_83:
        mov ebx, ecx
        cmp eax, r14d
        jae ar_LBB18_85
        mov edx, eax
        lea ecx, [rbx - 1]
        inc eax
        cmp byte[rsi + rdx], 10
        jne ar_LBB18_83
ar_LBB18_85:
        cmp ebx, 1
        je ar_LBB18_77
        neg ebx
        xor r12d, r12d
        jmp ar_LBB18_92
ar_LBB18_64:
        xor ebx, ebx
ar_LBB18_66:
        mov dword[rbp - 144], 1
        mov rdx, qword[rbp - 72]
        lea ecx, [r12 + rdx]
        add ecx, 60
        add eax, edx
        add eax, 60
        or eax, ecx
        test al, 7
        mov rdi, qword[rbp - 160]
        je ar_LBB18_92
        and dword[rbp - 140], 0
ar_LBB18_92:
        mov r15, rdi
        mov esi, ebx
        mov edx, dword[rbp - 172]
        call valid_member
        test eax, eax
        je ar_LBB18_77
        cmp byte[rbp - 76], 47
        je ar_LBB18_97
        mov rdi, r15
        mov esi, ebx
        lea rdx, [rbp - 144]
        call bsd_index
        test eax, eax
        je ar_LBB18_97
        cmp dword[rbp - 72], 8
        jne ar_LBB18_77
        mov eax, r12d
        add rax, r13
        add rax, 60
        mov qword[rbp - 64], rax
        mov eax, dword[rbp - 52]
        mov ecx, eax
        and ecx, 1
        add ecx, eax
        add ecx, 68
        sub eax, r12d
        mov qword[rbp - 88], rax
        mov r13d, dword[rbp - 80]
        jmp ar_LBB18_5
ar_LBB18_97:
        cmp dword[rbp - 44], 4096
        je ar_LBB18_77
        mov r12d, dword[rbp - 44]
        mov r14, r12
        shl r14, 8
        add r14, qword[rbp - 224]
        mov rdi, r14
        mov rsi, r15
        mov edx, ebx
        call copy
        mov eax, ebx
        mov byte[rax + r14], 0
        shl r12, 6
        mov rax, qword[rbp - 152]
        add rax, r12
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
        mov r15d, dword[rbp - 52]
        mov edx, r15d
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
ar_LBB18_99:
        test rcx, rcx
        je ar_LBB18_102
        movzx esi, byte[r8 + rcx + 12]
        cmp rsi, 32
        je ar_LBB18_102
        imul rdx, rdx, 10
        add rdx, rsi
        add rdx, -48
        mov qword[rax], rdx
        inc rcx
        jmp ar_LBB18_99
ar_LBB18_102:
        mov rax, qword[rbp - 152]
        mov rcx, qword[rbp - 240]
        mov qword[rax + r12 + 56], rcx
        jmp ar_LBB18_103
ar_LBB18_28:
        cmp dword[rbp - 72], 8
        jne ar_LBB18_77
        xor eax, eax
        cmp ebx, 1
        setne al
        mov dword[rbp - 136], eax
        mov r15d, dword[rbp - 52]
        mov eax, r15d
        mov qword[rbp - 88], rax
        mov rax, qword[rbp - 160]
        mov qword[rbp - 64], rax
ar_LBB18_39:
        mov r13d, dword[rbp - 80]
        mov rdi, qword[rbp - 72]
ar_LBB18_103:
        mov eax, r15d
        and eax, 1
        add r15d, eax
        add r15d, 60
        cmp byte[rbp - 48], 0
        push 60
        pop rcx
        cmovne r15d, ecx
        add r15d, edi
        jmp ar_LBB18_4
ar_LBB18_33:
        cmp qword[rbp - 96], 0
        mov edx, dword[rbp - 76]
        jne ar_LBB18_77
        cmp dword[rbp - 44], 0
        jne ar_LBB18_77
        cmp dword[rbp - 144], 0
        jne ar_LBB18_77
        mov r15d, dword[rbp - 52]
        add r13, 60
        mov rax, qword[rbp - 104]
        add rax, qword[rbp - 184]
        mov qword[rbp - 104], rax
        mov dword[rbp - 44], 0
        xor ebx, ebx
ar_LBB18_37:
        cmp ebx, r15d
        jae ar_LBB18_38
        lea eax, [rbx + 1]
        mov ebx, ebx
        cmp eax, r15d
        mov rax, qword[rbp - 104]
        jne ar_LBB18_42
        cmp byte[r13 + rbx], 10
        je ar_LBB18_38
ar_LBB18_42:
        add rax, rbx
        xor r14d, r14d
ar_LBB18_43:
        lea rcx, [rbx + r14]
        cmp rcx, r15
        jae ar_LBB18_77
        cmp byte[rax + r14], 10
        je ar_LBB18_46
        inc r14
        jmp ar_LBB18_43
ar_LBB18_46:
        lea eax, [rbx + r14]
        cmp r15d, eax
        jbe ar_LBB18_77
        test r14d, r14d
        je ar_LBB18_77
        lea eax, [rbx + r14]
        dec eax
        cmp byte[r13 + rax], 47
        jne ar_LBB18_77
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
        jne ar_LBB18_37
        jmp ar_LBB18_77
ar_LBB18_38:
        mov eax, r15d
        mov dword[rbp - 108], r15d
        mov rax, qword[rbp - 160]
        mov qword[rbp - 96], rax
        jmp ar_LBB18_39
ar_LBB18_77:
        xor r15d, r15d
ar_LBB18_128:
        mov eax, r15d
        add rsp, 200
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ar_LBB18_104:
        mov eax, dword[rbp - 44]
        mov rcx, qword[rbp - 232]
        mov dword[rcx], eax
        cmp qword[rbp - 64], 0
        je ar_LBB18_126
        mov ebx, dword[rbp - 136]
        xor eax, eax
        test ebx, ebx
        setne al
        lea r8d, [4*rax + 4]
        cmp dword[rbp - 144], 0
        je ar_LBB18_109
        push 1
        pop r9
        mov rdi, qword[rbp - 64]
        mov rsi, qword[rbp - 88]
        mov rdx, qword[rbp - 152]
        mov ecx, dword[rbp - 44]
        mov ebx, r8d
        call check_ranlib
        test eax, eax
        jne ar_LBB18_126
        xor r15d, r15d
        mov rdi, qword[rbp - 64]
        mov rsi, qword[rbp - 88]
        mov rdx, qword[rbp - 152]
        mov ecx, dword[rbp - 44]
        mov r8d, ebx
        xor r9d, r9d
        call check_ranlib
        test eax, eax
        je ar_LBB18_128
        mov dword[rbp - 124], 1
ar_LBB18_126:
        xor eax, eax
        cmp qword[rbp - 64], 0
        setne al
        mov dword[rbp - 120], eax
        push 1
        pop r15
        mov rcx, qword[rbp - 200]
        test rcx, rcx
        je ar_LBB18_128
        mov rax, qword[rbp - 132]
        mov qword[rcx + 12], rax
        mov eax, dword[rbp - 124]
        mov dword[rcx + 20], eax
        mov eax, dword[rbp - 120]
        mov dword[rcx + 24], eax
        movaps xmm0, dqword[rbp - 144]
        movups dqword[rcx], xmm0
        jmp ar_LBB18_128
ar_LBB18_109:
        xor r15d, r15d
        mov rax, qword[rbp - 88]
        mov r14d, eax
        sub r14d, r8d
        jb ar_LBB18_128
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
        ja ar_LBB18_128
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
ar_LBB18_112:
        mov ebx, r13d
        cmp r12d, dword[rbp - 168]
        je ar_LBB18_123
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
        je ar_LBB18_128
        cmp r13d, dword[rbp - 88]
        jae ar_LBB18_128
        mov rax, qword[rbp - 64]
        cmp byte[rax + rbx], 0
        je ar_LBB18_128
        mov rcx, qword[rbp - 88]
        cmp r13d, ecx
        cmovbe r13d, ecx
        mov esi, dword[rbp - 72]
ar_LBB18_117:
        cmp r14, rbx
        je ar_LBB18_121
        cmp byte[rax + rbx], 0
        je ar_LBB18_120
        inc rbx
        jmp ar_LBB18_117
ar_LBB18_120:
        mov r13d, ebx
ar_LBB18_121:
        cmp r13d, r14d
        je ar_LBB18_128
        inc r13d
        inc r12d
        jmp ar_LBB18_112
ar_LBB18_123:
        cmp r13d, dword[rbp - 88]
        je ar_LBB18_126
        inc r13d
        xor r15d, r15d
        cmp r13d, dword[rbp - 88]
        jne ar_LBB18_128
        mov rax, qword[rbp - 64]
        cmp byte[rax + rbx], 0
        jne ar_LBB18_128
        jmp ar_LBB18_126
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
ar_LBB19_1:
        cmp r13d, 3
        je ar_LBB19_7
        xor edi, edi
        call ar_clock
        mov r15, rax
        mov rdi, rbx
        call ar_clock
        test r15, r15
        jle ar_LBB19_6
        mov r12, rax
        test rax, rax
        js ar_LBB19_6
        xor edi, edi
        call ar_clock
        cmp r15, rax
        jne ar_LBB19_6
        shl r15, 32
        mov edi, r12d
        or rdi, r15
        mov rsi, r14
        call file_seconds
        test eax, eax
        jne ar_LBB19_7
ar_LBB19_6:
        inc r13d
        jmp ar_LBB19_1
ar_LBB19_7:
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
ar_LBB20_1:
        mov rax, rsi
        xor edx, edx
        div r8
        or dl, 48
        mov r9d, ecx
        inc ecx
        mov byte[rbp + r9 - 32], dl
        cmp rsi, 9
        mov rsi, rax
        ja ar_LBB20_1
        mov eax, ecx
        lea edx, [rcx - 1]
        xor esi, esi
ar_LBB20_3:
        cmp rax, rsi
        je ar_LBB20_4
        mov r8d, edx
        mov r8b, byte[rbp + r8 - 32]
        mov byte[rdi + rsi], r8b
        inc rsi
        dec edx
        jmp ar_LBB20_3
ar_LBB20_4:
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
        jne ar_LBB21_2
        mov edx, r12d
        push 6
        pop rdi
        mov rsi, r15
        xor ecx, ecx
        call ar_mutate
        test rax, rax
        je ar_LBB21_3
ar_LBB21_2:
        xor eax, eax
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
ar_LBB21_3:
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
        je ar_LBB22_1
        mov rsi, rdi
        push 49
        pop rdi
        xor edx, edx
        xor ecx, ecx
        pop rbp
        jmp process_call
ar_LBB22_1:
        pop rbp
        ret
equal:
        push rbp
        mov rbp, rsp
        mov ecx, edx
        xor edx, edx
        push 1
        pop rax
ar_LBB23_1:
        cmp ecx, edx
        je ar_LBB23_4
        mov r8b, byte[rdi + rdx]
        lea r9, [rdx + 1]
        cmp r8b, byte[rsi + rdx]
        mov rdx, r9
        je ar_LBB23_1
        xor eax, eax
ar_LBB23_4:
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
        lea rbx, [ar_L_str_37]
ar_LBB26_1:
        cmp r12d, 2
        je ar_LBB26_7
        xor r13d, r13d
ar_LBB26_3:
        cmp r13d, 2
        je ar_LBB26_9
        test r13d, r13d
        lea rax, [ar_L_str_35]
        lea rcx, [ar_L_str_36]
        cmove rax, rcx
        mov rdx, rbx
        lea rcx, [ar_L_str_38]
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
        jb ar_LBB27_18
        mov r13, rdi
        mov qword[rbp - 96], rdx
        mov dword[rbp - 60], ecx
        mov esi, r14d
        mov dword[rbp - 44], r9d
        mov edx, r9d
        call ar_word
        sub r15d, eax
        jb ar_LBB27_18
        mov ecx, eax
        xor r12d, r12d
        xor edx, edx
        div ebx
        test edx, edx
        je ar_LBB27_3
ar_LBB27_18:
        mov eax, r12d
        add rsp, 56
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ar_LBB27_3:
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
        jb ar_LBB27_18
        cmp eax, 7
        ja ar_LBB27_18
        mov eax, ebx
        add r13, rax
        mov rdx, qword[rbp - 56]
        add rdx, r13
        test esi, esi
        je ar_LBB27_7
        lea eax, [rsi - 1]
        cmp byte[rdx + rax], 0
        jne ar_LBB27_18
ar_LBB27_7:
        mov eax, esi
        mov ecx, r15d
ar_LBB27_8:
        cmp rax, rcx
        jae ar_LBB27_9
        cmp byte[rdx + rax], 0
        lea rax, [rax + 1]
        je ar_LBB27_8
        jmp ar_LBB27_18
ar_LBB27_9:
        mov qword[rbp - 80], rsi
        mov qword[rbp - 56], rdx
        xor ecx, ecx
ar_LBB27_10:
        mov r12d, ecx
        cmp ecx, dword[rbp - 48]
        jae ar_LBB27_16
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
        jae ar_LBB27_16
        mov ecx, r15d
        mov rdx, qword[rbp - 56]
        cmp byte[rdx + rcx], 0
        je ar_LBB27_16
        test r15d, r15d
        je ar_LBB27_15
        dec r15d
        mov rcx, qword[rbp - 56]
        cmp byte[rcx + r15], 0
        jne ar_LBB27_16
ar_LBB27_15:
        mov rdi, qword[rbp - 96]
        mov esi, dword[rbp - 60]
        mov edx, eax
        call find_header
        lea ecx, [r12 + rbx]
        test rax, rax
        jne ar_LBB27_10
ar_LBB27_16:
        mov rax, r12
        xor r12d, r12d
        cmp eax, dword[rbp - 48]
        setae r12b
        jmp ar_LBB27_18
ar_word:
        push rbp
        mov rbp, rsp
        cmp esi, 8
        jne ar_LBB28_3
        xor eax, eax
        test edx, edx
        setne al
        cmp dword[rdi + 4*rax], 0
        je ar_LBB28_3
        push -1
        pop rax
        jmp ar_LBB28_6
ar_LBB28_3:
        test edx, edx
        je ar_LBB28_5
        mov eax, dword[rdi]
        jmp ar_LBB28_6
ar_LBB28_5:
        mov eax, esi
        mov eax, dword[rdi + rax - 4]
        bswap eax
ar_LBB28_6:
        pop rbp
        ret
find_header:
        push rbp
        mov rbp, rsp
        xor eax, eax
        mov ecx, esi
ar_LBB29_1:
        cmp eax, ecx
        jae ar_LBB29_5
        lea r8d, [rax + rcx]
        shr r8d, 1
        mov r9, r8
        shl r9, 6
        cmp dword[rdi + r9 + 20], edx
        jb ar_LBB29_3
        mov ecx, r8d
        jmp ar_LBB29_1
ar_LBB29_3:
        inc r8d
        mov eax, r8d
        jmp ar_LBB29_1
ar_LBB29_5:
        cmp eax, esi
        jae ar_LBB29_6
        mov ecx, eax
        shl rcx, 6
        lea rsi, [rdi + rcx]
        xor eax, eax
        cmp dword[rdi + rcx + 20], edx
        cmove rax, rsi
        jmp ar_LBB29_8
ar_LBB29_6:
        xor eax, eax
ar_LBB29_8:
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
        je ar_LBB30_1
        mov rbx, rdi
        mov eax, 255
        mov r14, rdi
        shr r14, 32
        xor r12d, r12d
        and r14d, eax
        je ar_LBB30_12
        mov r15, rbx
        shr r15, 48
        cmp r15d, 1970
        jb ar_LBB30_12
        mov r13, rbx
        shr r13, 40
        and r13d, eax
        lea eax, [r13 - 1]
        cmp eax, 11
        ja ar_LBB30_12
        mov qword[rbp - 56], rsi
        mov edi, r15d
        mov esi, r13d
        call month_days
        mov ecx, ebx
        and ecx, 252
        cmp ecx, 59
        ja ar_LBB30_12
        mov ecx, ebx
        shr ecx, 8
        mov esi, 255
        and ecx, esi
        cmp ecx, 59
        ja ar_LBB30_12
        mov edx, ebx
        shr edx, 16
        and edx, esi
        cmp edx, 23
        ja ar_LBB30_12
        cmp r14d, eax
        ja ar_LBB30_12
        mov dword[rbp - 44], edx
        mov dword[rbp - 48], ecx
        mov edi, r15d
        call year_start
        add r14d, eax
        dec r14d
        push 1
        pop r12
ar_LBB30_10:
        cmp r13d, r12d
        je ar_LBB30_11
        mov edi, r15d
        mov esi, r12d
        call month_days
        mov eax, eax
        add r14, rax
        inc r12d
        jmp ar_LBB30_10
ar_LBB30_1:
        and qword[rsi], 0
        push 1
        pop r12
        jmp ar_LBB30_12
ar_LBB30_11:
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
ar_LBB30_12:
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
        jne ar_LBB31_5
        mov edx, edi
        and edx, 3
        jne ar_LBB31_5
        push 100
        pop rsi
        mov eax, edi
        xor edx, edx
        div esi
        test edx, edx
        je ar_LBB31_4
        push 1
        pop rax
        jmp ar_LBB31_5
ar_LBB31_4:
        mov esi, 400
        mov eax, edi
        xor edx, edx
        div esi
        xor eax, eax
        test edx, edx
        sete al
ar_LBB31_5:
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
ar_LBB33_1:
        mov r15, rcx
        mov r12d, dword[response_count]
        cmp rcx, r12
        jae ar_LBB33_3
        mov rsi, qword[r14]
        mov rdi, rbx
        call same_path
        lea rcx, [r15 + 1]
        add r14, 8
        test eax, eax
        je ar_LBB33_1
ar_LBB33_3:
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
        je ar_LBB34_3
        push 8
        pop rdi
        xor esi, esi
        xor edx, edx
        xor ecx, ecx
        call ar_mutate
        test rax, rax
        je ar_LBB34_2
ar_LBB34_3:
        xor ebx, ebx
        push 9
        pop rdi
        xor esi, esi
        xor edx, edx
        xor ecx, ecx
        call ar_mutate
        jmp ar_LBB34_4
ar_LBB34_2:
        push 1
        pop rbx
ar_LBB34_4:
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
ar_LBB35_1:
        test ebx, ebx
        je ar_LBB35_2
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
        je ar_LBB35_1
        jmp ar_LBB35_4
ar_LBB35_2:
        push 1
        pop rax
        mov r12d, eax
ar_LBB35_4:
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
ar_LBB36_1:
        test ebx, ebx
        je ar_LBB36_2
        cmp ebx, r12d
        mov esi, 512
        cmovb esi, ebx
        mov rdi, r14
        call console_out
        mov rcx, rax
        xor eax, eax
        test rcx, rcx
        jle ar_LBB36_5
        add r14, rcx
        mov edx, ebx
        sub ebx, ecx
        cmp rcx, rdx
        jle ar_LBB36_1
        jmp ar_LBB36_5
ar_LBB36_2:
        mov eax, r15d
ar_LBB36_5:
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
        je ar_LBB37_1
        mov esi, dword[r12 + 16]
        lea rdi, [rbp - 320]
        call decimal
        mov r15d, eax
        mov eax, eax
        inc r15d
        mov byte[rbp + rax - 320], 32
        jmp ar_LBB37_3
ar_LBB37_1:
        xor r15d, r15d
ar_LBB37_3:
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
        je ar_LBB37_4
        mov byte[rbp + rax - 320], 10
        mov eax, dword[rbx]
        mov ecx, 67108864
        sub ecx, eax
        cmp r15d, ecx
        jbe ar_LBB37_9
        lea rdi, [ar_L_str_77]
        jmp ar_LBB37_6
ar_LBB37_4:
        mov byte[rbp + rax - 320], 13
        lea esi, [rax + 2]
        mov eax, r15d
        mov byte[rbp + rax - 320], 10
        lea rdi, [rbp - 320]
        call output
        mov ecx, eax
        xor eax, eax
        test ecx, ecx
        jne ar_LBB37_10
        lea rdi, [ar_L_str_76]
ar_LBB37_6:
        xor esi, esi
        call error
        push 1
        pop rax
        jmp ar_LBB37_10
ar_LBB37_9:
        add r14, rax
        lea rsi, [rbp - 320]
        mov rdi, r14
        mov edx, r15d
        call copy
        add dword[rbx], r15d
        xor eax, eax
ar_LBB37_10:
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
ar_LBB38_1:
        cmp r12, r13
        je ar_LBB38_2
        cmp dword[r15 + 28], 0
        jne ar_LBB38_6
        mov rdi, qword[r15]
        mov rsi, r14
        call matches
        test eax, eax
        je ar_LBB38_6
        dec ebx
        je ar_LBB38_7
ar_LBB38_6:
        inc r13
        add r15, 64
        jmp ar_LBB38_1
ar_LBB38_2:
        push -1
        pop rax
ar_LBB38_8:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ar_LBB38_7:
        mov eax, r13d
        jmp ar_LBB38_8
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
ar_LBB39_1:
        cmp r14, qword[rbp - 56]
        je ar_LBB39_2
        lea rax, [extraction]
        mov eax, dword[rax + 4*r14]
        shl rax, 6
        mov r13, qword[rax + rcx]
        cmp byte[preserve_dates], 1
        jne ar_LBB39_8
        mov rdi, qword[rax + rcx + 48]
        lea rsi, [rbp - 92]
        call fat_stamp
        test eax, eax
        je ar_LBB39_7
ar_LBB39_8:
        mov rdi, r13
        call base
        mov r12, rax
        mov rdi, qword[target]
        call base
        mov rdi, r12
        mov rsi, rax
        call folded
        test eax, eax
        jne ar_LBB39_9
        test rbx, rbx
        je ar_LBB39_13
        mov rdi, rbx
        call base
        mov rdi, r12
        mov rsi, rax
        call folded
        test eax, eax
        jne ar_LBB39_12
ar_LBB39_13:
        mov rdi, r13
        call response_alias
        test eax, eax
        jne ar_LBB39_14
        mov rdi, r13
        push 1
        pop rsi
        call extract_path
        test rax, rax
        je ar_LBB39_16
        mov qword[rbp - 80], r14
        xor r14d, r14d
ar_LBB39_18:
        movsx ecx, byte[rax]
        test ecx, ecx
        je ar_LBB39_20
        imul edx, r14d, 31
        lea esi, [rcx - 97]
        lea edi, [rcx - 32]
        cmp sil, 26
        movzx r14d, dil
        cmovae r14d, ecx
        add r14d, edx
        inc rax
        jmp ar_LBB39_18
ar_LBB39_20:
        lea rax, [extract.hash]
        mov rcx, qword[rbp - 80]
        mov dword[rax + 4*rcx], r14d
        xor ebx, ebx
ar_LBB39_21:
        cmp r15, rbx
        je ar_LBB39_28
        lea rax, [extract.hash]
        cmp r14d, dword[rbx + rax]
        jne ar_LBB39_41
        lea rax, [extraction]
        mov eax, dword[rbx + rax]
        shl rax, 6
        lea rcx, [members]
        mov r12, qword[rax + rcx]
        mov rdi, r13
        mov rsi, r12
        call same
        test eax, eax
        jne ar_LBB39_41
        mov rdi, r13
        mov rsi, r12
        call same_path
        test eax, eax
        jne ar_LBB39_25
ar_LBB39_41:
        add rbx, 4
        jmp ar_LBB39_21
ar_LBB39_28:
        mov r14, qword[rbp - 80]
        inc r14
        add r15, 4
        lea rcx, [members]
        mov rbx, qword[rbp - 88]
        jmp ar_LBB39_1
ar_LBB39_25:
        lea rdi, [ar_L_str_82]
ar_LBB39_26:
        mov rsi, r13
        call error
ar_LBB39_27:
        mov eax, dword[rbp - 44]
        add rsp, 56
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ar_LBB39_2:
        xor ebx, ebx
ar_LBB39_3:
        cmp qword[rbp - 56], rbx
        je ar_LBB39_4
        mov rax, qword[rbp - 72]
        mov r14d, dword[rax]
        shl r14, 6
        lea r15, [members]
        lea r13, [r15 + r14]
        mov rdi, qword[r14 + r15]
        xor esi, esi
        call extract_path
        test rax, rax
        je ar_LBB39_31
        mov r12, rax
        mov rsi, qword[r14 + r15 + 8]
        mov edx, dword[r14 + r15 + 16]
        mov rdi, rax
        xor ecx, ecx
        call publish
        test eax, eax
        je ar_LBB39_31
        cmp byte[preserve_dates], 1
        jne ar_LBB39_38
        lea rax, [members]
        mov rdi, qword[r14 + rax + 48]
        lea rsi, [rbp - 60]
        call fat_stamp
        test eax, eax
        je ar_LBB39_35
        mov edx, dword[rbp - 60]
        push 16
        pop rdi
        mov rsi, r12
        xor ecx, ecx
        call ar_mutate
        test rax, rax
        jne ar_LBB39_35
ar_LBB39_38:
        cmp dword[verbose], 0
        je ar_LBB39_40
        mov rsi, qword[r13]
        push 120
        pop rdi
        call action
ar_LBB39_40:
        inc rbx
        add qword[rbp - 72], 4
        jmp ar_LBB39_3
ar_LBB39_9:
        lea rdi, [ar_L_str_79]
        jmp ar_LBB39_26
ar_LBB39_14:
        lea rdi, [ar_L_str_80]
        jmp ar_LBB39_26
ar_LBB39_16:
        lea rdi, [ar_L_str_81]
        jmp ar_LBB39_26
ar_LBB39_12:
        lea rdi, [ar_L_str_73]
        jmp ar_LBB39_26
ar_LBB39_31:
        cmp rbx, qword[rbp - 56]
        setb bl
        mov rsi, qword[r13]
        lea rdi, [ar_L_str_83]
        jmp ar_LBB39_36
ar_LBB39_7:
        lea rdi, [ar_L_str_78]
        jmp ar_LBB39_26
ar_LBB39_4:
        xor ebx, ebx
        jmp ar_LBB39_37
ar_LBB39_35:
        cmp rbx, qword[rbp - 56]
        setb bl
        mov rsi, qword[r13]
        lea rdi, [ar_L_str_84]
ar_LBB39_36:
        call error
ar_LBB39_37:
        movzx eax, bl
        mov dword[rbp - 44], eax
        jmp ar_LBB39_27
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
        je ar_LBB41_4
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov rbx, rsi
        test rsi, rsi
        je ar_LBB41_3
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
ar_LBB41_3:
        pop rbx
        pop r14
        pop rbp
ar_LBB41_4:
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
        jne ar_LBB43_3
        lea rdi, [ar_L_str_71]
        xor esi, esi
        jmp ar_LBB43_2
ar_LBB43_3:
        mov r14d, edx
        mov rbx, rdi
        mov rdi, rsi
        mov esi, edx
        call retain
        test rax, rax
        je ar_LBB43_4
        mov edi, dword[count]
        lea ecx, [rdi + 1]
        mov dword[count], ecx
        mov rsi, rbx
        mov rdx, rax
        mov ecx, r14d
        call mri_set
        xor eax, eax
        jmp ar_LBB43_6
ar_LBB43_4:
        lea rdi, [ar_L_str_72]
        mov rsi, rbx
ar_LBB43_2:
        call error
        push 1
        pop rax
ar_LBB43_6:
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
        jae ar_LBB44_1
        mov eax, dword[count]
        shl rax, 6
        xor r15d, r15d
        lea rcx, [members]
        xor edx, edx
        mov esi, r14d
ar_LBB44_3:
        cmp rax, rdx
        je ar_LBB44_6
        mov edi, dword[rdx + rcx + 16]
        mov r8d, 67108864
        sub r8d, esi
        cmp edi, r8d
        ja ar_LBB44_12
        add esi, edi
        add rdx, 64
        jmp ar_LBB44_3
ar_LBB44_1:
        mov r12, qword[storage]
        jmp ar_LBB44_11
ar_LBB44_6:
        mov qword[rbp - 56], r9
        mov edi, 67108864
        call sparse
        xor r15d, r15d
        test rax, rax
        je ar_LBB44_12
        mov r12, rax
        mov dword[rbp - 44], r14d
        and dword[used], 0
        lea r14, [members+16]
        xor ebx, ebx
ar_LBB44_8:
        mov eax, dword[count]
        cmp rbx, rax
        jae ar_LBB44_10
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
        jmp ar_LBB44_8
ar_LBB44_10:
        mov rdi, qword[storage]
        call release
        mov qword[storage], r12
        mov ebx, dword[used]
        mov r14d, dword[rbp - 44]
        mov r9, qword[rbp - 56]
ar_LBB44_11:
        mov r15d, ebx
        add r15, r12
        mov rdi, r15
        mov rsi, r9
        mov edx, r14d
        call copy
        add ebx, r14d
        mov dword[used], ebx
ar_LBB44_12:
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
        je ar_LBB45_2
        mov r15, rsi
        mov rdi, rsi
        mov dword[rbp - 44], ecx
        call length
        lea edx, [rax + 1]
        mov rdi, r12
        mov rsi, r15
        call copy
        mov ecx, dword[rbp - 44]
ar_LBB45_2:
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
        push r14
        push rbx
        mov rbx, rsi
        cmp byte[full_path], 1
        jne ar_LBB46_3
        mov rsi, rbx
        jmp ar_LBB46_2
ar_LBB46_3:
        call base
        mov r14, rax
        mov rdi, rbx
        call base
        mov rdi, r14
        mov rsi, rax
ar_LBB46_2:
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
        je ar_LBB47_1
        mov ecx, 86400
        mov rax, rdi
        xor edx, edx
        div rcx
        mov r14, rax
        xor eax, eax
        lea rcx, [rdi - 315532800]
        shr rcx, 7
        cmp rcx, 31556924
        ja ar_LBB47_10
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
ar_LBB47_4:
        lea edi, [r15 + 2]
        call year_start
        add r12d, 33554432
        inc r15d
        cmp eax, r14d
        jbe ar_LBB47_4
        mov edi, r15d
        call year_start
        mov eax, eax
        sub r14, rax
        mov ebx, 2097152
ar_LBB47_6:
        mov qword[rbp - 48], r14
        mov edi, r15d
        mov esi, r13d
        call month_days
        mov eax, eax
        sub r14, rax
        jb ar_LBB47_8
        inc r13d
        add ebx, 2097152
        jmp ar_LBB47_6
ar_LBB47_1:
        xor ecx, ecx
        jmp ar_LBB47_9
ar_LBB47_8:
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
ar_LBB47_9:
        mov dword[rsi], ecx
        push 1
        pop rax
ar_LBB47_10:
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
        jne ar_LBB48_3
ar_LBB48_1:
        xor r14d, r14d
        jmp ar_LBB48_2
ar_LBB48_3:
        mov r15d, esi
        lea rbx, [extract_path.buf+2]
        xor r14d, r14d
        xor esi, esi
        mov rdx, rbx
        call absolute_path
        test eax, eax
        je ar_LBB48_2
        lea r12, [working_dir]
        lea rsi, [ar_L_str_85]
        mov rdi, r12
        call same
        test eax, eax
        je ar_LBB48_5
        mov word[extract_path.buf], 14896
        lea rax, [extract_path.buf]
        mov qword[rbp - 56], rax
        push 1
        pop r13
        jmp ar_LBB48_7
ar_LBB48_5:
        mov qword[rbp - 56], rbx
        lea rdi, [working_dir]
        lea rsi, [ar_L_str_86]
        call same
        mov r13d, eax
ar_LBB48_7:
        test r15d, r15d
        je ar_LBB48_8
        mov r14, qword[rbp - 56]
        mov rdi, r14
        call length
        cmp eax, 4095
        ja ar_LBB48_1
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
        lea rsi, [ar_L_str_85]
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
ar_LBB48_11:
        cmp r15, qword[rbp - 72]
        ja ar_LBB48_8
        movzx ebx, byte[r15]
        cmp ebx, 47
        je ar_LBB48_14
        test ebx, ebx
        jne ar_LBB48_43
ar_LBB48_14:
        mov byte[r15], 0
        test r13d, r13d
        mov r13, qword[rbp - 56]
        je ar_LBB48_35
        mov rdi, r12
        lea rsi, [ar_L_str_87]
        call folded
        test eax, eax
        jne ar_LBB48_2
        mov rdi, r12
        lea rsi, [ar_L_str_88]
        call folded
        test eax, eax
        jne ar_LBB48_2
        mov rdi, r12
        lea rsi, [ar_L_str_89]
        call folded
        test eax, eax
        jne ar_LBB48_2
        mov rdi, r12
        call length
        mov eax, eax
        mov rcx, qword[rbp - 64]
        lea rdx, [rcx + rax]
        xor ecx, ecx
ar_LBB48_19:
        cmp rax, rcx
        je ar_LBB48_20
        mov sil, byte[rdx]
        add sil, -48
        inc rcx
        dec rdx
        cmp sil, 10
        jb ar_LBB48_19
        mov edx, eax
        sub edx, ecx
        inc edx
        jmp ar_LBB48_23
ar_LBB48_20:
        xor edx, edx
ar_LBB48_23:
        cmp edx, eax
        je ar_LBB48_35
        mov r13d, edx
        mov al, byte[r12 + r13]
        mov byte[rbp - 41], al
        mov byte[r12 + r13], 0
        mov rdi, r12
        lea rsi, [ar_L_str_90]
        call folded
        test eax, eax
        jne ar_LBB48_33
        mov rdi, r12
        lea rsi, [ar_L_str_91]
        call folded
        test eax, eax
        jne ar_LBB48_33
        mov rdi, r12
        lea rsi, [ar_L_str_92]
        call folded
        test eax, eax
        jne ar_LBB48_33
        mov rdi, r12
        lea rsi, [ar_L_str_93]
        call folded
        test eax, eax
        jne ar_LBB48_33
        mov rdi, r12
        lea rsi, [ar_L_str_94]
        call folded
        test eax, eax
        jne ar_LBB48_33
        mov rdi, r12
        lea rsi, [ar_L_str_95]
        call folded
        test eax, eax
        jne ar_LBB48_33
        mov rdi, r12
        lea rsi, [ar_L_str_96]
        call folded
        test eax, eax
        jne ar_LBB48_33
        mov rdi, r12
        lea rsi, [ar_L_str_97]
        call folded
        test eax, eax
        jne ar_LBB48_33
        mov rdi, r12
        lea rsi, [ar_L_str_98]
        call folded
        test eax, eax
        jne ar_LBB48_33
        mov rdi, r12
        lea rsi, [ar_L_str_99]
        call folded
        mov cl, byte[rbp - 41]
        mov byte[r12 + r13], cl
        test eax, eax
        mov r13, qword[rbp - 56]
        jne ar_LBB48_2
ar_LBB48_35:
        push 19
        pop rdi
        mov rsi, r13
        xor edx, edx
        xor ecx, ecx
        call ar_mutate
        test rax, rax
        jns ar_LBB48_2
        push 34
        pop rdi
        mov rsi, r13
        lea rdx, [rbp - 112]
        push 40
        pop rcx
        call ar_mutate
        test bl, bl
        je ar_LBB48_39
        test rax, rax
        jne ar_LBB48_1
        test byte[rbp - 112], 16
        jne ar_LBB48_42
        jmp ar_LBB48_1
ar_LBB48_39:
        cmp rax, -3
        je ar_LBB48_42
        test rax, rax
        jne ar_LBB48_1
        test byte[rbp - 112], 16
        jne ar_LBB48_1
ar_LBB48_42:
        mov byte[r15], bl
        xor r13d, r13d
ar_LBB48_43:
        inc r15
        jmp ar_LBB48_11
ar_LBB48_8:
        mov r14, qword[rbp - 56]
ar_LBB48_2:
        mov rax, r14
        add rsp, 72
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ar_LBB48_33:
        mov al, byte[rbp - 41]
        mov byte[r12 + r13], al
        jmp ar_LBB48_1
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
ar_LBB51_1:
        cmp r15d, r14d
        je ar_LBB51_2
        mov edi, r14d
        mov esi, ebx
        call exchange
        inc r14d
        dec ebx
        jmp ar_LBB51_1
ar_LBB51_2:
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
        je ar_LBB52_3
        cmp rax, -3
        jne ar_LBB52_20
        xor ebx, ebx
        cmp qword[rbp - 48], 0
        setne bl
        add ebx, ebx
        jmp ar_LBB52_20
ar_LBB52_3:
        mov qword[rbp - 64], r14
        test byte[rbp - 112], 16
        jne ar_LBB52_20
        test r13, r13
        je ar_LBB52_12
        and qword[rbp - 56], 0
        cmp dword[real_dates], 0
        je ar_LBB52_8
        mov rdi, qword[rbp - 88]
        lea rsi, [rbp - 56]
        call file_seconds
        test eax, eax
        je ar_LBB52_20
        mov rax, qword[rbp - 56]
        jmp ar_LBB52_9
ar_LBB52_8:
        xor eax, eax
ar_LBB52_9:
        mov rcx, qword[rbp - 48]
        test rcx, rcx
        je ar_LBB52_11
        cmp rax, qword[rcx + 48]
        jbe ar_LBB52_17
ar_LBB52_11:
        mov qword[r13], rax
ar_LBB52_12:
        mov r14, qword[rbp - 80]
        cmp r14, 67108864
        ja ar_LBB52_20
        mov eax, 134217728
        sub eax, dword[allocated]
        cmp r14, rax
        ja ar_LBB52_20
        mov edi, r14d
        call reserve
        test rax, rax
        je ar_LBB52_20
        mov r13, rax
        mov rdi, r12
        mov rsi, rax
        mov rdx, r14
        call load_bounded
        cmp rax, r14
        jne ar_LBB52_19
        add dword[allocated], r14d
        mov rax, qword[rbp - 64]
        mov qword[rax], r13
        mov dword[r15], r14d
        push 1
        jmp ar_LBB52_18
ar_LBB52_17:
        push 2
ar_LBB52_18:
        pop rbx
        jmp ar_LBB52_20
ar_LBB52_19:
        mov rdi, r13
        call release
ar_LBB52_20:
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
        jne ar_LBB53_3
        mov edi, 67108864
        call sparse
        mov rbx, rax
        mov qword[thin_store], rax
        test rax, rax
        je ar_LBB53_2
ar_LBB53_3:
        mov r12d, dword[thin_used]
        mov eax, 67108864
        sub eax, r12d
        cmp eax, r14d
        jae ar_LBB53_4
ar_LBB53_2:
        xor ebx, ebx
        jmp ar_LBB53_5
ar_LBB53_4:
        add rbx, r12
        mov rdi, rbx
        mov rsi, r15
        mov edx, r14d
        call copy
        add r14d, r12d
        mov dword[thin_used], r14d
ar_LBB53_5:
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
        je ar_LBB54_9
        mov r15d, ecx
        mov qword[rbp - 56], r13
        mov r14, r13
        shl r14, 6
        mov qword[rbp - 48], rsi
        mov r12, rsi
        shl r12, 6
        mov qword[rbp - 72], r12
        xor r13d, r13d
ar_LBB54_2:
        cmp r14, r13
        je ar_LBB54_3
        cmp al, 109
        jne ar_LBB54_6
        cmp qword[rbp - 72], r13
        je ar_LBB54_15
ar_LBB54_6:
        lea rcx, [members]
        mov rdi, qword[r13 + rcx]
        mov rsi, qword[rbp - 64]
        mov r12d, eax
        call matches
        test eax, eax
        mov eax, r12d
        jne ar_LBB54_7
ar_LBB54_15:
        inc r15d
        add r13, 64
        jmp ar_LBB54_2
ar_LBB54_3:
        mov r13, qword[rbp - 56]
        jmp ar_LBB54_8
ar_LBB54_7:
        mov r13d, r15d
ar_LBB54_8:
        mov rsi, qword[rbp - 48]
ar_LBB54_9:
        cmp ebx, r13d
        sbb r13d, 0
        cmp r13d, ebx
        je ar_LBB54_14
        shl rsi, 6
        lea r15, [members]
        add rsi, r15
        lea rdi, [rbp - 136]
        push 64
        pop r14
        mov edx, r14d
        call copy
ar_LBB54_11:
        cmp ebx, r13d
        je ar_LBB54_13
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
        jmp ar_LBB54_11
ar_LBB54_13:
        mov eax, r13d
        shl rax, 6
        add r15, rax
        lea rsi, [rbp - 136]
        push 64
        pop rdx
        mov rdi, r15
        call copy
ar_LBB54_14:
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
        je ar_LBB55_17
        test r14, r14
        je ar_LBB55_2
        lea r15, [new_ref.parent]
        xor ebx, ebx
        mov rdi, r14
        xor esi, esi
        mov rdx, r15
        call absolute_path
        test eax, eax
        jne ar_LBB55_4
        jmp ar_LBB55_17
ar_LBB55_2:
        xor r15d, r15d
ar_LBB55_4:
        lea rdx, [new_ref.file]
        mov rdi, r12
        mov rsi, r15
        call absolute_path
        test eax, eax
        je ar_LBB55_5
        lea r15, [new_ref.dest]
        lea r14, [new_ref.file]
        mov rdi, r15
        mov rsi, r14
        call folded
        xor ebx, ebx
        test eax, eax
        jne ar_LBB55_17
        cmp byte[r12], 47
        je ar_LBB55_15
        push 1
        pop r13
        push 2
        pop rax
        lea r14, [new_ref.file]
ar_LBB55_9:
        lea edx, [rax - 1]
        mov cl, byte[rdx + r14]
        test cl, cl
        je ar_LBB55_11
        cmp cl, byte[rdx + r15]
        jne ar_LBB55_11
        cmp cl, 47
        cmove r13d, eax
        inc eax
        jmp ar_LBB55_9
ar_LBB55_11:
        xor ebx, ebx
        mov r12d, r13d
ar_LBB55_12:
        mov eax, r12d
        movzx eax, byte[rax + r15]
        cmp eax, 47
        je ar_LBB55_18
        test eax, eax
        jne ar_LBB55_20
        jmp ar_LBB55_14
ar_LBB55_18:
        cmp ebx, 252
        ja ar_LBB55_5
        mov eax, ebx
        lea rdi, [rax + rbp]
        add rdi, -304
        lea rsi, [ar_L_str_103]
        push 3
        pop rdx
        call copy
        add ebx, 3
ar_LBB55_20:
        inc r12d
        jmp ar_LBB55_12
ar_LBB55_14:
        mov eax, r13d
        add r14, rax
ar_LBB55_15:
        mov rdi, r14
        call length
        lea r15d, [rax + rbx]
        cmp r15d, 255
        jbe ar_LBB55_16
ar_LBB55_5:
        xor ebx, ebx
ar_LBB55_17:
        mov rax, rbx
        add rsp, 264
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ar_LBB55_16:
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
        jmp ar_LBB55_17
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
        je ar_LBB56_1
        mov r12, rcx
        mov r13d, edx
        mov r14, rdi
        mov dword[rbp - 44], r8d
        mov qword[rbp - 56], r9
        mov rbx, rdi
        test edx, edx
        je ar_LBB56_7
        mov r15, rsi
        mov rdi, rsi
        call length
        lea esi, [rax + 1]
        mov rdi, r15
        call thin_keep
        mov rbx, rax
        test rax, rax
        je ar_LBB56_6
ar_LBB56_7:
        cmp byte[rbp + 16], 113
        jne ar_LBB56_12
        push -1
        pop r15
ar_LBB56_9:
        mov eax, dword[count]
        test r15d, r15d
        jns ar_LBB56_16
        cmp eax, 4096
        jne ar_LBB56_16
        lea rdi, [ar_L_str_71]
        jmp ar_LBB56_2
ar_LBB56_1:
        lea rdi, [ar_L_str_104]
ar_LBB56_2:
        xor esi, esi
        jmp ar_LBB56_3
ar_LBB56_12:
        push 1
        pop rsi
        mov rdi, rbx
        call locate
        mov r15d, eax
        cmp byte[newer_only], 1
        jne ar_LBB56_9
        test r15d, r15d
        js ar_LBB56_9
        mov eax, r15d
        shl rax, 6
        lea rcx, [members]
        mov rdx, qword[rbp - 56]
        cmp qword[rax + rcx + 48], rdx
        jb ar_LBB56_9
        mov dword[rax + rcx + 28], 1
        xor r12d, r12d
        jmp ar_LBB56_23
ar_LBB56_16:
        mov rdi, r12
        mov ecx, r15d
        test r15d, r15d
        jns ar_LBB56_18
        lea ecx, [rax + 1]
        mov dword[count], ecx
        mov ecx, eax
ar_LBB56_18:
        mov r12d, ecx
        mov esi, dword[rbp - 44]
        call thin_keep
        mov rcx, r12
        shl rcx, 6
        lea rsi, [members]
        mov qword[rcx + rsi + 8], rax
        test rax, rax
        je ar_LBB56_6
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
        je ar_LBB56_21
        mov ecx, dword[rbp + 32]
        movsx esi, byte[rbp + 16]
        call reposition
ar_LBB56_21:
        cmp dword[verbose], 0
        je ar_LBB56_23
        test r15d, r15d
        push 97
        pop rax
        push 114
        pop rdi
        cmovs edi, eax
        mov rsi, rbx
        call action
        jmp ar_LBB56_23
ar_LBB56_6:
        lea rdi, [ar_L_str_105]
        mov rsi, r14
ar_LBB56_3:
        call error
        push 1
        pop r12
ar_LBB56_23:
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
        je ar_LBB57_180
        xor r13d, r13d
        cmp r14d, 20
        jb ar_LBB57_274
        mov qword[rbp - 112], r12
        movzx r12d, word[rbx]
        test r12w, r12w
        je ar_LBB57_3
        cmp word[rbx + 16], 0
        jne ar_LBB57_274
        movzx eax, word[rbx + 18]
        test ax, 8194
        jne ar_LBB57_274
        movzx eax, word[rbx + 2]
        cmp ax, -257
        ja ar_LBB57_274
        push 20
        pop r9
        lea rcx, [rbx + 12]
        lea rsi, [rbx + 8]
        movzx r8d, ax
        push 18
        pop r10
        mov dword[rbp - 64], 65534
ar_LBB57_45:
        test r8d, r8d
        je ar_LBB57_274
        mov eax, r14d
        sub eax, r9d
        xor r13d, r13d
        push 40
        pop rdi
        xor edx, edx
        div edi
        cmp r8d, eax
        ja ar_LBB57_274
        mov eax, dword[rsi]
        mov esi, dword[rcx]
        mov qword[rbp - 56], rax
        test rax, rax
        jne ar_LBB57_49
        test esi, esi
        jne ar_LBB57_274
ar_LBB57_49:
        imul ecx, r8d, 40
        add ecx, r9d
        mov rdx, qword[rbp - 56]
        test rdx, rdx
        je ar_LBB57_50
        lea eax, [r14 - 4]
        xor r13d, r13d
        cmp edx, eax
        ja ar_LBB57_274
        mov dword[rbp - 100], ecx
        cmp edx, ecx
        jb ar_LBB57_274
        mov ecx, r14d
        mov rdi, qword[rbp - 56]
        sub ecx, edi
        lea eax, [rcx - 4]
        xor r13d, r13d
        xor edx, edx
        div r10d
        cmp esi, eax
        ja ar_LBB57_274
        lea rdx, [rbx + rdi]
        mov eax, esi
        imul eax, r10d
        mov edi, dword[rax + rdx]
        cmp edi, 4
        jb ar_LBB57_274
        sub ecx, eax
        cmp edi, ecx
        ja ar_LBB57_274
        add rdx, rax
        cmp edi, 4
        mov qword[rbp - 152], rdx
        jne ar_LBB57_58
        push 4
        pop rax
        mov qword[rbp - 136], rax
        jmp ar_LBB57_59
ar_LBB57_180:
        push 1
        pop r13
        mov rax, 282584257676671
        mov qword[rbp - 168], rax
        cmp r14d, 4
        jb ar_LBB57_181
        lea rsi, [rbp - 168]
        push 4
        pop rdx
        mov rdi, rbx
        call equal
        test eax, eax
        je ar_LBB57_181
        xor r13d, r13d
        cmp r14d, 64
        jb ar_LBB57_274
        lea rsi, [rbp - 168]
        push 7
        pop rdx
        mov rdi, rbx
        call equal
        test eax, eax
        je ar_LBB57_274
        cmp word[rbx + 16], 1
        jne ar_LBB57_274
        cmp word[rbx + 18], 62
        jne ar_LBB57_274
        cmp dword[rbx + 20], 1
        jne ar_LBB57_274
        cmp word[rbx + 52], 64
        jne ar_LBB57_274
        cmp word[rbx + 58], 64
        jne ar_LBB57_274
        mov rsi, qword[rbx + 40]
        mov rax, r14
        sub rax, rsi
        setb cl
        cmp rsi, 64
        jb ar_LBB57_274
        test cl, cl
        jne ar_LBB57_274
        cmp rax, 64
        jb ar_LBB57_274
        mov qword[rbp - 112], r12
        add rsi, rbx
        movzx r12d, word[rbx + 60]
        movzx edi, word[rbx + 62]
        test r12, r12
        je ar_LBB57_194
        cmp r12w, -257
        ja ar_LBB57_274
        cmp qword[rsi + 32], 0
        jne ar_LBB57_274
        jmp ar_LBB57_197
ar_LBB57_181:
ar_LBB57_274:
        mov eax, r13d
        add rsp, 136
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ar_LBB57_3:
        cmp word[rbx + 6], -31132
        jne ar_LBB57_274
        movzx eax, word[rbx + 4]
        test ax, ax
        je ar_LBB57_5
        cmp r14d, 56
        jb ar_LBB57_274
        cmp ax, 1
        je ar_LBB57_274
        lea rdi, [rbx + 12]
        lea rsi, [coff_exports.big_uuid]
        push 16
        pop rdx
        call equal
        test eax, eax
        je ar_LBB57_274
        cmp dword[rbx + 28], 0
        jne ar_LBB57_274
        cmp dword[rbx + 32], 0
        jne ar_LBB57_274
        cmp dword[rbx + 36], 0
        jne ar_LBB57_274
        cmp dword[rbx + 40], 0
        jne ar_LBB57_274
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
        jmp ar_LBB57_45
ar_LBB57_5:
        mov eax, dword[rbx + 12]
        lea ecx, [r14 - 20]
        cmp eax, ecx
        ja ar_LBB57_274
        add rax, 20
        cmp r14d, eax
        jbe ar_LBB57_12
        test r14b, 7
        jne ar_LBB57_274
        mov ecx, r14d
        sub ecx, eax
        cmp ecx, 7
        ja ar_LBB57_274
        mov rcx, rax
ar_LBB57_10:
        cmp r14, rcx
        je ar_LBB57_12
        cmp byte[rbx + rcx], 10
        lea rcx, [rcx + 1]
        je ar_LBB57_10
        jmp ar_LBB57_274
ar_LBB57_12:
        movzx edx, word[rbx + 18]
        cmp edx, 19
        ja ar_LBB57_274
        mov r12d, edx
        and r12d, 3
        cmp r12d, 3
        je ar_LBB57_274
        cmp dx, 3
        ja ar_LBB57_16
        cmp word[rbx + 16], 0
        je ar_LBB57_274
ar_LBB57_16:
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
ar_LBB57_17:
        cmp edx, ecx
        je ar_LBB57_18
        mov r9d, edi
        cmp edi, eax
        mov r8d, eax
        cmova r8d, edi
ar_LBB57_25:
        cmp r9, rsi
        jae ar_LBB57_29
        cmp byte[rbx + r9], 0
        je ar_LBB57_28
        inc r9
        jmp ar_LBB57_25
ar_LBB57_28:
        mov r8d, r9d
ar_LBB57_29:
        mov r9d, r8d
        sub r9d, edi
        je ar_LBB57_30
        cmp r8d, eax
        je ar_LBB57_30
        test edx, edx
        cmove r14d, r9d
        inc r8d
        inc edx
        mov edi, r8d
        jmp ar_LBB57_17
ar_LBB57_50:
        mov dword[rbp - 100], ecx
        xor eax, eax
        mov qword[rbp - 136], rax
        xor eax, eax
        mov qword[rbp - 152], rax
ar_LBB57_59:
        mov rax, qword[coff_marks]
        test rax, rax
        mov dword[rbp - 104], r8d
        mov dword[rbp - 116], r9d
        mov dword[rbp - 128], r10d
        jne ar_LBB57_61
        mov edi, 12116878
        mov r13, rsi
        call sparse
        mov rsi, r13
        mov qword[coff_marks], rax
        test rax, rax
        je ar_LBB57_273
ar_LBB57_61:
        lea edi, [r14 + 7]
        shr edi, 3
        xor ecx, ecx
        mov edx, dword[rbp - 100]
ar_LBB57_62:
        cmp rdi, rcx
        je ar_LBB57_63
        mov byte[rax + rcx], 0
        inc rcx
        jmp ar_LBB57_62
ar_LBB57_63:
        mov qword[rbp - 88], rax
        mov qword[rbp - 80], rsi
        xor r13d, r13d
        mov edi, r14d
        xor esi, esi
        call claim
        test eax, eax
        je ar_LBB57_274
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
        je ar_LBB57_274
        mov rdi, qword[rbp - 56]
        add rdi, rbx
        mov esi, r11d
        xor r9d, r9d
        mov qword[rbp - 56], rdi
        mov qword[rbp - 144], rsi
ar_LBB57_66:
        mov rax, qword[rbp - 80]
        mov edx, eax
        sub edx, r9d
        jbe ar_LBB57_67
        mov eax, r9d
        imul eax, r11d
        add rax, rdi
        mov ecx, r8d
        test r12w, r12w
        je ar_LBB57_76
        movzx r8d, word[rax + 12]
        jmp ar_LBB57_78
ar_LBB57_76:
        mov r8d, dword[rax + 12]
ar_LBB57_78:
        mov dword[rbp - 48], r8d
        movzx r8d, byte[rax + rsi - 1]
        xor r13d, r13d
        mov r11, r8
        mov qword[rbp - 96], r8
        cmp edx, r8d
        jbe ar_LBB57_274
        movzx esi, byte[rax + rsi - 2]
        mov edx, dword[rax + 8]
        mov r8d, dword[rbp - 48]
        cmp r8d, ecx
        jbe ar_LBB57_81
        mov ecx, r8d
        cmp r8d, dword[rbp - 64]
        jb ar_LBB57_274
ar_LBB57_81:
        mov edi, r9d
        mov byte[r10 + rdi + 8388608], 1
        mov qword[rbp - 72], r9
        lea r8d, [r9 + 1]
        xor r9d, r9d
ar_LBB57_82:
        cmp qword[rbp - 96], r9
        je ar_LBB57_83
        lea r10d, [r8 + r9]
        mov r11, qword[rbp - 88]
        mov byte[r11 + r10 + 8388608], 0
        mov r10, qword[rbp - 88]
        inc r9
        jmp ar_LBB57_82
ar_LBB57_83:
        mov r8d, dword[rax]
        mov rcx, rax
        test r8d, r8d
        mov r11d, dword[rbp - 128]
        jne ar_LBB57_87
        mov r8d, dword[rax + 4]
        cmp r8, 4
        jb ar_LBB57_274
        cmp r8d, dword[rbp - 136]
        jae ar_LBB57_274
        mov r9, qword[rbp - 152]
        lea rcx, [r9 + r8]
        mov r8b, byte[r9 + r8]
ar_LBB57_87:
        mov qword[rbp - 160], rcx
        test r8b, r8b
        mov ecx, dword[rbp - 116]
        mov r9, qword[rbp - 72]
        je ar_LBB57_274
        cmp esi, 105
        jne ar_LBB57_95
        cmp dword[rbp - 48], 0
        jne ar_LBB57_95
        test edx, edx
        jne ar_LBB57_95
        cmp dword[rbp - 96], 1
        mov r8d, dword[rbp - 104]
        jne ar_LBB57_274
        mov rsi, qword[rbp - 80]
        mov r9, qword[rbp - 144]
        cmp dword[rax + r9], esi
        jae ar_LBB57_274
        mov esi, dword[rax + r9 + 4]
        add esi, -5
        cmp esi, -4
        mov r9, qword[rbp - 72]
        jb ar_LBB57_274
        mov byte[r10 + rdi + 8388608], 2
ar_LBB57_107:
        mov esi, dword[rbp - 48]
        or edx, esi
        setne dl
        cmp esi, dword[rbp - 64]
        je ar_LBB57_118
        test dl, dl
        je ar_LBB57_118
        mov rdi, qword[rbp - 160]
        cmp rdi, rax
        je ar_LBB57_110
        mov r13, rdi
        call length
        mov rdx, r13
        mov ecx, eax
        jmp ar_LBB57_117
ar_LBB57_95:
        cmp esi, 3
        mov r8d, dword[rbp - 104]
        jne ar_LBB57_104
        cmp dword[rbp - 48], 0
        je ar_LBB57_104
        cmp dword[rbp - 48], r8d
        ja ar_LBB57_118
        cmp byte[rbp - 96], 1
        jne ar_LBB57_118
        mov rdx, qword[rbp - 144]
        cmp byte[rax + rdx + 14], 5
        jne ar_LBB57_118
        mov rsi, qword[rbp - 144]
        movzx edx, word[rax + rsi + 12]
        test r12w, r12w
        jne ar_LBB57_102
        movzx eax, word[rax + rsi + 16]
        shl eax, 16
        or eax, edx
        mov edx, eax
ar_LBB57_102:
        lea eax, [rdx - 1]
        cmp eax, r8d
        jae ar_LBB57_274
        cmp edx, dword[rbp - 48]
        jne ar_LBB57_118
        jmp ar_LBB57_274
ar_LBB57_104:
        cmp esi, 2
        je ar_LBB57_107
        cmp esi, 127
        je ar_LBB57_107
        cmp esi, 105
        je ar_LBB57_107
        jmp ar_LBB57_118
ar_LBB57_110:
        xor ecx, ecx
ar_LBB57_111:
        cmp rcx, 8
        je ar_LBB57_112
        cmp byte[rax + rcx], 0
        je ar_LBB57_113
        inc rcx
        jmp ar_LBB57_111
ar_LBB57_112:
        push 8
        pop rax
        mov ecx, eax
ar_LBB57_113:
        mov rdx, qword[rbp - 160]
ar_LBB57_117:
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
        je ar_LBB57_274
ar_LBB57_118:
        mov rax, qword[rbp - 96]
        add r9d, eax
        inc r9d
        mov rdi, qword[rbp - 56]
        mov rsi, qword[rbp - 144]
        jmp ar_LBB57_66
ar_LBB57_18:
        mov edx, ecx
        jmp ar_LBB57_19
ar_LBB57_30:
        mov edi, r8d
ar_LBB57_19:
        xor r13d, r13d
        cmp edx, ecx
        jb ar_LBB57_274
        cmp edi, eax
        jne ar_LBB57_274
        add rbx, 20
        push 1
        pop r8
        mov rdi, qword[rbp - 112]
        mov rsi, r15
        mov rdx, rbx
        mov ecx, r14d
        call add_symbol
        test eax, eax
        je ar_LBB57_274
        push 1
        pop rax
        mov r13d, eax
        cmp r12d, 1
        je ar_LBB57_274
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
ar_LBB57_58:
        mov qword[rbp - 136], rdi
        lea eax, [rdi - 1]
        cmp byte[rdx + rax], 0
        jne ar_LBB57_274
        jmp ar_LBB57_59
ar_LBB57_194:
        mov r12, qword[rsi + 32]
        cmp r12, 65280
        jb ar_LBB57_274
ar_LBB57_197:
        shr rax, 6
        cmp r12, rax
        ja ar_LBB57_274
        cmp edi, 65535
        je ar_LBB57_199
        cmp di, -257
        ja ar_LBB57_274
        cmp dword[rsi + 40], 0
        jne ar_LBB57_274
        jmp ar_LBB57_202
ar_LBB57_67:
        mov r9d, ecx
        xor eax, eax
ar_LBB57_68:
        cmp rax, qword[rbp - 80]
        je ar_LBB57_121
        cmp byte[r10 + rax + 8388608], 2
        jne ar_LBB57_120
        mov ecx, eax
        mov edx, eax
ar_LBB57_71:
        mov edx, edx
        movzx esi, byte[r10 + rdx + 8388608]
        cmp esi, 2
        jne ar_LBB57_72
        mov byte[r10 + rdx + 8388608], 3
        inc edx
        imul edx, r11d
        mov edx, dword[rdi + rdx]
        jmp ar_LBB57_71
ar_LBB57_72:
        cmp esi, 1
        jne ar_LBB57_273
ar_LBB57_73:
        mov ecx, ecx
        cmp byte[r10 + rcx + 8388608], 3
        jne ar_LBB57_120
        mov byte[r10 + rcx + 8388608], 1
        inc ecx
        imul ecx, r11d
        mov ecx, dword[rdi + rcx]
        jmp ar_LBB57_73
ar_LBB57_120:
        inc rax
        jmp ar_LBB57_68
ar_LBB57_199:
        mov edi, dword[rsi + 40]
        cmp edi, 65280
        jb ar_LBB57_274
ar_LBB57_202:
        cmp dword[rsi + 4], 0
        jne ar_LBB57_274
        cmp edi, r12d
        jae ar_LBB57_274
        xor r13d, r13d
        test edi, edi
        je ar_LBB57_205
        mov eax, edi
        mov rcx, rax
        shl rcx, 6
        cmp dword[rsi + rcx + 4], 3
        jne ar_LBB57_274
        jmp ar_LBB57_207
ar_LBB57_121:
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
ar_LBB57_122:
        mov rax, qword[rbp - 48]
        cmp rax, qword[rbp - 72]
        je ar_LBB57_123
        imul rcx, qword[rbp - 48], 40
        mov rax, qword[rbp - 64]
        mov qword[rbp - 56], rcx
        mov al, byte[rax + rcx]
        test al, al
        je ar_LBB57_124
        mov rcx, qword[rbp - 64]
        mov rdx, qword[rbp - 56]
        mov r15d, dword[rcx + rdx + 36]
        mov ecx, r15d
        and ecx, 15728640
        cmp ecx, 15728640
        je ar_LBB57_124
        mov rcx, qword[rbp - 64]
        mov rdx, qword[rbp - 56]
        mov esi, dword[rcx + rdx + 16]
        mov dword[rbp - 96], esi
        mov esi, dword[rcx + rdx + 20]
        cmp al, 47
        jne ar_LBB57_136
        xor eax, eax
        push 1
        pop rcx
ar_LBB57_129:
        cmp rcx, 8
        je ar_LBB57_133
        mov rdx, qword[rbp - 112]
        movzx edx, byte[rdx + rcx]
        test edx, edx
        je ar_LBB57_133
        lea edi, [rdx - 58]
        cmp dil, -10
        jb ar_LBB57_124
        imul eax, eax, 10
        add eax, edx
        add eax, -48
        inc rcx
        jmp ar_LBB57_129
ar_LBB57_133:
        cmp eax, 4
        jb ar_LBB57_124
        cmp eax, dword[rbp - 136]
        jae ar_LBB57_124
        mov eax, eax
        mov rcx, qword[rbp - 152]
        cmp byte[rcx + rax], 0
        je ar_LBB57_124
ar_LBB57_136:
        test esi, esi
        jne ar_LBB57_138
        mov ecx, r15d
        mov eax, r15d
        and ecx, 128
        jne ar_LBB57_140
ar_LBB57_138:
        mov edi, r14d
        mov edx, dword[rbp - 96]
        call claim
        test eax, eax
        je ar_LBB57_124
        mov rax, qword[rbp - 64]
        mov rcx, qword[rbp - 56]
        mov eax, dword[rax + rcx + 36]
ar_LBB57_140:
        mov rcx, qword[rbp - 64]
        mov rdx, qword[rbp - 56]
        mov esi, dword[rcx + rdx + 24]
        movzx r13d, word[rcx + rdx + 32]
        bt eax, 24
        jb ar_LBB57_141
        mov r12d, esi
        test r13d, r13d
        jne ar_LBB57_149
        xor r13d, r13d
        mov r12d, esi
        jmp ar_LBB57_155
ar_LBB57_141:
        mov eax, r14d
        sub eax, esi
        setb cl
        cmp r13d, 65535
        jne ar_LBB57_124
        cmp esi, dword[rbp - 100]
        jb ar_LBB57_124
        test cl, cl
        jne ar_LBB57_124
        cmp eax, 10
        jb ar_LBB57_124
        mov r13d, dword[rbx + rsi]
        cmp r13d, 65536
        jb ar_LBB57_124
        cmp dword[rbx + rsi + 4], 0
        jne ar_LBB57_124
        cmp word[rbx + rsi + 8], 0
        jne ar_LBB57_124
        dec r13d
        lea r12d, [rsi + 10]
ar_LBB57_149:
        cmp r12d, dword[rbp - 100]
        jb ar_LBB57_124
        cmp r14d, r12d
        jb ar_LBB57_124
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
        ja ar_LBB57_124
        or dl, cl
        je ar_LBB57_124
ar_LBB57_155:
        shr r15d, 24
        and r15d, 1
        add r15d, r13d
        imul edx, r15d, 10
        mov edi, r14d
        call claim
        test eax, eax
        je ar_LBB57_124
        mov eax, r12d
        add rax, rbx
        mov ecx, r13d
        imul rcx, rcx, 10
        xor edx, edx
ar_LBB57_157:
        cmp rcx, rdx
        je ar_LBB57_172
        mov r9d, edx
        and r9d, -2
        movzx r8d, word[rax + r9 + 8]
        test r8d, r8d
        je ar_LBB57_171
        mov edi, dword[rax + r9]
        mov esi, dword[rax + r9 + 4]
        push 8
        pop r10
        cmp r8d, 1
        je ar_LBB57_166
        cmp r8d, 10
        je ar_LBB57_165
        cmp r8d, 15
        jne ar_LBB57_164
        test rdx, rdx
        je ar_LBB57_124
        cmp word[rax + r9 - 2], 14
        je ar_LBB57_171
        jmp ar_LBB57_124
ar_LBB57_165:
        push 2
        pop r10
        jmp ar_LBB57_166
ar_LBB57_164:
        xor r9d, r9d
        cmp r8w, 12
        setne r9b
        lea r10d, [r9 + 2*r9]
        inc r10d
ar_LBB57_166:
        cmp r8w, 16
        ja ar_LBB57_124
        cmp esi, dword[rbp - 80]
        jae ar_LBB57_124
        mov r8d, dword[rbp - 96]
        sub r8d, edi
        setb dil
        mov r9, qword[rbp - 88]
        cmp byte[r9 + rsi + 8388608], 0
        je ar_LBB57_124
        test dil, dil
        jne ar_LBB57_124
        cmp r10d, r8d
        ja ar_LBB57_124
ar_LBB57_171:
        add rdx, 10
        jmp ar_LBB57_157
ar_LBB57_172:
        mov rax, qword[rbp - 64]
        mov rcx, qword[rbp - 56]
        movzx r12d, word[rax + rcx + 34]
        mov r15d, dword[rax + rcx + 28]
        imul edx, r12d, 6
        mov edi, r14d
        mov esi, r15d
        call claim
        test eax, eax
        je ar_LBB57_124
        add r15, qword[rbp - 128]
        imul rax, r12, 6
        xor ecx, ecx
ar_LBB57_174:
        cmp rax, rcx
        je ar_LBB57_179
        cmp word[r15 + rcx], 0
        jne ar_LBB57_178
        mov edx, dword[r15 + rcx - 4]
        cmp edx, dword[rbp - 80]
        jae ar_LBB57_124
        mov rsi, qword[rbp - 88]
        cmp byte[rsi + rdx + 8388608], 0
        je ar_LBB57_124
ar_LBB57_178:
        add rcx, 6
        jmp ar_LBB57_174
ar_LBB57_179:
        inc qword[rbp - 48]
        add qword[rbp - 112], 40
        jmp ar_LBB57_122
ar_LBB57_205:
        xor eax, eax
ar_LBB57_207:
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
ar_LBB57_208:
        mov rax, qword[rbp - 64]
        cmp rax, qword[rbp - 56]
        jae ar_LBB57_244
        mov r11, qword[rbp - 64]
        shl r11, 6
        mov eax, dword[rsi + r11 + 4]
        cmp eax, 8
        je ar_LBB57_212
        xor r13d, r13d
        mov rcx, r14
        sub rcx, qword[rsi + r11 + 24]
        jb ar_LBB57_274
        cmp qword[rsi + r11 + 32], rcx
        ja ar_LBB57_274
ar_LBB57_212:
        lea rcx, [rsi + r11]
        test edi, edi
        je ar_LBB57_214
        mov edx, dword[rcx]
        mov r8, qword[rbp - 48]
        cmp qword[r8], rdx
        jbe ar_LBB57_273
ar_LBB57_214:
        cmp eax, 2
        je ar_LBB57_222
        cmp eax, 18
        je ar_LBB57_230
        cmp eax, 4
        je ar_LBB57_236
        cmp eax, 9
        je ar_LBB57_236
        cmp eax, 3
        jne ar_LBB57_235
        mov rax, qword[rsi + r11 + 32]
        xor r13d, r13d
        test rax, rax
        je ar_LBB57_274
        mov rcx, qword[rsi + r11 + 24]
        cmp byte[rbx + rcx], 0
        jne ar_LBB57_274
        add rcx, rbx
        cmp byte[rcx + rax - 1], 0
        je ar_LBB57_235
        jmp ar_LBB57_274
ar_LBB57_236:
        xor ecx, ecx
        cmp eax, 4
        sete al
        mov r8d, dword[rsi + r11 + 40]
        xor r13d, r13d
        cmp r8d, r12d
        jae ar_LBB57_274
        shl r8, 6
        cmp dword[rsi + r8 + 4], 2
        jne ar_LBB57_274
        cmp dword[rsi + r11 + 44], r12d
        jae ar_LBB57_274
        mov cl, al
        lea ecx, [8*rcx + 16]
        mov r9, qword[rsi + r11 + 56]
        mov rax, rcx
        mov qword[rbp - 88], rcx
        mov eax, ecx
        cmp r9, rax
        jne ar_LBB57_274
        mov rcx, qword[rsi + r11 + 32]
        xor r13d, r13d
        mov rax, rcx
        xor edx, edx
        div r9
        test rdx, rdx
        jne ar_LBB57_274
        lea rax, [rsi + r11]
        add rax, 24
        mov qword[rbp - 96], rax
        add r8, rsi
        add r8, 32
        xor edx, edx
ar_LBB57_242:
        mov r9d, edx
        cmp rcx, r9
        jbe ar_LBB57_235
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
        ja ar_LBB57_242
        jmp ar_LBB57_274
ar_LBB57_230:
        xor r13d, r13d
        cmp qword[rbp - 72], 0
        jne ar_LBB57_274
        cmp qword[rsi + r11 + 8], 0
        jne ar_LBB57_274
        cmp dword[rsi + r11 + 44], 0
        jne ar_LBB57_274
        cmp qword[rsi + r11 + 56], 4
        jne ar_LBB57_274
        test byte[rsi + r11 + 24], 3
        mov qword[rbp - 72], rcx
        je ar_LBB57_235
        jmp ar_LBB57_274
ar_LBB57_222:
        xor r13d, r13d
        cmp qword[rbp - 80], 0
        jne ar_LBB57_274
        mov eax, dword[rsi + r11 + 40]
        test rax, rax
        je ar_LBB57_274
        cmp eax, r12d
        jae ar_LBB57_274
        shl rax, 6
        cmp dword[rsi + rax + 4], 3
        jne ar_LBB57_274
        mov rax, qword[rsi + r11 + 32]
        test rax, rax
        je ar_LBB57_274
        xor r13d, r13d
        xor edx, edx
        push 24
        pop r8
        div r8
        test rdx, rdx
        jne ar_LBB57_274
        cmp qword[rsi + r11 + 56], 24
        jne ar_LBB57_274
        mov edx, dword[rsi + r11 + 44]
        mov qword[rbp - 80], rcx
        cmp rax, rdx
        jb ar_LBB57_274
ar_LBB57_235:
        inc qword[rbp - 64]
        jmp ar_LBB57_208
ar_LBB57_244:
        cmp qword[rbp - 80], 0
        je ar_LBB57_245
        mov rax, qword[rbp - 80]
        mov rax, qword[rax + 32]
        xor r13d, r13d
        xor edx, edx
        push 24
        pop rcx
        div rcx
        mov qword[rbp - 48], rax
        cmp qword[rbp - 72], 0
        je ar_LBB57_249
        mov rax, qword[rbp - 72]
        mov eax, dword[rax + 40]
        mov rcx, qword[rbp - 80]
        sub rcx, rsi
        sar rcx, 6
        cmp rcx, rax
        jne ar_LBB57_274
        mov rax, qword[rbp - 48]
        lea eax, [4*rax]
        mov rcx, qword[rbp - 72]
        cmp qword[rcx + 32], rax
        jne ar_LBB57_274
ar_LBB57_249:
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
ar_LBB57_250:
        mov eax, dword[rbp - 88]
        cmp dword[rbp - 48], eax
        je ar_LBB57_251
        mov edx, 0
        cmp qword[rbp - 72], 0
        je ar_LBB57_254
        mov rax, qword[rbp - 72]
        mov rax, qword[rax + 24]
        add rax, rbx
        mov ecx, dword[rbp - 64]
        mov edx, dword[rcx + rax]
ar_LBB57_254:
        mov eax, dword[rbp - 88]
        imul rsi, rax, 24
        mov rax, qword[rbp - 96]
        add rax, rsi
        mov eax, dword[rax]
        mov rcx, qword[rbp - 56]
        cmp qword[rcx], rax
        jbe ar_LBB57_273
        mov rdi, qword[rbp - 96]
        movzx ecx, byte[rdi + rsi + 4]
        movzx esi, word[rdi + rsi + 6]
        cmp dword[rbp - 88], 0
        je ar_LBB57_256
        cmp si, -1
        je ar_LBB57_265
        movzx r13d, si
        jmp ar_LBB57_257
ar_LBB57_256:
        xor r13d, r13d
        test si, si
        mov esi, 0
        jne ar_LBB57_274
ar_LBB57_257:
        test edx, edx
        jne ar_LBB57_273
        lea edx, [rsi + 15]
        cmp dx, 2
        jb ar_LBB57_267
        cmp si, -257
        ja ar_LBB57_273
        cmp r13d, r12d
        mov r13d, 0
        jae ar_LBB57_274
        test rax, rax
        je ar_LBB57_272
        test si, si
        jne ar_LBB57_268
        jmp ar_LBB57_272
ar_LBB57_265:
        cmp edx, 65280
        jb ar_LBB57_273
        mov r13d, 0
        cmp edx, r12d
        jae ar_LBB57_274
ar_LBB57_267:
        test rax, rax
        je ar_LBB57_272
ar_LBB57_268:
        mov edx, ecx
        shr edx, 4
        lea esi, [rdx - 3]
        cmp esi, -2
        setb sil
        cmp edx, 10
        setne dl
        test dl, sil
        jne ar_LBB57_272
        and ecx, 15
        add ecx, -3
        cmp ecx, 2
        jb ar_LBB57_272
        mov rcx, qword[rbp - 56]
        mov r14, qword[rcx - 8]
        add r14, rbx
        cmp byte[rax + r14], 0
        je ar_LBB57_272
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
        je ar_LBB57_274
ar_LBB57_272:
        inc dword[rbp - 88]
        add dword[rbp - 64], 4
        jmp ar_LBB57_250
ar_LBB57_273:
        xor r13d, r13d
        jmp ar_LBB57_274
ar_LBB57_123:
        mov rax, qword[rbp - 72]
        mov qword[rbp - 48], rax
ar_LBB57_124:
        xor r13d, r13d
        mov rax, qword[rbp - 48]
        cmp rax, qword[rbp - 72]
        setae r13b
        jmp ar_LBB57_274
ar_LBB57_245:
        xor r13d, r13d
        cmp qword[rbp - 72], 0
        sete r13b
        jmp ar_LBB57_274
ar_LBB57_251:
        push 1
        pop rax
        mov r13d, eax
        jmp ar_LBB57_274
is_coff:
        mov edx, dword[rdi + 16]
        xor eax, eax
        cmp edx, 2
        jb ar_LBB58_6
        push rbp
        mov rbp, rsp
        mov rcx, qword[rdi + 8]
        cmp word[rcx], -31132
        jne ar_LBB58_3
        push 1
        pop rax
        jmp ar_LBB58_5
ar_LBB58_3:
        cmp edx, 4
        jb ar_LBB58_5
        xor eax, eax
        cmp dword[rcx], -65536
        sete al
ar_LBB58_5:
        pop rbp
ar_LBB58_6:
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
        ja ar_LBB59_6
        mov r14d, esi
        mov r15, rdi
        call base
        cmp rax, r15
        jne ar_LBB59_6
        cmp r14d, 2
        jne ar_LBB59_5
        cmp byte[r15], 35
        jne ar_LBB59_5
        cmp byte[r15 + 1], 49
        je ar_LBB59_6
ar_LBB59_5:
        mov rdi, r15
        mov esi, r14d
        xor edx, edx
        call bsd_index
        xor ebx, ebx
        test eax, eax
        setne bl
ar_LBB59_6:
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
        lea rsi, [ar_L_str_115]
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
ar_LBB62_1:
        cmp rax, r14
        jae ar_LBB62_2
        lea ecx, [rax + 60]
        mov byte[rbx + rcx], 0
        inc rax
        jmp ar_LBB62_1
ar_LBB62_2:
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
        je ar_LBB63_4
        cmp dword[ar_format+20], 0
        jne ar_LBB63_4
        mov dword[rdi], edx
        cmp esi, 8
        jne ar_LBB63_7
        and dword[rdi + 4], 0
        jmp ar_LBB63_7
ar_LBB63_4:
        cmp esi, 8
        jne ar_LBB63_6
        and dword[rdi], 0
ar_LBB63_6:
        mov eax, esi
        bswap edx
        mov dword[rdi + rax - 4], edx
ar_LBB63_7:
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
ar_LBB64_1:
        cmp rax, 58
        je ar_LBB64_2
        mov byte[r14 + rax], 32
        inc rax
        jmp ar_LBB64_1
ar_LBB64_2:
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
        lea rsi, [ar_L_str_116]
        push 6
        pop rdx
        call copy
        lea rdi, [r14 + 48]
        mov esi, ebx
        call decimal
        mov word[r14 + 58], 2656
        test bl, 1
        je ar_LBB64_4
        add ebx, 60
        mov byte[r14 + rbx], 10
ar_LBB64_4:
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
        je ar_LBB65_2
        mov r14, rsi
        mov rbx, rdi
        add rdi, 16
        mov rsi, qword[rsi + 48]
        call decimal
        mov rsi, qword[r14 + 56]
        test rsi, rsi
        je ar_LBB65_2
        add rbx, 28
        push 20
        pop rdx
        mov rdi, rbx
        pop rbx
        pop r14
        pop rbp
        jmp copy
ar_LBB65_2:
        pop rbx
        pop r14
        pop rbp
        ret
        align 16
ar_LCPI66_0:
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
        je ar_LBB66_9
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
        ja ar_LBB66_9
        lea r12d, [r14 + rbx]
        inc r12d
        mov r13, qword[r15 + 8]
        test r13, r13
        mov rbx, r15
        je ar_LBB66_8
        xor eax, eax
        mov cl, byte[rbp - 41]
        mov al, cl
        lea r15d, [4*rax + 4]
        mov eax, dword[rbx]
        mov rcx, qword[rbp - 56]
        imul eax, ecx
        add r13, rax
        cmp dword[ar_format], 0
        je ar_LBB66_5
        mov edx, dword[rbx + 4]
        mov rdi, r13
        mov esi, r15d
        call store_word
        mov rcx, qword[rbp - 56]
ar_LBB66_5:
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
        je ar_LBB66_7
        lea rsi, [add_symbol.prefix]
        push 6
        pop rdx
        mov rdi, r15
        call copy
        add r15, 6
ar_LBB66_7:
        mov rdi, r15
        mov rsi, qword[rbp - 64]
        mov edx, r14d
        call copy
        mov eax, r14d
        mov byte[r15 + rax], 0
ar_LBB66_8:
        movq xmm0, qword[rbx]
        movd xmm1, r12d
        movdqa xmm2, dqword[ar_LCPI66_0]
        punpckldq xmm2, xmm1
        paddd xmm2, xmm0
        movq qword[rbx], xmm2
        push 1
        pop r13
ar_LBB66_9:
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
        je ar_LBB67_3
        sub edi, esi
        jb ar_LBB67_2
        cmp edi, edx
        jb ar_LBB67_2
        push rbp
        mov rbp, rsp
        push rbx
        mov r9, qword[coff_marks]
        push 8
        pop r10
        push -1
        pop r11
ar_LBB67_6:
        test edx, edx
        je ar_LBB67_9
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
        jne ar_LBB67_8
        or bl, r8b
        mov byte[r9 + rcx], bl
        add esi, edi
        sub edx, edi
        jmp ar_LBB67_6
ar_LBB67_2:
        xor eax, eax
ar_LBB67_3:
        ret
ar_LBB67_8:
        xor eax, eax
ar_LBB67_9:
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
ar_LBB68_1:
        lea r14d, [2*r13 + 1]
        cmp r14d, dword[rbp - 48]
        jae ar_LBB68_7
        lea r12d, [2*r13]
        add r12d, 2
        mov rax, qword[rbp - 64]
        mov r15, qword[rax + 16]
        cmp r12d, dword[rbp - 48]
        jae ar_LBB68_5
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
        je ar_LBB68_5
        mov r14d, r12d
ar_LBB68_5:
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
        je ar_LBB68_7
        mov rdi, r13
        mov rsi, r12
        mov edx, ebx
        call ranlib_swap
        mov r13d, r14d
        jmp ar_LBB68_1
ar_LBB68_7:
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
ar_LBB70_1:
        mov dl, byte[rbx + rcx]
        mov sil, byte[rbx + rax]
        test dl, dl
        je ar_LBB70_4
        cmp dl, sil
        jne ar_LBB70_4
        inc rbx
        jmp ar_LBB70_1
ar_LBB70_4:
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
        db 85,115,97,103,101,58,32,114,97,110,108,105,98,32,91,45,68,85,116,93,32,91,64,102,105,108,101,93,32,91,45,45,93,32,97,114,99,104,105,118,101,46,46,46,13,10,32,71,101,110,101,114,97,116,101,32,97,110,32,97,114,99,104,105,118,101,32,105,110,100,101,120,46,32,45,116,32,99,104,97,110,103,101,115,32,111,110,108,121,32,105,116,115,32,116,105,109,101,115,116,97,109,112,46,13,10,32,45,68,32,122,101,114,111,32,116,105,109,101,115,116,97,109,112,32,40,100,101,102,97,117,108,116,41,32,32,32,45,85,32,99,117,114,114,101,110,116,32,116,105,109,101,13,10,32,45,104,44,32,45,72,44,32,45,45,104,101,108,112,32,32,32,45,118,44,32,45,86,44,32,45,45,118,101,114,115,105,111,110,13,10,0
ar_L_str_19:
        db 85,115,97,103,101,58,32,97,114,32,91,45,93,111,112,91,97,98,105,78,80,99,115,83,118,68,85,84,117,111,93,32,91,112,111,115,124,99,111,117,110,116,93,32,97,114,99,104,105,118,101,32,91,102,105,108,101,115,46,46,46,93,13,10,32,114,32,114,101,112,108,97,99,101,32,32,113,32,97,112,112,101,110,100,32,32,109,32,109,111,118,101,32,32,100,32,100,101,108,101,116,101,32,32,116,32,108,105,115,116,32,32,120,32,101,120,116,114,97,99,116,32,32,112,32,112,114,105,110,116,13,10,32,114,47,109,58,32,97,32,97,102,116,101,114,32,112,111,115,44,32,98,47,105,32,98,101,102,111,114,101,32,112,111,115,32,32,32,100,47,120,58,32,78,32,105,110,115,116,97,110,99,101,32,99,111,117,110,116,13,10,32,115,32,105,110,100,101,120,32,32,83,32,111,109,105,116,32,105,110,100,101,120,32,32,99,32,113,117,105,101,116,32,99,114,101,97,116,101,32,32,118,32,118,101,114,98,111,115,101,32,32,68,32,100,101,116,101,114,109,105,110,105,115,116,105,99,13,10,32,85,32,115,116,111,114,101,32,100,97,116,101,115,32,32,32,114,117,32,114,101,112,108,97,99,101,32,111,110,108,121,32,110,101,119,101,114,32,102,105,108,101,115,32,32,32,120,111,32,114,101,115,116,111,114,101,32,100,97,116,101,115,13,10,32,84,32,111,114,32,45,45,116,104,105,110,58,32,101,120,116,101,114,110,97,108,32,109,101,109,98,101,114,115,32,32,32,80,58,32,115,116,111,114,101,32,97,110,100,32,109,97,116,99,104,32,102,117,108,108,32,112,97,116,104,115,13,10,32,64,102,105,108,101,58,32,114,101,97,100,32,97,114,103,117,109,101,110,116,115,32,102,114,111,109,32,97,32,114,101,115,112,111,110,115,101,32,102,105,108,101,13,10,32,97,114,32,45,77,32,91,115,99,114,105,112,116,93,32,32,32,77,82,73,32,108,105,98,114,97,114,105,97,110,32,99,111,109,109,97,110,100,115,32,102,114,111,109,32,97,32,102,105,108,101,32,111,114,32,115,116,100,105,110,13,10,0
ar_L_str_20:
        db 116,111,111,32,109,97,110,121,32,114,101,115,112,111,110,115,101,32,102,105,108,101,115,0
ar_L_str_21:
        db 114,101,99,117,114,115,105,118,101,32,114,101,115,112,111,110,115,101,32,102,105,108,101,0
ar_L_str_22:
        db 111,117,116,32,111,102,32,109,101,109,111,114,121,0
ar_L_str_23:
        db 117,110,114,101,97,100,97,98,108,101,32,111,114,32,111,118,101,114,115,105,122,101,100,32,114,101,115,112,111,110,115,101,32,102,105,108,101,0
ar_L_str_24:
        db 78,85,76,32,105,110,32,114,101,115,112,111,110,115,101,32,102,105,108,101,0
ar_L_str_25:
        db 100,97,110,103,108,105,110,103,32,114,101,115,112,111,110,115,101,32,101,115,99,97,112,101,0
ar_L_str_26:
        db 105,110,118,97,108,105,100,32,114,101,115,112,111,110,115,101,32,97,114,103,117,109,101,110,116,0
ar_L_str_27:
        db 116,111,111,32,109,97,110,121,32,97,114,103,117,109,101,110,116,115,0
ar_L_str_28:
        db 45,86,0
ar_L_str_29:
        db 75,111,108,105,98,114,105,79,83,54,52,32,114,97,110,108,105,98,32,40,69,76,70,54,52,44,32,65,77,68,54,52,32,67,79,70,70,41,13,10,0
ar_L_str_30:
        db 105,110,118,97,108,105,100,32,97,114,99,104,105,118,101,0
ar_L_str_31:
        db 110,111,32,97,114,99,104,105,118,101,32,109,97,112,32,116,111,32,117,112,100,97,116,101,0
ar_L_str_32:
        db 99,97,110,110,111,116,32,114,101,97,100,32,99,108,111,99,107,0
ar_L_str_33:
        db 99,97,110,110,111,116,32,99,111,109,109,105,116,32,97,114,99,104,105,118,101,0
thin_magic:
        db 33,60,116,104,105,110,62,10,0
magic:
        db 33,60,97,114,99,104,62,10,0
ar_L_str_34:
        db 47,83,89,77,54,52,47,0
ar_L_str_35:
        db 95,95,46,83,89,77,68,69,70,95,54,52,32,83,79,82,84,69,68,0
ar_L_str_36:
        db 95,95,46,83,89,77,68,69,70,95,54,52,0
ar_L_str_37:
        db 95,95,46,83,89,77,68,69,70,32,83,79,82,84,69,68,0
ar_L_str_38:
        db 95,95,46,83,89,77,68,69,70,0
month_days.days:
        db 31,28,31,30,31,30,31,31,30,31,30,31
ar_L_str_39:
        db 114,97,110,108,105,98,58,32,0
ar_L_str_40:
        db 97,114,58,32,0
ar_L_str_41:
        db 58,32,0
ar_L_str_42:
        db 99,97,110,110,111,116,32,114,101,97,100,32,115,99,114,105,112,116,0
ar_L_str_43:
        db 65,82,32,62,0
ar_L_str_44:
        db 99,111,110,115,111,108,101,32,114,101,97,100,32,102,97,105,108,101,100,0
ar_L_str_45:
        db 8,32,8,0
ar_L_str_46:
        db 105,110,118,97,108,105,100,32,77,82,73,32,99,104,97,114,97,99,116,101,114,0
ar_L_str_47:
        db 77,82,73,32,108,105,110,101,32,116,111,111,32,108,111,110,103,0
ar_L_str_48:
        db 117,110,102,105,110,105,115,104,101,100,32,77,82,73,32,99,111,110,116,105,110,117,97,116,105,111,110,0
ar_L_str_49:
        db 97,114,58,32,77,82,73,32,108,105,110,101,32,0
ar_L_str_50:
        db 32,32,32,62,0
ar_L_str_51:
        db 105,110,118,97,108,105,100,32,77,82,73,32,115,121,110,116,97,120,0
ar_L_str_52:
        db 69,78,68,0
ar_L_str_53:
        db 86,69,82,66,79,83,69,0
ar_L_str_54:
        db 68,73,82,69,67,84,79,82,89,0
ar_L_str_55:
        db 65,68,68,76,73,66,0
ar_L_str_56:
        db 110,111,32,111,112,101,110,32,97,114,99,104,105,118,101,0
mri_left:
        db 40,0
mri_right:
        db 41,0
ar_L_str_57:
        db 67,82,69,65,84,69,0
ar_L_str_58:
        db 79,80,69,78,0
ar_L_str_59:
        db 67,76,69,65,82,0
ar_L_str_60:
        db 83,65,86,69,0
ar_L_str_61:
        db 76,73,83,84,0
ar_L_str_62:
        db 67,117,114,114,101,110,116,32,111,112,101,110,32,97,114,99,104,105,118,101,32,105,115,32,0
ar_L_str_63:
        db 69,88,84,82,65,67,84,0
ar_L_str_64:
        db 110,111,32,115,117,99,104,32,109,101,109,98,101,114,0
ar_L_str_65:
        db 82,69,80,76,65,67,69,0
ar_L_str_66:
        db 68,69,76,69,84,69,0
ar_L_str_67:
        db 65,68,68,77,79,68,0
ar_L_str_68:
        db 117,110,115,97,102,101,32,100,105,114,101,99,116,111,114,121,32,111,117,116,112,117,116,0
ar_L_str_69:
        db 119,111,117,108,100,32,111,118,101,114,119,114,105,116,101,32,116,104,105,110,32,109,101,109,98,101,114,0
ar_L_str_70:
        db 99,97,110,110,111,116,32,119,114,105,116,101,32,100,105,114,101,99,116,111,114,121,0
ar_L_str_71:
        db 116,111,111,32,109,97,110,121,32,109,101,109,98,101,114,115,0
ar_L_str_72:
        db 99,97,110,110,111,116,32,115,116,97,103,101,32,109,101,109,98,101,114,0
ar_L_str_73:
        db 119,111,117,108,100,32,114,101,112,108,97,99,101,32,115,99,114,105,112,116,0
ar_L_str_74:
        db 105,110,118,97,108,105,100,32,97,114,99,104,105,118,101,32,110,97,109,101,0
ar_L_str_75:
        db 99,97,110,110,111,116,32,99,114,101,97,116,101,0
ar_L_str_76:
        db 99,111,110,115,111,108,101,32,119,114,105,116,101,32,102,97,105,108,101,100,0
ar_L_str_77:
        db 100,105,114,101,99,116,111,114,121,32,116,111,111,32,108,97,114,103,101,0
ar_L_str_78:
        db 100,97,116,101,32,111,117,116,115,105,100,101,32,70,65,84,32,114,97,110,103,101,0
ar_L_str_79:
        db 119,111,117,108,100,32,114,101,112,108,97,99,101,32,97,114,99,104,105,118,101,0
ar_L_str_80:
        db 119,111,117,108,100,32,114,101,112,108,97,99,101,32,114,101,115,112,111,110,115,101,32,102,105,108,101,0
ar_L_str_81:
        db 117,110,115,97,102,101,32,101,120,116,114,97,99,116,105,111,110,0
ar_L_str_82:
        db 99,111,110,102,108,105,99,116,105,110,103,32,111,117,116,112,117,116,115,0
ar_L_str_83:
        db 99,97,110,110,111,116,32,101,120,116,114,97,99,116,0
ar_L_str_84:
        db 99,97,110,110,111,116,32,115,101,116,32,101,120,116,114,97,99,116,101,100,32,100,97,116,101,0
ar_L_str_85:
        db 47,0
ar_L_str_86:
        db 48,58,47,0
ar_L_str_87:
        db 114,100,0
ar_L_str_88:
        db 107,0
ar_L_str_89:
        db 107,111,108,105,98,114,105,111,115,0
ar_L_str_90:
        db 104,100,0
ar_L_str_91:
        db 115,100,0
ar_L_str_92:
        db 118,98,108,107,0
ar_L_str_93:
        db 110,118,109,101,0
ar_L_str_94:
        db 109,109,99,0
ar_L_str_95:
        db 117,115,98,104,100,0
ar_L_str_96:
        db 116,109,112,0
ar_L_str_97:
        db 118,100,0
ar_L_str_98:
        db 99,100,0
ar_L_str_99:
        db 115,114,0
ar_L_str_100:
        db 105,110,118,97,108,105,100,32,105,110,112,117,116,32,110,97,109,101,0
ar_L_str_101:
        db 105,110,118,97,108,105,100,32,116,104,105,110,32,105,110,112,117,116,0
ar_L_str_102:
        db 105,110,118,97,108,105,100,32,105,110,112,117,116,32,97,114,99,104,105,118,101,0
ar_L_str_103:
        db 46,46,47,0
ar_L_str_104:
        db 105,110,118,97,108,105,100,32,116,104,105,110,32,114,101,102,101,114,101,110,99,101,0
ar_L_str_105:
        db 116,104,105,110,32,105,110,112,117,116,32,116,111,111,32,108,97,114,103,101,0
ar_L_str_106:
        db 105,110,118,97,108,105,100,32,65,77,68,54,52,32,67,79,70,70,32,111,98,106,101,99,116,32,111,114,32,111,118,101,114,115,105,122,101,100,32,105,110,100,101,120,0
ar_L_str_107:
        db 105,110,118,97,108,105,100,32,69,76,70,54,52,32,111,98,106,101,99,116,32,111,114,32,111,118,101,114,115,105,122,101,100,32,105,110,100,101,120,0
ar_L_str_108:
        db 114,101,115,101,114,118,101,100,32,66,83,68,32,109,101,109,98,101,114,32,110,97,109,101,0
ar_L_str_109:
        db 97,114,99,104,105,118,101,32,116,111,111,32,108,97,114,103,101,0
ar_L_str_110:
        db 47,47,0
ar_L_str_111:
        db 99,97,110,110,111,116,32,105,110,100,101,120,0
ar_L_str_112:
        db 47,10,0
ar_L_str_113:
        db 1 dup 0
ar_L_str_114:
        db 97,114,99,104,105,118,101,32,108,97,121,111,117,116,32,101,114,114,111,114,0
        align 16
coff_exports.big_uuid:
        db 199,161,186,209,238,186,169,75,175,32,250,246,106,164,220,184
add_symbol.prefix:
        db 95,95,105,109,112,95,0
ar_L_str_115:
        db 35,49,47,0
ar_L_str_116:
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
        rb 28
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
