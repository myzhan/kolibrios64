; Generated native x86-64 assembly.
tool_main:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 200
        push 1
        pop r12
        xor eax, eax
        test rdi, rdi
        je ar_LBB0_24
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
        movzx ebx, r9b
        cmp ebx, 9
        je ar_LBB0_20
        cmp ebx, 32
        je ar_LBB0_20
ar_LBB0_15:
        cmp r9b, 32
        jb ar_LBB0_38
        cmp r10, 4094
        jg ar_LBB0_38
        mov byte[r10 + rcx], r9b
        inc r10
        jmp ar_LBB0_19
ar_LBB0_18:
        xor r11d, 1
ar_LBB0_19:
        mov r9b, byte[rdi + 1]
        inc rdi
        jmp ar_LBB0_9
ar_LBB0_20:
        test r11d, r11d
        jne ar_LBB0_38
        cmp r10, rsi
        je ar_LBB0_38
        mov byte[r10 + rcx], 0
        inc r10
        mov qword[rdx + 8*rax], r8
        inc rax
        mov rsi, r10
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
        add rsp, 200
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ar_LBB0_43:
        mov qword[rbp - 56], r14
        mov dword[rbp - 120], ebx
        mov eax, ebx
        mov qword[rbp - 176], rax
        neg rax
        push 1
        pop rcx
        xor r8d, r8d
        mov qword[rbp - 128], 0
        mov dword[rbp - 112], 0
        mov dword[rbp - 44], ecx
        mov dword[rbp - 104], 0
        mov qword[rbp - 64], 0
        mov qword[rbp - 80], 0
        mov dword[rbp - 96], 0
        mov dword[rbp - 88], 0
        xor r12d, r12d
        mov qword[rbp - 152], rax
ar_LBB0_44:
        lea r15, [rax + r8]
        lea rax, [8*r8]
        mov qword[rbp - 72], rax
        xor ebx, ebx
        mov ecx, r12d
ar_LBB0_45:
        mov r14d, ecx
        mov rax, r15
        add rax, rbx
        je ar_LBB0_81
        mov rax, r8
        mov r13, qword[rbp - 56]
        add rax, rbx
        je ar_LBB0_49
        mov rax, qword[rbp - 72]
        lea rax, [rax + 8*rbx]
        lea rcx, [paths]
        mov r13, qword[rcx + rax]
        cmp byte[r13], 45
        jne ar_LBB0_80
        cmp byte[r13 + 1], 0
        je ar_LBB0_80
ar_LBB0_49:
        mov r12, r8
        mov rdi, r13
        lea rsi, [ar_L_str_3]
        call same
        test eax, eax
        jne ar_LBB0_82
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
        mov edi, dword[rbp - 44]
        mov r9, qword[rbp - 80]
        mov r10d, dword[rbp - 112]
        mov r11d, dword[rbp - 104]
        mov r12d, r14d
        mov ebx, dword[rbp - 96]
        mov r14, qword[rbp - 64]
        mov r15d, dword[rbp - 88]
        push 1
        pop r13
ar_LBB0_52:
        movzx ecx, byte[rax]
        cmp ecx, 68
        je ar_LBB0_78
        cmp ecx, 80
        je ar_LBB0_70
        cmp ecx, 83
        je ar_LBB0_69
        cmp ecx, 84
        je ar_LBB0_65
        cmp ecx, 99
        je ar_LBB0_67
        cmp ecx, 115
        je ar_LBB0_66
        cmp ecx, 118
        je ar_LBB0_68
        test ecx, ecx
        je ar_LBB0_79
        cmp cl, 77
        setne dl
        test r15d, r15d
        setne sil
        or sil, dl
        cmp sil, 1
        jne ar_LBB0_71
        cmp cl, 78
        setne dl
        test ebx, ebx
        setne sil
        or sil, dl
        cmp sil, 1
        jne ar_LBB0_72
        lea edx, [rcx - 97]
        cmp dl, 2
        jae ar_LBB0_73
        test r9b, r9b
        jne ar_LBB0_74
        mov r9d, ecx
        jmp ar_LBB0_78
ar_LBB0_65:
        mov r12d, r13d
        jmp ar_LBB0_78
ar_LBB0_66:
        mov r11d, r13d
        jmp ar_LBB0_78
ar_LBB0_67:
        mov r10d, r13d
        jmp ar_LBB0_78
ar_LBB0_68:
        mov dword[verbose], 1
        jmp ar_LBB0_78
ar_LBB0_69:
        xor edi, edi
        jmp ar_LBB0_78
ar_LBB0_70:
        mov byte[full_path], 1
        jmp ar_LBB0_78
ar_LBB0_71:
        mov r15d, r13d
        jmp ar_LBB0_78
ar_LBB0_72:
        mov ebx, r13d
        jmp ar_LBB0_78
ar_LBB0_73:
        mov edx, ecx
        xor dl, 105
        or dl, r9b
        je ar_LBB0_77
ar_LBB0_74:
        test r14b, r14b
        jne ar_LBB0_362
        mov edx, ecx
        add edx, -100
        cmp edx, 20
        ja ar_LBB0_362
        mov esi, 1143297
        bt esi, edx
        mov r14d, ecx
        jae ar_LBB0_362
        jmp ar_LBB0_78
ar_LBB0_77:
        mov r9b, 105
ar_LBB0_78:
        inc rax
        jmp ar_LBB0_52
ar_LBB0_79:
        mov dword[rbp - 88], r15d
        mov qword[rbp - 64], r14
        mov dword[rbp - 96], ebx
        mov dword[rbp - 104], r11d
        mov dword[rbp - 112], r10d
        mov qword[rbp - 80], r9
        mov dword[rbp - 44], edi
        mov rax, qword[rbp - 152]
        jmp ar_LBB0_44
ar_LBB0_80:
        add r8d, ebx
        jmp ar_LBB0_83
ar_LBB0_81:
        mov r12d, dword[rbp - 120]
        mov r8d, r12d
        jmp ar_LBB0_84
ar_LBB0_82:
        mov rax, qword[rbp - 128]
        lea r8d, [rax + rbx]
        inc r8d
ar_LBB0_83:
        mov r12d, dword[rbp - 120]
ar_LBB0_84:
        movsxd rax, r8d
        cmp dword[rbp - 88], 0
        mov edi, dword[rbp - 44]
        mov ecx, dword[rbp - 104]
        mov rsi, qword[rbp - 64]
        je ar_LBB0_359
        test sil, sil
        lea rbx, [paths]
        jne ar_LBB0_362
        test ecx, ecx
        jne ar_LBB0_362
        test edi, edi
        je ar_LBB0_362
        cmp dword[rbp - 96], 0
        jne ar_LBB0_362
        cmp byte[rbp - 80], 0
        jne ar_LBB0_362
        cmp dword[rbp - 112], 0
        jne ar_LBB0_362
        test r14d, r14d
        jne ar_LBB0_362
        test byte[full_path], 1
        jne ar_LBB0_362
        cmp r8d, r12d
        jge ar_LBB0_96
        mov r15, r8
        mov rdi, qword[rbx + 8*rax]
        lea rsi, [ar_L_str_5]
        call same
        mov r8, r15
        test eax, eax
        je ar_LBB0_96
        inc r8d
        cmp r8d, r12d
        je ar_LBB0_362
ar_LBB0_96:
        lea eax, [r8 + 1]
        cmp eax, r12d
        jl ar_LBB0_362
        cmp r8d, r12d
        jge ar_LBB0_100
        movsxd rax, r8d
        mov rax, qword[rbx + 8*rax]
        test rax, rax
        je ar_LBB0_100
        xor ebx, ebx
        cmp byte[rax], 60
        sete bl
        add rbx, rax
        lea rsi, [ar_L_str_6]
        mov rdi, rbx
        call same
        test eax, eax
        je ar_LBB0_396
ar_LBB0_100:
        and qword[rbp - 160], 0
        and dword[rbp - 164], 0
        lea rdi, [ar_L_str_27]
        call print
ar_LBB0_101:
        mov edi, 67108864
        call sparse
        mov qword[storage], rax
        test rax, rax
        je ar_LBB0_372
        xor r12d, r12d
        push 1
        pop rax
        mov r13, qword[rbp - 160]
        lea r10, [mri_right]
        mov qword[rbp - 56], r13
        mov dword[rbp - 104], eax
        xor r14d, r14d
        xor r15d, r15d
        xor r9d, r9d
ar_LBB0_103:
        mov byte[rbp - 45], 0
        test r13, r13
        je ar_LBB0_106
        cmp r9d, dword[rbp - 164]
        jne ar_LBB0_111
        xor eax, eax
        push 1
        pop rcx
        jmp ar_LBB0_110
ar_LBB0_106:
        mov ebx, r9d
        lea rdi, [rbp - 45]
        call ar_read
        test rax, rax
        js ar_LBB0_401
        sete cl
        movzx eax, byte[rbp - 45]
        cmp eax, 26
        sete dl
        cmp eax, 4
        sete sil
        cmp eax, 8
        je ar_LBB0_124
        cmp eax, 27
        je ar_LBB0_41
        or sil, dl
        or cl, sil
        movzx ecx, cl
        lea r10, [mri_right]
        mov r9d, ebx
ar_LBB0_110:
        test ecx, ecx
        sete r11b
        jmp ar_LBB0_112
ar_LBB0_111:
        mov eax, r9d
        inc r9d
        mov al, byte[r13 + rax]
        mov byte[rbp - 45], al
        mov r11b, 1
ar_LBB0_112:
        test r12d, r12d
        setne cl
        cmp al, 10
        sete dl
        xor r12d, r12d
        test cl, dl
        jne ar_LBB0_103
        xor ecx, ecx
        cmp al, 13
        sete cl
        mov qword[rbp - 72], rcx
        mov ebx, r15d
        test r11b, r11b
        je ar_LBB0_116
        cmp al, 10
        je ar_LBB0_116
        movzx ecx, al
        cmp ecx, 13
        jne ar_LBB0_187
ar_LBB0_116:
        test r13, r13
        jne ar_LBB0_118
        lea rdi, [ar_L_str_16]
        mov r15d, r9d
        mov r13d, r11d
        call print
        mov r11d, r13d
        mov r9d, r15d
        lea r10, [mri_right]
ar_LBB0_118:
        xor eax, eax
        xor ecx, ecx
        lea rdi, [line]
        lea r15, [mri_left]
        lea r12, [paths]
ar_LBB0_119:
        cmp rbx, rax
        je ar_LBB0_126
        movzx edx, byte[rax + rdi]
        xor esi, esi
        cmp edx, 34
        sete sil
        xor ecx, esi
        jne ar_LBB0_123
        cmp edx, 42
        je ar_LBB0_127
        cmp edx, 59
        je ar_LBB0_127
ar_LBB0_123:
        inc rax
        jmp ar_LBB0_119
ar_LBB0_124:
        test r15d, r15d
        je ar_LBB0_185
        dec r15d
        lea rdi, [ar_L_str_29]
        call print
        xor r13d, r13d
        jmp ar_LBB0_186
ar_LBB0_126:
        test ecx, ecx
        sete dl
        mov rax, rbx
        jmp ar_LBB0_128
ar_LBB0_127:
        mov dl, 1
ar_LBB0_128:
        mov r13, qword[rbp - 72]
ar_LBB0_129:
        mov rcx, rax
        sub rax, 1
        jb ar_LBB0_136
        movzx esi, byte[rcx + rdi - 1]
        cmp esi, 32
        je ar_LBB0_129
        cmp esi, 9
        je ar_LBB0_129
        test dl, dl
        je ar_LBB0_137
        lea eax, [rcx - 1]
        cmp byte[rax + rdi], 43
        jne ar_LBB0_137
        test r11b, r11b
        je ar_LBB0_402
        mov byte[rax + rdi], 32
        mov r14d, ecx
        mov r12, r13
        mov r13, qword[rbp - 56]
        jmp ar_LBB0_350
ar_LBB0_136:
        xor ecx, ecx
ar_LBB0_137:
        test r14d, r14d
        sete al
        cmp ecx, r14d
        seta dl
        or al, r11b
        or al, dl
        je ar_LBB0_402
        mov eax, ecx
        mov byte[rax + rdi], 0
        mov rax, rdi
        lea rcx, [arguments]
        xor esi, esi
ar_LBB0_139:
        movsxd rdx, esi
ar_LBB0_140:
        mov dil, 1
        xor r8d, r8d
        mov r14d, edx
ar_LBB0_141:
        movzx esi, byte[rax]
        cmp esi, 9
        je ar_LBB0_143
        cmp esi, 32
        jne ar_LBB0_144
ar_LBB0_143:
        inc rax
        jmp ar_LBB0_141
ar_LBB0_144:
        test esi, esi
        je ar_LBB0_166
        cmp esi, 44
        jne ar_LBB0_149
        cmp rdx, 2
        setl sil
        or sil, r8b
        test sil, 1
        jne ar_LBB0_385
        mov rsi, qword[r12 + 8*rdx - 8]
        cmp rsi, r15
        je ar_LBB0_385
        inc rax
        xor edi, edi
        mov r8b, 1
        push -1
        pop r14
        cmp rsi, r10
        jne ar_LBB0_141
        jmp ar_LBB0_385
ar_LBB0_149:
        cmp rdx, 2048
        je ar_LBB0_385
        mov r8d, esi
        and r8b, -2
        cmp r8b, 40
        jne ar_LBB0_153
        test dil, 1
        je ar_LBB0_385
        inc rax
        cmp sil, 40
        mov rsi, r10
        cmove rsi, r15
        mov qword[r12 + 8*rdx], rsi
        inc rdx
        jmp ar_LBB0_140
ar_LBB0_153:
        mov r14d, r9d
        xor r8d, r8d
        mov rdi, rcx
ar_LBB0_154:
        test sil, sil
        je ar_LBB0_163
        test r8d, r8d
        je ar_LBB0_157
        cmp sil, 34
        je ar_LBB0_159
        jmp ar_LBB0_161
ar_LBB0_157:
        cmp sil, 44
        ja ar_LBB0_161
        movzx r9d, sil
        cmp r9, 34
        jne ar_LBB0_160
ar_LBB0_159:
        xor r8d, 1
        jmp ar_LBB0_162
ar_LBB0_160:
        mov ebx, r11d
        mov r11, 20895015895552
        bt r11, r9
        mov r11d, ebx
        jb ar_LBB0_163
ar_LBB0_161:
        mov byte[rdi], sil
        inc rdi
ar_LBB0_162:
        mov sil, byte[rax + 1]
        inc rax
        jmp ar_LBB0_154
ar_LBB0_163:
        test r8d, r8d
        jne ar_LBB0_385
        cmp rdi, rcx
        je ar_LBB0_385
        mov r9d, r14d
        mov byte[rdi], 0
        inc rdi
        lea rsi, [rdx + 1]
        movsxd rdx, edx
        mov qword[r12 + 8*rdx], rcx
        mov rcx, rdi
        jmp ar_LBB0_139
ar_LBB0_166:
        test r14d, r14d
        js ar_LBB0_385
        mov r12, r13
        je ar_LBB0_348
        mov byte[rbp - 64], r11b
        mov dword[rbp - 44], r9d
        mov r13, qword[paths]
        cmp r14d, 1
        jne ar_LBB0_173
        mov rdi, r13
        lea rsi, [ar_L_str_36]
        call folded
        test eax, eax
        jne ar_LBB0_41
        mov rdi, r13
        lea rsi, [ar_L_str_37]
        call folded
        test eax, eax
        je ar_LBB0_173
        xor eax, eax
        cmp dword[verbose], 0
        sete al
        mov dword[verbose], eax
ar_LBB0_172:
        lea r10, [mri_right]
        mov r9d, dword[rbp - 44]
        mov r11b, byte[rbp - 64]
        jmp ar_LBB0_348
ar_LBB0_173:
        mov rdi, r13
        lea rsi, [ar_L_str_38]
        call folded
        mov ebx, eax
        mov rdi, r13
        lea rsi, [ar_L_str_39]
        call folded
        mov ecx, ebx
        or ecx, eax
        mov r12d, r14d
        je ar_LBB0_192
        mov dword[rbp - 88], eax
        test eax, eax
        sete al
        mov r9, qword[target]
        test r9, r9
        setne cl
        or cl, al
        lea rdx, [mri_right]
        je ar_LBB0_467
        cmp r14d, 1
        je ar_LBB0_384
        mov r8, qword[paths+8]
        cmp r8, r15
        je ar_LBB0_384
        cmp r8, rdx
        je ar_LBB0_384
        push 2
        pop rcx
        mov eax, ecx
        mov edi, ecx
        cmp r14d, 3
        jb ar_LBB0_213
        mov eax, ecx
        mov edi, ecx
        cmp qword[paths+16], r15
        jne ar_LBB0_213
        push 4
        pop rax
        push 3
        pop rdi
ar_LBB0_181:
        cmp r12, rdi
        je ar_LBB0_384
        lea rcx, [paths]
        mov rcx, qword[rcx + 8*rdi]
        cmp rcx, rdx
        je ar_LBB0_212
        cmp rcx, r15
        je ar_LBB0_384
        inc rdi
        inc eax
        jmp ar_LBB0_181
ar_LBB0_185:
        xor r13d, r13d
        xor r15d, r15d
ar_LBB0_186:
        lea r10, [mri_right]
        mov r9d, ebx
        jmp ar_LBB0_103
ar_LBB0_187:
        cmp al, 32
        setae cl
        cmp al, 9
        sete dl
        or dl, cl
        je ar_LBB0_466
        inc r15d
        cmp r15d, 4096
        jae ar_LBB0_468
        lea rcx, [line]
        mov byte[rbx + rcx], al
        test r13, r13
        jne ar_LBB0_191
        lea rdi, [rbp - 45]
        push 1
        pop rsi
        mov ebx, r9d
        call console_out
        mov r9d, ebx
        lea r10, [mri_right]
        xor r13d, r13d
ar_LBB0_191:
        mov r12, qword[rbp - 72]
        jmp ar_LBB0_103
ar_LBB0_192:
        lea rax, [8*r12]
        xor ecx, ecx
        lea rsi, [mri_right]
ar_LBB0_193:
        cmp rax, rcx
        je ar_LBB0_196
        lea rdx, [paths]
        mov rdx, qword[rcx + rdx]
        cmp rdx, r15
        je ar_LBB0_384
        add rcx, 8
        cmp rdx, rsi
        jne ar_LBB0_193
        jmp ar_LBB0_384
ar_LBB0_196:
        cmp r14d, 2
        jne ar_LBB0_204
        mov rdi, r13
        lea rsi, [ar_L_str_41]
        call folded
        mov ebx, eax
        test eax, eax
        jne ar_LBB0_199
        mov rdi, r13
        lea rsi, [ar_L_str_42]
        call folded
        test eax, eax
        je ar_LBB0_283
ar_LBB0_199:
        mov r14, qword[paths+8]
        mov rdi, r14
        lea rsi, [script_name]
        call same_output
        test eax, eax
        jne ar_LBB0_477
        mov rdi, r14
        call base
        mov r15, rax
        mov rdi, rax
        call length
        mov rdi, r15
        mov esi, eax
        call safe_name
        test eax, eax
        je ar_LBB0_479
        mov rdi, r14
        call length
        lea edx, [rax + 1]
        lea r15, [archive_name]
        mov rdi, r15
        mov rsi, r14
        call copy
        and dword[thin_used], 0
        and dword[used], 0
        and dword[count], 0
        and dword[opened_thin], 0
        mov qword[target], r15
        lea rax, [names]
        xor ecx, ecx
        lea rdx, [members]
ar_LBB0_202:
        cmp rcx, 196608
        je ar_LBB0_207
        mov qword[rcx + rdx], rax
        add rcx, 48
        add rax, 256
        jmp ar_LBB0_202
ar_LBB0_204:
        cmp r14d, 1
        jne ar_LBB0_238
        mov rdi, r13
        lea rsi, [ar_L_str_43]
        call folded
        test eax, eax
        je ar_LBB0_257
        and dword[used], 0
        and dword[count], 0
        mov r12, qword[rbp - 72]
        jmp ar_LBB0_172
ar_LBB0_207:
        test ebx, ebx
        je ar_LBB0_244
        xorps xmm0, xmm0
        movups dqword[ar_format], xmm0
        and dword[ar_format+16], 0
        push 34
        pop rdi
        mov rsi, r14
        lea rdx, [rbp - 224]
        push 40
        pop rcx
        call ar_mutate
        cmp rax, -3
        mov r12, qword[rbp - 72]
        je ar_LBB0_211
        test rax, rax
        jne ar_LBB0_255
        test byte[rbp - 224], 16
        jne ar_LBB0_255
ar_LBB0_211:
        xor ecx, ecx
        cmp rax, -3
        sete cl
        mov dword[creating], ecx
        xor eax, eax
        jmp ar_LBB0_347
ar_LBB0_212:
        push 3
        pop rcx
ar_LBB0_213:
        test ebx, ebx
        mov dword[rbp - 112], ecx
        je ar_LBB0_216
        cmp eax, r14d
        jge ar_LBB0_216
        movsxd rcx, eax
        inc eax
        lea rsi, [paths]
        mov rbx, qword[rsi + 8*rcx]
        jmp ar_LBB0_217
ar_LBB0_216:
        xor ebx, ebx
ar_LBB0_217:
        cmp eax, r14d
        jne ar_LBB0_384
        cmp rbx, r15
        je ar_LBB0_384
        cmp rbx, rdx
        je ar_LBB0_384
        mov r14, r8
        mov qword[rbp - 120], rdi
        test rbx, rbx
        je ar_LBB0_224
        mov rdi, rbx
        mov rsi, r14
        mov r15, r9
        call same_output
        test eax, eax
        jne ar_LBB0_469
        mov rsi, r15
        mov rdi, rbx
        call same_output
        test eax, eax
        jne ar_LBB0_469
        mov rdi, rbx
        lea rsi, [script_name]
        call same_output
        test eax, eax
        jne ar_LBB0_469
ar_LBB0_224:
        cmp qword[input], 0
        mov r12, qword[rbp - 72]
        jne ar_LBB0_226
        mov edi, 1245192
        call reserve
        mov qword[input], rax
        test rax, rax
        je ar_LBB0_478
ar_LBB0_226:
        mov rdi, r14
        lea rsi, [rbp - 136]
        lea rdx, [rbp - 144]
        call snapshot
        cmp eax, 1
        jne ar_LBB0_237
        mov qword[rbp - 80], rbx
        and dword[thin_used], 0
        mov rsi, qword[rbp - 136]
        mov edx, dword[rbp - 144]
        mov rcx, qword[input]
        lea r8, [rcx + 196608]
        lea r9, [rcx + 1245184]
        lea rax, [rbp - 224]
        mov qword[rsp], rax
        mov rdi, r14
        call read_archive
        test eax, eax
        je ar_LBB0_243
        cmp dword[rbp - 208], 0
        mov r12d, dword[rbp - 88]
        je ar_LBB0_240
        mov r15, qword[input]
        mov eax, dword[r15 + 1245184]
        mov rcx, qword[target]
        mov qword[rbp - 56], rcx
        imul r13, rax, 48
        xor ebx, ebx
