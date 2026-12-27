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
        push 1
        pop rax
        mov dword[rbp - 164], eax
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
        mov r10b, byte[rdi]
        test r10b, r10b
        je objtool_LBB2_23
        lea r8, [rcx + rsi]
objtool_LBB2_4:
        cmp r10b, 9
        je objtool_LBB2_6
        movzx r9d, r10b
        cmp r9d, 32
        jne objtool_LBB2_7
objtool_LBB2_6:
        mov r10b, byte[rdi + 1]
        inc rdi
        jmp objtool_LBB2_4
objtool_LBB2_7:
        test r9d, r9d
        je objtool_LBB2_23
        xor r11d, r11d
        mov r9, rsi
objtool_LBB2_9:
        test r10b, r10b
        je objtool_LBB2_20
        test r11d, r11d
        je objtool_LBB2_12
        cmp r10b, 34
        jne objtool_LBB2_15
        jmp objtool_LBB2_18
objtool_LBB2_12:
        cmp r10b, 34
        je objtool_LBB2_18
        movzx r14d, r10b
        cmp r14d, 9
        je objtool_LBB2_20
        cmp r14d, 32
        je objtool_LBB2_20
objtool_LBB2_15:
        xor r12d, r12d
        mov r15b, 1
        cmp r10b, 32
        jb objtool_LBB2_229
        cmp r9, 4094
        jg objtool_LBB2_229
        mov byte[r9 + rcx], r10b
        inc r9
        jmp objtool_LBB2_19
objtool_LBB2_18:
        xor r10d, r10d
        test r11d, r11d
        sete r10b
        mov r11d, r10d
objtool_LBB2_19:
        mov r10b, byte[rdi + 1]
        inc rdi
        jmp objtool_LBB2_9
objtool_LBB2_20:
        xor r12d, r12d
        mov r15b, 1
        test r11d, r11d
        jne objtool_LBB2_229
        cmp r9, rsi
        je objtool_LBB2_229
        mov byte[r9 + rcx], 0
        inc r9
        mov qword[rdx + 8*rbx], r8
        inc rbx
        mov rsi, r9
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
        je objtool_LBB2_51
objtool_LBB2_49:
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
objtool_LBB2_51:
        mov rdi, r14
        lea rsi, [objtool_L_str_20]
        call same
        push 2
        pop rcx
        test eax, eax
        jne objtool_LBB2_47
        jmp objtool_LBB2_49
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
        mov qword[rbp - 80], r14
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
        mov r14, qword[rbp - 80]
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
        mov qword[rbp - 80], rax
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
        cmp qword[rbp - 80], 0
        jne objtool_LBB2_133
        jmp objtool_LBB2_131
objtool_LBB2_129:
        mov rcx, 36283883795073
        bt rcx, rax
        jae objtool_LBB2_188
objtool_LBB2_130:
        mov rax, qword[rbp - 80]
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
        mov qword[rbp - 80], rax
        test rax, rax
        je objtool_LBB2_241
objtool_LBB2_133:
        mov rax, qword[rbp - 80]
        cmp byte[rax], 0
        je objtool_LBB2_564
objtool_LBB2_134:
        cmp dword[rbp - 48], 79
        je objtool_LBB2_137
        cmp dword[rbp - 48], 73
        jne objtool_LBB2_138
        mov rdi, qword[rbp - 80]
        call format_code
        mov dword[input_format], eax
        jmp objtool_LBB2_214
objtool_LBB2_137:
        mov rdi, qword[rbp - 80]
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
        mov rdi, qword[rbp - 80]
        mov qword[rbp - 104], rsi
        call load_bounded
        test rax, rax
        js objtool_LBB2_566
        cmp dword[rbp - 48], 6
        je objtool_LBB2_143
        test rax, rax
        je objtool_LBB2_566
objtool_LBB2_143:
        mov ecx, dword[map_count]
        lea edx, [rcx + 1]
        mov dword[map_count], edx
        lea rdx, [map_files]
        mov rsi, qword[rbp - 80]
        mov qword[rdx + 8*rcx], rsi
        add dword[map_size], eax
        mov rsi, qword[rbp - 104]
        lea rcx, [rsi + rax]
        mov qword[rbp - 96], rcx
        mov byte[rsi + rax], 0
        cmp dword[rbp - 48], 6
        lea rcx, [objtool_L_str_68]
        lea rdx, [objtool_L_str_67]
        cmove rcx, rdx
        mov qword[option_error], rcx
        mov rcx, rsi
objtool_LBB2_144:
        cmp rcx, qword[rbp - 96]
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
        mov rdi, qword[rbp - 80]
        mov qword[symbol_prefix], rdi
        call length
        mov dword[prefix_len], eax
        jmp objtool_LBB2_214
objtool_LBB2_166:
        cmp rax, 3
        jl objtool_LBB2_168
        mov r14, qword[rbp - 104]
        mov rdi, r14
        lea rsi, [objtool_L_str_69]
        call starts
        xor ecx, ecx
        test eax, eax
        setne cl
        lea rax, [rcx + 2*rcx]
        add r14, rax
        mov qword[rbp - 104], r14
objtool_LBB2_168:
        push 1
        pop rax
        mov dword[rbp - 64], eax
objtool_LBB2_169:
        mov rax, qword[rbp - 96]
        cmp qword[rbp - 104], rax
        jae objtool_LBB2_191
        mov rax, qword[rbp - 104]
        mov qword[rbp - 200], rax
objtool_LBB2_171:
        mov rax, qword[rbp - 96]
        cmp qword[rbp - 104], rax
        jae objtool_LBB2_178
        mov rax, qword[rbp - 104]
        movzx ecx, byte[rax]
        cmp ecx, 10
        je objtool_LBB2_175
        cmp ecx, 13
        je objtool_LBB2_175
        inc qword[rbp - 104]
        jmp objtool_LBB2_171
objtool_LBB2_175:
        mov rdx, qword[rbp - 104]
        lea rax, [rdx + 1]
        mov byte[rdx], 0
        cmp rax, qword[rbp - 96]
        jae objtool_LBB2_177
        mov rdi, qword[rbp - 104]
        movsx edx, byte[rdi + 1]
        xor esi, esi
        cmp cl, 13
        setne sil
        lea ecx, [rsi + 2*rsi]
        add ecx, 10
        add rdi, 2
        cmp ecx, edx
        cmovne rdi, rax
        mov qword[rbp - 104], rdi
        jmp objtool_LBB2_178
objtool_LBB2_177:
        mov qword[rbp - 104], rax
objtool_LBB2_178:
        mov rdi, qword[rbp - 200]
        push 35
        pop rsi
        call split
        lea rdi, [rbp - 200]
        call map_field
        mov qword[rbp - 72], rax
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
        mov rdi, qword[rbp - 72]
        mov rsi, r14
        call rename_pair
        test eax, eax
        jne objtool_LBB2_187
        jmp objtool_LBB2_241
objtool_LBB2_182:
        cmp byte[r14], 0
        je objtool_LBB2_186
        mov byte[rbp - 209], 0
        lea r14, [rbp - 209]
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
        mov rdi, qword[rbp - 80]
        call print
        lea rdi, [objtool_L_str_71]
        call print
        mov rdi, r14
        call print
        lea rdi, [objtool_L_str_72]
        call print
objtool_LBB2_186:
        mov rdi, qword[rbp - 48]
        mov rsi, qword[rbp - 72]
        call rule
        test eax, eax
        je objtool_LBB2_565
objtool_LBB2_187:
        inc dword[rbp - 64]
        jmp objtool_LBB2_169
objtool_LBB2_188:
        cmp dword[rbp - 56], 0
        jne objtool_LBB2_564
        movzx eax, r12b
        add eax, -71
        cmp eax, 16
        ja objtool_LBB2_564
        mov ecx, 65569
        bt ecx, eax
        jb objtool_LBB2_130
        jmp objtool_LBB2_564
objtool_LBB2_191:
        and qword[option_error], 0
        jmp objtool_LBB2_214
objtool_LBB2_192:
        mov rdi, qword[rbp - 80]
        lea rsi, [objtool_L_str_59]
        call same
        test eax, eax
        jne objtool_LBB2_214
        mov rdi, qword[rbp - 80]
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
        mov rax, qword[rbp - 80]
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
        mov rsi, qword[rbp - 80]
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
        jns objtool_LBB2_31
        jmp objtool_LBB2_241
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
        mov dword[rax + rdx], 12
        lea rcx, [objtool_L_str_58]
        mov qword[rax + rdx + 8], rcx
        mov rcx, qword[rbp - 80]
        mov qword[rax + rdx + 16], rcx
        or dword[rax + rdx + 24], -1
        and qword[rax + rdx + 32], 0
        and dword[rax + rdx + 40], 0
        and word[rax + rdx + 44], 0
        lea ecx, [r14 + 1]
        mov dword[rule_count], ecx
        mov cl, 1
        mov byte[rax + rdx + 46], cl
        mov byte[editing], cl
        jmp objtool_LBB2_214
objtool_LBB2_220:
        mov eax, dword[file_count]
        xor r12d, r12d
        mov r15b, 1
        test eax, eax
        je objtool_LBB2_241
        cmp eax, 2
        mov edi, dword[rbp - 56]
        jl objtool_LBB2_224
        test edi, edi
        je objtool_LBB2_224
        cmp qword[output_path], 0
        jne objtool_LBB2_242
objtool_LBB2_224:
        test edi, edi
        je objtool_LBB2_557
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
        jne objtool_LBB2_561
        test byte[debug_only], 1
        jne objtool_LBB2_561
        test byte[debug], 1
        jne objtool_LBB2_561
        test byte[unused], 1
        jne objtool_LBB2_561
        test byte[locals], 1
        jne objtool_LBB2_561
        test byte[temporary], 1
        jne objtool_LBB2_561
        test eax, eax
        jne objtool_LBB2_561
        mov byte[all], 1
        jmp objtool_LBB2_561
objtool_LBB2_238:
        xor r15d, r15d
        push 2
        jmp objtool_LBB2_240
objtool_LBB2_239:
        push 3
objtool_LBB2_240:
        pop r12
objtool_LBB2_241:
        mov edi, dword[rbp - 56]
objtool_LBB2_242:
        test edi, edi
        lea rax, [objtool_L_str_1]
        lea r13, [objtool_L_str]
        cmove r13, rax
        cmp qword[option_error], 0
        je objtool_LBB2_246
objtool_LBB2_243:
        mov rdi, r13
        call print
        lea rdi, [objtool_L_str_2]
        call print
        mov rdi, qword[option_error]
        call print
        lea rdi, [objtool_L_str_3]
objtool_LBB2_244:
        call print
objtool_LBB2_245:
        mov eax, dword[rbp - 164]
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
        jne objtool_LBB2_556
        mov rdi, r13
        call print
        lea rdi, [objtool_L_str_4]
        call print
        mov dword[rbp - 164], 0
        jmp objtool_LBB2_245
objtool_LBB2_249:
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
        je objtool_LBB2_559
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
        lea r14, [files]
        xor r12d, r12d
        mov dword[rbp - 164], 0
        mov qword[rbp - 104], r13
objtool_LBB2_253:
        movsxd rax, dword[file_count]
        cmp r12, rax
        jge objtool_LBB2_245
        mov qword[rbp - 56], r12
        mov r12, qword[r14 + 8*r12]
        mov r15, qword[output_path]
        test r15, r15
        cmove r15, r12
        and dword[name_conflict], 0
        mov rsi, qword[source_bytes]
        mov rdi, r12
        mov edx, 67108864
        call snapshot
        lea rbx, [objtool_L_str_83]
        test rax, rax
        js objtool_LBB2_432
        mov dword[input_size], eax
        call dump_only
        test eax, eax
        setne al
        cmp qword[output_path], 0
        sete cl
        and cl, al
        mov byte[rbp - 80], cl
        cmp byte[editing], 0
        jne objtool_LBB2_343
        cmp dword[dumps], 0
        jne objtool_LBB2_343
        cmp dword[map_count], 0
        jne objtool_LBB2_343
objtool_LBB2_258:
        cmp byte[verbose], 1
        jne objtool_LBB2_260
        lea rdi, [objtool_L_str_86]
        call print
        mov rdi, r12
        call print
        lea rdi, [objtool_L_str_87]
        call print
        mov rdi, r15
        call print
        lea rdi, [objtool_L_str_3]
        call print
objtool_LBB2_260:
        cmp dword[input_format], 1
        je objtool_LBB2_365
        mov r13d, dword[input_size]
        cmp r13d, 8
        jb objtool_LBB2_365
        mov rbx, qword[source_bytes]
        mov rdi, rbx
        lea rsi, [objtool_L_str_88]
        call starts
        test eax, eax
        je objtool_LBB2_365
        mov qword[rbp - 96], rbx
        mov qword[rbp - 48], r15
        cmp dword[dumps], 0
        lea rbx, [objtool_L_str_92]
        jne objtool_LBB2_420
        cmp dword[output_format], 1
        lea rbx, [objtool_L_str_93]
        je objtool_LBB2_420
        xorps xmm0, xmm0
        movups dqword[archive], xmm0
        movups dqword[archive+20], xmm0
        and dword[archive+52], 0
        movaps xmm0, dqword[objtool_LCPI2_0]
        movups dqword[archive+36], xmm0
        xor eax, eax
        mov qword[rbp - 160], rax
        push 4
        pop rax
        mov dword[rbp - 128], eax
        mov dword[rbp - 144], 0
        mov dword[rbp - 112], 0
        xor eax, eax
        mov qword[rbp - 64], rax
        xor eax, eax
        mov qword[rbp - 88], rax
        push 8
        pop rax
        mov r15d, eax
objtool_LBB2_266:
        mov ebx, r13d
        sub ebx, r15d
        jbe objtool_LBB2_401
        mov qword[rbp - 72], r15
        cmp ebx, 60
        jb objtool_LBB2_419
        mov r12d, dword[rbp - 72]
        add r12, qword[rbp - 96]
        cmp byte[r12 + 58], 96
        jne objtool_LBB2_419
        cmp byte[r12 + 59], 10
        jne objtool_LBB2_419
        lea rdi, [r12 + 16]
        push 12
        pop rsi
        push 10
        pop rdx
        xor ecx, ecx
        call ar_number
        test eax, eax
        je objtool_LBB2_419
        lea rdi, [r12 + 28]
        push 6
        pop rsi
        push 10
        pop rdx
        xor ecx, ecx
        call ar_number
        test eax, eax
        je objtool_LBB2_419
        lea rdi, [r12 + 34]
        push 6
        pop rsi
        push 10
        pop rdx
        xor ecx, ecx
        call ar_number
        test eax, eax
        je objtool_LBB2_419
        lea rdi, [r12 + 40]
        push 8
        pop rdx
        mov esi, edx
        xor ecx, ecx
        call ar_number
        test eax, eax
        je objtool_LBB2_419
        lea rdi, [r12 + 48]
        push 10
        pop rdx
        mov esi, edx
        lea rcx, [rbp - 224]
        call ar_number
        test eax, eax
        je objtool_LBB2_419
        mov edx, dword[rbp - 224]
        mov eax, edx
        and eax, 1
        lea ecx, [rax + rdx]
        add ebx, -60
        cmp ecx, ebx
        ja objtool_LBB2_419
        lea rsi, [r12 + 60]
        test eax, eax
        je objtool_LBB2_278
        cmp byte[rsi + rdx], 10
        jne objtool_LBB2_419
objtool_LBB2_278:
        lea rdi, [r12 + 59]
        push 15
        pop rax
        xor r14d, r14d
objtool_LBB2_279:
        cmp r14, 16
        je objtool_LBB2_419
        mov r15d, eax
        inc r14
        dec rax
        cmp byte[r12 + r15], 32
        je objtool_LBB2_279
        cmp r14d, 16
        jne objtool_LBB2_284
        cmp byte[r12], 47
        jne objtool_LBB2_284
        cmp dword[rbp - 72], 8
        je objtool_LBB2_288
        jmp objtool_LBB2_419
objtool_LBB2_284:
        mov qword[rbp - 152], rdi
        mov qword[rbp - 176], rsi
        mov qword[rbp - 136], rdx
        mov qword[rbp - 184], rcx
        push 17
        pop rbx
        sub rbx, r14
        mov rdi, r12
        mov esi, ebx
        lea rdx, [objtool_L_str_101]
        call ar_label
        test eax, eax
        je objtool_LBB2_290
        cmp dword[rbp - 72], 8
        mov rcx, qword[rbp - 184]
        mov rdx, qword[rbp - 136]
        mov rsi, qword[rbp - 176]
        jne objtool_LBB2_419
        cmp r14d, 16
        je objtool_LBB2_288
        mov dword[archive+36], 8
        push 8
        pop rax
        mov dword[rbp - 128], eax
objtool_LBB2_288:
        mov qword[archive], rsi
        mov dword[archive+16], edx
        mov rax, rsi
        mov qword[rbp - 64], rsi
objtool_LBB2_289:
        mov r15, qword[rbp - 72]
        jmp objtool_LBB2_338
objtool_LBB2_290:
        cmp r14d, 15
        jne objtool_LBB2_309
        cmp byte[r12], 47
        mov rcx, qword[rbp - 184]
        mov rdx, qword[rbp - 136]
        mov r8, qword[rbp - 176]
        jne objtool_LBB2_321
        cmp byte[r12 + 1], 47
        jne objtool_LBB2_321
        cmp qword[rbp - 88], 0
        jne objtool_LBB2_419
        cmp dword[rbp - 160], 0
        jne objtool_LBB2_419
        cmp dword[rbp - 112], 0
        jne objtool_LBB2_419
        mov qword[archive+8], r8
        mov dword[archive+20], edx
        xor eax, eax
        mov qword[rbp - 160], rax
        xor esi, esi
objtool_LBB2_297:
        cmp esi, edx
        jae objtool_LBB2_342
        lea eax, [rsi + 1]
        mov edi, esi
        cmp eax, edx
        jne objtool_LBB2_300
        cmp byte[r8 + rdi], 10
        je objtool_LBB2_342
objtool_LBB2_300:
        cmp esi, edx
        mov ebx, edx
        cmova ebx, esi
        mov rax, rdi
objtool_LBB2_301:
        cmp rax, rdx
        jae objtool_LBB2_305
        cmp byte[r8 + rax], 10
        je objtool_LBB2_304
        inc rax
        jmp objtool_LBB2_301
objtool_LBB2_304:
        mov ebx, eax
objtool_LBB2_305:
        cmp ebx, edx
        je objtool_LBB2_419
        cmp ebx, esi
        je objtool_LBB2_419
        lea eax, [rbx - 1]
        cmp byte[r8 + rax], 47
        jne objtool_LBB2_419
        add rdi, r8
        not esi
        add esi, ebx
        call ar_name
        mov r8, qword[rbp - 176]
        mov rdx, qword[rbp - 136]
        mov rcx, qword[rbp - 184]
        add ebx, eax
        mov esi, ebx
        test eax, eax
        jne objtool_LBB2_297
        jmp objtool_LBB2_419
objtool_LBB2_309:
        and dword[rbp - 220], 0
        cmp ebx, 3
        jb objtool_LBB2_322
        mov rdi, r12
        lea rsi, [objtool_L_str_99]
        call starts
        test eax, eax
        je objtool_LBB2_322
        cmp qword[rbp - 88], 0
        mov r15, qword[rbp - 72]
        jne objtool_LBB2_419
        cmp qword[rbp - 64], 0
        je objtool_LBB2_314
        cmp dword[rbp - 112], 0
        je objtool_LBB2_419
objtool_LBB2_314:
        lea rdi, [r12 + 3]
        push 14
        pop rsi
        sub esi, r14d
        push 10
        pop rdx
        lea rcx, [rbp - 220]
        call ar_number
        test eax, eax
        je objtool_LBB2_419
        mov eax, dword[rbp - 220]
        mov qword[rbp - 120], rax
        test eax, eax
        je objtool_LBB2_419
        mov rax, qword[rbp - 120]
        cmp eax, dword[rbp - 136]
        ja objtool_LBB2_419
        cmp dword[rbp - 120], 272
        ja objtool_LBB2_419
        mov rax, qword[rbp - 120]
        mov rcx, qword[rbp - 136]
        mov rdx, qword[rbp - 152]
objtool_LBB2_319:
        mov r14, rax
        sub rax, 1
        jb objtool_LBB2_339
        cmp byte[rdx + r14], 0
        je objtool_LBB2_319
        jmp objtool_LBB2_340
objtool_LBB2_321:
        and dword[rbp - 220], 0
objtool_LBB2_322:
        and dword[archive+48], 0
        push 16
        pop rax
        sub rax, r14
        mov r14, rax
        cmp byte[r12 + r15], 47
        cmovne r14d, ebx
        xor eax, eax
        mov qword[rbp - 120], rax
        mov rbx, r12
        mov r15, qword[rbp - 72]
objtool_LBB2_323:
        cmp byte[r12], 47
        mov qword[rbp - 72], r14
        jne objtool_LBB2_331
        inc r12
        lea esi, [r14 - 1]
        mov rdi, r12
        push 10
        pop rdx
        lea rcx, [rbp - 200]
        call ar_number
        test eax, eax
        je objtool_LBB2_419
        mov eax, dword[rbp - 200]
        cmp eax, dword[rbp - 144]
        jae objtool_LBB2_419
        test rax, rax
        je objtool_LBB2_328
        lea ecx, [rax - 1]
        mov rdx, qword[rbp - 88]
        cmp byte[rdx + rcx], 10
        jne objtool_LBB2_419
objtool_LBB2_328:
        mov rcx, qword[rbp - 88]
        cmp byte[rcx + rax], 10
        je objtool_LBB2_419
objtool_LBB2_329:
        cmp dword[rbp - 160], 4096
        mov r8, qword[rbp - 72]
        je objtool_LBB2_419
        mov rcx, qword[rbp - 160]
        mov eax, ecx
        inc ecx
        mov dword[archive+24], ecx
        imul rax, rax, 36
        mov rsi, qword[rbp - 136]
        mov rdi, qword[rbp - 120]
        sub esi, edi
        lea rdx, [archive]
        mov dword[rax + rdx + 56], r15d
        mov dword[rax + rdx + 60], esi
        and dword[rax + rdx + 64], 0
        mov dword[rax + rdx + 68], edi
        mov dword[rax + rdx + 72], r8d
        and qword[rax + rdx + 76], 0
        and dword[rax + rdx + 84], 0
        and word[rax + rdx + 88], 0
        mov eax, ecx
        mov qword[rbp - 160], rax
        jmp objtool_LBB2_337
