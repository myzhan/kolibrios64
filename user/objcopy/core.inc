; Generated native x86-64 assembly.
memcpy:
        push rbp
        mov rbp, rsp
        mov rax, rdi
        xor ecx, ecx
objtool_LBB0_1:
        cmp rdx, rcx
        je objtool_LBB0_2
        mov dil, byte[rsi + rcx]
        mov byte[rax + rcx], dil
        inc rcx
        jmp objtool_LBB0_1
objtool_LBB0_2:
        pop rbp
        ret
memset:
        push rbp
        mov rbp, rsp
        mov rax, rdi
        xor ecx, ecx
objtool_LBB1_1:
        cmp rdx, rcx
        je objtool_LBB1_2
        mov byte[rax + rcx], sil
        inc rcx
        jmp objtool_LBB1_1
objtool_LBB1_2:
        pop rbp
        ret
        align 16
objtool_LCPI2_0:
        dd 4
        dd 0
        dd 0
        dd 1
object_main:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 232
        mov dword[rbp - 56], esi
        xor r13d, r13d
        mov ebx, 0
        test rdi, rdi
        je objtool_LBB2_24
        push -1
        pop rax
        xor ebx, ebx
        lea rcx, [arguments]
        lea rdx, [paths]
        xor esi, esi
objtool_LBB2_2:
        mov r9b, byte[rdi]
        test r9b, r9b
        je objtool_LBB2_23
        lea r8, [rcx + rsi]
objtool_LBB2_4:
        cmp r9b, 9
        je objtool_LBB2_6
        movzx r10d, r9b
        cmp r10d, 32
        jne objtool_LBB2_7
objtool_LBB2_6:
        mov r9b, byte[rdi + 1]
        inc rdi
        jmp objtool_LBB2_4
objtool_LBB2_7:
        test r10d, r10d
        je objtool_LBB2_23
        xor r11d, r11d
        mov r10, rsi
objtool_LBB2_9:
        test r9b, r9b
        je objtool_LBB2_20
        test r11d, r11d
        je objtool_LBB2_12
        cmp r9b, 34
        jne objtool_LBB2_15
        jmp objtool_LBB2_18
objtool_LBB2_12:
        cmp r9b, 34
        je objtool_LBB2_18
        movzx r14d, r9b
        cmp r14d, 9
        je objtool_LBB2_20
        cmp r14d, 32
        je objtool_LBB2_20
objtool_LBB2_15:
        xor r12d, r12d
        mov r15b, 1
        cmp r9b, 32
        jb objtool_LBB2_229
        cmp r10, 4094
        jg objtool_LBB2_229
        mov byte[r10 + rcx], r9b
        inc r10
        jmp objtool_LBB2_19
objtool_LBB2_18:
        xor r11d, 1
objtool_LBB2_19:
        mov r9b, byte[rdi + 1]
        inc rdi
        jmp objtool_LBB2_9
objtool_LBB2_20:
        xor r12d, r12d
        mov r15b, 1
        test r11d, r11d
        jne objtool_LBB2_229
        cmp r10, rsi
        je objtool_LBB2_229
        mov byte[r10 + rcx], 0
        inc r10
        mov qword[rdx + 8*rbx], r8
        inc rbx
        mov rsi, r10
        jmp objtool_LBB2_2
objtool_LBB2_23:
        test ebx, ebx
        js objtool_LBB2_228
objtool_LBB2_24:
        lea rdx, [paths]
        lea rsi, [files]
        xor r12d, r12d
objtool_LBB2_25:
        cmp r13d, ebx
        jge objtool_LBB2_220
        movsxd rax, r13d
        mov r14, qword[rdx + 8*rax]
        test r12d, r12d
        jne objtool_LBB2_30
        cmp byte[r14], 45
        jne objtool_LBB2_30
        mov rdi, r14
        lea rsi, [objtool_L_str_10]
        call same
        test eax, eax
        je objtool_LBB2_32
        push 1
        pop r12
        jmp objtool_LBB2_45
objtool_LBB2_30:
        movsxd rax, dword[file_count]
        lea ecx, [rax + 1]
        mov dword[file_count], ecx
        mov qword[rsi + 8*rax], r14
objtool_LBB2_31:
        inc r13d
        jmp objtool_LBB2_25
objtool_LBB2_32:
        mov rdi, r14
        lea rsi, [objtool_L_str_11]
        call same
        test eax, eax
        jne objtool_LBB2_238
        mov rdi, r14
        lea rsi, [objtool_L_str_12]
        call same
        test eax, eax
        jne objtool_LBB2_238
        mov rdi, r14
        lea rsi, [objtool_L_str_13]
        call same
        mov r15b, 1
        test eax, eax
        jne objtool_LBB2_239
        mov rdi, r14
        lea rsi, [objtool_L_str_14]
        call same
        test eax, eax
        jne objtool_LBB2_239
        mov rdi, r14
        lea rsi, [objtool_L_str_15]
        call same
        test eax, eax
        je objtool_LBB2_38
        mov byte[wildcard], 1
        jmp objtool_LBB2_44
objtool_LBB2_38:
        mov rdi, r14
        lea rsi, [objtool_L_str_16]
        call same
        test eax, eax
        je objtool_LBB2_40
        mov byte[verbose], 1
        jmp objtool_LBB2_44
objtool_LBB2_40:
        mov rdi, r14
        lea rsi, [objtool_L_str_17]
        call same
        test eax, eax
        je objtool_LBB2_42
        mov byte[deterministic], 1
        jmp objtool_LBB2_44
objtool_LBB2_42:
        mov rdi, r14
        lea rsi, [objtool_L_str_18]
        call same
        test eax, eax
        je objtool_LBB2_46
        mov byte[deterministic], 0
objtool_LBB2_44:
        xor r12d, r12d
objtool_LBB2_45:
        lea rdx, [paths]
        lea rsi, [files]
        jmp objtool_LBB2_31
objtool_LBB2_46:
        mov rdi, r14
        lea rsi, [objtool_L_str_19]
        call same
        push 1
        pop rcx
        test eax, eax
        je objtool_LBB2_48
objtool_LBB2_47:
        mov dword[dwo], ecx
        xor r12d, r12d
        mov byte[unused], r12b
        mov byte[debug], r12b
        mov byte[all], r12b
        mov byte[debug_only], r12b
        jmp objtool_LBB2_45
objtool_LBB2_48:
        cmp dword[rbp - 56], 0
        jne objtool_LBB2_50
        mov rdi, r14
        lea rsi, [objtool_L_str_20]
        call same
        push 2
        pop rcx
        test eax, eax
        jne objtool_LBB2_47
objtool_LBB2_50:
        mov rdi, r14
        lea rsi, [objtool_L_str_21]
        call same
        test eax, eax
        je objtool_LBB2_52
        and dword[dwo], 0
        mov byte[debug_only], 1
        xor r12d, r12d
        mov byte[unused], r12b
        mov byte[debug], r12b
        mov byte[all], r12b
        jmp objtool_LBB2_45
objtool_LBB2_52:
        mov rdi, r14
        lea rsi, [objtool_L_str_22]
        call same
        test eax, eax
        je objtool_LBB2_54
        mov byte[all], 1
        jmp objtool_LBB2_58
objtool_LBB2_54:
        mov rdi, r14
        lea rsi, [objtool_L_str_23]
        call same
        test eax, eax
        je objtool_LBB2_56
        mov byte[debug], 1
        jmp objtool_LBB2_58
objtool_LBB2_56:
        mov rdi, r14
        lea rsi, [objtool_L_str_24]
        call same
        test eax, eax
        je objtool_LBB2_59
        mov byte[unused], 1
objtool_LBB2_58:
        mov byte[debug_only], 0
        and dword[dwo], 0
        jmp objtool_LBB2_44
objtool_LBB2_59:
        mov rdi, r14
        lea rsi, [objtool_L_str_25]
        call same
        test eax, eax
        je objtool_LBB2_61
        mov al, 1
        mov byte[keep], al
        mov byte[keep_files], al
        jmp objtool_LBB2_44
objtool_LBB2_61:
        cmp dword[rbp - 56], 0
        je objtool_LBB2_64
objtool_LBB2_62:
        mov rdi, r14
        lea rsi, [objtool_L_str_28]
        call same
        test eax, eax
        je objtool_LBB2_66
        mov byte[locals], 1
        jmp objtool_LBB2_44
objtool_LBB2_64:
        mov rdi, r14
        lea rsi, [objtool_L_str_26]
        call same
        test eax, eax
        je objtool_LBB2_68
        mov al, 1
        mov byte[elf_rules], al
        mov byte[weaken_all], al
        jmp objtool_LBB2_44
objtool_LBB2_66:
        mov rdi, r14
        lea rsi, [objtool_L_str_29]
        call same
        test eax, eax
        je objtool_LBB2_70
        mov byte[temporary], 1
        jmp objtool_LBB2_44
objtool_LBB2_68:
        mov rdi, r14
        lea rsi, [objtool_L_str_27]
        call same
        test eax, eax
        je objtool_LBB2_62
        mov al, 1
        mov byte[elf_rules], al
        mov byte[localize_hidden], al
        jmp objtool_LBB2_44
objtool_LBB2_70:
        movzx r12d, byte[r14 + 1]
        cmp r12d, 45
        je objtool_LBB2_99
        test r12d, r12d
        je objtool_LBB2_241
        add r14, 2
objtool_LBB2_73:
        cmp r12b, 68
        je objtool_LBB2_87
        movzx eax, r12b
        cmp eax, 83
        je objtool_LBB2_90
        cmp eax, 85
        je objtool_LBB2_88
        cmp eax, 88
        je objtool_LBB2_84
        mov qword[rbp - 72], r14
        cmp eax, 118
        je objtool_LBB2_85
        mov qword[rbp - 48], rax
        cmp eax, 119
        je objtool_LBB2_86
        cmp dword[rbp - 48], 120
        je objtool_LBB2_89
        cmp dword[rbp - 48], 0
        je objtool_LBB2_44
        cmp dword[rbp - 56], 0
        je objtool_LBB2_92
        cmp r12b, 115
        jne objtool_LBB2_92
        mov byte[all], 1
        jmp objtool_LBB2_95
objtool_LBB2_84:
        mov byte[temporary], 1
        jmp objtool_LBB2_97
objtool_LBB2_85:
        mov byte[verbose], 1
        jmp objtool_LBB2_96
objtool_LBB2_86:
        mov byte[wildcard], 1
        jmp objtool_LBB2_96
objtool_LBB2_87:
        mov byte[deterministic], 1
        jmp objtool_LBB2_97
objtool_LBB2_88:
        mov byte[deterministic], 0
        jmp objtool_LBB2_97
objtool_LBB2_89:
        mov byte[locals], 1
        jmp objtool_LBB2_96
objtool_LBB2_90:
        and dword[dwo], 0
        mov byte[debug_only], 0
        cmp dword[rbp - 56], 0
        je objtool_LBB2_98
        mov byte[debug], 1
        jmp objtool_LBB2_97
objtool_LBB2_92:
        mov rax, qword[rbp - 48]
        add eax, -66
        cmp eax, 45
        ja objtool_LBB2_188
        mov rcx, 154618822656
        bt rcx, rax
        jae objtool_LBB2_129
        mov byte[debug], 1
objtool_LBB2_95:
        mov byte[debug_only], 0
        and dword[dwo], 0
objtool_LBB2_96:
        mov r14, qword[rbp - 72]
objtool_LBB2_97:
        mov r12b, byte[r14]
        inc r14
        jmp objtool_LBB2_73
objtool_LBB2_98:
        mov byte[all], 1
        jmp objtool_LBB2_97
objtool_LBB2_99:
        mov rdi, r14
        push 61
        pop rsi
        call split
        mov qword[rbp - 72], rax
        mov rdi, r14
        lea rsi, [objtool_L_str_30]
        call same
        push 82
        pop rcx
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB2_128
        mov rdi, r14
        lea rsi, [objtool_L_str_31]
        call same
        push 78
        pop rcx
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB2_128
        mov rdi, r14
        lea rsi, [objtool_L_str_32]
        call same
        push 75
        pop rcx
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB2_128
        mov rdi, r14
        lea rsi, [objtool_L_str_33]
        call same
        push 106
        pop rcx
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB2_128
        mov rdi, r14
        lea rsi, [objtool_L_str_34]
        call same
        push 73
        pop rcx
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB2_128
        mov rdi, r14
        lea rsi, [objtool_L_str_35]
        call same
        push 79
        pop rcx
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB2_128
        mov rdi, r14
        lea rsi, [objtool_L_str_36]
        call same
        push 66
        pop rcx
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB2_128
        mov rdi, r14
        lea rsi, [objtool_L_str_37]
        call same
        push 114
        pop rcx
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB2_128
        mov rdi, r14
        lea rsi, [objtool_L_str_38]
        call same
        push 102
        pop rcx
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB2_128
        mov rdi, r14
        lea rsi, [objtool_L_str_39]
        call same
        push 110
        pop rcx
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB2_128
        xor r12d, r12d
        cmp dword[rbp - 56], 0
        jne objtool_LBB2_241
        mov rdi, r14
        lea rsi, [objtool_L_str_40]
        call same
        mov ecx, 266
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB2_128
        mov rdi, r14
        lea rsi, [objtool_L_str_41]
        call same
        mov ecx, 264
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB2_128
        mov rdi, r14
        lea rsi, [objtool_L_str_42]
        call same
        mov ecx, 265
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB2_128
        mov rdi, r14
        lea rsi, [objtool_L_str_43]
        call same
        mov ecx, 271
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB2_128
        mov rdi, r14
        lea rsi, [objtool_L_str_44]
        call same
        mov ecx, 267
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB2_128
        mov rdi, r14
        lea rsi, [objtool_L_str_45]
        call same
        mov ecx, 268
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB2_128
        mov rdi, r14
        lea rsi, [objtool_L_str_46]
        call same
        mov ecx, 269
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB2_128
        mov rdi, r14
        lea rsi, [objtool_L_str_47]
        call same
        mov ecx, 270
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB2_128
        mov rdi, r14
        lea rsi, [objtool_L_str_48]
        call same
        mov ecx, 258
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB2_128
        mov rdi, r14
        lea rsi, [objtool_L_str_49]
        call same
        push 76
        pop rcx
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB2_128
        mov rdi, r14
        lea rsi, [objtool_L_str_50]
        call same
        mov ecx, 256
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB2_128
        mov rdi, r14
        lea rsi, [objtool_L_str_51]
        call same
        push 71
        pop rcx
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB2_128
        mov rdi, r14
        lea rsi, [objtool_L_str_52]
        call same
        push 87
        pop rcx
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB2_128
        mov rdi, r14
        lea rsi, [objtool_L_str_53]
        call same
        mov ecx, 257
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB2_128
        mov rdi, r14
        lea rsi, [objtool_L_str_54]
        call same
        push 97
        pop rcx
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB2_128
        mov rdi, r14
        lea rsi, [objtool_L_str_55]
        call same
        mov ecx, 259
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB2_128
        mov rdi, r14
        lea rsi, [objtool_L_str_56]
        call same
        push 117
        pop rcx
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB2_128
        mov rdi, r14
        lea rsi, [objtool_L_str_57]
        call same
        push 112
        pop rcx
        mov qword[rbp - 48], rcx
        test eax, eax
        je objtool_LBB2_241
objtool_LBB2_128:
        cmp qword[rbp - 72], 0
        je objtool_LBB2_131
        jmp objtool_LBB2_133
objtool_LBB2_129:
        mov rcx, 36283883795073
        bt rcx, rax
        jae objtool_LBB2_188
objtool_LBB2_130:
        mov rax, qword[rbp - 72]
        cmp byte[rax], 0
        jne objtool_LBB2_134
objtool_LBB2_131:
        inc r13d
        xor r12d, r12d
        cmp r13d, ebx
        jge objtool_LBB2_241
        movsxd rax, r13d
        lea rcx, [paths]
        mov rax, qword[rcx + 8*rax]
        mov qword[rbp - 72], rax
        test rax, rax
        je objtool_LBB2_241
objtool_LBB2_133:
        mov rax, qword[rbp - 72]
        cmp byte[rax], 0
        je objtool_LBB2_579
objtool_LBB2_134:
        cmp dword[rbp - 48], 79
        je objtool_LBB2_137
        cmp dword[rbp - 48], 73
        jne objtool_LBB2_138
        mov rdi, qword[rbp - 72]
        call format_code
        mov dword[input_format], eax
        jmp objtool_LBB2_214
objtool_LBB2_137:
        mov rdi, qword[rbp - 72]
        call format_code
        mov dword[output_format], eax
        jmp objtool_LBB2_214
objtool_LBB2_138:
        cmp dword[rbp - 48], 260
        jb objtool_LBB2_146
        mov eax, dword[map_count]
        xor r12d, r12d
        cmp rax, 128
        je objtool_LBB2_241
        mov rcx, qword[rbp - 48]
        add ecx, -260
        mov qword[rbp - 48], rcx
        mov ecx, dword[map_size]
        mov edx, 65536
        sub edx, ecx
        mov rsi, rcx
        lea rcx, [map_text]
        add rsi, rcx
        add rsi, rax
        mov rdi, qword[rbp - 72]
        mov qword[rbp - 136], rsi
        call load_bounded
        test rax, rax
        js objtool_LBB2_581
        cmp dword[rbp - 48], 6
        je objtool_LBB2_143
        test rax, rax
        je objtool_LBB2_581
objtool_LBB2_143:
        mov ecx, dword[map_count]
        lea edx, [rcx + 1]
        mov dword[map_count], edx
        lea rdx, [map_files]
        mov rsi, qword[rbp - 72]
        mov qword[rdx + 8*rcx], rsi
        add dword[map_size], eax
        mov rsi, qword[rbp - 136]
        lea rcx, [rsi + rax]
        mov qword[rbp - 152], rcx
        mov byte[rsi + rax], 0
        cmp dword[rbp - 48], 6
        lea rcx, [objtool_L_str_68]
        lea rdx, [objtool_L_str_67]
        cmove rcx, rdx
        mov qword[option_error], rcx
        mov rcx, rsi
objtool_LBB2_144:
        cmp rcx, qword[rbp - 152]
        jae objtool_LBB2_166
        cmp byte[rcx], 0
        lea rcx, [rcx + 1]
        jne objtool_LBB2_144
        jmp objtool_LBB2_241
objtool_LBB2_146:
        xor r12d, r12d
        cmp dword[rbp - 48], 66
        je objtool_LBB2_192
        cmp dword[rbp - 48], 71
        je objtool_LBB2_194
        cmp dword[rbp - 48], 75
        je objtool_LBB2_195
        cmp dword[rbp - 48], 76
        je objtool_LBB2_196
        cmp dword[rbp - 48], 78
        je objtool_LBB2_197
        push 1
        pop rdi
        cmp dword[rbp - 48], 82
        je objtool_LBB2_212
        cmp dword[rbp - 48], 87
        je objtool_LBB2_198
        cmp dword[rbp - 48], 97
        je objtool_LBB2_199
        cmp dword[rbp - 48], 102
        je objtool_LBB2_200
        cmp dword[rbp - 48], 106
        je objtool_LBB2_201
        cmp dword[rbp - 48], 110
        je objtool_LBB2_202
        cmp dword[rbp - 48], 111
        je objtool_LBB2_203
        cmp dword[rbp - 48], 112
        je objtool_LBB2_206
        cmp dword[rbp - 48], 114
        je objtool_LBB2_207
        cmp dword[rbp - 48], 117
        je objtool_LBB2_208
        cmp dword[rbp - 48], 256
        je objtool_LBB2_209
        cmp dword[rbp - 48], 257
        je objtool_LBB2_210
        cmp dword[rbp - 48], 259
        je objtool_LBB2_216
        cmp dword[rbp - 48], 258
        jne objtool_LBB2_241
        mov rdi, qword[rbp - 72]
        mov qword[symbol_prefix], rdi
        call length
        mov dword[prefix_len], eax
        jmp objtool_LBB2_214
objtool_LBB2_166:
        cmp rax, 3
        jl objtool_LBB2_168
        mov r14, qword[rbp - 136]
        mov rdi, r14
        lea rsi, [objtool_L_str_69]
        call starts
        mov eax, eax
        lea rax, [rax + 2*rax]
        add r14, rax
        mov qword[rbp - 136], r14
objtool_LBB2_168:
        push 1
        pop rax
        mov dword[rbp - 64], eax
objtool_LBB2_169:
        mov rax, qword[rbp - 152]
        cmp qword[rbp - 136], rax
        jae objtool_LBB2_191
        mov rax, qword[rbp - 136]
        mov qword[rbp - 200], rax
objtool_LBB2_171:
        mov rax, qword[rbp - 152]
        cmp qword[rbp - 136], rax
        jae objtool_LBB2_178
        mov rax, qword[rbp - 136]
        movzx ecx, byte[rax]
        cmp ecx, 10
        je objtool_LBB2_175
        cmp ecx, 13
        je objtool_LBB2_175
        inc qword[rbp - 136]
        jmp objtool_LBB2_171
objtool_LBB2_175:
        mov rdx, qword[rbp - 136]
        lea rax, [rdx + 1]
        mov byte[rdx], 0
        cmp rax, qword[rbp - 152]
        jae objtool_LBB2_177
        mov rdi, qword[rbp - 136]
        movsx edx, byte[rdi + 1]
        xor esi, esi
        cmp cl, 13
        setne sil
        lea ecx, [rsi + 2*rsi]
        add ecx, 10
        add rdi, 2
        cmp ecx, edx
        cmovne rdi, rax
        mov qword[rbp - 136], rdi
        jmp objtool_LBB2_178
objtool_LBB2_177:
        mov qword[rbp - 136], rax
objtool_LBB2_178:
        mov rdi, qword[rbp - 200]
        push 35
        pop rsi
        call split
        lea rdi, [rbp - 200]
        call map_field
        mov qword[rbp - 120], rax
        cmp byte[rax], 0
        je objtool_LBB2_187
        lea rdi, [rbp - 200]
        call map_field
        mov r14, rax
        cmp dword[rbp - 48], 6
        jne objtool_LBB2_182
        lea rdi, [rbp - 200]
        call map_field
        cmp byte[rax], 0
        jne objtool_LBB2_241
        mov rdi, qword[rbp - 120]
        mov rsi, r14
        call rename_pair
        test eax, eax
        je objtool_LBB2_241
        jmp objtool_LBB2_187
objtool_LBB2_182:
        cmp byte[r14], 0
        je objtool_LBB2_186
        mov byte[rbp - 201], 0
        lea r14, [rbp - 201]
        mov ecx, dword[rbp - 64]
objtool_LBB2_184:
        mov eax, ecx
        xor edx, edx
        push 10
        pop rsi
        div esi
        or dl, 48
        mov byte[r14 - 1], dl
        dec r14
        cmp ecx, 9
        mov ecx, eax
        ja objtool_LBB2_184
        lea rdi, [objtool_L_str_70]
        call print
        mov rdi, qword[rbp - 72]
        call print
        lea rdi, [objtool_L_str_71]
        call print
        mov rdi, r14
        call print
        lea rdi, [objtool_L_str_72]
        call print
objtool_LBB2_186:
        mov rdi, qword[rbp - 48]
        mov rsi, qword[rbp - 120]
        call rule
        test eax, eax
        je objtool_LBB2_580
objtool_LBB2_187:
        inc dword[rbp - 64]
        jmp objtool_LBB2_169
objtool_LBB2_188:
        cmp dword[rbp - 56], 0
        jne objtool_LBB2_579
        movzx eax, r12b
        add eax, -71
        cmp eax, 16
        ja objtool_LBB2_579
        mov ecx, 65569
        bt ecx, eax
        jb objtool_LBB2_130
        jmp objtool_LBB2_579
objtool_LBB2_191:
        and qword[option_error], 0
        jmp objtool_LBB2_214
objtool_LBB2_192:
        mov rdi, qword[rbp - 72]
        lea rsi, [objtool_L_str_59]
        call same
        test eax, eax
        jne objtool_LBB2_214
        mov rdi, qword[rbp - 72]
        lea rsi, [objtool_L_str_60]
        call same
        jmp objtool_LBB2_213
objtool_LBB2_194:
        push 9
        jmp objtool_LBB2_211
objtool_LBB2_195:
        push 5
        jmp objtool_LBB2_211
objtool_LBB2_196:
        push 7
        jmp objtool_LBB2_211
objtool_LBB2_197:
        push 4
        jmp objtool_LBB2_211
objtool_LBB2_198:
        push 10
        jmp objtool_LBB2_211
objtool_LBB2_199:
        push 12
        jmp objtool_LBB2_211
objtool_LBB2_200:
        push 3
        jmp objtool_LBB2_211
objtool_LBB2_201:
        xor edi, edi
        jmp objtool_LBB2_212
objtool_LBB2_202:
        push 6
        jmp objtool_LBB2_211
objtool_LBB2_203:
        cmp dword[rbp - 56], 0
        je objtool_LBB2_241
        cmp qword[output_path], 0
        jne objtool_LBB2_241
        mov rax, qword[rbp - 72]
        mov qword[output_path], rax
        jmp objtool_LBB2_214
objtool_LBB2_206:
        push 14
        jmp objtool_LBB2_211
objtool_LBB2_207:
        push 2
        jmp objtool_LBB2_211
objtool_LBB2_208:
        push 13
        jmp objtool_LBB2_211
objtool_LBB2_209:
        push 8
        jmp objtool_LBB2_211
objtool_LBB2_210:
        push 11
objtool_LBB2_211:
        pop rdi
objtool_LBB2_212:
        mov rsi, qword[rbp - 72]
        call rule
objtool_LBB2_213:
        test eax, eax
        je objtool_LBB2_241
objtool_LBB2_214:
        xor r12d, r12d
        cmp dword[input_format], 0
        js objtool_LBB2_241
        cmp dword[output_format], 0
        lea rdx, [paths]
        lea rsi, [files]
        js objtool_LBB2_241
        jmp objtool_LBB2_31
objtool_LBB2_216:
        movsxd r14, dword[rule_count]
        cmp r14, 128
        je objtool_LBB2_241
        push 12
        pop rdi
        lea rsi, [objtool_L_str_58]
        call find_rule
        test rax, rax
        jne objtool_LBB2_241
        push 13
        pop rdi
        lea rsi, [objtool_L_str_58]
        call find_rule
        test rax, rax
        jne objtool_LBB2_241
        imul rax, r14, 48
        lea rdx, [rules]
        mov qword[rax + rdx], 12
        lea rcx, [objtool_L_str_58]
        mov qword[rax + rdx + 8], rcx
        mov rcx, qword[rbp - 72]
        mov qword[rax + rdx + 16], rcx
        mov ecx, 4294967295
        mov qword[rax + rdx + 24], rcx
        and qword[rax + rdx + 32], 0
        lea ecx, [r14 + 1]
        mov dword[rule_count], ecx
        mov rcx, 281474976710656
        mov qword[rax + rdx + 40], rcx
        mov byte[editing], 1
        jmp objtool_LBB2_214
objtool_LBB2_220:
        mov eax, dword[file_count]
        xor r12d, r12d
        mov r15b, 1
        test eax, eax
        je objtool_LBB2_241
        cmp eax, 2
        push 1
        pop r13
        mov edi, dword[rbp - 56]
        jl objtool_LBB2_224
        test edi, edi
        je objtool_LBB2_224
        cmp qword[output_path], 0
        jne objtool_LBB2_242
objtool_LBB2_224:
        test edi, edi
        je objtool_LBB2_572
        mov eax, dword[rule_count]
        xor ecx, ecx
        test eax, eax
        cmovle eax, ecx
        imul rdx, rax, 48
        push 1
        pop rsi
        xor eax, eax
        lea r8, [rules]
objtool_LBB2_226:
        cmp rdx, rcx
        je objtool_LBB2_230
        cmp dword[rcx + r8], 4
        cmove eax, esi
        add rcx, 48
        jmp objtool_LBB2_226
objtool_LBB2_228:
        xor r12d, r12d
        mov r15b, 1
        jmp objtool_LBB2_241
objtool_LBB2_229:
        mov ebx, eax
        jmp objtool_LBB2_241
objtool_LBB2_230:
        cmp dword[dwo], 0
        jne objtool_LBB2_576
        test byte[debug_only], 1
        jne objtool_LBB2_576
        test byte[debug], 1
        jne objtool_LBB2_576
        test byte[unused], 1
        jne objtool_LBB2_576
        test byte[locals], 1
        jne objtool_LBB2_576
        test byte[temporary], 1
        jne objtool_LBB2_576
        test eax, eax
        jne objtool_LBB2_576
        mov byte[all], 1
        jmp objtool_LBB2_576
objtool_LBB2_238:
        xor r15d, r15d
        push 2
        jmp objtool_LBB2_240
objtool_LBB2_239:
        push 3
objtool_LBB2_240:
        pop r12
objtool_LBB2_241:
        push 1
        pop r13
        mov edi, dword[rbp - 56]
objtool_LBB2_242:
        test edi, edi
        lea rax, [objtool_L_str_1]
        lea rdi, [objtool_L_str]
        cmove rdi, rax
        cmp qword[option_error], 0
        je objtool_LBB2_246
objtool_LBB2_243:
        call print
        lea rdi, [objtool_L_str_2]
        call print
        mov rdi, qword[option_error]
        call print
        lea rdi, [objtool_L_str_3]
objtool_LBB2_244:
        call print
objtool_LBB2_245:
        mov eax, r13d
        add rsp, 232
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
objtool_LBB2_246:
        cmp r12d, 1
        je objtool_LBB2_249
        cmp r12d, 3
        jne objtool_LBB2_571
        call print
        lea rdi, [objtool_L_str_4]
        call print
        xor r13d, r13d
        jmp objtool_LBB2_245
objtool_LBB2_249:
        mov qword[rbp - 136], rdi
        movzx eax, byte[editing]
        xor edi, edi
        cmp qword[symbol_prefix], 0
        setne dil
        add edi, eax
        shl edi, 26
        add edi, 219967942
        call workspace
        mov qword[source_bytes], rax
        test rax, rax
        je objtool_LBB2_574
        lea rcx, [rax + 67108864]
        mov qword[result_bytes], rcx
        lea rcx, [rax + 134217728]
        mov qword[new_symbols], rcx
        lea rcx, [rax + 201326592]
        mov qword[sym_index], rcx
        lea rcx, [rax + 216239672]
        mov qword[required], rcx
        add rax, 219967942
        mov qword[section_bytes], rax
        mov rsi, qword[symbol_prefix]
        test rsi, rsi
        je objtool_LBB2_252
        movzx ecx, byte[editing]
        shl ecx, 26
        add rax, rcx
        mov qword[name_buffer], rax
        mov edx, dword[prefix_len]
        mov rdi, rax
        call memcpy
objtool_LBB2_252:
        lea r15, [rules]
        xor r12d, r12d
        xor r13d, r13d
objtool_LBB2_253:
        movsxd rax, dword[file_count]
        cmp r12, rax
        jge objtool_LBB2_245
        lea rax, [files]
        mov qword[rbp - 56], r12
        mov r12, qword[rax + 8*r12]
        mov rax, qword[output_path]
        test rax, rax
        cmove rax, r12
        mov qword[rbp - 72], rax
        and dword[name_conflict], 0
        mov rsi, qword[source_bytes]
        mov rdi, r12
        mov edx, 67108864
        call snapshot
        lea rbx, [objtool_L_str_83]
        test rax, rax
        js objtool_LBB2_431
        mov dword[input_size], eax
        call dump_only
        cmp qword[output_path], 0
        sete cl
        and cl, al
        mov byte[rbp - 48], cl
        cmp byte[editing], 0
        jne objtool_LBB2_341
        cmp dword[dumps], 0
        jne objtool_LBB2_341
        cmp dword[map_count], 0
        jne objtool_LBB2_341
objtool_LBB2_258:
        cmp byte[verbose], 1
        jne objtool_LBB2_260
        lea rdi, [objtool_L_str_86]
        call print
        mov rdi, r12
        call print
        lea rdi, [objtool_L_str_87]
        call print
        mov rdi, qword[rbp - 72]
        call print
        lea rdi, [objtool_L_str_3]
        call print
objtool_LBB2_260:
        cmp dword[input_format], 1
        setne al
        mov r14d, dword[input_size]
        cmp r14d, 8
        setae cl
        and cl, al
        cmp cl, 1
        jne objtool_LBB2_363
        mov rbx, qword[source_bytes]
        mov rdi, rbx
        lea rsi, [objtool_L_str_88]
        call starts
        test eax, eax
        je objtool_LBB2_363
        mov qword[rbp - 120], rbx
        mov dword[rbp - 152], r13d
        cmp dword[dumps], 0
        lea rbx, [objtool_L_str_92]
        jne objtool_LBB2_419
        cmp dword[output_format], 1
        lea rbx, [objtool_L_str_93]
        je objtool_LBB2_419
        xorps xmm0, xmm0
        movups dqword[archive], xmm0
        movups dqword[archive+20], xmm0
        movaps xmm0, dqword[objtool_LCPI2_0]
        movups dqword[archive+36], xmm0
        mov qword[rbp - 80], 0
        push 4
        pop rax
        mov dword[rbp - 112], eax
        mov dword[rbp - 184], 0
        mov qword[rbp - 96], 0
        mov qword[rbp - 88], 0
        mov qword[rbp - 104], 0
        push 8
        pop rax
        mov r13d, eax
