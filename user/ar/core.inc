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
        sub rsp, 216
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
        mov r12, qword[paths]
        lea rsi, [ar_L_str]
        mov rdi, r12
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
        mov rdi, r12
        call same
        test eax, eax
        je ar_LBB0_43
        lea rdi, [ar_L_str_2]
        call print
ar_LBB0_41:
        xor r12d, r12d
ar_LBB0_42:
        mov eax, r12d
        add rsp, 216
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ar_LBB0_43:
        mov dword[rbp - 136], ebx
        mov eax, ebx
        mov qword[rbp - 168], rax
        mov rcx, rax
        neg rcx
        push 1
        pop rax
        xor edi, edi
        xor edx, edx
        mov qword[rbp - 112], rdx
        mov dword[rbp - 128], 0
        mov dword[rbp - 88], eax
        mov dword[rbp - 56], 0
        xor eax, eax
        mov qword[rbp - 72], rax
        xor eax, eax
        mov qword[rbp - 96], rax
        mov dword[rbp - 120], 0
        mov dword[rbp - 104], 0
        xor r11d, r11d
        mov qword[rbp - 192], rcx
ar_LBB0_44:
        lea rax, [rcx + rdi]
        mov qword[rbp - 64], rax
        lea rax, [8*rdi]
        mov qword[rbp - 80], rax
        xor ebx, ebx
        mov ecx, r11d
ar_LBB0_45:
        mov r8d, ecx
        mov rax, qword[rbp - 64]
        add rax, rbx
        je ar_LBB0_84
        mov rax, rdi
        mov r13, r12
        add rax, rbx
        je ar_LBB0_49
        mov rax, qword[rbp - 80]
        lea rax, [rax + 8*rbx]
        lea rcx, [paths]
        mov r13, qword[rcx + rax]
        cmp byte[r13], 45
        jne ar_LBB0_83
        cmp byte[r13 + 1], 0
        je ar_LBB0_83
ar_LBB0_49:
        mov r15, r12
        mov r14d, r8d
        mov r12, rdi
        mov rdi, r13
        lea rsi, [ar_L_str_3]
        call same
        test eax, eax
        jne ar_LBB0_85
        mov rdi, r13
        lea rsi, [ar_L_str_4]
        call same
        inc rbx
        push 1
        pop rcx
        test eax, eax
        mov rdi, r12
        mov r12, r15
        jne ar_LBB0_45
        xor eax, eax
        cmp byte[r13], 45
        sete al
        add rax, r13
        add rdi, rbx
        mov rcx, qword[rbp - 112]
        mov ecx, ecx
        add rcx, rbx
        mov qword[rbp - 112], rcx
        mov esi, dword[rbp - 88]
        mov r8, qword[rbp - 96]
        mov r9d, dword[rbp - 128]
        mov r10d, dword[rbp - 56]
        mov r11d, r14d
        mov ebx, dword[rbp - 120]
        mov r14, qword[rbp - 72]
        mov r15d, dword[rbp - 104]
        push 1
        pop r13
ar_LBB0_52:
        movzx ecx, byte[rax]
        cmp ecx, 68
        je ar_LBB0_69
        cmp ecx, 80
        je ar_LBB0_68
        cmp ecx, 83
        je ar_LBB0_67
        cmp ecx, 84
        je ar_LBB0_63
        cmp ecx, 99
        je ar_LBB0_65
        cmp ecx, 115
        je ar_LBB0_64
        cmp ecx, 118
        je ar_LBB0_66
        test ecx, ecx
        je ar_LBB0_82
        cmp cl, 77
        jne ar_LBB0_70
        test r15d, r15d
        jne ar_LBB0_70
        mov r15d, r13d
        jmp ar_LBB0_69
ar_LBB0_63:
        mov r11d, r13d
        jmp ar_LBB0_69
ar_LBB0_64:
        mov r10d, r13d
        jmp ar_LBB0_69
ar_LBB0_65:
        mov r9d, r13d
        jmp ar_LBB0_69
ar_LBB0_66:
        mov dword[verbose], 1
        jmp ar_LBB0_69
ar_LBB0_67:
        xor esi, esi
        jmp ar_LBB0_69
ar_LBB0_68:
        mov byte[full_path], 1
ar_LBB0_69:
        inc rax
        jmp ar_LBB0_52
ar_LBB0_70:
        cmp cl, 78
        jne ar_LBB0_73
        test ebx, ebx
        jne ar_LBB0_73
        mov ebx, r13d
        jmp ar_LBB0_69
ar_LBB0_73:
        lea edx, [rcx - 97]
        cmp dl, 2
        jae ar_LBB0_76
        test r8b, r8b
        jne ar_LBB0_79
        mov r8d, ecx
        jmp ar_LBB0_69
ar_LBB0_76:
        cmp cl, 105
        jne ar_LBB0_79
        test r8b, r8b
        jne ar_LBB0_79
        mov r8b, 105
        jmp ar_LBB0_69
ar_LBB0_79:
        test r14b, r14b
        jne ar_LBB0_360
        mov edx, ecx
        add edx, -100
        cmp edx, 20
        ja ar_LBB0_360
        mov r14d, 1143297
        bt r14d, edx
        mov r14d, ecx
        jb ar_LBB0_69
        jmp ar_LBB0_360
ar_LBB0_82:
        mov dword[rbp - 104], r15d
        mov qword[rbp - 72], r14
        mov dword[rbp - 120], ebx
        mov dword[rbp - 56], r10d
        mov dword[rbp - 128], r9d
        mov qword[rbp - 96], r8
        mov dword[rbp - 88], esi
        mov rcx, qword[rbp - 192]
        jmp ar_LBB0_44
ar_LBB0_83:
        add edi, ebx
        mov r15d, dword[rbp - 136]
        jmp ar_LBB0_86
ar_LBB0_84:
        mov r15d, dword[rbp - 136]
        mov edi, r15d
        jmp ar_LBB0_86
ar_LBB0_85:
        mov rax, qword[rbp - 112]
        lea edi, [rax + rbx]
        inc edi
        mov r15d, dword[rbp - 136]
        mov r8d, r14d
ar_LBB0_86:
        movsxd rax, edi
        cmp dword[rbp - 104], 0
        mov esi, dword[rbp - 88]
        mov ecx, dword[rbp - 56]
        mov r9, qword[rbp - 72]
        je ar_LBB0_355
        test r9b, r9b
        lea rbx, [paths]
        jne ar_LBB0_360
        test ecx, ecx
        jne ar_LBB0_360
        test esi, esi
        je ar_LBB0_360
        cmp dword[rbp - 120], 0
        jne ar_LBB0_360
        cmp byte[rbp - 96], 0
        jne ar_LBB0_360
        cmp dword[rbp - 128], 0
        jne ar_LBB0_360
        test r8d, r8d
        jne ar_LBB0_360
        test byte[full_path], 1
        jne ar_LBB0_360
        cmp edi, r15d
        jge ar_LBB0_98
        mov r14, rdi
        mov rdi, qword[rbx + 8*rax]
        lea rsi, [ar_L_str_5]
        call same
        mov rdi, r14
        test eax, eax
        je ar_LBB0_98
        inc edi
        cmp edi, r15d
        je ar_LBB0_360
ar_LBB0_98:
        lea eax, [rdi + 1]
        cmp eax, r15d
        jl ar_LBB0_360
        cmp edi, r15d
        jge ar_LBB0_102
        movsxd rax, edi
        mov rax, qword[rbx + 8*rax]
        test rax, rax
        je ar_LBB0_102
        xor ebx, ebx
        cmp byte[rax], 60
        sete bl
        add rbx, rax
        lea rsi, [ar_L_str_6]
        mov rdi, rbx
        call same
        test eax, eax
        je ar_LBB0_395
ar_LBB0_102:
        and qword[rbp - 176], 0
        and dword[rbp - 180], 0
        lea rdi, [ar_L_str_26]
        call print
ar_LBB0_103:
        mov edi, 67108864
        call sparse
        mov qword[storage], rax
        test rax, rax
        je ar_LBB0_370
        xor r9d, r9d
        push 1
        pop rsi
        mov rbx, qword[rbp - 176]
        lea r10, [mri_right]
        mov r12, rbx
        xor r13d, r13d
        xor r15d, r15d
        xor r8d, r8d
ar_LBB0_105:
        mov byte[rbp - 41], 0
        mov r14d, r15d
        test r12, r12
        je ar_LBB0_108
        xor r11d, r11d
        cmp r8d, dword[rbp - 180]
        jne ar_LBB0_112
        mov dword[rbp - 80], esi
        xor r9d, r9d
        jmp ar_LBB0_118
ar_LBB0_108:
        mov qword[rbp - 56], rbx
        mov dword[rbp - 80], r13d
        mov ebx, esi
        mov dword[rbp - 64], r8d
        mov r13, r9
        lea rdi, [rbp - 41]
        call ar_read
        test rax, rax
        js ar_LBB0_403
        sete cl
        movzx eax, byte[rbp - 41]
        cmp eax, 26
        sete dl
        cmp eax, 4
        sete sil
        cmp eax, 8
        je ar_LBB0_171
        cmp eax, 27
        je ar_LBB0_41
        or cl, sil
        or dl, cl
        movzx ecx, dl
        mov r9, r13
        lea r10, [mri_right]
        mov r8d, dword[rbp - 64]
        mov esi, ebx
        mov r13d, dword[rbp - 80]
        mov rbx, qword[rbp - 56]
        jmp ar_LBB0_113
ar_LBB0_112:
        mov eax, r8d
        inc r8d
        mov al, byte[r12 + rax]
        mov byte[rbp - 41], al
        xor ecx, ecx
ar_LBB0_113:
        test r9d, r9d
        je ar_LBB0_115
        xor r9d, r9d
        cmp al, 10
        je ar_LBB0_105
ar_LBB0_115:
        xor r9d, r9d
        cmp al, 13
        sete r9b
        test ecx, ecx
        sete r11b
        je ar_LBB0_186
ar_LBB0_116:
        mov dword[rbp - 80], esi
        test r12, r12
        jne ar_LBB0_118
        lea rdi, [ar_L_str_15]
        mov rax, rbx
        mov rbx, r9
        mov qword[rbp - 56], rax
        mov r12d, r13d
        mov r15d, r8d
        mov r13d, r11d
        call print
        mov r11d, r13d
        mov r8d, r15d
        mov r13d, r12d
        mov rax, qword[rbp - 56]
        lea r10, [mri_right]
        mov r9, rbx
        mov rbx, rax
ar_LBB0_118:
        lea rdi, [line]
        xor eax, eax
        xor ecx, ecx
ar_LBB0_119:
        cmp r14, rax
        je ar_LBB0_124
        movzx edx, byte[rax + rdi]
        xor esi, esi
        test ecx, ecx
        sete sil
        cmp edx, 34
        cmove ecx, esi
        test ecx, ecx
        jne ar_LBB0_123
        cmp edx, 42
        je ar_LBB0_125
        cmp edx, 59
        je ar_LBB0_125
ar_LBB0_123:
        inc rax
        jmp ar_LBB0_119
ar_LBB0_124:
        mov rax, r14
        jmp ar_LBB0_126
ar_LBB0_125:
        xor ecx, ecx
ar_LBB0_126:
        mov rdx, rax
        sub rax, 1
        jb ar_LBB0_133
        movzx esi, byte[rdx + rdi - 1]
        cmp esi, 32
        je ar_LBB0_126
        cmp esi, 9
        je ar_LBB0_126
        test ecx, ecx
        jne ar_LBB0_134
        lea eax, [rdx - 1]
        cmp byte[rax + rdi], 43
        jne ar_LBB0_134
        test r11b, r11b
        je ar_LBB0_399
        mov byte[rax + rdi], 32
        mov r13d, edx
        jmp ar_LBB0_349
ar_LBB0_133:
        xor edx, edx
ar_LBB0_134:
        test r13d, r13d
        sete al
        or al, r11b
        jne ar_LBB0_136
        cmp edx, r13d
        jbe ar_LBB0_399
ar_LBB0_136:
        mov eax, edx
        mov byte[rax + rdi], 0
        mov rax, rdi
        lea rcx, [arguments]
        xor ebx, ebx
ar_LBB0_137:
        movsxd r14, ebx
        lea r15d, [r14 - 1]
ar_LBB0_138:
        mov sil, 1
        xor edi, edi
ar_LBB0_139:
        movzx edx, byte[rax]
        cmp edx, 9
        je ar_LBB0_141
        cmp edx, 32
        jne ar_LBB0_142
ar_LBB0_141:
        inc rax
        jmp ar_LBB0_139
ar_LBB0_142:
        test edx, edx
        je ar_LBB0_164
        cmp edx, 44
        jne ar_LBB0_147
        cmp r14, 2
        setl dl
        or dl, dil
        test dl, 1
        jne ar_LBB0_382
        lea rdx, [paths]
        mov rdx, qword[rdx + 8*r14 - 8]
        lea rsi, [mri_left]
        cmp rdx, rsi
        je ar_LBB0_382
        inc rax
        xor esi, esi
        mov dil, 1
        cmp rdx, r10
        jne ar_LBB0_139
        jmp ar_LBB0_382
ar_LBB0_147:
        cmp r14, 2048
        je ar_LBB0_382
        mov edi, edx
        and dil, -2
        cmp dil, 40
        jne ar_LBB0_151
        test sil, 1
        je ar_LBB0_382
        inc rax
        cmp dl, 40
        mov rdx, r10
        lea rsi, [mri_left]
        cmove rdx, rsi
        lea rsi, [paths]
        mov qword[rsi + 8*r14], rdx
        inc r14
        inc r15d
        inc ebx
        jmp ar_LBB0_138
ar_LBB0_151:
        mov ebx, r8d
        xor edi, edi
        mov rsi, rcx
ar_LBB0_152:
        test dl, dl
        je ar_LBB0_161
        test edi, edi
        je ar_LBB0_155
        cmp dl, 34
        je ar_LBB0_157
        jmp ar_LBB0_159
ar_LBB0_155:
        cmp dl, 44
        ja ar_LBB0_159
        movzx r8d, dl
        cmp r8, 34
        jne ar_LBB0_158
ar_LBB0_157:
        xor edx, edx
        test edi, edi
        sete dl
        mov edi, edx
        jmp ar_LBB0_160
ar_LBB0_158:
        mov r15d, r11d
        mov r11, 20895015895552
        bt r11, r8
        mov r11d, r15d
        jb ar_LBB0_161
ar_LBB0_159:
        mov byte[rsi], dl
        inc rsi
ar_LBB0_160:
        mov dl, byte[rax + 1]
        inc rax
        jmp ar_LBB0_152
ar_LBB0_161:
        test edi, edi
        jne ar_LBB0_382
        cmp rsi, rcx
        je ar_LBB0_382
        mov r8d, ebx
        mov byte[rsi], 0
        inc rsi
        lea rbx, [r14 + 1]
        movsxd rdx, r14d
        lea rdi, [paths]
        mov qword[rdi + 8*rdx], rcx
        mov rcx, rsi
        jmp ar_LBB0_137
ar_LBB0_164:
        test r14d, r14d
        setns al
        test sil, al
        je ar_LBB0_382
        test r14d, r14d
        je ar_LBB0_347
        mov dword[rbp - 72], r11d
        mov dword[rbp - 64], r8d
        mov qword[rbp - 88], r9
        mov r12, qword[paths]
        cmp r14d, 1
        jne ar_LBB0_173
        mov rdi, r12
        lea rsi, [ar_L_str_35]
        call folded
        test eax, eax
        jne ar_LBB0_41
        mov rdi, r12
        lea rsi, [ar_L_str_36]
        call folded
        test eax, eax
        je ar_LBB0_173
        xor eax, eax
        cmp dword[verbose], 0
        sete al
        mov dword[verbose], eax
ar_LBB0_170:
        mov r9, qword[rbp - 88]
        lea r10, [mri_right]
        mov r8d, dword[rbp - 64]
        mov r11d, dword[rbp - 72]
        jmp ar_LBB0_347
ar_LBB0_171:
        test r15d, r15d
        je ar_LBB0_197
        dec r15d
        lea rdi, [ar_L_str_28]
        call print
        xor r12d, r12d
        jmp ar_LBB0_198
ar_LBB0_173:
        mov rdi, r12
        lea rsi, [ar_L_str_37]
        call folded
        mov r13d, eax
        mov qword[rbp - 56], r12
        mov rdi, r12
        lea rsi, [ar_L_str_38]
        call folded
        mov r12d, eax
        mov eax, r13d
        or eax, r12d
        je ar_LBB0_193
        mov r8d, r13d
        mov r13, qword[target]
        test r12d, r12d
        lea rsi, [mri_right]
        lea rdi, [mri_left]
        je ar_LBB0_176
        test r13, r13
        je ar_LBB0_470
ar_LBB0_176:
        cmp r14d, 1
        je ar_LBB0_384
        mov r15, qword[paths+8]
        cmp r15, rdi
        je ar_LBB0_384
        cmp r15, rsi
        je ar_LBB0_384
        push 2
        pop rcx
        mov eax, ecx
        mov ebx, ecx
        cmp r14d, 3
        jb ar_LBB0_219
        mov eax, ecx
        mov ebx, ecx
        cmp qword[paths+16], rdi
        jne ar_LBB0_219
        movsxd rax, r14d
        mov ebx, eax
        push 3
        pop rcx
ar_LBB0_182:
        cmp rcx, rax
        jge ar_LBB0_217
        lea rdx, [paths]
        mov rdx, qword[rdx + 8*rcx]
        cmp rdx, rsi
        je ar_LBB0_216
        cmp rdx, rdi
        je ar_LBB0_384
        inc rcx
        jmp ar_LBB0_182
ar_LBB0_186:
        cmp al, 10
        je ar_LBB0_116
        movzx ecx, al
        cmp ecx, 13
        je ar_LBB0_116
        cmp al, 31
        ja ar_LBB0_190
        cmp al, 9
        jne ar_LBB0_476
ar_LBB0_190:
        inc r15d
        cmp r15d, 4096
        jae ar_LBB0_478
        lea rcx, [line]
        mov byte[r14 + rcx], al
        test r12, r12
        jne ar_LBB0_105
        mov dword[rbp - 64], r15d
        mov r15d, esi
        lea rdi, [rbp - 41]
        push 1
        pop rsi
        mov r12, rbx
        mov rbx, r9
        mov r14d, r8d
        call console_out
        mov esi, r15d
        mov r15d, dword[rbp - 64]
        mov r8d, r14d
        lea r10, [mri_right]
        mov r9, rbx
        mov rbx, r12
        xor r12d, r12d
        jmp ar_LBB0_105
ar_LBB0_193:
        mov r12d, r14d
        mov ebx, ebx
        lea rax, [8*rbx]
        xor ecx, ecx
        lea rsi, [mri_right]
        lea rdi, [mri_left]
ar_LBB0_194:
        cmp rax, rcx
        je ar_LBB0_199
        lea rdx, [paths]
        mov rdx, qword[rcx + rdx]
        cmp rdx, rdi
        je ar_LBB0_384
        add rcx, 8
        cmp rdx, rsi
        jne ar_LBB0_194
        jmp ar_LBB0_384
ar_LBB0_197:
        xor r12d, r12d
        xor r15d, r15d
ar_LBB0_198:
        mov r9, r13
        lea r10, [mri_right]
        mov r8d, dword[rbp - 64]
        mov esi, ebx
        mov r13d, dword[rbp - 80]
        mov rbx, qword[rbp - 56]
        jmp ar_LBB0_105
ar_LBB0_199:
        cmp r14d, 2
        jne ar_LBB0_207
        mov r14, qword[rbp - 56]
        mov rdi, r14
        lea rsi, [ar_L_str_40]
        call folded
        mov r13d, eax
        test eax, eax
        jne ar_LBB0_202
        mov rdi, r14
        lea rsi, [ar_L_str_41]
        call folded
        test eax, eax
        je ar_LBB0_290
ar_LBB0_202:
        mov r14, qword[paths+8]
        mov rdi, r14
        lea rsi, [script_name]
        call same_output
        test eax, eax
        jne ar_LBB0_487
        mov rdi, r14
        call base
        mov r15, rax
        mov rdi, rax
        call length
        mov rdi, r15
        mov esi, eax
        call safe_name
        test eax, eax
        je ar_LBB0_489
        mov rdi, r14
        call length
        lea edx, [rax + 1]
        lea rbx, [archive_name]
        mov rdi, rbx
        mov rsi, r14
        call copy
        and dword[thin_used], 0
        and dword[used], 0
        and dword[count], 0
        and dword[opened_thin], 0
        mov qword[target], rbx
        lea rax, [names]
        xor ecx, ecx
        lea rdx, [members]
ar_LBB0_205:
        cmp rcx, 196608
        je ar_LBB0_210
        mov qword[rcx + rdx], rax
        add rcx, 48
        add rax, 256
        jmp ar_LBB0_205
ar_LBB0_207:
        cmp r14d, 1
        jne ar_LBB0_249
        mov rdi, qword[rbp - 56]
        lea rsi, [ar_L_str_42]
        call folded
        test eax, eax
        je ar_LBB0_285
        and dword[used], 0
        and dword[count], 0
        jmp ar_LBB0_170
ar_LBB0_210:
        test r13d, r13d
        je ar_LBB0_252
        xorps xmm0, xmm0
        movups dqword[ar_format], xmm0
        and qword[ar_format+16], 0
        push 34
        pop rdi
        mov rsi, r14
        lea rdx, [rbp - 240]
        push 40
        pop rcx
        call ar_mutate
        cmp rax, -3
        je ar_LBB0_214
        test rax, rax
        jne ar_LBB0_262
        test byte[rbp - 240], 16
        jne ar_LBB0_262
ar_LBB0_214:
        xor ecx, ecx
        cmp rax, -3
        sete cl
        mov dword[creating], ecx
ar_LBB0_215:
        xor eax, eax
        jmp ar_LBB0_345
ar_LBB0_216:
        mov rbx, rcx
ar_LBB0_217:
        cmp ebx, r14d
        je ar_LBB0_384
        lea eax, [rbx + 1]
        push 3
        pop rcx
ar_LBB0_219:
        mov dword[rbp - 128], ecx
        test r8d, r8d
        je ar_LBB0_222
        cmp eax, r14d
        jge ar_LBB0_222
        movsxd rcx, eax
        inc eax
        lea rdx, [paths]
        mov rcx, qword[rdx + 8*rcx]
        jmp ar_LBB0_223
ar_LBB0_222:
        xor ecx, ecx
ar_LBB0_223:
        cmp eax, r14d
        jne ar_LBB0_384
        cmp rcx, rdi
        je ar_LBB0_384
        cmp rcx, rsi
        je ar_LBB0_384
        test rcx, rcx
        mov r14, rcx
        je ar_LBB0_230
        mov rdi, r14
        mov rsi, r15
        call same_output
        test eax, eax
        jne ar_LBB0_468
        mov rdi, r14
        mov rsi, r13
        call same_output
        test eax, eax
        jne ar_LBB0_468
        mov rdi, r14
        lea rsi, [script_name]
        call same_output
        test eax, eax
        jne ar_LBB0_468