ar_LBB0_230:
        cmp r13, rbx
        je ar_LBB0_240
        mov r14, qword[r15 + rbx + 40]
        test r14, r14
        jne ar_LBB0_233
        mov r14, qword[r15 + rbx]
ar_LBB0_233:
        mov rdi, r14
        mov rsi, qword[rbp - 80]
        call same_output
        test eax, eax
        jne ar_LBB0_254
        test r12d, r12d
        je ar_LBB0_236
        mov rdi, r14
        mov rsi, qword[rbp - 56]
        call same_output
        test eax, eax
        jne ar_LBB0_254
ar_LBB0_236:
        add rbx, 48
        jmp ar_LBB0_230
ar_LBB0_237:
        lea rdi, [ar_L_str_14]
        jmp ar_LBB0_256
ar_LBB0_238:
        mov rbx, qword[target]
        test rbx, rbx
        je ar_LBB0_467
        cmp r14d, 2
        jl ar_LBB0_384
        jmp ar_LBB0_284
ar_LBB0_240:
        cmp qword[rbp - 80], 0
        je ar_LBB0_261
        mov edi, 67108864
        call sparse
        mov qword[rbp - 96], rax
        test rax, rax
        jne ar_LBB0_262
        lea rdi, [ar_L_str_20]
        xor esi, esi
        jmp ar_LBB0_344
ar_LBB0_243:
        lea rdi, [ar_L_str_55]
        jmp ar_LBB0_256
ar_LBB0_244:
        and dword[creating], 0
        mov rdi, r14
        lea rsi, [rbp - 224]
        lea rdx, [rbp - 136]
        call snapshot
        cmp eax, 1
        jne ar_LBB0_282
        mov rsi, qword[rbp - 224]
        mov r12d, dword[rbp - 136]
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
        je ar_LBB0_342
        mov eax, dword[ar_format+16]
        mov dword[opened_thin], eax
        test eax, eax
        je ar_LBB0_248
        xorps xmm0, xmm0
        movups dqword[ar_format], xmm0
        and dword[ar_format+16], 0
ar_LBB0_248:
        push -1
        pop rbx
        lea r15, [members]
        lea r14, [names]
ar_LBB0_249:
        mov eax, dword[count]
        inc rbx
        cmp rbx, rax
        jae ar_LBB0_353
        cmp dword[opened_thin], 0
        je ar_LBB0_252
        mov rdi, qword[r15]
        call base
        mov r13, rax
        mov rdi, rax
        call length
        lea edx, [rax + 1]
        mov rdi, r14
        mov rsi, r13
        call copy
        mov qword[r15], r14
        and qword[r15 + 40], 0
        and dword[r15 + 32], 0
ar_LBB0_252:
        add r14, 256
        lea r13, [r15 + 48]
        mov rdi, qword[r15 + 8]
        mov esi, dword[r15 + 16]
        call retain
        mov qword[r15 + 8], rax
        mov r15, r13
        test rax, rax
        jne ar_LBB0_249
        mov rsi, qword[r13 - 48]
        lea rdi, [ar_L_str_59]
        jmp ar_LBB0_344
ar_LBB0_254:
        lea rdi, [ar_L_str_56]
        jmp ar_LBB0_343
ar_LBB0_255:
        lea rdi, [ar_L_str_62]
ar_LBB0_256:
        mov rsi, r14
        call error
        push 1
        pop rax
        jmp ar_LBB0_347
ar_LBB0_257:
        cmp qword[target], 0
        je ar_LBB0_467
        mov rdi, r13
        lea rsi, [ar_L_str_44]
        call folded
        test eax, eax
        je ar_LBB0_337
        mov esi, dword[creating]
        push 1
        pop rdi
        call rebuild
        test eax, eax
        mov r12, qword[rbp - 72]
        lea r10, [mri_right]
        mov r9d, dword[rbp - 44]
        mov r11b, byte[rbp - 64]
        jne ar_LBB0_388
        and qword[target], 0
        and dword[used], 0
        and dword[count], 0
        jmp ar_LBB0_348
ar_LBB0_261:
        mov qword[rbp - 96], 0
ar_LBB0_262:
        and dword[rbp - 140], 0
        mov eax, dword[count]
        mov dword[rbp - 152], eax
        mov rax, qword[rbp - 120]
        mov edx, eax
        mov ecx, dword[rbp - 112]
ar_LBB0_263:
        cmp ecx, eax
        jne ar_LBB0_265
        mov dword[rbp - 128], edx
        mov qword[rbp - 56], 0
        jmp ar_LBB0_266
ar_LBB0_265:
        movsxd rax, edx
        dec edx
        mov dword[rbp - 128], edx
        lea rcx, [paths]
        mov rdi, qword[rcx + 8*rax - 8]
        call base
        mov qword[rbp - 56], rax
ar_LBB0_266:
        xor r14d, r14d
        xor ecx, ecx
        xor r15d, r15d
ar_LBB0_267:
        mov rbx, qword[input]
        mov eax, dword[rbx + 1245184]
        cmp rcx, rax
        jae ar_LBB0_275
        mov r12, rcx
        lea r13, [rbx + r14]
        cmp qword[rbp - 56], 0
        je ar_LBB0_270
        mov rdi, qword[r13]
        call base
        mov rdi, rax
        mov rsi, qword[rbp - 56]
        call same
        test eax, eax
        je ar_LBB0_274
ar_LBB0_270:
        cmp dword[rbp - 88], 0
        je ar_LBB0_272
        mov rdi, qword[rbx + r14]
        call base
        mov rsi, qword[rbx + r14 + 8]
        mov edx, dword[rbx + r14 + 16]
        mov rdi, rax
        call stage_member
        jmp ar_LBB0_273
ar_LBB0_272:
        mov rdi, r13
        mov rsi, qword[rbp - 96]
        lea rdx, [rbp - 140]
        call describe
ar_LBB0_273:
        push 1
        pop r15
        test eax, eax
        jne ar_LBB0_345
ar_LBB0_274:
        mov rcx, r12
        inc rcx
        add r14, 48
        jmp ar_LBB0_267
ar_LBB0_275:
        cmp qword[rbp - 56], 0
        sete al
        test r15d, r15d
        setne cl
        or cl, al
        je ar_LBB0_357
        mov ecx, dword[rbp - 112]
        mov edx, dword[rbp - 128]
        cmp edx, ecx
        mov rax, qword[rbp - 120]
        jg ar_LBB0_263
        cmp dword[rbp - 88], 0
        je ar_LBB0_279
        mov edi, dword[rbp - 152]
        call prepend_batch
ar_LBB0_279:
        cmp qword[rbp - 80], 0
        je ar_LBB0_281
        mov edx, dword[rbp - 140]
        mov rdi, qword[rbp - 80]
        mov rsi, qword[rbp - 96]
        xor ecx, ecx
        call publish
        test eax, eax
        je ar_LBB0_358
ar_LBB0_281:
        mov rdi, qword[rbp - 96]
        call release
        mov rdi, qword[rbp - 136]
        call release
        mov eax, dword[rbp - 144]
        sub dword[allocated], eax
        jmp ar_LBB0_354
ar_LBB0_282:
        lea rdi, [ar_L_str_14]
        jmp ar_LBB0_343
ar_LBB0_283:
        mov rbx, qword[target]
        test rbx, rbx
        je ar_LBB0_467
ar_LBB0_284:
        mov rdi, r13
        lea rsi, [ar_L_str_47]
        call folded
        test eax, eax
        je ar_LBB0_292
        cmp dword[opened_thin], 0
        jne ar_LBB0_495
        mov r13, r12
        push 1
        pop r14
        lea r12, [paths]
ar_LBB0_287:
        cmp r13, r14
        je ar_LBB0_329
        mov rdi, qword[r12 + 8*r14]
        call base
        mov rbx, rax
        mov rdi, rax
        push 1
        pop rsi
        call locate
        test eax, eax
        js ar_LBB0_470
        mov rsi, qword[target]
        mov rdi, rbx
        call same_output
        test eax, eax
        jne ar_LBB0_418
        mov rdi, rbx
        lea rsi, [script_name]
        call same_output
        test eax, eax
        jne ar_LBB0_418
        mov rdi, rbx
        call response_alias
        inc r14
        test eax, eax
        je ar_LBB0_287
        jmp ar_LBB0_418
ar_LBB0_292:
        mov rdi, r13
        lea rsi, [ar_L_str_51]
        call folded
        mov ebx, eax
        mov rdi, r13
        lea rsi, [ar_L_str_52]
        call folded
        mov dword[rbp - 96], ebx
        mov dword[rbp - 80], eax
        or ebx, eax
        setne byte[rbp - 128]
        jne ar_LBB0_294
        mov rdi, r13
        lea rsi, [ar_L_str_53]
        call folded
        test eax, eax
        je ar_LBB0_384
ar_LBB0_294:
        mov eax, dword[count]
        mov dword[rbp - 152], eax
ar_LBB0_295:
        lea r14, [paths]
ar_LBB0_296:
        cmp r12d, 2
        jl ar_LBB0_335
        mov rbx, qword[r14 + 8*r12 - 8]
        dec r12
        mov rdi, rbx
        call base
        cmp dword[rbp - 80], 0
        mov qword[rbp - 56], rax
        jne ar_LBB0_320
        mov r15, rax
        mov rdi, rax
        call length
        mov rdi, r15
        mov esi, eax
        call safe_name
        test eax, eax
        je ar_LBB0_471
        mov rsi, qword[target]
        mov rdi, rbx
        call folded
        test eax, eax
        jne ar_LBB0_471
        mov rdi, rbx
        lea rsi, [rbp - 224]
        lea rdx, [rbp - 136]
        call snapshot
        cmp eax, 1
        jne ar_LBB0_481
        cmp dword[rbp - 96], 0
        je ar_LBB0_315
        mov qword[rbp - 112], r12
        mov r12d, dword[count]
        imul r15, r12, 48
        xor r13d, r13d
        xor r14d, r14d
ar_LBB0_303:
        cmp r15, r13
        je ar_LBB0_307
        lea rbx, [members]
        mov rdi, qword[r13 + rbx]
        mov rsi, qword[rbp - 56]
        call same
        test eax, eax
        je ar_LBB0_306
        and dword[r13 + rbx + 16], 0
        push 1
        pop r14
ar_LBB0_306:
        add r13, 48
        jmp ar_LBB0_303
ar_LBB0_307:
        xor r12d, 4096
        or r12d, r14d
        je ar_LBB0_492
        mov rdi, qword[rbp - 224]
        mov esi, dword[rbp - 136]
        mov qword[rbp - 120], rdi
        mov dword[rbp - 88], esi
        call retain
        test rax, rax
        je ar_LBB0_493
        mov rbx, rax
        mov r13d, dword[count]
        test r14d, r14d
        je ar_LBB0_317
        lea r15, [members]
        xor r14d, r14d
ar_LBB0_311:
        mov eax, r13d
        cmp r14, rax
        jae ar_LBB0_316
        mov rdi, qword[r15]
        mov r12, qword[rbp - 56]
        mov rsi, r12
        call same
        test eax, eax
        je ar_LBB0_314
        mov edi, r14d
        mov rsi, r12
        mov rdx, rbx
        mov ecx, dword[rbp - 88]
        call mri_set
        mov r13d, dword[count]
ar_LBB0_314:
        inc r14
        add r15, 48
        jmp ar_LBB0_311
ar_LBB0_315:
        mov r13, qword[rbp - 224]
        mov ebx, dword[rbp - 136]
        mov rdi, r15
        mov rsi, r13
        mov edx, ebx
        call stage_member
        test eax, eax
        je ar_LBB0_319
        jmp ar_LBB0_388
ar_LBB0_316:
        lea r14, [paths]
        mov r12, qword[rbp - 112]
        mov ebx, dword[rbp - 88]
        jmp ar_LBB0_318
ar_LBB0_317:
        lea eax, [r13 + 1]
        mov dword[count], eax
        mov edi, r13d
        mov rsi, qword[rbp - 56]
        mov rdx, rbx
        mov ebx, dword[rbp - 88]
        mov ecx, ebx
        call mri_set
        lea r14, [paths]
        mov r12, qword[rbp - 112]
ar_LBB0_318:
        mov r13, qword[rbp - 120]
ar_LBB0_319:
        mov rdi, r13
        call release
        sub dword[allocated], ebx
        jmp ar_LBB0_296
ar_LBB0_320:
        xor ebx, ebx
        mov r15d, dword[count]
        lea r13, [members]
        xor r14d, r14d
ar_LBB0_321:
        mov eax, r15d
        cmp rbx, rax
        jae ar_LBB0_327
        mov rsi, qword[r13]
        mov rdi, qword[rbp - 56]
        call same
        test eax, eax
        jne ar_LBB0_326
        mov eax, r14d
        cmp rbx, rax
        je ar_LBB0_325
        mov edi, ebx
        mov esi, r14d
        call exchange
        mov r15d, dword[count]
ar_LBB0_325:
        inc r14d
ar_LBB0_326:
        inc rbx
        add r13, 48
        jmp ar_LBB0_321
ar_LBB0_327:
        cmp r14d, r15d
        je ar_LBB0_472
        mov dword[count], r14d
        jmp ar_LBB0_295
ar_LBB0_329:
        lea r14, [members]
        push 120
        pop r15
        mov rcx, r13
ar_LBB0_330:
        cmp rcx, 2
        jl ar_LBB0_356
        mov r13, rcx
        mov rdi, qword[r12 + 8*rcx - 8]
        call base
        mov rdi, rax
        push 1
        pop rsi
        call locate
        cdqe
        imul rax, rax, 48
        lea rbx, [r14 + rax]
        mov rdi, qword[rax + r14]
        mov rsi, qword[rax + r14 + 8]
        mov edx, dword[rax + r14 + 16]
        xor ecx, ecx
        call publish
        test eax, eax
        je ar_LBB0_355
        cmp dword[verbose], 0
        je ar_LBB0_334
        mov rsi, qword[rbx]
        mov edi, r15d
        call action
ar_LBB0_334:
        mov rcx, r13
        dec rcx
        jmp ar_LBB0_330
ar_LBB0_335:
        cmp byte[rbp - 128], 0
        mov r12, qword[rbp - 72]
        lea r10, [mri_right]
        mov r9d, dword[rbp - 44]
        mov r11b, byte[rbp - 64]
        jne ar_LBB0_348
        mov edi, dword[rbp - 152]
        call prepend_batch
        mov r11b, byte[rbp - 64]
        mov r9d, dword[rbp - 44]
        lea r10, [mri_right]
        jmp ar_LBB0_348
ar_LBB0_337:
        mov rdi, r13
        lea rsi, [ar_L_str_45]
        call folded
        test eax, eax
        je ar_LBB0_384
        lea rdi, [ar_L_str_46]
        call print
        mov rdi, qword[target]
        call print
        lea rdi, [ar_L_str_16]
        call print
        mov dword[verbose], 1
        push -1
        pop rbx
        lea rdi, [members]
ar_LBB0_339:
        mov r14d, dword[count]
        inc rbx
        cmp rbx, r14
        jae ar_LBB0_341
        lea r15, [rdi + 48]
        xor esi, esi
        xor edx, edx
        call describe
        mov rdi, r15
        test eax, eax
        je ar_LBB0_339
ar_LBB0_341:
        xor eax, eax
        cmp rbx, r14
        setb al
        jmp ar_LBB0_346
ar_LBB0_342:
        lea rdi, [ar_L_str_55]
ar_LBB0_343:
        mov rsi, r14
ar_LBB0_344:
        call error
ar_LBB0_345:
        push 1
        pop rax
ar_LBB0_346:
        mov r12, qword[rbp - 72]
ar_LBB0_347:
        lea r10, [mri_right]
        mov r9d, dword[rbp - 44]
        mov r11b, byte[rbp - 64]
        test eax, eax
        jne ar_LBB0_388
ar_LBB0_348:
        test r11b, r11b
        je ar_LBB0_41
        xor r14d, r14d
        mov r13, qword[rbp - 160]
ar_LBB0_350:
        inc dword[rbp - 104]
        test r13, r13
        je ar_LBB0_352
        mov qword[rbp - 56], r13
        mov r15d, r14d
        jmp ar_LBB0_103
ar_LBB0_352:
        test r14d, r14d
        lea rdi, [ar_L_str_34]
        lea rax, [ar_L_str_27]
        cmove rdi, rax
        mov ebx, r9d
        call print
        mov r9d, ebx
        lea r10, [mri_right]
        mov qword[rbp - 56], 0
        xor r13d, r13d
        mov r15d, r14d
        jmp ar_LBB0_103
ar_LBB0_353:
        mov rdi, qword[rbp - 56]
        call release
        sub dword[allocated], r12d
ar_LBB0_354:
        xor eax, eax
        jmp ar_LBB0_346
ar_LBB0_355:
        mov rsi, qword[rbx]
        lea rdi, [ar_L_str_50]
        call error
        mov rcx, r13
ar_LBB0_356:
        xor eax, eax
        cmp rcx, 2
        setge al
        jmp ar_LBB0_346
ar_LBB0_357:
        lea rdi, [ar_L_str_48]
        mov rsi, qword[rbp - 56]
        jmp ar_LBB0_344
ar_LBB0_358:
        lea rdi, [ar_L_str_57]
        mov rsi, qword[rbp - 80]
        jmp ar_LBB0_344
ar_LBB0_359:
        test ecx, ecx
        setne cl
        movzx edx, sil
        push 115
        pop r13
        cmove r13d, edx
        test sil, sil
        cmovne r13d, edx
        test r13b, r13b
        sete dl
        cmp r8d, r12d
        setge sil
        test edi, edi
        sete dil
        and dil, cl
        or dil, sil
        or dil, dl
        jne ar_LBB0_362
        lea ebx, [r8 + 1]
        cmp r13b, 115
        jne ar_LBB0_364
        cmp ebx, r12d
        je ar_LBB0_364
ar_LBB0_362:
        call usage
ar_LBB0_363:
        push 1
        pop r12
        jmp ar_LBB0_42
ar_LBB0_364:
        movzx r15d, r13b
        cmp byte[rbp - 80], 0
        je ar_LBB0_375
        cmp r13b, 114
        je ar_LBB0_367
        cmp r15d, 109
        jne ar_LBB0_362
ar_LBB0_367:
        add r8d, 2
        cmp r8d, r12d
        jge ar_LBB0_362
        mov dword[rbp - 56], r14d
        lea rcx, [paths]
        mov r14, qword[rcx + 8*rax]
        cmp byte[full_path], 0
        jne ar_LBB0_370
        mov rdi, r14
        call base
        mov r14, rax
ar_LBB0_370:
        mov rdi, r14
        call length
        mov rdi, r14
        mov esi, eax
        call valid_ref
        test eax, eax
        je ar_LBB0_400
        mov r8d, ebx
        jmp ar_LBB0_376
ar_LBB0_372:
        lea rdi, [ar_L_str_20]
ar_LBB0_373:
        xor esi, esi
ar_LBB0_374:
        call error
        jmp ar_LBB0_363
ar_LBB0_375:
        mov dword[rbp - 56], r14d
        xor r14d, r14d
ar_LBB0_376:
        cmp dword[rbp - 96], 0
        je ar_LBB0_389
        cmp r13b, 120
        je ar_LBB0_379
        cmp r15d, 100
        jne ar_LBB0_362
ar_LBB0_379:
        lea eax, [r8 + 2]
        cmp eax, r12d
        jge ar_LBB0_362
        mov qword[rbp - 72], r14
        movsxd rax, r8d
        inc r8d
        lea rcx, [paths]
        mov rsi, qword[rcx + 8*rax]
        xor r14d, r14d
        mov rax, rsi
ar_LBB0_381:
        mov cl, byte[rax]
        test cl, cl
        je ar_LBB0_411
        lea edx, [rcx - 58]
        cmp dl, -11
        jbe ar_LBB0_412
        imul edx, r14d, 10
        add cl, -48
        movzx r14d, cl
        add r14d, edx
        inc rax
        cmp r14d, 4097
        jb ar_LBB0_381
        jmp ar_LBB0_412
ar_LBB0_384:
        lea rdi, [ar_L_str_35]
        mov rsi, r13
        jmp ar_LBB0_387
ar_LBB0_385:
        lea rdi, [ar_L_str_35]
ar_LBB0_386:
        xor esi, esi
ar_LBB0_387:
        call error
ar_LBB0_388:
        lea rbx, [rbp - 224]
        mov rdi, rbx
        mov esi, dword[rbp - 104]
        call decimal
        mov r14d, eax
        lea rdi, [ar_L_str_33]
        call print
        mov rdi, rbx
        mov esi, r14d
        call output
        lea rdi, [ar_L_str_16]
        call print
        jmp ar_LBB0_363
ar_LBB0_389:
        mov qword[rbp - 64], r15
        mov qword[rbp - 72], r14
        push 1
        pop r14
ar_LBB0_390:
        movsxd rax, r8d
        inc r8d
        mov qword[rbp - 88], r8
        lea rcx, [paths]
        mov rdi, qword[rcx + 8*rax]
        mov qword[target], rdi
        lea rsi, [rbp - 160]
        lea rdx, [rbp - 140]
        call snapshot
        test eax, eax
        js ar_LBB0_398
        mov ebx, eax
        je ar_LBB0_393
        mov rdi, qword[target]
        mov rsi, qword[rbp - 160]
        mov edx, dword[rbp - 140]
        lea rax, [ar_format]
        mov qword[rsp], rax
        lea rcx, [members]
        lea r8, [names]
        lea r9, [count]
        call read_archive
        test eax, eax
        je ar_LBB0_413
ar_LBB0_393:
        lea eax, [r13 - 115]
        mov ecx, dword[ar_format+16]
        cmp al, -2
        jae ar_LBB0_403
        test ecx, ecx
        setne cl
        cmp r13b, 120
        sete sil
        mov edx, esi
        and dl, cl
        cmp dl, 1
        jne ar_LBB0_407
        mov rsi, qword[target]
        lea rdi, [ar_L_str_12]
        jmp ar_LBB0_374
ar_LBB0_396:
        lea r14, [rbp - 160]
        and qword[r14], 0
        lea r15, [rbp - 164]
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
        je ar_LBB0_101
        lea rdi, [ar_L_str_26]
        lea rsi, [script_name]
        jmp ar_LBB0_374