objtool_LBB2_331:
        mov rdi, rbx
        mov esi, r14d
        call ar_name
        test eax, eax
        je objtool_LBB2_419
        mov rdi, rbx
        mov esi, r14d
        lea rdx, [objtool_L_str_102]
        call ar_label
        mov dword[rbp - 152], eax
        mov rdi, rbx
        mov esi, r14d
        lea rdx, [objtool_L_str_103]
        call ar_label
        mov r12d, eax
        mov r14b, 1
        test eax, eax
        jne objtool_LBB2_335
        mov rdi, rbx
        mov rsi, qword[rbp - 72]
        lea rdx, [objtool_L_str_104]
        call ar_label
        test eax, eax
        setne r14b
        or eax, dword[rbp - 152]
        jne objtool_LBB2_335
        mov rdi, rbx
        mov rsi, qword[rbp - 72]
        lea rdx, [objtool_L_str_105]
        call ar_label
        test eax, eax
        je objtool_LBB2_329
objtool_LBB2_335:
        cmp r15d, 8
        jne objtool_LBB2_419
        mov rdx, qword[rbp - 120]
        mov eax, edx
        mov rcx, qword[rbp - 176]
        add rcx, rax
        mov qword[archive], rcx
        mov rax, qword[rbp - 136]
        sub eax, edx
        mov dword[archive+16], eax
        movzx eax, r14b
        lea eax, [4*rax + 4]
        mov dword[rbp - 112], eax
        mov dword[archive+28], eax
        mov dword[archive+44], 1
        mov dword[archive+32], edx
        or r12d, dword[rbp - 152]
        mov dword[archive+40], r12d
        mov rax, rcx
        mov qword[rbp - 64], rcx
objtool_LBB2_337:
        mov rcx, qword[rbp - 184]
objtool_LBB2_338:
        add r15d, ecx
        add r15d, 60
        jmp objtool_LBB2_266
objtool_LBB2_339:
        xor r14d, r14d
objtool_LBB2_340:
        mov rbx, qword[rbp - 176]
        mov dword[archive+44], 1
        mov rax, qword[rbp - 120]
        add eax, r15d
        add eax, 60
        add ecx, r15d
        add ecx, 60
        or ecx, eax
        test cl, 7
        je objtool_LBB2_323
        and dword[archive+48], 0
        jmp objtool_LBB2_323
objtool_LBB2_342:
        mov eax, edx
        mov dword[rbp - 144], edx
        mov dword[rbp - 112], 0
        mov rax, r8
        mov qword[rbp - 88], r8
        jmp objtool_LBB2_289
objtool_LBB2_343:
        cmp byte[rbp - 80], 0
        je objtool_LBB2_366
objtool_LBB2_344:
        mov qword[rbp - 48], r15
        xor ebx, ebx
objtool_LBB2_345:
        movsxd rax, dword[rule_count]
        cmp rbx, rax
        jge objtool_LBB2_373
        imul r14, rbx, 48
        lea rax, [rules]
        cmp dword[r14 + rax], 12
        jl objtool_LBB2_364
        lea rax, [rules]
        mov rdi, qword[r14 + rax + 16]
        lea rsi, [path_a]
        call normalize
        test eax, eax
        je objtool_LBB2_372
        cmp byte[rbp - 80], 0
        jne objtool_LBB2_350
        mov rdi, qword[rbp - 48]
        call distinct
        test eax, eax
        je objtool_LBB2_372
objtool_LBB2_350:
        lea rax, [rules]
        add rax, r14
        cmp dword[rax], 14
        jne objtool_LBB2_364
        mov rdi, r12
        call distinct
        test eax, eax
        je objtool_LBB2_372
        lea rax, [rules]
        add rax, r14
        add rax, 16
        mov rdi, qword[rax]
        call writable
        test eax, eax
        je objtool_LBB2_372
        lea r14, [map_files]
        xor r15d, r15d
objtool_LBB2_354:
        mov eax, dword[map_count]
        cmp r15, rax
        jae objtool_LBB2_356
        mov rdi, qword[r14]
        call distinct
        inc r15
        add r14, 8
        test eax, eax
        jne objtool_LBB2_354
        jmp objtool_LBB2_372
objtool_LBB2_356:
        mov eax, dword[rule_count]
        lea r14, [rules+16]
        xor r15d, r15d
objtool_LBB2_357:
        movsxd rcx, eax
        cmp r15, rcx
        jge objtool_LBB2_364
        mov ecx, dword[r14 - 16]
        lea edx, [rcx - 12]
        cmp edx, 2
        jae objtool_LBB2_361
objtool_LBB2_359:
        mov rdi, qword[r14]
        call distinct
        test eax, eax
        je objtool_LBB2_372
        mov eax, dword[rule_count]
        jmp objtool_LBB2_363
objtool_LBB2_361:
        cmp ecx, 14
        jne objtool_LBB2_363
        cmp r15, rbx
        jb objtool_LBB2_359
objtool_LBB2_363:
        inc r15
        add r14, 48
        jmp objtool_LBB2_357
objtool_LBB2_364:
        inc rbx
        jmp objtool_LBB2_345
objtool_LBB2_365:
        mov rdi, r12
        call rewrite_object
        mov rbx, rax
        jmp objtool_LBB2_421
objtool_LBB2_366:
        mov rdi, r15
        call writable
        lea rbx, [objtool_L_str_84]
        test eax, eax
        lea r14, [files]
        je objtool_LBB2_432
        cmp dword[map_count], 0
        je objtool_LBB2_344
        mov rdi, r15
        lea rsi, [path_a]
        call normalize
        lea rbx, [objtool_L_str_84]
        test eax, eax
        lea r14, [files]
        je objtool_LBB2_432
        lea rbx, [map_files]
        xor r14d, r14d
objtool_LBB2_370:
        mov eax, dword[map_count]
        cmp r14, rax
        jae objtool_LBB2_344
        mov rdi, qword[rbx]
        call distinct
        inc r14
        add rbx, 8
        test eax, eax
        jne objtool_LBB2_370
objtool_LBB2_372:
        lea rbx, [objtool_L_str_84]
objtool_LBB2_431:
        lea r14, [files]
        jmp objtool_LBB2_432
objtool_LBB2_373:
        cmp byte[editing], 1
        lea r14, [files]
        mov r15, qword[rbp - 48]
        jne objtool_LBB2_258
        xor ebx, ebx
        xor esi, esi
        mov qword[rbp - 144], r12
objtool_LBB2_375:
        movsxd rcx, eax
        cmp rbx, rcx
        jge objtool_LBB2_258
        imul rdi, rbx, 48
        lea rdx, [rules]
        mov ecx, dword[rdi + rdx]
        and ecx, -2
        cmp ecx, 12
        jne objtool_LBB2_399
        mov eax, esi
        mov r8, qword[section_bytes]
        mov qword[rbp - 64], rax
        add r8, rax
        cmp byte[rdi + rdx + 46], 0
        mov qword[rbp - 72], rdi
        mov r13, qword[rdi + rdx + 16]
        mov dword[rbp - 96], esi
        je objtool_LBB2_397
        lea rax, [r13 + 1]
        mov r15, r13
        mov rsi, 35184372090881
objtool_LBB2_379:
        movzx ecx, byte[rax - 1]
        lea edx, [rcx - 47]
        cmp edx, 45
        ja objtool_LBB2_382
        bt rsi, rdx
        jae objtool_LBB2_382
        mov r15, rax
        jmp objtool_LBB2_383
objtool_LBB2_382:
        test ecx, ecx
        je objtool_LBB2_384
objtool_LBB2_383:
        inc rax
        jmp objtool_LBB2_379
objtool_LBB2_384:
        mov qword[rbp - 160], r8
        mov rdi, r15
        call length
        test eax, eax
        je objtool_LBB2_400
        mov qword[rbp - 128], rbx
        mov ebx, eax
        and ebx, -4
        mov edx, 67108864
        sub edx, dword[rbp - 96]
        lea ecx, [rbx + 8]
        cmp ecx, edx
        ja objtool_LBB2_400
        mov r12d, eax
        mov dword[rbp - 88], ecx
        mov rsi, qword[result_bytes]
        mov rdi, r13
        mov edx, 67108864
        call snapshot
        test rax, rax
        js objtool_LBB2_400
        add ebx, 4
        mov rcx, qword[result_bytes]
        push -1
        pop r14
        xor edx, edx
        push 8
        pop r8
objtool_LBB2_388:
        cmp rdx, rax
        je objtool_LBB2_393
        movzx esi, byte[rcx + rdx]
        xor r14d, esi
        mov esi, r8d
objtool_LBB2_390:
        sub esi, 1
        jb objtool_LBB2_392
        mov edi, r14d
        shr edi, 1
        and r14d, 1
        neg r14d
        and r14d, -306674912
        xor r14d, edi
        jmp objtool_LBB2_390
objtool_LBB2_392:
        inc rdx
        jmp objtool_LBB2_388
objtool_LBB2_393:
        mov dword[rbp - 112], r12d
        mov r13d, r12d
        mov r12, qword[rbp - 160]
        mov rdi, r12
        mov rsi, r15
        mov rdx, r13
        call memcpy
        add r13, r12
        mov eax, ebx
        sub eax, dword[rbp - 112]
        xor ecx, ecx
        mov r15, qword[rbp - 48]
        mov esi, dword[rbp - 96]
objtool_LBB2_394:
        cmp rax, rcx
        je objtool_LBB2_396
        mov byte[r13 + rcx], 0
        inc rcx
        jmp objtool_LBB2_394
objtool_LBB2_396:
        mov eax, ebx
        not r14d
        mov dword[r12 + rax], r14d
        mov eax, dword[rbp - 88]
        lea r14, [files]
        mov rbx, qword[rbp - 128]
        mov r12, qword[rbp - 144]
        jmp objtool_LBB2_398
objtool_LBB2_397:
        mov edx, 67108864
        sub edx, esi
        mov rdi, r13
        mov rsi, r8
        call snapshot
        mov esi, dword[rbp - 96]
        test rax, rax
        js objtool_LBB2_400
objtool_LBB2_398:
        mov rdi, qword[rbp - 64]
        add rdi, qword[section_bytes]
        lea rcx, [rules]
        mov rdx, qword[rbp - 72]
        mov qword[rdx + rcx + 32], rdi
        mov dword[rdx + rcx + 40], eax
        add esi, eax
        mov eax, dword[rule_count]
objtool_LBB2_399:
        inc rbx
        jmp objtool_LBB2_375
objtool_LBB2_400:
        lea rbx, [objtool_L_str_85]
        mov r13, qword[rbp - 104]
        jmp objtool_LBB2_432
objtool_LBB2_401:
        mov rdi, qword[rbp - 64]
        test rdi, rdi
        je objtool_LBB2_440
        cmp dword[rbp - 112], 0
        je objtool_LBB2_405
        push 1
        pop rdi
        call bsd_check_map
        test eax, eax
        je objtool_LBB2_435
        mov dword[archive+52], 1
        jmp objtool_LBB2_440
objtool_LBB2_405:
        mov r14d, dword[archive+16]
        lea rbx, [objtool_L_str_94]
        cmp r14d, dword[rbp - 128]
        jb objtool_LBB2_420
        mov ebx, dword[rbp - 128]
        mov esi, ebx
        xor edx, edx
        call ar_read
        mov ecx, eax
        mov eax, r14d
        sub eax, ebx
        xor edx, edx
        div ebx
        lea rbx, [objtool_L_str_94]
        cmp ecx, eax
        ja objtool_LBB2_420
        lea r15d, [rcx + 1]
        mov eax, dword[rbp - 128]
        imul r15d, eax
        mov ebx, eax
        mov rax, qword[rbp - 64]
        add rbx, rax
        mov ecx, ecx
        mov qword[rbp - 72], rcx
        xor r13d, r13d
objtool_LBB2_408:
        mov r12d, r15d
        cmp r13, qword[rbp - 72]
        jae objtool_LBB2_526
        cmp r15d, r14d
        jae objtool_LBB2_526
        cmp byte[rax + r12], 0
        je objtool_LBB2_419
        mov esi, dword[rbp - 128]
        mov edi, esi
        imul edi, r13d
        add rdi, rbx
        xor edx, edx
        call ar_read
        mov edi, eax
        call ar_target
        test eax, eax
        je objtool_LBB2_419
        cmp r15d, r14d
        cmovbe r15d, r14d
        mov rax, qword[rbp - 64]
objtool_LBB2_413:
        cmp r14, r12
        je objtool_LBB2_417
        cmp byte[rax + r12], 0
        je objtool_LBB2_416
        inc r12
        jmp objtool_LBB2_413
objtool_LBB2_416:
        mov r15d, r12d
objtool_LBB2_417:
        cmp r15d, r14d
        je objtool_LBB2_419
        inc r15d
        inc r13
        jmp objtool_LBB2_408
objtool_LBB2_419:
        lea rbx, [objtool_L_str_94]
objtool_LBB2_420:
        mov rax, qword[rbp - 96]
        mov qword[source_bytes], rax
        lea r14, [files]
        mov r15, qword[rbp - 48]
objtool_LBB2_421:
        test rbx, rbx
        mov r13, qword[rbp - 104]
        jne objtool_LBB2_432
        mov r12, r15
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
objtool_LBB2_423:
        movsxd rax, dword[rule_count]
        cmp r15, rax
        jge objtool_LBB2_427
        cmp dword[r14 - 40], 14
        jne objtool_LBB2_426
        mov rdi, qword[r14 - 24]
        mov rsi, qword[r14 - 8]
        mov edx, dword[r14]
        call publish
        test eax, eax
        je objtool_LBB2_430
objtool_LBB2_426:
        inc r15
        add r14, 48
        jmp objtool_LBB2_423
objtool_LBB2_427:
        cmp byte[rbp - 80], 0
        lea r14, [files]
        jne objtool_LBB2_429
        mov rdi, r12
        mov edx, dword[used]
        mov rsi, rbx
        call publish
        lea rbx, [objtool_L_str_90]
        test eax, eax
        je objtool_LBB2_432
objtool_LBB2_429:
        xor ebx, ebx
objtool_LBB2_432:
        cmp dword[name_conflict], 0
        lea rax, [objtool_L_str_9]
        cmovne rbx, rax
        test rbx, rbx
        mov r12, qword[rbp - 56]
        je objtool_LBB2_434
        mov rdi, r13
        call print
        lea r15, [objtool_L_str_2]
        mov rdi, r15
        call print
        mov rdi, qword[r14 + 8*r12]
        call print
        mov rdi, r15
        call print
        mov rdi, rbx
        call print
        lea rdi, [objtool_L_str_3]
        call print
        push 1
        pop rax
        mov dword[rbp - 164], eax
objtool_LBB2_434:
        inc r12
        jmp objtool_LBB2_253
objtool_LBB2_430:
        lea rbx, [objtool_L_str_89]
        jmp objtool_LBB2_431
objtool_LBB2_435:
        mov eax, dword[archive+24]
        imul rax, rax, 36
        xor ecx, ecx
        lea rdx, [archive]
objtool_LBB2_436:
        cmp rax, rcx
        je objtool_LBB2_438
        mov byte[rcx + rdx + 89], 0
        add rcx, 36
        jmp objtool_LBB2_436
objtool_LBB2_438:
        xor edi, edi
        call bsd_check_map
objtool_LBB2_439:
        lea rbx, [objtool_L_str_94]
        test eax, eax
        je objtool_LBB2_420
objtool_LBB2_440:
        mov rax, qword[ar_stage]
        mov qword[rbp - 136], rax
        test rax, rax
        jne objtool_LBB2_442
        mov edi, 67108864
        call workspace
        mov qword[ar_stage], rax
        lea rbx, [objtool_L_str_95]
        mov qword[rbp - 136], rax
        test rax, rax
        je objtool_LBB2_420
objtool_LBB2_442:
        mov rsi, qword[archive+8]
        test rsi, rsi
        je objtool_LBB2_444
        add rsi, -60
        mov ebx, dword[archive+20]
        mov r14, qword[rbp - 136]
        mov rdi, r14
        mov edx, ebx
        call ar_header
        lea rdi, [r14 + 60]
        mov rsi, qword[archive+8]
        mov rdx, rbx
        call memcpy
        mov eax, ebx
        and eax, 1
        lea r10d, [rbx + rax]
        add r10d, 60
        jmp objtool_LBB2_445
objtool_LBB2_444:
        xor r10d, r10d
objtool_LBB2_445:
        push 8
        pop rbx
        xor r14d, r14d
objtool_LBB2_446:
        mov eax, dword[archive+24]
        mov ecx, r10d
        mov qword[rbp - 72], rcx
        cmp r14, rax
        mov qword[rbp - 160], r10
        jae objtool_LBB2_482
        imul r8, r14, 36
        lea rcx, [archive]
        mov r13d, dword[r8 + rcx + 56]
        mov eax, dword[r8 + rcx + 68]
        mov r9, qword[rbp - 96]
        lea rdx, [r9 + r13]
        mov qword[rbp - 128], rdx
        lea r11, [rax + rdx + 60]
        mov qword[source_bytes], r11
        mov edi, dword[r8 + rcx + 60]
        mov dword[input_size], edi
        cmp edi, 4
        jb objtool_LBB2_449
        mov ecx, dword[r11]
        cmp ecx, 1179403647
        sete al
        mov rbx, qword[rbp - 72]
        jmp objtool_LBB2_451
objtool_LBB2_449:
        cmp edi, 2
        mov rbx, qword[rbp - 72]
        jb objtool_LBB2_452
        movzx ecx, word[r11]
        xor eax, eax
objtool_LBB2_451:
        cmp cx, -31132
        sete r12b
        jmp objtool_LBB2_453
objtool_LBB2_452:
        xor eax, eax
        xor r12d, r12d
objtool_LBB2_453:
        mov r15d, eax
        or r15b, r12b
        cmp r15b, 1
        mov qword[rbp - 64], r8
        jne objtool_LBB2_459
        mov qword[rbp - 88], r13
        mov ecx, dword[input_format]
        cmp ecx, 3
        sete dl
        cmp ecx, 2
        sete cl
        test al, dl
        jne objtool_LBB2_490
        and cl, r12b
        jne objtool_LBB2_490
        mov r13, r10
        xor edi, edi
        call rewrite_object
        test rax, rax
        jne objtool_LBB2_491
        mov r11, qword[result_bytes]
        mov edi, dword[used]
        test r12b, r12b
        je objtool_LBB2_460
        lea rcx, [archive]
        mov r8, qword[rbp - 64]
        mov byte[r8 + rcx + 88], 1
        mov edx, dword[r11 + 8]
        mov dword[r8 + rcx + 76], edx
        mov eax, dword[r11 + 12]
        mov dword[r8 + rcx + 80], eax
        imul eax, eax, 18
        add eax, edx
        mov r9, qword[rbp - 96]
        mov r10, r13
        mov rbx, qword[rbp - 72]
        jmp objtool_LBB2_463
objtool_LBB2_459:
        lea rcx, [archive]
        cmp byte[r8 + rcx + 89], 0
        je objtool_LBB2_466
        jmp objtool_LBB2_489
objtool_LBB2_460:
        movzx eax, word[symtab]
        test rax, rax
        mov r9, qword[rbp - 96]
        mov r10, r13
        mov rbx, qword[rbp - 72]
        mov r8, qword[rbp - 64]
        je objtool_LBB2_464
        lea rcx, [new_index]
        movzx r13d, word[rcx + 2*rax]
        test r13, r13
        je objtool_LBB2_464
        shl r13d, 6
        lea rax, [new_sections]
        mov r12, rdi
        mov rdi, rax
        mov eax, dword[r13 + rax + 24]
        lea rcx, [archive]
        mov dword[r8 + rcx + 76], eax
        mov rax, qword[r13 + rdi + 32]
        xor edx, edx
        push 24
        pop r8
        div r8
        mov r8, qword[rbp - 64]
        mov dword[r8 + rcx + 80], eax
        mov eax, dword[r13 + rdi + 40]
        shl rax, 6
        mov eax, dword[rax + rdi + 24]
        mov rdi, r12
objtool_LBB2_463:
        mov dword[r8 + rcx + 84], eax
        jmp objtool_LBB2_465
objtool_LBB2_464:
        lea rcx, [archive]
objtool_LBB2_465:
        mov r13, qword[rbp - 88]
objtool_LBB2_466:
        add r9, r13
        add r9, 60
        lea r12, [r8 + rcx]
        add r12, 68
        mov eax, dword[archive+48]
        mov r13d, edi
        neg r13d
        and r13d, 7
        test eax, eax
        cmove r13d, eax
        test r15b, r15b
        mov eax, 0
        cmove r13d, eax
        mov edx, dword[r12]
        test edx, edx
        mov rsi, qword[rbp - 128]
        cmove r9, rsi
        cmp dword[archive+44], 0
        je objtool_LBB2_468
        mov eax, dword[r8 + rcx + 72]
        push 4
        pop rdx
        sub edx, r10d
        sub edx, eax
        and edx, 7
        add edx, eax
        mov dword[r12], edx
objtool_LBB2_468:
        add edx, r13d
        add edx, edi
        mov eax, edx
        and eax, 1
        lea r15d, [rax + rdx]
        add r15d, 60
        mov eax, 67108864
        sub eax, r10d
        cmp r15d, eax
        ja objtool_LBB2_488
        mov qword[rbp - 144], r9
        mov qword[rbp - 112], rdi
        mov qword[rbp - 88], r11
        mov qword[rbp - 72], r14
        lea rax, [archive]
        mov dword[r8 + rax + 64], r10d
        mov rax, qword[ar_stage]
        mov qword[rbp - 136], rax
        add rbx, rax
        mov rdi, rbx
        call ar_header
        cmp dword[r12], 0
        je objtool_LBB2_477
        mov rdi, rbx
        lea rsi, [objtool_L_str_99]
        mov r14, rbx
        push 3
        pop rbx
        mov rdx, rbx
        call memcpy
        lea rdi, [r14 + 3]
        mov rax, rbx
        mov rbx, r14
objtool_LBB2_471:
        cmp rax, 16
        je objtool_LBB2_473
        mov byte[rbx + rax], 32
        inc rax
        jmp objtool_LBB2_471
objtool_LBB2_473:
        mov esi, dword[r12]
        call ar_decimal
        lea rdi, [rbx + 60]
        lea rax, [archive]
        mov rcx, qword[rbp - 64]
        mov r14d, dword[rcx + rax + 72]
        mov rsi, qword[rbp - 144]
        mov rdx, r14
        call memcpy
        lea rax, [rbx + r14]
        add rax, 60
        mov ecx, dword[r12]
        sub ecx, r14d
        xor edx, edx
        mov rsi, qword[rbp - 88]
objtool_LBB2_474:
        cmp rcx, rdx
        je objtool_LBB2_476
        mov byte[rax + rdx], 0
        inc rdx
        jmp objtool_LBB2_474
objtool_LBB2_476:
        mov eax, dword[r12]
        jmp objtool_LBB2_478
objtool_LBB2_477:
        xor eax, eax
        mov rsi, qword[rbp - 88]