ar_LBB0_230:
        mov qword[rbp - 96], r14
        cmp qword[input], 0
        jne ar_LBB0_232
        mov edi, 1245192
        call reserve
        mov qword[input], rax
        test rax, rax
        je ar_LBB0_479
ar_LBB0_232:
        mov rdi, r15
        lea rsi, [rbp - 144]
        lea rdx, [rbp - 156]
        call snapshot
        cmp eax, 1
        jne ar_LBB0_243
        and dword[thin_used], 0
        mov rsi, qword[rbp - 144]
        mov edx, dword[rbp - 156]
        mov rcx, qword[input]
        lea r8, [rcx + 196608]
        lea r9, [rcx + 1245184]
        lea rax, [rbp - 240]
        mov qword[rsp], rax
        mov rdi, r15
        mov qword[rbp - 192], rsi
        mov dword[rbp - 112], edx
        call read_archive
        test eax, eax
        je ar_LBB0_247
        mov qword[rbp - 136], rbx
        cmp dword[rbp - 224], 0
        mov rsi, qword[rbp - 96]
        je ar_LBB0_244
        mov r15, qword[input]
        mov eax, dword[r15 + 1245184]
        mov rcx, qword[target]
        mov qword[rbp - 56], rcx
        imul r13, rax, 48
        xor ebx, ebx
ar_LBB0_236:
        cmp r13, rbx
        je ar_LBB0_244
        mov r14, qword[r15 + rbx + 40]
        test r14, r14
        jne ar_LBB0_239
        mov r14, qword[r15 + rbx]
ar_LBB0_239:
        mov rdi, r14
        call same_output
        test eax, eax
        jne ar_LBB0_251
        test r12d, r12d
        je ar_LBB0_242
        mov rdi, r14
        mov rsi, qword[rbp - 56]
        call same_output
        test eax, eax
        jne ar_LBB0_251
ar_LBB0_242:
        add rbx, 48
        mov rsi, qword[rbp - 96]
        jmp ar_LBB0_236
ar_LBB0_243:
        lea rdi, [ar_L_str_13]
        jmp ar_LBB0_248
ar_LBB0_244:
        test rsi, rsi
        je ar_LBB0_263
        mov edi, 67108864
        call sparse
        mov rcx, rax
        mov qword[rbp - 120], rax
        test rax, rax
        jne ar_LBB0_264
        lea rdi, [ar_L_str_19]
        xor esi, esi
        jmp ar_LBB0_343
ar_LBB0_247:
        lea rdi, [ar_L_str_52]
ar_LBB0_248:
        mov rsi, r15
        jmp ar_LBB0_343
ar_LBB0_249:
        mov r13, qword[target]
        test r13, r13
        je ar_LBB0_470
        cmp r14d, 2
        jge ar_LBB0_291
        jmp ar_LBB0_384
ar_LBB0_251:
        lea rdi, [ar_L_str_53]
        jmp ar_LBB0_342
ar_LBB0_252:
        and dword[creating], 0
        mov rdi, r14
        lea rsi, [rbp - 240]
        lea rdx, [rbp - 144]
        call snapshot
        cmp eax, 1
        jne ar_LBB0_289
        mov rsi, qword[rbp - 240]
        mov r12d, dword[rbp - 144]
        lea rax, [ar_format]
        mov qword[rsp], rax
        mov rdi, r14
        mov qword[rbp - 56], rsi
        mov edx, r12d
        lea rcx, [members]
        lea r8, [names]
        lea r9, [count]
        call read_archive
        test eax, eax
        je ar_LBB0_341
        mov eax, dword[ar_format+16]
        mov dword[opened_thin], eax
        test eax, eax
        je ar_LBB0_256
        xorps xmm0, xmm0
        movups dqword[ar_format], xmm0
        and qword[ar_format+16], 0
ar_LBB0_256:
        push -1
        pop r13
        lea r14, [names]
        lea r15, [members]
ar_LBB0_257:
        mov eax, dword[count]
        inc r13
        cmp r13, rax
        jae ar_LBB0_352
        cmp dword[opened_thin], 0
        je ar_LBB0_260
        mov rdi, qword[r15]
        call base
        mov rbx, rax
        mov rdi, rax
        call length
        lea edx, [rax + 1]
        mov rdi, r14
        mov rsi, rbx
        call copy
        mov qword[r15], r14
        and qword[r15 + 40], 0
        and dword[r15 + 32], 0
ar_LBB0_260:
        lea rbx, [r15 + 48]
        add r14, 256
        mov rdi, qword[r15 + 8]
        mov esi, dword[r15 + 16]
        call retain
        mov qword[r15 + 8], rax
        mov r15, rbx
        test rax, rax
        jne ar_LBB0_257
        mov rsi, qword[rbx - 48]
        lea rdi, [ar_L_str_56]
        jmp ar_LBB0_343
ar_LBB0_262:
        lea rdi, [ar_L_str_59]
        jmp ar_LBB0_342
ar_LBB0_263:
        xor eax, eax
        mov qword[rbp - 120], rax
ar_LBB0_264:
        and dword[rbp - 148], 0
        mov eax, dword[count]
        mov dword[rbp - 152], eax
        mov rax, qword[rbp - 136]
        mov edx, eax
        mov ecx, dword[rbp - 128]
        mov dword[rbp - 104], r12d
ar_LBB0_265:
        cmp ecx, eax
        lea rcx, [paths]
        jne ar_LBB0_267
        mov dword[rbp - 168], edx
        xor eax, eax
        jmp ar_LBB0_268
ar_LBB0_267:
        movsxd rax, edx
        dec edx
        mov dword[rbp - 168], edx
        mov rdi, qword[rcx + 8*rax - 8]
        call base
ar_LBB0_268:
        mov qword[rbp - 56], rax
        xor r15d, r15d
        xor r12d, r12d
        xor r13d, r13d
ar_LBB0_269:
        mov rbx, qword[input]
        mov eax, dword[rbx + 1245184]
        cmp r12, rax
        jae ar_LBB0_277
        lea r14, [rbx + r15]
        cmp qword[rbp - 56], 0
        je ar_LBB0_272
        mov rdi, qword[r14]
        call base
        mov rdi, rax
        mov rsi, qword[rbp - 56]
        call same
        test eax, eax
        je ar_LBB0_276
ar_LBB0_272:
        cmp dword[rbp - 104], 0
        je ar_LBB0_274
        mov rdi, qword[rbx + r15]
        call base
        mov rsi, qword[rbx + r15 + 8]
        mov edx, dword[rbx + r15 + 16]
        mov rdi, rax
        call stage_member
        jmp ar_LBB0_275
ar_LBB0_274:
        mov rdi, r14
        mov rsi, qword[rbp - 120]
        lea rdx, [rbp - 148]
        call describe
ar_LBB0_275:
        push 1
        pop r13
        test eax, eax
        jne ar_LBB0_344
ar_LBB0_276:
        inc r12
        add r15, 48
        jmp ar_LBB0_269
ar_LBB0_277:
        cmp qword[rbp - 56], 0
        je ar_LBB0_279
        test r13d, r13d
        je ar_LBB0_353
ar_LBB0_279:
        mov ecx, dword[rbp - 128]
        mov edx, dword[rbp - 168]
        cmp edx, ecx
        mov rax, qword[rbp - 136]
        mov esi, dword[rbp - 104]
        jg ar_LBB0_265
        test esi, esi
        je ar_LBB0_282
        mov edi, dword[rbp - 152]
        call prepend_batch
ar_LBB0_282:
        cmp qword[rbp - 96], 0
        je ar_LBB0_284
        mov edx, dword[rbp - 148]
        mov rdi, qword[rbp - 96]
        mov rsi, qword[rbp - 120]
        xor ecx, ecx
        call publish
        test eax, eax
        je ar_LBB0_354
ar_LBB0_284:
        mov rdi, qword[rbp - 120]
        call release
        mov rdi, qword[rbp - 192]
        call release
        mov eax, dword[rbp - 112]
        sub dword[allocated], eax
        jmp ar_LBB0_215
ar_LBB0_285:
        cmp qword[target], 0
        je ar_LBB0_470
        mov rdi, qword[rbp - 56]
        lea rsi, [ar_L_str_43]
        call folded
        test eax, eax
        je ar_LBB0_336
        mov esi, dword[creating]
        push 1
        pop rdi
        call rebuild
        test eax, eax
        mov r9, qword[rbp - 88]
        lea r10, [mri_right]
        mov r8d, dword[rbp - 64]
        mov r11d, dword[rbp - 72]
        jne ar_LBB0_386
        and qword[target], 0
        and dword[used], 0
        and dword[count], 0
        jmp ar_LBB0_347
ar_LBB0_289:
        lea rdi, [ar_L_str_13]
        jmp ar_LBB0_342
ar_LBB0_290:
        mov r13, qword[target]
        test r13, r13
        je ar_LBB0_470
ar_LBB0_291:
        mov r14, qword[rbp - 56]
        mov rdi, r14
        lea rsi, [ar_L_str_46]
        call folded
        test eax, eax
        je ar_LBB0_297
        cmp dword[opened_thin], 0
        jne ar_LBB0_515
        lea rax, [paths]
        lea r14, [rax + 8*rbx]
        add r14, -8
        mov r12d, r15d
        shl r12, 2
        xor r13d, r13d
ar_LBB0_294:
        cmp r12, r13
        je ar_LBB0_333
        mov rdi, qword[r14]
        call base
        mov rbx, rax
        mov rdi, rax
        push 1
        pop rsi
        call locate
        test eax, eax
        js ar_LBB0_467
        lea rcx, [extraction]
        mov dword[r13 + rcx], eax
        add r14, -8
        add r13, 4
        jmp ar_LBB0_294
ar_LBB0_297:
        mov rdi, r14
        lea rsi, [ar_L_str_48]
        call folded
        mov ebx, eax
        mov rdi, r14
        lea rsi, [ar_L_str_49]
        call folded
        mov dword[rbp - 120], ebx
        mov dword[rbp - 96], eax
        or ebx, eax
        setne byte[rbp - 136]
        jne ar_LBB0_299
        mov rdi, qword[rbp - 56]
        lea rsi, [ar_L_str_50]
        call folded
        test eax, eax
        je ar_LBB0_384
ar_LBB0_299:
        mov eax, dword[count]
        mov dword[rbp - 112], eax
        lea r13, [members]
ar_LBB0_300:
        cmp r12d, 2
        jl ar_LBB0_334
        lea rax, [paths]
        mov rbx, qword[rax + 8*r12 - 8]
        dec r12
        mov qword[rbp - 104], r12
        mov rdi, rbx
        call base
        mov r12, rax
        cmp dword[rbp - 96], 0
        je ar_LBB0_311
        xor ebx, ebx
        mov r14d, dword[count]
        xor r15d, r15d
ar_LBB0_303:
        mov eax, r14d
        cmp rbx, rax
        jae ar_LBB0_309
        mov rsi, qword[r13]
        mov rdi, r12
        call matches
        test eax, eax
        jne ar_LBB0_308
        mov eax, r15d
        cmp rbx, rax
        je ar_LBB0_307
        mov edi, ebx
        mov esi, r15d
        call exchange
        mov r14d, dword[count]
ar_LBB0_307:
        inc r15d
ar_LBB0_308:
        inc rbx
        add r13, 48
        jmp ar_LBB0_303
ar_LBB0_309:
        cmp r15d, r14d
        je ar_LBB0_477
        mov dword[count], r15d
        lea r13, [members]
        mov r12, qword[rbp - 104]
        jmp ar_LBB0_300
ar_LBB0_311:
        mov r14, r12
        mov rdi, r12
        call length
        mov rdi, r12
        mov esi, eax
        call safe_name
        test eax, eax
        je ar_LBB0_475
        mov rsi, qword[target]
        mov rdi, rbx
        call folded
        test eax, eax
        jne ar_LBB0_475
        mov rdi, rbx
        lea rsi, [rbp - 240]
        lea rdx, [rbp - 144]
        call snapshot
        cmp eax, 1
        jne ar_LBB0_490
        cmp dword[rbp - 120], 0
        je ar_LBB0_329
        mov eax, dword[count]
        mov qword[rbp - 56], rax
        imul r15, rax, 48
        xor r13d, r13d
        xor ebx, ebx
ar_LBB0_316:
        cmp r15, r13
        je ar_LBB0_320
        lea r14, [members]
        mov rdi, qword[r13 + r14]
        mov rsi, r12
        call matches
        test eax, eax
        je ar_LBB0_319
        and dword[r13 + r14 + 16], 0
        push 1
        pop rbx
ar_LBB0_319:
        add r13, 48
        jmp ar_LBB0_316
ar_LBB0_320:
        cmp dword[rbp - 56], 4096
        jne ar_LBB0_322
        test ebx, ebx
        je ar_LBB0_492
ar_LBB0_322:
        mov r14, qword[rbp - 240]
        mov r13d, dword[rbp - 144]
        mov rdi, r14
        mov esi, r13d
        call retain
        mov qword[rbp - 56], rax
        test rax, rax
        je ar_LBB0_494
        mov qword[rbp - 128], r14
        mov r15d, dword[count]
        test ebx, ebx
        je ar_LBB0_330
        lea r14, [members]
        xor ebx, ebx
ar_LBB0_325:
        mov eax, r15d
        cmp rbx, rax
        jae ar_LBB0_331
        mov rdi, qword[r14]
        mov rsi, r12
        call matches
        test eax, eax
        je ar_LBB0_328
        mov edi, ebx
        mov rsi, r12
        mov rdx, qword[rbp - 56]
        mov ecx, r13d
        call mri_set
        mov r15d, dword[count]
ar_LBB0_328:
        inc rbx
        add r14, 48
        jmp ar_LBB0_325
ar_LBB0_329:
        mov r14, qword[rbp - 240]
        mov ebx, dword[rbp - 144]
        mov rdi, r12
        mov rsi, r14
        mov edx, ebx
        call stage_member
        test eax, eax
        je ar_LBB0_332
        jmp ar_LBB0_386
ar_LBB0_330:
        lea eax, [r15 + 1]
        mov dword[count], eax
        mov edi, r15d
        mov rsi, r12
        mov rdx, qword[rbp - 56]
        mov ecx, r13d
        call mri_set
ar_LBB0_331:
        mov ebx, r13d
        lea r13, [members]
        mov r14, qword[rbp - 128]
ar_LBB0_332:
        mov rdi, r14
        call release
        sub dword[allocated], ebx
        mov r12, qword[rbp - 104]
        jmp ar_LBB0_300
ar_LBB0_333:
        mov edi, r15d
        lea rsi, [script_name]
        call extract
        test eax, eax
        mov r9, qword[rbp - 88]
        lea r10, [mri_right]
        mov r8d, dword[rbp - 64]
        mov r11d, dword[rbp - 72]
        jns ar_LBB0_346
        jmp ar_LBB0_41
ar_LBB0_334:
        cmp byte[rbp - 136], 0
        mov r9, qword[rbp - 88]
        lea r10, [mri_right]
        mov r8d, dword[rbp - 64]
        mov r11d, dword[rbp - 72]
        jne ar_LBB0_347
        mov edi, dword[rbp - 112]
        call prepend_batch
        mov r11d, dword[rbp - 72]
        mov r8d, dword[rbp - 64]
        lea r10, [mri_right]
        mov r9, qword[rbp - 88]
        jmp ar_LBB0_347
ar_LBB0_336:
        mov rdi, qword[rbp - 56]
        lea rsi, [ar_L_str_44]
        call folded
        test eax, eax
        je ar_LBB0_384
        lea rdi, [ar_L_str_45]
        call print
        mov rdi, qword[target]
        call print
        lea rdi, [ar_L_str_15]
        call print
        mov dword[verbose], 1
        push -1
        pop rbx
        lea rdi, [members]
ar_LBB0_338:
        mov r14d, dword[count]
        inc rbx
        cmp rbx, r14
        jae ar_LBB0_340
        lea r15, [rdi + 48]
        xor esi, esi
        xor edx, edx
        call describe
        mov rdi, r15
        test eax, eax
        je ar_LBB0_338
ar_LBB0_340:
        xor eax, eax
        cmp rbx, r14
        setb al
        jmp ar_LBB0_345
ar_LBB0_341:
        lea rdi, [ar_L_str_52]
ar_LBB0_342:
        mov rsi, r14
ar_LBB0_343:
        call error
ar_LBB0_344:
        push 1
        pop rax
ar_LBB0_345:
        mov r9, qword[rbp - 88]
        lea r10, [mri_right]
        mov r8d, dword[rbp - 64]
        mov r11d, dword[rbp - 72]
ar_LBB0_346:
        test eax, eax
        jne ar_LBB0_386
ar_LBB0_347:
        test r11b, r11b
        je ar_LBB0_41
        xor r13d, r13d
        mov rbx, qword[rbp - 176]
ar_LBB0_349:
        mov esi, dword[rbp - 80]
        inc esi
        test rbx, rbx
        je ar_LBB0_351
        mov r12, rbx
        mov r15d, r13d
        jmp ar_LBB0_105
ar_LBB0_351:
        test r13d, r13d
        mov r15d, esi
        lea rdi, [ar_L_str_33]
        lea rax, [ar_L_str_26]
        cmove rdi, rax
        mov rbx, r9
        mov r14d, r8d
        call print
        mov esi, r15d
        mov r8d, r14d
        lea r10, [mri_right]
        mov r9, rbx
        xor ebx, ebx
        xor r12d, r12d
        mov r15d, r13d
        jmp ar_LBB0_105
ar_LBB0_352:
        mov rdi, qword[rbp - 56]
        call release
        sub dword[allocated], r12d
        jmp ar_LBB0_215
ar_LBB0_353:
        lea rdi, [ar_L_str_47]
        mov rsi, qword[rbp - 56]
        jmp ar_LBB0_343
ar_LBB0_354:
        lea rdi, [ar_L_str_54]
        mov rsi, qword[rbp - 96]
        jmp ar_LBB0_343
ar_LBB0_355:
        test ecx, ecx
        movzx edx, r9b
        push 115
        pop r13
        cmove r13d, edx
        setne cl
        test r9b, r9b
        cmovne r13d, edx
        test esi, esi
        sete dl
        test r13b, r13b
        je ar_LBB0_360
        cmp edi, r15d
        jge ar_LBB0_360
        and dl, cl
        jne ar_LBB0_360
        lea ebx, [rdi + 1]
        cmp r13b, 115
        jne ar_LBB0_362
        cmp ebx, r15d
        je ar_LBB0_362
ar_LBB0_360:
        call usage
ar_LBB0_361:
        push 1
        pop r12
        jmp ar_LBB0_42
ar_LBB0_362:
        movzx r9d, r13b
        cmp byte[rbp - 96], 0
        je ar_LBB0_373
        cmp r13b, 114
        je ar_LBB0_365
        cmp r9d, 109
        jne ar_LBB0_360
ar_LBB0_365:
        add edi, 2
        cmp edi, r15d
        jge ar_LBB0_360
        lea rcx, [paths]
        mov r14, qword[rcx + 8*rax]
        cmp byte[full_path], 0
        mov dword[rbp - 152], r8d
        mov qword[rbp - 64], r9
        jne ar_LBB0_368
        mov rdi, r14
        call base
        mov r14, rax
ar_LBB0_368:
        mov rdi, r14
        call length
        push 1
        pop rcx
        mov r12, r14
        mov rdi, r14
        mov r14d, ecx
        mov esi, eax
        mov edx, ecx
        call valid_member
        test eax, eax
        je ar_LBB0_398
        mov edi, ebx
        mov r8d, dword[rbp - 152]
        mov r9, qword[rbp - 64]
        jmp ar_LBB0_374
ar_LBB0_370:
        lea rdi, [ar_L_str_19]
ar_LBB0_371:
        xor esi, esi
ar_LBB0_372:
        call error
        jmp ar_LBB0_361
ar_LBB0_373:
        xor r12d, r12d
ar_LBB0_374:
        cmp dword[rbp - 120], 0
        je ar_LBB0_387
        cmp r13b, 120
        je ar_LBB0_377
        cmp r9d, 100
        jne ar_LBB0_360
ar_LBB0_377:
        lea eax, [rdi + 2]
        cmp eax, r15d
        jge ar_LBB0_360
        movsxd rax, edi
        inc edi
        lea rcx, [paths]
        mov rsi, qword[rcx + 8*rax]
        xor r14d, r14d
        mov rax, rsi
ar_LBB0_379:
        mov cl, byte[rax]
        test cl, cl
        je ar_LBB0_404
        lea edx, [rcx - 58]
        cmp dl, -11
        jbe ar_LBB0_405
        imul edx, r14d, 10
        add cl, -48
        movzx r14d, cl
        add r14d, edx
        inc rax
        cmp r14d, 4097
        jb ar_LBB0_379
        jmp ar_LBB0_405
ar_LBB0_382:
        lea rdi, [ar_L_str_34]
ar_LBB0_383:
        xor esi, esi
        jmp ar_LBB0_385
ar_LBB0_384:
        lea rdi, [ar_L_str_34]
        mov rsi, qword[rbp - 56]
ar_LBB0_385:
        call error
ar_LBB0_386:
        lea rbx, [rbp - 240]
        mov rdi, rbx
        mov esi, dword[rbp - 80]
        call decimal
        mov r14d, eax
        lea rdi, [ar_L_str_32]
        call print
        mov rdi, rbx
        mov esi, r14d
        call output
        lea rdi, [ar_L_str_15]
        call print
        jmp ar_LBB0_361
ar_LBB0_387:
        mov qword[rbp - 64], r9
        mov r15d, r8d
        push 1
        pop r14
ar_LBB0_388:
        movsxd rax, edi
        inc edi
        mov qword[rbp - 104], rdi
        lea rcx, [paths]
        mov rdi, qword[rcx + 8*rax]
        mov qword[target], rdi
        lea rsi, [rbp - 176]
        lea rdx, [rbp - 148]
        call snapshot
        test eax, eax
        js ar_LBB0_397
        mov ebx, eax
        je ar_LBB0_391
        mov rdi, qword[target]
        mov rsi, qword[rbp - 176]
        mov edx, dword[rbp - 148]
        lea rax, [ar_format]
        mov qword[rsp], rax
        lea rcx, [members]
        lea r8, [names]
        lea r9, [count]
        call read_archive
        test eax, eax
        je ar_LBB0_406
ar_LBB0_391:
        lea ecx, [r13 - 113]
        mov eax, dword[ar_format+16]
        cmp cl, 1
        ja ar_LBB0_400
        mov ecx, dword[count]
        test ecx, ecx
        je ar_LBB0_407
        cmp eax, r15d
        je ar_LBB0_407
        mov rsi, qword[target]
        lea rdi, [ar_L_str_11]
        jmp ar_LBB0_413