objtool_LBB2_265:
        mov ebx, r14d
        sub ebx, r13d
        jbe objtool_LBB2_401
        mov qword[rbp - 64], r13
        cmp ebx, 60
        jb objtool_LBB2_418
        mov r12d, dword[rbp - 64]
        add r12, qword[rbp - 120]
        cmp byte[r12 + 58], 96
        jne objtool_LBB2_418
        cmp byte[r12 + 59], 10
        jne objtool_LBB2_418
        lea rdi, [r12 + 16]
        push 12
        pop rsi
        push 10
        pop rdx
        xor ecx, ecx
        call ar_number
        test eax, eax
        je objtool_LBB2_418
        lea rdi, [r12 + 28]
        push 6
        pop rsi
        push 10
        pop rdx
        xor ecx, ecx
        call ar_number
        test eax, eax
        je objtool_LBB2_418
        lea rdi, [r12 + 34]
        push 6
        pop rsi
        push 10
        pop rdx
        xor ecx, ecx
        call ar_number
        test eax, eax
        je objtool_LBB2_418
        lea rdi, [r12 + 40]
        push 8
        pop rdx
        mov esi, edx
        xor ecx, ecx
        call ar_number
        test eax, eax
        je objtool_LBB2_418
        lea rdi, [r12 + 48]
        push 10
        pop rdx
        mov esi, edx
        lea rcx, [rbp - 248]
        call ar_number
        test eax, eax
        je objtool_LBB2_418
        mov edx, dword[rbp - 248]
        mov eax, edx
        and eax, 1
        lea ecx, [rax + rdx]
        add ebx, -60
        cmp ecx, ebx
        ja objtool_LBB2_418
        lea rsi, [r12 + 60]
        test eax, eax
        je objtool_LBB2_277
        cmp byte[rsi + rdx], 10
        jne objtool_LBB2_418
objtool_LBB2_277:
        lea rax, [r12 + 59]
        push 14
        pop rbx
        push 17
        pop r15
objtool_LBB2_278:
        cmp r15, 1
        je objtool_LBB2_418
        lea r13d, [r15 - 2]
        dec r15
        dec ebx
        cmp byte[r12 + r13], 32
        je objtool_LBB2_278
        cmp r15, 1
        jne objtool_LBB2_283
        cmp byte[r12], 47
        jne objtool_LBB2_283
        cmp dword[rbp - 64], 8
        jne objtool_LBB2_418
        jmp objtool_LBB2_287
objtool_LBB2_283:
        mov qword[rbp - 160], rax
        mov qword[rbp - 168], rsi
        mov qword[rbp - 144], rdx
        mov qword[rbp - 176], rcx
        mov rdi, r12
        mov esi, r15d
        lea rdx, [objtool_L_str_101]
        call ar_label
        test eax, eax
        je objtool_LBB2_289
        cmp dword[rbp - 64], 8
        mov rcx, qword[rbp - 176]
        mov rdx, qword[rbp - 144]
        mov rsi, qword[rbp - 168]
        jne objtool_LBB2_418
        cmp r15, 1
        je objtool_LBB2_287
        mov dword[archive+36], 8
        push 8
        pop rax
        mov dword[rbp - 112], eax
objtool_LBB2_287:
        mov qword[archive], rsi
        mov dword[archive+16], edx
        mov qword[rbp - 88], rsi
objtool_LBB2_288:
        mov r13, qword[rbp - 64]
        jmp objtool_LBB2_336
objtool_LBB2_289:
        cmp r15, 2
        jne objtool_LBB2_306
        cmp byte[r12], 47
        mov rdx, qword[rbp - 144]
        mov r8, qword[rbp - 168]
        jne objtool_LBB2_318
        cmp byte[r12 + 1], 47
        jne objtool_LBB2_318
        cmp qword[rbp - 104], 0
        mov rcx, qword[rbp - 176]
        jne objtool_LBB2_418
        cmp dword[rbp - 80], 0
        jne objtool_LBB2_418
        cmp dword[rbp - 96], 0
        jne objtool_LBB2_418
        mov qword[archive+8], r8
        mov dword[archive+20], edx
        lea ebx, [rdx - 1]
        mov qword[rbp - 80], 0
        xor r15d, r15d
objtool_LBB2_296:
        cmp r15d, edx
        jae objtool_LBB2_340
        cmp r15d, ebx
        jne objtool_LBB2_299
        cmp byte[r8 + rbx], 10
        je objtool_LBB2_340
objtool_LBB2_299:
        mov edi, r15d
        push 1
        pop rsi
        mov r15, rdi
objtool_LBB2_300:
        cmp r15, rdx
        jae objtool_LBB2_418
        cmp byte[r8 + r15], 10
        je objtool_LBB2_303
        inc r15
        dec esi
        jmp objtool_LBB2_300
objtool_LBB2_303:
        cmp esi, 1
        je objtool_LBB2_418
        lea eax, [r15 - 1]
        cmp byte[r8 + rax], 47
        jne objtool_LBB2_418
        add rdi, r8
        neg esi
        call ar_name
        mov r8, qword[rbp - 168]
        mov rdx, qword[rbp - 144]
        mov rcx, qword[rbp - 176]
        add r15d, eax
        test eax, eax
        jne objtool_LBB2_296
        jmp objtool_LBB2_418
objtool_LBB2_306:
        and dword[rbp - 212], 0
        cmp r15, 3
        jb objtool_LBB2_319
        mov rdi, r12
        lea rsi, [objtool_L_str_99]
        call starts
        test eax, eax
        je objtool_LBB2_319
        cmp qword[rbp - 104], 0
        mov r13, qword[rbp - 64]
        jne objtool_LBB2_418
        cmp qword[rbp - 88], 0
        je objtool_LBB2_311
        cmp dword[rbp - 96], 0
        je objtool_LBB2_418
objtool_LBB2_311:
        lea rdi, [r12 + 3]
        mov esi, ebx
        push 10
        pop rdx
        lea rcx, [rbp - 212]
        call ar_number
        test eax, eax
        je objtool_LBB2_418
        mov eax, dword[rbp - 212]
        mov qword[rbp - 128], rax
        test eax, eax
        je objtool_LBB2_418
        mov rax, qword[rbp - 128]
        cmp eax, dword[rbp - 144]
        ja objtool_LBB2_418
        cmp dword[rbp - 128], 272
        ja objtool_LBB2_418
        mov rax, qword[rbp - 128]
        mov rcx, qword[rbp - 144]
        mov rdx, qword[rbp - 160]
objtool_LBB2_316:
        mov rbx, rax
        sub rax, 1
        jb objtool_LBB2_337
        cmp byte[rdx + rbx], 0
        je objtool_LBB2_316
        jmp objtool_LBB2_338
objtool_LBB2_318:
        and dword[rbp - 212], 0
objtool_LBB2_319:
        and dword[archive+48], 0
        lea rbx, [r15 - 1]
        cmp byte[r12 + r13], 47
        cmovne ebx, r15d
        mov qword[rbp - 128], 0
        mov r15, r12
        mov r13, qword[rbp - 64]
objtool_LBB2_320:
        cmp byte[r12], 47
        jne objtool_LBB2_328
        inc r12
        lea esi, [rbx - 1]
        mov rdi, r12
        push 10
        pop rdx
        lea rcx, [rbp - 200]
        call ar_number
        test eax, eax
        je objtool_LBB2_418
        mov eax, dword[rbp - 200]
        cmp eax, dword[rbp - 184]
        jae objtool_LBB2_418
        test rax, rax
        je objtool_LBB2_325
        lea ecx, [rax - 1]
        mov rdx, qword[rbp - 104]
        cmp byte[rdx + rcx], 10
        jne objtool_LBB2_418
objtool_LBB2_325:
        mov rcx, qword[rbp - 104]
        cmp byte[rcx + rax], 10
        je objtool_LBB2_418
objtool_LBB2_326:
        cmp dword[rbp - 80], 4096
        je objtool_LBB2_418
        mov rcx, qword[rbp - 80]
        mov eax, ecx
        inc ecx
        mov dword[archive+24], ecx
        imul rax, rax, 36
        mov rsi, qword[rbp - 144]
        mov rdi, qword[rbp - 128]
        sub esi, edi
        lea rdx, [archive]
        mov dword[rax + rdx + 52], r13d
        mov dword[rax + rdx + 56], esi
        and dword[rax + rdx + 60], 0
        mov dword[rax + rdx + 64], edi
        mov dword[rax + rdx + 68], ebx
        xorps xmm0, xmm0
        movups dqword[rax + rdx + 72], xmm0
        mov eax, ecx
        mov qword[rbp - 80], rax
        jmp objtool_LBB2_335
objtool_LBB2_328:
        mov rdi, r15
        mov esi, ebx
        call ar_name
        test eax, eax
        je objtool_LBB2_418
        mov rdi, r15
        mov esi, ebx
        lea rdx, [objtool_L_str_102]
        call ar_label
        mov dword[rbp - 64], eax
        mov rdi, r15
        mov esi, ebx
        lea rdx, [objtool_L_str_103]
        call ar_label
        mov r12d, eax
        mov al, 1
        test r12d, r12d
        jne objtool_LBB2_333
        mov rdi, r15
        mov esi, ebx
        lea rdx, [objtool_L_str_104]
        call ar_label
        mov ecx, dword[rbp - 64]
        or ecx, eax
        jne objtool_LBB2_333
        mov rdi, r15
        mov esi, ebx
        lea rdx, [objtool_L_str_105]
        call ar_label
        test eax, eax
        je objtool_LBB2_326
        xor eax, eax
objtool_LBB2_333:
        cmp r13d, 8
        jne objtool_LBB2_418
        mov rsi, qword[rbp - 128]
        mov ecx, esi
        mov rdx, qword[rbp - 168]
        add rdx, rcx
        mov qword[archive], rdx
        mov rcx, qword[rbp - 144]
        sub ecx, esi
        mov dword[archive+16], ecx
        movzx eax, al
        lea eax, [4*rax + 4]
        mov qword[rbp - 96], rax
        mov dword[archive+28], eax
        mov dword[archive+44], 1
        mov dword[archive+32], esi
        or r12d, dword[rbp - 64]
        mov dword[archive+40], r12d
        mov qword[rbp - 88], rdx
objtool_LBB2_335:
        mov rcx, qword[rbp - 176]
objtool_LBB2_336:
        add r13d, ecx
        add r13d, 60
        jmp objtool_LBB2_265
objtool_LBB2_337:
        xor ebx, ebx
objtool_LBB2_338:
        mov r15, qword[rbp - 168]
        mov dword[archive+44], 1
        mov rax, qword[rbp - 128]
        add eax, r13d
        add eax, 60
        add ecx, r13d
        add ecx, 60
        or ecx, eax
        test cl, 7
        je objtool_LBB2_320
        and dword[archive+48], 0
        jmp objtool_LBB2_320
objtool_LBB2_340:
        mov dword[rbp - 184], edx
        mov qword[rbp - 96], 0
        mov qword[rbp - 104], r8
        jmp objtool_LBB2_288
objtool_LBB2_341:
        cmp byte[rbp - 48], 0
        je objtool_LBB2_365
objtool_LBB2_342:
        xor ebx, ebx
objtool_LBB2_343:
        movsxd rax, dword[rule_count]
        cmp rbx, rax
        jge objtool_LBB2_372
        imul r14, rbx, 48
        cmp dword[r14 + r15], 12
        jl objtool_LBB2_362
        lea r15, [rules]
        add r14, r15
        mov rdi, qword[r14 + 16]
        lea rsi, [path_a]
        call normalize
        test eax, eax
        je objtool_LBB2_371
        cmp byte[rbp - 48], 0
        jne objtool_LBB2_348
        mov rdi, qword[rbp - 72]
        call distinct
        test eax, eax
        je objtool_LBB2_371
objtool_LBB2_348:
        cmp dword[r14], 14
        jne objtool_LBB2_362
        mov rdi, r12
        call distinct
        test eax, eax
        je objtool_LBB2_364
        mov rdi, qword[r14 + 16]
        call writable
        test eax, eax
        je objtool_LBB2_364
        lea r14, [map_files]
        xor r15d, r15d
objtool_LBB2_352:
        mov eax, dword[map_count]
        cmp r15, rax
        jae objtool_LBB2_354
        mov rdi, qword[r14]
        call distinct
        inc r15
        add r14, 8
        test eax, eax
        jne objtool_LBB2_352
        jmp objtool_LBB2_364
objtool_LBB2_354:
        mov eax, dword[rule_count]
        lea r14, [rules+16]
        xor r15d, r15d
objtool_LBB2_355:
        movsxd rcx, eax
        cmp r15, rcx
        jge objtool_LBB2_362
        mov ecx, dword[r14 - 16]
        lea edx, [rcx - 12]
        cmp edx, 2
        jae objtool_LBB2_359
objtool_LBB2_357:
        mov rdi, qword[r14]
        call distinct
        test eax, eax
        je objtool_LBB2_364
        mov eax, dword[rule_count]
        jmp objtool_LBB2_361
objtool_LBB2_359:
        cmp ecx, 14
        jne objtool_LBB2_361
        cmp r15, rbx
        jb objtool_LBB2_357
objtool_LBB2_361:
        inc r15
        add r14, 48
        jmp objtool_LBB2_355
objtool_LBB2_362:
        inc rbx
        lea r15, [rules]
        jmp objtool_LBB2_343
objtool_LBB2_363:
        mov rdi, r12
        call rewrite_object
        mov rbx, rax
        jmp objtool_LBB2_420
objtool_LBB2_364:
        lea rbx, [objtool_L_str_84]
        jmp objtool_LBB2_430
objtool_LBB2_365:
        mov rdi, qword[rbp - 72]
        call writable
        lea rbx, [objtool_L_str_84]
        test eax, eax
        je objtool_LBB2_431
        cmp dword[map_count], 0
        je objtool_LBB2_342
        mov rdi, qword[rbp - 72]
        lea rsi, [path_a]
        call normalize
        lea rbx, [objtool_L_str_84]
        test eax, eax
        je objtool_LBB2_431
        lea rbx, [map_files]
        xor r14d, r14d
objtool_LBB2_369:
        mov eax, dword[map_count]
        cmp r14, rax
        jae objtool_LBB2_342
        mov rdi, qword[rbx]
        call distinct
        inc r14
        add rbx, 8
        test eax, eax
        jne objtool_LBB2_369
objtool_LBB2_371:
        lea rbx, [objtool_L_str_84]
        jmp objtool_LBB2_431
objtool_LBB2_372:
        cmp byte[editing], 1
        jne objtool_LBB2_258
        xor ebx, ebx
        xor r14d, r14d
        mov dword[rbp - 152], r13d
objtool_LBB2_374:
        movsxd rcx, eax
        cmp rbx, rcx
        jge objtool_LBB2_258
        imul rdx, rbx, 48
        mov ecx, dword[rdx + r15]
        and ecx, -2
        cmp ecx, 12
        jne objtool_LBB2_398
        add rdx, r15
        cmp byte[rdx + 46], 0
        mov r13, qword[rdx + 16]
        mov r8, qword[section_bytes]
        mov eax, r14d
        mov qword[rbp - 120], rdx
        je objtool_LBB2_396
        mov qword[rbp - 64], rax
        lea rax, [r13 + 1]
        mov r15, r13
        mov rsi, 35184372090881
objtool_LBB2_378:
        movzx ecx, byte[rax - 1]
        lea edx, [rcx - 47]
        cmp edx, 45
        ja objtool_LBB2_381
        bt rsi, rdx
        jae objtool_LBB2_381
        mov r15, rax
        jmp objtool_LBB2_382
objtool_LBB2_381:
        test ecx, ecx
        je objtool_LBB2_383
objtool_LBB2_382:
        inc rax
        jmp objtool_LBB2_378
objtool_LBB2_383:
        mov qword[rbp - 80], r8
        mov rdi, r15
        call length
        test eax, eax
        je objtool_LBB2_399
        mov ecx, r14d
        mov r14d, eax
        and r14d, -4
        mov edx, 67108864
        mov dword[rbp - 112], ecx
        sub edx, ecx
        lea ecx, [r14 + 8]
        cmp ecx, edx
        ja objtool_LBB2_399
        mov dword[rbp - 88], eax
        mov dword[rbp - 104], ecx
        mov rsi, qword[result_bytes]
        mov rdi, r13
        mov edx, 67108864
        call snapshot
        test rax, rax
        js objtool_LBB2_399
        mov qword[rbp - 96], rbx
        mov rdi, qword[rbp - 80]
        add rdi, qword[rbp - 64]
        add r14d, 4
        mov rcx, qword[result_bytes]
        push -1
        pop rbx
        xor edx, edx
        push 8
        pop r8
objtool_LBB2_387:
        cmp rdx, rax
        je objtool_LBB2_392
        movzx esi, byte[rcx + rdx]
        xor ebx, esi
        mov esi, r8d
objtool_LBB2_389:
        sub esi, 1
        jb objtool_LBB2_391
        mov r9d, ebx
        shr r9d, 1
        and ebx, 1
        neg ebx
        and ebx, -306674912
        xor ebx, r9d
        jmp objtool_LBB2_389
objtool_LBB2_391:
        inc rdx
        jmp objtool_LBB2_387
objtool_LBB2_392:
        mov r13d, dword[rbp - 88]
        mov rsi, r15
        mov rdx, r13
        mov r15, rdi
        call memcpy
        mov rsi, r15
        add r13, r15
        mov eax, r14d
        sub eax, dword[rbp - 88]
        xor ecx, ecx
        lea r15, [rules]
        mov rdx, qword[rbp - 120]
objtool_LBB2_393:
        cmp rax, rcx
        je objtool_LBB2_395
        mov byte[r13 + rcx], 0
        inc rcx
        jmp objtool_LBB2_393
objtool_LBB2_395:
        mov eax, r14d
        not ebx
        mov dword[rsi + rax], ebx
        mov eax, dword[rbp - 104]
        mov rbx, qword[rbp - 96]
        mov r14d, dword[rbp - 112]
        mov r13, qword[rbp - 64]
        jmp objtool_LBB2_397
objtool_LBB2_396:
        add r8, rax
        mov edx, 67108864
        sub edx, r14d
        mov rdi, r13
        mov rsi, r8
        mov r13, rax
        call snapshot
        mov rdx, qword[rbp - 120]
        test rax, rax
        js objtool_LBB2_400
objtool_LBB2_397:
        add r13, qword[section_bytes]
        mov qword[rdx + 32], r13
        mov dword[rdx + 40], eax
        add r14d, eax
        mov eax, dword[rule_count]
        mov r13d, dword[rbp - 152]
objtool_LBB2_398:
        inc rbx
        jmp objtool_LBB2_374
objtool_LBB2_399:
        lea rbx, [objtool_L_str_85]
        mov r13d, dword[rbp - 152]
        jmp objtool_LBB2_430
objtool_LBB2_400:
        lea rbx, [objtool_L_str_85]
        mov r13d, dword[rbp - 152]
        jmp objtool_LBB2_431
objtool_LBB2_401:
        cmp qword[rbp - 88], 0
        je objtool_LBB2_459
        mov r14d, dword[archive+16]
        mov rax, qword[rbp - 96]
        test eax, eax
        je objtool_LBB2_434
        lea r15d, [rax + rax]
        lea rbx, [objtool_L_str_94]
        cmp r14d, r15d
        jb objtool_LBB2_419
        cmp dword[rbp - 96], 8
        jne objtool_LBB2_406
        mov rax, qword[rbp - 88]
        cmp dword[rax + 4], 0
        push -1
        pop r12
        jne objtool_LBB2_407
objtool_LBB2_406:
        mov rax, qword[rbp - 88]
        mov r12d, dword[rax]
objtool_LBB2_407:
        sub r14d, r15d
        lea rbx, [objtool_L_str_94]
        sub r14d, r12d
        jb objtool_LBB2_419
        mov eax, r12d
        xor edx, edx
        div r15d
        lea rbx, [objtool_L_str_94]
        test edx, edx
        jne objtool_LBB2_419
        mov rax, qword[rbp - 96]
        mov edx, eax
        add rdx, qword[rbp - 88]
        mov r13d, r12d
        cmp eax, 8
        jne objtool_LBB2_411
        cmp dword[rdx + r13 + 4], 0
        push -1
        pop rax
        mov esi, eax
        jne objtool_LBB2_412
objtool_LBB2_411:
        mov esi, dword[rdx + r13]
objtool_LBB2_412:
        mov eax, r14d
        sub eax, esi
        setb cl
        cmp eax, 8
        setae al
        or al, cl
        lea rbx, [objtool_L_str_94]
        jne objtool_LBB2_419
        mov eax, r15d
        mov rcx, qword[rbp - 88]
        add rcx, rax
        mov qword[rbp - 88], rcx
        add r13, rcx
        test esi, esi
        je objtool_LBB2_415
        lea eax, [rsi - 1]
        cmp byte[r13 + rax], 0
        lea rbx, [objtool_L_str_94]
        jne objtool_LBB2_419
objtool_LBB2_415:
        mov qword[rbp - 64], rdx
        mov qword[rbp - 80], rsi
        mov eax, esi
        mov ecx, r14d
objtool_LBB2_416:
        cmp rax, rcx
        jae objtool_LBB2_445
        cmp byte[r13 + rax], 0
        lea rax, [rax + 1]
        je objtool_LBB2_416
objtool_LBB2_418:
        lea rbx, [objtool_L_str_94]
objtool_LBB2_419:
        mov rax, qword[rbp - 120]
        mov qword[source_bytes], rax
        mov r13d, dword[rbp - 152]
        lea r15, [rules]
objtool_LBB2_420:
        test rbx, rbx
        jne objtool_LBB2_431
        call dump_only
        cmp dword[input_format], 1
        lea rsi, [result_bytes]
        mov rcx, rsi
        lea rdx, [source_bytes]
        cmovne rcx, rdx
        test eax, eax
        cmove rcx, rsi
        mov rbx, qword[rcx]
        lea r14, [rules+40]
        xor r15d, r15d
objtool_LBB2_422:
        movsxd rax, dword[rule_count]
        cmp r15, rax
        jge objtool_LBB2_426
        cmp dword[r14 - 40], 14
        jne objtool_LBB2_425
        mov rdi, qword[r14 - 24]
        mov rsi, qword[r14 - 8]
        mov edx, dword[r14]
        call publish
        test eax, eax
        je objtool_LBB2_429
objtool_LBB2_425:
        inc r15
        add r14, 48
        jmp objtool_LBB2_422
objtool_LBB2_426:
        cmp byte[rbp - 48], 0
        lea r15, [rules]
        jne objtool_LBB2_428
        mov edx, dword[used]
        mov rdi, qword[rbp - 72]
        mov rsi, rbx
        call publish
        lea rbx, [objtool_L_str_90]
        test eax, eax
        je objtool_LBB2_431
objtool_LBB2_428:
        xor ebx, ebx
        jmp objtool_LBB2_431
objtool_LBB2_429:
        lea rbx, [objtool_L_str_89]
objtool_LBB2_430:
        lea r15, [rules]
objtool_LBB2_431:
        cmp dword[name_conflict], 0
        lea rax, [objtool_L_str_9]
        cmovne rbx, rax
        test rbx, rbx
        mov r12, qword[rbp - 56]
        je objtool_LBB2_433
        mov rdi, qword[rbp - 136]
        call print
        lea r14, [objtool_L_str_2]
        mov rdi, r14
        call print
        lea rax, [files]
        mov rdi, qword[rax + 8*r12]
        call print
        mov rdi, r14
        call print
        mov rdi, rbx
        call print
        lea rdi, [objtool_L_str_3]
        call print
        push 1
        pop r13
objtool_LBB2_433:
        inc r12
        jmp objtool_LBB2_253
objtool_LBB2_434:
        lea rbx, [objtool_L_str_94]
        cmp r14d, dword[rbp - 112]
        jb objtool_LBB2_419
        mov rdi, qword[rbp - 88]
        mov ebx, dword[rbp - 112]
        mov esi, ebx
        call gnu_read
        mov ecx, eax
        mov eax, r14d
        sub eax, ebx
        xor edx, edx
        div ebx
        lea rbx, [objtool_L_str_94]
        cmp ecx, eax
        ja objtool_LBB2_419
        lea eax, [rcx + 1]
        mov edx, dword[rbp - 112]
        imul eax, edx
        mov ebx, edx
        add rbx, qword[rbp - 88]
        mov r12d, ecx
        xor r13d, r13d
objtool_LBB2_437:
        mov r15d, eax
        cmp r13, r12
        jae objtool_LBB2_457
        cmp eax, r14d
        jae objtool_LBB2_457
        mov rax, qword[rbp - 88]
        cmp byte[rax + r15], 0
        je objtool_LBB2_418
        mov esi, dword[rbp - 112]
        mov edi, esi
        imul edi, r13d
        add rdi, rbx
        call gnu_read
        mov edi, eax
        call ar_target
        test eax, eax
        je objtool_LBB2_418
objtool_LBB2_441:
        cmp r14, r15
        je objtool_LBB2_418
        mov rax, qword[rbp - 88]
        cmp byte[rax + r15], 0
        je objtool_LBB2_444
        inc r15
        jmp objtool_LBB2_441
objtool_LBB2_444:
        inc r15d
        inc r13
        mov eax, r15d
        jmp objtool_LBB2_437
objtool_LBB2_445:
        xor ebx, ebx
objtool_LBB2_446:
        cmp ebx, r12d
        mov rcx, qword[rbp - 64]
        mov rdx, qword[rbp - 80]
        jae objtool_LBB2_459
        mov eax, ebx
        cmp dword[rbp - 96], 8
        jne objtool_LBB2_449
        cmp dword[rcx + rax + 4], 0
        jne objtool_LBB2_418
objtool_LBB2_449:
        mov ecx, dword[rcx + rax]
        cmp ecx, edx
        jae objtool_LBB2_418
        cmp byte[r13 + rcx], 0
        je objtool_LBB2_418
        test rcx, rcx
        je objtool_LBB2_453
        dec ecx
        cmp byte[r13 + rcx], 0
        jne objtool_LBB2_418
objtool_LBB2_453:
        cmp dword[rbp - 96], 8
        jne objtool_LBB2_455
        mov rcx, qword[rbp - 88]
        cmp dword[rcx + rax + 4], 0
        push -1
        pop rdi
        jne objtool_LBB2_456
objtool_LBB2_455:
        mov rcx, qword[rbp - 88]
        mov edi, dword[rcx + rax]
objtool_LBB2_456:
        call ar_target
        add ebx, r15d
        test eax, eax
        je objtool_LBB2_418
        jmp objtool_LBB2_446
objtool_LBB2_457:
        lea rbx, [objtool_L_str_94]
        cmp r13, r12
        jb objtool_LBB2_419
        cmp eax, r14d
        jne objtool_LBB2_554
objtool_LBB2_459:
        mov rdi, qword[ar_stage]
        test rdi, rdi
        jne objtool_LBB2_461
        mov edi, 67108864
        call workspace
        mov rdi, rax
        mov qword[ar_stage], rax
        lea rbx, [objtool_L_str_95]
        test rax, rax
        je objtool_LBB2_419
objtool_LBB2_461:
        mov rsi, qword[archive+8]
        test rsi, rsi
        mov qword[rbp - 184], rdi
        je objtool_LBB2_463
        add rsi, -60
        mov ebx, dword[archive+20]
        mov edx, ebx
        mov r14, rdi
        call ar_header
        lea rdi, [r14 + 60]
        mov rsi, qword[archive+8]
        mov rdx, rbx
        call memcpy
        mov eax, ebx
        and eax, 1
        lea r9d, [rbx + rax]
        add r9d, 60
        jmp objtool_LBB2_464
objtool_LBB2_463:
        xor r9d, r9d
objtool_LBB2_464:
        xor edi, edi
        push 8
        pop rbx
objtool_LBB2_465:
        mov eax, dword[archive+24]
        mov r14d, r9d
        cmp rdi, rax
        mov qword[rbp - 88], r9
        jae objtool_LBB2_499
        imul rax, rdi, 36
        lea rdx, [archive]
        mov r12d, dword[rax + rdx + 52]
        mov ecx, dword[rax + rdx + 64]
        mov r8, qword[rbp - 120]
        lea rsi, [r8 + r12]
        lea r10, [rcx + rsi + 60]
        mov qword[source_bytes], r10
        mov ebx, dword[rax + rdx + 56]
        mov dword[input_size], ebx
        cmp ebx, 4
        mov qword[rbp - 80], rdi
        jb objtool_LBB2_468
        mov edx, dword[r10]
        cmp edx, 1179403647
        sete cl
        jmp objtool_LBB2_470
objtool_LBB2_468:
        cmp ebx, 2
        jb objtool_LBB2_471
        movzx edx, word[r10]
        xor ecx, ecx
objtool_LBB2_470:
        cmp dx, -31132
        sete r13b
        jmp objtool_LBB2_472
objtool_LBB2_471:
        xor ecx, ecx
        xor r13d, r13d
objtool_LBB2_472:
        lea rdx, [archive]
        lea r15, [rax + rdx]
        add r15, 52
        mov edi, ecx
        or dil, r13b
        test dil, 1
        je objtool_LBB2_478
        mov qword[rbp - 104], r12
        mov qword[rbp - 64], r14
        mov eax, dword[input_format]
        cmp eax, 3
        sete dl
        cmp eax, 2
        sete al
        test cl, dl
        jne objtool_LBB2_514
        mov byte[rbp - 112], dil
        and al, r13b
        jne objtool_LBB2_514
        mov r12, rsi
        mov r14, r9
        xor edi, edi
        call rewrite_object
        test rax, rax
        jne objtool_LBB2_515
        mov r10, qword[result_bytes]
        mov ebx, dword[used]
        test r13b, r13b
        mov r9, r14
        mov rsi, r12
        mov dil, byte[rbp - 112]
        je objtool_LBB2_479
        mov byte[r15 + 32], 1
        mov ecx, dword[r10 + 8]
        mov dword[r15 + 20], ecx
        mov eax, dword[r10 + 12]
        mov dword[r15 + 24], eax
        imul eax, eax, 18
        add eax, ecx
        mov r8, qword[rbp - 120]
        mov r14, qword[rbp - 64]
        mov r12, qword[rbp - 104]
        jmp objtool_LBB2_482
objtool_LBB2_478:
        cmp byte[r15 + 33], 0
        je objtool_LBB2_483
        jmp objtool_LBB2_513
objtool_LBB2_479:
        movzx eax, word[symtab]
        test rax, rax
        mov r8, qword[rbp - 120]
        mov r14, qword[rbp - 64]
        mov r12, qword[rbp - 104]
        je objtool_LBB2_483
        lea rcx, [new_index]
        movzx ecx, word[rcx + 2*rax]
        test rcx, rcx
        je objtool_LBB2_483
        shl ecx, 6
        lea r11, [new_sections]
        mov eax, dword[rcx + r11 + 24]
        mov dword[r15 + 20], eax
        mov rax, qword[rcx + r11 + 32]
        xor edx, edx
        push 24
        pop rdi
        div rdi
        mov dil, byte[rbp - 112]
        mov dword[r15 + 24], eax
        mov eax, dword[rcx + r11 + 40]
        shl rax, 6
        mov eax, dword[rax + r11 + 24]
objtool_LBB2_482:
        mov dword[r15 + 28], eax
objtool_LBB2_483:
        add r8, r12
        add r8, 60
        mov eax, dword[archive+48]
        mov r13d, ebx
        neg r13d
        and r13d, 7
        test eax, eax
        cmove r13d, eax
        test dil, 1
        mov eax, 0
        cmove r13d, eax
        mov edx, dword[r15 + 12]
        test edx, edx
        cmove r8, rsi
        cmp dword[archive+44], 0
        je objtool_LBB2_485
        mov eax, dword[r15 + 16]
        push 4
        pop rdx
        sub edx, r9d
        sub edx, eax
        and edx, 7
        add edx, eax
        mov dword[r15 + 12], edx
objtool_LBB2_485:
        add edx, r13d
        add edx, ebx
        mov eax, edx
        and eax, 1
        lea r12d, [rax + rdx]
        add r12d, 60
        mov eax, 67108864
        sub eax, r9d
        cmp r12d, eax
        ja objtool_LBB2_512
        mov qword[rbp - 104], r8
        mov qword[rbp - 112], r10
        mov dword[r15 + 8], r9d
        mov rax, qword[ar_stage]
        mov qword[rbp - 184], rax
        add r14, rax
        mov rdi, r14
        call ar_header
        cmp dword[r15 + 12], 0
        je objtool_LBB2_494
        mov rdi, r14
        lea rsi, [objtool_L_str_99]
        mov qword[rbp - 64], r14
        push 3
        pop r14
        mov rdx, r14
        call memcpy
        mov rax, qword[rbp - 64]
        lea rdi, [rax + 3]
        mov rax, r14
        mov r14, qword[rbp - 64]
