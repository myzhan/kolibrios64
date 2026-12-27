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
        mov dword[rbp - 172], eax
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
        jb objtool_LBB2_236
        cmp r9, 4094
        jg objtool_LBB2_236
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
        jne objtool_LBB2_236
        cmp r9, rsi
        je objtool_LBB2_236
        mov byte[r9 + rcx], 0
        inc r9
        mov qword[rdx + 8*rbx], r8
        inc rbx
        mov rsi, r9
        jmp objtool_LBB2_2
objtool_LBB2_23:
        test ebx, ebx
        js objtool_LBB2_235
objtool_LBB2_24:
        lea rdx, [paths]
        lea rsi, [files]
        xor r12d, r12d
objtool_LBB2_25:
        cmp r13d, ebx
        jge objtool_LBB2_227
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
        jne objtool_LBB2_245
        mov rdi, r14
        lea rsi, [objtool_L_str_12]
        call same
        test eax, eax
        jne objtool_LBB2_245
        mov rdi, r14
        lea rsi, [objtool_L_str_13]
        call same
        mov r15b, 1
        test eax, eax
        jne objtool_LBB2_246
        mov rdi, r14
        lea rsi, [objtool_L_str_14]
        call same
        test eax, eax
        jne objtool_LBB2_246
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
        je objtool_LBB2_248
        add r14, 2
objtool_LBB2_73:
        cmp r12b, 68
        je objtool_LBB2_86
        movzx eax, r12b
        cmp eax, 83
        je objtool_LBB2_90
        cmp eax, 85
        je objtool_LBB2_87
        cmp eax, 88
        je objtool_LBB2_84
        mov qword[rbp - 80], r14
        cmp eax, 118
        je objtool_LBB2_88
        mov qword[rbp - 48], rax
        cmp eax, 119
        je objtool_LBB2_85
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
        mov byte[wildcard], 1
        jmp objtool_LBB2_96
objtool_LBB2_86:
        mov byte[deterministic], 1
        jmp objtool_LBB2_97
objtool_LBB2_87:
        mov byte[deterministic], 0
        jmp objtool_LBB2_97
objtool_LBB2_88:
        mov byte[verbose], 1
        jmp objtool_LBB2_96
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
        ja objtool_LBB2_193
        mov rcx, 154618822656
        bt rcx, rax
        jae objtool_LBB2_131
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
        jne objtool_LBB2_130
        mov rdi, r14
        lea rsi, [objtool_L_str_31]
        call same
        push 78
        pop rcx
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB2_130
        mov rdi, r14
        lea rsi, [objtool_L_str_32]
        call same
        push 75
        pop rcx
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB2_130
        mov rdi, r14
        lea rsi, [objtool_L_str_33]
        call same
        push 106
        pop rcx
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB2_130
        mov rdi, r14
        lea rsi, [objtool_L_str_34]
        call same
        push 73
        pop rcx
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB2_130
        mov rdi, r14
        lea rsi, [objtool_L_str_35]
        call same
        push 79
        pop rcx
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB2_130
        mov rdi, r14
        lea rsi, [objtool_L_str_36]
        call same
        push 66
        pop rcx
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB2_130
        mov rdi, r14
        lea rsi, [objtool_L_str_37]
        call same
        push 114
        pop rcx
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB2_130
        mov rdi, r14
        lea rsi, [objtool_L_str_38]
        call same
        push 102
        pop rcx
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB2_130
        mov rdi, r14
        lea rsi, [objtool_L_str_39]
        call same
        push 110
        pop rcx
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB2_130
        xor r12d, r12d
        cmp dword[rbp - 56], 0
        jne objtool_LBB2_248
        mov rdi, r14
        lea rsi, [objtool_L_str_40]
        call same
        mov ecx, 268
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB2_130
        mov rdi, r14
        lea rsi, [objtool_L_str_41]
        call same
        mov ecx, 266
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB2_130
        mov rdi, r14
        lea rsi, [objtool_L_str_42]
        call same
        mov ecx, 267
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB2_130
        mov rdi, r14
        lea rsi, [objtool_L_str_43]
        call same
        mov ecx, 273
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB2_130
        mov rdi, r14
        lea rsi, [objtool_L_str_44]
        call same
        mov ecx, 269
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB2_130
        mov rdi, r14
        lea rsi, [objtool_L_str_45]
        call same
        mov ecx, 270
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB2_130
        mov rdi, r14
        lea rsi, [objtool_L_str_46]
        call same
        mov ecx, 271
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB2_130
        mov rdi, r14
        lea rsi, [objtool_L_str_47]
        call same
        mov ecx, 272
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB2_130
        mov rdi, r14
        lea rsi, [objtool_L_str_48]
        call same
        mov ecx, 258
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB2_130
        mov rdi, r14
        lea rsi, [objtool_L_str_49]
        call same
        mov ecx, 259
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB2_130
        mov rdi, r14
        lea rsi, [objtool_L_str_50]
        call same
        mov ecx, 260
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB2_130
        mov rdi, r14
        lea rsi, [objtool_L_str_51]
        call same
        push 76
        pop rcx
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB2_130
        mov rdi, r14
        lea rsi, [objtool_L_str_52]
        call same
        mov ecx, 256
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB2_130
        mov rdi, r14
        lea rsi, [objtool_L_str_53]
        call same
        push 71
        pop rcx
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB2_130
        mov rdi, r14
        lea rsi, [objtool_L_str_54]
        call same
        push 87
        pop rcx
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB2_130
        mov rdi, r14
        lea rsi, [objtool_L_str_55]
        call same
        mov ecx, 257
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB2_130
        mov rdi, r14
        lea rsi, [objtool_L_str_56]
        call same
        push 97
        pop rcx
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB2_130
        mov rdi, r14
        lea rsi, [objtool_L_str_57]
        call same
        mov ecx, 261
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB2_130
        mov rdi, r14
        lea rsi, [objtool_L_str_58]
        call same
        push 117
        pop rcx
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB2_130
        mov rdi, r14
        lea rsi, [objtool_L_str_59]
        call same
        push 112
        pop rcx
        mov qword[rbp - 48], rcx
        test eax, eax
        je objtool_LBB2_248
objtool_LBB2_130:
        cmp qword[rbp - 80], 0
        jne objtool_LBB2_135
        jmp objtool_LBB2_133
objtool_LBB2_131:
        mov rcx, 36283883795073
        bt rcx, rax
        jae objtool_LBB2_193
objtool_LBB2_132:
        mov rax, qword[rbp - 80]
        cmp byte[rax], 0
        jne objtool_LBB2_135
objtool_LBB2_133:
        inc r13d
        xor r12d, r12d
        cmp r13d, ebx
        jge objtool_LBB2_248
        movsxd rax, r13d
        lea rcx, [paths]
        mov rax, qword[rcx + 8*rax]
        mov qword[rbp - 80], rax
        test rax, rax
        je objtool_LBB2_248
objtool_LBB2_135:
        mov rax, qword[rbp - 48]
        add eax, -261
        xor r12d, r12d
        cmp eax, -3
        ja objtool_LBB2_137
        mov rax, qword[rbp - 80]
        cmp byte[rax], 0
        je objtool_LBB2_248
objtool_LBB2_137:
        cmp dword[rbp - 48], 79
        je objtool_LBB2_140
        cmp dword[rbp - 48], 73
        jne objtool_LBB2_141
        mov rdi, qword[rbp - 80]
        call format_code
        mov dword[input_format], eax
        jmp objtool_LBB2_219
objtool_LBB2_140:
        mov rdi, qword[rbp - 80]
        call format_code
        mov dword[output_format], eax
        jmp objtool_LBB2_219
objtool_LBB2_141:
        cmp dword[rbp - 48], 262
        jb objtool_LBB2_149
        mov eax, dword[map_count]
        cmp rax, 128
        je objtool_LBB2_248
        mov rcx, qword[rbp - 48]
        add ecx, -262
        mov qword[rbp - 48], rcx
        mov ecx, dword[map_size]
        mov edx, 65536
        sub edx, ecx
        mov rsi, rcx
        lea rcx, [map_text]
        add rsi, rcx
        add rsi, rax
        mov rdi, qword[rbp - 80]
        mov qword[rbp - 112], rsi
        call load_bounded
        test rax, rax
        js objtool_LBB2_577
        cmp dword[rbp - 48], 6
        je objtool_LBB2_146
        test rax, rax
        je objtool_LBB2_577
objtool_LBB2_146:
        mov ecx, dword[map_count]
        lea edx, [rcx + 1]
        mov dword[map_count], edx
        lea rdx, [map_files]
        mov rsi, qword[rbp - 80]
        mov qword[rdx + 8*rcx], rsi
        add dword[map_size], eax
        mov rsi, qword[rbp - 112]
        lea rcx, [rsi + rax]
        mov qword[rbp - 88], rcx
        mov byte[rsi + rax], 0
        cmp dword[rbp - 48], 6
        lea rcx, [objtool_L_str_70]
        lea rdx, [objtool_L_str_69]
        cmove rcx, rdx
        mov qword[option_error], rcx
        mov rcx, rsi
objtool_LBB2_147:
        cmp rcx, qword[rbp - 88]
        jae objtool_LBB2_171
        cmp byte[rcx], 0
        lea rcx, [rcx + 1]
        jne objtool_LBB2_147
        jmp objtool_LBB2_248
objtool_LBB2_149:
        cmp dword[rbp - 48], 66
        je objtool_LBB2_197
        cmp dword[rbp - 48], 71
        je objtool_LBB2_199
        cmp dword[rbp - 48], 75
        je objtool_LBB2_200
        cmp dword[rbp - 48], 76
        je objtool_LBB2_201
        cmp dword[rbp - 48], 78
        je objtool_LBB2_202
        push 1
        pop rdi
        cmp dword[rbp - 48], 82
        je objtool_LBB2_217
        cmp dword[rbp - 48], 87
        je objtool_LBB2_203
        cmp dword[rbp - 48], 97
        je objtool_LBB2_204
        cmp dword[rbp - 48], 102
        je objtool_LBB2_205
        cmp dword[rbp - 48], 106
        je objtool_LBB2_206
        cmp dword[rbp - 48], 110
        je objtool_LBB2_207
        cmp dword[rbp - 48], 111
        je objtool_LBB2_208
        cmp dword[rbp - 48], 112
        je objtool_LBB2_211
        cmp dword[rbp - 48], 114
        je objtool_LBB2_212
        cmp dword[rbp - 48], 117
        je objtool_LBB2_213
        cmp dword[rbp - 48], 256
        je objtool_LBB2_214
        cmp dword[rbp - 48], 257
        je objtool_LBB2_215
        cmp dword[rbp - 48], 261
        je objtool_LBB2_221
        cmp dword[rbp - 48], 259
        je objtool_LBB2_225
        cmp dword[rbp - 48], 260
        je objtool_LBB2_226
        cmp dword[rbp - 48], 258
        jne objtool_LBB2_248
        mov rdi, qword[rbp - 80]
        mov qword[symbol_prefix], rdi
        call length
        mov dword[prefix_len], eax
        jmp objtool_LBB2_219
objtool_LBB2_171:
        cmp rax, 3
        jl objtool_LBB2_173
        mov r14, qword[rbp - 112]
        mov rdi, r14
        lea rsi, [objtool_L_str_71]
        call starts
        xor ecx, ecx
        test eax, eax
        setne cl
        lea rax, [rcx + 2*rcx]
        add r14, rax
        mov qword[rbp - 112], r14
objtool_LBB2_173:
        push 1
        pop rax
        mov dword[rbp - 64], eax
objtool_LBB2_174:
        mov rax, qword[rbp - 88]
        cmp qword[rbp - 112], rax
        jae objtool_LBB2_196
        mov rax, qword[rbp - 112]
        mov qword[rbp - 200], rax
objtool_LBB2_176:
        mov rax, qword[rbp - 88]
        cmp qword[rbp - 112], rax
        jae objtool_LBB2_183
        mov rax, qword[rbp - 112]
        movzx ecx, byte[rax]
        cmp ecx, 10
        je objtool_LBB2_180
        cmp ecx, 13
        je objtool_LBB2_180
        inc qword[rbp - 112]
        jmp objtool_LBB2_176
objtool_LBB2_180:
        mov rdx, qword[rbp - 112]
        lea rax, [rdx + 1]
        mov byte[rdx], 0
        cmp rax, qword[rbp - 88]
        jae objtool_LBB2_182
        mov rdi, qword[rbp - 112]
        movsx edx, byte[rdi + 1]
        xor esi, esi
        cmp cl, 13
        setne sil
        lea ecx, [rsi + 2*rsi]
        add ecx, 10
        add rdi, 2
        cmp ecx, edx
        cmovne rdi, rax
        mov qword[rbp - 112], rdi
        jmp objtool_LBB2_183
objtool_LBB2_182:
        mov qword[rbp - 112], rax
objtool_LBB2_183:
        mov rdi, qword[rbp - 200]
        push 35
        pop rsi
        call split
        lea rdi, [rbp - 200]
        call map_field
        mov qword[rbp - 72], rax
        cmp byte[rax], 0
        je objtool_LBB2_192
        lea rdi, [rbp - 200]
        call map_field
        mov r14, rax
        cmp dword[rbp - 48], 6
        jne objtool_LBB2_187
        lea rdi, [rbp - 200]
        call map_field
        cmp byte[rax], 0
        jne objtool_LBB2_248
        mov rdi, qword[rbp - 72]
        mov rsi, r14
        call rename_pair
        test eax, eax
        jne objtool_LBB2_192
        jmp objtool_LBB2_248
objtool_LBB2_187:
        cmp byte[r14], 0
        je objtool_LBB2_191
        mov byte[rbp - 209], 0
        lea r14, [rbp - 209]
        mov ecx, dword[rbp - 64]
objtool_LBB2_189:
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
        ja objtool_LBB2_189
        lea rdi, [objtool_L_str_72]
        call print
        mov rdi, qword[rbp - 80]
        call print
        lea rdi, [objtool_L_str_73]
        call print
        mov rdi, r14
        call print
        lea rdi, [objtool_L_str_74]
        call print
objtool_LBB2_191:
        mov rdi, qword[rbp - 48]
        mov rsi, qword[rbp - 72]
        call rule
        test eax, eax
        je objtool_LBB2_576
objtool_LBB2_192:
        inc dword[rbp - 64]
        jmp objtool_LBB2_174
objtool_LBB2_193:
        cmp dword[rbp - 56], 0
        jne objtool_LBB2_578
        movzx eax, r12b
        add eax, -71
        cmp eax, 16
        ja objtool_LBB2_578
        mov ecx, 65569
        bt ecx, eax
        jb objtool_LBB2_132
        jmp objtool_LBB2_578
objtool_LBB2_196:
        and qword[option_error], 0
        jmp objtool_LBB2_219
objtool_LBB2_197:
        mov rdi, qword[rbp - 80]
        lea rsi, [objtool_L_str_61]
        call same
        test eax, eax
        jne objtool_LBB2_219
        mov rdi, qword[rbp - 80]
        lea rsi, [objtool_L_str_62]
        call same
        jmp objtool_LBB2_218
objtool_LBB2_199:
        push 9
        jmp objtool_LBB2_216
objtool_LBB2_200:
        push 5
        jmp objtool_LBB2_216
objtool_LBB2_201:
        push 7
        jmp objtool_LBB2_216
objtool_LBB2_202:
        push 4
        jmp objtool_LBB2_216
objtool_LBB2_203:
        push 10
        jmp objtool_LBB2_216
objtool_LBB2_204:
        push 12
        jmp objtool_LBB2_216
objtool_LBB2_205:
        push 3
        jmp objtool_LBB2_216
objtool_LBB2_206:
        xor edi, edi
        jmp objtool_LBB2_217
objtool_LBB2_207:
        push 6
        jmp objtool_LBB2_216
objtool_LBB2_208:
        cmp dword[rbp - 56], 0
        je objtool_LBB2_248
        cmp qword[output_path], 0
        jne objtool_LBB2_248
        mov rax, qword[rbp - 80]
        mov qword[output_path], rax
        jmp objtool_LBB2_219
objtool_LBB2_211:
        push 14
        jmp objtool_LBB2_216
objtool_LBB2_212:
        push 2
        jmp objtool_LBB2_216
objtool_LBB2_213:
        push 13
        jmp objtool_LBB2_216
objtool_LBB2_214:
        push 8
        jmp objtool_LBB2_216
objtool_LBB2_215:
        push 11
objtool_LBB2_216:
        pop rdi
objtool_LBB2_217:
        mov rsi, qword[rbp - 80]
        call rule
objtool_LBB2_218:
        test eax, eax
        je objtool_LBB2_248
objtool_LBB2_219:
        xor r12d, r12d
        cmp dword[input_format], 0
        js objtool_LBB2_248
        cmp dword[output_format], 0
        lea rdx, [paths]
        lea rsi, [files]
        jns objtool_LBB2_31
        jmp objtool_LBB2_248
objtool_LBB2_221:
        movsxd r14, dword[rule_count]
        cmp r14, 128
        je objtool_LBB2_248
        push 12
        pop rdi
        lea rsi, [objtool_L_str_60]
        call find_rule
        test rax, rax
        jne objtool_LBB2_248
        push 13
        pop rdi
        lea rsi, [objtool_L_str_60]
        call find_rule
        test rax, rax
        jne objtool_LBB2_248
        imul rax, r14, 48
        lea rdx, [rules]
        mov dword[rax + rdx], 12
        lea rcx, [objtool_L_str_60]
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
        jmp objtool_LBB2_219
objtool_LBB2_225:
        mov rax, qword[rbp - 80]
        mov qword[section_prefix], rax
        jmp objtool_LBB2_219
objtool_LBB2_226:
        mov rax, qword[rbp - 80]
        mov qword[alloc_prefix], rax
        jmp objtool_LBB2_219
objtool_LBB2_227:
        mov eax, dword[file_count]
        xor r12d, r12d
        mov r15b, 1
        test eax, eax
        je objtool_LBB2_248
        cmp eax, 2
        mov edi, dword[rbp - 56]
        jl objtool_LBB2_231
        test edi, edi
        je objtool_LBB2_231
        cmp qword[output_path], 0
        jne objtool_LBB2_249
objtool_LBB2_231:
        test edi, edi
        je objtool_LBB2_569
        mov eax, dword[rule_count]
        xor ecx, ecx
        test eax, eax
        cmovle eax, ecx
        imul rdx, rax, 48
        push 1
        pop rsi
        xor eax, eax
        lea r8, [rules]
objtool_LBB2_233:
        cmp rdx, rcx
        je objtool_LBB2_237
        cmp dword[rcx + r8], 4
        cmove eax, esi
        add rcx, 48
        jmp objtool_LBB2_233
objtool_LBB2_235:
        xor r12d, r12d
        mov r15b, 1
        jmp objtool_LBB2_248
objtool_LBB2_236:
        mov ebx, eax
        jmp objtool_LBB2_248
objtool_LBB2_237:
        cmp dword[dwo], 0
        jne objtool_LBB2_573
        test byte[debug_only], 1
        jne objtool_LBB2_573
        test byte[debug], 1
        jne objtool_LBB2_573
        test byte[unused], 1
        jne objtool_LBB2_573
        test byte[locals], 1
        jne objtool_LBB2_573
        test byte[temporary], 1
        jne objtool_LBB2_573
        test eax, eax
        jne objtool_LBB2_573
        mov byte[all], 1
        jmp objtool_LBB2_573
objtool_LBB2_245:
        xor r15d, r15d
        push 2
        jmp objtool_LBB2_247
objtool_LBB2_246:
        push 3
objtool_LBB2_247:
        pop r12
objtool_LBB2_248:
        mov edi, dword[rbp - 56]
objtool_LBB2_249:
        test edi, edi
        lea rax, [objtool_L_str_1]
        lea r13, [objtool_L_str]
        cmove r13, rax
        cmp qword[option_error], 0
        je objtool_LBB2_253
objtool_LBB2_250:
        mov rdi, r13
        call print
        lea rdi, [objtool_L_str_2]
        call print
        mov rdi, qword[option_error]
        call print
        lea rdi, [objtool_L_str_3]
objtool_LBB2_251:
        call print
objtool_LBB2_252:
        mov eax, dword[rbp - 172]
        add rsp, 232
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
objtool_LBB2_253:
        cmp r12d, 1
        je objtool_LBB2_256
        cmp r12d, 3
        jne objtool_LBB2_568
        mov rdi, r13
        call print
        lea rdi, [objtool_L_str_4]
        call print
        mov dword[rbp - 172], 0
        jmp objtool_LBB2_252
objtool_LBB2_256:
        movzx eax, byte[editing]
        xor ebx, ebx
        cmp qword[symbol_prefix], 0
        setne bl
        add ebx, eax
        shl ebx, 26
        lea edi, [rbx + 230478024]
        call workspace
        mov qword[source_bytes], rax
        test rax, rax
        je objtool_LBB2_571
        add ebx, 201326592
        or ebx, 18641352
        add rbx, rax
        mov qword[section_storage], rbx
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
        je objtool_LBB2_259
        movzx ecx, byte[editing]
        shl ecx, 26
        add rax, rcx
        mov qword[name_buffer], rax
        mov edx, dword[prefix_len]
        mov rdi, rax
        call memcpy
objtool_LBB2_259:
        lea r14, [files]
        xor r12d, r12d
        mov dword[rbp - 172], 0
        mov qword[rbp - 112], r13
objtool_LBB2_260:
        movsxd rax, dword[file_count]
        cmp r12, rax
        jge objtool_LBB2_252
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
        lea rbx, [objtool_L_str_85]
        test rax, rax
        js objtool_LBB2_439
        mov dword[input_size], eax
        call dump_only
        test eax, eax
        setne al
        cmp qword[output_path], 0
        sete cl
        and cl, al
        mov byte[rbp - 80], cl
        cmp byte[editing], 0
        jne objtool_LBB2_350
        cmp dword[dumps], 0
        jne objtool_LBB2_350
        cmp dword[map_count], 0
        jne objtool_LBB2_350
objtool_LBB2_265:
        cmp byte[verbose], 1
        jne objtool_LBB2_267
        lea rdi, [objtool_L_str_88]
        call print
        mov rdi, r12
        call print
        lea rdi, [objtool_L_str_89]
        call print
        mov rdi, r15
        call print
        lea rdi, [objtool_L_str_3]
        call print
objtool_LBB2_267:
        cmp dword[input_format], 1
        je objtool_LBB2_372
        mov r13d, dword[input_size]
        cmp r13d, 8
        jb objtool_LBB2_372
        mov rbx, qword[source_bytes]
        mov rdi, rbx
        lea rsi, [objtool_L_str_90]
        call starts
        test eax, eax
        je objtool_LBB2_372
        mov qword[rbp - 88], rbx
        mov qword[rbp - 48], r15
        cmp dword[dumps], 0
        lea rbx, [objtool_L_str_94]
        jne objtool_LBB2_427
        cmp dword[output_format], 1
        lea rbx, [objtool_L_str_95]
        je objtool_LBB2_427
        xorps xmm0, xmm0
        movups dqword[archive], xmm0
        movups dqword[archive+20], xmm0
        and dword[archive+52], 0
        movaps xmm0, dqword[objtool_LCPI2_0]
        movups dqword[archive+36], xmm0
        xor eax, eax
        mov qword[rbp - 104], rax
        push 4
        pop rax
        mov dword[rbp - 136], eax
        mov dword[rbp - 168], 0
        mov dword[rbp - 120], 0
        xor eax, eax
        mov qword[rbp - 64], rax
        xor eax, eax
        mov qword[rbp - 96], rax
        push 8
        pop rax
        mov r15d, eax
objtool_LBB2_273:
        mov ebx, r13d
        sub ebx, r15d
        jbe objtool_LBB2_408
        mov qword[rbp - 72], r15
        cmp ebx, 60
        jb objtool_LBB2_426
        mov r12d, dword[rbp - 72]
        add r12, qword[rbp - 88]
        cmp byte[r12 + 58], 96
        jne objtool_LBB2_426
        cmp byte[r12 + 59], 10
        jne objtool_LBB2_426
        lea rdi, [r12 + 16]
        push 12
        pop rsi
        push 10
        pop rdx
        xor ecx, ecx
        call ar_number
        test eax, eax
        je objtool_LBB2_426
        lea rdi, [r12 + 28]
        push 6
        pop rsi
        push 10
        pop rdx
        xor ecx, ecx
        call ar_number
        test eax, eax
        je objtool_LBB2_426
        lea rdi, [r12 + 34]
        push 6
        pop rsi
        push 10
        pop rdx
        xor ecx, ecx
        call ar_number
        test eax, eax
        je objtool_LBB2_426
        lea rdi, [r12 + 40]
        push 8
        pop rdx
        mov esi, edx
        xor ecx, ecx
        call ar_number
        test eax, eax
        je objtool_LBB2_426
        lea rdi, [r12 + 48]
        push 10
        pop rdx
        mov esi, edx
        lea rcx, [rbp - 224]
        call ar_number
        test eax, eax
        je objtool_LBB2_426
        mov edx, dword[rbp - 224]
        mov eax, edx
        and eax, 1
        lea ecx, [rax + rdx]
        add ebx, -60
        cmp ecx, ebx
        ja objtool_LBB2_426
        lea rsi, [r12 + 60]
        test eax, eax
        je objtool_LBB2_285
        cmp byte[rsi + rdx], 10
        jne objtool_LBB2_426
objtool_LBB2_285:
        lea rdi, [r12 + 59]
        push 15
        pop rax
        xor r14d, r14d
objtool_LBB2_286:
        cmp r14, 16
        je objtool_LBB2_426
        mov r15d, eax
        inc r14
        dec rax
        cmp byte[r12 + r15], 32
        je objtool_LBB2_286
        cmp r14d, 16
        jne objtool_LBB2_291
        cmp byte[r12], 47
        jne objtool_LBB2_291
        cmp dword[rbp - 72], 8
        je objtool_LBB2_295
        jmp objtool_LBB2_426
objtool_LBB2_291:
        mov qword[rbp - 152], rdi
        mov qword[rbp - 160], rsi
        mov qword[rbp - 144], rdx
        mov qword[rbp - 184], rcx
        push 17
        pop rbx
        sub rbx, r14
        mov rdi, r12
        mov esi, ebx
        lea rdx, [objtool_L_str_103]
        call ar_label
        test eax, eax
        je objtool_LBB2_297
        cmp dword[rbp - 72], 8
        mov rcx, qword[rbp - 184]
        mov rdx, qword[rbp - 144]
        mov rsi, qword[rbp - 160]
        jne objtool_LBB2_426
        cmp r14d, 16
        je objtool_LBB2_295
        mov dword[archive+36], 8
        push 8
        pop rax
        mov dword[rbp - 136], eax
objtool_LBB2_295:
        mov qword[archive], rsi
        mov dword[archive+16], edx
        mov rax, rsi
        mov qword[rbp - 64], rsi
objtool_LBB2_296:
        mov r15, qword[rbp - 72]
        jmp objtool_LBB2_345
objtool_LBB2_297:
        cmp r14d, 15
        jne objtool_LBB2_316
        cmp byte[r12], 47
        mov rcx, qword[rbp - 184]
        mov rdx, qword[rbp - 144]
        mov r8, qword[rbp - 160]
        jne objtool_LBB2_328
        cmp byte[r12 + 1], 47
        jne objtool_LBB2_328
        cmp qword[rbp - 96], 0
        jne objtool_LBB2_426
        cmp dword[rbp - 104], 0
        jne objtool_LBB2_426
        cmp dword[rbp - 120], 0
        jne objtool_LBB2_426
        mov qword[archive+8], r8
        mov dword[archive+20], edx
        xor eax, eax
        mov qword[rbp - 104], rax
        xor esi, esi
objtool_LBB2_304:
        cmp esi, edx
        jae objtool_LBB2_349
        lea eax, [rsi + 1]
        mov edi, esi
        cmp eax, edx
        jne objtool_LBB2_307
        cmp byte[r8 + rdi], 10
        je objtool_LBB2_349
objtool_LBB2_307:
        cmp esi, edx
        mov ebx, edx
        cmova ebx, esi
        mov rax, rdi
objtool_LBB2_308:
        cmp rax, rdx
        jae objtool_LBB2_312
        cmp byte[r8 + rax], 10
        je objtool_LBB2_311
        inc rax
        jmp objtool_LBB2_308
objtool_LBB2_311:
        mov ebx, eax
objtool_LBB2_312:
        cmp ebx, edx
        je objtool_LBB2_426
        cmp ebx, esi
        je objtool_LBB2_426
        lea eax, [rbx - 1]
        cmp byte[r8 + rax], 47
        jne objtool_LBB2_426
        add rdi, r8
        not esi
        add esi, ebx
        call ar_name
        mov r8, qword[rbp - 160]
        mov rdx, qword[rbp - 144]
        mov rcx, qword[rbp - 184]
        add ebx, eax
        mov esi, ebx
        test eax, eax
        jne objtool_LBB2_304
        jmp objtool_LBB2_426
objtool_LBB2_316:
        and dword[rbp - 220], 0
        cmp ebx, 3
        jb objtool_LBB2_329
        mov rdi, r12
        lea rsi, [objtool_L_str_101]
        call starts
        test eax, eax
        je objtool_LBB2_329
        cmp qword[rbp - 96], 0
        mov r15, qword[rbp - 72]
        jne objtool_LBB2_426
        cmp qword[rbp - 64], 0
        je objtool_LBB2_321
        cmp dword[rbp - 120], 0
        je objtool_LBB2_426
objtool_LBB2_321:
        lea rdi, [r12 + 3]
        push 14
        pop rsi
        sub esi, r14d
        push 10
        pop rdx
        lea rcx, [rbp - 220]
        call ar_number
        test eax, eax
        je objtool_LBB2_426
        mov eax, dword[rbp - 220]
        mov qword[rbp - 128], rax
        test eax, eax
        je objtool_LBB2_426
        mov rax, qword[rbp - 128]
        cmp eax, dword[rbp - 144]
        ja objtool_LBB2_426
        cmp dword[rbp - 128], 272
        ja objtool_LBB2_426
        mov rax, qword[rbp - 128]
        mov rcx, qword[rbp - 144]
        mov rdx, qword[rbp - 152]
objtool_LBB2_326:
        mov r14, rax
        sub rax, 1
        jb objtool_LBB2_346
        cmp byte[rdx + r14], 0
        je objtool_LBB2_326
        jmp objtool_LBB2_347
objtool_LBB2_328:
        and dword[rbp - 220], 0
objtool_LBB2_329:
        and dword[archive+48], 0
        push 16
        pop rax
        sub rax, r14
        mov r14, rax
        cmp byte[r12 + r15], 47
        cmovne r14d, ebx
        xor eax, eax
        mov qword[rbp - 128], rax
        mov rbx, r12
        mov r15, qword[rbp - 72]