ar_LBB0_395:
        lea r14, [rbp - 176]
        and qword[r14], 0
        lea r15, [rbp - 180]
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
        je ar_LBB0_103
        lea rdi, [ar_L_str_25]
        lea rsi, [script_name]
        jmp ar_LBB0_372
ar_LBB0_397:
        mov rsi, qword[target]
        lea rdi, [ar_L_str_9]
        jmp ar_LBB0_413
ar_LBB0_398:
        lea rdi, [ar_L_str_7]
        mov rsi, r12
        call error
        mov r12d, r14d
        jmp ar_LBB0_42
ar_LBB0_399:
        lea rdi, [ar_L_str_31]
        jmp ar_LBB0_371
ar_LBB0_400:
        cmp r13b, 120
        sete dl
        jne ar_LBB0_410
        test eax, eax
        je ar_LBB0_410
        mov rsi, qword[target]
        lea rdi, [ar_L_str_12]
        jmp ar_LBB0_413
ar_LBB0_403:
        lea rdi, [ar_L_str_27]
        jmp ar_LBB0_371
ar_LBB0_404:
        mov qword[rbp - 64], r9
        mov r15d, r8d
        test r14d, r14d
        jne ar_LBB0_388
ar_LBB0_405:
        lea rdi, [ar_L_str_8]
        jmp ar_LBB0_372
ar_LBB0_406:
        mov rsi, qword[target]
        lea rdi, [ar_L_str_10]
        jmp ar_LBB0_413
ar_LBB0_407:
        xor edx, edx
        test ecx, ecx
        jne ar_LBB0_410
        cmp eax, r15d
        je ar_LBB0_410
        mov ecx, r15d
        xorps xmm0, xmm0
        movups dqword[ar_format], xmm0
        mov dword[ar_format+16], r15d
        and dword[ar_format+20], 0
        xor edx, edx
ar_LBB0_410:
        lea eax, [r13 - 115]
        cmp al, -3
        ja ar_LBB0_417
        test ebx, ebx
        jne ar_LBB0_417
        mov rsi, qword[target]
        lea rdi, [ar_L_str_13]
ar_LBB0_413:
        call error
ar_LBB0_414:
        push 1
        pop rax
ar_LBB0_415:
        mov dword[rbp - 80], eax
ar_LBB0_416:
        mov r12d, dword[rbp - 80]
        jmp ar_LBB0_42
ar_LBB0_417:
        mov dword[rbp - 80], edx
        mov qword[rbp - 72], r12
        mov rcx, qword[rbp - 64]
        lea eax, [rcx - 113]
        cmp eax, 2
        mov dword[rbp - 112], ebx
        jb ar_LBB0_422
        cmp ecx, 115
        je ar_LBB0_518
        cmp dword[rbp - 64], 109
        jne ar_LBB0_471
        mov rax, qword[rbp - 104]
        cmp eax, dword[rbp - 136]
        mov ebx, dword[rbp - 112]
        jne ar_LBB0_422
        mov dword[rbp - 80], 0
        cmp dword[rbp - 56], 0
        je ar_LBB0_416
ar_LBB0_422:
        or dword[rbp - 128], ebx
        jne ar_LBB0_424
        lea rdi, [ar_L_str_14]
        call print
        mov rdi, qword[target]
        call print
        lea rdi, [ar_L_str_15]
        call print
ar_LBB0_424:
        xor eax, eax
        cmp byte[rbp - 96], 97
        sete al
        mov dword[rbp - 64], eax
        movsxd r14, dword[rbp - 104]
        movsx eax, r13b
        mov dword[rbp - 56], eax
        push 1
        pop rax
        mov dword[rbp - 80], eax
        mov ebx, dword[rbp - 112]
ar_LBB0_425:
        cmp r14, qword[rbp - 168]
        jge ar_LBB0_520
        cmp r13b, 109
        mov qword[rbp - 96], r14
        je ar_LBB0_444
        cmp dword[ar_format+16], 0
        je ar_LBB0_444
        lea rax, [paths]
        mov rbx, qword[rax + 8*r14]
        mov rdi, rbx
        xor esi, esi
        call new_ref
        mov qword[rbp - 120], rax
        test rax, rax
        je ar_LBB0_521
        mov qword[rbp - 104], rbx
        mov rdi, rbx
        lea rsi, [rbp - 144]
        lea rdx, [rbp - 156]
        call snapshot
        cmp eax, 1
        jne ar_LBB0_523
        mov ebx, dword[rbp - 156]
        mov r14, qword[rbp - 144]
        cmp ebx, 8
        mov dword[rbp - 128], ebx
        jb ar_LBB0_463
        mov rdi, r14
        lea rsi, [magic]
        push 8
        pop rdx
        call equal
        test eax, eax
        jne ar_LBB0_433
        mov rdi, r14
        lea rsi, [thin_magic]
        push 8
        pop rdx
        call equal
        test eax, eax
        je ar_LBB0_463
ar_LBB0_433:
        mov rax, qword[add_thin.source]
        test rax, rax
        jne ar_LBB0_435
        mov edi, 1245192
        call reserve
        mov qword[add_thin.source], rax
        test rax, rax
        je ar_LBB0_526
ar_LBB0_435:
        lea r8, [rax + 196608]
        lea r9, [rax + 1245184]
        lea rcx, [rbp - 240]
        mov qword[rsp], rcx
        mov rdi, qword[rbp - 104]
        mov rsi, r14
        mov edx, dword[rbp - 128]
        mov rcx, rax
        call read_archive
        test eax, eax
        je ar_LBB0_526
        push -1
        pop r12
        push 20
        pop rbx
ar_LBB0_437:
        mov r15, qword[add_thin.source]
        mov eax, dword[r15 + 1245184]
        inc r12
        cmp r12, rax
        jae ar_LBB0_464
        cmp dword[rbp - 224], 0
        je ar_LBB0_442
        mov rdi, qword[r15 + rbx + 20]
        test rdi, rdi
        jne ar_LBB0_441
        mov rdi, qword[r15 + rbx - 20]
ar_LBB0_441:
        mov rsi, qword[rbp - 104]
        call new_ref
        mov rdi, rax
        mov eax, dword[rbp - 224]
        jmp ar_LBB0_443
ar_LBB0_442:
        xor eax, eax
        mov rdi, qword[rbp - 120]
ar_LBB0_443:
        lea r14, [rbx + 48]
        lea rcx, [r15 + rbx]
        test eax, eax
        lea rax, [r15 + rbx + 12]
        cmovne rcx, rax
        mov edx, dword[rcx]
        mov rsi, qword[rax - 32]
        mov rcx, qword[rax - 24]
        mov r8d, dword[rax - 16]
        mov eax, dword[rbp - 64]
        mov dword[rsp + 8], eax
        mov rax, qword[rbp - 72]
        mov qword[rsp], rax
        mov r9d, dword[rbp - 56]
        call add_ref
        mov rbx, r14
        test eax, eax
        je ar_LBB0_437
        jmp ar_LBB0_416
ar_LBB0_444:
        lea rax, [paths]
        mov rbx, qword[rax + 8*r14]
        cmp byte[full_path], 0
        mov r12, rbx
        jne ar_LBB0_446
        mov rdi, rbx
        call base
        mov r12, rax
ar_LBB0_446:
        push -1
        pop r15
        cmp r13b, 113
        je ar_LBB0_451
        mov rdi, r12
        push 1
        pop rsi
        call locate
        mov r15d, eax
        cmp r13b, 109
        jne ar_LBB0_451
        test r15d, r15d
        js ar_LBB0_528
        mov edi, r15d
        push 109
        pop rsi
        mov rdx, qword[rbp - 72]
        mov ecx, dword[rbp - 64]
        call reposition
        cmp dword[verbose], 0
        mov ebx, dword[rbp - 112]
        mov r14, qword[rbp - 96]
        je ar_LBB0_466
        push 109
        pop rdi
        jmp ar_LBB0_462
ar_LBB0_451:
        mov rdi, r12
        call length
        mov rdi, r12
        mov esi, eax
        xor edx, edx
        call valid_member
        test eax, eax
        je ar_LBB0_493
        mov rsi, qword[target]
        mov rdi, rbx
        call same_path
        test eax, eax
        jne ar_LBB0_493
        mov eax, dword[count]
        test r15d, r15d
        jns ar_LBB0_455
        cmp eax, 4096
        je ar_LBB0_524
ar_LBB0_455:
        mov edx, r15d
        mov ecx, r15d
        test r15d, r15d
        jns ar_LBB0_457
        lea ecx, [rax + 1]
        mov dword[count], ecx
        mov ecx, eax
ar_LBB0_457:
        mov ebx, ecx
        lea rax, [paths]
        mov rcx, qword[rbp - 96]
        mov rdi, qword[rax + 8*rcx]
        imul r14, rbx, 48
        lea rax, [members]
        lea rsi, [r14 + rax]
        add rsi, 8
        lea rdx, [r14 + rax]
        add rdx, 16
        call snapshot
        cmp eax, 1
        jne ar_LBB0_525
        lea rax, [members]
        mov qword[r14 + rax], r12
        mov dword[r14 + rax + 28], 1
        mov rdx, qword[rbp - 72]
        test rdx, rdx
        je ar_LBB0_460
        mov edi, ebx
        mov esi, dword[rbp - 56]
        mov ecx, dword[rbp - 64]
        call reposition
ar_LBB0_460:
        cmp dword[verbose], 0
        mov ebx, dword[rbp - 112]
        mov r14, qword[rbp - 96]
        je ar_LBB0_466
        test r15d, r15d
        push 114
        pop rdi
        push 97
        pop rax
        cmovs edi, eax
ar_LBB0_462:
        mov rsi, r12
        call action
        jmp ar_LBB0_466
ar_LBB0_463:
        mov eax, dword[rbp - 64]
        mov dword[rsp + 8], eax
        mov rax, qword[rbp - 72]
        mov qword[rsp], rax
        mov rdi, qword[rbp - 120]
        xor esi, esi
        xor edx, edx
        mov rcx, r14
        mov r8d, ebx
        mov r9d, dword[rbp - 56]
        call add_ref
        test eax, eax
        je ar_LBB0_465
        jmp ar_LBB0_416
ar_LBB0_464:
        mov r14, qword[rbp - 144]
ar_LBB0_465:
        mov rdi, r14
        call release
        mov eax, dword[rbp - 128]
        sub dword[allocated], eax
        mov ebx, dword[rbp - 112]
        mov r14, qword[rbp - 96]
ar_LBB0_466:
        inc r14
        jmp ar_LBB0_425
ar_LBB0_467:
        lea rdi, [ar_L_str_47]
        jmp ar_LBB0_491
ar_LBB0_468:
        lea rdi, [ar_L_str_51]
ar_LBB0_469:
        mov rsi, r14
        jmp ar_LBB0_385
ar_LBB0_470:
        lea rdi, [ar_L_str_39]
        jmp ar_LBB0_383
ar_LBB0_471:
        movsxd r15, dword[rbp - 104]
        lea rax, [paths]
        lea rbx, [rax + 8*r15]
ar_LBB0_472:
        cmp r15, qword[rbp - 168]
        jge ar_LBB0_480
        mov r12, qword[rbx]
        mov rdi, r12
        mov esi, r14d
        call locate
        test eax, eax
        js ar_LBB0_488
        mov eax, eax
        imul rax, rax, 48
        lea rcx, [members]
        mov dword[rax + rcx + 28], 1
        inc r15
        add rbx, 8
        jmp ar_LBB0_472
ar_LBB0_475:
        lea rdi, [ar_L_str_82]
        jmp ar_LBB0_491
ar_LBB0_476:
        lea rdi, [ar_L_str_29]
        jmp ar_LBB0_371
ar_LBB0_477:
        lea rdi, [ar_L_str_47]
        jmp ar_LBB0_495
ar_LBB0_478:
        lea rdi, [ar_L_str_30]
        jmp ar_LBB0_371
ar_LBB0_479:
        lea rdi, [ar_L_str_19]
        jmp ar_LBB0_383
ar_LBB0_480:
        cmp byte[rbp - 80], 0
        je ar_LBB0_496
        mov eax, dword[count]
        xor ecx, ecx
        lea rdx, [members+28]
        lea rsi, [extraction]
        xor edi, edi
        mov r9d, dword[rbp - 136]
        mov r10, qword[rbp - 104]
ar_LBB0_482:
        cmp rax, rcx
        je ar_LBB0_514
        cmp r10d, r9d
        je ar_LBB0_485
        cmp dword[rdx], 0
        je ar_LBB0_486
ar_LBB0_485:
        mov r8d, edi
        inc edi
        mov dword[rsi + 4*r8], ecx
ar_LBB0_486:
        inc rcx
        add rdx, 48
        jmp ar_LBB0_482
ar_LBB0_487:
        lea rdi, [ar_L_str_57]
        jmp ar_LBB0_469
ar_LBB0_488:
        lea rdi, [ar_L_str_47]
        mov rsi, r12
        jmp ar_LBB0_413
ar_LBB0_489:
        lea rdi, [ar_L_str_58]
        jmp ar_LBB0_469
ar_LBB0_490:
        lea rdi, [ar_L_str_9]
ar_LBB0_491:
        mov rsi, rbx
        jmp ar_LBB0_385
ar_LBB0_492:
        lea rdi, [ar_L_str_55]
        jmp ar_LBB0_383
ar_LBB0_493:
        movsxd rax, dword[rbp - 96]
        lea rcx, [paths]
        mov rsi, qword[rcx + 8*rax]
        lea rdi, [ar_L_str_82]
        jmp ar_LBB0_522
ar_LBB0_494:
        lea rdi, [ar_L_str_56]
ar_LBB0_495:
        mov rsi, r12
        jmp ar_LBB0_385
ar_LBB0_496:
        mov rax, qword[rbp - 104]
        cmp eax, dword[rbp - 136]
        sete al
        cmp r13b, 100
        setne bl
        and bl, al
        xor r12d, r12d
        push 1
        pop rax
        mov dword[rbp - 80], eax
        lea r15, [members]
        mov dword[rbp - 72], 0
ar_LBB0_497:
        mov eax, dword[count]
        cmp r12, rax
        jae ar_LBB0_516
        cmp dword[r15 + 28], 0
        setne al
        or al, bl
        je ar_LBB0_504
        mov eax, dword[verbose]
        cmp r13b, 112
        je ar_LBB0_508
        cmp dword[rbp - 64], 116
        jne ar_LBB0_511
        test eax, eax
        je ar_LBB0_503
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
        je ar_LBB0_416
ar_LBB0_503:
        mov rdi, qword[r15]
        call print
        lea rdi, [ar_L_str_15]
        call print
        jmp ar_LBB0_513
ar_LBB0_504:
        cmp r13b, 100
        jne ar_LBB0_513
        mov eax, dword[rbp - 72]
        cmp r12, rax
        je ar_LBB0_507
        imul rdi, rax, 48
        lea rax, [members]
        add rdi, rax
        mov rsi, r15
        push 48
        pop rdx
        call copy
ar_LBB0_507:
        inc dword[rbp - 72]
        jmp ar_LBB0_513
ar_LBB0_508:
        test eax, eax
        je ar_LBB0_510
        mov rsi, qword[r15]
        push 112
        pop rdi
        call action
ar_LBB0_510:
        mov rdi, qword[r15 + 8]
        mov esi, dword[r15 + 16]
        call output
        test eax, eax
        jne ar_LBB0_513
        jmp ar_LBB0_529
ar_LBB0_511:
        test eax, eax
        je ar_LBB0_513
        mov rsi, qword[r15]
        push 100
        pop rdi
        call action
ar_LBB0_513:
        inc r12
        add r15, 48
        jmp ar_LBB0_497
ar_LBB0_514:
        xor esi, esi
        call extract
        test eax, eax
        jne ar_LBB0_414
        jmp ar_LBB0_518
ar_LBB0_515:
        lea rdi, [ar_L_str_12]
        mov rsi, r13
        jmp ar_LBB0_385
ar_LBB0_516:
        cmp r13b, 100
        jne ar_LBB0_518
        mov eax, dword[rbp - 72]
        mov dword[count], eax
        mov ebx, dword[rbp - 112]
        jmp ar_LBB0_520
ar_LBB0_518:
        cmp r13b, 100
        mov ebx, dword[rbp - 112]
        je ar_LBB0_520
        mov dword[rbp - 80], 0
        cmp dword[rbp - 56], 0
        je ar_LBB0_416
ar_LBB0_520:
        xor esi, esi
        test ebx, ebx
        sete sil
        mov edi, dword[rbp - 88]
        call rebuild
        jmp ar_LBB0_415
ar_LBB0_521:
        lea rdi, [ar_L_str_90]
        mov rsi, rbx
        jmp ar_LBB0_522
ar_LBB0_523:
        lea rdi, [ar_L_str_9]
        jmp ar_LBB0_527
ar_LBB0_524:
        lea rdi, [ar_L_str_55]
        xor esi, esi
        jmp ar_LBB0_522
ar_LBB0_525:
        lea rax, [paths]
        mov rcx, qword[rbp - 96]
        mov rsi, qword[rax + 8*rcx]
        lea rdi, [ar_L_str_9]
        jmp ar_LBB0_522
ar_LBB0_526:
        lea rdi, [ar_L_str_91]
ar_LBB0_527:
        mov rsi, qword[rbp - 104]
ar_LBB0_522:
        call error
        jmp ar_LBB0_416
ar_LBB0_528:
        movsxd rax, dword[rbp - 96]
        lea rcx, [paths]
        mov rsi, qword[rcx + 8*rax]
        lea rdi, [ar_L_str_47]
        jmp ar_LBB0_522
ar_LBB0_529:
        mov rsi, qword[r15]
        lea rdi, [ar_L_str_60]
        jmp ar_LBB0_522
usage:
        push rbp
        mov rbp, rsp
        lea rdi, [ar_L_str_16]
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
base:
        push rbp
        mov rbp, rsp
        mov rax, rdi
        lea rcx, [rdi + 1]
ar_LBB4_1:
        movzx edx, byte[rcx - 1]
        cmp edx, 47
        je ar_LBB4_5
        cmp edx, 92
        je ar_LBB4_5
        test edx, edx
        jne ar_LBB4_6
        jmp ar_LBB4_4
ar_LBB4_5:
        mov rax, rcx
ar_LBB4_6:
        inc rcx
        jmp ar_LBB4_1
ar_LBB4_4:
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
        jb ar_LBB5_21
        mov r12, rdi
        mov r13d, r15d
        cmp byte[rdi + r13 - 1], 47
        je ar_LBB5_21
        xor ebx, ebx
        cmp byte[r12], 47
        sete bl
        push 1
        pop r14
ar_LBB5_3:
        cmp ebx, r15d
        jae ar_LBB5_21
        mov edi, ebx
        xor esi, esi
        mov rax, rdi
ar_LBB5_5:
        cmp rax, r13
        jae ar_LBB5_15
        cmp byte[r12 + rax], 47
        je ar_LBB5_8
        inc rax
        inc esi
        jmp ar_LBB5_5
ar_LBB5_8:
        cmp esi, 1
        jne ar_LBB5_13
        cmp byte[r12 + rdi], 46
        jne ar_LBB5_12
ar_LBB5_10:
        mov ebx, eax
        jmp ar_LBB5_11
ar_LBB5_13:
        cmp dword[rbp - 44], 0
        je ar_LBB5_15
        cmp esi, 2
        jne ar_LBB5_15
        cmp byte[r12 + rdi], 46
        jne ar_LBB5_18
        movsxd rcx, ebx
        cmp byte[r12 + rcx + 1], 46
        je ar_LBB5_10
ar_LBB5_18:
        mov ebx, eax
        push 2
        pop rsi
        jmp ar_LBB5_19
ar_LBB5_15:
        mov ebx, eax
ar_LBB5_19:
        add rdi, r12
        call safe_name
        test eax, eax
        je ar_LBB5_20
ar_LBB5_11:
        inc ebx
        jmp ar_LBB5_3
ar_LBB5_12:
        mov ebx, eax
        mov esi, r14d
        jmp ar_LBB5_19
ar_LBB5_20:
        xor r14d, r14d
ar_LBB5_21:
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
ar_LBB6_1:
        inc eax
        cmp byte[rdi + rax], 0
        jne ar_LBB6_1
        pop rbp
        ret
error:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov rbx, rsi
        mov r14, rdi
        lea rdi, [ar_L_str_83]
        call print
        mov rdi, r14
        call print
        test rbx, rbx
        je ar_LBB7_2
        lea rdi, [ar_L_str_84]
        call print
        mov rdi, rbx
        call print
ar_LBB7_2:
        lea rdi, [ar_L_str_15]
        pop rbx
        pop r14
        pop rbp
        jmp print
snapshot:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 40
        mov rbx, rdx
        mov r14, rsi
        mov r15, rdi
        push 34
        pop rdi
        lea rdx, [rbp - 80]
        push 40
        pop rcx
        mov rsi, r15
        call ar_mutate
        cmp rax, -3
        je ar_LBB8_7
        test rax, rax
        jne ar_LBB8_5
        test byte[rbp - 80], 16
        jne ar_LBB8_5
        mov r12, qword[rbp - 48]
        cmp r12, 67108864
        ja ar_LBB8_5
        mov eax, 134217728
        sub eax, dword[allocated]
        cmp r12, rax
        jbe ar_LBB8_9
ar_LBB8_5:
        push -1
ar_LBB8_6:
        pop r13
        jmp ar_LBB8_8
ar_LBB8_7:
        xor r13d, r13d
ar_LBB8_8:
        mov eax, r13d
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ar_LBB8_9:
        mov edi, r12d
        call reserve
        push -1
        pop r13
        test rax, rax
        je ar_LBB8_8
        mov rdi, r15
        mov r15, rax
        mov rsi, rax
        mov rdx, r12
        call load_bounded
        cmp rax, r12
        jne ar_LBB8_8
        add dword[allocated], r12d
        mov qword[r14], r15
        mov dword[rbx], r12d
        push 1
        jmp ar_LBB8_6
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
        mov edi, 1245192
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
        lea rcx, [r15 + 196608]
        lea r8, [r15 + 1245184]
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
        mov esi, dword[rdi + 1245184]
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
        lea rbx, [r14 + 48]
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
        mov dword[rbp - 132], esi
        mov dword[rbp - 60], edi
        lea rax, [rbp - 112]
        and qword[rax + 16], 0
        xorps xmm0, xmm0
        movaps dqword[rax], xmm0
        push 8
        pop r15
        xor r13d, r13d
        lea rbx, [members]
        xor eax, eax
        mov qword[rbp - 48], rax