objtool_LBB2_488:
        cmp rax, 16
        je objtool_LBB2_490
        mov byte[r14 + rax], 32
        inc rax
        jmp objtool_LBB2_488
objtool_LBB2_490:
        mov esi, dword[r15 + 12]
        call ar_decimal
        lea rdi, [r14 + 60]
        mov qword[rbp - 96], rbx
        mov rbx, r14
        mov r14d, dword[r15 + 16]
        mov rsi, qword[rbp - 104]
        mov rdx, r14
        call memcpy
        lea rax, [rbx + r14]
        add rax, 60
        mov rbx, qword[rbp - 96]
        mov ecx, dword[r15 + 12]
        sub ecx, r14d
        xor edx, edx
        mov rsi, qword[rbp - 112]
objtool_LBB2_491:
        cmp rcx, rdx
        je objtool_LBB2_493
        mov byte[rax + rdx], 0
        inc rdx
        jmp objtool_LBB2_491
objtool_LBB2_493:
        mov eax, dword[r15 + 12]
        mov r14, qword[rbp - 64]
        jmp objtool_LBB2_495
objtool_LBB2_494:
        xor eax, eax
        mov rsi, qword[rbp - 112]
objtool_LBB2_495:
        lea rdi, [r14 + rax]
        add rdi, 60
        mov ebx, ebx
        mov rdx, rbx
        call memcpy
        mov eax, dword[r15 + 12]
        add rax, r14
        add rax, 60
        add rax, rbx
        mov ecx, r13d
        xor edx, edx
        push 8
        pop rbx
        mov rsi, qword[rbp - 88]
        mov rdi, qword[rbp - 80]
objtool_LBB2_496:
        cmp rcx, rdx
        je objtool_LBB2_498
        mov byte[rax + rdx], 10
        inc rdx
        jmp objtool_LBB2_496
objtool_LBB2_498:
        add r12d, esi
        inc rdi
        mov r9d, r12d
        jmp objtool_LBB2_465
objtool_LBB2_499:
        mov qword[rbp - 64], r14
        mov r14, qword[result_bytes]
        mov rdi, r14
        lea rsi, [objtool_L_str_88]
        push 8
        pop rdx
        call memcpy
        cmp qword[archive], 0
        mov r15d, ebx
        je objtool_LBB2_569
        test byte[all], 1
        mov r15d, ebx
        jne objtool_LBB2_569
        cmp dword[dwo], 2
        mov r15d, ebx
        je objtool_LBB2_569
        mov eax, dword[archive+28]
        mov qword[rbp - 240], r14
        lea rdi, [r14 + 8]
        mov ecx, dword[archive+36]
        mov qword[rbp - 128], rcx
        mov edx, dword[archive+32]
        mov qword[rbp - 160], rax
        test rax, rax
        mov qword[rbp - 192], rdi
        je objtool_LBB2_517
        mov rax, qword[rbp - 120]
        lea r14, [rax + 8]
        add edx, 60
        mov rsi, r14
        call memcpy
        mov edx, dword[archive+32]
        mov eax, edx
        and eax, 7
        cmp eax, 4
        je objtool_LBB2_517
        test edx, edx
        push 60
        pop rax
        mov ecx, 0
        cmove rax, rcx
        push 16
        pop rcx
        cmove edx, ecx
        add r14, rax
        mov rcx, qword[rbp - 120]
        add rcx, rax
        add rcx, 7
        mov r8, qword[rbp - 240]
objtool_LBB2_505:
        mov rax, rdx
        sub rdx, 1
        jb objtool_LBB2_509
        movzx esi, byte[rcx + rax]
        cmp rsi, 47
        ja objtool_LBB2_508
        mov rdi, 140741783322625
        bt rdi, rsi
        jb objtool_LBB2_505
objtool_LBB2_508:
        lea rbx, [objtool_L_str_100]
        cmp rax, 20
        ja objtool_LBB2_419
objtool_LBB2_509:
        mov dword[archive+32], 20
        lea rdi, [r8 + 68]
        xor ecx, ecx
objtool_LBB2_510:
        cmp rcx, 20
        je objtool_LBB2_516
        mov byte[rdi + rcx], 0
        inc rcx
        jmp objtool_LBB2_510
objtool_LBB2_512:
        lea rbx, [objtool_L_str_98]
        jmp objtool_LBB2_419
objtool_LBB2_513:
        lea rbx, [objtool_L_str_97]
        jmp objtool_LBB2_419
objtool_LBB2_514:
        lea rbx, [objtool_L_str_96]
        jmp objtool_LBB2_419
objtool_LBB2_515:
        mov rbx, rax
        jmp objtool_LBB2_419
objtool_LBB2_516:
        mov rsi, r14
        mov rdx, rax
        call memcpy
        mov rdi, qword[rbp - 192]
        lea rsi, [objtool_L_str_107]
        push 16
        pop rdx
        call memcpy
        mov edx, dword[archive+32]
objtool_LBB2_517:
        mov eax, edx
        mov rcx, qword[rbp - 240]
        add rax, rcx
        add rax, 68
        mov qword[rbp - 232], rax
        mov rax, qword[new_symbols]
        mov qword[rbp - 96], rax
        mov rax, qword[rbp - 184]
        add rax, 60
        mov qword[rbp - 176], rax
        mov eax, dword[archive+24]
        mov qword[rbp - 168], rax
        xor eax, eax
        xor r13d, r13d
        mov qword[rbp - 80], 0
objtool_LBB2_518:
        cmp rax, qword[rbp - 168]
        jae objtool_LBB2_540
        mov qword[rbp - 144], rax
        imul rax, rax, 36
        lea rcx, [archive]
        lea r14, [rax + rcx]
        add r14, 52
        mov eax, dword[r14 + 8]
        mov ecx, dword[r14 + 12]
        add rax, qword[rbp - 176]
        add rcx, rax
        mov r15d, dword[r14 + 20]
        add r15, rcx
        mov eax, dword[r14 + 28]
        add rax, rcx
        mov qword[rbp - 112], rax
        mov esi, dword[r14 + 24]
        xor r12d, r12d
        mov dword[rbp - 104], esi
objtool_LBB2_520:
        cmp r12d, esi
        jae objtool_LBB2_538
        cmp byte[r14 + 32], 0
        je objtool_LBB2_526
        imul edi, r12d, 18
        movzx eax, byte[r15 + rdi + 17]
        add r12d, eax
        inc r12d
        movzx eax, word[r15 + rdi + 12]
        cmp byte[r15 + rdi + 16], 2
        setne cl
        cmp ax, -2
        sete dl
        or dl, cl
        jne objtool_LBB2_535
        add rdi, r15
        test ax, ax
        jne objtool_LBB2_525
        cmp dword[rdi + 8], 0
        je objtool_LBB2_535
objtool_LBB2_525:
        mov rsi, qword[rbp - 112]
        mov edx, dword[rsi]
        lea rcx, [rbp - 212]
        call coff_symbol
        mov rbx, rax
        test rax, rax
        jne objtool_LBB2_531
        jmp objtool_LBB2_539
objtool_LBB2_526:
        mov eax, r12d
        inc r12d
        imul rax, rax, 24
        cmp word[r15 + rax + 6], 0
        je objtool_LBB2_535
        movzx ecx, byte[r15 + rax + 4]
        mov edx, ecx
        and edx, 15
        add edx, -3
        cmp edx, 2
        jb objtool_LBB2_535
        shr ecx, 4
        cmp ecx, 10
        ja objtool_LBB2_535
        mov edx, 1030
        bt edx, ecx
        jae objtool_LBB2_535
        add rax, r15
        mov ebx, dword[rax]
        add rbx, qword[rbp - 112]
objtool_LBB2_531:
        cmp byte[rbx], 0
        je objtool_LBB2_536
        mov rdi, rbx
        call length
        mov rdi, r13
        add r13d, eax
        inc r13d
        cmp r13d, 67108864
        mov rdx, qword[rbp - 80]
        ja objtool_LBB2_539
        cmp edx, 8388608
        je objtool_LBB2_539
        inc eax
        mov ecx, edx
        inc edx
        mov qword[rbp - 80], rdx
        mov edx, dword[r14 + 8]
        mov rsi, qword[rbp - 96]
        mov dword[rsi + 8*rcx], edi
        mov dword[rsi + 8*rcx + 4], edx
        mov edi, edi
        add rdi, qword[rbp - 120]
        mov edx, eax
        mov rsi, rbx
        call memcpy
        jmp objtool_LBB2_537
objtool_LBB2_535:
        jmp objtool_LBB2_520
objtool_LBB2_536:
objtool_LBB2_537:
        mov esi, dword[rbp - 104]
        jmp objtool_LBB2_520
objtool_LBB2_538:
        mov rax, qword[rbp - 144]
        inc rax
        jmp objtool_LBB2_518
objtool_LBB2_539:
        lea rbx, [objtool_L_str_100]
        jmp objtool_LBB2_419
objtool_LBB2_540:
        mov qword[rbp - 224], r13
        cmp qword[rbp - 160], 0
        je objtool_LBB2_542
        mov rax, qword[rbp - 80]
        lea r14d, [rax + 1]
        imul r14d, dword[rbp - 160]
        add r14d, r14d
        jmp objtool_LBB2_543
objtool_LBB2_542:
        mov rax, qword[rbp - 80]
        lea r14d, [rax + 1]
        imul r14d, dword[rbp - 128]
objtool_LBB2_543:
        mov ecx, dword[archive+32]
        mov rax, qword[rbp - 224]
        lea edx, [r14 + rax]
        mov dword[rbp - 244], ecx
        add edx, ecx
        push 4
        pop rax
        mov ecx, eax
        sub ecx, edx
        and ecx, 7
        cmp qword[rbp - 160], 0
        mov eax, 0
        cmove ecx, eax
        mov qword[rbp - 256], rcx
        add edx, ecx
        mov eax, edx
        and eax, 1
        lea esi, [rax + rdx]
        add esi, 68
        lea rbx, [objtool_L_str_100]
        cmp esi, 67108864
        ja objtool_LBB2_419
        add eax, edx
        mov ecx, 67108796
        sub ecx, eax
        lea rbx, [objtool_L_str_100]
        cmp dword[rbp - 88], ecx
        ja objtool_LBB2_419
        mov dword[rbp - 144], esi
        mov rax, qword[rbp - 160]
        test rax, rax
        mov rdi, qword[rbp - 192]
        mov rsi, rdi
        cmove rsi, rax
        mov r15, rdi
        call ar_header
        cmp dword[archive+40], 0
        mov eax, dword[rbp - 80]
        mov qword[rbp - 104], rax
        je objtool_LBB2_552
        mov rax, qword[rbp - 80]
        mov ebx, eax
        shr ebx, 1
objtool_LBB2_547:
        dec ebx
        cmp ebx, -1
        je objtool_LBB2_549
        mov rdi, qword[rbp - 96]
        mov esi, ebx
        mov rdx, qword[rbp - 80]
        mov rcx, qword[rbp - 120]
        call ar_sift
        jmp objtool_LBB2_547
objtool_LBB2_549:
        mov rbx, qword[rbp - 104]
objtool_LBB2_550:
        cmp rbx, 2
        jb objtool_LBB2_552
        mov rdi, qword[rbp - 96]
        mov rax, qword[rdi]
        dec rbx
        mov ecx, ebx
        mov rdx, qword[rdi + 8*rcx]
        mov qword[rdi], rdx
        mov qword[rdi + 8*rcx], rax
        xor esi, esi
        mov edx, ebx
        mov rcx, qword[rbp - 120]
        call ar_sift
        jmp objtool_LBB2_550
objtool_LBB2_552:
        mov r12d, r14d
        cmp qword[rbp - 160], 0
        je objtool_LBB2_556
        mov rbx, qword[rbp - 160]
        lea eax, [rbx + rbx]
        mov rdx, qword[rbp - 80]
        mov qword[rbp - 176], rax
        imul edx, eax
        mov r14, qword[rbp - 232]
        mov rdi, r14
        mov esi, ebx
        call bsd_put
        lea rdi, [r14 + r12]
        sub rdi, rbx
        mov esi, ebx
        mov rdx, qword[rbp - 224]
        call bsd_put
        mov qword[rbp - 192], rbx
        jmp objtool_LBB2_559
objtool_LBB2_554:
        inc eax
        lea rbx, [objtool_L_str_94]
        cmp eax, r14d
        jne objtool_LBB2_419
        mov rax, qword[rbp - 88]
        cmp byte[rax + r15], 0
        lea rbx, [objtool_L_str_94]
        jne objtool_LBB2_419
        jmp objtool_LBB2_459
objtool_LBB2_556:
        cmp dword[rbp - 128], 8
        jne objtool_LBB2_558
        mov rdi, r15
        lea rsi, [objtool_L_str_101]
        push 7
        pop rdx
        call memcpy
objtool_LBB2_558:
        mov rdi, qword[rbp - 232]
        mov rsi, qword[rbp - 128]
        mov rdx, qword[rbp - 80]
        call gnu_put
        mov qword[rbp - 176], 0
        mov qword[rbp - 192], 0
objtool_LBB2_559:
        mov rcx, qword[rbp - 232]
        mov rax, qword[rbp - 192]
        add rax, rcx
        mov qword[rbp - 272], rax
        mov rax, qword[rbp - 128]
        add rax, rcx
        mov qword[rbp - 264], rax
        add r12, rcx
        xor ecx, ecx
        mov dword[rbp - 80], 0
        xor r13d, r13d
        xor ebx, ebx
        mov qword[rbp - 168], r12
objtool_LBB2_560:
        cmp qword[rbp - 104], r13
        je objtool_LBB2_565
        mov rax, qword[rbp - 96]
        mov r14d, dword[rax + 8*r13 + 4]
        add r14d, dword[rbp - 144]
        cmp qword[rbp - 160], 0
        mov qword[rbp - 112], rcx
        je objtool_LBB2_563
        mov r15d, ecx
        add r15, qword[rbp - 272]
        mov rdi, r15
        mov r12, qword[rbp - 160]
        mov esi, r12d
        mov edx, ebx
        call bsd_put
        add r15, qword[rbp - 192]
        mov rdi, r15
        mov esi, r12d
        mov edx, r14d
        call bsd_put
        jmp objtool_LBB2_564
objtool_LBB2_563:
        mov edi, dword[rbp - 80]
        add rdi, qword[rbp - 264]
        mov rsi, qword[rbp - 128]
        mov edx, r14d
        call gnu_put
objtool_LBB2_564:
        mov rax, qword[rbp - 96]
        mov r14d, dword[rax + 8*r13]
        add r14, qword[rbp - 120]
        mov rdi, r14
        call length
        mov r15d, eax
        lea edx, [r15 + 1]
        mov edi, ebx
        mov r12, qword[rbp - 168]
        add rdi, r12
        mov rsi, r14
        call memcpy
        add ebx, r15d
        inc ebx
        inc r13
        mov eax, dword[rbp - 80]
        add eax, dword[rbp - 128]
        mov dword[rbp - 80], eax
        mov rcx, qword[rbp - 112]
        add ecx, dword[rbp - 176]
        jmp objtool_LBB2_560
objtool_LBB2_565:
        mov eax, dword[rbp - 224]
        add r12, rax
        mov rcx, qword[rbp - 256]
        add ecx, dword[rbp - 244]
        sub ecx, dword[archive+32]
        xor eax, eax
objtool_LBB2_566:
        cmp rcx, rax
        je objtool_LBB2_568
        mov byte[r12 + rax], 0
        inc rax
        jmp objtool_LBB2_566
objtool_LBB2_568:
        mov r14, qword[rbp - 240]
        mov r15d, dword[rbp - 144]
objtool_LBB2_569:
        mov eax, 67108864
        sub eax, r15d
        lea rbx, [objtool_L_str_100]
        cmp dword[rbp - 88], eax
        mov rsi, qword[rbp - 184]
        ja objtool_LBB2_419
        mov eax, r15d
        add r14, rax
        mov rdi, r14
        mov rdx, qword[rbp - 64]
        call memcpy
        mov rax, qword[rbp - 88]
        add eax, r15d
        mov dword[used], eax
        xor ebx, ebx
        jmp objtool_LBB2_419
objtool_LBB2_571:
        cmp dword[rbp - 56], 0
        lea rax, [objtool_L_str_6]
        lea rdi, [objtool_L_str_5]
        cmove rdi, rax
        call print
        lea rdi, [objtool_L_str_7]
        call print
        test ebx, ebx
        setne al
        and r15b, al
        movzx r13d, r15b
        jmp objtool_LBB2_245
objtool_LBB2_572:
        cmp eax, 2
        jne objtool_LBB2_575
        mov dword[file_count], 1
        mov rax, qword[files+8]
        mov qword[output_path], rax
        jmp objtool_LBB2_576
objtool_LBB2_574:
        lea rdi, [objtool_L_str_8]
        jmp objtool_LBB2_244
objtool_LBB2_575:
        jg objtool_LBB2_242
objtool_LBB2_576:
        push 1
        pop r12
        cmp byte[all], 0
        jne objtool_LBB2_578
        test byte[unused], 1
        je objtool_LBB2_242
objtool_LBB2_578:
        mov byte[debug], 1
        jmp objtool_LBB2_242
objtool_LBB2_579:
        xor r12d, r12d
        jmp objtool_LBB2_241
objtool_LBB2_580:
        lea rax, [objtool_L_str_73]
        mov qword[option_error], rax
        jmp objtool_LBB2_241
objtool_LBB2_581:
        cmp dword[rbp - 48], 6
        lea rax, [objtool_L_str_65]
        lea rcx, [objtool_L_str_66]
        cmove rcx, rax
        cmp dword[rbp - 56], 0
        mov qword[option_error], rcx
        lea rax, [objtool_L_str_1]
        lea rdi, [objtool_L_str]
        cmove rdi, rax
        push 1
        pop r13
        jmp objtool_LBB2_243
print:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov rbx, rdi
        call length
        mov r14d, eax
objtool_LBB3_1:
        test r14, r14
        je objtool_LBB3_3
        mov rdi, rbx
        mov rsi, r14
        call console_out
        add rbx, rax
        sub r14, rax
        test rax, rax
        jg objtool_LBB3_1
objtool_LBB3_3:
        pop rbx
        pop r14
        pop rbp
        ret
workspace:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov edx, edi
        xor ebx, ebx
        push 10
        pop rdi
        push 92
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call object_call
        test rax, rax
        cmovs rax, rbx
        add rsp, 8
        pop rbx
        pop rbp
        ret
same:
        push rbp
        mov rbp, rsp
        xor eax, eax
objtool_LBB5_1:
        mov cl, byte[rdi + rax]
        mov dl, byte[rsi + rax]
        test cl, cl
        je objtool_LBB5_4
        cmp cl, dl
        jne objtool_LBB5_4
        inc rax
        jmp objtool_LBB5_1
objtool_LBB5_4:
        xor eax, eax
        cmp cl, dl
        sete al
        pop rbp
        ret
split:
        push rbp
        mov rbp, rsp
        mov rax, rdi
objtool_LBB6_1:
        mov cl, byte[rax]
        inc rax
        test cl, cl
        je objtool_LBB6_3
        cmp cl, sil
        jne objtool_LBB6_1
objtool_LBB6_3:
        test cl, cl
        je objtool_LBB6_4
        mov byte[rax - 1], 0
        jmp objtool_LBB6_6
objtool_LBB6_4:
        xor eax, eax
objtool_LBB6_6:
        pop rbp
        ret
format_code:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
        lea rsi, [objtool_L_str_61]
        call same
        test eax, eax
        je objtool_LBB7_3
        push 1
        jmp objtool_LBB7_2
objtool_LBB7_3:
        lea rsi, [objtool_L_str_62]
        mov rdi, rbx
        call same
        test eax, eax
        je objtool_LBB7_5
        push 2
        jmp objtool_LBB7_2
objtool_LBB7_5:
        lea rsi, [objtool_L_str_63]
        mov rdi, rbx
        call same
        test eax, eax
        je objtool_LBB7_7
        push 3
objtool_LBB7_2:
        pop rax
objtool_LBB7_8:
        add rsp, 8
        pop rbx
        pop rbp
        ret
objtool_LBB7_7:
        lea rsi, [objtool_L_str_64]
        mov rdi, rbx
        call same
        xor ecx, ecx
        cmp eax, 1
        setae cl
        lea eax, [4*rcx - 1]
        jmp objtool_LBB7_8
length:
        push rbp
        mov rbp, rsp
        push -1
        pop rax
objtool_LBB8_1:
        inc eax
        cmp byte[rdi + rax], 0
        jne objtool_LBB8_1
        pop rbp
        ret
find_rule:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov qword[rbp - 56], rsi
        mov r14d, edi
        cmp byte[wildcard], 1
        jne objtool_LBB9_1
        mov eax, r14d
        and eax, 14
        cmp eax, 4
        sete al
        lea ecx, [r14 - 7]
        cmp ecx, 5
        setb r12b
        or r12b, al
        jmp objtool_LBB9_3
objtool_LBB9_1:
        xor r12d, r12d
objtool_LBB9_3:
        mov ebx, dword[rule_count]
        lea rcx, [rules]
        mov qword[rbp - 48], 0
objtool_LBB9_4:
        mov r13, rbx
        dec rbx
        imul rax, r13, 48
        lea r15, [rax + rcx]
        add r15, -48
objtool_LBB9_5:
        test r13d, r13d
        jle objtool_LBB9_20
        dec r13
        cmp dword[r15], r14d
        jne objtool_LBB9_12
        mov rdi, qword[r15 + 8]
        test r12b, r12b
        je objtool_LBB9_14
        cmp byte[rdi], 33
        jne objtool_LBB9_11
        inc rdi
        mov rsi, qword[rbp - 56]
        call pattern_match
        test eax, eax
        jne objtool_LBB9_10
        jmp objtool_LBB9_12
objtool_LBB9_14:
        cmp r14d, 3
        ja objtool_LBB9_18
        cmp r14d, 2
        je objtool_LBB9_18
        mov rsi, qword[rbp - 56]
        call pattern_match
        test eax, eax
        jne objtool_LBB9_17
        jmp objtool_LBB9_12
objtool_LBB9_11:
        cmp qword[rbp - 48], 0
        je objtool_LBB9_13
        jmp objtool_LBB9_12
objtool_LBB9_18:
        mov rsi, qword[rbp - 56]
        call same
        test eax, eax
        jne objtool_LBB9_19
objtool_LBB9_12:
        dec rbx
        add r15, -48
        jmp objtool_LBB9_5
objtool_LBB9_13:
        mov rsi, qword[rbp - 56]
        call pattern_match
        test eax, eax
        mov eax, 0
        cmove r15, rax
        mov qword[rbp - 48], r15
        lea rcx, [rules]
        jmp objtool_LBB9_4
objtool_LBB9_17:
        mov qword[rbp - 48], r15
        jmp objtool_LBB9_20
objtool_LBB9_10:
        mov qword[rbp - 48], 0
        jmp objtool_LBB9_20
objtool_LBB9_19:
        imul rax, r13, 48
        lea rcx, [rules]
        add rcx, rax
        mov qword[rbp - 48], rcx
objtool_LBB9_20:
        mov rax, qword[rbp - 48]
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
rule:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 40
        xor r15d, r15d
        test rsi, rsi
        je objtool_LBB10_57
        mov rbx, rsi
        cmp byte[rsi], 0
        je objtool_LBB10_57
        mov r14d, edi
        cmp edi, 1
        ja objtool_LBB10_9
        mov eax, dword[rule_count]
        xor r12d, r12d
        test eax, eax
        cmovle eax, r12d
        imul r13, rax, 48
        lea r15, [rules]
objtool_LBB10_4:
        cmp r13, r12
        je objtool_LBB10_9
        mov eax, dword[r12 + r15]
        xor eax, r14d
        cmp eax, 1
        jne objtool_LBB10_7
        mov rsi, qword[r12 + r15 + 8]
        mov rdi, rbx
        call same
        test eax, eax
        jne objtool_LBB10_8
objtool_LBB10_7:
        add r12, 48
        jmp objtool_LBB10_4
objtool_LBB10_9:
        mov eax, r14d
        and eax, 14
        mov dword[rbp - 48], eax
        cmp eax, 4
        setne al
        lea ecx, [r14 - 12]
        mov dword[rbp - 60], ecx
        cmp ecx, -5
        setb cl
        movsxd rdx, dword[rule_count]
        mov qword[rbp - 56], rdx
        test al, cl
        je objtool_LBB10_10
objtool_LBB10_15:
        cmp dword[rbp - 56], 128
        je objtool_LBB10_46
        cmp r14d, 6
        mov r15d, 0
        jne objtool_LBB10_17
        push 61
        pop rsi
        mov rdi, rbx
        call split
        mov rdi, rbx
        mov rsi, rax
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp rename_pair
objtool_LBB10_10:
        xor r13d, r13d
        mov rcx, qword[rbp - 56]
        test ecx, ecx
        mov eax, 0
        cmovg eax, ecx
        imul r15, rax, 48
        lea r12, [rules]
objtool_LBB10_11:
        cmp r15, r13
        je objtool_LBB10_15
        cmp dword[r13 + r12], r14d
        jne objtool_LBB10_14
        mov rsi, qword[r13 + r12 + 8]
        mov rdi, rbx
        call same
        test eax, eax
        jne objtool_LBB10_56
objtool_LBB10_14:
        add r13, 48
        jmp objtool_LBB10_11
objtool_LBB10_17:
        mov rax, qword[rbp - 56]
        imul r13, rax, 48
        lea rdx, [rules]
        mov qword[r13 + rdx + 8], rbx
        mov dword[r13 + rdx], r14d
        or dword[r13 + rdx + 24], -1
        inc eax
        mov dword[rule_count], eax
        mov r12d, dword[rbp - 48]
        cmp r12d, 2
        sete al
        cmp r14d, 12
        setae cl
        or cl, al
        cmp cl, 1
        jne objtool_LBB10_41
        push 61
        pop rsi
        mov rdi, rbx
        call split
        mov rdi, rax
        cmp byte[rbx], 0
        setne al
        test rdi, rdi
        setne cl
        and cl, al
        cmp cl, 1
        jne objtool_LBB10_57
        cmp byte[rdi], 0
        je objtool_LBB10_57
        lea rdx, [rules]
        add r13, rdx
        mov qword[rbp - 72], r13
        mov qword[r13 + 16], rdi
        mov r13, rdi
        cmp r14d, 3
        je objtool_LBB10_23
        cmp r14d, 2
        jne objtool_LBB10_59
        push 44
        pop rsi
        mov r13, rdi
        call split
        mov rdi, r13
        mov r13, rax
objtool_LBB10_23:
        cmp byte[rdi], 0
        je objtool_LBB10_57
        test r13, r13
        je objtool_LBB10_48
        xor r12d, r12d
        mov dword[rbp - 44], 0
objtool_LBB10_26:
        mov rdi, r13
        push 44
        pop rsi
        call split
        mov r15, rax
        mov rdi, r13
        lea rsi, [objtool_L_str_77]
        call same
        test eax, eax
        je objtool_LBB10_32
        or r12d, 2
        jmp objtool_LBB10_28
objtool_LBB10_32:
        mov rdi, r13
        lea rsi, [objtool_L_str_78]
        call same
        test eax, eax
        je objtool_LBB10_34
        or r12d, 4
        jmp objtool_LBB10_28
objtool_LBB10_34:
        mov rdi, r13
        lea rsi, [objtool_L_str_79]
        call same
        test eax, eax
        je objtool_LBB10_36
        or dword[rbp - 44], 1
        jmp objtool_LBB10_28
objtool_LBB10_36:
        mov rdi, r13
        lea rsi, [objtool_L_str_80]
        call same
        test eax, eax
        je objtool_LBB10_38
        or dword[rbp - 44], 2
        jmp objtool_LBB10_28
objtool_LBB10_38:
        mov rdi, r13
        lea rsi, [objtool_L_str_81]
        call same
        test eax, eax
        jne objtool_LBB10_28
        mov rdi, r13
        lea rsi, [objtool_L_str_82]
        call same
        test eax, eax
        je objtool_LBB10_40
objtool_LBB10_28:
        mov r13, r15
        test r15, r15
        jne objtool_LBB10_26
        xor eax, eax
        cmp dword[rbp - 44], 1
        sete al
        or r12d, eax
        mov rax, qword[rbp - 72]
        mov dword[rax + 24], r12d
        lea rdx, [rules]
        mov r12d, dword[rbp - 48]
        jmp objtool_LBB10_30
objtool_LBB10_8:
        lea rax, [objtool_L_str_76]
        mov qword[option_error], rax
objtool_LBB10_46:
        xor r15d, r15d
        jmp objtool_LBB10_57
objtool_LBB10_59:
        cmp byte[rdi], 0
        je objtool_LBB10_57
objtool_LBB10_30:
        cmp r14d, 14
        jne objtool_LBB10_41
        inc dword[dumps]
        jmp objtool_LBB10_56
objtool_LBB10_41:
        cmp r12d, 12
        jne objtool_LBB10_48
        mov byte[editing], 1
        xor r15d, r15d
        mov rax, qword[rbp - 56]
        test eax, eax
        cmovle eax, r15d
        imul r12, rax, 48
objtool_LBB10_43:
        cmp r12, r15
        je objtool_LBB10_48
        mov eax, dword[r15 + rdx]
        and eax, -2
        cmp eax, 12
        jne objtool_LBB10_47
        mov rsi, qword[r15 + rdx + 8]
        mov rdi, rbx
        mov r13, rdx
        call same
        mov rdx, r13
        test eax, eax
        jne objtool_LBB10_46
objtool_LBB10_47:
        add r15, 48
        jmp objtool_LBB10_43
objtool_LBB10_48:
        cmp r14d, 9
        je objtool_LBB10_54
        cmp r14d, 5
        je objtool_LBB10_52
        test r14d, r14d
        jne objtool_LBB10_53
        mov byte[only], 1
        jmp objtool_LBB10_56
objtool_LBB10_52:
        mov byte[keep], 1
        jmp objtool_LBB10_56
objtool_LBB10_54:
        mov byte[keep_global], 1
        jmp objtool_LBB10_55
objtool_LBB10_53:
        cmp dword[rbp - 60], -5
        jb objtool_LBB10_56
objtool_LBB10_55:
        mov byte[elf_rules], 1
objtool_LBB10_56:
        push 1
        pop r15
objtool_LBB10_57:
        mov eax, r15d
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
objtool_LBB10_40:
        mov rax, qword[rbp - 72]
        or dword[rax + 24], -1
        jmp objtool_LBB10_46
starts:
        push rbp
        mov rbp, rsp
        xor eax, eax
objtool_LBB11_1:
        mov cl, byte[rsi + rax]
        test cl, cl
        je objtool_LBB11_4
        cmp byte[rdi + rax], cl
        jne objtool_LBB11_4
        inc rax
        jmp objtool_LBB11_1
objtool_LBB11_4:
        xor eax, eax
        test cl, cl
        sete al
        pop rbp
        ret
map_field:
        push rbp
        mov rbp, rsp
        mov rcx, qword[rdi]
objtool_LBB12_1:
        mov dl, byte[rcx]
        lea eax, [rdx - 1]
        inc rcx
        cmp al, 32
        jb objtool_LBB12_1
        lea rax, [rcx - 1]
objtool_LBB12_3:
        cmp dl, 33
        jb objtool_LBB12_5
        mov dl, byte[rcx]
        inc rcx
        jmp objtool_LBB12_3
objtool_LBB12_5:
        lea rsi, [rcx - 1]
        test dl, dl
        je objtool_LBB12_6
        mov byte[rsi], 0
        jmp objtool_LBB12_8
objtool_LBB12_6:
        mov rcx, rsi
objtool_LBB12_8:
        mov qword[rdi], rcx
        pop rbp
        ret
rename_pair:
        xor eax, eax
        test rdi, rdi
        je objtool_LBB13_16
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov rbx, rsi
        test rsi, rsi
        je objtool_LBB13_15
        mov r14, rdi
        cmp byte[rdi], 0
        je objtool_LBB13_15
        cmp byte[rbx], 0
        je objtool_LBB13_15
        movsxd rcx, dword[rule_count]
        cmp rcx, 128
        jne objtool_LBB13_5
        lea rcx, [objtool_L_str_73]
        mov qword[option_error], rcx
        jmp objtool_LBB13_15
objtool_LBB13_5:
        xor r13d, r13d
        test ecx, ecx
        mov eax, 0
        mov qword[rbp - 48], rcx
        cmovg eax, ecx
        imul r15, rax, 48
        lea r12, [rules]