objtool_LBB2_478:
        mov eax, eax
        lea rdi, [rbx + rax]
        add rdi, 60
        mov r14, rbx
        mov ebx, dword[rbp - 112]
        mov rdx, rbx
        call memcpy
        mov eax, dword[r12]
        add rax, r14
        add rax, 60
        add rax, rbx
        mov ecx, r13d
        xor edx, edx
        push 8
        pop rbx
        mov rsi, qword[rbp - 160]
        mov r14, qword[rbp - 72]
objtool_LBB2_479:
        cmp rcx, rdx
        je objtool_LBB2_481
        mov byte[rax + rdx], 10
        inc rdx
        jmp objtool_LBB2_479
objtool_LBB2_481:
        add r15d, esi
        inc r14
        mov r10d, r15d
        jmp objtool_LBB2_446
objtool_LBB2_482:
        mov r15, qword[result_bytes]
        mov rdi, r15
        lea rsi, [objtool_L_str_88]
        push 8
        pop rdx
        call memcpy
        cmp qword[archive], 0
        mov r14d, ebx
        je objtool_LBB2_554
        test byte[all], 1
        mov r14d, ebx
        jne objtool_LBB2_554
        cmp dword[dwo], 2
        mov r14d, ebx
        je objtool_LBB2_554
        mov eax, dword[archive+28]
        lea r12, [r15 + 8]
        mov ecx, dword[archive+36]
        mov qword[rbp - 120], rcx
        mov edx, dword[archive+32]
        mov qword[rbp - 152], rax
        test rax, rax
        mov qword[rbp - 240], r15
        mov qword[rbp - 192], r12
        je objtool_LBB2_487
        mov rbx, qword[rbp - 96]
        lea r14, [rbx + 8]
        add edx, 60
        mov rdi, r12
        mov rsi, r14
        call memcpy
        mov edx, dword[archive+32]
        mov eax, edx
        and eax, 7
        cmp eax, 4
        jne objtool_LBB2_492
objtool_LBB2_487:
        lea rcx, [archive]
        jmp objtool_LBB2_501
objtool_LBB2_488:
        lea rbx, [objtool_L_str_98]
        jmp objtool_LBB2_420
objtool_LBB2_489:
        lea rbx, [objtool_L_str_97]
        jmp objtool_LBB2_420
objtool_LBB2_490:
        lea rbx, [objtool_L_str_96]
        jmp objtool_LBB2_420
objtool_LBB2_491:
        mov rbx, rax
        jmp objtool_LBB2_420
objtool_LBB2_492:
        test edx, edx
        push 60
        pop rax
        mov ecx, 0
        cmove rax, rcx
        push 16
        pop rcx
        cmove edx, ecx
        add r14, rax
        lea rcx, [rbx + rax]
        add rcx, 7
objtool_LBB2_493:
        mov rax, rdx
        sub rdx, 1
        jb objtool_LBB2_497
        movzx esi, byte[rcx + rax]
        cmp rsi, 47
        ja objtool_LBB2_496
        mov rdi, 140741783322625
        bt rdi, rsi
        jb objtool_LBB2_493
objtool_LBB2_496:
        lea rbx, [objtool_L_str_100]
        cmp eax, 20
        ja objtool_LBB2_420
objtool_LBB2_497:
        mov dword[archive+32], 20
        lea rdi, [r15 + 68]
        xor ecx, ecx
objtool_LBB2_498:
        cmp rcx, 20
        je objtool_LBB2_500
        mov byte[rdi + rcx], 0
        inc rcx
        jmp objtool_LBB2_498
objtool_LBB2_500:
        mov edx, eax
        mov rsi, r14
        call memcpy
        mov rdi, qword[rbp - 192]
        lea rsi, [objtool_L_str_107]
        push 16
        pop rdx
        call memcpy
        mov edx, dword[archive+32]
        lea rcx, [archive]
        mov r15, qword[rbp - 240]
objtool_LBB2_501:
        mov eax, edx
        add rax, r15
        add rax, 68
        mov qword[rbp - 208], rax
        mov rax, qword[new_symbols]
        mov qword[rbp - 112], rax
        mov rax, qword[rbp - 136]
        add rax, 60
        mov qword[rbp - 176], rax
        mov eax, dword[archive+24]
        mov qword[rbp - 184], rax
        xor edx, edx
        xor r12d, r12d
        xor eax, eax
        mov qword[rbp - 64], rax
objtool_LBB2_502:
        cmp rdx, qword[rbp - 184]
        jae objtool_LBB2_530
        mov qword[rbp - 144], rdx
        imul rax, rdx, 36
        lea r14, [rax + rcx]
        add r14, 64
        mov eax, dword[r14]
        mov ecx, dword[r14 + 4]
        add rax, qword[rbp - 176]
        add rcx, rax
        mov r15d, dword[r14 + 12]
        add r15, rcx
        mov eax, dword[r14 + 20]
        add rax, rcx
        mov qword[rbp - 128], rax
        mov esi, dword[r14 + 16]
        xor r13d, r13d
        mov dword[rbp - 88], esi
objtool_LBB2_504:
        cmp r13d, esi
        jae objtool_LBB2_524
        cmp byte[r14 + 24], 0
        je objtool_LBB2_511
        imul edi, r13d, 18
        movzx eax, byte[r15 + rdi + 17]
        add r13d, eax
        inc r13d
        cmp byte[r15 + rdi + 16], 2
        jne objtool_LBB2_521
        movzx eax, word[r15 + rdi + 12]
        cmp ax, -2
        je objtool_LBB2_521
        add rdi, r15
        test ax, ax
        jne objtool_LBB2_510
        cmp dword[rdi + 8], 0
        je objtool_LBB2_521
objtool_LBB2_510:
        mov rsi, qword[rbp - 128]
        mov edx, dword[rsi]
        lea rcx, [rbp - 220]
        call coff_symbol
        mov rbx, rax
        test rax, rax
        jne objtool_LBB2_517
        jmp objtool_LBB2_525
objtool_LBB2_511:
        mov eax, r13d
        inc r13d
        imul rax, rax, 24
        cmp word[r15 + rax + 6], 0
        je objtool_LBB2_521
        movzx ecx, byte[r15 + rax + 4]
        mov edx, ecx
        and edx, 15
        cmp edx, 3
        je objtool_LBB2_521
        cmp edx, 4
        je objtool_LBB2_521
        shr ecx, 4
        cmp ecx, 10
        ja objtool_LBB2_521
        mov edx, 1030
        bt edx, ecx
        jae objtool_LBB2_521
        add rax, r15
        mov ebx, dword[rax]
        add rbx, qword[rbp - 128]
objtool_LBB2_517:
        cmp byte[rbx], 0
        je objtool_LBB2_522
        mov rdi, rbx
        call length
        mov rdi, r12
        add r12d, eax
        inc r12d
        cmp r12d, 67108864
        mov rcx, qword[rbp - 64]
        ja objtool_LBB2_525
        cmp ecx, 8388608
        je objtool_LBB2_525
        inc eax
        mov rdx, rcx
        mov ecx, edx
        inc edx
        mov qword[rbp - 64], rdx
        mov edx, dword[r14]
        mov rsi, qword[rbp - 112]
        mov dword[rsi + 8*rcx], edi
        mov dword[rsi + 8*rcx + 4], edx
        mov edi, edi
        add rdi, qword[rbp - 96]
        mov edx, eax
        mov rsi, rbx
        call memcpy
        jmp objtool_LBB2_523
objtool_LBB2_521:
        jmp objtool_LBB2_504
objtool_LBB2_522:
objtool_LBB2_523:
        mov esi, dword[rbp - 88]
        jmp objtool_LBB2_504
objtool_LBB2_524:
        mov rdx, qword[rbp - 144]
        inc rdx
        lea rcx, [archive]
        jmp objtool_LBB2_502
objtool_LBB2_525:
        lea rbx, [objtool_L_str_100]
        jmp objtool_LBB2_420
objtool_LBB2_526:
        lea rbx, [objtool_L_str_94]
        cmp r13, qword[rbp - 72]
        jb objtool_LBB2_420
        cmp r15d, r14d
        je objtool_LBB2_440
        inc r15d
        lea rbx, [objtool_L_str_94]
        cmp r15d, r14d
        jne objtool_LBB2_420
        mov rcx, rax
        xor eax, eax
        cmp byte[rcx + r12], 0
        sete al
        jmp objtool_LBB2_439
objtool_LBB2_530:
        mov rax, qword[rbp - 64]
        lea r14d, [rax + 1]
        mov rcx, qword[rbp - 152]
        lea edx, [rcx + rcx]
        test rcx, rcx
        mov eax, r14d
        cmove eax, dword[rbp - 120]
        mov dword[rbp - 144], edx
        cmovne r14d, edx
        imul r14d, eax
        mov eax, dword[archive+32]
        mov qword[rbp - 232], r12
        mov qword[rbp - 248], rax
        lea edx, [r12 + rax]
        add edx, r14d
        push 4
        pop rax
        mov esi, eax
        sub esi, edx
        and esi, 7
        test rcx, rcx
        mov eax, 0
        cmove esi, eax
        mov qword[rbp - 256], rsi
        add edx, esi
        mov eax, edx
        and eax, 1
        lea edi, [rax + rdx]
        add edi, 68
        lea rbx, [objtool_L_str_100]
        cmp edi, 67108864
        mov rsi, qword[rbp - 160]
        ja objtool_LBB2_420
        add eax, edx
        mov ecx, 67108796
        sub ecx, eax
        lea rbx, [objtool_L_str_100]
        cmp ecx, esi
        jb objtool_LBB2_420
        mov dword[rbp - 88], edi
        mov rax, qword[rbp - 152]
        test rax, rax
        mov rdi, qword[rbp - 192]
        mov rsi, rdi
        cmove rsi, rax
        mov r15, rdi
        call ar_header
        cmp dword[archive+40], 0
        mov eax, dword[rbp - 64]
        mov qword[rbp - 184], rax
        je objtool_LBB2_539
        mov rax, qword[rbp - 64]
        mov ebx, eax
        shr ebx, 1
objtool_LBB2_534:
        dec ebx
        cmp ebx, -1
        je objtool_LBB2_536
        mov rdi, qword[rbp - 112]
        mov esi, ebx
        mov rdx, qword[rbp - 64]
        mov rcx, qword[rbp - 96]
        call ar_sift
        jmp objtool_LBB2_534
objtool_LBB2_536:
        mov rbx, qword[rbp - 184]
objtool_LBB2_537:
        cmp rbx, 2
        jb objtool_LBB2_539
        mov rdi, qword[rbp - 112]
        mov rax, qword[rdi]
        dec rbx
        mov ecx, ebx
        mov rdx, qword[rdi + 8*rcx]
        mov qword[rdi], rdx
        mov qword[rdi + 8*rcx], rax
        xor esi, esi
        mov edx, ebx
        mov rcx, qword[rbp - 96]
        call ar_sift
        jmp objtool_LBB2_537
objtool_LBB2_539:
        mov r12d, r14d
        cmp qword[rbp - 152], 0
        je objtool_LBB2_541
        mov edx, dword[archive+52]
        mov rcx, qword[rbp - 64]
        imul ecx, dword[rbp - 144]
        mov r14, qword[rbp - 208]
        mov rdi, r14
        mov rbx, qword[rbp - 152]
        mov esi, ebx
        call ar_store
        lea rdi, [r14 + r12]
        sub rdi, rbx
        mov edx, dword[archive+52]
        mov esi, ebx
        mov rcx, qword[rbp - 232]
        call ar_store
        mov qword[rbp - 192], rbx
        jmp objtool_LBB2_544
objtool_LBB2_541:
        cmp dword[rbp - 120], 8
        jne objtool_LBB2_543
        mov rdi, r15
        lea rsi, [objtool_L_str_101]
        push 7
        pop rdx
        call memcpy
objtool_LBB2_543:
        mov rdi, qword[rbp - 208]
        mov rsi, qword[rbp - 120]
        xor edx, edx
        mov rcx, qword[rbp - 64]
        call ar_store
        xor eax, eax
        mov qword[rbp - 192], rax
objtool_LBB2_544:
        mov rcx, qword[rbp - 208]
        mov rax, qword[rbp - 192]
        add rax, rcx
        mov qword[rbp - 272], rax
        mov rax, qword[rbp - 120]
        add rax, rcx
        mov qword[rbp - 264], rax
        add r12, rcx
        xor ebx, ebx
        mov eax, dword[archive+52]
        mov dword[rbp - 208], eax
        xor edx, edx
        xor r13d, r13d
        xor r15d, r15d
        mov ecx, dword[rbp - 88]
        mov qword[rbp - 176], r12
objtool_LBB2_545:
        cmp qword[rbp - 184], r13
        mov rsi, qword[rbp - 152]
        je objtool_LBB2_550
        mov rax, qword[rbp - 112]
        mov r14d, dword[rax + 8*r13 + 4]
        add r14d, ecx
        test rsi, rsi
        mov dword[rbp - 128], edx
        mov qword[rbp - 64], r13
        je objtool_LBB2_548
        mov r13d, ebx
        add r13, qword[rbp - 272]
        mov rdi, r13
        mov r12d, dword[rbp - 208]
        mov edx, r12d
        mov ecx, r15d
        call ar_store
        add r13, qword[rbp - 192]
        mov rdi, r13
        mov r13, qword[rbp - 64]
        mov rsi, qword[rbp - 152]
        mov edx, r12d
        jmp objtool_LBB2_549
objtool_LBB2_548:
        mov edi, edx
        add rdi, qword[rbp - 264]
        mov rsi, qword[rbp - 120]
        xor edx, edx
objtool_LBB2_549:
        mov ecx, r14d
        call ar_store
        mov rax, qword[rbp - 112]
        mov r14d, dword[rax + 8*r13]
        add r14, qword[rbp - 96]
        mov rdi, r14
        call length
        mov r13d, eax
        lea edx, [r13 + 1]
        mov edi, r15d
        mov r12, qword[rbp - 176]
        add rdi, r12
        mov rsi, r14
        call memcpy
        add r15d, r13d
        inc r15d
        mov r13, qword[rbp - 64]
        inc r13
        mov edx, dword[rbp - 128]
        add edx, dword[rbp - 120]
        add ebx, dword[rbp - 144]
        mov ecx, dword[rbp - 88]
        jmp objtool_LBB2_545
objtool_LBB2_550:
        mov eax, dword[rbp - 232]
        add r12, rax
        mov rcx, qword[rbp - 256]
        add ecx, dword[rbp - 248]
        sub ecx, dword[archive+32]
        xor eax, eax
objtool_LBB2_551:
        cmp rcx, rax
        je objtool_LBB2_553
        mov byte[r12 + rax], 0
        inc rax
        jmp objtool_LBB2_551
objtool_LBB2_553:
        mov r15, qword[rbp - 240]
        mov r14d, dword[rbp - 88]
objtool_LBB2_554:
        mov eax, 67108864
        sub eax, r14d
        lea rbx, [objtool_L_str_100]
        mov rcx, qword[rbp - 160]
        cmp eax, ecx
        jb objtool_LBB2_420
        mov eax, r14d
        add r15, rax
        mov rdi, r15
        mov rsi, qword[rbp - 136]
        mov rdx, qword[rbp - 72]
        mov rbx, rcx
        call memcpy
        add ebx, r14d
        mov dword[used], ebx
        xor ebx, ebx
        jmp objtool_LBB2_420
objtool_LBB2_556:
        test edi, edi
        lea rax, [objtool_L_str_6]
        lea rdi, [objtool_L_str_5]
        cmove rdi, rax
        call print
        lea rdi, [objtool_L_str_7]
        call print
        test ebx, ebx
        setne al
        and r15b, al
        movzx eax, r15b
        mov dword[rbp - 164], eax
        jmp objtool_LBB2_245
objtool_LBB2_557:
        cmp eax, 2
        jne objtool_LBB2_560
        mov dword[file_count], 1
        mov rax, qword[files+8]
        mov qword[output_path], rax
        jmp objtool_LBB2_561
objtool_LBB2_559:
        lea rdi, [objtool_L_str_8]
        jmp objtool_LBB2_244
objtool_LBB2_560:
        jg objtool_LBB2_242
objtool_LBB2_561:
        push 1
        pop r12
        cmp byte[all], 0
        jne objtool_LBB2_563
        test byte[unused], 1
        je objtool_LBB2_242
objtool_LBB2_563:
        mov byte[debug], 1
        jmp objtool_LBB2_242
objtool_LBB2_564:
        xor r12d, r12d
        jmp objtool_LBB2_241
objtool_LBB2_565:
        lea rax, [objtool_L_str_73]
        mov qword[option_error], rax
        jmp objtool_LBB2_241
objtool_LBB2_566:
        cmp dword[rbp - 48], 6
        lea rax, [objtool_L_str_65]
        lea rcx, [objtool_L_str_66]
        cmove rcx, rax
        cmp dword[rbp - 56], 0
        mov qword[option_error], rcx
        lea rax, [objtool_L_str_1]
        lea r13, [objtool_L_str]
        cmove r13, rax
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
        mov ecx, eax
        xor eax, eax
        cmp ecx, 1
        sbb eax, eax
        or eax, 3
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
        and eax, -2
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
        xor eax, eax
        mov qword[rbp - 48], rax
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
        je objtool_LBB9_12
        jmp objtool_LBB9_10
objtool_LBB9_14:
        cmp r14d, 3
        ja objtool_LBB9_18
        cmp r14d, 2
        je objtool_LBB9_18
        mov rsi, qword[rbp - 56]
        call pattern_match
        test eax, eax
        je objtool_LBB9_12
        jmp objtool_LBB9_17
objtool_LBB9_11:
        cmp qword[rbp - 48], 0
        jne objtool_LBB9_12
        jmp objtool_LBB9_13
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
        xor eax, eax
        mov qword[rbp - 48], rax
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
        sub rsp, 24
        xor r15d, r15d
        test rsi, rsi
        je objtool_LBB10_62
        mov r14, rsi
        cmp byte[rsi], 0
        je objtool_LBB10_62
        mov ebx, edi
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
        xor eax, ebx
        cmp eax, 1
        jne objtool_LBB10_7
        mov rsi, qword[r12 + r15 + 8]
        mov rdi, r14
        call same
        test eax, eax
        jne objtool_LBB10_8
objtool_LBB10_7:
        add r12, 48
        jmp objtool_LBB10_4
objtool_LBB10_9:
        cmp ebx, 11
        ja objtool_LBB10_17
        mov eax, 4016
        bt eax, ebx
        jae objtool_LBB10_17
        mov ecx, dword[rule_count]
        xor r13d, r13d
        test ecx, ecx
        mov eax, 0
        mov qword[rbp - 48], rcx
        cmovg eax, ecx
        imul r15, rax, 48
        lea r12, [rules]
objtool_LBB10_12:
        cmp r15, r13
        je objtool_LBB10_13
        cmp dword[r13 + r12], ebx
        jne objtool_LBB10_16
        mov rsi, qword[r13 + r12 + 8]
        mov rdi, r14
        call same
        test eax, eax
        jne objtool_LBB10_61
objtool_LBB10_16:
        add r13, 48
        jmp objtool_LBB10_12
objtool_LBB10_13:
        mov rcx, qword[rbp - 48]
objtool_LBB10_18:
        cmp ecx, 128
        mov r15d, 0
        je objtool_LBB10_62
        cmp ebx, 6
        jne objtool_LBB10_20
        push 61
        pop rsi
        mov rdi, r14
        call split
        mov rdi, r14
        mov rsi, rax
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp rename_pair
objtool_LBB10_8:
        lea rax, [objtool_L_str_76]
        mov qword[option_error], rax
objtool_LBB10_51:
        xor r15d, r15d
        jmp objtool_LBB10_62
objtool_LBB10_20:
        mov r13d, ebx
        and r13d, -2
        lea eax, [rcx + 1]
        mov dword[rule_count], eax
        movsxd rax, ecx
        imul r12, rax, 48
        lea rdx, [rules]
        mov qword[r12 + rdx + 8], r14
        mov dword[r12 + rdx], ebx
        or dword[r12 + rdx + 24], -1
        cmp ebx, 11
        jg objtool_LBB10_22
        cmp r13d, 2
        je objtool_LBB10_22
objtool_LBB10_46:
        cmp r13d, 12
        jne objtool_LBB10_53
        mov eax, dword[rule_count]
        cmp eax, 2
        push 1
        pop rcx
        cmovge ecx, eax
        mov byte[editing], 1
        dec ecx
        imul r15, rcx, 48
        xor r12d, r12d
objtool_LBB10_48:
        cmp r15, r12
        je objtool_LBB10_53
        mov eax, dword[r12 + rdx]
        and eax, -2
        cmp eax, 12
        jne objtool_LBB10_52
        mov rsi, qword[r12 + rdx + 8]
        mov rdi, r14
        call same
        lea rdx, [rules]
        test eax, eax
        jne objtool_LBB10_51
objtool_LBB10_52:
        add r12, 48
        jmp objtool_LBB10_48
objtool_LBB10_17:
        mov ecx, dword[rule_count]
        jmp objtool_LBB10_18
objtool_LBB10_22:
        push 61
        pop rsi
        mov rdi, r14
        call split
        cmp byte[r14], 0
        je objtool_LBB10_62
        test rax, rax
        je objtool_LBB10_62
        cmp byte[rax], 0
        je objtool_LBB10_62
        mov dword[rbp - 52], r13d
        lea rdx, [rules]
        mov qword[r12 + rdx + 16], rax
        mov r13, rax
        cmp ebx, 3
        je objtool_LBB10_28
        cmp ebx, 2
        jne objtool_LBB10_64
        push 44
        pop rsi
        mov rdi, rax
        mov qword[rbp - 48], rax
        call split
        lea rdx, [rules]
        mov r13, rax
        mov rax, qword[rbp - 48]
objtool_LBB10_28:
        cmp byte[rax], 0
        je objtool_LBB10_62
        test r13, r13
        je objtool_LBB10_53
        lea rax, [r12 + rdx]
        add rax, 24
        mov qword[rbp - 64], rax
        xor r12d, r12d
        mov dword[rbp - 48], 0
objtool_LBB10_31:
        mov rdi, r13
        push 44
        pop rsi
        call split
        mov r15, rax
        mov rdi, r13
        lea rsi, [objtool_L_str_77]
        call same
        test eax, eax
        je objtool_LBB10_37
        or r12d, 2
        jmp objtool_LBB10_33
objtool_LBB10_37:
        mov rdi, r13
        lea rsi, [objtool_L_str_78]
        call same
        test eax, eax
        je objtool_LBB10_39
        or r12d, 4
        jmp objtool_LBB10_33
objtool_LBB10_39:
        mov rdi, r13
        lea rsi, [objtool_L_str_79]
        call same
        test eax, eax
        je objtool_LBB10_41
        or dword[rbp - 48], 1
        jmp objtool_LBB10_33