ar_LBB10_1:
        mov eax, dword[count]
        cmp r13, rax
        jae ar_LBB10_18
        mov rdi, rbx
        lea rsi, [rbp - 112]
        call exports
        test eax, eax
        je ar_LBB10_21
        mov r14, qword[rbx]
        mov rdi, r14
        call length
        cmp dword[ar_format+16], 0
        mov qword[rbp - 72], r15
        je ar_LBB10_9
        test r13, r13
        je ar_LBB10_12
        mov rsi, qword[rbx - 8]
        mov r12, qword[rbx + 40]
        test r12, r12
        mov rdi, r12
        cmove rdi, r14
        test rsi, rsi
        jne ar_LBB10_7
        mov rsi, qword[rbx - 48]
ar_LBB10_7:
        call same
        test eax, eax
        je ar_LBB10_13
        mov eax, dword[rbx - 24]
        mov dword[rbx + 24], eax
        jmp ar_LBB10_14
ar_LBB10_9:
        mov r12d, eax
        cmp dword[ar_format], 0
        je ar_LBB10_16
        mov rdi, r14
        mov esi, r12d
        xor edx, edx
        call bsd_index
        test eax, eax
        jne ar_LBB10_33
        push 4
        pop rcx
        sub ecx, r12d
        sub ecx, r15d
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
        jmp ar_LBB10_15
ar_LBB10_12:
        mov r12, qword[members+40]
ar_LBB10_13:
        mov r15, qword[rbp - 48]
        mov dword[rbx + 24], r15d
        test r12, r12
        cmovne r14, r12
        mov rdi, r14
        call length
        add r15d, eax
        add r15d, 2
        mov qword[rbp - 48], r15
ar_LBB10_14:
        push 60
        pop r15
ar_LBB10_15:
        mov eax, r15d
        mov r15, qword[rbp - 72]
        add r15, rax
        inc r13
        add rbx, 48
        jmp ar_LBB10_1
ar_LBB10_16:
        mov eax, dword[rbx + 16]
        mov ecx, eax
        and ecx, 1
        lea r15d, [rax + rcx]
        add r15d, 60
        mov rdi, r14
        mov esi, r12d
        call gnu_long
        test eax, eax
        je ar_LBB10_15
        mov rax, qword[rbp - 48]
        mov dword[rbx + 24], eax
        add eax, r12d
        add eax, 2
        mov qword[rbp - 48], rax
        jmp ar_LBB10_15
ar_LBB10_18:
        lea rdi, [rbp - 112]
        call index_bytes
        mov r14d, eax
        cmp dword[rbp - 60], 0
        je ar_LBB10_22
        cmp dword[ar_format], 0
        mov rcx, qword[rbp - 48]
        je ar_LBB10_23
        lea eax, [r14 + 7]
        and eax, -8
        add eax, 20
        jmp ar_LBB10_24
ar_LBB10_21:
        mov rdi, rbx
        call is_coff
        test eax, eax
        lea rax, [ar_L_str_96]
        lea rdi, [ar_L_str_95]
        cmove rdi, rax
        mov rsi, qword[rbx]
        jmp ar_LBB10_85
ar_LBB10_22:
        mov rcx, qword[rbp - 48]
        jmp ar_LBB10_25
ar_LBB10_23:
        mov eax, r14d
        and eax, 1
        add eax, r14d
ar_LBB10_24:
        add eax, 60
        add r15, rax
ar_LBB10_25:
        mov ebx, ecx
        and ebx, 1
        test ecx, ecx
        lea eax, [rcx + rbx + 60]
        mov edi, eax
        cmove edi, ecx
        add rdi, r15
        cmp rdi, 67108865
        jb ar_LBB10_27
        mov rsi, qword[target]
        lea rdi, [ar_L_str_98]
        jmp ar_LBB10_85
ar_LBB10_27:
        mov dword[rbp - 72], eax
        mov qword[rbp - 176], rdi
        call sparse
        test rax, rax
        je ar_LBB10_76
        mov r13, rax
        mov qword[rbp - 144], r14
        cmp dword[ar_format+16], 0
        lea rax, [magic]
        lea rsi, [thin_magic]
        cmove rsi, rax
        push 8
        pop r14
        mov rdi, r13
        mov edx, r14d
        call copy
        cmp dword[rbp - 60], 0
        mov qword[rbp - 88], r13
        je ar_LBB10_37
        mov ecx, dword[ar_format+8]
        xor eax, eax
        mov dword[rbp - 80], ecx
        test ecx, ecx
        setne al
        lea r12d, [4*rax + 4]
        mov r14d, dword[rbp - 112]
        call record_size
        mov r15d, eax
        mov dword[rbp - 120], r14d
        imul r15d, r14d
        lea rdi, [r13 + 8]
        cmp dword[ar_format], 0
        mov dword[rbp - 128], r12d
        mov eax, r12d
        mov qword[rbp - 56], rax
        mov r12d, r15d
        je ar_LBB10_35
        mov rax, qword[rbp - 144]
        lea ecx, [rax + 7]
        and ecx, -8
        cmp dword[ar_format+12], 0
        lea rax, [ar_L_str_87]
        lea rdx, [ar_L_str_86]
        cmove rdx, rax
        lea rax, [ar_L_str_89]
        lea rsi, [ar_L_str_88]
        cmove rsi, rax
        cmp dword[rbp - 80], 0
        cmovne rsi, rdx
        push 20
        pop rdx
        mov qword[rbp - 80], r12
        mov r12, rcx
        call bsd_header
        mov rax, qword[rbp - 88]
        lea r14, [rax + 88]
        mov rdi, r14
        mov r13d, dword[rbp - 128]
        mov esi, r13d
        mov edx, r15d
        call store_word
        mov rax, qword[rbp - 56]
        mov r15, qword[rbp - 88]
        add rax, r15
        add rax, 88
        mov qword[rbp - 120], rax
        mov rcx, qword[rbp - 80]
        lea rdi, [rax + rcx]
        mov edx, dword[rbp - 108]
        mov esi, r13d
        call store_word
        mov eax, dword[rbp - 144]
        mov r13, r15
ar_LBB10_31:
        cmp rax, r12
        jae ar_LBB10_34
        mov byte[r14 + rax], 0
        inc rax
        jmp ar_LBB10_31
ar_LBB10_33:
        lea rdi, [ar_L_str_97]
        mov rsi, r14
        jmp ar_LBB10_85
ar_LBB10_34:
        mov rax, qword[rbp - 120]
        mov qword[rbp - 104], rax
        mov rax, qword[rbp - 56]
        lea rax, [r14 + 2*rax]
        add rax, qword[rbp - 80]
        mov qword[rbp - 96], rax
        mov r14, r12
        add r14d, 88
        jmp ar_LBB10_36
ar_LBB10_35:
        cmp dword[rbp - 80], 0
        lea rax, [ar_L_str_67]
        lea rsi, [ar_L_str_85]
        cmove rsi, rax
        mov r15, qword[rbp - 144]
        mov edx, r15d
        call header
        mov r13, qword[rbp - 88]
        lea rdi, [r13 + 68]
        mov esi, dword[rbp - 128]
        mov edx, dword[rbp - 120]
        call store_word
        mov rax, qword[rbp - 56]
        add rax, r13
        add rax, 68
        mov qword[rbp - 104], rax
        add r12, rax
        mov qword[rbp - 96], r12
        mov eax, r15d
        and eax, 1
        lea r14d, [r15 + rax]
        add r14d, 68
ar_LBB10_36:
        and qword[rbp - 112], 0
ar_LBB10_37:
        mov r12d, r14d
        add r12, r13
        mov r15, qword[rbp - 48]
        test r15d, r15d
        je ar_LBB10_41
        lea rsi, [ar_L_str_99]
        mov rdi, r12
        mov edx, r15d
        call header
        cmp dword[ar_format+16], 0
        je ar_LBB10_40
        lea rdi, [r12 + 48]
        add ebx, r15d
        mov esi, ebx
        call decimal
ar_LBB10_40:
        add r12, 60
        mov qword[rbp - 48], r12
        add r14d, dword[rbp - 72]
        jmp ar_LBB10_42
ar_LBB10_41:
        mov qword[rbp - 48], r12
ar_LBB10_42:
        xor r12d, r12d
ar_LBB10_43:
        mov eax, dword[count]
        mov r13d, r14d
        cmp r12, rax
        mov qword[rbp - 72], r14
        jae ar_LBB10_62
        imul r15, r12, 48
        lea rax, [members]
        lea rbx, [rax + r15]
        mov dword[r15 + rax + 20], r14d
        cmp dword[rbp - 60], 0
        je ar_LBB10_46
        mov rdi, rbx
        lea rsi, [rbp - 112]
        call exports
        test eax, eax
        je ar_LBB10_68
ar_LBB10_46:
        add r13, qword[rbp - 88]
        cmp dword[ar_format+16], 0
        je ar_LBB10_52
        mov rdi, r13
        lea rsi, [ar_L_str_67]
        xor edx, edx
        call header
        lea rdi, [r13 + 48]
        lea r14, [members]
        mov esi, dword[r15 + r14 + 16]
        call decimal
        lea rdi, [r13 + 1]
        mov esi, dword[r15 + r14 + 24]
        call decimal
        cmp dword[r15 + r14 + 32], 0
        je ar_LBB10_49
        lea rcx, [r15 + r14]
        add rcx, 32
        lea edx, [rax + 1]
        add eax, 2
        mov byte[r13 + rdx], 58
        add rax, r13
        mov esi, dword[rcx]
        mov rdi, rax
        call decimal
ar_LBB10_49:
        mov rax, r14
        mov r14, qword[r15 + r14 + 40]
        test r14, r14
        jne ar_LBB10_51
        mov r14, qword[rbx]
ar_LBB10_51:
        add r15, rax
        add r15, 24
        mov rdi, r14
        call length
        mov ebx, eax
        mov edi, dword[r15]
        mov r13, qword[rbp - 48]
        add rdi, r13
        mov rsi, r14
        mov edx, eax
        call copy
        mov eax, dword[r15]
        add rax, r13
        mov edi, ebx
        add rdi, rax
        lea rsi, [ar_L_str_101]
        push 2
        pop rdx
        call copy
        push 60
        pop rax
        jmp ar_LBB10_61
ar_LBB10_52:
        cmp dword[ar_format], 0
        je ar_LBB10_57
        mov eax, dword[ar_format+4]
        lea rcx, [members]
        add r15, rcx
        add r15, 16
        mov ecx, dword[r15]
        mov edx, dword[r15 + 8]
        mov r14d, ecx
        neg r14d
        and r14d, 7
        test eax, eax
        cmove r14d, eax
        mov rsi, qword[rbx]
        add ecx, r14d
        mov rdi, r13
        call bsd_header
        mov eax, dword[r15 + 8]
        add rax, r13
        add rax, 60
        xor ecx, ecx
ar_LBB10_54:
        cmp r14d, ecx
        je ar_LBB10_56
        mov edx, dword[r15]
        add edx, ecx
        mov byte[rax + rdx], 10
        inc ecx
        jmp ar_LBB10_54
ar_LBB10_56:
        add r14d, dword[r15 + 8]
        add r14d, dword[r15]
        mov eax, r14d
        and eax, 1
        add eax, r14d
        add eax, 60
        jmp ar_LBB10_61
ar_LBB10_57:
        lea rax, [members]
        mov edx, dword[r15 + rax + 16]
        mov rdi, r13
        lea rsi, [ar_L_str_102]
        call header
        mov rdi, qword[rbx]
        mov qword[rbp - 56], rdi
        call length
        mov r14d, eax
        mov rdi, qword[rbp - 56]
        mov esi, eax
        call gnu_long
        mov dword[rbp - 56], r14d
        mov r14d, r14d
        test eax, eax
        je ar_LBB10_59
        mov byte[r13], 47
        inc r13
        lea rax, [members]
        mov esi, dword[r15 + rax + 24]
        mov rdi, r13
        call decimal
        lea rax, [members]
        mov edi, dword[r15 + rax + 24]
        mov r13, qword[rbp - 48]
        add rdi, r13
        mov rsi, qword[rbx]
        mov edx, dword[rbp - 56]
        call copy
        lea rbx, [members]
        mov eax, dword[r15 + rbx + 24]
        add rax, r13
        add r14, rax
        mov rdi, r14
        lea rsi, [ar_L_str_101]
        push 2
        pop rdx
        call copy
        mov rax, rbx
        jmp ar_LBB10_60
ar_LBB10_59:
        mov rsi, qword[rbx]
        mov rdi, r13
        mov edx, dword[rbp - 56]
        call copy
        mov byte[r13 + r14], 47
        lea rax, [members]
ar_LBB10_60:
        add rax, r15
        add rax, 16
        mov eax, dword[rax]
        mov ecx, eax
        and ecx, 1
        add eax, ecx
        add eax, 60
ar_LBB10_61:
        mov r14, qword[rbp - 72]
        add r14d, eax
        inc r12
        jmp ar_LBB10_43
ar_LBB10_62:
        cmp dword[rbp - 60], 0
        je ar_LBB10_78
        cmp dword[ar_format+12], 0
        je ar_LBB10_78
        mov eax, dword[rbp - 112]
        mov qword[rbp - 56], rax
        cmp rax, 2
        jb ar_LBB10_78
        call record_size
        mov dword[rbp - 48], eax
        mov rax, qword[rbp - 56]
        mov r14d, eax
        shr r14d, 1
        dec r14d
        lea rbx, [rbp - 112]
ar_LBB10_66:
        cmp r14d, -1
        je ar_LBB10_69
        mov rdi, rbx
        mov esi, r14d
        mov rdx, qword[rbp - 56]
        mov ecx, dword[rbp - 48]
        call ranlib_sift
        dec r14d
        jmp ar_LBB10_66
ar_LBB10_68:
        mov rsi, qword[rbx]
        lea rdi, [ar_L_str_100]
        jmp ar_LBB10_85
ar_LBB10_69:
        lea rax, [rbp - 112]
        mov rax, qword[rax + 8]
        mov qword[rbp - 128], rax
        mov rax, qword[rbp - 56]
        lea r12d, [rax - 1]
        mov ebx, dword[rbp - 48]
        imul ebx, r12d
        mov r15d, r12d
        mov r14d, dword[rbp - 48]
ar_LBB10_70:
        sub r15d, 1
        jb ar_LBB10_72
        mov esi, ebx
        mov rdi, qword[rbp - 128]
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
        jmp ar_LBB10_70
ar_LBB10_72:
        mov edi, dword[rbp - 108]
        call reserve
        mov qword[rbp - 168], rax
        test rax, rax
        je ar_LBB10_76
        mov eax, dword[rbp - 48]
        shr eax, 1
        mov dword[rbp - 148], eax
        xor ecx, ecx
        mov rax, qword[rbp - 96]
        mov qword[rbp - 160], rax
        xor r14d, r14d
ar_LBB10_74:
        sub qword[rbp - 56], 1
        jb ar_LBB10_77
        mov r12d, ecx
        add r12, qword[rbp - 128]
        xor edx, edx
        cmp dword[ar_format+20], 0
        sete dl
        mov rdi, r12
        mov qword[rbp - 80], r14
        mov r14d, dword[rbp - 148]
        mov esi, r14d
        mov dword[rbp - 120], ecx
        call ar_word
        mov r15d, eax
        add r15, qword[rbp - 160]
        mov rdi, r15
        call length
        mov ebx, eax
        lea eax, [rbx + 1]
        mov dword[rbp - 152], eax
        mov rdi, r12
        mov esi, r14d
        mov r14, qword[rbp - 80]
        mov edx, r14d
        call store_word
        mov edi, r14d
        add rdi, qword[rbp - 168]
        mov rsi, r15
        mov edx, dword[rbp - 152]
        call copy
        mov ecx, dword[rbp - 120]
        add r14d, ebx
        inc r14d
        add ecx, dword[rbp - 48]
        jmp ar_LBB10_74
ar_LBB10_76:
        lea rdi, [ar_L_str_19]
        xor esi, esi
        jmp ar_LBB10_85
ar_LBB10_77:
        mov rdi, qword[rbp - 160]
        mov rbx, qword[rbp - 168]
        mov rsi, rbx
        mov edx, r14d
        call copy
        mov rdi, rbx
        call release
        mov r14, qword[rbp - 72]
ar_LBB10_78:
        cmp qword[rbp - 176], r13
        jne ar_LBB10_84
        cmp dword[rbp - 60], 0
        je ar_LBB10_81
        lea rdi, [rbp - 112]
        call index_bytes
        cmp dword[rbp - 144], eax
        jne ar_LBB10_84
ar_LBB10_81:
        cmp dword[ar_format+16], 0
        mov rdi, qword[target]
        je ar_LBB10_87
        mov r12, qword[rbp - 88]
        mov rsi, r12
        mov edx, r14d
        mov ecx, dword[rbp - 132]
        call publish
ar_LBB10_83:
        mov ebx, eax
        jmp ar_LBB10_89
ar_LBB10_84:
        mov rsi, qword[target]
        lea rdi, [ar_L_str_103]
ar_LBB10_85:
        call error
        push 1
        pop rax
ar_LBB10_86:
        add rsp, 136
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ar_LBB10_87:
        call response_alias
        xor ebx, ebx
        test eax, eax
        mov r12, qword[rbp - 88]
        jne ar_LBB10_89
        mov rsi, qword[target]
        mov edx, dword[rbp - 132]
        xor ebx, ebx
        push 6
        pop rdi
        xor ecx, ecx
        call ar_mutate
        test rax, rax
        je ar_LBB10_91
ar_LBB10_89:
        mov rdi, r12
        call release
        xor eax, eax
        test ebx, ebx
        jne ar_LBB10_86
        mov rsi, qword[target]
        lea rdi, [ar_L_str_104]
        jmp ar_LBB10_85
ar_LBB10_91:
        mov r13, r14
        xor ebx, ebx
        lea r14, [members+24]
        xor ecx, ecx
ar_LBB10_92:
        mov eax, dword[count]
        mov edi, ecx
        cmp rbx, rax
        jae ar_LBB10_103
        cmp dword[ar_format], 0
        je ar_LBB10_95
        mov eax, dword[r14]
        jmp ar_LBB10_96
ar_LBB10_95:
        xor eax, eax
ar_LBB10_96:
        mov r15d, dword[r14 - 4]
        add r15d, 60
        add r15d, eax
        mov esi, r15d
        sub esi, ecx
        jb ar_LBB10_102
        mov eax, r13d
        sub eax, r15d
        jb ar_LBB10_102
        cmp dword[r14 - 8], eax
        ja ar_LBB10_102
        add rdi, r12
        call append_bytes
        test eax, eax
        je ar_LBB10_102
        mov rdi, qword[r14 - 16]
        mov esi, dword[r14 - 8]
        call append_bytes
        test eax, eax
        je ar_LBB10_102
        add r15d, dword[r14 - 8]
        inc rbx
        add r14, 48
        mov ecx, r15d
        jmp ar_LBB10_92
ar_LBB10_102:
        xor edi, edi
        jmp ar_LBB10_104
ar_LBB10_103:
        mov rax, r12
        add rax, rdi
        mov rsi, r13
        sub esi, ecx
        mov rdi, rax
        call append_bytes
        mov edi, eax
ar_LBB10_104:
        call finish_write
        jmp ar_LBB10_83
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
        lea rdi, [ar_L_str_18]
        jmp ar_LBB11_9
ar_LBB11_8:
        lea rdi, [ar_L_str_17]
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
        lea rdi, [ar_L_str_24]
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
        lea rdi, [ar_L_str_21]
        jmp ar_LBB11_9
ar_LBB11_17:
        lea rdi, [ar_L_str_20]
        jmp ar_LBB11_9
ar_LBB11_13:
        lea rdi, [ar_L_str_19]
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
        lea rdi, [ar_L_str_22]
ar_LBB11_34:
        mov rsi, rbx
        call error
        jmp ar_LBB11_56
ar_LBB11_50:
        lea rdi, [ar_L_str_23]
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
        sub rsp, 10
        xor ecx, ecx
        push 10
        pop r8
ar_LBB18_1:
        mov eax, esi
        xor edx, edx
        div r8d
        or dl, 48
        mov r9d, ecx
        inc ecx
        mov byte[rbp + r9 - 10], dl
        cmp esi, 9
        mov esi, eax
        ja ar_LBB18_1
        mov eax, ecx
        lea edx, [rcx - 1]
        xor esi, esi
ar_LBB18_3:
        cmp rax, rsi
        je ar_LBB18_4
        mov r8d, edx
        mov r8b, byte[rbp + r8 - 10]
        mov byte[rdi + rsi], r8b
        inc rsi
        dec edx
        jmp ar_LBB18_3
ar_LBB18_4:
        mov eax, ecx
        add rsp, 10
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
        lea rdi, [ar_L_str_61]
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
        lea rdi, [ar_L_str_60]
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
        add r15, 48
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
        sub rsp, 40
        mov rbx, rsi
        mov r13d, edi
        xor r14d, r14d
        lea rax, [extraction]
        mov qword[rbp - 56], rax
        lea rcx, [members]
        push 1
        pop rax
        mov qword[rbp - 48], rax
        xor edx, edx
        mov qword[rbp - 80], r13
        mov qword[rbp - 72], rsi
ar_LBB22_1:
        cmp rdx, r13
        je ar_LBB22_2
        lea rax, [extraction]
        mov qword[rbp - 64], rdx
        mov eax, dword[rax + 4*rdx]
        imul rax, rax, 48
        mov r15, qword[rax + rcx]
        mov rdi, r15
        call base
        mov r12, rax
        mov rdi, qword[target]
        call base
        mov rdi, r12
        mov rsi, rax
        call folded
        test eax, eax
        jne ar_LBB22_10
        test rbx, rbx
        je ar_LBB22_15
        mov rdi, rbx
        call base
        mov rdi, r12
        mov rsi, rax
        call folded
        test eax, eax
        jne ar_LBB22_14
ar_LBB22_15:
        mov rdi, r15
        call response_alias
        test eax, eax
        jne ar_LBB22_16
        mov rdi, r15
        push 1
        pop rsi
        call extract_path
        test rax, rax
        je ar_LBB22_32
        xor ebx, ebx
ar_LBB22_19:
        movsx ecx, byte[rax]
        test ecx, ecx
        je ar_LBB22_21
        imul edx, ebx, 31
        lea esi, [rcx - 97]
        lea edi, [rcx - 32]
        cmp sil, 26
        movzx ebx, dil
        cmovae ebx, ecx
        add ebx, edx
        inc rax
        jmp ar_LBB22_19
ar_LBB22_21:
        lea rax, [extract.hash]
        mov rcx, qword[rbp - 64]
        mov dword[rax + 4*rcx], ebx
        xor r13d, r13d
ar_LBB22_22:
        cmp r14, r13
        je ar_LBB22_28
        lea rax, [extract.hash]
        cmp ebx, dword[r13 + rax]
        jne ar_LBB22_27
        lea rax, [extraction]
        mov eax, dword[r13 + rax]
        imul rax, rax, 48
        lea rcx, [members]
        mov r12, qword[rax + rcx]
        mov rdi, r15
        mov rsi, r12
        call same
        test eax, eax
        jne ar_LBB22_27
        mov rdi, r15
        mov rsi, r12
        call same_path
        test eax, eax
        jne ar_LBB22_26