objtool_LBB13_6:
        cmp r15, r13
        je objtool_LBB13_13
        cmp dword[r13 + r12], 6
        jne objtool_LBB13_17
        mov rsi, qword[r13 + r12 + 8]
        mov rdi, r14
        call same
        test eax, eax
        jne objtool_LBB13_9
        mov rsi, qword[r13 + r12 + 16]
        mov rdi, rbx
        call same
        test eax, eax
        jne objtool_LBB13_11
objtool_LBB13_17:
        add r13, 48
        jmp objtool_LBB13_6
objtool_LBB13_13:
        mov rcx, qword[rbp - 48]
        imul rax, rcx, 48
        mov qword[rax + r12], 6
        mov qword[rax + r12 + 8], r14
        mov qword[rax + r12 + 16], rbx
        xorps xmm0, xmm0
        movups dqword[rax + r12 + 24], xmm0
        and qword[rax + r12 + 40], 0
        lea eax, [rcx + 1]
        mov dword[rule_count], eax
        mov byte[renaming], 1
        push 1
        pop rax
        jmp objtool_LBB13_15
objtool_LBB13_9:
        lea rax, [objtool_L_str_74]
        jmp objtool_LBB13_12
objtool_LBB13_11:
        lea rax, [objtool_L_str_75]
objtool_LBB13_12:
        mov qword[option_error], rax
        xor eax, eax
objtool_LBB13_15:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
objtool_LBB13_16:
        ret
pattern_match:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        xor r8d, r8d
        push 2
        pop rax
        push 3
        pop rcx
        push 1
        pop rdx
        xor r9d, r9d
objtool_LBB14_1:
        mov r10b, byte[rsi]
objtool_LBB14_3:
        test r10b, r10b
        je objtool_LBB14_32
        movzx r11d, byte[rdi]
        cmp r11d, 42
        jne objtool_LBB14_5
objtool_LBB14_13:
        movzx r8d, byte[rdi + 1]
        inc rdi
        cmp r8d, 42
        je objtool_LBB14_13
        test r8d, r8d
        je objtool_LBB14_15
        mov r8, rdi
        mov r9, rsi
        jmp objtool_LBB14_3
objtool_LBB14_5:
        test r11d, r11d
        je objtool_LBB14_11
        cmp r11d, 63
        je objtool_LBB14_30
        cmp r11d, 91
        je objtool_LBB14_16
        cmp r11d, 92
        jne objtool_LBB14_10
        mov r11b, byte[rdi + 1]
        inc rdi
objtool_LBB14_10:
        cmp r11b, r10b
        jne objtool_LBB14_11
objtool_LBB14_30:
        inc rdi
        inc rsi
        jmp objtool_LBB14_1
objtool_LBB14_16:
        lea rbx, [rdi + 1]
        mov r11b, byte[rdi + 1]
        cmp r11b, 33
        sete r14b
        cmp r11b, 94
        sete r11b
        or r11b, r14b
        movzx r11d, r11b
        mov r15b, byte[r11 + rdi + 1]
        add rdi, 2
        test r11b, r11b
        cmove rdi, rbx
        xor ebx, ebx
objtool_LBB14_17:
        xor r12d, r12d
        cmp r15b, 92
        sete r12b
        mov r14b, byte[rdi + r12]
        test r14b, r14b
        je objtool_LBB14_11
        add rdi, r12
        lea r13, [rdi + 1]
        mov r15b, byte[rdi + 1]
        cmp r15b, 45
        jne objtool_LBB14_19
        movzx r12d, byte[rdi + 2]
        cmp r12d, 93
        je objtool_LBB14_21
        mov r15, rax
        cmp r12d, 92
        jne objtool_LBB14_24
        mov r12b, byte[rdi + 3]
        mov r15, rcx
objtool_LBB14_24:
        test r12b, r12b
        je objtool_LBB14_11
        add rdi, r15
        inc rdi
        mov r15b, byte[rdi]
        jmp objtool_LBB14_26
objtool_LBB14_21:
        mov r15b, 45
objtool_LBB14_19:
        mov rdi, r13
        mov r12d, r14d
objtool_LBB14_26:
        mov r13d, ebx
        cmp r10b, r12b
        ja objtool_LBB14_28
        mov r13d, edx
objtool_LBB14_28:
        cmp r10b, r14b
        cmovae ebx, r13d
        cmp r15b, 93
        jne objtool_LBB14_17
        cmp ebx, r11d
        jne objtool_LBB14_30
objtool_LBB14_11:
        test r8, r8
        je objtool_LBB14_12
        inc r9
        mov rdi, r8
        mov rsi, r9
        jmp objtool_LBB14_1
objtool_LBB14_32:
        mov cl, byte[rdi]
        inc rdi
        cmp cl, 42
        je objtool_LBB14_32
        xor eax, eax
        test cl, cl
        sete al
        jmp objtool_LBB14_34
objtool_LBB14_15:
        push 1
        pop rax
objtool_LBB14_34:
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
objtool_LBB14_12:
        xor eax, eax
        jmp objtool_LBB14_34
snapshot:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        sub rsp, 48
        mov r15d, edx
        mov rbx, rsi
        mov r14, rdi
        push 11
        pop rdi
        push 34
        pop rsi
        lea rcx, [rbp - 80]
        push 40
        pop r8
        mov rdx, r14
        call object_call
        mov rcx, rax
        push -1
        pop rax
        test rcx, rcx
        jne objtool_LBB15_4
        test byte[rbp - 80], 16
        jne objtool_LBB15_4
        mov r12, qword[rbp - 48]
        mov ecx, r15d
        cmp r12, rcx
        ja objtool_LBB15_4
        mov rdi, r14
        mov rsi, rbx
        mov rdx, r12
        call load_bounded
        cmp rax, r12
        push -1
        pop rax
        cmove rax, r12
objtool_LBB15_4:
        add rsp, 48
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
dump_only:
        push rbp
        mov rbp, rsp
        mov ecx, dword[dumps]
        xor eax, eax
        test ecx, ecx
        je objtool_LBB16_3
        cmp ecx, dword[rule_count]
        setne cl
        or cl, byte[elf_rules]
        cmp qword[symbol_prefix], 0
        setne dl
        mov sil, byte[debug]
        or sil, byte[all]
        or sil, byte[unused]
        or sil, byte[locals]
        or dl, cl
        or sil, dl
        cmp dword[dwo], 0
        setne dl
        or dl, byte[temporary]
        or dl, byte[debug_only]
        or dl, sil
        mov ecx, dword[output_format]
        cmp ecx, 1
        sete sil
        or sil, dl
        test sil, 1
        jne objtool_LBB16_3
        xor eax, eax
        cmp ecx, 3
        setne al
objtool_LBB16_3:
        pop rbp
        ret
rewrite_object:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 216
        mov qword[rbp - 64], rdi
        mov r15d, dword[rule_count]
        xor eax, eax
        test r15d, r15d
        cmovle r15d, eax
        imul rcx, r15, 48
        lea r14, [rules]
objtool_LBB17_1:
        cmp rcx, rax
        je objtool_LBB17_3
        and word[rax + r14 + 44], 0
        add rax, 48
        jmp objtool_LBB17_1
objtool_LBB17_3:
        and word[strtab], 0
        and word[symtab], 0
        and dword[used], 0
        xor eax, eax
        lea rcx, [new_index]
objtool_LBB17_4:
        cmp rax, 1024
        je objtool_LBB17_6
        mov byte[rax + rcx], 0
        inc rax
        jmp objtool_LBB17_4
objtool_LBB17_6:
        xor eax, eax
        lea rcx, [group_of]
objtool_LBB17_7:
        cmp rax, 1024
        je objtool_LBB17_9
        mov byte[rax + rcx], 0
        inc rax
        jmp objtool_LBB17_7
objtool_LBB17_9:
        xor eax, eax
        lea r10, [updated]
objtool_LBB17_10:
        cmp rax, 512
        je objtool_LBB17_12
        mov byte[rax + r10], 0
        inc rax
        jmp objtool_LBB17_10
objtool_LBB17_12:
        mov r12d, dword[input_size]
        cmp r12, 4
        jae objtool_LBB17_14
        xor eax, eax
        jmp objtool_LBB17_15
objtool_LBB17_14:
        mov rax, qword[source_bytes]
        cmp dword[rax], 1179403647
        sete al
objtool_LBB17_15:
        mov edx, dword[input_format]
        cmp edx, 2
        mov dword[rbp - 104], edx
        je objtool_LBB17_31
        cmp edx, 1
        jne objtool_LBB17_30
        push 4
        pop rax
        mov qword[rbp - 120], rax
        xor eax, eax
        lea rcx, [hdr]
objtool_LBB17_18:
        cmp rax, 64
        je objtool_LBB17_20
        mov byte[rax + rcx], 0
        inc rax
        jmp objtool_LBB17_18
objtool_LBB17_20:
        mov qword[rbp - 128], r15
        lea rdi, [hdr]
        lea rsi, [objtool_L_str_120]
        push 7
        pop rdx
        call memcpy
        mov rax, 4299030529
        mov qword[hdr+16], rax
        mov ax, 64
        mov word[hdr+58], ax
        mov word[hdr+52], ax
        mov rax, 4294967296
        mov qword[sections+64], rax
        mov qword[sections+72], 3
        xorps xmm0, xmm0
        movaps dqword[sections+80], xmm0
        mov qword[rbp - 48], r12
        mov qword[sections+96], r12
        and qword[sections+104], 0
        push 1
        pop rax
        mov qword[sections+112], rax
        and qword[sections+120], 0
        mov dword[hdr+60], 262149
        mov word[symtab], 2
        mov rcx, 8589934592
        mov qword[sections+128], rcx
        movups dqword[sections+136], xmm0
        and qword[sections+152], 0
        mov qword[sections+160], 96
        mov rcx, 4294967299
        mov qword[sections+168], rcx
        mov qword[sections+176], 8
        mov qword[sections+184], 24
        mov rcx, 12884901888
        mov qword[sections+256], rcx
        movups dqword[sections+264], xmm0
        movups dqword[sections+280], xmm0
        and qword[sections+296], 0
        mov qword[sections+304], rax
        and qword[sections+312], 0
        mov word[strtab], 3
        movaps xmm0, dqword[sections+256]
        movaps dqword[sections+192], xmm0
        movaps xmm0, dqword[sections+272]
        movaps dqword[sections+208], xmm0
        movaps xmm0, dqword[sections+288]
        movaps dqword[sections+224], xmm0
        movaps xmm0, dqword[sections+304]
        movaps dqword[sections+240], xmm0
        lea rax, [objtool_L_str_121]
        mov qword[names+8], rax
        lea rax, [objtool_L_str_122]
        mov qword[names+16], rax
        lea rax, [objtool_L_str_123]
        mov qword[names+24], rax
        lea rax, [objtool_L_str_124]
        mov qword[names+32], rax
        mov rax, qword[source_bytes]
        mov qword[rbp - 72], rax
        mov qword[payload+8], rax
        lea rax, [resource_sym]
        mov qword[payload+16], rax
        lea rax, [objtool_L_str_125]
        mov qword[resource_name], rax
        xor r15d, r15d
        push 95
        pop r14
objtool_LBB17_21:
        cmp r15, 3
        je objtool_LBB17_26
        imul rbx, r15, 4120
        lea r12, [resource_keys]
        lea rdi, [r12 + rbx]
        mov qword[rbp - 56], rdi
        lea rsi, [objtool_L_str_126]
        push 8
        pop rdx
        call memcpy
        add r12, rbx
        add r12, 8
        mov rax, qword[rbp - 64]
objtool_LBB17_23:
        mov cl, byte[rax]
        test cl, cl
        je objtool_LBB17_25
        lea edx, [rcx - 48]
        movzx esi, cl
        and cl, -33
        add cl, -65
        cmp cl, 26
        mov ecx, r14d
        cmovb ecx, esi
        cmp dl, 10
        cmovb ecx, esi
        mov byte[r12], cl
        inc r12
        inc rax
        jmp objtool_LBB17_23
objtool_LBB17_25:
        cmp r15, 1
        lea rbx, [objtool_L_str_129]
        lea rax, [objtool_L_str_128]
        cmove rbx, rax
        test r15, r15
        lea rax, [objtool_L_str_127]
        cmove rbx, rax
        mov r13, qword[rbp - 48]
        cmove r13, r15
        mov rdi, rbx
        call length
        lea edx, [rax + 1]
        mov rdi, r12
        mov rsi, rbx
        call memcpy
        lea rax, [r15 + 1]
        lea rcx, [resource_name]
        mov rdx, qword[rbp - 56]
        mov qword[rcx + 8*r15 + 8], rdx
        imul rcx, rax, 24
        xor edx, edx
        cmp r15, 2
        setne dl
        shl edx, 4
        lea rsi, [resource_sym]
        and dword[rcx + rsi], 0
        add edx, -15
        mov word[rcx + rsi + 4], 16
        mov word[rcx + rsi + 6], dx
        mov qword[rcx + rsi + 8], r13
        and qword[rcx + rsi + 16], 0
        mov r15, rax
        jmp objtool_LBB17_21
objtool_LBB17_26:
        mov r9b, 1
        mov si, 5
        mov di, 1
        mov dx, 2
        mov cx, 3
        xor r13d, r13d
objtool_LBB17_27:
        cmp byte[elf_rules], 1
        jne objtool_LBB17_48
        mov eax, dword[output_format]
        and eax, -3
        cmp eax, 1
        sete al
        or al, r13b
        je objtool_LBB17_48
        lea rbx, [objtool_L_str_110]
        jmp objtool_LBB17_557
objtool_LBB17_30:
        test edx, edx
        sete cl
        and cl, al
        cmp cl, 1
        jne objtool_LBB17_54
objtool_LBB17_31:
        lea rbx, [objtool_L_str_108]
        cmp r12d, 64
        jb objtool_LBB17_557
        mov rsi, qword[source_bytes]
        lea r14, [hdr]
        push 64
        pop rdx
        mov rdi, r14
        mov qword[rbp - 72], rsi
        call memcpy
        lea rsi, [objtool_L_str_120]
        mov rdi, r14
        call starts
        test eax, eax
        sete al
        cmp word[hdr+18], 62
        setne cl
        cmp dword[hdr+20], 1
        setne dl
        or dl, cl
        cmp word[hdr+52], 64
        setne cl
        or cl, al
        or cl, dl
        cmp word[hdr+58], 64
        setne al
        movzx esi, word[hdr+60]
        lea edx, [rsi - 513]
        cmp dx, -511
        setb dl
        or dl, al
        or dl, cl
        mov r14, qword[hdr+40]
        cmp r14, 64
        setb al
        or al, dl
        test al, 1
        jne objtool_LBB17_557
        mov qword[rbp - 128], r15
        mov qword[rbp - 64], rsi
        movzx r15d, si
        mov rax, r15
        shl rax, 6
        mov rcx, r12
        sub rcx, r14
        setb dl
        cmp rcx, rax
        setb al
        or al, dl
        jne objtool_LBB17_557
        movzx eax, word[hdr+16]
        mov qword[rbp - 96], rax
        cmp ax, 1
        je objtool_LBB17_37
        call dump_only
        test eax, eax
        sete al
        cmp dword[output_format], 1
        setne cl
        mov rdx, qword[rbp - 96]
        add edx, -4
        cmp dx, -2
        jb objtool_LBB17_557
        and al, cl
        jne objtool_LBB17_557
objtool_LBB17_37:
        add r14, qword[rbp - 72]
        mov edx, r15d
        shl edx, 6
        lea r13, [sections]
        mov rdi, r13
        mov rsi, r14
        call memcpy
        cmp dword[sections+4], 0
        sete cl
        movzx eax, word[hdr+62]
        test ax, ax
        setne dl
        and dl, cl
        cmp dl, 1
        jne objtool_LBB17_557
        movzx r14d, ax
        push 1
        pop rax
        lea rcx, [sections+112]
        lea rdi, [payload]
objtool_LBB17_39:
        cmp rax, r15
        jae objtool_LBB17_167
        cmp dword[rcx - 8], r15d
        jae objtool_LBB17_557
        mov rdx, qword[rcx]
        lea rsi, [rdx - 1]
        test rdx, rsi
        jne objtool_LBB17_557
        cmp dword[rcx - 44], 8
        jne objtool_LBB17_44
        xor edx, edx
        jmp objtool_LBB17_47
objtool_LBB17_44:
        mov rdx, qword[rcx - 24]
        mov rsi, r12
        sub rsi, rdx
        jb objtool_LBB17_557
        cmp qword[rcx - 16], rsi
        ja objtool_LBB17_557
        add rdx, qword[rbp - 72]
objtool_LBB17_47:
        mov qword[rdi + 8*rax], rdx
        inc rax
        add rcx, 64
        jmp objtool_LBB17_39
objtool_LBB17_48:
        mov r8d, dword[dwo]
        test r8d, r8d
        je objtool_LBB17_51
        cmp dword[rbp - 104], 1
        sete al
        or al, r13b
        lea rbx, [objtool_L_str_111]
        jne objtool_LBB17_557
        mov eax, dword[output_format]
        and eax, -3
        cmp eax, 1
        je objtool_LBB17_557
objtool_LBB17_51:
        mov dword[rbp - 48], r8d
        mov r8b, byte[debug_only]
        cmp r8b, 1
        jne objtool_LBB17_89
        mov eax, dword[output_format]
        and eax, -3
        cmp eax, 1
        sete al
        or al, r13b
        je objtool_LBB17_89
        lea rbx, [objtool_L_str_112]
        jmp objtool_LBB17_557
objtool_LBB17_54:
        xor r13d, r13d
        mov ecx, 0
        cmp r12d, 64
        jb objtool_LBB17_59
        mov rax, qword[source_bytes]
        xor r13d, r13d
        cmp word[rax], 23117
        mov ecx, 0
        jne objtool_LBB17_59
        mov ecx, dword[rax + 60]
        cmp ecx, r12d
        seta dl
        mov rsi, r12
        sub rsi, rcx
        cmp rsi, 24
        setb sil
        or sil, dl
        lea rbx, [objtool_L_str_109]
        jne objtool_LBB17_557
        cmp dword[rax + rcx], 17744
        jne objtool_LBB17_557
        add ecx, 4
        mov r13b, 1
objtool_LBB17_59:
        mov eax, ecx
        cmp ecx, r12d
        seta cl
        mov rdx, r12
        sub rdx, rax
        cmp rdx, 20
        setb dl
        or dl, cl
        lea rbx, [objtool_L_str_109]
        jne objtool_LBB17_557
        mov r11, qword[source_bytes]
        movzx esi, word[r11 + rax]
        movzx ecx, word[r11 + rax + 2]
        cmp si, -31132
        setne dl
        cmp si, 332
        setne dil
        and dil, dl
        lea edx, [rcx - 512]
        cmp edx, -511
        setb dl
        or dl, dil
        jne objtool_LBB17_557
        lea edi, [rax + 20]
        cmp edi, r12d
        ja objtool_LBB17_557
        movzx edx, word[r11 + rax + 16]
        imul r8d, ecx, 40
        add r8d, edx
        mov r9, r12
        sub r9, rdi
        cmp r9d, r8d
        jb objtool_LBB17_557
        lea rdi, [r11 + rax]
        mov r9w, 1
        test r13b, r13b
        mov qword[rbp - 152], rdi
        je objtool_LBB17_66
        cmp dx, 2
        jb objtool_LBB17_557
        mov rdi, qword[rbp - 152]
        movzx edi, word[rdi + 20]
        xor r8d, r8d
        cmp si, -31132
        sete r8b
        shl r8d, 8
        add r8d, 267
        mov r9w, 2
        cmp r8d, edi
        mov rdi, qword[rbp - 152]
        jne objtool_LBB17_557
objtool_LBB17_66:
        mov qword[rbp - 128], r15
        push 1
        pop r8
        lea esi, [rcx + 1]
        mov qword[rbp - 64], rsi
        mov word[hdr+60], si
        mov qword[rbp - 96], r9
        mov word[hdr+16], r9w
        and word[hdr+62], 0
        add rdi, rdx
        add rdi, 20
        mov esi, ecx
        mov qword[rbp - 176], rsi
        inc rcx
        add rax, rdx
        lea rbx, [r11 + rax]
        add rbx, 21
        mov qword[rbp - 72], r11
        mov r11, r8
        mov qword[rbp - 184], rcx
        mov qword[rbp - 48], r12
        mov dword[rbp - 160], r13d
        mov qword[rbp - 168], rdi
objtool_LBB17_67:
        cmp r11, rcx
        je objtool_LBB17_163
        imul rax, r11, 40
        mov r8d, dword[rdi + rax - 24]
        mov esi, dword[rdi + rax - 20]
        mov r9d, dword[rdi + rax - 4]
        test rsi, rsi
        je objtool_LBB17_71
        cmp esi, r12d
        ja objtool_LBB17_162
        mov rcx, r12
        sub rcx, rsi
        cmp ecx, r8d
        jb objtool_LBB17_162
objtool_LBB17_71:
        test r8d, r8d
        setne cl
        mov edx, r9d
        and edx, 128
        or edx, esi
        sete dl
        test dl, cl
        jne objtool_LBB17_162
        mov dword[rbp - 120], r9d
        mov qword[rbp - 56], rbx
        lea rcx, [rdi + rax]
        test r13b, r13b
        mov qword[rbp - 112], rsi
        mov qword[rbp - 136], rcx
        je objtool_LBB17_74
        mov r15, r14
        mov rbx, r10
        mov ecx, dword[rcx - 32]
        cmp ecx, r8d
        mov edx, r8d
        cmovb edx, ecx
        test ecx, ecx
        cmove edx, r8d
        mov ecx, edx
        mov qword[rbp - 88], rcx
        jmp objtool_LBB17_75
objtool_LBB17_74:
        mov qword[rbp - 88], r8
        mov r15, r14
        mov rbx, r10
objtool_LBB17_75:
        lea r14, [rdi + rax]
        add r14, -40
        lea r12, [r11 + 8*r11]
        lea rax, [coff_names]
        add r12, rax
        mov rdi, r12
        mov rsi, r14
        push 8
        pop rdx
        mov r13, r11
        call memcpy
        mov r11, r13
        lea rax, [names]
        mov qword[rax + 8*r13], r12
        cmp byte[r14], 47
        mov r10, rbx
        mov r9, qword[rbp - 72]
        mov r14, r15
        mov r12, qword[rbp - 48]
        mov r13d, dword[rbp - 160]
        mov rbx, qword[rbp - 56]
        mov r8d, dword[rbp - 120]
        jne objtool_LBB17_88
        xor eax, eax
        push -7
        pop rcx
        mov rdi, qword[rbp - 152]
objtool_LBB17_77:
        test rcx, rcx
        je objtool_LBB17_81
        movzx edx, byte[rbx + rcx + 7]
        test edx, edx
        je objtool_LBB17_81
        lea esi, [rdx - 58]
        cmp sil, -10
        jb objtool_LBB17_162
        imul eax, eax, 10
        add eax, edx
        add eax, -48
        inc rcx
        jmp objtool_LBB17_77
objtool_LBB17_81:
        mov edx, dword[rdi + 8]
        mov ecx, dword[rdi + 12]
        imul rcx, rcx, 18
        add rcx, rdx
        mov rdx, r12
        sub rdx, rcx
        jb objtool_LBB17_162
        cmp rdx, 4
        jb objtool_LBB17_162
        cmp eax, 4
        jb objtool_LBB17_162
        mov esi, dword[r9 + rcx]
        cmp eax, esi
        jae objtool_LBB17_162
        cmp rdx, rsi
        jb objtool_LBB17_162
        add rcx, r9
        cmp byte[rcx + rsi - 1], 0
        jne objtool_LBB17_162
        mov eax, eax
        add rcx, rax
        lea rax, [names]
        mov qword[rax + 8*r11], rcx
objtool_LBB17_88:
        mov edx, r8d
        shr edx, 20
        and edx, 15
        mov ecx, edx
        push 1
        pop rsi
        sub ecx, esi
        mov eax, esi
        shl eax, cl
        cmp edx, esi
        cmovb eax, esi
        mov rcx, r11
        shl rcx, 6
        mov r9, qword[rbp - 112]
        test r9, r9
        mov edx, esi
        push 8
        pop rsi
        cmove edx, esi
        test r8b, 96
        setne sil
        test r8w, 2560
        sete dil
        mov r8, qword[rbp - 136]
        mov r8d, dword[r8 - 28]
        lea r15, [sections]
        and dword[rcx + r15], 0
        mov dword[rcx + r15 + 4], edx
        and dil, sil
        movzx edx, dil
        add edx, edx
        mov qword[rcx + r15 + 8], rdx
        mov qword[rcx + r15 + 16], r8
        mov edx, dword[rbp - 88]
        and qword[rcx + r15 + 24], 0
        mov qword[rcx + r15 + 32], rdx
        and qword[rcx + r15 + 40], 0
        mov qword[rcx + r15 + 48], rax
        and qword[rcx + r15 + 56], 0
        add r9, qword[rbp - 72]
        lea rax, [payload]
        mov qword[rax + 8*r11], r9
        inc r11
        add rbx, 40
        mov rcx, qword[rbp - 184]
        mov rdi, qword[rbp - 168]
        jmp objtool_LBB17_67
objtool_LBB17_89:
        mov qword[rbp - 112], r9
        mov byte[rbp - 160], r8b
        mov qword[rbp - 96], rdi
        mov qword[rbp - 88], rdx
        mov qword[rbp - 136], rcx
        mov cl, byte[only]
        mov qword[rbp - 64], rsi
        movzx eax, si
        mov qword[rbp - 56], rax
        mov byte[rbp - 152], cl
        cmp cl, 1
        jne objtool_LBB17_95
        push 1
        pop rbx
        lea r15, [names]
        push 1
        pop r14
objtool_LBB17_91:
        cmp rbx, qword[rbp - 56]
        jae objtool_LBB17_95
        mov r12, qword[r15 + 8*rbx]
        xor edi, edi
        mov rsi, r12
        call find_rule
        test rax, rax
        je objtool_LBB17_94
        mov edi, r14d
        mov rsi, r12
        call find_rule
        test rax, rax
        jne objtool_LBB17_137
objtool_LBB17_94:
        inc rbx
        jmp objtool_LBB17_91
objtool_LBB17_95:
        mov al, byte[editing]
        test al, al
        mov ebx, dword[rbp - 104]
        jne objtool_LBB17_100
        cmp dword[dumps], 0
        jne objtool_LBB17_100
objtool_LBB17_97:
        call dump_only
        test eax, eax
        sete al
        cmp ebx, 1
        sete cl
        or cl, al
        lea r15, [new_index]
        mov rcx, qword[rbp - 64]
        jne objtool_LBB17_102
        mov eax, dword[input_size]
        mov dword[used], eax
objtool_LBB17_99:
        xor ebx, ebx
        jmp objtool_LBB17_557
objtool_LBB17_100:
        mov ecx, dword[output_format]
        cmp ecx, 3
        sete dl
        cmp ecx, 1
        sete cl
        and al, cl
        or r13b, dl
        or r13b, al
        je objtool_LBB17_108
        lea rbx, [objtool_L_str_114]
        jmp objtool_LBB17_557
objtool_LBB17_102:
        mov eax, dword[output_format]
        movzx r14d, cx
        cmp eax, 1
        jne objtool_LBB17_139
        push -1
        pop r15
        push 1
        pop rbx
        lea r12, [sections+80]
objtool_LBB17_104:
        cmp rbx, r14
        jae objtool_LBB17_142
        mov edi, ebx
        call raw_part
        test eax, eax
        je objtool_LBB17_107
        mov rax, qword[r12]
        cmp rax, r15
        cmovb r15, rax
objtool_LBB17_107:
        inc rbx
        add r12, 64
        jmp objtool_LBB17_104
objtool_LBB17_108:
        xor r14d, r14d
        lea r8, [sections]
        mov rdi, qword[rbp - 128]
objtool_LBB17_109:
        cmp r14, rdi
        je objtool_LBB17_97
        imul rax, r14, 48
        lea rcx, [rules]
        lea r13, [rcx + rax]
        mov r15d, dword[rax + rcx]
        cmp r15d, 12
        jge objtool_LBB17_112
        mov rdi, qword[rbp - 128]
        jmp objtool_LBB17_116
objtool_LBB17_112:
        jne objtool_LBB17_117
        mov rax, qword[rbp - 64]
        cmp ax, 512
        je objtool_LBB17_266
        movzx r12d, ax
        inc eax
        mov word[hdr+60], ax
        mov ecx, r12d
        shl ecx, 6
        xor edx, edx
        cmp byte[r13 + 46], 0
        setne dl
        lea rdx, [rdx + 2*rdx + 1]
        mov rsi, 4294967296
        mov qword[rcx + r8], rsi
        xorps xmm0, xmm0
        movups dqword[rcx + r8 + 8], xmm0
        movups dqword[rcx + r8 + 24], xmm0
        and qword[rcx + r8 + 40], 0
        mov qword[rcx + r8 + 48], rdx
        and qword[rcx + r8 + 56], 0
        mov rcx, qword[r13 + 8]
        lea rdx, [names]
        mov qword[rdx + 8*r12], rcx
        mov ecx, dword[r13 + 40]
        mov qword[rbp - 64], rax
        mov rdi, qword[rbp - 128]
objtool_LBB17_115:
        mov rax, r12
        shl rax, 6
        mov qword[rax + r8 + 32], rcx
        mov rax, qword[r13 + 32]
        lea rcx, [payload]
        mov qword[rcx + 8*r12], rax
objtool_LBB17_116:
        inc r14
        jmp objtool_LBB17_109
objtool_LBB17_117:
        xor ebx, ebx
        push 1
        pop r12
objtool_LBB17_118:
        cmp r12, qword[rbp - 56]
        jae objtool_LBB17_123
        lea rax, [names]
        mov rdi, qword[rax + 8*r12]
        mov rsi, qword[r13 + 8]
        call same
        test eax, eax
        je objtool_LBB17_122
        test ebx, ebx
        jne objtool_LBB17_138
        mov ebx, r12d
objtool_LBB17_122:
        inc r12
        jmp objtool_LBB17_118
objtool_LBB17_123:
        test ebx, ebx
        je objtool_LBB17_269
        mov r12d, ebx
        mov rbx, r12
        shl rbx, 6
        lea r8, [sections]
        mov eax, dword[rbx + r8 + 4]
        cmp eax, 1
        je objtool_LBB17_127
        cmp eax, 1879048193
        je objtool_LBB17_127
        cmp eax, 7
        jne objtool_LBB17_330
objtool_LBB17_127:
        add rbx, r8
        cmp r15d, 14
        jne objtool_LBB17_131
        lea rax, [updated]
        mov al, byte[r12 + rax]
        lea rcx, [rbx + 32]
        test al, al
        lea rdx, [prior_size]
        lea rdx, [rdx + 8*r12]
        cmove rdx, rcx
        mov ecx, dword[rdx]
        mov dword[r13 + 40], ecx
        test ecx, ecx
        mov rdi, qword[rbp - 128]
        je objtool_LBB17_328
        test al, al
        je objtool_LBB17_134
        mov rax, qword[rbx + 24]
        add rax, qword[rbp - 72]
        jmp objtool_LBB17_135
objtool_LBB17_131:
        mov rdi, qword[r13 + 8]
        call selected
        test eax, eax
        mov rdi, qword[rbp - 128]
        je objtool_LBB17_329
        lea rax, [updated]
        mov byte[r12 + rax], 1
        mov rax, qword[rbx + 32]
        lea rcx, [prior_size]
        mov qword[rcx + 8*r12], rax
        mov rsi, qword[rbx + 56]
        mov ecx, dword[r13 + 40]
        test rsi, rsi
        je objtool_LBB17_136
        mov rax, rcx
        xor edx, edx
        div rsi
        test rdx, rdx
        mov ebx, dword[rbp - 104]
        lea r8, [sections]
        je objtool_LBB17_115
        jmp objtool_LBB17_338
objtool_LBB17_134:
        lea rax, [payload]
        mov rax, qword[rax + 8*r12]
objtool_LBB17_135:
        mov ebx, dword[rbp - 104]
        mov qword[r13 + 32], rax
        jmp objtool_LBB17_116
objtool_LBB17_136:
        mov ebx, dword[rbp - 104]
        lea r8, [sections]
        jmp objtool_LBB17_115
objtool_LBB17_137:
        lea rbx, [objtool_L_str_113]
        jmp objtool_LBB17_557
objtool_LBB17_138:
        lea rbx, [objtool_L_str_132]
        jmp objtool_LBB17_557
objtool_LBB17_139:
        cmp byte[rbp - 112], 0
        je objtool_LBB17_165
        cmp eax, 3
        jne objtool_LBB17_209
        lea rbx, [objtool_L_str_118]
        jmp objtool_LBB17_557