objtool_LBB10_41:
        mov rdi, r13
        lea rsi, [objtool_L_str_80]
        call same
        test eax, eax
        je objtool_LBB10_43
        or dword[rbp - 48], 2
        jmp objtool_LBB10_33
objtool_LBB10_43:
        mov rdi, r13
        lea rsi, [objtool_L_str_81]
        call same
        test eax, eax
        jne objtool_LBB10_33
        mov rdi, r13
        lea rsi, [objtool_L_str_82]
        call same
        test eax, eax
        je objtool_LBB10_45
objtool_LBB10_33:
        mov r13, r15
        test r15, r15
        jne objtool_LBB10_31
        xor eax, eax
        cmp dword[rbp - 48], 1
        sete al
        or r12d, eax
        mov rax, qword[rbp - 64]
        mov dword[rax], r12d
        lea rdx, [rules]
        jmp objtool_LBB10_35
objtool_LBB10_53:
        cmp ebx, 9
        je objtool_LBB10_59
        cmp ebx, 5
        je objtool_LBB10_57
        test ebx, ebx
        jne objtool_LBB10_58
        mov byte[only], 1
        jmp objtool_LBB10_61
objtool_LBB10_57:
        mov byte[keep], 1
        jmp objtool_LBB10_61
objtool_LBB10_59:
        mov byte[keep_global], 1
        jmp objtool_LBB10_60
objtool_LBB10_58:
        add ebx, -12
        cmp ebx, -5
        jb objtool_LBB10_61
objtool_LBB10_60:
        mov byte[elf_rules], 1
objtool_LBB10_61:
        push 1
        pop r15
objtool_LBB10_62:
        mov eax, r15d
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
objtool_LBB10_64:
        cmp byte[rax], 0
        je objtool_LBB10_62
objtool_LBB10_35:
        cmp ebx, 14
        mov r13d, dword[rbp - 52]
        jne objtool_LBB10_46
        inc dword[dumps]
        jmp objtool_LBB10_61
objtool_LBB10_45:
        mov rax, qword[rbp - 64]
        or dword[rax], -1
        jmp objtool_LBB10_51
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
        mov dword[rax + r12], 6
        mov qword[rax + r12 + 8], r14
        mov qword[rax + r12 + 16], rbx
        and dword[rax + r12 + 24], 0
        and qword[rax + r12 + 32], 0
        and dword[rax + r12 + 40], 0
        inc ecx
        and word[rax + r12 + 44], 0
        mov dword[rule_count], ecx
        mov byte[rax + r12 + 46], 0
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
        cmp r12b, r10b
        jb objtool_LBB14_28
        mov r13d, edx
objtool_LBB14_28:
        cmp r14b, r10b
        cmovbe ebx, r13d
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
        je objtool_LBB16_13
        cmp ecx, dword[rule_count]
        jne objtool_LBB16_13
        test byte[elf_rules], 1
        jne objtool_LBB16_13
        cmp qword[symbol_prefix], 0
        jne objtool_LBB16_13
        test byte[all], 1
        jne objtool_LBB16_13
        test byte[debug], 1
        jne objtool_LBB16_13
        test byte[unused], 1
        jne objtool_LBB16_13
        test byte[locals], 1
        jne objtool_LBB16_13
        test byte[temporary], 1
        jne objtool_LBB16_13
        cmp dword[dwo], 0
        jne objtool_LBB16_13
        test byte[debug_only], 1
        jne objtool_LBB16_13
        mov ecx, dword[output_format]
        cmp ecx, 1
        je objtool_LBB16_13
        xor eax, eax
        cmp ecx, 3
        setne al
objtool_LBB16_13:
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
        mov qword[rbp - 48], rdi
        mov r15d, dword[rule_count]
        xor eax, eax
        test r15d, r15d
        cmovle r15d, eax
        imul rcx, r15, 48
        lea r11, [rules]
objtool_LBB17_1:
        cmp rcx, rax
        je objtool_LBB17_3
        and word[rax + r11 + 44], 0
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
        lea rcx, [updated]
objtool_LBB17_10:
        cmp rax, 512
        je objtool_LBB17_12
        mov byte[rax + rcx], 0
        inc rax
        jmp objtool_LBB17_10
objtool_LBB17_12:
        mov r13d, dword[input_size]
        cmp r13, 4
        jae objtool_LBB17_14
        xor eax, eax
        jmp objtool_LBB17_15
objtool_LBB17_14:
        mov rax, qword[source_bytes]
        cmp dword[rax], 1179403647
        sete al
objtool_LBB17_15:
        mov r12d, dword[input_format]
        mov rbx, 4294967296
        cmp r12d, 2
        je objtool_LBB17_31
        cmp r12d, 1
        jne objtool_LBB17_30
        push 4
        pop rax
        mov qword[rbp - 128], rax
        xor eax, eax
        lea rcx, [hdr]
objtool_LBB17_18:
        cmp rax, 64
        je objtool_LBB17_20
        mov byte[rax + rcx], 0
        inc rax
        jmp objtool_LBB17_18
objtool_LBB17_20:
        mov dword[rbp - 80], r12d
        mov qword[rbp - 72], r15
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
        mov qword[sections+64], rbx
        mov qword[sections+72], 3
        xorps xmm0, xmm0
        movaps dqword[sections+80], xmm0
        mov qword[rbp - 64], r13
        mov qword[sections+96], r13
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
        mov qword[rbp - 112], rax
        mov qword[payload+8], rax
        lea rax, [resource_sym]
        mov qword[payload+16], rax
        lea rax, [objtool_L_str_125]
        mov qword[resource_name], rax
        xor r13d, r13d
        push 95
        pop r14
objtool_LBB17_21:
        cmp r13, 3
        je objtool_LBB17_26
        imul rbx, r13, 4120
        lea r15, [resource_keys]
        lea rdi, [r15 + rbx]
        mov qword[rbp - 56], rdi
        lea rsi, [objtool_L_str_126]
        push 8
        pop rdx
        call memcpy
        add r15, rbx
        add r15, 8
        mov rax, qword[rbp - 48]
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
        mov byte[r15], cl
        inc r15
        inc rax
        jmp objtool_LBB17_23
objtool_LBB17_25:
        cmp r13, 1
        lea rbx, [objtool_L_str_129]
        lea rax, [objtool_L_str_128]
        cmove rbx, rax
        test r13, r13
        lea rax, [objtool_L_str_127]
        cmove rbx, rax
        mov r12, qword[rbp - 64]
        cmove r12, r13
        mov rdi, rbx
        call length
        lea edx, [rax + 1]
        mov rdi, r15
        mov rsi, rbx
        call memcpy
        lea rax, [r13 + 1]
        lea rcx, [resource_name]
        mov rdx, qword[rbp - 56]
        mov qword[rcx + 8*r13 + 8], rdx
        imul rcx, rax, 24
        xor edx, edx
        cmp r13, 2
        setne dl
        shl edx, 4
        lea rsi, [resource_sym]
        and dword[rcx + rsi], 0
        add edx, -15
        mov word[rcx + rsi + 4], 16
        mov word[rcx + rsi + 6], dx
        mov qword[rcx + rsi + 8], r12
        and qword[rcx + rsi + 16], 0
        mov r13, rax
        jmp objtool_LBB17_21
objtool_LBB17_26:
        mov dx, 5
        mov r14w, 1
        push 4
        pop rax
        mov r10d, eax
objtool_LBB17_27:
        cmp byte[elf_rules], 0
        mov ecx, dword[rbp - 80]
        je objtool_LBB17_58
        mov eax, dword[output_format]
        or eax, 2
        cmp eax, 3
        jne objtool_LBB17_58
objtool_LBB17_29:
        lea rbx, [objtool_L_str_110]
        jmp objtool_LBB17_32
objtool_LBB17_30:
        test r12d, r12d
        sete cl
        and cl, al
        cmp cl, 1
        jne objtool_LBB17_72
objtool_LBB17_31:
        lea rbx, [objtool_L_str_108]
        cmp r13d, 64
        jae objtool_LBB17_33
objtool_LBB17_32:
        mov rax, rbx
        add rsp, 216
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
objtool_LBB17_33:
        mov rsi, qword[source_bytes]
        lea r14, [hdr]
        push 64
        pop rdx
        mov rdi, r14
        mov qword[rbp - 112], rsi
        call memcpy
        lea rsi, [objtool_L_str_120]
        mov rdi, r14
        call starts
        test eax, eax
        je objtool_LBB17_32
        cmp word[hdr+18], 62
        jne objtool_LBB17_32
        cmp dword[hdr+20], 1
        jne objtool_LBB17_32
        cmp word[hdr+52], 64
        jne objtool_LBB17_32
        cmp word[hdr+58], 64
        jne objtool_LBB17_32
        movzx ecx, word[hdr+60]
        cmp cx, 2
        jb objtool_LBB17_32
        cmp cx, 512
        ja objtool_LBB17_32
        mov r14, qword[hdr+40]
        cmp r14, 64
        jb objtool_LBB17_32
        mov rax, r13
        sub rax, r14
        jb objtool_LBB17_32
        mov dword[rbp - 80], r12d
        mov qword[rbp - 72], r15
        mov qword[rbp - 48], rcx
        movzx ecx, cx
        mov r15d, ecx
        shl r15d, 6
        cmp rax, r15
        jb objtool_LBB17_32
        mov qword[rbp - 56], rcx
        movzx eax, word[hdr+16]
        mov qword[rbp - 104], rax
        cmp ax, 1
        je objtool_LBB17_46
        call dump_only
        test eax, eax
        sete al
        cmp dword[output_format], 1
        setne cl
        mov rdx, qword[rbp - 104]
        add edx, -4
        cmp dx, -2
        jb objtool_LBB17_32
        and al, cl
        jne objtool_LBB17_32
objtool_LBB17_46:
        add r14, qword[rbp - 112]
        lea r12, [sections]
        mov rdi, r12
        mov rsi, r14
        mov rdx, r15
        call memcpy
        cmp dword[sections+4], 0
        jne objtool_LBB17_32
        movzx eax, word[hdr+62]
        test ax, ax
        mov rdi, qword[rbp - 56]
        je objtool_LBB17_32
        movzx r14d, ax
        push 1
        pop rax
        lea rcx, [sections+112]
        lea r8, [payload]
objtool_LBB17_49:
        cmp rax, rdi
        jae objtool_LBB17_184
        cmp dword[rcx - 8], edi
        jae objtool_LBB17_32
        mov rdx, qword[rcx]
        lea rsi, [rdx - 1]
        test rdx, rsi
        jne objtool_LBB17_32
        cmp dword[rcx - 44], 8
        jne objtool_LBB17_54
        xor edx, edx
        jmp objtool_LBB17_57
objtool_LBB17_54:
        mov rdx, qword[rcx - 24]
        mov rsi, r13
        sub rsi, rdx
        jb objtool_LBB17_32
        cmp rsi, qword[rcx - 16]
        jb objtool_LBB17_32
        add rdx, qword[rbp - 112]
objtool_LBB17_57:
        mov qword[r8 + 8*rax], rdx
        inc rax
        add rcx, 64
        jmp objtool_LBB17_49
objtool_LBB17_58:
        mov al, 1
        mov qword[rbp - 64], rax
        mov dword[rbp - 120], r10d
        xor r12d, r12d
objtool_LBB17_59:
        mov eax, dword[dwo]
        mov dword[rbp - 96], eax
        test eax, eax
        je objtool_LBB17_63
        cmp ecx, 1
        sete al
        or al, r12b
        lea rbx, [objtool_L_str_111]
        jne objtool_LBB17_32
        mov eax, dword[output_format]
        cmp eax, 1
        je objtool_LBB17_32
        cmp eax, 3
        je objtool_LBB17_32
objtool_LBB17_63:
        mov al, byte[debug_only]
        mov byte[rbp - 136], al
        cmp al, 1
        jne objtool_LBB17_66
        lea rbx, [objtool_L_str_112]
        test r12b, r12b
        jne objtool_LBB17_32
        mov eax, dword[output_format]
        or eax, 2
        cmp eax, 3
        je objtool_LBB17_32
objtool_LBB17_66:
        mov qword[rbp - 104], r14
        mov dword[rbp - 80], ecx
        mov cl, byte[only]
        mov qword[rbp - 48], rdx
        movzx eax, dx
        mov qword[rbp - 56], rax
        mov byte[rbp - 152], cl
        cmp cl, 1
        jne objtool_LBB17_113
        push 1
        pop rbx
        lea r13, [names]
        push 1
        pop r14
objtool_LBB17_68:
        cmp rbx, qword[rbp - 56]
        jae objtool_LBB17_113
        mov r15, qword[r13 + 8*rbx]
        xor edi, edi
        mov rsi, r15
        call find_rule
        test rax, rax
        je objtool_LBB17_71
        mov edi, r14d
        mov rsi, r15
        call find_rule
        test rax, rax
        jne objtool_LBB17_156
objtool_LBB17_71:
        inc rbx
        jmp objtool_LBB17_68
objtool_LBB17_72:
        xor r8d, r8d
        mov eax, 0
        cmp r13d, 64
        jb objtool_LBB17_78
        mov rcx, qword[source_bytes]
        xor r8d, r8d
        cmp word[rcx], 23117
        mov eax, 0
        jne objtool_LBB17_78
        mov eax, dword[rcx + 60]
        lea rbx, [objtool_L_str_109]
        cmp r13d, eax
        jb objtool_LBB17_32
        mov rdx, r13
        sub rdx, rax
        cmp rdx, 24
        jb objtool_LBB17_32
        cmp dword[rcx + rax], 17744
        jne objtool_LBB17_32
        add eax, 4
        mov r8b, 1
objtool_LBB17_78:
        lea rbx, [objtool_L_str_109]
        cmp r13d, eax
        jb objtool_LBB17_32
        mov eax, eax
        mov rcx, r13
        sub rcx, rax
        cmp rcx, 20
        jb objtool_LBB17_32
        mov r10, qword[source_bytes]
        movzx esi, word[r10 + rax]
        cmp si, -31132
        setne cl
        cmp si, 332
        setne dl
        test cl, dl
        jne objtool_LBB17_32
        movzx ecx, word[r10 + rax + 2]
        test cx, cx
        je objtool_LBB17_32
        cmp cx, 511
        ja objtool_LBB17_32
        lea edi, [rax + 20]
        cmp r13d, edi
        jb objtool_LBB17_32
        mov dword[rbp - 128], r8d
        movzx edx, cx
        movzx ecx, word[r10 + rax + 16]
        imul r8d, edx, 40
        add r8d, ecx
        mov r9, r13
        sub r9, rdi
        cmp r9, r8
        jb objtool_LBB17_32
        lea rdi, [r10 + rax]
        mov r14w, 1
        mov r9d, dword[rbp - 128]
        test r9b, r9b
        mov qword[rbp - 152], rdi
        je objtool_LBB17_88
        cmp cx, 2
        jb objtool_LBB17_32
        mov rdi, qword[rbp - 152]
        movzx edi, word[rdi + 20]
        xor r8d, r8d
        cmp si, -31132
        sete r8b
        shl r8d, 8
        add r8d, 267
        mov r14w, 2
        cmp r8d, edi
        mov rdi, qword[rbp - 152]
        jne objtool_LBB17_32
objtool_LBB17_88:
        mov qword[rbp - 64], r13
        mov dword[rbp - 80], r12d
        mov qword[rbp - 72], r15
        push 1
        pop r15
        lea esi, [rdx + 1]
        mov qword[rbp - 48], rsi
        mov word[hdr+60], si
        mov word[hdr+16], r14w
        and word[hdr+62], 0
        add rdi, rcx
        add rdi, 20
        mov esi, edx
        mov qword[rbp - 168], rsi
        inc rdx
        add rax, rcx
        lea rbx, [r10 + rax]
        add rbx, 21
        mov qword[rbp - 112], r10
        mov qword[rbp - 104], r14
        mov qword[rbp - 160], rdx
        mov qword[rbp - 176], rdi
objtool_LBB17_89:
        cmp r15, rdx
        je objtool_LBB17_181
        imul rax, r15, 40
        mov esi, dword[rdi + rax - 24]
        mov edx, dword[rdi + rax - 20]
        mov r13d, dword[rdi + rax - 4]
        test rdx, rdx
        je objtool_LBB17_93
        mov rcx, qword[rbp - 64]
        cmp ecx, edx
        jb objtool_LBB17_180
        sub rcx, rdx
        cmp rcx, rsi
        jb objtool_LBB17_180
objtool_LBB17_93:
        test esi, esi
        je objtool_LBB17_96
        test edx, edx
        jne objtool_LBB17_96
        mov ecx, r13d
        and ecx, 128
        je objtool_LBB17_180
objtool_LBB17_96:
        mov qword[rbp - 56], rbx
        lea rcx, [rdi + rax]
        test r9b, r9b
        mov qword[rbp - 96], rdx
        mov qword[rbp - 136], rcx
        je objtool_LBB17_98
        mov rbx, r11
        mov ecx, dword[rcx - 32]
        cmp ecx, esi
        mov edx, esi
        cmovb edx, ecx
        test ecx, ecx
        cmove edx, esi
        mov ecx, edx
        mov qword[rbp - 120], rcx
        jmp objtool_LBB17_99
objtool_LBB17_98:
        mov qword[rbp - 120], rsi
        mov rbx, r11
objtool_LBB17_99:
        lea r14, [rdi + rax]
        add r14, -40
        mov r12, r15
        lea r15, [r15 + 8*r15]
        lea rax, [coff_names]
        add r15, rax
        mov rdi, r15
        mov rsi, r14
        push 8
        pop rdx
        call memcpy
        lea rax, [names]
        mov qword[rax + 8*r12], r15
        mov r15, r12
        cmp byte[r14], 47
        mov r9, qword[rbp - 112]
        mov r11, rbx
        mov r14, qword[rbp - 104]
        mov rbx, qword[rbp - 56]
        jne objtool_LBB17_112
        xor eax, eax
        push -7
        pop rcx
        mov rdi, qword[rbp - 152]
objtool_LBB17_101:
        test rcx, rcx
        je objtool_LBB17_105
        movzx edx, byte[rbx + rcx + 7]
        test edx, edx
        je objtool_LBB17_105
        lea esi, [rdx - 58]
        cmp sil, -10
        jb objtool_LBB17_180
        imul eax, eax, 10
        add eax, edx
        add eax, -48
        inc rcx
        jmp objtool_LBB17_101
objtool_LBB17_105:
        mov edx, dword[rdi + 8]
        mov ecx, dword[rdi + 12]
        imul rcx, rcx, 18
        add rcx, rdx
        mov rdx, qword[rbp - 64]
        sub rdx, rcx
        jb objtool_LBB17_180
        cmp rdx, 4
        jb objtool_LBB17_180
        cmp eax, 4
        jb objtool_LBB17_180
        mov esi, dword[r9 + rcx]
        cmp eax, esi
        jae objtool_LBB17_180
        cmp rdx, rsi
        jb objtool_LBB17_180
        add rcx, r9
        cmp byte[rcx + rsi - 1], 0
        jne objtool_LBB17_180
        mov eax, eax
        add rcx, rax
        lea rax, [names]
        mov qword[rax + 8*r15], rcx
objtool_LBB17_112:
        mov edx, r13d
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
        mov rcx, r15
        shl rcx, 6
        mov r12, qword[rbp - 96]
        test r12, r12
        mov edx, esi
        push 8
        pop rsi
        cmove edx, esi
        test r13b, 96
        setne sil
        test r13w, 2560
        sete dil
        mov r8, qword[rbp - 136]
        mov r8d, dword[r8 - 28]
        lea r10, [sections]
        and dword[rcx + r10], 0
        mov dword[rcx + r10 + 4], edx
        and dil, sil
        movzx edx, dil
        add edx, edx
        mov qword[rcx + r10 + 8], rdx
        mov qword[rcx + r10 + 16], r8
        mov edx, dword[rbp - 120]
        and qword[rcx + r10 + 24], 0
        mov qword[rcx + r10 + 32], rdx
        and qword[rcx + r10 + 40], 0
        mov qword[rcx + r10 + 48], rax
        and qword[rcx + r10 + 56], 0
        add r12, r9
        lea rax, [payload]
        mov qword[rax + 8*r15], r12
        inc r15
        add rbx, 40
        mov r9d, dword[rbp - 128]
        mov rdx, qword[rbp - 160]
        mov rdi, qword[rbp - 176]
        jmp objtool_LBB17_89
objtool_LBB17_113:
        mov al, byte[editing]
        test al, al
        jne objtool_LBB17_119
        cmp dword[dumps], 0
        jne objtool_LBB17_119
objtool_LBB17_115:
        mov rbx, qword[rbp - 64]
        call dump_only
        test eax, eax
        lea r13, [new_index]
        je objtool_LBB17_150
        cmp dword[rbp - 80], 1
        je objtool_LBB17_150
        mov eax, dword[input_size]
        mov dword[used], eax
objtool_LBB17_118:
        xor ebx, ebx
        jmp objtool_LBB17_32
objtool_LBB17_119:
        mov ecx, dword[output_format]
        cmp ecx, 3
        sete dl
        or r12b, dl
        cmp ecx, 1
        sete cl
        lea rbx, [objtool_L_str_114]
        test r12b, r12b
        jne objtool_LBB17_32
        and al, cl
        mov r10, qword[rbp - 48]
        jne objtool_LBB17_32
        xor r11d, r11d
        lea r14, [sections]
        lea r15, [payload]
        mov r8, qword[rbp - 72]
        lea r9, [rules]
        mov qword[rbp - 72], r8
objtool_LBB17_122:
        mov qword[rbp - 48], r10
        cmp r11, r8
        je objtool_LBB17_115
        imul r12, r11, 48
        mov r13d, dword[r12 + r9]
        cmp r13d, 12
        jge objtool_LBB17_125
        mov r8, qword[rbp - 72]
        mov r10, qword[rbp - 48]
        jmp objtool_LBB17_147
objtool_LBB17_125:
        jne objtool_LBB17_128
        mov rax, qword[rbp - 48]
        cmp ax, 512
        je objtool_LBB17_289
        movzx ebx, ax
        inc eax
        mov word[hdr+60], ax
        mov rcx, qword[r12 + r9 + 8]
        lea rdx, [names]
        mov qword[rdx + 8*rbx], rcx
        mov ecx, ebx
        shl ecx, 6
        xor edx, edx
        cmp byte[r12 + r9 + 46], 0
        setne dl
        lea rdx, [rdx + 2*rdx + 1]
        mov rsi, 4294967296
        mov qword[rcx + r14], rsi
        xorps xmm0, xmm0
        movups dqword[rcx + r14 + 8], xmm0
        movups dqword[rcx + r14 + 24], xmm0
        and qword[rcx + r14 + 40], 0
        mov qword[rcx + r14 + 48], rdx
        and qword[rcx + r14 + 56], 0
        mov r10d, eax
        mov r8, qword[rbp - 72]
        jmp objtool_LBB17_144