objtool_LBB2_330:
        cmp byte[r12], 47
        mov qword[rbp - 72], r14
        jne objtool_LBB2_338
        inc r12
        lea esi, [r14 - 1]
        mov rdi, r12
        push 10
        pop rdx
        lea rcx, [rbp - 200]
        call ar_number
        test eax, eax
        je objtool_LBB2_426
        mov eax, dword[rbp - 200]
        cmp eax, dword[rbp - 168]
        jae objtool_LBB2_426
        test rax, rax
        je objtool_LBB2_335
        lea ecx, [rax - 1]
        mov rdx, qword[rbp - 96]
        cmp byte[rdx + rcx], 10
        jne objtool_LBB2_426
objtool_LBB2_335:
        mov rcx, qword[rbp - 96]
        cmp byte[rcx + rax], 10
        je objtool_LBB2_426
objtool_LBB2_336:
        cmp dword[rbp - 104], 4096
        mov r8, qword[rbp - 72]
        je objtool_LBB2_426
        mov rcx, qword[rbp - 104]
        mov eax, ecx
        inc ecx
        mov dword[archive+24], ecx
        imul rax, rax, 36
        mov rsi, qword[rbp - 144]
        mov rdi, qword[rbp - 128]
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
        mov qword[rbp - 104], rax
        jmp objtool_LBB2_344
objtool_LBB2_338:
        mov rdi, rbx
        mov esi, r14d
        call ar_name
        test eax, eax
        je objtool_LBB2_426
        mov rdi, rbx
        mov esi, r14d
        lea rdx, [objtool_L_str_104]
        call ar_label
        mov dword[rbp - 152], eax
        mov rdi, rbx
        mov esi, r14d
        lea rdx, [objtool_L_str_105]
        call ar_label
        mov r12d, eax
        mov r14b, 1
        test eax, eax
        jne objtool_LBB2_342
        mov rdi, rbx
        mov rsi, qword[rbp - 72]
        lea rdx, [objtool_L_str_106]
        call ar_label
        test eax, eax
        setne r14b
        or eax, dword[rbp - 152]
        jne objtool_LBB2_342
        mov rdi, rbx
        mov rsi, qword[rbp - 72]
        lea rdx, [objtool_L_str_107]
        call ar_label
        test eax, eax
        je objtool_LBB2_336
objtool_LBB2_342:
        cmp r15d, 8
        jne objtool_LBB2_426
        mov rdx, qword[rbp - 128]
        mov eax, edx
        mov rcx, qword[rbp - 160]
        add rcx, rax
        mov qword[archive], rcx
        mov rax, qword[rbp - 144]
        sub eax, edx
        mov dword[archive+16], eax
        movzx eax, r14b
        lea eax, [4*rax + 4]
        mov dword[rbp - 120], eax
        mov dword[archive+28], eax
        mov dword[archive+44], 1
        mov dword[archive+32], edx
        or r12d, dword[rbp - 152]
        mov dword[archive+40], r12d
        mov rax, rcx
        mov qword[rbp - 64], rcx
objtool_LBB2_344:
        mov rcx, qword[rbp - 184]
objtool_LBB2_345:
        add r15d, ecx
        add r15d, 60
        jmp objtool_LBB2_273
objtool_LBB2_346:
        xor r14d, r14d
objtool_LBB2_347:
        mov rbx, qword[rbp - 160]
        mov dword[archive+44], 1
        mov rax, qword[rbp - 128]
        add eax, r15d
        add eax, 60
        add ecx, r15d
        add ecx, 60
        or ecx, eax
        test cl, 7
        je objtool_LBB2_330
        and dword[archive+48], 0
        jmp objtool_LBB2_330
objtool_LBB2_349:
        mov eax, edx
        mov dword[rbp - 168], edx
        mov dword[rbp - 120], 0
        mov rax, r8
        mov qword[rbp - 96], r8
        jmp objtool_LBB2_296
objtool_LBB2_350:
        cmp byte[rbp - 80], 0
        je objtool_LBB2_373
objtool_LBB2_351:
        mov qword[rbp - 48], r15
        xor ebx, ebx
objtool_LBB2_352:
        movsxd rax, dword[rule_count]
        cmp rbx, rax
        jge objtool_LBB2_380
        imul r14, rbx, 48
        lea rax, [rules]
        cmp dword[r14 + rax], 12
        jl objtool_LBB2_371
        lea rax, [rules]
        mov rdi, qword[r14 + rax + 16]
        lea rsi, [path_a]
        call normalize
        test eax, eax
        je objtool_LBB2_379
        cmp byte[rbp - 80], 0
        jne objtool_LBB2_357
        mov rdi, qword[rbp - 48]
        call distinct
        test eax, eax
        je objtool_LBB2_379
objtool_LBB2_357:
        lea rax, [rules]
        add rax, r14
        cmp dword[rax], 14
        jne objtool_LBB2_371
        mov rdi, r12
        call distinct
        test eax, eax
        je objtool_LBB2_379
        lea rax, [rules]
        add rax, r14
        add rax, 16
        mov rdi, qword[rax]
        call writable
        test eax, eax
        je objtool_LBB2_379
        lea r14, [map_files]
        xor r15d, r15d
objtool_LBB2_361:
        mov eax, dword[map_count]
        cmp r15, rax
        jae objtool_LBB2_363
        mov rdi, qword[r14]
        call distinct
        inc r15
        add r14, 8
        test eax, eax
        jne objtool_LBB2_361
        jmp objtool_LBB2_379
objtool_LBB2_363:
        mov eax, dword[rule_count]
        lea r14, [rules+16]
        xor r15d, r15d
objtool_LBB2_364:
        movsxd rcx, eax
        cmp r15, rcx
        jge objtool_LBB2_371
        mov ecx, dword[r14 - 16]
        lea edx, [rcx - 12]
        cmp edx, 2
        jae objtool_LBB2_368
objtool_LBB2_366:
        mov rdi, qword[r14]
        call distinct
        test eax, eax
        je objtool_LBB2_379
        mov eax, dword[rule_count]
        jmp objtool_LBB2_370
objtool_LBB2_368:
        cmp ecx, 14
        jne objtool_LBB2_370
        cmp r15, rbx
        jb objtool_LBB2_366
objtool_LBB2_370:
        inc r15
        add r14, 48
        jmp objtool_LBB2_364
objtool_LBB2_371:
        inc rbx
        jmp objtool_LBB2_352
objtool_LBB2_372:
        mov rdi, r12
        call rewrite_object
        mov rbx, rax
        jmp objtool_LBB2_428
objtool_LBB2_373:
        mov rdi, r15
        call writable
        lea rbx, [objtool_L_str_86]
        test eax, eax
        lea r14, [files]
        je objtool_LBB2_439
        cmp dword[map_count], 0
        je objtool_LBB2_351
        mov rdi, r15
        lea rsi, [path_a]
        call normalize
        lea rbx, [objtool_L_str_86]
        test eax, eax
        lea r14, [files]
        je objtool_LBB2_439
        lea rbx, [map_files]
        xor r14d, r14d
objtool_LBB2_377:
        mov eax, dword[map_count]
        cmp r14, rax
        jae objtool_LBB2_351
        mov rdi, qword[rbx]
        call distinct
        inc r14
        add rbx, 8
        test eax, eax
        jne objtool_LBB2_377
objtool_LBB2_379:
        lea rbx, [objtool_L_str_86]
objtool_LBB2_438:
        lea r14, [files]
        jmp objtool_LBB2_439
objtool_LBB2_380:
        cmp byte[editing], 1
        lea r14, [files]
        mov r15, qword[rbp - 48]
        jne objtool_LBB2_265
        xor ebx, ebx
        xor esi, esi
        mov qword[rbp - 168], r12
objtool_LBB2_382:
        movsxd rcx, eax
        cmp rbx, rcx
        jge objtool_LBB2_265
        imul rdi, rbx, 48
        lea rdx, [rules]
        mov ecx, dword[rdi + rdx]
        and ecx, -2
        cmp ecx, 12
        jne objtool_LBB2_406
        mov eax, esi
        mov r8, qword[section_bytes]
        mov qword[rbp - 64], rax
        add r8, rax
        cmp byte[rdi + rdx + 46], 0
        mov qword[rbp - 72], rdi
        mov r13, qword[rdi + rdx + 16]
        mov dword[rbp - 88], esi
        je objtool_LBB2_404
        lea rax, [r13 + 1]
        mov r15, r13
        mov rsi, 35184372090881
objtool_LBB2_386:
        movzx ecx, byte[rax - 1]
        lea edx, [rcx - 47]
        cmp edx, 45
        ja objtool_LBB2_389
        bt rsi, rdx
        jae objtool_LBB2_389
        mov r15, rax
        jmp objtool_LBB2_390
objtool_LBB2_389:
        test ecx, ecx
        je objtool_LBB2_391
objtool_LBB2_390:
        inc rax
        jmp objtool_LBB2_386
objtool_LBB2_391:
        mov qword[rbp - 104], r8
        mov rdi, r15
        call length
        test eax, eax
        je objtool_LBB2_407
        mov qword[rbp - 136], rbx
        mov ebx, eax
        and ebx, -4
        mov edx, 67108864
        sub edx, dword[rbp - 88]
        lea ecx, [rbx + 8]
        cmp ecx, edx
        ja objtool_LBB2_407
        mov r12d, eax
        mov dword[rbp - 96], ecx
        mov rsi, qword[result_bytes]
        mov rdi, r13
        mov edx, 67108864
        call snapshot
        test rax, rax
        js objtool_LBB2_407
        add ebx, 4
        mov rcx, qword[result_bytes]
        push -1
        pop r14
        xor edx, edx
        push 8
        pop r8
objtool_LBB2_395:
        cmp rdx, rax
        je objtool_LBB2_400
        movzx esi, byte[rcx + rdx]
        xor r14d, esi
        mov esi, r8d
objtool_LBB2_397:
        sub esi, 1
        jb objtool_LBB2_399
        mov edi, r14d
        shr edi, 1
        and r14d, 1
        neg r14d
        and r14d, -306674912
        xor r14d, edi
        jmp objtool_LBB2_397
objtool_LBB2_399:
        inc rdx
        jmp objtool_LBB2_395
objtool_LBB2_400:
        mov dword[rbp - 120], r12d
        mov r13d, r12d
        mov r12, qword[rbp - 104]
        mov rdi, r12
        mov rsi, r15
        mov rdx, r13
        call memcpy
        add r13, r12
        mov eax, ebx
        sub eax, dword[rbp - 120]
        xor ecx, ecx
        mov r15, qword[rbp - 48]
        mov esi, dword[rbp - 88]
objtool_LBB2_401:
        cmp rax, rcx
        je objtool_LBB2_403
        mov byte[r13 + rcx], 0
        inc rcx
        jmp objtool_LBB2_401
objtool_LBB2_403:
        mov eax, ebx
        not r14d
        mov dword[r12 + rax], r14d
        mov eax, dword[rbp - 96]
        lea r14, [files]
        mov rbx, qword[rbp - 136]
        mov r12, qword[rbp - 168]
        jmp objtool_LBB2_405
objtool_LBB2_404:
        mov edx, 67108864
        sub edx, esi
        mov rdi, r13
        mov rsi, r8
        call snapshot
        mov esi, dword[rbp - 88]
        test rax, rax
        js objtool_LBB2_407
objtool_LBB2_405:
        mov rdi, qword[rbp - 64]
        add rdi, qword[section_bytes]
        lea rcx, [rules]
        mov rdx, qword[rbp - 72]
        mov qword[rdx + rcx + 32], rdi
        mov dword[rdx + rcx + 40], eax
        add esi, eax
        mov eax, dword[rule_count]
objtool_LBB2_406:
        inc rbx
        jmp objtool_LBB2_382
objtool_LBB2_407:
        lea rbx, [objtool_L_str_87]
        mov r13, qword[rbp - 112]
        jmp objtool_LBB2_439
objtool_LBB2_408:
        mov rdi, qword[rbp - 64]
        test rdi, rdi
        je objtool_LBB2_447
        cmp dword[rbp - 120], 0
        je objtool_LBB2_412
        push 1
        pop rdi
        call bsd_check_map
        test eax, eax
        je objtool_LBB2_442
        mov dword[archive+52], 1
        jmp objtool_LBB2_447
objtool_LBB2_412:
        mov r14d, dword[archive+16]
        lea rbx, [objtool_L_str_96]
        cmp r14d, dword[rbp - 136]
        jb objtool_LBB2_427
        mov ebx, dword[rbp - 136]
        mov esi, ebx
        xor edx, edx
        call ar_read
        mov ecx, eax
        mov eax, r14d
        sub eax, ebx
        xor edx, edx
        div ebx
        lea rbx, [objtool_L_str_96]
        cmp ecx, eax
        ja objtool_LBB2_427
        lea r15d, [rcx + 1]
        mov eax, dword[rbp - 136]
        imul r15d, eax
        mov ebx, eax
        mov rax, qword[rbp - 64]
        add rbx, rax
        mov ecx, ecx
        mov qword[rbp - 72], rcx
        xor r13d, r13d
objtool_LBB2_415:
        mov r12d, r15d
        cmp r13, qword[rbp - 72]
        jae objtool_LBB2_538
        cmp r15d, r14d
        jae objtool_LBB2_538
        cmp byte[rax + r12], 0
        je objtool_LBB2_426
        mov esi, dword[rbp - 136]
        mov edi, esi
        imul edi, r13d
        add rdi, rbx
        xor edx, edx
        call ar_read
        mov edi, eax
        call ar_target
        test eax, eax
        je objtool_LBB2_426
        cmp r15d, r14d
        cmovbe r15d, r14d
        mov rax, qword[rbp - 64]
objtool_LBB2_420:
        cmp r14, r12
        je objtool_LBB2_424
        cmp byte[rax + r12], 0
        je objtool_LBB2_423
        inc r12
        jmp objtool_LBB2_420
objtool_LBB2_423:
        mov r15d, r12d
objtool_LBB2_424:
        cmp r15d, r14d
        je objtool_LBB2_426
        inc r15d
        inc r13
        jmp objtool_LBB2_415
objtool_LBB2_426:
        lea rbx, [objtool_L_str_96]
objtool_LBB2_427:
        mov rax, qword[rbp - 88]
        mov qword[source_bytes], rax
        lea r14, [files]
        mov r15, qword[rbp - 48]
objtool_LBB2_428:
        test rbx, rbx
        mov r13, qword[rbp - 112]
        jne objtool_LBB2_439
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
objtool_LBB2_430:
        movsxd rax, dword[rule_count]
        cmp r15, rax
        jge objtool_LBB2_434
        cmp dword[r14 - 40], 14
        jne objtool_LBB2_433
        mov rdi, qword[r14 - 24]
        mov rsi, qword[r14 - 8]
        mov edx, dword[r14]
        call publish
        test eax, eax
        je objtool_LBB2_437
objtool_LBB2_433:
        inc r15
        add r14, 48
        jmp objtool_LBB2_430
objtool_LBB2_434:
        cmp byte[rbp - 80], 0
        lea r14, [files]
        jne objtool_LBB2_436
        mov rdi, r12
        mov edx, dword[used]
        mov rsi, rbx
        call publish
        lea rbx, [objtool_L_str_92]
        test eax, eax
        je objtool_LBB2_439
objtool_LBB2_436:
        xor ebx, ebx
objtool_LBB2_439:
        cmp dword[name_conflict], 0
        lea rax, [objtool_L_str_9]
        cmovne rbx, rax
        test rbx, rbx
        mov r12, qword[rbp - 56]
        je objtool_LBB2_441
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
        mov dword[rbp - 172], eax
objtool_LBB2_441:
        inc r12
        jmp objtool_LBB2_260
objtool_LBB2_437:
        lea rbx, [objtool_L_str_91]
        jmp objtool_LBB2_438
objtool_LBB2_442:
        mov eax, dword[archive+24]
        imul rax, rax, 36
        xor ecx, ecx
        lea rdx, [archive]
objtool_LBB2_443:
        cmp rax, rcx
        je objtool_LBB2_445
        mov byte[rcx + rdx + 89], 0
        add rcx, 36
        jmp objtool_LBB2_443
objtool_LBB2_445:
        xor edi, edi
        call bsd_check_map
objtool_LBB2_446:
        lea rbx, [objtool_L_str_96]
        test eax, eax
        je objtool_LBB2_427
objtool_LBB2_447:
        mov rax, qword[ar_stage]
        mov qword[rbp - 168], rax
        test rax, rax
        jne objtool_LBB2_449
        mov edi, 67108864
        call workspace
        mov qword[ar_stage], rax
        lea rbx, [objtool_L_str_97]
        mov qword[rbp - 168], rax
        test rax, rax
        je objtool_LBB2_427
objtool_LBB2_449:
        mov rsi, qword[archive+8]
        test rsi, rsi
        je objtool_LBB2_451
        add rsi, -60
        mov ebx, dword[archive+20]
        mov r14, qword[rbp - 168]
        mov rdi, r14
        mov edx, ebx
        call ar_header
        lea rdi, [r14 + 60]
        mov rsi, qword[archive+8]
        mov rdx, rbx
        call memcpy
        mov eax, ebx
        and eax, 1
        lea ecx, [rbx + rax]
        add ecx, 60
        jmp objtool_LBB2_452
objtool_LBB2_451:
        xor ecx, ecx
objtool_LBB2_452:
        push 8
        pop rbx
        xor edi, edi
objtool_LBB2_453:
        mov qword[rbp - 72], rcx
        mov eax, dword[archive+24]
        mov ecx, ecx
        mov qword[rbp - 136], rcx
        cmp rdi, rax
        jae objtool_LBB2_491
        mov qword[rbp - 96], rdi
        imul rdi, rdi, 36
        mov qword[rbp - 104], rdi
        lea rcx, [archive]
        mov r13d, dword[rdi + rcx + 56]
        mov eax, dword[rdi + rcx + 68]
        mov rdx, qword[rbp - 88]
        lea rsi, [rdx + r13]
        lea r12, [rax + rsi + 60]
        mov qword[source_bytes], r12
        mov ecx, dword[rdi + rcx + 60]
        mov dword[input_size], ecx
        cmp ecx, 4
        jb objtool_LBB2_456
        mov eax, dword[r12]
        cmp eax, 1179403647
        sete bl
        jmp objtool_LBB2_458
objtool_LBB2_456:
        cmp ecx, 2
        jb objtool_LBB2_459
        movzx eax, word[r12]
        xor ebx, ebx
objtool_LBB2_458:
        mov r15b, 1
        cmp ax, -31132
        jne objtool_LBB2_460
        jmp objtool_LBB2_464
objtool_LBB2_459:
        xor ebx, ebx
objtool_LBB2_460:
        mov r14, r13
        mov r13, rsi
        mov qword[rbp - 64], rcx
        call big_object
        test eax, eax
        setne r15b
        test bl, bl
        jne objtool_LBB2_463
        test eax, eax
        mov r10, qword[rbp - 72]
        mov r11, qword[rbp - 64]
        mov r8, qword[rbp - 104]
        mov rsi, r13
        mov r13, r14
        jne objtool_LBB2_464
        mov qword[rbp - 120], r12
        mov al, 1
        lea rdi, [archive]
        cmp byte[r8 + rdi + 89], 0
        mov r9, qword[rbp - 88]
        mov rbx, qword[rbp - 136]
        je objtool_LBB2_475
        jmp objtool_LBB2_500
objtool_LBB2_463:
        mov rsi, r13
        mov r13, r14
objtool_LBB2_464:
        mov eax, dword[input_format]
        cmp eax, 3
        sete cl
        cmp eax, 2
        sete al
        test bl, cl
        jne objtool_LBB2_498
        and al, r15b
        jne objtool_LBB2_498
        mov r12, rsi
        xor edi, edi
        call rewrite_object
        test rax, rax
        jne objtool_LBB2_499
        mov r14, qword[result_bytes]
        mov r11d, dword[used]
        test r15b, r15b
        mov qword[rbp - 120], r14
        je objtool_LBB2_469
        mov ecx, dword[coff_width]
        lea rdi, [archive]
        mov r8, qword[rbp - 104]
        mov byte[r8 + rdi + 88], cl
        lea rax, [r14 + 8]
        lea rdx, [r14 + 48]
        cmp ecx, 20
        cmove rax, rdx
        mov edx, dword[rax]
        mov dword[r8 + rdi + 76], edx
        mov eax, dword[rax + 4]
        mov dword[r8 + rdi + 80], eax
        imul eax, ecx
        add eax, edx
        mov r9, qword[rbp - 88]
        mov r10, qword[rbp - 72]
        mov rbx, qword[rbp - 136]
        jmp objtool_LBB2_472
objtool_LBB2_469:
        mov eax, dword[symtab]
        test rax, rax
        mov r9, qword[rbp - 88]
        mov r10, qword[rbp - 72]
        mov rbx, qword[rbp - 136]
        mov r8, qword[rbp - 104]
        je objtool_LBB2_473
        mov rcx, qword[new_index]
        mov ecx, dword[rcx + 4*rax]
        test rcx, rcx
        je objtool_LBB2_473
        mov rsi, qword[new_sections]
        shl rcx, 6
        mov eax, dword[rsi + rcx + 24]
        lea rdi, [archive]
        mov dword[r8 + rdi + 76], eax
        mov rax, qword[rsi + rcx + 32]
        xor edx, edx
        push 24
        pop r8
        div r8
        mov r8, qword[rbp - 104]
        mov dword[r8 + rdi + 80], eax
        mov eax, dword[rsi + rcx + 40]
        shl rax, 6
        mov eax, dword[rsi + rax + 24]
objtool_LBB2_472:
        mov dword[r8 + rdi + 84], eax
        xor eax, eax
        jmp objtool_LBB2_474
objtool_LBB2_473:
        xor eax, eax
        lea rdi, [archive]
objtool_LBB2_474:
        mov rsi, r12
objtool_LBB2_475:
        lea r14, [r9 + r13]
        add r14, 60
        lea r12, [r8 + rdi]
        add r12, 68
        mov ecx, dword[archive+48]
        mov r13d, r11d
        neg r13d
        and r13d, 7
        test ecx, ecx
        cmove r13d, ecx
        test al, al
        mov eax, 0
        cmovne r13d, eax
        mov edx, dword[r12]
        test edx, edx
        cmove r14, rsi
        cmp dword[archive+44], 0
        je objtool_LBB2_477
        mov eax, dword[r8 + rdi + 72]
        push 4
        pop rdx
        sub edx, r10d
        sub edx, eax
        and edx, 7
        add edx, eax
        mov dword[r12], edx
objtool_LBB2_477:
        add edx, r13d
        add edx, r11d
        mov eax, edx
        and eax, 1
        lea r15d, [rax + rdx]
        add r15d, 60
        mov eax, 67108864
        sub eax, r10d
        cmp r15d, eax
        ja objtool_LBB2_497
        mov qword[rbp - 64], r11
        lea rax, [archive]
        mov dword[r8 + rax + 64], r10d
        mov rax, qword[ar_stage]
        mov qword[rbp - 168], rax
        add rbx, rax
        mov rdi, rbx
        call ar_header
        cmp dword[r12], 0
        je objtool_LBB2_486
        mov qword[rbp - 136], r14
        mov rdi, rbx
        lea rsi, [objtool_L_str_101]
        mov r14, rbx
        push 3
        pop rbx
        mov rdx, rbx
        call memcpy
        lea rdi, [r14 + 3]
        mov rax, rbx
        mov rbx, r14
objtool_LBB2_480:
        cmp rax, 16
        je objtool_LBB2_482
        mov byte[rbx + rax], 32
        inc rax
        jmp objtool_LBB2_480
objtool_LBB2_482:
        mov esi, dword[r12]
        call ar_decimal
        lea rdi, [rbx + 60]
        lea rax, [archive]
        mov rcx, qword[rbp - 104]
        mov r14d, dword[rcx + rax + 72]
        mov rsi, qword[rbp - 136]
        mov rdx, r14
        call memcpy
        lea rax, [rbx + r14]
        add rax, 60
        mov ecx, dword[r12]
        sub ecx, r14d
        xor edx, edx
        mov rsi, qword[rbp - 64]
objtool_LBB2_483:
        cmp rcx, rdx
        je objtool_LBB2_485
        mov byte[rax + rdx], 0
        inc rdx
        jmp objtool_LBB2_483
objtool_LBB2_485:
        mov eax, dword[r12]
        jmp objtool_LBB2_487
objtool_LBB2_486:
        xor eax, eax
        mov rsi, qword[rbp - 64]
objtool_LBB2_487:
        mov eax, eax
        lea rdi, [rbx + rax]
        add rdi, 60
        mov r14, rbx
        mov ebx, esi
        mov rsi, qword[rbp - 120]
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
        mov rsi, qword[rbp - 72]
        mov rdi, qword[rbp - 96]
objtool_LBB2_488:
        cmp rcx, rdx
        je objtool_LBB2_490
        mov byte[rax + rdx], 10
        inc rdx
        jmp objtool_LBB2_488
objtool_LBB2_490:
        add r15d, esi
        inc rdi
        mov ecx, r15d
        jmp objtool_LBB2_453
objtool_LBB2_491:
        mov r15, qword[result_bytes]
        mov rdi, r15
        lea rsi, [objtool_L_str_90]
        push 8
        pop rdx
        call memcpy
        cmp qword[archive], 0
        mov r14d, ebx
        je objtool_LBB2_566
        test byte[all], 1
        mov r14d, ebx
        jne objtool_LBB2_566
        cmp dword[dwo], 2
        mov r14d, ebx
        je objtool_LBB2_566
        mov eax, dword[archive+28]
        mov qword[rbp - 152], rax
        lea rdi, [r15 + 8]
        mov ecx, dword[archive+36]
        mov qword[rbp - 128], rcx
        mov edx, dword[archive+32]
        test rax, rax
        mov qword[rbp - 240], r15
        mov qword[rbp - 192], rdi
        je objtool_LBB2_496
        mov rbx, qword[rbp - 88]
        lea r14, [rbx + 8]
        add edx, 60
        mov rsi, r14
        call memcpy
        mov edx, dword[archive+32]
        mov eax, edx
        and eax, 7
        cmp eax, 4
        jne objtool_LBB2_501
objtool_LBB2_496:
        lea rcx, [archive]
        jmp objtool_LBB2_510
objtool_LBB2_497:
        lea rbx, [objtool_L_str_100]
        jmp objtool_LBB2_427
objtool_LBB2_498:
        lea rbx, [objtool_L_str_98]
        jmp objtool_LBB2_427
objtool_LBB2_499:
        mov rbx, rax
        jmp objtool_LBB2_427
objtool_LBB2_500:
        lea rbx, [objtool_L_str_99]
        jmp objtool_LBB2_427
objtool_LBB2_501:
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
objtool_LBB2_502:
        mov rax, rdx
        sub rdx, 1
        jb objtool_LBB2_506
        movzx esi, byte[rcx + rax]
        cmp rsi, 47
        ja objtool_LBB2_505
        mov rdi, 140741783322625
        bt rdi, rsi
        jb objtool_LBB2_502
objtool_LBB2_505:
        lea rbx, [objtool_L_str_102]
        cmp eax, 20
        ja objtool_LBB2_427
objtool_LBB2_506:
        mov dword[archive+32], 20
        lea rdi, [r15 + 68]
        xor ecx, ecx
objtool_LBB2_507:
        cmp rcx, 20
        je objtool_LBB2_509
        mov byte[rdi + rcx], 0
        inc rcx
        jmp objtool_LBB2_507
objtool_LBB2_509:
        mov edx, eax
        mov rsi, r14
        call memcpy
        mov rdi, qword[rbp - 192]
        lea rsi, [objtool_L_str_109]
        push 16
        pop rdx
        call memcpy
        mov edx, dword[archive+32]
        lea rcx, [archive]
        mov r15, qword[rbp - 240]
objtool_LBB2_510:
        mov eax, edx
        add rax, r15
        add rax, 68
        mov qword[rbp - 208], rax
        mov rax, qword[new_symbols]
        mov qword[rbp - 120], rax
        mov rax, qword[rbp - 168]
        add rax, 60
        mov qword[rbp - 160], rax
        mov eax, dword[archive+24]
        mov qword[rbp - 184], rax
        xor edx, edx
        xor r12d, r12d
        xor eax, eax
        mov qword[rbp - 64], rax
objtool_LBB2_511:
        cmp rdx, qword[rbp - 184]
        jae objtool_LBB2_542
        mov qword[rbp - 144], rdx
        imul rax, rdx, 36
        lea r14, [rax + rcx]
        add r14, 64
        mov eax, dword[r14]
        mov ecx, dword[r14 + 4]
        add rax, qword[rbp - 160]
        add rcx, rax
        mov r15d, dword[r14 + 12]
        add r15, rcx
        mov eax, dword[r14 + 20]
        add rax, rcx
        mov qword[rbp - 104], rax
        mov r8d, dword[r14 + 16]
        xor r13d, r13d
        mov dword[rbp - 96], r8d
objtool_LBB2_513:
        cmp r13d, r8d
        jae objtool_LBB2_536
        movzx eax, byte[r14 + 24]
        test eax, eax
        je objtool_LBB2_517
        mov edi, r13d
        imul edi, eax
        add rdi, r15
        cmp eax, 20
        jne objtool_LBB2_523
        mov ecx, dword[rdi + 12]
        push -2
        pop rdx
        jmp objtool_LBB2_524
objtool_LBB2_517:
        mov eax, r13d
        inc r13d
        imul rax, rax, 24
        cmp word[r15 + rax + 6], 0
        je objtool_LBB2_533
        movzx ecx, byte[r15 + rax + 4]
        mov edx, ecx
        and edx, 15
        cmp edx, 3
        je objtool_LBB2_533
        cmp edx, 4
        je objtool_LBB2_533
        shr ecx, 4
        cmp ecx, 10
        ja objtool_LBB2_533
        mov edx, 1030
        bt edx, ecx
        jae objtool_LBB2_533
        add rax, r15
        mov ebx, dword[rax]
        add rbx, qword[rbp - 104]
        jmp objtool_LBB2_529
objtool_LBB2_523:
        movzx ecx, word[rdi + 12]
        mov edx, 65534
objtool_LBB2_524:
        movzx esi, byte[rax + rdi - 1]
        add r13d, esi
        inc r13d
        add eax, -2
        cmp byte[rdi + rax], 2
        jne objtool_LBB2_533
        cmp ecx, edx
        je objtool_LBB2_533
        test ecx, ecx
        jne objtool_LBB2_528
        cmp dword[rdi + 8], 0
        je objtool_LBB2_533
objtool_LBB2_528:
        mov rsi, qword[rbp - 104]
        mov edx, dword[rsi]
        lea rcx, [rbp - 220]
        call coff_symbol
        mov rbx, rax
        test rax, rax
        je objtool_LBB2_537
objtool_LBB2_529:
        cmp byte[rbx], 0
        je objtool_LBB2_534
        mov rdi, rbx
        call length
        mov rdi, r12
        add r12d, eax
        inc r12d
        cmp r12d, 67108864
        mov rcx, qword[rbp - 64]
        ja objtool_LBB2_537
        cmp ecx, 8388608
        je objtool_LBB2_537
        inc eax
        mov rdx, rcx
        mov ecx, edx
        inc edx
        mov qword[rbp - 64], rdx
        mov edx, dword[r14]
        mov rsi, qword[rbp - 120]
        mov dword[rsi + 8*rcx], edi
        mov dword[rsi + 8*rcx + 4], edx
        mov edi, edi
        add rdi, qword[rbp - 88]
        mov edx, eax
        mov rsi, rbx
        call memcpy
        jmp objtool_LBB2_535