objtool_LBB17_142:
        lea rbx, [objtool_L_str_115]
        cmp r15, -1
        je objtool_LBB17_557
        mov r13d, dword[used]
        push 1
        pop r12
        mov rbx, qword[result_bytes]
        mov r14, qword[rbp - 64]
objtool_LBB17_144:
        movzx eax, r14w
        cmp r12, rax
        jae objtool_LBB17_99
        mov edi, r12d
        call raw_part
        test eax, eax
        je objtool_LBB17_161
        mov r14, r12
        shl r14, 6
        lea rax, [sections]
        add r14, rax
        cmp word[hdr+16], 1
        mov dword[rbp - 64], r13d
        mov ecx, r13d
        jne objtool_LBB17_149
        mov r13, qword[r14 + 48]
        cmp r13, 67108864
        ja objtool_LBB17_208
        cmp r13, 1
        adc r13, 0
        lea rax, [rcx + r13]
        dec rax
        neg r13
        and r13, rax
        jmp objtool_LBB17_150
objtool_LBB17_149:
        mov r13, qword[r14 + 16]
        sub r13, r15
objtool_LBB17_150:
        cmp r13, 67108864
        ja objtool_LBB17_208
        mov rdx, qword[r14 + 32]
        mov eax, 67108864
        sub rax, r13
        cmp rdx, rax
        ja objtool_LBB17_208
        cmp r13, rcx
        jbe objtool_LBB17_157
        mov rax, rcx
objtool_LBB17_154:
        cmp r13, rax
        je objtool_LBB17_156
        mov byte[rbx + rax], 0
        inc rax
        jmp objtool_LBB17_154
objtool_LBB17_156:
        mov rdx, qword[r14 + 32]
objtool_LBB17_157:
        lea rdi, [rbx + r13]
        lea rax, [payload]
        mov qword[rbp - 56], r12
        mov rsi, qword[rax + 8*r12]
        mov r12, rcx
        call memcpy
        add r13, qword[r14 + 32]
        movzx r14d, word[hdr+60]
        cmp r13, r12
        jbe objtool_LBB17_159
        mov dword[used], r13d
        jmp objtool_LBB17_160
objtool_LBB17_159:
        mov r13d, dword[rbp - 64]
objtool_LBB17_160:
        mov r12, qword[rbp - 56]
objtool_LBB17_161:
        inc r12
        jmp objtool_LBB17_144
objtool_LBB17_162:
        mov rcx, r11
objtool_LBB17_163:
        cmp rcx, qword[rbp - 176]
        lea rbx, [objtool_L_str_109]
        mov rsi, qword[rbp - 64]
        mov rdi, qword[rbp - 96]
        jbe objtool_LBB17_557
        mov r13b, 1
        xor ecx, ecx
        xor edx, edx
        mov qword[rbp - 120], 0
        xor r9d, r9d
        jmp objtool_LBB17_27
objtool_LBB17_165:
        cmp eax, 2
        jne objtool_LBB17_212
        lea rbx, [objtool_L_str_116]
        jmp objtool_LBB17_557
objtool_LBB17_167:
        mov edi, r14d
        call strings
        test eax, eax
        je objtool_LBB17_557
        mov r9d, r14d
        shl r14d, 6
        lea r10, [r14 + r13]
        add r10, 32
        cmp dword[output_format], 1
        sete al
        cmp word[rbp - 96], 1
        setne bl
        or bl, al
        push 1
        pop r14
        mov qword[rbp - 136], 0
        lea r12, [sections+120]
        lea r8, [names]
        mov r11d, 131464
        mov qword[rbp - 120], 0
        mov qword[rbp - 88], 0
        lea rsi, [payload]
        mov qword[rbp - 56], r9
        mov qword[rbp - 48], r10
objtool_LBB17_169:
        cmp r14, r15
        jae objtool_LBB17_267
        mov edi, dword[r12 - 56]
        cmp qword[r10], rdi
        jbe objtool_LBB17_339
        add rdi, qword[rsi + 8*r9]
        mov qword[r8 + 8*r14], rdi
        test bl, bl
        jne objtool_LBB17_207
        mov r13, qword[r12 - 48]
        test r13b, 16
        je objtool_LBB17_175
        mov rcx, qword[r12]
        test rcx, rcx
        je objtool_LBB17_339
        mov rax, qword[r12 - 24]
        xor edx, edx
        div rcx
        test rdx, rdx
        jne objtool_LBB17_339
objtool_LBB17_175:
        mov eax, dword[r12 - 52]
        cmp eax, 17
        ja objtool_LBB17_186
        bt r11d, eax
        jb objtool_LBB17_198
        mov ecx, 114688
        bt ecx, eax
        jae objtool_LBB17_180
        test byte[r12 - 24], 7
        lea r13, [sections]
        jne objtool_LBB17_339
        test qword[r12], -9
        jne objtool_LBB17_339
        jmp objtool_LBB17_207
objtool_LBB17_180:
        cmp eax, 4
        jne objtool_LBB17_186
        mov eax, dword[r12 - 12]
        test eax, eax
        je objtool_LBB17_339
        cmp eax, r15d
        lea r13, [sections]
        jae objtool_LBB17_339
        cmp qword[r12], 24
        jne objtool_LBB17_339
        mov rax, qword[r12 - 24]
        xor edx, edx
        push 24
        pop rcx
        div rcx
        test rdx, rdx
        jne objtool_LBB17_339
        test byte[r12 - 32], 7
        jne objtool_LBB17_339
        jmp objtool_LBB17_207
objtool_LBB17_186:
        cmp eax, 1
        je objtool_LBB17_198
        cmp eax, 1879048193
        je objtool_LBB17_199
        cmp eax, 1879002115
        je objtool_LBB17_203
        cmp eax, 2
        jne objtool_LBB17_339
        cmp word[rbp - 88], 0
        lea r13, [sections]
        jne objtool_LBB17_339
        mov edi, dword[r12 - 16]
        mov qword[rbp - 136], rdi
        call strings
        test eax, eax
        je objtool_LBB17_339
        mov rax, qword[r12 - 24]
        test rax, rax
        lea rsi, [payload]
        lea r8, [names]
        mov r9, qword[rbp - 56]
        mov r10, qword[rbp - 48]
        je objtool_LBB17_339
        xor edx, edx
        push 24
        pop rcx
        div rcx
        mov qword[rbp - 120], rax
        test rdx, rdx
        mov r11d, 131464
        jne objtool_LBB17_339
        cmp qword[r12], 24
        jne objtool_LBB17_339
        mov eax, dword[r12 - 12]
        cmp qword[rbp - 120], rax
        jb objtool_LBB17_339
        test byte[r12 - 32], 7
        jne objtool_LBB17_339
        mov word[symtab], r14w
        mov rax, qword[rbp - 136]
        mov word[strtab], ax
        mov eax, r14d
        mov qword[rbp - 88], rax
        jmp objtool_LBB17_207
objtool_LBB17_198:
        lea r13, [sections]
        jmp objtool_LBB17_207
objtool_LBB17_199:
        lea rsi, [objtool_L_str_130]
        call same
        test eax, eax
        je objtool_LBB17_339
        cmp dword[r12 - 16], 0
        lea rsi, [payload]
        lea r8, [names]
        mov r9, qword[rbp - 56]
        mov r10, qword[rbp - 48]
        jne objtool_LBB17_339
        test r13b, 5
        mov r11d, 131464
        jne objtool_LBB17_339
        cmp dword[r12 - 12], 0
        jmp objtool_LBB17_206
objtool_LBB17_203:
        lea rsi, [objtool_L_str_131]
        call same
        test eax, eax
        je objtool_LBB17_339
        cmp dword[r12 - 12], 0
        lea rsi, [payload]
        lea r8, [names]
        mov r9, qword[rbp - 56]
        mov r10, qword[rbp - 48]
        mov r11d, 131464
        jne objtool_LBB17_339
        and r13d, 7
        or r13, qword[r12]
objtool_LBB17_206:
        lea r13, [sections]
        jne objtool_LBB17_339
objtool_LBB17_207:
        inc r14
        add r12, 64
        jmp objtool_LBB17_169
objtool_LBB17_208:
        lea rbx, [objtool_L_str_115]
        jmp objtool_LBB17_557
objtool_LBB17_209:
        mov rdx, qword[required]
        mov ecx, dword[rbp - 120]
        xor eax, eax
        mov esi, dword[rbp - 48]
objtool_LBB17_210:
        cmp rcx, rax
        je objtool_LBB17_226
        mov byte[rdx + rax], 0
        inc rax
        jmp objtool_LBB17_210
objtool_LBB17_212:
        lea rbx, [objtool_L_str_117]
        cmp word[rbp - 96], 1
        jne objtool_LBB17_557
        mov rax, qword[rbp - 72]
        cmp word[rax + 16], 0
        jne objtool_LBB17_557
        cmp word[rax], -31132
        jne objtool_LBB17_557
        mov ebx, dword[rax + 12]
        cmp rbx, 3728270
        ja objtool_LBB17_556
        mov eax, dword[rax + 8]
        test rax, rax
        sete cl
        test rbx, rbx
        setne dl
        test cl, dl
        jne objtool_LBB17_556
        imul rcx, rbx, 18
        mov edx, dword[input_size]
        cmp eax, edx
        setbe sil
        mov qword[rbp - 56], rdx
        sub rdx, rax
        cmp rdx, rcx
        setae dil
        and dil, sil
        cmp dil, 1
        jne objtool_LBB17_556
        imul esi, r14d, 40
        add esi, -20
        mov dword[rbp - 64], esi
        mov rsi, qword[rbp - 72]
        add rsi, rax
        mov qword[rbp - 128], rsi
        add rsi, rcx
        mov qword[rbp - 104], rsi
        test rax, rax
        je objtool_LBB17_417
        cmp eax, dword[rbp - 64]
        jb objtool_LBB17_556
        lea esi, [rcx + 4]
        cmp rdx, rsi
        jb objtool_LBB17_556
        mov rdx, qword[rbp - 104]
        mov edx, dword[rdx]
        mov qword[rbp - 96], rdx
        cmp rdx, 4
        jb objtool_LBB17_556
        add ecx, eax
        cmp ecx, dword[rbp - 56]
        ja objtool_LBB17_556
        mov rax, qword[rbp - 56]
        sub rax, rcx
        cmp eax, dword[rbp - 96]
        jb objtool_LBB17_556
        cmp dword[rbp - 96], 4
        jne objtool_LBB17_555
        push 4
        pop rax
        mov qword[rbp - 96], rax
        jmp objtool_LBB17_418
objtool_LBB17_226:
        mov qword[rbp - 104], rdx
        mov qword[rbp - 128], rcx
        movzx edi, word[hdr+60]
        mov dl, byte[all]
        movzx ebx, word[hdr+62]
        cmp esi, 2
        setne al
        mov ecx, edx
        xor cl, 1
        or cl, byte[keep]
        and cl, al
        movzx ecx, cl
        mov word[rbp - 72], di
        movzx r12d, di
        movzx eax, word[rbp - 88]
        mov qword[rbp - 96], rax
        movzx eax, word[rbp - 136]
        mov qword[rbp - 184], rax
        xor edi, edi
        push 1
        pop r14
        lea r13, [sections+68]
        push 1
        pop r8
        mov byte[rbp - 64], dl
objtool_LBB17_227:
        cmp r14, r12
        jae objtool_LBB17_240
        mov eax, dword[r13]
        cmp eax, 4
        je objtool_LBB17_239
        cmp eax, 17
        je objtool_LBB17_239
        cmp eax, 1879002115
        sete al
        test al, dl
        jne objtool_LBB17_239
        cmp rbx, r14
        jne objtool_LBB17_233
        mov word[r15 + 2*rbx], 1
        jmp objtool_LBB17_239
objtool_LBB17_233:
        cmp qword[rbp - 96], r14
        je objtool_LBB17_238
        cmp qword[rbp - 184], r14
        je objtool_LBB17_238
        cmp r14, qword[rbp - 56]
        jae objtool_LBB17_237
        lea rax, [names]
        mov dword[rbp - 112], edi
        mov rdi, qword[rax + 8*r14]
        mov dword[rbp - 120], ecx
        call selected
        push 1
        pop r8
        mov edi, dword[rbp - 112]
        mov ecx, dword[rbp - 120]
        mov esi, dword[rbp - 48]
        mov dl, byte[rbp - 64]
        test eax, eax
        je objtool_LBB17_239
objtool_LBB17_237:
        mov word[r15 + 2*r14], 1
        mov edi, r8d
        jmp objtool_LBB17_239
objtool_LBB17_238:
        mov word[r15 + 2*r14], cx
objtool_LBB17_239:
        inc r14
        add r13, 64
        jmp objtool_LBB17_227
objtool_LBB17_240:
        test edi, edi
        sete al
        lea rbx, [objtool_L_str_119]
        test byte[rbp - 152], al
        jne objtool_LBB17_557
        push 1
        pop rbx
        lea r14, [sections+68]
        push 1
        pop r13
objtool_LBB17_242:
        cmp rbx, r12
        jae objtool_LBB17_248
        cmp esi, 2
        sete al
        cmp dword[r14], 4
        setne cl
        or al, dl
        or al, cl
        test al, 1
        jne objtool_LBB17_247
        mov eax, dword[r14 + 40]
        cmp word[r15 + 2*rax], 0
        je objtool_LBB17_247
        lea rax, [names]
        mov rsi, qword[rax + 8*rbx]
        mov edi, r13d
        call find_rule
        mov esi, dword[rbp - 48]
        mov dl, byte[rbp - 64]
        test rax, rax
        jne objtool_LBB17_247
        mov word[r15 + 2*rbx], 1
objtool_LBB17_247:
        inc rbx
        add r14, 64
        jmp objtool_LBB17_242
objtool_LBB17_248:
        cmp esi, 2
        lea rbx, [objtool_L_str_119]
        lea r8, [updated]
        movzx edx, word[rbp - 72]
        je objtool_LBB17_271
        lea rcx, [payload]
        mov rax, qword[rbp - 96]
        mov rax, qword[rcx + 8*rax]
        mov qword[rbp - 48], rax
        push 1
        pop r12
objtool_LBB17_250:
        cmp r12, qword[rbp - 56]
        jae objtool_LBB17_270
        mov r13, r8
        mov rbx, r12
        shl rbx, 6
        lea rax, [sections]
        cmp dword[rbx + rax + 4], 17
        jne objtool_LBB17_259
        lea rax, [names]
        mov rdi, qword[rax + 8*r12]
        call selected
        test eax, eax
        je objtool_LBB17_259
        lea rax, [sections]
        add rbx, rax
        mov esi, dword[rbx + 44]
        imul rax, rsi, 24
        mov rcx, qword[rbp - 48]
        movzx ecx, word[rcx + rax + 6]
        movzx eax, cx
        cmp r12, rax
        je objtool_LBB17_257
        test cx, cx
        je objtool_LBB17_257
        cmp cx, word[hdr+60]
        jae objtool_LBB17_257
        cmp word[r15 + 2*rax], 0
        je objtool_LBB17_259
objtool_LBB17_257:
        mov rdi, qword[rbp - 48]
        call symbol_name
        mov rdi, rax
        call output_name
        test rax, rax
        je objtool_LBB17_518
        mov r14, rax
        push 4
        pop rdi
        mov rsi, rax
        call find_rule
        test rax, rax
        je objtool_LBB17_260
objtool_LBB17_259:
        inc r12
        lea rbx, [objtool_L_str_119]
        mov r8, r13
        push 1
        pop r13
        jmp objtool_LBB17_250
objtool_LBB17_260:
        test byte[rbp - 64], 1
        je objtool_LBB17_262
        push 5
        pop rdi
        mov rsi, r14
        call find_rule
        test rax, rax
        je objtool_LBB17_259
objtool_LBB17_262:
        mov rax, qword[rbx + 32]
        push 4
        pop rcx
objtool_LBB17_263:
        mov ecx, ecx
        cmp rax, rcx
        jbe objtool_LBB17_259
        lea rdx, [payload]
        mov rdx, qword[rdx + 8*r12]
        mov edx, dword[rdx + rcx]
        add ecx, 4
        cmp word[r15 + 2*rdx], 0
        je objtool_LBB17_263
        mov word[r15 + 2*r12], 1
        mov eax, dword[rbx + 44]
        mov rcx, qword[rbp - 104]
        mov byte[rcx + rax], 1
        jmp objtool_LBB17_259
objtool_LBB17_266:
        lea rbx, [objtool_L_str_137]
        jmp objtool_LBB17_557
objtool_LBB17_267:
        mov r9b, 1
        test bl, bl
        je objtool_LBB17_321
        xor r13d, r13d
        mov rcx, qword[rbp - 136]
        mov rdx, qword[rbp - 88]
        mov rsi, qword[rbp - 64]
        mov rdi, qword[rbp - 96]
        jmp objtool_LBB17_27
objtool_LBB17_269:
        lea rbx, [objtool_L_str_133]
        jmp objtool_LBB17_557
objtool_LBB17_270:
        movzx edx, word[hdr+60]
        movzx r12d, dx
objtool_LBB17_271:
        push 1
        pop rax
objtool_LBB17_272:
        cmp rax, r12
        jae objtool_LBB17_276
        cmp word[r15 + 2*rax], 0
        je objtool_LBB17_275
        lea rcx, [rax + rax]
        mov word[rcx + r15], r13w
        lea ecx, [r13 + 1]
        mov r13d, ecx
objtool_LBB17_275:
        inc rax
        jmp objtool_LBB17_272
objtool_LBB17_276:
        xor byte[rbp - 160], 1
        push 1
        pop r11
        lea r9, [payload]
        mov qword[rbp - 152], r13
objtool_LBB17_277:
        movzx eax, dx
        cmp r11, rax
        jae objtool_LBB17_331
        movzx ecx, word[r15 + 2*r11]
        test rcx, rcx
        je objtool_LBB17_320
        shl ecx, 6
        lea rdx, [new_sections]
        lea r14, [rdx + rcx]
        mov rax, r11
        shl rax, 6
        lea rsi, [sections]
        movaps xmm0, dqword[rax + rsi]
        movaps xmm1, dqword[rax + rsi + 16]
        movaps xmm2, dqword[rax + rsi + 32]
        movaps xmm3, dqword[rax + rsi + 48]
        movaps dqword[rcx + rdx + 32], xmm2
        movaps dqword[rcx + rdx + 48], xmm3
        movaps dqword[rcx + rdx + 16], xmm1
        movaps dqword[rcx + rdx], xmm0
        mov ecx, dword[rcx + rdx + 40]
        test rcx, rcx
        je objtool_LBB17_281
        movzx ecx, word[r15 + 2*rcx]
        mov dword[r14 + 40], ecx
        test ecx, ecx
        je objtool_LBB17_557
objtool_LBB17_281:
        mov ecx, dword[r14 + 4]
        cmp ecx, 4
        mov rsi, qword[rbp - 128]
        mov r10, qword[rbp - 104]
        mov qword[rbp - 72], r11
        mov qword[rbp - 48], r14
        je objtool_LBB17_288
        cmp ecx, 17
        jne objtool_LBB17_297
        lea rcx, [sections]
        add rax, rcx
        mov qword[r14 + 32], 4
        mov rax, qword[rax + 32]
        push 4
        pop rcx
        push 4
        pop rdx
objtool_LBB17_284:
        mov edx, edx
        cmp rax, rdx
        jbe objtool_LBB17_297
        mov rsi, qword[r9 + 8*r11]
        mov esi, dword[rsi + rdx]
        lea rdi, [new_index]
        cmp word[rdi + 2*rsi], 0
        je objtool_LBB17_287
        add rcx, 4
        mov qword[r14 + 32], rcx
objtool_LBB17_287:
        add edx, 4
        jmp objtool_LBB17_284
objtool_LBB17_288:
        mov edx, dword[r14 + 44]
        mov rax, rdx
        shl rax, 6
        lea rcx, [sections]
        mov rax, qword[rax + rcx + 32]
        mov qword[rbp - 120], rax
        movzx eax, word[r15 + 2*rdx]
        mov dword[r14 + 44], eax
        mov r13, qword[r9 + 8*r11]
        mov r9, rdx
        xor r15d, r15d
        mov qword[rbp - 112], r13
objtool_LBB17_289:
        mov r15d, r15d
        mov rax, qword[r14 + 32]
        xor edx, edx
        push 24
        pop rcx
        div rcx
        cmp rax, r15
        jbe objtool_LBB17_297
        imul rax, r15, 24
        mov rdi, qword[r13 + rax + 8]
        mov r12, rdi
        shr r12, 32
        cmp r12, rsi
        jae objtool_LBB17_557
        mov rax, qword[r13 + rax]
        mov rbx, qword[rbp - 120]
        sub rbx, rax
        jbe objtool_LBB17_518
        cmp byte[r9 + r8], 0
        je objtool_LBB17_296
        lea rcx, [prior_size]
        mov r14, qword[rcx + 8*r9]
        sub r14, rax
        jbe objtool_LBB17_518
        mov r13, r9
        call reloc_width
        mov eax, eax
        cmp rbx, rax
        jb objtool_LBB17_518
        cmp r14, rax
        lea r8, [updated]
        mov rsi, qword[rbp - 128]
        mov r10, qword[rbp - 104]
        mov r11, qword[rbp - 72]
        mov r14, qword[rbp - 48]
        mov r9, r13
        mov r13, qword[rbp - 112]
        jb objtool_LBB17_518
objtool_LBB17_296:
        mov byte[r10 + r12], 1
        inc r15d
        lea rbx, [objtool_L_str_119]
        jmp objtool_LBB17_289
objtool_LBB17_297:
        mov r12, r8
        lea rax, [names]
        mov r13, qword[rax + 8*r11]
        cmp r11, qword[rbp - 56]
        jae objtool_LBB17_299
        push 2
        pop rdi
        mov rsi, r13
        call find_rule
        mov r14, rax
        jmp objtool_LBB17_300
objtool_LBB17_299:
        xor r14d, r14d
objtool_LBB17_300:
        push 3
        pop rdi
        mov rsi, r13
        call find_rule
        mov rcx, r14
        or rcx, rax
        lea r15, [new_index]
        mov r13, qword[rbp - 152]
        lea r9, [payload]
        mov r11, qword[rbp - 72]
        je objtool_LBB17_312
        mov rcx, qword[rbp - 48]
        mov ecx, dword[rcx + 4]
        cmp ecx, 1
        je objtool_LBB17_303
        cmp ecx, 8
        jne objtool_LBB17_308
objtool_LBB17_303:
        test r14, r14
        je objtool_LBB17_306
        movsxd rcx, dword[r14 + 24]
        mov rdx, qword[r14 + 16]
        lea rsi, [names]
        mov qword[rsi + 8*r11], rdx
        test rcx, rcx
        js objtool_LBB17_306
        mov rdx, qword[rbp - 48]
        mov qword[rdx + 8], rcx
objtool_LBB17_306:
        test rax, rax
        je objtool_LBB17_312
        movsxd rcx, dword[rax + 24]
        mov rdx, qword[rbp - 48]
        mov qword[rdx + 8], rcx
        jmp objtool_LBB17_312
objtool_LBB17_308:
        cmp ecx, 17
        jne objtool_LBB17_557
        test rax, rax
        jne objtool_LBB17_557
        cmp dword[r14 + 24], 0
        jns objtool_LBB17_557
        mov rcx, qword[r14 + 16]
        lea rdx, [names]
        mov qword[rdx + 8*r11], rcx
objtool_LBB17_312:
        lea rcx, [group_of]
        movzx ecx, word[rcx + 2*r11]
        test rcx, rcx
        mov rdi, qword[rbp - 48]
        je objtool_LBB17_314
        xor edx, edx
        cmp word[r15 + 2*rcx], 0
        setne dl
        mov rcx, qword[rdi + 8]
        mov rsi, -513
        and rcx, rsi
        shl edx, 9
        or rdx, rcx
        mov qword[rdi + 8], rdx
objtool_LBB17_314:
        test rax, rax
        setne al
        or al, byte[rbp - 160]
        mov r8, r12
        jne objtool_LBB17_320
        test byte[rdi + 8], 2
        je objtool_LBB17_320
        mov eax, dword[rdi + 4]
        cmp eax, 16
        ja objtool_LBB17_318
        mov ecx, 114690
        bt ecx, eax
        jb objtool_LBB17_319
objtool_LBB17_318:
        cmp eax, 1879048193
        jne objtool_LBB17_320
objtool_LBB17_319:
        mov dword[rdi + 4], 8
objtool_LBB17_320:
        inc r11
        movzx edx, word[hdr+60]
        jmp objtool_LBB17_277
objtool_LBB17_321:
        cmp word[hdr+56], 0
        mov r11, qword[rbp - 64]
        jne objtool_LBB17_339
        cmp qword[hdr+32], 0
        lea rbx, [objtool_L_str_108]
        jne objtool_LBB17_557
        mov rcx, qword[rbp - 88]
        movzx r12d, cx
        mov r8d, dword[rbp - 120]
        movzx eax, word[rbp - 136]
        test cx, cx
        je objtool_LBB17_340
        mov rcx, qword[rsi + 8*r12]
        mov edx, eax
        shl edx, 6
        add rdx, r13
        add rdx, 32
        mov r14, r8
        imul rsi, r8, 24
        add rsi, 24
        xor r8d, r8d
objtool_LBB17_325:
        lea rdi, [r8 + 24]
        cmp rsi, rdi
        je objtool_LBB17_341
        mov r9d, dword[rcx + r8]
        cmp qword[rdx], r9
        jbe objtool_LBB17_557
        movzx r8d, word[rcx + r8 + 6]
        cmp r8w, r11w
        setae r9b
        add r8d, 13
        cmp r8w, -2
        setb r10b
        mov r8, rdi
        test r9b, r10b
        je objtool_LBB17_325
        jmp objtool_LBB17_557
objtool_LBB17_328:
        lea rbx, [objtool_L_str_135]
        jmp objtool_LBB17_557
objtool_LBB17_329:
        lea rbx, [objtool_L_str_136]
        jmp objtool_LBB17_557
objtool_LBB17_330:
        lea rbx, [objtool_L_str_134]
        jmp objtool_LBB17_557
objtool_LBB17_331:
        test r13d, r13d
        je objtool_LBB17_557
        push 64
        pop rdi
        push 1
        pop rsi
        mov r14, rsi
        call reserve
        test eax, eax
        js objtool_LBB17_557
        cmp word[rbp - 88], 0
        je objtool_LBB17_500
        mov rax, qword[rbp - 96]
        movzx eax, word[r15 + 2*rax]
        test rax, rax
        je objtool_LBB17_500
        mov rbx, rax
        mov rax, qword[rbp - 184]
        movzx edx, word[r15 + 2*rax]
        lea rax, [payload]
        mov rcx, qword[rbp - 96]
        mov rax, qword[rax + 8*rcx]
        mov qword[rbp - 88], rax
        mov rax, qword[sym_index]
        mov qword[rbp - 112], rax
        and dword[rax], 0
        xor eax, eax
        mov rcx, qword[new_symbols]
objtool_LBB17_336:
        cmp rax, 24
        je objtool_LBB17_375
        mov byte[rcx + rax], 0
        inc rax
        jmp objtool_LBB17_336
objtool_LBB17_338:
        lea rbx, [objtool_L_str_138]
        jmp objtool_LBB17_557
objtool_LBB17_340:
        mov qword[rbp - 56], 0
        jmp objtool_LBB17_342
objtool_LBB17_341:
        mov qword[rbp - 56], r12
        mov r8, r14
objtool_LBB17_342:
        lea edx, [4*r15]
        push 1
        pop rsi
objtool_LBB17_343:
        cmp rsi, r15
        jae objtool_LBB17_433
        mov r10, rsi
        shl r10, 6
        cmp dword[r10 + r13 + 4], 17
        jne objtool_LBB17_374
        cmp word[rbp - 88], 0
        je objtool_LBB17_557
        add r10, r13
        cmp dword[r10 + 40], r12d
        jne objtool_LBB17_557
        mov r11d, dword[r10 + 44]
        test r11, r11
        je objtool_LBB17_557
        cmp r11d, dword[rbp - 120]
        jae objtool_LBB17_557
        mov r9, qword[r10 + 32]
        cmp r9, 8
        jb objtool_LBB17_557
        cmp r9, rdx
        ja objtool_LBB17_339
        mov ebx, r9d
        and ebx, 3
        jne objtool_LBB17_339
        cmp qword[r10 + 56], 4
        jne objtool_LBB17_339
        cmp qword[r10 + 48], 4
        jne objtool_LBB17_339
        test byte[r10 + 24], 3
        jne objtool_LBB17_339
        cmp qword[r10 + 8], 0
        jne objtool_LBB17_339
        lea rdi, [payload]
        mov r10, qword[rdi + 8*rsi]
        cmp dword[r10], 1
        ja objtool_LBB17_339
        mov rcx, r8
        mov r8, r12
        mov rbx, qword[rbp - 56]
        mov r14, qword[rdi + 8*rbx]
        imul r12, r11, 24
        mov bl, byte[r14 + r12 + 4]
        and bl, 15
        cmp bl, 4
        je objtool_LBB17_339
        movzx r11d, word[r14 + r12 + 6]
        cmp r11w, word[rbp - 64]
        setae r13b
        cmp rsi, r11
        sete dil
        or dil, r13b
        lea r13, [sections]
        jne objtool_LBB17_360
        mov edi, r11d
        shl edi, 6
        cmp dword[rdi + r13 + 4], 17
        je objtool_LBB17_339
objtool_LBB17_360:
        add r14, r12
        lea rdi, [payload]
        mov rdi, qword[rdi + 8*rax]
        mov r14d, dword[r14]
        cmp byte[rdi + r14], 0
        jne objtool_LBB17_365
        cmp bl, 3
        jne objtool_LBB17_339
        test r11w, r11w
        je objtool_LBB17_339
        cmp r11w, word[rbp - 64]
        jae objtool_LBB17_339
        lea rdi, [names]
        mov rdi, qword[rdi + 8*r11]
        cmp byte[rdi], 0
        lea r13, [sections]
        je objtool_LBB17_339
objtool_LBB17_365:
        push 4
        pop rdi
        mov r11d, edi
        mov r12, r8
        mov r8, rcx
        mov ecx, 131084
objtool_LBB17_366:
        mov r11d, r11d
        cmp r9, r11
        lea rbx, [objtool_L_str_108]
        jbe objtool_LBB17_374
        mov ebx, dword[r10 + r11]
        cmp ebx, r15d
        jae objtool_LBB17_339
        cmp rsi, rbx
        jae objtool_LBB17_339
        lea rdi, [group_of]
        cmp word[rdi + 2*rbx], 0
        jne objtool_LBB17_339
        mov rdi, rbx
        shl rdi, 6
        mov r14d, dword[rdi + r13 + 4]
        cmp r14d, 17
        ja objtool_LBB17_372
        bt ecx, r14d
        jb objtool_LBB17_339
objtool_LBB17_372:
        cmp r14d, 1879002115
        je objtool_LBB17_339
        lea rdi, [group_of]
        mov word[rdi + 2*rbx], si
        add r11d, 4
        jmp objtool_LBB17_366
objtool_LBB17_374:
        inc rsi
        jmp objtool_LBB17_343
objtool_LBB17_375:
        mov qword[rbp - 240], rcx
        shl edx, 6
        mov eax, dword[used]
        lea rcx, [new_sections]
        mov qword[rbp - 176], rdx
        mov qword[rdx + rcx + 24], rax
        lea rdi, [objtool_L_str_125]
        call add_string
        test eax, eax
        js objtool_LBB17_518
        shl ebx, 6
        lea rax, [new_sections]
        add rbx, rax
        mov qword[rbp - 248], rbx
        add qword[rbp - 176], rax
        mov al, byte[locals]
        mov byte[rbp - 160], al
        mov al, byte[unused]
        mov byte[rbp - 232], al
        mov al, byte[temporary]
        mov byte[rbp - 73], al
        mov al, byte[debug]
        mov byte[rbp - 140], al
        mov al, byte[keep_files]
        mov byte[rbp - 168], al
        mov al, byte[keep_global]
        mov byte[rbp - 139], al
        mov al, byte[localize_hidden]
        mov byte[rbp - 138], al
        mov al, byte[weaken_all]
        mov byte[rbp - 137], al
        mov rax, qword[rbp - 88]
        lea r12, [rax + 30]
        push 1
        pop rax
        mov dword[rbp - 192], eax
        mov rax, qword[rbp - 128]
        mov r15, r14