ar_LBB22_27:
        add r13, 4
        jmp ar_LBB22_22
ar_LBB22_28:
        mov rdx, qword[rbp - 64]
        inc rdx
        add r14, 4
        mov r13, qword[rbp - 80]
        lea rcx, [members]
        mov rbx, qword[rbp - 72]
        jmp ar_LBB22_1
ar_LBB22_26:
        lea rdi, [ar_L_str_65]
ar_LBB22_11:
        mov rsi, r15
ar_LBB22_7:
        call error
ar_LBB22_8:
        mov rax, qword[rbp - 48]
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ar_LBB22_2:
        xor eax, eax
        mov qword[rbp - 48], rax
        xor ebx, ebx
ar_LBB22_3:
        cmp r13, rbx
        je ar_LBB22_8
        mov rax, qword[rbp - 56]
        mov eax, dword[rax]
        imul r12, rax, 48
        lea r14, [members]
        lea r15, [r14 + r12]
        mov rdi, qword[r12 + r14]
        xor esi, esi
        call extract_path
        test rax, rax
        je ar_LBB22_6
        mov rsi, qword[r12 + r14 + 8]
        mov edx, dword[r12 + r14 + 16]
        mov rdi, rax
        xor ecx, ecx
        call publish
        test eax, eax
        je ar_LBB22_6
        cmp dword[verbose], 0
        je ar_LBB22_31
        mov rsi, qword[r15]
        push 120
        pop rdi
        call action
ar_LBB22_31:
        inc rbx
        add qword[rbp - 56], 4
        jmp ar_LBB22_3
ar_LBB22_10:
        lea rdi, [ar_L_str_62]
        jmp ar_LBB22_11
ar_LBB22_16:
        lea rdi, [ar_L_str_63]
        jmp ar_LBB22_11
ar_LBB22_32:
        lea rdi, [ar_L_str_64]
        jmp ar_LBB22_11
ar_LBB22_6:
        xor eax, eax
        cmp rbx, r13
        setb al
        mov qword[rbp - 48], rax
        mov rsi, qword[r15]
        lea rdi, [ar_L_str_66]
        jmp ar_LBB22_7
ar_LBB22_14:
        lea rdi, [ar_L_str_57]
        jmp ar_LBB22_11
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
        lea rdi, [ar_L_str_55]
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
        lea rdi, [ar_L_str_56]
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
        imul rax, rax, 48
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
        add rdx, 48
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
        add r14, 48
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
        mov eax, edi
        imul r13, rax, 48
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
        jne ar_LBB35_3
ar_LBB35_1:
        xor r14d, r14d
        jmp ar_LBB35_2
ar_LBB35_3:
        mov r15d, esi
        lea rbx, [extract_path.buf+2]
        xor r14d, r14d
        xor esi, esi
        mov rdx, rbx
        call absolute_path
        test eax, eax
        je ar_LBB35_2
        lea r12, [working_dir]
        lea rsi, [ar_L_str_67]
        mov rdi, r12
        call same
        test eax, eax
        je ar_LBB35_5
        mov word[extract_path.buf], 14896
        lea rax, [extract_path.buf]
        mov qword[rbp - 56], rax
        push 1
        pop r13
        jmp ar_LBB35_7
ar_LBB35_5:
        mov qword[rbp - 56], rbx
        lea rdi, [working_dir]
        lea rsi, [ar_L_str_68]
        call same
        mov r13d, eax
ar_LBB35_7:
        test r15d, r15d
        je ar_LBB35_8
        mov r14, qword[rbp - 56]
        mov rdi, r14
        call length
        cmp eax, 4095
        ja ar_LBB35_1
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
        lea rsi, [ar_L_str_67]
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
ar_LBB35_11:
        cmp r15, qword[rbp - 72]
        ja ar_LBB35_8
        movzx ebx, byte[r15]
        cmp ebx, 47
        je ar_LBB35_14
        test ebx, ebx
        jne ar_LBB35_43
ar_LBB35_14:
        mov byte[r15], 0
        test r13d, r13d
        mov r13, qword[rbp - 56]
        je ar_LBB35_35
        mov rdi, r12
        lea rsi, [ar_L_str_69]
        call folded
        test eax, eax
        jne ar_LBB35_2
        mov rdi, r12
        lea rsi, [ar_L_str_70]
        call folded
        test eax, eax
        jne ar_LBB35_2
        mov rdi, r12
        lea rsi, [ar_L_str_71]
        call folded
        test eax, eax
        jne ar_LBB35_2
        mov rdi, r12
        call length
        mov eax, eax
        mov rcx, qword[rbp - 64]
        lea rdx, [rcx + rax]
        xor ecx, ecx
ar_LBB35_19:
        cmp rax, rcx
        je ar_LBB35_20
        mov sil, byte[rdx]
        add sil, -48
        inc rcx
        dec rdx
        cmp sil, 10
        jb ar_LBB35_19
        mov edx, eax
        sub edx, ecx
        inc edx
        jmp ar_LBB35_23
ar_LBB35_20:
        xor edx, edx
ar_LBB35_23:
        cmp edx, eax
        je ar_LBB35_35
        mov r13d, edx
        mov al, byte[r12 + r13]
        mov byte[rbp - 41], al
        mov byte[r12 + r13], 0
        mov rdi, r12
        lea rsi, [ar_L_str_72]
        call folded
        test eax, eax
        jne ar_LBB35_33
        mov rdi, r12
        lea rsi, [ar_L_str_73]
        call folded
        test eax, eax
        jne ar_LBB35_33
        mov rdi, r12
        lea rsi, [ar_L_str_74]
        call folded
        test eax, eax
        jne ar_LBB35_33
        mov rdi, r12
        lea rsi, [ar_L_str_75]
        call folded
        test eax, eax
        jne ar_LBB35_33
        mov rdi, r12
        lea rsi, [ar_L_str_76]
        call folded
        test eax, eax
        jne ar_LBB35_33
        mov rdi, r12
        lea rsi, [ar_L_str_77]
        call folded
        test eax, eax
        jne ar_LBB35_33
        mov rdi, r12
        lea rsi, [ar_L_str_78]
        call folded
        test eax, eax
        jne ar_LBB35_33
        mov rdi, r12
        lea rsi, [ar_L_str_79]
        call folded
        test eax, eax
        jne ar_LBB35_33
        mov rdi, r12
        lea rsi, [ar_L_str_80]
        call folded
        test eax, eax
        jne ar_LBB35_33
        mov rdi, r12
        lea rsi, [ar_L_str_81]
        call folded
        mov cl, byte[rbp - 41]
        mov byte[r12 + r13], cl
        test eax, eax
        mov r13, qword[rbp - 56]
        jne ar_LBB35_2
ar_LBB35_35:
        push 19
        pop rdi
        mov rsi, r13
        xor edx, edx
        xor ecx, ecx
        call ar_mutate
        test rax, rax
        jns ar_LBB35_2
        push 34
        pop rdi
        mov rsi, r13
        lea rdx, [rbp - 112]
        push 40
        pop rcx
        call ar_mutate
        test bl, bl
        je ar_LBB35_39
        test rax, rax
        jne ar_LBB35_1
        test byte[rbp - 112], 16
        jne ar_LBB35_42
        jmp ar_LBB35_1
ar_LBB35_39:
        cmp rax, -3
        je ar_LBB35_42
        test rax, rax
        jne ar_LBB35_1
        test byte[rbp - 112], 16
        jne ar_LBB35_1
ar_LBB35_42:
        mov byte[r15], bl
        xor r13d, r13d
ar_LBB35_43:
        inc r15
        jmp ar_LBB35_11
ar_LBB35_8:
        mov r14, qword[rbp - 56]
ar_LBB35_2:
        mov rax, r14
        add rsp, 72
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ar_LBB35_33:
        mov al, byte[rbp - 41]
        mov byte[r12 + r13], al
        jmp ar_LBB35_1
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
        lea rdi, [ar_L_str_15]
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
        sub rsp, 56
        mov ebx, esi
        mov eax, edi
        imul r14, rax, 48
        lea r13, [members]
        add r14, r13
        lea r15, [rbp - 88]
        push 48
        pop r12
        mov rdi, r15
        mov rsi, r14
        mov edx, r12d
        call copy
        mov eax, ebx
        imul rbx, rax, 48
        add rbx, r13
        mov rdi, r14
        mov rsi, rbx
        mov edx, r12d
        call copy
        mov rdi, rbx
        mov rsi, r15
        mov edx, r12d
        call copy
        add rsp, 56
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
ar_LBB38_1:
        cmp r15d, r14d
        je ar_LBB38_2
        mov edi, r14d
        mov esi, ebx
        call exchange
        inc r14d
        dec ebx
        jmp ar_LBB38_1
ar_LBB38_2:
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
        align 16
ar_LCPI39_0:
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
        xor r14d, r14d
        cmp esi, 8
        jb ar_LBB39_123
        mov rbx, r9
        mov r15, rdx
        mov r12d, esi
        mov r13, rdi
        mov qword[rbp - 224], rcx
        mov qword[rbp - 232], r8
        movaps xmm0, dqword[ar_LCPI39_0]
        movaps dqword[rbp - 144], xmm0
        lea rsi, [thin_magic]
        push 8
        pop r14
        mov edx, r14d
        call equal
        mov dword[rbp - 128], eax
        and dword[rbp - 124], 0
        test eax, eax
        jne ar_LBB39_3
        lea rsi, [magic]
        push 8
        pop rdx
        mov rdi, r13
        call equal
        test eax, eax
        je ar_LBB39_76
ar_LBB39_3:
        mov qword[rbp - 168], r15
        mov qword[rbp - 200], rbx
        lea rax, [r13 + 2]
        mov qword[rbp - 216], rax
        lea rax, [r13 + 60]
        mov qword[rbp - 192], rax
        xor eax, eax
        mov qword[rbp - 88], rax
        mov dword[rbp - 108], 0
        xor ecx, ecx
        mov qword[rbp - 104], rcx
        xor edx, edx
        mov dword[rbp - 44], 0
        mov dword[rbp - 156], r12d
        mov qword[rbp - 176], r13
ar_LBB39_4:
        mov ecx, r14d
        mov qword[rbp - 56], rdx
ar_LBB39_5:
        mov ebx, r12d
        sub ebx, ecx
        jbe ar_LBB39_99
        mov qword[rbp - 72], rcx
        cmp ebx, 60
        jb ar_LBB39_76
        mov ecx, dword[rbp - 72]
        mov rax, qword[rbp - 176]
        mov qword[rbp - 96], rcx
        lea r12, [rax + rcx]
        cmp byte[r12 + 58], 96
        jne ar_LBB39_76
        cmp byte[r12 + 59], 10
        jne ar_LBB39_76
        lea rdi, [r12 + 16]
        push 12
        pop rsi
        push 10
        pop rdx
        xor ecx, ecx
        call numeric
        test eax, eax
        je ar_LBB39_76
        lea rdi, [r12 + 28]
        push 6
        pop rsi
        push 10
        pop rdx
        xor ecx, ecx
        call numeric
        test eax, eax
        je ar_LBB39_76
        lea rdi, [r12 + 34]
        push 6
        pop rsi
        push 10
        pop rdx
        xor ecx, ecx
        call numeric
        test eax, eax
        je ar_LBB39_76
        lea rdi, [r12 + 40]
        push 8
        pop rdx
        mov esi, edx
        xor ecx, ecx
        call numeric
        test eax, eax
        je ar_LBB39_76
        lea rdi, [r12 + 48]
        push 10
        pop rdx
        mov esi, edx
        lea rcx, [rbp - 60]
        call numeric
        test eax, eax
        je ar_LBB39_76
        mov esi, dword[rbp - 128]
        test esi, esi
        je ar_LBB39_18
        cmp byte[r12], 47
        jne ar_LBB39_18
        mov al, byte[r12 + 1]
        add al, -48
        cmp al, 9
        ja ar_LBB39_18
        lea rax, [r12 + 60]
        mov qword[rbp - 152], rax
        mov al, 1
        mov dword[rbp - 48], eax
        push 1
        pop rcx
        jmp ar_LBB39_22
ar_LBB39_18:
        mov eax, dword[rbp - 60]
        mov ecx, eax
        and ecx, 1
        lea edx, [rcx + rax]
        add ebx, -60
        cmp edx, ebx
        ja ar_LBB39_76
        lea rdx, [r12 + 60]
        mov dword[rbp - 48], 0
        test ecx, ecx
        mov qword[rbp - 152], rdx
        jne ar_LBB39_21
        xor ecx, ecx
        jmp ar_LBB39_22
ar_LBB39_21:
        mov dword[rbp - 48], 0
        cmp byte[rdx + rax], 10
        mov ecx, 0
        jne ar_LBB39_76
ar_LBB39_22:
        lea rax, [r12 + 59]
        mov qword[rbp - 208], rax
        push 14
        pop rax
        push 16
        pop rbx
ar_LBB39_23:
        mov r13, rbx
        sub rbx, 1
        jb ar_LBB39_76
        mov r15d, eax
        mov eax, ebx
        mov r14b, byte[r12 + rax]
        lea eax, [r15 - 1]
        cmp r14b, 32
        je ar_LBB39_23
        mov dword[rbp - 76], esi
        mov dword[rbp - 180], ecx
        cmp r13d, 1
        jne ar_LBB39_27
        cmp byte[r12], 47
        je ar_LBB39_28
ar_LBB39_27:
        mov rdi, r12
        mov esi, r13d
        lea rdx, [ar_L_str_85]
        call ar_label
        test eax, eax
        jne ar_LBB39_28
        cmp r13d, 2
        jne ar_LBB39_49
        cmp byte[r12], 47
        jne ar_LBB39_49
        cmp byte[r12 + 1], 47
        je ar_LBB39_33
ar_LBB39_49:
        cmp dword[rbp - 76], 0
        setne al
        and dword[rbp - 116], 0
        and dword[rbp - 112], 0
        mov ecx, dword[rbp - 48]
        xor cl, 1
        test al, cl
        jne ar_LBB39_76
        mov sil, byte[r12]
        cmp r13d, 3
        mov byte[rbp - 76], sil
        jb ar_LBB39_67
        cmp sil, 35
        jne ar_LBB39_67
        cmp byte[r12 + 1], 49
        jne ar_LBB39_86
        cmp byte[r12 + 2], 47
        jne ar_LBB39_86
        cmp qword[rbp - 104], 0
        jne ar_LBB39_76
        cmp qword[rbp - 56], 0
        je ar_LBB39_57
        cmp dword[rbp - 144], 0
        je ar_LBB39_76
ar_LBB39_57:
        lea rdi, [r12 + 3]
        lea esi, [r13 - 3]
        push 10
        pop rdx
        lea rcx, [rbp - 116]
        call numeric
        test eax, eax
        je ar_LBB39_76
        mov r15d, dword[rbp - 116]
        test r15d, r15d
        je ar_LBB39_76
        cmp r15d, 262
        ja ar_LBB39_76
        mov eax, dword[rbp - 60]
        cmp r15d, eax
        ja ar_LBB39_76
        mov rcx, r15
        mov rdx, qword[rbp - 72]
        mov rsi, qword[rbp - 208]
ar_LBB39_62:
        mov r13, rcx
        sub rcx, 1
        jb ar_LBB39_63
        cmp byte[rsi + r13], 0
        je ar_LBB39_62
        jmp ar_LBB39_65
ar_LBB39_67:
        cmp sil, 47
        jne ar_LBB39_86
        mov eax, r13d
        mov rcx, qword[rbp - 216]
        mov rdx, qword[rbp - 96]
        lea rdi, [rcx + rdx]
        push 1
        pop rbx
        mov r14d, dword[rbp - 108]
ar_LBB39_69:
        cmp rbx, rax
        jae ar_LBB39_75
        cmp byte[rdi - 1], 58
        je ar_LBB39_72
        inc rbx
        inc rdi
        dec r15d
        jmp ar_LBB39_69
ar_LBB39_86:
        and dword[rbp - 140], 0
        xor r15d, r15d
        cmp r14b, 47
        jne ar_LBB39_88
        mov r13d, ebx
        jmp ar_LBB39_90
ar_LBB39_88:
        mov rax, qword[rbp - 56]
        or rax, qword[rbp - 104]
        jne ar_LBB39_90
        mov dword[rbp - 144], 1
ar_LBB39_90:
        mov rdi, r12
        jmp ar_LBB39_91
ar_LBB39_72:
        cmp byte[rbp - 48], 0
        je ar_LBB39_76
        mov esi, r15d
        push 10
        pop rdx
        lea rcx, [rbp - 112]
        call numeric
        test eax, eax
        je ar_LBB39_76
        cmp dword[rbp - 112], 0
        je ar_LBB39_76
ar_LBB39_75:
        cmp dword[rbp - 144], 0
        jne ar_LBB39_76
        lea rdi, [r12 + 1]
        dec ebx
        mov esi, ebx
        push 10
        pop rdx
        lea rcx, [rbp - 184]
        call numeric
        test eax, eax
        je ar_LBB39_76
        mov eax, dword[rbp - 184]
        cmp eax, r14d
        jae ar_LBB39_76
        test eax, eax
        je ar_LBB39_81
        lea ecx, [rax - 1]
        mov rdx, qword[rbp - 104]
        cmp byte[rdx + rcx], 10
        jne ar_LBB39_76
ar_LBB39_81:
        mov rsi, qword[rbp - 104]
        lea rdi, [rsi + rax]
        push 1
        pop rcx
ar_LBB39_82:
        mov r13d, ecx
        cmp eax, r14d
        jae ar_LBB39_84
        mov edx, eax
        lea ecx, [r13 - 1]
        inc eax
        cmp byte[rsi + rdx], 10
        jne ar_LBB39_82
ar_LBB39_84:
        cmp r13d, 1
        je ar_LBB39_76
        neg r13d
        xor r15d, r15d
        jmp ar_LBB39_91
ar_LBB39_63:
        xor r13d, r13d
ar_LBB39_65:
        mov dword[rbp - 144], 1
        lea ecx, [r15 + rdx]
        add ecx, 60
        add eax, edx
        add eax, 60
        or eax, ecx
        test al, 7
        mov rdi, qword[rbp - 152]
        je ar_LBB39_91
        and dword[rbp - 140], 0
ar_LBB39_91:
        mov rbx, rdi
        mov esi, r13d
        mov edx, dword[rbp - 180]
        call valid_member
        test eax, eax
        je ar_LBB39_76
        cmp byte[rbp - 76], 47
        je ar_LBB39_96
        mov rdi, rbx
        mov esi, r13d
        lea rdx, [rbp - 144]
        call bsd_index
        test eax, eax
        je ar_LBB39_96
        cmp dword[rbp - 72], 8
        jne ar_LBB39_76
        mov eax, r15d
        add rax, r12
        add rax, 60
        mov qword[rbp - 56], rax
        mov eax, dword[rbp - 60]
        mov ecx, eax
        and ecx, 1
        add ecx, eax
        add ecx, 68
        sub eax, r15d
        mov qword[rbp - 88], rax
        mov r12d, dword[rbp - 156]
        jmp ar_LBB39_5
ar_LBB39_96:
        cmp dword[rbp - 44], 4096
        je ar_LBB39_76
        mov r14d, dword[rbp - 44]
        mov r15d, r14d
        mov qword[rbp - 96], r15
        shl r15, 8
        add r15, qword[rbp - 224]
        mov rdi, r15
        mov rsi, rbx
        mov edx, r13d
        call copy
        mov eax, r13d
        mov byte[rax + r15], 0
        imul rax, qword[rbp - 96], 48
        mov rcx, qword[rbp - 168]
        mov qword[rcx + rax], r15
        mov rsi, rcx
        and dword[rcx + rax + 28], 0
        inc r14d
        mov dword[rbp - 44], r14d
        mov ecx, dword[rbp - 112]
        mov dword[rsi + rax + 32], ecx
        and qword[rsi + rax + 40], 0
        mov rdi, qword[rbp - 72]
        mov dword[rsi + rax + 20], edi
        mov ecx, dword[rbp - 116]
        lea rdx, [r12 + rcx]
        add rdx, 60
        mov qword[rsi + rax + 8], rdx
        mov ebx, dword[rbp - 60]
        mov edx, ebx
        sub edx, ecx
        mov dword[rsi + rax + 16], edx
        mov rdx, qword[rbp - 56]
        jmp ar_LBB39_98
ar_LBB39_28:
        cmp dword[rbp - 72], 8
        jne ar_LBB39_76
        xor eax, eax
        cmp r13d, 1
        setne al
        mov dword[rbp - 136], eax
        mov ebx, dword[rbp - 60]
        mov eax, ebx
        mov qword[rbp - 88], rax
        mov rdi, qword[rbp - 72]
        mov rdx, qword[rbp - 152]
ar_LBB39_98:
        mov eax, ebx
        and eax, 1
        lea r14d, [rbx + rax]
        add r14d, 60
        cmp byte[rbp - 48], 0
        push 60
        pop rcx
        cmovne r14d, ecx
        add r14d, edi
        mov r12d, dword[rbp - 156]
        jmp ar_LBB39_4
ar_LBB39_33:
        cmp qword[rbp - 104], 0
        mov edx, dword[rbp - 76]
        jne ar_LBB39_76
        cmp dword[rbp - 44], 0
        jne ar_LBB39_76
        cmp dword[rbp - 144], 0
        jne ar_LBB39_76
        mov ebx, dword[rbp - 60]
        add r12, 60
        mov rax, qword[rbp - 96]
        add rax, qword[rbp - 192]
        mov qword[rbp - 96], rax
        mov dword[rbp - 44], 0
        xor r15d, r15d
ar_LBB39_37:
        cmp r15d, ebx
        jae ar_LBB39_38
        lea eax, [r15 + 1]
        mov r15d, r15d
        cmp eax, ebx
        jne ar_LBB39_41
        cmp byte[r12 + r15], 10
        je ar_LBB39_38
ar_LBB39_41:
        mov rax, qword[rbp - 96]
        add rax, r15
        xor r14d, r14d
ar_LBB39_42:
        lea rcx, [r15 + r14]
        cmp rcx, rbx
        jae ar_LBB39_76
        cmp byte[rax + r14], 10
        je ar_LBB39_45
        inc r14
        jmp ar_LBB39_42
ar_LBB39_45:
        lea eax, [r15 + r14]
        cmp ebx, eax
        jbe ar_LBB39_76
        test r14d, r14d
        je ar_LBB39_76
        lea eax, [r15 + r14]
        dec eax
        cmp byte[r12 + rax], 47
        jne ar_LBB39_76
        lea rdi, [r12 + r15]
        lea esi, [r14 - 1]
        call valid_member
        mov edx, dword[rbp - 76]
        xor ecx, ecx
        test eax, eax
        setne cl
        add r15d, r14d
        add r15d, ecx
        test eax, eax
        jne ar_LBB39_37
        jmp ar_LBB39_76