objtool_LBB2_533:
        jmp objtool_LBB2_513
objtool_LBB2_534:
objtool_LBB2_535:
        mov r8d, dword[rbp - 96]
        jmp objtool_LBB2_513
objtool_LBB2_536:
        mov rdx, qword[rbp - 144]
        inc rdx
        lea rcx, [archive]
        jmp objtool_LBB2_511
objtool_LBB2_537:
        lea rbx, [objtool_L_str_102]
        jmp objtool_LBB2_427
objtool_LBB2_538:
        lea rbx, [objtool_L_str_96]
        cmp r13, qword[rbp - 72]
        jb objtool_LBB2_427
        cmp r15d, r14d
        je objtool_LBB2_447
        inc r15d
        lea rbx, [objtool_L_str_96]
        cmp r15d, r14d
        jne objtool_LBB2_427
        mov rcx, rax
        xor eax, eax
        cmp byte[rcx + r12], 0
        sete al
        jmp objtool_LBB2_446
objtool_LBB2_542:
        mov rax, qword[rbp - 64]
        lea r14d, [rax + 1]
        mov rcx, qword[rbp - 152]
        lea edx, [rcx + rcx]
        test rcx, rcx
        mov eax, r14d
        cmove eax, dword[rbp - 128]
        mov dword[rbp - 184], edx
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
        lea rbx, [objtool_L_str_102]
        cmp edi, 67108864
        mov rsi, qword[rbp - 72]
        ja objtool_LBB2_427
        add eax, edx
        mov ecx, 67108796
        sub ecx, eax
        lea rbx, [objtool_L_str_102]
        cmp ecx, esi
        jb objtool_LBB2_427
        mov dword[rbp - 160], edi
        mov rax, qword[rbp - 152]
        test rax, rax
        mov rdi, qword[rbp - 192]
        mov rsi, rdi
        cmove rsi, rax
        mov r15, rdi
        call ar_header
        cmp dword[archive+40], 0
        mov eax, dword[rbp - 64]
        mov qword[rbp - 144], rax
        je objtool_LBB2_551
        mov rax, qword[rbp - 64]
        mov ebx, eax
        shr ebx, 1
objtool_LBB2_546:
        dec ebx
        cmp ebx, -1
        je objtool_LBB2_548
        mov rdi, qword[rbp - 120]
        mov esi, ebx
        mov rdx, qword[rbp - 64]
        mov rcx, qword[rbp - 88]
        call ar_sift
        jmp objtool_LBB2_546
objtool_LBB2_548:
        mov rbx, qword[rbp - 144]
objtool_LBB2_549:
        cmp rbx, 2
        jb objtool_LBB2_551
        mov rdi, qword[rbp - 120]
        mov rax, qword[rdi]
        dec rbx
        mov ecx, ebx
        mov rdx, qword[rdi + 8*rcx]
        mov qword[rdi], rdx
        mov qword[rdi + 8*rcx], rax
        xor esi, esi
        mov edx, ebx
        mov rcx, qword[rbp - 88]
        call ar_sift
        jmp objtool_LBB2_549
objtool_LBB2_551:
        mov eax, r14d
        mov qword[rbp - 96], rax
        cmp qword[rbp - 152], 0
        je objtool_LBB2_553
        mov edx, dword[archive+52]
        mov rcx, qword[rbp - 64]
        imul ecx, dword[rbp - 184]
        mov r14, qword[rbp - 208]
        mov rdi, r14
        mov rbx, qword[rbp - 152]
        mov esi, ebx
        call ar_store
        mov rax, qword[rbp - 96]
        lea rdi, [r14 + rax]
        sub rdi, rbx
        mov edx, dword[archive+52]
        mov esi, ebx
        mov rcx, qword[rbp - 232]
        call ar_store
        mov qword[rbp - 192], rbx
        jmp objtool_LBB2_556
objtool_LBB2_553:
        cmp dword[rbp - 128], 8
        jne objtool_LBB2_555
        mov rdi, r15
        lea rsi, [objtool_L_str_103]
        push 7
        pop rdx
        call memcpy
objtool_LBB2_555:
        mov rdi, qword[rbp - 208]
        mov rsi, qword[rbp - 128]
        xor edx, edx
        mov rcx, qword[rbp - 64]
        call ar_store
        xor eax, eax
        mov qword[rbp - 192], rax
objtool_LBB2_556:
        mov rcx, qword[rbp - 208]
        mov rax, qword[rbp - 192]
        add rax, rcx
        mov qword[rbp - 272], rax
        mov rax, qword[rbp - 128]
        add rax, rcx
        mov qword[rbp - 264], rax
        add qword[rbp - 96], rcx
        xor r12d, r12d
        mov eax, dword[archive+52]
        mov dword[rbp - 208], eax
        mov dword[rbp - 64], 0
        xor r13d, r13d
        xor r15d, r15d
objtool_LBB2_557:
        cmp qword[rbp - 144], r13
        je objtool_LBB2_562
        mov rax, qword[rbp - 120]
        mov r14d, dword[rax + 8*r13 + 4]
        add r14d, dword[rbp - 160]
        mov rsi, qword[rbp - 152]
        test rsi, rsi
        je objtool_LBB2_560
        mov qword[rbp - 104], r13
        mov r13d, r12d
        add r13, qword[rbp - 272]
        mov rdi, r13
        mov ebx, dword[rbp - 208]
        mov edx, ebx
        mov ecx, r15d
        call ar_store
        add r13, qword[rbp - 192]
        mov rdi, r13
        mov r13, qword[rbp - 104]
        mov rsi, qword[rbp - 152]
        mov edx, ebx
        jmp objtool_LBB2_561
objtool_LBB2_560:
        mov edi, dword[rbp - 64]
        add rdi, qword[rbp - 264]
        mov rsi, qword[rbp - 128]
        xor edx, edx
objtool_LBB2_561:
        mov ecx, r14d
        call ar_store
        mov rax, qword[rbp - 120]
        mov r14d, dword[rax + 8*r13]
        add r14, qword[rbp - 88]
        mov rdi, r14
        call length
        mov rbx, r13
        mov r13d, eax
        lea edx, [r13 + 1]
        mov edi, r15d
        add rdi, qword[rbp - 96]
        mov rsi, r14
        call memcpy
        add r15d, r13d
        inc r15d
        mov r13, rbx
        inc r13
        mov eax, dword[rbp - 64]
        add eax, dword[rbp - 128]
        mov dword[rbp - 64], eax
        add r12d, dword[rbp - 184]
        jmp objtool_LBB2_557
objtool_LBB2_562:
        mov eax, dword[rbp - 232]
        mov rdx, qword[rbp - 96]
        add rdx, rax
        mov rcx, qword[rbp - 256]
        add ecx, dword[rbp - 248]
        sub ecx, dword[archive+32]
        xor eax, eax
objtool_LBB2_563:
        cmp rcx, rax
        je objtool_LBB2_565
        mov byte[rdx + rax], 0
        inc rax
        jmp objtool_LBB2_563
objtool_LBB2_565:
        mov r15, qword[rbp - 240]
        mov r14d, dword[rbp - 160]
objtool_LBB2_566:
        mov eax, 67108864
        sub eax, r14d
        lea rbx, [objtool_L_str_102]
        mov rcx, qword[rbp - 72]
        cmp eax, ecx
        jb objtool_LBB2_427
        mov eax, r14d
        add r15, rax
        mov rdi, r15
        mov rsi, qword[rbp - 168]
        mov rdx, qword[rbp - 136]
        mov rbx, rcx
        call memcpy
        add ebx, r14d
        mov dword[used], ebx
        xor ebx, ebx
        jmp objtool_LBB2_427
objtool_LBB2_568:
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
        mov dword[rbp - 172], eax
        jmp objtool_LBB2_252
objtool_LBB2_569:
        cmp eax, 2
        jne objtool_LBB2_572
        mov dword[file_count], 1
        mov rax, qword[files+8]
        mov qword[output_path], rax
        jmp objtool_LBB2_573
objtool_LBB2_571:
        lea rdi, [objtool_L_str_8]
        jmp objtool_LBB2_251
objtool_LBB2_572:
        jg objtool_LBB2_249
objtool_LBB2_573:
        push 1
        pop r12
        cmp byte[all], 0
        jne objtool_LBB2_575
        test byte[unused], 1
        je objtool_LBB2_249
objtool_LBB2_575:
        mov byte[debug], 1
        jmp objtool_LBB2_249
objtool_LBB2_576:
        lea rax, [objtool_L_str_75]
        mov qword[option_error], rax
        jmp objtool_LBB2_248
objtool_LBB2_577:
        cmp dword[rbp - 48], 6
        lea rax, [objtool_L_str_67]
        lea rcx, [objtool_L_str_68]
        cmove rcx, rax
        cmp dword[rbp - 56], 0
        mov qword[option_error], rcx
        lea rax, [objtool_L_str_1]
        lea r13, [objtool_L_str]
        cmove r13, rax
        jmp objtool_LBB2_250
objtool_LBB2_578:
        xor r12d, r12d
        jmp objtool_LBB2_248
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
        lea rsi, [objtool_L_str_63]
        call same
        test eax, eax
        je objtool_LBB7_3
        push 1
        jmp objtool_LBB7_2
objtool_LBB7_3:
        lea rsi, [objtool_L_str_64]
        mov rdi, rbx
        call same
        test eax, eax
        je objtool_LBB7_5
        push 2
        jmp objtool_LBB7_2
objtool_LBB7_5:
        lea rsi, [objtool_L_str_65]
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
        lea rsi, [objtool_L_str_66]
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
        lea rax, [objtool_L_str_78]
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
        lea rsi, [objtool_L_str_79]
        call same
        test eax, eax
        je objtool_LBB10_37
        or r12d, 2
        jmp objtool_LBB10_33
objtool_LBB10_37:
        mov rdi, r13
        lea rsi, [objtool_L_str_80]
        call same
        test eax, eax
        je objtool_LBB10_39
        or r12d, 4
        jmp objtool_LBB10_33
objtool_LBB10_39:
        mov rdi, r13
        lea rsi, [objtool_L_str_81]
        call same
        test eax, eax
        je objtool_LBB10_41
        or dword[rbp - 48], 1
        jmp objtool_LBB10_33
objtool_LBB10_41:
        mov rdi, r13
        lea rsi, [objtool_L_str_82]
        call same
        test eax, eax
        je objtool_LBB10_43
        or dword[rbp - 48], 2
        jmp objtool_LBB10_33
objtool_LBB10_43:
        mov rdi, r13
        lea rsi, [objtool_L_str_83]
        call same
        test eax, eax
        jne objtool_LBB10_33
        mov rdi, r13
        lea rsi, [objtool_L_str_84]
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
        lea rcx, [objtool_L_str_75]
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
        lea rax, [objtool_L_str_76]
        jmp objtool_LBB13_12
objtool_LBB13_11:
        lea rax, [objtool_L_str_77]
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
        je objtool_LBB16_15
        cmp ecx, dword[rule_count]
        jne objtool_LBB16_15
        test byte[elf_rules], 1
        jne objtool_LBB16_15
        cmp qword[symbol_prefix], 0
        jne objtool_LBB16_15
        cmp qword[section_prefix], 0
        jne objtool_LBB16_15
        cmp qword[alloc_prefix], 0
        jne objtool_LBB16_15
        test byte[all], 1
        jne objtool_LBB16_15
        test byte[debug], 1
        jne objtool_LBB16_15
        test byte[unused], 1
        jne objtool_LBB16_15
        test byte[locals], 1
        jne objtool_LBB16_15
        test byte[temporary], 1
        jne objtool_LBB16_15
        cmp dword[dwo], 0
        jne objtool_LBB16_15
        test byte[debug_only], 1
        jne objtool_LBB16_15
        mov ecx, dword[output_format]
        cmp ecx, 1
        je objtool_LBB16_15
        xor eax, eax
        cmp ecx, 3
        setne al
objtool_LBB16_15:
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
        sub rsp, 280
        mov qword[rbp - 48], rdi
        mov ecx, dword[rule_count]
        xor eax, eax
        test ecx, ecx
        cmovle ecx, eax
        imul rcx, rcx, 48
        lea rdx, [rules]
objtool_LBB17_1:
        cmp rcx, rax
        je objtool_LBB17_3
        and word[rax + rdx + 44], 0
        add rax, 48
        jmp objtool_LBB17_1
objtool_LBB17_3:
        and dword[sec_count], 0
        and dword[shstrings], 0
        and dword[shndx], 0
        and dword[strtab], 0
        and dword[symtab], 0
        and dword[symcount], 0
        and dword[used], 0
        mov ebx, dword[input_size]
        cmp rbx, 4
        jae objtool_LBB17_5
        xor eax, eax
        jmp objtool_LBB17_6
objtool_LBB17_5:
        mov rax, qword[source_bytes]
        cmp dword[rax], 1179403647
        sete al
objtool_LBB17_6:
        mov ecx, dword[input_format]
        mov r14, 4294967296
        cmp ecx, 2
        je objtool_LBB17_19
        cmp ecx, 1
        jne objtool_LBB17_18
        xor eax, eax
        lea rcx, [hdr]
objtool_LBB17_9:
        cmp rax, 64
        je objtool_LBB17_11
        mov byte[rax + rcx], 0
        inc rax
        jmp objtool_LBB17_9
objtool_LBB17_11:
        lea rdi, [hdr]
        lea rsi, [objtool_L_str_123]
        push 7
        pop rdx
        call memcpy
        mov rax, 4299030529
        mov qword[hdr+16], rax
        mov ax, 64
        mov word[hdr+58], ax
        mov word[hdr+52], ax
        mov dword[sec_count], 5
        mov dword[shstrings], 4
        call section_tables
        test eax, eax
        je objtool_LBB17_46
        mov dword[symtab], 2
        mov dword[strtab], 3
        mov dword[symcount], 4
        mov rax, qword[sections]
        mov ecx, dword[input_size]
        mov qword[rax + 64], r14
        mov qword[rax + 72], 3
        xorps xmm0, xmm0
        movups dqword[rax + 80], xmm0
        mov qword[rbp - 64], rcx
        mov qword[rax + 96], rcx
        and qword[rax + 104], 0
        push 1
        pop rcx
        mov qword[rax + 112], rcx
        and qword[rax + 120], 0
        mov rdx, 8589934592
        mov qword[rax + 128], rdx
        movups dqword[rax + 136], xmm0
        and qword[rax + 152], 0
        mov qword[rax + 160], 96
        mov rdx, 4294967299
        mov qword[rax + 168], rdx
        mov qword[rax + 176], 8
        mov qword[rax + 184], 24
        mov rdx, 12884901888
        mov qword[rax + 256], rdx
        movups dqword[rax + 264], xmm0
        movups dqword[rax + 280], xmm0
        and qword[rax + 296], 0
        mov qword[rax + 304], rcx
        and qword[rax + 312], 0
        mov rcx, qword[rax + 256]
        mov qword[rax + 192], rcx
        mov rcx, qword[rax + 264]
        mov qword[rax + 200], rcx
        movups xmm0, dqword[rax + 272]
        movups xmm1, dqword[rax + 288]
        movups dqword[rax + 208], xmm0
        movups dqword[rax + 224], xmm1
        mov rcx, qword[rax + 304]
        mov qword[rax + 240], rcx
        mov rcx, qword[rax + 312]
        mov qword[rax + 248], rcx
        mov rax, qword[names]
        lea rcx, [objtool_L_str_124]
        mov qword[rax + 8], rcx
        lea rcx, [objtool_L_str_125]
        mov qword[rax + 16], rcx
        lea rcx, [objtool_L_str_126]
        mov qword[rax + 24], rcx
        lea rcx, [objtool_L_str_127]
        mov qword[rax + 32], rcx
        mov rax, qword[source_bytes]
        mov rcx, qword[payload]
        mov qword[rcx + 8], rax
        lea rax, [resource_sym]
        mov qword[rbp - 80], rcx
        mov qword[rcx + 16], rax
        lea rax, [objtool_L_str_128]
        mov qword[resource_name], rax
        xor r12d, r12d
        push 95
        pop r15
objtool_LBB17_13:
        cmp r12, 3
        je objtool_LBB17_210
        imul rbx, r12, 4120
        lea r14, [resource_keys]
        lea rdi, [r14 + rbx]
        mov qword[rbp - 56], rdi
        lea rsi, [objtool_L_str_129]
        push 8
        pop rdx
        call memcpy
        add r14, rbx
        add r14, 8
        mov rax, qword[rbp - 48]
objtool_LBB17_15:
        mov cl, byte[rax]
        test cl, cl
        je objtool_LBB17_17
        lea edx, [rcx - 48]
        movzx esi, cl
        and cl, -33
        add cl, -65
        cmp cl, 26
        mov ecx, r15d
        cmovb ecx, esi
        cmp dl, 10
        cmovb ecx, esi
        mov byte[r14], cl
        inc r14
        inc rax
        jmp objtool_LBB17_15
objtool_LBB17_17:
        cmp r12, 1
        lea rbx, [objtool_L_str_132]
        lea rax, [objtool_L_str_131]
        cmove rbx, rax
        test r12, r12
        lea rax, [objtool_L_str_130]
        cmove rbx, rax
        mov r13, qword[rbp - 64]
        cmove r13, r12
        mov rdi, rbx
        call length
        lea edx, [rax + 1]
        mov rdi, r14
        mov rsi, rbx
        call memcpy
        lea rax, [r12 + 1]
        lea rcx, [resource_name]
        mov rdx, qword[rbp - 56]
        mov qword[rcx + 8*r12 + 8], rdx
        imul rcx, rax, 24
        xor edx, edx
        cmp r12, 2
        setne dl
        shl edx, 4
        lea rsi, [resource_sym]
        and dword[rcx + rsi], 0
        add edx, -15
        mov word[rcx + rsi + 4], 16
        mov word[rcx + rsi + 6], dx
        mov qword[rcx + rsi + 8], r13
        and qword[rcx + rsi + 16], 0
        mov r12, rax
        jmp objtool_LBB17_13
objtool_LBB17_18:
        test ecx, ecx
        sete cl
        and cl, al
        cmp cl, 1
        jne objtool_LBB17_35
objtool_LBB17_19:
        lea r13, [objtool_L_str_111]
        cmp ebx, 64
        jb objtool_LBB17_513
        mov r15, qword[source_bytes]
        lea r14, [hdr]
        push 64
        pop rdx
        mov rdi, r14
        mov rsi, r15
        call memcpy
        lea rsi, [objtool_L_str_123]
        mov rdi, r14
        call starts
        test eax, eax
        je objtool_LBB17_513
        cmp word[hdr+18], 62
        jne objtool_LBB17_513
        cmp dword[hdr+20], 1
        jne objtool_LBB17_513
        cmp word[hdr+52], 64
        jne objtool_LBB17_513
        cmp word[hdr+58], 64
        jne objtool_LBB17_513
        movzx r12d, word[hdr+60]
        cmp r12w, -257
        ja objtool_LBB17_513
        mov r14, qword[hdr+40]
        cmp r14, 64
        jb objtool_LBB17_513
        mov eax, r14d
        and eax, 7
        jne objtool_LBB17_513
        sub rbx, r14
        jb objtool_LBB17_513
        cmp rbx, 64
        jb objtool_LBB17_513
        movzx r13d, word[hdr+16]
        cmp r13w, 1
        je objtool_LBB17_33
        call dump_only
        test eax, eax
        sete al
        cmp dword[output_format], 1
        setne cl
        add r13d, -4
        cmp r13w, -2
        jb objtool_LBB17_34
        and al, cl
        jne objtool_LBB17_34
objtool_LBB17_33:
        add r15, r14
        lea r14, [rbp - 320]
        push 64
        pop rdx
        mov rdi, r14
        mov rsi, r15
        call memcpy
        cmp dword[r14 + 4], 0
        je objtool_LBB17_54
objtool_LBB17_34:
        lea r13, [objtool_L_str_111]
        jmp objtool_LBB17_513
objtool_LBB17_35:
        xor r14d, r14d
        mov r12d, 0
        cmp ebx, 64
        jb objtool_LBB17_37
        mov rax, qword[source_bytes]
        cmp word[rax], 23117
        sete r12b
objtool_LBB17_37:
        call big_object
        mov r15d, eax
        test r12b, r12b
        je objtool_LBB17_42
        mov rax, qword[source_bytes]
        mov r14d, dword[rax + 60]
        lea r13, [objtool_L_str_112]
        cmp ebx, r14d
        jb objtool_LBB17_513
        mov rcx, rbx
        sub rcx, r14
        cmp rcx, 24
        jb objtool_LBB17_513
        cmp dword[rax + r14], 17744
        jne objtool_LBB17_513
        add r14d, 4
objtool_LBB17_42:
        xor ecx, ecx
        test r15d, r15d
        setne cl
        push 20
        pop rdx
        push 56
        pop rax
        cmove eax, edx
        mov dword[coff_header], eax
        lea ecx, [2*rcx + 18]
        mov dword[coff_width], ecx
        lea r13, [objtool_L_str_112]
        cmp ebx, r14d
        jb objtool_LBB17_513
        mov r9d, r14d
        mov rcx, rbx
        sub rcx, r9
        cmp rcx, rax
        jb objtool_LBB17_513
        mov rcx, qword[source_bytes]
        lea r14, [rcx + r9]
        add rcx, r9
        add rcx, 6
        test r15d, r15d
        cmove rcx, r14
        movzx r13d, word[rcx]
        je objtool_LBB17_47
        mov r10d, dword[r14 + 44]
        xor ecx, ecx
        jmp objtool_LBB17_48
objtool_LBB17_46:
        lea r13, [objtool_L_str_110]
        jmp objtool_LBB17_513
objtool_LBB17_47:
        movzx r10d, word[r14 + 2]
        movzx ecx, word[r14 + 16]
objtool_LBB17_48:
        cmp r13w, -31132
        setne dl
        cmp r13w, 332
        setne sil
        test dl, sil
        jne objtool_LBB17_70
        test r10d, r10d
        je objtool_LBB17_70
        test r15d, r15d
        je objtool_LBB17_56
        xor edx, edx
        lea rsi, [coff_read.uuid]
objtool_LBB17_52:
        cmp rdx, 16
        je objtool_LBB17_66
        mov dil, byte[r14 + rdx + 12]
        lea r8, [rdx + 1]
        cmp dil, byte[rdx + rsi]
        mov rdx, r8
        je objtool_LBB17_52
        jmp objtool_LBB17_70
objtool_LBB17_54:
        movzx eax, r12w
        mov dword[sec_count], eax
        mov rcx, qword[rbp - 288]
        test eax, eax
        je objtool_LBB17_71
        test rcx, rcx
        jne objtool_LBB17_34
        jmp objtool_LBB17_73
objtool_LBB17_56:
        cmp r10d, 65280
        setb dl
        or dl, r12b
        cmp dl, 1
        jne objtool_LBB17_70
objtool_LBB17_57:
        add r9d, eax
        add r9d, ecx
        cmp ebx, r9d
        jb objtool_LBB17_70
        mov eax, r10d
        imul rax, rax, 40
        sub rbx, r9
        cmp rbx, rax
        jb objtool_LBB17_70
        test r12b, r12b
        je objtool_LBB17_62
        cmp ecx, 2
        jb objtool_LBB17_70
        xor eax, eax
        cmp r13w, -31132
        sete al
        movzx ecx, word[r14 + 20]
        shl eax, 8
        add eax, 267
        cmp eax, ecx
        jne objtool_LBB17_70
objtool_LBB17_62:
        mov qword[rbp - 104], r9
        mov qword[rbp - 64], r10
        lea ebx, [r10 + 1]
        mov dword[original_count], ebx
        imul edi, ebx, 101
        call section_workspace
        test eax, eax
        je objtool_LBB17_70
        mov eax, ebx
        mov rcx, rax
        shl rcx, 6
        add rcx, qword[sections]
        mov qword[names], rcx
        lea rcx, [rcx + 8*rax]
        mov qword[payload], rcx
        mov qword[rbp - 80], rcx
        lea rcx, [rcx + 8*rax]
        mov qword[coff_original], rcx
        lea rcx, [rcx + 8*rax]
        mov qword[coff_index], rcx
        lea rdx, [rcx + 4*rax]
        mov qword[coff_names], rdx
        shl rax, 2
        xor edx, edx
        mov r8, qword[rbp - 104]
        mov r9, qword[rbp - 64]
objtool_LBB17_64:
        cmp rax, rdx
        je objtool_LBB17_93
        mov byte[rcx + rdx], 0
        inc rdx
        jmp objtool_LBB17_64
objtool_LBB17_66:
        cmp dword[r14 + 28], 0
        jne objtool_LBB17_70
        cmp dword[r14 + 32], 0
        jne objtool_LBB17_70
        cmp dword[r14 + 36], 0
        jne objtool_LBB17_70
        cmp dword[r14 + 40], 0
        je objtool_LBB17_57
objtool_LBB17_70:
        lea r13, [objtool_L_str_112]
        jmp objtool_LBB17_513
objtool_LBB17_71:
        lea rax, [rcx - 1048577]
        cmp rax, -983297
        jb objtool_LBB17_34
        mov dword[sec_count], ecx
        mov eax, ecx
objtool_LBB17_73:
        movzx ecx, word[hdr+62]
        mov dword[shstrings], ecx
        cmp ecx, 65535
        je objtool_LBB17_76
        cmp cx, -257
        ja objtool_LBB17_34
        cmp dword[rbp - 280], 0
        je objtool_LBB17_78
        jmp objtool_LBB17_34
objtool_LBB17_76:
        mov ecx, dword[rbp - 280]
        cmp ecx, 65280
        jb objtool_LBB17_34
        mov dword[shstrings], ecx
objtool_LBB17_78:
        cmp ecx, eax
        jae objtool_LBB17_34
        cmp eax, 2
        jb objtool_LBB17_34
        test ecx, ecx
        je objtool_LBB17_34
        mov eax, eax
        shl rax, 6
        cmp rbx, rax
        jb objtool_LBB17_34
        call section_tables
        test eax, eax
        je objtool_LBB17_34
        mov r14, qword[sections]
        mov rbx, qword[source_bytes]
        mov rsi, qword[hdr+40]
        add rsi, rbx
        mov r13d, dword[sec_count]
        mov rdx, r13
        shl rdx, 6
        mov rdi, r14
        call memcpy
        mov eax, dword[input_size]
        mov rcx, qword[payload]
        mov qword[rbp - 80], rcx
        mov qword[rbp - 64], r14
        lea rcx, [r14 + 112]
        push 1
        pop rdx
objtool_LBB17_84:
        cmp rdx, r13
        jae objtool_LBB17_135
        cmp dword[rcx - 8], r13d
        jae objtool_LBB17_34
        mov rsi, qword[rcx]
        lea rdi, [rsi - 1]
        test rsi, rdi
        jne objtool_LBB17_34
        cmp dword[rcx - 44], 8
        jne objtool_LBB17_89
        xor esi, esi
        jmp objtool_LBB17_92
objtool_LBB17_89:
        mov rsi, qword[rcx - 24]
        mov rdi, rax
        sub rdi, rsi
        jb objtool_LBB17_34
        cmp rdi, qword[rcx - 16]
        jb objtool_LBB17_34
        add rsi, rbx
objtool_LBB17_92:
        mov rdi, qword[rbp - 80]
        mov qword[rdi + 8*rdx], rsi
        inc rdx
        add rcx, 64
        jmp objtool_LBB17_84
objtool_LBB17_93:
        movzx eax, r12b
        inc eax
        lea rcx, [r14 + 48]
        add r14, 8
        test r15d, r15d
        xorps xmm0, xmm0
        movups dqword[hdr], xmm0
        mov word[hdr+16], ax
        mov word[hdr+18], r13w
        movups dqword[hdr+20], xmm0
        movups dqword[hdr+36], xmm0
        movups dqword[hdr+48], xmm0
        cmovne r14, rcx
        mov eax, dword[r14]
        mov edx, dword[r14 + 4]
        mov ecx, dword[coff_width]
        imul rdx, rcx
        add rdx, rax
        mov qword[rbp - 168], rdx
        imul eax, r9d, 40
        add eax, r8d
        mov dword[rbp - 152], eax
        xor ebx, ebx
        push 1
        pop r11
objtool_LBB17_94:
        cmp r11d, r9d
        ja objtool_LBB17_183
        mov rcx, qword[source_bytes]
        lea r9, [rcx + r8]
        imul r13d, r11d, 40
        add r13d, -40
        mov edi, dword[r13 + r9 + 16]
        mov edx, dword[r13 + r9 + 20]
        mov r8d, dword[r13 + r9 + 36]
        test rdx, rdx
        je objtool_LBB17_100
        mov eax, dword[input_size]
        cmp eax, edx
        jb objtool_LBB17_70
        sub rax, rdx
        cmp rax, rdi
        jb objtool_LBB17_70
        test edi, edi
        je objtool_LBB17_100
        cmp edx, dword[rbp - 152]
        jb objtool_LBB17_70
objtool_LBB17_100:
        test edi, edi
        je objtool_LBB17_102
        mov eax, r8d
        and eax, 128
        or eax, edx
        je objtool_LBB17_70
objtool_LBB17_102:
        add r13, r9
        test r12b, r12b
        mov qword[rbp - 80], rcx
        mov dword[rbp - 56], r8d
        mov qword[rbp - 112], rdx
        mov qword[rbp - 96], r9
        je objtool_LBB17_104
        mov eax, dword[r13 + 8]
        cmp eax, edi
        mov ecx, edi
        cmovb ecx, eax
        test eax, eax
        cmove ecx, edi
        mov eax, ecx
        mov qword[rbp - 120], rax
        jmp objtool_LBB17_105
objtool_LBB17_104:
        mov qword[rbp - 120], rdi
objtool_LBB17_105:
        mov ebx, ebx
        mov qword[rbp - 48], rbx
        mov rax, qword[coff_names]
        mov qword[rbp - 72], rax
        mov dword[rbp - 88], r11d
        mov ebx, r11d
        lea r15, [rbx + 8*rbx]
        lea r14, [rax + r15]
        mov rdi, r14
        mov rsi, r13
        push 8
        pop rdx
        call memcpy
        mov rax, qword[rbp - 72]
        mov byte[rax + r15 + 8], 0
        mov rax, qword[names]
        mov qword[rax + 8*rbx], r14
        mov qword[rbp - 72], r13
        cmp byte[r13], 47
        mov r9, qword[rbp - 64]
        mov r10d, dword[rbp - 56]
        jne objtool_LBB17_118
        mov r11, qword[rbp - 96]
        add r11, qword[rbp - 48]
        xor ecx, ecx
        push 1
        pop rdx
        mov r8, qword[rbp - 168]