objtool_LBB17_128:
        mov qword[rbp - 160], r11
        lea r15, [r12 + r9]
        add r15, 8
        xor ebx, ebx
        push 1
        pop r14
objtool_LBB17_129:
        cmp r14, qword[rbp - 56]
        jae objtool_LBB17_134
        lea rax, [names]
        mov rdi, qword[rax + 8*r14]
        mov rsi, qword[r15]
        call same
        test eax, eax
        je objtool_LBB17_133
        test ebx, ebx
        jne objtool_LBB17_157
        mov ebx, r14d
objtool_LBB17_133:
        inc r14
        jmp objtool_LBB17_129
objtool_LBB17_134:
        test ebx, ebx
        je objtool_LBB17_299
        mov ebx, ebx
        mov rsi, rbx
        shl rsi, 6
        lea r14, [sections]
        mov eax, dword[rsi + r14 + 4]
        cmp eax, 1
        je objtool_LBB17_138
        cmp eax, 1879048193
        je objtool_LBB17_138
        cmp eax, 7
        jne objtool_LBB17_360
objtool_LBB17_138:
        cmp r13d, 14
        jne objtool_LBB17_142
        lea rax, [updated]
        mov al, byte[rbx + rax]
        test al, al
        lea rcx, [prior_size]
        lea rcx, [rcx + 8*rbx]
        lea rdx, [rsi + r14 + 32]
        cmovne rdx, rcx
        mov ecx, dword[rdx]
        lea r9, [rules]
        mov dword[r12 + r9 + 40], ecx
        test ecx, ecx
        mov rcx, qword[rbp - 112]
        mov r8, qword[rbp - 72]
        mov r10, qword[rbp - 48]
        mov r11, qword[rbp - 160]
        je objtool_LBB17_352
        test al, al
        je objtool_LBB17_148
        mov rax, qword[rsi + r14 + 24]
        add rax, rcx
        lea r15, [payload]
        jmp objtool_LBB17_149
objtool_LBB17_142:
        mov r13, rsi
        mov rdi, qword[r15]
        call selected
        test eax, eax
        lea rax, [updated]
        mov r8, qword[rbp - 72]
        lea r9, [rules]
        mov r10, qword[rbp - 48]
        je objtool_LBB17_351
        mov byte[rbx + rax], 1
        mov rax, qword[r13 + r14 + 32]
        lea rcx, [prior_size]
        mov qword[rcx + 8*rbx], rax
        mov r11, qword[rbp - 160]
        lea r15, [payload]
objtool_LBB17_144:
        mov rsi, rbx
        shl rsi, 6
        mov rdi, qword[rsi + r14 + 56]
        mov ecx, dword[r12 + r9 + 40]
        test rdi, rdi
        je objtool_LBB17_146
        mov rax, rcx
        xor edx, edx
        div rdi
        test rdx, rdx
        jne objtool_LBB17_290
objtool_LBB17_146:
        mov qword[rsi + r14 + 32], rcx
        mov rax, qword[r12 + r9 + 32]
        mov qword[r15 + 8*rbx], rax
objtool_LBB17_147:
        inc r11
        jmp objtool_LBB17_122
objtool_LBB17_148:
        lea r15, [payload]
        mov rax, qword[r15 + 8*rbx]
objtool_LBB17_149:
        mov qword[r12 + r9 + 32], rax
        jmp objtool_LBB17_147
objtool_LBB17_150:
        mov eax, dword[output_format]
        movzx r14d, word[rbp - 48]
        cmp eax, 1
        jne objtool_LBB17_158
        push -1
        pop r15
        push 1
        pop rbx
        lea r12, [sections+80]
        mov r13, qword[rbp - 48]
objtool_LBB17_152:
        cmp rbx, r14
        jae objtool_LBB17_161
        mov edi, ebx
        call raw_part
        test eax, eax
        je objtool_LBB17_155
        mov rax, qword[r12]
        cmp rax, r15
        cmovb r15, rax
objtool_LBB17_155:
        inc rbx
        add r12, 64
        jmp objtool_LBB17_152
objtool_LBB17_156:
        lea rbx, [objtool_L_str_113]
        jmp objtool_LBB17_32
objtool_LBB17_157:
        lea rbx, [objtool_L_str_132]
        jmp objtool_LBB17_32
objtool_LBB17_158:
        test bl, bl
        je objtool_LBB17_225
        cmp eax, 3
        jne objtool_LBB17_228
        lea rbx, [objtool_L_str_118]
        jmp objtool_LBB17_32
objtool_LBB17_161:
        lea rbx, [objtool_L_str_115]
        cmp r15, -1
        je objtool_LBB17_32
        mov r12d, dword[used]
        push 1
        pop r14
        mov rbx, qword[result_bytes]
objtool_LBB17_163:
        movzx eax, r13w
        cmp r14, rax
        jae objtool_LBB17_118
        mov edi, r14d
        call raw_part
        test eax, eax
        je objtool_LBB17_179
        mov rax, r14
        shl rax, 6
        cmp word[hdr+16], 1
        mov dword[rbp - 48], r12d
        mov edi, r12d
        lea rsi, [sections]
        jne objtool_LBB17_168
        mov r12, qword[rax + rsi + 48]
        cmp r12, 67108864
        ja objtool_LBB17_227
        cmp r12, 1
        adc r12, 0
        lea rcx, [rdi + r12]
        dec rcx
        neg r12
        and r12, rcx
        jmp objtool_LBB17_169
objtool_LBB17_168:
        mov r12, qword[rax + rsi + 16]
        sub r12, r15
objtool_LBB17_169:
        cmp r12, 67108864
        ja objtool_LBB17_227
        mov rdx, qword[rax + rsi + 32]
        mov ecx, 67108864
        sub rcx, r12
        cmp rdx, rcx
        ja objtool_LBB17_227
        lea r13, [rax + rsi]
        add r13, 32
        cmp r12, rdi
        jbe objtool_LBB17_176
        mov rax, rdi
objtool_LBB17_173:
        cmp r12, rax
        je objtool_LBB17_175
        mov byte[rbx + rax], 0
        inc rax
        jmp objtool_LBB17_173
objtool_LBB17_175:
        mov rdx, qword[r13]
objtool_LBB17_176:
        mov qword[rbp - 56], rdi
        lea rdi, [rbx + r12]
        lea rax, [payload]
        mov rsi, qword[rax + 8*r14]
        call memcpy
        add r12, qword[r13]
        movzx eax, word[hdr+60]
        cmp r12, qword[rbp - 56]
        jbe objtool_LBB17_178
        mov dword[used], r12d
        mov r13, rax
        jmp objtool_LBB17_179
objtool_LBB17_178:
        mov r13, rax
        mov r12d, dword[rbp - 48]
objtool_LBB17_179:
        inc r14
        jmp objtool_LBB17_163
objtool_LBB17_180:
        mov rdx, r15
objtool_LBB17_181:
        cmp rdx, qword[rbp - 168]
        lea rbx, [objtool_L_str_109]
        mov ecx, dword[rbp - 80]
        mov rdx, qword[rbp - 48]
        jbe objtool_LBB17_32
        cmp byte[elf_rules], 0
        jne objtool_LBB17_29
        mov r12b, 1
        xor eax, eax
        mov qword[rbp - 128], rax
        mov dword[rbp - 120], 0
        xor eax, eax
        mov qword[rbp - 64], rax
        jmp objtool_LBB17_59
objtool_LBB17_184:
        mov edi, r14d
        call strings
        test eax, eax
        je objtool_LBB17_32
        mov r9d, r14d
        shl r14d, 6
        cmp dword[output_format], 1
        lea rcx, [r14 + r12 + 32]
        sete al
        cmp word[rbp - 104], 1
        setne bl
        or bl, al
        push 1
        pop r14
        xor eax, eax
        mov qword[rbp - 128], rax
        lea r15, [sections+120]
        lea r13, [names]
        mov dword[rbp - 96], 0
        xor r10d, r10d
        xor r8d, r8d
        mov r11, qword[rbp - 56]
        lea rsi, [payload]
        mov qword[rbp - 64], rcx
objtool_LBB17_186:
        cmp r14, r11
        jae objtool_LBB17_269
        mov edi, dword[r15 - 56]
        cmp qword[rcx], rdi
        jbe objtool_LBB17_224
        add rdi, qword[rsi + 8*r9]
        mov qword[r13 + 8*r14], rdi
        test bl, bl
        jne objtool_LBB17_216
        mov r12, qword[r15 - 48]
        test r12b, 16
        je objtool_LBB17_192
        mov rcx, qword[r15]
        test rcx, rcx
        je objtool_LBB17_224
        mov rax, qword[r15 - 24]
        xor edx, edx
        div rcx
        test rdx, rdx
        mov rcx, qword[rbp - 64]
        jne objtool_LBB17_224
objtool_LBB17_192:
        mov eax, dword[r15 - 52]
        cmp eax, 17
        ja objtool_LBB17_203
        mov edx, 131464
        bt edx, eax
        jb objtool_LBB17_215
        mov edx, 114688
        bt edx, eax
        jae objtool_LBB17_197
        test byte[r15 - 24], 7
        lea r12, [sections]
        jne objtool_LBB17_224
        test qword[r15], -9
        je objtool_LBB17_216
        jmp objtool_LBB17_224
objtool_LBB17_197:
        cmp eax, 4
        jne objtool_LBB17_203
        mov eax, dword[r15 - 12]
        test eax, eax
        je objtool_LBB17_224
        cmp eax, r11d
        lea r12, [sections]
        jae objtool_LBB17_224
        cmp qword[r15], 24
        jne objtool_LBB17_224
        mov rax, qword[r15 - 24]
        xor edx, edx
        push 24
        pop rcx
        div rcx
        test rdx, rdx
        jne objtool_LBB17_224
        test byte[r15 - 32], 7
        mov rcx, qword[rbp - 64]
        je objtool_LBB17_216
        jmp objtool_LBB17_224
objtool_LBB17_203:
        cmp eax, 1
        je objtool_LBB17_215
        cmp eax, 1879048193
        je objtool_LBB17_217
        cmp eax, 1879002115
        je objtool_LBB17_221
        cmp eax, 2
        jne objtool_LBB17_224
        test r8w, r8w
        lea r12, [sections]
        jne objtool_LBB17_224
        mov r13, r9
        mov edi, dword[r15 - 16]
        mov dword[rbp - 96], edi
        call strings
        test eax, eax
        je objtool_LBB17_224
        mov rax, qword[r15 - 24]
        test rax, rax
        mov r11, qword[rbp - 56]
        lea rsi, [payload]
        je objtool_LBB17_224
        mov r9, r13
        xor edx, edx
        push 24
        pop rcx
        div rcx
        mov qword[rbp - 128], rax
        test rdx, rdx
        lea r13, [names]
        jne objtool_LBB17_224
        cmp qword[r15], 24
        mov rcx, qword[rbp - 64]
        jne objtool_LBB17_224
        mov eax, dword[r15 - 12]
        cmp qword[rbp - 128], rax
        jb objtool_LBB17_224
        test byte[r15 - 32], 7
        jne objtool_LBB17_224
        mov word[symtab], r14w
        mov eax, dword[rbp - 96]
        mov word[strtab], ax
        mov rax, qword[rbp - 128]
        mov r10d, eax
        mov r8d, r14d
        jmp objtool_LBB17_216
objtool_LBB17_215:
        lea r12, [sections]
objtool_LBB17_216:
        inc r14
        add r15, 64
        jmp objtool_LBB17_186
objtool_LBB17_217:
        mov qword[rbp - 136], r9
        mov r13, r8
        mov dword[rbp - 120], r10d
        lea rsi, [objtool_L_str_130]
        call same
        test eax, eax
        je objtool_LBB17_224
        cmp dword[r15 - 16], 0
        mov r10d, dword[rbp - 120]
        mov r11, qword[rbp - 56]
        lea rsi, [payload]
        mov r9, qword[rbp - 136]
        mov rcx, qword[rbp - 64]
        jne objtool_LBB17_224
        mov r8, r13
        test r12b, 5
        lea r13, [names]
        jne objtool_LBB17_224
        cmp dword[r15 - 12], 0
        lea r12, [sections]
        je objtool_LBB17_216
        jmp objtool_LBB17_224
objtool_LBB17_221:
        mov qword[rbp - 136], r9
        mov r13, r8
        mov dword[rbp - 120], r10d
        lea rsi, [objtool_L_str_131]
        call same
        test eax, eax
        je objtool_LBB17_224
        cmp dword[r15 - 12], 0
        mov r10d, dword[rbp - 120]
        mov r11, qword[rbp - 56]
        lea rsi, [payload]
        mov r9, qword[rbp - 136]
        mov rcx, qword[rbp - 64]
        jne objtool_LBB17_224
        mov r8, r13
        and r12d, 7
        or r12, qword[r15]
        lea r12, [sections]
        lea r13, [names]
        je objtool_LBB17_216
        jmp objtool_LBB17_224
objtool_LBB17_225:
        cmp eax, 2
        jne objtool_LBB17_231
        lea rbx, [objtool_L_str_116]
        jmp objtool_LBB17_32
objtool_LBB17_227:
        lea rbx, [objtool_L_str_115]
        jmp objtool_LBB17_32
objtool_LBB17_228:
        mov rcx, qword[required]
        mov edx, dword[rbp - 120]
        xor eax, eax
objtool_LBB17_229:
        cmp rdx, rax
        je objtool_LBB17_247
        mov byte[rcx + rax], 0
        inc rax
        jmp objtool_LBB17_229
objtool_LBB17_231:
        lea rbx, [objtool_L_str_117]
        cmp word[rbp - 104], 1
        jne objtool_LBB17_32
        mov rax, qword[rbp - 112]
        cmp word[rax + 16], 0
        jne objtool_LBB17_32
        cmp word[rax], -31132
        jne objtool_LBB17_32
        mov r13d, dword[rax + 12]
        cmp r13, 3728270
        ja objtool_LBB17_32
        mov eax, dword[rax + 8]
        test rax, rax
        jne objtool_LBB17_237
        test r13d, r13d
        jne objtool_LBB17_32
objtool_LBB17_237:
        mov ecx, dword[input_size]
        cmp ecx, eax
        jb objtool_LBB17_586
        imul rdx, r13, 18
        mov rsi, rcx
        sub rsi, rax
        cmp rsi, rdx
        jb objtool_LBB17_586
        imul edi, r14d, 40
        add edi, -20
        mov dword[rbp - 56], edi
        mov rdi, qword[rbp - 112]
        add rdi, rax
        mov qword[rbp - 112], rdi
        add rdi, rdx
        mov qword[rbp - 64], rdi
        test rax, rax
        je objtool_LBB17_470
        cmp eax, dword[rbp - 56]
        jb objtool_LBB17_586
        lea edi, [rdx + 4]
        cmp rsi, rdi
        jb objtool_LBB17_586
        mov rsi, qword[rbp - 64]
        mov esi, dword[rsi]
        mov qword[rbp - 80], rsi
        cmp rsi, 4
        jb objtool_LBB17_586
        add edx, eax
        cmp ecx, edx
        jb objtool_LBB17_586
        sub rcx, rdx
        cmp rcx, qword[rbp - 80]
        jb objtool_LBB17_586
        cmp dword[rbp - 80], 4
        jne objtool_LBB17_585
        push 4
        pop rax
        jmp objtool_LBB17_471
objtool_LBB17_247:
        mov qword[rbp - 48], rdx
        mov qword[rbp - 64], rcx
        movzx esi, word[hdr+60]
        mov r12b, byte[all]
        movzx edi, word[hdr+62]
        movzx eax, word[symtab]
        mov qword[rbp - 80], rax
        mov edx, dword[rbp - 96]
        cmp edx, 2
        setne al
        mov ecx, r12d
        xor cl, 1
        or cl, byte[keep]
        movzx r8d, word[strtab]
        and cl, al
        mov word[rbp - 112], si
        movzx r14d, si
        movzx ecx, cl
        xor esi, esi
        push 1
        pop rbx
        lea r15, [sections+68]
objtool_LBB17_248:
        cmp rbx, r14
        jae objtool_LBB17_261
        mov eax, dword[r15]
        cmp eax, 4
        je objtool_LBB17_260
        cmp eax, 17
        je objtool_LBB17_260
        cmp eax, 1879002115
        sete al
        test al, r12b
        jne objtool_LBB17_260
        cmp rdi, rbx
        jne objtool_LBB17_254
        mov word[r13 + 2*rdi], 1
        jmp objtool_LBB17_260
objtool_LBB17_254:
        cmp qword[rbp - 80], rbx
        je objtool_LBB17_259
        cmp r8, rbx
        je objtool_LBB17_259
        cmp rbx, qword[rbp - 56]
        jae objtool_LBB17_258
        lea rax, [names]
        mov qword[rbp - 72], rdi
        mov rdi, qword[rax + 8*rbx]
        mov qword[rbp - 104], r8
        mov dword[rbp - 120], ecx
        mov dword[rbp - 160], esi
        call selected
        mov esi, dword[rbp - 160]
        mov ecx, dword[rbp - 120]
        mov r8, qword[rbp - 104]
        mov rdi, qword[rbp - 72]
        mov edx, dword[rbp - 96]
        test eax, eax
        je objtool_LBB17_260
objtool_LBB17_258:
        mov word[r13 + 2*rbx], 1
        push 1
        pop rsi
        jmp objtool_LBB17_260
objtool_LBB17_259:
        mov word[r13 + 2*rbx], cx
objtool_LBB17_260:
        inc rbx
        add r15, 64
        jmp objtool_LBB17_248
objtool_LBB17_261:
        test esi, esi
        sete al
        lea rbx, [objtool_L_str_119]
        test byte[rbp - 152], al
        jne objtool_LBB17_32
        push 1
        pop rbx
        lea r15, [sections+68]
objtool_LBB17_263:
        cmp rbx, r14
        jae objtool_LBB17_271
        cmp edx, 2
        sete al
        cmp dword[r15], 4
        setne cl
        or al, r12b
        or al, cl
        test al, 1
        jne objtool_LBB17_268
        mov eax, dword[r15 + 40]
        cmp word[r13 + 2*rax], 0
        je objtool_LBB17_268
        lea rax, [names]
        mov rsi, qword[rax + 8*rbx]
        push 1
        pop rdi
        call find_rule
        mov edx, dword[rbp - 96]
        test rax, rax
        jne objtool_LBB17_268
        mov word[r13 + 2*rbx], 1
objtool_LBB17_268:
        inc rbx
        add r15, 64
        jmp objtool_LBB17_263
objtool_LBB17_269:
        test bl, bl
        je objtool_LBB17_291
        mov rdx, qword[rbp - 48]
        mov r14, qword[rbp - 104]
        jmp objtool_LBB17_27
objtool_LBB17_271:
        cmp edx, 2
        movzx edx, word[rbp - 112]
        je objtool_LBB17_301
        lea rcx, [payload]
        mov rax, qword[rbp - 80]
        mov rax, qword[rcx + 8*rax]
        mov qword[rbp - 80], rax
        push 1
        pop rbx
objtool_LBB17_273:
        cmp rbx, qword[rbp - 56]
        jae objtool_LBB17_300
        mov r15, rbx
        shl r15, 6
        lea rax, [sections]
        cmp dword[r15 + rax + 4], 17
        jne objtool_LBB17_282
        lea rax, [names]
        mov rdi, qword[rax + 8*rbx]
        call selected
        test eax, eax
        je objtool_LBB17_282
        lea rax, [sections]
        mov esi, dword[r15 + rax + 44]
        imul rax, rsi, 24
        mov rcx, qword[rbp - 80]
        movzx ecx, word[rcx + rax + 6]
        movzx eax, cx
        cmp rbx, rax
        je objtool_LBB17_280
        test cx, cx
        je objtool_LBB17_280
        cmp cx, word[hdr+60]
        jae objtool_LBB17_280
        cmp word[r13 + 2*rax], 0
        je objtool_LBB17_282
objtool_LBB17_280:
        mov rdi, qword[rbp - 80]
        call symbol_name
        mov rdi, rax
        call output_name
        test rax, rax
        je objtool_LBB17_463
        mov r14, rax
        push 4
        pop rdi
        mov rsi, rax
        call find_rule
        test rax, rax
        je objtool_LBB17_283
objtool_LBB17_282:
        inc rbx
        jmp objtool_LBB17_273
objtool_LBB17_283:
        test r12b, 1
        je objtool_LBB17_285
        push 5
        pop rdi
        mov rsi, r14
        call find_rule
        test rax, rax
        je objtool_LBB17_282
objtool_LBB17_285:
        lea rax, [sections]
        add rax, r15
        add rax, 44
        mov rcx, qword[rax - 12]
        push 4
        pop rdx
objtool_LBB17_286:
        mov edx, edx
        cmp rcx, rdx
        jbe objtool_LBB17_282
        lea rsi, [payload]
        mov rsi, qword[rsi + 8*rbx]
        mov esi, dword[rsi + rdx]
        add edx, 4
        cmp word[r13 + 2*rsi], 0
        je objtool_LBB17_286
        mov word[r13 + 2*rbx], 1
        mov eax, dword[rax]
        mov rcx, qword[rbp - 64]
        mov byte[rcx + rax], 1
        jmp objtool_LBB17_282
objtool_LBB17_289:
        lea rbx, [objtool_L_str_137]
        jmp objtool_LBB17_32
objtool_LBB17_290:
        lea rbx, [objtool_L_str_138]
        jmp objtool_LBB17_32
objtool_LBB17_291:
        cmp word[hdr+56], 0
        jne objtool_LBB17_224
        cmp qword[hdr+32], 0
        lea rbx, [objtool_L_str_108]
        jne objtool_LBB17_32
        movzx r15d, r8w
        mov edi, r10d
        movzx eax, word[rbp - 96]
        mov qword[rbp - 64], r8
        test r8w, r8w
        mov qword[rbp - 104], rdi
        je objtool_LBB17_361
        mov rcx, qword[rsi + 8*r15]
        mov edx, eax
        shl edx, 6
        add rdx, r12
        add rdx, 32
        imul rsi, rdi, 24
        add rsi, 24
        xor r8d, r8d
objtool_LBB17_295:
        lea rdi, [r8 + 24]
        cmp rsi, rdi
        je objtool_LBB17_362
        mov r9d, dword[rcx + r8]
        cmp qword[rdx], r9
        jbe objtool_LBB17_32
        movzx r9d, word[rcx + r8 + 6]
        mov r8, rdi
        cmp r9w, word[rbp - 48]
        jb objtool_LBB17_295
        add r9d, 13
        mov r8, rdi
        cmp r9w, -2
        jae objtool_LBB17_295
        jmp objtool_LBB17_32
objtool_LBB17_299:
        lea rbx, [objtool_L_str_133]
        jmp objtool_LBB17_32
objtool_LBB17_300:
        movzx edx, word[hdr+60]
        movzx r14d, dx