objtool_LBB17_377:
        cmp r15, rax
        jae objtool_LBB17_464
        mov rdi, qword[rbp - 88]
        mov esi, r15d
        call symbol_name
        mov r13, rax
        mov rdi, rax
        call output_name
        test rax, rax
        je objtool_LBB17_518
        mov rcx, rax
        mov qword[rbp - 48], r12
        mov r12b, byte[r12 - 2]
        cmp r12b, 16
        setb al
        mov r14d, r12d
        and r14b, 15
        and al, byte[rbp - 160]
        or al, byte[rbp - 64]
        push 1
        pop rbx
        test al, 1
        mov qword[rbp - 72], rcx
        jne objtool_LBB17_391
        test byte[rbp - 232], 1
        je objtool_LBB17_383
        cmp r12b, 16
        jb objtool_LBB17_391
        mov rax, qword[rbp - 48]
        cmp word[rax], 0
        jne objtool_LBB17_386
        jmp objtool_LBB17_391
objtool_LBB17_383:
        cmp r12b, 16
        setb al
        and al, byte[rbp - 73]
        cmp al, 1
        jne objtool_LBB17_386
        mov rdi, rcx
        lea rsi, [objtool_L_str_145]
        call starts
        mov rcx, qword[rbp - 72]
        test eax, eax
        jne objtool_LBB17_391
        mov rdi, rcx
        lea rsi, [objtool_L_str_147]
        call starts
        mov rcx, qword[rbp - 72]
        test eax, eax
        jne objtool_LBB17_391
objtool_LBB17_386:
        test byte[rbp - 140], 1
        je objtool_LBB17_390
        cmp r14b, 4
        je objtool_LBB17_391
        cmp r12b, 15
        ja objtool_LBB17_390
        mov rdi, rcx
        lea rsi, [objtool_L_str_148]
        call starts
        mov rcx, qword[rbp - 72]
        test eax, eax
        jne objtool_LBB17_391
objtool_LBB17_390:
        push 11
        pop rdi
        mov rsi, qword[rbp - 72]
        call find_rule
        mov rcx, qword[rbp - 72]
        xor ebx, ebx
        test rax, rax
        setne bl
objtool_LBB17_391:
        mov rax, qword[rbp - 104]
        mov qword[rbp - 120], r15
        mov r15b, byte[rax + r15]
        test r15b, r15b
        sete r12b
        mov eax, 0
        cmovne ebx, eax
        push 4
        pop rdi
        mov rsi, rcx
        call find_rule
        test rax, rax
        sete al
        push 1
        pop rcx
        cmovne ebx, ecx
        or al, r12b
        test al, 1
        je objtool_LBB17_518
        cmp r14b, 4
        sete al
        test byte[rbp - 168], al
        mov r12, qword[rbp - 48]
        jne objtool_LBB17_394
        push 5
        pop rdi
        mov rsi, qword[rbp - 72]
        call find_rule
        test rax, rax
        je objtool_LBB17_395
objtool_LBB17_394:
        xor ebx, ebx
objtool_LBB17_395:
        movzx eax, word[r12]
        lea ecx, [rax - 65521]
        cmp ecx, 2
        jb objtool_LBB17_398
        test eax, eax
        je objtool_LBB17_398
        lea rcx, [new_index]
        cmp word[rcx + 2*rax], 0
        je objtool_LBB17_399
objtool_LBB17_398:
        test ebx, ebx
        je objtool_LBB17_401
objtool_LBB17_399:
        test r15b, r15b
        jne objtool_LBB17_518
        mov rax, qword[rbp - 112]
        mov r15, qword[rbp - 120]
        and dword[rax + 4*r15], 0
        mov rax, qword[rbp - 128]
        jmp objtool_LBB17_416
objtool_LBB17_401:
        mov rdi, r13
        call reserve_name
        test eax, eax
        je objtool_LBB17_518
        movzx eax, byte[r12 - 2]
        mov ebx, eax
        shr ebx, 4
        movzx ecx, word[r12]
        test cx, cx
        je objtool_LBB17_414
        cmp cx, -14
        je objtool_LBB17_414
        mov ecx, eax
        and ecx, 15
        add ecx, -3
        cmp ecx, 2
        jb objtool_LBB17_414
        cmp al, 15
        ja objtool_LBB17_407
        push 8
        pop rdi
        mov rsi, qword[rbp - 72]
        call find_rule
        xor r14d, r14d
        test rax, rax
        setne r14b
        jmp objtool_LBB17_415
objtool_LBB17_407:
        lea eax, [rbx - 1]
        cmp eax, 1
        ja objtool_LBB17_414
        mov rax, qword[rbp - 48]
        mov r15b, byte[rax - 1]
        push 7
        pop rdi
        mov rsi, qword[rbp - 72]
        call find_rule
        xor r14d, r14d
        test rax, rax
        jne objtool_LBB17_415
        test byte[rbp - 139], 1
        je objtool_LBB17_411
        push 9
        pop rdi
        mov rsi, qword[rbp - 72]
        call find_rule
        test rax, rax
        je objtool_LBB17_415
objtool_LBB17_411:
        and r15b, 3
        dec r15b
        cmp r15b, 2
        setb al
        and al, byte[rbp - 138]
        mov ecx, eax
        or cl, byte[rbp - 137]
        test cl, 1
        je objtool_LBB17_413
        xor al, 1
        movzx r14d, al
        add r14d, r14d
        jmp objtool_LBB17_415
objtool_LBB17_413:
        push 10
        pop rdi
        mov rsi, qword[rbp - 72]
        call find_rule
        push 2
        pop rcx
        mov r14d, ecx
        test rax, rax
        jne objtool_LBB17_415
objtool_LBB17_414:
        mov r14d, ebx
objtool_LBB17_415:
        lea eax, [r14 + 1]
        mov rcx, qword[rbp - 112]
        mov r15, qword[rbp - 120]
        mov dword[rcx + 4*r15], eax
        cmp r14d, 1
        adc dword[rbp - 192], 0
        mov rax, qword[rbp - 128]
        mov r12, qword[rbp - 48]
objtool_LBB17_416:
        inc r15
        add r12, 24
        jmp objtool_LBB17_377
objtool_LBB17_417:
        mov qword[rbp - 96], 0
objtool_LBB17_418:
        mov rcx, qword[required]
        xor eax, eax
objtool_LBB17_419:
        cmp rbx, rax
        je objtool_LBB17_421
        mov byte[rcx + rax], 0
        inc rax
        jmp objtool_LBB17_419
objtool_LBB17_421:
        mov qword[rbp - 120], rcx
        mov rdx, qword[sym_index]
        lea rax, [4*rbx]
        xor ecx, ecx
objtool_LBB17_422:
        cmp rax, rcx
        je objtool_LBB17_424
        mov byte[rdx + rcx], -1
        inc rcx
        jmp objtool_LBB17_422
objtool_LBB17_424:
        mov qword[rbp - 160], rdx
        movzx r15d, word[hdr+60]
        xor r13d, r13d
        push 1
        pop r14
objtool_LBB17_425:
        cmp r14, r15
        jae objtool_LBB17_439
        lea rax, [names]
        mov r12, qword[rax + 8*r14]
        mov rdi, r12
        call selected
        test eax, eax
        je objtool_LBB17_432
        push 3
        pop rdi
        mov rsi, r12
        call find_rule
        test rax, rax
        jne objtool_LBB17_556
        push 2
        pop rdi
        mov rsi, r12
        call find_rule
        test rax, rax
        je objtool_LBB17_431
        cmp dword[rax + 24], 0
        jns objtool_LBB17_556
        lea rcx, [8*r14]
        mov rax, qword[rax + 16]
        lea rdx, [names]
        mov qword[rcx + rdx], rax
objtool_LBB17_431:
        inc r13d
        lea rax, [new_index]
        mov word[rax + 2*r14], r13w
objtool_LBB17_432:
        inc r14
        jmp objtool_LBB17_425
objtool_LBB17_433:
        mov qword[rbp - 48], r8
        mov qword[rbp - 160], r12
        push 1
        pop rax
        lea rcx, [sections+68]
objtool_LBB17_434:
        cmp rax, r15
        jae objtool_LBB17_476
        lea rdx, [group_of]
        movzx edx, word[rdx + 2*rax]
        test dx, dx
        setne sil
        test byte[rcx + 5], 2
        sete dil
        cmp sil, dil
        je objtool_LBB17_339
        cmp dword[rcx], 4
        jne objtool_LBB17_438
        mov esi, dword[rcx + 40]
        lea rdi, [group_of]
        cmp dx, word[rdi + 2*rsi]
        jne objtool_LBB17_339
objtool_LBB17_438:
        inc rax
        add rcx, 64
        jmp objtool_LBB17_434
objtool_LBB17_439:
        test r13d, r13d
        je objtool_LBB17_556
        imul edi, r13d, 40
        add edi, 20
        push 1
        pop rsi
        mov qword[rbp - 176], rdi
        mov qword[rbp - 48], rsi
        call reserve
        test eax, eax
        js objtool_LBB17_556
        mov r12, qword[result_bytes]
        push 20
        pop rdx
        mov rdi, r12
        mov r15, qword[rbp - 72]
        mov rsi, r15
        call memcpy
        mov word[r12 + 2], r13w
        lea rax, [r15 + 20]
        mov qword[rbp - 112], rax
        mov qword[rbp - 168], r12
        lea rax, [r12 - 20]
        mov qword[rbp - 184], rax
        mov al, byte[all]
        mov byte[rbp - 152], al
objtool_LBB17_442:
        movzx eax, word[hdr+60]
        cmp qword[rbp - 48], rax
        jae objtool_LBB17_558
        lea rax, [new_index]
        mov rcx, qword[rbp - 48]
        movzx r13d, word[rax + 2*rcx]
        test r13, r13
        je objtool_LBB17_463
        imul r12, qword[rbp - 48], 40
        mov rax, qword[rbp - 112]
        cmp word[rax + r12 - 6], 0
        jne objtool_LBB17_556
        mov rax, qword[rbp - 112]
        lea r15, [rax + r12]
        add r15, -40
        mov r14d, dword[r15 + 36]
        mov rdi, qword[rbp - 72]
        mov rsi, qword[rbp - 56]
        mov rdx, r15
        mov ecx, dword[rbp - 64]
        lea r8, [rbp - 196]
        lea r9, [rbp - 224]
        call relocation_table
        test eax, eax
        je objtool_LBB17_556
        add r12, qword[rbp - 112]
        imul r13, r13, 40
        add r13, qword[rbp - 184]
        mov rdi, r13
        mov rsi, r15
        push 40
        pop rdx
        call memcpy
        xor eax, eax
objtool_LBB17_447:
        cmp rax, 16
        je objtool_LBB17_449
        mov byte[r13 + rax + 20], 0
        inc rax
        jmp objtool_LBB17_447
objtool_LBB17_449:
        mov qword[rbp - 136], r13
        mov rax, r14
        test al, al
        js objtool_LBB17_461
        mov rax, qword[rbp - 48]
        shl rax, 6
        lea rcx, [sections]
        add rax, rcx
        add rax, 32
        mov qword[rbp - 88], rax
        mov rdi, qword[rax]
        test rdi, rdi
        je objtool_LBB17_454
        mov eax, dword[rbp - 64]
        cmp dword[r12 - 20], eax
        jb objtool_LBB17_556
        push 4
        pop rsi
        call reserve
        test eax, eax
        js objtool_LBB17_556
        mov rcx, qword[rbp - 136]
        mov dword[rcx + 20], eax
        mov edi, eax
        add rdi, qword[rbp - 168]
        lea rax, [payload]
        mov rcx, qword[rbp - 48]
        mov rsi, qword[rax + 8*rcx]
        mov rax, qword[rbp - 88]
        mov rdx, qword[rax]
        call memcpy
objtool_LBB17_454:
        mov eax, dword[rbp - 224]
        test eax, eax
        sete cl
        or cl, byte[rbp - 152]
        test cl, 1
        jne objtool_LBB17_462
        mov ecx, eax
        mov rax, r14
        shr eax, 24
        and eax, 1
        mov r14, rax
        mov qword[rbp - 232], rcx
        add eax, ecx
        mov qword[rbp - 192], rax
        imul rdi, rax, 10
        push 2
        pop rsi
        call reserve
        test eax, eax
        js objtool_LBB17_556
        mov r15d, eax
        mov edi, eax
        add rdi, qword[rbp - 168]
        mov r13d, dword[rbp - 196]
        add r13, qword[rbp - 72]
        imul rax, r14, 10
        mov rsi, r13
        sub rsi, rax
        imul edx, dword[rbp - 192], 10
        call memcpy
        mov rcx, qword[rbp - 136]
        mov dword[rcx + 24], r15d
        movzx eax, word[r12 - 8]
        mov word[rcx + 32], ax
        imul rax, qword[rbp - 232], 10
        xor ecx, ecx
objtool_LBB17_457:
        cmp rax, rcx
        je objtool_LBB17_463
        mov esi, ecx
        and esi, -2
        mov edx, dword[r13 + rsi + 4]
        cmp edx, ebx
        jae objtool_LBB17_556
        mov esi, dword[r13 + rsi]
        mov rdi, qword[rbp - 88]
        cmp qword[rdi], rsi
        jbe objtool_LBB17_556
        mov rsi, qword[rbp - 120]
        mov byte[rsi + rdx], 1
        add rcx, 10
        jmp objtool_LBB17_457
objtool_LBB17_461:
        cmp dword[rbp - 224], 0
        sete al
        or al, byte[rbp - 152]
        test al, 1
        je objtool_LBB17_556
objtool_LBB17_462:
        mov rcx, r14
        mov rdx, qword[rbp - 136]
        mov byte[rdx + 36], cl
        mov byte[rdx + 37], ch
        mov eax, ecx
        shr eax, 16
        mov byte[rdx + 38], al
        shr ecx, 24
        and cl, -2
        mov byte[rdx + 39], cl
objtool_LBB17_463:
        inc qword[rbp - 48]
        jmp objtool_LBB17_442
objtool_LBB17_464:
        mov rax, qword[rbp - 88]
        lea r12, [rax + 32]
        push 1
        pop rax
        mov dword[rbp - 48], eax
        push 1
        pop r13
        mov eax, dword[rbp - 192]
        mov dword[rbp - 64], eax
objtool_LBB17_465:
        cmp r13, qword[rbp - 128]
        jae objtool_LBB17_499
        mov rax, qword[rbp - 112]
        mov ebx, dword[rax + 4*r13]
        test ebx, ebx
        je objtool_LBB17_475
        mov r14b, byte[r12 - 4]
        mov al, byte[r12 - 3]
        mov byte[rbp - 104], al
        movzx eax, word[r12 - 2]
        movups xmm0, dqword[r12]
        movaps dqword[rbp - 224], xmm0
        mov r15d, eax
        cmp ax, word[hdr+60]
        jae objtool_LBB17_469
        movzx eax, r15w
        lea rcx, [new_index]
        movzx r15d, word[rcx + 2*rax]
objtool_LBB17_469:
        mov rdi, qword[rbp - 88]
        mov esi, r13d
        call symbol_name
        mov rdi, rax
        call output_name
        test rax, rax
        je objtool_LBB17_518
        cmp byte[rax], 0
        je objtool_LBB17_472
        mov rdi, rax
        call add_string
        jmp objtool_LBB17_473
objtool_LBB17_472:
        mov rax, qword[rbp - 176]
        mov eax, dword[rax + 24]
objtool_LBB17_473:
        test eax, eax
        js objtool_LBB17_518
        dec ebx
        and r14b, 15
        mov ecx, ebx
        shl cl, 4
        or cl, r14b
        mov rdx, qword[rbp - 176]
        sub eax, dword[rdx + 24]
        xor edx, edx
        xor esi, esi
        test ebx, ebx
        setne dl
        sete sil
        mov r9d, dword[rbp - 64]
        mov edi, r9d
        mov r8d, dword[rbp - 48]
        cmove edi, r8d
        add r8d, esi
        mov dword[rbp - 48], r8d
        add r9d, edx
        mov dword[rbp - 64], r9d
        imul rdx, rdi, 24
        mov rsi, qword[rbp - 240]
        mov dword[rsi + rdx], eax
        mov byte[rsi + rdx + 4], cl
        mov al, byte[rbp - 104]
        mov byte[rsi + rdx + 5], al
        mov word[rsi + rdx + 6], r15w
        movaps xmm0, dqword[rbp - 224]
        movups dqword[rsi + rdx + 8], xmm0
        mov rax, qword[rbp - 112]
        mov dword[rax + 4*r13], edi
objtool_LBB17_475:
        inc r13
        add r12, 24
        jmp objtool_LBB17_465
objtool_LBB17_476:
        push 1
        pop rax
        mov qword[rbp - 56], rax
objtool_LBB17_477:
        cmp qword[rbp - 56], r15
        jae objtool_LBB17_593
        mov rcx, qword[rbp - 56]
        shl rcx, 6
        lea rdx, [sections]
        lea rax, [rdx + rcx]
        mov ecx, dword[rcx + rdx + 4]
        cmp ecx, 4
        je objtool_LBB17_486
        cmp ecx, 1879002115
        jne objtool_LBB17_497
        cmp word[rbp - 88], 0
        je objtool_LBB17_339
        mov rcx, qword[rbp - 160]
        cmp dword[rax + 40], ecx
        jne objtool_LBB17_339
        lea rcx, [payload]
        mov rdx, qword[rbp - 56]
        mov r14, qword[rcx + 8*rdx]
        mov qword[rbp - 224], r14
        add r14, qword[rax + 32]
objtool_LBB17_483:
        cmp qword[rbp - 224], r14
        jae objtool_LBB17_497
        lea rdi, [rbp - 224]
        mov rsi, r14
        call addrsig_next
        test eax, eax
        je objtool_LBB17_339
        cmp eax, dword[rbp - 120]
        jb objtool_LBB17_483
        jmp objtool_LBB17_339
objtool_LBB17_486:
        cmp word[rbp - 88], 0
        je objtool_LBB17_339
        mov rcx, qword[rbp - 160]
        cmp dword[rax + 40], ecx
        jne objtool_LBB17_339
        mov ecx, dword[rax + 44]
        shl rcx, 6
        lea rdx, [sections]
        mov edx, dword[rcx + rdx + 4]
        cmp edx, 16
        ja objtool_LBB17_490
        mov esi, 114946
        bt esi, edx
        jb objtool_LBB17_491
objtool_LBB17_490:
        cmp edx, 1879048193
        jne objtool_LBB17_339
objtool_LBB17_491:
        lea rdx, [sections]
        mov rcx, qword[rcx + rdx + 32]
        mov qword[rbp - 112], rcx
        lea rcx, [payload]
        mov rdx, qword[rbp - 56]
        mov r12, qword[rcx + 8*rdx]
        mov rax, qword[rax + 32]
        xor r13d, r13d
        xor edx, edx
        push 24
        pop rcx
        div rcx
        mov qword[rbp - 96], rax
objtool_LBB17_492:
        mov r13d, r13d
        cmp qword[rbp - 96], r13
        jbe objtool_LBB17_497
        imul r14, r13, 24
        mov rbx, qword[r12 + r14 + 8]
        mov edi, ebx
        call reloc_width
        shr rbx, 32
        cmp ebx, dword[rbp - 48]
        jae objtool_LBB17_339
        add r14, r12
        mov rcx, qword[rbp - 112]
        sub rcx, qword[r14]
        jb objtool_LBB17_339
        inc r13d
        cmp eax, 67108864
        ja objtool_LBB17_492
        mov eax, eax
        cmp rcx, rax
        jae objtool_LBB17_492
        jmp objtool_LBB17_339
objtool_LBB17_497:
        inc qword[rbp - 56]
        jmp objtool_LBB17_477
objtool_LBB17_339:
        lea rbx, [objtool_L_str_108]
        jmp objtool_LBB17_557
objtool_LBB17_499:
        mov eax, dword[used]
        mov rcx, qword[rbp - 176]
        sub rax, qword[rcx + 24]
        mov qword[rcx + 32], rax
        imul eax, dword[rbp - 64], 24
        mov rcx, qword[rbp - 248]
        mov qword[rcx + 32], rax
        mov eax, dword[rbp - 192]
        mov dword[rcx + 44], eax
        lea rax, [payload]
        mov rcx, qword[rbp - 96]
        mov rdx, qword[rbp - 240]
        mov qword[rax + 8*rcx], rdx
        lea r15, [new_index]
objtool_LBB17_500:
        movzx eax, word[hdr+62]
        movzx edx, word[r15 + 2*rax]
        shl edx, 6
        lea rcx, [new_sections]
        add rdx, rcx
        mov qword[rbp - 48], rdx
        cmp ax, word[rbp - 136]
        jne objtool_LBB17_502
        mov rax, qword[rbp - 96]
        cmp word[r15 + 2*rax], 0
        jne objtool_LBB17_503
objtool_LBB17_502:
        mov eax, dword[used]
        mov rcx, qword[rbp - 48]
        mov qword[rcx + 24], rax
        lea rdi, [objtool_L_str_125]
        call add_string
        test eax, eax
        js objtool_LBB17_518
objtool_LBB17_503:
        push 1
        pop r12
        mov rax, qword[result_bytes]
        mov qword[rbp - 64], rax
objtool_LBB17_504:
        movzx eax, word[hdr+60]
        cmp r12, rax
        jae objtool_LBB17_519
        movzx r13d, word[r15 + 2*r12]
        test r13, r13
        je objtool_LBB17_514
        mov r15, r12
        shl r15, 6
        lea rax, [sections]
        cmp dword[r15 + rax + 4], 4
        jne objtool_LBB17_510
        lea rdx, [sections]
        add r15, rdx
        movzx eax, word[hdr+62]
        mov ecx, dword[r15 + 44]
        shl rcx, 6
        mov esi, dword[rcx + rdx]
        lea rcx, [payload]
        add rsi, qword[rcx + 8*rax]
        push 2
        pop rdi
        call find_rule
        test rax, rax
        je objtool_LBB17_510
        push 5
        pop rdi
        push 1
        pop rsi
        call reserve
        test eax, eax
        js objtool_LBB17_518
        mov r14d, eax
        mov edi, eax
        add rdi, qword[rbp - 64]
        lea rsi, [objtool_L_str_146]
        push 5
        pop rdx
        call memcpy
        mov eax, dword[r15 + 44]
        lea rcx, [names]
        mov rdi, qword[rcx + 8*rax]
        call add_string
        test eax, eax
        js objtool_LBB17_518
        jmp objtool_LBB17_512
objtool_LBB17_510:
        lea rax, [names]
        mov rdi, qword[rax + 8*r12]
        call add_string
        test eax, eax
        js objtool_LBB17_518
        mov r14d, eax
objtool_LBB17_512:
        cmp r12, qword[rbp - 56]
        jae objtool_LBB17_515
objtool_LBB17_513:
        mov rax, qword[rbp - 48]
        sub r14d, dword[rax + 24]
        shl r13d, 6
        lea rax, [new_sections]
        mov dword[r13 + rax], r14d
        lea r15, [new_index]
objtool_LBB17_514:
        inc r12
        jmp objtool_LBB17_504
objtool_LBB17_515:
        xor r15d, r15d
        lea rbx, [new_sections+64]
objtool_LBB17_516:
        inc r15
        cmp r15, r13
        jae objtool_LBB17_513
        lea rax, [names]
        mov rdi, qword[rax + 8*r12]
        mov rax, qword[rbp - 48]
        mov rax, qword[rax + 24]
        add rax, qword[rbp - 64]
        mov esi, dword[rbx]
        add rbx, 64
        add rsi, rax
        call same
        test eax, eax
        je objtool_LBB17_516
objtool_LBB17_518:
        lea rbx, [objtool_L_str_119]
        jmp objtool_LBB17_557
objtool_LBB17_519:
        mov ecx, dword[used]
        mov rdx, qword[rbp - 48]
        sub rcx, qword[rdx + 24]
        mov qword[rdx + 32], rcx
        push 1
        pop rcx
        mov rdx, qword[sym_index]
        mov qword[rbp - 104], rdx
        mov qword[rbp - 48], rcx
objtool_LBB17_520:
        movzx eax, ax
        cmp qword[rbp - 48], rax
        jae objtool_LBB17_553
        lea rax, [new_index]
        mov rcx, qword[rbp - 48]
        movzx eax, word[rax + 2*rcx]
        test rax, rax
        je objtool_LBB17_551
        mov rcx, qword[rbp - 48]
        cmp rcx, qword[rbp - 184]
        je objtool_LBB17_551
        movzx ecx, word[hdr+62]
        cmp qword[rbp - 48], rcx
        je objtool_LBB17_551
        shl eax, 6
        lea rcx, [new_sections]
        lea rdx, [rcx + rax]
        mov qword[rbp - 56], rdx
        mov eax, dword[rax + rcx + 4]
        cmp eax, 8
        je objtool_LBB17_527
        mov edi, 0
        cmp eax, 1879002115
        je objtool_LBB17_528
        mov rax, qword[rbp - 56]
        mov rdi, qword[rax + 32]
        jmp objtool_LBB17_528
objtool_LBB17_527:
        xor edi, edi
objtool_LBB17_528:
        mov rax, qword[rbp - 56]
        mov rsi, qword[rax + 48]
        call reserve
        test eax, eax
        js objtool_LBB17_518
        mov r14d, eax
        mov eax, eax
        mov r12, rax
        mov rdx, qword[rbp - 56]
        mov qword[rdx + 24], rax
        mov eax, dword[rdx + 4]
        cmp eax, 1879002115
        je objtool_LBB17_536
        cmp eax, 8
        je objtool_LBB17_551
        add r12, qword[rbp - 64]
        cmp eax, 17
        je objtool_LBB17_543
        cmp eax, 4
        jne objtool_LBB17_549
        lea rax, [payload]
        mov rcx, qword[rbp - 48]
        mov r14, qword[rax + 8*rcx]
        xor r13d, r13d
        xor eax, eax
        push 24
        pop r15
objtool_LBB17_534:
        mov ebx, eax
        mov rax, qword[rbp - 56]
        mov rax, qword[rax + 32]
        xor edx, edx
        div r15
        cmp rax, rbx
        jbe objtool_LBB17_551
        imul rax, rbx, 24
        movups xmm0, dqword[r14 + rax]
        movaps dqword[rbp - 224], xmm0
        mov rax, qword[r14 + rax + 16]
        mov qword[rbp - 208], rax
        mov eax, dword[rbp - 212]
        mov rcx, qword[rbp - 104]
        mov eax, dword[rcx + 4*rax]
        mov dword[rbp - 212], eax
        mov edi, r13d
        add rdi, r12
        lea rsi, [rbp - 224]
        push 24
        pop r15
        mov rdx, r15
        call memcpy
        lea eax, [rbx + 1]
        add r13d, 24
        jmp objtool_LBB17_534
objtool_LBB17_536:
        lea rax, [payload]
        mov rcx, qword[rbp - 48]
        mov rax, qword[rax + 8*rcx]
        mov qword[rbp - 224], rax
        mov rcx, qword[rbp - 56]
        mov r15, qword[rcx + 32]
        add r15, rax
objtool_LBB17_537:
        cmp rax, r15
        jae objtool_LBB17_552
        lea rdi, [rbp - 224]
        mov rsi, r15
        call addrsig_next
        mov eax, eax
        mov rcx, qword[rbp - 104]
        mov r13d, dword[rcx + 4*rax]
        push 1
        pop rbx
objtool_LBB17_539:
        test r13d, r13d
        je objtool_LBB17_542
        mov rdi, rbx
        mov rsi, rbx
        call reserve
        test eax, eax
        js objtool_LBB17_518
        mov ecx, r13d
        and ecx, 127
        xor edx, edx
        cmp r13d, 127
        seta dl
        shl edx, 7
        or edx, ecx
        mov eax, eax
        mov rcx, qword[rbp - 64]
        mov byte[rcx + rax], dl
        shr r13d, 7
        jmp objtool_LBB17_539
objtool_LBB17_542:
        mov rax, qword[rbp - 224]
        jmp objtool_LBB17_537
objtool_LBB17_543:
        mov rdx, qword[rbp - 56]
        mov eax, dword[rdx + 44]
        mov rcx, qword[rbp - 104]
        mov eax, dword[rcx + 4*rax]
        mov dword[rdx + 44], eax
        test eax, eax
        je objtool_LBB17_518
        lea rax, [payload]
        mov rbx, qword[rbp - 48]
        mov r14, qword[rax + 8*rbx]
        mov rdi, r12
        mov rsi, r14
        push 4
        pop rdx
        call memcpy
        mov rax, rbx
        shl rax, 6
        lea rcx, [sections]
        add rax, rcx
        add rax, 32
        push 4
        pop rdx
        mov ecx, edx
objtool_LBB17_545:
        mov edx, edx
        mov esi, ecx
        cmp qword[rax], rdx
        jbe objtool_LBB17_550
        mov edi, dword[r14 + rdx]
        lea r8, [new_index]
        movzx ebx, word[r8 + 2*rdi]
        test bx, bx
        je objtool_LBB17_548
        mov rdi, r12
        mov byte[r12 + rsi], bl
        mov byte[rdi + rsi + 1], bh
        and word[r12 + rsi + 2], 0
        add ecx, 4
objtool_LBB17_548:
        add edx, 4
        jmp objtool_LBB17_545
objtool_LBB17_549:
        lea rax, [payload]
        mov rcx, qword[rbp - 48]
        mov rsi, qword[rax + 8*rcx]
        mov rax, qword[rbp - 56]
        mov rdx, qword[rax + 32]
        mov rdi, r12
        call memcpy
        jmp objtool_LBB17_551
objtool_LBB17_550:
        mov rax, qword[rbp - 56]
        cmp qword[rax + 32], rsi
        jne objtool_LBB17_518
objtool_LBB17_551:
        inc qword[rbp - 48]
        movzx eax, word[hdr+60]
        jmp objtool_LBB17_520
objtool_LBB17_552:
        mov eax, dword[used]
        sub eax, r14d
        mov rcx, qword[rbp - 56]
        mov qword[rcx + 32], rax
        jmp objtool_LBB17_551
objtool_LBB17_553:
        mov rax, qword[rbp - 152]
        shl eax, 6
        movsxd r14, eax
        push 8
        pop rsi
        mov rdi, r14
        call reserve
        test eax, eax
        lea rbx, [objtool_L_str_119]
        js objtool_LBB17_557
        mov ebx, eax
        mov qword[hdr+40], rbx
        lea rsi, [hdr]
        movzx eax, word[hdr+62]
        lea rcx, [new_index]
        movzx eax, word[rcx + 2*rax]
        mov word[hdr+62], ax
        mov rax, qword[rbp - 152]
        mov word[hdr+60], ax
        push 64
        pop rdx
        mov r15, qword[rbp - 64]
        mov rdi, r15
        call memcpy
        add r15, rbx
        lea rsi, [new_sections]
        mov rdi, r15
        mov rdx, r14
        call memcpy
        jmp objtool_LBB17_99
objtool_LBB17_555:
        mov rax, qword[rbp - 96]
        dec eax
        mov rcx, qword[rbp - 104]
        cmp byte[rcx + rax], 0
        je objtool_LBB17_418
objtool_LBB17_556:
        lea rbx, [objtool_L_str_117]
objtool_LBB17_557:
        mov rax, rbx
        add rsp, 216
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
objtool_LBB17_558:
        mov al, byte[debug]
        mov byte[rbp - 232], al
        mov al, byte[unused]
        mov cl, byte[locals]
        mov byte[rbp - 192], al
        or cl, al
        mov byte[rbp - 240], cl
        mov al, byte[temporary]
        mov byte[rbp - 73], al
        mov al, byte[keep_files]
        mov byte[rbp - 136], al
        mov qword[rbp - 64], 0
        mov qword[rbp - 88], 0
objtool_LBB17_559:
        cmp dword[rbp - 64], ebx
        jae objtool_LBB17_594
        mov rcx, qword[rbp - 64]
        mov edx, ecx
        mov qword[rbp - 112], rdx
        imul r12, rdx, 18
        mov rax, qword[rbp - 128]
        movzx edx, byte[rax + r12 + 17]
        mov eax, ebx
        sub eax, ecx
        mov qword[rbp - 72], rdx
        cmp eax, edx
        jbe objtool_LBB17_556
        mov rax, qword[rbp - 128]
        movzx ecx, word[rax + r12 + 12]
        movzx eax, byte[rax + r12 + 16]
        mov dword[rbp - 48], eax
        mov qword[rbp - 56], rcx
        cmp cx, -3
        ja objtool_LBB17_563
        mov rax, qword[rbp - 56]
        cmp ax, word[hdr+60]
        jae objtool_LBB17_556
objtool_LBB17_563:
        add r12, qword[rbp - 128]
        mov rdi, r12
        mov rsi, qword[rbp - 104]
        mov rdx, qword[rbp - 96]
        lea rcx, [rbp - 224]
        call coff_symbol
        test rax, rax
        je objtool_LBB17_556
        mov r14, rax
        mov rdi, rax
        call output_name
        test rax, rax
        je objtool_LBB17_556
        mov r15, rax
        push 1
        pop r13
        test byte[rbp - 152], 1
        jne objtool_LBB17_575
        test byte[rbp - 232], 1
        je objtool_LBB17_568
        cmp dword[rbp - 48], 103
        sete al
        cmp word[rbp - 56], -2
        sete cl
        or cl, al
        jne objtool_LBB17_575