ar_LBB39_38:
        mov eax, ebx
        mov dword[rbp - 108], ebx
        mov rax, qword[rbp - 152]
        mov qword[rbp - 104], rax
        mov rdx, qword[rbp - 56]
        mov rdi, qword[rbp - 72]
        jmp ar_LBB39_98
ar_LBB39_76:
        xor r14d, r14d
ar_LBB39_123:
        mov eax, r14d
        add rsp, 200
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ar_LBB39_99:
        mov eax, dword[rbp - 44]
        mov rcx, qword[rbp - 232]
        mov dword[rcx], eax
        cmp qword[rbp - 56], 0
        je ar_LBB39_121
        mov ebx, dword[rbp - 136]
        xor eax, eax
        test ebx, ebx
        setne al
        lea r8d, [4*rax + 4]
        cmp dword[rbp - 144], 0
        je ar_LBB39_104
        push 1
        pop r9
        mov rdi, qword[rbp - 56]
        mov rsi, qword[rbp - 88]
        mov rdx, qword[rbp - 168]
        mov ecx, dword[rbp - 44]
        mov ebx, r8d
        call check_ranlib
        test eax, eax
        jne ar_LBB39_121
        xor r14d, r14d
        mov rdi, qword[rbp - 56]
        mov rsi, qword[rbp - 88]
        mov rdx, qword[rbp - 168]
        mov ecx, dword[rbp - 44]
        mov r8d, ebx
        xor r9d, r9d
        call check_ranlib
        test eax, eax
        je ar_LBB39_123
        mov dword[rbp - 124], 1
ar_LBB39_121:
        push 1
        pop r14
        mov rcx, qword[rbp - 200]
        test rcx, rcx
        je ar_LBB39_123
        mov rax, qword[rbp - 128]
        mov qword[rcx + 16], rax
        movaps xmm0, dqword[rbp - 144]
        movups dqword[rcx], xmm0
        jmp ar_LBB39_123
ar_LBB39_104:
        xor r14d, r14d
        mov rax, qword[rbp - 88]
        mov r15d, eax
        sub r15d, r8d
        jb ar_LBB39_123
        xor r14d, r14d
        mov rdi, qword[rbp - 56]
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
        shr r15d, cl
        mov dword[rbp - 176], eax
        cmp eax, r15d
        ja ar_LBB39_123
        mov r15d, dword[rbp - 88]
        mov r13d, dword[rbp - 176]
        mov ecx, dword[rbp - 48]
        shl r13d, cl
        add r13d, esi
        mov eax, esi
        add rax, qword[rbp - 56]
        mov qword[rbp - 96], rax
        xor r12d, r12d
        xor r14d, r14d
ar_LBB39_107:
        mov ebx, r13d
        cmp r12d, dword[rbp - 176]
        je ar_LBB39_118
        mov edi, r12d
        mov ecx, dword[rbp - 48]
        shl edi, cl
        add rdi, qword[rbp - 96]
        xor edx, edx
        call ar_word
        mov rdi, qword[rbp - 168]
        mov esi, dword[rbp - 44]
        mov edx, eax
        call find_header
        test rax, rax
        je ar_LBB39_123
        cmp r13d, dword[rbp - 88]
        jae ar_LBB39_123
        mov rax, qword[rbp - 56]
        cmp byte[rax + rbx], 0
        je ar_LBB39_123
        mov rax, qword[rbp - 88]
        cmp r13d, eax
        cmovbe r13d, eax
        mov esi, dword[rbp - 72]
ar_LBB39_112:
        cmp r15, rbx
        je ar_LBB39_116
        mov rax, qword[rbp - 56]
        cmp byte[rax + rbx], 0
        je ar_LBB39_115
        inc rbx
        jmp ar_LBB39_112
ar_LBB39_115:
        mov r13d, ebx
ar_LBB39_116:
        cmp r13d, r15d
        je ar_LBB39_123
        inc r13d
        inc r12d
        jmp ar_LBB39_107
ar_LBB39_118:
        cmp r13d, dword[rbp - 88]
        je ar_LBB39_121
        inc r13d
        xor r14d, r14d
        cmp r13d, dword[rbp - 88]
        jne ar_LBB39_123
        mov rax, qword[rbp - 56]
        cmp byte[rax + rbx], 0
        jne ar_LBB39_123
        jmp ar_LBB39_121
equal:
        push rbp
        mov rbp, rsp
        mov ecx, edx
        xor edx, edx
        push 1
        pop rax
ar_LBB40_1:
        cmp ecx, edx
        je ar_LBB40_4
        mov r8b, byte[rdi + rdx]
        lea r9, [rdx + 1]
        cmp r8b, byte[rsi + rdx]
        mov rdx, r9
        je ar_LBB40_1
        xor eax, eax
ar_LBB40_4:
        pop rbp
        ret
find_header:
        push rbp
        mov rbp, rsp
        xor eax, eax
        mov ecx, esi
ar_LBB41_1:
        cmp eax, ecx
        jae ar_LBB41_5
        lea r8d, [rax + rcx]
        shr r8d, 1
        imul r9, r8, 48
        cmp dword[rdi + r9 + 20], edx
        jb ar_LBB41_3
        mov ecx, r8d
        jmp ar_LBB41_1
ar_LBB41_3:
        inc r8d
        mov eax, r8d
        jmp ar_LBB41_1
ar_LBB41_5:
        cmp eax, esi
        jae ar_LBB41_6
        mov eax, eax
        imul rcx, rax, 48
        lea rsi, [rdi + rcx]
        xor eax, eax
        cmp dword[rdi + rcx + 20], edx
        cmove rax, rsi
        jmp ar_LBB41_8
ar_LBB41_6:
        xor eax, eax
ar_LBB41_8:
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
        jne ar_LBB42_3
        mov edi, 67108864
        call sparse
        mov rbx, rax
        mov qword[thin_store], rax
        test rax, rax
        je ar_LBB42_2
ar_LBB42_3:
        mov r12d, dword[thin_used]
        mov eax, 67108864
        sub eax, r12d
        cmp eax, r14d
        jae ar_LBB42_4
ar_LBB42_2:
        xor ebx, ebx
        jmp ar_LBB42_5
ar_LBB42_4:
        add rbx, r12
        mov rdi, rbx
        mov rsi, r15
        mov edx, r14d
        call copy
        add r14d, r12d
        mov dword[thin_used], r14d
ar_LBB42_5:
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
ar_LBB43_1:
        cmp rsi, r9
        je ar_LBB43_6
        movzx r10d, byte[rdi + r9]
        add r10d, -48
        cmp r10d, edx
        jae ar_LBB43_7
        mov r11, r8
        imul r11, rax
        inc r9
        mov r8d, r10d
        add r8, r11
        test rcx, rcx
        je ar_LBB43_1
        cmp r8, 67108864
        jbe ar_LBB43_1
        xor eax, eax
        jmp ar_LBB43_14
ar_LBB43_6:
        mov r9d, esi
ar_LBB43_7:
        xor eax, eax
        test rcx, rcx
        je ar_LBB43_9
        test r9d, r9d
        je ar_LBB43_14
ar_LBB43_9:
        mov edx, r9d
ar_LBB43_10:
        cmp rdx, rsi
        jae ar_LBB43_12
        cmp byte[rdi + rdx], 32
        lea rdx, [rdx + 1]
        je ar_LBB43_10
        jmp ar_LBB43_14
ar_LBB43_12:
        push 1
        pop rax
        test rcx, rcx
        je ar_LBB43_14
        mov dword[rcx], r8d
ar_LBB43_14:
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
        jne ar_LBB44_1
        mov rdi, r15
        mov rsi, r14
        mov edx, ebx
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        jmp equal
ar_LBB44_1:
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
        lea rbx, [ar_L_str_88]
ar_LBB45_1:
        cmp r12d, 2
        je ar_LBB45_7
        xor r13d, r13d
ar_LBB45_3:
        cmp r13d, 2
        je ar_LBB45_9
        test r13d, r13d
        lea rax, [ar_L_str_86]
        lea rcx, [ar_L_str_87]
        cmove rax, rcx
        mov rdx, rbx
        lea rcx, [ar_L_str_89]
        cmove rdx, rcx
        test r12d, r12d
        cmovne rdx, rax
        mov rdi, r15
        mov esi, r14d
        call ar_label
        test eax, eax
        jne ar_LBB45_5
        inc r13d
        jmp ar_LBB45_3
ar_LBB45_9:
        inc r12d
        jmp ar_LBB45_1
ar_LBB45_5:
        cmp qword[rbp - 48], 0
        je ar_LBB45_7
        mov rax, qword[rbp - 48]
        mov dword[rax], 1
        mov dword[rax + 8], r12d
        mov dword[rax + 12], r13d
ar_LBB45_7:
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
        jb ar_LBB46_18
        mov r13, rdi
        mov qword[rbp - 96], rdx
        mov dword[rbp - 60], ecx
        mov esi, r14d
        mov dword[rbp - 44], r9d
        mov edx, r9d
        call ar_word
        sub r15d, eax
        jb ar_LBB46_18
        mov ecx, eax
        xor r12d, r12d
        xor edx, edx
        div ebx
        test edx, edx
        je ar_LBB46_3
ar_LBB46_18:
        mov eax, r12d
        add rsp, 56
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ar_LBB46_3:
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
        jb ar_LBB46_18
        cmp eax, 7
        ja ar_LBB46_18
        mov eax, ebx
        add r13, rax
        mov rdx, qword[rbp - 56]
        add rdx, r13
        test esi, esi
        je ar_LBB46_7
        lea eax, [rsi - 1]
        cmp byte[rdx + rax], 0
        jne ar_LBB46_18
ar_LBB46_7:
        mov eax, esi
        mov ecx, r15d
ar_LBB46_8:
        cmp rax, rcx
        jae ar_LBB46_9
        cmp byte[rdx + rax], 0
        lea rax, [rax + 1]
        je ar_LBB46_8
        jmp ar_LBB46_18
ar_LBB46_9:
        mov qword[rbp - 80], rsi
        mov qword[rbp - 56], rdx
        xor ecx, ecx
ar_LBB46_10:
        mov r12d, ecx
        cmp ecx, dword[rbp - 48]
        jae ar_LBB46_16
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
        jae ar_LBB46_16
        mov ecx, r15d
        mov rdx, qword[rbp - 56]
        cmp byte[rdx + rcx], 0
        je ar_LBB46_16
        test r15d, r15d
        je ar_LBB46_15
        dec r15d
        mov rcx, qword[rbp - 56]
        cmp byte[rcx + r15], 0
        jne ar_LBB46_16
ar_LBB46_15:
        mov rdi, qword[rbp - 96]
        mov esi, dword[rbp - 60]
        mov edx, eax
        call find_header
        lea ecx, [r12 + rbx]
        test rax, rax
        jne ar_LBB46_10
ar_LBB46_16:
        mov rax, r12
        xor r12d, r12d
        cmp eax, dword[rbp - 48]
        setae r12b
        jmp ar_LBB46_18
ar_word:
        push rbp
        mov rbp, rsp
        cmp esi, 8
        jne ar_LBB47_3
        xor eax, eax
        test edx, edx
        setne al
        cmp dword[rdi + 4*rax], 0
        je ar_LBB47_3
        push -1
        pop rax
        jmp ar_LBB47_6
ar_LBB47_3:
        test edx, edx
        je ar_LBB47_5
        mov eax, dword[rdi]
        jmp ar_LBB47_6
ar_LBB47_5:
        mov eax, esi
        mov eax, dword[rdi + rax - 4]
        bswap eax
ar_LBB47_6:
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
        sub rsp, 88
        mov ebx, edi
        mov r13d, dword[count]
        mov eax, edi
        mov qword[rbp - 64], rdx
        test rdx, rdx
        je ar_LBB48_9
        mov r14d, ecx
        mov r12d, esi
        mov qword[rbp - 56], r13
        imul r15, r13, 48
        mov qword[rbp - 48], rax
        imul rax, rax, 48
        mov qword[rbp - 72], rax
        xor r13d, r13d
ar_LBB48_2:
        cmp r15, r13
        je ar_LBB48_3
        cmp r12b, 109
        jne ar_LBB48_6
        cmp qword[rbp - 72], r13
        je ar_LBB48_15
ar_LBB48_6:
        lea rax, [members]
        mov rdi, qword[r13 + rax]
        mov rsi, qword[rbp - 64]
        call matches
        test eax, eax
        jne ar_LBB48_7
ar_LBB48_15:
        inc r14d
        add r13, 48
        jmp ar_LBB48_2
ar_LBB48_3:
        mov r13, qword[rbp - 56]
        jmp ar_LBB48_8
ar_LBB48_7:
        mov r13d, r14d
ar_LBB48_8:
        mov rax, qword[rbp - 48]
ar_LBB48_9:
        cmp ebx, r13d
        sbb r13d, 0
        cmp r13d, ebx
        je ar_LBB48_14
        imul rsi, rax, 48
        lea r14, [members]
        add rsi, r14
        lea rdi, [rbp - 120]
        push 48
        pop r15
        mov edx, r15d
        call copy
ar_LBB48_11:
        cmp ebx, r13d
        je ar_LBB48_13
        mov r12d, 0
        adc r12d, -1
        or r12d, 1
        add r12d, ebx
        mov eax, ebx
        imul rdi, rax, 48
        add rdi, r14
        imul rsi, r12, 48
        add rsi, r14
        mov edx, r15d
        call copy
        mov ebx, r12d
        jmp ar_LBB48_11
ar_LBB48_13:
        mov eax, r13d
        imul rax, rax, 48
        add r14, rax
        lea rsi, [rbp - 120]
        push 48
        pop rdx
        mov rdi, r14
        call copy
ar_LBB48_14:
        add rsp, 88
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
        je ar_LBB49_17
        test r14, r14
        je ar_LBB49_2
        lea r15, [new_ref.parent]
        xor ebx, ebx
        mov rdi, r14
        xor esi, esi
        mov rdx, r15
        call absolute_path
        test eax, eax
        jne ar_LBB49_4
        jmp ar_LBB49_17
ar_LBB49_2:
        xor r15d, r15d
ar_LBB49_4:
        lea rdx, [new_ref.file]
        mov rdi, r12
        mov rsi, r15
        call absolute_path
        test eax, eax
        je ar_LBB49_5
        lea r15, [new_ref.dest]
        lea r14, [new_ref.file]
        mov rdi, r15
        mov rsi, r14
        call folded
        xor ebx, ebx
        test eax, eax
        jne ar_LBB49_17
        cmp byte[r12], 47
        je ar_LBB49_15
        push 1
        pop r13
        push 2
        pop rax
        lea r14, [new_ref.file]
ar_LBB49_9:
        lea edx, [rax - 1]
        mov cl, byte[rdx + r14]
        test cl, cl
        je ar_LBB49_11
        cmp cl, byte[rdx + r15]
        jne ar_LBB49_11
        cmp cl, 47
        cmove r13d, eax
        inc eax
        jmp ar_LBB49_9
ar_LBB49_11:
        xor ebx, ebx
        mov r12d, r13d
ar_LBB49_12:
        mov eax, r12d
        movzx eax, byte[rax + r15]
        cmp eax, 47
        je ar_LBB49_18
        test eax, eax
        jne ar_LBB49_20
        jmp ar_LBB49_14
ar_LBB49_18:
        cmp ebx, 252
        ja ar_LBB49_5
        mov eax, ebx
        lea rdi, [rax + rbp]
        add rdi, -304
        lea rsi, [ar_L_str_92]
        push 3
        pop rdx
        call copy
        add ebx, 3
ar_LBB49_20:
        inc r12d
        jmp ar_LBB49_12
ar_LBB49_14:
        mov eax, r13d
        add r14, rax
ar_LBB49_15:
        mov rdi, r14
        call length
        lea r15d, [rax + rbx]
        cmp r15d, 255
        jbe ar_LBB49_16
ar_LBB49_5:
        xor ebx, ebx
ar_LBB49_17:
        mov rax, rbx
        add rsp, 264
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ar_LBB49_16:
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
        jmp ar_LBB49_17
add_ref:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        test rdi, rdi
        je ar_LBB50_1
        mov r12, rcx
        mov r13d, edx
        mov r15, rdi
        mov dword[rbp - 44], r8d
        mov r14, rdi
        test edx, edx
        je ar_LBB50_7
        mov rbx, rsi
        mov rdi, rsi
        mov r14d, r9d
        call length
        lea esi, [rax + 1]
        mov rdi, rbx
        call thin_keep
        mov r9d, r14d
        mov r14, rax
        test rax, rax
        je ar_LBB50_6
ar_LBB50_7:
        cmp r9b, 113
        mov dword[rbp - 48], r9d
        jne ar_LBB50_9
        push -1
        pop rbx
        jmp ar_LBB50_10
ar_LBB50_1:
        lea rdi, [ar_L_str_93]
        jmp ar_LBB50_2
ar_LBB50_9:
        push 1
        pop rsi
        mov rdi, r14
        call locate
        mov ebx, eax
ar_LBB50_10:
        mov eax, dword[count]
        test ebx, ebx
        jns ar_LBB50_13
        cmp eax, 4096
        jne ar_LBB50_13
        lea rdi, [ar_L_str_55]
ar_LBB50_2:
        xor esi, esi
        jmp ar_LBB50_3
ar_LBB50_13:
        mov rdi, r12
        mov ecx, ebx
        test ebx, ebx
        jns ar_LBB50_15
        lea ecx, [rax + 1]
        mov dword[count], ecx
        mov ecx, eax
ar_LBB50_15:
        mov r12d, ecx
        mov esi, dword[rbp - 44]
        call thin_keep
        imul rcx, r12, 48
        lea rsi, [members]
        mov qword[rcx + rsi + 8], rax
        test rax, rax
        je ar_LBB50_6
        mov rdi, r12
        mov rdx, qword[rbp + 16]
        xor r12d, r12d
        test r13d, r13d
        mov qword[rcx + rsi], r14
        cmove r15, r12
        mov qword[rcx + rsi + 40], r15
        mov dword[rcx + rsi + 32], r13d
        mov eax, dword[rbp - 44]
        mov dword[rcx + rsi + 16], eax
        mov dword[rcx + rsi + 28], 1
        test rdx, rdx
        je ar_LBB50_18
        mov ecx, dword[rbp + 24]
        movsx esi, byte[rbp - 48]
        call reposition
ar_LBB50_18:
        cmp dword[verbose], 0
        je ar_LBB50_20
        test ebx, ebx
        push 97
        pop rax
        push 114
        pop rdi
        cmovs edi, eax
        mov rsi, r14
        call action
        jmp ar_LBB50_20
ar_LBB50_6:
        lea rdi, [ar_L_str_94]
        mov rsi, r15
ar_LBB50_3:
        call error
        push 1
        pop r12
ar_LBB50_20:
        mov eax, r12d
        add rsp, 8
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
        je ar_LBB51_180
        xor r13d, r13d
        cmp r14d, 20
        jb ar_LBB51_274
        mov qword[rbp - 112], r12
        movzx r12d, word[rbx]
        test r12w, r12w
        je ar_LBB51_3
        cmp word[rbx + 16], 0
        jne ar_LBB51_274
        movzx eax, word[rbx + 18]
        test ax, 8194
        jne ar_LBB51_274
        movzx eax, word[rbx + 2]
        cmp ax, -257
        ja ar_LBB51_274
        push 20
        pop r9
        lea rcx, [rbx + 12]
        lea rsi, [rbx + 8]
        movzx r8d, ax
        push 18
        pop r10
        mov dword[rbp - 64], 65534
ar_LBB51_45:
        test r8d, r8d
        je ar_LBB51_274
        mov eax, r14d
        sub eax, r9d
        xor r13d, r13d
        push 40
        pop rdi
        xor edx, edx
        div edi
        cmp r8d, eax
        ja ar_LBB51_274
        mov eax, dword[rsi]
        mov esi, dword[rcx]
        mov qword[rbp - 56], rax
        test rax, rax
        jne ar_LBB51_49
        test esi, esi
        jne ar_LBB51_274
ar_LBB51_49:
        imul ecx, r8d, 40
        add ecx, r9d
        mov rdx, qword[rbp - 56]
        test rdx, rdx
        je ar_LBB51_50
        lea eax, [r14 - 4]
        xor r13d, r13d
        cmp edx, eax
        ja ar_LBB51_274
        mov dword[rbp - 100], ecx
        cmp edx, ecx
        jb ar_LBB51_274
        mov ecx, r14d
        mov rdi, qword[rbp - 56]
        sub ecx, edi
        lea eax, [rcx - 4]
        xor r13d, r13d
        xor edx, edx
        div r10d
        cmp esi, eax
        ja ar_LBB51_274
        lea rdx, [rbx + rdi]
        mov eax, esi
        imul eax, r10d
        mov edi, dword[rax + rdx]
        cmp edi, 4
        jb ar_LBB51_274
        sub ecx, eax
        cmp edi, ecx
        ja ar_LBB51_274
        add rdx, rax
        cmp edi, 4
        mov qword[rbp - 152], rdx
        jne ar_LBB51_58
        push 4
        pop rax
        mov qword[rbp - 136], rax
        jmp ar_LBB51_59
ar_LBB51_180:
        push 1
        pop r13
        mov rax, 282584257676671
        mov qword[rbp - 168], rax
        cmp r14d, 4
        jb ar_LBB51_181
        lea rsi, [rbp - 168]
        push 4
        pop rdx
        mov rdi, rbx
        call equal
        test eax, eax
        je ar_LBB51_181
        xor r13d, r13d
        cmp r14d, 64
        jb ar_LBB51_274
        lea rsi, [rbp - 168]
        push 7
        pop rdx
        mov rdi, rbx
        call equal
        test eax, eax
        je ar_LBB51_274
        cmp word[rbx + 16], 1
        jne ar_LBB51_274
        cmp word[rbx + 18], 62
        jne ar_LBB51_274
        cmp dword[rbx + 20], 1
        jne ar_LBB51_274
        cmp word[rbx + 52], 64
        jne ar_LBB51_274
        cmp word[rbx + 58], 64
        jne ar_LBB51_274
        mov rsi, qword[rbx + 40]
        mov rax, r14
        sub rax, rsi
        setb cl
        cmp rsi, 64
        jb ar_LBB51_274
        test cl, cl
        jne ar_LBB51_274
        cmp rax, 64
        jb ar_LBB51_274
        mov qword[rbp - 112], r12
        add rsi, rbx
        movzx r12d, word[rbx + 60]
        movzx edi, word[rbx + 62]
        test r12, r12
        je ar_LBB51_194
        cmp r12w, -257
        ja ar_LBB51_274
        cmp qword[rsi + 32], 0
        jne ar_LBB51_274
        jmp ar_LBB51_197