objtool_LBB17_301:
        push 1
        pop rax
        lea rbx, [objtool_L_str_119]
        push 1
        pop rdi
objtool_LBB17_302:
        cmp rax, r14
        jae objtool_LBB17_306
        cmp word[r13 + 2*rax], 0
        je objtool_LBB17_305
        lea rcx, [rax + rax]
        mov word[rcx + r13], di
        lea ecx, [rdi + 1]
        mov edi, ecx
objtool_LBB17_305:
        inc rax
        jmp objtool_LBB17_302
objtool_LBB17_306:
        xor byte[rbp - 136], 1
        push 1
        pop r10
        lea r15, [new_sections]
        lea r9, [payload]
        mov qword[rbp - 152], rdi
objtool_LBB17_307:
        movzx eax, dx
        cmp r10, rax
        jae objtool_LBB17_353
        movzx esi, word[r13 + 2*r10]
        test rsi, rsi
        je objtool_LBB17_350
        mov ecx, esi
        shl ecx, 6
        mov rax, r10
        shl rax, 6
        lea rdx, [sections]
        movaps xmm0, dqword[rax + rdx]
        movaps xmm1, dqword[rax + rdx + 16]
        movaps xmm2, dqword[rax + rdx + 32]
        movaps xmm3, dqword[rax + rdx + 48]
        movaps dqword[rcx + r15 + 32], xmm2
        movaps dqword[rcx + r15 + 48], xmm3
        movaps dqword[rcx + r15 + 16], xmm1
        movaps dqword[rcx + r15], xmm0
        mov edx, dword[rcx + r15 + 40]
        test rdx, rdx
        je objtool_LBB17_311
        add rcx, r15
        add rcx, 40
        movzx edx, word[r13 + 2*rdx]
        mov dword[rcx], edx
        test edx, edx
        je objtool_LBB17_32
objtool_LBB17_311:
        mov edx, esi
        shl edx, 6
        mov ecx, dword[rdx + r15 + 4]
        cmp ecx, 4
        mov qword[rbp - 112], r10
        mov qword[rbp - 104], rsi
        mov qword[rbp - 120], rdx
        je objtool_LBB17_318
        cmp ecx, 17
        jne objtool_LBB17_327
        mov rcx, qword[rbp - 104]
        shl ecx, 6
        add rcx, r15
        add rcx, 32
        mov qword[rcx], 4
        lea rdx, [sections]
        mov rax, qword[rax + rdx + 32]
        push 4
        pop rdx
        push 4
        pop rsi
objtool_LBB17_314:
        mov esi, esi
        cmp rax, rsi
        jbe objtool_LBB17_327
        mov rdi, qword[r9 + 8*r10]
        mov edi, dword[rdi + rsi]
        lea r8, [new_index]
        cmp word[r8 + 2*rdi], 0
        je objtool_LBB17_317
        add rdx, 4
        mov qword[rcx], rdx
objtool_LBB17_317:
        add esi, 4
        jmp objtool_LBB17_314
objtool_LBB17_318:
        mov eax, esi
        shl eax, 6
        lea rdx, [rax + r15]
        add rdx, 32
        mov esi, dword[rdx + 12]
        mov rax, rsi
        shl rax, 6
        lea rcx, [sections]
        mov rax, qword[rax + rcx + 32]
        mov qword[rbp - 72], rax
        movzx eax, word[r13 + 2*rsi]
        mov qword[rbp - 80], rdx
        mov dword[rdx + 12], eax
        mov r8, qword[r9 + 8*r10]
        xor r12d, r12d
        mov qword[rbp - 96], r8
objtool_LBB17_319:
        mov r12d, r12d
        mov rax, qword[rbp - 80]
        mov rax, qword[rax]
        xor edx, edx
        push 24
        pop rcx
        div rcx
        cmp rax, r12
        jbe objtool_LBB17_327
        imul rax, r12, 24
        mov rdi, qword[r8 + rax + 8]
        mov r14, rdi
        shr r14, 32
        cmp r14, qword[rbp - 48]
        jae objtool_LBB17_32
        mov rax, qword[r8 + rax]
        mov rbx, qword[rbp - 72]
        sub rbx, rax
        jbe objtool_LBB17_463
        lea rcx, [updated]
        cmp byte[rsi + rcx], 0
        je objtool_LBB17_326
        lea rcx, [prior_size]
        mov r15, qword[rcx + 8*rsi]
        sub r15, rax
        jbe objtool_LBB17_463
        mov r13, rsi
        call reloc_width
        mov eax, eax
        cmp rbx, rax
        jb objtool_LBB17_463
        cmp r15, rax
        lea r15, [new_sections]
        mov r10, qword[rbp - 112]
        mov rsi, r13
        mov r8, qword[rbp - 96]
        jb objtool_LBB17_463
objtool_LBB17_326:
        mov rax, qword[rbp - 64]
        mov byte[rax + r14], 1
        inc r12d
        lea rbx, [objtool_L_str_119]
        jmp objtool_LBB17_319
objtool_LBB17_327:
        lea rax, [names]
        mov r12, qword[rax + 8*r10]
        cmp r10, qword[rbp - 56]
        jae objtool_LBB17_329
        push 2
        pop rdi
        mov rsi, r12
        call find_rule
        mov r14, rax
        jmp objtool_LBB17_330
objtool_LBB17_329:
        xor r14d, r14d
objtool_LBB17_330:
        mov rax, qword[rbp - 120]
        add rax, r15
        add rax, 4
        mov qword[rbp - 80], rax
        push 3
        pop rdi
        mov rsi, r12
        call find_rule
        mov rcx, r14
        or rcx, rax
        lea r13, [new_index]
        mov rdi, qword[rbp - 152]
        lea r9, [payload]
        mov r10, qword[rbp - 112]
        mov r11, qword[rbp - 104]
        je objtool_LBB17_342
        mov rcx, qword[rbp - 80]
        mov ecx, dword[rcx]
        cmp ecx, 1
        je objtool_LBB17_333
        cmp ecx, 8
        jne objtool_LBB17_338
objtool_LBB17_333:
        test r14, r14
        je objtool_LBB17_336
        mov ecx, dword[r14 + 24]
        mov rdx, qword[r14 + 16]
        lea rsi, [names]
        mov qword[rsi + 8*r10], rdx
        test ecx, ecx
        js objtool_LBB17_336
        mov edx, r11d
        shl edx, 6
        mov qword[rdx + r15 + 8], rcx
objtool_LBB17_336:
        test rax, rax
        je objtool_LBB17_342
        movsxd rcx, dword[rax + 24]
        mov edx, r11d
        shl edx, 6
        mov qword[rdx + r15 + 8], rcx
        jmp objtool_LBB17_342
objtool_LBB17_338:
        cmp ecx, 17
        jne objtool_LBB17_32
        test rax, rax
        jne objtool_LBB17_32
        cmp dword[r14 + 24], 0
        jns objtool_LBB17_32
        mov rcx, qword[r14 + 16]
        lea rdx, [names]
        mov qword[rdx + 8*r10], rcx
objtool_LBB17_342:
        lea rcx, [group_of]
        movzx ecx, word[rcx + 2*r10]
        test rcx, rcx
        je objtool_LBB17_344
        xor edx, edx
        cmp word[r13 + 2*rcx], 0
        setne dl
        mov ecx, r11d
        shl ecx, 6
        mov rsi, qword[rcx + r15 + 8]
        mov r8, -513
        and rsi, r8
        shl edx, 9
        or rdx, rsi
        mov qword[rcx + r15 + 8], rdx
objtool_LBB17_344:
        test rax, rax
        setne al
        or al, byte[rbp - 136]
        jne objtool_LBB17_350
        shl r11d, 6
        test byte[r11 + r15 + 8], 2
        je objtool_LBB17_350
        mov rax, qword[rbp - 80]
        mov eax, dword[rax]
        cmp eax, 16
        ja objtool_LBB17_348
        mov ecx, 114690
        bt ecx, eax
        jb objtool_LBB17_349
objtool_LBB17_348:
        cmp eax, 1879048193
        jne objtool_LBB17_350
objtool_LBB17_349:
        mov rax, qword[rbp - 80]
        mov dword[rax], 8
objtool_LBB17_350:
        inc r10
        movzx edx, word[hdr+60]
        jmp objtool_LBB17_307
objtool_LBB17_351:
        lea rbx, [objtool_L_str_136]
        jmp objtool_LBB17_32
objtool_LBB17_352:
        lea rbx, [objtool_L_str_135]
        jmp objtool_LBB17_32
objtool_LBB17_353:
        test edi, edi
        je objtool_LBB17_32
        push 64
        pop rdi
        push 1
        pop r14
        mov rsi, r14
        call reserve
        test eax, eax
        js objtool_LBB17_32
        movzx eax, word[symtab]
        test rax, rax
        mov qword[rbp - 168], rax
        je objtool_LBB17_444
        movzx ecx, word[r13 + 2*rax]
        movzx eax, word[strtab]
        mov word[rbp - 176], ax
        mov qword[rbp - 248], rcx
        test rcx, rcx
        je objtool_LBB17_445
        movzx eax, word[rbp - 176]
        lea rcx, [new_index]
        movzx eax, word[rcx + 2*rax]
        mov qword[rbp - 232], rax
        lea rax, [payload]
        mov rcx, qword[rbp - 168]
        mov rax, qword[rax + 8*rcx]
        mov qword[rbp - 72], rax
        mov rax, qword[sym_index]
        mov qword[rbp - 112], rax
        and dword[rax], 0
        xor eax, eax
        mov rcx, qword[new_symbols]
objtool_LBB17_358:
        cmp rax, 24
        je objtool_LBB17_397
        mov byte[rcx + rax], 0
        inc rax
        jmp objtool_LBB17_358
objtool_LBB17_360:
        lea rbx, [objtool_L_str_134]
        jmp objtool_LBB17_32
objtool_LBB17_361:
        xor ecx, ecx
        mov qword[rbp - 96], rcx
        jmp objtool_LBB17_363
objtool_LBB17_362:
        mov qword[rbp - 96], r15
objtool_LBB17_363:
        mov dword[rbp - 120], r10d
        lea edx, [4*r11]
        push 1
        pop rsi
        push 4
        pop rdi
objtool_LBB17_364:
        cmp rsi, r11
        jae objtool_LBB17_464
        mov r10, rsi
        shl r10, 6
        cmp dword[r10 + r12 + 4], 17
        jne objtool_LBB17_396
        cmp word[rbp - 64], 0
        je objtool_LBB17_32
        cmp dword[r10 + r12 + 40], r15d
        jne objtool_LBB17_32
        mov r11d, dword[r10 + r12 + 44]
        test r11, r11
        je objtool_LBB17_32
        cmp r11d, dword[rbp - 120]
        jae objtool_LBB17_32
        mov r9, qword[r10 + r12 + 32]
        cmp r9, 8
        jb objtool_LBB17_32
        cmp r9, rdx
        ja objtool_LBB17_224
        mov ebx, r9d
        and ebx, 3
        jne objtool_LBB17_224
        cmp qword[r10 + r12 + 56], 4
        jne objtool_LBB17_224
        cmp qword[r10 + r12 + 48], 4
        jne objtool_LBB17_224
        test byte[r10 + r12 + 24], 3
        jne objtool_LBB17_224
        cmp qword[r10 + r12 + 8], 0
        jne objtool_LBB17_224
        mov ecx, edi
        lea rdi, [payload]
        mov r10, qword[rdi + 8*rsi]
        cmp dword[r10], 1
        ja objtool_LBB17_224
        mov r8, r15
        mov rbx, qword[rbp - 96]
        mov r14, qword[rdi + 8*rbx]
        imul r15, r11, 24
        mov bl, byte[r14 + r15 + 4]
        and bl, 15
        cmp bl, 4
        je objtool_LBB17_224
        movzx r11d, word[r14 + r15 + 6]
        cmp r11w, word[rbp - 48]
        jae objtool_LBB17_382
        cmp rsi, r11
        je objtool_LBB17_382
        mov r12d, r11d
        shl r12d, 6
        lea rdi, [sections]
        cmp dword[r12 + rdi + 4], 17
        lea r12, [sections]
        je objtool_LBB17_224
objtool_LBB17_382:
        add r14, r15
        lea rdi, [payload]
        mov r15, qword[rdi + 8*rax]
        mov r14d, dword[r14]
        cmp byte[r15 + r14], 0
        jne objtool_LBB17_387
        cmp bl, 3
        jne objtool_LBB17_224
        test r11w, r11w
        je objtool_LBB17_224
        cmp r11w, word[rbp - 48]
        jae objtool_LBB17_224
        mov r11, qword[r13 + 8*r11]
        cmp byte[r11], 0
        lea r12, [sections]
        je objtool_LBB17_224
objtool_LBB17_387:
        mov edi, ecx
        mov r11d, ecx
        mov r15, r8
        mov ecx, 131084
objtool_LBB17_388:
        mov r11d, r11d
        cmp r9, r11
        lea rbx, [objtool_L_str_108]
        jbe objtool_LBB17_396
        mov ebx, dword[r10 + r11]
        cmp ebx, dword[rbp - 56]
        jae objtool_LBB17_224
        cmp rsi, rbx
        jae objtool_LBB17_224
        lea r14, [group_of]
        cmp word[r14 + 2*rbx], 0
        jne objtool_LBB17_224
        mov r14, rbx
        shl r14, 6
        mov r14d, dword[r14 + r12 + 4]
        cmp r14d, 17
        ja objtool_LBB17_394
        bt ecx, r14d
        jb objtool_LBB17_224
objtool_LBB17_394:
        cmp r14d, 1879002115
        je objtool_LBB17_224
        lea r14, [group_of]
        mov word[r14 + 2*rbx], si
        add r11d, 4
        jmp objtool_LBB17_388
objtool_LBB17_396:
        inc rsi
        mov r11, qword[rbp - 56]
        jmp objtool_LBB17_364
objtool_LBB17_397:
        mov qword[rbp - 240], rcx
        mov eax, dword[used]
        mov rbx, qword[rbp - 232]
        shl ebx, 6
        lea rcx, [new_sections]
        mov qword[rbx + rcx + 24], rax
        lea rdi, [objtool_L_str_125]
        call add_string
        test eax, eax
        js objtool_LBB17_463
        lea rax, [new_sections]
        add rax, rbx
        add rax, 24
        mov qword[rbp - 216], rax
        mov al, byte[all]
        mov byte[rbp - 104], al
        mov al, byte[locals]
        mov byte[rbp - 120], al
        mov al, byte[unused]
        mov byte[rbp - 81], al
        mov al, byte[temporary]
        mov byte[rbp - 141], al
        mov al, byte[debug]
        mov byte[rbp - 140], al
        mov rax, qword[required]
        mov qword[rbp - 136], rax
        mov al, byte[keep_files]
        mov byte[rbp - 160], al
        mov al, byte[keep_global]
        mov byte[rbp - 139], al
        mov al, byte[localize_hidden]
        mov byte[rbp - 138], al
        mov al, byte[weaken_all]
        mov byte[rbp - 137], al
        mov eax, dword[rbp - 128]
        mov qword[rbp - 128], rax
        mov rax, qword[rbp - 72]
        lea rbx, [rax + 30]
        push 1
        pop rax
        mov dword[rbp - 224], eax
        mov r12, r14
objtool_LBB17_399:
        cmp r12, qword[rbp - 128]
        jae objtool_LBB17_570
        mov rdi, qword[rbp - 72]
        mov esi, r12d
        call symbol_name
        mov r14, rax
        mov rdi, rax
        call output_name
        mov qword[rbp - 48], rax
        test rax, rax
        je objtool_LBB17_463
        mov qword[rbp - 64], rbx
        mov r15b, byte[rbx - 2]
        cmp r15b, 16
        setb al
        mov ebx, r15d
        and bl, 15
        and al, byte[rbp - 120]
        or al, byte[rbp - 104]
        test al, 1
        je objtool_LBB17_403
        mov byte[rbp - 96], 1
        jmp objtool_LBB17_415
objtool_LBB17_403:
        mov byte[rbp - 96], 1
        mov r13, r12
        test byte[rbp - 81], 1
        je objtool_LBB17_406
        cmp r15b, 16
        jb objtool_LBB17_411
        mov rax, qword[rbp - 64]
        cmp word[rax], 0
        jne objtool_LBB17_409
        jmp objtool_LBB17_411
objtool_LBB17_406:
        cmp r15b, 16
        setb al
        and al, byte[rbp - 141]
        cmp al, 1
        jne objtool_LBB17_409
        mov rdi, qword[rbp - 48]
        lea rsi, [objtool_L_str_145]
        call starts
        test eax, eax
        jne objtool_LBB17_411
        mov rdi, qword[rbp - 48]
        lea rsi, [objtool_L_str_147]
        call starts
        test eax, eax
        jne objtool_LBB17_411
objtool_LBB17_409:
        test byte[rbp - 140], 1
        mov r12, r13
        je objtool_LBB17_414
        cmp bl, 4
        jne objtool_LBB17_412
objtool_LBB17_411:
        mov r12, r13
        jmp objtool_LBB17_415
objtool_LBB17_412:
        cmp r15b, 15
        mov r12, r13
        ja objtool_LBB17_414
        mov rdi, qword[rbp - 48]
        lea rsi, [objtool_L_str_148]
        call starts
        test eax, eax
        jne objtool_LBB17_415
objtool_LBB17_414:
        push 11
        pop rdi
        mov rsi, qword[rbp - 48]
        call find_rule
        test rax, rax
        setne byte[rbp - 96]
objtool_LBB17_415:
        mov qword[rbp - 80], r12
        mov rax, qword[rbp - 136]
        mov r15b, byte[rax + r12]
        test r15b, r15b
        sete r13b
        push 4
        pop rdi
        mov rsi, qword[rbp - 48]
        call find_rule
        test rax, rax
        setne r12b
        je objtool_LBB17_417
        test r15b, r15b
        jne objtool_LBB17_463
objtool_LBB17_417:
        cmp bl, 4
        sete al
        test byte[rbp - 160], al
        jne objtool_LBB17_419
        push 5
        pop rdi
        mov rsi, qword[rbp - 48]
        call find_rule
        test rax, rax
        je objtool_LBB17_433
objtool_LBB17_419:
        xor eax, eax
objtool_LBB17_420:
        mov rbx, qword[rbp - 64]
        movzx ecx, word[rbx]
        lea edx, [rcx - 65521]
        cmp edx, 2
        jb objtool_LBB17_423
        test ecx, ecx
        je objtool_LBB17_423
        lea rdx, [new_index]
        cmp word[rdx + 2*rcx], 0
        je objtool_LBB17_424
objtool_LBB17_423:
        test eax, eax
        je objtool_LBB17_426
objtool_LBB17_424:
        test r15b, r15b
        jne objtool_LBB17_463
        mov rax, qword[rbp - 112]
        mov r12, qword[rbp - 80]
        and dword[rax + 4*r12], 0
        jmp objtool_LBB17_443
objtool_LBB17_426:
        mov rdi, r14
        call reserve_name
        test eax, eax
        je objtool_LBB17_463
        mov rcx, qword[rbp - 64]
        movzx eax, byte[rcx - 2]
        mov ebx, eax
        shr ebx, 4
        movzx ecx, word[rcx]
        test cx, cx
        je objtool_LBB17_441
        cmp cx, -14
        je objtool_LBB17_441
        mov ecx, eax
        and ecx, 15
        cmp ecx, 4
        je objtool_LBB17_441
        cmp ecx, 3
        je objtool_LBB17_441
        cmp al, 15
        ja objtool_LBB17_434
        push 8
        pop rdi
        mov rsi, qword[rbp - 48]
        call find_rule
        xor r14d, r14d
        test rax, rax
        setne r14b
        jmp objtool_LBB17_442
objtool_LBB17_433:
        and r13b, byte[rbp - 96]
        or r12b, r13b
        movzx eax, r12b
        jmp objtool_LBB17_420
objtool_LBB17_434:
        lea eax, [rbx - 1]
        cmp eax, 1
        ja objtool_LBB17_441
        mov rax, qword[rbp - 64]
        mov r15b, byte[rax - 1]
        push 7
        pop rdi
        mov rsi, qword[rbp - 48]
        call find_rule
        xor r14d, r14d
        test rax, rax
        jne objtool_LBB17_442
        test byte[rbp - 139], 1
        je objtool_LBB17_438
        push 9
        pop rdi
        mov rsi, qword[rbp - 48]
        call find_rule
        test rax, rax
        je objtool_LBB17_442
objtool_LBB17_438:
        and r15b, 3
        dec r15b
        cmp r15b, 2
        setb al
        and al, byte[rbp - 138]
        mov ecx, eax
        or cl, byte[rbp - 137]
        test cl, 1
        je objtool_LBB17_440
        xor al, 1
        movzx r14d, al
        add r14d, r14d
        jmp objtool_LBB17_442
objtool_LBB17_440:
        push 10
        pop rdi
        mov rsi, qword[rbp - 48]
        call find_rule
        push 2
        pop rcx
        mov r14d, ecx
        test rax, rax
        jne objtool_LBB17_442
objtool_LBB17_441:
        mov r14d, ebx
objtool_LBB17_442:
        lea eax, [r14 + 1]
        mov rcx, qword[rbp - 112]
        mov r12, qword[rbp - 80]
        mov dword[rcx + 4*r12], eax
        cmp r14d, 1
        adc dword[rbp - 224], 0
        mov rbx, qword[rbp - 64]
objtool_LBB17_443:
        inc r12
        add rbx, 24
        jmp objtool_LBB17_399
objtool_LBB17_444:
        movzx eax, word[strtab]
        mov word[rbp - 176], ax
objtool_LBB17_445:
        movzx eax, word[hdr+62]
        lea r14, [new_index]
        movzx ebx, word[r14 + 2*rax]
        cmp ax, word[rbp - 176]
        jne objtool_LBB17_447
        mov rax, qword[rbp - 168]
        cmp word[r14 + 2*rax], 0
        jne objtool_LBB17_448
objtool_LBB17_447:
        mov eax, dword[used]
        mov ecx, ebx
        shl ecx, 6
        lea rdx, [new_sections]
        mov qword[rcx + rdx + 24], rax
        lea rdi, [objtool_L_str_125]
        call add_string
        test eax, eax
        js objtool_LBB17_463
objtool_LBB17_448:
        mov qword[rbp - 80], rbx
        mov eax, ebx
        shl eax, 6
        lea rcx, [new_sections]
        add rax, rcx
        add rax, 24
        mov qword[rbp - 48], rax
        push 1
        pop r12