objtool_LBB17_568:
        cmp dword[rbp - 48], 2
        je objtool_LBB17_573
        cmp dword[rbp - 48], 105
        je objtool_LBB17_573
        test byte[rbp - 240], 1
        jne objtool_LBB17_575
        test byte[rbp - 73], 1
        je objtool_LBB17_573
        mov rdi, r15
        lea rsi, [objtool_L_str_145]
        call starts
        test eax, eax
        jne objtool_LBB17_575
objtool_LBB17_573:
        cmp word[rbp - 56], 0
        sete al
        and al, byte[rbp - 192]
        xor r13d, r13d
        cmp al, 1
        jne objtool_LBB17_575
        xor r13d, r13d
        cmp dword[r12 + 8], 0
        sete r13b
objtool_LBB17_575:
        mov rax, qword[rbp - 120]
        mov rcx, qword[rbp - 112]
        mov r12b, byte[rax + rcx]
        test r12b, r12b
        mov eax, 0
        cmovne r13d, eax
        push 4
        pop rdi
        mov rsi, r15
        call find_rule
        test rax, rax
        push 1
        pop rax
        cmovne r13d, eax
        je objtool_LBB17_577
        test r12b, r12b
        jne objtool_LBB17_556
objtool_LBB17_577:
        cmp byte[rbp - 48], 103
        sete al
        test byte[rbp - 136], al
        jne objtool_LBB17_579
        push 5
        pop rdi
        mov rsi, r15
        call find_rule
        test rax, rax
        je objtool_LBB17_580
objtool_LBB17_579:
        xor r13d, r13d
objtool_LBB17_580:
        cmp qword[rbp - 56], 0
        je objtool_LBB17_583
        mov rax, qword[rbp - 56]
        cmp ax, word[hdr+60]
        jae objtool_LBB17_583
        lea rax, [new_index]
        mov rcx, qword[rbp - 56]
        cmp word[rax + 2*rcx], 0
        je objtool_LBB17_591
objtool_LBB17_583:
        test r13d, r13d
        jne objtool_LBB17_591
        mov rdi, r14
        call reserve_name
        test eax, eax
        je objtool_LBB17_556
        cmp dword[rbp - 72], 0
        setne al
        cmp byte[rbp - 48], 103
        setne cl
        and cl, al
        cmp cl, 1
        jne objtool_LBB17_590
        cmp qword[rbp - 56], 0
        je objtool_LBB17_556
        cmp byte[rbp - 48], 3
        jne objtool_LBB17_556
        cmp byte[rbp - 72], 1
        jne objtool_LBB17_556
        mov rax, qword[rbp - 56]
        cmp ax, word[hdr+60]
        jae objtool_LBB17_556
objtool_LBB17_590:
        mov rax, qword[rbp - 160]
        mov rcx, qword[rbp - 88]
        mov rdx, qword[rbp - 112]
        mov dword[rax + 4*rdx], ecx
        mov rax, qword[rbp - 72]
        add ecx, eax
        inc ecx
        mov qword[rbp - 88], rcx
        jmp objtool_LBB17_592
objtool_LBB17_591:
        test r12b, r12b
        jne objtool_LBB17_556
objtool_LBB17_592:
        mov rax, qword[rbp - 64]
        mov rcx, qword[rbp - 72]
        add eax, ecx
        inc eax
        mov qword[rbp - 64], rax
        jmp objtool_LBB17_559
objtool_LBB17_593:
        mov di, 1
        xor r13d, r13d
        mov rcx, qword[rbp - 136]
        mov rdx, qword[rbp - 88]
        mov rsi, qword[rbp - 64]
        mov r9b, 1
        jmp objtool_LBB17_27
objtool_LBB17_594:
        imul eax, dword[rbp - 88], 18
        mov qword[rbp - 56], rax
        lea edi, [rax + 4]
        push 4
        pop rsi
        call reserve
        test eax, eax
        js objtool_LBB17_556
        mov r13d, eax
        mov rcx, qword[rbp - 168]
        mov edx, eax
        mov byte[rcx + 8], dl
        mov byte[rcx + 9], dh
        shr eax, 16
        mov byte[rcx + 10], al
        mov eax, r13d
        shr eax, 24
        mov byte[rcx + 11], al
        mov rdx, qword[rbp - 88]
        mov byte[rcx + 12], dl
        mov byte[rcx + 13], dh
        mov eax, edx
        shr eax, 16
        mov byte[rcx + 14], al
        mov eax, edx
        shr eax, 24
        mov byte[rcx + 15], al
        mov rax, qword[rbp - 56]
        add eax, r13d
        mov qword[rbp - 56], rax
        push 1
        pop r14
        push 1
        pop r15
objtool_LBB17_596:
        movzx eax, word[hdr+60]
        cmp r14, rax
        jae objtool_LBB17_605
        lea rax, [new_index]
        movzx eax, word[rax + 2*r14]
        test rax, rax
        je objtool_LBB17_604
        imul r12, rax, 40
        add r12, qword[rbp - 184]
        lea rax, [names]
        mov rsi, qword[rax + 8*r14]
        mov rdi, r12
        mov rdx, qword[rbp - 56]
        mov ecx, r15d
        call coff_put_name
        test eax, eax
        je objtool_LBB17_556
        mov esi, dword[used]
        mov rdi, qword[rbp - 168]
        mov rdx, r12
        mov rcx, qword[rbp - 176]
        lea r8, [rbp - 224]
        lea r9, [rbp - 196]
        call relocation_table
        test eax, eax
        je objtool_LBB17_556
        mov ecx, dword[rbp - 196]
        mov eax, dword[rbp - 224]
        add rax, qword[rbp - 168]
        imul rcx, rcx, 10
        xor edx, edx
objtool_LBB17_601:
        cmp rcx, rdx
        je objtool_LBB17_604
        mov esi, edx
        and esi, -2
        mov edi, dword[rax + rsi + 4]
        mov r8, qword[rbp - 160]
        mov edi, dword[r8 + 4*rdi]
        cmp edi, dword[rbp - 88]
        jae objtool_LBB17_556
        mov dword[rax + rsi + 4], edi
        add rdx, 10
        jmp objtool_LBB17_601
objtool_LBB17_604:
        inc r14
        jmp objtool_LBB17_596
objtool_LBB17_605:
        mov eax, r13d
        add rax, qword[rbp - 168]
        mov qword[rbp - 48], rax
        xor r13d, r13d
objtool_LBB17_606:
        cmp r13d, ebx
        jae objtool_LBB17_619
        mov eax, r13d
        imul rcx, rax, 18
        mov rdx, qword[rbp - 128]
        movzx edx, byte[rdx + rcx + 17]
        mov qword[rbp - 64], rdx
        mov rdx, qword[rbp - 160]
        mov eax, dword[rdx + 4*rax]
        cmp eax, dword[rbp - 88]
        jae objtool_LBB17_618
        mov rdx, qword[rbp - 128]
        lea r15, [rdx + rcx]
        movzx r14d, word[rdx + rcx + 12]
        imul r12d, eax, 18
        add r12, qword[rbp - 48]
        imul rdx, qword[rbp - 64], 18
        add rdx, 18
        mov rdi, r12
        mov rsi, r15
        call memcpy
        mov rdi, r15
        mov rsi, qword[rbp - 104]
        mov rdx, qword[rbp - 96]
        lea rcx, [rbp - 224]
        call coff_symbol
        mov rdi, rax
        call output_name
        test rax, rax
        je objtool_LBB17_556
        mov rdi, r12
        mov rsi, rax
        mov rdx, qword[rbp - 56]
        xor ecx, ecx
        call coff_put_name
        test eax, eax
        je objtool_LBB17_556
        test r14, r14
        je objtool_LBB17_618
        cmp r14w, word[hdr+60]
        jae objtool_LBB17_618
        lea rax, [new_index]
        movzx eax, word[rax + 2*r14]
        mov word[r12 + 12], ax
        cmp dword[rbp - 64], 0
        je objtool_LBB17_618
        cmp byte[r15 + 16], 3
        jne objtool_LBB17_618
        lea rax, [new_index]
        movzx eax, word[rax + 2*r14]
        imul rax, rax, 40
        mov rcx, qword[rbp - 168]
        movzx eax, word[rcx + rax + 12]
        mov word[r12 + 22], ax
        cmp byte[r12 + 32], 5
        jne objtool_LBB17_618
        movzx eax, word[r12 + 30]
        cmp ax, word[hdr+60]
        jae objtool_LBB17_556
        lea rcx, [new_index]
        movzx eax, word[rcx + 2*rax]
        test ax, ax
        je objtool_LBB17_556
        mov word[r12 + 30], ax
objtool_LBB17_618:
        mov rax, qword[rbp - 64]
        add r13d, eax
        inc r13d
        jmp objtool_LBB17_606
objtool_LBB17_619:
        mov rdx, qword[rbp - 56]
        mov eax, edx
        mov ecx, dword[used]
        sub ecx, edx
        mov rdx, qword[rbp - 168]
        mov dword[rdx + rax], ecx
        jmp objtool_LBB17_99
publish:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov ebx, edx
        mov r14, rsi
        mov rdx, rdi
        xor r15d, r15d
        push 11
        pop rdi
        push 6
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call object_call
        test rax, rax
        jne objtool_LBB18_7
        xor r12d, r12d
        mov r15d, 16384
objtool_LBB18_2:
        mov r13d, ebx
        sub r13d, r12d
        jbe objtool_LBB18_5
        cmp r13d, r15d
        cmovae r13d, r15d
        mov edx, r12d
        add rdx, r14
        push 11
        pop rdi
        push 7
        pop rsi
        mov rcx, r13
        xor r8d, r8d
        call object_call
        add r13d, r12d
        mov r12d, r13d
        test rax, rax
        je objtool_LBB18_2
        jmp objtool_LBB18_4
objtool_LBB18_5:
        push 11
        pop rdi
        push 8
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call object_call
        test rax, rax
        je objtool_LBB18_6
objtool_LBB18_4:
        xor r15d, r15d
        push 11
        pop rdi
        push 9
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call object_call
objtool_LBB18_7:
        mov eax, r15d
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
objtool_LBB18_6:
        push 1
        pop r15
        jmp objtool_LBB18_7
writable:
        push rbp
        mov rbp, rsp
        sub rsp, 64
        mov rdx, rdi
        push 11
        pop rdi
        push 38
        pop rsi
        lea rcx, [rbp - 64]
        xor r8d, r8d
        call object_call
        cmp rax, -3
        jne objtool_LBB19_2
        push 1
        pop rcx
        jmp objtool_LBB19_3
objtool_LBB19_2:
        mov rdx, qword[rbp - 56]
        and edx, 17
        xor ecx, ecx
        or rax, rdx
        sete cl
objtool_LBB19_3:
        mov eax, ecx
        add rsp, 64
        pop rbp
        ret
normalize:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov rbx, rsi
        mov r14, rdi
        mov al, byte[rdi]
        test al, al
        je objtool_LBB20_7
        cmp byte[r14 + 1], 58
        jne objtool_LBB20_5
        xor r15d, r15d
        cmp al, 48
        je objtool_LBB20_4
        mov byte[rbx], al
        mov byte[rbx + 1], 58
        push 2
        pop r15
objtool_LBB20_4:
        add r14, 2
        jmp objtool_LBB20_12
objtool_LBB20_5:
        cmp al, 47
        jne objtool_LBB20_7
objtool_LBB20_6:
        xor r15d, r15d
        jmp objtool_LBB20_12
objtool_LBB20_7:
        cmp byte[obj_cwd], 0
        jne objtool_LBB20_9
        lea rdx, [obj_cwd]
        xor r12d, r12d
        push 10
        pop rdi
        push 75
        pop rsi
        mov ecx, 4096
        xor r8d, r8d
        call object_call
        test rax, rax
        jle objtool_LBB20_37
objtool_LBB20_9:
        lea r15, [obj_cwd]
        lea rsi, [objtool_L_str_91]
        mov rdi, r15
        call starts
        test eax, eax
        lea r13, [obj_cwd+2]
        cmove r13, r15
        mov rdi, r13
        call length
        mov r15d, eax
        mov r12d, eax
        mov rdi, rbx
        mov rsi, r13
        mov rdx, r12
        call memcpy
        inc r15d
        mov rax, r12
objtool_LBB20_10:
        sub rax, 1
        jb objtool_LBB20_6
        dec r15d
        cmp byte[rbx + r12 - 1], 47
        mov r12, rax
        je objtool_LBB20_10
objtool_LBB20_12:
        mov rdx, r14
objtool_LBB20_13:
        mov r14, rdx
objtool_LBB20_14:
        movzx ecx, byte[r14]
        cmp ecx, 47
        jne objtool_LBB20_15
        inc r14
        jmp objtool_LBB20_14
objtool_LBB20_15:
        mov eax, r15d
        test ecx, ecx
        je objtool_LBB20_34
        xor r12d, r12d
        mov edx, ecx
objtool_LBB20_17:
        test dl, dl
        je objtool_LBB20_20
        movzx edx, dl
        cmp edx, 47
        je objtool_LBB20_20
        mov dl, byte[r14 + r12 + 1]
        inc r12
        jmp objtool_LBB20_17
objtool_LBB20_20:
        cmp r12d, 1
        jne objtool_LBB20_21
        lea rdx, [r14 + r12]
        cmp cl, 46
        je objtool_LBB20_13
        jmp objtool_LBB20_30
objtool_LBB20_21:
        cmp r12d, 2
        jne objtool_LBB20_30
        cmp cl, 46
        jne objtool_LBB20_30
        cmp byte[r14 + 1], 46
        jne objtool_LBB20_30
objtool_LBB20_24:
        test rax, rax
        je objtool_LBB20_25
        dec rax
        mov ecx, eax
        movzx ecx, byte[rbx + rcx]
        cmp ecx, 58
        je objtool_LBB20_28
        cmp ecx, 47
        jne objtool_LBB20_24
objtool_LBB20_28:
        lea r15d, [rax + 1]
        cmp cl, 47
        cmove r15d, eax
        jmp objtool_LBB20_33
objtool_LBB20_30:
        lea ecx, [r15 + r12]
        add ecx, -4095
        cmp ecx, -4096
        jb objtool_LBB20_31
        lea edi, [r15 + 1]
        mov byte[rbx + rax], 47
        add rdi, rbx
        mov edx, r12d
        mov rsi, r14
        call memcpy
        add r15d, r12d
        inc r15d
objtool_LBB20_33:
        add r14, r12
        jmp objtool_LBB20_12
objtool_LBB20_25:
        xor r15d, r15d
        jmp objtool_LBB20_33
objtool_LBB20_34:
        xor ecx, ecx
objtool_LBB20_35:
        cmp rax, rcx
        je objtool_LBB20_36
        mov dl, byte[rbx + rcx]
        lea esi, [rdx - 97]
        cmp sil, 25
        ja objtool_LBB20_40
        add dl, -32
        mov byte[rbx + rcx], dl
objtool_LBB20_40:
        inc rcx
        jmp objtool_LBB20_35
objtool_LBB20_36:
        mov byte[rbx + rax], 0
        xor r12d, r12d
        test r15d, r15d
        setne r12b
objtool_LBB20_37:
        mov eax, r12d
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
objtool_LBB20_31:
        xor r12d, r12d
        jmp objtool_LBB20_37
distinct:
        push rbp
        mov rbp, rsp
        lea rsi, [path_b]
        call normalize
        test eax, eax
        je objtool_LBB21_1
        lea rdi, [path_a]
        lea rsi, [path_b]
        call same
        xor eax, 1
        jmp objtool_LBB21_3
objtool_LBB21_1:
        xor eax, eax
objtool_LBB21_3:
        pop rbp
        ret
ar_header:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov ebx, edx
        mov r15, rsi
        mov r14, rdi
        test rsi, rsi
        je objtool_LBB22_1
        cmp r14, r15
        je objtool_LBB22_7
        push 48
        pop rdx
        mov rdi, r14
        mov rsi, r15
        call memcpy
        jmp objtool_LBB22_7
objtool_LBB22_1:
        xor eax, eax
objtool_LBB22_2:
        cmp rax, 48
        je objtool_LBB22_4
        mov byte[r14 + rax], 32
        inc rax
        jmp objtool_LBB22_2
objtool_LBB22_4:
        mov byte[r14], 47
objtool_LBB22_7:
        test r15, r15
        je objtool_LBB22_9
        test byte[deterministic], 1
        je objtool_LBB22_13
objtool_LBB22_9:
        xor eax, eax
objtool_LBB22_10:
        cmp rax, 32
        je objtool_LBB22_12
        mov byte[r14 + rax + 16], 32
        inc rax
        jmp objtool_LBB22_10
objtool_LBB22_12:
        mov al, 48
        mov byte[r14 + 34], al
        mov byte[r14 + 28], al
        mov byte[r14 + 16], al
        lea rdi, [r14 + 40]
        lea rsi, [objtool_L_str_106]
        push 6
        pop rdx
        call memcpy
objtool_LBB22_13:
        lea rdi, [r14 + 48]
        xor eax, eax
objtool_LBB22_14:
        cmp rax, 10
        je objtool_LBB22_16
        mov byte[rdi + rax], 32
        inc rax
        jmp objtool_LBB22_14
objtool_LBB22_16:
        mov word[r14 + 58], 2656
        test bl, 1
        je objtool_LBB22_18
        lea eax, [rbx + 60]
        mov byte[r14 + rax], 10
objtool_LBB22_18:
        mov esi, ebx
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        jmp ar_decimal
ar_decimal:
        push rbp
        mov rbp, rsp
        push 1
        pop r8
        push 10
        pop rcx
        mov eax, esi
objtool_LBB23_1:
        cmp eax, 9
        jbe objtool_LBB23_2
        inc r8d
        xor edx, edx
        div ecx
        jmp objtool_LBB23_1
objtool_LBB23_2:
        mov r8d, r8d
        mov r9, r8
objtool_LBB23_3:
        sub r9, 1
        jb objtool_LBB23_5
        mov eax, esi
        xor edx, edx
        div ecx
        or dl, 48
        mov byte[rdi + r8 - 1], dl
        mov r8, r9
        mov esi, eax
        jmp objtool_LBB23_3
objtool_LBB23_5:
        pop rbp
        ret
ar_number:
        push rbp
        mov rbp, rsp
        mov eax, edx
        mov esi, esi
        xor r8d, r8d
        xor r9d, r9d
objtool_LBB24_1:
        cmp rsi, r8
        je objtool_LBB24_4
        movzx r10d, byte[rdi + r8]
        lea r11d, [r10 - 48]
        cmp r11d, edx
        jae objtool_LBB24_5
        imul r9, rax
        inc r8
        add r9, r10
        add r9, -48
        jmp objtool_LBB24_1
objtool_LBB24_4:
        mov r8d, esi
objtool_LBB24_5:
        test rcx, rcx
        je objtool_LBB24_9
        xor eax, eax
        test r8d, r8d
        je objtool_LBB24_13
        cmp r9, 67108864
        ja objtool_LBB24_13
        mov dword[rcx], r9d
objtool_LBB24_9:
        mov ecx, r8d
        push 1
        pop rax
objtool_LBB24_10:
        cmp rcx, rsi
        jae objtool_LBB24_13
        cmp byte[rdi + rcx], 32
        lea rcx, [rcx + 1]
        je objtool_LBB24_10
        xor eax, eax
objtool_LBB24_13:
        pop rbp
        ret
ar_label:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov rbx, rdx
        mov r15d, esi
        mov r14, rdi
        mov rdi, rdx
        call length
        cmp r15d, eax
        jne objtool_LBB25_1
        mov rdi, r14
        mov rsi, rbx
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        jmp starts
objtool_LBB25_1:
        xor eax, eax
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
ar_name:
        push rbp
        mov rbp, rsp
        lea ecx, [rsi - 256]
        xor eax, eax
        cmp ecx, -255
        jb objtool_LBB26_11
        mov ecx, esi
        movzx edx, byte[rdi + rcx - 1]
        cmp edx, 32
        je objtool_LBB26_11
        cmp edx, 46
        je objtool_LBB26_11
        xor edx, edx
        mov rax, 35184372090881
objtool_LBB26_4:
        cmp rcx, rdx
        je objtool_LBB26_10
        mov sil, byte[rdi + rdx]
        cmp sil, 32
        jb objtool_LBB26_10
        movzx esi, sil
        lea r8d, [rsi - 47]
        cmp r8d, 45
        ja objtool_LBB26_7
        bt rax, r8
        jb objtool_LBB26_10
objtool_LBB26_7:
        cmp esi, 127
        je objtool_LBB26_10
        inc rdx
        jmp objtool_LBB26_4
objtool_LBB26_10:
        xor eax, eax
        cmp rdx, rcx
        setae al
objtool_LBB26_11:
        pop rbp
        ret
gnu_read:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov r14d, esi
        mov rbx, rdi
        cmp esi, 8
        jne objtool_LBB27_3
        mov rdi, rbx
        call ar_word
        test eax, eax
        je objtool_LBB27_3
        push -1
        pop rax
        pop rbx
        pop r14
        pop rbp
        ret
objtool_LBB27_3:
        mov eax, r14d
        lea rdi, [rbx + rax]
        add rdi, -4
        pop rbx
        pop r14
        pop rbp
        jmp ar_word
ar_target:
        push rbp
        mov rbp, rsp
        xor edx, edx
        mov esi, dword[archive+24]
        lea rcx, [archive]
        mov eax, esi
objtool_LBB28_1:
        cmp edx, eax
        jae objtool_LBB28_5
        lea r8d, [rax + rdx]
        shr r8d, 1
        imul r9, r8, 36
        cmp dword[r9 + rcx + 52], edi
        jb objtool_LBB28_3
        mov eax, r8d
        jmp objtool_LBB28_1
objtool_LBB28_3:
        inc r8d
        mov edx, r8d
        jmp objtool_LBB28_1
objtool_LBB28_5:
        xor eax, eax
        cmp edx, esi
        je objtool_LBB28_8
        mov edx, edx
        imul rdx, rdx, 36
        cmp dword[rdx + rcx + 52], edi
        jne objtool_LBB28_8
        lea rax, [rdx + rcx]
        add rax, 52
        mov byte[rax + 33], 1
        push 1
        pop rax
objtool_LBB28_8:
        pop rbp
        ret
ar_word:
        push rbp
        mov rbp, rsp
        mov eax, dword[rdi]
        bswap eax
        pop rbp
        ret
coff_symbol:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rax, rdi
        cmp dword[rdi], 0
        je objtool_LBB30_2
        mov rbx, rcx
        push 8
        pop rdx
        mov rdi, rcx
        mov rsi, rax
        call memcpy
        mov byte[rbx + 8], 0
        jmp objtool_LBB30_3
objtool_LBB30_2:
        mov eax, dword[rax + 4]
        add rsi, rax
        xor ecx, ecx
        cmp eax, edx
        cmovae rsi, rcx
        cmp eax, 4
        cmovb rsi, rcx
        mov rbx, rsi
objtool_LBB30_3:
        mov rax, rbx
        add rsp, 8
        pop rbx
        pop rbp
        ret
bsd_put:
        push rbp
        mov rbp, rsp
        mov dword[rdi], edx
        cmp esi, 8
        jne objtool_LBB31_2
        and dword[rdi + 4], 0
objtool_LBB31_2:
        pop rbp
        ret
gnu_put:
        push rbp
        mov rbp, rsp
        cmp esi, 8
        jne objtool_LBB32_2
        and dword[rdi], 0
objtool_LBB32_2:
        mov eax, esi
        bswap edx
        mov dword[rdi + rax - 4], edx
        pop rbp
        ret
ar_sift:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov qword[rbp - 56], rcx
        mov r15d, edx
        mov r13d, esi
        mov r14, rdi
        mov eax, esi
        mov rax, qword[rdi + 8*rax]
        mov qword[rbp - 48], rax
objtool_LBB33_1:
        lea r12d, [2*r13 + 1]
        mov ebx, r13d
        cmp r12d, r15d
        jae objtool_LBB33_7
        add r13d, r13d
        add r13d, 2
        cmp r13d, r15d
        jae objtool_LBB33_5
        mov eax, r12d
        mov ecx, r13d
        mov rdi, qword[r14 + 8*rax]
        mov rsi, qword[r14 + 8*rcx]
        mov rdx, qword[rbp - 56]
        call ar_less
        test eax, eax
        je objtool_LBB33_5
        mov r12d, r13d
objtool_LBB33_5:
        mov r13d, r12d
        mov eax, r12d
        mov r12, qword[r14 + 8*rax]
        mov rdi, qword[rbp - 48]
        mov rsi, r12
        mov rdx, qword[rbp - 56]
        call ar_less
        test eax, eax
        je objtool_LBB33_7
        mov qword[r14 + 8*rbx], r12
        jmp objtool_LBB33_1
objtool_LBB33_7:
        mov rax, qword[rbp - 48]
        mov qword[r14 + 8*rbx], rax
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ar_less:
        push rbp
        mov rbp, rsp
        mov eax, edi
        mov ecx, esi
objtool_LBB34_1:
        mov r8b, byte[rdx + rax]
        mov r9b, byte[rdx + rcx]
        test r8b, r8b
        je objtool_LBB34_4
        cmp r8b, r9b
        jne objtool_LBB34_4
        inc rdx
        jmp objtool_LBB34_1
objtool_LBB34_4:
        xor eax, eax
        cmp edi, esi
        setb al
        xor ecx, ecx
        cmp r8b, r9b
        setb cl
        cmovne eax, ecx
        movzx eax, al
        pop rbp
        ret
strings:
        movzx ecx, word[hdr+60]
        xor eax, eax
        cmp edi, ecx
        jae objtool_LBB35_6
        mov ecx, edi
        mov rdx, rcx
        shl rdx, 6
        lea rsi, [sections]
        cmp dword[rdx + rsi + 4], 3
        jne objtool_LBB35_6
        add rsi, rdx
        mov rdx, qword[rsi + 32]
        test rdx, rdx
        je objtool_LBB35_6
        push rbp
        mov rbp, rsp
        lea rsi, [payload]
        mov rcx, qword[rsi + 8*rcx]
        cmp byte[rcx], 0
        jne objtool_LBB35_5
        xor eax, eax
        cmp byte[rcx + rdx - 1], 0
        sete al
objtool_LBB35_5:
        pop rbp
objtool_LBB35_6:
        ret
addrsig_next:
        push rbp
        mov rbp, rsp
        xor eax, eax
        xor ecx, ecx
objtool_LBB36_1:
        cmp ecx, 21
        ja objtool_LBB36_2
        mov rdx, qword[rdi]
        cmp rdx, rsi
        jae objtool_LBB36_2
        lea r8, [rdx + 1]
        mov qword[rdi], r8
        movzx edx, byte[rdx]
        mov r8d, edx
        and r8d, 127
        shl r8d, cl
        or eax, r8d
        add ecx, 7
        test dl, dl
        js objtool_LBB36_1
        jmp objtool_LBB36_5
objtool_LBB36_2:
        xor eax, eax
objtool_LBB36_5:
        pop rbp
        ret
reloc_width:
        push rbp
        mov rbp, rsp
        lea eax, [rdi - 19]
        cmp eax, 5
        jb objtool_LBB37_21
        lea eax, [rdi - 27]
        cmp eax, 5
        jb objtool_LBB37_20
        lea eax, [rdi - 2]
        cmp eax, 3
        jb objtool_LBB37_21
        lea eax, [rdi - 6]
        cmp eax, 3
        jb objtool_LBB37_20
        lea eax, [rdi - 9]
        cmp eax, 3
        jb objtool_LBB37_21
        lea eax, [rdi - 16]
        cmp eax, 3
        jb objtool_LBB37_20
        lea eax, [rdi - 41]
        cmp eax, 3
        jb objtool_LBB37_21
        lea eax, [rdi - 12]
        cmp eax, 2
        jb objtool_LBB37_25
        lea eax, [rdi - 14]
        cmp eax, 2
        jb objtool_LBB37_24
        lea eax, [rdi - 24]
        cmp eax, 2
        jb objtool_LBB37_20
        lea eax, [rdi - 37]
        cmp eax, 2
        jb objtool_LBB37_20
        xor eax, eax
        test edi, edi
        je objtool_LBB37_23
        cmp edi, 1
        je objtool_LBB37_20
        cmp edi, 26
        je objtool_LBB37_21
        cmp edi, 32
        je objtool_LBB37_21
        cmp edi, 33
        je objtool_LBB37_20
        cmp edi, 34
        je objtool_LBB37_21
        cmp edi, 35
        je objtool_LBB37_23
        cmp edi, 36
        jne objtool_LBB37_26
        push 16
        jmp objtool_LBB37_22
objtool_LBB37_20:
        push 8
        jmp objtool_LBB37_22
objtool_LBB37_21:
        push 4
objtool_LBB37_22:
        pop rax
objtool_LBB37_23:
        pop rbp
        ret
objtool_LBB37_24:
        push 1
        jmp objtool_LBB37_22
objtool_LBB37_25:
        push 2
        jmp objtool_LBB37_22
objtool_LBB37_26:
        mov eax, 67108865
        jmp objtool_LBB37_23
selected:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov rbx, rdi
        push 1
        pop rdi
        mov rsi, rbx
        call find_rule
        xor r14d, r14d
        test rax, rax
        jne objtool_LBB38_16
        cmp byte[only], 1
        jne objtool_LBB38_3
        xor r14d, r14d
        xor edi, edi
        mov rsi, rbx
        call find_rule
        test rax, rax
        je objtool_LBB38_16
objtool_LBB38_3:
        lea rsi, [objtool_L_str_139]
        mov rdi, rbx
        call starts
        mov r14b, 1
        test eax, eax
        jne objtool_LBB38_8
        lea rsi, [objtool_L_str_140]
        mov rdi, rbx
        call starts
        test eax, eax
        jne objtool_LBB38_8
        lea rsi, [objtool_L_str_141]
        mov rdi, rbx
        call starts
        test eax, eax
        jne objtool_LBB38_8
        lea rsi, [objtool_L_str_142]
        mov rdi, rbx
        call same
        test eax, eax
        jne objtool_LBB38_8
        lea rsi, [objtool_L_str_143]
        mov rdi, rbx
        call same
        mov r14d, eax
objtool_LBB38_8:
        mov r15d, dword[dwo]
        test r15d, r15d
        je objtool_LBB38_14
        mov rdi, rbx
        call length
        cmp eax, 4
        jb objtool_LBB38_10
        mov eax, eax
        lea rdi, [rbx + rax]
        add rdi, -4
        lea rsi, [objtool_L_str_144]
        call same
        jmp objtool_LBB38_12
objtool_LBB38_14:
        and r14b, byte[debug]
        xor r14b, 1
        mov eax, r14d
        jmp objtool_LBB38_15
objtool_LBB38_10:
        xor eax, eax
objtool_LBB38_12:
        cmp r15d, 2
        je objtool_LBB38_15
        and al, r14b
        xor al, 1
objtool_LBB38_15:
        movzx r14d, al
        and r14d, 1
objtool_LBB38_16:
        mov eax, r14d
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
raw_part:
        push rbp
        mov rbp, rsp
        mov eax, edi
        mov rdx, rax
        shl rdx, 6
        lea rcx, [sections]
        cmp dword[rdx + rcx + 4], 8
        je objtool_LBB39_7
        add rcx, rdx
        cmp qword[rcx + 32], 0
        je objtool_LBB39_7
        cmp byte[only], 0
        jne objtool_LBB39_4
        test byte[rcx + 8], 2
        je objtool_LBB39_7
objtool_LBB39_4:
        movzx ecx, word[hdr+62]
        cmp edi, ecx
        je objtool_LBB39_7
        movzx ecx, word[symtab]
        cmp edi, ecx
        je objtool_LBB39_7
        movzx ecx, word[strtab]
        cmp edi, ecx
        je objtool_LBB39_7
        lea rcx, [names]
        mov rdi, qword[rcx + 8*rax]
        pop rbp
        jmp selected
objtool_LBB39_7:
        xor eax, eax
        pop rbp
        ret
reserve:
        push -1
        pop rax
        cmp rsi, 67108864
        ja objtool_LBB40_7
        cmp rsi, 1
        adc rsi, 0
        mov ecx, dword[used]
        mov edx, 4294967295
        add rdx, rsi
        add rdx, rcx
        neg rsi
        and rsi, rdx
        cmp esi, 67108864
        ja objtool_LBB40_7
        mov edx, 67108864
        sub edx, esi
        cmp rdi, rdx
        ja objtool_LBB40_7
        push rbp
        mov rbp, rsp
        mov edx, ecx
        add rcx, qword[result_bytes]
        mov eax, esi
        sub eax, edx
        xor edx, edx
objtool_LBB40_4:
        cmp rax, rdx
        je objtool_LBB40_6
        mov byte[rcx + rdx], 0
        inc rdx
        jmp objtool_LBB40_4