ar_LBB0_398:
        mov rsi, qword[target]
ar_LBB0_399:
        lea rdi, [ar_L_str_9]
        jmp ar_LBB0_374
ar_LBB0_400:
        lea rdi, [ar_L_str_7]
ar_LBB0_533:
        mov rsi, r14
        jmp ar_LBB0_374
ar_LBB0_401:
        lea rdi, [ar_L_str_28]
        jmp ar_LBB0_373
ar_LBB0_402:
        lea rdi, [ar_L_str_32]
        jmp ar_LBB0_373
ar_LBB0_403:
        mov edx, dword[count]
        test edx, edx
        sete sil
        mov r15d, dword[rbp - 56]
        cmp ecx, r15d
        sete dil
        or dil, sil
        je ar_LBB0_414
        cmp ecx, r15d
        sete sil
        test edx, edx
        setne dl
        or dl, sil
        jne ar_LBB0_406
        mov edi, r15d
        xorps xmm0, xmm0
        movups dqword[ar_format], xmm0
        mov ecx, r15d
        mov dword[ar_format+16], edi
ar_LBB0_406:
        test ecx, ecx
        setne cl
        xor esi, esi
ar_LBB0_407:
        cmp al, -2
        jb ar_LBB0_415
        test cl, cl
        jne ar_LBB0_415
        test byte[full_path], 1
        je ar_LBB0_415
        mov rsi, qword[target]
        lea rdi, [ar_L_str_13]
        jmp ar_LBB0_374
ar_LBB0_411:
        mov qword[rbp - 64], r15
        test r14d, r14d
        jne ar_LBB0_390
ar_LBB0_412:
        lea rdi, [ar_L_str_8]
        jmp ar_LBB0_374
ar_LBB0_413:
        mov rsi, qword[target]
        lea rdi, [ar_L_str_10]
        jmp ar_LBB0_374
ar_LBB0_414:
        mov rsi, qword[target]
        lea rdi, [ar_L_str_11]
        jmp ar_LBB0_374
ar_LBB0_415:
        mov dword[rbp - 56], esi
        cmp al, -3
        ja ar_LBB0_419
        test ebx, ebx
        jne ar_LBB0_419
        mov rsi, qword[target]
        lea rdi, [ar_L_str_14]
        jmp ar_LBB0_374
ar_LBB0_418:
        lea rdi, [ar_L_str_49]
        jmp ar_LBB0_496
ar_LBB0_419:
        mov dword[rbp - 128], ebx
        mov rax, qword[rbp - 64]
        add eax, -113
        cmp eax, 2
        jb ar_LBB0_423
        cmp dword[rbp - 64], 115
        je ar_LBB0_523
        cmp dword[rbp - 64], 109
        jne ar_LBB0_473
        mov eax, dword[rbp - 120]
        xor eax, dword[rbp - 88]
        or eax, dword[rbp - 104]
        je ar_LBB0_41
ar_LBB0_423:
        mov eax, dword[rbp - 112]
        or eax, dword[rbp - 128]
        jne ar_LBB0_425
        lea rdi, [ar_L_str_15]
        call print
        mov rdi, qword[target]
        call print
        lea rdi, [ar_L_str_16]
        call print
ar_LBB0_425:
        xor eax, eax
        cmp byte[rbp - 80], 97
        sete al
        mov dword[rbp - 56], eax
        movsxd rax, dword[rbp - 88]
        movsx ecx, r13b
        mov dword[rbp - 64], ecx
ar_LBB0_426:
        mov qword[rbp - 96], rax
        cmp rax, qword[rbp - 176]
        jge ar_LBB0_524
        cmp r13b, 109
        je ar_LBB0_444
        cmp dword[ar_format+16], 0
        je ar_LBB0_444
        lea rax, [paths]
        mov rcx, qword[rbp - 96]
        mov rdi, qword[rax + 8*rcx]
        mov qword[rbp - 80], rdi
        xor esi, esi
        call new_ref
        mov qword[rbp - 104], rax
        test rax, rax
        je ar_LBB0_526
        mov rdi, qword[rbp - 80]
        lea rsi, [rbp - 136]
        lea rdx, [rbp - 144]
        call snapshot
        cmp eax, 1
        jne ar_LBB0_527
        mov eax, dword[rbp - 144]
        mov rbx, qword[rbp - 136]
        mov dword[rbp - 112], eax
        cmp eax, 8
        jb ar_LBB0_462
        mov rdi, rbx
        lea rsi, [magic]
        push 8
        pop rdx
        call equal
        test eax, eax
        jne ar_LBB0_434
        mov rdi, rbx
        lea rsi, [thin_magic]
        push 8
        pop rdx
        call equal
        test eax, eax
        je ar_LBB0_462
ar_LBB0_434:
        mov rax, qword[add_thin.source]
        test rax, rax
        jne ar_LBB0_436
        mov edi, 1245192
        call reserve
        mov qword[add_thin.source], rax
        test rax, rax
        je ar_LBB0_530
ar_LBB0_436:
        lea r8, [rax + 196608]
        lea r9, [rax + 1245184]
        lea rcx, [rbp - 224]
        mov qword[rsp], rcx
        mov rdi, qword[rbp - 80]
        mov rsi, rbx
        mov edx, dword[rbp - 112]
        mov rcx, rax
        call read_archive
        test eax, eax
        je ar_LBB0_530
        mov eax, dword[rbp - 208]
        mov dword[rbp - 88], eax
        push -1
        pop r12
        xor r15d, r15d
ar_LBB0_438:
        mov rbx, qword[add_thin.source]
        mov eax, dword[rbx + 1245184]
        inc r12
        cmp r12, rax
        jae ar_LBB0_463
        push 20
        pop rax
        mov rdi, qword[rbp - 104]
        cmp dword[rbp - 88], 0
        je ar_LBB0_443
        mov rdi, qword[rbx + r15 + 40]
        test rdi, rdi
        jne ar_LBB0_442
        mov rdi, qword[rbx + r15]
ar_LBB0_442:
        mov rsi, qword[rbp - 80]
        call new_ref
        mov rdi, rax
        push 32
        pop rax
ar_LBB0_443:
        lea r14, [r15 + 48]
        lea rcx, [rbx + r15]
        mov edx, dword[rax + rcx]
        mov rsi, qword[rbx + r15]
        mov rcx, qword[rbx + r15 + 8]
        mov r8d, dword[rbx + r15 + 16]
        mov eax, dword[rbp - 56]
        mov dword[rsp + 8], eax
        mov rax, qword[rbp - 72]
        mov qword[rsp], rax
        mov r9d, dword[rbp - 64]
        call add_ref
        mov r15, r14
        test eax, eax
        je ar_LBB0_438
        jmp ar_LBB0_363
ar_LBB0_444:
        lea rax, [paths]
        mov rcx, qword[rbp - 96]
        mov r15, qword[rax + 8*rcx]
        cmp byte[full_path], 0
        mov qword[rbp - 104], r15
        jne ar_LBB0_446
        mov rdi, qword[rbp - 104]
        call base
        mov r15, rax
ar_LBB0_446:
        push -1
        pop r12
        cmp r13b, 113
        je ar_LBB0_451
        mov rdi, r15
        push 1
        pop rsi
        call locate
        mov r12d, eax
        cmp r13b, 109
        jne ar_LBB0_451
        test r12d, r12d
        js ar_LBB0_535
        mov edi, r12d
        push 109
        pop rsi
        mov rdx, qword[rbp - 72]
        mov ecx, dword[rbp - 56]
        call reposition
        cmp dword[verbose], 0
        je ar_LBB0_465
        push 109
        pop rdi
        jmp ar_LBB0_461
ar_LBB0_451:
        mov rdi, r15
        call length
        mov rdi, r15
        mov esi, eax
        call safe_name
        test eax, eax
        je ar_LBB0_525
        mov rsi, qword[target]
        mov rdi, qword[rbp - 104]
        call folded
        test eax, eax
        jne ar_LBB0_525
        test r12d, r12d
        sets cl
        mov eax, dword[count]
        cmp eax, 4096
        sete dl
        and dl, cl
        cmp dl, 1
        je ar_LBB0_528
        mov ebx, r12d
        test r12d, r12d
        jns ar_LBB0_456
        mov ecx, eax
        inc ecx
        mov dword[count], ecx
        mov ebx, eax
ar_LBB0_456:
        mov eax, ebx
        imul r14, rax, 48
        lea rax, [members]
        lea rsi, [r14 + rax]
        add rsi, 8
        lea rdx, [r14 + rax]
        add rdx, 16
        mov rdi, qword[rbp - 104]
        call snapshot
        cmp eax, 1
        jne ar_LBB0_529
        lea rax, [members]
        add r14, rax
        mov qword[r14], r15
        mov dword[r14 + 28], 1
        cmp qword[rbp - 72], 0
        je ar_LBB0_459
        mov edi, ebx
        mov esi, dword[rbp - 64]
        mov rdx, qword[rbp - 72]
        mov ecx, dword[rbp - 56]
        call reposition
ar_LBB0_459:
        cmp dword[verbose], 0
        je ar_LBB0_465
        test r12d, r12d
        push 114
        pop rdi
        push 97
        pop rax
        cmovs edi, eax
ar_LBB0_461:
        mov rsi, r15
        call action
        jmp ar_LBB0_465
ar_LBB0_462:
        mov eax, dword[rbp - 56]
        mov dword[rsp + 8], eax
        mov rax, qword[rbp - 72]
        mov qword[rsp], rax
        mov rdi, qword[rbp - 104]
        xor esi, esi
        xor edx, edx
        mov rcx, rbx
        mov r8d, dword[rbp - 112]
        mov r9d, dword[rbp - 64]
        call add_ref
        test eax, eax
        jne ar_LBB0_363
        jmp ar_LBB0_464
ar_LBB0_463:
        mov rbx, qword[rbp - 136]
ar_LBB0_464:
        mov rdi, rbx
        call release
        mov eax, dword[rbp - 112]
        sub dword[allocated], eax
ar_LBB0_465:
        mov rax, qword[rbp - 96]
        inc rax
        jmp ar_LBB0_426
ar_LBB0_466:
        lea rdi, [ar_L_str_30]
        jmp ar_LBB0_373
ar_LBB0_467:
        lea rdi, [ar_L_str_40]
        jmp ar_LBB0_386
ar_LBB0_468:
        lea rdi, [ar_L_str_31]
        jmp ar_LBB0_373
ar_LBB0_469:
        lea rdi, [ar_L_str_54]
        jmp ar_LBB0_496
ar_LBB0_470:
        lea rdi, [ar_L_str_48]
        jmp ar_LBB0_496
ar_LBB0_471:
        lea rdi, [ar_L_str_65]
        jmp ar_LBB0_496
ar_LBB0_472:
        lea rdi, [ar_L_str_48]
        jmp ar_LBB0_494
ar_LBB0_473:
        movsxd rbx, dword[rbp - 88]
        lea rax, [paths]
        lea r15, [rax + 8*rbx]
ar_LBB0_474:
        cmp rbx, qword[rbp - 176]
        jge ar_LBB0_482
        mov r12, qword[r15]
        mov rdi, r12
        mov esi, r14d
        call locate
        test eax, eax
        js ar_LBB0_491
        mov eax, eax
        imul rax, rax, 48
        lea rcx, [members]
        mov dword[rax + rcx + 28], 1
        inc rbx
        add r15, 8
        jmp ar_LBB0_474
ar_LBB0_477:
        lea rdi, [ar_L_str_60]
        jmp ar_LBB0_480
ar_LBB0_478:
        lea rdi, [ar_L_str_20]
        jmp ar_LBB0_386
ar_LBB0_479:
        lea rdi, [ar_L_str_61]
ar_LBB0_480:
        mov rsi, r14
        jmp ar_LBB0_387
ar_LBB0_481:
        lea rdi, [ar_L_str_9]
        jmp ar_LBB0_496
ar_LBB0_482:
        cmp byte[rbp - 56], 0
        je ar_LBB0_497
        lea rbx, [members]
        mov eax, dword[count]
        xor r12d, r12d
ar_LBB0_484:
        mov ecx, eax
        cmp r12, rcx
        jae ar_LBB0_497
        mov rcx, qword[rbp - 88]
        cmp ecx, dword[rbp - 120]
        je ar_LBB0_487
        cmp dword[rbx + 28], 0
        je ar_LBB0_490
ar_LBB0_487:
        mov r14, qword[rbx]
        mov rdi, qword[target]
        call base
        mov rdi, r14
        mov rsi, rax
        call folded
        test eax, eax
        jne ar_LBB0_532
        mov rdi, r14
        call response_alias
        test eax, eax
        jne ar_LBB0_534
        mov eax, dword[count]
ar_LBB0_490:
        inc r12
        add rbx, 48
        jmp ar_LBB0_484
ar_LBB0_491:
        lea rdi, [ar_L_str_48]
        mov rsi, r12
        jmp ar_LBB0_374
ar_LBB0_492:
        lea rdi, [ar_L_str_58]
        jmp ar_LBB0_386
ar_LBB0_493:
        lea rdi, [ar_L_str_59]
ar_LBB0_494:
        mov rsi, qword[rbp - 56]
        jmp ar_LBB0_387
ar_LBB0_495:
        lea rdi, [ar_L_str_12]
ar_LBB0_496:
        mov rsi, rbx
        jmp ar_LBB0_387
ar_LBB0_497:
        mov rax, qword[rbp - 88]
        cmp eax, dword[rbp - 120]
        sete al
        cmp r13b, 100
        setne r15b
        and r15b, al
        xor r12d, r12d
        lea rbx, [members]
        mov dword[rbp - 72], 0
ar_LBB0_498:
        mov eax, dword[count]
        cmp r12, rax
        jae ar_LBB0_521
        cmp dword[rbx + 28], 0
        setne al
        or al, r15b
        je ar_LBB0_505
        cmp r13b, 112
        je ar_LBB0_509
        cmp dword[rbp - 64], 116
        jne ar_LBB0_512
        cmp dword[verbose], 0
        je ar_LBB0_504
        mov esi, dword[rbx + 16]
        lea r14, [rbp - 224]
        mov rdi, r14
        call decimal
        mov ecx, eax
        lea esi, [rax + 1]
        mov byte[rbp + rcx - 224], 32
        mov rdi, r14
        call output
        test eax, eax
        je ar_LBB0_363
ar_LBB0_504:
        mov rdi, qword[rbx]
        call print
        lea rdi, [ar_L_str_16]
        call print
        jmp ar_LBB0_520
ar_LBB0_505:
        cmp r13b, 100
        jne ar_LBB0_520
        mov eax, dword[rbp - 72]
        cmp r12, rax
        je ar_LBB0_508
        imul rdi, rax, 48
        lea rax, [members]
        add rdi, rax
        mov rsi, rbx
        push 48
        pop rdx
        call copy
ar_LBB0_508:
        inc dword[rbp - 72]
        jmp ar_LBB0_520
ar_LBB0_509:
        cmp dword[verbose], 0
        je ar_LBB0_511
        mov rsi, qword[rbx]
        push 112
        pop rdi
        call action
ar_LBB0_511:
        mov rdi, qword[rbx + 8]
        mov esi, dword[rbx + 16]
        call output
        test eax, eax
        jne ar_LBB0_520
        jmp ar_LBB0_536
ar_LBB0_512:
        cmp byte[rbp - 56], 0
        je ar_LBB0_516
        mov rdi, qword[rbx]
        mov rsi, qword[rbx + 8]
        mov edx, dword[rbx + 16]
        xor ecx, ecx
        call publish
        test eax, eax
        je ar_LBB0_537
        cmp dword[verbose], 0
        je ar_LBB0_520
        mov rsi, qword[rbx]
        push 120
        jmp ar_LBB0_518
ar_LBB0_516:
        cmp dword[verbose], 0
        je ar_LBB0_520
        mov rsi, qword[rbx]
        push 100
ar_LBB0_518:
        pop rdi
        call action
ar_LBB0_520:
        inc r12
        add rbx, 48
        jmp ar_LBB0_498
ar_LBB0_521:
        cmp r13b, 100
        jne ar_LBB0_523
        mov eax, dword[rbp - 72]
        mov dword[count], eax
        jmp ar_LBB0_524
ar_LBB0_523:
        cmp dword[rbp - 104], 0
        je ar_LBB0_41
ar_LBB0_524:
        xor esi, esi
        cmp dword[rbp - 128], 0
        sete sil
        mov edi, dword[rbp - 44]
        call rebuild
        mov r12d, eax
        jmp ar_LBB0_42
ar_LBB0_525:
        movsxd rax, dword[rbp - 96]
        lea rcx, [paths]
        mov rsi, qword[rcx + 8*rax]
        lea rdi, [ar_L_str_65]
        jmp ar_LBB0_374
ar_LBB0_526:
        lea rdi, [ar_L_str_73]
        jmp ar_LBB0_531
ar_LBB0_527:
        lea rdi, [ar_L_str_9]
        jmp ar_LBB0_531
ar_LBB0_528:
        lea rdi, [ar_L_str_58]
        jmp ar_LBB0_373
ar_LBB0_529:
        lea rax, [paths]
        mov rcx, qword[rbp - 96]
        mov rsi, qword[rax + 8*rcx]
        jmp ar_LBB0_399
ar_LBB0_530:
        lea rdi, [ar_L_str_74]
ar_LBB0_531:
        mov rsi, qword[rbp - 80]
        jmp ar_LBB0_374
ar_LBB0_532:
        lea rdi, [ar_L_str_78]
        jmp ar_LBB0_533
ar_LBB0_534:
        mov rsi, qword[rbx]
        lea rdi, [ar_L_str_79]
        jmp ar_LBB0_374
ar_LBB0_535:
        movsxd rax, dword[rbp - 96]
        lea rcx, [paths]
        mov rsi, qword[rcx + 8*rax]
        lea rdi, [ar_L_str_48]
        jmp ar_LBB0_374
ar_LBB0_536:
        mov rsi, qword[rbx]
        lea rdi, [ar_L_str_63]
        jmp ar_LBB0_374
ar_LBB0_537:
        mov rsi, qword[rbx]
        lea rdi, [ar_L_str_50]
        jmp ar_LBB0_374
usage:
        push rbp
        mov rbp, rsp
        lea rdi, [ar_L_str_17]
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
        je ar_LBB4_4
        jmp ar_LBB4_6
ar_LBB4_5:
        mov rax, rcx
ar_LBB4_6:
        inc rcx
        jmp ar_LBB4_1
ar_LBB4_4:
        pop rbp
        ret
valid_ref:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov r14d, esi
        lea eax, [r14 - 256]
        xor ebx, ebx
        cmp eax, -255
        jb ar_LBB5_20
        mov r15, rdi
        mov r12d, r14d
        cmp byte[rdi + r12 - 1], 47
        je ar_LBB5_20
        xor r13d, r13d
        cmp byte[r15], 47
        sete r13b
        push 1
        pop rbx
ar_LBB5_3:
        cmp r13d, r14d
        jae ar_LBB5_20
        mov edi, r13d
        xor esi, esi
        mov rax, rdi
ar_LBB5_5:
        cmp rax, r12
        jae ar_LBB5_10
        cmp byte[r15 + rax], 47
        je ar_LBB5_8
        inc rax
        inc esi
        jmp ar_LBB5_5
ar_LBB5_8:
        cmp esi, 1
        je ar_LBB5_11
        cmp esi, 2
        jne ar_LBB5_10
        cmp byte[r15 + rdi], 46
        jne ar_LBB5_17
        movsxd rcx, r13d
        cmp byte[r15 + rcx + 1], 46
        je ar_LBB5_12
ar_LBB5_17:
        mov r13d, eax
        push 2
        pop rsi
        jmp ar_LBB5_18
ar_LBB5_10:
        mov r13d, eax
ar_LBB5_18:
        add rdi, r15
        call safe_name
        test eax, eax
        je ar_LBB5_19
ar_LBB5_13:
        inc r13d
        jmp ar_LBB5_3
ar_LBB5_11:
        cmp byte[r15 + rdi], 46
        jne ar_LBB5_14
ar_LBB5_12:
        mov r13d, eax
        jmp ar_LBB5_13
ar_LBB5_14:
        mov r13d, eax
        mov esi, ebx
        jmp ar_LBB5_18
ar_LBB5_19:
        xor ebx, ebx
ar_LBB5_20:
        mov eax, ebx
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
        lea rdi, [ar_L_str_66]
        call print
        mov rdi, r14
        call print
        test rbx, rbx
        je ar_LBB7_2
        lea rdi, [ar_L_str_67]
        call print
        mov rdi, rbx
        call print
ar_LBB7_2:
        lea rdi, [ar_L_str_16]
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
        je ar_LBB8_6
        test rax, rax
        jne ar_LBB8_4
        mov al, byte[rbp - 80]
        and al, 16
        shr al, 4
        mov r12, qword[rbp - 48]
        cmp r12, 67108865
        setae cl
        or cl, al
        jne ar_LBB8_4
        mov eax, 134217728
        sub eax, dword[allocated]
        cmp r12, rax
        jbe ar_LBB8_8
ar_LBB8_4:
        push -1
ar_LBB8_5:
        pop r13
        jmp ar_LBB8_7
ar_LBB8_6:
        xor r13d, r13d
ar_LBB8_7:
        mov eax, r13d
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ar_LBB8_8:
        mov edi, r12d
        call reserve
        push -1
        pop r13
        test rax, rax
        je ar_LBB8_7
        mov rdi, r15
        mov r15, rax
        mov rsi, rax
        mov rdx, r12
        call load_bounded
        cmp rax, r12
        jne ar_LBB8_7
        add dword[allocated], r12d
        mov qword[r14], r15
        mov dword[rbx], r12d
        push 1
        jmp ar_LBB8_5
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
        mov qword[rbp - 80], rax
        mov r8, rax
        call parse
        test eax, eax
        je ar_LBB9_1
        mov rax, qword[rbp + 16]
        test rax, rax
        je ar_LBB9_4
        mov ecx, dword[rbp - 92]
        mov dword[rax + 16], ecx
        movups xmm0, dqword[rbp - 108]
        movups dqword[rax], xmm0
ar_LBB9_4:
        cmp dword[rbp - 92], 0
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
        lea rax, [rbp - 52]
        and dword[rax], 0
        xor r13d, r13d
        push -1
        pop r12
        mov qword[rbp - 48], 0
        xor r15d, r15d