objtool_LBB17_449:
        movzx eax, word[hdr+60]
        cmp r12, rax
        jae objtool_LBB17_513
        movzx ebx, word[r14 + 2*r12]
        test rbx, rbx
        je objtool_LBB17_459
        mov r13, r12
        shl r13, 6
        lea rax, [sections]
        cmp dword[r13 + rax + 4], 4
        jne objtool_LBB17_455
        movzx eax, word[hdr+62]
        lea rdx, [sections]
        mov ecx, dword[r13 + rdx + 44]
        shl rcx, 6
        mov esi, dword[rcx + rdx]
        lea rcx, [payload]
        add rsi, qword[rcx + 8*rax]
        push 2
        pop rdi
        call find_rule
        test rax, rax
        je objtool_LBB17_455
        push 5
        pop rdi
        push 1
        pop rsi
        call reserve
        mov dword[rbp - 64], eax
        test eax, eax
        js objtool_LBB17_463
        lea rax, [sections]
        lea r14, [rax + r13]
        add r14, 44
        mov edi, dword[rbp - 64]
        add rdi, qword[result_bytes]
        lea rsi, [objtool_L_str_146]
        push 5
        pop rdx
        call memcpy
        mov eax, dword[r14]
        lea rcx, [names]
        mov rdi, qword[rcx + 8*rax]
        call add_string
        jmp objtool_LBB17_456
objtool_LBB17_455:
        lea rax, [names]
        mov rdi, qword[rax + 8*r12]
        call add_string
        mov dword[rbp - 64], eax
objtool_LBB17_456:
        test eax, eax
        js objtool_LBB17_463
        cmp r12, qword[rbp - 56]
        jae objtool_LBB17_460
objtool_LBB17_458:
        mov rax, qword[rbp - 48]
        mov ecx, dword[rbp - 64]
        sub ecx, dword[rax]
        shl ebx, 6
        lea rax, [new_sections]
        mov dword[rbx + rax], ecx
        lea r14, [new_index]
objtool_LBB17_459:
        inc r12
        jmp objtool_LBB17_449
objtool_LBB17_460:
        mov r13, qword[result_bytes]
        xor r15d, r15d
        lea r14, [new_sections+64]
objtool_LBB17_461:
        inc r15
        cmp r15, rbx
        jae objtool_LBB17_458
        lea rax, [names]
        mov rdi, qword[rax + 8*r12]
        mov rax, qword[rbp - 48]
        mov rax, qword[rax]
        add rax, r13
        mov esi, dword[r14]
        add r14, 64
        add rsi, rax
        call same
        test eax, eax
        je objtool_LBB17_461
objtool_LBB17_463:
        lea rbx, [objtool_L_str_119]
        jmp objtool_LBB17_32
objtool_LBB17_464:
        mov r13, r15
        push 1
        pop rax
        lea rcx, [sections+68]
        mov r8, qword[rbp - 56]
objtool_LBB17_465:
        cmp rax, r8
        jae objtool_LBB17_547
        lea rdx, [group_of]
        movzx edx, word[rdx + 2*rax]
        test dx, dx
        setne sil
        test byte[rcx + 5], 2
        sete dil
        cmp sil, dil
        je objtool_LBB17_224
        cmp dword[rcx], 4
        jne objtool_LBB17_469
        mov esi, dword[rcx + 40]
        lea rdi, [group_of]
        cmp dx, word[rdi + 2*rsi]
        jne objtool_LBB17_224
objtool_LBB17_469:
        inc rax
        add rcx, 64
        jmp objtool_LBB17_465
objtool_LBB17_470:
        xor eax, eax
objtool_LBB17_471:
        mov qword[rbp - 80], rax
objtool_LBB17_472:
        mov rax, qword[required]
        xor ecx, ecx
objtool_LBB17_473:
        cmp r13, rcx
        je objtool_LBB17_475
        mov byte[rax + rcx], 0
        inc rcx
        jmp objtool_LBB17_473
objtool_LBB17_475:
        mov rax, qword[sym_index]
        lea rcx, [4*r13]
        xor edx, edx
objtool_LBB17_476:
        cmp rcx, rdx
        je objtool_LBB17_478
        mov byte[rax + rdx], -1
        inc rdx
        jmp objtool_LBB17_476
objtool_LBB17_478:
        movzx r12d, word[hdr+60]
        xor ebx, ebx
        push 1
        pop r14
objtool_LBB17_479:
        cmp r14, r12
        jae objtool_LBB17_487
        lea rax, [names]
        mov r15, qword[rax + 8*r14]
        mov rdi, r15
        call selected
        test eax, eax
        je objtool_LBB17_486
        push 3
        pop rdi
        mov rsi, r15
        call find_rule
        test rax, rax
        jne objtool_LBB17_586
        push 2
        pop rdi
        mov rsi, r15
        call find_rule
        test rax, rax
        je objtool_LBB17_485
        cmp dword[rax + 24], 0
        jns objtool_LBB17_586
        lea rcx, [8*r14]
        mov rax, qword[rax + 16]
        lea rdx, [names]
        mov qword[rcx + rdx], rax
objtool_LBB17_485:
        inc ebx
        lea rax, [new_index]
        mov word[rax + 2*r14], bx
objtool_LBB17_486:
        inc r14
        jmp objtool_LBB17_479
objtool_LBB17_487:
        test ebx, ebx
        je objtool_LBB17_586
        imul edi, ebx, 40
        add edi, 20
        push 1
        pop rsi
        mov qword[rbp - 120], rdi
        mov qword[rbp - 48], rsi
        call reserve
        test eax, eax
        js objtool_LBB17_586
        mov r14, qword[result_bytes]
        mov rsi, qword[source_bytes]
        push 20
        pop rdx
        mov rdi, r14
        call memcpy
        mov qword[rbp - 128], r14
        mov word[r14 + 2], bx
objtool_LBB17_490:
        movzx eax, word[hdr+60]
        cmp qword[rbp - 48], rax
        jae objtool_LBB17_588
        lea rax, [new_index]
        mov rcx, qword[rbp - 48]
        movzx ebx, word[rax + 2*rcx]
        test rbx, rbx
        je objtool_LBB17_512
        mov r14, qword[source_bytes]
        imul r12, qword[rbp - 48], 40
        cmp word[r14 + r12 + 14], 0
        jne objtool_LBB17_586
        lea r15, [r14 + r12]
        add r15, -20
        mov eax, dword[r15 + 36]
        mov qword[rbp - 72], rax
        mov esi, dword[input_size]
        mov rdi, r14
        mov rdx, r15
        mov ecx, dword[rbp - 56]
        lea r8, [rbp - 180]
        lea r9, [rbp - 208]
        call relocation_table
        test eax, eax
        je objtool_LBB17_586
        lea rax, [r14 + r12]
        add rax, 20
        mov qword[rbp - 96], rax
        imul rax, rbx, 40
        mov rcx, qword[rbp - 128]
        lea rbx, [rcx + rax]
        add rbx, 20
        lea rdi, [rcx + rax - 20]
        mov rsi, r15
        push 40
        pop rdx
        call memcpy
        xor eax, eax
objtool_LBB17_495:
        cmp rax, 16
        je objtool_LBB17_497
        mov byte[rbx + rax - 20], 0
        inc rax
        jmp objtool_LBB17_495
objtool_LBB17_497:
        cmp byte[rbp - 72], 0
        js objtool_LBB17_502
        mov r14, qword[rbp - 48]
        shl r14, 6
        lea rax, [sections]
        mov rdi, qword[r14 + rax + 32]
        test rdi, rdi
        je objtool_LBB17_502
        mov eax, dword[rbp - 56]
        mov rcx, qword[rbp - 96]
        cmp dword[rcx - 20], eax
        jb objtool_LBB17_586
        push 4
        pop rsi
        call reserve
        test eax, eax
        js objtool_LBB17_586
        lea rcx, [sections]
        add rcx, r14
        add rcx, 32
        mov dword[rbx - 20], eax
        mov rdx, qword[result_bytes]
        mov edi, eax
        mov qword[rbp - 128], rdx
        add rdi, rdx
        mov rax, qword[rbp - 48]
        lea rdx, [payload]
        mov rsi, qword[rdx + 8*rax]
        mov rdx, qword[rcx]
        call memcpy
objtool_LBB17_502:
        cmp byte[all], 0
        jne objtool_LBB17_511
        mov eax, dword[rbp - 208]
        mov qword[rbp - 104], rax
        test eax, eax
        je objtool_LBB17_511
        cmp byte[rbp - 72], 0
        js objtool_LBB17_586
        mov rax, qword[rbp - 72]
        shr eax, 24
        and eax, 1
        mov qword[rbp - 72], rax
        mov rcx, qword[rbp - 104]
        lea r12d, [rcx + rax]
        imul rdi, r12, 10
        push 2
        pop rsi
        call reserve
        test eax, eax
        js objtool_LBB17_586
        mov r15d, eax
        mov rax, qword[result_bytes]
        mov edi, r15d
        mov qword[rbp - 128], rax
        add rdi, rax
        mov r14d, dword[rbp - 180]
        add r14, qword[source_bytes]
        imul rax, qword[rbp - 72], 10
        mov rsi, r14
        sub rsi, rax
        imul edx, r12d, 10
        call memcpy
        mov dword[rbx - 16], r15d
        mov rax, qword[rbp - 96]
        movzx eax, word[rax - 8]
        mov word[rbx - 8], ax
        mov rax, qword[rbp - 48]
        shl rax, 6
        lea rcx, [sections]
        add rax, rcx
        add rax, 32
        mov rcx, qword[required]
        imul rdx, qword[rbp - 104], 10
        xor esi, esi
objtool_LBB17_507:
        cmp rdx, rsi
        je objtool_LBB17_512
        mov r8d, esi
        and r8d, -2
        mov edi, dword[r14 + r8 + 4]
        cmp edi, r13d
        jae objtool_LBB17_586
        mov r8d, dword[r14 + r8]
        cmp qword[rax], r8
        jbe objtool_LBB17_586
        mov byte[rcx + rdi], 1
        add rsi, 10
        jmp objtool_LBB17_507
objtool_LBB17_511:
        mov rcx, qword[rbp - 72]
        mov byte[rbx - 4], cl
        mov byte[rbx - 3], ch
        mov eax, ecx
        shr eax, 16
        mov byte[rbx - 2], al
        shr ecx, 24
        and cl, -2
        mov byte[rbx - 1], cl
objtool_LBB17_512:
        inc qword[rbp - 48]
        jmp objtool_LBB17_490
objtool_LBB17_513:
        mov ecx, dword[used]
        mov rdx, qword[rbp - 48]
        sub rcx, qword[rdx]
        mov rsi, qword[rbp - 80]
        shl esi, 6
        lea rdx, [new_sections]
        mov qword[rsi + rdx + 32], rcx
        push 1
        pop rcx
        mov qword[rbp - 48], rcx
objtool_LBB17_514:
        movzx eax, ax
        cmp qword[rbp - 48], rax
        jae objtool_LBB17_583
        lea rax, [new_index]
        mov rcx, qword[rbp - 48]
        movzx r13d, word[rax + 2*rcx]
        test r13, r13
        je objtool_LBB17_545
        movzx eax, word[strtab]
        cmp qword[rbp - 48], rax
        je objtool_LBB17_545
        movzx eax, word[hdr+62]
        cmp qword[rbp - 48], rax
        je objtool_LBB17_545
        mov ebx, r13d
        shl ebx, 6
        lea rax, [new_sections]
        mov eax, dword[rbx + rax + 4]
        cmp eax, 8
        je objtool_LBB17_521
        mov edi, 0
        cmp eax, 1879002115
        je objtool_LBB17_522
        mov eax, r13d
        shl eax, 6
        lea rcx, [new_sections]
        mov rdi, qword[rax + rcx + 32]
        jmp objtool_LBB17_522
objtool_LBB17_521:
        xor edi, edi
objtool_LBB17_522:
        mov eax, r13d
        shl eax, 6
        lea rcx, [new_sections]
        mov rsi, qword[rax + rcx + 48]
        call reserve
        test eax, eax
        js objtool_LBB17_463
        mov r14d, eax
        lea rdx, [new_sections]
        lea rax, [rbx + rdx]
        add rax, 4
        mov edi, r14d
        mov ecx, r13d
        shl ecx, 6
        mov qword[rcx + rdx + 24], rdi
        mov eax, dword[rax]
        cmp eax, 1879002115
        je objtool_LBB17_530
        cmp eax, 8
        je objtool_LBB17_545
        mov rsi, rdi
        add rsi, qword[result_bytes]
        mov qword[rbp - 56], rsi
        cmp eax, 17
        je objtool_LBB17_537
        cmp eax, 4
        jne objtool_LBB17_543
        lea rax, [payload]
        mov rcx, qword[rbp - 48]
        mov rbx, qword[rax + 8*rcx]
        shl r13d, 6
        lea rax, [new_sections]
        lea r14, [rax + r13]
        add r14, 32
        xor r13d, r13d
        mov rax, qword[sym_index]
        mov qword[rbp - 64], rax
        xor eax, eax
        push 24
        pop r12
objtool_LBB17_528:
        mov r15d, eax
        mov rax, qword[r14]
        xor edx, edx
        div r12
        cmp rax, r15
        jbe objtool_LBB17_545
        imul rax, r15, 24
        movups xmm0, dqword[rbx + rax]
        movaps dqword[rbp - 208], xmm0
        mov rax, qword[rbx + rax + 16]
        mov qword[rbp - 192], rax
        mov rax, qword[rbp - 200]
        shr rax, 32
        mov rcx, qword[rbp - 64]
        mov eax, dword[rcx + 4*rax]
        mov dword[rbp - 196], eax
        mov edi, r13d
        add rdi, qword[rbp - 56]
        lea rsi, [rbp - 208]
        push 24
        pop r12
        mov rdx, r12
        call memcpy
        lea eax, [r15 + 1]
        add r13d, 24
        jmp objtool_LBB17_528
objtool_LBB17_530:
        lea rax, [payload]
        mov rcx, qword[rbp - 48]
        mov rax, qword[rax + 8*rcx]
        mov qword[rbp - 208], rax
        shl r13d, 6
        lea rcx, [new_sections]
        lea rbx, [rcx + r13]
        add rbx, 32
        mov r13, qword[rbx]
        add r13, rax
objtool_LBB17_531:
        cmp rax, r13
        jae objtool_LBB17_546
        mov r15, qword[sym_index]
        lea rdi, [rbp - 208]
        mov rsi, r13
        call addrsig_next
        mov eax, eax
        mov r12d, dword[r15 + 4*rax]
objtool_LBB17_533:
        test r12d, r12d
        je objtool_LBB17_536
        push 1
        pop rdi
        mov rsi, rdi
        call reserve
        test eax, eax
        js objtool_LBB17_463
        mov ecx, r12d
        and ecx, 127
        xor edx, edx
        cmp r12d, 127
        seta dl
        shl edx, 7
        or edx, ecx
        mov rcx, qword[result_bytes]
        mov eax, eax
        mov byte[rcx + rax], dl
        shr r12d, 7
        jmp objtool_LBB17_533
objtool_LBB17_536:
        mov rax, qword[rbp - 208]
        jmp objtool_LBB17_531
objtool_LBB17_537:
        mov rax, qword[sym_index]
        mov ecx, r13d
        shl ecx, 6
        lea rsi, [new_sections]
        mov edx, dword[rcx + rsi + 44]
        mov eax, dword[rax + 4*rdx]
        mov dword[rcx + rsi + 44], eax
        test eax, eax
        je objtool_LBB17_463
        lea rax, [payload]
        mov rbx, qword[rbp - 48]
        mov r14, qword[rax + 8*rbx]
        mov rdi, qword[rbp - 56]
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
objtool_LBB17_539:
        mov edx, edx
        mov esi, ecx
        cmp qword[rax], rdx
        jbe objtool_LBB17_544
        mov edi, dword[r14 + rdx]
        lea r8, [new_index]
        movzx ebx, word[r8 + 2*rdi]
        test bx, bx
        je objtool_LBB17_542
        mov rdi, qword[rbp - 56]
        mov byte[rdi + rsi], bl
        mov byte[rdi + rsi + 1], bh
        and word[rdi + rsi + 2], 0
        add ecx, 4
objtool_LBB17_542:
        add edx, 4
        jmp objtool_LBB17_539
objtool_LBB17_543:
        lea rax, [payload]
        mov rcx, qword[rbp - 48]
        mov rsi, qword[rax + 8*rcx]
        shl r13d, 6
        lea rax, [new_sections]
        mov rdx, qword[r13 + rax + 32]
        mov rdi, qword[rbp - 56]
        call memcpy
        jmp objtool_LBB17_545
objtool_LBB17_544:
        shl r13d, 6
        lea rax, [new_sections]
        cmp qword[r13 + rax + 32], rsi
        jne objtool_LBB17_463
objtool_LBB17_545:
        inc qword[rbp - 48]
        movzx eax, word[hdr+60]
        jmp objtool_LBB17_514
objtool_LBB17_546:
        mov eax, dword[used]
        sub eax, r14d
        mov qword[rbx], rax
        jmp objtool_LBB17_545
objtool_LBB17_547:
        push 1
        pop rax
        mov qword[rbp - 96], rax
objtool_LBB17_548:
        mov rax, qword[rbp - 96]
        cmp rax, qword[rbp - 56]
        jae objtool_LBB17_587
        mov rax, qword[rbp - 96]
        shl rax, 6
        lea rcx, [sections]
        mov ecx, dword[rax + rcx + 4]
        cmp ecx, 4
        je objtool_LBB17_557
        cmp ecx, 1879002115
        jne objtool_LBB17_567
        cmp word[rbp - 64], 0
        je objtool_LBB17_224
        lea rcx, [sections]
        cmp dword[rax + rcx + 40], r13d
        jne objtool_LBB17_224
        lea rcx, [payload]
        mov rdx, qword[rbp - 96]
        mov rbx, qword[rcx + 8*rdx]
        mov qword[rbp - 208], rbx
        lea rcx, [sections]
        add rbx, qword[rax + rcx + 32]
objtool_LBB17_554:
        cmp qword[rbp - 208], rbx
        jae objtool_LBB17_567
        lea rdi, [rbp - 208]
        mov rsi, rbx
        call addrsig_next
        test eax, eax
        je objtool_LBB17_224
        cmp eax, dword[rbp - 120]
        jb objtool_LBB17_554
        jmp objtool_LBB17_224
objtool_LBB17_557:
        cmp word[rbp - 64], 0
        je objtool_LBB17_224
        lea rcx, [sections]
        cmp dword[rax + rcx + 40], r13d
        jne objtool_LBB17_224
        lea rdx, [sections]
        mov ecx, dword[rax + rdx + 44]
        shl rcx, 6
        mov edx, dword[rcx + rdx + 4]
        cmp edx, 16
        ja objtool_LBB17_568
        mov esi, 114946
        bt esi, edx
        jae objtool_LBB17_568
objtool_LBB17_561:
        lea rdx, [sections]
        mov rcx, qword[rcx + rdx + 32]
        mov qword[rbp - 152], rcx
        lea rcx, [payload]
        mov rsi, qword[rbp - 96]
        mov r15, qword[rcx + 8*rsi]
        mov rax, qword[rax + rdx + 32]
        xor r14d, r14d
        xor edx, edx
        push 24
        pop rcx
        div rcx
        mov qword[rbp - 136], rax
objtool_LBB17_562:
        mov r14d, r14d
        cmp qword[rbp - 136], r14
        jbe objtool_LBB17_567
        imul r12, r14, 24
        mov rbx, qword[r15 + r12 + 8]
        mov edi, ebx
        call reloc_width
        shr rbx, 32
        cmp rbx, qword[rbp - 104]
        jae objtool_LBB17_224
        mov rcx, qword[rbp - 152]
        sub rcx, qword[r15 + r12]
        jb objtool_LBB17_224
        inc r14d
        cmp eax, 67108864
        ja objtool_LBB17_562
        mov eax, eax
        cmp rcx, rax
        jae objtool_LBB17_562
        jmp objtool_LBB17_224
objtool_LBB17_567:
        inc qword[rbp - 96]
        jmp objtool_LBB17_548
objtool_LBB17_568:
        cmp edx, 1879048193
        je objtool_LBB17_561
objtool_LBB17_224:
        lea rbx, [objtool_L_str_108]
        jmp objtool_LBB17_32
objtool_LBB17_570:
        mov rax, qword[rbp - 72]
        lea r14, [rax + 32]
        push 1
        pop rax
        mov dword[rbp - 64], eax
        push 1
        pop r12
        mov eax, dword[rbp - 224]
        mov dword[rbp - 48], eax
objtool_LBB17_571:
        cmp r12, qword[rbp - 128]
        jae objtool_LBB17_582
        mov rax, qword[rbp - 112]
        mov ebx, dword[rax + 4*r12]
        test ebx, ebx
        je objtool_LBB17_581
        mov r15b, byte[r14 - 4]
        mov al, byte[r14 - 3]
        mov byte[rbp - 80], al
        movzx eax, word[r14 - 2]
        movups xmm0, dqword[r14]
        movaps dqword[rbp - 208], xmm0
        mov r13d, eax
        cmp ax, word[hdr+60]
        jae objtool_LBB17_575
        movzx eax, r13w
        lea rcx, [new_index]
        movzx r13d, word[rcx + 2*rax]
objtool_LBB17_575:
        mov rdi, qword[rbp - 72]
        mov esi, r12d
        call symbol_name
        mov rdi, rax
        call output_name
        test rax, rax
        je objtool_LBB17_463
        cmp byte[rax], 0
        je objtool_LBB17_578
        mov rdi, rax
        call add_string
        jmp objtool_LBB17_579
objtool_LBB17_578:
        mov rax, qword[rbp - 216]
        mov eax, dword[rax]
objtool_LBB17_579:
        test eax, eax
        js objtool_LBB17_463
        dec ebx
        and r15b, 15
        mov ecx, ebx
        shl cl, 4
        or cl, r15b
        mov rdx, qword[rbp - 216]
        sub eax, dword[rdx]
        xor edx, edx
        xor esi, esi
        test ebx, ebx
        setne dl
        sete sil
        mov r9d, dword[rbp - 48]
        mov edi, r9d
        mov r8d, dword[rbp - 64]
        cmove edi, r8d
        add r8d, esi
        mov dword[rbp - 64], r8d
        add r9d, edx
        mov dword[rbp - 48], r9d
        imul rdx, rdi, 24
        mov rsi, qword[rbp - 240]
        mov dword[rsi + rdx], eax
        mov byte[rsi + rdx + 4], cl
        mov al, byte[rbp - 80]
        mov byte[rsi + rdx + 5], al
        mov word[rsi + rdx + 6], r13w
        movaps xmm0, dqword[rbp - 208]
        movups dqword[rsi + rdx + 8], xmm0
        mov rax, qword[rbp - 112]
        mov dword[rax + 4*r12], edi
objtool_LBB17_581:
        inc r12
        add r14, 24
        jmp objtool_LBB17_571