objtool_LBB17_107:
        cmp rdx, 8
        je objtool_LBB17_111
        movzx esi, byte[r11 + rdx]
        test esi, esi
        je objtool_LBB17_111
        lea edi, [rsi - 58]
        cmp dil, -10
        jb objtool_LBB17_70
        imul ecx, ecx, 10
        add ecx, esi
        add ecx, -48
        inc rdx
        jmp objtool_LBB17_107
objtool_LBB17_111:
        mov edx, dword[input_size]
        sub rdx, r8
        mov rdi, qword[rbp - 80]
        jb objtool_LBB17_70
        cmp rdx, 4
        jb objtool_LBB17_70
        cmp ecx, 4
        jb objtool_LBB17_70
        mov esi, dword[rdi + r8]
        cmp ecx, esi
        jae objtool_LBB17_70
        cmp rdx, rsi
        jb objtool_LBB17_70
        lea r14, [rdi + r8]
        cmp byte[r14 + rsi - 1], 0
        jne objtool_LBB17_70
        mov ecx, ecx
        add r14, rcx
        mov qword[rax + 8*rbx], r14
objtool_LBB17_118:
        mov rcx, qword[coff_original]
        mov qword[rcx + 8*rbx], r14
        cmp qword[alloc_prefix], 0
        mov qword[rbp - 128], rbx
        je objtool_LBB17_125
        cmp dword[output_format], 1
        je objtool_LBB17_125
        mov r14, qword[rax + 8*rbx]
        mov rdi, r14
        lea rsi, [objtool_L_str_135]
        call starts
        mov r13b, 1
        test eax, eax
        mov r15, qword[rbp - 80]
        jne objtool_LBB17_122
        mov rdi, r14
        lea rsi, [objtool_L_str_136]
        call starts
        test eax, eax
        je objtool_LBB17_132
objtool_LBB17_122:
        mov rbx, qword[rbp - 48]
objtool_LBB17_123:
        mov r10d, dword[rbp - 56]
        test r10b, -96
        mov r8, qword[rbp - 104]
        mov r9, qword[rbp - 64]
        je objtool_LBB17_127
        mov rax, qword[rbp - 128]
        shl rax, 6
        add rax, qword[sections]
        mov r14, qword[rbp - 112]
        test r14, r14
        push 1
        pop rdx
        push 8
        pop rcx
        cmove edx, ecx
        mov r11d, dword[rbp - 88]
        jmp objtool_LBB17_129
objtool_LBB17_125:
        mov rax, rbx
        shl rax, 6
        add rax, qword[sections]
        mov r14, qword[rbp - 112]
        test r14, r14
        push 1
        pop rdx
        push 8
        pop rcx
        cmove edx, ecx
        test r10b, 96
        mov r8, qword[rbp - 104]
        mov r15, qword[rbp - 80]
        je objtool_LBB17_131
        mov ecx, r10d
        mov esi, 0
        and ecx, 2560
        mov rbx, qword[rbp - 48]
        mov r11d, dword[rbp - 88]
        je objtool_LBB17_129
        jmp objtool_LBB17_130
objtool_LBB17_127:
        test r10b, 64
        sete cl
        or cl, r13b
        mov rax, qword[rbp - 128]
        shl rax, 6
        add rax, qword[sections]
        mov r14, qword[rbp - 112]
        test r14, r14
        push 1
        pop rdx
        push 8
        pop rsi
        cmove edx, esi
        test cl, cl
        mov r11d, dword[rbp - 88]
        je objtool_LBB17_129
        xor esi, esi
        jmp objtool_LBB17_130
objtool_LBB17_129:
        push 2
        pop rsi
objtool_LBB17_130:
        shr r10d, 20
        and r10d, 15
        mov ecx, r10d
        push 1
        pop rdi
        mov r13d, r10d
        mov r10d, edi
        sub ecx, edi
        shl edi, cl
        cmp r13d, r10d
        cmovb edi, r10d
        mov rcx, qword[rbp - 72]
        mov ecx, dword[rcx + 12]
        and dword[rax], 0
        mov dword[rax + 4], edx
        mov qword[rax + 8], rsi
        mov qword[rax + 16], rcx
        mov ecx, dword[rbp - 120]
        and qword[rax + 24], 0
        mov qword[rax + 32], rcx
        and qword[rax + 40], 0
        mov qword[rax + 48], rdi
        and qword[rax + 56], 0
        add r15, r14
        mov rax, qword[payload]
        mov qword[rbp - 80], rax
        mov rcx, qword[rbp - 128]
        mov qword[rax + 8*rcx], r15
        inc r11d
        add ebx, 40
        jmp objtool_LBB17_94
objtool_LBB17_131:
        xor esi, esi
        mov rbx, qword[rbp - 48]
        mov r11d, dword[rbp - 88]
        jmp objtool_LBB17_130
objtool_LBB17_132:
        mov rdi, r14
        lea rsi, [objtool_L_str_137]
        call starts
        test eax, eax
        mov rbx, qword[rbp - 48]
        jne objtool_LBB17_123
        mov rdi, r14
        lea rsi, [objtool_L_str_138]
        call starts
        test eax, eax
        jne objtool_LBB17_123
        mov rdi, r14
        lea rsi, [objtool_L_str_139]
        call starts
        test eax, eax
        setne r13b
        jmp objtool_LBB17_123
objtool_LBB17_135:
        mov r12d, dword[shstrings]
        mov edi, r12d
        call strings
        test eax, eax
        je objtool_LBB17_34
        mov edx, dword[symtab]
        mov esi, dword[shndx]
        mov rax, r12
        shl rax, 6
        mov rcx, qword[rbp - 64]
        add rax, rcx
        add rax, 32
        mov qword[rbp - 56], rax
        mov rax, qword[names]
        mov qword[rbp - 48], rax
        movzx r14d, word[hdr+16]
        mov eax, dword[output_format]
        mov dword[rbp - 128], eax
        lea r15, [rcx + 120]
        push 1
        pop rbx
        mov dword[rbp - 88], esi
        mov dword[rbp - 72], esi
        mov dword[rbp - 120], edx
        mov dword[rbp - 104], edx
objtool_LBB17_137:
        cmp rbx, r13
        jae objtool_LBB17_184
        mov edi, dword[r15 - 56]
        mov rax, qword[rbp - 56]
        cmp qword[rax], rdi
        jbe objtool_LBB17_34
        mov rax, qword[rbp - 80]
        add rdi, qword[rax + 8*r12]
        mov rax, qword[rbp - 48]
        mov qword[rax + 8*rbx], rdi
        cmp r14w, 1
        jne objtool_LBB17_182
        mov ecx, dword[r15 - 52]
        cmp ecx, 18
        jne objtool_LBB17_147
        cmp dword[rbp - 72], 0
        jne objtool_LBB17_34
        cmp qword[r15 - 48], 0
        jne objtool_LBB17_34
        cmp dword[r15 - 12], 0
        jne objtool_LBB17_34
        cmp qword[r15], 4
        jne objtool_LBB17_34
        test byte[r15 - 32], 3
        jne objtool_LBB17_34
        mov dword[shndx], ebx
        mov eax, ebx
        mov dword[rbp - 88], ebx
        mov dword[rbp - 72], ebx
        jmp objtool_LBB17_182
objtool_LBB17_147:
        cmp dword[rbp - 128], 1
        jne objtool_LBB17_149
        cmp ecx, 2
        jne objtool_LBB17_182
objtool_LBB17_149:
        mov rax, qword[r15 - 48]
        mov qword[rbp - 112], rax
        test al, 16
        je objtool_LBB17_152
        mov rsi, qword[r15]
        test rsi, rsi
        je objtool_LBB17_34
        mov rax, qword[r15 - 24]
        xor edx, edx
        div rsi
        test rdx, rdx
        jne objtool_LBB17_34
objtool_LBB17_152:
        cmp ecx, 17
        ja objtool_LBB17_163
        mov eax, 131464
        bt eax, ecx
        jb objtool_LBB17_182
        mov eax, 114688
        bt eax, ecx
        jae objtool_LBB17_157
        test byte[r15 - 24], 7
        jne objtool_LBB17_34
        test qword[r15], -9
        je objtool_LBB17_182
        jmp objtool_LBB17_34
objtool_LBB17_157:
        cmp ecx, 4
        jne objtool_LBB17_163
        mov eax, dword[r15 - 12]
        test eax, eax
        je objtool_LBB17_34
        cmp eax, r13d
        jae objtool_LBB17_34
        cmp qword[r15], 24
        jne objtool_LBB17_34
        mov rax, qword[r15 - 24]
        xor edx, edx
        push 24
        pop rcx
        div rcx
        test rdx, rdx
        jne objtool_LBB17_34
        test byte[r15 - 32], 7
        je objtool_LBB17_182
        jmp objtool_LBB17_34
objtool_LBB17_163:
        cmp ecx, 1
        je objtool_LBB17_182
        cmp ecx, 1879048193
        je objtool_LBB17_175
        cmp ecx, 1879002115
        je objtool_LBB17_179
        cmp ecx, 2
        jne objtool_LBB17_34
        cmp dword[rbp - 104], 0
        jne objtool_LBB17_34
        mov edi, dword[r15 - 16]
        mov dword[rbp - 112], edi
        call strings
        test eax, eax
        je objtool_LBB17_34
        mov rax, qword[r15 - 24]
        test rax, rax
        je objtool_LBB17_34
        xor edx, edx
        push 24
        pop rcx
        div rcx
        test rdx, rdx
        jne objtool_LBB17_34
        cmp qword[r15], 24
        jne objtool_LBB17_34
        mov ecx, dword[r15 - 12]
        cmp rax, rcx
        jb objtool_LBB17_34
        test byte[r15 - 32], 7
        jne objtool_LBB17_34
        mov dword[symtab], ebx
        mov dword[symcount], eax
        mov eax, dword[rbp - 112]
        mov dword[strtab], eax
        mov eax, ebx
        mov dword[rbp - 120], ebx
        mov dword[rbp - 104], ebx
        jmp objtool_LBB17_182
objtool_LBB17_175:
        lea rsi, [objtool_L_str_133]
        call ends
        test eax, eax
        je objtool_LBB17_34
        cmp dword[r15 - 16], 0
        jne objtool_LBB17_34
        test byte[rbp - 112], 5
        jne objtool_LBB17_34
        cmp dword[r15 - 12], 0
        je objtool_LBB17_182
        jmp objtool_LBB17_34
objtool_LBB17_179:
        lea rsi, [objtool_L_str_134]
        call ends
        test eax, eax
        je objtool_LBB17_34
        cmp dword[r15 - 12], 0
        jne objtool_LBB17_34
        mov rax, qword[rbp - 112]
        and eax, 7
        or rax, qword[r15]
        jne objtool_LBB17_34
objtool_LBB17_182:
        inc rbx
        add r15, 64
        jmp objtool_LBB17_137
objtool_LBB17_183:
        mov cl, 1
        cmp byte[elf_rules], 0
        jne objtool_LBB17_212
        jmp objtool_LBB17_214
objtool_LBB17_184:
        cmp r14w, 1
        jne objtool_LBB17_210
        cmp word[hdr+56], 0
        jne objtool_LBB17_34
        cmp qword[hdr+32], 0
        jne objtool_LBB17_34
        mov eax, dword[rbp - 120]
        mov qword[rbp - 56], rax
        cmp dword[rbp - 88], 0
        je objtool_LBB17_191
        cmp dword[rbp - 120], 0
        je objtool_LBB17_34
        mov eax, dword[rbp - 88]
        mov rdx, rax
        shl rdx, 6
        mov rcx, qword[rbp - 64]
        mov esi, dword[rbp - 120]
        cmp dword[rcx + rdx + 40], esi
        jne objtool_LBB17_34
        mov ecx, dword[symcount]
        mov rsi, rcx
        shl rsi, 2
        mov rdi, qword[rbp - 64]
        cmp qword[rdi + rdx + 32], rsi
        jne objtool_LBB17_34
        jmp objtool_LBB17_193
objtool_LBB17_191:
        cmp dword[rbp - 120], 0
        je objtool_LBB17_208
        mov ecx, dword[symcount]
        xor eax, eax
objtool_LBB17_193:
        mov rdx, qword[rbp - 80]
        mov rsi, qword[rbp - 56]
        mov rdx, qword[rdx + 8*rsi]
        mov esi, dword[strtab]
        shl rsi, 6
        mov rdi, qword[rbp - 64]
        add rsi, rdi
        add rsi, 32
        xor edi, edi
        xor r8d, r8d
objtool_LBB17_194:
        xor r12d, r12d
        cmp ecx, r8d
        je objtool_LBB17_209
        cmp dword[rbp - 88], 0
        je objtool_LBB17_197
        mov r9, qword[rbp - 80]
        mov r9, qword[r9 + 8*rax]
        mov r10d, edi
        mov r12d, dword[r9 + r10]
objtool_LBB17_197:
        mov r9d, r8d
        imul r9, r9, 24
        lea r10, [rdx + r9]
        mov r10d, dword[r10]
        cmp qword[rsi], r10
        jbe objtool_LBB17_34
        movzx r9d, word[rdx + r9 + 6]
        test r8d, r8d
        jne objtool_LBB17_200
        test r9w, r9w
        jne objtool_LBB17_34
objtool_LBB17_200:
        cmp r9d, 65535
        je objtool_LBB17_205
        test r12d, r12d
        jne objtool_LBB17_34
        lea r10d, [r9 + 13]
        cmp r10w, -3
        ja objtool_LBB17_207
        cmp r9w, -257
        ja objtool_LBB17_34
        cmp r13d, r9d
        ja objtool_LBB17_207
        jmp objtool_LBB17_34
objtool_LBB17_205:
        cmp r12d, 65280
        jb objtool_LBB17_34
        cmp r12d, r13d
        jae objtool_LBB17_34
objtool_LBB17_207:
        inc r8d
        add edi, 4
        jmp objtool_LBB17_194
objtool_LBB17_208:
        mov r12b, 1
objtool_LBB17_209:
        cmp dword[rbp - 128], 1
        jne objtool_LBB17_614
objtool_LBB17_210:
        cmp byte[elf_rules], 0
        je objtool_LBB17_213
        mov eax, dword[output_format]
        or eax, 2
        cmp eax, 3
        jne objtool_LBB17_213
objtool_LBB17_212:
        lea r13, [objtool_L_str_113]
        jmp objtool_LBB17_513
objtool_LBB17_213:
        xor ecx, ecx
objtool_LBB17_214:
        mov eax, dword[dwo]
        mov dword[rbp - 72], eax
        test eax, eax
        je objtool_LBB17_218
        cmp dword[input_format], 1
        sete al
        or al, cl
        lea r13, [objtool_L_str_114]
        jne objtool_LBB17_513
        mov eax, dword[output_format]
        cmp eax, 1
        je objtool_LBB17_513
        cmp eax, 3
        je objtool_LBB17_513
objtool_LBB17_218:
        mov al, byte[debug_only]
        cmp al, 1
        jne objtool_LBB17_221
        lea r13, [objtool_L_str_115]
        test cl, cl
        jne objtool_LBB17_513
        mov byte[rbp - 88], al
        mov eax, dword[output_format]
        or eax, 2
        cmp eax, 3
        je objtool_LBB17_513
        jmp objtool_LBB17_222
objtool_LBB17_221:
        mov byte[rbp - 88], al
        test cl, cl
        jne objtool_LBB17_223
objtool_LBB17_222:
        mov eax, dword[sec_count]
        mov dword[original_count], eax
objtool_LBB17_223:
        mov dword[rbp - 128], ecx
        mov al, byte[only]
        mov byte[rbp - 112], al
        cmp al, 1
        jne objtool_LBB17_229
        mov ebx, dword[original_count]
        mov r12, qword[names]
        push 1
        pop r13
        push 1
        pop r14
objtool_LBB17_225:
        cmp r13, rbx
        jae objtool_LBB17_229
        mov r15, qword[r12 + 8*r13]
        xor edi, edi
        mov rsi, r15
        call find_rule
        test rax, rax
        je objtool_LBB17_228
        mov edi, r14d
        mov rsi, r15
        call find_rule
        test rax, rax
        jne objtool_LBB17_272
objtool_LBB17_228:
        inc r13
        jmp objtool_LBB17_225
objtool_LBB17_229:
        mov al, byte[editing]
        test al, al
        mov r14d, dword[rbp - 128]
        jne objtool_LBB17_235
        cmp dword[dumps], 0
        jne objtool_LBB17_235
objtool_LBB17_231:
        call dump_only
        test eax, eax
        je objtool_LBB17_266
        cmp dword[input_format], 1
        je objtool_LBB17_266
        mov eax, dword[input_size]
        mov dword[used], eax
objtool_LBB17_234:
        xor r13d, r13d
        jmp objtool_LBB17_513
objtool_LBB17_235:
        mov ecx, dword[output_format]
        cmp ecx, 3
        sete dl
        or dl, r14b
        cmp ecx, 1
        sete cl
        lea r13, [objtool_L_str_117]
        test dl, dl
        jne objtool_LBB17_513
        and al, cl
        jne objtool_LBB17_513
        mov r10d, dword[rule_count]
        mov ebx, dword[sec_count]
        mov eax, dword[original_count]
        mov qword[rbp - 56], rax
        mov r13, qword[names]
        mov r15, qword[sections]
        mov rsi, qword[updated]
        mov rax, qword[prior_size]
        mov qword[rbp - 152], rax
        mov rax, qword[source_bytes]
        mov qword[rbp - 144], rax
        xor r12d, r12d
        test r10d, r10d
        cmovle r10d, r12d
        lea r8, [rules]
        mov qword[rbp - 96], r10
        mov qword[rbp - 104], r15
        mov qword[rbp - 168], rsi
objtool_LBB17_238:
        cmp r12, r10
        je objtool_LBB17_231
        mov qword[rbp - 64], rbx
        imul rax, r12, 48
        mov qword[rbp - 48], rax
        mov ebx, dword[rax + r8]
        cmp ebx, 12
        jge objtool_LBB17_241
        mov rbx, qword[rbp - 64]
        jmp objtool_LBB17_263
objtool_LBB17_241:
        jne objtool_LBB17_244
        mov rax, qword[rbp - 64]
        cmp eax, 1048576
        je objtool_LBB17_379
        mov esi, eax
        inc eax
        mov dword[sec_count], eax
        mov r9, qword[rbp - 48]
        mov rcx, qword[r9 + r8 + 8]
        mov qword[r13 + 8*rsi], rcx
        mov rcx, rsi
        shl rcx, 6
        xor edx, edx
        cmp byte[r9 + r8 + 46], 0
        setne dl
        lea rdx, [rdx + 2*rdx + 1]
        mov rdi, 4294967296
        mov qword[r15 + rcx], rdi
        xorps xmm0, xmm0
        movups dqword[r15 + rcx + 8], xmm0
        movups dqword[r15 + rcx + 24], xmm0
        and qword[r15 + rcx + 40], 0
        mov qword[r15 + rcx + 48], rdx
        and qword[r15 + rcx + 56], 0
        mov ebx, eax
        jmp objtool_LBB17_260
objtool_LBB17_244:
        mov qword[rbp - 120], r12
        mov rax, qword[rbp - 48]
        lea r12, [rax + r8]
        add r12, 8
        xor r14d, r14d
        push 1
        pop r15
objtool_LBB17_245:
        cmp r15, qword[rbp - 56]
        jae objtool_LBB17_250
        mov rdi, qword[r13 + 8*r15]
        mov rsi, qword[r12]
        call same
        test eax, eax
        je objtool_LBB17_249
        test r14d, r14d
        jne objtool_LBB17_273
        mov r14d, r15d
objtool_LBB17_249:
        inc r15
        jmp objtool_LBB17_245
objtool_LBB17_250:
        test r14d, r14d
        je objtool_LBB17_414
        mov edx, r14d
        mov rdi, rdx
        shl rdi, 6
        mov r15, qword[rbp - 104]
        mov eax, dword[r15 + rdi + 4]
        cmp eax, 1
        je objtool_LBB17_254
        cmp eax, 1879048193
        je objtool_LBB17_254
        cmp eax, 7
        jne objtool_LBB17_424
objtool_LBB17_254:
        cmp ebx, 14
        mov r9, qword[rbp - 48]
        jne objtool_LBB17_258
        mov rsi, qword[rbp - 168]
        cmp byte[rsi + rdx], 0
        mov rax, qword[rbp - 152]
        lea rax, [rax + 8*rdx]
        lea rcx, [r15 + rdi + 32]
        cmovne rcx, rax
        mov eax, dword[rcx]
        lea r8, [rules]
        mov dword[r9 + r8 + 40], eax
        test eax, eax
        mov r14d, dword[rbp - 128]
        mov r10, qword[rbp - 96]
        mov r12, qword[rbp - 120]
        mov rbx, qword[rbp - 64]
        je objtool_LBB17_416
        cmp byte[rsi + rdx], 0
        je objtool_LBB17_264
        mov rax, qword[r15 + rdi + 24]
        add rax, qword[rbp - 144]
        jmp objtool_LBB17_265
objtool_LBB17_258:
        mov qword[rbp - 208], rdi
        mov r14, rdx
        mov rdi, qword[r12]
        call selected
        test eax, eax
        mov rbx, qword[rbp - 64]
        je objtool_LBB17_415
        mov rsi, r14
        mov rax, qword[rbp - 168]
        mov byte[rax + r14], 1
        mov rax, qword[rbp - 208]
        mov rax, qword[r15 + rax + 32]
        mov rcx, qword[rbp - 152]
        mov qword[rcx + 8*r14], rax
        lea r8, [rules]
        mov r9, qword[rbp - 48]
        mov r14d, dword[rbp - 128]
        mov r10, qword[rbp - 96]
        mov r12, qword[rbp - 120]
objtool_LBB17_260:
        mov r11, rsi
        shl rsi, 6
        mov rdi, qword[r15 + rsi + 56]
        mov ecx, dword[r9 + r8 + 40]
        test rdi, rdi
        je objtool_LBB17_262
        mov rax, rcx
        xor edx, edx
        div rdi
        test rdx, rdx
        jne objtool_LBB17_380
objtool_LBB17_262:
        mov qword[r15 + rsi + 32], rcx
        mov rax, qword[rbp - 48]
        mov rax, qword[rax + r8 + 32]
        mov rcx, qword[rbp - 80]
        mov qword[rcx + 8*r11], rax
objtool_LBB17_263:
        inc r12
        jmp objtool_LBB17_238
objtool_LBB17_264:
        mov rax, qword[rbp - 80]
        mov rax, qword[rax + 8*rdx]
objtool_LBB17_265:
        mov rcx, qword[rbp - 48]
        mov qword[rcx + r8 + 32], rax
        jmp objtool_LBB17_263
objtool_LBB17_266:
        mov eax, dword[output_format]
        cmp eax, 1
        jne objtool_LBB17_274
        mov r15d, dword[original_count]
        mov r12, qword[sections]
        lea r14, [r12 + 80]
        push -1
        pop r13
        push 1
        pop rbx
objtool_LBB17_268:
        cmp rbx, r15
        jae objtool_LBB17_277
        mov edi, ebx
        call raw_part
        test eax, eax
        je objtool_LBB17_271
        mov rax, qword[r14]
        cmp rax, r13
        cmovb r13, rax
objtool_LBB17_271:
        inc rbx
        add r14, 64
        jmp objtool_LBB17_268
objtool_LBB17_272:
        lea r13, [objtool_L_str_116]
        jmp objtool_LBB17_513
objtool_LBB17_273:
        lea r13, [objtool_L_str_140]
        jmp objtool_LBB17_513
objtool_LBB17_274:
        test r14b, r14b
        je objtool_LBB17_296
        cmp eax, 2
        jne objtool_LBB17_298
        lea r13, [objtool_L_str_119]
        jmp objtool_LBB17_513
objtool_LBB17_277:
        cmp r13, -1
        je objtool_LBB17_295
        mov eax, dword[used]
        mov dword[rbp - 64], eax
        mov rbx, qword[result_bytes]
        push 1
        pop r14
        mov rax, qword[payload]
        mov qword[rbp - 80], rax
        mov qword[rbp - 56], r12
        mov qword[rbp - 72], r15
objtool_LBB17_279:
        cmp r14, r15
        jae objtool_LBB17_234
        mov edi, r14d
        call raw_part
        test eax, eax
        je objtool_LBB17_294
        mov rax, r14
        shl rax, 6
        cmp word[hdr+16], 1
        mov edi, dword[rbp - 64]
        jne objtool_LBB17_284
        mov r12, qword[r12 + rax + 48]
        cmp r12, 67108864
        ja objtool_LBB17_295
        cmp r12, 1
        adc r12, 0
        lea rcx, [rdi + r12]
        dec rcx
        neg r12
        and r12, rcx
        jmp objtool_LBB17_285
objtool_LBB17_284:
        mov r12, qword[r12 + rax + 16]
        sub r12, r13
objtool_LBB17_285:
        cmp r12, 67108864
        ja objtool_LBB17_295
        mov rsi, qword[rbp - 56]
        mov rdx, qword[rsi + rax + 32]
        mov ecx, 67108864
        sub rcx, r12
        cmp rdx, rcx
        ja objtool_LBB17_295
        lea r15, [rsi + rax]
        add r15, 32
        cmp r12, rdi
        jbe objtool_LBB17_292
        mov rax, rdi
objtool_LBB17_289:
        cmp r12, rax
        je objtool_LBB17_291
        mov byte[rbx + rax], 0
        inc rax
        jmp objtool_LBB17_289
objtool_LBB17_291:
        mov rdx, qword[r15]
objtool_LBB17_292:
        mov qword[rbp - 48], rdi
        lea rdi, [rbx + r12]
        mov rax, qword[rbp - 80]
        mov rsi, qword[rax + 8*r14]
        call memcpy
        add r12, qword[r15]
        cmp r12, qword[rbp - 48]
        mov r15, qword[rbp - 72]
        jbe objtool_LBB17_294
        mov dword[used], r12d
        mov eax, r12d
        mov dword[rbp - 64], r12d
objtool_LBB17_294:
        inc r14
        mov r12, qword[rbp - 56]
        jmp objtool_LBB17_279
objtool_LBB17_295:
        lea r13, [objtool_L_str_118]
        jmp objtool_LBB17_513
objtool_LBB17_296:
        cmp eax, 3
        jne objtool_LBB17_302
        lea r13, [objtool_L_str_121]
        jmp objtool_LBB17_513
objtool_LBB17_298:
        cmp word[hdr+16], 1
        lea r13, [objtool_L_str_120]
        jne objtool_LBB17_513
        cmp word[hdr+18], -31132
        jne objtool_LBB17_513
        mov esi, dword[coff_width]
        mov r8, qword[source_bytes]
        cmp esi, 20
        jne objtool_LBB17_398
        push 48
        jmp objtool_LBB17_400
objtool_LBB17_302:
        mov rcx, qword[required]
        mov r15d, dword[symcount]
        xor eax, eax
        mov edi, dword[rbp - 72]
objtool_LBB17_303:
        cmp r15, rax
        je objtool_LBB17_305
        mov byte[rcx + rax], 0
        inc rax
        jmp objtool_LBB17_303
objtool_LBB17_305:
        mov qword[rbp - 120], rcx
        mov edx, dword[sec_count]
        mov r12d, dword[shndx]
        mov rsi, qword[sections]
        mov bl, byte[all]
        mov r9d, dword[shstrings]
        mov eax, dword[symtab]
        mov qword[rbp - 96], rax
        mov r10d, dword[strtab]
        mov eax, dword[original_count]
        mov qword[rbp - 128], rax
        mov rax, qword[names]
        mov qword[rbp - 64], rax
        mov r8, qword[new_index]
        cmp edi, 2
        setne al
        mov ecx, ebx
        xor cl, 1
        or cl, byte[keep]
        and cl, al
        movzx ecx, cl
        mov qword[rbp - 48], rsi
        lea r14, [rsi + 68]
        xor esi, esi
        push 1
        pop r13
        push 1
        pop rdi
        mov qword[rbp - 80], rdx
        mov qword[rbp - 56], r8
objtool_LBB17_306:
        cmp r13, rdx
        jae objtool_LBB17_320
        cmp r12, r13
        je objtool_LBB17_319
        mov eax, dword[r14]
        cmp eax, 4
        je objtool_LBB17_319
        cmp eax, 17
        je objtool_LBB17_319
        cmp eax, 1879002115
        sete al
        test al, bl
        jne objtool_LBB17_319
        cmp r9, r13
        jne objtool_LBB17_313
        mov dword[r8 + 4*r9], 1
        jmp objtool_LBB17_319
objtool_LBB17_313:
        cmp qword[rbp - 96], r13
        je objtool_LBB17_318
        cmp r10, r13
        je objtool_LBB17_318
        cmp r13, qword[rbp - 128]
        jae objtool_LBB17_317
        mov rax, qword[rbp - 64]
        mov rdi, qword[rax + 8*r13]
        mov qword[rbp - 104], r9
        mov qword[rbp - 168], r10
        mov dword[rbp - 152], ecx
        mov dword[rbp - 144], esi
        call selected
        push 1
        pop rdi
        mov esi, dword[rbp - 144]
        mov ecx, dword[rbp - 152]
        mov r10, qword[rbp - 168]
        mov r9, qword[rbp - 104]
        mov r8, qword[rbp - 56]
        mov rdx, qword[rbp - 80]
        test eax, eax
        je objtool_LBB17_319
objtool_LBB17_317:
        mov dword[r8 + 4*r13], 1
        mov esi, edi
        jmp objtool_LBB17_319
objtool_LBB17_318:
        mov dword[r8 + 4*r13], ecx
objtool_LBB17_319:
        inc r13
        add r14, 64
        jmp objtool_LBB17_306
objtool_LBB17_320:
        test esi, esi
        sete al
        lea r13, [objtool_L_str_122]
        test byte[rbp - 112], al
        jne objtool_LBB17_513
        mov qword[rbp - 104], r15
        mov rax, qword[rbp - 48]
        lea r14, [rax + 68]
        push 1
        pop r12
        push 1
        pop r15
        mov r13d, dword[rbp - 72]
objtool_LBB17_322:
        cmp r12, rdx
        jae objtool_LBB17_328
        cmp r13d, 2
        sete al
        cmp dword[r14], 4
        setne cl
        or al, bl
        or al, cl
        test al, 1
        jne objtool_LBB17_327
        mov eax, dword[r14 + 40]
        cmp dword[r8 + 4*rax], 0
        je objtool_LBB17_327
        mov rax, qword[rbp - 64]
        mov rsi, qword[rax + 8*r12]
        mov edi, r15d
        call find_rule
        mov r8, qword[rbp - 56]
        mov rdx, qword[rbp - 80]
        test rax, rax
        jne objtool_LBB17_327
        mov dword[r8 + 4*r12], 1
objtool_LBB17_327:
        inc r12
        add r14, 64
        jmp objtool_LBB17_322
objtool_LBB17_328:
        cmp r13d, 2
        push 24
        pop r15
        jne objtool_LBB17_381
objtool_LBB17_329:
        push 1
        pop rax
        push 1
        pop r12
        mov rdx, qword[rbp - 80]