ar_LBB9_7:
        mov rax, qword[rbp - 80]
        mov eax, dword[rax]
        inc r12
        cmp r12, rax
        jae ar_LBB9_29
        mov qword[rbp - 88], r12
        mov r12d, r15d
        mov r15, r13
        mov rdi, qword[r14]
        lea rbx, [read_archive.parent]
        mov rsi, rbx
        lea r13, [read_archive.filename]
        mov rdx, r13
        call absolute_path
        test eax, eax
        je ar_LBB9_1
        mov rdi, r13
        mov rsi, rbx
        call folded
        test eax, eax
        jne ar_LBB9_1
        mov r13, qword[rbp - 48]
        test r13, r13
        lea rbx, [read_archive.filename]
        je ar_LBB9_13
        lea rdi, [read_archive.last]
        mov rsi, rbx
        call same
        test eax, eax
        je ar_LBB9_13
        mov r13, r15
        mov r15d, r12d
        jmp ar_LBB9_15
ar_LBB9_13:
        mov rdi, r13
        call release
        sub dword[allocated], r15d
        mov rdi, rbx
        lea rsi, [rbp - 64]
        lea rdx, [rbp - 52]
        call snapshot
        cmp eax, 1
        jne ar_LBB9_1
        mov rdi, rbx
        call length
        lea edx, [rax + 1]
        lea rdi, [read_archive.last]
        mov rsi, rbx
        call copy
        mov rax, qword[rbp - 64]
        mov qword[rbp - 48], rax
        xor r15d, r15d
        mov r13d, dword[rbp - 52]
ar_LBB9_15:
        mov dword[r14 + 16], r13d
        mov edx, dword[r14 + 32]
        test edx, edx
        mov r12, qword[rbp - 88]
        je ar_LBB9_16
        test r15d, r15d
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
        mov qword[rbp - 72], r13
        mov r13, qword[rbp - 48]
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
        mov r13, qword[rbp - 72]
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
        pop r15
        jmp ar_LBB9_28
ar_LBB9_16:
        mov esi, r13d
        mov rdi, qword[rbp - 48]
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
        mov rdi, qword[rbp - 48]
        call release
        sub dword[allocated], r13d
ar_LBB9_30:
        push 1
        pop rbx
ar_LBB9_31:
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
        mov dword[rbp - 132], esi
        mov dword[rbp - 60], edi
        lea rax, [rbp - 128]
        and qword[rax + 16], 0
        xorps xmm0, xmm0
        movaps dqword[rax], xmm0
        push 8
        pop r15
        xor r13d, r13d
        lea rbx, [members]
        mov qword[rbp - 48], 0
ar_LBB10_1:
        mov eax, dword[count]
        cmp r13, rax
        jae ar_LBB10_17
        mov rdi, rbx
        lea rsi, [rbp - 128]
        call exports
        test eax, eax
        je ar_LBB10_20
        mov r14, qword[rbx]
        mov rdi, r14
        call length
        cmp dword[ar_format+16], 0
        mov qword[rbp - 56], r13
        je ar_LBB10_11
        mov r12, qword[rbx + 40]
        test r13, r13
        je ar_LBB10_10
        test r12, r12
        mov rdi, r12
        cmove rdi, r14
        mov rsi, qword[rbx - 8]
        test rsi, rsi
        jne ar_LBB10_7
        mov rsi, qword[rbx - 48]
ar_LBB10_7:
        call same
        test eax, eax
        je ar_LBB10_10
        mov r13, r15
        mov eax, dword[rbx - 24]
        mov dword[rbx + 24], eax
        jmp ar_LBB10_9
ar_LBB10_10:
        mov r13, r15
        mov r15, qword[rbp - 48]
        mov dword[rbx + 24], r15d
        test r12, r12
        cmovne r14, r12
        mov rdi, r14
        call length
        add r15d, eax
        add r15d, 2
        mov qword[rbp - 48], r15
ar_LBB10_9:
        push 60
        pop r15
        jmp ar_LBB10_16
ar_LBB10_11:
        mov r12d, eax
        cmp dword[ar_format], 0
        je ar_LBB10_14
        mov rdi, r14
        mov esi, r12d
        xor edx, edx
        call bsd_index
        test eax, eax
        jne ar_LBB10_32
        mov r13, r15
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
        jmp ar_LBB10_16
ar_LBB10_14:
        mov r13, r15
        mov eax, dword[rbx + 16]
        mov ecx, eax
        and ecx, 1
        lea r15d, [rax + rcx]
        add r15d, 60
        mov rdi, r14
        mov esi, r12d
        call gnu_long
        test eax, eax
        je ar_LBB10_16
        mov rax, qword[rbp - 48]
        mov dword[rbx + 24], eax
        add eax, r12d
        add eax, 2
        mov qword[rbp - 48], rax
ar_LBB10_16:
        mov eax, r15d
        mov r15, r13
        add r15, rax
        mov r13, qword[rbp - 56]
        inc r13
        add rbx, 48
        jmp ar_LBB10_1
ar_LBB10_17:
        lea rdi, [rbp - 128]
        call index_bytes
        mov r14d, eax
        cmp dword[rbp - 60], 0
        je ar_LBB10_21
        cmp dword[ar_format], 0
        mov r13, qword[rbp - 48]
        je ar_LBB10_22
        lea eax, [r14 + 7]
        and eax, -8
        add eax, 20
        jmp ar_LBB10_23
ar_LBB10_20:
        mov rdi, rbx
        call is_coff
        test eax, eax
        lea rax, [ar_L_str_81]
        lea rdi, [ar_L_str_80]
        cmove rdi, rax
        mov rsi, qword[rbx]
        jmp ar_LBB10_85
ar_LBB10_21:
        mov r13, qword[rbp - 48]
        jmp ar_LBB10_24
ar_LBB10_22:
        mov eax, r14d
        and eax, 1
        add eax, r14d
ar_LBB10_23:
        add eax, 60
        add r15, rax
ar_LBB10_24:
        mov ebx, r13d
        and ebx, 1
        test r13d, r13d
        lea r12d, [r13 + rbx + 60]
        mov edi, r12d
        cmove edi, r13d
        add rdi, r15
        cmp rdi, 67108865
        jb ar_LBB10_26
        mov rsi, qword[target]
        lea rdi, [ar_L_str_83]
        jmp ar_LBB10_85
ar_LBB10_26:
        mov qword[rbp - 176], rdi
        call sparse
        test rax, rax
        je ar_LBB10_76
        mov r15, rax
        mov qword[rbp - 144], r14
        cmp dword[ar_format+16], 0
        lea rax, [magic]
        lea rsi, [thin_magic]
        cmove rsi, rax
        push 8
        pop r14
        mov rdi, r15
        mov edx, r14d
        call copy
        cmp dword[rbp - 60], 0
        mov qword[rbp - 72], r15
        je ar_LBB10_36
        mov ecx, dword[ar_format+8]
        xor eax, eax
        mov dword[rbp - 80], ecx
        test ecx, ecx
        setne al
        lea r14d, [4*rax + 4]
        mov r13d, dword[rbp - 128]
        call record_size
        mov rcx, r15
        mov r15d, eax
        mov dword[rbp - 92], r13d
        imul r15d, r13d
        lea rdi, [rcx + 8]
        cmp dword[ar_format], 0
        mov dword[rbp - 88], r14d
        mov eax, r14d
        mov qword[rbp - 56], rax
        mov r14d, r15d
        je ar_LBB10_34
        mov rax, qword[rbp - 144]
        lea ecx, [rax + 7]
        and ecx, -8
        cmp dword[ar_format+12], 0
        lea rax, [ar_L_str_70]
        lea rdx, [ar_L_str_69]
        cmove rdx, rax
        lea rax, [ar_L_str_72]
        lea rsi, [ar_L_str_71]
        cmove rsi, rax
        cmp dword[rbp - 80], 0
        cmovne rsi, rdx
        push 20
        pop rdx
        mov r13, rcx
        call bsd_header
        mov qword[rbp - 80], r14
        mov rax, qword[rbp - 72]
        lea r14, [rax + 88]
        mov rdi, r14
        mov esi, dword[rbp - 88]
        mov edx, r15d
        call store_word
        mov rax, qword[rbp - 56]
        mov rcx, qword[rbp - 72]
        lea r15, [rcx + rax]
        add r15, 88
        mov rax, qword[rbp - 80]
        lea rdi, [r15 + rax]
        mov edx, dword[rbp - 124]
        mov esi, dword[rbp - 88]
        call store_word
        mov eax, dword[rbp - 144]
ar_LBB10_30:
        cmp rax, r13
        jae ar_LBB10_33
        mov byte[r14 + rax], 0
        inc rax
        jmp ar_LBB10_30
ar_LBB10_32:
        lea rdi, [ar_L_str_82]
        mov rsi, r14
        jmp ar_LBB10_85
ar_LBB10_33:
        mov qword[rbp - 120], r15
        mov rax, qword[rbp - 56]
        lea rax, [r14 + 2*rax]
        add rax, qword[rbp - 80]
        mov qword[rbp - 112], rax
        mov r14, r13
        add r14d, 88
        mov r15, qword[rbp - 72]
        jmp ar_LBB10_35
ar_LBB10_34:
        cmp dword[rbp - 80], 0
        lea rax, [ar_L_str_84]
        lea rsi, [ar_L_str_68]
        cmove rsi, rax
        mov r15, qword[rbp - 144]
        mov edx, r15d
        call header
        mov r13, qword[rbp - 72]
        lea rdi, [r13 + 68]
        mov esi, dword[rbp - 88]
        mov edx, dword[rbp - 92]
        call store_word
        mov rax, qword[rbp - 56]
        add rax, r13
        add rax, 68
        mov qword[rbp - 120], rax
        add r14, rax
        mov qword[rbp - 112], r14
        mov eax, r15d
        and eax, 1
        lea r14d, [r15 + rax]
        add r14d, 68
        mov r15, r13
ar_LBB10_35:
        and qword[rbp - 128], 0
        mov r13, qword[rbp - 48]
ar_LBB10_36:
        mov edi, r14d
        add rdi, r15
        test r13d, r13d
        je ar_LBB10_40
        mov dword[rbp - 56], r12d
        lea rsi, [ar_L_str_85]
        mov edx, r13d
        mov r12, rdi
        call header
        cmp dword[ar_format+16], 0
        je ar_LBB10_39
        lea rdi, [r12 + 48]
        add ebx, r13d
        mov esi, ebx
        call decimal
ar_LBB10_39:
        add r12, 60
        mov qword[rbp - 48], r12
        add r14d, dword[rbp - 56]
        jmp ar_LBB10_41
ar_LBB10_40:
        mov qword[rbp - 48], rdi
ar_LBB10_41:
        xor r12d, r12d
ar_LBB10_42:
        mov eax, dword[count]
        mov r13d, r14d
        cmp r12, rax
        mov qword[rbp - 56], r14
        jae ar_LBB10_62
        imul rax, r12, 48
        lea rcx, [members]
        lea rbx, [rcx + rax]
        mov dword[rax + rcx + 20], r14d
        cmp dword[rbp - 60], 0
        je ar_LBB10_45
        mov rdi, rbx
        lea rsi, [rbp - 128]
        call exports
        test eax, eax
        je ar_LBB10_68
ar_LBB10_45:
        add r13, r15
        cmp dword[ar_format+16], 0
        je ar_LBB10_52
        mov rdi, r13
        lea rsi, [ar_L_str_84]
        xor edx, edx
        call header
        lea rdi, [r13 + 48]
        mov esi, dword[rbx + 16]
        call decimal
        lea rdi, [r13 + 1]
        mov esi, dword[rbx + 24]
        call decimal
        cmp dword[rbx + 32], 0
        je ar_LBB10_48
        lea ecx, [rax + 1]
        add eax, 2
        mov byte[r13 + rcx], 58
        add rax, r13
        mov esi, dword[rbx + 32]
        mov rdi, rax
        call decimal
ar_LBB10_48:
        mov r14, qword[rbx + 40]
        test r14, r14
        jne ar_LBB10_50
        mov r14, qword[rbx]
ar_LBB10_50:
        mov rdi, r14
        call length
        mov r15d, eax
        mov edi, dword[rbx + 24]
        mov r13, qword[rbp - 48]
        add rdi, r13
        mov rsi, r14
        mov edx, eax
        call copy
        mov eax, dword[rbx + 24]
        add rax, r13
        mov edi, r15d
        add rdi, rax
        lea rsi, [ar_L_str_87]
        push 2
        pop rdx
        call copy
        push 60
        pop rax
ar_LBB10_51:
        mov r15, qword[rbp - 72]
        jmp ar_LBB10_57
ar_LBB10_52:
        cmp dword[ar_format], 0
        je ar_LBB10_58
        mov eax, dword[ar_format+4]
        mov ecx, dword[rbx + 16]
        mov r14d, ecx
        neg r14d
        and r14d, 7
        test eax, eax
        cmove r14d, eax
        mov rsi, qword[rbx]
        mov edx, dword[rbx + 24]
        add ecx, r14d
        mov rdi, r13
        call bsd_header
        mov eax, dword[rbx + 24]
        add rax, r13
        add rax, 60
        xor ecx, ecx
ar_LBB10_54:
        cmp r14d, ecx
        je ar_LBB10_56
        mov edx, dword[rbx + 16]
        add edx, ecx
        mov byte[rax + rdx], 10
        inc ecx
        jmp ar_LBB10_54
ar_LBB10_56:
        add r14d, dword[rbx + 24]
        add r14d, dword[rbx + 16]
        mov eax, r14d
        and eax, 1
        add eax, r14d
        add eax, 60
ar_LBB10_57:
        mov r14, qword[rbp - 56]
        add r14d, eax
        inc r12
        jmp ar_LBB10_42
ar_LBB10_58:
        mov edx, dword[rbx + 16]
        mov rdi, r13
        lea rsi, [ar_L_str_88]
        call header
        mov r14, qword[rbx]
        mov rdi, r14
        call length
        mov r15d, eax
        mov rdi, r14
        mov esi, eax
        call gnu_long
        mov r14d, r15d
        test eax, eax
        je ar_LBB10_60
        mov byte[r13], 47
        inc r13
        mov esi, dword[rbx + 24]
        mov rdi, r13
        call decimal
        mov edi, dword[rbx + 24]
        mov r13, qword[rbp - 48]
        add rdi, r13
        mov rsi, qword[rbx]
        mov edx, r15d
        call copy
        mov eax, dword[rbx + 24]
        add rax, r13
        add r14, rax
        mov rdi, r14
        lea rsi, [ar_L_str_87]
        push 2
        pop rdx
        call copy
        jmp ar_LBB10_61
ar_LBB10_60:
        mov rsi, qword[rbx]
        mov rdi, r13
        mov edx, r15d
        call copy
        mov byte[r13 + r14], 47
ar_LBB10_61:
        mov eax, dword[rbx + 16]
        mov ecx, eax
        and ecx, 1
        add eax, ecx
        add eax, 60
        jmp ar_LBB10_51
ar_LBB10_62:
        cmp dword[rbp - 60], 0
        je ar_LBB10_78
        cmp dword[ar_format+12], 0
        je ar_LBB10_78
        mov eax, dword[rbp - 128]
        mov qword[rbp - 88], rax
        cmp rax, 2
        jb ar_LBB10_78
        call record_size
        mov dword[rbp - 48], eax
        mov rax, qword[rbp - 88]
        mov r14d, eax
        shr r14d, 1
        dec r14d
        lea rbx, [rbp - 128]
ar_LBB10_66:
        cmp r14d, -1
        je ar_LBB10_69
        mov rdi, rbx
        mov esi, r14d
        mov rdx, qword[rbp - 88]
        mov ecx, dword[rbp - 48]
        call ranlib_sift
        dec r14d
        jmp ar_LBB10_66
ar_LBB10_68:
        mov rsi, qword[rbx]
        lea rdi, [ar_L_str_86]
        jmp ar_LBB10_85
ar_LBB10_69:
        lea rax, [rbp - 128]
        mov rax, qword[rax + 8]
        mov qword[rbp - 80], rax
        mov rax, qword[rbp - 88]
        lea r12d, [rax - 1]
        mov ebx, dword[rbp - 48]
        imul ebx, r12d
        mov r15d, r12d
        mov r14d, dword[rbp - 48]
ar_LBB10_70:
        sub r15d, 1
        jb ar_LBB10_72
        mov esi, ebx
        mov rdi, qword[rbp - 80]
        add rsi, rdi
        mov edx, r14d
        call ranlib_swap
        lea rdi, [rbp - 128]
        xor esi, esi
        mov edx, r12d
        mov ecx, r14d
        call ranlib_sift
        sub ebx, r14d
        mov r12d, r15d
        jmp ar_LBB10_70
ar_LBB10_72:
        mov edi, dword[rbp - 124]
        call reserve
        mov qword[rbp - 168], rax
        test rax, rax
        je ar_LBB10_76
        mov eax, dword[rbp - 48]
        shr eax, 1
        mov dword[rbp - 148], eax
        xor ecx, ecx
        mov rax, qword[rbp - 112]
        mov qword[rbp - 160], rax
        xor r14d, r14d
ar_LBB10_74:
        sub qword[rbp - 88], 1
        jb ar_LBB10_77
        mov eax, ecx
        mov dword[rbp - 92], ecx
        mov rcx, qword[rbp - 80]
        lea r12, [rcx + rax]
        mov r15d, dword[rcx + rax]
        add r15, qword[rbp - 160]
        mov rdi, r15
        call length
        mov ebx, eax
        lea eax, [rbx + 1]
        mov dword[rbp - 152], eax
        mov rdi, r12
        mov esi, dword[rbp - 148]
        mov edx, r14d
        call store_word
        mov edi, r14d
        add rdi, qword[rbp - 168]
        mov rsi, r15
        mov edx, dword[rbp - 152]
        call copy
        mov ecx, dword[rbp - 92]
        add r14d, ebx
        inc r14d
        add ecx, dword[rbp - 48]
        jmp ar_LBB10_74
ar_LBB10_76:
        lea rdi, [ar_L_str_20]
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
        mov r15, qword[rbp - 72]
        mov r14, qword[rbp - 56]
ar_LBB10_78:
        cmp qword[rbp - 176], r13
        jne ar_LBB10_84
        cmp dword[rbp - 60], 0
        je ar_LBB10_81
        lea rdi, [rbp - 128]
        call index_bytes
        cmp dword[rbp - 144], eax
        jne ar_LBB10_84
ar_LBB10_81:
        cmp dword[ar_format+16], 0
        mov rdi, qword[target]
        je ar_LBB10_87
        mov rsi, r15
        mov edx, r14d
        mov ecx, dword[rbp - 132]
        call publish
ar_LBB10_83:
        mov ebx, eax
        jmp ar_LBB10_101
ar_LBB10_84:
        mov rsi, qword[target]
        lea rdi, [ar_L_str_89]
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
        jne ar_LBB10_101
        mov rsi, qword[target]
        mov edx, dword[rbp - 132]
        xor ebx, ebx
        push 6
        pop rdi
        xor ecx, ecx
        call ar_mutate
        test rax, rax
        jne ar_LBB10_101
        mov r12, r14
        xor ebx, ebx
        lea r14, [members+24]
        xor ecx, ecx
ar_LBB10_90:
        mov eax, dword[count]
        mov edi, ecx
        cmp rbx, rax
        jae ar_LBB10_103
        cmp dword[ar_format], 0
        je ar_LBB10_93
        mov eax, dword[r14]
        jmp ar_LBB10_94
ar_LBB10_93:
        xor eax, eax
ar_LBB10_94:
        mov r15d, dword[r14 - 4]
        add r15d, 60
        add r15d, eax
        mov esi, r15d
        sub esi, ecx
        jb ar_LBB10_100
        mov eax, r12d
        sub eax, r15d
        jb ar_LBB10_100
        cmp dword[r14 - 8], eax
        ja ar_LBB10_100
        add rdi, qword[rbp - 72]
        call append_bytes
        test eax, eax
        je ar_LBB10_100
        mov rdi, qword[r14 - 16]
        mov esi, dword[r14 - 8]
        call append_bytes
        test eax, eax
        je ar_LBB10_100
        add r15d, dword[r14 - 8]
        inc rbx
        add r14, 48
        mov ecx, r15d
        mov r15, qword[rbp - 72]
        jmp ar_LBB10_90
ar_LBB10_100:
        xor edi, edi
        call finish_write
        mov ebx, eax
        mov r15, qword[rbp - 72]
ar_LBB10_101:
        mov rdi, r15
        call release
        xor eax, eax
        test ebx, ebx
        jne ar_LBB10_86
        mov rsi, qword[target]
        lea rdi, [ar_L_str_90]
        jmp ar_LBB10_85
ar_LBB10_103:
        mov rax, r15
        add rax, rdi
        mov rsi, r12
        sub esi, ecx
        mov rdi, rax
        call append_bytes
        mov edi, eax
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
        lea rdi, [ar_L_str_19]
        jmp ar_LBB11_9
ar_LBB11_8:
        lea rdi, [ar_L_str_18]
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
        lea rdi, [ar_L_str_25]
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
        lea rdi, [ar_L_str_22]
        jmp ar_LBB11_9
ar_LBB11_17:
        lea rdi, [ar_L_str_21]
        jmp ar_LBB11_9
ar_LBB11_13:
        lea rdi, [ar_L_str_20]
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
        jb ar_LBB11_37
        cmp edx, 32
        jne ar_LBB11_25
ar_LBB11_37:
        mov cl, byte[r15 + 1]
        inc r15
        inc rax
        jmp ar_LBB11_23
ar_LBB11_25:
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
        lea rdi, [ar_L_str_23]
ar_LBB11_34:
        mov rsi, rbx
        call error
        jmp ar_LBB11_56
ar_LBB11_50:
        lea rdi, [ar_L_str_24]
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
        mov r14, rdi
        xor r15d, r15d
        cmp byte[rdi], 47
        je ar_LBB15_11
        mov r13, rsi
        cmp byte[absolute_path.cwd], 0
        jne ar_LBB15_4
        lea rdi, [absolute_path.cwd]
        mov esi, 4096
        mov rbx, rdx
        call ar_getcwd
        mov rdx, rbx
        test rax, rax
        js ar_LBB15_3
ar_LBB15_4:
        mov rbx, rdx
        test r13, r13
        lea r12, [absolute_path.cwd]
        cmovne r12, r13
        je ar_LBB15_6
        mov rdi, r13
        call base
        mov r15, rax
        sub r15d, r13d
        jmp ar_LBB15_7
ar_LBB15_6:
        lea rdi, [absolute_path.cwd]
        call length
        mov r15d, eax
ar_LBB15_7:
        test r15d, r15d
        mov rdi, rbx
        je ar_LBB15_8
        lea eax, [r15 - 1]
        cmp byte[r12 + rax], 47
        cmove r15d, eax
        jmp ar_LBB15_10
ar_LBB15_8:
        xor r15d, r15d