ar_LBB51_181:
ar_LBB51_274:
        mov eax, r13d
        add rsp, 136
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ar_LBB51_3:
        cmp word[rbx + 6], -31132
        jne ar_LBB51_274
        movzx eax, word[rbx + 4]
        test ax, ax
        je ar_LBB51_5
        cmp r14d, 56
        jb ar_LBB51_274
        cmp ax, 1
        je ar_LBB51_274
        lea rdi, [rbx + 12]
        lea rsi, [coff_exports.big_uuid]
        push 16
        pop rdx
        call equal
        test eax, eax
        je ar_LBB51_274
        cmp dword[rbx + 28], 0
        jne ar_LBB51_274
        cmp dword[rbx + 32], 0
        jne ar_LBB51_274
        cmp dword[rbx + 36], 0
        jne ar_LBB51_274
        cmp dword[rbx + 40], 0
        jne ar_LBB51_274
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
        jmp ar_LBB51_45
ar_LBB51_5:
        mov eax, dword[rbx + 12]
        lea ecx, [r14 - 20]
        cmp eax, ecx
        ja ar_LBB51_274
        add rax, 20
        cmp r14d, eax
        jbe ar_LBB51_12
        test r14b, 7
        jne ar_LBB51_274
        mov ecx, r14d
        sub ecx, eax
        cmp ecx, 7
        ja ar_LBB51_274
        mov rcx, rax
ar_LBB51_10:
        cmp r14, rcx
        je ar_LBB51_12
        cmp byte[rbx + rcx], 10
        lea rcx, [rcx + 1]
        je ar_LBB51_10
        jmp ar_LBB51_274
ar_LBB51_12:
        movzx edx, word[rbx + 18]
        cmp edx, 19
        ja ar_LBB51_274
        mov r12d, edx
        and r12d, 3
        cmp r12d, 3
        je ar_LBB51_274
        cmp dx, 3
        ja ar_LBB51_16
        cmp word[rbx + 16], 0
        je ar_LBB51_274
ar_LBB51_16:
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
ar_LBB51_17:
        cmp edx, ecx
        je ar_LBB51_18
        mov r9d, edi
        cmp edi, eax
        mov r8d, eax
        cmova r8d, edi
ar_LBB51_25:
        cmp r9, rsi
        jae ar_LBB51_29
        cmp byte[rbx + r9], 0
        je ar_LBB51_28
        inc r9
        jmp ar_LBB51_25
ar_LBB51_28:
        mov r8d, r9d
ar_LBB51_29:
        mov r9d, r8d
        sub r9d, edi
        je ar_LBB51_30
        cmp r8d, eax
        je ar_LBB51_30
        test edx, edx
        cmove r14d, r9d
        inc r8d
        inc edx
        mov edi, r8d
        jmp ar_LBB51_17
ar_LBB51_50:
        mov dword[rbp - 100], ecx
        xor eax, eax
        mov qword[rbp - 136], rax
        xor eax, eax
        mov qword[rbp - 152], rax
ar_LBB51_59:
        mov rax, qword[coff_marks]
        test rax, rax
        mov dword[rbp - 104], r8d
        mov dword[rbp - 116], r9d
        mov dword[rbp - 128], r10d
        jne ar_LBB51_61
        mov edi, 12116878
        mov r13, rsi
        call sparse
        mov rsi, r13
        mov qword[coff_marks], rax
        test rax, rax
        je ar_LBB51_273
ar_LBB51_61:
        lea edi, [r14 + 7]
        shr edi, 3
        xor ecx, ecx
        mov edx, dword[rbp - 100]
ar_LBB51_62:
        cmp rdi, rcx
        je ar_LBB51_63
        mov byte[rax + rcx], 0
        inc rcx
        jmp ar_LBB51_62
ar_LBB51_63:
        mov qword[rbp - 88], rax
        mov qword[rbp - 80], rsi
        xor r13d, r13d
        mov edi, r14d
        xor esi, esi
        call claim
        test eax, eax
        je ar_LBB51_274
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
        je ar_LBB51_274
        mov rdi, qword[rbp - 56]
        add rdi, rbx
        mov esi, r11d
        xor r9d, r9d
        mov qword[rbp - 56], rdi
        mov qword[rbp - 144], rsi
ar_LBB51_66:
        mov rax, qword[rbp - 80]
        mov edx, eax
        sub edx, r9d
        jbe ar_LBB51_67
        mov eax, r9d
        imul eax, r11d
        add rax, rdi
        mov ecx, r8d
        test r12w, r12w
        je ar_LBB51_76
        movzx r8d, word[rax + 12]
        jmp ar_LBB51_78
ar_LBB51_76:
        mov r8d, dword[rax + 12]
ar_LBB51_78:
        mov dword[rbp - 48], r8d
        movzx r8d, byte[rax + rsi - 1]
        xor r13d, r13d
        mov r11, r8
        mov qword[rbp - 96], r8
        cmp edx, r8d
        jbe ar_LBB51_274
        movzx esi, byte[rax + rsi - 2]
        mov edx, dword[rax + 8]
        mov r8d, dword[rbp - 48]
        cmp r8d, ecx
        jbe ar_LBB51_81
        mov ecx, r8d
        cmp r8d, dword[rbp - 64]
        jb ar_LBB51_274
ar_LBB51_81:
        mov edi, r9d
        mov byte[r10 + rdi + 8388608], 1
        mov qword[rbp - 72], r9
        lea r8d, [r9 + 1]
        xor r9d, r9d
ar_LBB51_82:
        cmp qword[rbp - 96], r9
        je ar_LBB51_83
        lea r10d, [r8 + r9]
        mov r11, qword[rbp - 88]
        mov byte[r11 + r10 + 8388608], 0
        mov r10, qword[rbp - 88]
        inc r9
        jmp ar_LBB51_82
ar_LBB51_83:
        mov r8d, dword[rax]
        mov rcx, rax
        test r8d, r8d
        mov r11d, dword[rbp - 128]
        jne ar_LBB51_87
        mov r8d, dword[rax + 4]
        cmp r8, 4
        jb ar_LBB51_274
        cmp r8d, dword[rbp - 136]
        jae ar_LBB51_274
        mov r9, qword[rbp - 152]
        lea rcx, [r9 + r8]
        mov r8b, byte[r9 + r8]
ar_LBB51_87:
        mov qword[rbp - 160], rcx
        test r8b, r8b
        mov ecx, dword[rbp - 116]
        mov r9, qword[rbp - 72]
        je ar_LBB51_274
        cmp esi, 105
        jne ar_LBB51_95
        cmp dword[rbp - 48], 0
        jne ar_LBB51_95
        test edx, edx
        jne ar_LBB51_95
        cmp dword[rbp - 96], 1
        mov r8d, dword[rbp - 104]
        jne ar_LBB51_274
        mov rsi, qword[rbp - 80]
        mov r9, qword[rbp - 144]
        cmp dword[rax + r9], esi
        jae ar_LBB51_274
        mov esi, dword[rax + r9 + 4]
        add esi, -5
        cmp esi, -4
        mov r9, qword[rbp - 72]
        jb ar_LBB51_274
        mov byte[r10 + rdi + 8388608], 2
ar_LBB51_107:
        mov esi, dword[rbp - 48]
        or edx, esi
        setne dl
        cmp esi, dword[rbp - 64]
        je ar_LBB51_118
        test dl, dl
        je ar_LBB51_118
        mov rdi, qword[rbp - 160]
        cmp rdi, rax
        je ar_LBB51_110
        mov r13, rdi
        call length
        mov rdx, r13
        mov ecx, eax
        jmp ar_LBB51_117
ar_LBB51_95:
        cmp esi, 3
        mov r8d, dword[rbp - 104]
        jne ar_LBB51_104
        cmp dword[rbp - 48], 0
        je ar_LBB51_104
        cmp dword[rbp - 48], r8d
        ja ar_LBB51_118
        cmp byte[rbp - 96], 1
        jne ar_LBB51_118
        mov rdx, qword[rbp - 144]
        cmp byte[rax + rdx + 14], 5
        jne ar_LBB51_118
        mov rsi, qword[rbp - 144]
        movzx edx, word[rax + rsi + 12]
        test r12w, r12w
        jne ar_LBB51_102
        movzx eax, word[rax + rsi + 16]
        shl eax, 16
        or eax, edx
        mov edx, eax
ar_LBB51_102:
        lea eax, [rdx - 1]
        cmp eax, r8d
        jae ar_LBB51_274
        cmp edx, dword[rbp - 48]
        jne ar_LBB51_118
        jmp ar_LBB51_274
ar_LBB51_104:
        cmp esi, 2
        je ar_LBB51_107
        cmp esi, 127
        je ar_LBB51_107
        cmp esi, 105
        je ar_LBB51_107
        jmp ar_LBB51_118
ar_LBB51_110:
        xor ecx, ecx
ar_LBB51_111:
        cmp rcx, 8
        je ar_LBB51_112
        cmp byte[rax + rcx], 0
        je ar_LBB51_113
        inc rcx
        jmp ar_LBB51_111
ar_LBB51_112:
        push 8
        pop rax
        mov ecx, eax
ar_LBB51_113:
        mov rdx, qword[rbp - 160]
ar_LBB51_117:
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
        je ar_LBB51_274
ar_LBB51_118:
        mov rax, qword[rbp - 96]
        add r9d, eax
        inc r9d
        mov rdi, qword[rbp - 56]
        mov rsi, qword[rbp - 144]
        jmp ar_LBB51_66
ar_LBB51_18:
        mov edx, ecx
        jmp ar_LBB51_19
ar_LBB51_30:
        mov edi, r8d
ar_LBB51_19:
        xor r13d, r13d
        cmp edx, ecx
        jb ar_LBB51_274
        cmp edi, eax
        jne ar_LBB51_274
        add rbx, 20
        push 1
        pop r8
        mov rdi, qword[rbp - 112]
        mov rsi, r15
        mov rdx, rbx
        mov ecx, r14d
        call add_symbol
        test eax, eax
        je ar_LBB51_274
        push 1
        pop rax
        mov r13d, eax
        cmp r12d, 1
        je ar_LBB51_274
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
ar_LBB51_58:
        mov qword[rbp - 136], rdi
        lea eax, [rdi - 1]
        cmp byte[rdx + rax], 0
        jne ar_LBB51_274
        jmp ar_LBB51_59
ar_LBB51_194:
        mov r12, qword[rsi + 32]
        cmp r12, 65280
        jb ar_LBB51_274
ar_LBB51_197:
        shr rax, 6
        cmp r12, rax
        ja ar_LBB51_274
        cmp edi, 65535
        je ar_LBB51_199
        cmp di, -257
        ja ar_LBB51_274
        cmp dword[rsi + 40], 0
        jne ar_LBB51_274
        jmp ar_LBB51_202
ar_LBB51_67:
        mov r9d, ecx
        xor eax, eax
ar_LBB51_68:
        cmp rax, qword[rbp - 80]
        je ar_LBB51_121
        cmp byte[r10 + rax + 8388608], 2
        jne ar_LBB51_120
        mov ecx, eax
        mov edx, eax
ar_LBB51_71:
        mov edx, edx
        movzx esi, byte[r10 + rdx + 8388608]
        cmp esi, 2
        jne ar_LBB51_72
        mov byte[r10 + rdx + 8388608], 3
        inc edx
        imul edx, r11d
        mov edx, dword[rdi + rdx]
        jmp ar_LBB51_71
ar_LBB51_72:
        cmp esi, 1
        jne ar_LBB51_273
ar_LBB51_73:
        mov ecx, ecx
        cmp byte[r10 + rcx + 8388608], 3
        jne ar_LBB51_120
        mov byte[r10 + rcx + 8388608], 1
        inc ecx
        imul ecx, r11d
        mov ecx, dword[rdi + rcx]
        jmp ar_LBB51_73
ar_LBB51_120:
        inc rax
        jmp ar_LBB51_68
ar_LBB51_199:
        mov edi, dword[rsi + 40]
        cmp edi, 65280
        jb ar_LBB51_274
ar_LBB51_202:
        cmp dword[rsi + 4], 0
        jne ar_LBB51_274
        cmp edi, r12d
        jae ar_LBB51_274
        xor r13d, r13d
        test edi, edi
        je ar_LBB51_205
        mov eax, edi
        mov rcx, rax
        shl rcx, 6
        cmp dword[rsi + rcx + 4], 3
        jne ar_LBB51_274
        jmp ar_LBB51_207
ar_LBB51_121:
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
ar_LBB51_122:
        mov rax, qword[rbp - 48]
        cmp rax, qword[rbp - 72]
        je ar_LBB51_123
        imul rcx, qword[rbp - 48], 40
        mov rax, qword[rbp - 64]
        mov qword[rbp - 56], rcx
        mov al, byte[rax + rcx]
        test al, al
        je ar_LBB51_124
        mov rcx, qword[rbp - 64]
        mov rdx, qword[rbp - 56]
        mov r15d, dword[rcx + rdx + 36]
        mov ecx, r15d
        and ecx, 15728640
        cmp ecx, 15728640
        je ar_LBB51_124
        mov rcx, qword[rbp - 64]
        mov rdx, qword[rbp - 56]
        mov esi, dword[rcx + rdx + 16]
        mov dword[rbp - 96], esi
        mov esi, dword[rcx + rdx + 20]
        cmp al, 47
        jne ar_LBB51_136
        xor eax, eax
        push 1
        pop rcx
ar_LBB51_129:
        cmp rcx, 8
        je ar_LBB51_133
        mov rdx, qword[rbp - 112]
        movzx edx, byte[rdx + rcx]
        test edx, edx
        je ar_LBB51_133
        lea edi, [rdx - 58]
        cmp dil, -10
        jb ar_LBB51_124
        imul eax, eax, 10
        add eax, edx
        add eax, -48
        inc rcx
        jmp ar_LBB51_129
ar_LBB51_133:
        cmp eax, 4
        jb ar_LBB51_124
        cmp eax, dword[rbp - 136]
        jae ar_LBB51_124
        mov eax, eax
        mov rcx, qword[rbp - 152]
        cmp byte[rcx + rax], 0
        je ar_LBB51_124
ar_LBB51_136:
        test esi, esi
        jne ar_LBB51_138
        mov ecx, r15d
        mov eax, r15d
        and ecx, 128
        jne ar_LBB51_140
ar_LBB51_138:
        mov edi, r14d
        mov edx, dword[rbp - 96]
        call claim
        test eax, eax
        je ar_LBB51_124
        mov rax, qword[rbp - 64]
        mov rcx, qword[rbp - 56]
        mov eax, dword[rax + rcx + 36]
ar_LBB51_140:
        mov rcx, qword[rbp - 64]
        mov rdx, qword[rbp - 56]
        mov esi, dword[rcx + rdx + 24]
        movzx r13d, word[rcx + rdx + 32]
        bt eax, 24
        jb ar_LBB51_141
        mov r12d, esi
        test r13d, r13d
        jne ar_LBB51_149
        xor r13d, r13d
        mov r12d, esi
        jmp ar_LBB51_155
ar_LBB51_141:
        mov eax, r14d
        sub eax, esi
        setb cl
        cmp r13d, 65535
        jne ar_LBB51_124
        cmp esi, dword[rbp - 100]
        jb ar_LBB51_124
        test cl, cl
        jne ar_LBB51_124
        cmp eax, 10
        jb ar_LBB51_124
        mov r13d, dword[rbx + rsi]
        cmp r13d, 65536
        jb ar_LBB51_124
        cmp dword[rbx + rsi + 4], 0
        jne ar_LBB51_124
        cmp word[rbx + rsi + 8], 0
        jne ar_LBB51_124
        dec r13d
        lea r12d, [rsi + 10]
ar_LBB51_149:
        cmp r12d, dword[rbp - 100]
        jb ar_LBB51_124
        cmp r14d, r12d
        jb ar_LBB51_124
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
        ja ar_LBB51_124
        or dl, cl
        je ar_LBB51_124
ar_LBB51_155:
        shr r15d, 24
        and r15d, 1
        add r15d, r13d
        imul edx, r15d, 10
        mov edi, r14d
        call claim
        test eax, eax
        je ar_LBB51_124
        mov eax, r12d
        add rax, rbx
        mov ecx, r13d
        imul rcx, rcx, 10
        xor edx, edx
ar_LBB51_157:
        cmp rcx, rdx
        je ar_LBB51_172
        mov r9d, edx
        and r9d, -2
        movzx r8d, word[rax + r9 + 8]
        test r8d, r8d
        je ar_LBB51_171
        mov edi, dword[rax + r9]
        mov esi, dword[rax + r9 + 4]
        push 8
        pop r10
        cmp r8d, 1
        je ar_LBB51_166
        cmp r8d, 10
        je ar_LBB51_165
        cmp r8d, 15
        jne ar_LBB51_164
        test rdx, rdx
        je ar_LBB51_124
        cmp word[rax + r9 - 2], 14
        je ar_LBB51_171
        jmp ar_LBB51_124
ar_LBB51_165:
        push 2
        pop r10
        jmp ar_LBB51_166
ar_LBB51_164:
        xor r9d, r9d
        cmp r8w, 12
        setne r9b
        lea r10d, [r9 + 2*r9]
        inc r10d
ar_LBB51_166:
        cmp r8w, 16
        ja ar_LBB51_124
        cmp esi, dword[rbp - 80]
        jae ar_LBB51_124
        mov r8d, dword[rbp - 96]
        sub r8d, edi
        setb dil
        mov r9, qword[rbp - 88]
        cmp byte[r9 + rsi + 8388608], 0
        je ar_LBB51_124
        test dil, dil
        jne ar_LBB51_124
        cmp r10d, r8d
        ja ar_LBB51_124
ar_LBB51_171:
        add rdx, 10
        jmp ar_LBB51_157
ar_LBB51_172:
        mov rax, qword[rbp - 64]
        mov rcx, qword[rbp - 56]
        movzx r12d, word[rax + rcx + 34]
        mov r15d, dword[rax + rcx + 28]
        imul edx, r12d, 6
        mov edi, r14d
        mov esi, r15d
        call claim
        test eax, eax
        je ar_LBB51_124
        add r15, qword[rbp - 128]
        imul rax, r12, 6
        xor ecx, ecx
ar_LBB51_174:
        cmp rax, rcx
        je ar_LBB51_179
        cmp word[r15 + rcx], 0
        jne ar_LBB51_178
        mov edx, dword[r15 + rcx - 4]
        cmp edx, dword[rbp - 80]
        jae ar_LBB51_124
        mov rsi, qword[rbp - 88]
        cmp byte[rsi + rdx + 8388608], 0
        je ar_LBB51_124
ar_LBB51_178:
        add rcx, 6
        jmp ar_LBB51_174
ar_LBB51_179:
        inc qword[rbp - 48]
        add qword[rbp - 112], 40
        jmp ar_LBB51_122
ar_LBB51_205:
        xor eax, eax
ar_LBB51_207:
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
ar_LBB51_208:
        mov rax, qword[rbp - 64]
        cmp rax, qword[rbp - 56]
        jae ar_LBB51_244
        mov r11, qword[rbp - 64]
        shl r11, 6
        mov eax, dword[rsi + r11 + 4]
        cmp eax, 8
        je ar_LBB51_212
        xor r13d, r13d
        mov rcx, r14
        sub rcx, qword[rsi + r11 + 24]
        jb ar_LBB51_274
        cmp qword[rsi + r11 + 32], rcx
        ja ar_LBB51_274
ar_LBB51_212:
        lea rcx, [rsi + r11]
        test edi, edi
        je ar_LBB51_214
        mov edx, dword[rcx]
        mov r8, qword[rbp - 48]
        cmp qword[r8], rdx
        jbe ar_LBB51_273
ar_LBB51_214:
        cmp eax, 2
        je ar_LBB51_222
        cmp eax, 18
        je ar_LBB51_230
        cmp eax, 4
        je ar_LBB51_236
        cmp eax, 9
        je ar_LBB51_236
        cmp eax, 3
        jne ar_LBB51_235
        mov rax, qword[rsi + r11 + 32]
        xor r13d, r13d
        test rax, rax
        je ar_LBB51_274
        mov rcx, qword[rsi + r11 + 24]
        cmp byte[rbx + rcx], 0
        jne ar_LBB51_274
        add rcx, rbx
        cmp byte[rcx + rax - 1], 0
        je ar_LBB51_235
        jmp ar_LBB51_274
ar_LBB51_236:
        xor ecx, ecx
        cmp eax, 4
        sete al
        mov r8d, dword[rsi + r11 + 40]
        xor r13d, r13d
        cmp r8d, r12d
        jae ar_LBB51_274
        shl r8, 6
        cmp dword[rsi + r8 + 4], 2
        jne ar_LBB51_274
        cmp dword[rsi + r11 + 44], r12d
        jae ar_LBB51_274
        mov cl, al
        lea ecx, [8*rcx + 16]
        mov r9, qword[rsi + r11 + 56]
        mov rax, rcx
        mov qword[rbp - 88], rcx
        mov eax, ecx
        cmp r9, rax
        jne ar_LBB51_274
        mov rcx, qword[rsi + r11 + 32]
        xor r13d, r13d
        mov rax, rcx
        xor edx, edx
        div r9
        test rdx, rdx
        jne ar_LBB51_274
        lea rax, [rsi + r11]
        add rax, 24
        mov qword[rbp - 96], rax
        add r8, rsi
        add r8, 32
        xor edx, edx
ar_LBB51_242:
        mov r9d, edx
        cmp rcx, r9
        jbe ar_LBB51_235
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
        ja ar_LBB51_242
        jmp ar_LBB51_274
ar_LBB51_230:
        xor r13d, r13d
        cmp qword[rbp - 72], 0
        jne ar_LBB51_274
        cmp qword[rsi + r11 + 8], 0
        jne ar_LBB51_274
        cmp dword[rsi + r11 + 44], 0
        jne ar_LBB51_274
        cmp qword[rsi + r11 + 56], 4
        jne ar_LBB51_274
        test byte[rsi + r11 + 24], 3
        mov qword[rbp - 72], rcx
        je ar_LBB51_235
        jmp ar_LBB51_274
ar_LBB51_222:
        xor r13d, r13d
        cmp qword[rbp - 80], 0
        jne ar_LBB51_274
        mov eax, dword[rsi + r11 + 40]
        test rax, rax
        je ar_LBB51_274
        cmp eax, r12d
        jae ar_LBB51_274
        shl rax, 6
        cmp dword[rsi + rax + 4], 3
        jne ar_LBB51_274
        mov rax, qword[rsi + r11 + 32]
        test rax, rax
        je ar_LBB51_274
        xor r13d, r13d
        xor edx, edx
        push 24
        pop r8
        div r8
        test rdx, rdx
        jne ar_LBB51_274
        cmp qword[rsi + r11 + 56], 24
        jne ar_LBB51_274
        mov edx, dword[rsi + r11 + 44]
        mov qword[rbp - 80], rcx
        cmp rax, rdx
        jb ar_LBB51_274