objtool_LBB17_330:
        cmp rax, rdx
        jae objtool_LBB17_334
        cmp dword[r8 + 4*rax], 0
        je objtool_LBB17_333
        mov dword[r8 + 4*rax], r12d
        inc r12d
objtool_LBB17_333:
        inc rax
        jmp objtool_LBB17_330
objtool_LBB17_334:
        mov rbx, qword[new_sections]
        mov r9, qword[payload]
        mov rax, qword[updated]
        mov qword[rbp - 152], rax
        mov rax, qword[prior_size]
        mov qword[rbp - 208], rax
        mov rax, qword[group_of]
        mov qword[rbp - 184], rax
        xor byte[rbp - 88], 1
        push 1
        pop r10
        mov qword[rbp - 144], r12
        mov qword[rbp - 192], rbx
        mov qword[rbp - 176], r9
objtool_LBB17_335:
        cmp r10, rdx
        jae objtool_LBB17_417
        mov esi, dword[r8 + 4*r10]
        test rsi, rsi
        je objtool_LBB17_378
        shl rsi, 6
        mov rcx, r10
        shl rcx, 6
        mov rax, qword[rbp - 48]
        movups xmm0, dqword[rax + rcx]
        movups xmm1, dqword[rax + rcx + 16]
        movups xmm2, dqword[rax + rcx + 32]
        movups xmm3, dqword[rax + rcx + 48]
        movups dqword[rbx + rsi + 32], xmm2
        movups dqword[rbx + rsi + 48], xmm3
        movups dqword[rbx + rsi + 16], xmm1
        movups dqword[rbx + rsi], xmm0
        mov eax, dword[rbx + rsi + 40]
        test rax, rax
        je objtool_LBB17_339
        lea rdx, [rbx + rsi]
        add rdx, 40
        mov eax, dword[r8 + 4*rax]
        mov dword[rdx], eax
        test eax, eax
        je objtool_LBB17_512
objtool_LBB17_339:
        mov eax, dword[rbx + rsi + 4]
        cmp eax, 4
        mov qword[rbp - 112], r10
        mov qword[rbp - 96], rsi
        je objtool_LBB17_346
        cmp eax, 17
        jne objtool_LBB17_355
        mov rax, qword[rbp - 192]
        mov rdx, qword[rbp - 96]
        add rax, rdx
        add rax, 32
        mov qword[rax], 4
        mov rdx, qword[rbp - 48]
        lea rcx, [rdx + rcx + 32]
        push 4
        pop rdx
        push 4
        pop rsi
objtool_LBB17_342:
        mov esi, esi
        cmp qword[rcx], rsi
        jbe objtool_LBB17_355
        mov rdi, qword[r9 + 8*r10]
        mov edi, dword[rdi + rsi]
        cmp dword[r8 + 4*rdi], 0
        je objtool_LBB17_345
        add rdx, 4
        mov qword[rax], rdx
objtool_LBB17_345:
        add esi, 4
        jmp objtool_LBB17_342
objtool_LBB17_346:
        lea rdx, [rbx + rsi]
        add rdx, 32
        mov r14d, dword[rdx + 12]
        mov rax, r14
        shl rax, 6
        mov rcx, qword[rbp - 48]
        mov rax, qword[rcx + rax + 32]
        mov qword[rbp - 168], rax
        mov eax, dword[r8 + 4*r14]
        mov qword[rbp - 72], rdx
        mov dword[rdx + 12], eax
        mov r8, qword[r9 + 8*r10]
        xor ebx, ebx
        mov qword[rbp - 200], r8
objtool_LBB17_347:
        mov ebx, ebx
        mov rax, qword[rbp - 72]
        mov rax, qword[rax]
        xor edx, edx
        div r15
        cmp rax, rbx
        jbe objtool_LBB17_355
        imul rax, rbx, 24
        mov rdi, qword[r8 + rax + 8]
        mov r13, rdi
        shr r13, 32
        cmp r13, qword[rbp - 104]
        jae objtool_LBB17_512
        mov rax, qword[r8 + rax]
        mov r12, qword[rbp - 168]
        sub r12, rax
        jbe objtool_LBB17_512
        mov rcx, qword[rbp - 152]
        cmp byte[rcx + r14], 0
        je objtool_LBB17_354
        mov rcx, qword[rbp - 208]
        mov r15, qword[rcx + 8*r14]
        sub r15, rax
        jbe objtool_LBB17_512
        call reloc_width
        mov eax, eax
        cmp r12, rax
        jb objtool_LBB17_512
        cmp r15, rax
        mov r10, qword[rbp - 112]
        mov r8, qword[rbp - 200]
        jb objtool_LBB17_512
objtool_LBB17_354:
        mov rax, qword[rbp - 120]
        mov byte[rax + r13], 1
        inc ebx
        push 24
        pop r15
        mov r12, qword[rbp - 144]
        jmp objtool_LBB17_347
objtool_LBB17_355:
        mov rax, qword[rbp - 64]
        mov r14, qword[rax + 8*r10]
        cmp r10, qword[rbp - 128]
        jae objtool_LBB17_357
        push 2
        pop rdi
        mov rsi, r14
        call find_rule
        mov r13, rax
        jmp objtool_LBB17_358
objtool_LBB17_357:
        xor r13d, r13d
objtool_LBB17_358:
        mov rbx, qword[rbp - 192]
        mov rax, qword[rbp - 96]
        add rax, rbx
        add rax, 4
        mov qword[rbp - 72], rax
        push 3
        pop rdi
        mov rsi, r14
        call find_rule
        mov rcx, r13
        or rcx, rax
        mov rdx, qword[rbp - 80]
        mov r8, qword[rbp - 56]
        mov r9, qword[rbp - 176]
        mov r10, qword[rbp - 112]
        je objtool_LBB17_370
        mov rcx, qword[rbp - 72]
        mov ecx, dword[rcx]
        cmp ecx, 1
        je objtool_LBB17_361
        cmp ecx, 8
        jne objtool_LBB17_366
objtool_LBB17_361:
        test r13, r13
        je objtool_LBB17_364
        mov ecx, dword[r13 + 24]
        mov rdx, qword[r13 + 16]
        mov rsi, qword[rbp - 64]
        mov qword[rsi + 8*r10], rdx
        mov rdx, qword[rbp - 80]
        test ecx, ecx
        js objtool_LBB17_364
        mov rsi, qword[rbp - 96]
        mov qword[rbx + rsi + 8], rcx
objtool_LBB17_364:
        test rax, rax
        je objtool_LBB17_370
        movsxd rcx, dword[rax + 24]
        mov rsi, qword[rbp - 96]
        mov qword[rbx + rsi + 8], rcx
        jmp objtool_LBB17_370
objtool_LBB17_366:
        cmp ecx, 17
        jne objtool_LBB17_512
        test rax, rax
        jne objtool_LBB17_512
        cmp dword[r13 + 24], 0
        jns objtool_LBB17_512
        mov rcx, qword[r13 + 16]
        mov rsi, qword[rbp - 64]
        mov qword[rsi + 8*r10], rcx
objtool_LBB17_370:
        mov rcx, qword[rbp - 184]
        mov ecx, dword[rcx + 4*r10]
        test rcx, rcx
        mov rsi, qword[rbp - 96]
        je objtool_LBB17_372
        xor edx, edx
        cmp dword[r8 + 4*rcx], 0
        setne dl
        mov rcx, qword[rbx + rsi + 8]
        mov rsi, -513
        and rcx, rsi
        mov rsi, qword[rbp - 96]
        shl edx, 9
        or rdx, rcx
        mov qword[rbx + rsi + 8], rdx
        mov rdx, qword[rbp - 80]
objtool_LBB17_372:
        test rax, rax
        setne al
        or al, byte[rbp - 88]
        jne objtool_LBB17_378
        test byte[rbx + rsi + 8], 2
        je objtool_LBB17_378
        mov rax, qword[rbp - 72]
        mov eax, dword[rax]
        cmp eax, 16
        ja objtool_LBB17_376
        mov ecx, 114690
        bt ecx, eax
        jb objtool_LBB17_377
objtool_LBB17_376:
        cmp eax, 1879048193
        jne objtool_LBB17_378
objtool_LBB17_377:
        mov rax, qword[rbp - 72]
        mov dword[rax], 8
objtool_LBB17_378:
        inc r10
        jmp objtool_LBB17_335
objtool_LBB17_379:
        lea r13, [objtool_L_str_145]
        jmp objtool_LBB17_513
objtool_LBB17_380:
        lea r13, [objtool_L_str_146]
        jmp objtool_LBB17_513
objtool_LBB17_381:
        mov rcx, qword[payload]
        mov rax, qword[rbp - 96]
        mov qword[rbp - 72], rcx
        mov rax, qword[rcx + 8*rax]
        mov qword[rbp - 112], rax
        push 1
        pop r13
objtool_LBB17_382:
        cmp r13, qword[rbp - 128]
        jae objtool_LBB17_329
        mov r12, r13
        shl r12, 6
        mov rax, qword[rbp - 48]
        cmp dword[rax + r12 + 4], 17
        jne objtool_LBB17_391
        mov rax, qword[rbp - 64]
        mov rdi, qword[rax + 8*r13]
        call selected
        mov r8, qword[rbp - 56]
        test eax, eax
        je objtool_LBB17_391
        mov rax, qword[rbp - 48]
        mov r14d, dword[rax + r12 + 44]
        mov rdi, qword[rbp - 112]
        mov esi, r14d
        call symbol_section
        mov r8, qword[rbp - 56]
        mov ecx, eax
        cmp r13, rcx
        je objtool_LBB17_389
        test eax, eax
        je objtool_LBB17_389
        cmp eax, dword[rbp - 80]
        jae objtool_LBB17_389
        cmp dword[r8 + 4*rcx], 0
        je objtool_LBB17_391
objtool_LBB17_389:
        mov rdi, qword[rbp - 112]
        mov esi, r14d
        call symbol_name
        mov rdi, rax
        call output_name
        test rax, rax
        je objtool_LBB17_512
        mov r14, rax
        push 4
        pop rdi
        mov rsi, rax
        call find_rule
        test rax, rax
        mov r8, qword[rbp - 56]
        je objtool_LBB17_392
objtool_LBB17_391:
        inc r13
        jmp objtool_LBB17_382
objtool_LBB17_392:
        test bl, 1
        je objtool_LBB17_394
        push 5
        pop rdi
        mov rsi, r14
        call find_rule
        mov r8, qword[rbp - 56]
        test rax, rax
        je objtool_LBB17_391
objtool_LBB17_394:
        mov rax, qword[rbp - 48]
        add rax, r12
        add rax, 44
        mov rcx, qword[rax - 12]
        push 4
        pop rdx
objtool_LBB17_395:
        mov edx, edx
        cmp rcx, rdx
        jbe objtool_LBB17_391
        mov rsi, qword[rbp - 72]
        mov rsi, qword[rsi + 8*r13]
        mov esi, dword[rsi + rdx]
        add edx, 4
        cmp dword[r8 + 4*rsi], 0
        je objtool_LBB17_395
        mov dword[r8 + 4*r13], 1
        mov eax, dword[rax]
        mov rcx, qword[rbp - 120]
        mov byte[rcx + rax], 1
        jmp objtool_LBB17_391
objtool_LBB17_398:
        cmp word[r8 + 16], 0
        jne objtool_LBB17_513
        push 8
objtool_LBB17_400:
        pop rcx
        mov edi, dword[r8 + rcx + 4]
        mov eax, 67108864
        xor edx, edx
        div esi
        cmp edi, eax
        ja objtool_LBB17_513
        mov r9d, dword[coff_header]
        mov ebx, dword[original_count]
        mov eax, dword[r8 + rcx]
        test rax, rax
        jne objtool_LBB17_404
        test edi, edi
        jne objtool_LBB17_513
objtool_LBB17_404:
        mov qword[rbp - 64], rcx
        mov ecx, dword[input_size]
        cmp ecx, eax
        jb objtool_LBB17_513
        mov qword[rbp - 48], rdi
        mov edx, edi
        mov rdi, rsi
        mov qword[rbp - 72], rsi
        imul edx, esi
        mov rsi, rcx
        sub rsi, rax
        cmp rsi, rdx
        jb objtool_LBB17_513
        imul edi, ebx, 40
        mov qword[rbp - 88], r9
        add edi, r9d
        add edi, -40
        mov dword[rbp - 80], edi
        add r8, rax
        mov qword[rbp - 112], r8
        lea rdi, [r8 + rdx]
        mov qword[rbp - 128], rdi
        test rax, rax
        je objtool_LBB17_425
        cmp eax, dword[rbp - 80]
        jb objtool_LBB17_613
        lea edi, [rdx + 4]
        cmp rsi, rdi
        jb objtool_LBB17_613
        mov rsi, qword[rbp - 128]
        mov esi, dword[rsi]
        mov qword[rbp - 120], rsi
        cmp rsi, 4
        jb objtool_LBB17_613
        add eax, edx
        cmp ecx, eax
        jb objtool_LBB17_613
        sub rcx, rax
        cmp rcx, qword[rbp - 120]
        jb objtool_LBB17_613
        cmp dword[rbp - 120], 4
        jne objtool_LBB17_612
        push 4
        pop rax
        jmp objtool_LBB17_426
objtool_LBB17_414:
        lea r13, [objtool_L_str_141]
        jmp objtool_LBB17_513
objtool_LBB17_415:
        lea r13, [objtool_L_str_144]
        jmp objtool_LBB17_513
objtool_LBB17_416:
        lea r13, [objtool_L_str_143]
        jmp objtool_LBB17_513
objtool_LBB17_417:
        test r12d, r12d
        je objtool_LBB17_512
        push 64
        pop rdi
        push 1
        pop rsi
        mov rbx, rsi
        call reserve
        test eax, eax
        js objtool_LBB17_512
        mov ecx, dword[symtab]
        mov rax, rcx
        mov qword[rbp - 104], rcx
        test rcx, rcx
        je objtool_LBB17_486
        mov rcx, qword[new_index]
        mov rax, qword[rbp - 104]
        mov qword[rbp - 72], rcx
        mov ecx, dword[rcx + 4*rax]
        mov rax, qword[new_sections]
        mov qword[rbp - 112], rax
        mov eax, dword[strtab]
        mov qword[rbp - 200], rax
        mov qword[rbp - 240], rcx
        test rcx, rcx
        je objtool_LBB17_487
        mov rax, qword[rbp - 72]
        mov rcx, qword[rbp - 200]
        mov edx, dword[rax + 4*rcx]
        mov rax, qword[payload]
        mov rcx, qword[rbp - 104]
        mov rax, qword[rax + 8*rcx]
        mov qword[rbp - 64], rax
        mov rax, qword[sym_index]
        mov qword[rbp - 128], rax
        and dword[rax], 0
        xor eax, eax
        mov rcx, qword[new_symbols]
objtool_LBB17_422:
        cmp rax, 24
        je objtool_LBB17_442
        mov byte[rcx + rax], 0
        inc rax
        jmp objtool_LBB17_422
objtool_LBB17_424:
        lea r13, [objtool_L_str_142]
        jmp objtool_LBB17_513
objtool_LBB17_425:
        xor eax, eax
objtool_LBB17_426:
        mov qword[rbp - 120], rax
objtool_LBB17_427:
        mov rax, qword[required]
        xor ecx, ecx
        mov rdx, qword[rbp - 48]
objtool_LBB17_428:
        cmp rdx, rcx
        je objtool_LBB17_430
        mov byte[rax + rcx], 0
        inc rcx
        jmp objtool_LBB17_428
objtool_LBB17_430:
        mov rax, qword[sym_index]
        lea rcx, [4*rdx]
        xor edx, edx
objtool_LBB17_431:
        cmp rcx, rdx
        je objtool_LBB17_433
        mov byte[rax + rdx], -1
        inc rdx
        jmp objtool_LBB17_431
objtool_LBB17_433:
        mov r13, qword[names]
        xor r15d, r15d
        push 1
        pop r14
        mov rax, qword[coff_index]
        mov qword[rbp - 56], rax
objtool_LBB17_434:
        cmp r14, rbx
        jae objtool_LBB17_514
        mov r12, qword[r13 + 8*r14]
        mov rdi, r12
        call selected
        test eax, eax
        je objtool_LBB17_441
        push 3
        pop rdi
        mov rsi, r12
        call find_rule
        test rax, rax
        jne objtool_LBB17_613
        push 2
        pop rdi
        mov rsi, r12
        call find_rule
        test rax, rax
        je objtool_LBB17_440
        cmp dword[rax + 24], 0
        jns objtool_LBB17_613
        mov rax, qword[rax + 16]
        mov qword[r13 + 8*r14], rax
objtool_LBB17_440:
        inc r15d
        mov rax, qword[rbp - 56]
        mov dword[rax + 4*r14], r15d
objtool_LBB17_441:
        inc r14
        jmp objtool_LBB17_434
objtool_LBB17_442:
        mov qword[rbp - 248], rcx
        mov eax, dword[used]
        shl rdx, 6
        mov rcx, qword[rbp - 112]
        mov qword[rbp - 224], rdx
        mov qword[rcx + rdx + 24], rax
        lea rdi, [objtool_L_str_128]
        call add_string
        test eax, eax
        js objtool_LBB17_512
        mov rax, qword[rbp - 112]
        mov rcx, qword[rbp - 224]
        add rax, rcx
        add rax, 24
        mov qword[rbp - 184], rax
        mov eax, dword[symcount]
        mov qword[rbp - 88], rax
        mov al, byte[all]
        mov byte[rbp - 96], al
        mov al, byte[locals]
        mov byte[rbp - 168], al
        mov al, byte[unused]
        mov byte[rbp - 192], al
        mov al, byte[temporary]
        mov byte[rbp - 132], al
        mov al, byte[debug]
        mov byte[rbp - 131], al
        mov rax, qword[required]
        mov qword[rbp - 152], rax
        mov al, byte[keep_files]
        mov byte[rbp - 208], al
        mov al, byte[keep_global]
        mov byte[rbp - 232], al
        mov al, byte[localize_hidden]
        mov byte[rbp - 130], al
        mov al, byte[weaken_all]
        mov byte[rbp - 129], al
        mov rax, qword[rbp - 64]
        add rax, 30
        mov qword[rbp - 80], rax
        push 1
        pop rax
        mov dword[rbp - 176], eax
        mov rsi, rbx
objtool_LBB17_444:
        cmp rsi, qword[rbp - 88]
        jae objtool_LBB17_565
        mov rdi, qword[rbp - 64]
        mov qword[rbp - 56], rsi
        call symbol_name
        mov r13, rax
        mov rdi, rax
        call output_name
        mov qword[rbp - 48], rax
        test rax, rax
        je objtool_LBB17_512
        mov rax, qword[rbp - 80]
        mov bl, byte[rax - 2]
        cmp bl, 16
        setb al
        mov r15d, ebx
        and r15b, 15
        and al, byte[rbp - 168]
        or al, byte[rbp - 96]
        mov byte[rbp - 120], 1
        test al, 1
        jne objtool_LBB17_458
        test byte[rbp - 192], 1
        je objtool_LBB17_450
        cmp bl, 16
        jb objtool_LBB17_458
        mov rax, qword[rbp - 80]
        cmp word[rax], 0
        jne objtool_LBB17_453
        jmp objtool_LBB17_458
objtool_LBB17_450:
        cmp bl, 16
        setb al
        and al, byte[rbp - 132]
        cmp al, 1
        jne objtool_LBB17_453
        mov rdi, qword[rbp - 48]
        lea rsi, [objtool_L_str_150]
        call starts
        test eax, eax
        jne objtool_LBB17_458
        mov rdi, qword[rbp - 48]
        lea rsi, [objtool_L_str_152]
        call starts
        test eax, eax
        jne objtool_LBB17_458
objtool_LBB17_453:
        test byte[rbp - 131], 1
        je objtool_LBB17_457
        cmp r15b, 4
        je objtool_LBB17_458
        cmp bl, 15
        ja objtool_LBB17_457
        mov rdi, qword[rbp - 48]
        lea rsi, [objtool_L_str_153]
        call starts
        test eax, eax
        jne objtool_LBB17_458
objtool_LBB17_457:
        push 11
        pop rdi
        mov rsi, qword[rbp - 48]
        call find_rule
        test rax, rax
        setne byte[rbp - 120]
objtool_LBB17_458:
        mov rax, qword[rbp - 56]
        mov rcx, qword[rbp - 152]
        mov bl, byte[rcx + rax]
        test bl, bl
        sete r14b
        push 4
        pop rdi
        mov rsi, qword[rbp - 48]
        call find_rule
        test rax, rax
        setne r12b
        je objtool_LBB17_460
        test bl, bl
        jne objtool_LBB17_512
objtool_LBB17_460:
        cmp r15b, 4
        sete al
        test byte[rbp - 208], al
        jne objtool_LBB17_462
        push 5
        pop rdi
        mov rsi, qword[rbp - 48]
        call find_rule
        test rax, rax
        je objtool_LBB17_475
objtool_LBB17_462:
        xor r14d, r14d
objtool_LBB17_463:
        mov rdi, qword[rbp - 64]
        mov rsi, qword[rbp - 56]
        call symbol_section
        test eax, eax
        je objtool_LBB17_465
        mov eax, eax
        mov rcx, qword[rbp - 72]
        cmp dword[rcx + 4*rax], 0
        je objtool_LBB17_473
objtool_LBB17_465:
        test r14d, r14d
        jne objtool_LBB17_473
        mov rdi, r13
        call reserve_name
        test eax, eax
        je objtool_LBB17_512
        mov rcx, qword[rbp - 80]
        movzx eax, byte[rcx - 2]
        mov r15d, eax
        shr r15d, 4
        movzx ecx, word[rcx]
        test cx, cx
        je objtool_LBB17_483
        cmp cx, -14
        je objtool_LBB17_483
        mov ecx, eax
        and ecx, 15
        cmp ecx, 4
        je objtool_LBB17_483
        cmp ecx, 3
        je objtool_LBB17_483
        cmp al, 15
        ja objtool_LBB17_476
        push 8
        pop rdi
        mov rsi, qword[rbp - 48]
        call find_rule
        xor ebx, ebx
        test rax, rax
        setne bl
        jmp objtool_LBB17_484
objtool_LBB17_473:
        test bl, bl
        jne objtool_LBB17_512
        mov rax, qword[rbp - 128]
        mov rsi, qword[rbp - 56]
        and dword[rax + 4*rsi], 0
        jmp objtool_LBB17_485
objtool_LBB17_475:
        and r14b, byte[rbp - 120]
        or r12b, r14b
        movzx r14d, r12b
        jmp objtool_LBB17_463
objtool_LBB17_476:
        lea eax, [r15 - 1]
        cmp eax, 1
        ja objtool_LBB17_483
        mov rax, qword[rbp - 80]
        mov r14b, byte[rax - 1]
        push 7
        pop rdi
        mov rsi, qword[rbp - 48]
        call find_rule
        xor ebx, ebx
        test rax, rax
        jne objtool_LBB17_484
        test byte[rbp - 232], 1
        je objtool_LBB17_480
        push 9
        pop rdi
        mov rsi, qword[rbp - 48]
        call find_rule
        test rax, rax
        je objtool_LBB17_484
objtool_LBB17_480:
        and r14b, 3
        dec r14b
        cmp r14b, 2
        setb al
        and al, byte[rbp - 130]
        mov ecx, eax
        or cl, byte[rbp - 129]
        test cl, 1
        je objtool_LBB17_482
        xor al, 1
        movzx ebx, al
        add ebx, ebx
        jmp objtool_LBB17_484
objtool_LBB17_482:
        push 10
        pop rdi
        mov rsi, qword[rbp - 48]
        call find_rule
        push 2
        pop rcx
        mov ebx, ecx
        test rax, rax
        jne objtool_LBB17_484
objtool_LBB17_483:
        mov ebx, r15d
objtool_LBB17_484:
        lea eax, [rbx + 1]
        mov rcx, qword[rbp - 128]
        mov rsi, qword[rbp - 56]
        mov dword[rcx + 4*rsi], eax
        cmp ebx, 1
        adc dword[rbp - 176], 0
objtool_LBB17_485:
        inc rsi
        add qword[rbp - 80], 24
        jmp objtool_LBB17_444
objtool_LBB17_486:
        mov rax, qword[new_sections]
        mov qword[rbp - 112], rax
        mov rax, qword[new_index]
        mov qword[rbp - 72], rax
        mov eax, dword[strtab]
        mov qword[rbp - 200], rax
objtool_LBB17_487:
        mov eax, dword[shstrings]
        mov rcx, qword[rbp - 72]
        mov ebx, dword[rcx + 4*rax]
        cmp eax, dword[rbp - 200]
        jne objtool_LBB17_489
        mov rax, qword[rbp - 104]
        mov rcx, qword[rbp - 72]
        cmp dword[rcx + 4*rax], 0
        jne objtool_LBB17_490
objtool_LBB17_489:
        mov eax, dword[used]
        mov rcx, rbx
        shl rcx, 6
        mov rdx, qword[rbp - 112]
        mov qword[rdx + rcx + 24], rax
        lea rdi, [objtool_L_str_128]
        call add_string
        test eax, eax
        js objtool_LBB17_512
objtool_LBB17_490:
        shl rbx, 6
        mov rax, qword[rbp - 112]
        mov qword[rbp - 128], rbx
        add rax, rbx
        add rax, 24
        mov qword[rbp - 48], rax
        push 1
        pop rbx
        mov eax, dword[sec_count]
        mov dword[rbp - 64], eax
objtool_LBB17_491:
        mov eax, dword[rbp - 64]
        cmp rbx, rax
        jae objtool_LBB17_518
        mov rax, qword[new_index]
        mov eax, dword[rax + 4*rbx]
        mov qword[rbp - 56], rax
        test rax, rax
        je objtool_LBB17_506
        mov r12, qword[sections]
        mov rax, rbx
        shl rax, 6
        cmp dword[r12 + rax + 4], 4
        mov r14d, ebx
        jne objtool_LBB17_495
        mov r14d, dword[r12 + rax + 44]
objtool_LBB17_495:
        mov edi, r14d
        call prefix_for
        mov r15, rax
        mov r13d, r14d
        cmp rbx, r13
        jne objtool_LBB17_497
objtool_LBB17_496:
        mov r14, qword[names]
        mov rsi, qword[r14 + 8*rbx]
        mov rdi, r15
        call add_prefixed
        mov dword[rbp - 80], eax
        jmp objtool_LBB17_502
objtool_LBB17_497:
        test r15, r15
        je objtool_LBB17_499
        cmp byte[r15], 0
        jne objtool_LBB17_500
objtool_LBB17_499:
        mov rax, qword[payload]
        mov ecx, dword[shstrings]
        mov rdx, r13
        shl rdx, 6
        mov esi, dword[r12 + rdx]
        add rsi, qword[rax + 8*rcx]
        push 2
        pop rdi
        call find_rule
        test rax, rax
        je objtool_LBB17_496
objtool_LBB17_500:
        push 5
        pop rdi
        push 1
        pop rsi
        call reserve
        mov dword[rbp - 80], eax
        test eax, eax
        js objtool_LBB17_512
        mov eax, dword[sec_count]
        mov dword[rbp - 64], eax
        mov edi, dword[rbp - 80]
        add rdi, qword[result_bytes]
        lea rsi, [objtool_L_str_151]
        push 5
        pop rdx
        call memcpy
        mov r14, qword[names]
        mov rsi, qword[r14 + 8*r13]
        mov rdi, r15
        call add_prefixed
objtool_LBB17_502:
        test eax, eax
        js objtool_LBB17_512
        mov eax, dword[original_count]
        cmp rbx, rax
        jae objtool_LBB17_507
        mov rax, qword[new_sections]
        mov qword[rbp - 72], rax
objtool_LBB17_505:
        mov rax, qword[rbp - 48]
        mov ecx, dword[rbp - 80]
        sub ecx, dword[rax]
        mov rax, qword[rbp - 56]
        shl rax, 6
        mov rdx, qword[rbp - 72]
        mov dword[rdx + rax], ecx
objtool_LBB17_506:
        inc rbx
        jmp objtool_LBB17_491
objtool_LBB17_507:
        mov rcx, qword[new_index]
        mov eax, dword[shndx]
        cmp dword[rcx + 4*rax], 0
        je objtool_LBB17_509
        mov rdi, qword[r14 + 8*rbx]
        mov rsi, qword[r14 + 8*rax]
        call same
        test eax, eax
        jne objtool_LBB17_512
objtool_LBB17_509:
        mov r15, qword[result_bytes]
        mov rax, qword[new_sections]
        mov qword[rbp - 72], rax
        lea r12, [rax + 64]
        xor r13d, r13d
objtool_LBB17_510:
        inc r13
        cmp r13, qword[rbp - 56]
        jae objtool_LBB17_505
        mov rdi, qword[r14 + 8*rbx]
        mov rax, qword[rbp - 48]
        mov rax, qword[rax]
        add rax, r15
        mov esi, dword[r12]
        add r12, 64
        add rsi, rax
        call same
        test eax, eax
        je objtool_LBB17_510
objtool_LBB17_512:
        lea r13, [objtool_L_str_122]
objtool_LBB17_513:
        mov rax, r13
        add rsp, 280
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
objtool_LBB17_514:
        test r15d, r15d
        je objtool_LBB17_613
        imul eax, r15d, 40
        mov dword[rbp - 168], eax
        mov rdi, qword[rbp - 88]
        add edi, eax
        push 1
        pop rsi
        mov qword[rbp - 56], rsi
        call reserve
        test eax, eax
        js objtool_LBB17_613
        mov rdi, qword[result_bytes]
        mov rsi, qword[source_bytes]
        mov edx, dword[coff_header]
        mov qword[rbp - 88], rdi
        call memcpy
        mov eax, r15d
        shr eax, 8
        cmp dword[rbp - 72], 20
        jne objtool_LBB17_577
        mov rcx, qword[rbp - 88]
        mov byte[rcx + 44], r15b
        mov byte[rcx + 45], al
        mov eax, r15d
        shr eax, 16
        mov byte[rcx + 46], al
        shr r15d, 24
        push 47
        pop rcx
        mov eax, r15d
        jmp objtool_LBB17_578
objtool_LBB17_518:
        mov eax, dword[used]
        mov rcx, qword[rbp - 48]
        sub rax, qword[rcx]
        mov rcx, qword[rbp - 112]
        mov rdx, qword[rbp - 128]
        mov qword[rcx + rdx + 32], rax
        push 1
        pop rax
        mov qword[rbp - 56], rax
objtool_LBB17_519:
        mov eax, dword[rbp - 64]
        cmp qword[rbp - 56], rax
        jae objtool_LBB17_648
        mov rax, qword[new_index]
        mov rcx, qword[rbp - 56]
        mov ebx, dword[rax + 4*rcx]
        test rbx, rbx
        je objtool_LBB17_531
        mov eax, dword[strtab]
        cmp qword[rbp - 56], rax
        je objtool_LBB17_531
        mov eax, dword[shstrings]
        cmp qword[rbp - 56], rax
        je objtool_LBB17_531
        mov r14, qword[new_sections]
        shl rbx, 6
        mov eax, dword[r14 + rbx + 4]
        cmp eax, 8
        je objtool_LBB17_526
        mov edi, 0
        cmp eax, 1879002115
        je objtool_LBB17_527
        mov rdi, qword[r14 + rbx + 32]
        jmp objtool_LBB17_527