ar_LBB15_10:
        mov rsi, r12
        mov edx, r15d
        call copy
        mov rdx, rbx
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
        mov ebx, r15d
        test eax, eax
        je ar_LBB15_32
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
        jmp ar_LBB15_28
ar_LBB15_20:
        cmp r12d, 2
        jne ar_LBB15_28
        cmp al, 46
        jne ar_LBB15_28
        cmp byte[r14 + 1], 46
        jne ar_LBB15_28
        test r15d, r15d
        je ar_LBB15_3
        dec rbx
ar_LBB15_25:
        mov rcx, rbx
        add rbx, -1
        setb al
        dec r15d
        cmp byte[rdx + rcx], 47
        je ar_LBB15_31
        test al, al
        jne ar_LBB15_25
        jmp ar_LBB15_31
ar_LBB15_28:
        inc r15d
        lea rax, [r15 + r12]
        xor r13d, r13d
        cmp eax, 4095
        ja ar_LBB15_33
        mov qword[rbp - 48], rax
        mov qword[rbp - 56], rdx
        mov rdi, r14
        mov esi, r12d
        call safe_name
        test eax, eax
        je ar_LBB15_33
        mov r13, qword[rbp - 56]
        mov byte[r13 + rbx], 47
        mov edi, r15d
        add rdi, r13
        mov rsi, r14
        mov edx, r12d
        call copy
        mov rdx, r13
        mov r15, qword[rbp - 48]
ar_LBB15_31:
        add r14, r12
        jmp ar_LBB15_11
ar_LBB15_32:
        mov byte[rdx + rbx], 0
        xor r13d, r13d
        cmp byte[rdx], 0
        setne r13b
ar_LBB15_33:
        mov eax, r13d
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ar_LBB15_3:
        xor r13d, r13d
        jmp ar_LBB15_33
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
        lea rdi, [ar_L_str_64]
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
        lea rdi, [ar_L_str_63]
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
        cmp r13, r12
        jae ar_LBB21_2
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
same_output:
        test rdi, rdi
        sete cl
        test rsi, rsi
        sete dl
        xor eax, eax
        or dl, cl
        jne ar_LBB22_2
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov rbx, rsi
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
        pop rbx
        pop r14
        pop rbp
ar_LBB22_2:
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
ar_LBB23_1:
        mov r15, rcx
        mov r12d, dword[response_count]
        cmp rcx, r12
        jae ar_LBB23_3
        mov rsi, qword[r14]
        mov rdi, rbx
        call same_path
        lea rcx, [r15 + 1]
        add r14, 8
        test eax, eax
        je ar_LBB23_1
ar_LBB23_3:
        xor eax, eax
        cmp r15, r12
        setb al
        pop rbx
        pop r12
        pop r14
        pop r15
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
        jne ar_LBB24_2
        mov edx, r12d
        push 6
        pop rdi
        mov rsi, r15
        xor ecx, ecx
        call ar_mutate
        test rax, rax
        je ar_LBB24_3
ar_LBB24_2:
        xor eax, eax
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
ar_LBB24_3:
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
        lea rdi, [ar_L_str_16]
        call print
        add rsp, 8
        pop rbx
        pop rbp
        ret
prepend_batch:
        push rbp
        mov rbp, rsp
        call reverse_members
        mov edi, dword[count]
        pop rbp
        jmp reverse_members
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
        jne ar_LBB28_3
        lea rdi, [ar_L_str_58]
        xor esi, esi
        jmp ar_LBB28_2
ar_LBB28_3:
        mov r14d, edx
        mov rbx, rdi
        mov rdi, rsi
        mov esi, edx
        call retain
        test rax, rax
        je ar_LBB28_4
        mov edi, dword[count]
        lea ecx, [rdi + 1]
        mov dword[count], ecx
        mov rsi, rbx
        mov rdx, rax
        mov ecx, r14d
        call mri_set
        xor eax, eax
        jmp ar_LBB28_6
ar_LBB28_4:
        lea rdi, [ar_L_str_59]
        mov rsi, rbx
ar_LBB28_2:
        call error
        push 1
        pop rax
ar_LBB28_6:
        pop rbx
        pop r14
        pop rbp
        ret
release:
        push rbp
        mov rbp, rsp
        test rdi, rdi
        je ar_LBB29_1
        mov rsi, rdi
        push 49
        pop rdi
        xor edx, edx
        xor ecx, ecx
        pop rbp
        jmp process_call
ar_LBB29_1:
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
        cmp esi, eax
        jbe ar_LBB30_1
        mov eax, dword[count]
        imul rax, rax, 48
        xor r15d, r15d
        lea rcx, [members]
        xor edx, edx
        mov esi, r14d
ar_LBB30_3:
        cmp rax, rdx
        je ar_LBB30_6
        mov edi, dword[rdx + rcx + 16]
        mov r8d, 67108864
        sub r8d, esi
        cmp edi, r8d
        ja ar_LBB30_12
        add esi, edi
        add rdx, 48
        jmp ar_LBB30_3
ar_LBB30_1:
        mov r12, qword[storage]
        jmp ar_LBB30_11
ar_LBB30_6:
        mov qword[rbp - 56], r9
        mov edi, 67108864
        call sparse
        xor r15d, r15d
        test rax, rax
        je ar_LBB30_12
        mov r12, rax
        mov dword[rbp - 44], r14d
        and dword[used], 0
        lea r14, [members+16]
        xor ebx, ebx
ar_LBB30_8:
        mov eax, dword[count]
        cmp rbx, rax
        jae ar_LBB30_10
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
        jmp ar_LBB30_8
ar_LBB30_10:
        mov rdi, qword[storage]
        call release
        mov qword[storage], r12
        mov ebx, dword[used]
        mov r14d, dword[rbp - 44]
        mov r9, qword[rbp - 56]
ar_LBB30_11:
        mov r15d, ebx
        add r15, r12
        mov rdi, r15
        mov rsi, r9
        mov edx, r14d
        call copy
        add ebx, r14d
        mov dword[used], ebx
ar_LBB30_12:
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
        mov ebx, ecx
        mov r14, rdx
        mov eax, edi
        imul rax, rax, 48
        lea rcx, [members]
        lea r13, [rcx + rax]
        mov r12, qword[rax + rcx]
        cmp rsi, r12
        je ar_LBB31_2
        mov r15, rsi
        mov rdi, rsi
        call length
        lea edx, [rax + 1]
        mov rdi, r12
        mov rsi, r15
        call copy
ar_LBB31_2:
        mov qword[r13 + 8], r14
        mov dword[r13 + 16], ebx
        and dword[r13 + 28], 0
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
        jne ar_LBB32_3
        mov rsi, rbx
        jmp ar_LBB32_2
ar_LBB32_3:
        call base
        mov r14, rax
        mov rdi, rbx
        call base
        mov rdi, r14
        mov rsi, rax
ar_LBB32_2:
        pop rbx
        pop r14
        pop rbp
        jmp same
finish_write:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        test edi, edi
        je ar_LBB33_3
        push 8
        pop rdi
        xor esi, esi
        xor edx, edx
        xor ecx, ecx
        call ar_mutate
        test rax, rax
        je ar_LBB33_2
ar_LBB33_3:
        xor ebx, ebx
        push 9
        pop rdi
        xor esi, esi
        xor edx, edx
        xor ecx, ecx
        call ar_mutate
        jmp ar_LBB33_4
ar_LBB33_2:
        push 1
        pop rbx
ar_LBB33_4:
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
ar_LBB34_1:
        test ebx, ebx
        je ar_LBB34_2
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
        je ar_LBB34_1
        jmp ar_LBB34_4
ar_LBB34_2:
        push 1
        pop rax
        mov r12d, eax
ar_LBB34_4:
        mov eax, r12d
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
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
ar_LBB36_1:
        cmp r15d, r14d
        je ar_LBB36_2
        mov edi, r14d
        mov esi, ebx
        call exchange
        inc r14d
        dec ebx
        jmp ar_LBB36_1
ar_LBB36_2:
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
        align 16
ar_LCPI37_0:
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
        jb ar_LBB37_156
        mov rbx, r9
        mov r15d, esi
        mov r12, rdi
        mov qword[rbp - 240], rcx
        mov qword[rbp - 232], r8
        mov qword[rbp - 184], rdx
        movsd xmm0, qword[ar_LCPI37_0]
        movaps dqword[rbp - 160], xmm0
        lea rsi, [thin_magic]
        push 8
        pop r14
        mov edx, r14d
        call equal
        mov dword[rbp - 144], eax
        test eax, eax
        jne ar_LBB37_3
        lea rsi, [magic]
        push 8
        pop rdx
        mov rdi, r12
        call equal
        test eax, eax
        je ar_LBB37_155
ar_LBB37_3:
        mov qword[rbp - 208], rbx
        lea rax, [r12 + 2]
        mov qword[rbp - 224], rax
        lea rax, [r12 + 60]
        mov qword[rbp - 216], rax
        mov qword[rbp - 104], 0
        mov dword[rbp - 92], 0
        mov esi, r14d
        mov qword[rbp - 112], 0
        mov qword[rbp - 56], 0
        mov dword[rbp - 60], 0
        mov dword[rbp - 120], r15d
        mov qword[rbp - 168], r12
ar_LBB37_4:
        mov r14d, r15d
        sub r14d, esi
        jbe ar_LBB37_109
        mov qword[rbp - 80], rsi
        cmp r14d, 60
        jb ar_LBB37_155
        mov ecx, dword[rbp - 80]
        mov rax, qword[rbp - 168]
        mov qword[rbp - 88], rcx
        lea r15, [rax + rcx]
        cmp byte[r15 + 58], 96
        jne ar_LBB37_155
        cmp byte[r15 + 59], 10
        jne ar_LBB37_155
        lea rdi, [r15 + 16]
        push 12
        pop rsi
        push 10
        pop rdx
        xor ecx, ecx
        call numeric
        test eax, eax
        je ar_LBB37_155
        lea rdi, [r15 + 28]
        push 6
        pop rsi
        push 10
        pop rdx
        xor ecx, ecx
        call numeric
        test eax, eax
        je ar_LBB37_155
        lea rdi, [r15 + 34]
        push 6
        pop rsi
        push 10
        pop rdx
        xor ecx, ecx
        call numeric
        test eax, eax
        je ar_LBB37_155
        lea rdi, [r15 + 40]
        push 8
        pop rdx
        mov esi, edx
        xor ecx, ecx
        call numeric
        test eax, eax
        je ar_LBB37_155
        lea rdi, [r15 + 48]
        push 10
        pop rdx
        mov esi, edx
        lea rcx, [rbp - 68]
        call numeric
        test eax, eax
        je ar_LBB37_155
        mov esi, dword[rbp - 144]
        test esi, esi
        je ar_LBB37_17
        cmp byte[r15], 47
        jne ar_LBB37_17
        mov al, byte[r15 + 1]
        add al, -48
        cmp al, 9
        ja ar_LBB37_17
        lea r9, [r15 + 60]
        mov r8b, 1
        jmp ar_LBB37_21
ar_LBB37_17:
        mov eax, dword[rbp - 68]
        mov ecx, eax
        and ecx, 1
        lea edx, [rcx + rax]
        add r14d, -60
        cmp edx, r14d
        ja ar_LBB37_155
        lea r9, [r15 + 60]
        test ecx, ecx
        je ar_LBB37_20
        cmp byte[r9 + rax], 10
        jne ar_LBB37_155
ar_LBB37_20:
        xor r8d, r8d
ar_LBB37_21:
        lea rcx, [r15 + 59]
        push 14
        pop rax
        push 16
        pop r14
ar_LBB37_22:
        mov rbx, r14
        sub r14, 1
        jb ar_LBB37_155
        mov r12d, eax
        mov eax, r14d
        mov r13b, byte[r15 + rax]
        lea eax, [r12 - 1]
        cmp r13b, 32
        je ar_LBB37_22
        mov qword[rbp - 200], rcx
        mov dword[rbp - 44], esi
        cmp rbx, 1
        jne ar_LBB37_26
        cmp byte[r15], 47
        je ar_LBB37_27
ar_LBB37_26:
        mov dword[rbp - 64], r8d
        mov rdi, r15
        mov esi, ebx
        lea rdx, [ar_L_str_68]
        mov qword[rbp - 128], r9
        call ar_label
        mov r9, qword[rbp - 128]
        mov r8d, dword[rbp - 64]
        test eax, eax
        je ar_LBB37_29
ar_LBB37_27:
        cmp dword[rbp - 80], 8
        jne ar_LBB37_155
        xor eax, eax
        cmp rbx, 1
        setne al
        mov dword[rbp - 152], eax
        mov r14d, dword[rbp - 68]
        mov eax, r14d
        mov qword[rbp - 104], rax
        mov rsi, qword[rbp - 80]
ar_LBB37_108:
        mov eax, r14d
        and eax, 1
        add eax, r14d
        add eax, 60
        test r8b, r8b
        push 60
        pop rcx
        cmovne eax, ecx
        add esi, eax
        mov qword[rbp - 56], r9
        mov r15d, dword[rbp - 120]
        jmp ar_LBB37_4
ar_LBB37_29:
        cmp rbx, 2
        jne ar_LBB37_52
        cmp byte[r15], 47
        jne ar_LBB37_52
        cmp byte[r15 + 1], 47
        jne ar_LBB37_52
        cmp qword[rbp - 112], 0
        mov edx, dword[rbp - 44]
        jne ar_LBB37_155
        cmp dword[rbp - 60], 0
        jne ar_LBB37_155
        cmp dword[rbp - 160], 0
        jne ar_LBB37_155
        mov r14d, dword[rbp - 68]
        lea r12d, [r14 - 1]
        add r15, 60
        mov rcx, qword[rbp - 88]
        add rcx, qword[rbp - 216]
        mov dword[rbp - 60], 0
        xor eax, eax
        mov qword[rbp - 88], rcx
ar_LBB37_36:
        cmp eax, r14d
        mov rsi, qword[rbp - 80]
        jae ar_LBB37_37
        cmp eax, r12d
        jne ar_LBB37_40
        cmp byte[r15 + r12], 10
        je ar_LBB37_37
ar_LBB37_40:
        mov ebx, eax
        lea rax, [rcx + rbx]
        xor r13d, r13d
ar_LBB37_41:
        lea rcx, [rbx + r13]
        cmp rcx, r14
        jae ar_LBB37_155
        cmp byte[rax + r13], 10
        je ar_LBB37_44
        inc r13
        jmp ar_LBB37_41
ar_LBB37_44:
        lea eax, [rbx + r13]
        cmp r14d, eax
        jbe ar_LBB37_155
        test r13d, r13d
        je ar_LBB37_155
        lea eax, [rbx + r13]
        mov ecx, 4294967295
        add eax, ecx
        cmp byte[r15 + rax], 47
        jne ar_LBB37_155
        lea rdi, [r15 + rbx]
        lea rsi, [r13 - 1]
        test edx, edx
        je ar_LBB37_49
        call valid_ref
        jmp ar_LBB37_50
ar_LBB37_49:
        call safe_name
ar_LBB37_50:
        test eax, eax
        mov r8d, dword[rbp - 64]
        mov r9, qword[rbp - 128]
        mov edx, dword[rbp - 44]
        je ar_LBB37_155
        lea eax, [rbx + r13]
        inc eax
        mov rcx, qword[rbp - 88]
        jmp ar_LBB37_36
ar_LBB37_52:
        cmp dword[rbp - 44], 0
        setne al
        and dword[rbp - 176], 0
        and dword[rbp - 172], 0
        mov ecx, r8d
        xor cl, 1
        test al, cl
        jne ar_LBB37_155
        mov al, byte[r15]
        cmp rbx, 3
        jb ar_LBB37_70
        cmp al, 35
        jne ar_LBB37_70
        cmp byte[r15 + 1], 49
        jne ar_LBB37_91
        cmp byte[r15 + 2], 47
        jne ar_LBB37_91
        cmp qword[rbp - 112], 0
        jne ar_LBB37_155
        mov r13d, eax
        cmp qword[rbp - 56], 0
        je ar_LBB37_60
        cmp dword[rbp - 160], 0
        je ar_LBB37_155
ar_LBB37_60:
        lea rdi, [r15 + 3]
        lea esi, [rbx - 3]
        push 10
        pop rdx
        lea rcx, [rbp - 176]
        call numeric
        mov rdx, qword[rbp - 200]
        mov rdi, qword[rbp - 128]
        mov r8d, dword[rbp - 64]
        test eax, eax
        je ar_LBB37_155
        mov r12d, dword[rbp - 176]
        test r12d, r12d
        je ar_LBB37_155
        cmp r12d, 262
        ja ar_LBB37_155
        mov eax, dword[rbp - 68]
        cmp r12d, eax
        ja ar_LBB37_155
        mov rcx, r12
ar_LBB37_65:
        mov rbx, rcx
        sub rcx, 1
        jb ar_LBB37_66
        cmp byte[rdx + rbx], 0
        je ar_LBB37_65
        jmp ar_LBB37_68
ar_LBB37_70:
        cmp al, 47
        jne ar_LBB37_91
        mov r13d, eax
        mov eax, ebx
        mov rdi, qword[rbp - 88]
        add rdi, qword[rbp - 224]
        push 1
        pop r14
ar_LBB37_72:
        cmp r14, rax
        jae ar_LBB37_80
        cmp byte[rdi - 1], 58
        je ar_LBB37_75
        inc r14
        dec r12d
        inc rdi
        jmp ar_LBB37_72
ar_LBB37_91:
        and dword[rbp - 156], 0
        mov dword[rbp - 44], 0
        cmp r13b, 47
        jne ar_LBB37_93
        mov r13d, eax
        xor r12d, r12d
        mov ebx, r14d
        jmp ar_LBB37_96
ar_LBB37_93:
        mov r13d, eax
        mov rax, qword[rbp - 56]
        or rax, qword[rbp - 112]
        jne ar_LBB37_95
        mov dword[rbp - 160], 1
ar_LBB37_95:
        xor r12d, r12d
ar_LBB37_96:
        mov rdi, r15
        jmp ar_LBB37_97
ar_LBB37_80:
        mov dword[rbp - 44], 0
        cmp dword[rbp - 160], 0
        jne ar_LBB37_155
        jmp ar_LBB37_81
ar_LBB37_75:
        test r8b, r8b
        je ar_LBB37_155
        mov esi, r12d
        push 10
        pop rdx
        lea rcx, [rbp - 172]
        call numeric
        test eax, eax
        je ar_LBB37_155
        mov eax, dword[rbp - 172]
        mov dword[rbp - 44], eax
        test eax, eax
        je ar_LBB37_155
        cmp dword[rbp - 160], 0
        jne ar_LBB37_155
        mov ebx, r14d
ar_LBB37_81:
        lea rdi, [r15 + 1]
        dec ebx
        mov esi, ebx
        push 10
        pop rdx
        lea rcx, [rbp - 188]
        call numeric
        test eax, eax
        je ar_LBB37_155
        mov eax, dword[rbp - 188]
        cmp eax, dword[rbp - 92]
        jae ar_LBB37_155
        test eax, eax
        je ar_LBB37_85
        lea ecx, [rax - 1]
        mov rdx, qword[rbp - 112]
        cmp byte[rdx + rcx], 10
        jne ar_LBB37_155
ar_LBB37_85:
        mov r8, qword[rbp - 112]
        lea rdi, [r8 + rax]
        xor ecx, ecx
        xor ebx, ebx
        mov esi, dword[rbp - 92]
ar_LBB37_86:
        cmp eax, esi
        jae ar_LBB37_89
        mov edx, eax
        cmp byte[r8 + rdx], 10
        je ar_LBB37_89
        inc rbx
        dec rcx
        inc eax
        jmp ar_LBB37_86
ar_LBB37_89:
        cmp rbx, 1
        push 1
        pop rax
        cmovae rbx, rax
        test rcx, rcx
        mov r8d, dword[rbp - 64]
        je ar_LBB37_155
        mov eax, 4294967295
        imul rbx, rax
        sub rbx, rcx
        xor r12d, r12d
        jmp ar_LBB37_97
ar_LBB37_66:
        xor ebx, ebx
ar_LBB37_68:
        mov dword[rbp - 44], 0
        mov dword[rbp - 160], 1
        mov rdx, qword[rbp - 80]
        lea ecx, [r12 + rdx]
        add ecx, 60
        add eax, edx
        add eax, 60
        or eax, ecx
        test al, 7
        je ar_LBB37_97
        and dword[rbp - 156], 0
ar_LBB37_97:
        mov esi, ebx
        mov r14, rdi
        test r8b, r8b
        je ar_LBB37_99
        call valid_ref
        jmp ar_LBB37_100
ar_LBB37_99:
        call safe_name
ar_LBB37_100:
        mov rcx, r14
        test eax, eax
        je ar_LBB37_155
        mov eax, r12d
        mov qword[rbp - 88], rax
        cmp r13b, 47
        je ar_LBB37_105
        mov rdi, rcx
        mov esi, ebx
        lea rdx, [rbp - 160]
        mov r14, rcx
        call bsd_index
        mov rcx, r14
        test eax, eax
        je ar_LBB37_105
        cmp dword[rbp - 80], 8
        jne ar_LBB37_155
        mov rax, qword[rbp - 88]
        add rax, r15
        add rax, 60
        mov qword[rbp - 56], rax
        mov eax, dword[rbp - 68]
        mov ecx, eax
        and ecx, 1
        lea esi, [rax + rcx]
        add esi, 68
        sub eax, r12d
        mov qword[rbp - 104], rax
        mov r15d, dword[rbp - 120]
        jmp ar_LBB37_4
ar_LBB37_105:
        cmp dword[rbp - 60], 4096
        je ar_LBB37_155
        mov r14d, dword[rbp - 60]
        mov r13d, r14d
        mov qword[rbp - 128], r12
        mov r12, r13
        shl r12, 8
        add r12, qword[rbp - 240]
        mov rdi, r12
        mov rsi, rcx
        mov edx, ebx
        call copy
        mov r8d, dword[rbp - 64]
        mov eax, ebx
        mov byte[rax + r12], 0
        imul rax, r13, 48
        inc r14d
        mov dword[rbp - 60], r14d
        mov rdx, qword[rbp - 184]
        mov qword[rdx + rax], r12
        and dword[rdx + rax + 28], 0
        mov ecx, dword[rbp - 44]
        mov dword[rdx + rax + 32], ecx
        and qword[rdx + rax + 40], 0
        mov rsi, qword[rbp - 80]
        mov dword[rdx + rax + 20], esi
        mov rcx, qword[rbp - 88]
        add rcx, r15
        add rcx, 60
        mov qword[rdx + rax + 8], rcx
        mov r14d, dword[rbp - 68]
        mov ecx, r14d
        sub ecx, dword[rbp - 128]
        mov dword[rdx + rax + 16], ecx