ar_LBB51_235:
        inc qword[rbp - 64]
        jmp ar_LBB51_208
ar_LBB51_244:
        cmp qword[rbp - 80], 0
        je ar_LBB51_245
        mov rax, qword[rbp - 80]
        mov rax, qword[rax + 32]
        xor r13d, r13d
        xor edx, edx
        push 24
        pop rcx
        div rcx
        mov qword[rbp - 48], rax
        cmp qword[rbp - 72], 0
        je ar_LBB51_249
        mov rax, qword[rbp - 72]
        mov eax, dword[rax + 40]
        mov rcx, qword[rbp - 80]
        sub rcx, rsi
        sar rcx, 6
        cmp rcx, rax
        jne ar_LBB51_274
        mov rax, qword[rbp - 48]
        lea eax, [4*rax]
        mov rcx, qword[rbp - 72]
        cmp qword[rcx + 32], rax
        jne ar_LBB51_274
ar_LBB51_249:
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
ar_LBB51_250:
        mov eax, dword[rbp - 88]
        cmp dword[rbp - 48], eax
        je ar_LBB51_251
        mov edx, 0
        cmp qword[rbp - 72], 0
        je ar_LBB51_254
        mov rax, qword[rbp - 72]
        mov rax, qword[rax + 24]
        add rax, rbx
        mov ecx, dword[rbp - 64]
        mov edx, dword[rcx + rax]
ar_LBB51_254:
        mov eax, dword[rbp - 88]
        imul rsi, rax, 24
        mov rax, qword[rbp - 96]
        add rax, rsi
        mov eax, dword[rax]
        mov rcx, qword[rbp - 56]
        cmp qword[rcx], rax
        jbe ar_LBB51_273
        mov rdi, qword[rbp - 96]
        movzx ecx, byte[rdi + rsi + 4]
        movzx esi, word[rdi + rsi + 6]
        cmp dword[rbp - 88], 0
        je ar_LBB51_256
        cmp si, -1
        je ar_LBB51_265
        movzx r13d, si
        jmp ar_LBB51_257
ar_LBB51_256:
        xor r13d, r13d
        test si, si
        mov esi, 0
        jne ar_LBB51_274
ar_LBB51_257:
        test edx, edx
        jne ar_LBB51_273
        lea edx, [rsi + 15]
        cmp dx, 2
        jb ar_LBB51_267
        cmp si, -257
        ja ar_LBB51_273
        cmp r13d, r12d
        mov r13d, 0
        jae ar_LBB51_274
        test rax, rax
        je ar_LBB51_272
        test si, si
        jne ar_LBB51_268
        jmp ar_LBB51_272
ar_LBB51_265:
        cmp edx, 65280
        jb ar_LBB51_273
        mov r13d, 0
        cmp edx, r12d
        jae ar_LBB51_274
ar_LBB51_267:
        test rax, rax
        je ar_LBB51_272
ar_LBB51_268:
        mov edx, ecx
        shr edx, 4
        lea esi, [rdx - 3]
        cmp esi, -2
        setb sil
        cmp edx, 10
        setne dl
        test dl, sil
        jne ar_LBB51_272
        and ecx, 15
        add ecx, -3
        cmp ecx, 2
        jb ar_LBB51_272
        mov rcx, qword[rbp - 56]
        mov r14, qword[rcx - 8]
        add r14, rbx
        cmp byte[rax + r14], 0
        je ar_LBB51_272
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
        je ar_LBB51_274
ar_LBB51_272:
        inc dword[rbp - 88]
        add dword[rbp - 64], 4
        jmp ar_LBB51_250
ar_LBB51_273:
        xor r13d, r13d
        jmp ar_LBB51_274
ar_LBB51_123:
        mov rax, qword[rbp - 72]
        mov qword[rbp - 48], rax
ar_LBB51_124:
        xor r13d, r13d
        mov rax, qword[rbp - 48]
        cmp rax, qword[rbp - 72]
        setae r13b
        jmp ar_LBB51_274
ar_LBB51_245:
        xor r13d, r13d
        cmp qword[rbp - 72], 0
        sete r13b
        jmp ar_LBB51_274
ar_LBB51_251:
        push 1
        pop rax
        mov r13d, eax
        jmp ar_LBB51_274
is_coff:
        mov edx, dword[rdi + 16]
        xor eax, eax
        cmp edx, 2
        jb ar_LBB52_6
        push rbp
        mov rbp, rsp
        mov rcx, qword[rdi + 8]
        cmp word[rcx], -31132
        jne ar_LBB52_3
        push 1
        pop rax
        jmp ar_LBB52_5
ar_LBB52_3:
        cmp edx, 4
        jb ar_LBB52_5
        xor eax, eax
        cmp dword[rcx], -65536
        sete al
ar_LBB52_5:
        pop rbp
ar_LBB52_6:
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
        ja ar_LBB53_6
        mov r14d, esi
        mov r15, rdi
        call base
        cmp rax, r15
        jne ar_LBB53_6
        cmp r14d, 2
        jne ar_LBB53_5
        cmp byte[r15], 35
        jne ar_LBB53_5
        cmp byte[r15 + 1], 49
        je ar_LBB53_6
ar_LBB53_5:
        mov rdi, r15
        mov esi, r14d
        xor edx, edx
        call bsd_index
        xor ebx, ebx
        test eax, eax
        setne bl
ar_LBB53_6:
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
        lea rsi, [ar_L_str_105]
        call header
        lea rdi, [rbx + 3]
        mov esi, r14d
        call decimal
        mov rdi, r15
        call length
        mov r12d, eax
        lea rdi, [rbx + 60]
        mov rsi, r15
        mov edx, eax
        call copy
        mov eax, r12d
        mov ecx, r14d
ar_LBB56_1:
        cmp rax, rcx
        jae ar_LBB56_2
        lea edx, [rax + 60]
        mov byte[rbx + rdx], 0
        inc rax
        jmp ar_LBB56_1
ar_LBB56_2:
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
        je ar_LBB57_4
        cmp dword[ar_format+20], 0
        jne ar_LBB57_4
        mov dword[rdi], edx
        cmp esi, 8
        jne ar_LBB57_7
        and dword[rdi + 4], 0
        jmp ar_LBB57_7
ar_LBB57_4:
        cmp esi, 8
        jne ar_LBB57_6
        and dword[rdi], 0
ar_LBB57_6:
        mov eax, esi
        bswap edx
        mov dword[rdi + rax - 4], edx
ar_LBB57_7:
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
ar_LBB58_1:
        cmp rax, 58
        je ar_LBB58_2
        mov byte[r14 + rax], 32
        inc rax
        jmp ar_LBB58_1
ar_LBB58_2:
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
        lea rsi, [ar_L_str_106]
        push 6
        pop rdx
        call copy
        lea rdi, [r14 + 48]
        mov esi, ebx
        call decimal
        mov word[r14 + 58], 2656
        test bl, 1
        je ar_LBB58_4
        add ebx, 60
        mov byte[r14 + rbx], 10
ar_LBB58_4:
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
        align 16
ar_LCPI59_0:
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
        je ar_LBB59_9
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
        ja ar_LBB59_9
        lea r12d, [r14 + rbx]
        inc r12d
        mov r13, qword[r15 + 8]
        test r13, r13
        mov rbx, r15
        je ar_LBB59_8
        xor eax, eax
        mov cl, byte[rbp - 41]
        mov al, cl
        lea r15d, [4*rax + 4]
        mov eax, dword[rbx]
        mov rcx, qword[rbp - 56]
        imul eax, ecx
        add r13, rax
        cmp dword[ar_format], 0
        je ar_LBB59_5
        mov edx, dword[rbx + 4]
        mov rdi, r13
        mov esi, r15d
        call store_word
        mov rcx, qword[rbp - 56]
ar_LBB59_5:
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
        je ar_LBB59_7
        lea rsi, [add_symbol.prefix]
        push 6
        pop rdx
        mov rdi, r15
        call copy
        add r15, 6
ar_LBB59_7:
        mov rdi, r15
        mov rsi, qword[rbp - 64]
        mov edx, r14d
        call copy
        mov eax, r14d
        mov byte[r15 + rax], 0
ar_LBB59_8:
        movq xmm0, qword[rbx]
        movd xmm1, r12d
        movdqa xmm2, dqword[ar_LCPI59_0]
        punpckldq xmm2, xmm1
        paddd xmm2, xmm0
        movq qword[rbx], xmm2
        push 1
        pop r13
ar_LBB59_9:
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
        je ar_LBB60_3
        sub edi, esi
        jb ar_LBB60_2
        cmp edi, edx
        jb ar_LBB60_2
        push rbp
        mov rbp, rsp
        push rbx
        mov r9, qword[coff_marks]
        push 8
        pop r10
        push -1
        pop r11
ar_LBB60_6:
        test edx, edx
        je ar_LBB60_9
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
        jne ar_LBB60_8
        or bl, r8b
        mov byte[r9 + rcx], bl
        add esi, edi
        sub edx, edi
        jmp ar_LBB60_6
ar_LBB60_2:
        xor eax, eax
ar_LBB60_3:
        ret
ar_LBB60_8:
        xor eax, eax
ar_LBB60_9:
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
ar_LBB61_1:
        lea r14d, [2*r13 + 1]
        cmp r14d, dword[rbp - 48]
        jae ar_LBB61_7
        lea r12d, [2*r13]
        add r12d, 2
        mov rax, qword[rbp - 64]
        mov r15, qword[rax + 16]
        cmp r12d, dword[rbp - 48]
        jae ar_LBB61_5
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
        je ar_LBB61_5
        mov r14d, r12d
ar_LBB61_5:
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
        je ar_LBB61_7
        mov rdi, r13
        mov rsi, r12
        mov edx, ebx
        call ranlib_swap
        mov r13d, r14d
        jmp ar_LBB61_1
ar_LBB61_7:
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
ar_LBB63_1:
        mov dl, byte[rbx + rcx]
        mov sil, byte[rbx + rax]
        test dl, dl
        je ar_LBB63_4
        cmp dl, sil
        jne ar_LBB63_4
        inc rbx
        jmp ar_LBB63_1
ar_LBB63_4:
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
        db 60,0
ar_L_str_6:
        db 45,0
ar_L_str_7:
        db 105,110,118,97,108,105,100,32,112,111,115,105,116,105,111,110,0
ar_L_str_8:
        db 105,110,118,97,108,105,100,32,111,99,99,117,114,114,101,110,99,101,0
ar_L_str_9:
        db 99,97,110,110,111,116,32,114,101,97,100,0
ar_L_str_10:
        db 105,110,118,97,108,105,100,32,97,114,99,104,105,118,101,32,111,114,32,109,105,115,115,105,110,103,32,109,101,109,98,101,114,0
ar_L_str_11:
        db 99,97,110,110,111,116,32,99,104,97,110,103,101,32,97,114,99,104,105,118,101,32,102,111,114,109,97,116,0
ar_L_str_12:
        db 99,97,110,110,111,116,32,101,120,116,114,97,99,116,32,102,114,111,109,32,97,32,116,104,105,110,32,97,114,99,104,105,118,101,0
ar_L_str_13:
        db 99,97,110,110,111,116,32,111,112,101,110,0
ar_L_str_14:
        db 97,114,58,32,99,114,101,97,116,105,110,103,32,0
ar_L_str_15:
        db 13,10,0
ar_L_str_16:
        db 85,115,97,103,101,58,32,97,114,32,91,45,93,111,112,91,97,98,105,78,80,99,115,83,118,68,84,93,32,91,112,111,115,124,99,111,117,110,116,93,32,97,114,99,104,105,118,101,32,91,102,105,108,101,115,46,46,46,93,13,10,32,114,32,114,101,112,108,97,99,101,32,32,113,32,97,112,112,101,110,100,32,32,109,32,109,111,118,101,32,32,100,32,100,101,108,101,116,101,32,32,116,32,108,105,115,116,32,32,120,32,101,120,116,114,97,99,116,32,32,112,32,112,114,105,110,116,13,10,32,114,47,109,58,32,97,32,97,102,116,101,114,32,112,111,115,44,32,98,47,105,32,98,101,102,111,114,101,32,112,111,115,32,32,32,100,47,120,58,32,78,32,105,110,115,116,97,110,99,101,32,99,111,117,110,116,13,10,32,115,32,105,110,100,101,120,32,32,83,32,111,109,105,116,32,105,110,100,101,120,32,32,99,32,113,117,105,101,116,32,99,114,101,97,116,101,32,32,118,32,118,101,114,98,111,115,101,32,32,68,32,100,101,116,101,114,109,105,110,105,115,116,105,99,13,10,32,84,32,111,114,32,45,45,116,104,105,110,58,32,101,120,116,101,114,110,97,108,32,109,101,109,98,101,114,115,32,32,32,80,58,32,115,116,111,114,101,32,97,110,100,32,109,97,116,99,104,32,102,117,108,108,32,112,97,116,104,115,13,10,32,64,102,105,108,101,58,32,114,101,97,100,32,97,114,103,117,109,101,110,116,115,32,102,114,111,109,32,97,32,114,101,115,112,111,110,115,101,32,102,105,108,101,13,10,32,97,114,32,45,77,32,91,115,99,114,105,112,116,93,32,32,32,77,82,73,32,108,105,98,114,97,114,105,97,110,32,99,111,109,109,97,110,100,115,32,102,114,111,109,32,97,32,102,105,108,101,32,111,114,32,115,116,100,105,110,13,10,0
ar_L_str_17:
        db 116,111,111,32,109,97,110,121,32,114,101,115,112,111,110,115,101,32,102,105,108,101,115,0
ar_L_str_18:
        db 114,101,99,117,114,115,105,118,101,32,114,101,115,112,111,110,115,101,32,102,105,108,101,0
ar_L_str_19:
        db 111,117,116,32,111,102,32,109,101,109,111,114,121,0
ar_L_str_20:
        db 117,110,114,101,97,100,97,98,108,101,32,111,114,32,111,118,101,114,115,105,122,101,100,32,114,101,115,112,111,110,115,101,32,102,105,108,101,0
ar_L_str_21:
        db 78,85,76,32,105,110,32,114,101,115,112,111,110,115,101,32,102,105,108,101,0
ar_L_str_22:
        db 100,97,110,103,108,105,110,103,32,114,101,115,112,111,110,115,101,32,101,115,99,97,112,101,0
ar_L_str_23:
        db 105,110,118,97,108,105,100,32,114,101,115,112,111,110,115,101,32,97,114,103,117,109,101,110,116,0
ar_L_str_24:
        db 116,111,111,32,109,97,110,121,32,97,114,103,117,109,101,110,116,115,0
ar_L_str_25:
        db 99,97,110,110,111,116,32,114,101,97,100,32,115,99,114,105,112,116,0
ar_L_str_26:
        db 65,82,32,62,0
ar_L_str_27:
        db 99,111,110,115,111,108,101,32,114,101,97,100,32,102,97,105,108,101,100,0
ar_L_str_28:
        db 8,32,8,0
ar_L_str_29:
        db 105,110,118,97,108,105,100,32,77,82,73,32,99,104,97,114,97,99,116,101,114,0
ar_L_str_30:
        db 77,82,73,32,108,105,110,101,32,116,111,111,32,108,111,110,103,0
ar_L_str_31:
        db 117,110,102,105,110,105,115,104,101,100,32,77,82,73,32,99,111,110,116,105,110,117,97,116,105,111,110,0
ar_L_str_32:
        db 97,114,58,32,77,82,73,32,108,105,110,101,32,0
ar_L_str_33:
        db 32,32,32,62,0
ar_L_str_34:
        db 105,110,118,97,108,105,100,32,77,82,73,32,115,121,110,116,97,120,0
ar_L_str_35:
        db 69,78,68,0
ar_L_str_36:
        db 86,69,82,66,79,83,69,0
ar_L_str_37:
        db 68,73,82,69,67,84,79,82,89,0
ar_L_str_38:
        db 65,68,68,76,73,66,0
ar_L_str_39:
        db 110,111,32,111,112,101,110,32,97,114,99,104,105,118,101,0
mri_left:
        db 40,0
mri_right:
        db 41,0
ar_L_str_40:
        db 67,82,69,65,84,69,0
ar_L_str_41:
        db 79,80,69,78,0
ar_L_str_42:
        db 67,76,69,65,82,0
ar_L_str_43:
        db 83,65,86,69,0
ar_L_str_44:
        db 76,73,83,84,0
ar_L_str_45:
        db 67,117,114,114,101,110,116,32,111,112,101,110,32,97,114,99,104,105,118,101,32,105,115,32,0
ar_L_str_46:
        db 69,88,84,82,65,67,84,0
ar_L_str_47:
        db 110,111,32,115,117,99,104,32,109,101,109,98,101,114,0
ar_L_str_48:
        db 82,69,80,76,65,67,69,0
ar_L_str_49:
        db 68,69,76,69,84,69,0
ar_L_str_50:
        db 65,68,68,77,79,68,0
ar_L_str_51:
        db 117,110,115,97,102,101,32,100,105,114,101,99,116,111,114,121,32,111,117,116,112,117,116,0
ar_L_str_52:
        db 105,110,118,97,108,105,100,32,97,114,99,104,105,118,101,0
ar_L_str_53:
        db 119,111,117,108,100,32,111,118,101,114,119,114,105,116,101,32,116,104,105,110,32,109,101,109,98,101,114,0
ar_L_str_54:
        db 99,97,110,110,111,116,32,119,114,105,116,101,32,100,105,114,101,99,116,111,114,121,0
ar_L_str_55:
        db 116,111,111,32,109,97,110,121,32,109,101,109,98,101,114,115,0
ar_L_str_56:
        db 99,97,110,110,111,116,32,115,116,97,103,101,32,109,101,109,98,101,114,0
ar_L_str_57:
        db 119,111,117,108,100,32,114,101,112,108,97,99,101,32,115,99,114,105,112,116,0
ar_L_str_58:
        db 105,110,118,97,108,105,100,32,97,114,99,104,105,118,101,32,110,97,109,101,0
ar_L_str_59:
        db 99,97,110,110,111,116,32,99,114,101,97,116,101,0
ar_L_str_60:
        db 99,111,110,115,111,108,101,32,119,114,105,116,101,32,102,97,105,108,101,100,0
ar_L_str_61:
        db 100,105,114,101,99,116,111,114,121,32,116,111,111,32,108,97,114,103,101,0
ar_L_str_62:
        db 119,111,117,108,100,32,114,101,112,108,97,99,101,32,97,114,99,104,105,118,101,0
ar_L_str_63:
        db 119,111,117,108,100,32,114,101,112,108,97,99,101,32,114,101,115,112,111,110,115,101,32,102,105,108,101,0
ar_L_str_64:
        db 117,110,115,97,102,101,32,101,120,116,114,97,99,116,105,111,110,0
ar_L_str_65:
        db 99,111,110,102,108,105,99,116,105,110,103,32,111,117,116,112,117,116,115,0
ar_L_str_66:
        db 99,97,110,110,111,116,32,101,120,116,114,97,99,116,0
ar_L_str_67:
        db 47,0
ar_L_str_68:
        db 48,58,47,0
ar_L_str_69:
        db 114,100,0
ar_L_str_70:
        db 107,0
ar_L_str_71:
        db 107,111,108,105,98,114,105,111,115,0
ar_L_str_72:
        db 104,100,0
ar_L_str_73:
        db 115,100,0
ar_L_str_74:
        db 118,98,108,107,0
ar_L_str_75:
        db 110,118,109,101,0
ar_L_str_76:
        db 109,109,99,0
ar_L_str_77:
        db 117,115,98,104,100,0
ar_L_str_78:
        db 116,109,112,0
ar_L_str_79:
        db 118,100,0
ar_L_str_80:
        db 99,100,0
ar_L_str_81:
        db 115,114,0
ar_L_str_82:
        db 105,110,118,97,108,105,100,32,105,110,112,117,116,32,110,97,109,101,0
ar_L_str_83:
        db 97,114,58,32,0
ar_L_str_84:
        db 58,32,0
magic:
        db 33,60,97,114,99,104,62,10,0
thin_magic:
        db 33,60,116,104,105,110,62,10,0
ar_L_str_85:
        db 47,83,89,77,54,52,47,0
ar_L_str_86:
        db 95,95,46,83,89,77,68,69,70,95,54,52,32,83,79,82,84,69,68,0
ar_L_str_87:
        db 95,95,46,83,89,77,68,69,70,95,54,52,0
ar_L_str_88:
        db 95,95,46,83,89,77,68,69,70,32,83,79,82,84,69,68,0
ar_L_str_89:
        db 95,95,46,83,89,77,68,69,70,0
ar_L_str_90:
        db 105,110,118,97,108,105,100,32,116,104,105,110,32,105,110,112,117,116,0
ar_L_str_91:
        db 105,110,118,97,108,105,100,32,105,110,112,117,116,32,97,114,99,104,105,118,101,0
ar_L_str_92:
        db 46,46,47,0
ar_L_str_93:
        db 105,110,118,97,108,105,100,32,116,104,105,110,32,114,101,102,101,114,101,110,99,101,0
ar_L_str_94:
        db 116,104,105,110,32,105,110,112,117,116,32,116,111,111,32,108,97,114,103,101,0
ar_L_str_95:
        db 105,110,118,97,108,105,100,32,65,77,68,54,52,32,67,79,70,70,32,111,98,106,101,99,116,32,111,114,32,111,118,101,114,115,105,122,101,100,32,105,110,100,101,120,0
ar_L_str_96:
        db 105,110,118,97,108,105,100,32,69,76,70,54,52,32,111,98,106,101,99,116,32,111,114,32,111,118,101,114,115,105,122,101,100,32,105,110,100,101,120,0
ar_L_str_97:
        db 114,101,115,101,114,118,101,100,32,66,83,68,32,109,101,109,98,101,114,32,110,97,109,101,0
ar_L_str_98:
        db 97,114,99,104,105,118,101,32,116,111,111,32,108,97,114,103,101,0
ar_L_str_99:
        db 47,47,0
ar_L_str_100:
        db 99,97,110,110,111,116,32,105,110,100,101,120,0
ar_L_str_101:
        db 47,10,0
ar_L_str_102:
        db 1 dup 0
ar_L_str_103:
        db 97,114,99,104,105,118,101,32,108,97,121,111,117,116,32,101,114,114,111,114,0
ar_L_str_104:
        db 99,97,110,110,111,116,32,99,111,109,109,105,116,32,97,114,99,104,105,118,101,0
        align 16
coff_exports.big_uuid:
        db 199,161,186,209,238,186,169,75,175,32,250,246,106,164,220,184
add_symbol.prefix:
        db 95,95,105,109,112,95,0
ar_L_str_105:
        db 35,49,47,0
ar_L_str_106:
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
        align 8
target:
        rb 8
        align 16
members:
        rb 196608
        align 16
names:
        rb 1048576
        align 4
count:
        rb 4
        align 4
ar_format:
        rb 24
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