objtool_LBB17_582:
        mov eax, dword[used]
        mov rcx, qword[rbp - 216]
        sub rax, qword[rcx]
        mov rdx, qword[rbp - 232]
        shl edx, 6
        lea rcx, [new_sections]
        mov qword[rdx + rcx + 32], rax
        imul eax, dword[rbp - 48], 24
        mov rdx, qword[rbp - 248]
        shl edx, 6
        mov qword[rdx + rcx + 32], rax
        mov eax, dword[rbp - 224]
        mov dword[rdx + rcx + 44], eax
        lea rax, [payload]
        mov rcx, qword[rbp - 168]
        mov rdx, qword[rbp - 240]
        mov qword[rax + 8*rcx], rdx
        jmp objtool_LBB17_445
objtool_LBB17_583:
        mov rax, qword[rbp - 152]
        shl eax, 6
        movsxd r14, eax
        push 8
        pop rsi
        mov rdi, r14
        call reserve
        test eax, eax
        lea rbx, [objtool_L_str_119]
        js objtool_LBB17_32
        mov r15d, eax
        mov qword[hdr+40], r15
        lea rsi, [hdr]
        movzx eax, word[hdr+62]
        lea rcx, [new_index]
        movzx eax, word[rcx + 2*rax]
        mov word[hdr+62], ax
        mov rax, qword[rbp - 152]
        mov word[hdr+60], ax
        mov rbx, qword[result_bytes]
        push 64
        pop rdx
        mov rdi, rbx
        call memcpy
        add rbx, r15
        lea rsi, [new_sections]
        mov rdi, rbx
        mov rdx, r14
        call memcpy
        jmp objtool_LBB17_118
objtool_LBB17_585:
        mov rax, qword[rbp - 80]
        dec eax
        mov rcx, qword[rbp - 64]
        cmp byte[rcx + rax], 0
        je objtool_LBB17_472
objtool_LBB17_586:
        lea rbx, [objtool_L_str_117]
        jmp objtool_LBB17_32
objtool_LBB17_587:
        mov r14w, 1
        mov rdx, qword[rbp - 48]
        mov r10d, dword[rbp - 120]
        jmp objtool_LBB17_27
objtool_LBB17_588:
        mov al, byte[all]
        mov byte[rbp - 152], al
        mov al, byte[debug]
        mov byte[rbp - 81], al
        mov al, byte[unused]
        mov cl, byte[locals]
        mov byte[rbp - 216], al
        or cl, al
        mov byte[rbp - 240], cl
        mov al, byte[temporary]
        mov byte[rbp - 232], al
        mov rax, qword[required]
        mov qword[rbp - 160], rax
        mov al, byte[keep_files]
        mov byte[rbp - 176], al
        xor eax, eax
        mov qword[rbp - 48], rax
        mov rax, qword[sym_index]
        mov qword[rbp - 224], rax
        xor eax, eax
        mov qword[rbp - 104], rax
objtool_LBB17_589:
        cmp dword[rbp - 48], r13d
        jae objtool_LBB17_627
        mov rcx, qword[rbp - 48]
        mov edx, ecx
        mov rax, rdx
        mov qword[rbp - 96], rdx
        imul r12, rdx, 18
        mov rax, qword[rbp - 112]
        movzx edx, byte[rax + r12 + 17]
        mov eax, r13d
        sub eax, ecx
        mov rcx, rdx
        mov qword[rbp - 128], rdx
        cmp eax, edx
        jbe objtool_LBB17_586
        mov rax, qword[rbp - 112]
        movzx ecx, word[rax + r12 + 12]
        movzx eax, byte[rax + r12 + 16]
        mov dword[rbp - 72], eax
        mov rax, rcx
        mov qword[rbp - 56], rcx
        cmp cx, -3
        ja objtool_LBB17_593
        mov rax, qword[rbp - 56]
        cmp ax, word[hdr+60]
        jae objtool_LBB17_586
objtool_LBB17_593:
        add r12, qword[rbp - 112]
        mov rdi, r12
        mov rsi, qword[rbp - 64]
        mov rdx, qword[rbp - 80]
        lea rcx, [rbp - 208]
        call coff_symbol
        test rax, rax
        je objtool_LBB17_586
        mov r14, rax
        mov rdi, rax
        call output_name
        test rax, rax
        je objtool_LBB17_586
        mov rbx, rax
        mov al, 1
        mov dword[rbp - 136], eax
        test byte[rbp - 152], 1
        jne objtool_LBB17_607
        test byte[rbp - 81], 1
        je objtool_LBB17_599
        cmp dword[rbp - 72], 103
        je objtool_LBB17_607
        cmp word[rbp - 56], -2
        je objtool_LBB17_607
objtool_LBB17_599:
        cmp dword[rbp - 72], 2
        je objtool_LBB17_604
        cmp dword[rbp - 72], 105
        je objtool_LBB17_604
        test byte[rbp - 240], 1
        jne objtool_LBB17_607
        test byte[rbp - 232], 1
        je objtool_LBB17_604
        mov rdi, rbx
        lea rsi, [objtool_L_str_145]
        call starts
        test eax, eax
        jne objtool_LBB17_607
objtool_LBB17_604:
        cmp qword[rbp - 56], 0
        sete al
        and al, byte[rbp - 216]
        cmp al, 1
        jne objtool_LBB17_606
        cmp dword[r12 + 8], 0
        sete al
        mov dword[rbp - 136], eax
        jmp objtool_LBB17_607
objtool_LBB17_606:
        mov dword[rbp - 136], 0
objtool_LBB17_607:
        mov rax, qword[rbp - 160]
        mov rcx, qword[rbp - 96]
        mov r12b, byte[rax + rcx]
        test r12b, r12b
        sete byte[rbp - 168]
        push 4
        pop rdi
        mov rsi, rbx
        call find_rule
        test rax, rax
        setne r15b
        je objtool_LBB17_609
        test r12b, r12b
        jne objtool_LBB17_586
objtool_LBB17_609:
        cmp dword[rbp - 72], 103
        sete al
        test byte[rbp - 176], al
        jne objtool_LBB17_611
        push 5
        pop rdi
        mov rsi, rbx
        call find_rule
        test rax, rax
        je objtool_LBB17_626
objtool_LBB17_611:
        xor eax, eax
objtool_LBB17_612:
        cmp qword[rbp - 56], 0
        je objtool_LBB17_615
        mov rcx, qword[rbp - 56]
        cmp cx, word[hdr+60]
        jae objtool_LBB17_615
        lea rcx, [new_index]
        mov rdx, qword[rbp - 56]
        cmp word[rcx + 2*rdx], 0
        je objtool_LBB17_624
objtool_LBB17_615:
        test eax, eax
        jne objtool_LBB17_624
        mov rdi, r14
        call reserve_name
        test eax, eax
        je objtool_LBB17_586
        cmp dword[rbp - 128], 0
        je objtool_LBB17_623
        cmp byte[rbp - 72], 103
        je objtool_LBB17_623
        cmp qword[rbp - 56], 0
        je objtool_LBB17_586
        cmp byte[rbp - 72], 3
        jne objtool_LBB17_586
        cmp byte[rbp - 128], 1
        jne objtool_LBB17_586
        mov rax, qword[rbp - 56]
        cmp ax, word[hdr+60]
        jae objtool_LBB17_586
objtool_LBB17_623:
        mov rax, qword[rbp - 104]
        mov rcx, qword[rbp - 224]
        mov rdx, qword[rbp - 96]
        mov dword[rcx + 4*rdx], eax
        mov rcx, qword[rbp - 128]
        add eax, ecx
        inc eax
        mov qword[rbp - 104], rax
        jmp objtool_LBB17_625
objtool_LBB17_624:
        test r12b, r12b
        jne objtool_LBB17_586
objtool_LBB17_625:
        mov rax, qword[rbp - 48]
        mov rcx, qword[rbp - 128]
        add eax, ecx
        inc eax
        mov qword[rbp - 48], rax
        jmp objtool_LBB17_589
objtool_LBB17_626:
        mov al, byte[rbp - 168]
        and al, byte[rbp - 136]
        or r15b, al
        movzx eax, r15b
        jmp objtool_LBB17_612
objtool_LBB17_627:
        imul eax, dword[rbp - 104], 18
        mov qword[rbp - 56], rax
        lea edi, [rax + 4]
        push 4
        pop rsi
        call reserve
        test eax, eax
        js objtool_LBB17_586
        mov ebx, eax
        mov rsi, qword[result_bytes]
        mov edx, eax
        mov byte[rsi + 8], dl
        mov byte[rsi + 9], dh
        shr eax, 16
        mov byte[rsi + 10], al
        mov eax, ebx
        shr eax, 24
        mov byte[rsi + 11], al
        mov rcx, qword[rbp - 104]
        mov byte[rsi + 12], cl
        mov byte[rsi + 13], ch
        mov eax, ecx
        shr eax, 16
        mov byte[rsi + 14], al
        mov eax, ecx
        shr eax, 24
        mov r14, rsi
        mov byte[rsi + 15], al
        mov rax, qword[rbp - 56]
        add eax, ebx
        mov qword[rbp - 56], rax
        push 1
        pop r12
objtool_LBB17_629:
        movzx eax, word[hdr+60]
        cmp r12, rax
        jae objtool_LBB17_638
        lea rax, [new_index]
        movzx eax, word[rax + 2*r12]
        test rax, rax
        je objtool_LBB17_637
        imul rax, rax, 40
        lea r15, [r14 + rax]
        add r15, -20
        lea rax, [names]
        mov rsi, qword[rax + 8*r12]
        mov rdi, r15
        mov rdx, qword[rbp - 56]
        push 1
        pop rcx
        call coff_put_name
        test eax, eax
        je objtool_LBB17_586
        mov rdi, qword[result_bytes]
        mov esi, dword[used]
        mov r14, rdi
        mov rdx, r15
        mov rcx, qword[rbp - 120]
        lea r8, [rbp - 208]
        lea r9, [rbp - 180]
        call relocation_table
        test eax, eax
        je objtool_LBB17_586
        mov edx, dword[rbp - 180]
        mov eax, dword[rbp - 208]
        mov rcx, r14
        add rax, r14
        mov rcx, qword[sym_index]
        imul rdx, rdx, 10
        xor esi, esi
objtool_LBB17_634:
        cmp rdx, rsi
        je objtool_LBB17_637
        mov edi, esi
        and edi, -2
        mov r8d, dword[rax + rdi + 4]
        mov r8d, dword[rcx + 4*r8]
        cmp r8d, dword[rbp - 104]
        jae objtool_LBB17_586
        mov dword[rax + rdi + 4], r8d
        add rsi, 10
        jmp objtool_LBB17_634
objtool_LBB17_637:
        inc r12
        jmp objtool_LBB17_629
objtool_LBB17_638:
        mov eax, ebx
        mov qword[rbp - 72], rax
        xor r15d, r15d
objtool_LBB17_639:
        cmp r15d, r13d
        jae objtool_LBB17_652
        mov eax, r15d
        imul rcx, rax, 18
        mov rdx, qword[rbp - 112]
        movzx edx, byte[rdx + rcx + 17]
        mov qword[rbp - 48], rdx
        mov rdx, qword[sym_index]
        mov eax, dword[rdx + 4*rax]
        cmp eax, dword[rbp - 104]
        jae objtool_LBB17_651
        mov rdx, qword[rbp - 112]
        lea r14, [rdx + rcx]
        movzx r12d, word[rdx + rcx + 12]
        mov rcx, qword[result_bytes]
        add rcx, qword[rbp - 72]
        imul ebx, eax, 18
        add rbx, rcx
        imul rdx, qword[rbp - 48], 18
        add rdx, 18
        mov rdi, rbx
        mov rsi, r14
        call memcpy
        mov rdi, r14
        mov rsi, qword[rbp - 64]
        mov rdx, qword[rbp - 80]
        lea rcx, [rbp - 208]
        call coff_symbol
        mov rdi, rax
        call output_name
        test rax, rax
        je objtool_LBB17_586
        mov rdi, rbx
        mov rsi, rax
        mov rdx, qword[rbp - 56]
        xor ecx, ecx
        call coff_put_name
        test eax, eax
        je objtool_LBB17_586
        test r12, r12
        je objtool_LBB17_651
        cmp r12w, word[hdr+60]
        jae objtool_LBB17_651
        lea rax, [new_index]
        movzx eax, word[rax + 2*r12]
        mov word[rbx + 12], ax
        cmp dword[rbp - 48], 0
        je objtool_LBB17_651
        cmp byte[r14 + 16], 3
        jne objtool_LBB17_651
        mov rax, qword[result_bytes]
        lea rcx, [new_index]
        movzx ecx, word[rcx + 2*r12]
        imul rcx, rcx, 40
        movzx eax, word[rax + rcx + 12]
        mov word[rbx + 22], ax
        cmp byte[rbx + 32], 5
        jne objtool_LBB17_651
        movzx eax, word[rbx + 30]
        cmp ax, word[hdr+60]
        jae objtool_LBB17_586
        lea rcx, [new_index]
        movzx eax, word[rcx + 2*rax]
        test ax, ax
        je objtool_LBB17_586
        mov word[rbx + 30], ax
objtool_LBB17_651:
        mov rax, qword[rbp - 48]
        add r15d, eax
        inc r15d
        jmp objtool_LBB17_639
objtool_LBB17_652:
        mov rax, qword[result_bytes]
        mov rsi, qword[rbp - 56]
        mov ecx, esi
        mov edx, dword[used]
        sub edx, esi
        mov dword[rax + rcx], edx
        jmp objtool_LBB17_118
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
        pop rax
        jmp objtool_LBB19_3
objtool_LBB19_2:
        mov rcx, rax
        mov rdx, qword[rbp - 56]
        and edx, 17
        xor eax, eax
        or rcx, rdx
        sete al
objtool_LBB19_3:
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
        je objtool_LBB20_6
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
        xor r15d, r15d
        cmp al, 47
        je objtool_LBB20_12
objtool_LBB20_6:
        cmp byte[obj_cwd], 0
        jne objtool_LBB20_8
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
objtool_LBB20_8:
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
objtool_LBB20_9:
        sub rax, 1
        jb objtool_LBB20_10
        dec r15d
        cmp byte[rbx + r12 - 1], 47
        mov r12, rax
        je objtool_LBB20_9
        jmp objtool_LBB20_12
objtool_LBB20_10:
        xor r15d, r15d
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
        cmp eax, r15d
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
bsd_check_map:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 40
        mov r12d, dword[archive+16]
        mov r14d, dword[archive+28]
        lea r15d, [r14 + r14]
        xor r13d, r13d
        sub r12d, r15d
        jb objtool_LBB27_18
        mov ebx, edi
        mov rdi, qword[archive]
        mov qword[rbp - 64], rdi
        mov esi, r14d
        mov edx, ebx
        call ar_read
        sub r12d, eax
        jb objtool_LBB27_18
        mov ecx, eax
        xor r13d, r13d
        xor edx, edx
        div r15d
        test edx, edx
        je objtool_LBB27_3
objtool_LBB27_18:
        mov eax, r13d
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
objtool_LBB27_3:
        mov rax, qword[rbp - 64]
        add rax, r14
        mov dword[rbp - 44], ecx
        mov ecx, ecx
        mov qword[rbp - 80], rax
        mov qword[rbp - 56], rcx
        lea rdi, [rax + rcx]
        mov esi, r14d
        mov edx, ebx
        call ar_read
        mov esi, eax
        mov eax, r12d
        sub eax, esi
        jb objtool_LBB27_18
        cmp eax, 7
        ja objtool_LBB27_18
        mov eax, r15d
        mov rcx, qword[rbp - 64]
        add rcx, rax
        mov qword[rbp - 64], rcx
        mov rdx, qword[rbp - 56]
        add rdx, rcx
        test esi, esi
        je objtool_LBB27_7
        lea eax, [rsi - 1]
        cmp byte[rdx + rax], 0
        jne objtool_LBB27_18
objtool_LBB27_7:
        mov eax, esi
        mov ecx, r12d
objtool_LBB27_8:
        cmp rax, rcx
        jae objtool_LBB27_9
        cmp byte[rdx + rax], 0
        lea rax, [rax + 1]
        je objtool_LBB27_8
        jmp objtool_LBB27_18
objtool_LBB27_9:
        mov qword[rbp - 72], rsi
        mov qword[rbp - 56], rdx
        xor ecx, ecx
objtool_LBB27_10:
        mov r12d, ecx
        cmp ecx, dword[rbp - 44]
        jae objtool_LBB27_16
        mov r13d, r12d
        mov rax, qword[rbp - 80]
        lea rdi, [rax + r13]
        mov esi, r14d
        mov edx, ebx
        call ar_read
        cmp eax, dword[rbp - 72]
        jae objtool_LBB27_16
        mov ecx, eax
        mov rdx, qword[rbp - 56]
        cmp byte[rdx + rcx], 0
        je objtool_LBB27_16
        test eax, eax
        je objtool_LBB27_15
        dec eax
        mov rcx, qword[rbp - 56]
        cmp byte[rcx + rax], 0
        jne objtool_LBB27_16
objtool_LBB27_15:
        add r13, qword[rbp - 64]
        mov rdi, r13
        mov esi, r14d
        mov edx, ebx
        call ar_read
        mov edi, eax
        call ar_target
        lea ecx, [r12 + r15]
        test eax, eax
        jne objtool_LBB27_10
objtool_LBB27_16:
        xor r13d, r13d
        cmp r12d, dword[rbp - 44]
        setae r13b
        jmp objtool_LBB27_18
ar_read:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov r14d, esi
        mov rbx, rdi
        test edx, edx
        je objtool_LBB28_4
        cmp r14d, 8
        jne objtool_LBB28_7
        cmp dword[rbx + 4], 0
        jne objtool_LBB28_3
objtool_LBB28_7:
        mov eax, dword[rbx]
        jmp objtool_LBB28_8
objtool_LBB28_4:
        cmp r14d, 8
        jne objtool_LBB28_6
        mov rdi, rbx
        call ar_word
        test eax, eax
        je objtool_LBB28_6
objtool_LBB28_3:
        push -1
        pop rax
objtool_LBB28_8:
        pop rbx
        pop r14
        pop rbp
        ret
objtool_LBB28_6:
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
objtool_LBB29_1:
        cmp edx, eax
        jae objtool_LBB29_5
        lea r8d, [rax + rdx]
        shr r8d, 1
        imul r9, r8, 36
        cmp dword[r9 + rcx + 56], edi
        jb objtool_LBB29_3
        mov eax, r8d
        jmp objtool_LBB29_1
objtool_LBB29_3:
        inc r8d
        mov edx, r8d
        jmp objtool_LBB29_1
objtool_LBB29_5:
        xor eax, eax
        cmp edx, esi
        je objtool_LBB29_8
        mov edx, edx
        imul rdx, rdx, 36
        cmp dword[rdx + rcx + 56], edi
        jne objtool_LBB29_8
        mov byte[rdx + rcx + 89], 1
        push 1
        pop rax
objtool_LBB29_8:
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
        je objtool_LBB31_2
        mov rbx, rcx
        push 8
        pop rdx
        mov rdi, rcx
        mov rsi, rax
        call memcpy
        mov byte[rbx + 8], 0
        jmp objtool_LBB31_3
objtool_LBB31_2:
        mov eax, dword[rax + 4]
        add rsi, rax
        xor ecx, ecx
        cmp eax, edx
        cmovae rsi, rcx
        cmp eax, 4
        cmovb rsi, rcx
        mov rbx, rsi
objtool_LBB31_3:
        mov rax, rbx
        add rsp, 8
        pop rbx
        pop rbp
        ret
ar_store:
        push rbp
        mov rbp, rsp
        test edx, edx
        je objtool_LBB32_3
        mov dword[rdi], ecx
        cmp esi, 8
        jne objtool_LBB32_6
        and dword[rdi + 4], 0
        jmp objtool_LBB32_6
objtool_LBB32_3:
        cmp esi, 8
        jne objtool_LBB32_5
        and dword[rdi], 0
objtool_LBB32_5:
        mov eax, esi
        bswap ecx
        mov dword[rdi + rax - 4], ecx
objtool_LBB32_6:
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
        cmp ecx, edi
        jbe objtool_LBB35_6
        mov ecx, edi
        mov rdx, rcx
        shl rdx, 6
        lea rsi, [sections]
        cmp dword[rdx + rsi + 4], 3
        jne objtool_LBB35_6
        mov rdx, qword[rdx + rsi + 32]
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
        test eax, eax
        setne r14b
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
        test eax, eax
        setne al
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
        mov rcx, rax
        shl rcx, 6
        lea rdx, [sections]
        cmp dword[rcx + rdx + 4], 8
        je objtool_LBB39_7
        cmp qword[rcx + rdx + 32], 0
        je objtool_LBB39_7
        cmp byte[only], 0
        jne objtool_LBB39_4
        test byte[rcx + rdx + 8], 2
        je objtool_LBB39_7
objtool_LBB39_4:
        movzx ecx, word[hdr+62]
        cmp ecx, edi
        je objtool_LBB39_7
        movzx ecx, word[symtab]
        cmp ecx, edi
        je objtool_LBB39_7
        movzx ecx, word[strtab]
        cmp ecx, edi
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
        cmp rdx, rdi
        jb objtool_LBB40_7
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
        je objtool_LBB41_13
objtool_LBB41_9:
        xor r10d, r10d
        cmp r11d, ecx
        jb objtool_LBB41_15
        sub esi, r11d
        jb objtool_LBB41_15
        xor r10d, r10d
        push 10
        pop rcx
        mov eax, esi
        xor edx, edx
        div ecx
        cmp ebx, eax
        jbe objtool_LBB41_14
        jmp objtool_LBB41_15
objtool_LBB41_1:
        mov eax, esi
        sub eax, r11d
        setb dl
        xor r10d, r10d
        cmp ebx, 65535
        jne objtool_LBB41_15
        cmp r11d, ecx
        jb objtool_LBB41_15
        test dl, dl
        jne objtool_LBB41_15
        cmp eax, 10
        jb objtool_LBB41_15
        mov ebx, dword[rdi + r11]
        cmp ebx, 65536
        jb objtool_LBB41_15
        cmp dword[rdi + r11 + 4], 0
        jne objtool_LBB41_15
        cmp word[rdi + r11 + 8], 0
        jne objtool_LBB41_15
        dec ebx
        add r11d, 10
        jmp objtool_LBB41_9
objtool_LBB41_13:
        xor ebx, ebx
objtool_LBB41_14:
        mov dword[r8], r11d
        mov dword[r9], ebx
        push 1
        pop r10
objtool_LBB41_15:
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
        pop r8
        push 10
        pop rdi
        mov eax, ecx
objtool_LBB44_9:
        cmp eax, 9
        jbe objtool_LBB44_10
        inc r8d
        xor edx, edx
        div edi
        jmp objtool_LBB44_9
objtool_LBB44_10:
        xor esi, esi
        cmp r8d, 8
        jae objtool_LBB44_16
        mov byte[rbx], 47
        mov r8d, r8d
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