ar_LBB37_107:
        mov r9, qword[rbp - 56]
        jmp ar_LBB37_108
ar_LBB37_37:
        mov dword[rbp - 92], r14d
        mov qword[rbp - 112], r9
        jmp ar_LBB37_107
ar_LBB37_155:
        xor r14d, r14d
ar_LBB37_156:
        mov eax, r14d
        add rsp, 200
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ar_LBB37_109:
        mov eax, dword[rbp - 60]
        mov rcx, qword[rbp - 232]
        mov dword[rcx], eax
        cmp qword[rbp - 56], 0
        je ar_LBB37_153
        mov r13d, dword[rbp - 152]
        xor eax, eax
        test r13d, r13d
        setne al
        lea r15d, [4*rax + 4]
        xor r14d, r14d
        mov rax, qword[rbp - 104]
        mov ebx, eax
        sub ebx, r15d
        jb ar_LBB37_156
        mov r12d, dword[rbp - 160]
        mov rdi, qword[rbp - 56]
        mov esi, r15d
        mov edx, r12d
        call ar_word
        mov esi, eax
        test r12d, r12d
        je ar_LBB37_140
        lea r12d, [r15 + r15]
        mov rdx, qword[rbp - 104]
        sub edx, r12d
        jb ar_LBB37_156
        sub edx, esi
        jb ar_LBB37_156
        lea eax, [r12 - 1]
        test esi, eax
        jne ar_LBB37_156
        mov edi, r15d
        add rdi, qword[rbp - 56]
        mov r8d, esi
        test r13d, r13d
        je ar_LBB37_118
        cmp dword[rdi + r8 + 4], 0
        je ar_LBB37_118
        push -1
        pop r9
        jmp ar_LBB37_119
ar_LBB37_140:
        cmp r13d, 1
        push 3
        pop rcx
        sbb ecx, 0
        shr ebx, cl
        cmp esi, ebx
        ja ar_LBB37_156
        mov r12d, esi
        shl r12d, cl
        add r12d, r15d
        mov edx, r15d
        add rdx, qword[rbp - 56]
        mov rax, qword[rbp - 104]
        mov r13d, eax
        xor edi, edi
        mov dword[rbp - 80], esi
        mov qword[rbp - 88], rdx
        mov dword[rbp - 168], ecx
ar_LBB37_142:
        mov ebx, r12d
        cmp edi, esi
        je ar_LBB37_150
        mov dword[rbp - 120], edi
        shl edi, cl
        add rdi, rdx
        xor r14d, r14d
        mov esi, r15d
        xor edx, edx
        call ar_word
        mov rdi, qword[rbp - 184]
        mov esi, dword[rbp - 60]
        mov edx, eax
        call find_header
        test rax, rax
        je ar_LBB37_156
        cmp r12d, dword[rbp - 104]
        jae ar_LBB37_156
        mov rax, qword[rbp - 56]
        cmp byte[rax + rbx], 0
        mov esi, dword[rbp - 80]
        mov ecx, dword[rbp - 168]
        je ar_LBB37_156
ar_LBB37_146:
        cmp r13, rbx
        je ar_LBB37_156
        mov rax, qword[rbp - 56]
        cmp byte[rax + rbx], 0
        je ar_LBB37_149
        inc rbx
        jmp ar_LBB37_146
ar_LBB37_149:
        inc ebx
        mov edi, dword[rbp - 120]
        inc edi
        mov r12d, ebx
        mov rax, qword[rbp - 104]
        mov rdx, qword[rbp - 88]
        jmp ar_LBB37_142
ar_LBB37_118:
        mov r9d, dword[rdi + r8]
ar_LBB37_119:
        mov eax, edx
        sub eax, r9d
        setb cl
        cmp eax, 8
        setae al
        or al, cl
        jne ar_LBB37_156
        mov eax, r12d
        mov rcx, qword[rbp - 56]
        add rcx, rax
        mov rbx, rcx
        add r8, rcx
        test r9d, r9d
        je ar_LBB37_122
        lea eax, [r9 - 1]
        cmp byte[r8 + rax], 0
        jne ar_LBB37_156
ar_LBB37_122:
        mov qword[rbp - 168], rdi
        mov dword[rbp - 80], esi
        mov qword[rbp - 56], r9
        mov eax, r9d
        mov ecx, edx
ar_LBB37_123:
        cmp rax, rcx
        jae ar_LBB37_124
        cmp byte[r8 + rax], 0
        lea rax, [rax + 1]
        je ar_LBB37_123
        jmp ar_LBB37_156
ar_LBB37_150:
        cmp r12d, eax
        jne ar_LBB37_151
ar_LBB37_153:
        push 1
        pop r14
        mov rcx, qword[rbp - 208]
        test rcx, rcx
        je ar_LBB37_156
        mov eax, dword[rbp - 144]
        mov dword[rcx + 16], eax
        movaps xmm0, dqword[rbp - 160]
        movups dqword[rcx], xmm0
        jmp ar_LBB37_156
ar_LBB37_124:
        mov qword[rbp - 120], r8
        xor r15d, r15d
        mov eax, dword[rbp - 80]
ar_LBB37_125:
        cmp r15d, eax
        jae ar_LBB37_153
        mov ecx, r15d
        test r13d, r13d
        mov rdx, qword[rbp - 168]
        mov rdi, qword[rbp - 56]
        je ar_LBB37_132
        cmp dword[rdx + rcx + 4], 0
        push -1
        pop rax
        mov rsi, qword[rbp - 120]
        jne ar_LBB37_129
        mov eax, dword[rdx + rcx]
ar_LBB37_129:
        cmp dword[rbx + rcx + 4], 0
        je ar_LBB37_133
        push -1
        pop rdx
        jmp ar_LBB37_135
ar_LBB37_132:
        mov eax, dword[rdx + rcx]
        add rcx, rbx
        mov rsi, qword[rbp - 120]
        jmp ar_LBB37_134
ar_LBB37_133:
        add rcx, rbx
ar_LBB37_134:
        mov edx, dword[rcx]
ar_LBB37_135:
        xor r14d, r14d
        cmp eax, edi
        jae ar_LBB37_156
        mov ecx, eax
        cmp byte[rsi + rcx], 0
        je ar_LBB37_156
        test eax, eax
        je ar_LBB37_139
        dec eax
        cmp byte[rsi + rax], 0
        jne ar_LBB37_156
ar_LBB37_139:
        mov rdi, qword[rbp - 184]
        mov esi, dword[rbp - 60]
        call find_header
        add r15d, r12d
        test rax, rax
        mov eax, dword[rbp - 80]
        jne ar_LBB37_125
        jmp ar_LBB37_156
ar_LBB37_151:
        mov ecx, r12d
        inc ecx
        xor r14d, r14d
        cmp ecx, dword[rbp - 104]
        jne ar_LBB37_156
        mov rax, qword[rbp - 56]
        cmp byte[rax + rbx], 0
        jne ar_LBB37_156
        jmp ar_LBB37_153
equal:
        push rbp
        mov rbp, rsp
        mov ecx, edx
        xor edx, edx
        push 1
        pop rax
ar_LBB38_1:
        cmp ecx, edx
        je ar_LBB38_4
        mov r8b, byte[rdi + rdx]
        cmp r8b, byte[rsi + rdx]
        lea rdx, [rdx + 1]
        je ar_LBB38_1
        xor eax, eax
ar_LBB38_4:
        pop rbp
        ret
find_header:
        push rbp
        mov rbp, rsp
        xor eax, eax
        mov ecx, esi
ar_LBB39_1:
        cmp eax, ecx
        jae ar_LBB39_5
        lea r8d, [rax + rcx]
        shr r8d, 1
        imul r9, r8, 48
        cmp dword[rdi + r9 + 20], edx
        jb ar_LBB39_3
        mov ecx, r8d
        jmp ar_LBB39_1
ar_LBB39_3:
        inc r8d
        mov eax, r8d
        jmp ar_LBB39_1
ar_LBB39_5:
        cmp eax, esi
        jae ar_LBB39_6
        mov eax, eax
        imul rcx, rax, 48
        lea rsi, [rdi + rcx]
        xor eax, eax
        cmp dword[rdi + rcx + 20], edx
        cmove rax, rsi
        jmp ar_LBB39_8
ar_LBB39_6:
        xor eax, eax
ar_LBB39_8:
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
        jne ar_LBB40_3
        mov edi, 67108864
        call sparse
        mov rbx, rax
        mov qword[thin_store], rax
        test rax, rax
        je ar_LBB40_2
ar_LBB40_3:
        mov r12d, dword[thin_used]
        mov eax, 67108864
        sub eax, r12d
        cmp r14d, eax
        jbe ar_LBB40_4
ar_LBB40_2:
        xor ebx, ebx
        jmp ar_LBB40_5
ar_LBB40_4:
        add rbx, r12
        mov rdi, rbx
        mov rsi, r15
        mov edx, r14d
        call copy
        add r14d, r12d
        mov dword[thin_used], r14d
ar_LBB40_5:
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
ar_LBB41_1:
        cmp rsi, r9
        je ar_LBB41_6
        movzx r10d, byte[rdi + r9]
        add r10d, -48
        cmp r10d, edx
        jae ar_LBB41_7
        mov r11, r8
        imul r11, rax
        inc r9
        mov r8d, r10d
        add r8, r11
        test rcx, rcx
        je ar_LBB41_1
        cmp r8, 67108864
        jbe ar_LBB41_1
        xor eax, eax
        jmp ar_LBB41_13
ar_LBB41_6:
        mov r9d, esi
ar_LBB41_7:
        test rcx, rcx
        setne dl
        test r9d, r9d
        sete r10b
        xor eax, eax
        test dl, r10b
        jne ar_LBB41_13
        mov edx, r9d
ar_LBB41_9:
        cmp rdx, rsi
        jae ar_LBB41_11
        cmp byte[rdi + rdx], 32
        lea rdx, [rdx + 1]
        je ar_LBB41_9
        jmp ar_LBB41_13
ar_LBB41_11:
        push 1
        pop rax
        test rcx, rcx
        je ar_LBB41_13
        mov dword[rcx], r8d
ar_LBB41_13:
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
        cmp ebx, eax
        jne ar_LBB42_1
        mov rdi, r15
        mov rsi, r14
        mov edx, ebx
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        jmp equal
ar_LBB42_1:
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
        lea rbx, [ar_L_str_71]
ar_LBB43_1:
        cmp r12d, 2
        je ar_LBB43_7
        xor r13d, r13d
ar_LBB43_3:
        cmp r13d, 2
        je ar_LBB43_9
        test r13d, r13d
        lea rax, [ar_L_str_69]
        lea rcx, [ar_L_str_70]
        cmove rax, rcx
        mov rdx, rbx
        lea rcx, [ar_L_str_72]
        cmove rdx, rcx
        test r12d, r12d
        cmovne rdx, rax
        mov rdi, r15
        mov esi, r14d
        call ar_label
        test eax, eax
        jne ar_LBB43_5
        inc r13d
        jmp ar_LBB43_3
ar_LBB43_9:
        inc r12d
        jmp ar_LBB43_1
ar_LBB43_5:
        cmp qword[rbp - 48], 0
        je ar_LBB43_7
        mov rax, qword[rbp - 48]
        mov dword[rax], 1
        mov dword[rax + 8], r12d
        mov dword[rax + 12], r13d
ar_LBB43_7:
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
ar_word:
        push rbp
        mov rbp, rsp
        cmp esi, 8
        jne ar_LBB44_3
        xor eax, eax
        test edx, edx
        setne al
        cmp dword[rdi + 4*rax], 0
        je ar_LBB44_3
        push -1
        pop rax
        jmp ar_LBB44_6
ar_LBB44_3:
        test edx, edx
        je ar_LBB44_5
        mov eax, dword[rdi]
        jmp ar_LBB44_6
ar_LBB44_5:
        mov eax, esi
        mov eax, dword[rdi + rax - 4]
        bswap eax
ar_LBB44_6:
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
        je ar_LBB45_9
        mov r14d, ecx
        mov r12d, esi
        mov qword[rbp - 56], r13
        imul r15, r13, 48
        mov qword[rbp - 48], rax
        imul rax, rax, 48
        mov qword[rbp - 72], rax
        xor r13d, r13d
ar_LBB45_2:
        cmp r15, r13
        je ar_LBB45_3
        cmp r12b, 109
        jne ar_LBB45_6
        cmp qword[rbp - 72], r13
        je ar_LBB45_15
ar_LBB45_6:
        lea rax, [members]
        mov rdi, qword[r13 + rax]
        mov rsi, qword[rbp - 64]
        call matches
        test eax, eax
        jne ar_LBB45_7
ar_LBB45_15:
        inc r14d
        add r13, 48
        jmp ar_LBB45_2
ar_LBB45_3:
        mov r13, qword[rbp - 56]
        jmp ar_LBB45_8
ar_LBB45_7:
        mov r13d, r14d
ar_LBB45_8:
        mov rax, qword[rbp - 48]
ar_LBB45_9:
        cmp ebx, r13d
        sbb r13d, 0
        cmp ebx, r13d
        je ar_LBB45_14
        imul rsi, rax, 48
        lea r14, [members]
        add rsi, r14
        lea rdi, [rbp - 120]
        push 48
        pop r15
        mov edx, r15d
        call copy
ar_LBB45_11:
        cmp ebx, r13d
        je ar_LBB45_13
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
        jmp ar_LBB45_11
ar_LBB45_13:
        mov eax, r13d
        imul rax, rax, 48
        add r14, rax
        lea rsi, [rbp - 120]
        push 48
        pop rdx
        mov rdi, r14
        call copy
ar_LBB45_14:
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
        je ar_LBB46_17
        test r14, r14
        je ar_LBB46_2
        lea r15, [new_ref.parent]
        xor ebx, ebx
        mov rdi, r14
        xor esi, esi
        mov rdx, r15
        call absolute_path
        test eax, eax
        jne ar_LBB46_4
        jmp ar_LBB46_17
ar_LBB46_2:
        xor r15d, r15d
ar_LBB46_4:
        lea rdx, [new_ref.file]
        mov rdi, r12
        mov rsi, r15
        call absolute_path
        test eax, eax
        je ar_LBB46_5
        lea r15, [new_ref.dest]
        lea r14, [new_ref.file]
        mov rdi, r15
        mov rsi, r14
        call folded
        xor ebx, ebx
        test eax, eax
        jne ar_LBB46_17
        cmp byte[r12], 47
        je ar_LBB46_15
        push 1
        pop r13
        push 2
        pop rax
        lea r14, [new_ref.file]
ar_LBB46_9:
        lea edx, [rax - 1]
        mov cl, byte[rdx + r14]
        test cl, cl
        je ar_LBB46_11
        cmp cl, byte[rdx + r15]
        jne ar_LBB46_11
        cmp cl, 47
        cmove r13d, eax
        inc eax
        jmp ar_LBB46_9
ar_LBB46_11:
        xor ebx, ebx
        mov r12d, r13d
ar_LBB46_12:
        mov eax, r12d
        movzx eax, byte[rax + r15]
        cmp eax, 47
        je ar_LBB46_18
        test eax, eax
        je ar_LBB46_14
        jmp ar_LBB46_20
ar_LBB46_18:
        cmp ebx, 252
        ja ar_LBB46_5
        mov eax, ebx
        lea rdi, [rax + rbp]
        add rdi, -304
        lea rsi, [ar_L_str_75]
        push 3
        pop rdx
        call copy
        add ebx, 3
ar_LBB46_20:
        inc r12d
        jmp ar_LBB46_12
ar_LBB46_14:
        mov eax, r13d
        add r14, rax
ar_LBB46_15:
        mov rdi, r14
        call length
        lea r15d, [rax + rbx]
        cmp r15d, 255
        jbe ar_LBB46_16
ar_LBB46_5:
        xor ebx, ebx
ar_LBB46_17:
        mov rax, rbx
        add rsp, 264
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ar_LBB46_16:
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
        jmp ar_LBB46_17
add_ref:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 40
        test rdi, rdi
        je ar_LBB47_1
        mov r14d, r9d
        mov r13d, edx
        mov r15, rdi
        mov qword[rbp - 72], rcx
        mov dword[rbp - 44], r8d
        mov r12, rdi
        test edx, edx
        je ar_LBB47_7
        mov rbx, rsi
        mov rdi, rsi
        call length
        lea esi, [rax + 1]
        mov rdi, rbx
        call thin_keep
        mov r12, rax
        test rax, rax
        je ar_LBB47_6
ar_LBB47_7:
        cmp r14b, 113
        jne ar_LBB47_9
        push -1
        pop rbx
        jmp ar_LBB47_10
ar_LBB47_1:
        lea rdi, [ar_L_str_76]
        jmp ar_LBB47_2
ar_LBB47_9:
        push 1
        pop rsi
        mov rdi, r12
        call locate
        mov ebx, eax
ar_LBB47_10:
        test ebx, ebx
        sets cl
        mov eax, dword[count]
        cmp eax, 4096
        sete dl
        and dl, cl
        cmp dl, 1
        jne ar_LBB47_12
        lea rdi, [ar_L_str_58]
ar_LBB47_2:
        xor esi, esi
        jmp ar_LBB47_3
ar_LBB47_12:
        mov qword[rbp - 64], r12
        mov dword[rbp - 52], r14d
        mov ecx, ebx
        test ebx, ebx
        jns ar_LBB47_14
        mov ecx, eax
        inc ecx
        mov dword[count], ecx
        mov ecx, eax
ar_LBB47_14:
        mov dword[rbp - 48], ecx
        mov eax, ecx
        imul r12, rax, 48
        lea r14, [members]
        mov rdi, qword[rbp - 72]
        mov esi, dword[rbp - 44]
        call thin_keep
        mov qword[r12 + r14 + 8], rax
        test rax, rax
        je ar_LBB47_6
        mov rdx, qword[rbp + 16]
        add r14, r12
        xor r12d, r12d
        test r13d, r13d
        mov rax, qword[rbp - 64]
        mov qword[r14], rax
        cmove r15, r12
        mov qword[r14 + 40], r15
        mov dword[r14 + 32], r13d
        mov eax, dword[rbp - 44]
        mov dword[r14 + 16], eax
        mov dword[r14 + 28], 1
        test rdx, rdx
        je ar_LBB47_17
        mov ecx, dword[rbp + 24]
        movsx esi, byte[rbp - 52]
        mov edi, dword[rbp - 48]
        call reposition
ar_LBB47_17:
        cmp dword[verbose], 0
        je ar_LBB47_19
        test ebx, ebx
        push 97
        pop rax
        push 114
        pop rdi
        cmovs edi, eax
        mov rsi, qword[rbp - 64]
        call action
        jmp ar_LBB47_19
ar_LBB47_6:
        lea rdi, [ar_L_str_77]
        mov rsi, r15
ar_LBB47_3:
        call error
        push 1
        pop r12
ar_LBB47_19:
        mov eax, r12d
        add rsp, 40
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
        je ar_LBB48_175
        xor r13d, r13d
        cmp r14d, 20
        jb ar_LBB48_237
        mov qword[rbp - 112], r12
        movzx r12d, word[rbx]
        test r12w, r12w
        je ar_LBB48_3
        cmp word[rbx + 16], 0
        jne ar_LBB48_237
        movzx eax, word[rbx + 2]
        movzx ecx, word[rbx + 18]
        test cx, 8194
        setne cl
        cmp ax, -256
        setae dl
        or dl, cl
        jne ar_LBB48_237
        push 20
        pop r9
        lea rcx, [rbx + 12]
        lea rsi, [rbx + 8]
        movzx r8d, ax
        push 18
        pop r10
        mov dword[rbp - 56], 65534
ar_LBB48_42:
        test r8d, r8d
        je ar_LBB48_237
        mov eax, r14d
        sub eax, r9d
        xor r13d, r13d
        push 40
        pop rdi
        xor edx, edx
        div edi
        cmp r8d, eax
        ja ar_LBB48_237
        mov eax, dword[rsi]
        mov esi, dword[rcx]
        mov qword[rbp - 72], rax
        test rax, rax
        jne ar_LBB48_46
        test esi, esi
        jne ar_LBB48_237
ar_LBB48_46:
        imul ecx, r8d, 40
        add ecx, r9d
        mov rdx, qword[rbp - 72]
        test rdx, rdx
        je ar_LBB48_47
        lea eax, [r14 - 4]
        xor r13d, r13d
        cmp edx, eax
        ja ar_LBB48_237
        mov dword[rbp - 92], ecx
        cmp edx, ecx
        jb ar_LBB48_237
        mov ecx, r14d
        mov rdi, qword[rbp - 72]
        sub ecx, edi
        lea eax, [rcx - 4]
        xor r13d, r13d
        xor edx, edx
        div r10d
        cmp esi, eax
        ja ar_LBB48_237
        lea rdx, [rbx + rdi]
        mov eax, esi
        imul eax, r10d
        mov edi, dword[rax + rdx]
        cmp edi, 4
        jb ar_LBB48_237
        sub ecx, eax
        cmp edi, ecx
        ja ar_LBB48_237
        add rdx, rax
        cmp edi, 4
        mov qword[rbp - 160], rdx
        jne ar_LBB48_55
        push 4
        pop rax
        mov qword[rbp - 144], rax
        jmp ar_LBB48_56
ar_LBB48_175:
        mov qword[rbp - 112], r12
        push 1
        pop r12
        mov rax, 282584257676671
        mov qword[rbp - 168], rax
        cmp r14d, 4
        jb ar_LBB48_176
        lea rsi, [rbp - 168]
        push 4
        pop rdx
        mov rdi, rbx
        call equal
        test eax, eax
        je ar_LBB48_176
        xor r13d, r13d
        cmp r14d, 64
        jb ar_LBB48_237
        lea rsi, [rbp - 168]
        push 7
        pop rdx
        mov rdi, rbx
        call equal
        test eax, eax
        je ar_LBB48_237
        cmp word[rbx + 16], 1
        jne ar_LBB48_237
        cmp word[rbx + 18], 62
        jne ar_LBB48_237
        cmp dword[rbx + 20], 1
        jne ar_LBB48_237
        cmp word[rbx + 52], 64
        jne ar_LBB48_237
        cmp word[rbx + 58], 64
        jne ar_LBB48_237
        movzx esi, word[rbx + 60]
        test rsi, rsi
        je ar_LBB48_237
        movzx edi, word[rbx + 62]
        cmp di, si
        jae ar_LBB48_237
        mov rdx, qword[rbx + 40]
        cmp rdx, 64
        setb al
        cmp r14, rdx
        setb cl
        or cl, al
        jne ar_LBB48_237
        mov eax, r14d
        sub eax, edx
        shr eax, 6
        cmp eax, esi
        jb ar_LBB48_237
        mov qword[rbp - 56], rdx
        cmp dword[rbx + rdx + 4], 0
        jne ar_LBB48_237
        add qword[rbp - 56], rbx
        xor r13d, r13d
        test rdi, rdi
        je ar_LBB48_191
        mov eax, edi
        shl eax, 6
        mov rcx, qword[rbp - 56]
        cmp dword[rcx + rax + 4], 3
        mov rax, rdi
        jne ar_LBB48_237
        jmp ar_LBB48_193