objtool_LBB40_6:
        mov eax, esi
        add eax, edi
        mov dword[used], eax
        mov eax, esi
        pop rbp
objtool_LBB40_7:
        ret
relocation_table:
        push rbp
        mov rbp, rsp
        push rbx
        mov r11d, dword[rdx + 24]
        movzx ebx, word[rdx + 32]
        test byte[rdx + 39], 1
        jne objtool_LBB41_1
        test ebx, ebx
        je objtool_LBB41_9
objtool_LBB41_6:
        cmp r11d, ecx
        setb al
        sub esi, r11d
        setb cl
        xor r10d, r10d
        or cl, al
        jne objtool_LBB41_11
        xor r10d, r10d
        push 10
        pop rcx
        mov eax, esi
        xor edx, edx
        div ecx
        cmp ebx, eax
        jbe objtool_LBB41_10
        jmp objtool_LBB41_11
objtool_LBB41_1:
        cmp ebx, 65535
        setne al
        cmp r11d, ecx
        setb dl
        mov r10d, esi
        sub r10d, r11d
        setb bl
        or bl, dl
        or bl, al
        cmp r10d, 10
        setb al
        xor r10d, r10d
        or al, bl
        jne objtool_LBB41_11
        mov ebx, dword[rdi + r11]
        cmp ebx, 65536
        jb objtool_LBB41_11
        cmp dword[rdi + r11 + 4], 0
        jne objtool_LBB41_11
        cmp word[rdi + r11 + 8], 0
        jne objtool_LBB41_11
        dec ebx
        add r11d, 10
        jmp objtool_LBB41_6
objtool_LBB41_9:
        xor ebx, ebx
objtool_LBB41_10:
        mov dword[r8], r11d
        mov dword[r9], ebx
        push 1
        pop r10
objtool_LBB41_11:
        mov eax, r10d
        pop rbx
        pop rbp
        ret
output_name:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        test rdi, rdi
        je objtool_LBB42_1
        mov rbx, rdi
        cmp byte[rdi], 0
        je objtool_LBB42_8
        push 6
        pop rdi
        mov rsi, rbx
        call find_rule
        test rax, rax
        je objtool_LBB42_5
        mov rbx, qword[rax + 16]
objtool_LBB42_5:
        cmp qword[symbol_prefix], 0
        je objtool_LBB42_8
        mov rdi, rbx
        call length
        inc eax
        mov edi, dword[prefix_len]
        mov ecx, 67108864
        sub ecx, edi
        cmp eax, ecx
        jbe objtool_LBB42_7
objtool_LBB42_1:
        xor ebx, ebx
objtool_LBB42_8:
        mov rax, rbx
        pop rbx
        pop r14
        pop rbp
        ret
objtool_LBB42_7:
        mov r14, qword[name_buffer]
        add rdi, r14
        mov edx, eax
        mov rsi, rbx
        call memcpy
        mov rbx, r14
        jmp objtool_LBB42_8
reserve_name:
        push 1
        pop rax
        cmp byte[renaming], 1
        jne objtool_LBB43_14
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov rbx, rdi
        cmp byte[rdi], 0
        je objtool_LBB43_13
        push 6
        pop rdi
        mov rsi, rbx
        call find_rule
        test rax, rax
        je objtool_LBB43_4
        mov byte[rax + 44], 1
        movzx ecx, byte[rax + 45]
objtool_LBB43_11:
        mov dword[name_conflict], ecx
        jmp objtool_LBB43_12
objtool_LBB43_4:
        mov eax, dword[rule_count]
        xor r14d, r14d
        test eax, eax
        cmovle eax, r14d
        imul r12, rax, 48
        lea r15, [rules]
objtool_LBB43_5:
        cmp r12, r14
        je objtool_LBB43_9
        cmp dword[r14 + r15], 6
        jne objtool_LBB43_8
        mov rdi, qword[r14 + r15 + 16]
        mov rsi, rbx
        call same
        test eax, eax
        jne objtool_LBB43_10
objtool_LBB43_8:
        add r14, 48
        jmp objtool_LBB43_5
objtool_LBB43_9:
        mov ecx, dword[name_conflict]
objtool_LBB43_12:
        xor eax, eax
        test ecx, ecx
        sete al
objtool_LBB43_13:
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
objtool_LBB43_14:
        ret
objtool_LBB43_10:
        mov byte[r14 + r15 + 45], 1
        movzx ecx, byte[r14 + r15 + 44]
        jmp objtool_LBB43_11
coff_put_name:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov r14d, ecx
        mov r15d, edx
        mov r12, rsi
        mov rbx, rdi
        mov rdi, rsi
        call length
        xor ecx, ecx
objtool_LBB44_1:
        cmp rcx, 8
        je objtool_LBB44_3
        mov byte[rbx + rcx], 0
        inc rcx
        jmp objtool_LBB44_1
objtool_LBB44_3:
        cmp eax, 8
        ja objtool_LBB44_5
        mov edx, eax
        mov rdi, rbx
        mov rsi, r12
        call memcpy
objtool_LBB44_15:
        push 1
        pop rsi
        jmp objtool_LBB44_16
objtool_LBB44_5:
        mov rdi, r12
        call add_string
        test eax, eax
        js objtool_LBB44_6
        mov ecx, eax
        sub ecx, r15d
        test r14d, r14d
        je objtool_LBB44_14
        push 1
        pop rsi
        push 10
        pop rdi
        mov eax, ecx
objtool_LBB44_9:
        cmp eax, 9
        jbe objtool_LBB44_10
        inc esi
        xor edx, edx
        div edi
        jmp objtool_LBB44_9
objtool_LBB44_10:
        cmp esi, 8
        jae objtool_LBB44_6
        mov byte[rbx], 47
        mov r8d, esi
        push 1
        pop rsi
        mov r9, r8
objtool_LBB44_12:
        sub r9, 1
        jb objtool_LBB44_16
        mov eax, ecx
        xor edx, edx
        div edi
        or dl, 48
        mov byte[rbx + r8], dl
        mov r8, r9
        mov ecx, eax
        jmp objtool_LBB44_12
objtool_LBB44_6:
        xor esi, esi
objtool_LBB44_16:
        mov eax, esi
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
objtool_LBB44_14:
        mov dword[rbx + 4], ecx
        jmp objtool_LBB44_15
add_string:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov rbx, rdi
        call length
        mov r14d, eax
        inc r14d
        push 1
        pop rsi
        mov rdi, r14
        call reserve
        mov r15d, eax
        test eax, eax
        js objtool_LBB45_2
        mov edi, r15d
        add rdi, qword[result_bytes]
        mov rsi, rbx
        mov rdx, r14
        call memcpy
objtool_LBB45_2:
        mov eax, r15d
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
symbol_name:
        push rbp
        mov rbp, rsp
        cmp dword[input_format], 1
        jne objtool_LBB46_2
        mov eax, esi
        lea rcx, [resource_name]
        mov rax, qword[rcx + 8*rax]
        jmp objtool_LBB46_3
objtool_LBB46_2:
        movzx ecx, word[strtab]
        lea rdx, [payload]
        mov eax, esi
        imul rax, rax, 24
        mov eax, dword[rdi + rax]
        add rax, qword[rdx + 8*rcx]
objtool_LBB46_3:
        pop rbp
        ret
objtool_L_str:
        db 115,116,114,105,112,0
objtool_L_str_1:
        db 111,98,106,99,111,112,121,0
objtool_L_str_2:
        db 58,32,0
objtool_L_str_3:
        db 13,10,0
objtool_L_str_4:
        db 32,40,75,111,108,105,98,114,105,79,83,54,52,32,69,76,70,54,52,41,13,10,0
objtool_L_str_5:
        db 115,116,114,105,112,32,91,45,115,124,45,83,124,45,45,115,116,114,105,112,45,117,110,110,101,101,100,101,100,93,32,91,45,111,32,102,105,108,101,93,32,111,98,106,101,99,116,46,46,46,13,10,0
objtool_L_str_6:
        db 111,98,106,99,111,112,121,32,91,45,73,32,98,105,110,97,114,121,93,32,91,45,79,32,98,105,110,97,114,121,124,101,108,102,54,52,45,120,56,54,45,54,52,93,32,105,110,112,117,116,32,91,111,117,116,112,117,116,93,13,10,32,32,45,106,32,115,101,99,116,105,111,110,32,32,32,45,45,114,101,110,97,109,101,45,115,101,99,116,105,111,110,32,111,108,100,61,110,101,119,91,44,102,108,97,103,115,93,32,32,32,45,45,114,101,100,101,102,105,110,101,45,115,121,109,32,111,108,100,61,110,101,119,13,10,32,32,45,45,114,101,100,101,102,105,110,101,45,115,121,109,115,32,102,105,108,101,32,32,32,45,45,112,114,101,102,105,120,45,115,121,109,98,111,108,115,32,112,114,101,102,105,120,13,10,32,32,45,76,32,45,45,108,111,99,97,108,105,122,101,45,115,121,109,98,111,108,32,110,97,109,101,32,32,32,45,45,103,108,111,98,97,108,105,122,101,45,115,121,109,98,111,108,32,110,97,109,101,32,32,32,45,45,108,111,99,97,108,105,122,101,45,104,105,100,100,101,110,13,10,32,32,45,71,32,45,45,107,101,101,112,45,103,108,111,98,97,108,45,115,121,109,98,111,108,32,110,97,109,101,32,32,32,45,87,32,45,45,119,101,97,107,101,110,45,115,121,109,98,111,108,32,110,97,109,101,32,32,32,45,45,119,101,97,107,101,110,13,10,32,32,45,45,115,116,114,105,112,45,117,110,110,101,101,100,101,100,45,115,121,109,98,111,108,32,110,97,109,101,13,10,32,32,45,45,115,116,114,105,112,45,115,121,109,98,111,108,115,124,45,45,107,101,101,112,45,115,121,109,98,111,108,115,124,45,45,115,116,114,105,112,45,117,110,110,101,101,100,101,100,45,115,121,109,98,111,108,115,32,102,105,108,101,13,10,32,32,45,45,108,111,99,97,108,105,122,101,45,115,121,109,98,111,108,115,124,45,45,103,108,111,98,97,108,105,122,101,45,115,121,109,98,111,108,115,124,45,45,107,101,101,112,45,103,108,111,98,97,108,45,115,121,109,98,111,108,115,124,45,45,119,101,97,107,101,110,45,115,121,109,98,111,108,115,32,102,105,108,101,13,10,32,32,45,45,97,100,100,45,115,101,99,116,105,111,110,32,110,97,109,101,61,102,105,108,101,32,32,32,45,45,117,112,100,97,116,101,45,115,101,99,116,105,111,110,32,110,97,109,101,61,102,105,108,101,13,10,32,32,45,45,101,120,116,114,97,99,116,45,100,119,111,32,32,40,114,101,116,97,105,110,32,115,112,108,105,116,32,68,87,65,82,70,32,115,101,99,116,105,111,110,115,32,111,110,108,121,41,13,10,32,32,45,45,97,100,100,45,103,110,117,45,100,101,98,117,103,108,105,110,107,32,102,105,108,101,13,10,32,32,45,45,100,117,109,112,45,115,101,99,116,105,111,110,32,110,97,109,101,61,102,105,108,101,32,32,32,45,45,115,101,116,45,115,101,99,116,105,111,110,45,102,108,97,103,115,32,110,97,109,101,61,102,108,97,103,115,13,10,0
objtool_L_str_7:
        db 32,32,45,103,32,32,45,120,32,32,45,88,32,32,45,82,32,115,101,99,116,105,111,110,32,32,45,78,32,115,121,109,98,111,108,32,32,45,75,32,115,121,109,98,111,108,32,32,45,45,107,101,101,112,45,102,105,108,101,45,115,121,109,98,111,108,115,32,32,45,118,13,10,32,32,45,119,32,32,45,45,119,105,108,100,99,97,114,100,32,32,40,101,110,97,98,108,101,32,115,121,109,98,111,108,32,112,97,116,116,101,114,110,115,44,32,33,32,101,120,99,108,117,100,101,115,32,109,97,116,99,104,101,115,41,13,10,32,32,45,45,115,116,114,105,112,45,100,119,111,32,32,40,114,101,109,111,118,101,32,115,112,108,105,116,32,68,87,65,82,70,32,115,101,99,116,105,111,110,115,41,13,10,32,32,45,45,111,110,108,121,45,107,101,101,112,45,100,101,98,117,103,32,32,40,119,114,105,116,101,32,97,32,115,101,112,97,114,97,116,101,32,69,76,70,54,52,32,100,101,98,117,103,32,111,98,106,101,99,116,41,13,10,32,32,45,68,32,32,45,85,32,32,40,101,110,97,98,108,101,32,111,114,32,100,105,115,97,98,108,101,32,100,101,116,101,114,109,105,110,105,115,116,105,99,32,97,114,99,104,105,118,101,32,104,101,97,100,101,114,115,41,13,10,0
objtool_L_str_8:
        db 78,111,116,32,101,110,111,117,103,104,32,109,101,109,111,114,121,13,10,0
objtool_L_str_9:
        db 114,101,110,97,109,101,32,116,97,114,103,101,116,32,97,108,114,101,97,100,121,32,105,110,32,117,115,101,0
objtool_L_str_10:
        db 45,45,0
objtool_L_str_11:
        db 45,45,104,101,108,112,0
objtool_L_str_12:
        db 45,104,0
objtool_L_str_13:
        db 45,45,118,101,114,115,105,111,110,0
objtool_L_str_14:
        db 45,86,0
objtool_L_str_15:
        db 45,45,119,105,108,100,99,97,114,100,0
objtool_L_str_16:
        db 45,45,118,101,114,98,111,115,101,0
objtool_L_str_17:
        db 45,45,101,110,97,98,108,101,45,100,101,116,101,114,109,105,110,105,115,116,105,99,45,97,114,99,104,105,118,101,115,0
objtool_L_str_18:
        db 45,45,100,105,115,97,98,108,101,45,100,101,116,101,114,109,105,110,105,115,116,105,99,45,97,114,99,104,105,118,101,115,0
objtool_L_str_19:
        db 45,45,115,116,114,105,112,45,100,119,111,0
objtool_L_str_20:
        db 45,45,101,120,116,114,97,99,116,45,100,119,111,0
objtool_L_str_21:
        db 45,45,111,110,108,121,45,107,101,101,112,45,100,101,98,117,103,0
objtool_L_str_22:
        db 45,45,115,116,114,105,112,45,97,108,108,0
objtool_L_str_23:
        db 45,45,115,116,114,105,112,45,100,101,98,117,103,0
objtool_L_str_24:
        db 45,45,115,116,114,105,112,45,117,110,110,101,101,100,101,100,0
objtool_L_str_25:
        db 45,45,107,101,101,112,45,102,105,108,101,45,115,121,109,98,111,108,115,0
objtool_L_str_26:
        db 45,45,119,101,97,107,101,110,0
objtool_L_str_27:
        db 45,45,108,111,99,97,108,105,122,101,45,104,105,100,100,101,110,0
objtool_L_str_28:
        db 45,45,100,105,115,99,97,114,100,45,97,108,108,0
objtool_L_str_29:
        db 45,45,100,105,115,99,97,114,100,45,108,111,99,97,108,115,0
objtool_L_str_30:
        db 45,45,114,101,109,111,118,101,45,115,101,99,116,105,111,110,0
objtool_L_str_31:
        db 45,45,115,116,114,105,112,45,115,121,109,98,111,108,0
objtool_L_str_32:
        db 45,45,107,101,101,112,45,115,121,109,98,111,108,0
objtool_L_str_33:
        db 45,45,111,110,108,121,45,115,101,99,116,105,111,110,0
objtool_L_str_34:
        db 45,45,105,110,112,117,116,45,116,97,114,103,101,116,0
objtool_L_str_35:
        db 45,45,111,117,116,112,117,116,45,116,97,114,103,101,116,0
objtool_L_str_36:
        db 45,45,98,105,110,97,114,121,45,97,114,99,104,105,116,101,99,116,117,114,101,0
objtool_L_str_37:
        db 45,45,114,101,110,97,109,101,45,115,101,99,116,105,111,110,0
objtool_L_str_38:
        db 45,45,115,101,116,45,115,101,99,116,105,111,110,45,102,108,97,103,115,0
objtool_L_str_39:
        db 45,45,114,101,100,101,102,105,110,101,45,115,121,109,0
objtool_L_str_40:
        db 45,45,114,101,100,101,102,105,110,101,45,115,121,109,115,0
objtool_L_str_41:
        db 45,45,115,116,114,105,112,45,115,121,109,98,111,108,115,0
objtool_L_str_42:
        db 45,45,107,101,101,112,45,115,121,109,98,111,108,115,0
objtool_L_str_43:
        db 45,45,115,116,114,105,112,45,117,110,110,101,101,100,101,100,45,115,121,109,98,111,108,115,0
objtool_L_str_44:
        db 45,45,108,111,99,97,108,105,122,101,45,115,121,109,98,111,108,115,0
objtool_L_str_45:
        db 45,45,103,108,111,98,97,108,105,122,101,45,115,121,109,98,111,108,115,0
objtool_L_str_46:
        db 45,45,107,101,101,112,45,103,108,111,98,97,108,45,115,121,109,98,111,108,115,0
objtool_L_str_47:
        db 45,45,119,101,97,107,101,110,45,115,121,109,98,111,108,115,0
objtool_L_str_48:
        db 45,45,112,114,101,102,105,120,45,115,121,109,98,111,108,115,0
objtool_L_str_49:
        db 45,45,108,111,99,97,108,105,122,101,45,115,121,109,98,111,108,0
objtool_L_str_50:
        db 45,45,103,108,111,98,97,108,105,122,101,45,115,121,109,98,111,108,0
objtool_L_str_51:
        db 45,45,107,101,101,112,45,103,108,111,98,97,108,45,115,121,109,98,111,108,0
objtool_L_str_52:
        db 45,45,119,101,97,107,101,110,45,115,121,109,98,111,108,0
objtool_L_str_53:
        db 45,45,115,116,114,105,112,45,117,110,110,101,101,100,101,100,45,115,121,109,98,111,108,0
objtool_L_str_54:
        db 45,45,97,100,100,45,115,101,99,116,105,111,110,0
objtool_L_str_55:
        db 45,45,97,100,100,45,103,110,117,45,100,101,98,117,103,108,105,110,107,0
objtool_L_str_56:
        db 45,45,117,112,100,97,116,101,45,115,101,99,116,105,111,110,0
objtool_L_str_57:
        db 45,45,100,117,109,112,45,115,101,99,116,105,111,110,0
objtool_L_str_58:
        db 46,103,110,117,95,100,101,98,117,103,108,105,110,107,0
objtool_L_str_59:
        db 105,51,56,54,58,120,56,54,45,54,52,0
objtool_L_str_60:
        db 120,56,54,45,54,52,0
objtool_L_str_61:
        db 98,105,110,97,114,121,0
objtool_L_str_62:
        db 101,108,102,54,52,45,120,56,54,45,54,52,0
objtool_L_str_63:
        db 112,101,45,120,56,54,45,54,52,0
objtool_L_str_64:
        db 112,101,105,45,120,56,54,45,54,52,0
objtool_L_str_65:
        db 99,97,110,110,111,116,32,114,101,97,100,32,114,101,110,97,109,101,32,102,105,108,101,32,111,114,32,109,97,112,32,116,111,111,32,108,97,114,103,101,0
objtool_L_str_66:
        db 101,109,112,116,121,44,32,111,118,101,114,115,105,122,101,100,32,111,114,32,117,110,114,101,97,100,97,98,108,101,32,115,121,109,98,111,108,32,108,105,115,116,0
objtool_L_str_67:
        db 101,120,112,101,99,116,101,100,32,116,119,111,32,110,97,109,101,115,32,112,101,114,32,114,101,110,97,109,101,32,108,105,110,101,0
objtool_L_str_68:
        db 105,110,118,97,108,105,100,32,115,121,109,98,111,108,32,108,105,115,116,0
objtool_L_str_69:
        db 239,187,191,0
objtool_L_str_70:
        db 111,98,106,99,111,112,121,58,32,0
objtool_L_str_71:
        db 58,0
objtool_L_str_72:
        db 58,32,105,103,110,111,114,105,110,103,32,101,120,116,114,97,32,116,101,120,116,32,105,110,32,115,121,109,98,111,108,32,108,105,115,116,13,10,0
objtool_L_str_73:
        db 116,111,111,32,109,97,110,121,32,115,121,109,98,111,108,32,114,117,108,101,115,0
objtool_L_str_74:
        db 109,117,108,116,105,112,108,101,32,114,101,100,101,102,105,110,105,116,105,111,110,115,32,111,102,32,111,110,101,32,115,121,109,98,111,108,0
objtool_L_str_75:
        db 100,117,112,108,105,99,97,116,101,32,115,121,109,98,111,108,32,114,101,110,97,109,101,32,116,97,114,103,101,116,0
objtool_L_str_76:
        db 115,101,99,116,105,111,110,32,98,111,116,104,32,99,111,112,105,101,100,32,97,110,100,32,114,101,109,111,118,101,100,0
objtool_L_str_77:
        db 97,108,108,111,99,0
objtool_L_str_78:
        db 99,111,100,101,0
objtool_L_str_79:
        db 100,97,116,97,0
objtool_L_str_80:
        db 114,101,97,100,111,110,108,121,0
objtool_L_str_81:
        db 99,111,110,116,101,110,116,115,0
objtool_L_str_82:
        db 108,111,97,100,0
objtool_L_str_83:
        db 99,97,110,110,111,116,32,114,101,97,100,32,105,110,112,117,116,32,111,114,32,102,105,108,101,32,116,111,111,32,108,97,114,103,101,0
objtool_L_str_84:
        db 99,111,110,102,108,105,99,116,105,110,103,32,111,114,32,112,114,111,116,101,99,116,101,100,32,111,117,116,112,117,116,32,112,97,116,104,0
objtool_L_str_85:
        db 99,97,110,110,111,116,32,114,101,97,100,32,115,101,99,116,105,111,110,32,102,105,108,101,32,111,114,32,112,97,121,108,111,97,100,32,116,111,111,32,108,97,114,103,101,0
objtool_L_str_86:
        db 99,111,112,121,32,0
objtool_L_str_87:
        db 32,45,62,32,0
objtool_L_str_88:
        db 33,60,97,114,99,104,62,10,0
objtool_L_str_89:
        db 99,97,110,110,111,116,32,115,97,118,101,32,115,101,99,116,105,111,110,32,100,117,109,112,0
objtool_L_str_90:
        db 99,97,110,110,111,116,32,115,97,118,101,32,111,117,116,112,117,116,0
objtool_L_str_91:
        db 48,58,0
objtool_L_str_92:
        db 99,97,110,110,111,116,32,100,117,109,112,32,97,32,115,101,99,116,105,111,110,32,102,114,111,109,32,97,110,32,97,114,99,104,105,118,101,0
objtool_L_str_93:
        db 99,97,110,110,111,116,32,102,108,97,116,116,101,110,32,97,110,32,97,114,99,104,105,118,101,0
objtool_L_str_94:
        db 105,110,118,97,108,105,100,32,83,121,115,116,101,109,32,86,32,111,114,32,66,83,68,32,97,114,99,104,105,118,101,0
objtool_L_str_95:
        db 110,111,116,32,101,110,111,117,103,104,32,109,101,109,111,114,121,32,102,111,114,32,97,114,99,104,105,118,101,0
objtool_L_str_96:
        db 117,110,101,120,112,101,99,116,101,100,32,97,114,99,104,105,118,101,32,109,101,109,98,101,114,32,102,111,114,109,97,116,0
objtool_L_str_97:
        db 117,110,114,101,99,111,103,110,105,122,101,100,32,105,110,100,101,120,101,100,32,97,114,99,104,105,118,101,32,109,101,109,98,101,114,0
objtool_L_str_98:
        db 97,114,99,104,105,118,101,32,116,111,111,32,108,97,114,103,101,0
objtool_L_str_99:
        db 35,49,47,0
objtool_L_str_100:
        db 97,114,99,104,105,118,101,32,111,114,32,115,121,109,98,111,108,32,105,110,100,101,120,32,116,111,111,32,108,97,114,103,101,0
objtool_L_str_101:
        db 47,83,89,77,54,52,47,0
objtool_L_str_102:
        db 95,95,46,83,89,77,68,69,70,32,83,79,82,84,69,68,0
objtool_L_str_103:
        db 95,95,46,83,89,77,68,69,70,95,54,52,32,83,79,82,84,69,68,0
objtool_L_str_104:
        db 95,95,46,83,89,77,68,69,70,95,54,52,0
objtool_L_str_105:
        db 95,95,46,83,89,77,68,69,70,0
objtool_L_str_106:
        db 49,48,48,54,52,52,0
objtool_L_str_107:
        db 35,49,47,50,48,32,32,32,32,32,32,32,32,32,32,32,0
objtool_L_str_108:
        db 105,110,118,97,108,105,100,32,111,114,32,117,110,115,117,112,112,111,114,116,101,100,32,69,76,70,54,52,32,105,110,112,117,116,0
objtool_L_str_109:
        db 117,110,115,117,112,112,111,114,116,101,100,32,105,110,112,117,116,32,102,111,114,109,97,116,0
objtool_L_str_110:
        db 115,121,109,98,111,108,32,98,105,110,100,105,110,103,32,114,101,113,117,105,114,101,115,32,69,76,70,54,52,32,111,117,116,112,117,116,0
objtool_L_str_111:
        db 115,112,108,105,116,32,68,87,65,82,70,32,114,101,113,117,105,114,101,115,32,69,76,70,54,52,32,105,110,112,117,116,32,97,110,100,32,111,117,116,112,117,116,0
objtool_L_str_112:
        db 115,101,112,97,114,97,116,101,32,100,101,98,117,103,32,105,110,102,111,114,109,97,116,105,111,110,32,114,101,113,117,105,114,101,115,32,69,76,70,54,52,32,111,117,116,112,117,116,0
objtool_L_str_113:
        db 115,101,99,116,105,111,110,32,109,97,116,99,104,101,115,32,98,111,116,104,32,114,101,109,111,118,101,32,97,110,100,32,99,111,112,121,32,111,112,116,105,111,110,115,0
objtool_L_str_114:
        db 115,101,99,116,105,111,110,32,102,105,108,101,115,32,114,101,113,117,105,114,101,32,69,76,70,54,52,32,111,98,106,101,99,116,115,0
objtool_L_str_115:
        db 99,97,110,110,111,116,32,101,120,116,114,97,99,116,32,115,101,108,101,99,116,101,100,32,115,101,99,116,105,111,110,115,0
objtool_L_str_116:
        db 117,115,101,32,111,98,106,99,111,110,118,32,102,111,114,32,67,79,70,70,32,116,111,32,69,76,70,32,99,111,110,118,101,114,115,105,111,110,0
objtool_L_str_117:
        db 105,110,118,97,108,105,100,32,111,114,32,117,110,115,117,112,112,111,114,116,101,100,32,67,79,70,70,32,111,98,106,101,99,116,0
objtool_L_str_118:
        db 117,115,101,32,111,98,106,99,111,110,118,32,102,111,114,32,69,76,70,32,116,111,32,67,79,70,70,32,99,111,110,118,101,114,115,105,111,110,0
objtool_L_str_119:
        db 105,110,118,97,108,105,100,32,115,101,99,116,105,111,110,44,32,114,101,113,117,105,114,101,100,32,115,121,109,98,111,108,32,111,114,32,111,117,116,112,117,116,32,116,111,111,32,108,97,114,103,101,0
objtool_L_str_120:
        db 127,69,76,70,2,1,1,0
objtool_L_str_121:
        db 46,100,97,116,97,0
objtool_L_str_122:
        db 46,115,121,109,116,97,98,0
objtool_L_str_123:
        db 46,115,116,114,116,97,98,0
objtool_L_str_124:
        db 46,115,104,115,116,114,116,97,98,0
objtool_L_str_125:
        db 1 dup 0
objtool_L_str_126:
        db 95,98,105,110,97,114,121,95,0
objtool_L_str_127:
        db 95,115,116,97,114,116,0
objtool_L_str_128:
        db 95,101,110,100,0
objtool_L_str_129:
        db 95,115,105,122,101,0
objtool_L_str_130:
        db 46,101,104,95,102,114,97,109,101,0
objtool_L_str_131:
        db 46,108,108,118,109,95,97,100,100,114,115,105,103,0
objtool_L_str_132:
        db 97,109,98,105,103,117,111,117,115,32,115,101,99,116,105,111,110,32,110,97,109,101,0
objtool_L_str_133:
        db 115,101,99,116,105,111,110,32,110,111,116,32,102,111,117,110,100,0
objtool_L_str_134:
        db 115,101,99,116,105,111,110,32,104,97,115,32,110,111,32,101,100,105,116,97,98,108,101,32,99,111,110,116,101,110,116,115,0
objtool_L_str_135:
        db 99,97,110,110,111,116,32,100,117,109,112,32,97,110,32,101,109,112,116,121,32,115,101,99,116,105,111,110,0
objtool_L_str_136:
        db 99,97,110,110,111,116,32,117,112,100,97,116,101,32,97,110,32,101,120,99,108,117,100,101,100,32,115,101,99,116,105,111,110,0
objtool_L_str_137:
        db 116,111,111,32,109,97,110,121,32,115,101,99,116,105,111,110,115,0
objtool_L_str_138:
        db 112,97,114,116,105,97,108,32,115,101,99,116,105,111,110,32,101,110,116,114,121,0
objtool_L_str_139:
        db 46,100,101,98,117,103,0
objtool_L_str_140:
        db 46,122,100,101,98,117,103,0
objtool_L_str_141:
        db 46,115,116,97,98,0
objtool_L_str_142:
        db 46,103,100,98,95,105,110,100,101,120,0
objtool_L_str_143:
        db 46,108,105,110,101,0
objtool_L_str_144:
        db 46,100,119,111,0
objtool_L_str_145:
        db 46,76,0
objtool_L_str_146:
        db 46,114,101,108,97,0
objtool_L_str_147:
        db 76,36,0
objtool_L_str_148:
        db 46,107,54,52,46,108,105,110,101,46,0
virtual at tool_bss
        align 8
option_error:
        rb 8
        align 4
editing:
        rb 1
        align 8
symbol_prefix:
        rb 8
        align 8
source_bytes:
        rb 8
        align 8
result_bytes:
        rb 8
        align 8
new_symbols:
        rb 8
        align 8
sym_index:
        rb 8
        align 8
required:
        rb 8
        align 8
section_bytes:
        rb 8
        align 8
name_buffer:
        rb 8
        align 4
prefix_len:
        rb 4
        align 4
file_count:
        rb 4
        align 16
files:
        rb 16384
        align 8
output_path:
        rb 8
        align 4
name_conflict:
        rb 4
        align 16
arguments:
        rb 4096
        align 16
paths:
        rb 16384
        align 4
wildcard:
        rb 1
        align 4
verbose:
        rb 1
        align 4
deterministic:
        rb 1
        align 4
dwo:
        rb 4
        align 4
unused:
        rb 1
        align 4
debug:
        rb 1
        align 4
all:
        rb 1
        align 4
debug_only:
        rb 1
        align 4
keep:
        rb 1
        align 4
keep_files:
        rb 1
        align 4
elf_rules:
        rb 1
        align 4
weaken_all:
        rb 1
        align 4
localize_hidden:
        rb 1
        align 4
locals:
        rb 1
        align 4
temporary:
        rb 1
        align 4
input_format:
        rb 4
        align 4
output_format:
        rb 4
        align 4
rule_count:
        rb 4
        align 16
rules:
        rb 6144
        align 4
map_count:
        rb 4
        align 16
map_text:
        rb 65664
        align 4
map_size:
        rb 4
        align 16
map_files:
        rb 1024
        align 4
renaming:
        rb 1
        align 4
dumps:
        rb 4
        align 4
only:
        rb 1
        align 4
keep_global:
        rb 1
        align 4
input_size:
        rb 4
        align 4
used:
        rb 4
        align 16
path_a:
        rb 4096
        align 16
obj_cwd:
        rb 4096
        align 16
path_b:
        rb 4096
        align 8
archive:
        rb 147512
        align 8
ar_stage:
        rb 8
        align 2
symtab:
        rb 2
        align 16
new_index:
        rb 1024
        align 16
new_sections:
        rb 32768
        align 2
strtab:
        rb 2
        align 16
group_of:
        rb 1024
        align 16
updated:
        rb 512
        align 8
hdr:
        rb 64
        align 16
names:
        rb 4096
        align 16
sections:
        rb 32768
        align 16
payload:
        rb 4096
        align 16
resource_sym:
        rb 96
        align 16
resource_name:
        rb 32
        align 16
resource_keys:
        rb 12360
        align 16
coff_names:
        rb 4608
        align 16
prior_size:
        rb 4096
end virtual