objtool_LBB17_526:
        xor edi, edi
objtool_LBB17_527:
        mov rsi, qword[r14 + rbx + 48]
        call reserve
        test eax, eax
        js objtool_LBB17_512
        mov r12d, eax
        mov eax, eax
        mov qword[r14 + rbx + 24], rax
        add rax, qword[result_bytes]
        mov qword[rbp - 48], rax
        mov eax, dword[symtab]
        cmp qword[rbp - 56], rax
        jne objtool_LBB17_532
        mov rsi, qword[new_symbols]
objtool_LBB17_530:
        mov rdx, qword[r14 + rbx + 32]
        mov rdi, qword[rbp - 48]
        call memcpy
objtool_LBB17_531:
        inc qword[rbp - 56]
        mov eax, dword[sec_count]
        mov dword[rbp - 64], eax
        jmp objtool_LBB17_519
objtool_LBB17_532:
        mov ecx, dword[shndx]
        cmp qword[rbp - 56], rcx
        jne objtool_LBB17_536
        mov rcx, qword[r14 + rbx + 32]
        xor edx, edx
        mov rsi, qword[rbp - 48]
objtool_LBB17_534:
        cmp rcx, rdx
        je objtool_LBB17_543
        mov byte[rsi + rdx], 0
        inc rdx
        jmp objtool_LBB17_534
objtool_LBB17_536:
        lea rax, [r14 + rbx]
        add rax, 4
        mov eax, dword[rax]
        cmp eax, 1879002115
        je objtool_LBB17_549
        cmp eax, 8
        je objtool_LBB17_531
        cmp eax, 17
        je objtool_LBB17_556
        cmp eax, 4
        jne objtool_LBB17_562
        mov rax, qword[payload]
        mov rcx, qword[rbp - 56]
        mov r12, qword[rax + 8*rcx]
        add rbx, r14
        add rbx, 32
        xor r14d, r14d
        mov r13, qword[sym_index]
        xor eax, eax
objtool_LBB17_541:
        mov r15d, eax
        mov rax, qword[rbx]
        xor edx, edx
        push 24
        pop rcx
        div rcx
        cmp rax, r15
        jbe objtool_LBB17_531
        imul rax, r15, 24
        movups xmm0, dqword[r12 + rax]
        movaps dqword[rbp - 320], xmm0
        mov rax, qword[r12 + rax + 16]
        mov qword[rbp - 304], rax
        mov rax, qword[rbp - 312]
        shr rax, 32
        mov eax, dword[r13 + 4*rax]
        mov dword[rbp - 308], eax
        mov edi, r14d
        add rdi, qword[rbp - 48]
        lea rsi, [rbp - 320]
        push 24
        pop rdx
        call memcpy
        lea eax, [r15 + 1]
        add r14d, 24
        jmp objtool_LBB17_541
objtool_LBB17_543:
        mov rcx, qword[payload]
        mov rax, qword[rcx + 8*rax]
        mov qword[rbp - 64], rax
        mov ebx, dword[symcount]
        mov r14, qword[sym_index]
        mov r15, qword[new_symbols]
        mov rax, qword[new_index]
        mov qword[rbp - 80], rax
        push 1
        pop r12
objtool_LBB17_544:
        cmp r12, rbx
        jae objtool_LBB17_531
        mov r13d, dword[r14 + 4*r12]
        test r13, r13
        je objtool_LBB17_548
        imul rax, r13, 24
        cmp word[r15 + rax + 6], -1
        jne objtool_LBB17_548
        shl r13d, 2
        mov rdi, qword[rbp - 64]
        mov esi, r12d
        call symbol_section
        mov eax, eax
        mov rcx, qword[rbp - 80]
        mov eax, dword[rcx + 4*rax]
        mov rcx, qword[rbp - 48]
        mov dword[rcx + r13], eax
objtool_LBB17_548:
        inc r12
        jmp objtool_LBB17_544
objtool_LBB17_549:
        mov rax, qword[payload]
        mov rcx, qword[rbp - 56]
        mov rax, qword[rax + 8*rcx]
        mov qword[rbp - 320], rax
        add rbx, r14
        add rbx, 32
        mov r13, qword[rbx]
        add r13, rax
objtool_LBB17_550:
        cmp rax, r13
        jae objtool_LBB17_564
        mov r14, qword[sym_index]
        lea rdi, [rbp - 320]
        mov rsi, r13
        call addrsig_next
        mov eax, eax
        mov r14d, dword[r14 + 4*rax]
objtool_LBB17_552:
        test r14d, r14d
        je objtool_LBB17_555
        push 1
        pop rdi
        mov rsi, rdi
        call reserve
        test eax, eax
        js objtool_LBB17_512
        mov ecx, r14d
        and ecx, 127
        xor edx, edx
        cmp r14d, 127
        seta dl
        shl edx, 7
        or edx, ecx
        mov rcx, qword[result_bytes]
        mov eax, eax
        mov byte[rcx + rax], dl
        shr r14d, 7
        jmp objtool_LBB17_552
objtool_LBB17_555:
        mov rax, qword[rbp - 320]
        jmp objtool_LBB17_550
objtool_LBB17_556:
        mov rax, qword[sym_index]
        mov ecx, dword[r14 + rbx + 44]
        mov eax, dword[rax + 4*rcx]
        mov dword[r14 + rbx + 44], eax
        test eax, eax
        je objtool_LBB17_512
        mov r12, qword[payload]
        mov r15, qword[rbp - 56]
        mov rsi, qword[r12 + 8*r15]
        mov rdi, qword[rbp - 48]
        push 4
        pop rdx
        call memcpy
        mov rax, qword[sections]
        mov rcx, r15
        shl rcx, 6
        add rax, rcx
        add rax, 32
        mov rcx, qword[new_index]
        push 4
        pop rsi
        mov edx, esi
objtool_LBB17_558:
        mov esi, esi
        mov edi, edx
        cmp qword[rax], rsi
        jbe objtool_LBB17_563
        mov r8, qword[rbp - 56]
        mov r8, qword[r12 + 8*r8]
        mov r8d, dword[r8 + rsi]
        mov r8d, dword[rcx + 4*r8]
        test r8d, r8d
        je objtool_LBB17_561
        mov r9, qword[rbp - 48]
        mov dword[r9 + rdi], r8d
        add edx, 4
objtool_LBB17_561:
        add esi, 4
        jmp objtool_LBB17_558
objtool_LBB17_562:
        mov rax, qword[payload]
        mov rcx, qword[rbp - 56]
        mov rsi, qword[rax + 8*rcx]
        jmp objtool_LBB17_530
objtool_LBB17_563:
        cmp qword[r14 + rbx + 32], rdi
        je objtool_LBB17_531
        jmp objtool_LBB17_512
objtool_LBB17_564:
        mov eax, dword[used]
        sub eax, r12d
        mov qword[rbx], rax
        jmp objtool_LBB17_531
objtool_LBB17_565:
        mov rax, qword[rbp - 64]
        lea r13, [rax + 32]
        push 1
        pop rax
        mov dword[rbp - 120], 0
        push 1
        pop r12
        mov ecx, dword[rbp - 176]
        mov dword[rbp - 56], ecx
        mov dword[rbp - 48], eax
objtool_LBB17_566:
        cmp r12, qword[rbp - 88]
        jae objtool_LBB17_654
        mov rax, qword[rbp - 128]
        mov r15d, dword[rax + 4*r12]
        test r15d, r15d
        je objtool_LBB17_576
        mov bl, byte[r13 - 4]
        mov al, byte[r13 - 3]
        mov byte[rbp - 80], al
        movzx r14d, word[r13 - 2]
        movups xmm0, dqword[r13]
        movaps dqword[rbp - 320], xmm0
        mov rdi, qword[rbp - 64]
        mov esi, r12d
        call symbol_section
        test eax, eax
        je objtool_LBB17_570
        mov eax, eax
        mov rcx, qword[rbp - 72]
        mov r14d, dword[rcx + 4*rax]
        cmp r14d, 65280
        mov eax, 65535
        cmovae r14d, eax
        mov eax, dword[rbp - 120]
        push 1
        pop rcx
        cmovae eax, ecx
        mov dword[rbp - 120], eax
objtool_LBB17_570:
        mov rdi, qword[rbp - 64]
        mov esi, r12d
        call symbol_name
        mov rdi, rax
        call output_name
        test rax, rax
        je objtool_LBB17_512
        cmp byte[rax], 0
        je objtool_LBB17_573
        mov rdi, rax
        call add_string
        jmp objtool_LBB17_574
objtool_LBB17_573:
        mov rax, qword[rbp - 184]
        mov eax, dword[rax]
objtool_LBB17_574:
        test eax, eax
        js objtool_LBB17_512
        dec r15d
        and bl, 15
        mov ecx, r15d
        shl cl, 4
        or cl, bl
        mov rdx, qword[rbp - 184]
        sub eax, dword[rdx]
        xor edx, edx
        xor esi, esi
        test r15d, r15d
        sete dl
        setne sil
        mov r8d, dword[rbp - 48]
        mov edi, r8d
        mov r9d, dword[rbp - 56]
        cmovne edi, r9d
        add r9d, esi
        mov dword[rbp - 56], r9d
        add r8d, edx
        mov dword[rbp - 48], r8d
        imul rdx, rdi, 24
        mov rsi, qword[rbp - 248]
        mov dword[rsi + rdx], eax
        mov byte[rsi + rdx + 4], cl
        mov al, byte[rbp - 80]
        mov byte[rsi + rdx + 5], al
        mov word[rsi + rdx + 6], r14w
        movaps xmm0, dqword[rbp - 320]
        movups dqword[rsi + rdx + 8], xmm0
        mov rax, qword[rbp - 128]
        mov dword[rax + 4*r12], edi
objtool_LBB17_576:
        inc r12
        add r13, 24
        jmp objtool_LBB17_566
objtool_LBB17_577:
        mov rcx, qword[rbp - 88]
        mov byte[rcx + 2], r15b
        push 3
        pop rcx
objtool_LBB17_578:
        mov rdx, qword[rbp - 88]
        mov byte[rdx + rcx], al
objtool_LBB17_579:
        mov r14d, dword[original_count]
        cmp qword[rbp - 56], r14
        jae objtool_LBB17_658
        mov rax, qword[coff_index]
        mov rcx, qword[rbp - 56]
        mov r15d, dword[rax + 4*rcx]
        test r15d, r15d
        je objtool_LBB17_611
        mov rdi, qword[source_bytes]
        mov r12d, dword[coff_header]
        lea rax, [rdi + r12]
        imul ecx, dword[rbp - 56], 40
        add ecx, -40
        cmp word[rcx + rax + 34], 0
        jne objtool_LBB17_613
        lea r14, [rax + rcx]
        mov ebx, dword[rcx + rax + 36]
        mov esi, dword[input_size]
        mov rdx, r14
        mov ecx, dword[rbp - 80]
        lea r8, [rbp - 216]
        lea r9, [rbp - 320]
        call relocation_table
        test eax, eax
        je objtool_LBB17_613
        add r12, qword[rbp - 88]
        imul r15d, r15d, 40
        add r15d, -40
        add r15, r12
        mov rdi, r15
        mov rsi, r14
        push 40
        pop rdx
        call memcpy
        xor eax, eax
objtool_LBB17_584:
        cmp rax, 16
        je objtool_LBB17_586
        mov byte[r15 + rax + 20], 0
        inc rax
        jmp objtool_LBB17_584
objtool_LBB17_586:
        mov qword[rbp - 104], r15
        test bl, bl
        js objtool_LBB17_591
        mov rax, qword[sections]
        mov r15, qword[rbp - 56]
        shl r15, 6
        mov rdi, qword[rax + r15 + 32]
        test rdi, rdi
        je objtool_LBB17_591
        mov eax, dword[rbp - 80]
        cmp dword[r14 + 20], eax
        jb objtool_LBB17_613
        push 4
        pop rsi
        call reserve
        test eax, eax
        js objtool_LBB17_613
        mov rcx, qword[rbp - 104]
        mov dword[rcx + 20], eax
        mov rcx, qword[result_bytes]
        mov edi, eax
        mov qword[rbp - 88], rcx
        add rdi, rcx
        mov rax, qword[payload]
        mov rcx, qword[rbp - 56]
        mov rsi, qword[rax + 8*rcx]
        mov rax, qword[sections]
        mov rdx, qword[rax + r15 + 32]
        call memcpy
objtool_LBB17_591:
        cmp byte[all], 0
        jne objtool_LBB17_610
        mov eax, dword[rbp - 320]
        mov qword[rbp - 96], rax
        test eax, eax
        je objtool_LBB17_610
        test bl, bl
        js objtool_LBB17_613
        shr ebx, 24
        and ebx, 1
        mov rax, qword[rbp - 96]
        lea r13d, [rax + rbx]
        imul rdi, r13, 10
        push 2
        pop rsi
        call reserve
        test eax, eax
        js objtool_LBB17_613
        mov r12d, eax
        mov rax, qword[result_bytes]
        mov edi, r12d
        mov qword[rbp - 88], rax
        add rdi, rax
        mov r15d, dword[rbp - 216]
        add r15, qword[source_bytes]
        imul rax, rbx, 10
        mov rsi, r15
        sub rsi, rax
        imul edx, r13d, 10
        call memcpy
        mov rcx, qword[rbp - 104]
        mov dword[rcx + 24], r12d
        movzx eax, word[r14 + 32]
        mov word[rcx + 32], ax
        mov rax, qword[sections]
        mov rcx, qword[rbp - 56]
        shl rcx, 6
        add rax, rcx
        add rax, 32
        mov rcx, qword[required]
        imul rdx, qword[rbp - 96], 10
        xor esi, esi
objtool_LBB17_596:
        cmp rdx, rsi
        je objtool_LBB17_611
        mov edi, esi
        and edi, -2
        movzx r9d, word[r15 + rdi + 8]
        test r9d, r9d
        je objtool_LBB17_609
        mov r8d, dword[r15 + rdi + 4]
        push 8
        pop r10
        cmp r9d, 1
        je objtool_LBB17_605
        cmp r9d, 10
        je objtool_LBB17_603
        cmp r9d, 15
        jne objtool_LBB17_604
        test rsi, rsi
        je objtool_LBB17_613
        cmp word[r15 + rdi - 2], 14
        je objtool_LBB17_609
        jmp objtool_LBB17_613
objtool_LBB17_603:
        push 2
        pop r10
        jmp objtool_LBB17_605
objtool_LBB17_604:
        xor r10d, r10d
        cmp r9w, 12
        setne r10b
        lea r10, [r10 + 2*r10]
        inc r10
objtool_LBB17_605:
        cmp r8d, dword[rbp - 48]
        jae objtool_LBB17_613
        cmp r9w, 16
        ja objtool_LBB17_613
        mov edi, dword[r15 + rdi]
        add r10, rdi
        cmp r10, qword[rax]
        ja objtool_LBB17_613
        mov byte[rcx + r8], 1
objtool_LBB17_609:
        add rsi, 10
        jmp objtool_LBB17_596
objtool_LBB17_610:
        mov rcx, qword[rbp - 104]
        mov byte[rcx + 36], bl
        mov byte[rcx + 37], bh
        mov eax, ebx
        shr eax, 16
        mov byte[rcx + 38], al
        shr ebx, 24
        and bl, -2
        mov byte[rcx + 39], bl
objtool_LBB17_611:
        inc qword[rbp - 56]
        jmp objtool_LBB17_579
objtool_LBB17_612:
        mov rax, qword[rbp - 120]
        dec eax
        mov rcx, qword[rbp - 128]
        cmp byte[rcx + rax], 0
        je objtool_LBB17_427
objtool_LBB17_613:
        lea r13, [objtool_L_str_120]
        jmp objtool_LBB17_513
objtool_LBB17_614:
        mov eax, dword[symcount]
        mov qword[rbp - 112], rax
        lea rax, [4*r13]
        mov qword[rbp - 104], rax
        mov eax, dword[strtab]
        mov qword[rbp - 96], rax
        push 1
        pop r15
        mov rax, qword[group_of]
        mov qword[rbp - 72], rax
objtool_LBB17_615:
        cmp r15, r13
        jae objtool_LBB17_718
        mov rax, r15
        shl rax, 6
        mov rcx, qword[rbp - 64]
        cmp dword[rcx + rax + 4], 17
        jne objtool_LBB17_647
        test r12b, r12b
        jne objtool_LBB17_34
        mov rcx, qword[rbp - 64]
        mov edx, dword[rbp - 120]
        cmp dword[rcx + rax + 40], edx
        jne objtool_LBB17_34
        mov rcx, qword[rbp - 64]
        mov esi, dword[rcx + rax + 44]
        test rsi, rsi
        je objtool_LBB17_34
        cmp esi, dword[rbp - 112]
        jae objtool_LBB17_34
        mov rcx, qword[rbp - 64]
        mov rcx, qword[rcx + rax + 32]
        mov qword[rbp - 128], rcx
        cmp rcx, 8
        jb objtool_LBB17_34
        mov rcx, qword[rbp - 128]
        cmp rcx, qword[rbp - 104]
        ja objtool_LBB17_34
        mov rcx, qword[rbp - 128]
        and ecx, 3
        jne objtool_LBB17_34
        mov rcx, qword[rbp - 64]
        cmp qword[rcx + rax + 56], 4
        jne objtool_LBB17_34
        mov rcx, qword[rbp - 64]
        cmp qword[rcx + rax + 48], 4
        jne objtool_LBB17_34
        mov rcx, qword[rbp - 64]
        test byte[rcx + rax + 24], 3
        jne objtool_LBB17_34
        mov rcx, qword[rbp - 64]
        cmp qword[rcx + rax + 8], 0
        jne objtool_LBB17_34
        mov rax, qword[rbp - 80]
        mov rax, qword[rax + 8*r15]
        mov qword[rbp - 88], rax
        cmp dword[rax], 1
        ja objtool_LBB17_34
        mov rax, qword[rbp - 80]
        mov rcx, qword[rbp - 56]
        mov r14, qword[rax + 8*rcx]
        imul rbx, rsi, 24
        mov rdi, r14
        call symbol_section
        mov dl, byte[r14 + rbx + 4]
        and dl, 15
        cmp dl, 4
        je objtool_LBB17_34
        mov r8, r14
        mov ecx, eax
        cmp eax, r13d
        jae objtool_LBB17_633
        cmp r15, rcx
        je objtool_LBB17_633
        mov rsi, rcx
        shl rsi, 6
        mov rdi, qword[rbp - 64]
        cmp dword[rdi + rsi + 4], 17
        je objtool_LBB17_34
objtool_LBB17_633:
        add r8, rbx
        mov rsi, qword[rbp - 80]
        mov rdi, qword[rbp - 96]
        mov rsi, qword[rsi + 8*rdi]
        mov edi, dword[r8]
        cmp byte[rsi + rdi], 0
        jne objtool_LBB17_638
        cmp dl, 3
        jne objtool_LBB17_34
        test eax, eax
        je objtool_LBB17_34
        cmp eax, r13d
        jae objtool_LBB17_34
        mov rax, qword[rbp - 48]
        mov rax, qword[rax + 8*rcx]
        cmp byte[rax], 0
        je objtool_LBB17_34
objtool_LBB17_638:
        push 4
        pop rax
objtool_LBB17_639:
        mov eax, eax
        cmp qword[rbp - 128], rax
        jbe objtool_LBB17_647
        mov rcx, qword[rbp - 88]
        mov ecx, dword[rcx + rax]
        cmp ecx, r13d
        jae objtool_LBB17_34
        cmp r15, rcx
        jae objtool_LBB17_34
        mov rdx, qword[rbp - 72]
        cmp dword[rdx + 4*rcx], 0
        jne objtool_LBB17_34
        mov rdx, rcx
        shl rdx, 6
        mov rsi, qword[rbp - 64]
        mov edx, dword[rsi + rdx + 4]
        cmp edx, 18
        ja objtool_LBB17_645
        mov esi, 393228
        bt esi, edx
        jb objtool_LBB17_34
objtool_LBB17_645:
        cmp edx, 1879002115
        je objtool_LBB17_34
        mov rdx, qword[rbp - 72]
        mov dword[rdx + 4*rcx], r15d
        add eax, 4
        jmp objtool_LBB17_639
objtool_LBB17_647:
        inc r15
        jmp objtool_LBB17_615
objtool_LBB17_648:
        mov r14, qword[rbp - 144]
        shl r14d, 6
        push 8
        pop rsi
        mov rdi, r14
        call reserve
        test eax, eax
        lea r13, [objtool_L_str_122]
        js objtool_LBB17_513
        mov ebx, eax
        mov qword[hdr+40], rbx
        mov rax, qword[new_index]
        mov ecx, dword[shstrings]
        mov eax, dword[rax + 4*rcx]
        cmp eax, 65280
        mov ecx, 65535
        cmovb ecx, eax
        mov word[hdr+62], cx
        mov r12, qword[new_sections]
        cmp cx, -1
        jne objtool_LBB17_651
        mov dword[r12 + 40], eax
objtool_LBB17_651:
        xor eax, eax
        mov rcx, qword[rbp - 144]
        cmp ecx, 65280
        cmovb eax, ecx
        mov word[hdr+60], ax
        test ax, ax
        jne objtool_LBB17_653
        mov eax, dword[rbp - 144]
        mov qword[r12 + 32], rax
objtool_LBB17_653:
        mov r15, qword[result_bytes]
        lea rsi, [hdr]
        push 64
        pop rdx
        mov rdi, r15
        call memcpy
        add rbx, r15
        mov rdi, rbx
        mov rsi, r12
        mov rdx, r14
        call memcpy
        jmp objtool_LBB17_234
objtool_LBB17_654:
        mov eax, dword[used]
        mov rcx, qword[rbp - 184]
        sub rax, qword[rcx]
        mov rcx, qword[rbp - 112]
        mov rdx, qword[rbp - 224]
        mov qword[rcx + rdx + 32], rax
        imul eax, dword[rbp - 56], 24
        mov rdx, qword[rbp - 240]
        shl rdx, 6
        mov qword[rcx + rdx + 32], rax
        mov eax, dword[rbp - 176]
        mov dword[rcx + rdx + 44], eax
        cmp dword[rbp - 120], 0
        je objtool_LBB17_487
        mov eax, dword[shndx]
        test rax, rax
        je objtool_LBB17_512
        mov rcx, qword[rbp - 144]
        cmp ecx, dword[sec_count]
        jae objtool_LBB17_512
        mov rcx, qword[rbp - 144]
        mov rdi, qword[rbp - 72]
        mov dword[rdi + 4*rax], ecx
        mov eax, ecx
        inc ecx
        shl rax, 6
        mov edx, dword[rbp - 56]
        shl rdx, 2
        mov rsi, qword[rbp - 104]
        mov esi, dword[rdi + 4*rsi]
        mov rdi, 77309411328
        mov r8, qword[rbp - 112]
        mov qword[r8 + rax], rdi
        xorps xmm0, xmm0
        movups dqword[r8 + rax + 8], xmm0
        and qword[r8 + rax + 24], 0
        mov qword[r8 + rax + 32], rdx
        mov dword[r8 + rax + 40], esi
        and dword[r8 + rax + 44], 0
        push 4
        pop rdx
        mov qword[r8 + rax + 48], rdx
        mov qword[r8 + rax + 56], rdx
        mov eax, ecx
        mov qword[rbp - 144], rax
        jmp objtool_LBB17_487
objtool_LBB17_658:
        xor ecx, ecx
        mov rax, qword[rbp - 72]
        cmp rax, 20
        setne cl
        shl ecx, 16
        add ecx, -2
        mov dword[rbp - 152], ecx
        lea ecx, [rax - 1]
        mov qword[rbp - 56], rcx
        add eax, -2
        mov qword[rbp - 80], rax
        mov al, byte[all]
        mov byte[rbp - 200], al
        xor eax, eax
        mov rcx, qword[required]
        mov qword[rbp - 192], rcx
objtool_LBB17_659:
        cmp dword[rbp - 48], eax
        jbe objtool_LBB17_676
        mov ecx, eax
        mov rdx, qword[rbp - 72]
        imul ecx, edx
        add rcx, qword[rbp - 112]
        cmp rdx, 20
        jne objtool_LBB17_662
        mov esi, dword[rcx + 12]
        jmp objtool_LBB17_663
objtool_LBB17_662:
        movzx esi, word[rcx + 12]
objtool_LBB17_663:
        mov rdx, qword[rbp - 56]
        movzx edx, byte[rcx + rdx]
        mov rdi, qword[rbp - 48]
        sub edi, eax
        cmp edi, edx
        jbe objtool_LBB17_613
        cmp esi, r14d
        jb objtool_LBB17_666
        cmp esi, dword[rbp - 152]
        jb objtool_LBB17_613
objtool_LBB17_666:
        mov rdi, qword[rbp - 80]
        cmp byte[rcx + rdi], 105
        jne objtool_LBB17_675
        test esi, esi
        jne objtool_LBB17_675
        cmp dword[rcx + 8], 0
        jne objtool_LBB17_675
        cmp edx, 1
        jne objtool_LBB17_613
        mov rsi, qword[rbp - 72]
        mov esi, dword[rcx + rsi]
        cmp esi, dword[rbp - 48]
        jae objtool_LBB17_613
        cmp esi, eax
        je objtool_LBB17_613
        mov rdi, qword[rbp - 72]
        mov ecx, dword[rcx + rdi + 4]
        add ecx, -5
        cmp ecx, -4
        jb objtool_LBB17_613
        test byte[rbp - 200], 1
        jne objtool_LBB17_675
        mov rcx, qword[rbp - 192]
        mov byte[rcx + rsi], 1
objtool_LBB17_675:
        add eax, edx
        inc eax
        jmp objtool_LBB17_659
objtool_LBB17_676:
        mov al, byte[debug]
        mov byte[rbp - 224], al
        mov al, byte[unused]
        mov cl, byte[locals]
        mov byte[rbp - 130], al
        or cl, al
        mov byte[rbp - 129], cl
        mov al, byte[temporary]
        mov byte[rbp - 153], al
        mov al, byte[keep_files]
        mov byte[rbp - 131], al
        mov rax, qword[coff_index]
        mov qword[rbp - 240], rax
        xor eax, eax
        mov qword[rbp - 88], rax
        mov rax, qword[sym_index]
        mov qword[rbp - 232], rax
        xor eax, eax
        mov qword[rbp - 176], rax
objtool_LBB17_677:
        mov rax, qword[rbp - 88]
        cmp eax, dword[rbp - 48]
        jae objtool_LBB17_746
        mov r13, qword[rbp - 88]
        mov rax, qword[rbp - 72]
        imul r13d, eax
        add r13, qword[rbp - 112]
        cmp rax, 20
        jne objtool_LBB17_680
        mov eax, dword[r13 + 12]
        jmp objtool_LBB17_681
objtool_LBB17_680:
        movzx eax, word[r13 + 12]
objtool_LBB17_681:
        mov dword[rbp - 104], eax
        mov rax, qword[rbp - 80]
        movzx eax, byte[r13 + rax]
        mov dword[rbp - 96], eax
        mov rax, qword[rbp - 56]
        movzx eax, byte[r13 + rax]
        mov qword[rbp - 144], rax
        mov rdi, r13
        mov rsi, qword[rbp - 128]
        mov rdx, qword[rbp - 120]
        lea rcx, [rbp - 320]
        call coff_symbol
        mov qword[rbp - 208], rax
        test rax, rax
        je objtool_LBB17_613
        mov rdi, qword[rbp - 208]
        call output_name
        test rax, rax
        je objtool_LBB17_613
        mov r12, rax
        mov al, 1
        mov dword[rbp - 184], eax
        test byte[rbp - 200], 1
        jne objtool_LBB17_695
        test byte[rbp - 224], 1
        je objtool_LBB17_687
        cmp dword[rbp - 96], 103
        je objtool_LBB17_695
        mov eax, dword[rbp - 104]
        cmp eax, dword[rbp - 152]
        je objtool_LBB17_695
objtool_LBB17_687:
        cmp dword[rbp - 96], 2
        je objtool_LBB17_692
        cmp dword[rbp - 96], 105
        je objtool_LBB17_692
        test byte[rbp - 129], 1
        jne objtool_LBB17_695
        test byte[rbp - 153], 1
        je objtool_LBB17_692
        mov rdi, r12
        lea rsi, [objtool_L_str_150]
        call starts
        test eax, eax
        jne objtool_LBB17_695
objtool_LBB17_692:
        cmp dword[rbp - 104], 0
        sete al
        and al, byte[rbp - 130]
        cmp al, 1
        jne objtool_LBB17_694
        cmp dword[r13 + 8], 0
        sete al
        mov dword[rbp - 184], eax
        jmp objtool_LBB17_695
objtool_LBB17_694:
        mov dword[rbp - 184], 0
objtool_LBB17_695:
        mov ecx, dword[rbp - 88]
        mov rax, qword[rbp - 192]
        mov qword[rbp - 248], rcx
        mov r15b, byte[rax + rcx]
        test r15b, r15b
        sete byte[rbp - 132]
        push 4
        pop rdi
        mov rsi, r12
        call find_rule
        test rax, rax
        setne bl
        je objtool_LBB17_697
        test r15b, r15b
        jne objtool_LBB17_613
objtool_LBB17_697:
        cmp dword[rbp - 96], 103
        sete al
        test byte[rbp - 131], al
        jne objtool_LBB17_699
        push 5
        pop rdi
        mov rsi, r12
        call find_rule
        test rax, rax
        je objtool_LBB17_717
objtool_LBB17_699:
        xor eax, eax
objtool_LBB17_700:
        cmp dword[rbp - 104], 0
        je objtool_LBB17_703
        cmp dword[rbp - 104], r14d
        jae objtool_LBB17_703
        mov ecx, dword[rbp - 104]
        mov rdx, qword[rbp - 240]
        cmp dword[rdx + 4*rcx], 0
        je objtool_LBB17_704
objtool_LBB17_703:
        test eax, eax
        je objtool_LBB17_705
objtool_LBB17_704:
        test r15b, r15b
        je objtool_LBB17_716
        jmp objtool_LBB17_613
objtool_LBB17_705:
        mov rdi, qword[rbp - 208]
        call reserve_name
        test eax, eax
        je objtool_LBB17_613
        cmp dword[rbp - 144], 0
        je objtool_LBB17_715
        cmp byte[rbp - 96], 103
        je objtool_LBB17_715
        cmp dword[rbp - 104], r14d
        jae objtool_LBB17_712
        cmp dword[rbp - 104], 0
        je objtool_LBB17_712
        cmp byte[rbp - 96], 3
        jne objtool_LBB17_712
        cmp byte[rbp - 144], 1
        je objtool_LBB17_715
objtool_LBB17_712:
        cmp dword[rbp - 104], 0
        jne objtool_LBB17_613
        cmp byte[rbp - 96], 105
        jne objtool_LBB17_613
        cmp dword[r13 + 8], 0
        jne objtool_LBB17_613