ar_LBB48_176:
        mov r13d, r12d
ar_LBB48_237:
        mov eax, r13d
        add rsp, 136
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ar_LBB48_3:
        cmp word[rbx + 6], -31132
        jne ar_LBB48_237
        movzx eax, word[rbx + 4]
        test ax, ax
        je ar_LBB48_5
        cmp r14d, 56
        setb cl
        cmp ax, 1
        sete al
        or al, cl
        jne ar_LBB48_237
        lea rdi, [rbx + 12]
        lea rsi, [coff_exports.big_uuid]
        push 16
        pop rdx
        call equal
        test eax, eax
        je ar_LBB48_237
        cmp dword[rbx + 28], 0
        jne ar_LBB48_237
        cmp dword[rbx + 32], 0
        jne ar_LBB48_237
        cmp dword[rbx + 36], 0
        jne ar_LBB48_237
        cmp dword[rbx + 40], 0
        jne ar_LBB48_237
        mov r8d, dword[rbx + 44]
        lea rsi, [rbx + 48]
        lea rcx, [rbx + 52]
        push 56
        pop r9
        push 20
        pop r10
        push -2
        pop rax
        mov dword[rbp - 56], eax
        jmp ar_LBB48_42
ar_LBB48_5:
        mov eax, dword[rbx + 12]
        lea ecx, [r14 - 20]
        cmp eax, ecx
        ja ar_LBB48_237
        add rax, 20
        cmp r14d, eax
        jbe ar_LBB48_12
        test r14b, 7
        jne ar_LBB48_237
        mov ecx, r14d
        sub ecx, eax
        cmp ecx, 7
        ja ar_LBB48_237
        mov rcx, rax
ar_LBB48_10:
        cmp r14, rcx
        je ar_LBB48_12
        cmp byte[rbx + rcx], 10
        lea rcx, [rcx + 1]
        je ar_LBB48_10
        jmp ar_LBB48_237
ar_LBB48_12:
        movzx edx, word[rbx + 18]
        cmp edx, 20
        setae cl
        mov r12d, edx
        and r12d, 3
        cmp r12d, 3
        sete sil
        or sil, cl
        jne ar_LBB48_237
        cmp dx, 3
        ja ar_LBB48_15
        cmp word[rbx + 16], 0
        je ar_LBB48_237
ar_LBB48_15:
        and edx, 28
        xor ecx, ecx
        cmp edx, 16
        sete cl
        or ecx, 2
        mov esi, eax
        xor r14d, r14d
        push 20
        pop rdi
        xor edx, edx
ar_LBB48_16:
        cmp edx, ecx
        je ar_LBB48_17
        mov r9d, edi
        cmp edi, eax
        mov r8d, eax
        cmova r8d, edi
ar_LBB48_24:
        cmp r9, rsi
        jae ar_LBB48_28
        cmp byte[rbx + r9], 0
        je ar_LBB48_27
        inc r9
        jmp ar_LBB48_24
ar_LBB48_27:
        mov r8d, r9d
ar_LBB48_28:
        mov r9d, r8d
        sub r9d, edi
        je ar_LBB48_29
        cmp r8d, eax
        je ar_LBB48_29
        test edx, edx
        cmove r14d, r9d
        inc r8d
        inc edx
        mov edi, r8d
        jmp ar_LBB48_16
ar_LBB48_47:
        mov dword[rbp - 92], ecx
        mov qword[rbp - 144], 0
        mov qword[rbp - 160], 0
ar_LBB48_56:
        mov rax, qword[coff_marks]
        test rax, rax
        mov dword[rbp - 96], r8d
        mov dword[rbp - 116], r9d
        mov dword[rbp - 76], r10d
        jne ar_LBB48_58
        mov edi, 12116878
        mov r13, rsi
        call sparse
        mov rsi, r13
        mov qword[coff_marks], rax
        test rax, rax
        je ar_LBB48_236
ar_LBB48_58:
        lea edi, [r14 + 7]
        shr edi, 3
        xor ecx, ecx
        mov edx, dword[rbp - 92]
ar_LBB48_59:
        cmp rdi, rcx
        je ar_LBB48_60
        mov byte[rax + rcx], 0
        inc rcx
        jmp ar_LBB48_59
ar_LBB48_60:
        mov qword[rbp - 48], rax
        mov qword[rbp - 136], rsi
        xor r13d, r13d
        mov edi, r14d
        xor esi, esi
        call claim
        test eax, eax
        je ar_LBB48_237
        mov rax, qword[rbp - 136]
        mov edx, eax
        imul edx, dword[rbp - 76]
        add edx, dword[rbp - 144]
        mov edi, r14d
        mov rsi, qword[rbp - 72]
        call claim
        mov r11d, dword[rbp - 76]
        test eax, eax
        mov r10, qword[rbp - 48]
        mov r8d, dword[rbp - 96]
        mov ecx, dword[rbp - 116]
        je ar_LBB48_237
        mov rdi, qword[rbp - 72]
        add rdi, rbx
        mov eax, r11d
        mov qword[rbp - 128], rax
        xor esi, esi
        mov qword[rbp - 72], rdi
ar_LBB48_63:
        mov rax, qword[rbp - 136]
        mov edx, eax
        sub edx, esi
        jbe ar_LBB48_64
        mov eax, esi
        imul eax, r11d
        add rax, rdi
        mov ecx, r8d
        test r12w, r12w
        je ar_LBB48_73
        movzx r8d, word[rax + 12]
        jmp ar_LBB48_75
ar_LBB48_73:
        mov r8d, dword[rax + 12]
ar_LBB48_75:
        mov dword[rbp - 64], r8d
        mov r9, qword[rbp - 128]
        movzx r8d, byte[rax + r9 - 1]
        xor r13d, r13d
        mov qword[rbp - 88], r8
        cmp edx, r8d
        jbe ar_LBB48_237
        mov qword[rbp - 104], rsi
        mov esi, dword[rbp - 64]
        cmp esi, ecx
        seta dl
        cmp esi, dword[rbp - 56]
        setb sil
        test dl, sil
        jne ar_LBB48_237
        movzx esi, byte[rax + r9 - 2]
        mov ecx, dword[rax + 8]
        mov dword[rbp - 152], ecx
        mov r8, qword[rbp - 104]
        mov edi, r8d
        mov byte[r10 + rdi + 8388608], 1
        inc r8d
        xor r9d, r9d
ar_LBB48_78:
        cmp qword[rbp - 88], r9
        je ar_LBB48_79
        lea r10d, [r8 + r9]
        mov r11, qword[rbp - 48]
        mov byte[r11 + r10 + 8388608], 0
        mov r10, qword[rbp - 48]
        inc r9
        jmp ar_LBB48_78
ar_LBB48_79:
        mov r8d, dword[rax]
        mov rdx, rax
        test r8d, r8d
        mov r11d, dword[rbp - 76]
        jne ar_LBB48_83
        mov r8d, dword[rax + 4]
        cmp r8, 4
        jb ar_LBB48_237
        cmp r8d, dword[rbp - 144]
        jae ar_LBB48_237
        mov r9, qword[rbp - 160]
        lea rdx, [r9 + r8]
        mov r8b, byte[r9 + r8]
ar_LBB48_83:
        test r8b, r8b
        mov ecx, dword[rbp - 116]
        je ar_LBB48_237
        cmp esi, 105
        jne ar_LBB48_91
        cmp dword[rbp - 64], 0
        jne ar_LBB48_91
        cmp dword[rbp - 152], 0
        jne ar_LBB48_91
        cmp dword[rbp - 88], 1
        mov r8d, dword[rbp - 96]
        jne ar_LBB48_237
        mov rsi, qword[rbp - 136]
        mov r9, qword[rbp - 128]
        cmp dword[rax + r9], esi
        jae ar_LBB48_237
        mov esi, dword[rax + r9 + 4]
        add esi, -5
        cmp esi, -4
        jb ar_LBB48_237
        mov byte[r10 + rdi + 8388608], 2
ar_LBB48_103:
        mov esi, dword[rbp - 64]
        or dword[rbp - 152], esi
        setne dil
        cmp esi, dword[rbp - 56]
        je ar_LBB48_114
        test dil, dil
        je ar_LBB48_114
        cmp rdx, rax
        je ar_LBB48_106
        mov rdi, rdx
        mov r13, rdx
        call length
        mov rdx, r13
        jmp ar_LBB48_112
ar_LBB48_91:
        cmp esi, 3
        mov r8d, dword[rbp - 96]
        jne ar_LBB48_100
        cmp dword[rbp - 64], 0
        je ar_LBB48_100
        cmp dword[rbp - 64], r8d
        ja ar_LBB48_114
        cmp byte[rbp - 88], 1
        jne ar_LBB48_114
        mov rdx, qword[rbp - 128]
        cmp byte[rax + rdx + 14], 5
        jne ar_LBB48_114
        mov rdx, qword[rbp - 128]
        movzx edx, word[rax + rdx + 12]
        test r12w, r12w
        jne ar_LBB48_98
        mov rsi, qword[rbp - 128]
        movzx eax, word[rax + rsi + 16]
        shl eax, 16
        or eax, edx
        mov edx, eax
ar_LBB48_98:
        lea eax, [rdx - 1]
        cmp eax, r8d
        jae ar_LBB48_237
        cmp edx, dword[rbp - 64]
        je ar_LBB48_237
        jmp ar_LBB48_114
ar_LBB48_100:
        cmp esi, 2
        je ar_LBB48_103
        cmp esi, 127
        je ar_LBB48_103
        cmp esi, 105
        je ar_LBB48_103
        jmp ar_LBB48_114
ar_LBB48_106:
        xor ecx, ecx
ar_LBB48_107:
        cmp rcx, 8
        je ar_LBB48_108
        cmp byte[rdx + rcx], 0
        je ar_LBB48_113
        inc rcx
        jmp ar_LBB48_107
ar_LBB48_108:
        push 8
        pop rax
ar_LBB48_112:
        mov ecx, eax
ar_LBB48_113:
        xor r13d, r13d
        mov rdi, qword[rbp - 112]
        mov rsi, r15
        xor r8d, r8d
        call add_symbol
        test eax, eax
        mov r10, qword[rbp - 48]
        mov r8d, dword[rbp - 96]
        mov ecx, dword[rbp - 116]
        mov r11d, dword[rbp - 76]
        je ar_LBB48_237
ar_LBB48_114:
        mov rsi, qword[rbp - 104]
        mov rax, qword[rbp - 88]
        add esi, eax
        inc esi
        mov rdi, qword[rbp - 72]
        jmp ar_LBB48_63
ar_LBB48_17:
        mov edx, ecx
        jmp ar_LBB48_18
ar_LBB48_29:
        mov edi, r8d
ar_LBB48_18:
        xor r13d, r13d
        cmp edx, ecx
        jb ar_LBB48_237
        cmp edi, eax
        jne ar_LBB48_237
        add rbx, 20
        push 1
        pop r8
        mov rdi, qword[rbp - 112]
        mov rsi, r15
        mov rdx, rbx
        mov ecx, r14d
        call add_symbol
        test eax, eax
        je ar_LBB48_237
        push 1
        pop rax
        mov r13d, eax
        cmp r12d, 1
        je ar_LBB48_237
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
ar_LBB48_55:
        mov qword[rbp - 144], rdi
        lea eax, [rdi - 1]
        cmp byte[rdx + rax], 0
        jne ar_LBB48_237
        jmp ar_LBB48_56
ar_LBB48_64:
        mov r9d, ecx
        xor eax, eax
ar_LBB48_65:
        cmp rax, qword[rbp - 136]
        je ar_LBB48_117
        cmp byte[r10 + rax + 8388608], 2
        jne ar_LBB48_116
        mov ecx, eax
        mov edx, eax
ar_LBB48_68:
        mov edx, edx
        movzx esi, byte[r10 + rdx + 8388608]
        cmp esi, 2
        jne ar_LBB48_69
        mov byte[r10 + rdx + 8388608], 3
        inc edx
        imul edx, r11d
        mov edx, dword[rdi + rdx]
        jmp ar_LBB48_68
ar_LBB48_69:
        cmp esi, 1
        jne ar_LBB48_236
ar_LBB48_70:
        mov ecx, ecx
        cmp byte[r10 + rcx + 8388608], 3
        jne ar_LBB48_116
        mov byte[r10 + rcx + 8388608], 1
        inc ecx
        imul ecx, r11d
        mov ecx, dword[rdi + rcx]
        jmp ar_LBB48_70
ar_LBB48_116:
        inc rax
        jmp ar_LBB48_65
ar_LBB48_117:
        lea eax, [r14 - 10]
        mov dword[rbp - 76], eax
        mov ecx, r9d
        add rcx, rbx
        mov eax, r8d
        mov qword[rbp - 104], rax
        lea rax, [rbx + 4]
        mov qword[rbp - 152], rax
        mov qword[rbp - 64], 0
        mov qword[rbp - 56], rcx
        mov qword[rbp - 112], rcx
ar_LBB48_118:
        mov rax, qword[rbp - 64]
        cmp rax, qword[rbp - 104]
        je ar_LBB48_119
        imul rcx, qword[rbp - 64], 40
        mov rax, qword[rbp - 56]
        mov qword[rbp - 72], rcx
        mov al, byte[rax + rcx]
        test al, al
        je ar_LBB48_120
        mov rcx, qword[rbp - 56]
        mov rdx, qword[rbp - 72]
        mov r15d, dword[rcx + rdx + 36]
        mov ecx, r15d
        and ecx, 15728640
        cmp ecx, 15728640
        je ar_LBB48_120
        mov rcx, qword[rbp - 56]
        mov rdx, qword[rbp - 72]
        mov esi, dword[rcx + rdx + 16]
        mov dword[rbp - 88], esi
        mov esi, dword[rcx + rdx + 20]
        cmp al, 47
        jne ar_LBB48_132
        xor eax, eax
        push 1
        pop rcx
ar_LBB48_125:
        cmp rcx, 8
        je ar_LBB48_129
        mov rdx, qword[rbp - 112]
        movzx edx, byte[rdx + rcx]
        test edx, edx
        je ar_LBB48_129
        lea edi, [rdx - 58]
        cmp dil, -10
        jb ar_LBB48_120
        imul eax, eax, 10
        add eax, edx
        add eax, -48
        inc rcx
        jmp ar_LBB48_125
ar_LBB48_129:
        cmp eax, 4
        jb ar_LBB48_120
        cmp eax, dword[rbp - 144]
        jae ar_LBB48_120
        mov eax, eax
        mov rcx, qword[rbp - 160]
        cmp byte[rcx + rax], 0
        je ar_LBB48_120
ar_LBB48_132:
        test esi, esi
        setne al
        test r15b, r15b
        setns cl
        or cl, al
        mov eax, r15d
        cmp cl, 1
        jne ar_LBB48_135
        mov edi, r14d
        mov edx, dword[rbp - 88]
        call claim
        test eax, eax
        je ar_LBB48_120
        mov rax, qword[rbp - 56]
        mov rcx, qword[rbp - 72]
        mov eax, dword[rax + rcx + 36]
ar_LBB48_135:
        mov rcx, qword[rbp - 56]
        mov rdx, qword[rbp - 72]
        mov esi, dword[rcx + rdx + 24]
        movzx r13d, word[rcx + rdx + 32]
        bt eax, 24
        jb ar_LBB48_136
        mov r12d, esi
        test r13d, r13d
        jne ar_LBB48_144
        xor r13d, r13d
        mov r12d, esi
        jmp ar_LBB48_150
ar_LBB48_136:
        cmp r13d, 65535
        jne ar_LBB48_120
        cmp esi, dword[rbp - 76]
        ja ar_LBB48_120
        cmp esi, dword[rbp - 92]
        jb ar_LBB48_120
        cmp esi, r14d
        ja ar_LBB48_120
        mov r13d, dword[rbx + rsi]
        cmp r13d, 65536
        jb ar_LBB48_120
        cmp dword[rbx + rsi + 4], 0
        jne ar_LBB48_120
        cmp word[rbx + rsi + 8], 0
        jne ar_LBB48_120
        dec r13d
        lea r12d, [rsi + 10]
ar_LBB48_144:
        cmp r12d, dword[rbp - 92]
        jb ar_LBB48_120
        cmp r14d, r12d
        jb ar_LBB48_120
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
        ja ar_LBB48_120
        or dl, cl
        je ar_LBB48_120
ar_LBB48_150:
        shr r15d, 24
        and r15d, 1
        add r15d, r13d
        imul edx, r15d, 10
        mov edi, r14d
        call claim
        test eax, eax
        je ar_LBB48_120
        mov eax, r12d
        add rax, rbx
        mov ecx, r13d
        imul rcx, rcx, 10
        xor edx, edx
ar_LBB48_152:
        cmp rcx, rdx
        je ar_LBB48_167
        mov r9d, edx
        and r9d, -2
        movzx r8d, word[rax + r9 + 8]
        test r8d, r8d
        je ar_LBB48_166
        mov edi, dword[rax + r9]
        mov esi, dword[rax + r9 + 4]
        push 8
        pop r10
        cmp r8d, 1
        je ar_LBB48_161
        cmp r8d, 10
        je ar_LBB48_160
        cmp r8d, 15
        jne ar_LBB48_159
        test rdx, rdx
        je ar_LBB48_120
        cmp word[rax + r9 - 2], 14
        jne ar_LBB48_120
        jmp ar_LBB48_166
ar_LBB48_160:
        push 2
        pop r10
        jmp ar_LBB48_161
ar_LBB48_159:
        xor r9d, r9d
        cmp r8w, 12
        setne r9b
        lea r10d, [r9 + 2*r9]
        inc r10d
ar_LBB48_161:
        cmp r8w, 16
        ja ar_LBB48_120
        cmp esi, dword[rbp - 136]
        jae ar_LBB48_120
        mov r8d, dword[rbp - 88]
        sub r8d, edi
        setb dil
        mov r9, qword[rbp - 48]
        cmp byte[r9 + rsi + 8388608], 0
        je ar_LBB48_120
        test dil, dil
        jne ar_LBB48_120
        cmp r10d, r8d
        ja ar_LBB48_120
ar_LBB48_166:
        add rdx, 10
        jmp ar_LBB48_152
ar_LBB48_167:
        mov rax, qword[rbp - 56]
        mov rcx, qword[rbp - 72]
        movzx r12d, word[rax + rcx + 34]
        mov r15d, dword[rax + rcx + 28]
        imul edx, r12d, 6
        mov edi, r14d
        mov esi, r15d
        call claim
        test eax, eax
        je ar_LBB48_120
        add r15, qword[rbp - 152]
        imul rax, r12, 6
        xor ecx, ecx
ar_LBB48_169:
        cmp rax, rcx
        je ar_LBB48_174
        cmp word[r15 + rcx], 0
        jne ar_LBB48_173
        mov edx, dword[r15 + rcx - 4]
        cmp edx, dword[rbp - 136]
        jae ar_LBB48_120
        mov rsi, qword[rbp - 48]
        cmp byte[rsi + rdx + 8388608], 0
        je ar_LBB48_120
ar_LBB48_173:
        add rcx, 6
        jmp ar_LBB48_169
ar_LBB48_174:
        inc qword[rbp - 64]
        add qword[rbp - 112], 40
        jmp ar_LBB48_118
ar_LBB48_191:
        xor eax, eax
ar_LBB48_193:
        shl eax, 6
        mov rcx, qword[rbp - 56]
        add rax, rcx
        add rax, 32
        mov qword[rbp - 104], rax
        push 1
        pop rax
        mov qword[rbp - 64], 0
        push 24
        pop r11
ar_LBB48_194:
        cmp rax, rsi
        jae ar_LBB48_224
        mov qword[rbp - 72], rax
        shl rax, 6
        mov rcx, qword[rbp - 56]
        lea rdx, [rcx + rax]
        mov qword[rbp - 48], rdx
        mov eax, dword[rcx + rax + 4]
        cmp eax, 8
        je ar_LBB48_198
        xor r13d, r13d
        mov rcx, r14
        mov rdx, qword[rbp - 48]
        sub rcx, qword[rdx + 24]
        jb ar_LBB48_237
        mov rdx, qword[rbp - 48]
        cmp qword[rdx + 32], rcx
        ja ar_LBB48_237
ar_LBB48_198:
        test rdi, rdi
        je ar_LBB48_200
        mov rcx, qword[rbp - 48]
        mov ecx, dword[rcx]
        mov rdx, qword[rbp - 104]
        cmp qword[rdx], rcx
        jbe ar_LBB48_236
ar_LBB48_200:
        cmp eax, 2
        je ar_LBB48_207
        cmp eax, 9
        je ar_LBB48_216
        cmp eax, 4
        je ar_LBB48_216
        cmp eax, 3
        jne ar_LBB48_215
        mov rax, qword[rbp - 48]
        mov rax, qword[rax + 32]
        xor r13d, r13d
        test rax, rax
        je ar_LBB48_237
        mov rcx, qword[rbp - 48]
        mov rcx, qword[rcx + 24]
        cmp byte[rbx + rcx], 0
        jne ar_LBB48_237
        add rcx, rbx
        cmp byte[rcx + rax - 1], 0
        jne ar_LBB48_237
        jmp ar_LBB48_215
ar_LBB48_216:
        xor ecx, ecx
        cmp eax, 4
        sete al
        mov rdx, qword[rbp - 48]
        mov r8d, dword[rdx + 40]
        xor r13d, r13d
        cmp r8d, esi
        jae ar_LBB48_237
        shl r8, 6
        mov rdx, qword[rbp - 56]
        cmp dword[rdx + r8 + 4], 2
        jne ar_LBB48_237
        mov rdx, qword[rbp - 48]
        cmp dword[rdx + 44], esi
        jae ar_LBB48_237
        mov cl, al
        lea ecx, [8*rcx + 16]
        mov rax, qword[rbp - 48]
        mov r9, qword[rax + 56]
        mov qword[rbp - 88], rcx
        mov eax, ecx
        cmp r9, rax
        jne ar_LBB48_237
        mov rax, qword[rbp - 48]
        mov rcx, qword[rax + 32]
        xor r13d, r13d
        mov rax, rcx
        xor edx, edx
        div r9
        test rdx, rdx
        jne ar_LBB48_237
        mov rax, qword[rbp - 56]
        add r8, rax
        add r8, 32
        xor edx, edx