objtool_LBB17_715:
        mov rax, qword[rbp - 176]
        mov rcx, qword[rbp - 232]
        mov rdx, qword[rbp - 248]
        mov dword[rcx + 4*rdx], eax
        mov rcx, qword[rbp - 144]
        add eax, ecx
        inc eax
        mov qword[rbp - 176], rax
objtool_LBB17_716:
        mov rax, qword[rbp - 88]
        mov rcx, qword[rbp - 144]
        add eax, ecx
        inc eax
        mov qword[rbp - 88], rax
        jmp objtool_LBB17_677
objtool_LBB17_717:
        mov al, byte[rbp - 132]
        and al, byte[rbp - 184]
        or bl, al
        movzx eax, bl
        jmp objtool_LBB17_700
objtool_LBB17_718:
        mov rax, qword[rbp - 64]
        add rax, 68
        push 1
        pop rcx
objtool_LBB17_719:
        cmp rcx, r13
        jae objtool_LBB17_724
        mov rdx, qword[rbp - 72]
        mov edx, dword[rdx + 4*rcx]
        test edx, edx
        setne sil
        test byte[rax + 5], 2
        sete dil
        cmp dil, sil
        je objtool_LBB17_34
        cmp dword[rax], 4
        jne objtool_LBB17_723
        mov esi, dword[rax + 40]
        mov rdi, qword[rbp - 72]
        cmp edx, dword[rdi + 4*rsi]
        jne objtool_LBB17_34
objtool_LBB17_723:
        inc rcx
        add rax, 64
        jmp objtool_LBB17_719
objtool_LBB17_724:
        push 1
        pop rax
        mov qword[rbp - 48], rax
objtool_LBB17_725:
        cmp qword[rbp - 48], r13
        jae objtool_LBB17_210
        mov rax, qword[rbp - 48]
        shl rax, 6
        mov rcx, qword[rbp - 64]
        mov ecx, dword[rcx + rax + 4]
        cmp ecx, 4
        je objtool_LBB17_734
        cmp ecx, 1879002115
        jne objtool_LBB17_744
        test r12b, r12b
        jne objtool_LBB17_34
        mov rcx, qword[rbp - 64]
        mov edx, dword[rbp - 120]
        cmp dword[rcx + rax + 40], edx
        jne objtool_LBB17_34
        mov rcx, qword[rbp - 80]
        mov rdx, qword[rbp - 48]
        mov r14, qword[rcx + 8*rdx]
        mov qword[rbp - 216], r14
        mov rcx, qword[rbp - 64]
        add r14, qword[rcx + rax + 32]
objtool_LBB17_731:
        cmp qword[rbp - 216], r14
        jae objtool_LBB17_744
        lea rdi, [rbp - 216]
        mov rsi, r14
        call addrsig_next
        test eax, eax
        je objtool_LBB17_34
        cmp eax, dword[rbp - 112]
        jb objtool_LBB17_731
        jmp objtool_LBB17_34
objtool_LBB17_734:
        test r12b, r12b
        jne objtool_LBB17_34
        mov rcx, qword[rbp - 64]
        mov edx, dword[rbp - 120]
        cmp dword[rcx + rax + 40], edx
        jne objtool_LBB17_34
        mov rdx, qword[rbp - 64]
        mov ecx, dword[rdx + rax + 44]
        shl rcx, 6
        mov edx, dword[rdx + rcx + 4]
        cmp edx, 16
        ja objtool_LBB17_745
        mov esi, 114946
        bt esi, edx
        jae objtool_LBB17_745
objtool_LBB17_738:
        mov rdx, qword[rbp - 64]
        mov rcx, qword[rdx + rcx + 32]
        mov qword[rbp - 128], rcx
        mov rcx, qword[rbp - 80]
        mov rsi, qword[rbp - 48]
        mov rcx, qword[rcx + 8*rsi]
        mov qword[rbp - 56], rcx
        mov rax, qword[rdx + rax + 32]
        xor r15d, r15d
        xor edx, edx
        push 24
        pop rcx
        div rcx
        mov qword[rbp - 72], rax
objtool_LBB17_739:
        mov r15d, r15d
        cmp qword[rbp - 72], r15
        jbe objtool_LBB17_744
        imul rbx, r15, 24
        mov rax, qword[rbp - 56]
        mov r14, qword[rax + rbx + 8]
        mov edi, r14d
        call reloc_width
        shr r14, 32
        cmp r14, qword[rbp - 112]
        jae objtool_LBB17_34
        mov rcx, qword[rbp - 128]
        mov rdx, qword[rbp - 56]
        sub rcx, qword[rdx + rbx]
        jb objtool_LBB17_34
        inc r15d
        cmp eax, 67108864
        ja objtool_LBB17_739
        mov eax, eax
        cmp rcx, rax
        jae objtool_LBB17_739
        jmp objtool_LBB17_34
objtool_LBB17_744:
        inc qword[rbp - 48]
        jmp objtool_LBB17_725
objtool_LBB17_745:
        cmp edx, 1879048193
        je objtool_LBB17_738
        jmp objtool_LBB17_34
objtool_LBB17_746:
        mov rax, qword[rbp - 176]
        imul eax, dword[rbp - 72]
        mov qword[rbp - 88], rax
        lea edi, [rax + 4]
        push 4
        pop rsi
        call reserve
        test eax, eax
        js objtool_LBB17_613
        mov r15d, eax
        mov rsi, qword[result_bytes]
        mov rcx, qword[rbp - 64]
        mov ebx, eax
        mov byte[rsi + rcx], bl
        mov byte[rsi + rcx + 1], bh
        shr eax, 16
        mov byte[rsi + rcx + 2], al
        mov eax, r15d
        shr eax, 24
        mov byte[rsi + rcx + 3], al
        mov rdx, qword[rbp - 176]
        mov byte[rsi + rcx + 4], dl
        mov byte[rsi + rcx + 5], dh
        mov eax, edx
        shr eax, 16
        mov byte[rsi + rcx + 6], al
        mov eax, edx
        shr eax, 24
        mov r12, rsi
        mov byte[rsi + rcx + 7], al
        mov rax, qword[rbp - 88]
        add eax, r15d
        mov qword[rbp - 88], rax
        push 1
        pop r14
        mov ebx, dword[original_count]
objtool_LBB17_748:
        mov eax, ebx
        cmp r14, rax
        jae objtool_LBB17_760
        mov rax, qword[coff_index]
        mov eax, dword[rax + 4*r14]
        test eax, eax
        je objtool_LBB17_759
        mov ecx, dword[coff_header]
        add r12, rcx
        imul r13d, eax, 40
        add r13d, -40
        add r13, r12
        mov edi, r14d
        call prefix_for
        mov rcx, qword[names]
        mov rdx, qword[rcx + 8*r14]
        mov rdi, r13
        mov rsi, rax
        mov rcx, qword[rbp - 88]
        push 1
        pop r8
        call coff_put_name
        test eax, eax
        je objtool_LBB17_613
        mov ebx, dword[original_count]
        mov rdi, qword[result_bytes]
        mov esi, dword[used]
        mov ecx, dword[coff_header]
        add ecx, dword[rbp - 168]
        mov r12, rdi
        mov rdx, r13
        lea r8, [rbp - 320]
        lea r9, [rbp - 216]
        call relocation_table
        test eax, eax
        je objtool_LBB17_613
        mov edx, dword[rbp - 216]
        mov eax, dword[rbp - 320]
        mov rcx, r12
        add rax, r12
        mov rcx, qword[sym_index]
        imul rdx, rdx, 10
        xor esi, esi
objtool_LBB17_753:
        cmp rdx, rsi
        je objtool_LBB17_759
        mov edi, esi
        and edi, -2
        movzx r8d, word[rax + rdi + 8]
        test r8d, r8d
        je objtool_LBB17_758
        cmp r8d, 15
        je objtool_LBB17_758
        mov r8d, dword[rax + rdi + 4]
        mov r8d, dword[rcx + 4*r8]
        cmp r8d, dword[rbp - 176]
        jae objtool_LBB17_613
        mov dword[rax + rdi + 4], r8d
objtool_LBB17_758:
        add rsi, 10
        jmp objtool_LBB17_753
objtool_LBB17_759:
        inc r14
        jmp objtool_LBB17_748
objtool_LBB17_760:
        mov eax, r15d
        mov qword[rbp - 152], rax
        xor eax, eax
        mov qword[rbp - 64], rax
objtool_LBB17_761:
        mov rax, qword[rbp - 64]
        cmp eax, dword[rbp - 48]
        jae objtool_LBB17_794
        mov r14, qword[rbp - 64]
        mov rax, qword[rbp - 72]
        imul r14d, eax
        add r14, qword[rbp - 112]
        cmp rax, 20
        jne objtool_LBB17_764
        mov eax, dword[r14 + 12]
        jmp objtool_LBB17_765
objtool_LBB17_764:
        movzx eax, word[r14 + 12]
objtool_LBB17_765:
        mov dword[rbp - 96], eax
        mov rax, qword[rbp - 56]
        movzx eax, byte[r14 + rax]
        mov qword[rbp - 104], rax
        mov rax, qword[sym_index]
        mov ecx, dword[rbp - 64]
        mov r13d, dword[rax + 4*rcx]
        cmp r13d, dword[rbp - 176]
        jae objtool_LBB17_791
        mov rax, qword[rbp - 80]
        mov bl, byte[r14 + rax]
        mov rax, qword[result_bytes]
        add rax, qword[rbp - 152]
        mov rcx, qword[rbp - 72]
        imul r13d, ecx
        add r13, rax
        mov r15, qword[rbp - 104]
        lea edx, [r15 + 1]
        imul edx, ecx
        mov rdi, r13
        mov rsi, r14
        call memcpy
        mov rdi, r14
        mov rsi, qword[rbp - 128]
        mov rdx, qword[rbp - 120]
        lea rcx, [rbp - 320]
        call coff_symbol
        mov r12, rax
        mov rdi, rax
        call output_name
        mov r14, rax
        test r15d, r15d
        setne al
        mov r15d, ebx
        cmp bl, 3
        sete cl
        and cl, al
        mov ebx, dword[rbp - 96]
        mov byte[rbp - 168], cl
        cmp cl, 1
        jne objtool_LBB17_769
        cmp qword[symbol_prefix], 0
        jne objtool_LBB17_769
        push 6
        pop rdi
        mov rsi, r12
        call find_rule
        test rax, rax
        je objtool_LBB17_792
objtool_LBB17_769:
        xor esi, esi
objtool_LBB17_770:
        test r14, r14
        je objtool_LBB17_613
        mov rdi, r13
        mov rdx, r14
        mov rcx, qword[rbp - 88]
        xor r8d, r8d
        call coff_put_name
        test eax, eax
        je objtool_LBB17_613
        cmp byte[rbp - 104], 0
        je objtool_LBB17_776
        cmp r15b, 105
        jne objtool_LBB17_776
        mov rax, qword[sym_index]
        mov rcx, qword[rbp - 72]
        mov ecx, dword[r13 + rcx]
        mov eax, dword[rax + 4*rcx]
        cmp eax, dword[rbp - 176]
        jae objtool_LBB17_613
        mov rcx, qword[rbp - 72]
        mov dword[r13 + rcx], eax
objtool_LBB17_776:
        cmp dword[rbp - 96], 0
        je objtool_LBB17_791
        mov ecx, dword[original_count]
        cmp dword[rbp - 96], ecx
        jae objtool_LBB17_791
        mov rax, qword[coff_index]
        mov edx, dword[rax + 4*rbx]
        cmp dword[rbp - 72], 20
        jne objtool_LBB17_780
        mov esi, edx
        shr esi, 16
        mov byte[r13 + 14], sil
        mov esi, edx
        shr esi, 24
        mov byte[r13 + 15], sil
objtool_LBB17_780:
        mov word[r13 + 12], dx
        cmp byte[rbp - 168], 0
        je objtool_LBB17_791
        mov edx, dword[coff_header]
        add rdx, qword[result_bytes]
        imul esi, dword[rax + 4*rbx], 40
        add esi, -40
        movzx edx, word[rsi + rdx + 32]
        mov rsi, qword[rbp - 72]
        mov word[r13 + rsi + 4], dx
        movzx edx, word[r13 + rsi + 12]
        cmp rsi, 20
        jne objtool_LBB17_783
        mov rsi, qword[rbp - 72]
        movzx esi, word[r13 + rsi + 16]
        shl esi, 16
        or edx, esi
objtool_LBB17_783:
        mov rsi, qword[rbp - 72]
        mov sil, byte[r13 + rsi + 14]
        cmp sil, 5
        je objtool_LBB17_785
        cmp edx, dword[rbp - 96]
        jne objtool_LBB17_791
objtool_LBB17_785:
        test edx, edx
        je objtool_LBB17_613
        cmp edx, ecx
        jae objtool_LBB17_613
        cmp edx, dword[rbp - 96]
        sete dil
        cmp sil, 5
        sete sil
        mov ecx, edx
        mov edx, dword[rax + 4*rcx]
        test edx, edx
        je objtool_LBB17_613
        and sil, dil
        jne objtool_LBB17_613
        mov rsi, qword[rbp - 72]
        mov word[r13 + rsi + 12], dx
        cmp rsi, 20
        jne objtool_LBB17_791
        movzx eax, word[rax + 4*rcx + 2]
        mov rcx, qword[rbp - 72]
        mov word[r13 + rcx + 16], ax
objtool_LBB17_791:
        mov rax, qword[rbp - 104]
        mov rcx, qword[rbp - 64]
        add ecx, eax
        inc ecx
        mov qword[rbp - 64], rcx
        jmp objtool_LBB17_761
objtool_LBB17_792:
        mov rax, qword[coff_original]
        mov rsi, qword[rax + 8*rbx]
        mov rdi, r12
        call same
        test eax, eax
        je objtool_LBB17_769
        mov rax, qword[names]
        mov r14, qword[rax + 8*rbx]
        mov edi, dword[rbp - 96]
        call prefix_for
        mov rsi, rax
        jmp objtool_LBB17_770
objtool_LBB17_794:
        mov rax, qword[result_bytes]
        mov rsi, qword[rbp - 88]
        mov ecx, esi
        mov edx, dword[used]
        sub edx, esi
        mov dword[rax + rcx], edx
        jmp objtool_LBB17_234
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
        lea rsi, [objtool_L_str_93]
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
        lea rsi, [objtool_L_str_108]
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
big_object:
        xor eax, eax
        cmp dword[input_size], 6
        jb objtool_LBB23_4
        push rbp
        mov rbp, rsp
        mov rcx, qword[source_bytes]
        cmp dword[rcx], -65536
        jne objtool_LBB23_3
        xor eax, eax
        cmp word[rcx + 4], 2
        setae al
objtool_LBB23_3:
        pop rbp
objtool_LBB23_4:
        ret
ar_decimal:
        push rbp
        mov rbp, rsp
        push 1
        pop r8
        push 10
        pop rcx
        mov eax, esi
objtool_LBB24_1:
        cmp eax, 9
        jbe objtool_LBB24_2
        inc r8d
        xor edx, edx
        div ecx
        jmp objtool_LBB24_1
objtool_LBB24_2:
        mov r8d, r8d
        mov r9, r8
objtool_LBB24_3:
        sub r9, 1
        jb objtool_LBB24_5
        mov eax, esi
        xor edx, edx
        div ecx
        or dl, 48
        mov byte[rdi + r8 - 1], dl
        mov r8, r9
        mov esi, eax
        jmp objtool_LBB24_3
objtool_LBB24_5:
        pop rbp
        ret
ar_number:
        push rbp
        mov rbp, rsp
        mov eax, edx
        mov esi, esi
        xor r8d, r8d
        xor r9d, r9d
objtool_LBB25_1:
        cmp rsi, r8
        je objtool_LBB25_4
        movzx r10d, byte[rdi + r8]
        lea r11d, [r10 - 48]
        cmp r11d, edx
        jae objtool_LBB25_5
        imul r9, rax
        inc r8
        add r9, r10
        add r9, -48
        jmp objtool_LBB25_1
objtool_LBB25_4:
        mov r8d, esi
objtool_LBB25_5:
        test rcx, rcx
        je objtool_LBB25_9
        xor eax, eax
        test r8d, r8d
        je objtool_LBB25_13
        cmp r9, 67108864
        ja objtool_LBB25_13
        mov dword[rcx], r9d
objtool_LBB25_9:
        mov ecx, r8d
        push 1
        pop rax
objtool_LBB25_10:
        cmp rcx, rsi
        jae objtool_LBB25_13
        cmp byte[rdi + rcx], 32
        lea rcx, [rcx + 1]
        je objtool_LBB25_10
        xor eax, eax
objtool_LBB25_13:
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
        jne objtool_LBB26_1
        mov rdi, r14
        mov rsi, rbx
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        jmp starts
objtool_LBB26_1:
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
        jb objtool_LBB27_11
        mov ecx, esi
        movzx edx, byte[rdi + rcx - 1]
        cmp edx, 32
        je objtool_LBB27_11
        cmp edx, 46
        je objtool_LBB27_11
        xor edx, edx
        mov rax, 35184372090881
objtool_LBB27_4:
        cmp rcx, rdx
        je objtool_LBB27_10
        mov sil, byte[rdi + rdx]
        cmp sil, 32
        jb objtool_LBB27_10
        movzx esi, sil
        lea r8d, [rsi - 47]
        cmp r8d, 45
        ja objtool_LBB27_7
        bt rax, r8
        jb objtool_LBB27_10
objtool_LBB27_7:
        cmp esi, 127
        je objtool_LBB27_10
        inc rdx
        jmp objtool_LBB27_4
objtool_LBB27_10:
        xor eax, eax
        cmp rdx, rcx
        setae al
objtool_LBB27_11:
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
        jb objtool_LBB28_18
        mov ebx, edi
        mov rdi, qword[archive]
        mov qword[rbp - 64], rdi
        mov esi, r14d
        mov edx, ebx
        call ar_read
        sub r12d, eax
        jb objtool_LBB28_18
        mov ecx, eax
        xor r13d, r13d
        xor edx, edx
        div r15d
        test edx, edx
        je objtool_LBB28_3
objtool_LBB28_18:
        mov eax, r13d
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
objtool_LBB28_3:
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
        jb objtool_LBB28_18
        cmp eax, 7
        ja objtool_LBB28_18
        mov eax, r15d
        mov rcx, qword[rbp - 64]
        add rcx, rax
        mov qword[rbp - 64], rcx
        mov rdx, qword[rbp - 56]
        add rdx, rcx
        test esi, esi
        je objtool_LBB28_7
        lea eax, [rsi - 1]
        cmp byte[rdx + rax], 0
        jne objtool_LBB28_18
objtool_LBB28_7:
        mov eax, esi
        mov ecx, r12d
objtool_LBB28_8:
        cmp rax, rcx
        jae objtool_LBB28_9
        cmp byte[rdx + rax], 0
        lea rax, [rax + 1]
        je objtool_LBB28_8
        jmp objtool_LBB28_18
objtool_LBB28_9:
        mov qword[rbp - 72], rsi
        mov qword[rbp - 56], rdx
        xor ecx, ecx
objtool_LBB28_10:
        mov r12d, ecx
        cmp ecx, dword[rbp - 44]
        jae objtool_LBB28_16
        mov r13d, r12d
        mov rax, qword[rbp - 80]
        lea rdi, [rax + r13]
        mov esi, r14d
        mov edx, ebx
        call ar_read
        cmp eax, dword[rbp - 72]
        jae objtool_LBB28_16
        mov ecx, eax
        mov rdx, qword[rbp - 56]
        cmp byte[rdx + rcx], 0
        je objtool_LBB28_16
        test eax, eax
        je objtool_LBB28_15
        dec eax
        mov rcx, qword[rbp - 56]
        cmp byte[rcx + rax], 0
        jne objtool_LBB28_16
objtool_LBB28_15:
        add r13, qword[rbp - 64]
        mov rdi, r13
        mov esi, r14d
        mov edx, ebx
        call ar_read
        mov edi, eax
        call ar_target
        lea ecx, [r12 + r15]
        test eax, eax
        jne objtool_LBB28_10
objtool_LBB28_16:
        xor r13d, r13d
        cmp r12d, dword[rbp - 44]
        setae r13b
        jmp objtool_LBB28_18
ar_read:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov r14d, esi
        mov rbx, rdi
        test edx, edx
        je objtool_LBB29_4
        cmp r14d, 8
        jne objtool_LBB29_7
        cmp dword[rbx + 4], 0
        jne objtool_LBB29_3
objtool_LBB29_7:
        mov eax, dword[rbx]
        jmp objtool_LBB29_8
objtool_LBB29_4:
        cmp r14d, 8
        jne objtool_LBB29_6
        mov rdi, rbx
        call ar_word
        test eax, eax
        je objtool_LBB29_6
objtool_LBB29_3:
        push -1
        pop rax
objtool_LBB29_8:
        pop rbx
        pop r14
        pop rbp
        ret
objtool_LBB29_6:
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
objtool_LBB30_1:
        cmp edx, eax
        jae objtool_LBB30_5
        lea r8d, [rax + rdx]
        shr r8d, 1
        imul r9, r8, 36
        cmp dword[r9 + rcx + 56], edi
        jb objtool_LBB30_3
        mov eax, r8d
        jmp objtool_LBB30_1
objtool_LBB30_3:
        inc r8d
        mov edx, r8d
        jmp objtool_LBB30_1
objtool_LBB30_5:
        xor eax, eax
        cmp edx, esi
        je objtool_LBB30_8
        mov edx, edx
        imul rdx, rdx, 36
        cmp dword[rdx + rcx + 56], edi
        jne objtool_LBB30_8
        mov byte[rdx + rcx + 89], 1
        push 1
        pop rax
objtool_LBB30_8:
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
        je objtool_LBB32_2
        mov rbx, rcx
        push 8
        pop rdx
        mov rdi, rcx
        mov rsi, rax
        call memcpy
        mov byte[rbx + 8], 0
        jmp objtool_LBB32_3
objtool_LBB32_2:
        mov eax, dword[rax + 4]
        add rsi, rax
        xor ecx, ecx
        cmp eax, edx
        cmovae rsi, rcx
        cmp eax, 4
        cmovb rsi, rcx
        mov rbx, rsi
objtool_LBB32_3:
        mov rax, rbx
        add rsp, 8
        pop rbx
        pop rbp
        ret
ar_store:
        push rbp
        mov rbp, rsp
        test edx, edx
        je objtool_LBB33_3
        mov dword[rdi], ecx
        cmp esi, 8
        jne objtool_LBB33_6
        and dword[rdi + 4], 0
        jmp objtool_LBB33_6
objtool_LBB33_3:
        cmp esi, 8
        jne objtool_LBB33_5
        and dword[rdi], 0
objtool_LBB33_5:
        mov eax, esi
        bswap ecx
        mov dword[rdi + rax - 4], ecx
objtool_LBB33_6:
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
objtool_LBB34_1:
        lea r12d, [2*r13 + 1]
        mov ebx, r13d
        cmp r12d, r15d
        jae objtool_LBB34_7
        add r13d, r13d
        add r13d, 2
        cmp r13d, r15d
        jae objtool_LBB34_5
        mov eax, r12d
        mov ecx, r13d
        mov rdi, qword[r14 + 8*rax]
        mov rsi, qword[r14 + 8*rcx]
        mov rdx, qword[rbp - 56]
        call ar_less
        test eax, eax
        je objtool_LBB34_5
        mov r12d, r13d
objtool_LBB34_5:
        mov r13d, r12d
        mov eax, r12d
        mov r12, qword[r14 + 8*rax]
        mov rdi, qword[rbp - 48]
        mov rsi, r12
        mov rdx, qword[rbp - 56]
        call ar_less
        test eax, eax
        je objtool_LBB34_7
        mov qword[r14 + 8*rbx], r12
        jmp objtool_LBB34_1
objtool_LBB34_7:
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
objtool_LBB35_1:
        mov r8b, byte[rdx + rax]
        mov r9b, byte[rdx + rcx]
        test r8b, r8b
        je objtool_LBB35_4
        cmp r8b, r9b
        jne objtool_LBB35_4
        inc rdx
        jmp objtool_LBB35_1
objtool_LBB35_4:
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
section_tables:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov ebx, dword[sec_count]
        cmp byte[editing], 1
        jne objtool_LBB36_2
        add ebx, dword[rule_count]
        mov eax, 1048576
        cmp ebx, eax
        cmovae ebx, eax
objtool_LBB36_2:
        imul edi, ebx, 161
        call section_workspace
        test eax, eax
        je objtool_LBB36_3
        mov ecx, ebx
        mov rax, rcx
        shl rax, 6
        mov rsi, qword[sections]
        add rsi, rax
        mov qword[new_sections], rsi
        add rax, rsi
        mov qword[names], rax
        lea rax, [rax + 8*rcx]
        mov qword[payload], rax
        lea rdx, [rax + 8*rcx]
        mov qword[prior_size], rdx
        lea rdx, [rdx + 8*rcx]
        mov qword[new_index], rdx
        lea rdi, [rdx + 4*rcx]
        mov qword[group_of], rdi
        lea rdi, [rdi + 4*rcx]
        mov qword[updated], rdi
        xor edi, edi
objtool_LBB36_5:
        cmp rdi, 64
        je objtool_LBB36_7
        mov byte[rsi + rdi], 0
        inc rdi
        jmp objtool_LBB36_5
objtool_LBB36_7:
        lea rcx, [rcx + 8*rcx]
        xor esi, esi
objtool_LBB36_8:
        cmp rcx, rsi
        je objtool_LBB36_10
        mov byte[rdx + rsi], 0
        inc rsi
        jmp objtool_LBB36_8
objtool_LBB36_10:
        and qword[rax], 0
        push 1
        pop rax
        jmp objtool_LBB36_11
objtool_LBB36_3:
        xor eax, eax
objtool_LBB36_11:
        add rsp, 8
        pop rbx
        pop rbp
        ret
section_workspace:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov rax, qword[section_storage]
        mov qword[sections], rax
        push 1
        pop r14
        cmp edi, 10510081
        jb objtool_LBB37_5
        xor ebx, ebx
        cmp edi, 169449922
        ja objtool_LBB37_6
        mov rax, qword[section_workspace.large]
        test rax, rax
        jne objtool_LBB37_4
        mov edi, 169449922
        call workspace
        mov qword[section_workspace.large], rax
        test rax, rax
        je objtool_LBB37_6
objtool_LBB37_4:
        mov qword[sections], rax
objtool_LBB37_5:
        mov ebx, r14d
objtool_LBB37_6:
        mov eax, ebx
        pop rbx
        pop r14
        pop rbp
        ret
strings:
        xor eax, eax
        cmp dword[sec_count], edi
        jbe objtool_LBB38_6
        push rbp
        mov rbp, rsp
        mov rdx, qword[sections]
        mov ecx, edi
        mov rsi, rcx
        shl rsi, 6
        cmp dword[rdx + rsi + 4], 3
        jne objtool_LBB38_5
        mov rdx, qword[rdx + rsi + 32]
        test rdx, rdx
        je objtool_LBB38_5
        mov rsi, qword[payload]
        mov rcx, qword[rsi + 8*rcx]
        cmp byte[rcx], 0
        jne objtool_LBB38_5
        xor eax, eax
        cmp byte[rcx + rdx - 1], 0
        sete al
objtool_LBB38_5:
        pop rbp
objtool_LBB38_6:
        ret
ends:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov rbx, rsi
        mov r14, rdi
        call length
        mov r15d, eax
        mov rdi, rbx
        call length
        cmp r15d, eax
        jae objtool_LBB39_2
        xor eax, eax
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
objtool_LBB39_2:
        mov ecx, r15d
        add r14, rcx
        mov eax, eax
        sub r14, rax
        mov rdi, r14
        mov rsi, rbx
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        jmp same
addrsig_next:
        push rbp
        mov rbp, rsp
        xor eax, eax
        xor ecx, ecx
objtool_LBB40_1:
        cmp ecx, 21
        ja objtool_LBB40_2
        mov rdx, qword[rdi]
        cmp rdx, rsi
        jae objtool_LBB40_2
        lea r8, [rdx + 1]
        mov qword[rdi], r8
        movzx edx, byte[rdx]
        mov r8d, edx
        and r8d, 127
        shl r8d, cl
        or eax, r8d
        add ecx, 7
        test dl, dl
        js objtool_LBB40_1
        jmp objtool_LBB40_5
objtool_LBB40_2:
        xor eax, eax
objtool_LBB40_5:
        pop rbp
        ret
reloc_width:
        push rbp
        mov rbp, rsp
        lea eax, [rdi - 19]
        cmp eax, 5
        jb objtool_LBB41_21
        lea eax, [rdi - 27]
        cmp eax, 5
        jb objtool_LBB41_20
        lea eax, [rdi - 2]
        cmp eax, 3
        jb objtool_LBB41_21
        lea eax, [rdi - 6]
        cmp eax, 3
        jb objtool_LBB41_20
        lea eax, [rdi - 9]
        cmp eax, 3
        jb objtool_LBB41_21
        lea eax, [rdi - 16]
        cmp eax, 3
        jb objtool_LBB41_20
        lea eax, [rdi - 41]
        cmp eax, 3
        jb objtool_LBB41_21
        lea eax, [rdi - 12]
        cmp eax, 2
        jb objtool_LBB41_25
        lea eax, [rdi - 14]
        cmp eax, 2
        jb objtool_LBB41_24
        lea eax, [rdi - 24]
        cmp eax, 2
        jb objtool_LBB41_20
        lea eax, [rdi - 37]
        cmp eax, 2
        jb objtool_LBB41_20
        xor eax, eax
        test edi, edi
        je objtool_LBB41_23
        cmp edi, 1
        je objtool_LBB41_20
        cmp edi, 26
        je objtool_LBB41_21
        cmp edi, 32
        je objtool_LBB41_21
        cmp edi, 33
        je objtool_LBB41_20
        cmp edi, 34
        je objtool_LBB41_21
        cmp edi, 35
        je objtool_LBB41_23
        cmp edi, 36
        jne objtool_LBB41_26
        push 16
        jmp objtool_LBB41_22
objtool_LBB41_20:
        push 8
        jmp objtool_LBB41_22
objtool_LBB41_21:
        push 4
objtool_LBB41_22:
        pop rax
objtool_LBB41_23:
        pop rbp
        ret
objtool_LBB41_24:
        push 1
        jmp objtool_LBB41_22
objtool_LBB41_25:
        push 2
        jmp objtool_LBB41_22
objtool_LBB41_26:
        mov eax, 67108865
        jmp objtool_LBB41_23
symbol_section:
        mov eax, esi
        imul rax, rax, 24
        movzx eax, word[rdi + rax + 6]
        cmp ax, -1
        je objtool_LBB42_1
        xor ecx, ecx
        cmp ax, -256
        cmovae eax, ecx
        movzx eax, ax
        ret