ar_LBB48_222:
        mov r9d, edx
        cmp rcx, r9
        jbe ar_LBB48_215
        mov rax, qword[rbp - 48]
        mov rax, qword[rax + 24]
        add rax, rbx
        mov r10d, dword[r9 + rax + 12]
        mov rax, qword[r8]
        xor r13d, r13d
        xor edx, edx
        div r11
        mov rdx, qword[rbp - 88]
        add edx, r9d
        cmp rax, r10
        ja ar_LBB48_222
        jmp ar_LBB48_237
ar_LBB48_207:
        xor r13d, r13d
        cmp qword[rbp - 64], 0
        jne ar_LBB48_237
        mov rax, qword[rbp - 48]
        mov eax, dword[rax + 40]
        test rax, rax
        je ar_LBB48_237
        cmp eax, esi
        jae ar_LBB48_237
        shl rax, 6
        mov rcx, qword[rbp - 56]
        cmp dword[rcx + rax + 4], 3
        jne ar_LBB48_237
        mov rax, qword[rbp - 48]
        mov rax, qword[rax + 32]
        test rax, rax
        je ar_LBB48_237
        xor r13d, r13d
        xor edx, edx
        push 24
        pop rcx
        div rcx
        test rdx, rdx
        jne ar_LBB48_237
        mov rcx, qword[rbp - 48]
        cmp qword[rcx + 56], 24
        jne ar_LBB48_237
        mov rdx, qword[rbp - 48]
        mov ecx, dword[rdx + 44]
        mov qword[rbp - 64], rdx
        cmp rax, rcx
        jb ar_LBB48_237
ar_LBB48_215:
        mov rax, qword[rbp - 72]
        inc rax
        jmp ar_LBB48_194
ar_LBB48_236:
        xor r13d, r13d
        jmp ar_LBB48_237
ar_LBB48_224:
        mov r13d, r12d
        cmp qword[rbp - 64], 0
        je ar_LBB48_237
        mov rcx, qword[rbp - 64]
        mov eax, dword[rcx + 40]
        shl rax, 6
        add qword[rbp - 56], rax
        mov rax, qword[rcx + 24]
        add rax, rbx
        mov qword[rbp - 48], rax
        push 1
        pop r12
ar_LBB48_226:
        mov r12d, r12d
        mov rax, qword[rbp - 64]
        mov rax, qword[rax + 32]
        xor edx, edx
        push 24
        pop rcx
        div rcx
        mov r14, rax
        cmp rax, r12
        jbe ar_LBB48_235
        imul rcx, r12, 24
        mov rax, qword[rbp - 48]
        mov eax, dword[rax + rcx]
        mov rdx, qword[rbp - 56]
        cmp qword[rdx + 32], rax
        jbe ar_LBB48_235
        mov rdx, qword[rbp - 48]
        add rdx, rcx
        movzx edx, word[rdx + 6]
        cmp dx, word[rbx + 60]
        setb sil
        lea edi, [rdx + 15]
        cmp di, 2
        setb dil
        or dil, sil
        cmp dil, 1
        jne ar_LBB48_235
        test dx, dx
        sete dl
        test rax, rax
        sete sil
        or sil, dl
        jne ar_LBB48_234
        mov rdx, qword[rbp - 48]
        movzx ecx, byte[rdx + rcx + 4]
        mov edx, ecx
        shr edx, 4
        lea esi, [rdx - 3]
        cmp esi, -2
        setb sil
        cmp edx, 10
        setne dl
        test dl, sil
        jne ar_LBB48_234
        and ecx, 15
        add ecx, -3
        cmp ecx, 2
        jb ar_LBB48_234
        mov rcx, qword[rbp - 56]
        mov r13, qword[rcx + 24]
        add r13, rbx
        cmp byte[rax + r13], 0
        je ar_LBB48_234
        add r13, rax
        mov rdi, r13
        call length
        mov rdi, qword[rbp - 112]
        mov rsi, r15
        mov rdx, r13
        mov ecx, eax
        xor r8d, r8d
        call add_symbol
        test eax, eax
        je ar_LBB48_235
ar_LBB48_234:
        inc r12d
        jmp ar_LBB48_226
ar_LBB48_235:
        xor r13d, r13d
        cmp r14, r12
        setbe r13b
        jmp ar_LBB48_237
ar_LBB48_119:
        mov rax, qword[rbp - 104]
        mov qword[rbp - 64], rax
ar_LBB48_120:
        xor r13d, r13d
        mov rax, qword[rbp - 64]
        cmp rax, qword[rbp - 104]
        setae r13b
        jmp ar_LBB48_237
is_coff:
        mov edx, dword[rdi + 16]
        xor eax, eax
        cmp edx, 2
        jb ar_LBB49_6
        push rbp
        mov rbp, rsp
        mov rcx, qword[rdi + 8]
        cmp word[rcx], -31132
        jne ar_LBB49_3
        push 1
        pop rax
        jmp ar_LBB49_5
ar_LBB49_3:
        cmp edx, 4
        jb ar_LBB49_5
        xor eax, eax
        cmp dword[rcx], -65536
        sete al
ar_LBB49_5:
        pop rbp
ar_LBB49_6:
        ret
gnu_long:
        push rbp
        mov rbp, rsp
        cmp esi, 15
        jbe ar_LBB50_1
ar_LBB50_4:
        push 1
        pop rax
        pop rbp
        ret
ar_LBB50_1:
        cmp esi, 2
        jne ar_LBB50_5
        cmp byte[rdi], 35
        jne ar_LBB50_5
        cmp byte[rdi + 1], 49
        je ar_LBB50_4
ar_LBB50_5:
        xor edx, edx
        pop rbp
        jmp bsd_index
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
        lea rsi, [ar_L_str_91]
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
ar_LBB53_1:
        cmp rax, rcx
        jae ar_LBB53_2
        lea edx, [rax + 60]
        mov byte[rbx + rdx], 0
        inc rax
        jmp ar_LBB53_1
ar_LBB53_2:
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
        je ar_LBB54_3
        mov dword[rdi], edx
        cmp esi, 8
        jne ar_LBB54_6
        and dword[rdi + 4], 0
        jmp ar_LBB54_6
ar_LBB54_3:
        cmp esi, 8
        jne ar_LBB54_5
        and dword[rdi], 0
ar_LBB54_5:
        mov eax, esi
        bswap edx
        mov dword[rdi + rax - 4], edx
ar_LBB54_6:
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
ar_LBB55_1:
        cmp rax, 58
        je ar_LBB55_2
        mov byte[r14 + rax], 32
        inc rax
        jmp ar_LBB55_1
ar_LBB55_2:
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
        lea rsi, [ar_L_str_92]
        push 6
        pop rdx
        call copy
        lea rdi, [r14 + 48]
        mov esi, ebx
        call decimal
        mov word[r14 + 58], 2656
        test bl, 1
        je ar_LBB55_4
        add ebx, 60
        mov byte[r14 + rbx], 10
ar_LBB55_4:
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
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
        mov r15, rdx
        mov qword[rbp - 72], rsi
        mov rbx, rdi
        call record_size
        cmp dword[ar_format+8], 0
        setne cl
        xor r13d, r13d
        test r14d, r14d
        je ar_LBB56_9
        mov byte[rbp - 41], cl
        mov qword[rbp - 64], r15
        test r12d, r12d
        mov ecx, r12d
        push 6
        pop r12
        mov dword[rbp - 48], ecx
        cmove r12d, ecx
        lea ecx, [r14 + r12]
        mov qword[rbp - 56], rax
        lea r15d, [rax + rcx]
        inc r15d
        mov rdi, rbx
        call index_bytes
        mov ecx, 67108864
        sub ecx, eax
        cmp r15d, ecx
        ja ar_LBB56_9
        add r12d, r14d
        inc r12d
        mov r13, qword[rbx + 8]
        test r13, r13
        je ar_LBB56_8
        xor eax, eax
        mov cl, byte[rbp - 41]
        mov al, cl
        lea r15d, [4*rax + 4]
        mov eax, dword[rbx]
        mov rcx, qword[rbp - 56]
        imul eax, ecx
        add r13, rax
        cmp dword[ar_format], 0
        je ar_LBB56_5
        mov edx, dword[rbx + 4]
        mov rdi, r13
        mov esi, r15d
        call store_word
        mov rcx, qword[rbp - 56]
ar_LBB56_5:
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
        je ar_LBB56_7
        lea rsi, [add_symbol.prefix]
        push 6
        pop rdx
        mov rdi, r15
        call copy
        add r15, 6
ar_LBB56_7:
        mov rdi, r15
        mov rsi, qword[rbp - 64]
        mov edx, r14d
        call copy
        mov eax, r14d
        mov byte[r15 + rax], 0
ar_LBB56_8:
        inc dword[rbx]
        add dword[rbx + 4], r12d
        push 1
        pop r13
ar_LBB56_9:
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
        je ar_LBB57_3
        sub edi, esi
        setb cl
        cmp edx, edi
        seta dil
        or dil, cl
        je ar_LBB57_4
        xor eax, eax
ar_LBB57_3:
        ret
ar_LBB57_4:
        push rbp
        mov rbp, rsp
        push rbx
        mov r9, qword[coff_marks]
        push 8
        pop r10
        push -1
        pop r11
ar_LBB57_5:
        test edx, edx
        je ar_LBB57_8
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
        jne ar_LBB57_7
        or bl, r8b
        mov byte[r9 + rcx], bl
        add esi, edi
        sub edx, edi
        jmp ar_LBB57_5
ar_LBB57_7:
        xor eax, eax
ar_LBB57_8:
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
        mov dword[rbp - 44], edx
        mov r12d, esi
        mov qword[rbp - 64], rdi
        mov rax, qword[rdi + 8]
        mov qword[rbp - 56], rax
ar_LBB58_1:
        lea r14d, [2*r12 + 1]
        cmp r14d, dword[rbp - 44]
        jae ar_LBB58_7
        lea r15d, [r12 + r12]
        add r15d, 2
        mov rax, qword[rbp - 64]
        mov r13, qword[rax + 16]
        cmp r15d, dword[rbp - 44]
        jae ar_LBB58_5
        mov edi, r14d
        imul edi, ebx
        mov rax, qword[rbp - 56]
        add rdi, rax
        mov esi, r15d
        imul esi, ebx
        add rsi, rax
        mov rdx, r13
        call ranlib_less
        test eax, eax
        je ar_LBB58_5
        mov r14d, r15d
ar_LBB58_5:
        imul r12d, ebx
        mov rax, qword[rbp - 56]
        add r12, rax
        mov r15d, r14d
        imul r15d, ebx
        add r15, rax
        mov rdi, r12
        mov rsi, r15
        mov rdx, r13
        call ranlib_less
        test eax, eax
        je ar_LBB58_7
        mov rdi, r12
        mov rsi, r15
        mov edx, ebx
        call ranlib_swap
        mov r12d, r14d
        jmp ar_LBB58_1
ar_LBB58_7:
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
        mov eax, dword[rdi]
        mov ecx, dword[rsi]
ar_LBB60_1:
        mov sil, byte[rdx + rax]
        mov dil, byte[rdx + rcx]
        test sil, sil
        je ar_LBB60_4
        cmp sil, dil
        jne ar_LBB60_4
        inc rdx
        jmp ar_LBB60_1
ar_LBB60_4:
        xor edx, edx
        cmp eax, ecx
        setb dl
        xor eax, eax
        cmp sil, dil
        setb al
        cmovne edx, eax
        movzx eax, dl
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
        db 102,117,108,108,32,105,110,112,117,116,32,112,97,116,104,115,32,114,101,113,117,105,114,101,32,97,32,116,104,105,110,32,97,114,99,104,105,118,101,0
ar_L_str_14:
        db 99,97,110,110,111,116,32,111,112,101,110,0
ar_L_str_15:
        db 97,114,58,32,99,114,101,97,116,105,110,103,32,0
ar_L_str_16:
        db 13,10,0
ar_L_str_17:
        db 85,115,97,103,101,58,32,97,114,32,91,45,93,111,112,91,97,98,105,78,80,99,115,83,118,68,84,93,32,91,112,111,115,124,99,111,117,110,116,93,32,97,114,99,104,105,118,101,32,91,102,105,108,101,115,46,46,46,93,13,10,32,114,32,114,101,112,108,97,99,101,32,32,113,32,97,112,112,101,110,100,32,32,109,32,109,111,118,101,32,32,100,32,100,101,108,101,116,101,32,32,116,32,108,105,115,116,32,32,120,32,101,120,116,114,97,99,116,32,32,112,32,112,114,105,110,116,13,10,32,114,47,109,58,32,97,32,97,102,116,101,114,32,112,111,115,44,32,98,47,105,32,98,101,102,111,114,101,32,112,111,115,32,32,32,100,47,120,58,32,78,32,105,110,115,116,97,110,99,101,32,99,111,117,110,116,13,10,32,115,32,105,110,100,101,120,32,32,83,32,111,109,105,116,32,105,110,100,101,120,32,32,99,32,113,117,105,101,116,32,99,114,101,97,116,101,32,32,118,32,118,101,114,98,111,115,101,32,32,68,32,100,101,116,101,114,109,105,110,105,115,116,105,99,13,10,32,84,32,111,114,32,45,45,116,104,105,110,58,32,101,120,116,101,114,110,97,108,32,109,101,109,98,101,114,115,32,32,32,80,58,32,109,97,116,99,104,32,102,117,108,108,32,115,116,111,114,101,100,32,112,97,116,104,115,13,10,32,64,102,105,108,101,58,32,114,101,97,100,32,97,114,103,117,109,101,110,116,115,32,102,114,111,109,32,97,32,114,101,115,112,111,110,115,101,32,102,105,108,101,13,10,32,97,114,32,45,77,32,91,115,99,114,105,112,116,93,32,32,32,77,82,73,32,108,105,98,114,97,114,105,97,110,32,99,111,109,109,97,110,100,115,32,102,114,111,109,32,97,32,102,105,108,101,32,111,114,32,115,116,100,105,110,13,10,0
ar_L_str_18:
        db 116,111,111,32,109,97,110,121,32,114,101,115,112,111,110,115,101,32,102,105,108,101,115,0
ar_L_str_19:
        db 114,101,99,117,114,115,105,118,101,32,114,101,115,112,111,110,115,101,32,102,105,108,101,0
ar_L_str_20:
        db 111,117,116,32,111,102,32,109,101,109,111,114,121,0
ar_L_str_21:
        db 117,110,114,101,97,100,97,98,108,101,32,111,114,32,111,118,101,114,115,105,122,101,100,32,114,101,115,112,111,110,115,101,32,102,105,108,101,0
ar_L_str_22:
        db 78,85,76,32,105,110,32,114,101,115,112,111,110,115,101,32,102,105,108,101,0
ar_L_str_23:
        db 100,97,110,103,108,105,110,103,32,114,101,115,112,111,110,115,101,32,101,115,99,97,112,101,0
ar_L_str_24:
        db 105,110,118,97,108,105,100,32,114,101,115,112,111,110,115,101,32,97,114,103,117,109,101,110,116,0
ar_L_str_25:
        db 116,111,111,32,109,97,110,121,32,97,114,103,117,109,101,110,116,115,0
ar_L_str_26:
        db 99,97,110,110,111,116,32,114,101,97,100,32,115,99,114,105,112,116,0
ar_L_str_27:
        db 65,82,32,62,0
ar_L_str_28:
        db 99,111,110,115,111,108,101,32,114,101,97,100,32,102,97,105,108,101,100,0
ar_L_str_29:
        db 8,32,8,0
ar_L_str_30:
        db 105,110,118,97,108,105,100,32,77,82,73,32,99,104,97,114,97,99,116,101,114,0
ar_L_str_31:
        db 77,82,73,32,108,105,110,101,32,116,111,111,32,108,111,110,103,0
ar_L_str_32:
        db 117,110,102,105,110,105,115,104,101,100,32,77,82,73,32,99,111,110,116,105,110,117,97,116,105,111,110,0
ar_L_str_33:
        db 97,114,58,32,77,82,73,32,108,105,110,101,32,0
ar_L_str_34:
        db 32,32,32,62,0
ar_L_str_35:
        db 105,110,118,97,108,105,100,32,77,82,73,32,115,121,110,116,97,120,0
ar_L_str_36:
        db 69,78,68,0
ar_L_str_37:
        db 86,69,82,66,79,83,69,0
ar_L_str_38:
        db 68,73,82,69,67,84,79,82,89,0
ar_L_str_39:
        db 65,68,68,76,73,66,0
ar_L_str_40:
        db 110,111,32,111,112,101,110,32,97,114,99,104,105,118,101,0
mri_left:
        db 40,0
mri_right:
        db 41,0
ar_L_str_41:
        db 67,82,69,65,84,69,0
ar_L_str_42:
        db 79,80,69,78,0
ar_L_str_43:
        db 67,76,69,65,82,0
ar_L_str_44:
        db 83,65,86,69,0
ar_L_str_45:
        db 76,73,83,84,0
ar_L_str_46:
        db 67,117,114,114,101,110,116,32,111,112,101,110,32,97,114,99,104,105,118,101,32,105,115,32,0
ar_L_str_47:
        db 69,88,84,82,65,67,84,0
ar_L_str_48:
        db 110,111,32,115,117,99,104,32,109,101,109,98,101,114,0
ar_L_str_49:
        db 117,110,115,97,102,101,32,101,120,116,114,97,99,116,105,111,110,0
ar_L_str_50:
        db 99,97,110,110,111,116,32,101,120,116,114,97,99,116,0
ar_L_str_51:
        db 82,69,80,76,65,67,69,0
ar_L_str_52:
        db 68,69,76,69,84,69,0
ar_L_str_53:
        db 65,68,68,77,79,68,0
ar_L_str_54:
        db 117,110,115,97,102,101,32,100,105,114,101,99,116,111,114,121,32,111,117,116,112,117,116,0
ar_L_str_55:
        db 105,110,118,97,108,105,100,32,97,114,99,104,105,118,101,0
ar_L_str_56:
        db 119,111,117,108,100,32,111,118,101,114,119,114,105,116,101,32,116,104,105,110,32,109,101,109,98,101,114,0
ar_L_str_57:
        db 99,97,110,110,111,116,32,119,114,105,116,101,32,100,105,114,101,99,116,111,114,121,0
ar_L_str_58:
        db 116,111,111,32,109,97,110,121,32,109,101,109,98,101,114,115,0
ar_L_str_59:
        db 99,97,110,110,111,116,32,115,116,97,103,101,32,109,101,109,98,101,114,0
ar_L_str_60:
        db 119,111,117,108,100,32,114,101,112,108,97,99,101,32,115,99,114,105,112,116,0
ar_L_str_61:
        db 105,110,118,97,108,105,100,32,97,114,99,104,105,118,101,32,110,97,109,101,0
ar_L_str_62:
        db 99,97,110,110,111,116,32,99,114,101,97,116,101,0
ar_L_str_63:
        db 99,111,110,115,111,108,101,32,119,114,105,116,101,32,102,97,105,108,101,100,0
ar_L_str_64:
        db 100,105,114,101,99,116,111,114,121,32,116,111,111,32,108,97,114,103,101,0
ar_L_str_65:
        db 105,110,118,97,108,105,100,32,105,110,112,117,116,32,110,97,109,101,0
ar_L_str_66:
        db 97,114,58,32,0
ar_L_str_67:
        db 58,32,0
magic:
        db 33,60,97,114,99,104,62,10,0
thin_magic:
        db 33,60,116,104,105,110,62,10,0
ar_L_str_68:
        db 47,83,89,77,54,52,47,0
ar_L_str_69:
        db 95,95,46,83,89,77,68,69,70,95,54,52,32,83,79,82,84,69,68,0
ar_L_str_70:
        db 95,95,46,83,89,77,68,69,70,95,54,52,0
ar_L_str_71:
        db 95,95,46,83,89,77,68,69,70,32,83,79,82,84,69,68,0
ar_L_str_72:
        db 95,95,46,83,89,77,68,69,70,0
ar_L_str_73:
        db 105,110,118,97,108,105,100,32,116,104,105,110,32,105,110,112,117,116,0
ar_L_str_74:
        db 105,110,118,97,108,105,100,32,105,110,112,117,116,32,97,114,99,104,105,118,101,0
ar_L_str_75:
        db 46,46,47,0
ar_L_str_76:
        db 105,110,118,97,108,105,100,32,116,104,105,110,32,114,101,102,101,114,101,110,99,101,0
ar_L_str_77:
        db 116,104,105,110,32,105,110,112,117,116,32,116,111,111,32,108,97,114,103,101,0
ar_L_str_78:
        db 119,111,117,108,100,32,114,101,112,108,97,99,101,32,97,114,99,104,105,118,101,0
ar_L_str_79:
        db 119,111,117,108,100,32,114,101,112,108,97,99,101,32,114,101,115,112,111,110,115,101,32,102,105,108,101,0
ar_L_str_80:
        db 105,110,118,97,108,105,100,32,65,77,68,54,52,32,67,79,70,70,32,111,98,106,101,99,116,32,111,114,32,111,118,101,114,115,105,122,101,100,32,105,110,100,101,120,0
ar_L_str_81:
        db 105,110,118,97,108,105,100,32,69,76,70,54,52,32,111,98,106,101,99,116,32,111,114,32,111,118,101,114,115,105,122,101,100,32,105,110,100,101,120,0
ar_L_str_82:
        db 114,101,115,101,114,118,101,100,32,66,83,68,32,109,101,109,98,101,114,32,110,97,109,101,0
ar_L_str_83:
        db 97,114,99,104,105,118,101,32,116,111,111,32,108,97,114,103,101,0
ar_L_str_84:
        db 47,0
ar_L_str_85:
        db 47,47,0
ar_L_str_86:
        db 99,97,110,110,111,116,32,105,110,100,101,120,0
ar_L_str_87:
        db 47,10,0
ar_L_str_88:
        db 1 dup 0
ar_L_str_89:
        db 97,114,99,104,105,118,101,32,108,97,121,111,117,116,32,101,114,114,111,114,0
ar_L_str_90:
        db 99,97,110,110,111,116,32,99,111,109,109,105,116,32,97,114,99,104,105,118,101,0
        align 16
coff_exports.big_uuid:
        db 199,161,186,209,238,186,169,75,175,32,250,246,106,164,220,184
add_symbol.prefix:
        db 95,95,105,109,112,95,0
ar_L_str_91:
        db 35,49,47,0
ar_L_str_92:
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
        rb 20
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
absolute_path.cwd:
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