objtool_LBB42_1:
        push rbp
        mov rbp, rsp
        mov rax, qword[payload]
        mov ecx, dword[shndx]
        mov rax, qword[rax + 8*rcx]
        shl esi, 2
        mov eax, dword[rax + rsi]
        pop rbp
        ret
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
        jne objtool_LBB43_11
        cmp byte[only], 1
        jne objtool_LBB43_3
        xor r14d, r14d
        xor edi, edi
        mov rsi, rbx
        call find_rule
        test rax, rax
        je objtool_LBB43_11
objtool_LBB43_3:
        lea rsi, [objtool_L_str_135]
        mov rdi, rbx
        call starts
        mov r14b, 1
        test eax, eax
        jne objtool_LBB43_8
        lea rsi, [objtool_L_str_136]
        mov rdi, rbx
        call starts
        test eax, eax
        jne objtool_LBB43_8
        lea rsi, [objtool_L_str_137]
        mov rdi, rbx
        call starts
        test eax, eax
        jne objtool_LBB43_8
        lea rsi, [objtool_L_str_147]
        mov rdi, rbx
        call same
        test eax, eax
        jne objtool_LBB43_8
        lea rsi, [objtool_L_str_148]
        mov rdi, rbx
        call same
        test eax, eax
        setne r14b
objtool_LBB43_8:
        mov r15d, dword[dwo]
        test r15d, r15d
        je objtool_LBB43_10
        lea rsi, [objtool_L_str_149]
        mov rdi, rbx
        call ends
        test eax, eax
        sete cl
        xor r14b, 1
        or r14b, cl
        cmp r15d, 2
        movzx r14d, r14b
        cmove r14d, eax
        jmp objtool_LBB43_11
objtool_LBB43_10:
        and r14b, byte[debug]
        xor r14b, 1
        movzx r14d, r14b
objtool_LBB43_11:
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
        mov rcx, qword[sections]
        mov eax, edi
        mov rdx, rax
        shl rdx, 6
        cmp dword[rcx + rdx + 4], 8
        je objtool_LBB44_8
        cmp qword[rcx + rdx + 32], 0
        je objtool_LBB44_8
        cmp byte[only], 0
        jne objtool_LBB44_4
        test byte[rcx + rdx + 8], 2
        je objtool_LBB44_8
objtool_LBB44_4:
        cmp dword[shstrings], edi
        je objtool_LBB44_8
        cmp dword[symtab], edi
        je objtool_LBB44_8
        cmp dword[strtab], edi
        je objtool_LBB44_8
        cmp dword[shndx], edi
        je objtool_LBB44_8
        mov rcx, qword[names]
        mov rdi, qword[rcx + 8*rax]
        pop rbp
        jmp selected
objtool_LBB44_8:
        xor eax, eax
        pop rbp
        ret
reserve:
        push -1
        pop rax
        cmp rsi, 67108864
        ja objtool_LBB45_7
        cmp rsi, 1
        adc rsi, 0
        mov ecx, dword[used]
        mov edx, 4294967295
        add rdx, rsi
        add rdx, rcx
        neg rsi
        and rsi, rdx
        cmp esi, 67108864
        ja objtool_LBB45_7
        mov edx, 67108864
        sub edx, esi
        cmp rdx, rdi
        jb objtool_LBB45_7
        push rbp
        mov rbp, rsp
        mov edx, ecx
        add rcx, qword[result_bytes]
        mov eax, esi
        sub eax, edx
        xor edx, edx
objtool_LBB45_4:
        cmp rax, rdx
        je objtool_LBB45_6
        mov byte[rcx + rdx], 0
        inc rdx
        jmp objtool_LBB45_4
objtool_LBB45_6:
        mov eax, esi
        add eax, edi
        mov dword[used], eax
        mov eax, esi
        pop rbp
objtool_LBB45_7:
        ret
relocation_table:
        push rbp
        mov rbp, rsp
        push rbx
        mov r11d, dword[rdx + 24]
        movzx ebx, word[rdx + 32]
        test byte[rdx + 39], 1
        jne objtool_LBB46_1
        test ebx, ebx
        je objtool_LBB46_13
objtool_LBB46_9:
        xor r10d, r10d
        cmp r11d, ecx
        jb objtool_LBB46_15
        sub esi, r11d
        jb objtool_LBB46_15
        xor r10d, r10d
        push 10
        pop rcx
        mov eax, esi
        xor edx, edx
        div ecx
        cmp ebx, eax
        jbe objtool_LBB46_14
        jmp objtool_LBB46_15
objtool_LBB46_1:
        mov eax, esi
        sub eax, r11d
        setb dl
        xor r10d, r10d
        cmp ebx, 65535
        jne objtool_LBB46_15
        cmp r11d, ecx
        jb objtool_LBB46_15
        test dl, dl
        jne objtool_LBB46_15
        cmp eax, 10
        jb objtool_LBB46_15
        mov ebx, dword[rdi + r11]
        cmp ebx, 65536
        jb objtool_LBB46_15
        cmp dword[rdi + r11 + 4], 0
        jne objtool_LBB46_15
        cmp word[rdi + r11 + 8], 0
        jne objtool_LBB46_15
        dec ebx
        add r11d, 10
        jmp objtool_LBB46_9
objtool_LBB46_13:
        xor ebx, ebx
objtool_LBB46_14:
        mov dword[r8], r11d
        mov dword[r9], ebx
        push 1
        pop r10
objtool_LBB46_15:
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
        je objtool_LBB47_1
        mov rbx, rdi
        cmp byte[rdi], 0
        je objtool_LBB47_8
        push 6
        pop rdi
        mov rsi, rbx
        call find_rule
        test rax, rax
        je objtool_LBB47_5
        mov rbx, qword[rax + 16]
objtool_LBB47_5:
        cmp qword[symbol_prefix], 0
        je objtool_LBB47_8
        mov rdi, rbx
        call length
        inc eax
        mov edi, dword[prefix_len]
        mov ecx, 67108864
        sub ecx, edi
        cmp eax, ecx
        jbe objtool_LBB47_7
objtool_LBB47_1:
        xor ebx, ebx
objtool_LBB47_8:
        mov rax, rbx
        pop rbx
        pop r14
        pop rbp
        ret
objtool_LBB47_7:
        mov r14, qword[name_buffer]
        add rdi, r14
        mov edx, eax
        mov rsi, rbx
        call memcpy
        mov rbx, r14
        jmp objtool_LBB47_8
reserve_name:
        push 1
        pop rax
        cmp byte[renaming], 1
        jne objtool_LBB48_14
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov rbx, rdi
        cmp byte[rdi], 0
        je objtool_LBB48_13
        push 6
        pop rdi
        mov rsi, rbx
        call find_rule
        test rax, rax
        je objtool_LBB48_4
        mov byte[rax + 44], 1
        movzx ecx, byte[rax + 45]
objtool_LBB48_11:
        mov dword[name_conflict], ecx
        jmp objtool_LBB48_12
objtool_LBB48_4:
        mov eax, dword[rule_count]
        xor r14d, r14d
        test eax, eax
        cmovle eax, r14d
        imul r12, rax, 48
        lea r15, [rules]
objtool_LBB48_5:
        cmp r12, r14
        je objtool_LBB48_9
        cmp dword[r14 + r15], 6
        jne objtool_LBB48_8
        mov rdi, qword[r14 + r15 + 16]
        mov rsi, rbx
        call same
        test eax, eax
        jne objtool_LBB48_10
objtool_LBB48_8:
        add r14, 48
        jmp objtool_LBB48_5
objtool_LBB48_9:
        mov ecx, dword[name_conflict]
objtool_LBB48_12:
        xor eax, eax
        test ecx, ecx
        sete al
objtool_LBB48_13:
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
objtool_LBB48_14:
        ret
objtool_LBB48_10:
        mov byte[r14 + r15 + 45], 1
        movzx ecx, byte[r14 + r15 + 44]
        jmp objtool_LBB48_11
coff_put_name:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov dword[rbp - 44], r8d
        mov dword[rbp - 48], ecx
        mov r14, rdx
        mov r13, rsi
        mov rbx, rdi
        test rsi, rsi
        je objtool_LBB49_1
        mov rdi, r13
        call length
        mov r15d, eax
        jmp objtool_LBB49_3
objtool_LBB49_1:
        xor r15d, r15d
objtool_LBB49_3:
        mov rdi, r14
        call length
        mov r12d, eax
        xor eax, eax
objtool_LBB49_4:
        cmp rax, 8
        je objtool_LBB49_6
        mov byte[rbx + rax], 0
        inc rax
        jmp objtool_LBB49_4
objtool_LBB49_6:
        lea eax, [r12 + r15]
        cmp eax, 8
        ja objtool_LBB49_13
        cmp dword[rbp - 44], 0
        je objtool_LBB49_9
        test r15d, r15d
        mov rax, r13
        cmove rax, r14
        cmp byte[rax], 47
        jne objtool_LBB49_9
objtool_LBB49_13:
        mov rdi, r13
        mov rsi, r14
        call add_prefixed
        test eax, eax
        js objtool_LBB49_14
        mov ecx, eax
        sub ecx, dword[rbp - 48]
        cmp dword[rbp - 44], 0
        je objtool_LBB49_22
        push 1
        pop r8
        push 10
        pop rdi
        mov eax, ecx
objtool_LBB49_17:
        cmp eax, 9
        jbe objtool_LBB49_18
        inc r8d
        xor edx, edx
        div edi
        jmp objtool_LBB49_17
objtool_LBB49_9:
        test r15d, r15d
        je objtool_LBB49_10
        mov r15d, r15d
        mov rdi, rbx
        mov rsi, r13
        mov rdx, r15
        call memcpy
        jmp objtool_LBB49_12
objtool_LBB49_18:
        xor esi, esi
        cmp r8d, 8
        jae objtool_LBB49_24
        mov byte[rbx], 47
        mov r8d, r8d
        push 1
        pop rsi
        mov r9, r8
objtool_LBB49_20:
        sub r9, 1
        jb objtool_LBB49_24
        mov eax, ecx
        xor edx, edx
        div edi
        or dl, 48
        mov byte[rbx + r8], dl
        mov r8, r9
        mov ecx, eax
        jmp objtool_LBB49_20
objtool_LBB49_14:
        xor esi, esi
        jmp objtool_LBB49_24
objtool_LBB49_22:
        mov dword[rbx + 4], ecx
        jmp objtool_LBB49_23
objtool_LBB49_10:
        xor r15d, r15d
objtool_LBB49_12:
        add rbx, r15
        mov edx, r12d
        mov rdi, rbx
        mov rsi, r14
        call memcpy
objtool_LBB49_23:
        push 1
        pop rsi
objtool_LBB49_24:
        mov eax, esi
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
prefix_for:
        xor eax, eax
        cmp dword[original_count], edi
        jbe objtool_LBB50_9
        cmp dword[shstrings], edi
        je objtool_LBB50_9
        cmp dword[symtab], edi
        je objtool_LBB50_9
        cmp dword[strtab], edi
        je objtool_LBB50_9
        cmp dword[shndx], edi
        je objtool_LBB50_9
        push rbp
        mov rbp, rsp
        mov rax, qword[alloc_prefix]
        test rax, rax
        je objtool_LBB50_7
        mov rcx, qword[sections]
        mov edx, edi
        shl rdx, 6
        test byte[rcx + rdx + 8], 2
        jne objtool_LBB50_8
objtool_LBB50_7:
        mov rax, qword[section_prefix]
objtool_LBB50_8:
        pop rbp
objtool_LBB50_9:
        ret
add_prefixed:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov r15, rsi
        test rdi, rdi
        je objtool_LBB51_6
        mov rbx, rdi
        cmp byte[rdi], 0
        je objtool_LBB51_6
        mov rdi, rbx
        call length
        mov r14d, eax
        push 1
        pop rsi
        mov rdi, r14
        call reserve
        push -1
        pop r13
        test eax, eax
        js objtool_LBB51_5
        mov r12d, eax
        mov rdi, r15
        call add_string
        test eax, eax
        js objtool_LBB51_5
        mov edi, r12d
        add rdi, qword[result_bytes]
        mov rsi, rbx
        mov rdx, r14
        call memcpy
        mov r13d, r12d
objtool_LBB51_5:
        mov eax, r13d
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
objtool_LBB51_6:
        mov rdi, r15
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp add_string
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
        js objtool_LBB52_2
        mov edi, r15d
        add rdi, qword[result_bytes]
        mov rsi, rbx
        mov rdx, r14
        call memcpy
objtool_LBB52_2:
        mov eax, r15d
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
symbol_name:
        cmp dword[input_format], 1
        jne objtool_LBB53_3
        mov eax, esi
        lea rcx, [resource_name]
        mov rax, qword[rcx + 8*rax]
        ret
objtool_LBB53_3:
        push rbp
        mov rbp, rsp
        mov rcx, qword[payload]
        mov edx, dword[strtab]
        mov eax, esi
        imul rax, rax, 24
        mov eax, dword[rdi + rax]
        add rax, qword[rcx + 8*rdx]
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
        db 111,98,106,99,111,112,121,32,91,45,73,32,98,105,110,97,114,121,93,32,91,45,79,32,98,105,110,97,114,121,124,101,108,102,54,52,45,120,56,54,45,54,52,93,32,105,110,112,117,116,32,91,111,117,116,112,117,116,93,13,10,32,32,45,106,32,115,101,99,116,105,111,110,32,32,32,45,45,114,101,110,97,109,101,45,115,101,99,116,105,111,110,32,111,108,100,61,110,101,119,91,44,102,108,97,103,115,93,32,32,32,45,45,114,101,100,101,102,105,110,101,45,115,121,109,32,111,108,100,61,110,101,119,13,10,32,32,45,45,114,101,100,101,102,105,110,101,45,115,121,109,115,32,102,105,108,101,32,32,32,45,45,112,114,101,102,105,120,45,115,121,109,98,111,108,115,32,112,114,101,102,105,120,13,10,32,32,45,45,112,114,101,102,105,120,45,115,101,99,116,105,111,110,115,32,112,114,101,102,105,120,32,32,32,45,45,112,114,101,102,105,120,45,97,108,108,111,99,45,115,101,99,116,105,111,110,115,32,112,114,101,102,105,120,13,10,32,32,45,76,32,45,45,108,111,99,97,108,105,122,101,45,115,121,109,98,111,108,32,110,97,109,101,32,32,32,45,45,103,108,111,98,97,108,105,122,101,45,115,121,109,98,111,108,32,110,97,109,101,32,32,32,45,45,108,111,99,97,108,105,122,101,45,104,105,100,100,101,110,13,10,32,32,45,71,32,45,45,107,101,101,112,45,103,108,111,98,97,108,45,115,121,109,98,111,108,32,110,97,109,101,32,32,32,45,87,32,45,45,119,101,97,107,101,110,45,115,121,109,98,111,108,32,110,97,109,101,32,32,32,45,45,119,101,97,107,101,110,13,10,32,32,45,45,115,116,114,105,112,45,117,110,110,101,101,100,101,100,45,115,121,109,98,111,108,32,110,97,109,101,13,10,32,32,45,45,115,116,114,105,112,45,115,121,109,98,111,108,115,124,45,45,107,101,101,112,45,115,121,109,98,111,108,115,124,45,45,115,116,114,105,112,45,117,110,110,101,101,100,101,100,45,115,121,109,98,111,108,115,32,102,105,108,101,13,10,32,32,45,45,108,111,99,97,108,105,122,101,45,115,121,109,98,111,108,115,124,45,45,103,108,111,98,97,108,105,122,101,45,115,121,109,98,111,108,115,124,45,45,107,101,101,112,45,103,108,111,98,97,108,45,115,121,109,98,111,108,115,124,45,45,119,101,97,107,101,110,45,115,121,109,98,111,108,115,32,102,105,108,101,13,10,32,32,45,45,97,100,100,45,115,101,99,116,105,111,110,32,110,97,109,101,61,102,105,108,101,32,32,32,45,45,117,112,100,97,116,101,45,115,101,99,116,105,111,110,32,110,97,109,101,61,102,105,108,101,13,10,32,32,45,45,101,120,116,114,97,99,116,45,100,119,111,32,32,40,114,101,116,97,105,110,32,115,112,108,105,116,32,68,87,65,82,70,32,115,101,99,116,105,111,110,115,32,111,110,108,121,41,13,10,32,32,45,45,97,100,100,45,103,110,117,45,100,101,98,117,103,108,105,110,107,32,102,105,108,101,13,10,32,32,45,45,100,117,109,112,45,115,101,99,116,105,111,110,32,110,97,109,101,61,102,105,108,101,32,32,32,45,45,115,101,116,45,115,101,99,116,105,111,110,45,102,108,97,103,115,32,110,97,109,101,61,102,108,97,103,115,13,10,0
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
        db 45,45,112,114,101,102,105,120,45,115,101,99,116,105,111,110,115,0
objtool_L_str_50:
        db 45,45,112,114,101,102,105,120,45,97,108,108,111,99,45,115,101,99,116,105,111,110,115,0
objtool_L_str_51:
        db 45,45,108,111,99,97,108,105,122,101,45,115,121,109,98,111,108,0
objtool_L_str_52:
        db 45,45,103,108,111,98,97,108,105,122,101,45,115,121,109,98,111,108,0
objtool_L_str_53:
        db 45,45,107,101,101,112,45,103,108,111,98,97,108,45,115,121,109,98,111,108,0
objtool_L_str_54:
        db 45,45,119,101,97,107,101,110,45,115,121,109,98,111,108,0
objtool_L_str_55:
        db 45,45,115,116,114,105,112,45,117,110,110,101,101,100,101,100,45,115,121,109,98,111,108,0
objtool_L_str_56:
        db 45,45,97,100,100,45,115,101,99,116,105,111,110,0
objtool_L_str_57:
        db 45,45,97,100,100,45,103,110,117,45,100,101,98,117,103,108,105,110,107,0
objtool_L_str_58:
        db 45,45,117,112,100,97,116,101,45,115,101,99,116,105,111,110,0
objtool_L_str_59:
        db 45,45,100,117,109,112,45,115,101,99,116,105,111,110,0
objtool_L_str_60:
        db 46,103,110,117,95,100,101,98,117,103,108,105,110,107,0
objtool_L_str_61:
        db 105,51,56,54,58,120,56,54,45,54,52,0
objtool_L_str_62:
        db 120,56,54,45,54,52,0
objtool_L_str_63:
        db 98,105,110,97,114,121,0
objtool_L_str_64:
        db 101,108,102,54,52,45,120,56,54,45,54,52,0
objtool_L_str_65:
        db 112,101,45,120,56,54,45,54,52,0
objtool_L_str_66:
        db 112,101,105,45,120,56,54,45,54,52,0
objtool_L_str_67:
        db 99,97,110,110,111,116,32,114,101,97,100,32,114,101,110,97,109,101,32,102,105,108,101,32,111,114,32,109,97,112,32,116,111,111,32,108,97,114,103,101,0
objtool_L_str_68:
        db 101,109,112,116,121,44,32,111,118,101,114,115,105,122,101,100,32,111,114,32,117,110,114,101,97,100,97,98,108,101,32,115,121,109,98,111,108,32,108,105,115,116,0
objtool_L_str_69:
        db 101,120,112,101,99,116,101,100,32,116,119,111,32,110,97,109,101,115,32,112,101,114,32,114,101,110,97,109,101,32,108,105,110,101,0
objtool_L_str_70:
        db 105,110,118,97,108,105,100,32,115,121,109,98,111,108,32,108,105,115,116,0
objtool_L_str_71:
        db 239,187,191,0
objtool_L_str_72:
        db 111,98,106,99,111,112,121,58,32,0
objtool_L_str_73:
        db 58,0
objtool_L_str_74:
        db 58,32,105,103,110,111,114,105,110,103,32,101,120,116,114,97,32,116,101,120,116,32,105,110,32,115,121,109,98,111,108,32,108,105,115,116,13,10,0
objtool_L_str_75:
        db 116,111,111,32,109,97,110,121,32,115,121,109,98,111,108,32,114,117,108,101,115,0
objtool_L_str_76:
        db 109,117,108,116,105,112,108,101,32,114,101,100,101,102,105,110,105,116,105,111,110,115,32,111,102,32,111,110,101,32,115,121,109,98,111,108,0
objtool_L_str_77:
        db 100,117,112,108,105,99,97,116,101,32,115,121,109,98,111,108,32,114,101,110,97,109,101,32,116,97,114,103,101,116,0
objtool_L_str_78:
        db 115,101,99,116,105,111,110,32,98,111,116,104,32,99,111,112,105,101,100,32,97,110,100,32,114,101,109,111,118,101,100,0
objtool_L_str_79:
        db 97,108,108,111,99,0
objtool_L_str_80:
        db 99,111,100,101,0
objtool_L_str_81:
        db 100,97,116,97,0
objtool_L_str_82:
        db 114,101,97,100,111,110,108,121,0
objtool_L_str_83:
        db 99,111,110,116,101,110,116,115,0
objtool_L_str_84:
        db 108,111,97,100,0
objtool_L_str_85:
        db 99,97,110,110,111,116,32,114,101,97,100,32,105,110,112,117,116,32,111,114,32,102,105,108,101,32,116,111,111,32,108,97,114,103,101,0
objtool_L_str_86:
        db 99,111,110,102,108,105,99,116,105,110,103,32,111,114,32,112,114,111,116,101,99,116,101,100,32,111,117,116,112,117,116,32,112,97,116,104,0
objtool_L_str_87:
        db 99,97,110,110,111,116,32,114,101,97,100,32,115,101,99,116,105,111,110,32,102,105,108,101,32,111,114,32,112,97,121,108,111,97,100,32,116,111,111,32,108,97,114,103,101,0
objtool_L_str_88:
        db 99,111,112,121,32,0
objtool_L_str_89:
        db 32,45,62,32,0
objtool_L_str_90:
        db 33,60,97,114,99,104,62,10,0
objtool_L_str_91:
        db 99,97,110,110,111,116,32,115,97,118,101,32,115,101,99,116,105,111,110,32,100,117,109,112,0
objtool_L_str_92:
        db 99,97,110,110,111,116,32,115,97,118,101,32,111,117,116,112,117,116,0
objtool_L_str_93:
        db 48,58,0
objtool_L_str_94:
        db 99,97,110,110,111,116,32,100,117,109,112,32,97,32,115,101,99,116,105,111,110,32,102,114,111,109,32,97,110,32,97,114,99,104,105,118,101,0
objtool_L_str_95:
        db 99,97,110,110,111,116,32,102,108,97,116,116,101,110,32,97,110,32,97,114,99,104,105,118,101,0
objtool_L_str_96:
        db 105,110,118,97,108,105,100,32,83,121,115,116,101,109,32,86,32,111,114,32,66,83,68,32,97,114,99,104,105,118,101,0
objtool_L_str_97:
        db 110,111,116,32,101,110,111,117,103,104,32,109,101,109,111,114,121,32,102,111,114,32,97,114,99,104,105,118,101,0
objtool_L_str_98:
        db 117,110,101,120,112,101,99,116,101,100,32,97,114,99,104,105,118,101,32,109,101,109,98,101,114,32,102,111,114,109,97,116,0
objtool_L_str_99:
        db 117,110,114,101,99,111,103,110,105,122,101,100,32,105,110,100,101,120,101,100,32,97,114,99,104,105,118,101,32,109,101,109,98,101,114,0
objtool_L_str_100:
        db 97,114,99,104,105,118,101,32,116,111,111,32,108,97,114,103,101,0
objtool_L_str_101:
        db 35,49,47,0
objtool_L_str_102:
        db 97,114,99,104,105,118,101,32,111,114,32,115,121,109,98,111,108,32,105,110,100,101,120,32,116,111,111,32,108,97,114,103,101,0
objtool_L_str_103:
        db 47,83,89,77,54,52,47,0
objtool_L_str_104:
        db 95,95,46,83,89,77,68,69,70,32,83,79,82,84,69,68,0
objtool_L_str_105:
        db 95,95,46,83,89,77,68,69,70,95,54,52,32,83,79,82,84,69,68,0
objtool_L_str_106:
        db 95,95,46,83,89,77,68,69,70,95,54,52,0
objtool_L_str_107:
        db 95,95,46,83,89,77,68,69,70,0
objtool_L_str_108:
        db 49,48,48,54,52,52,0
objtool_L_str_109:
        db 35,49,47,50,48,32,32,32,32,32,32,32,32,32,32,32,0
objtool_L_str_110:
        db 110,111,116,32,101,110,111,117,103,104,32,109,101,109,111,114,121,0
objtool_L_str_111:
        db 105,110,118,97,108,105,100,32,111,114,32,117,110,115,117,112,112,111,114,116,101,100,32,69,76,70,54,52,32,105,110,112,117,116,0
objtool_L_str_112:
        db 117,110,115,117,112,112,111,114,116,101,100,32,105,110,112,117,116,32,102,111,114,109,97,116,0
objtool_L_str_113:
        db 115,121,109,98,111,108,32,98,105,110,100,105,110,103,32,114,101,113,117,105,114,101,115,32,69,76,70,54,52,32,111,117,116,112,117,116,0
objtool_L_str_114:
        db 115,112,108,105,116,32,68,87,65,82,70,32,114,101,113,117,105,114,101,115,32,69,76,70,54,52,32,105,110,112,117,116,32,97,110,100,32,111,117,116,112,117,116,0
objtool_L_str_115:
        db 115,101,112,97,114,97,116,101,32,100,101,98,117,103,32,105,110,102,111,114,109,97,116,105,111,110,32,114,101,113,117,105,114,101,115,32,69,76,70,54,52,32,111,117,116,112,117,116,0
objtool_L_str_116:
        db 115,101,99,116,105,111,110,32,109,97,116,99,104,101,115,32,98,111,116,104,32,114,101,109,111,118,101,32,97,110,100,32,99,111,112,121,32,111,112,116,105,111,110,115,0
objtool_L_str_117:
        db 115,101,99,116,105,111,110,32,102,105,108,101,115,32,114,101,113,117,105,114,101,32,69,76,70,54,52,32,111,98,106,101,99,116,115,0
objtool_L_str_118:
        db 99,97,110,110,111,116,32,101,120,116,114,97,99,116,32,115,101,108,101,99,116,101,100,32,115,101,99,116,105,111,110,115,0
objtool_L_str_119:
        db 117,115,101,32,111,98,106,99,111,110,118,32,102,111,114,32,67,79,70,70,32,116,111,32,69,76,70,32,99,111,110,118,101,114,115,105,111,110,0
objtool_L_str_120:
        db 105,110,118,97,108,105,100,32,111,114,32,117,110,115,117,112,112,111,114,116,101,100,32,67,79,70,70,32,111,98,106,101,99,116,0
objtool_L_str_121:
        db 117,115,101,32,111,98,106,99,111,110,118,32,102,111,114,32,69,76,70,32,116,111,32,67,79,70,70,32,99,111,110,118,101,114,115,105,111,110,0
objtool_L_str_122:
        db 105,110,118,97,108,105,100,32,115,101,99,116,105,111,110,44,32,114,101,113,117,105,114,101,100,32,115,121,109,98,111,108,32,111,114,32,111,117,116,112,117,116,32,116,111,111,32,108,97,114,103,101,0
objtool_L_str_123:
        db 127,69,76,70,2,1,1,0
objtool_L_str_124:
        db 46,100,97,116,97,0
objtool_L_str_125:
        db 46,115,121,109,116,97,98,0
objtool_L_str_126:
        db 46,115,116,114,116,97,98,0
objtool_L_str_127:
        db 46,115,104,115,116,114,116,97,98,0
objtool_L_str_128:
        db 1 dup 0
objtool_L_str_129:
        db 95,98,105,110,97,114,121,95,0
objtool_L_str_130:
        db 95,115,116,97,114,116,0
objtool_L_str_131:
        db 95,101,110,100,0
objtool_L_str_132:
        db 95,115,105,122,101,0
objtool_L_str_133:
        db 46,101,104,95,102,114,97,109,101,0
objtool_L_str_134:
        db 46,108,108,118,109,95,97,100,100,114,115,105,103,0
        align 16
coff_read.uuid:
        db 199,161,186,209,238,186,169,75,175,32,250,246,106,164,220,184
objtool_L_str_135:
        db 46,100,101,98,117,103,0
objtool_L_str_136:
        db 46,122,100,101,98,117,103,0
objtool_L_str_137:
        db 46,115,116,97,98,0
objtool_L_str_138:
        db 46,103,110,117,46,108,105,110,107,111,110,99,101,46,119,105,46,0
objtool_L_str_139:
        db 46,103,110,117,46,108,105,110,107,111,110,99,101,46,119,116,46,0
objtool_L_str_140:
        db 97,109,98,105,103,117,111,117,115,32,115,101,99,116,105,111,110,32,110,97,109,101,0
objtool_L_str_141:
        db 115,101,99,116,105,111,110,32,110,111,116,32,102,111,117,110,100,0
objtool_L_str_142:
        db 115,101,99,116,105,111,110,32,104,97,115,32,110,111,32,101,100,105,116,97,98,108,101,32,99,111,110,116,101,110,116,115,0
objtool_L_str_143:
        db 99,97,110,110,111,116,32,100,117,109,112,32,97,110,32,101,109,112,116,121,32,115,101,99,116,105,111,110,0
objtool_L_str_144:
        db 99,97,110,110,111,116,32,117,112,100,97,116,101,32,97,110,32,101,120,99,108,117,100,101,100,32,115,101,99,116,105,111,110,0
objtool_L_str_145:
        db 116,111,111,32,109,97,110,121,32,115,101,99,116,105,111,110,115,0
objtool_L_str_146:
        db 112,97,114,116,105,97,108,32,115,101,99,116,105,111,110,32,101,110,116,114,121,0
objtool_L_str_147:
        db 46,103,100,98,95,105,110,100,101,120,0
objtool_L_str_148:
        db 46,108,105,110,101,0
objtool_L_str_149:
        db 46,100,119,111,0
objtool_L_str_150:
        db 46,76,0
objtool_L_str_151:
        db 46,114,101,108,97,0
objtool_L_str_152:
        db 76,36,0
objtool_L_str_153:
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
section_storage:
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
        align 8
section_prefix:
        rb 8
        align 8
alloc_prefix:
        rb 8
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
        align 4
coff_width:
        rb 4
        align 4
symtab:
        rb 4
        align 8
new_index:
        rb 8
        align 8
new_sections:
        rb 8
        align 4
sec_count:
        rb 4
        align 4
shstrings:
        rb 4
        align 4
shndx:
        rb 4
        align 4
strtab:
        rb 4
        align 4
symcount:
        rb 4
        align 4
original_count:
        rb 4
        align 8
names:
        rb 8
        align 8
hdr:
        rb 64
        align 8
sections:
        rb 8
        align 8
payload:
        rb 8
        align 16
resource_sym:
        rb 96
        align 16
resource_name:
        rb 32
        align 16
resource_keys:
        rb 12360
        align 8
prior_size:
        rb 8
        align 8
group_of:
        rb 8
        align 8
updated:
        rb 8
        align 8
section_workspace.large:
        rb 8
        align 4
coff_header:
        rb 4
        align 8
coff_names:
        rb 8
        align 8
coff_original:
        rb 8
        align 8
coff_index:
        rb 8
end virtual
