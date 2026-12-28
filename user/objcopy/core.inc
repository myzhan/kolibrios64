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
        sub rsp, 344
        push 1
        pop rax
        mov dword[rbp - 180], eax
        mov r14d, 0
        test rdi, rdi
        je objtool_LBB2_24
        push -1
        pop rax
        xor r14d, r14d
        lea rcx, [arguments]
        lea rdx, [paths]
        xor r15d, r15d
objtool_LBB2_2:
        mov r10b, byte[rdi]
        test r10b, r10b
        je objtool_LBB2_23
        lea r8, [rcx + r15]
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
        mov r9, r15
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
        movzx ebx, r10b
        cmp ebx, 9
        je objtool_LBB2_20
        cmp ebx, 32
        je objtool_LBB2_20
objtool_LBB2_15:
        xor r13d, r13d
        mov bl, 1
        cmp r10b, 32
        jb objtool_LBB2_324
        cmp r9, 4094
        jg objtool_LBB2_324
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
        xor r13d, r13d
        mov bl, 1
        test r11d, r11d
        jne objtool_LBB2_324
        cmp r9, r15
        je objtool_LBB2_324
        mov byte[r9 + rcx], 0
        inc r9
        mov qword[rdx + 8*r14], r8
        inc r14
        mov r15, r9
        jmp objtool_LBB2_2
objtool_LBB2_23:
        test r14d, r14d
        js objtool_LBB2_323
objtool_LBB2_24:
        mov dword[rbp - 72], esi
        mov dword[lane_width], 1
        lea rdx, [paths]
        lea rsi, [files]
        xor r12d, r12d
        mov dword[rbp - 160], 0
        mov dword[rbp - 216], 0
        xor r13d, r13d
objtool_LBB2_25:
        cmp r12d, r14d
        jge objtool_LBB2_307
        movsxd rax, r12d
        mov r15, qword[rdx + 8*rax]
        test r13d, r13d
        jne objtool_LBB2_30
        cmp byte[r15], 45
        jne objtool_LBB2_30
        mov rdi, r15
        lea rsi, [objtool_L_str_10]
        call same
        test eax, eax
        je objtool_LBB2_32
        push 1
        pop r13
        jmp objtool_LBB2_45
objtool_LBB2_30:
        movsxd rax, dword[file_count]
        lea ecx, [rax + 1]
        mov dword[file_count], ecx
        mov qword[rsi + 8*rax], r15
objtool_LBB2_31:
        inc r12d
        jmp objtool_LBB2_25
objtool_LBB2_32:
        mov rdi, r15
        lea rsi, [objtool_L_str_11]
        call same
        test eax, eax
        jne objtool_LBB2_325
        mov rdi, r15
        lea rsi, [objtool_L_str_12]
        call same
        test eax, eax
        jne objtool_LBB2_325
        mov rdi, r15
        lea rsi, [objtool_L_str_13]
        call same
        mov bl, 1
        test eax, eax
        jne objtool_LBB2_326
        mov rdi, r15
        lea rsi, [objtool_L_str_14]
        call same
        test eax, eax
        jne objtool_LBB2_326
        mov rdi, r15
        lea rsi, [objtool_L_str_15]
        call same
        test eax, eax
        je objtool_LBB2_38
        mov byte[wildcard], 1
        jmp objtool_LBB2_44
objtool_LBB2_38:
        mov rdi, r15
        lea rsi, [objtool_L_str_16]
        call same
        test eax, eax
        je objtool_LBB2_40
        mov byte[verbose], 1
        jmp objtool_LBB2_44
objtool_LBB2_40:
        mov rdi, r15
        lea rsi, [objtool_L_str_17]
        call same
        test eax, eax
        je objtool_LBB2_42
        mov byte[deterministic], 1
        jmp objtool_LBB2_44
objtool_LBB2_42:
        mov rdi, r15
        lea rsi, [objtool_L_str_18]
        call same
        test eax, eax
        je objtool_LBB2_46
        mov byte[deterministic], 0
objtool_LBB2_44:
        xor r13d, r13d
objtool_LBB2_45:
        lea rdx, [paths]
        lea rsi, [files]
        jmp objtool_LBB2_31
objtool_LBB2_46:
        mov rdi, r15
        lea rsi, [objtool_L_str_19]
        call same
        push 1
        pop rcx
        test eax, eax
        je objtool_LBB2_48
objtool_LBB2_47:
        mov dword[dwo], ecx
        xor r13d, r13d
        mov byte[unused], r13b
        mov byte[debug], r13b
        mov byte[all], r13b
        mov byte[debug_only], r13b
        jmp objtool_LBB2_45
objtool_LBB2_48:
        cmp dword[rbp - 72], 0
        je objtool_LBB2_51
objtool_LBB2_49:
        mov rdi, r15
        lea rsi, [objtool_L_str_21]
        call same
        test eax, eax
        je objtool_LBB2_52
        and dword[dwo], 0
        mov byte[debug_only], 1
        xor r13d, r13d
        mov byte[unused], r13b
        mov byte[debug], r13b
        mov byte[all], r13b
        jmp objtool_LBB2_45
objtool_LBB2_51:
        mov rdi, r15
        lea rsi, [objtool_L_str_20]
        call same
        push 2
        pop rcx
        test eax, eax
        jne objtool_LBB2_47
        jmp objtool_LBB2_49
objtool_LBB2_52:
        mov rdi, r15
        lea rsi, [objtool_L_str_22]
        call same
        test eax, eax
        je objtool_LBB2_54
        mov byte[all], 1
        jmp objtool_LBB2_58
objtool_LBB2_54:
        mov rdi, r15
        lea rsi, [objtool_L_str_23]
        call same
        test eax, eax
        je objtool_LBB2_56
        mov byte[debug], 1
        jmp objtool_LBB2_58
objtool_LBB2_56:
        mov rdi, r15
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
        mov rdi, r15
        lea rsi, [objtool_L_str_25]
        call same
        test eax, eax
        je objtool_LBB2_61
        mov al, 1
        mov byte[keep], al
        mov byte[keep_files], al
        jmp objtool_LBB2_44
objtool_LBB2_61:
        cmp dword[rbp - 72], 0
        je objtool_LBB2_64
objtool_LBB2_62:
        mov rdi, r15
        lea rsi, [objtool_L_str_28]
        call same
        test eax, eax
        je objtool_LBB2_66
        mov byte[locals], 1
        jmp objtool_LBB2_44
objtool_LBB2_64:
        mov rdi, r15
        lea rsi, [objtool_L_str_26]
        call same
        test eax, eax
        je objtool_LBB2_68
        mov al, 1
        mov byte[elf_rules], al
        mov byte[weaken_all], al
        jmp objtool_LBB2_44
objtool_LBB2_66:
        mov rdi, r15
        lea rsi, [objtool_L_str_29]
        call same
        test eax, eax
        je objtool_LBB2_70
        mov byte[temporary], 1
        jmp objtool_LBB2_44
objtool_LBB2_68:
        mov rdi, r15
        lea rsi, [objtool_L_str_27]
        call same
        test eax, eax
        je objtool_LBB2_62
        mov al, 1
        mov byte[elf_rules], al
        mov byte[localize_hidden], al
        jmp objtool_LBB2_44
objtool_LBB2_70:
        movzx r13d, byte[r15 + 1]
        cmp r13d, 45
        je objtool_LBB2_99
        test r13d, r13d
        je objtool_LBB2_328
        add r15, 2
objtool_LBB2_73:
        cmp r13b, 68
        je objtool_LBB2_87
        movzx eax, r13b
        cmp eax, 83
        je objtool_LBB2_90
        cmp eax, 85
        je objtool_LBB2_88
        cmp eax, 88
        je objtool_LBB2_84
        mov qword[rbp - 56], r15
        cmp eax, 118
        je objtool_LBB2_85
        mov qword[rbp - 48], rax
        cmp eax, 119
        je objtool_LBB2_86
        cmp dword[rbp - 48], 120
        je objtool_LBB2_89
        cmp dword[rbp - 48], 0
        je objtool_LBB2_44
        cmp dword[rbp - 72], 0
        je objtool_LBB2_92
        cmp r13b, 115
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
        cmp dword[rbp - 72], 0
        je objtool_LBB2_98
        mov byte[debug], 1
        jmp objtool_LBB2_97
objtool_LBB2_92:
        mov rax, qword[rbp - 48]
        add eax, -66
        cmp eax, 45
        ja objtool_LBB2_144
        mov rcx, 154618822656
        bt rcx, rax
        jae objtool_LBB2_107
        mov byte[debug], 1
objtool_LBB2_95:
        mov byte[debug_only], 0
        and dword[dwo], 0
objtool_LBB2_96:
        mov r15, qword[rbp - 56]
objtool_LBB2_97:
        mov r13b, byte[r15]
        inc r15
        jmp objtool_LBB2_73
objtool_LBB2_98:
        mov byte[all], 1
        jmp objtool_LBB2_97
objtool_LBB2_99:
        mov rdi, r15
        push 61
        pop rsi
        call split
        mov qword[rbp - 56], rax
        mov rdi, r15
        lea rsi, [objtool_L_str_30]
        call same
        push 82
        pop rcx
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB2_106
        mov rdi, r15
        lea rsi, [objtool_L_str_31]
        call same
        push 78
        pop rcx
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB2_106
        mov rdi, r15
        lea rsi, [objtool_L_str_32]
        call same
        push 75
        pop rcx
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB2_106
        mov rdi, r15
        lea rsi, [objtool_L_str_33]
        call same
        push 106
        pop rcx
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB2_106
        mov rdi, r15
        lea rsi, [objtool_L_str_34]
        call same
        push 73
        pop rcx
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB2_106
        mov rdi, r15
        lea rsi, [objtool_L_str_35]
        call same
        push 79
        pop rcx
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB2_106
        mov rdi, r15
        lea rsi, [objtool_L_str_36]
        call same
        push 66
        pop rcx
        mov qword[rbp - 48], rcx
        test eax, eax
        je objtool_LBB2_233
objtool_LBB2_106:
        cmp qword[rbp - 56], 0
        jne objtool_LBB2_111
        jmp objtool_LBB2_109
objtool_LBB2_107:
        mov rcx, 36283883795073
        bt rcx, rax
        jae objtool_LBB2_144
objtool_LBB2_108:
        mov rax, qword[rbp - 56]
        cmp byte[rax], 0
        jne objtool_LBB2_111
objtool_LBB2_109:
        inc r12d
        xor r13d, r13d
        cmp r12d, r14d
        jge objtool_LBB2_328
        movsxd rax, r12d
        lea rcx, [paths]
        mov rax, qword[rcx + 8*rax]
        mov qword[rbp - 56], rax
        test rax, rax
        je objtool_LBB2_328
objtool_LBB2_111:
        mov rax, qword[rbp - 56]
        mov al, byte[rax]
        xor r13d, r13d
        test al, al
        jne objtool_LBB2_113
        mov rcx, qword[rbp - 48]
        add ecx, -261
        cmp ecx, -2
        jb objtool_LBB2_328
objtool_LBB2_113:
        cmp dword[rbp - 48], 79
        je objtool_LBB2_116
        cmp dword[rbp - 48], 73
        jne objtool_LBB2_119
        mov rdi, qword[rbp - 56]
        call format_code
        mov dword[input_format], eax
        jmp objtool_LBB2_117
objtool_LBB2_116:
        mov rdi, qword[rbp - 56]
        call format_code
        mov dword[output_format], eax
objtool_LBB2_117:
        xor r13d, r13d
        cmp dword[input_format], 0
        js objtool_LBB2_328
        cmp dword[output_format], 0
        lea rdx, [paths]
        lea rsi, [files]
        jns objtool_LBB2_31
        jmp objtool_LBB2_328
objtool_LBB2_119:
        mov rcx, qword[rbp - 48]
        add ecx, -263
        cmp ecx, 2
        jb objtool_LBB2_122
        cmp dword[rbp - 48], 105
        je objtool_LBB2_122
        cmp dword[rbp - 48], 98
        jne objtool_LBB2_136
objtool_LBB2_122:
        xor ecx, ecx
        cmp al, 43
        sete cl
        mov rax, qword[rbp - 56]
        mov al, byte[rax + rcx]
        test al, al
        je objtool_LBB2_773
        mov rdx, qword[rbp - 56]
        lea rsi, [rdx + rcx]
        inc rsi
        xor ecx, ecx
objtool_LBB2_124:
        test al, al
        je objtool_LBB2_128
        movsx edx, al
        lea edi, [rdx - 48]
        cmp edi, 9
        ja objtool_LBB2_773
        mov eax, -2147483601
        sub eax, edx
        xor edx, edx
        push 10
        pop r8
        div r8d
        cmp ecx, eax
        ja objtool_LBB2_773
        imul ecx, ecx, 10
        add ecx, edi
        mov al, byte[rsi]
        inc rsi
        jmp objtool_LBB2_124
objtool_LBB2_128:
        cmp dword[rbp - 48], 98
        je objtool_LBB2_130
        test ecx, ecx
        je objtool_LBB2_773
objtool_LBB2_130:
        cmp dword[rbp - 48], 263
        jne objtool_LBB2_132
        mov eax, ecx
        and eax, 1
        jne objtool_LBB2_775
objtool_LBB2_132:
        cmp dword[rbp - 48], 263
        je objtool_LBB2_147
        cmp dword[rbp - 48], 98
        je objtool_LBB2_193
        cmp dword[rbp - 48], 105
        jne objtool_LBB2_194
        mov dword[stride], ecx
        jmp objtool_LBB2_117
objtool_LBB2_136:
        cmp dword[rbp - 48], 265
        jb objtool_LBB2_148
        mov eax, dword[map_count]
        cmp rax, 128
        je objtool_LBB2_328
        mov rcx, qword[rbp - 48]
        add ecx, -265
        mov qword[rbp - 48], rcx
        mov ecx, dword[map_size]
        mov edx, 65536
        sub edx, ecx
        mov rsi, rcx
        lea rcx, [map_text]
        add rsi, rcx
        add rsi, rax
        mov rdi, qword[rbp - 56]
        mov qword[rbp - 64], rsi
        call load_bounded
        test rax, rax
        js objtool_LBB2_777
        cmp dword[rbp - 48], 6
        je objtool_LBB2_141
        test rax, rax
        je objtool_LBB2_777
objtool_LBB2_141:
        mov ecx, dword[map_count]
        lea edx, [rcx + 1]
        mov dword[map_count], edx
        lea rdx, [map_files]
        mov rsi, qword[rbp - 56]
        mov qword[rdx + 8*rcx], rsi
        add dword[map_size], eax
        mov rsi, qword[rbp - 64]
        lea rcx, [rsi + rax]
        mov qword[rbp - 88], rcx
        mov byte[rsi + rax], 0
        cmp dword[rbp - 48], 6
        lea rcx, [objtool_L_str_80]
        lea rdx, [objtool_L_str_79]
        cmove rcx, rdx
        mov qword[option_error], rcx
        mov rcx, rsi
objtool_LBB2_142:
        cmp rcx, qword[rbp - 88]
        jae objtool_LBB2_171
        cmp byte[rcx], 0
        lea rcx, [rcx + 1]
        jne objtool_LBB2_142
        jmp objtool_LBB2_328
objtool_LBB2_144:
        cmp dword[rbp - 72], 0
        jne objtool_LBB2_778
        movzx eax, r13b
        add eax, -71
        cmp eax, 34
        ja objtool_LBB2_778
        mov rcx, 17314152481
        bt rcx, rax
        jb objtool_LBB2_108
        jmp objtool_LBB2_778
objtool_LBB2_147:
        mov dword[reverse_group], ecx
        jmp objtool_LBB2_117
objtool_LBB2_148:
        cmp dword[rbp - 48], 66
        je objtool_LBB2_196
        cmp dword[rbp - 48], 71
        je objtool_LBB2_198
        cmp dword[rbp - 48], 75
        je objtool_LBB2_199
        cmp dword[rbp - 48], 76
        je objtool_LBB2_200
        cmp dword[rbp - 48], 78
        je objtool_LBB2_201
        push 1
        pop rdi
        cmp dword[rbp - 48], 82
        je objtool_LBB2_216
        cmp dword[rbp - 48], 87
        je objtool_LBB2_202
        cmp dword[rbp - 48], 97
        je objtool_LBB2_203
        cmp dword[rbp - 48], 102
        je objtool_LBB2_204
        cmp dword[rbp - 48], 106
        je objtool_LBB2_205
        cmp dword[rbp - 48], 110
        je objtool_LBB2_206
        cmp dword[rbp - 48], 111
        je objtool_LBB2_207
        cmp dword[rbp - 48], 112
        je objtool_LBB2_210
        cmp dword[rbp - 48], 114
        je objtool_LBB2_211
        cmp dword[rbp - 48], 117
        je objtool_LBB2_212
        cmp dword[rbp - 48], 256
        je objtool_LBB2_213
        cmp dword[rbp - 48], 257
        je objtool_LBB2_214
        cmp dword[rbp - 48], 262
        je objtool_LBB2_218
        cmp dword[rbp - 48], 259
        je objtool_LBB2_225
        cmp dword[rbp - 48], 260
        je objtool_LBB2_226
        cmp dword[rbp - 48], 261
        je objtool_LBB2_227
        cmp dword[rbp - 48], 258
        jne objtool_LBB2_328
        mov rdi, qword[rbp - 56]
        mov qword[symbol_prefix], rdi
        call length
        mov dword[prefix_len], eax
        jmp objtool_LBB2_117
objtool_LBB2_171:
        cmp rax, 3
        jl objtool_LBB2_173
        mov r15, qword[rbp - 64]
        mov rdi, r15
        lea rsi, [objtool_L_str_81]
        call starts
        xor ecx, ecx
        test eax, eax
        setne cl
        lea rax, [rcx + 2*rcx]
        add r15, rax
        mov qword[rbp - 64], r15
objtool_LBB2_173:
        push 1
        pop rax
        mov dword[rbp - 80], eax
objtool_LBB2_174:
        mov rax, qword[rbp - 88]
        cmp qword[rbp - 64], rax
        jae objtool_LBB2_195
        mov rax, qword[rbp - 64]
        mov qword[rbp - 232], rax
objtool_LBB2_176:
        mov rax, qword[rbp - 88]
        cmp qword[rbp - 64], rax
        jae objtool_LBB2_183
        mov rax, qword[rbp - 64]
        movzx ecx, byte[rax]
        cmp ecx, 10
        je objtool_LBB2_180
        cmp ecx, 13
        je objtool_LBB2_180
        inc qword[rbp - 64]
        jmp objtool_LBB2_176
objtool_LBB2_180:
        mov rdx, qword[rbp - 64]
        lea rax, [rdx + 1]
        mov byte[rdx], 0
        cmp rax, qword[rbp - 88]
        jae objtool_LBB2_182
        mov rdi, qword[rbp - 64]
        movsx edx, byte[rdi + 1]
        xor esi, esi
        cmp cl, 13
        setne sil
        lea ecx, [rsi + 2*rsi]
        add ecx, 10
        add rdi, 2
        cmp ecx, edx
        cmovne rdi, rax
        mov qword[rbp - 64], rdi
        jmp objtool_LBB2_183
objtool_LBB2_182:
        mov qword[rbp - 64], rax
objtool_LBB2_183:
        mov rdi, qword[rbp - 232]
        push 35
        pop rsi
        call split
        lea rdi, [rbp - 232]
        call map_field
        mov qword[rbp - 104], rax
        cmp byte[rax], 0
        je objtool_LBB2_192
        lea rdi, [rbp - 232]
        call map_field
        mov r15, rax
        cmp dword[rbp - 48], 6
        jne objtool_LBB2_187
        lea rdi, [rbp - 232]
        call map_field
        cmp byte[rax], 0
        jne objtool_LBB2_328
        mov rdi, qword[rbp - 104]
        mov rsi, r15
        call rename_pair
        test eax, eax
        jne objtool_LBB2_192
        jmp objtool_LBB2_328
objtool_LBB2_187:
        cmp byte[r15], 0
        je objtool_LBB2_191
        mov byte[rbp - 357], 0
        lea r15, [rbp - 357]
        mov ecx, dword[rbp - 80]
objtool_LBB2_189:
        mov eax, ecx
        xor edx, edx
        push 10
        pop rsi
        div esi
        or dl, 48
        mov byte[r15 - 1], dl
        dec r15
        cmp ecx, 9
        mov ecx, eax
        ja objtool_LBB2_189
        lea rdi, [objtool_L_str_82]
        call print
        mov rdi, qword[rbp - 56]
        call print
        lea rdi, [objtool_L_str_83]
        call print
        mov rdi, r15
        call print
        lea rdi, [objtool_L_str_84]
        call print
objtool_LBB2_191:
        mov rdi, qword[rbp - 48]
        mov rsi, qword[rbp - 104]
        call rule
        test eax, eax
        je objtool_LBB2_776
objtool_LBB2_192:
        inc dword[rbp - 80]
        jmp objtool_LBB2_174
objtool_LBB2_193:
        mov dword[lane], ecx
        push 1
        pop rax
        mov dword[rbp - 216], eax
        jmp objtool_LBB2_117
objtool_LBB2_194:
        mov dword[lane_width], ecx
        push 1
        pop rax
        mov dword[rbp - 160], eax
        jmp objtool_LBB2_117
objtool_LBB2_195:
        and qword[option_error], 0
        jmp objtool_LBB2_117
objtool_LBB2_196:
        mov rdi, qword[rbp - 56]
        lea rsi, [objtool_L_str_70]
        call same
        test eax, eax
        jne objtool_LBB2_117
        mov rdi, qword[rbp - 56]
        lea rsi, [objtool_L_str_71]
        call same
        jmp objtool_LBB2_217
objtool_LBB2_198:
        push 9
        jmp objtool_LBB2_215
objtool_LBB2_199:
        push 5
        jmp objtool_LBB2_215
objtool_LBB2_200:
        push 7
        jmp objtool_LBB2_215
objtool_LBB2_201:
        push 4
        jmp objtool_LBB2_215
objtool_LBB2_202:
        push 10
        jmp objtool_LBB2_215
objtool_LBB2_203:
        push 12
        jmp objtool_LBB2_215
objtool_LBB2_204:
        push 3
        jmp objtool_LBB2_215
objtool_LBB2_205:
        xor edi, edi
        jmp objtool_LBB2_216
objtool_LBB2_206:
        push 6
        jmp objtool_LBB2_215
objtool_LBB2_207:
        cmp dword[rbp - 72], 0
        je objtool_LBB2_328
        cmp qword[output_path], 0
        jne objtool_LBB2_328
        mov rax, qword[rbp - 56]
        mov qword[output_path], rax
        jmp objtool_LBB2_117
objtool_LBB2_210:
        push 14
        jmp objtool_LBB2_215
objtool_LBB2_211:
        push 2
        jmp objtool_LBB2_215
objtool_LBB2_212:
        push 13
        jmp objtool_LBB2_215
objtool_LBB2_213:
        push 8
        jmp objtool_LBB2_215
objtool_LBB2_214:
        push 11
objtool_LBB2_215:
        pop rdi
objtool_LBB2_216:
        mov rsi, qword[rbp - 56]
        call rule
objtool_LBB2_217:
        test eax, eax
        jne objtool_LBB2_117
        jmp objtool_LBB2_328
objtool_LBB2_218:
        mov rdi, qword[rbp - 56]
        push 61
        pop rsi
        call split
        mov qword[rbp - 64], rax
        test rax, rax
        je objtool_LBB2_779
        mov rax, qword[rbp - 56]
        cmp byte[rax], 0
        je objtool_LBB2_779
        mov rax, qword[rbp - 64]
        cmp byte[rax], 0
        je objtool_LBB2_779
        mov eax, dword[add_count]
        cmp eax, 128
        je objtool_LBB2_779
        imul r13, rax, 48
        add r13, 48
        xor ecx, ecx
objtool_LBB2_223:
        lea r15, [rcx + 48]
        cmp r13, r15
        je objtool_LBB2_231
        lea rax, [additions]
        mov rsi, qword[rcx + rax]
        mov rdi, qword[rbp - 56]
        call same
        mov rcx, r15
        test eax, eax
        je objtool_LBB2_223
        jmp objtool_LBB2_781
objtool_LBB2_225:
        mov rax, qword[rbp - 56]
        mov qword[section_prefix], rax
        jmp objtool_LBB2_117
objtool_LBB2_226:
        mov rax, qword[rbp - 56]
        mov qword[alloc_prefix], rax
        jmp objtool_LBB2_117
objtool_LBB2_227:
        movsxd r15, dword[rule_count]
        cmp r15, 128
        je objtool_LBB2_328
        push 12
        pop rdi
        lea rsi, [objtool_L_str_69]
        call find_rule
        test rax, rax
        jne objtool_LBB2_328
        push 13
        pop rdi
        lea rsi, [objtool_L_str_69]
        call find_rule
        test rax, rax
        jne objtool_LBB2_328
        imul rax, r15, 48
        lea rdx, [rules]
        mov dword[rax + rdx], 12
        lea rcx, [objtool_L_str_69]
        mov qword[rax + rdx + 8], rcx
        mov rcx, qword[rbp - 56]
        mov qword[rax + rdx + 16], rcx
        or dword[rax + rdx + 24], -1
        and qword[rax + rdx + 32], 0
        and dword[rax + rdx + 40], 0
        and word[rax + rdx + 44], 0
        lea ecx, [r15 + 1]
        mov dword[rule_count], ecx
        mov cl, 1
        mov byte[rax + rdx + 46], cl
        mov byte[editing], cl
        jmp objtool_LBB2_117
objtool_LBB2_231:
        mov r15, qword[rbp - 64]
        mov rdi, r15
        push 44
        pop rsi
        call split
        mov qword[rbp - 48], rax
        mov rdi, r15
        push 58
        pop rsi
        call split
        test rax, rax
        je objtool_LBB2_259
        mov rcx, qword[rbp - 64]
        cmp byte[rcx], 0
        mov qword[rbp - 88], rcx
        mov qword[rbp - 64], rax
        jne objtool_LBB2_260
        jmp objtool_LBB2_779
objtool_LBB2_233:
        cmp dword[rbp - 72], 0
        je objtool_LBB2_277
objtool_LBB2_234:
        mov rdi, r15
        lea rsi, [objtool_L_str_42]
        call same
        push 114
        pop rcx
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB2_106
        mov rdi, r15
        lea rsi, [objtool_L_str_43]
        call same
        push 102
        pop rcx
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB2_106
        mov rdi, r15
        lea rsi, [objtool_L_str_44]
        call same
        push 110
        pop rcx
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB2_106
        xor r13d, r13d
        cmp dword[rbp - 72], 0
        jne objtool_LBB2_328
        mov rdi, r15
        lea rsi, [objtool_L_str_45]
        call same
        mov ecx, 271
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB2_106
        mov rdi, r15
        lea rsi, [objtool_L_str_46]
        call same
        mov ecx, 269
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB2_106
        mov rdi, r15
        lea rsi, [objtool_L_str_47]
        call same
        mov ecx, 270
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB2_106
        mov rdi, r15
        lea rsi, [objtool_L_str_48]
        call same
        mov ecx, 276
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB2_106
        mov rdi, r15
        lea rsi, [objtool_L_str_49]
        call same
        mov ecx, 272
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB2_106
        mov rdi, r15
        lea rsi, [objtool_L_str_50]
        call same
        mov ecx, 273
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB2_106
        mov rdi, r15
        lea rsi, [objtool_L_str_51]
        call same
        mov ecx, 274
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB2_106
        mov rdi, r15
        lea rsi, [objtool_L_str_52]
        call same
        mov ecx, 275
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB2_106
        mov rdi, r15
        lea rsi, [objtool_L_str_53]
        call same
        mov ecx, 258
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB2_106
        mov rdi, r15
        lea rsi, [objtool_L_str_54]
        call same
        mov ecx, 259
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB2_106
        mov rdi, r15
        lea rsi, [objtool_L_str_55]
        call same
        mov ecx, 260
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB2_106
        mov rdi, r15
        lea rsi, [objtool_L_str_56]
        call same
        push 76
        pop rcx
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB2_106
        mov rdi, r15
        lea rsi, [objtool_L_str_57]
        call same
        mov ecx, 256
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB2_106
        mov rdi, r15
        lea rsi, [objtool_L_str_58]
        call same
        push 71
        pop rcx
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB2_106
        mov rdi, r15
        lea rsi, [objtool_L_str_59]
        call same
        push 87
        pop rcx
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB2_106
        mov rdi, r15
        lea rsi, [objtool_L_str_60]
        call same
        mov ecx, 257
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB2_106
        mov rdi, r15
        lea rsi, [objtool_L_str_61]
        call same
        push 97
        pop rcx
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB2_106
        mov rdi, r15
        lea rsi, [objtool_L_str_62]
        call same
        mov ecx, 262
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB2_106
        mov rdi, r15
        lea rsi, [objtool_L_str_63]
        call same
        mov ecx, 261
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB2_106
        mov rdi, r15
        lea rsi, [objtool_L_str_64]
        call same
        push 117
        pop rcx
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB2_106
        mov rdi, r15
        lea rsi, [objtool_L_str_65]
        call same
        push 112
        pop rcx
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB2_106
        jmp objtool_LBB2_328
objtool_LBB2_259:
        xor eax, eax
        mov qword[rbp - 88], rax
objtool_LBB2_260:
        mov rdx, qword[rbp - 64]
        mov cl, byte[rdx]
        lea eax, [rcx - 43]
        and al, -3
        cmp al, 1
        adc rdx, 0
        mov r9, rdx
        mov al, byte[rdx]
        cmp al, 48
        jne objtool_LBB2_263
        movzx eax, byte[r9 + 1]
        or eax, 32
        cmp eax, 120
        jne objtool_LBB2_305
        mov al, byte[r9 + 2]
        add r9, 2
        push 16
        jmp objtool_LBB2_264
objtool_LBB2_263:
        push 10
objtool_LBB2_264:
        pop rdx
        test al, al
        je objtool_LBB2_779
objtool_LBB2_266:
        mov edi, edx
        inc r9
        xor esi, esi
objtool_LBB2_267:
        test al, al
        je objtool_LBB2_282
        lea edx, [rax - 48]
        cmp dl, 9
        ja objtool_LBB2_270
        movzx edx, dl
        jmp objtool_LBB2_274
objtool_LBB2_270:
        lea r8d, [rax - 97]
        movzx edx, al
        cmp r8b, 5
        ja objtool_LBB2_272
        add edx, -87
        jmp objtool_LBB2_274
objtool_LBB2_272:
        add al, -65
        cmp al, 5
        ja objtool_LBB2_779
        add edx, -55
objtool_LBB2_274:
        cmp edx, edi
        jae objtool_LBB2_779
        mov r8d, edx
        mov rax, r8
        not rax
        xor edx, edx
        div rdi
        cmp rsi, rax
        ja objtool_LBB2_779
        imul rsi, rdi
        add rsi, r8
        mov al, byte[r9]
        inc r9
        jmp objtool_LBB2_267
objtool_LBB2_277:
        mov rdi, r15
        lea rsi, [objtool_L_str_37]
        call same
        mov ecx, 263
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB2_106
        mov rdi, r15
        lea rsi, [objtool_L_str_38]
        call same
        push 98
        pop rcx
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB2_106
        mov rdi, r15
        lea rsi, [objtool_L_str_39]
        call same
        mov ecx, 264
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB2_106
        mov rdi, r15
        lea rsi, [objtool_L_str_40]
        call same
        test eax, eax
        je objtool_LBB2_234
        mov rcx, qword[rbp - 56]
        test rcx, rcx
        lea rax, [objtool_L_str_41]
        cmove rcx, rax
        mov qword[rbp - 56], rcx
        push 105
        pop rax
        mov qword[rbp - 48], rax
        jmp objtool_LBB2_111
objtool_LBB2_282:
        cmp cl, 45
        jne objtool_LBB2_284
        mov rax, -9223372036854775808
        cmp rsi, rax
        ja objtool_LBB2_779
objtool_LBB2_284:
        mov rax, rsi
        neg rax
        cmp cl, 45
        cmovne rax, rsi
        mov qword[rbp - 80], rax
        xor eax, eax
        mov qword[rbp - 104], rax
        mov rax, qword[rbp - 48]
        neg rax
        mov eax, 0
        sbb eax, eax
        or eax, 1
        mov dword[rbp - 64], eax
        xor r13d, r13d
objtool_LBB2_285:
        mov eax, dword[rbp - 64]
objtool_LBB2_286:
        mov dword[rbp - 64], eax
        mov r15, qword[rbp - 48]
        mov ecx, r13d
objtool_LBB2_287:
        mov r13d, ecx
        test r15, r15
        je objtool_LBB2_306
        mov rdi, r15
        push 44
        pop rsi
        call split
        mov qword[rbp - 48], rax
        mov rdi, r15
        lea rsi, [objtool_L_str_89]
        call same
        test eax, eax
        jne objtool_LBB2_297
        mov rdi, r15
        lea rsi, [objtool_L_str_90]
        call same
        test eax, eax
        jne objtool_LBB2_296
        mov rdi, r15
        lea rsi, [objtool_L_str_91]
        call same
        test eax, eax
        jne objtool_LBB2_296
        mov rdi, r15
        lea rsi, [objtool_L_str_92]
        call same
        test eax, eax
        jne objtool_LBB2_298
        mov rdi, r15
        lea rsi, [objtool_L_str_93]
        call same
        push 2
        pop rcx
        test eax, eax
        jne objtool_LBB2_294
        mov rdi, r15
        lea rsi, [objtool_L_str_94]
        call same
        push 1
        pop rcx
        test eax, eax
        je objtool_LBB2_302
objtool_LBB2_294:
        mov r15, qword[rbp - 48]
        test r13d, r13d
        je objtool_LBB2_287
        mov r15, qword[rbp - 48]
        cmp r13d, ecx
        je objtool_LBB2_287
        jmp objtool_LBB2_779
objtool_LBB2_296:
        push 1
        jmp objtool_LBB2_299
objtool_LBB2_297:
        xor eax, eax
        jmp objtool_LBB2_300
objtool_LBB2_298:
        push 2
objtool_LBB2_299:
        pop rax
objtool_LBB2_300:
        cmp dword[rbp - 64], 0
        js objtool_LBB2_286
        cmp dword[rbp - 64], eax
        je objtool_LBB2_286
        jmp objtool_LBB2_779
objtool_LBB2_302:
        mov rdi, r15
        lea rsi, [objtool_L_str_95]
        call starts
        test eax, eax
        je objtool_LBB2_779
        cmp byte[r15 + 7], 0
        je objtool_LBB2_779
        add r15, 7
        cmp qword[rbp - 104], 0
        mov qword[rbp - 104], r15
        je objtool_LBB2_285
        jmp objtool_LBB2_779
objtool_LBB2_305:
        mov al, 48
        push 8
        pop rdx
        jmp objtool_LBB2_266
objtool_LBB2_306:
        mov esi, dword[rbp - 64]
        test esi, esi
        mov eax, 0
        cmovle esi, eax
        shl esi, 4
        or esi, r13d
        mov eax, dword[add_count]
        lea ecx, [rax + 1]
        mov dword[add_count], ecx
        imul rax, rax, 48
        lea rcx, [additions]
        mov rdx, qword[rbp - 56]
        mov qword[rax + rcx], rdx
        mov rdx, qword[rbp - 88]
        mov qword[rax + rcx + 8], rdx
        mov rdx, qword[rbp - 104]
        mov qword[rax + rcx + 16], rdx
        mov rdx, qword[rbp - 80]
        mov qword[rax + rcx + 24], rdx
        mov dword[rax + rcx + 32], esi
        and qword[rax + rcx + 36], 0
        and dword[rax + rcx + 44], 0
        mov byte[elf_rules], 1
        jmp objtool_LBB2_117
objtool_LBB2_307:
        mov eax, dword[stride]
        test eax, eax
        mov esi, dword[rbp - 72]
        mov edx, dword[rbp - 216]
        jne objtool_LBB2_318
        test edx, edx
        jne objtool_LBB2_318
        cmp dword[rbp - 160], 0
        jne objtool_LBB2_318
objtool_LBB2_310:
        mov eax, dword[file_count]
        xor r13d, r13d
        mov bl, 1
        test eax, eax
        je objtool_LBB2_343
        cmp eax, 2
        jl objtool_LBB2_314
        test esi, esi
        je objtool_LBB2_314
        cmp qword[output_path], 0
        jne objtool_LBB2_343
objtool_LBB2_314:
        test esi, esi
        je objtool_LBB2_337
        mov eax, dword[rule_count]
        xor ecx, ecx
        test eax, eax
        cmovle eax, ecx
        imul rdx, rax, 48
        push 1
        pop rdi
        xor eax, eax
        lea r8, [rules]
objtool_LBB2_316:
        cmp rdx, rcx
        je objtool_LBB2_329
        cmp dword[rcx + r8], 4
        cmove eax, edi
        add rcx, 48
        jmp objtool_LBB2_316
objtool_LBB2_318:
        lea rcx, [objtool_L_str_72]
        test edx, edx
        je objtool_LBB2_321
        sub eax, dword[lane]
        jbe objtool_LBB2_321
        cmp dword[lane_width], eax
        jbe objtool_LBB2_310
objtool_LBB2_321:
        mov qword[option_error], rcx
objtool_LBB2_322:
        test esi, esi
        lea rax, [objtool_L_str_1]
        lea rdi, [objtool_L_str]
        cmove rdi, rax
        jmp objtool_LBB2_345
objtool_LBB2_323:
        xor r13d, r13d
        mov bl, 1
        jmp objtool_LBB2_343
objtool_LBB2_324:
        mov r14d, eax
        jmp objtool_LBB2_343
objtool_LBB2_325:
        xor ebx, ebx
        push 2
        jmp objtool_LBB2_327
objtool_LBB2_326:
        push 3
objtool_LBB2_327:
        pop r13
objtool_LBB2_328:
        mov esi, dword[rbp - 72]
        jmp objtool_LBB2_343
objtool_LBB2_329:
        cmp dword[dwo], 0
        jne objtool_LBB2_340
        test byte[debug_only], 1
        jne objtool_LBB2_340
        test byte[debug], 1
        jne objtool_LBB2_340
        test byte[unused], 1
        jne objtool_LBB2_340
        test byte[locals], 1
        jne objtool_LBB2_340
        test byte[temporary], 1
        jne objtool_LBB2_340
        test eax, eax
        jne objtool_LBB2_340
        mov byte[all], 1
        jmp objtool_LBB2_340
objtool_LBB2_337:
        cmp eax, 2
        jne objtool_LBB2_339
        mov dword[file_count], 1
        mov rax, qword[files+8]
        mov qword[output_path], rax
        jmp objtool_LBB2_340
objtool_LBB2_339:
        jg objtool_LBB2_343
objtool_LBB2_340:
        push 1
        pop r13
        cmp byte[all], 0
        jne objtool_LBB2_342
        test byte[unused], 1
        je objtool_LBB2_343
objtool_LBB2_342:
        mov byte[debug], 1
objtool_LBB2_343:
        test esi, esi
        lea rax, [objtool_L_str_1]
        lea rcx, [objtool_L_str]
        cmove rcx, rax
        mov qword[rbp - 56], rcx
        cmp qword[option_error], 0
        je objtool_LBB2_348
        mov rdi, qword[rbp - 56]
objtool_LBB2_345:
        call print
        lea rdi, [objtool_L_str_2]
        call print
        mov rdi, qword[option_error]
        call print
        lea rdi, [objtool_L_str_3]
objtool_LBB2_346:
        call print
objtool_LBB2_347:
        mov eax, dword[rbp - 180]
        add rsp, 344
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
objtool_LBB2_348:
        cmp r13d, 1
        je objtool_LBB2_351
        cmp r13d, 3
        jne objtool_LBB2_771
        mov rdi, qword[rbp - 56]
        call print
        lea rdi, [objtool_L_str_4]
        call print
        mov dword[rbp - 180], 0
        jmp objtool_LBB2_347
objtool_LBB2_351:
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
        je objtool_LBB2_772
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
        je objtool_LBB2_354
        movzx ecx, byte[editing]
        shl ecx, 26
        add rax, rcx
        mov qword[name_buffer], rax
        mov edx, dword[prefix_len]
        mov rdi, rax
        call memcpy
objtool_LBB2_354:
        lea r15, [rules]
        xor r12d, r12d
        mov dword[rbp - 180], 0
        mov r13, qword[rbp - 56]
objtool_LBB2_355:
        movsxd rax, dword[file_count]
        cmp r12, rax
        jge objtool_LBB2_347
        lea rax, [files]
        mov qword[rbp - 72], r12
        mov r12, qword[rax + 8*r12]
        mov rax, qword[output_path]
        test rax, rax
        cmove rax, r12
        mov qword[rbp - 216], rax
        and dword[name_conflict], 0
        and qword[transform_error], 0
        mov rsi, qword[source_bytes]
        mov rdi, r12
        mov edx, 67108864
        call snapshot
        lea r14, [objtool_L_str_103]
        test rax, rax
        js objtool_LBB2_686
        mov dword[input_size], eax
        call dump_only
        test eax, eax
        setne al
        cmp qword[output_path], 0
        sete cl
        and cl, al
        mov byte[rbp - 160], cl
        cmp byte[editing], 0
        jne objtool_LBB2_461
        cmp dword[dumps], 0
        jne objtool_LBB2_461
        cmp dword[map_count], 0
        jne objtool_LBB2_461
objtool_LBB2_360:
        cmp byte[verbose], 1
        jne objtool_LBB2_362
        lea rdi, [objtool_L_str_106]
        call print
        mov rdi, r12
        call print
        lea rdi, [objtool_L_str_107]
        call print
        mov rdi, qword[rbp - 216]
        call print
        lea rdi, [objtool_L_str_3]
        call print
objtool_LBB2_362:
        cmp dword[input_format], 1
        je objtool_LBB2_483
        mov r14d, dword[input_size]
        cmp r14d, 8
        jb objtool_LBB2_483
        mov rbx, qword[source_bytes]
        mov rdi, rbx
        lea rsi, [objtool_L_str_108]
        call starts
        test eax, eax
        je objtool_LBB2_483
        mov qword[rbp - 48], rbx
        cmp dword[dumps], 0
        lea rax, [objtool_L_str_112]
        jne objtool_LBB2_673
        cmp dword[output_format], 1
        lea rax, [objtool_L_str_113]
        je objtool_LBB2_673
        and qword[archive+16], 0
        xorps xmm0, xmm0
        movups dqword[archive], xmm0
        movups dqword[archive+32], xmm0
        and dword[archive+72], 0
        and qword[archive+64], 0
        movaps xmm0, dqword[objtool_LCPI2_0]
        movups dqword[archive+48], xmm0
        xor eax, eax
        mov qword[rbp - 112], rax
        mov ecx, dword[archive+24]
        xor eax, eax
        mov qword[rbp - 120], rax
        mov dword[rbp - 192], 0
        mov dword[rbp - 152], 0
        mov dword[rbp - 80], 0
        xor eax, eax
        mov qword[rbp - 104], rax
        xor eax, eax
        mov qword[rbp - 136], rax
        push 4
        pop rax
        mov dword[rbp - 96], eax
        push 8
        pop rax
        mov esi, eax
objtool_LBB2_368:
        mov ebx, r14d
        sub ebx, esi
        mov qword[rbp - 88], rcx
        jbe objtool_LBB2_521
        mov qword[rbp - 64], rsi
        cmp ebx, 60
        jb objtool_LBB2_671
        mov r12d, dword[rbp - 64]
        add r12, qword[rbp - 48]
        cmp byte[r12 + 58], 96
        jne objtool_LBB2_671
        cmp byte[r12 + 59], 10
        jne objtool_LBB2_671
        lea rdi, [r12 + 16]
        push 12
        pop rsi
        push 10
        pop rdx
        xor ecx, ecx
        call ar_number
        test eax, eax
        je objtool_LBB2_671
        lea rdi, [r12 + 28]
        push 6
        pop rsi
        push 10
        pop rdx
        xor ecx, ecx
        call ar_number
        test eax, eax
        je objtool_LBB2_671
        lea rdi, [r12 + 34]
        push 6
        pop rsi
        push 10
        pop rdx
        xor ecx, ecx
        call ar_number
        test eax, eax
        je objtool_LBB2_671
        lea rdi, [r12 + 40]
        push 8
        pop rdx
        mov esi, edx
        xor ecx, ecx
        call ar_number
        test eax, eax
        je objtool_LBB2_671
        lea rdi, [r12 + 48]
        push 10
        pop rdx
        mov esi, edx
        lea rcx, [rbp - 156]
        call ar_number
        test eax, eax
        je objtool_LBB2_671
        mov edi, dword[rbp - 156]
        mov eax, edi
        and eax, 1
        lea edx, [rax + rdi]
        add ebx, -60
        cmp edx, ebx
        ja objtool_LBB2_671
        lea r8, [r12 + 60]
        test eax, eax
        je objtool_LBB2_380
        cmp byte[r8 + rdi], 10
        jne objtool_LBB2_671
objtool_LBB2_380:
        lea rcx, [r12 + 59]
        push 15
        pop rax
        xor r15d, r15d
objtool_LBB2_381:
        cmp r15, 16
        je objtool_LBB2_671
        mov r13d, eax
        inc r15
        dec rax
        cmp byte[r12 + r13], 32
        je objtool_LBB2_381
        cmp r15d, 16
        jne objtool_LBB2_386
        cmp byte[r12], 47
        jne objtool_LBB2_386
        mov rsi, qword[rbp - 64]
        cmp esi, 8
        je objtool_LBB2_390
        jmp objtool_LBB2_391
objtool_LBB2_386:
        mov qword[rbp - 208], rcx
        mov qword[rbp - 144], r8
        mov qword[rbp - 128], rdi
        mov qword[rbp - 168], rdx
        push 17
        pop rbx
        sub rbx, r15
        mov rdi, r12
        mov esi, ebx
        lea rdx, [objtool_L_str_121]
        call ar_label
        test eax, eax
        je objtool_LBB2_399
        mov rsi, qword[rbp - 64]
        cmp esi, 8
        mov rdx, qword[rbp - 168]
        mov rdi, qword[rbp - 128]
        mov r8, qword[rbp - 144]
        jne objtool_LBB2_391
        cmp r15d, 16
        je objtool_LBB2_390
        mov dword[archive+48], 8
        push 8
        pop rax
        mov dword[rbp - 96], eax
objtool_LBB2_390:
        mov qword[archive], r8
        mov dword[archive+24], edi
        mov rax, r8
        mov qword[rbp - 104], r8
        mov r13, qword[rbp - 56]
        jmp objtool_LBB2_440
objtool_LBB2_391:
        cmp qword[rbp - 104], 0
        je objtool_LBB2_671
        cmp dword[rbp - 80], 0
        jne objtool_LBB2_671
        cmp dword[rbp - 96], 4
        jne objtool_LBB2_671
        cmp qword[rbp - 112], 0
        jne objtool_LBB2_671
        cmp r15d, 16
        jne objtool_LBB2_671
        mov rcx, qword[rbp - 88]
        mov eax, ecx
        and eax, 1
        add eax, ecx
        add eax, 68
        cmp dword[rbp - 64], eax
        jne objtool_LBB2_671
        mov qword[archive+8], r8
        mov dword[archive+28], edi
        mov dword[rbp - 80], 0
        mov rax, r8
        mov qword[rbp - 112], r8
        mov rax, qword[rbp - 88]
        mov edi, eax
        push 4
        pop rax
        mov dword[rbp - 96], eax
objtool_LBB2_398:
        mov r13, qword[rbp - 56]
        mov rsi, qword[rbp - 64]
        jmp objtool_LBB2_440
objtool_LBB2_399:
        cmp r15d, 15
        mov rdx, qword[rbp - 168]
        mov rsi, qword[rbp - 128]
        mov r8, qword[rbp - 144]
        jne objtool_LBB2_410
        cmp byte[r12], 47
        jne objtool_LBB2_422
        cmp byte[r12 + 1], 47
        jne objtool_LBB2_422
        cmp qword[rbp - 136], 0
        jne objtool_LBB2_671
        cmp dword[rbp - 120], 0
        jne objtool_LBB2_671
        cmp dword[rbp - 80], 0
        jne objtool_LBB2_671
        mov qword[archive+16], r8
        mov dword[archive+32], esi
        xor eax, eax
objtool_LBB2_406:
        cmp rsi, rax
        je objtool_LBB2_445
        movzx ecx, byte[r8 + rax]
        cmp ecx, 10
        je objtool_LBB2_445
        test ecx, ecx
        je objtool_LBB2_444
        inc rax
        jmp objtool_LBB2_406
objtool_LBB2_410:
        and dword[rbp - 368], 0
        cmp ebx, 3
        jb objtool_LBB2_423
        mov rdi, r12
        lea rsi, [objtool_L_str_119]
        call starts
        test eax, eax
        je objtool_LBB2_423
        cmp qword[rbp - 136], 0
        jne objtool_LBB2_671
        cmp qword[rbp - 104], 0
        je objtool_LBB2_415
        cmp dword[rbp - 80], 0
        je objtool_LBB2_671
objtool_LBB2_415:
        lea rdi, [r12 + 3]
        push 14
        pop rsi
        sub esi, r15d
        push 10
        pop rdx
        lea rcx, [rbp - 368]
        call ar_number
        test eax, eax
        je objtool_LBB2_671
        mov eax, dword[rbp - 368]
        mov qword[rbp - 176], rax
        test eax, eax
        je objtool_LBB2_671
        mov rax, qword[rbp - 176]
        cmp eax, dword[rbp - 128]
        ja objtool_LBB2_671
        cmp dword[rbp - 176], 272
        ja objtool_LBB2_671
        mov rax, qword[rbp - 176]
        mov rdx, qword[rbp - 128]
        mov rcx, qword[rbp - 208]
objtool_LBB2_420:
        mov r15, rax
        sub rax, 1
        jb objtool_LBB2_441
        cmp byte[rcx + r15], 0
        je objtool_LBB2_420
        jmp objtool_LBB2_442
objtool_LBB2_422:
        and dword[rbp - 368], 0
objtool_LBB2_423:
        and dword[archive+60], 0
        push 16
        pop rax
        sub rax, r15
        mov r15, rax
        cmp byte[r12 + r13], 47
        cmovne r15d, ebx
        xor eax, eax
        mov qword[rbp - 176], rax
        mov rbx, r12
objtool_LBB2_424:
        cmp byte[r12], 47
        jne objtool_LBB2_433
        inc r12
        lea esi, [r15 - 1]
        mov rdi, r12
        push 10
        pop rdx
        lea rcx, [rbp - 232]
        call ar_number
        test eax, eax
        je objtool_LBB2_671
        mov eax, dword[rbp - 232]
        cmp eax, dword[rbp - 192]
        jae objtool_LBB2_671
        test rax, rax
        je objtool_LBB2_429
        lea ecx, [rax - 1]
        cmp dword[rbp - 152], 0
        mov rdx, qword[rbp - 136]
        movzx ecx, byte[rdx + rcx]
        mov edx, 0
        push 10
        pop rsi
        cmove edx, esi
        cmp edx, ecx
        jne objtool_LBB2_671
objtool_LBB2_429:
        mov rcx, qword[rbp - 136]
        cmp byte[rcx + rax], 32
        jb objtool_LBB2_671
        mov r13, r15
objtool_LBB2_431:
        cmp dword[rbp - 120], 4096
        je objtool_LBB2_671
        mov rcx, qword[rbp - 120]
        mov eax, ecx
        inc ecx
        mov dword[archive+36], ecx
        imul rax, rax, 36
        mov rdi, qword[rbp - 128]
        mov r8, qword[rbp - 176]
        sub edi, r8d
        lea rdx, [archive]
        mov rsi, qword[rbp - 64]
        mov dword[rax + rdx + 76], esi
        mov dword[rax + rdx + 80], edi
        and dword[rax + rdx + 84], 0
        mov dword[rax + rdx + 88], r8d
        mov dword[rax + rdx + 92], r13d
        and qword[rax + rdx + 96], 0
        and dword[rax + rdx + 104], 0
        and word[rax + rdx + 108], 0
        mov byte[rax + rdx + 110], 0
        mov eax, ecx
        mov qword[rbp - 120], rax
        mov rcx, qword[rbp - 88]
        jmp objtool_LBB2_439
objtool_LBB2_433:
        mov rdi, rbx
        mov esi, r15d
        call ar_name
        test eax, eax
        je objtool_LBB2_671
        mov rdi, rbx
        mov esi, r15d
        lea rdx, [objtool_L_str_122]
        call ar_label
        mov dword[rbp - 208], eax
        mov rdi, rbx
        mov r13, r15
        mov esi, r15d
        lea rdx, [objtool_L_str_123]
        call ar_label
        mov r12d, eax
        mov r15b, 1
        test eax, eax
        jne objtool_LBB2_437
        mov rdi, rbx
        mov rsi, r13
        mov qword[rbp - 256], r13
        lea rdx, [objtool_L_str_124]
        call ar_label
        test eax, eax
        setne r15b
        or eax, dword[rbp - 208]
        jne objtool_LBB2_437
        mov rdi, rbx
        mov rsi, qword[rbp - 256]
        lea rdx, [objtool_L_str_125]
        call ar_label
        test eax, eax
        je objtool_LBB2_431
objtool_LBB2_437:
        cmp dword[rbp - 64], 8
        jne objtool_LBB2_671
        mov rsi, qword[rbp - 176]
        mov eax, esi
        mov rdx, qword[rbp - 144]
        add rdx, rax
        mov qword[archive], rdx
        mov rcx, qword[rbp - 128]
        sub ecx, esi
        mov dword[archive+24], ecx
        movzx eax, r15b
        lea eax, [4*rax + 4]
        mov dword[rbp - 80], eax
        mov dword[archive+40], eax
        mov dword[archive+56], 1
        mov dword[archive+44], esi
        or r12d, dword[rbp - 208]
        mov dword[archive+52], r12d
        mov rax, rdx
        mov qword[rbp - 104], rdx
        mov rsi, qword[rbp - 64]
objtool_LBB2_439:
        mov edi, ecx
        mov r13, qword[rbp - 56]
        mov rdx, qword[rbp - 168]
objtool_LBB2_440:
        add esi, edx
        add esi, 60
        mov ecx, edi
        jmp objtool_LBB2_368
objtool_LBB2_441:
        xor r15d, r15d
objtool_LBB2_442:
        mov rbx, qword[rbp - 144]
        mov dword[archive+56], 1
        mov rcx, qword[rbp - 64]
        mov rax, qword[rbp - 176]
        add eax, ecx
        add eax, 60
        add ecx, edx
        add ecx, 60
        or ecx, eax
        test cl, 7
        je objtool_LBB2_424
        and dword[archive+60], 0
        jmp objtool_LBB2_424
objtool_LBB2_444:
        mov dword[archive+68], 1
        push 1
        pop rax
        mov dword[rbp - 152], eax
objtool_LBB2_445:
        xor eax, eax
        mov qword[rbp - 120], rax
        xor ebx, ebx
        cmp dword[rbp - 152], 0
        sete bl
        mov r15d, 0
        push 10
        pop rax
        cmove r15d, eax
        neg ebx
        xor ecx, ecx
objtool_LBB2_446:
        cmp ecx, esi
        jae objtool_LBB2_460
        lea eax, [rcx + 1]
        mov edi, ecx
        cmp eax, esi
        jne objtool_LBB2_450
        mov al, byte[r8 + rdi]
        cmp al, r15b
        je objtool_LBB2_460
        cmp al, 10
        je objtool_LBB2_460
objtool_LBB2_450:
        cmp ecx, esi
        mov r12d, esi
        cmova r12d, ecx
        mov rax, rdi
objtool_LBB2_451:
        cmp rax, rsi
        jae objtool_LBB2_455
        cmp byte[r8 + rax], r15b
        je objtool_LBB2_454
        inc rax
        jmp objtool_LBB2_451
objtool_LBB2_454:
        mov r12d, eax
objtool_LBB2_455:
        cmp r12d, esi
        je objtool_LBB2_671
        cmp r12d, ecx
        je objtool_LBB2_671
        cmp dword[rbp - 152], 0
        jne objtool_LBB2_459
        lea eax, [r12 - 1]
        cmp byte[r8 + rax], 47
        jne objtool_LBB2_671
objtool_LBB2_459:
        add rdi, r8
        mov esi, ebx
        sub esi, ecx
        add esi, r12d
        call ar_name
        mov r8, qword[rbp - 144]
        mov rsi, qword[rbp - 128]
        mov rdx, qword[rbp - 168]
        add r12d, eax
        mov ecx, r12d
        test eax, eax
        jne objtool_LBB2_446
        jmp objtool_LBB2_671
objtool_LBB2_460:
        mov eax, esi
        mov dword[rbp - 192], esi
        mov rax, qword[rbp - 88]
        mov edi, eax
        mov dword[rbp - 80], 0
        mov rax, r8
        mov qword[rbp - 136], r8
        jmp objtool_LBB2_398
objtool_LBB2_461:
        cmp byte[rbp - 160], 0
        je objtool_LBB2_484
objtool_LBB2_462:
        xor ebx, ebx
objtool_LBB2_463:
        movsxd rax, dword[rule_count]
        cmp rbx, rax
        jge objtool_LBB2_492
        imul r14, rbx, 48
        cmp dword[r14 + r15], 12
        jl objtool_LBB2_482
        lea r15, [rules]
        mov rdi, qword[r14 + r15 + 16]
        lea rsi, [path_a]
        call normalize
        test eax, eax
        je objtool_LBB2_490
        cmp byte[rbp - 160], 0
        jne objtool_LBB2_468
        mov rdi, qword[rbp - 216]
        call distinct
        test eax, eax
        je objtool_LBB2_490
objtool_LBB2_468:
        lea rax, [r15 + r14]
        cmp dword[rax], 14
        jne objtool_LBB2_482
        mov rdi, r12
        call distinct
        test eax, eax
        je objtool_LBB2_491
        lea r15, [rules]
        lea rax, [r14 + r15]
        add rax, 16
        mov rdi, qword[rax]
        call writable
        test eax, eax
        je objtool_LBB2_490
        lea r14, [map_files]
        xor r15d, r15d
objtool_LBB2_472:
        mov eax, dword[map_count]
        cmp r15, rax
        jae objtool_LBB2_474
        mov rdi, qword[r14]
        call distinct
        inc r15
        add r14, 8
        test eax, eax
        jne objtool_LBB2_472
        jmp objtool_LBB2_491
objtool_LBB2_474:
        mov eax, dword[rule_count]
        lea r14, [rules+16]
        xor r15d, r15d
objtool_LBB2_475:
        movsxd rcx, eax
        cmp r15, rcx
        jge objtool_LBB2_482
        mov ecx, dword[r14 - 16]
        lea edx, [rcx - 12]
        cmp edx, 2
        jae objtool_LBB2_479
objtool_LBB2_477:
        mov rdi, qword[r14]
        call distinct
        test eax, eax
        je objtool_LBB2_491
        mov eax, dword[rule_count]
        jmp objtool_LBB2_481
objtool_LBB2_479:
        cmp ecx, 14
        jne objtool_LBB2_481
        cmp r15, rbx
        jb objtool_LBB2_477
objtool_LBB2_481:
        inc r15
        add r14, 48
        jmp objtool_LBB2_475
objtool_LBB2_482:
        inc rbx
        lea r15, [rules]
        jmp objtool_LBB2_463
objtool_LBB2_483:
        mov rdi, r12
        call rewrite_object
        jmp objtool_LBB2_674
objtool_LBB2_484:
        mov rdi, qword[rbp - 216]
        call writable
        lea r14, [objtool_L_str_104]
        test eax, eax
        je objtool_LBB2_686
        cmp dword[map_count], 0
        je objtool_LBB2_462
        mov rdi, qword[rbp - 216]
        lea rsi, [path_a]
        call normalize
        lea r14, [objtool_L_str_104]
        test eax, eax
        je objtool_LBB2_686
        lea rbx, [map_files]
        xor r14d, r14d
objtool_LBB2_488:
        mov eax, dword[map_count]
        cmp r14, rax
        jae objtool_LBB2_462
        mov rdi, qword[rbx]
        call distinct
        inc r14
        add rbx, 8
        test eax, eax
        jne objtool_LBB2_488
objtool_LBB2_490:
        lea r14, [objtool_L_str_104]
        jmp objtool_LBB2_686
objtool_LBB2_491:
        lea r14, [objtool_L_str_104]
objtool_LBB2_685:
        lea r15, [rules]
        jmp objtool_LBB2_686
objtool_LBB2_492:
        cmp byte[editing], 1
        jne objtool_LBB2_360
        xor r14d, r14d
        xor esi, esi
objtool_LBB2_494:
        movsxd rcx, eax
        cmp r14, rcx
        jge objtool_LBB2_360
        imul rdx, r14, 48
        mov ecx, dword[rdx + r15]
        and ecx, -2
        cmp ecx, 12
        jne objtool_LBB2_518
        mov eax, esi
        mov r8, qword[section_bytes]
        mov qword[rbp - 88], rax
        add r8, rax
        cmp byte[rdx + r15 + 46], 0
        mov qword[rbp - 64], rdx
        mov rbx, qword[rdx + r15 + 16]
        mov dword[rbp - 48], esi
        je objtool_LBB2_516
        lea rax, [rbx + 1]
        mov r13, rbx
        mov rsi, 35184372090881
objtool_LBB2_498:
        movzx ecx, byte[rax - 1]
        lea edx, [rcx - 47]
        cmp edx, 45
        ja objtool_LBB2_501
        bt rsi, rdx
        jae objtool_LBB2_501
        mov r13, rax
        jmp objtool_LBB2_502
objtool_LBB2_501:
        test ecx, ecx
        je objtool_LBB2_503
objtool_LBB2_502:
        inc rax
        jmp objtool_LBB2_498
objtool_LBB2_503:
        mov qword[rbp - 104], r8
        mov rdi, r13
        call length
        test eax, eax
        je objtool_LBB2_519
        mov qword[rbp - 96], r14
        mov r14d, eax
        and r14d, -4
        mov edx, 67108864
        sub edx, dword[rbp - 48]
        lea ecx, [r14 + 8]
        cmp ecx, edx
        ja objtool_LBB2_519
        mov dword[rbp - 80], eax
        mov dword[rbp - 112], ecx
        mov rsi, qword[result_bytes]
        mov rdi, rbx
        mov edx, 67108864
        call snapshot
        test rax, rax
        js objtool_LBB2_519
        add r14d, 4
        mov rcx, qword[result_bytes]
        push -1
        pop r15
        xor edx, edx
        mov rdi, qword[rbp - 104]
objtool_LBB2_507:
        cmp rdx, rax
        je objtool_LBB2_512
        movzx esi, byte[rcx + rdx]
        xor r15d, esi
        push 8
        pop rsi
objtool_LBB2_509:
        sub esi, 1
        jb objtool_LBB2_511
        mov r8d, r15d
        shr r8d, 1
        and r15d, 1
        neg r15d
        and r15d, -306674912
        xor r15d, r8d
        jmp objtool_LBB2_509
objtool_LBB2_511:
        inc rdx
        jmp objtool_LBB2_507
objtool_LBB2_512:
        mov ebx, dword[rbp - 80]
        mov rsi, r13
        mov rdx, rbx
        call memcpy
        mov rdx, qword[rbp - 104]
        add rbx, rdx
        mov eax, r14d
        sub eax, dword[rbp - 80]
        xor ecx, ecx
        mov r13, qword[rbp - 56]
        mov esi, dword[rbp - 48]
objtool_LBB2_513:
        cmp rax, rcx
        je objtool_LBB2_515
        mov byte[rbx + rcx], 0
        inc rcx
        jmp objtool_LBB2_513
objtool_LBB2_515:
        mov eax, r14d
        not r15d
        mov dword[rdx + rax], r15d
        mov eax, dword[rbp - 112]
        lea r15, [rules]
        mov r14, qword[rbp - 96]
        jmp objtool_LBB2_517
objtool_LBB2_516:
        mov edx, 67108864
        sub edx, esi
        mov rdi, rbx
        mov rsi, r8
        call snapshot
        mov esi, dword[rbp - 48]
        test rax, rax
        js objtool_LBB2_520
objtool_LBB2_517:
        mov rdx, qword[rbp - 88]
        add rdx, qword[section_bytes]
        mov rcx, qword[rbp - 64]
        mov qword[rcx + r15 + 32], rdx
        mov dword[rcx + r15 + 40], eax
        add esi, eax
        mov eax, dword[rule_count]
objtool_LBB2_518:
        inc r14
        jmp objtool_LBB2_494
objtool_LBB2_519:
        lea r14, [objtool_L_str_105]
        mov r13, qword[rbp - 56]
        jmp objtool_LBB2_686
objtool_LBB2_520:
        lea r14, [objtool_L_str_105]
        jmp objtool_LBB2_686
objtool_LBB2_521:
        cmp qword[rbp - 104], 0
        je objtool_LBB2_544
        cmp dword[rbp - 80], 0
        je objtool_LBB2_525
        push 1
        pop rdi
        call bsd_check_map
        test eax, eax
        je objtool_LBB2_539
        mov dword[archive+64], 1
        jmp objtool_LBB2_544
objtool_LBB2_525:
        mov ebx, ecx
        lea rax, [objtool_L_str_114]
        sub ebx, dword[rbp - 96]
        jb objtool_LBB2_673
        mov rdi, qword[rbp - 104]
        mov r14d, dword[rbp - 96]
        mov esi, r14d
        xor edx, edx
        call ar_read
        mov esi, eax
        mov eax, ebx
        xor edx, edx
        div r14d
        mov ecx, eax
        lea rax, [objtool_L_str_114]
        cmp esi, ecx
        mov rcx, qword[rbp - 88]
        ja objtool_LBB2_673
        mov r14d, ecx
        lea ebx, [rsi + 1]
        mov eax, dword[rbp - 96]
        imul ebx, eax
        mov r13d, eax
        mov rax, qword[rbp - 104]
        add r13, rax
        mov rdx, rsi
        mov qword[rbp - 80], rsi
        mov edx, esi
        mov qword[rbp - 64], rdx
        xor r12d, r12d
objtool_LBB2_528:
        mov r15d, ebx
        cmp r12, qword[rbp - 64]
        jae objtool_LBB2_660
        cmp ebx, ecx
        jae objtool_LBB2_660
        cmp byte[rax + r15], 0
        je objtool_LBB2_671
        mov esi, dword[rbp - 96]
        mov edi, esi
        imul edi, r12d
        add rdi, r13
        xor edx, edx
        call ar_read
        mov edi, eax
        call ar_target
        test eax, eax
        je objtool_LBB2_671
        mov rcx, qword[rbp - 88]
        cmp ebx, ecx
        cmovbe ebx, ecx
        mov rax, qword[rbp - 104]
objtool_LBB2_533:
        cmp r14, r15
        je objtool_LBB2_537
        cmp byte[rax + r15], 0
        je objtool_LBB2_536
        inc r15
        jmp objtool_LBB2_533
objtool_LBB2_536:
        mov ebx, r15d
objtool_LBB2_537:
        cmp ebx, r14d
        je objtool_LBB2_671
        inc ebx
        inc r12
        jmp objtool_LBB2_528
objtool_LBB2_539:
        mov eax, dword[archive+36]
        imul rax, rax, 36
        xor ecx, ecx
        lea rdx, [archive]
objtool_LBB2_540:
        cmp rax, rcx
        je objtool_LBB2_542
        mov byte[rcx + rdx + 109], 0
        add rcx, 36
        jmp objtool_LBB2_540
objtool_LBB2_542:
        xor edi, edi
        call bsd_check_map
        mov ecx, eax
objtool_LBB2_543:
        lea rax, [objtool_L_str_114]
        test ecx, ecx
        je objtool_LBB2_673
objtool_LBB2_544:
        mov r14, qword[ar_stage]
        test r14, r14
        jne objtool_LBB2_546
        mov edi, 67108864
        call workspace
        mov r14, rax
        mov qword[ar_stage], rax
        lea rax, [objtool_L_str_115]
        test r14, r14
        je objtool_LBB2_673
objtool_LBB2_546:
        mov rsi, qword[archive+16]
        test rsi, rsi
        mov qword[rbp - 152], r14
        je objtool_LBB2_548
        add rsi, -60
        mov ebx, dword[archive+32]
        mov rdi, r14
        mov edx, ebx
        call ar_header
        lea rdi, [r14 + 60]
        mov rsi, qword[archive+16]
        mov rdx, rbx
        call memcpy
        mov eax, ebx
        and eax, 1
        add ebx, eax
        add ebx, 60
        jmp objtool_LBB2_549
objtool_LBB2_548:
        xor ebx, ebx
objtool_LBB2_549:
        lea r15, [archive]
        xor r8d, r8d
        mov rsi, qword[rbp - 48]
objtool_LBB2_550:
        mov eax, dword[archive+36]
        mov ecx, ebx
        mov qword[rbp - 64], rcx
        cmp r8, rax
        mov qword[rbp - 104], rbx
        jae objtool_LBB2_635
        mov qword[rbp - 112], r8
        imul rcx, r8, 36
        mov qword[rbp - 88], rcx
        mov edx, dword[rcx + r15 + 76]
        mov eax, dword[rcx + r15 + 88]
        mov qword[rbp - 96], rdx
        add rdx, rsi
        mov qword[rbp - 80], rdx
        lea r12, [rax + rdx + 60]
        mov qword[source_bytes], r12
        mov ecx, dword[rcx + r15 + 80]
        mov dword[input_size], ecx
        cmp rcx, 4
        jb objtool_LBB2_553
        mov eax, dword[r12]
        cmp eax, 1179403647
        sete r14b
        jmp objtool_LBB2_555
objtool_LBB2_553:
        cmp ecx, 2
        jb objtool_LBB2_556
        movzx eax, word[r12]
        xor r14d, r14d
objtool_LBB2_555:
        mov bl, 1
        cmp ax, -31132
        jne objtool_LBB2_557
        jmp objtool_LBB2_578
objtool_LBB2_556:
        xor r14d, r14d
objtool_LBB2_557:
        mov dword[rbp - 136], r14d
        mov qword[rbp - 152], rcx
        call big_object
        mov r11, qword[rbp - 152]
        test eax, eax
        setne bl
        cmp r11d, 4
        jb objtool_LBB2_577
        test eax, eax
        jne objtool_LBB2_577
        cmp dword[r12], -65536
        jne objtool_LBB2_577
        cmp r11d, 20
        jb objtool_LBB2_657
        cmp word[r12 + 4], 0
        jne objtool_LBB2_657
        cmp word[r12 + 6], -31132
        jne objtool_LBB2_657
        mov eax, dword[r12 + 12]
        lea ecx, [r11 - 20]
        cmp eax, ecx
        ja objtool_LBB2_657
        add rax, 20
        mov ecx, r11d
        sub ecx, eax
        jne objtool_LBB2_606
objtool_LBB2_565:
        movzx edx, word[r12 + 18]
        cmp edx, 19
        ja objtool_LBB2_689
        mov r10d, edx
        and r10d, 3
        cmp r10d, 3
        je objtool_LBB2_689
        cmp dx, 3
        ja objtool_LBB2_569
        cmp word[r12 + 16], 0
        je objtool_LBB2_689
objtool_LBB2_569:
        and edx, -4
        xor ecx, ecx
        cmp edx, 16
        sete cl
        or ecx, 2
        mov edx, eax
        xor esi, esi
        push 20
        pop rdi
objtool_LBB2_570:
        cmp esi, ecx
        je objtool_LBB2_612
        mov r9d, edi
        cmp edi, eax
        mov r8d, eax
        cmova r8d, edi
objtool_LBB2_572:
        cmp r9, rdx
        jae objtool_LBB2_576
        cmp byte[r12 + r9], 0
        je objtool_LBB2_575
        inc r9
        jmp objtool_LBB2_572
objtool_LBB2_575:
        mov r8d, r9d
objtool_LBB2_576:
        cmp r8d, eax
        setne r9b
        cmp r8d, edi
        setne dil
        and dil, r9b
        movzx r9d, dil
        add r8d, r9d
        inc esi
        mov edi, r8d
        test r9b, r9b
        jne objtool_LBB2_570
        jmp objtool_LBB2_633
objtool_LBB2_577:
        test eax, eax
        sete al
        mov r14d, dword[rbp - 136]
        mov ecx, r14d
        not cl
        test cl, al
        mov r8, qword[rbp - 88]
        jne objtool_LBB2_586
objtool_LBB2_578:
        mov eax, dword[input_format]
        cmp eax, 3
        sete cl
        cmp eax, 2
        sete al
        test r14b, cl
        jne objtool_LBB2_656
        and al, bl
        jne objtool_LBB2_656
        xor edi, edi
        call rewrite_object
        test rax, rax
        jne objtool_LBB2_673
        mov r12, qword[result_bytes]
        mov r11d, dword[used]
        test bl, bl
        mov r8, qword[rbp - 88]
        mov edi, r14d
        je objtool_LBB2_583
        mov eax, dword[coff_width]
        mov byte[r8 + r15 + 108], al
        lea rcx, [r12 + 8]
        lea rdx, [r12 + 48]
        cmp eax, 20
        cmove rcx, rdx
        mov edx, dword[rcx]
        mov dword[r8 + r15 + 96], edx
        mov ecx, dword[rcx + 4]
        mov dword[r8 + r15 + 100], ecx
        imul ecx, eax
        add ecx, edx
        mov dword[r8 + r15 + 104], ecx
        mov cl, 1
        mov r9, qword[rbp - 48]
        mov r10, qword[rbp - 104]
        jmp objtool_LBB2_588
objtool_LBB2_583:
        mov eax, dword[symtab]
        test rax, rax
        mov r9, qword[rbp - 48]
        mov r10, qword[rbp - 104]
        mov rbx, qword[rbp - 64]
        je objtool_LBB2_589
        mov rcx, qword[new_index]
        mov esi, dword[rcx + 4*rax]
        test rsi, rsi
        je objtool_LBB2_589
        mov rdi, qword[new_sections]
        shl rsi, 6
        mov eax, dword[rdi + rsi + 24]
        mov dword[r8 + r15 + 96], eax
        mov rax, qword[rdi + rsi + 32]
        xor ecx, ecx
        xor edx, edx
        push 24
        pop r8
        div r8
        mov r8, qword[rbp - 88]
        mov dword[r8 + r15 + 100], eax
        mov eax, dword[rdi + rsi + 40]
        shl rax, 6
        mov eax, dword[rdi + rax + 24]
        mov edi, r14d
        mov dword[r8 + r15 + 104], eax
        jmp objtool_LBB2_590
objtool_LBB2_586:
        cmp byte[r8 + r15 + 109], 0
        mov r9, qword[rbp - 48]
        mov r10, qword[rbp - 104]
        jne objtool_LBB2_659
        xor ecx, ecx
        xor edi, edi
objtool_LBB2_588:
        mov rbx, qword[rbp - 64]
        jmp objtool_LBB2_590
objtool_LBB2_589:
        xor ecx, ecx
objtool_LBB2_590:
        mov rax, qword[rbp - 96]
        mov qword[rbp - 120], r12
        add r9, rax
        add r9, 60
        mov rsi, r15
        add r15, r8
        add r15, 88
        mov eax, dword[archive+60]
        mov edx, r11d
        neg edx
        and edx, 7
        test dil, dil
        mov r13d, 0
        cmovne r13d, edx
        test cl, cl
        cmovne r13d, edx
        test eax, eax
        cmove r13d, eax
        mov edx, dword[r15]
        test edx, edx
        cmove r9, qword[rbp - 80]
        mov qword[rbp - 96], r9
        cmp dword[archive+56], 0
        je objtool_LBB2_592
        mov eax, dword[r8 + rsi + 92]
        push 4
        pop rdx
        sub edx, r10d
        sub edx, eax
        and edx, 7
        add edx, eax
        mov dword[r15], edx
objtool_LBB2_592:
        add edx, r13d
        add edx, r11d
        mov eax, edx
        and eax, 1
        lea r12d, [rax + rdx]
        add r12d, 60
        mov eax, 67108864
        sub eax, r10d
        cmp r12d, eax
        ja objtool_LBB2_655
        mov r14, r11
        lea rax, [archive]
        mov dword[r8 + rax + 84], r10d
        mov rax, qword[ar_stage]
        mov qword[rbp - 152], rax
        add rbx, rax
        mov rdi, rbx
        mov rsi, qword[rbp - 80]
        call ar_header
        cmp dword[r15], 0
        je objtool_LBB2_601
        mov rdi, rbx
        lea rsi, [objtool_L_str_119]
        mov qword[rbp - 64], rbx
        push 3
        pop rbx
        mov rdx, rbx
        call memcpy
        mov rax, qword[rbp - 64]
        lea rdi, [rax + 3]
        mov rax, rbx
        mov rbx, qword[rbp - 64]
objtool_LBB2_595:
        cmp rax, 16
        je objtool_LBB2_597
        mov byte[rbx + rax], 32
        inc rax
        jmp objtool_LBB2_595
objtool_LBB2_597:
        mov esi, dword[r15]
        call ar_decimal
        lea rdi, [rbx + 60]
        lea rax, [archive]
        mov rcx, qword[rbp - 88]
        mov ebx, dword[rcx + rax + 92]
        mov rsi, qword[rbp - 96]
        mov rdx, rbx
        call memcpy
        mov rax, qword[rbp - 64]
        add rax, rbx
        add rax, 60
        mov ecx, dword[r15]
        sub ecx, ebx
        xor edx, edx
        mov rsi, r14
objtool_LBB2_598:
        cmp rcx, rdx
        je objtool_LBB2_600
        mov byte[rax + rdx], 0
        inc rdx
        jmp objtool_LBB2_598
objtool_LBB2_600:
        mov eax, dword[r15]
        mov rbx, qword[rbp - 64]
        jmp objtool_LBB2_602
objtool_LBB2_601:
        xor eax, eax
        mov rsi, r14
objtool_LBB2_602:
        mov eax, eax
        lea rdi, [rbx + rax]
        add rdi, 60
        mov r14, rbx
        mov ebx, esi
        mov rsi, qword[rbp - 120]
        mov rdx, rbx
        call memcpy
        mov eax, dword[r15]
        add rax, r14
        add rax, 60
        add rax, rbx
        mov ecx, r13d
        xor edx, edx
        mov r13, qword[rbp - 56]
        lea r15, [archive]
        mov rsi, qword[rbp - 48]
        mov rdi, qword[rbp - 104]
        mov r8, qword[rbp - 112]
objtool_LBB2_603:
        cmp rcx, rdx
        je objtool_LBB2_605
        mov byte[rax + rdx], 10
        inc rdx
        jmp objtool_LBB2_603
objtool_LBB2_605:
        add r12d, edi
        inc r8
        mov ebx, r12d
        jmp objtool_LBB2_550
objtool_LBB2_606:
        test r11b, 7
        jne objtool_LBB2_719
        cmp ecx, 7
        ja objtool_LBB2_719
        cmp dword[archive+60], 0
        je objtool_LBB2_719
        mov rcx, rax
objtool_LBB2_610:
        cmp rcx, r11
        jae objtool_LBB2_565
        cmp byte[r12 + rcx], 10
        lea rcx, [rcx + 1]
        je objtool_LBB2_610
        jmp objtool_LBB2_634
objtool_LBB2_612:
        cmp edi, eax
        jne objtool_LBB2_722
        mov eax, dword[reverse_group]
        or eax, dword[stride]
        lea r15, [rules]
        jne objtool_LBB2_723
        cmp dword[input_format], 2
        je objtool_LBB2_726
        cmp dword[output_format], 2
        je objtool_LBB2_726
        test byte[elf_rules], 1
        jne objtool_LBB2_726
        test byte[debug_only], 1
        jne objtool_LBB2_726
        cmp dword[dwo], 0
        jne objtool_LBB2_726
        mov dword[rbp - 168], r10d
        test byte[editing], 1
        jne objtool_LBB2_726
        lea r14, [r12 + 20]
        mov rbx, qword[result_bytes]
        mov rdi, rbx
        lea rsi, [objtool_L_str_135]
        push 6
        pop rdx
        call memcpy
        mov qword[rbp - 192], rbx
        add rbx, 6
        mov rdi, r14
        call length
        lea edx, [rax + 1]
        mov rdi, rbx
        mov rsi, r14
        call memcpy
        cmp dword[prefix_len], 0
        jne objtool_LBB2_718
        push 4
        pop rbx
        mov edi, ebx
        mov qword[rbp - 128], r14
        mov rsi, r14
        call find_rule
        test rax, rax
        jne objtool_LBB2_718
        mov qword[rbp - 120], r12
        mov edi, ebx
        mov r14, qword[rbp - 192]
        mov rsi, r14
        call find_rule
        test rax, rax
        jne objtool_LBB2_727
        mov eax, dword[rule_count]
        test eax, eax
        mov ecx, 0
        cmovle eax, ecx
        imul r12, rax, 48
        xor r13d, r13d
objtool_LBB2_624:
        cmp r12, r13
        je objtool_LBB2_632
        cmp dword[r13 + r15], 6
        jne objtool_LBB2_631
        lea rax, [rules]
        mov r15, qword[r13 + rax + 8]
        mov rbx, qword[r13 + rax + 16]
        mov rdi, r15
        mov rsi, rbx
        call same
        mov rdi, qword[rbp - 128]
        test eax, eax
        jne objtool_LBB2_631
        mov rsi, r15
        call same
        test eax, eax
        jne objtool_LBB2_658
        mov rdi, r14
        mov rsi, r15
        call same
        test eax, eax
        jne objtool_LBB2_658
        mov rdi, qword[rbp - 128]
        mov rsi, rbx
        call same
        test eax, eax
        jne objtool_LBB2_658
        mov rdi, r14
        mov rsi, rbx
        call same
        test eax, eax
        jne objtool_LBB2_658
objtool_LBB2_631:
        add r13, 48
        lea r15, [rules]
        jmp objtool_LBB2_624
objtool_LBB2_632:
        mov eax, dword[rbp - 168]
        inc al
        lea r15, [archive]
        mov r8, qword[rbp - 88]
        mov byte[r8 + r15 + 110], al
        mov dword[archive+72], 1
        xor ecx, ecx
        mov r9, qword[rbp - 48]
        mov r10, qword[rbp - 104]
        mov rbx, qword[rbp - 64]
        mov r12, qword[rbp - 120]
        mov r11, qword[rbp - 152]
        mov edi, dword[rbp - 136]
        jmp objtool_LBB2_590
objtool_LBB2_633:
        lea rax, [objtool_L_str_131]
        jmp objtool_LBB2_673
objtool_LBB2_634:
        lea rax, [objtool_L_str_129]
        jmp objtool_LBB2_673
objtool_LBB2_635:
        mov r14, qword[result_bytes]
        mov rdi, r14
        lea rsi, [objtool_L_str_108]
        push 8
        pop rdx
        call memcpy
        cmp qword[archive], 0
        push 8
        pop r15
        je objtool_LBB2_755
        cmp byte[all], 1
        jne objtool_LBB2_640
        cmp dword[add_count], 0
        jne objtool_LBB2_640
        cmp dword[archive+72], 0
        jne objtool_LBB2_640
        cmp qword[archive+8], 0
        je objtool_LBB2_755
objtool_LBB2_640:
        cmp dword[dwo], 2
        je objtool_LBB2_755
        mov ecx, dword[archive+40]
        mov qword[rbp - 208], r14
        lea rax, [r14 + 8]
        mov qword[rbp - 144], rax
        mov eax, dword[archive+48]
        mov qword[rbp - 128], rax
        mov rax, rcx
        mov qword[rbp - 96], rcx
        test rcx, rcx
        je objtool_LBB2_643
        mov rax, qword[rbp - 48]
        lea rsi, [rax + 8]
        mov edx, dword[archive+44]
        add edx, 60
        mov rdi, qword[rbp - 144]
        call memcpy
objtool_LBB2_643:
        cmp qword[archive+8], 0
        je objtool_LBB2_645
        mov rsi, qword[archive]
        add rsi, -60
        mov rdi, qword[rbp - 144]
        push 60
        pop rbx
        mov rdx, rbx
        call memcpy
        mov rsi, qword[archive+8]
        add rsi, -60
        lea rdi, [rbp - 368]
        mov rdx, rbx
        call memcpy
objtool_LBB2_645:
        mov eax, dword[archive+44]
        cmp qword[rbp - 96], 0
        je objtool_LBB2_691
        mov ecx, eax
        and ecx, 7
        cmp ecx, 4
        je objtool_LBB2_691
        mov rsi, qword[rbp - 48]
        lea rdx, [rsi + 60]
        test eax, eax
        push 16
        pop rcx
        cmove eax, ecx
        cmove rdx, rsi
        lea rsi, [rdx + 8]
        add rdx, 7
        mov r8, 140741783322625
objtool_LBB2_648:
        mov rcx, rax
        sub rax, 1
        jb objtool_LBB2_652
        movzx edi, byte[rdx + rcx]
        cmp rdi, 47
        ja objtool_LBB2_651
        bt r8, rdi
        jb objtool_LBB2_648
objtool_LBB2_651:
        cmp ecx, 21
        jae objtool_LBB2_717
objtool_LBB2_652:
        mov dword[archive+44], 20
        mov rax, qword[rbp - 208]
        lea rdi, [rax + 68]
        xor eax, eax
objtool_LBB2_653:
        cmp rax, 20
        je objtool_LBB2_690
        mov byte[rdi + rax], 0
        inc rax
        jmp objtool_LBB2_653
objtool_LBB2_655:
        lea rax, [objtool_L_str_118]
        jmp objtool_LBB2_672
objtool_LBB2_656:
        lea rax, [objtool_L_str_116]
        jmp objtool_LBB2_673
objtool_LBB2_657:
        lea rax, [objtool_L_str_127]
        jmp objtool_LBB2_673
objtool_LBB2_658:
        lea rax, [objtool_L_str_137]
        jmp objtool_LBB2_672
objtool_LBB2_659:
        lea rax, [objtool_L_str_117]
        jmp objtool_LBB2_673
objtool_LBB2_660:
        lea rax, [objtool_L_str_114]
        cmp r12, qword[rbp - 64]
        mov r13, qword[rbp - 56]
        mov rsi, qword[rbp - 80]
        jb objtool_LBB2_673
        cmp ebx, ecx
        jne objtool_LBB2_724
objtool_LBB2_662:
        mov r14, qword[archive+8]
        test r14, r14
        je objtool_LBB2_544
        mov ecx, dword[archive+28]
        mov eax, dword[archive+36]
        mov qword[rbp - 88], rax
        lea edx, [4*rax + 8]
        lea rax, [objtool_L_str_114]
        mov dword[rbp - 96], ecx
        mov qword[rbp - 112], rdx
        cmp ecx, edx
        jb objtool_LBB2_673
        lea rax, [objtool_L_str_114]
        mov rcx, qword[rbp - 88]
        cmp dword[r14], ecx
        jne objtool_LBB2_673
        mov rax, qword[rbp - 88]
        lea ecx, [4*rax]
        mov edx, ecx
        lea rax, [objtool_L_str_114]
        mov qword[rbp - 152], rdx
        cmp dword[r14 + rdx + 4], esi
        jne objtool_LBB2_673
        lea rax, [objtool_L_str_114]
        cmp esi, 8388608
        ja objtool_LBB2_673
        mov edx, dword[rbp - 96]
        sub edx, ecx
        add edx, -8
        shr edx, 1
        lea rax, [objtool_L_str_114]
        cmp edx, esi
        jb objtool_LBB2_673
        mov rax, qword[rbp - 88]
        lea rax, [4*rax + 4]
        xor ecx, ecx
        lea rdx, [archive+76]
objtool_LBB2_669:
        lea rsi, [rcx + 4]
        cmp rax, rsi
        je objtool_LBB2_757
        lea rdi, [rdx + 36]
        and ecx, -4
        mov r8d, dword[r14 + rcx + 4]
        mov rcx, rsi
        cmp r8d, dword[rdx]
        mov rdx, rdi
        je objtool_LBB2_669
objtool_LBB2_671:
        lea rax, [objtool_L_str_114]
objtool_LBB2_672:
        mov r13, qword[rbp - 56]
objtool_LBB2_673:
        mov rcx, qword[rbp - 48]
        mov qword[source_bytes], rcx
        lea r15, [rules]
objtool_LBB2_674:
        mov r14, qword[transform_error]
        test r14, r14
        jne objtool_LBB2_686
        mov r14, rax
        test rax, rax
        jne objtool_LBB2_686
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
objtool_LBB2_677:
        movsxd rax, dword[rule_count]
        cmp r15, rax
        jge objtool_LBB2_681
        cmp dword[r14 - 40], 14
        jne objtool_LBB2_680
        mov rdi, qword[r14 - 24]
        mov rsi, qword[r14 - 8]
        mov edx, dword[r14]
        call publish
        test eax, eax
        je objtool_LBB2_684
objtool_LBB2_680:
        inc r15
        add r14, 48
        jmp objtool_LBB2_677
objtool_LBB2_681:
        cmp byte[rbp - 160], 0
        lea r15, [rules]
        jne objtool_LBB2_683
        mov edx, dword[used]
        mov rdi, qword[rbp - 216]
        mov rsi, rbx
        call publish
        lea r14, [objtool_L_str_110]
        test eax, eax
        je objtool_LBB2_686
objtool_LBB2_683:
        xor r14d, r14d
objtool_LBB2_686:
        cmp dword[name_conflict], 0
        lea rax, [objtool_L_str_9]
        cmovne r14, rax
        test r14, r14
        mov r12, qword[rbp - 72]
        je objtool_LBB2_688
        mov rdi, r13
        call print
        lea rbx, [objtool_L_str_2]
        mov rdi, rbx
        call print
        lea rax, [files]
        mov rdi, qword[rax + 8*r12]
        call print
        mov rdi, rbx
        call print
        mov rdi, r14
        call print
        lea rdi, [objtool_L_str_3]
        call print
        push 1
        pop rax
        mov dword[rbp - 180], eax
objtool_LBB2_688:
        inc r12
        jmp objtool_LBB2_355
objtool_LBB2_684:
        lea r14, [objtool_L_str_109]
        jmp objtool_LBB2_685
objtool_LBB2_689:
        lea rax, [objtool_L_str_130]
        jmp objtool_LBB2_673
objtool_LBB2_690:
        mov edx, ecx
        call memcpy
        mov rdi, qword[rbp - 144]
        lea rsi, [objtool_L_str_138]
        push 16
        pop rdx
        call memcpy
        mov eax, dword[archive+44]
objtool_LBB2_691:
        mov rcx, qword[rbp - 208]
        lea rdx, [rcx + 68]
        mov qword[rbp - 296], rdx
        mov eax, eax
        and dword[rbp - 156], 0
        add rax, rcx
        add rax, 68
        mov qword[rbp - 240], rax
        and dword[rbp - 196], 0
        mov rax, qword[new_symbols]
        mov qword[rbp - 88], rax
        mov rax, qword[rbp - 152]
        add rax, 60
        mov qword[rbp - 120], rax
        mov eax, dword[archive+36]
        mov qword[rbp - 112], rax
        xor r8d, r8d
objtool_LBB2_692:
        cmp r8, qword[rbp - 112]
        lea rcx, [archive]
        jae objtool_LBB2_720
        imul r14, r8, 36
        mov eax, dword[r14 + rcx + 84]
        mov ebx, dword[r14 + rcx + 88]
        add rax, qword[rbp - 120]
        add rbx, rax
        cmp byte[r14 + rcx + 110], 0
        mov qword[rbp - 80], r8
        je objtool_LBB2_698
        add rbx, 20
        mov dword[rsp], 1
        mov rdi, qword[rbp - 88]
        mov rsi, qword[rbp - 48]
        lea rdx, [rbp - 156]
        lea rcx, [rbp - 196]
        mov r9, rbx
        call ar_export
        test eax, eax
        je objtool_LBB2_717
        lea rax, [archive]
        add rax, r14
        add rax, 110
        cmp byte[rax], 2
        je objtool_LBB2_697
        and dword[rsp], 0
        mov rdi, qword[rbp - 88]
        mov rsi, qword[rbp - 48]
        lea rdx, [rbp - 156]
        lea rcx, [rbp - 196]
        mov r8, qword[rbp - 80]
        mov r9, rbx
        call ar_export
        test eax, eax
        je objtool_LBB2_717
objtool_LBB2_697:
        mov r8, qword[rbp - 80]
        inc r8
        jmp objtool_LBB2_692
objtool_LBB2_698:
        lea r13, [r14 + rcx]
        add r13, 108
        mov r14d, dword[r13 - 12]
        mov r15d, dword[r13 - 8]
        add r14, rbx
        mov r12d, dword[r13 - 4]
        add r12, rbx
        xor ebx, ebx
objtool_LBB2_699:
        cmp ebx, r15d
        jae objtool_LBB2_697
        movzx eax, byte[r13]
        test eax, eax
        je objtool_LBB2_703
        mov edi, ebx
        imul edi, eax
        add rdi, r14
        cmp eax, 20
        jne objtool_LBB2_709
        mov ecx, dword[rdi + 12]
        push -2
        pop rdx
        jmp objtool_LBB2_710
objtool_LBB2_703:
        mov eax, ebx
        inc ebx
        imul rax, rax, 24
        cmp word[r14 + rax + 6], 0
        je objtool_LBB2_699
        movzx ecx, byte[r14 + rax + 4]
        mov edx, ecx
        and edx, 15
        cmp edx, 3
        je objtool_LBB2_699
        cmp edx, 4
        je objtool_LBB2_699
        shr ecx, 4
        cmp ecx, 10
        ja objtool_LBB2_699
        mov edx, 1030
        bt edx, ecx
        jae objtool_LBB2_699
        add rax, r14
        mov eax, dword[rax]
        add rax, r12
        jmp objtool_LBB2_715
objtool_LBB2_709:
        movzx ecx, word[rdi + 12]
        mov edx, 65534
objtool_LBB2_710:
        movzx esi, byte[rax + rdi - 1]
        add ebx, esi
        inc ebx
        add eax, -2
        cmp byte[rdi + rax], 2
        jne objtool_LBB2_699
        cmp ecx, edx
        je objtool_LBB2_699
        test ecx, ecx
        jne objtool_LBB2_714
        cmp dword[rdi + 8], 0
        je objtool_LBB2_699
objtool_LBB2_714:
        mov edx, dword[r12]
        mov rsi, r12
        lea rcx, [rbp - 232]
        call coff_symbol
        test rax, rax
        je objtool_LBB2_717
objtool_LBB2_715:
        cmp byte[rax], 0
        je objtool_LBB2_699
        and dword[rsp], 0
        mov rdi, qword[rbp - 88]
        mov rsi, qword[rbp - 48]
        lea rdx, [rbp - 156]
        lea rcx, [rbp - 196]
        mov r8, qword[rbp - 80]
        mov r9, rax
        call ar_export
        test eax, eax
        jne objtool_LBB2_699
objtool_LBB2_717:
        lea rax, [objtool_L_str_120]
        jmp objtool_LBB2_672
objtool_LBB2_718:
        lea rax, [objtool_L_str_136]
        jmp objtool_LBB2_673
objtool_LBB2_719:
        lea rax, [objtool_L_str_128]
        jmp objtool_LBB2_673
objtool_LBB2_720:
        cmp qword[rbp - 96], 0
        je objtool_LBB2_728
        mov rax, qword[rbp - 96]
        lea ecx, [rax + rax]
        mov eax, dword[rbp - 156]
        lea r14d, [rax + 1]
        jmp objtool_LBB2_729
objtool_LBB2_722:
        lea rax, [objtool_L_str_132]
        jmp objtool_LBB2_673
objtool_LBB2_723:
        lea rax, [objtool_L_str_133]
        jmp objtool_LBB2_673
objtool_LBB2_724:
        inc ebx
        lea rax, [objtool_L_str_114]
        cmp ebx, ecx
        jne objtool_LBB2_673
        mov rax, qword[rbp - 104]
        cmp byte[rax + r15], 0
        lea rax, [objtool_L_str_114]
        jne objtool_LBB2_673
        jmp objtool_LBB2_662
objtool_LBB2_726:
        lea rax, [objtool_L_str_134]
        jmp objtool_LBB2_673
objtool_LBB2_727:
        lea rax, [objtool_L_str_136]
        jmp objtool_LBB2_672
objtool_LBB2_728:
        mov eax, dword[rbp - 156]
        lea ecx, [rax + 1]
        mov rdx, qword[rbp - 128]
        mov r14d, edx
objtool_LBB2_729:
        imul r14d, ecx
        mov ecx, dword[archive+44]
        mov edi, dword[rbp - 196]
        mov qword[rbp - 280], rcx
        lea edx, [rcx + rdi]
        add edx, r14d
        push 4
        pop rcx
        mov esi, ecx
        sub esi, edx
        and esi, 7
        cmp qword[rbp - 96], 0
        mov ecx, 0
        cmove esi, ecx
        mov qword[rbp - 288], rsi
        add edx, esi
        mov r8d, edx
        and r8d, 1
        add r8d, edx
        lea ecx, [rax + rax]
        mov qword[rbp - 272], rcx
        mov rsi, qword[rbp - 112]
        lea ebx, [rcx + 4*rsi]
        lea ecx, [rbx + rdi]
        mov rsi, qword[archive+8]
        mov qword[rbp - 248], rdi
        and edi, 1
        test rsi, rsi
        lea edi, [rdi + rcx + 136]
        push 68
        pop rcx
        cmove edi, ecx
        mov dword[rbp - 264], r8d
        add edi, r8d
        mov ecx, 67108864
        mov dword[rbp - 192], edi
        sub ecx, edi
        jb objtool_LBB2_717
        cmp ecx, dword[rbp - 104]
        jb objtool_LBB2_717
        test rsi, rsi
        mov rdi, qword[rbp - 144]
        cmovne rsi, rdi
        mov eax, eax
        mov qword[rbp - 168], rax
        cmp qword[rbp - 96], 0
        cmovne rsi, rdi
        call ar_header
        cmp dword[archive+52], 0
        je objtool_LBB2_733
        mov rdi, qword[rbp - 88]
        mov rsi, qword[rbp - 168]
        mov rdx, qword[rbp - 48]
        call ar_sort
objtool_LBB2_733:
        mov eax, r14d
        mov qword[rbp - 136], rax
        cmp qword[rbp - 96], 0
        je objtool_LBB2_735
        mov edx, dword[archive+64]
        mov r14, qword[rbp - 96]
        lea esi, [r14 + r14]
        mov rax, qword[rbp - 168]
        mov ecx, eax
        mov qword[rbp - 144], rsi
        imul ecx, esi
        mov r15, qword[rbp - 240]
        mov rdi, r15
        mov esi, r14d
        call ar_store
        mov rax, qword[rbp - 136]
        lea rdi, [r15 + rax]
        sub rdi, r14
        mov edx, dword[archive+64]
        mov esi, r14d
        mov rcx, qword[rbp - 248]
        call ar_store
        mov qword[rbp - 176], r14
        jmp objtool_LBB2_738
objtool_LBB2_735:
        cmp dword[rbp - 128], 8
        jne objtool_LBB2_737
        mov rdi, qword[rbp - 144]
        lea rsi, [objtool_L_str_121]
        push 7
        pop rdx
        call memcpy
objtool_LBB2_737:
        xor eax, eax
        mov qword[rbp - 144], rax
        mov rdi, qword[rbp - 240]
        mov rsi, qword[rbp - 128]
        xor edx, edx
        mov rcx, qword[rbp - 168]
        call ar_store
        xor eax, eax
        mov qword[rbp - 176], rax
objtool_LBB2_738:
        mov rax, qword[rbp - 248]
        add eax, ebx
        add eax, 8
        mov dword[rbp - 260], eax
        mov rcx, qword[rbp - 240]
        mov rax, qword[rbp - 176]
        add rax, rcx
        mov qword[rbp - 256], rax
        mov rax, qword[rbp - 128]
        add rax, rcx
        mov qword[rbp - 304], rax
        add qword[rbp - 136], rcx
        xor eax, eax
        mov qword[rbp - 80], rax
        mov eax, dword[archive+64]
        mov dword[rbp - 240], eax
        mov dword[rbp - 120], 0
        xor r13d, r13d
        xor eax, eax
        mov qword[rbp - 112], rax
objtool_LBB2_739:
        cmp qword[rbp - 168], r13
        je objtool_LBB2_744
        mov rax, qword[rbp - 88]
        mov eax, dword[rax + 8*r13 + 4]
        imul rax, rax, 36
        lea rcx, [archive]
        mov ebx, dword[rax + rcx + 84]
        add ebx, dword[rbp - 192]
        cmp qword[rbp - 96], 0
        je objtool_LBB2_742
        mov r15d, dword[rbp - 80]
        add r15, qword[rbp - 256]
        mov rdi, r15
        mov r12, qword[rbp - 96]
        mov esi, r12d
        mov r14d, dword[rbp - 240]
        mov edx, r14d
        mov rcx, qword[rbp - 112]
        call ar_store
        add r15, qword[rbp - 176]
        mov rdi, r15
        mov esi, r12d
        mov edx, r14d
        jmp objtool_LBB2_743
objtool_LBB2_742:
        mov edi, dword[rbp - 120]
        add rdi, qword[rbp - 304]
        mov rsi, qword[rbp - 128]
        xor edx, edx
objtool_LBB2_743:
        mov ecx, ebx
        call ar_store
        mov rax, qword[rbp - 88]
        mov ebx, dword[rax + 8*r13]
        add rbx, qword[rbp - 48]
        mov rdi, rbx
        call length
        mov r15d, eax
        lea edx, [r15 + 1]
        mov r14, qword[rbp - 112]
        mov edi, r14d
        add rdi, qword[rbp - 136]
        mov rsi, rbx
        call memcpy
        add r14d, r15d
        inc r14d
        mov qword[rbp - 112], r14
        inc r13
        mov eax, dword[rbp - 120]
        add eax, dword[rbp - 128]
        mov dword[rbp - 120], eax
        mov rax, qword[rbp - 80]
        add eax, dword[rbp - 144]
        mov qword[rbp - 80], rax
        jmp objtool_LBB2_739
objtool_LBB2_744:
        mov rax, qword[rbp - 136]
        add rax, qword[rbp - 248]
        mov qword[rbp - 136], rax
        mov rcx, qword[rbp - 288]
        add ecx, dword[rbp - 280]
        sub ecx, dword[archive+44]
        xor eax, eax
objtool_LBB2_745:
        cmp rcx, rax
        je objtool_LBB2_747
        mov rdx, qword[rbp - 136]
        mov byte[rdx + rax], 0
        inc rax
        jmp objtool_LBB2_745
objtool_LBB2_747:
        cmp qword[archive+8], 0
        je objtool_LBB2_754
        mov ebx, dword[rbp - 264]
        mov r14, qword[rbp - 296]
        lea rdi, [r14 + rbx]
        lea rsi, [rbp - 368]
        mov edx, dword[rbp - 260]
        call ar_header
        lea rax, [r14 + rbx]
        add rax, 60
        mov ecx, dword[archive+36]
        mov dword[rax], ecx
        mov ecx, dword[archive+36]
        xor edx, edx
        lea rsi, [archive+84]
        xor edi, edi
objtool_LBB2_749:
        cmp rdi, rcx
        jae objtool_LBB2_751
        mov r8d, edx
        and r8d, -4
        mov r9d, dword[rsi]
        add r9d, dword[rbp - 192]
        mov dword[rax + r8 + 4], r9d
        inc rdi
        add rsi, 36
        add rdx, 4
        jmp objtool_LBB2_749
objtool_LBB2_751:
        shl ecx, 2
        mov r12, qword[rbp - 168]
        mov dword[rax + rcx + 4], r12d
        mov ecx, dword[archive+36]
        lea r15d, [4*rcx + 8]
        add r15, rax
        mov rdi, qword[rbp - 88]
        mov esi, r12d
        mov rdx, qword[rbp - 48]
        call ar_sort
        mov ebx, dword[rbp - 272]
        mov qword[rbp - 80], r15
        add rbx, r15
        add r12, r12
        xor r13d, r13d
objtool_LBB2_752:
        cmp r12, r13
        je objtool_LBB2_754
        mov eax, r13d
        and eax, -2
        mov rdx, qword[rbp - 88]
        mov ecx, dword[rdx + 4*r13 + 4]
        inc ecx
        mov rsi, qword[rbp - 80]
        mov word[rsi + rax], cx
        mov r14d, dword[rdx + 4*r13]
        add r14, qword[rbp - 48]
        mov rdi, r14
        call length
        mov r15d, eax
        inc r15d
        mov rdi, rbx
        mov rsi, r14
        mov rdx, r15
        call memcpy
        add rbx, r15
        add r13, 2
        jmp objtool_LBB2_752
objtool_LBB2_754:
        mov r13, qword[rbp - 56]
        mov rbx, qword[rbp - 104]
        mov r14, qword[rbp - 208]
        mov r15d, dword[rbp - 192]
objtool_LBB2_755:
        mov ecx, 67108864
        sub ecx, r15d
        lea rax, [objtool_L_str_120]
        cmp ecx, ebx
        mov rsi, qword[rbp - 152]
        jb objtool_LBB2_673
        mov eax, r15d
        add r14, rax
        mov rdi, r14
        mov rdx, qword[rbp - 64]
        call memcpy
        add ebx, r15d
        mov dword[used], ebx
        xor eax, eax
        jmp objtool_LBB2_673
objtool_LBB2_757:
        mov rax, qword[new_symbols]
        mov qword[rbp - 104], rax
        mov rax, qword[rbp - 80]
        lea r15d, [4*rax + 4]
        mov r12, qword[archive]
        lea rax, [r12 + 4]
        mov qword[rbp - 120], rax
        mov rax, qword[rbp - 64]
        lea rbx, [4*rax]
        xor r13d, r13d
objtool_LBB2_758:
        cmp rbx, r13
        je objtool_LBB2_760
        mov rax, qword[rbp - 120]
        lea rdi, [rax + r13]
        call ar_word
        mov rcx, qword[rbp - 104]
        mov dword[rcx + 2*r13], r15d
        mov dword[rcx + 2*r13 + 4], eax
        mov edi, r15d
        add rdi, r12
        call length
        add r15d, eax
        inc r15d
        add r13, 4
        jmp objtool_LBB2_758
objtool_LBB2_760:
        mov rdx, qword[archive]
        mov rdi, qword[rbp - 104]
        mov rbx, qword[rbp - 80]
        mov esi, ebx
        mov qword[rbp - 120], rdx
        call ar_sort
        mov rax, qword[rbp - 112]
        lea eax, [rax + 2*rbx]
        mov dword[rbp - 112], eax
        mov rax, qword[rbp - 152]
        add rax, r14
        add rax, 8
        mov qword[rbp - 152], rax
        xor eax, eax
        mov qword[rbp - 80], rax
objtool_LBB2_761:
        mov ebx, dword[rbp - 112]
        mov rax, qword[rbp - 80]
        cmp qword[rbp - 64], rax
        je objtool_LBB2_768
        mov rax, qword[rbp - 152]
        mov rcx, qword[rbp - 80]
        movzx r15d, word[rax + 2*rcx]
        mov rax, qword[rbp - 104]
        mov r13d, dword[rax + 8*rcx]
        add r13, qword[rbp - 120]
        mov rdi, r13
        call length
        test r15d, r15d
        je objtool_LBB2_671
        cmp dword[rbp - 88], r15d
        jb objtool_LBB2_671
        mov r12d, eax
        dec r15d
        imul rax, r15, 36
        lea rcx, [archive]
        mov eax, dword[rax + rcx + 76]
        mov rcx, qword[rbp - 104]
        mov rdx, qword[rbp - 80]
        cmp eax, dword[rcx + 8*rdx + 4]
        jne objtool_LBB2_671
        inc r12d
        mov eax, dword[rbp - 96]
        sub eax, dword[rbp - 112]
        cmp r12d, eax
        ja objtool_LBB2_671
        add rbx, r14
        mov rdi, r13
        mov rsi, rbx
        call same
        test eax, eax
        je objtool_LBB2_671
        add dword[rbp - 112], r12d
        inc qword[rbp - 80]
        jmp objtool_LBB2_761
objtool_LBB2_768:
        mov eax, dword[rbp - 112]
        cmp dword[rbp - 96], eax
        mov r13, qword[rbp - 56]
        je objtool_LBB2_544
        mov ecx, dword[rbp - 112]
        inc ecx
        lea rax, [objtool_L_str_114]
        cmp ecx, dword[rbp - 96]
        jne objtool_LBB2_673
        xor ecx, ecx
        cmp byte[r14 + rbx], 0
        sete cl
        jmp objtool_LBB2_543
objtool_LBB2_771:
        test esi, esi
        lea rax, [objtool_L_str_6]
        lea rdi, [objtool_L_str_5]
        cmove rdi, rax
        call print
        lea rdi, [objtool_L_str_7]
        call print
        test r14d, r14d
        setne al
        and bl, al
        movzx eax, bl
        mov dword[rbp - 180], eax
        jmp objtool_LBB2_347
objtool_LBB2_772:
        lea rdi, [objtool_L_str_8]
        jmp objtool_LBB2_346
objtool_LBB2_773:
        cmp dword[rbp - 48], 263
        lea rax, [objtool_L_str_67]
        lea rcx, [objtool_L_str_66]
        cmovne rcx, rax
objtool_LBB2_774:
        mov esi, dword[rbp - 72]
        jmp objtool_LBB2_321
objtool_LBB2_775:
        mov esi, dword[rbp - 72]
        lea rcx, [objtool_L_str_66]
        jmp objtool_LBB2_321
objtool_LBB2_776:
        lea rax, [objtool_L_str_85]
        mov qword[option_error], rax
        jmp objtool_LBB2_328
objtool_LBB2_777:
        cmp dword[rbp - 48], 6
        lea rax, [objtool_L_str_77]
        lea rcx, [objtool_L_str_78]
        cmove rcx, rax
        jmp objtool_LBB2_774
objtool_LBB2_778:
        xor r13d, r13d
        jmp objtool_LBB2_328
objtool_LBB2_779:
        cmp qword[option_error], 0
        mov esi, dword[rbp - 72]
        jne objtool_LBB2_322
        lea rcx, [objtool_L_str_68]
        jmp objtool_LBB2_321
objtool_LBB2_781:
        lea rcx, [objtool_L_str_88]
        jmp objtool_LBB2_774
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
        lea rsi, [objtool_L_str_73]
        call same
        test eax, eax
        je objtool_LBB7_3
        push 1
        jmp objtool_LBB7_2
objtool_LBB7_3:
        lea rsi, [objtool_L_str_74]
        mov rdi, rbx
        call same
        test eax, eax
        je objtool_LBB7_5
        push 2
        jmp objtool_LBB7_2
objtool_LBB7_5:
        lea rsi, [objtool_L_str_75]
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
        lea rsi, [objtool_L_str_76]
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
        lea rax, [objtool_L_str_96]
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
        lea rsi, [objtool_L_str_97]
        call same
        test eax, eax
        je objtool_LBB10_37
        or r12d, 2
        jmp objtool_LBB10_33
objtool_LBB10_37:
        mov rdi, r13
        lea rsi, [objtool_L_str_98]
        call same
        test eax, eax
        je objtool_LBB10_39
        or r12d, 4
        jmp objtool_LBB10_33
objtool_LBB10_39:
        mov rdi, r13
        lea rsi, [objtool_L_str_99]
        call same
        test eax, eax
        je objtool_LBB10_41
        or dword[rbp - 48], 1
        jmp objtool_LBB10_33
objtool_LBB10_41:
        mov rdi, r13
        lea rsi, [objtool_L_str_100]
        call same
        test eax, eax
        je objtool_LBB10_43
        or dword[rbp - 48], 2
        jmp objtool_LBB10_33
objtool_LBB10_43:
        mov rdi, r13
        lea rsi, [objtool_L_str_101]
        call same
        test eax, eax
        jne objtool_LBB10_33
        mov rdi, r13
        lea rsi, [objtool_L_str_102]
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
        lea rcx, [objtool_L_str_85]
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
        lea rax, [objtool_L_str_86]
        jmp objtool_LBB13_12
objtool_LBB13_11:
        lea rax, [objtool_L_str_87]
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
        je objtool_LBB16_17
        cmp ecx, dword[rule_count]
        jne objtool_LBB16_17
        test byte[elf_rules], 1
        jne objtool_LBB16_17
        cmp qword[symbol_prefix], 0
        jne objtool_LBB16_17
        cmp qword[section_prefix], 0
        jne objtool_LBB16_17
        cmp qword[alloc_prefix], 0
        jne objtool_LBB16_17
        test byte[all], 1
        jne objtool_LBB16_17
        test byte[debug], 1
        jne objtool_LBB16_17
        test byte[unused], 1
        jne objtool_LBB16_17
        test byte[locals], 1
        jne objtool_LBB16_17
        test byte[temporary], 1
        jne objtool_LBB16_17
        cmp dword[dwo], 0
        jne objtool_LBB16_17
        test byte[debug_only], 1
        jne objtool_LBB16_17
        cmp dword[reverse_group], 0
        jne objtool_LBB16_17
        cmp dword[stride], 0
        jne objtool_LBB16_17
        mov ecx, dword[output_format]
        cmp ecx, 1
        je objtool_LBB16_17
        xor eax, eax
        cmp ecx, 3
        setne al
objtool_LBB16_17:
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
        mov eax, dword[reverse_group]
        or eax, dword[stride]
        je objtool_LBB17_7
        lea r14, [objtool_L_str_139]
        cmp byte[debug_only], 0
        jne objtool_LBB17_320
        test byte[editing], 1
        jne objtool_LBB17_320
        cmp dword[dwo], 0
        jne objtool_LBB17_320
objtool_LBB17_7:
        and dword[sec_count], 0
        and dword[shstrings], 0
        and dword[shndx], 0
        and dword[strtab], 0
        and dword[symtab], 0
        and dword[symcount], 0
        and dword[used], 0
        mov r13d, dword[input_size]
        cmp r13, 4
        jae objtool_LBB17_9
        xor eax, eax
        jmp objtool_LBB17_10
objtool_LBB17_9:
        mov rax, qword[source_bytes]
        cmp dword[rax], 1179403647
        sete al
objtool_LBB17_10:
        mov ecx, dword[input_format]
        mov r14, 8589934592
        mov rbx, 12884901888
        cmp ecx, 2
        je objtool_LBB17_23
        cmp ecx, 1
        jne objtool_LBB17_22
        xor eax, eax
        lea rcx, [hdr]
objtool_LBB17_13:
        cmp rax, 64
        je objtool_LBB17_15
        mov byte[rax + rcx], 0
        inc rax
        jmp objtool_LBB17_13
objtool_LBB17_15:
        lea rdi, [hdr]
        lea rsi, [objtool_L_str_154]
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
        je objtool_LBB17_50
        mov dword[symtab], 2
        mov dword[strtab], 3
        mov dword[symcount], 4
        mov rax, qword[sections]
        mov edx, dword[input_size]
        mov rcx, 4294967296
        mov qword[rax + 64], rcx
        mov qword[rax + 72], 3
        xorps xmm0, xmm0
        movups dqword[rax + 80], xmm0
        mov qword[rbp - 88], rdx
        mov qword[rax + 96], rdx
        and qword[rax + 104], 0
        push 1
        pop rcx
        mov qword[rax + 112], rcx
        and qword[rax + 120], 0
        mov qword[rax + 128], r14
        movups dqword[rax + 136], xmm0
        and qword[rax + 152], 0
        mov qword[rax + 160], 96
        mov rdx, 4294967299
        mov qword[rax + 168], rdx
        mov qword[rax + 176], 8
        mov qword[rax + 184], 24
        mov qword[rax + 256], rbx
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
        lea rcx, [objtool_L_str_155]
        mov qword[rax + 8], rcx
        lea rcx, [objtool_L_str_156]
        mov qword[rax + 16], rcx
        lea rcx, [objtool_L_str_157]
        mov qword[rax + 24], rcx
        lea rcx, [objtool_L_str_158]
        mov qword[rax + 32], rcx
        mov rax, qword[source_bytes]
        mov rcx, qword[payload]
        mov qword[rcx + 8], rax
        lea rax, [resource_sym]
        mov qword[rbp - 80], rcx
        mov qword[rcx + 16], rax
        lea rax, [objtool_L_str_159]
        mov qword[resource_name], rax
        xor r12d, r12d
        push 95
        pop r14
objtool_LBB17_17:
        cmp r12, 3
        je objtool_LBB17_214
        imul rbx, r12, 4120
        lea r15, [resource_keys]
        lea rdi, [r15 + rbx]
        mov qword[rbp - 56], rdi
        lea rsi, [objtool_L_str_160]
        push 8
        pop rdx
        call memcpy
        add rbx, r15
        add rbx, 8
        mov rax, qword[rbp - 48]
objtool_LBB17_19:
        mov cl, byte[rax]
        test cl, cl
        je objtool_LBB17_21
        lea edx, [rcx - 48]
        movzx esi, cl
        and cl, -33
        add cl, -65
        cmp cl, 26
        mov ecx, r14d
        cmovb ecx, esi
        cmp dl, 10
        cmovb ecx, esi
        mov byte[rbx], cl
        inc rbx
        inc rax
        jmp objtool_LBB17_19
objtool_LBB17_21:
        cmp r12, 1
        lea r15, [objtool_L_str_163]
        lea rax, [objtool_L_str_162]
        cmove r15, rax
        test r12, r12
        lea rax, [objtool_L_str_161]
        cmove r15, rax
        mov r13, qword[rbp - 88]
        cmove r13, r12
        mov rdi, r15
        call length
        lea edx, [rax + 1]
        mov rdi, rbx
        mov rsi, r15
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
        jmp objtool_LBB17_17
objtool_LBB17_22:
        test ecx, ecx
        sete cl
        and cl, al
        cmp cl, 1
        jne objtool_LBB17_39
objtool_LBB17_23:
        lea r14, [objtool_L_str_141]
        cmp r13d, 64
        jb objtool_LBB17_320
        mov r15, qword[source_bytes]
        lea rbx, [hdr]
        push 64
        pop rdx
        mov rdi, rbx
        mov rsi, r15
        call memcpy
        lea rsi, [objtool_L_str_154]
        mov rdi, rbx
        call starts
        test eax, eax
        je objtool_LBB17_320
        cmp word[hdr+18], 62
        jne objtool_LBB17_320
        cmp dword[hdr+20], 1
        jne objtool_LBB17_320
        cmp word[hdr+52], 64
        jne objtool_LBB17_320
        cmp word[hdr+58], 64
        jne objtool_LBB17_320
        movzx r14d, word[hdr+60]
        cmp r14w, -257
        ja objtool_LBB17_38
        mov rbx, qword[hdr+40]
        cmp rbx, 64
        jb objtool_LBB17_38
        mov eax, ebx
        and eax, 7
        jne objtool_LBB17_38
        sub r13, rbx
        jb objtool_LBB17_38
        cmp r13, 64
        jb objtool_LBB17_38
        movzx r12d, word[hdr+16]
        cmp r12w, 1
        je objtool_LBB17_37
        call dump_only
        test eax, eax
        sete al
        cmp dword[output_format], 1
        setne cl
        add r12d, -4
        cmp r12w, -2
        jb objtool_LBB17_38
        and al, cl
        jne objtool_LBB17_38
objtool_LBB17_37:
        add r15, rbx
        lea rbx, [rbp - 320]
        push 64
        pop rdx
        mov rdi, rbx
        mov rsi, r15
        call memcpy
        cmp dword[rbx + 4], 0
        je objtool_LBB17_58
objtool_LBB17_38:
        lea r14, [objtool_L_str_141]
        jmp objtool_LBB17_320
objtool_LBB17_39:
        xor ebx, ebx
        mov r12d, 0
        cmp r13d, 64
        jb objtool_LBB17_41
        mov rax, qword[source_bytes]
        cmp word[rax], 23117
        sete r12b
objtool_LBB17_41:
        call big_object
        mov r15d, eax
        test r12b, r12b
        je objtool_LBB17_46
        mov rax, qword[source_bytes]
        mov ebx, dword[rax + 60]
        lea r14, [objtool_L_str_142]
        cmp r13d, ebx
        jb objtool_LBB17_320
        mov rcx, r13
        sub rcx, rbx
        cmp rcx, 24
        jb objtool_LBB17_320
        cmp dword[rax + rbx], 17744
        jne objtool_LBB17_320
        add ebx, 4
objtool_LBB17_46:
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
        lea r14, [objtool_L_str_142]
        cmp r13d, ebx
        jb objtool_LBB17_320
        mov r9d, ebx
        mov rcx, r13
        sub rcx, r9
        cmp rcx, rax
        jb objtool_LBB17_320
        mov rcx, qword[source_bytes]
        lea r14, [rcx + r9]
        add rcx, r9
        add rcx, 6
        test r15d, r15d
        cmove rcx, r14
        movzx ebx, word[rcx]
        je objtool_LBB17_51
        mov r10d, dword[r14 + 44]
        xor ecx, ecx
        jmp objtool_LBB17_52
objtool_LBB17_50:
        lea r14, [objtool_L_str_140]
        jmp objtool_LBB17_320
objtool_LBB17_51:
        movzx r10d, word[r14 + 2]
        movzx ecx, word[r14 + 16]
objtool_LBB17_52:
        cmp bx, -31132
        setne dl
        cmp bx, 332
        setne sil
        test dl, sil
        jne objtool_LBB17_74
        test r10d, r10d
        je objtool_LBB17_74
        test r15d, r15d
        je objtool_LBB17_60
        xor edx, edx
        lea rsi, [coff_read.uuid]
objtool_LBB17_56:
        cmp rdx, 16
        je objtool_LBB17_70
        mov dil, byte[r14 + rdx + 12]
        lea r8, [rdx + 1]
        cmp dil, byte[rdx + rsi]
        mov rdx, r8
        je objtool_LBB17_56
        jmp objtool_LBB17_74
objtool_LBB17_58:
        movzx eax, r14w
        mov dword[sec_count], eax
        mov rcx, qword[rbp - 288]
        test eax, eax
        je objtool_LBB17_75
        test rcx, rcx
        jne objtool_LBB17_38
        jmp objtool_LBB17_77
objtool_LBB17_60:
        cmp r10d, 65280
        setb dl
        or dl, r12b
        cmp dl, 1
        jne objtool_LBB17_74
objtool_LBB17_61:
        add r9d, eax
        add r9d, ecx
        cmp r13d, r9d
        jb objtool_LBB17_74
        mov eax, r10d
        imul rax, rax, 40
        sub r13, r9
        cmp r13, rax
        jb objtool_LBB17_74
        test r12b, r12b
        je objtool_LBB17_66
        cmp ecx, 2
        jb objtool_LBB17_74
        xor eax, eax
        cmp bx, -31132
        sete al
        movzx ecx, word[r14 + 20]
        shl eax, 8
        add eax, 267
        cmp eax, ecx
        jne objtool_LBB17_74
objtool_LBB17_66:
        mov qword[rbp - 120], r9
        mov qword[rbp - 96], r10
        lea r13d, [r10 + 1]
        mov dword[original_count], r13d
        imul edi, r13d, 101
        call section_workspace
        test eax, eax
        je objtool_LBB17_74
        mov eax, r13d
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
        mov r8, qword[rbp - 120]
        mov rsi, qword[rbp - 96]
objtool_LBB17_68:
        cmp rax, rdx
        je objtool_LBB17_97
        mov byte[rcx + rdx], 0
        inc rdx
        jmp objtool_LBB17_68
objtool_LBB17_70:
        cmp dword[r14 + 28], 0
        jne objtool_LBB17_74
        cmp dword[r14 + 32], 0
        jne objtool_LBB17_74
        cmp dword[r14 + 36], 0
        jne objtool_LBB17_74
        cmp dword[r14 + 40], 0
        je objtool_LBB17_61
objtool_LBB17_74:
        lea r14, [objtool_L_str_142]
        jmp objtool_LBB17_320
objtool_LBB17_75:
        lea rax, [rcx - 1048577]
        cmp rax, -983297
        jb objtool_LBB17_38
        mov dword[sec_count], ecx
        mov eax, ecx
objtool_LBB17_77:
        movzx ecx, word[hdr+62]
        mov dword[shstrings], ecx
        cmp ecx, 65535
        je objtool_LBB17_80
        cmp cx, -257
        ja objtool_LBB17_38
        cmp dword[rbp - 280], 0
        je objtool_LBB17_82
        jmp objtool_LBB17_38
objtool_LBB17_80:
        mov ecx, dword[rbp - 280]
        cmp ecx, 65280
        jb objtool_LBB17_38
        mov dword[shstrings], ecx
objtool_LBB17_82:
        cmp ecx, eax
        jae objtool_LBB17_38
        cmp eax, 2
        jb objtool_LBB17_38
        test ecx, ecx
        je objtool_LBB17_38
        mov eax, eax
        shl rax, 6
        cmp r13, rax
        jb objtool_LBB17_38
        call section_tables
        test eax, eax
        je objtool_LBB17_38
        mov r14, qword[sections]
        mov rbx, qword[source_bytes]
        mov rsi, qword[hdr+40]
        add rsi, rbx
        mov r13d, dword[sec_count]
        mov edx, r13d
        shl edx, 6
        mov rdi, r14
        call memcpy
        mov eax, dword[input_size]
        mov rcx, qword[payload]
        mov qword[rbp - 80], rcx
        mov qword[rbp - 64], r14
        lea rcx, [r14 + 112]
        push 1
        pop rdx
objtool_LBB17_88:
        cmp rdx, r13
        jae objtool_LBB17_139
        cmp dword[rcx - 8], r13d
        jae objtool_LBB17_38
        mov rsi, qword[rcx]
        lea rdi, [rsi - 1]
        test rsi, rdi
        jne objtool_LBB17_38
        cmp dword[rcx - 44], 8
        jne objtool_LBB17_93
        xor esi, esi
        jmp objtool_LBB17_96
objtool_LBB17_93:
        mov rsi, qword[rcx - 24]
        mov rdi, rax
        sub rdi, rsi
        jb objtool_LBB17_38
        cmp rdi, qword[rcx - 16]
        jb objtool_LBB17_38
        add rsi, rbx
objtool_LBB17_96:
        mov rdi, qword[rbp - 80]
        mov qword[rdi + 8*rdx], rsi
        inc rdx
        add rcx, 64
        jmp objtool_LBB17_88
objtool_LBB17_97:
        movzx eax, r12b
        inc eax
        lea rcx, [r14 + 48]
        add r14, 8
        test r15d, r15d
        xorps xmm0, xmm0
        movups dqword[hdr], xmm0
        mov word[hdr+16], ax
        mov word[hdr+18], bx
        movups dqword[hdr+20], xmm0
        movups dqword[hdr+36], xmm0
        movups dqword[hdr+48], xmm0
        cmovne r14, rcx
        mov eax, dword[r14]
        mov edx, dword[r14 + 4]
        mov ecx, dword[coff_width]
        imul rdx, rcx
        add rdx, rax
        mov qword[rbp - 144], rdx
        imul eax, esi, 40
        add eax, r8d
        mov dword[rbp - 160], eax
        xor r15d, r15d
        push 1
        pop r11
        lea r14, [objtool_L_str_142]
objtool_LBB17_98:
        cmp r11d, esi
        ja objtool_LBB17_187
        mov rax, qword[source_bytes]
        mov qword[rbp - 48], rax
        add r8, rax
        imul ebx, r11d, 40
        add ebx, -40
        mov edx, dword[rbx + r8 + 16]
        mov ecx, dword[rbx + r8 + 20]
        mov edi, dword[rbx + r8 + 36]
        test rcx, rcx
        je objtool_LBB17_104
        mov eax, dword[input_size]
        cmp eax, ecx
        jb objtool_LBB17_320
        sub rax, rcx
        cmp rax, rdx
        jb objtool_LBB17_320
        test edx, edx
        je objtool_LBB17_104
        cmp ecx, dword[rbp - 160]
        jb objtool_LBB17_320
objtool_LBB17_104:
        test edx, edx
        je objtool_LBB17_106
        mov eax, edi
        and eax, 128
        or eax, ecx
        je objtool_LBB17_320
objtool_LBB17_106:
        add rbx, r8
        test r12b, r12b
        mov dword[rbp - 56], edi
        mov qword[rbp - 128], rcx
        mov qword[rbp - 152], r8
        je objtool_LBB17_108
        mov eax, dword[rbx + 8]
        cmp eax, edx
        mov ecx, edx
        cmovb ecx, eax
        test eax, eax
        cmove ecx, edx
        mov eax, ecx
        mov qword[rbp - 112], rax
        jmp objtool_LBB17_109
objtool_LBB17_108:
        mov qword[rbp - 112], rdx
objtool_LBB17_109:
        mov r15d, r15d
        mov qword[rbp - 88], r15
        mov rax, qword[coff_names]
        mov qword[rbp - 80], rax
        mov dword[rbp - 72], r11d
        mov r14d, r11d
        lea r15, [r14 + 8*r14]
        lea r13, [rax + r15]
        mov rdi, r13
        mov rsi, rbx
        push 8
        pop rdx
        call memcpy
        mov rax, qword[rbp - 80]
        mov byte[rax + r15 + 8], 0
        mov r15, r14
        mov rax, qword[names]
        mov qword[rax + 8*r14], r13
        mov qword[rbp - 80], rbx
        cmp byte[rbx], 47
        lea r14, [objtool_L_str_142]
        jne objtool_LBB17_122
        mov r10, qword[rbp - 152]
        add r10, qword[rbp - 88]
        xor ecx, ecx
        push 1
        pop rdx
        mov r8, qword[rbp - 144]
objtool_LBB17_111:
        cmp rdx, 8
        je objtool_LBB17_115
        movzx esi, byte[r10 + rdx]
        test esi, esi
        je objtool_LBB17_115
        lea edi, [rsi - 58]
        cmp dil, -10
        jb objtool_LBB17_320
        imul ecx, ecx, 10
        add ecx, esi
        add ecx, -48
        inc rdx
        jmp objtool_LBB17_111
objtool_LBB17_115:
        mov edx, dword[input_size]
        sub rdx, r8
        jb objtool_LBB17_320
        cmp rdx, 4
        jb objtool_LBB17_320
        cmp ecx, 4
        jb objtool_LBB17_320
        mov rsi, qword[rbp - 48]
        mov esi, dword[rsi + r8]
        cmp ecx, esi
        jae objtool_LBB17_320
        cmp rdx, rsi
        jb objtool_LBB17_320
        mov rdx, qword[rbp - 48]
        lea r13, [rdx + r8]
        cmp byte[r13 + rsi - 1], 0
        jne objtool_LBB17_320
        mov ecx, ecx
        add r13, rcx
        mov qword[rax + 8*r15], r13
objtool_LBB17_122:
        mov rcx, qword[coff_original]
        mov qword[rcx + 8*r15], r13
        cmp qword[alloc_prefix], 0
        mov qword[rbp - 64], r15
        je objtool_LBB17_129
        cmp dword[output_format], 1
        je objtool_LBB17_129
        mov r13, qword[rax + 8*r15]
        mov rdi, r13
        lea rsi, [objtool_L_str_166]
        call starts
        mov bl, 1
        test eax, eax
        jne objtool_LBB17_126
        mov rdi, r13
        lea rsi, [objtool_L_str_167]
        call starts
        test eax, eax
        je objtool_LBB17_136
objtool_LBB17_126:
        mov r15, qword[rbp - 88]
objtool_LBB17_127:
        mov eax, dword[rbp - 56]
        test al, -96
        mov r8, qword[rbp - 120]
        je objtool_LBB17_131
        mov rax, qword[rbp - 64]
        shl rax, 6
        add rax, qword[sections]
        mov rbx, qword[rbp - 128]
        test rbx, rbx
        push 1
        pop rdx
        push 8
        pop rcx
        cmove edx, ecx
        mov r11d, dword[rbp - 72]
        mov r13, qword[rbp - 112]
        jmp objtool_LBB17_133
objtool_LBB17_129:
        mov rax, r15
        shl rax, 6
        add rax, qword[sections]
        mov rbx, qword[rbp - 128]
        test rbx, rbx
        push 1
        pop rdx
        push 8
        pop rcx
        cmove edx, ecx
        mov ecx, dword[rbp - 56]
        test cl, 96
        mov r8, qword[rbp - 120]
        je objtool_LBB17_135
        mov esi, 0
        and ecx, 2560
        mov r15, qword[rbp - 88]
        mov r11d, dword[rbp - 72]
        mov r13, qword[rbp - 112]
        je objtool_LBB17_133
        jmp objtool_LBB17_134
objtool_LBB17_131:
        test al, 64
        sete cl
        or cl, bl
        mov rax, qword[rbp - 64]
        shl rax, 6
        add rax, qword[sections]
        mov rbx, qword[rbp - 128]
        test rbx, rbx
        push 1
        pop rdx
        push 8
        pop rsi
        cmove edx, esi
        test cl, cl
        mov r11d, dword[rbp - 72]
        mov r13, qword[rbp - 112]
        je objtool_LBB17_133
        xor esi, esi
        jmp objtool_LBB17_134
objtool_LBB17_133:
        push 2
        pop rsi
objtool_LBB17_134:
        mov r9d, dword[rbp - 56]
        shr r9d, 20
        and r9d, 15
        mov ecx, r9d
        push 1
        pop r10
        sub ecx, r10d
        mov edi, r10d
        shl edi, cl
        cmp r9d, r10d
        cmovb edi, r10d
        mov rcx, qword[rbp - 80]
        mov ecx, dword[rcx + 12]
        and dword[rax], 0
        mov dword[rax + 4], edx
        mov qword[rax + 8], rsi
        mov qword[rax + 16], rcx
        mov ecx, r13d
        and qword[rax + 24], 0
        mov qword[rax + 32], rcx
        and qword[rax + 40], 0
        mov qword[rax + 48], rdi
        and qword[rax + 56], 0
        mov rcx, qword[rbp - 48]
        add rcx, rbx
        mov rax, qword[payload]
        mov qword[rbp - 80], rax
        mov rdx, qword[rbp - 64]
        mov qword[rax + 8*rdx], rcx
        inc r11d
        add r15d, 40
        mov rsi, qword[rbp - 96]
        jmp objtool_LBB17_98
objtool_LBB17_135:
        xor esi, esi
        mov r15, qword[rbp - 88]
        mov r11d, dword[rbp - 72]
        mov r13, qword[rbp - 112]
        jmp objtool_LBB17_134
objtool_LBB17_136:
        mov rdi, r13
        lea rsi, [objtool_L_str_168]
        call starts
        test eax, eax
        mov r15, qword[rbp - 88]
        jne objtool_LBB17_127
        mov rdi, r13
        lea rsi, [objtool_L_str_169]
        call starts
        test eax, eax
        jne objtool_LBB17_127
        mov rdi, r13
        lea rsi, [objtool_L_str_170]
        call starts
        test eax, eax
        setne bl
        jmp objtool_LBB17_127
objtool_LBB17_139:
        mov r12d, dword[shstrings]
        mov edi, r12d
        call strings
        test eax, eax
        je objtool_LBB17_38
        mov edx, dword[symtab]
        mov esi, dword[shndx]
        mov rax, r12
        shl rax, 6
        mov rcx, qword[rbp - 64]
        add rax, rcx
        add rax, 32
        mov qword[rbp - 48], rax
        mov rax, qword[names]
        mov qword[rbp - 88], rax
        movzx eax, word[hdr+16]
        mov word[rbp - 56], ax
        mov eax, dword[output_format]
        mov dword[rbp - 128], eax
        lea rbx, [rcx + 120]
        push 1
        pop r15
        mov dword[rbp - 112], esi
        mov dword[rbp - 72], esi
        mov dword[rbp - 120], edx
        mov dword[rbp - 96], edx
objtool_LBB17_141:
        cmp r15, r13
        jae objtool_LBB17_188
        mov edi, dword[rbx - 56]
        mov rax, qword[rbp - 48]
        cmp qword[rax], rdi
        jbe objtool_LBB17_38
        mov rax, qword[rbp - 80]
        add rdi, qword[rax + 8*r12]
        mov rax, qword[rbp - 88]
        mov qword[rax + 8*r15], rdi
        cmp word[rbp - 56], 1
        jne objtool_LBB17_186
        mov ecx, dword[rbx - 52]
        cmp ecx, 18
        jne objtool_LBB17_151
        cmp dword[rbp - 72], 0
        jne objtool_LBB17_38
        cmp qword[rbx - 48], 0
        jne objtool_LBB17_38
        cmp dword[rbx - 12], 0
        jne objtool_LBB17_38
        cmp qword[rbx], 4
        jne objtool_LBB17_38
        test byte[rbx - 32], 3
        jne objtool_LBB17_38
        mov dword[shndx], r15d
        mov eax, r15d
        mov dword[rbp - 112], r15d
        mov dword[rbp - 72], r15d
        jmp objtool_LBB17_186
objtool_LBB17_151:
        cmp dword[rbp - 128], 1
        jne objtool_LBB17_153
        cmp ecx, 2
        jne objtool_LBB17_186
objtool_LBB17_153:
        mov r14, qword[rbx - 48]
        test r14b, 16
        je objtool_LBB17_156
        mov rsi, qword[rbx]
        test rsi, rsi
        je objtool_LBB17_38
        mov rax, qword[rbx - 24]
        xor edx, edx
        div rsi
        test rdx, rdx
        jne objtool_LBB17_38
objtool_LBB17_156:
        cmp ecx, 17
        ja objtool_LBB17_167
        mov eax, 131464
        bt eax, ecx
        jb objtool_LBB17_186
        mov eax, 114688
        bt eax, ecx
        jae objtool_LBB17_161
        test byte[rbx - 24], 7
        jne objtool_LBB17_38
        test qword[rbx], -9
        je objtool_LBB17_186
        jmp objtool_LBB17_38
objtool_LBB17_161:
        cmp ecx, 4
        jne objtool_LBB17_167
        mov eax, dword[rbx - 12]
        test eax, eax
        je objtool_LBB17_38
        cmp eax, r13d
        jae objtool_LBB17_38
        cmp qword[rbx], 24
        jne objtool_LBB17_38
        mov rax, qword[rbx - 24]
        xor edx, edx
        push 24
        pop rcx
        div rcx
        test rdx, rdx
        jne objtool_LBB17_38
        test byte[rbx - 32], 7
        je objtool_LBB17_186
        jmp objtool_LBB17_38
objtool_LBB17_167:
        cmp ecx, 1
        je objtool_LBB17_186
        cmp ecx, 1879048193
        je objtool_LBB17_179
        cmp ecx, 1879002115
        je objtool_LBB17_183
        cmp ecx, 2
        jne objtool_LBB17_38
        cmp dword[rbp - 96], 0
        jne objtool_LBB17_38
        mov r14d, dword[rbx - 16]
        mov edi, r14d
        call strings
        test eax, eax
        je objtool_LBB17_38
        mov rax, qword[rbx - 24]
        test rax, rax
        je objtool_LBB17_38
        xor edx, edx
        push 24
        pop rcx
        div rcx
        test rdx, rdx
        jne objtool_LBB17_38
        cmp qword[rbx], 24
        jne objtool_LBB17_38
        mov ecx, dword[rbx - 12]
        cmp rax, rcx
        jb objtool_LBB17_38
        test byte[rbx - 32], 7
        jne objtool_LBB17_38
        mov dword[symtab], r15d
        mov dword[symcount], eax
        mov dword[strtab], r14d
        mov eax, r15d
        mov dword[rbp - 120], r15d
        mov dword[rbp - 96], r15d
        jmp objtool_LBB17_186
objtool_LBB17_179:
        lea rsi, [objtool_L_str_164]
        call ends
        test eax, eax
        je objtool_LBB17_38
        cmp dword[rbx - 16], 0
        jne objtool_LBB17_38
        test r14b, 5
        jne objtool_LBB17_38
        cmp dword[rbx - 12], 0
        je objtool_LBB17_186
        jmp objtool_LBB17_38
objtool_LBB17_183:
        lea rsi, [objtool_L_str_165]
        call ends
        test eax, eax
        je objtool_LBB17_38
        cmp dword[rbx - 12], 0
        jne objtool_LBB17_38
        and r14d, 7
        or r14, qword[rbx]
        jne objtool_LBB17_38
objtool_LBB17_186:
        inc r15
        add rbx, 64
        jmp objtool_LBB17_141
objtool_LBB17_187:
        mov dl, 1
        cmp byte[elf_rules], 0
        jne objtool_LBB17_216
        jmp objtool_LBB17_218
objtool_LBB17_188:
        cmp word[rbp - 56], 1
        jne objtool_LBB17_214
        cmp word[hdr+56], 0
        jne objtool_LBB17_38
        cmp qword[hdr+32], 0
        jne objtool_LBB17_38
        mov eax, dword[rbp - 120]
        mov qword[rbp - 56], rax
        cmp dword[rbp - 112], 0
        je objtool_LBB17_195
        cmp dword[rbp - 120], 0
        je objtool_LBB17_38
        mov eax, dword[rbp - 112]
        mov rdx, rax
        shl rdx, 6
        mov rcx, qword[rbp - 64]
        mov esi, dword[rbp - 120]
        cmp dword[rcx + rdx + 40], esi
        jne objtool_LBB17_38
        mov ecx, dword[symcount]
        mov rsi, rcx
        shl rsi, 2
        mov rdi, qword[rbp - 64]
        cmp qword[rdi + rdx + 32], rsi
        jne objtool_LBB17_38
        jmp objtool_LBB17_197
objtool_LBB17_195:
        cmp dword[rbp - 120], 0
        je objtool_LBB17_212
        mov ecx, dword[symcount]
        xor eax, eax
objtool_LBB17_197:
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
objtool_LBB17_198:
        xor r12d, r12d
        cmp ecx, r8d
        je objtool_LBB17_213
        cmp dword[rbp - 112], 0
        je objtool_LBB17_201
        mov r9, qword[rbp - 80]
        mov r9, qword[r9 + 8*rax]
        mov r10d, edi
        mov r12d, dword[r9 + r10]
objtool_LBB17_201:
        mov r9d, r8d
        imul r9, r9, 24
        lea r10, [rdx + r9]
        mov r10d, dword[r10]
        cmp qword[rsi], r10
        jbe objtool_LBB17_38
        movzx r9d, word[rdx + r9 + 6]
        test r8d, r8d
        jne objtool_LBB17_204
        test r9w, r9w
        jne objtool_LBB17_38
objtool_LBB17_204:
        cmp r9d, 65535
        je objtool_LBB17_209
        test r12d, r12d
        jne objtool_LBB17_38
        lea r10d, [r9 + 13]
        cmp r10w, -3
        ja objtool_LBB17_211
        cmp r9w, -257
        ja objtool_LBB17_38
        cmp r13d, r9d
        ja objtool_LBB17_211
        jmp objtool_LBB17_38
objtool_LBB17_209:
        cmp r12d, 65280
        jb objtool_LBB17_38
        cmp r12d, r13d
        jae objtool_LBB17_38
objtool_LBB17_211:
        inc r8d
        add edi, 4
        jmp objtool_LBB17_198
objtool_LBB17_212:
        mov r12b, 1
objtool_LBB17_213:
        cmp dword[rbp - 128], 1
        jne objtool_LBB17_610
objtool_LBB17_214:
        cmp byte[elf_rules], 0
        je objtool_LBB17_217
        mov eax, dword[output_format]
        or eax, 2
        cmp eax, 3
        jne objtool_LBB17_217
objtool_LBB17_216:
        lea r14, [objtool_L_str_143]
        jmp objtool_LBB17_320
objtool_LBB17_217:
        xor edx, edx
objtool_LBB17_218:
        mov ecx, dword[dwo]
        test ecx, ecx
        je objtool_LBB17_222
        cmp dword[input_format], 1
        sete al
        or al, dl
        lea r14, [objtool_L_str_144]
        jne objtool_LBB17_320
        mov eax, dword[output_format]
        cmp eax, 1
        je objtool_LBB17_320
        cmp eax, 3
        je objtool_LBB17_320
objtool_LBB17_222:
        cmp byte[debug_only], 1
        jne objtool_LBB17_225
        lea r14, [objtool_L_str_145]
        test dl, dl
        jne objtool_LBB17_320
        mov eax, dword[output_format]
        or eax, 2
        cmp eax, 3
        je objtool_LBB17_320
        jmp objtool_LBB17_226
objtool_LBB17_225:
        test dl, dl
        jne objtool_LBB17_227
objtool_LBB17_226:
        mov eax, dword[sec_count]
        mov dword[original_count], eax
objtool_LBB17_227:
        mov dword[rbp - 48], edx
        mov dword[rbp - 88], ecx
        mov al, byte[only]
        mov byte[rbp - 64], al
        cmp al, 1
        jne objtool_LBB17_233
        mov r14d, dword[original_count]
        mov r12, qword[names]
        push 1
        pop r13
        push 1
        pop rbx
objtool_LBB17_229:
        cmp r13, r14
        jae objtool_LBB17_233
        mov r15, qword[r12 + 8*r13]
        xor edi, edi
        mov rsi, r15
        call find_rule
        test rax, rax
        je objtool_LBB17_232
        mov edi, ebx
        mov rsi, r15
        call find_rule
        test rax, rax
        jne objtool_LBB17_276
objtool_LBB17_232:
        inc r13
        jmp objtool_LBB17_229
objtool_LBB17_233:
        mov al, byte[editing]
        test al, al
        jne objtool_LBB17_239
        cmp dword[dumps], 0
        jne objtool_LBB17_239
objtool_LBB17_235:
        call dump_only
        test eax, eax
        je objtool_LBB17_269
        cmp dword[input_format], 1
        je objtool_LBB17_269
        mov eax, dword[input_size]
        mov dword[used], eax
objtool_LBB17_238:
        xor r14d, r14d
        jmp objtool_LBB17_320
objtool_LBB17_239:
        mov ecx, dword[output_format]
        cmp ecx, 3
        sete dl
        or dl, byte[rbp - 48]
        cmp ecx, 1
        sete cl
        lea r14, [objtool_L_str_147]
        test dl, dl
        jne objtool_LBB17_320
        and al, cl
        jne objtool_LBB17_320
        mov r8d, dword[rule_count]
        mov r11d, dword[sec_count]
        mov eax, dword[original_count]
        mov qword[rbp - 56], rax
        mov r12, qword[names]
        mov r15, qword[sections]
        mov r9, qword[updated]
        mov rax, qword[prior_size]
        mov qword[rbp - 160], rax
        mov rax, qword[source_bytes]
        mov qword[rbp - 184], rax
        xor r10d, r10d
        test r8d, r8d
        cmovle r8d, r10d
        lea rbx, [rules]
        mov qword[rbp - 152], r8
        mov qword[rbp - 120], r15
        mov qword[rbp - 144], r9
objtool_LBB17_242:
        cmp r10, r8
        je objtool_LBB17_235
        imul r14, r10, 48
        mov r13d, dword[r14 + rbx]
        cmp r13d, 12
        jl objtool_LBB17_266
        jne objtool_LBB17_247
        cmp r11d, 1048576
        je objtool_LBB17_322
        mov r13d, r11d
        lea eax, [r11 + 1]
        mov dword[sec_count], eax
        mov rcx, qword[r14 + rbx + 8]
        mov qword[r12 + 8*r13], rcx
        mov rcx, r13
        shl rcx, 6
        xor edx, edx
        cmp byte[r14 + rbx + 46], 0
        setne dl
        lea rdx, [rdx + 2*rdx + 1]
        mov rsi, 4294967296
        mov qword[r15 + rcx], rsi
        xorps xmm0, xmm0
        movups dqword[r15 + rcx + 8], xmm0
        movups dqword[r15 + rcx + 24], xmm0
        and qword[r15 + rcx + 40], 0
        mov qword[r15 + rcx + 48], rdx
        and qword[r15 + rcx + 56], 0
        mov r11d, eax
        jmp objtool_LBB17_263
objtool_LBB17_247:
        mov qword[rbp - 112], r11
        mov qword[rbp - 72], r10
        mov qword[rbp - 128], r14
        add r14, rbx
        add r14, 8
        xor ebx, ebx
        push 1
        pop r15
objtool_LBB17_248:
        cmp r15, qword[rbp - 56]
        jae objtool_LBB17_253
        mov rdi, qword[r12 + 8*r15]
        mov rsi, qword[r14]
        call same
        test eax, eax
        je objtool_LBB17_252
        test ebx, ebx
        jne objtool_LBB17_277
        mov ebx, r15d
objtool_LBB17_252:
        inc r15
        jmp objtool_LBB17_248
objtool_LBB17_253:
        test ebx, ebx
        je objtool_LBB17_331
        mov eax, ebx
        mov qword[rbp - 96], rax
        mov rsi, rax
        shl rsi, 6
        mov r15, qword[rbp - 120]
        mov eax, dword[r15 + rsi + 4]
        cmp eax, 1
        je objtool_LBB17_257
        cmp eax, 1879048193
        je objtool_LBB17_257
        cmp eax, 7
        jne objtool_LBB17_346
objtool_LBB17_257:
        cmp r13d, 14
        lea rbx, [rules]
        jne objtool_LBB17_261
        mov r9, qword[rbp - 144]
        mov rdx, qword[rbp - 96]
        cmp byte[r9 + rdx], 0
        mov rax, qword[rbp - 160]
        lea rax, [rax + 8*rdx]
        lea rcx, [r15 + rsi + 32]
        cmovne rcx, rax
        mov eax, dword[rcx]
        mov rcx, qword[rbp - 128]
        mov dword[rcx + rbx + 40], eax
        test eax, eax
        mov r8, qword[rbp - 152]
        mov r10, qword[rbp - 72]
        je objtool_LBB17_335
        cmp byte[r9 + rdx], 0
        je objtool_LBB17_267
        mov rax, qword[r15 + rsi + 24]
        add rax, qword[rbp - 184]
        jmp objtool_LBB17_268
objtool_LBB17_261:
        mov qword[rbp - 216], rsi
        mov rdi, qword[r14]
        call selected
        test eax, eax
        mov r13, qword[rbp - 96]
        je objtool_LBB17_334
        mov r9, qword[rbp - 144]
        mov byte[r9 + r13], 1
        mov rax, qword[rbp - 216]
        mov rax, qword[r15 + rax + 32]
        mov rcx, qword[rbp - 160]
        mov qword[rcx + 8*r13], rax
        mov r8, qword[rbp - 152]
        mov r10, qword[rbp - 72]
        mov r11, qword[rbp - 112]
        mov r14, qword[rbp - 128]
objtool_LBB17_263:
        mov rsi, r13
        shl rsi, 6
        mov rdi, qword[r15 + rsi + 56]
        mov ecx, dword[r14 + rbx + 40]
        test rdi, rdi
        je objtool_LBB17_265
        mov rax, rcx
        xor edx, edx
        div rdi
        test rdx, rdx
        jne objtool_LBB17_323
objtool_LBB17_265:
        mov qword[r15 + rsi + 32], rcx
        mov rax, qword[r14 + rbx + 32]
        mov rcx, qword[rbp - 80]
        mov qword[rcx + 8*r13], rax
objtool_LBB17_266:
        inc r10
        jmp objtool_LBB17_242
objtool_LBB17_267:
        mov rax, qword[rbp - 80]
        mov rax, qword[rax + 8*rdx]
objtool_LBB17_268:
        mov r11, qword[rbp - 112]
        mov qword[rcx + rbx + 32], rax
        jmp objtool_LBB17_266
objtool_LBB17_269:
        mov eax, dword[output_format]
        cmp eax, 1
        jne objtool_LBB17_278
        mov eax, dword[stride]
        cmp eax, 1
        adc eax, 0
        mov qword[rbp - 56], rax
        mov rax, qword[new_symbols]
        mov qword[rbp - 88], rax
        push -1
        pop r13
        xor r15d, r15d
        push 1
        pop rbx
        mov r14d, dword[original_count]
        xor r12d, r12d
objtool_LBB17_271:
        mov eax, r14d
        cmp rbx, rax
        jae objtool_LBB17_281
        mov edi, ebx
        call raw_part
        test eax, eax
        je objtool_LBB17_275
        mov rax, qword[sections]
        mov edi, dword[rax + r15 + 96]
        call byte_size
        cmp eax, 67108864
        ja objtool_LBB17_319
        mov ecx, eax
        mov r14d, dword[original_count]
        mov rax, qword[sections]
        mov rax, qword[rax + r15 + 80]
        xor edx, edx
        div qword[rbp - 56]
        cmp rax, r13
        cmovae rax, r13
        test ecx, ecx
        cmovne r13, rax
        push 1
        pop r12
objtool_LBB17_275:
        inc rbx
        add r15, 64
        jmp objtool_LBB17_271
objtool_LBB17_276:
        lea r14, [objtool_L_str_146]
        jmp objtool_LBB17_320
objtool_LBB17_277:
        lea r14, [objtool_L_str_171]
        jmp objtool_LBB17_320
objtool_LBB17_278:
        cmp byte[rbp - 48], 0
        je objtool_LBB17_308
        cmp eax, 2
        jne objtool_LBB17_310
        lea r14, [objtool_L_str_149]
        jmp objtool_LBB17_320
objtool_LBB17_281:
        test r12d, r12d
        je objtool_LBB17_319
        push 1
        pop rbx
        mov r12, qword[rbp - 88]
objtool_LBB17_283:
        mov eax, r14d
        cmp rbx, rax
        jae objtool_LBB17_238
        mov r15, qword[sections]
        mov edi, ebx
        call raw_part
        test eax, eax
        je objtool_LBB17_307
        mov r14, rbx
        shl r14, 6
        mov edi, dword[r15 + r14 + 32]
        call byte_size
        test eax, eax
        je objtool_LBB17_307
        mov ecx, eax
        mov rax, qword[r15 + r14 + 16]
        xor edx, edx
        div qword[rbp - 56]
        mov rsi, r15
        movzx edx, word[hdr+16]
        cmp dx, 1
        jne objtool_LBB17_289
        mov r15, qword[rsi + r14 + 48]
        cmp r15, 67108864
        ja objtool_LBB17_319
        mov r11, rsi
        cmp r15, 1
        adc r15, 0
        mov eax, dword[used]
        add rax, r15
        dec rax
        neg r15
        and r15, rax
        jmp objtool_LBB17_290
objtool_LBB17_289:
        mov r15, rax
        mov r11, rsi
        sub r15, r13
objtool_LBB17_290:
        cmp r15, 67108864
        push 1
        pop r10
        ja objtool_LBB17_319
        mov ecx, ecx
        mov eax, 67108864
        sub rax, r15
        cmp rax, rcx
        jb objtool_LBB17_319
        mov qword[rbp - 48], rcx
        mov eax, dword[used]
        cmp dx, 1
        je objtool_LBB17_302
        cmp dword[stride], 0
        je objtool_LBB17_302
        lea ecx, [rax + 7]
        shr ecx, 3
        mov rdx, qword[rbp - 48]
        add rdx, r15
        add rdx, 7
        shr rdx, 3
        sub edx, ecx
        jbe objtool_LBB17_298
        add rcx, r12
        xor esi, esi
objtool_LBB17_296:
        cmp rdx, rsi
        je objtool_LBB17_298
        mov byte[rcx + rsi], 0
        inc rsi
        jmp objtool_LBB17_296
objtool_LBB17_298:
        mov rcx, qword[rbp - 48]
        lea rdx, [r15 + rcx]
        mov esi, r15d
objtool_LBB17_299:
        mov ecx, esi
        cmp rdx, rcx
        jbe objtool_LBB17_302
        mov ecx, esi
        and cl, 7
        mov edi, r10d
        shl edi, cl
        mov ecx, esi
        shr ecx, 3
        movzx r8d, byte[r12 + rcx]
        mov r9d, esi
        and r9d, 7
        bt r8d, r9d
        jb objtool_LBB17_318
        or dil, r8b
        mov byte[r12 + rcx], dil
        inc esi
        jmp objtool_LBB17_299
objtool_LBB17_302:
        mov rdi, qword[result_bytes]
        cmp r15, rax
        jbe objtool_LBB17_305
objtool_LBB17_303:
        cmp r15, rax
        je objtool_LBB17_305
        mov byte[rdi + rax], 0
        inc rax
        jmp objtool_LBB17_303
objtool_LBB17_305:
        lea rax, [r11 + r14]
        add rax, 32
        add rdi, r15
        mov rcx, qword[payload]
        mov rsi, qword[rcx + 8*rbx]
        mov edx, dword[rax]
        call copy_bytes
        mov rcx, qword[rbp - 48]
        add rcx, r15
        mov eax, dword[used]
        cmp rcx, rax
        jbe objtool_LBB17_307
        mov dword[used], ecx
objtool_LBB17_307:
        inc rbx
        mov r14d, dword[original_count]
        jmp objtool_LBB17_283
objtool_LBB17_308:
        cmp eax, 3
        jne objtool_LBB17_314
        lea r14, [objtool_L_str_151]
        jmp objtool_LBB17_320
objtool_LBB17_310:
        cmp word[hdr+16], 1
        lea r14, [objtool_L_str_150]
        jne objtool_LBB17_320
        cmp word[hdr+18], -31132
        jne objtool_LBB17_320
        mov esi, dword[coff_width]
        mov rcx, qword[source_bytes]
        cmp esi, 20
        jne objtool_LBB17_324
        push 48
        jmp objtool_LBB17_326
objtool_LBB17_314:
        mov r12d, dword[add_count]
        push 4
        pop rdi
        mov r13, 77309411328
        test r12d, r12d
        je objtool_LBB17_321
        lea r14, [objtool_L_str_152]
        mov r8d, dword[rbp - 88]
        cmp r8d, 2
        je objtool_LBB17_320
        mov ecx, dword[symtab]
        test ecx, ecx
        je objtool_LBB17_332
        mov edx, dword[sec_count]
        jmp objtool_LBB17_353
objtool_LBB17_318:
        lea rax, [objtool_L_str_181]
        mov qword[transform_error], rax
objtool_LBB17_319:
        lea r14, [objtool_L_str_148]
objtool_LBB17_320:
        mov rax, r14
        add rsp, 280
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
objtool_LBB17_321:
        mov rdx, r12
        mov eax, dword[symcount]
        mov r8d, dword[rbp - 88]
        jmp objtool_LBB17_358
objtool_LBB17_322:
        lea r14, [objtool_L_str_176]
        jmp objtool_LBB17_320
objtool_LBB17_323:
        lea r14, [objtool_L_str_177]
        jmp objtool_LBB17_320
objtool_LBB17_324:
        cmp word[rcx + 16], 0
        jne objtool_LBB17_320
        push 8
objtool_LBB17_326:
        pop r8
        mov edi, dword[rcx + r8 + 4]
        mov eax, 67108864
        xor edx, edx
        div esi
        cmp edi, eax
        ja objtool_LBB17_320
        mov edx, dword[coff_header]
        mov r14d, dword[original_count]
        mov eax, dword[rcx + r8]
        test rax, rax
        jne objtool_LBB17_336
        test edi, edi
        je objtool_LBB17_336
objtool_LBB17_330:
        lea r14, [objtool_L_str_150]
        jmp objtool_LBB17_320
objtool_LBB17_331:
        lea r14, [objtool_L_str_172]
        jmp objtool_LBB17_320
objtool_LBB17_332:
        mov rbx, qword[names]
        mov r14d, dword[shstrings]
        mov rdi, qword[rbx + 8*r14]
        lea r15, [objtool_L_str_157]
        mov rsi, r15
        call same
        mov ecx, dword[sec_count]
        cmp eax, 1
        mov edx, 1048575
        sbb edx, 0
        cmp ecx, edx
        jbe objtool_LBB17_347
        lea r14, [objtool_L_str_152]
        jmp objtool_LBB17_320
objtool_LBB17_334:
        lea r14, [objtool_L_str_175]
        jmp objtool_LBB17_320
objtool_LBB17_335:
        lea r14, [objtool_L_str_174]
        jmp objtool_LBB17_320
objtool_LBB17_336:
        mov qword[rbp - 48], rdx
        mov qword[rbp - 80], r8
        mov r8, rcx
        mov ecx, dword[input_size]
        cmp ecx, eax
        jb objtool_LBB17_330
        mov qword[rbp - 88], rdi
        mov edx, edi
        mov rdi, rsi
        mov qword[rbp - 72], rsi
        imul edx, esi
        mov rsi, rcx
        sub rsi, rax
        cmp rsi, rdx
        jb objtool_LBB17_330
        imul edi, r14d, 40
        mov r9, qword[rbp - 48]
        add edi, r9d
        add edi, -40
        mov dword[rbp - 64], edi
        add r8, rax
        mov qword[rbp - 112], r8
        lea rdi, [r8 + rdx]
        mov qword[rbp - 128], rdi
        test rax, rax
        je objtool_LBB17_489
        cmp eax, dword[rbp - 64]
        jb objtool_LBB17_330
        lea edi, [rdx + 4]
        cmp rsi, rdi
        jb objtool_LBB17_330
        mov rsi, qword[rbp - 128]
        mov esi, dword[rsi]
        mov qword[rbp - 120], rsi
        cmp rsi, 4
        jb objtool_LBB17_330
        add eax, edx
        cmp ecx, eax
        jb objtool_LBB17_330
        sub rcx, rax
        cmp rcx, qword[rbp - 120]
        jb objtool_LBB17_330
        cmp dword[rbp - 120], 4
        jne objtool_LBB17_609
        push 4
        pop rax
        jmp objtool_LBB17_490
objtool_LBB17_346:
        lea r14, [objtool_L_str_173]
        jmp objtool_LBB17_320
objtool_LBB17_347:
        lea esi, [rcx + 1]
        mov dword[sec_count], esi
        mov dword[symtab], ecx
        test eax, eax
        je objtool_LBB17_349
        mov edx, esi
        mov esi, r14d
        jmp objtool_LBB17_350
objtool_LBB17_349:
        lea edx, [rcx + 2]
        mov dword[sec_count], edx
objtool_LBB17_350:
        mov dword[strtab], esi
        push 1
        pop r8
        mov dword[symcount], r8d
        mov rdi, qword[sections]
        mov r9, rcx
        shl r9, 6
        and qword[rdi + r9 + 24], 0
        mov r10, 8589934592
        mov qword[rdi + r9], r10
        xorps xmm0, xmm0
        movups dqword[rdi + r9 + 8], xmm0
        push 24
        pop r10
        mov qword[rdi + r9 + 32], r10
        mov dword[rdi + r9 + 40], esi
        mov dword[rdi + r9 + 44], r8d
        mov qword[rdi + r9 + 48], 8
        mov qword[rdi + r9 + 56], r10
        lea r8, [objtool_L_str_156]
        mov qword[rbx + 8*rcx], r8
        mov r8, qword[payload]
        lea r9, [prepare_additions.zero]
        mov qword[r8 + 8*rcx], r9
        test eax, eax
        jne objtool_LBB17_352
        mov eax, esi
        mov rsi, rax
        shl rsi, 6
        mov r9, 12884901888
        mov qword[rdi + rsi], r9
        movups dqword[rdi + rsi + 8], xmm0
        movups dqword[rdi + rsi + 24], xmm0
        and qword[rdi + rsi + 40], 0
        mov qword[rdi + rsi + 48], 1
        and qword[rdi + rsi + 56], 0
        mov qword[rbx + 8*rax], r15
        lea rsi, [objtool_L_str_159]
        mov qword[r8 + 8*rax], rsi
objtool_LBB17_352:
        lea r14, [objtool_L_str_152]
        push 4
        pop rdi
        mov r8d, dword[rbp - 88]
objtool_LBB17_353:
        cmp dword[shndx], 0
        jne objtool_LBB17_357
        cmp edx, 65281
        jb objtool_LBB17_357
        cmp edx, 1048576
        je objtool_LBB17_320
        lea eax, [rdx + 1]
        mov dword[sec_count], eax
        mov dword[shndx], edx
        mov rax, qword[names]
        mov edx, edx
        lea rsi, [objtool_L_str_186]
        mov qword[rax + 8*rdx], rsi
        mov rax, qword[sections]
        mov rsi, rdx
        shl rsi, 6
        mov qword[rax + rsi], r13
        xorps xmm0, xmm0
        movups dqword[rax + rsi + 8], xmm0
        movups dqword[rax + rsi + 24], xmm0
        mov dword[rax + rsi + 40], ecx
        and dword[rax + rsi + 44], 0
        mov qword[rax + rsi + 48], rdi
        mov qword[rax + rsi + 56], rdi
        mov rax, qword[payload]
        and qword[rax + 8*rdx], 0
objtool_LBB17_357:
        mov eax, dword[symcount]
        mov rdx, r12
        lea ecx, [rax + r12]
        cmp ecx, 2796202
        ja objtool_LBB17_320
objtool_LBB17_358:
        mov r14, qword[required]
        mov eax, eax
        xor ecx, ecx
objtool_LBB17_359:
        cmp rax, rcx
        je objtool_LBB17_361
        mov byte[r14 + rcx], 0
        inc rcx
        jmp objtool_LBB17_359
objtool_LBB17_361:
        mov esi, dword[sec_count]
        mov r12d, dword[shndx]
        mov rdi, qword[sections]
        mov cl, byte[all]
        mov r9d, dword[shstrings]
        mov eax, dword[symtab]
        mov qword[rbp - 112], rax
        mov r10d, dword[strtab]
        mov eax, dword[original_count]
        mov qword[rbp - 128], rax
        mov rax, qword[names]
        mov qword[rbp - 72], rax
        mov r13, qword[new_index]
        cmp r8d, 2
        setne al
        mov byte[rbp - 56], cl
        xor cl, 1
        or cl, byte[keep]
        test edx, edx
        setne dl
        or dl, cl
        and dl, al
        movzx edx, dl
        mov rcx, rsi
        mov qword[rbp - 80], rdi
        lea rbx, [rdi + 68]
        xor esi, esi
        push 1
        pop r15
        push 1
        pop rdi
        mov rax, rcx
        mov qword[rbp - 48], rcx
objtool_LBB17_362:
        cmp r15, rcx
        jae objtool_LBB17_376
        cmp r12, r15
        je objtool_LBB17_375
        mov eax, dword[rbx]
        cmp eax, 4
        je objtool_LBB17_375
        cmp eax, 17
        je objtool_LBB17_375
        cmp eax, 1879002115
        sete al
        test byte[rbp - 56], al
        jne objtool_LBB17_375
        cmp r9, r15
        jne objtool_LBB17_369
        mov dword[r13 + 4*r9], 1
        jmp objtool_LBB17_375
objtool_LBB17_369:
        cmp qword[rbp - 112], r15
        je objtool_LBB17_374
        cmp r10, r15
        je objtool_LBB17_374
        cmp r15, qword[rbp - 128]
        jae objtool_LBB17_373
        mov rax, qword[rbp - 72]
        mov rdi, qword[rax + 8*r15]
        mov qword[rbp - 120], r9
        mov qword[rbp - 96], r10
        mov dword[rbp - 152], edx
        mov dword[rbp - 144], esi
        call selected
        push 1
        pop rdi
        mov esi, dword[rbp - 144]
        mov edx, dword[rbp - 152]
        mov r10, qword[rbp - 96]
        mov r9, qword[rbp - 120]
        mov rcx, qword[rbp - 48]
        test eax, eax
        je objtool_LBB17_375
objtool_LBB17_373:
        mov dword[r13 + 4*r15], 1
        mov esi, edi
        jmp objtool_LBB17_375
objtool_LBB17_374:
        mov dword[r13 + 4*r15], edx
objtool_LBB17_375:
        inc r15
        add rbx, 64
        jmp objtool_LBB17_362
objtool_LBB17_376:
        test esi, esi
        sete al
        test byte[rbp - 64], al
        je objtool_LBB17_378
objtool_LBB17_377:
        mov rax, qword[add_error]
        test rax, rax
        lea r14, [objtool_L_str_153]
        cmovne r14, rax
        jmp objtool_LBB17_320
objtool_LBB17_378:
        mov rax, qword[rbp - 80]
        lea rbx, [rax + 68]
        push 1
        pop r15
        push 1
        pop r12
        mov rdx, qword[rbp - 48]
objtool_LBB17_379:
        cmp r15, rdx
        jae objtool_LBB17_385
        cmp dword[rbp - 88], 2
        sete al
        cmp dword[rbx], 4
        setne cl
        or al, byte[rbp - 56]
        or al, cl
        test al, 1
        jne objtool_LBB17_384
        mov eax, dword[rbx + 40]
        cmp dword[r13 + 4*rax], 0
        je objtool_LBB17_384
        mov rax, qword[rbp - 72]
        mov rsi, qword[rax + 8*r15]
        mov edi, r12d
        call find_rule
        mov rdx, qword[rbp - 48]
        test rax, rax
        jne objtool_LBB17_384
        mov dword[r13 + 4*r15], 1
objtool_LBB17_384:
        inc r15
        add rbx, 64
        jmp objtool_LBB17_379
objtool_LBB17_385:
        cmp dword[rbp - 88], 2
        jne objtool_LBB17_448
objtool_LBB17_386:
        push 1
        pop rax
        push 1
        pop rbx
        mov rdx, qword[rbp - 48]
objtool_LBB17_387:
        cmp rax, rdx
        jae objtool_LBB17_391
        cmp dword[r13 + 4*rax], 0
        je objtool_LBB17_390
        mov dword[r13 + 4*rax], ebx
        inc ebx
objtool_LBB17_390:
        inc rax
        jmp objtool_LBB17_387
objtool_LBB17_391:
        push 1
        pop r9
        mov qword[rbp - 160], rbx
objtool_LBB17_392:
        mov eax, edx
        cmp r9, rax
        jae objtool_LBB17_465
        mov r15, qword[new_index]
        mov ecx, dword[r15 + 4*r9]
        test rcx, rcx
        je objtool_LBB17_447
        mov qword[rbp - 48], rdx
        mov rsi, qword[new_sections]
        shl rcx, 6
        mov rax, qword[sections]
        mov rdx, r9
        shl rdx, 6
        movups xmm0, dqword[rax + rdx]
        movups xmm1, dqword[rax + rdx + 16]
        movups xmm2, dqword[rax + rdx + 32]
        movups xmm3, dqword[rax + rdx + 48]
        movups dqword[rsi + rcx + 32], xmm2
        movups dqword[rsi + rcx + 48], xmm3
        movups dqword[rsi + rcx + 16], xmm1
        movups dqword[rsi + rcx], xmm0
        mov qword[rbp - 88], rcx
        mov qword[rbp - 56], rsi
        mov ecx, dword[rsi + rcx + 40]
        test rcx, rcx
        je objtool_LBB17_396
        mov rsi, qword[rbp - 88]
        mov rdi, qword[rbp - 56]
        add rsi, rdi
        add rsi, 40
        mov ecx, dword[r15 + 4*rcx]
        mov dword[rsi], ecx
        test ecx, ecx
        je objtool_LBB17_377
objtool_LBB17_396:
        mov rdi, qword[rbp - 88]
        mov rcx, qword[rbp - 56]
        mov ecx, dword[rcx + rdi + 4]
        cmp ecx, 4
        mov qword[rbp - 80], r9
        je objtool_LBB17_403
        cmp ecx, 17
        jne objtool_LBB17_414
        mov rcx, qword[rbp - 88]
        mov rsi, qword[rbp - 56]
        add rcx, rsi
        add rcx, 32
        mov qword[rcx], 4
        lea rax, [rax + rdx + 32]
        mov rdx, qword[payload]
        push 4
        pop rsi
        push 4
        pop rdi
objtool_LBB17_399:
        mov edi, edi
        cmp qword[rax], rdi
        jbe objtool_LBB17_414
        mov r8, qword[rdx + 8*r9]
        mov r8d, dword[r8 + rdi]
        cmp dword[r15 + 4*r8], 0
        je objtool_LBB17_402
        add rsi, 4
        mov qword[rcx], rsi
objtool_LBB17_402:
        add edi, 4
        jmp objtool_LBB17_399
objtool_LBB17_403:
        mov ecx, dword[reverse_group]
        or ecx, dword[stride]
        push 24
        pop rsi
        je objtool_LBB17_405
        mov rcx, qword[rbp - 56]
        cmp qword[rcx + rdi + 32], 0
        jne objtool_LBB17_510
objtool_LBB17_405:
        mov rcx, qword[rbp - 56]
        lea rdx, [rcx + rdi]
        add rdx, 32
        mov r8d, dword[rdx + 12]
        mov rcx, r8
        shl rcx, 6
        mov rax, qword[rax + rcx + 32]
        mov qword[rbp - 128], rax
        mov eax, dword[r15 + 4*r8]
        mov qword[rbp - 64], rdx
        mov dword[rdx + 12], eax
        mov rax, qword[payload]
        mov rcx, qword[rax + 8*r9]
        mov eax, dword[symcount]
        mov qword[rbp - 72], rax
        mov rax, qword[updated]
        mov qword[rbp - 112], rax
        mov rax, qword[prior_size]
        mov qword[rbp - 96], rax
        xor r14d, r14d
        mov rax, qword[required]
        mov qword[rbp - 120], rax
        mov qword[rbp - 152], r8
        mov qword[rbp - 144], rcx
objtool_LBB17_406:
        mov r14d, r14d
        mov rax, qword[rbp - 64]
        mov rax, qword[rax]
        xor edx, edx
        div rsi
        cmp rax, r14
        jbe objtool_LBB17_414
        imul rax, r14, 24
        mov rdi, qword[rcx + rax + 8]
        mov r12, rdi
        shr r12, 32
        cmp r12, qword[rbp - 72]
        jae objtool_LBB17_377
        mov rax, qword[rcx + rax]
        mov rbx, qword[rbp - 128]
        sub rbx, rax
        jbe objtool_LBB17_377
        mov rdx, qword[rbp - 112]
        cmp byte[rdx + r8], 0
        je objtool_LBB17_413
        mov rdx, qword[rbp - 96]
        mov r13, qword[rdx + 8*r8]
        sub r13, rax
        jbe objtool_LBB17_377
        call reloc_width
        mov rcx, qword[rbp - 144]
        mov r8, qword[rbp - 152]
        mov r9, qword[rbp - 80]
        mov eax, eax
        cmp rbx, rax
        jb objtool_LBB17_377
        cmp r13, rax
        jb objtool_LBB17_377
objtool_LBB17_413:
        mov rax, qword[rbp - 120]
        mov byte[rax + r12], 1
        inc r14d
        push 24
        pop rsi
        jmp objtool_LBB17_406
objtool_LBB17_414:
        mov r12, r15
        mov eax, dword[original_count]
        mov rcx, qword[names]
        mov qword[rbp - 128], rcx
        mov r13, qword[rcx + 8*r9]
        mov qword[rbp - 72], rax
        cmp r9, rax
        jae objtool_LBB17_416
        push 2
        pop rdi
        mov rsi, r13
        call find_rule
        mov r14, rax
        jmp objtool_LBB17_417
objtool_LBB17_416:
        xor r14d, r14d
objtool_LBB17_417:
        mov rbx, qword[rbp - 160]
        mov r15, qword[rbp - 88]
        mov rax, qword[rbp - 56]
        add rax, r15
        add rax, 4
        mov qword[rbp - 64], rax
        push 3
        pop rdi
        mov rsi, r13
        call find_rule
        mov rcx, r14
        or rcx, rax
        mov rdx, qword[rbp - 48]
        mov r9, qword[rbp - 80]
        mov rdi, r12
        je objtool_LBB17_429
        mov rcx, qword[rbp - 64]
        mov ecx, dword[rcx]
        cmp ecx, 1
        je objtool_LBB17_420
        cmp ecx, 8
        jne objtool_LBB17_425
objtool_LBB17_420:
        test r14, r14
        je objtool_LBB17_423
        mov ecx, dword[r14 + 24]
        mov rdx, qword[r14 + 16]
        mov rsi, qword[rbp - 128]
        mov qword[rsi + 8*r9], rdx
        mov rdx, qword[rbp - 48]
        test ecx, ecx
        js objtool_LBB17_423
        mov rsi, qword[rbp - 56]
        mov qword[rsi + r15 + 8], rcx
objtool_LBB17_423:
        test rax, rax
        je objtool_LBB17_429
        movsxd rcx, dword[rax + 24]
        mov rsi, qword[rbp - 56]
        mov qword[rsi + r15 + 8], rcx
        jmp objtool_LBB17_429
objtool_LBB17_425:
        cmp ecx, 17
        jne objtool_LBB17_377
        test rax, rax
        jne objtool_LBB17_377
        cmp dword[r14 + 24], 0
        jns objtool_LBB17_377
        mov rcx, qword[r14 + 16]
        mov rdx, qword[rbp - 128]
        mov qword[rdx + 8*r9], rcx
        mov rbx, qword[rbp - 160]
        mov rdx, qword[rbp - 48]
        mov r15, qword[rbp - 88]
objtool_LBB17_429:
        mov rcx, qword[group_of]
        mov ecx, dword[rcx + 4*r9]
        test rcx, rcx
        je objtool_LBB17_431
        xor edx, edx
        cmp dword[rdi + 4*rcx], 0
        setne dl
        mov rdi, qword[rbp - 56]
        mov rcx, qword[rdi + r15 + 8]
        mov rsi, -513
        and rcx, rsi
        shl edx, 9
        or rdx, rcx
        mov qword[rdi + r15 + 8], rdx
        mov rdx, qword[rbp - 48]
objtool_LBB17_431:
        cmp byte[debug_only], 1
        jne objtool_LBB17_438
        test rax, rax
        jne objtool_LBB17_438
        mov rax, qword[rbp - 56]
        test byte[rax + r15 + 8], 2
        je objtool_LBB17_438
        mov rax, qword[rbp - 64]
        mov eax, dword[rax]
        cmp eax, 16
        ja objtool_LBB17_436
        mov ecx, 114690
        bt ecx, eax
        jb objtool_LBB17_437
objtool_LBB17_436:
        cmp eax, 1879048193
        jne objtool_LBB17_438
objtool_LBB17_437:
        mov rax, qword[rbp - 64]
        mov dword[rax], 8
objtool_LBB17_438:
        mov eax, dword[reverse_group]
        or eax, dword[stride]
        je objtool_LBB17_447
        cmp r9, qword[rbp - 72]
        jae objtool_LBB17_447
        mov rax, qword[rbp - 64]
        cmp dword[rax], 1
        jne objtool_LBB17_447
        mov rbx, qword[rbp - 56]
        mov edi, dword[rbx + r15 + 32]
        call byte_size
        mov r9, qword[rbp - 80]
        mov ecx, eax
        mov qword[rbx + r15 + 32], rcx
        cmp eax, 67108864
        ja objtool_LBB17_377
        mov edi, dword[sec_count]
        mov rax, qword[rbp - 88]
        mov rdx, qword[rbp - 56]
        mov rsi, qword[rdx + rax + 56]
        test rsi, rsi
        je objtool_LBB17_444
        mov rax, rcx
        xor edx, edx
        div rsi
        test rdx, rdx
        jne objtool_LBB17_377
objtool_LBB17_444:
        cmp dword[input_format], 1
        jne objtool_LBB17_446
        mov qword[resource_sym+80], rcx
        mov qword[resource_sym+56], rcx
objtool_LBB17_446:
        mov rbx, qword[rbp - 160]
        mov rdx, rdi
objtool_LBB17_447:
        inc r9
        jmp objtool_LBB17_392
objtool_LBB17_448:
        mov rcx, qword[payload]
        mov rax, qword[rbp - 112]
        mov qword[rbp - 88], rcx
        mov rax, qword[rcx + 8*rax]
        mov qword[rbp - 64], rax
        push 1
        pop r12
objtool_LBB17_449:
        cmp r12, qword[rbp - 128]
        jae objtool_LBB17_386
        mov r15, r12
        shl r15, 6
        mov rax, qword[rbp - 80]
        cmp dword[rax + r15 + 4], 17
        jne objtool_LBB17_458
        mov rax, qword[rbp - 72]
        mov rdi, qword[rax + 8*r12]
        call selected
        test eax, eax
        je objtool_LBB17_458
        mov rax, qword[rbp - 80]
        mov ebx, dword[rax + r15 + 44]
        mov rdi, qword[rbp - 64]
        mov esi, ebx
        call symbol_section
        mov ecx, eax
        cmp r12, rcx
        je objtool_LBB17_456
        test eax, eax
        je objtool_LBB17_456
        cmp eax, dword[rbp - 48]
        jae objtool_LBB17_456
        cmp dword[r13 + 4*rcx], 0
        je objtool_LBB17_458
objtool_LBB17_456:
        mov rdi, qword[rbp - 64]
        mov esi, ebx
        call symbol_name
        mov rdi, rax
        call output_name
        test rax, rax
        je objtool_LBB17_377
        mov rbx, rax
        push 4
        pop rdi
        mov rsi, rax
        call find_rule
        test rax, rax
        je objtool_LBB17_459
objtool_LBB17_458:
        inc r12
        jmp objtool_LBB17_449
objtool_LBB17_459:
        test byte[rbp - 56], 1
        je objtool_LBB17_461
        push 5
        pop rdi
        mov rsi, rbx
        call find_rule
        test rax, rax
        je objtool_LBB17_458
objtool_LBB17_461:
        mov rax, qword[rbp - 80]
        add rax, r15
        add rax, 44
        mov rcx, qword[rax - 12]
        push 4
        pop rdx
objtool_LBB17_462:
        mov edx, edx
        cmp rcx, rdx
        jbe objtool_LBB17_458
        mov rsi, qword[rbp - 88]
        mov rsi, qword[rsi + 8*r12]
        mov esi, dword[rsi + rdx]
        add edx, 4
        cmp dword[r13 + 4*rsi], 0
        je objtool_LBB17_462
        mov dword[r13 + 4*r12], 1
        mov eax, dword[rax]
        mov byte[r14 + rax], 1
        jmp objtool_LBB17_458
objtool_LBB17_465:
        test ebx, ebx
        je objtool_LBB17_377
        push 64
        pop rdi
        push 1
        pop rsi
        call reserve
        test eax, eax
        js objtool_LBB17_377
        mov ecx, dword[symtab]
        mov rax, rcx
        mov qword[rbp - 128], rcx
        test rcx, rcx
        je objtool_LBB17_781
        mov rcx, qword[new_index]
        mov rax, qword[rbp - 128]
        mov qword[rbp - 56], rcx
        mov eax, dword[rcx + 4*rax]
        mov qword[rbp - 152], rax
        test rax, rax
        je objtool_LBB17_781
        mov ecx, dword[add_count]
        mov rax, qword[new_sections]
        mov qword[rbp - 88], rax
        mov qword[rbp - 112], rcx
        test rcx, rcx
        je objtool_LBB17_514
        mov eax, dword[symcount]
        mov dword[rbp - 120], eax
        mov r15d, dword[sec_count]
        mov rax, qword[names]
        mov qword[rbp - 64], rax
        xor eax, eax
        mov qword[rbp - 72], rax
        lea rax, [objtool_L_str_193]
        mov qword[rbp - 96], rax
objtool_LBB17_471:
        mov rax, qword[rbp - 72]
        cmp rax, qword[rbp - 112]
        je objtool_LBB17_514
        imul rax, qword[rbp - 72], 48
        lea rdx, [additions]
        cmp qword[rax + rdx + 16], 0
        mov ecx, 0
        cmove ecx, dword[rbp - 120]
        mov dword[rax + rdx + 40], ecx
        and dword[rax + rdx + 36], 0
        mov r13, qword[rax + rdx + 8]
        test r13, r13
        je objtool_LBB17_488
        lea rcx, [additions]
        add rax, rcx
        add rax, 36
        mov qword[rbp - 80], rax
        mov dword[rbp - 48], 0
        push 1
        pop r12
objtool_LBB17_474:
        cmp r12, r15
        jae objtool_LBB17_487
        mov rax, qword[rbp - 56]
        mov r14d, dword[rax + 4*r12]
        test r14, r14
        je objtool_LBB17_485
        mov edi, r12d
        call prefix_for
        mov rsi, r13
        test rax, rax
        je objtool_LBB17_479
        mov rbx, rax
        mov rdi, r13
        mov rsi, rax
        call starts
        test eax, eax
        je objtool_LBB17_485
        mov rdi, rbx
        call length
        mov esi, eax
        add rsi, r13
objtool_LBB17_479:
        mov rax, qword[rbp - 64]
        mov rdi, qword[rax + 8*r12]
        call same
        test eax, eax
        je objtool_LBB17_485
        cmp dword[rbp - 48], 0
        jne objtool_LBB17_512
        mov rax, r14
        shl rax, 6
        mov rcx, qword[rbp - 88]
        mov ecx, dword[rcx + rax + 4]
        cmp ecx, 16
        ja objtool_LBB17_486
        mov edx, 115074
        bt edx, ecx
        jae objtool_LBB17_486
objtool_LBB17_483:
        mov rcx, qword[rbp - 80]
        mov rcx, qword[rcx - 12]
        mov rdx, qword[rbp - 88]
        cmp rcx, qword[rdx + rax + 32]
        ja objtool_LBB17_512
        mov rax, qword[rbp - 80]
        mov dword[rax], r14d
        mov eax, r14d
        mov dword[rbp - 48], r14d
objtool_LBB17_485:
        inc r12
        jmp objtool_LBB17_474
objtool_LBB17_486:
        cmp ecx, 1879048193
        je objtool_LBB17_483
        jmp objtool_LBB17_512
objtool_LBB17_487:
        cmp dword[rbp - 48], 0
        je objtool_LBB17_513
objtool_LBB17_488:
        inc qword[rbp - 72]
        jmp objtool_LBB17_471
objtool_LBB17_489:
        xor eax, eax
objtool_LBB17_490:
        mov qword[rbp - 120], rax
objtool_LBB17_491:
        mov rax, qword[required]
        xor ecx, ecx
        mov rdx, qword[rbp - 88]
objtool_LBB17_492:
        cmp rdx, rcx
        je objtool_LBB17_494
        mov byte[rax + rcx], 0
        inc rcx
        jmp objtool_LBB17_492
objtool_LBB17_494:
        mov rax, qword[sym_index]
        lea rcx, [4*rdx]
        xor edx, edx
objtool_LBB17_495:
        cmp rcx, rdx
        je objtool_LBB17_497
        mov byte[rax + rdx], -1
        inc rdx
        jmp objtool_LBB17_495
objtool_LBB17_497:
        mov r13, qword[names]
        xor r15d, r15d
        push 1
        pop rbx
        mov rax, qword[coff_index]
        mov qword[rbp - 56], rax
objtool_LBB17_498:
        cmp rbx, r14
        jae objtool_LBB17_506
        mov r12, qword[r13 + 8*rbx]
        mov rdi, r12
        call selected
        test eax, eax
        je objtool_LBB17_505
        push 3
        pop rdi
        mov rsi, r12
        call find_rule
        test rax, rax
        jne objtool_LBB17_330
        push 2
        pop rdi
        mov rsi, r12
        call find_rule
        test rax, rax
        je objtool_LBB17_504
        cmp dword[rax + 24], 0
        jns objtool_LBB17_330
        mov rax, qword[rax + 16]
        mov qword[r13 + 8*rbx], rax
objtool_LBB17_504:
        inc r15d
        mov rax, qword[rbp - 56]
        mov dword[rax + 4*rbx], r15d
objtool_LBB17_505:
        inc rbx
        jmp objtool_LBB17_498
objtool_LBB17_506:
        test r15d, r15d
        je objtool_LBB17_330
        imul eax, r15d, 40
        mov dword[rbp - 152], eax
        mov rdi, qword[rbp - 48]
        add edi, eax
        push 1
        pop rsi
        mov qword[rbp - 56], rsi
        call reserve
        test eax, eax
        js objtool_LBB17_330
        mov rbx, qword[result_bytes]
        mov rsi, qword[source_bytes]
        mov edx, dword[coff_header]
        mov rdi, rbx
        call memcpy
        mov eax, r15d
        shr eax, 8
        cmp dword[rbp - 72], 20
        jne objtool_LBB17_571
        mov byte[rbx + 44], r15b
        mov byte[rbx + 45], al
        mov eax, r15d
        shr eax, 16
        mov byte[rbx + 46], al
        shr r15d, 24
        push 47
        pop rcx
        mov eax, r15d
        jmp objtool_LBB17_572
objtool_LBB17_510:
        lea rax, [objtool_L_str_183]
        jmp objtool_LBB17_511
objtool_LBB17_512:
        lea rax, [objtool_L_str_192]
        mov qword[rbp - 96], rax
objtool_LBB17_513:
        mov rax, qword[rbp - 96]
        jmp objtool_LBB17_645
objtool_LBB17_514:
        mov eax, dword[strtab]
        mov rcx, qword[rbp - 56]
        mov edx, dword[rcx + 4*rax]
        mov rax, qword[payload]
        mov rcx, qword[rbp - 128]
        mov rax, qword[rax + 8*rcx]
        mov qword[rbp - 64], rax
        mov rax, qword[sym_index]
        mov qword[rbp - 192], rax
        and dword[rax], 0
        xor eax, eax
        mov rbx, qword[new_symbols]
objtool_LBB17_515:
        cmp rax, 24
        je objtool_LBB17_517
        mov byte[rbx + rax], 0
        inc rax
        jmp objtool_LBB17_515
objtool_LBB17_517:
        mov eax, dword[used]
        shl rdx, 6
        mov rcx, qword[rbp - 88]
        mov qword[rbp - 232], rdx
        mov qword[rcx + rdx + 24], rax
        lea rdi, [objtool_L_str_159]
        call add_string
        test eax, eax
        js objtool_LBB17_377
        mov rax, qword[rbp - 88]
        mov rcx, qword[rbp - 232]
        add rax, rcx
        add rax, 24
        mov qword[rbp - 200], rax
        mov eax, dword[symcount]
        mov dword[rbp - 96], eax
        mov al, byte[all]
        mov byte[rbp - 144], al
        mov al, byte[locals]
        mov byte[rbp - 184], al
        mov al, byte[unused]
        mov byte[rbp - 132], al
        mov al, byte[temporary]
        mov byte[rbp - 248], al
        mov al, byte[debug]
        mov byte[rbp - 240], al
        mov rax, qword[required]
        mov qword[rbp - 216], rax
        mov al, byte[keep_files]
        mov byte[rbp - 97], al
        mov al, byte[keep_global]
        mov byte[rbp - 131], al
        mov al, byte[localize_hidden]
        mov byte[rbp - 130], al
        mov al, byte[weaken_all]
        mov byte[rbp - 129], al
        imul rax, qword[rbp - 112], 48
        mov qword[rbp - 48], rax
        push 1
        pop rax
        mov dword[rbp - 80], eax
        mov dword[rbp - 208], eax
objtool_LBB17_519:
        mov eax, dword[rbp - 80]
        cmp eax, dword[rbp - 96]
        jae objtool_LBB17_708
        mov rdi, qword[rbp - 64]
        mov esi, dword[rbp - 80]
        call symbol_name
        mov r13, rax
        mov rdi, rax
        call output_name
        test rax, rax
        je objtool_LBB17_377
        mov r12, rax
        mov ecx, dword[rbp - 80]
        mov rax, rcx
        mov qword[rbp - 72], rcx
        imul rcx, rcx, 24
        mov rax, qword[rbp - 64]
        mov qword[rbp - 112], rcx
        mov r14b, byte[rax + rcx + 4]
        cmp r14b, 16
        setb al
        mov ecx, r14d
        and cl, 15
        mov byte[rbp - 120], cl
        and al, byte[rbp - 184]
        or al, byte[rbp - 144]
        mov byte[rbp - 164], 1
        test al, 1
        jne objtool_LBB17_533
        test byte[rbp - 132], 1
        je objtool_LBB17_525
        cmp r14b, 16
        jb objtool_LBB17_533
        mov rax, qword[rbp - 64]
        mov rcx, qword[rbp - 112]
        cmp word[rax + rcx + 6], 0
        jne objtool_LBB17_528
        jmp objtool_LBB17_533
objtool_LBB17_525:
        cmp r14b, 16
        setb al
        and al, byte[rbp - 248]
        cmp al, 1
        jne objtool_LBB17_528
        mov rdi, r12
        lea rsi, [objtool_L_str_184]
        call starts
        test eax, eax
        jne objtool_LBB17_533
        mov rdi, r12
        lea rsi, [objtool_L_str_188]
        call starts
        test eax, eax
        jne objtool_LBB17_533
objtool_LBB17_528:
        test byte[rbp - 240], 1
        je objtool_LBB17_532
        cmp byte[rbp - 120], 4
        je objtool_LBB17_533
        cmp r14b, 15
        ja objtool_LBB17_532
        mov rdi, r12
        lea rsi, [objtool_L_str_189]
        call starts
        test eax, eax
        jne objtool_LBB17_533
objtool_LBB17_532:
        push 11
        pop rdi
        mov rsi, r12
        call find_rule
        test rax, rax
        setne byte[rbp - 164]
objtool_LBB17_533:
        mov rax, qword[rbp - 216]
        mov rcx, qword[rbp - 72]
        mov r14b, byte[rax + rcx]
        test r14b, r14b
        sete byte[rbp - 176]
        push 4
        pop rdi
        mov rsi, r12
        call find_rule
        test rax, rax
        setne r15b
        je objtool_LBB17_535
        test r14b, r14b
        jne objtool_LBB17_377
objtool_LBB17_535:
        cmp byte[rbp - 120], 4
        sete al
        test byte[rbp - 97], al
        jne objtool_LBB17_537
        push 5
        pop rdi
        mov rsi, r12
        call find_rule
        test rax, rax
        je objtool_LBB17_560
objtool_LBB17_537:
        xor r15d, r15d
objtool_LBB17_538:
        mov rdi, qword[rbp - 64]
        mov esi, dword[rbp - 80]
        call symbol_section
        test eax, eax
        je objtool_LBB17_540
        mov eax, eax
        mov rcx, qword[rbp - 56]
        cmp dword[rcx + 4*rax], 0
        je objtool_LBB17_542
objtool_LBB17_540:
        test r15d, r15d
        jne objtool_LBB17_542
        mov rdi, r13
        call reserve_name
        mov r14b, 1
        test eax, eax
        jne objtool_LBB17_544
        jmp objtool_LBB17_377
objtool_LBB17_542:
        test r14b, r14b
        jne objtool_LBB17_377
        xor r14d, r14d
objtool_LBB17_544:
        mov rax, qword[rbp - 64]
        mov rcx, qword[rbp - 112]
        add rax, rcx
        add rax, 4
        mov qword[rbp - 120], rax
        xor r15d, r15d
objtool_LBB17_545:
        cmp qword[rbp - 48], r15
        je objtool_LBB17_552
        test r14b, r14b
        je objtool_LBB17_548
        lea rax, [additions]
        mov rsi, qword[r15 + rax]
        mov rdi, r12
        call same
        test eax, eax
        jne objtool_LBB17_644
objtool_LBB17_548:
        lea rax, [additions]
        cmp dword[r15 + rax + 40], 0
        jne objtool_LBB17_551
        lea rax, [additions]
        mov rsi, qword[r15 + rax + 16]
        mov rdi, r13
        call same
        test eax, eax
        je objtool_LBB17_551
        lea rax, [additions]
        mov ecx, dword[rbp - 80]
        mov dword[r15 + rax + 40], ecx
objtool_LBB17_551:
        add r15, 48
        jmp objtool_LBB17_545
objtool_LBB17_552:
        test r14b, r14b
        je objtool_LBB17_559
        mov rax, qword[rbp - 120]
        movzx eax, byte[rax]
        mov r14d, eax
        shr r14d, 4
        mov rcx, qword[rbp - 64]
        mov rdx, qword[rbp - 112]
        movzx ecx, word[rcx + rdx + 6]
        test cx, cx
        je objtool_LBB17_568
        cmp cx, -14
        je objtool_LBB17_568
        mov ecx, eax
        and ecx, 15
        cmp ecx, 4
        je objtool_LBB17_568
        cmp ecx, 3
        je objtool_LBB17_568
        cmp al, 15
        ja objtool_LBB17_561
        push 8
        pop rdi
        mov rsi, r12
        call find_rule
        xor r13d, r13d
        test rax, rax
        setne r13b
        jmp objtool_LBB17_569
objtool_LBB17_559:
        mov rax, qword[rbp - 192]
        mov rcx, qword[rbp - 72]
        and dword[rax + 4*rcx], 0
        jmp objtool_LBB17_570
objtool_LBB17_560:
        mov al, byte[rbp - 176]
        and al, byte[rbp - 164]
        or r15b, al
        movzx r15d, r15b
        jmp objtool_LBB17_538
objtool_LBB17_561:
        lea eax, [r14 - 1]
        cmp eax, 1
        ja objtool_LBB17_568
        mov rax, qword[rbp - 64]
        mov rcx, qword[rbp - 112]
        mov r15b, byte[rax + rcx + 5]
        push 7
        pop rdi
        mov rsi, r12
        call find_rule
        xor r13d, r13d
        test rax, rax
        jne objtool_LBB17_569
        test byte[rbp - 131], 1
        je objtool_LBB17_565
        push 9
        pop rdi
        mov rsi, r12
        call find_rule
        test rax, rax
        je objtool_LBB17_569
objtool_LBB17_565:
        and r15b, 3
        dec r15b
        cmp r15b, 2
        setb al
        and al, byte[rbp - 130]
        mov ecx, eax
        or cl, byte[rbp - 129]
        test cl, 1
        je objtool_LBB17_567
        xor al, 1
        movzx r13d, al
        add r13d, r13d
        jmp objtool_LBB17_569
objtool_LBB17_567:
        push 10
        pop rdi
        mov rsi, r12
        call find_rule
        push 2
        pop rcx
        mov r13d, ecx
        test rax, rax
        jne objtool_LBB17_569
objtool_LBB17_568:
        mov r13d, r14d
objtool_LBB17_569:
        lea eax, [r13 + 1]
        mov rcx, qword[rbp - 192]
        mov rdx, qword[rbp - 72]
        mov dword[rcx + 4*rdx], eax
        cmp r13d, 1
        adc dword[rbp - 208], 0
objtool_LBB17_570:
        inc dword[rbp - 80]
        jmp objtool_LBB17_519
objtool_LBB17_571:
        mov byte[rbx + 2], r15b
        push 3
        pop rcx
objtool_LBB17_572:
        mov byte[rbx + rcx], al
objtool_LBB17_573:
        mov ebx, dword[original_count]
        cmp qword[rbp - 56], rbx
        jae objtool_LBB17_646
        mov rax, qword[coff_index]
        mov rcx, qword[rbp - 56]
        mov ebx, dword[rax + 4*rcx]
        test ebx, ebx
        je objtool_LBB17_608
        mov rdi, qword[source_bytes]
        mov r14d, dword[coff_header]
        lea rax, [rdi + r14]
        imul ecx, dword[rbp - 56], 40
        add ecx, -40
        cmp word[rcx + rax + 34], 0
        jne objtool_LBB17_330
        lea rdx, [rax + rcx]
        mov r15d, dword[rcx + rax + 36]
        mov esi, dword[input_size]
        mov qword[rbp - 48], rdx
        mov ecx, dword[rbp - 64]
        lea r8, [rbp - 224]
        lea r9, [rbp - 320]
        call relocation_table
        test eax, eax
        je objtool_LBB17_330
        add r14, qword[result_bytes]
        imul ebx, ebx, 40
        add ebx, -40
        add rbx, r14
        mov rdi, rbx
        mov rsi, qword[rbp - 48]
        push 40
        pop rdx
        call memcpy
        xor eax, eax
objtool_LBB17_578:
        cmp rax, 16
        je objtool_LBB17_580
        mov byte[rbx + rax + 20], 0
        inc rax
        jmp objtool_LBB17_578
objtool_LBB17_580:
        mov rax, r15
        test al, al
        js objtool_LBB17_587
        mov rax, qword[sections]
        mov r14, qword[rbp - 56]
        shl r14, 6
        mov rdi, qword[rax + r14 + 32]
        test rdi, rdi
        je objtool_LBB17_587
        mov eax, dword[rbp - 64]
        mov rcx, qword[rbp - 48]
        cmp dword[rcx + 20], eax
        jb objtool_LBB17_330
        call byte_size
        mov r12d, eax
        mov edi, eax
        push 4
        pop rsi
        call reserve
        test eax, eax
        js objtool_LBB17_330
        mov dword[rbx + 16], r12d
        test r12d, r12d
        je objtool_LBB17_586
        mov dword[rbx + 20], eax
objtool_LBB17_586:
        mov edi, eax
        add rdi, qword[result_bytes]
        mov rax, qword[payload]
        mov rcx, qword[rbp - 56]
        mov rsi, qword[rax + 8*rcx]
        mov rax, qword[sections]
        mov edx, dword[rax + r14 + 32]
        call copy_bytes
objtool_LBB17_587:
        cmp byte[all], 0
        jne objtool_LBB17_607
        mov eax, dword[rbp - 320]
        mov qword[rbp - 96], rax
        test eax, eax
        je objtool_LBB17_607
        mov eax, dword[reverse_group]
        or eax, dword[stride]
        jne objtool_LBB17_706
        mov rax, r15
        test al, al
        js objtool_LBB17_330
        shr r15d, 24
        and r15d, 1
        mov r13, r15
        mov rax, qword[rbp - 96]
        add r15d, eax
        imul rdi, r15, 10
        push 2
        pop rsi
        call reserve
        test eax, eax
        js objtool_LBB17_330
        mov r12d, eax
        mov edi, eax
        add rdi, qword[result_bytes]
        mov r14d, dword[rbp - 224]
        add r14, qword[source_bytes]
        imul rax, r13, 10
        mov rsi, r14
        sub rsi, rax
        imul edx, r15d, 10
        call memcpy
        mov dword[rbx + 24], r12d
        mov rax, qword[rbp - 48]
        movzx eax, word[rax + 32]
        mov word[rbx + 32], ax
        mov rax, qword[sections]
        mov rcx, qword[rbp - 56]
        shl rcx, 6
        add rax, rcx
        add rax, 32
        mov rcx, qword[required]
        imul rdx, qword[rbp - 96], 10
        xor esi, esi
objtool_LBB17_593:
        cmp rdx, rsi
        je objtool_LBB17_608
        mov edi, esi
        and edi, -2
        movzx r9d, word[r14 + rdi + 8]
        test r9d, r9d
        je objtool_LBB17_606
        mov r8d, dword[r14 + rdi + 4]
        push 8
        pop r10
        cmp r9d, 1
        je objtool_LBB17_602
        cmp r9d, 10
        je objtool_LBB17_600
        cmp r9d, 15
        jne objtool_LBB17_601
        test rsi, rsi
        je objtool_LBB17_330
        cmp word[r14 + rdi - 2], 14
        je objtool_LBB17_606
        jmp objtool_LBB17_330
objtool_LBB17_600:
        push 2
        pop r10
        jmp objtool_LBB17_602
objtool_LBB17_601:
        xor r10d, r10d
        cmp r9w, 12
        setne r10b
        lea r10, [r10 + 2*r10]
        inc r10
objtool_LBB17_602:
        cmp r8d, dword[rbp - 88]
        jae objtool_LBB17_330
        cmp r9w, 16
        ja objtool_LBB17_330
        mov edi, dword[r14 + rdi]
        add r10, rdi
        cmp r10, qword[rax]
        ja objtool_LBB17_330
        mov byte[rcx + r8], 1
objtool_LBB17_606:
        add rsi, 10
        jmp objtool_LBB17_593
objtool_LBB17_607:
        mov rcx, r15
        mov byte[rbx + 36], cl
        mov byte[rbx + 37], ch
        mov eax, ecx
        shr eax, 16
        mov byte[rbx + 38], al
        shr ecx, 24
        and cl, -2
        mov byte[rbx + 39], cl
objtool_LBB17_608:
        inc qword[rbp - 56]
        jmp objtool_LBB17_573
objtool_LBB17_609:
        mov rax, qword[rbp - 120]
        dec eax
        mov rcx, qword[rbp - 128]
        cmp byte[rcx + rax], 0
        jne objtool_LBB17_330
        jmp objtool_LBB17_491
objtool_LBB17_610:
        mov eax, dword[symcount]
        mov qword[rbp - 112], rax
        lea eax, [4*r13]
        mov qword[rbp - 96], rax
        mov eax, dword[strtab]
        mov qword[rbp - 152], rax
        push 1
        pop r15
        mov rax, qword[group_of]
        mov qword[rbp - 48], rax
objtool_LBB17_611:
        cmp r15, r13
        jae objtool_LBB17_712
        mov rax, r15
        shl rax, 6
        mov rcx, qword[rbp - 64]
        cmp dword[rcx + rax + 4], 17
        jne objtool_LBB17_643
        test r12b, r12b
        jne objtool_LBB17_38
        mov rcx, qword[rbp - 64]
        mov edx, dword[rbp - 120]
        cmp dword[rcx + rax + 40], edx
        jne objtool_LBB17_38
        mov rcx, qword[rbp - 64]
        mov esi, dword[rcx + rax + 44]
        test rsi, rsi
        je objtool_LBB17_38
        cmp esi, dword[rbp - 112]
        jae objtool_LBB17_38
        mov rcx, qword[rbp - 64]
        mov rcx, qword[rcx + rax + 32]
        mov qword[rbp - 72], rcx
        cmp rcx, 8
        jb objtool_LBB17_38
        mov rcx, qword[rbp - 72]
        cmp rcx, qword[rbp - 96]
        ja objtool_LBB17_38
        mov rcx, qword[rbp - 72]
        and ecx, 3
        jne objtool_LBB17_38
        mov rcx, qword[rbp - 64]
        cmp qword[rcx + rax + 56], 4
        jne objtool_LBB17_38
        mov rcx, qword[rbp - 64]
        cmp qword[rcx + rax + 48], 4
        jne objtool_LBB17_38
        mov rcx, qword[rbp - 64]
        test byte[rcx + rax + 24], 3
        jne objtool_LBB17_38
        mov rcx, qword[rbp - 64]
        cmp qword[rcx + rax + 8], 0
        jne objtool_LBB17_38
        mov rax, qword[rbp - 80]
        mov rax, qword[rax + 8*r15]
        mov qword[rbp - 128], rax
        cmp dword[rax], 1
        ja objtool_LBB17_38
        mov rax, qword[rbp - 80]
        mov rcx, qword[rbp - 56]
        mov r14, qword[rax + 8*rcx]
        imul rbx, rsi, 24
        mov rdi, r14
        call symbol_section
        mov dl, byte[r14 + rbx + 4]
        and dl, 15
        cmp dl, 4
        je objtool_LBB17_38
        mov r8, r14
        mov ecx, eax
        cmp eax, r13d
        jae objtool_LBB17_629
        cmp r15, rcx
        je objtool_LBB17_629
        mov rsi, rcx
        shl rsi, 6
        mov rdi, qword[rbp - 64]
        cmp dword[rdi + rsi + 4], 17
        je objtool_LBB17_38
objtool_LBB17_629:
        add r8, rbx
        mov rsi, qword[rbp - 80]
        mov rdi, qword[rbp - 152]
        mov rsi, qword[rsi + 8*rdi]
        mov edi, dword[r8]
        cmp byte[rsi + rdi], 0
        jne objtool_LBB17_634
        cmp dl, 3
        jne objtool_LBB17_38
        test eax, eax
        je objtool_LBB17_38
        cmp eax, r13d
        jae objtool_LBB17_38
        mov rax, qword[rbp - 88]
        mov rax, qword[rax + 8*rcx]
        cmp byte[rax], 0
        je objtool_LBB17_38
objtool_LBB17_634:
        push 4
        pop rax
objtool_LBB17_635:
        mov eax, eax
        cmp qword[rbp - 72], rax
        jbe objtool_LBB17_643
        mov rcx, qword[rbp - 128]
        mov ecx, dword[rcx + rax]
        cmp ecx, r13d
        jae objtool_LBB17_38
        cmp r15, rcx
        jae objtool_LBB17_38
        mov rdx, qword[rbp - 48]
        cmp dword[rdx + 4*rcx], 0
        jne objtool_LBB17_38
        mov rdx, rcx
        shl rdx, 6
        mov rsi, qword[rbp - 64]
        mov edx, dword[rsi + rdx + 4]
        cmp edx, 18
        ja objtool_LBB17_641
        mov esi, 393228
        bt esi, edx
        jb objtool_LBB17_38
objtool_LBB17_641:
        cmp edx, 1879002115
        je objtool_LBB17_38
        mov rdx, qword[rbp - 48]
        mov dword[rdx + 4*rcx], r15d
        add eax, 4
        jmp objtool_LBB17_635
objtool_LBB17_643:
        inc r15
        jmp objtool_LBB17_611
objtool_LBB17_644:
        lea rax, [objtool_L_str_190]
objtool_LBB17_645:
        mov qword[add_error], rax
        jmp objtool_LBB17_377
objtool_LBB17_646:
        xor ecx, ecx
        mov rax, qword[rbp - 72]
        cmp rax, 20
        setne cl
        shl ecx, 16
        add ecx, -2
        mov dword[rbp - 160], ecx
        lea ecx, [rax - 1]
        mov qword[rbp - 56], rcx
        add eax, -2
        mov qword[rbp - 48], rax
        mov al, byte[all]
        mov byte[rbp - 97], al
        xor eax, eax
        mov rcx, qword[required]
        mov qword[rbp - 192], rcx
objtool_LBB17_647:
        cmp dword[rbp - 88], eax
        jbe objtool_LBB17_664
        mov ecx, eax
        mov rdx, qword[rbp - 72]
        imul ecx, edx
        add rcx, qword[rbp - 112]
        cmp rdx, 20
        jne objtool_LBB17_650
        mov esi, dword[rcx + 12]
        jmp objtool_LBB17_651
objtool_LBB17_650:
        movzx esi, word[rcx + 12]
objtool_LBB17_651:
        mov rdx, qword[rbp - 56]
        movzx edx, byte[rcx + rdx]
        mov rdi, qword[rbp - 88]
        sub edi, eax
        cmp edi, edx
        jbe objtool_LBB17_330
        cmp esi, ebx
        jb objtool_LBB17_654
        cmp esi, dword[rbp - 160]
        jb objtool_LBB17_330
objtool_LBB17_654:
        mov rdi, qword[rbp - 48]
        cmp byte[rcx + rdi], 105
        jne objtool_LBB17_663
        test esi, esi
        jne objtool_LBB17_663
        cmp dword[rcx + 8], 0
        jne objtool_LBB17_663
        cmp edx, 1
        jne objtool_LBB17_330
        mov rsi, qword[rbp - 72]
        mov esi, dword[rcx + rsi]
        cmp esi, dword[rbp - 88]
        jae objtool_LBB17_330
        cmp esi, eax
        je objtool_LBB17_330
        mov rdi, qword[rbp - 72]
        mov ecx, dword[rcx + rdi + 4]
        add ecx, -5
        cmp ecx, -4
        jb objtool_LBB17_330
        test byte[rbp - 97], 1
        jne objtool_LBB17_663
        mov rcx, qword[rbp - 192]
        mov byte[rcx + rsi], 1
objtool_LBB17_663:
        add eax, edx
        inc eax
        jmp objtool_LBB17_647
objtool_LBB17_664:
        mov al, byte[debug]
        mov byte[rbp - 200], al
        mov al, byte[unused]
        mov cl, byte[locals]
        mov byte[rbp - 131], al
        or cl, al
        mov byte[rbp - 130], cl
        mov al, byte[temporary]
        mov byte[rbp - 129], al
        mov al, byte[keep_files]
        mov byte[rbp - 132], al
        mov rax, qword[coff_index]
        mov qword[rbp - 248], rax
        xor eax, eax
        mov qword[rbp - 64], rax
        mov rax, qword[sym_index]
        mov qword[rbp - 240], rax
        xor eax, eax
        mov qword[rbp - 176], rax
objtool_LBB17_665:
        mov rax, qword[rbp - 64]
        cmp eax, dword[rbp - 88]
        jae objtool_LBB17_760
        mov r13, qword[rbp - 64]
        mov rax, qword[rbp - 72]
        imul r13d, eax
        add r13, qword[rbp - 112]
        cmp rax, 20
        jne objtool_LBB17_668
        mov eax, dword[r13 + 12]
        jmp objtool_LBB17_669
objtool_LBB17_668:
        movzx eax, word[r13 + 12]
objtool_LBB17_669:
        mov dword[rbp - 96], eax
        mov rax, qword[rbp - 48]
        movzx eax, byte[r13 + rax]
        mov dword[rbp - 144], eax
        mov rax, qword[rbp - 56]
        movzx eax, byte[r13 + rax]
        mov qword[rbp - 184], rax
        mov rdi, r13
        mov rsi, qword[rbp - 128]
        mov rdx, qword[rbp - 120]
        lea rcx, [rbp - 320]
        call coff_symbol
        mov qword[rbp - 216], rax
        test rax, rax
        je objtool_LBB17_330
        mov rdi, qword[rbp - 216]
        call output_name
        test rax, rax
        je objtool_LBB17_330
        mov r12, rax
        mov al, 1
        mov dword[rbp - 164], eax
        test byte[rbp - 97], 1
        jne objtool_LBB17_683
        test byte[rbp - 200], 1
        je objtool_LBB17_675
        cmp dword[rbp - 144], 103
        je objtool_LBB17_683
        mov eax, dword[rbp - 96]
        cmp eax, dword[rbp - 160]
        je objtool_LBB17_683
objtool_LBB17_675:
        cmp dword[rbp - 144], 2
        je objtool_LBB17_677
        cmp dword[rbp - 144], 105
        jne objtool_LBB17_680
objtool_LBB17_677:
        cmp dword[rbp - 96], 0
        sete al
        and al, byte[rbp - 131]
        cmp al, 1
        jne objtool_LBB17_679
        cmp dword[r13 + 8], 0
        sete al
        mov dword[rbp - 164], eax
        jmp objtool_LBB17_683
objtool_LBB17_679:
        mov dword[rbp - 164], 0
        jmp objtool_LBB17_683
objtool_LBB17_680:
        test byte[rbp - 130], 1
        jne objtool_LBB17_683
        test byte[rbp - 129], 1
        je objtool_LBB17_677
        mov rdi, r12
        lea rsi, [objtool_L_str_184]
        call starts
        test eax, eax
        je objtool_LBB17_677
objtool_LBB17_683:
        mov ecx, dword[rbp - 64]
        mov rax, qword[rbp - 192]
        mov qword[rbp - 208], rcx
        mov r15b, byte[rax + rcx]
        test r15b, r15b
        sete byte[rbp - 232]
        push 4
        pop rdi
        mov rsi, r12
        call find_rule
        test rax, rax
        setne r14b
        je objtool_LBB17_685
        test r15b, r15b
        jne objtool_LBB17_330
objtool_LBB17_685:
        cmp dword[rbp - 144], 103
        sete al
        test byte[rbp - 132], al
        jne objtool_LBB17_687
        push 5
        pop rdi
        mov rsi, r12
        call find_rule
        test rax, rax
        je objtool_LBB17_705
objtool_LBB17_687:
        xor eax, eax
objtool_LBB17_688:
        cmp dword[rbp - 96], 0
        je objtool_LBB17_691
        cmp dword[rbp - 96], ebx
        jae objtool_LBB17_691
        mov ecx, dword[rbp - 96]
        mov rdx, qword[rbp - 248]
        cmp dword[rdx + 4*rcx], 0
        je objtool_LBB17_703
objtool_LBB17_691:
        test eax, eax
        jne objtool_LBB17_703
        mov rdi, qword[rbp - 216]
        call reserve_name
        test eax, eax
        je objtool_LBB17_330
        cmp dword[rbp - 184], 0
        je objtool_LBB17_702
        cmp byte[rbp - 144], 103
        je objtool_LBB17_702
        cmp dword[rbp - 96], ebx
        jae objtool_LBB17_699
        cmp dword[rbp - 96], 0
        je objtool_LBB17_699
        cmp byte[rbp - 144], 3
        jne objtool_LBB17_699
        cmp byte[rbp - 184], 1
        je objtool_LBB17_702
objtool_LBB17_699:
        cmp dword[rbp - 96], 0
        jne objtool_LBB17_330
        cmp byte[rbp - 144], 105
        jne objtool_LBB17_330
        cmp dword[r13 + 8], 0
        jne objtool_LBB17_330
objtool_LBB17_702:
        mov rax, qword[rbp - 176]
        mov rcx, qword[rbp - 240]
        mov rdx, qword[rbp - 208]
        mov dword[rcx + 4*rdx], eax
        mov rcx, qword[rbp - 184]
        add eax, ecx
        inc eax
        mov qword[rbp - 176], rax
        jmp objtool_LBB17_704
objtool_LBB17_703:
        test r15b, r15b
        jne objtool_LBB17_330
objtool_LBB17_704:
        mov rax, qword[rbp - 64]
        mov rcx, qword[rbp - 184]
        add eax, ecx
        inc eax
        mov qword[rbp - 64], rax
        jmp objtool_LBB17_665
objtool_LBB17_705:
        mov al, byte[rbp - 232]
        and al, byte[rbp - 164]
        or r14b, al
        movzx eax, r14b
        jmp objtool_LBB17_688
objtool_LBB17_706:
        lea rax, [objtool_L_str_183]
objtool_LBB17_707:
        mov qword[transform_error], rax
        jmp objtool_LBB17_330
objtool_LBB17_708:
        xor eax, eax
objtool_LBB17_709:
        cmp qword[rbp - 48], rax
        je objtool_LBB17_718
        lea rcx, [additions]
        cmp dword[rax + rcx + 40], 0
        je objtool_LBB17_737
        lea rcx, [additions]
        cmp dword[rax + rcx + 32], 16
        adc dword[rbp - 208], 0
        add rax, 48
        jmp objtool_LBB17_709
objtool_LBB17_712:
        mov rax, qword[rbp - 64]
        add rax, 68
        push 1
        pop rcx
objtool_LBB17_713:
        cmp rcx, r13
        jae objtool_LBB17_738
        mov rdx, qword[rbp - 48]
        mov edx, dword[rdx + 4*rcx]
        test edx, edx
        setne sil
        test byte[rax + 5], 2
        sete dil
        cmp dil, sil
        je objtool_LBB17_38
        cmp dword[rax], 4
        jne objtool_LBB17_717
        mov esi, dword[rax + 40]
        mov rdi, qword[rbp - 48]
        cmp edx, dword[rdi + 4*rsi]
        jne objtool_LBB17_38
objtool_LBB17_717:
        inc rcx
        add rax, 64
        jmp objtool_LBB17_713
objtool_LBB17_718:
        xor r15d, r15d
        push 1
        pop rax
        mov dword[rbp - 80], eax
        mov r13d, dword[rbp - 208]
        mov r14d, eax
objtool_LBB17_719:
        mov eax, dword[rbp - 80]
        cmp eax, dword[rbp - 96]
        ja objtool_LBB17_777
        xor r12d, r12d
objtool_LBB17_721:
        cmp qword[rbp - 48], r12
        je objtool_LBB17_726
        lea rax, [additions]
        mov ecx, dword[rbp - 80]
        cmp dword[r12 + rax + 40], ecx
        jne objtool_LBB17_725
        lea rax, [additions]
        mov rdi, qword[r12 + rax]
        call add_string
        test eax, eax
        js objtool_LBB17_377
        lea r10, [additions]
        mov esi, dword[r12 + r10 + 32]
        cmp esi, 16
        mov ecx, r13d
        sbb ecx, -1
        cmp esi, 16
        mov edx, r14d
        adc edx, 0
        cmp esi, 16
        mov edi, dword[r12 + r10 + 36]
        cmovae r14d, r13d
        cmp edi, 65280
        mov r8d, 65535
        cmovae edi, r8d
        push 1
        pop r8
        cmovae r15d, r8d
        mov dword[r12 + r10 + 44], r14d
        imul r8, r14, 24
        mov r9, qword[rbp - 200]
        sub eax, dword[r9]
        mov r9, qword[r12 + r10 + 24]
        mov dword[rbx + r8], eax
        mov byte[rbx + r8 + 4], sil
        test edi, edi
        mov eax, 65521
        cmove edi, eax
        mov byte[rbx + r8 + 5], 0
        mov word[rbx + r8 + 6], di
        mov qword[rbx + r8 + 8], r9
        and qword[rbx + r8 + 16], 0
        mov r13d, ecx
        mov r14d, edx
objtool_LBB17_725:
        add r12, 48
        jmp objtool_LBB17_721
objtool_LBB17_726:
        mov eax, dword[rbp - 80]
        cmp eax, dword[rbp - 96]
        je objtool_LBB17_736
        mov ecx, dword[rbp - 80]
        mov rax, qword[rbp - 192]
        mov qword[rbp - 72], rcx
        mov eax, dword[rax + 4*rcx]
        mov dword[rbp - 120], eax
        test eax, eax
        je objtool_LBB17_736
        imul rax, qword[rbp - 72], 24
        mov rdi, qword[rbp - 64]
        mov r12b, byte[rdi + rax + 4]
        mov cl, byte[rdi + rax + 5]
        mov byte[rbp - 144], cl
        movzx ecx, word[rdi + rax + 6]
        mov dword[rbp - 112], ecx
        movups xmm0, dqword[rdi + rax + 8]
        movaps dqword[rbp - 320], xmm0
        mov esi, dword[rbp - 80]
        call symbol_section
        test eax, eax
        je objtool_LBB17_730
        mov eax, eax
        mov rcx, qword[rbp - 56]
        mov ecx, dword[rcx + 4*rax]
        cmp ecx, 65280
        mov eax, 65535
        cmovae ecx, eax
        mov dword[rbp - 112], ecx
        push 1
        pop rax
        cmovae r15d, eax
objtool_LBB17_730:
        mov rdi, qword[rbp - 64]
        mov esi, dword[rbp - 80]
        call symbol_name
        mov rdi, rax
        call output_name
        test rax, rax
        je objtool_LBB17_377
        cmp byte[rax], 0
        je objtool_LBB17_733
        mov rdi, rax
        call add_string
        jmp objtool_LBB17_734
objtool_LBB17_733:
        mov rax, qword[rbp - 200]
        mov eax, dword[rax]
objtool_LBB17_734:
        test eax, eax
        js objtool_LBB17_377
        mov edi, dword[rbp - 120]
        dec edi
        and r12b, 15
        mov ecx, edi
        shl cl, 4
        mov rdx, qword[rbp - 200]
        sub eax, dword[rdx]
        or cl, r12b
        xor edx, edx
        xor esi, esi
        test edi, edi
        sete dl
        mov edi, r14d
        cmovne edi, r13d
        setne sil
        add r13d, esi
        add edx, r14d
        imul rsi, rdi, 24
        mov dword[rbx + rsi], eax
        mov byte[rbx + rsi + 4], cl
        mov al, byte[rbp - 144]
        mov byte[rbx + rsi + 5], al
        mov eax, dword[rbp - 112]
        mov word[rbx + rsi + 6], ax
        movaps xmm0, dqword[rbp - 320]
        movups dqword[rbx + rsi + 8], xmm0
        mov rax, qword[rbp - 192]
        mov rcx, qword[rbp - 72]
        mov dword[rax + 4*rcx], edi
        mov r14d, edx
objtool_LBB17_736:
        inc dword[rbp - 80]
        jmp objtool_LBB17_719
objtool_LBB17_737:
        lea rax, [objtool_L_str_191]
        jmp objtool_LBB17_645
objtool_LBB17_738:
        push 1
        pop rax
        mov qword[rbp - 48], rax
objtool_LBB17_739:
        cmp qword[rbp - 48], r13
        jae objtool_LBB17_214
        mov rax, qword[rbp - 48]
        shl rax, 6
        mov rcx, qword[rbp - 64]
        mov ecx, dword[rcx + rax + 4]
        cmp ecx, 4
        je objtool_LBB17_748
        cmp ecx, 1879002115
        jne objtool_LBB17_758
        test r12b, r12b
        jne objtool_LBB17_38
        mov rcx, qword[rbp - 64]
        mov edx, dword[rbp - 120]
        cmp dword[rcx + rax + 40], edx
        jne objtool_LBB17_38
        mov rcx, qword[rbp - 80]
        mov rdx, qword[rbp - 48]
        mov rbx, qword[rcx + 8*rdx]
        mov qword[rbp - 224], rbx
        mov rcx, qword[rbp - 64]
        add rbx, qword[rcx + rax + 32]
objtool_LBB17_745:
        cmp qword[rbp - 224], rbx
        jae objtool_LBB17_758
        lea rdi, [rbp - 224]
        mov rsi, rbx
        call addrsig_next
        test eax, eax
        je objtool_LBB17_38
        cmp eax, dword[rbp - 112]
        jb objtool_LBB17_745
        jmp objtool_LBB17_38
objtool_LBB17_748:
        test r12b, r12b
        jne objtool_LBB17_38
        mov rcx, qword[rbp - 64]
        mov edx, dword[rbp - 120]
        cmp dword[rcx + rax + 40], edx
        jne objtool_LBB17_38
        mov rdx, qword[rbp - 64]
        mov ecx, dword[rdx + rax + 44]
        shl rcx, 6
        mov edx, dword[rdx + rcx + 4]
        cmp edx, 16
        ja objtool_LBB17_759
        mov esi, 114946
        bt esi, edx
        jae objtool_LBB17_759
objtool_LBB17_752:
        mov rdx, qword[rbp - 64]
        mov rcx, qword[rdx + rcx + 32]
        mov qword[rbp - 72], rcx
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
        mov qword[rbp - 88], rax
objtool_LBB17_753:
        mov r15d, r15d
        cmp qword[rbp - 88], r15
        jbe objtool_LBB17_758
        imul r14, r15, 24
        mov rax, qword[rbp - 56]
        mov rbx, qword[rax + r14 + 8]
        mov edi, ebx
        call reloc_width
        shr rbx, 32
        cmp rbx, qword[rbp - 112]
        jae objtool_LBB17_38
        mov rcx, qword[rbp - 72]
        mov rdx, qword[rbp - 56]
        sub rcx, qword[rdx + r14]
        jb objtool_LBB17_38
        inc r15d
        cmp eax, 67108864
        ja objtool_LBB17_753
        mov eax, eax
        cmp rcx, rax
        jae objtool_LBB17_753
        jmp objtool_LBB17_38
objtool_LBB17_758:
        inc qword[rbp - 48]
        jmp objtool_LBB17_739
objtool_LBB17_759:
        cmp edx, 1879048193
        je objtool_LBB17_752
        jmp objtool_LBB17_38
objtool_LBB17_760:
        cmp dword[stride], 0
        je objtool_LBB17_763
        cmp dword[rbp - 176], 0
        je objtool_LBB17_763
        lea rax, [objtool_L_str_185]
        jmp objtool_LBB17_707
objtool_LBB17_763:
        mov rax, qword[rbp - 176]
        imul eax, dword[rbp - 72]
        mov qword[rbp - 64], rax
        lea edi, [rax + 4]
        push 4
        pop rsi
        call reserve
        mov dword[rbp - 96], eax
        test eax, eax
        js objtool_LBB17_330
        mov rbx, qword[result_bytes]
        mov rcx, qword[rbp - 80]
        mov edx, dword[rbp - 96]
        mov byte[rbx + rcx], dl
        mov byte[rbx + rcx + 1], dh
        mov eax, edx
        shr eax, 16
        mov byte[rbx + rcx + 2], al
        mov eax, edx
        mov esi, edx
        shr eax, 24
        mov byte[rbx + rcx + 3], al
        mov rdx, qword[rbp - 176]
        mov byte[rbx + rcx + 4], dl
        mov byte[rbx + rcx + 5], dh
        mov eax, edx
        shr eax, 16
        mov byte[rbx + rcx + 6], al
        mov eax, edx
        shr eax, 24
        mov byte[rbx + rcx + 7], al
        mov rax, qword[rbp - 64]
        add eax, esi
        mov qword[rbp - 64], rax
        push 1
        pop r12
        mov r14d, dword[original_count]
objtool_LBB17_765:
        mov eax, r14d
        cmp r12, rax
        jae objtool_LBB17_875
        mov rax, qword[coff_index]
        mov eax, dword[rax + 4*r12]
        test eax, eax
        je objtool_LBB17_776
        mov ecx, dword[coff_header]
        add rbx, rcx
        imul r13d, eax, 40
        add r13d, -40
        add r13, rbx
        mov edi, r12d
        call prefix_for
        mov rcx, qword[names]
        mov rdx, qword[rcx + 8*r12]
        mov rdi, r13
        mov rsi, rax
        mov rcx, qword[rbp - 64]
        push 1
        pop r8
        call coff_put_name
        test eax, eax
        je objtool_LBB17_330
        mov r14d, dword[original_count]
        mov rbx, qword[result_bytes]
        mov esi, dword[used]
        mov ecx, dword[coff_header]
        add ecx, dword[rbp - 152]
        mov rdi, rbx
        mov rdx, r13
        lea r8, [rbp - 320]
        lea r9, [rbp - 224]
        call relocation_table
        test eax, eax
        je objtool_LBB17_330
        mov edx, dword[rbp - 224]
        mov eax, dword[rbp - 320]
        add rax, rbx
        mov rcx, qword[sym_index]
        imul rdx, rdx, 10
        xor esi, esi
objtool_LBB17_770:
        cmp rdx, rsi
        je objtool_LBB17_776
        mov edi, esi
        and edi, -2
        movzx r8d, word[rax + rdi + 8]
        test r8d, r8d
        je objtool_LBB17_775
        cmp r8d, 15
        je objtool_LBB17_775
        mov r8d, dword[rax + rdi + 4]
        mov r8d, dword[rcx + 4*r8]
        cmp r8d, dword[rbp - 176]
        jae objtool_LBB17_330
        mov dword[rax + rdi + 4], r8d
objtool_LBB17_775:
        add rsi, 10
        jmp objtool_LBB17_770
objtool_LBB17_776:
        inc r12
        jmp objtool_LBB17_765
objtool_LBB17_777:
        mov eax, dword[used]
        mov rcx, qword[rbp - 200]
        sub rax, qword[rcx]
        mov rcx, qword[rbp - 88]
        mov rdx, qword[rbp - 232]
        mov qword[rcx + rdx + 32], rax
        imul eax, r13d, 24
        mov rdx, qword[rbp - 152]
        shl rdx, 6
        mov qword[rcx + rdx + 32], rax
        mov eax, dword[rbp - 208]
        mov dword[rcx + rdx + 44], eax
        test r15d, r15d
        je objtool_LBB17_781
        mov eax, dword[shndx]
        test rax, rax
        je objtool_LBB17_377
        mov rcx, qword[rbp - 160]
        cmp ecx, dword[sec_count]
        jae objtool_LBB17_377
        mov rcx, qword[rbp - 160]
        mov rdi, qword[rbp - 56]
        mov dword[rdi + 4*rax], ecx
        mov eax, ecx
        inc ecx
        shl rax, 6
        mov edx, r13d
        shl rdx, 2
        mov rsi, qword[rbp - 128]
        mov esi, dword[rdi + 4*rsi]
        mov rdi, 77309411328
        mov r8, qword[rbp - 88]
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
        mov qword[rbp - 160], rax
objtool_LBB17_781:
        cmp dword[stride], 0
        je objtool_LBB17_786
        cmp dword[input_format], 1
        je objtool_LBB17_786
        mov rax, qword[new_index]
        mov rcx, qword[rbp - 128]
        mov ecx, dword[rax + 4*rcx]
        mov rdx, qword[new_sections]
        mov qword[rbp - 72], rdx
        test rcx, rcx
        je objtool_LBB17_787
        shl rcx, 6
        mov rdx, qword[rbp - 72]
        cmp qword[rdx + rcx + 32], 25
        jb objtool_LBB17_787
        lea rax, [objtool_L_str_185]
objtool_LBB17_511:
        mov qword[transform_error], rax
        jmp objtool_LBB17_377
objtool_LBB17_786:
        mov rax, qword[new_sections]
        mov qword[rbp - 72], rax
        mov rax, qword[new_index]
objtool_LBB17_787:
        mov ecx, dword[shstrings]
        mov ebx, dword[rax + 4*rcx]
        cmp ecx, dword[strtab]
        jne objtool_LBB17_789
        mov rcx, qword[rbp - 128]
        cmp dword[rax + 4*rcx], 0
        jne objtool_LBB17_790
objtool_LBB17_789:
        mov eax, dword[used]
        mov rcx, rbx
        shl rcx, 6
        mov rdx, qword[rbp - 72]
        mov qword[rdx + rcx + 24], rax
        lea rdi, [objtool_L_str_159]
        call add_string
        test eax, eax
        js objtool_LBB17_377
objtool_LBB17_790:
        shl rbx, 6
        mov rax, qword[rbp - 72]
        mov qword[rbp - 128], rbx
        add rax, rbx
        add rax, 24
        mov qword[rbp - 48], rax
        push 1
        pop r14
        mov eax, dword[sec_count]
        mov dword[rbp - 88], eax
objtool_LBB17_791:
        mov eax, dword[rbp - 88]
        cmp r14, rax
        jae objtool_LBB17_813
        mov rax, qword[new_index]
        mov eax, dword[rax + 4*r14]
        mov qword[rbp - 56], rax
        test rax, rax
        je objtool_LBB17_806
        mov r12, qword[sections]
        mov rax, r14
        shl rax, 6
        cmp dword[r12 + rax + 4], 4
        mov ebx, r14d
        jne objtool_LBB17_795
        mov ebx, dword[r12 + rax + 44]
objtool_LBB17_795:
        mov edi, ebx
        call prefix_for
        mov r15, rax
        mov r13d, ebx
        cmp r14, r13
        jne objtool_LBB17_797
objtool_LBB17_796:
        mov rbx, qword[names]
        mov rsi, qword[rbx + 8*r14]
        mov rdi, r15
        call add_prefixed
        mov dword[rbp - 80], eax
        jmp objtool_LBB17_802
objtool_LBB17_797:
        test r15, r15
        je objtool_LBB17_799
        cmp byte[r15], 0
        jne objtool_LBB17_800
objtool_LBB17_799:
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
        je objtool_LBB17_796
objtool_LBB17_800:
        push 5
        pop rdi
        push 1
        pop rsi
        call reserve
        mov dword[rbp - 80], eax
        test eax, eax
        js objtool_LBB17_377
        mov eax, dword[sec_count]
        mov dword[rbp - 88], eax
        mov edi, dword[rbp - 80]
        add rdi, qword[result_bytes]
        lea rsi, [objtool_L_str_187]
        push 5
        pop rdx
        call memcpy
        mov rbx, qword[names]
        mov rsi, qword[rbx + 8*r13]
        mov rdi, r15
        call add_prefixed
objtool_LBB17_802:
        test eax, eax
        js objtool_LBB17_377
        mov eax, dword[original_count]
        cmp r14, rax
        jae objtool_LBB17_807
        mov rax, qword[new_sections]
        mov qword[rbp - 64], rax
objtool_LBB17_805:
        mov rax, qword[rbp - 48]
        mov ecx, dword[rbp - 80]
        sub ecx, dword[rax]
        mov rax, qword[rbp - 56]
        shl rax, 6
        mov rdx, qword[rbp - 64]
        mov dword[rdx + rax], ecx
objtool_LBB17_806:
        inc r14
        jmp objtool_LBB17_791
objtool_LBB17_807:
        mov eax, dword[shndx]
        cmp r14, rax
        je objtool_LBB17_810
        mov rcx, qword[new_index]
        cmp dword[rcx + 4*rax], 0
        je objtool_LBB17_810
        mov rdi, qword[rbx + 8*r14]
        mov rsi, qword[rbx + 8*rax]
        call same
        test eax, eax
        jne objtool_LBB17_377
objtool_LBB17_810:
        mov r13, qword[result_bytes]
        mov rax, qword[new_sections]
        mov qword[rbp - 64], rax
        lea r12, [rax + 64]
        xor r15d, r15d
objtool_LBB17_811:
        inc r15
        cmp r15, qword[rbp - 56]
        jae objtool_LBB17_805
        mov rdi, qword[rbx + 8*r14]
        mov rax, qword[rbp - 48]
        mov rax, qword[rax]
        add rax, r13
        mov esi, dword[r12]
        add r12, 64
        add rsi, rax
        call same
        test eax, eax
        je objtool_LBB17_811
        jmp objtool_LBB17_377
objtool_LBB17_813:
        mov eax, dword[used]
        mov rcx, qword[rbp - 48]
        sub rax, qword[rcx]
        mov rcx, qword[rbp - 72]
        mov rdx, qword[rbp - 128]
        mov qword[rcx + rdx + 32], rax
        push 1
        pop rax
        mov qword[rbp - 48], rax
objtool_LBB17_814:
        mov eax, dword[rbp - 88]
        cmp qword[rbp - 48], rax
        jae objtool_LBB17_869
        mov rax, qword[new_index]
        mov rcx, qword[rbp - 48]
        mov ebx, dword[rax + 4*rcx]
        test rbx, rbx
        je objtool_LBB17_826
        mov eax, dword[strtab]
        cmp qword[rbp - 48], rax
        je objtool_LBB17_826
        mov eax, dword[shstrings]
        cmp qword[rbp - 48], rax
        je objtool_LBB17_826
        mov r14, qword[new_sections]
        shl rbx, 6
        mov eax, dword[r14 + rbx + 4]
        cmp eax, 8
        je objtool_LBB17_821
        mov edi, 0
        cmp eax, 1879002115
        je objtool_LBB17_822
        mov rdi, qword[r14 + rbx + 32]
        jmp objtool_LBB17_822
objtool_LBB17_821:
        xor edi, edi
objtool_LBB17_822:
        mov rsi, qword[r14 + rbx + 48]
        call reserve
        test eax, eax
        js objtool_LBB17_377
        mov r12d, eax
        mov eax, eax
        mov qword[r14 + rbx + 24], rax
        add rax, qword[result_bytes]
        mov qword[rbp - 56], rax
        mov eax, dword[symtab]
        cmp qword[rbp - 48], rax
        jne objtool_LBB17_827
        mov rsi, qword[new_symbols]
objtool_LBB17_825:
        mov rdx, qword[r14 + rbx + 32]
        mov rdi, qword[rbp - 56]
        call memcpy
objtool_LBB17_826:
        inc qword[rbp - 48]
        mov eax, dword[sec_count]
        mov dword[rbp - 88], eax
        jmp objtool_LBB17_814
objtool_LBB17_827:
        mov ecx, dword[shndx]
        cmp qword[rbp - 48], rcx
        jne objtool_LBB17_831
        mov rcx, qword[r14 + rbx + 32]
        xor edx, edx
objtool_LBB17_829:
        cmp rcx, rdx
        je objtool_LBB17_837
        mov rsi, qword[rbp - 56]
        mov byte[rsi + rdx], 0
        inc rdx
        jmp objtool_LBB17_829
objtool_LBB17_831:
        lea rax, [r14 + rbx]
        add rax, 4
        mov eax, dword[rax]
        cmp eax, 1879002115
        je objtool_LBB17_848
        cmp eax, 17
        je objtool_LBB17_855
        cmp eax, 4
        jne objtool_LBB17_861
        mov rax, qword[payload]
        mov rcx, qword[rbp - 48]
        mov r12, qword[rax + 8*rcx]
        add rbx, r14
        add rbx, 32
        xor r14d, r14d
        mov r13, qword[sym_index]
        xor eax, eax
objtool_LBB17_835:
        mov r15d, eax
        mov rax, qword[rbx]
        xor edx, edx
        push 24
        pop rcx
        div rcx
        cmp rax, r15
        jbe objtool_LBB17_826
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
        add rdi, qword[rbp - 56]
        lea rsi, [rbp - 320]
        push 24
        pop rdx
        call memcpy
        lea eax, [r15 + 1]
        add r14d, 24
        jmp objtool_LBB17_835
objtool_LBB17_837:
        mov rcx, qword[payload]
        mov rax, qword[rcx + 8*rax]
        mov qword[rbp - 88], rax
        mov r14d, dword[symcount]
        mov rbx, qword[sym_index]
        mov r15, qword[new_symbols]
        mov rax, qword[new_index]
        mov qword[rbp - 80], rax
        push 1
        pop r12
objtool_LBB17_838:
        cmp r12, r14
        jae objtool_LBB17_843
        mov r13d, dword[rbx + 4*r12]
        test r13, r13
        je objtool_LBB17_842
        imul rax, r13, 24
        cmp word[r15 + rax + 6], -1
        jne objtool_LBB17_842
        shl r13d, 2
        mov rdi, qword[rbp - 88]
        mov esi, r12d
        call symbol_section
        mov eax, eax
        mov rcx, qword[rbp - 80]
        mov eax, dword[rcx + 4*rax]
        mov rcx, qword[rbp - 56]
        mov dword[rcx + r13], eax
objtool_LBB17_842:
        inc r12
        jmp objtool_LBB17_838
objtool_LBB17_843:
        mov eax, dword[add_count]
        imul rax, rax, 48
        xor ecx, ecx
objtool_LBB17_844:
        cmp rax, rcx
        je objtool_LBB17_826
        lea rdx, [additions]
        mov edx, dword[rcx + rdx + 36]
        cmp edx, 65280
        jb objtool_LBB17_847
        lea rsi, [additions]
        mov esi, dword[rcx + rsi + 44]
        shl esi, 2
        mov rdi, qword[rbp - 56]
        mov dword[rdi + rsi], edx
objtool_LBB17_847:
        add rcx, 48
        jmp objtool_LBB17_844
objtool_LBB17_848:
        mov rax, qword[payload]
        mov rcx, qword[rbp - 48]
        mov rax, qword[rax + 8*rcx]
        mov qword[rbp - 320], rax
        add rbx, r14
        add rbx, 32
        mov r13, qword[rbx]
        add r13, rax
objtool_LBB17_849:
        cmp rax, r13
        jae objtool_LBB17_868
        mov r14, qword[sym_index]
        lea rdi, [rbp - 320]
        mov rsi, r13
        call addrsig_next
        mov eax, eax
        mov r14d, dword[r14 + 4*rax]
objtool_LBB17_851:
        test r14d, r14d
        je objtool_LBB17_854
        push 1
        pop rdi
        mov rsi, rdi
        call reserve
        test eax, eax
        js objtool_LBB17_377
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
        jmp objtool_LBB17_851
objtool_LBB17_854:
        mov rax, qword[rbp - 320]
        jmp objtool_LBB17_849
objtool_LBB17_855:
        mov rax, qword[sym_index]
        mov ecx, dword[r14 + rbx + 44]
        mov eax, dword[rax + 4*rcx]
        mov dword[r14 + rbx + 44], eax
        test eax, eax
        je objtool_LBB17_377
        mov r12, qword[payload]
        mov r15, qword[rbp - 48]
        mov rsi, qword[r12 + 8*r15]
        mov rdi, qword[rbp - 56]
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
objtool_LBB17_857:
        mov esi, esi
        mov edi, edx
        cmp qword[rax], rsi
        jbe objtool_LBB17_865
        mov r8, qword[rbp - 48]
        mov r8, qword[r12 + 8*r8]
        mov r8d, dword[r8 + rsi]
        mov r8d, dword[rcx + 4*r8]
        test r8d, r8d
        je objtool_LBB17_860
        mov r9, qword[rbp - 56]
        mov dword[r9 + rdi], r8d
        add edx, 4
objtool_LBB17_860:
        add esi, 4
        jmp objtool_LBB17_857
objtool_LBB17_861:
        mov ecx, dword[reverse_group]
        or ecx, dword[stride]
        je objtool_LBB17_866
        cmp eax, 1
        jne objtool_LBB17_866
        mov ecx, dword[original_count]
        cmp qword[rbp - 48], rcx
        jae objtool_LBB17_866
        mov rax, qword[payload]
        mov rcx, qword[rbp - 48]
        mov rsi, qword[rax + 8*rcx]
        mov rax, qword[sections]
        shl rcx, 6
        mov edx, dword[rax + rcx + 32]
        mov rdi, qword[rbp - 56]
        call copy_bytes
        jmp objtool_LBB17_826
objtool_LBB17_865:
        cmp qword[r14 + rbx + 32], rdi
        je objtool_LBB17_826
        jmp objtool_LBB17_377
objtool_LBB17_866:
        cmp eax, 8
        je objtool_LBB17_826
        mov rax, qword[payload]
        mov rcx, qword[rbp - 48]
        mov rsi, qword[rax + 8*rcx]
        jmp objtool_LBB17_825
objtool_LBB17_868:
        mov eax, dword[used]
        sub eax, r12d
        mov qword[rbx], rax
        jmp objtool_LBB17_826
objtool_LBB17_869:
        mov rbx, qword[rbp - 160]
        shl ebx, 6
        push 8
        pop rsi
        mov rdi, rbx
        call reserve
        test eax, eax
        js objtool_LBB17_377
        mov r15d, eax
        mov qword[hdr+40], r15
        mov rax, qword[new_index]
        mov ecx, dword[shstrings]
        mov eax, dword[rax + 4*rcx]
        cmp eax, 65280
        mov ecx, 65535
        cmovb ecx, eax
        mov word[hdr+62], cx
        mov r12, qword[new_sections]
        cmp cx, -1
        jne objtool_LBB17_872
        mov dword[r12 + 40], eax
objtool_LBB17_872:
        xor eax, eax
        mov rcx, qword[rbp - 160]
        cmp ecx, 65280
        cmovb eax, ecx
        mov word[hdr+60], ax
        test ax, ax
        jne objtool_LBB17_874
        mov eax, dword[rbp - 160]
        mov qword[r12 + 32], rax
objtool_LBB17_874:
        mov r14, qword[result_bytes]
        lea rsi, [hdr]
        push 64
        pop rdx
        mov rdi, r14
        call memcpy
        add r15, r14
        mov rdi, r15
        mov rsi, r12
        mov rdx, rbx
        call memcpy
        jmp objtool_LBB17_238
objtool_LBB17_875:
        mov eax, dword[rbp - 96]
        mov qword[rbp - 184], rax
        xor eax, eax
objtool_LBB17_876:
        mov qword[rbp - 80], rax
        mov rax, qword[rbp - 80]
        cmp eax, dword[rbp - 88]
        jae objtool_LBB17_909
        mov rbx, qword[rbp - 80]
        mov rax, qword[rbp - 72]
        imul ebx, eax
        add rbx, qword[rbp - 112]
        cmp rax, 20
        jne objtool_LBB17_879
        mov eax, dword[rbx + 12]
        jmp objtool_LBB17_880
objtool_LBB17_879:
        movzx eax, word[rbx + 12]
objtool_LBB17_880:
        mov dword[rbp - 152], eax
        mov rax, qword[rbp - 56]
        movzx eax, byte[rbx + rax]
        mov qword[rbp - 96], rax
        mov rax, qword[sym_index]
        mov ecx, dword[rbp - 80]
        mov r13d, dword[rax + 4*rcx]
        cmp r13d, dword[rbp - 176]
        jae objtool_LBB17_906
        mov rax, qword[rbp - 48]
        mov r15b, byte[rbx + rax]
        mov rax, qword[result_bytes]
        add rax, qword[rbp - 184]
        mov rcx, qword[rbp - 72]
        imul r13d, ecx
        add r13, rax
        mov r14, qword[rbp - 96]
        lea edx, [r14 + 1]
        imul edx, ecx
        mov rdi, r13
        mov rsi, rbx
        call memcpy
        mov rdi, rbx
        mov rsi, qword[rbp - 128]
        mov rdx, qword[rbp - 120]
        lea rcx, [rbp - 320]
        call coff_symbol
        mov r12, rax
        mov rdi, rax
        call output_name
        mov rbx, rax
        test r14d, r14d
        setne al
        mov byte[rbp - 160], r15b
        cmp r15b, 3
        sete r14b
        and r14b, al
        mov eax, dword[rbp - 152]
        mov qword[rbp - 144], rax
        cmp r14b, 1
        jne objtool_LBB17_884
        cmp qword[symbol_prefix], 0
        jne objtool_LBB17_884
        push 6
        pop rdi
        mov rsi, r12
        call find_rule
        test rax, rax
        je objtool_LBB17_907
objtool_LBB17_884:
        xor esi, esi
objtool_LBB17_885:
        test rbx, rbx
        je objtool_LBB17_330
        mov rdi, r13
        mov rdx, rbx
        mov rcx, qword[rbp - 64]
        xor r8d, r8d
        call coff_put_name
        test eax, eax
        je objtool_LBB17_330
        cmp byte[rbp - 96], 0
        je objtool_LBB17_891
        cmp byte[rbp - 160], 105
        jne objtool_LBB17_891
        mov rax, qword[sym_index]
        mov rcx, qword[rbp - 72]
        mov ecx, dword[r13 + rcx]
        mov eax, dword[rax + 4*rcx]
        cmp eax, dword[rbp - 176]
        jae objtool_LBB17_330
        mov rcx, qword[rbp - 72]
        mov dword[r13 + rcx], eax
objtool_LBB17_891:
        cmp dword[rbp - 152], 0
        je objtool_LBB17_906
        mov ecx, dword[original_count]
        cmp dword[rbp - 152], ecx
        jae objtool_LBB17_906
        mov rax, qword[coff_index]
        mov rdx, qword[rbp - 144]
        mov edx, dword[rax + 4*rdx]
        cmp dword[rbp - 72], 20
        jne objtool_LBB17_895
        mov esi, edx
        shr esi, 16
        mov byte[r13 + 14], sil
        mov esi, edx
        shr esi, 24
        mov byte[r13 + 15], sil
objtool_LBB17_895:
        mov word[r13 + 12], dx
        test r14b, r14b
        je objtool_LBB17_906
        mov edx, dword[coff_header]
        add rdx, qword[result_bytes]
        mov rsi, qword[rbp - 144]
        imul esi, dword[rax + 4*rsi], 40
        add esi, -40
        movzx edx, word[rsi + rdx + 32]
        mov rsi, qword[rbp - 72]
        mov word[r13 + rsi + 4], dx
        movzx edx, word[r13 + rsi + 12]
        cmp rsi, 20
        jne objtool_LBB17_898
        mov rsi, qword[rbp - 72]
        movzx esi, word[r13 + rsi + 16]
        shl esi, 16
        or edx, esi
objtool_LBB17_898:
        mov rsi, qword[rbp - 72]
        mov sil, byte[r13 + rsi + 14]
        cmp sil, 5
        je objtool_LBB17_900
        cmp edx, dword[rbp - 152]
        jne objtool_LBB17_906
objtool_LBB17_900:
        test edx, edx
        je objtool_LBB17_330
        cmp edx, ecx
        jae objtool_LBB17_330
        cmp edx, dword[rbp - 152]
        sete dil
        cmp sil, 5
        sete sil
        mov ecx, edx
        mov edx, dword[rax + 4*rcx]
        test edx, edx
        je objtool_LBB17_330
        and sil, dil
        jne objtool_LBB17_330
        mov rsi, qword[rbp - 72]
        mov word[r13 + rsi + 12], dx
        cmp rsi, 20
        jne objtool_LBB17_906
        movzx eax, word[rax + 4*rcx + 2]
        mov rcx, qword[rbp - 72]
        mov word[r13 + rcx + 16], ax
objtool_LBB17_906:
        mov rax, qword[rbp - 80]
        mov rcx, qword[rbp - 96]
        add eax, ecx
        inc eax
        jmp objtool_LBB17_876
objtool_LBB17_907:
        mov rax, qword[coff_original]
        mov rcx, qword[rbp - 144]
        mov rsi, qword[rax + 8*rcx]
        mov rdi, r12
        call same
        test eax, eax
        je objtool_LBB17_884
        mov rax, qword[names]
        mov rcx, qword[rbp - 144]
        mov rbx, qword[rax + 8*rcx]
        mov edi, dword[rbp - 152]
        call prefix_for
        mov rsi, rax
        jmp objtool_LBB17_885
objtool_LBB17_909:
        mov rax, qword[result_bytes]
        mov rsi, qword[rbp - 64]
        mov ecx, esi
        mov edx, dword[used]
        sub edx, esi
        mov dword[rax + rcx], edx
        jmp objtool_LBB17_238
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
        lea rsi, [objtool_L_str_111]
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
        lea rsi, [objtool_L_str_126]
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
        mov r12d, dword[archive+24]
        mov r14d, dword[archive+40]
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
        mov esi, dword[archive+36]
        lea rcx, [archive]
        mov eax, esi
objtool_LBB30_1:
        cmp edx, eax
        jae objtool_LBB30_5
        lea r8d, [rax + rdx]
        shr r8d, 1
        imul r9, r8, 36
        cmp dword[r9 + rcx + 76], edi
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
        cmp dword[rdx + rcx + 76], edi
        jne objtool_LBB30_8
        mov byte[rdx + rcx + 109], 1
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
ar_sort:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov rbx, rdx
        mov r15d, esi
        mov r14, rdi
        mov r12d, esi
        shr r12d, 1
objtool_LBB32_1:
        dec r12d
        cmp r12d, -1
        je objtool_LBB32_2
        mov rdi, r14
        mov esi, r12d
        mov edx, r15d
        mov rcx, rbx
        call ar_sift
        jmp objtool_LBB32_1
objtool_LBB32_2:
        mov r15d, r15d
objtool_LBB32_3:
        cmp r15, 2
        jb objtool_LBB32_5
        mov rax, qword[r14]
        dec r15
        mov ecx, r15d
        mov rdx, qword[r14 + 8*rcx]
        mov qword[r14], rdx
        mov qword[r14 + 8*rcx], rax
        mov rdi, r14
        xor esi, esi
        mov edx, r15d
        mov rcx, rbx
        call ar_sift
        jmp objtool_LBB32_3
objtool_LBB32_5:
        pop rbx
        pop r12
        pop r14
        pop r15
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
ar_export:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 40
        mov dword[rbp - 44], r8d
        mov rbx, rcx
        mov r15, rdx
        mov qword[rbp - 64], rsi
        mov qword[rbp - 56], rdi
        mov r14d, dword[rbp + 16]
        mov qword[rbp - 72], r9
        mov rdi, r9
        call length
        mov esi, r14d
        mov r12d, eax
        test r14d, r14d
        push 6
        pop r13
        cmove r13d, r14d
        lea r14d, [r12 + r13]
        inc r14d
        mov ecx, 67108864
        sub ecx, dword[rbx]
        xor eax, eax
        cmp r14d, ecx
        ja objtool_LBB35_5
        mov ecx, dword[r15]
        cmp rcx, 8388608
        je objtool_LBB35_5
        inc r12d
        lea eax, [rcx + 1]
        mov dword[r15], eax
        mov eax, dword[rbx]
        mov rdx, qword[rbp - 56]
        mov dword[rdx + 8*rcx], eax
        mov eax, dword[rbp - 44]
        mov dword[rdx + 8*rcx + 4], eax
        test esi, esi
        mov r15, qword[rbp - 64]
        je objtool_LBB35_4
        mov edi, dword[rbx]
        add rdi, r15
        lea rsi, [objtool_L_str_135]
        push 6
        pop rdx
        call memcpy
objtool_LBB35_4:
        mov eax, dword[rbx]
        add r15, rax
        mov edi, r13d
        add rdi, r15
        mov edx, r12d
        mov rsi, qword[rbp - 72]
        call memcpy
        add dword[rbx], r14d
        push 1
        pop rax
objtool_LBB35_5:
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
coff_symbol:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rax, rdi
        cmp dword[rdi], 0
        je objtool_LBB36_2
        mov rbx, rcx
        push 8
        pop rdx
        mov rdi, rcx
        mov rsi, rax
        call memcpy
        mov byte[rbx + 8], 0
        jmp objtool_LBB36_3
objtool_LBB36_2:
        mov eax, dword[rax + 4]
        add rsi, rax
        xor ecx, ecx
        cmp eax, edx
        cmovae rsi, rcx
        cmp eax, 4
        cmovb rsi, rcx
        mov rbx, rsi
objtool_LBB36_3:
        mov rax, rbx
        add rsp, 8
        pop rbx
        pop rbp
        ret
ar_store:
        push rbp
        mov rbp, rsp
        test edx, edx
        je objtool_LBB37_3
        mov dword[rdi], ecx
        cmp esi, 8
        jne objtool_LBB37_6
        and dword[rdi + 4], 0
        jmp objtool_LBB37_6
objtool_LBB37_3:
        cmp esi, 8
        jne objtool_LBB37_5
        and dword[rdi], 0
objtool_LBB37_5:
        mov eax, esi
        bswap ecx
        mov dword[rdi + rax - 4], ecx
objtool_LBB37_6:
        pop rbp
        ret
section_tables:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov ebx, dword[sec_count]
        mov eax, dword[add_count]
        cmp byte[editing], 0
        jne objtool_LBB38_2
        test eax, eax
        je objtool_LBB38_3
objtool_LBB38_2:
        xor ecx, ecx
        test eax, eax
        setne cl
        lea eax, [rcx + 2*rcx]
        add eax, ebx
        add eax, dword[rule_count]
        mov ecx, 1048576
        cmp eax, ecx
        cmovae eax, ecx
        mov ebx, eax
objtool_LBB38_3:
        imul edi, ebx, 161
        call section_workspace
        test eax, eax
        je objtool_LBB38_4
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
objtool_LBB38_6:
        cmp rdi, 64
        je objtool_LBB38_8
        mov byte[rsi + rdi], 0
        inc rdi
        jmp objtool_LBB38_6
objtool_LBB38_8:
        lea rcx, [rcx + 8*rcx]
        xor esi, esi
objtool_LBB38_9:
        cmp rcx, rsi
        je objtool_LBB38_11
        mov byte[rdx + rsi], 0
        inc rsi
        jmp objtool_LBB38_9
objtool_LBB38_11:
        and qword[rax], 0
        push 1
        pop rax
        jmp objtool_LBB38_12
objtool_LBB38_4:
        xor eax, eax
objtool_LBB38_12:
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
        jb objtool_LBB39_5
        xor ebx, ebx
        cmp edi, 169449922
        ja objtool_LBB39_6
        mov rax, qword[section_workspace.large]
        test rax, rax
        jne objtool_LBB39_4
        mov edi, 169449922
        call workspace
        mov qword[section_workspace.large], rax
        test rax, rax
        je objtool_LBB39_6
objtool_LBB39_4:
        mov qword[sections], rax
objtool_LBB39_5:
        mov ebx, r14d
objtool_LBB39_6:
        mov eax, ebx
        pop rbx
        pop r14
        pop rbp
        ret
strings:
        xor eax, eax
        cmp dword[sec_count], edi
        jbe objtool_LBB40_6
        push rbp
        mov rbp, rsp
        mov rdx, qword[sections]
        mov ecx, edi
        mov rsi, rcx
        shl rsi, 6
        cmp dword[rdx + rsi + 4], 3
        jne objtool_LBB40_5
        mov rdx, qword[rdx + rsi + 32]
        test rdx, rdx
        je objtool_LBB40_5
        mov rsi, qword[payload]
        mov rcx, qword[rsi + 8*rcx]
        cmp byte[rcx], 0
        jne objtool_LBB40_5
        xor eax, eax
        cmp byte[rcx + rdx - 1], 0
        sete al
objtool_LBB40_5:
        pop rbp
objtool_LBB40_6:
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
        jae objtool_LBB41_2
        xor eax, eax
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
objtool_LBB41_2:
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
objtool_LBB42_1:
        cmp ecx, 21
        ja objtool_LBB42_2
        mov rdx, qword[rdi]
        cmp rdx, rsi
        jae objtool_LBB42_2
        lea r8, [rdx + 1]
        mov qword[rdi], r8
        movzx edx, byte[rdx]
        mov r8d, edx
        and r8d, 127
        shl r8d, cl
        or eax, r8d
        add ecx, 7
        test dl, dl
        js objtool_LBB42_1
        jmp objtool_LBB42_5
objtool_LBB42_2:
        xor eax, eax
objtool_LBB42_5:
        pop rbp
        ret
reloc_width:
        push rbp
        mov rbp, rsp
        lea eax, [rdi - 19]
        cmp eax, 5
        jb objtool_LBB43_21
        lea eax, [rdi - 27]
        cmp eax, 5
        jb objtool_LBB43_20
        lea eax, [rdi - 2]
        cmp eax, 3
        jb objtool_LBB43_21
        lea eax, [rdi - 6]
        cmp eax, 3
        jb objtool_LBB43_20
        lea eax, [rdi - 9]
        cmp eax, 3
        jb objtool_LBB43_21
        lea eax, [rdi - 16]
        cmp eax, 3
        jb objtool_LBB43_20
        lea eax, [rdi - 41]
        cmp eax, 3
        jb objtool_LBB43_21
        lea eax, [rdi - 12]
        cmp eax, 2
        jb objtool_LBB43_25
        lea eax, [rdi - 14]
        cmp eax, 2
        jb objtool_LBB43_24
        lea eax, [rdi - 24]
        cmp eax, 2
        jb objtool_LBB43_20
        lea eax, [rdi - 37]
        cmp eax, 2
        jb objtool_LBB43_20
        xor eax, eax
        test edi, edi
        je objtool_LBB43_23
        cmp edi, 1
        je objtool_LBB43_20
        cmp edi, 26
        je objtool_LBB43_21
        cmp edi, 32
        je objtool_LBB43_21
        cmp edi, 33
        je objtool_LBB43_20
        cmp edi, 34
        je objtool_LBB43_21
        cmp edi, 35
        je objtool_LBB43_23
        cmp edi, 36
        jne objtool_LBB43_26
        push 16
        jmp objtool_LBB43_22
objtool_LBB43_20:
        push 8
        jmp objtool_LBB43_22
objtool_LBB43_21:
        push 4
objtool_LBB43_22:
        pop rax
objtool_LBB43_23:
        pop rbp
        ret
objtool_LBB43_24:
        push 1
        jmp objtool_LBB43_22
objtool_LBB43_25:
        push 2
        jmp objtool_LBB43_22
objtool_LBB43_26:
        mov eax, 67108865
        jmp objtool_LBB43_23
symbol_section:
        mov eax, esi
        imul rax, rax, 24
        movzx eax, word[rdi + rax + 6]
        cmp ax, -1
        je objtool_LBB44_1
        xor ecx, ecx
        cmp ax, -256
        cmovae eax, ecx
        movzx eax, ax
        ret
objtool_LBB44_1:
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
        jne objtool_LBB45_11
        cmp byte[only], 1
        jne objtool_LBB45_3
        xor r14d, r14d
        xor edi, edi
        mov rsi, rbx
        call find_rule
        test rax, rax
        je objtool_LBB45_11
objtool_LBB45_3:
        lea rsi, [objtool_L_str_166]
        mov rdi, rbx
        call starts
        mov r14b, 1
        test eax, eax
        jne objtool_LBB45_8
        lea rsi, [objtool_L_str_167]
        mov rdi, rbx
        call starts
        test eax, eax
        jne objtool_LBB45_8
        lea rsi, [objtool_L_str_168]
        mov rdi, rbx
        call starts
        test eax, eax
        jne objtool_LBB45_8
        lea rsi, [objtool_L_str_178]
        mov rdi, rbx
        call same
        test eax, eax
        jne objtool_LBB45_8
        lea rsi, [objtool_L_str_179]
        mov rdi, rbx
        call same
        test eax, eax
        setne r14b
objtool_LBB45_8:
        mov r15d, dword[dwo]
        test r15d, r15d
        je objtool_LBB45_10
        lea rsi, [objtool_L_str_180]
        mov rdi, rbx
        call ends
        test eax, eax
        sete cl
        xor r14b, 1
        or r14b, cl
        cmp r15d, 2
        movzx r14d, r14b
        cmove r14d, eax
        jmp objtool_LBB45_11
objtool_LBB45_10:
        and r14b, byte[debug]
        xor r14b, 1
        movzx r14d, r14b
objtool_LBB45_11:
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
        je objtool_LBB46_8
        cmp qword[rcx + rdx + 32], 0
        je objtool_LBB46_8
        cmp byte[only], 0
        jne objtool_LBB46_4
        test byte[rcx + rdx + 8], 2
        je objtool_LBB46_8
objtool_LBB46_4:
        cmp dword[shstrings], edi
        je objtool_LBB46_8
        cmp dword[symtab], edi
        je objtool_LBB46_8
        cmp dword[strtab], edi
        je objtool_LBB46_8
        cmp dword[shndx], edi
        je objtool_LBB46_8
        mov rcx, qword[names]
        mov rdi, qword[rcx + 8*rax]
        pop rbp
        jmp selected
objtool_LBB46_8:
        xor eax, eax
        pop rbp
        ret
byte_size:
        push rbp
        mov rbp, rsp
        mov ecx, dword[reverse_group]
        test ecx, ecx
        je objtool_LBB47_3
        mov eax, edi
        xor edx, edx
        div ecx
        test edx, edx
        je objtool_LBB47_3
        lea rax, [objtool_L_str_182]
        mov qword[transform_error], rax
        mov edi, 67108865
        jmp objtool_LBB47_5
objtool_LBB47_3:
        mov ecx, dword[stride]
        test ecx, ecx
        je objtool_LBB47_5
        mov eax, edi
        xor edx, edx
        div ecx
        xor ecx, ecx
        mov edi, edx
        sub edi, dword[lane]
        cmovb edi, ecx
        mov ecx, dword[lane_width]
        imul eax, ecx
        cmp edi, ecx
        cmovae edi, ecx
        add edi, eax
objtool_LBB47_5:
        mov eax, edi
        pop rbp
        ret
copy_bytes:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov ecx, edx
        mov r9d, dword[stride]
        test r9d, r9d
        je objtool_LBB48_1
        mov r10d, dword[lane]
        mov r11d, dword[lane_width]
        mov ebx, dword[reverse_group]
objtool_LBB48_9:
        mov r14d, ecx
        sub r14d, r10d
        jbe objtool_LBB48_16
        cmp r11d, r14d
        cmovb r14d, r11d
        add r14d, r10d
        mov r8d, r10d
objtool_LBB48_11:
        cmp r8d, r14d
        jae objtool_LBB48_12
        mov edx, r8d
        test ebx, ebx
        je objtool_LBB48_15
        mov eax, r8d
        xor edx, edx
        div ebx
        lea eax, [rbx + r8]
        sub eax, edx
        not edx
        add edx, eax
objtool_LBB48_15:
        mov eax, edx
        mov al, byte[rsi + rax]
        mov byte[rdi], al
        inc rdi
        inc r8d
        jmp objtool_LBB48_11
objtool_LBB48_12:
        add r10d, r9d
        jmp objtool_LBB48_9
objtool_LBB48_1:
        mov eax, dword[reverse_group]
        test rax, rax
        je objtool_LBB48_17
        xor edx, edx
        push -1
        pop r8
objtool_LBB48_3:
        cmp edx, ecx
        jae objtool_LBB48_16
        mov r10, rax
        mov r9, rax
objtool_LBB48_5:
        sub r9, 1
        jb objtool_LBB48_6
        add r10d, r8d
        mov r10b, byte[rsi + r10]
        mov byte[rdi], r10b
        inc rdi
        mov r10, r9
        jmp objtool_LBB48_5
objtool_LBB48_6:
        add edx, eax
        add r8, rax
        jmp objtool_LBB48_3
objtool_LBB48_16:
        pop rbx
        pop r14
        pop rbp
        ret
objtool_LBB48_17:
        mov edx, ecx
        pop rbx
        pop r14
        pop rbp
        jmp memcpy
reserve:
        push -1
        pop rax
        cmp rsi, 67108864
        ja objtool_LBB49_7
        cmp rsi, 1
        adc rsi, 0
        mov ecx, dword[used]
        mov edx, 4294967295
        add rdx, rsi
        add rdx, rcx
        neg rsi
        and rsi, rdx
        cmp esi, 67108864
        ja objtool_LBB49_7
        mov edx, 67108864
        sub edx, esi
        cmp rdx, rdi
        jb objtool_LBB49_7
        push rbp
        mov rbp, rsp
        mov edx, ecx
        add rcx, qword[result_bytes]
        mov eax, esi
        sub eax, edx
        xor edx, edx
objtool_LBB49_4:
        cmp rax, rdx
        je objtool_LBB49_6
        mov byte[rcx + rdx], 0
        inc rdx
        jmp objtool_LBB49_4
objtool_LBB49_6:
        mov eax, esi
        add eax, edi
        mov dword[used], eax
        mov eax, esi
        pop rbp
objtool_LBB49_7:
        ret
relocation_table:
        push rbp
        mov rbp, rsp
        push rbx
        mov r11d, dword[rdx + 24]
        movzx ebx, word[rdx + 32]
        test byte[rdx + 39], 1
        jne objtool_LBB50_1
        test ebx, ebx
        je objtool_LBB50_13
objtool_LBB50_9:
        xor r10d, r10d
        cmp r11d, ecx
        jb objtool_LBB50_15
        sub esi, r11d
        jb objtool_LBB50_15
        xor r10d, r10d
        push 10
        pop rcx
        mov eax, esi
        xor edx, edx
        div ecx
        cmp ebx, eax
        jbe objtool_LBB50_14
        jmp objtool_LBB50_15
objtool_LBB50_1:
        mov eax, esi
        sub eax, r11d
        setb dl
        xor r10d, r10d
        cmp ebx, 65535
        jne objtool_LBB50_15
        cmp r11d, ecx
        jb objtool_LBB50_15
        test dl, dl
        jne objtool_LBB50_15
        cmp eax, 10
        jb objtool_LBB50_15
        mov ebx, dword[rdi + r11]
        cmp ebx, 65536
        jb objtool_LBB50_15
        cmp dword[rdi + r11 + 4], 0
        jne objtool_LBB50_15
        cmp word[rdi + r11 + 8], 0
        jne objtool_LBB50_15
        dec ebx
        add r11d, 10
        jmp objtool_LBB50_9
objtool_LBB50_13:
        xor ebx, ebx
objtool_LBB50_14:
        mov dword[r8], r11d
        mov dword[r9], ebx
        push 1
        pop r10
objtool_LBB50_15:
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
        je objtool_LBB51_1
        mov rbx, rdi
        cmp byte[rdi], 0
        je objtool_LBB51_8
        push 6
        pop rdi
        mov rsi, rbx
        call find_rule
        test rax, rax
        je objtool_LBB51_5
        mov rbx, qword[rax + 16]
objtool_LBB51_5:
        cmp qword[symbol_prefix], 0
        je objtool_LBB51_8
        mov rdi, rbx
        call length
        inc eax
        mov edi, dword[prefix_len]
        mov ecx, 67108864
        sub ecx, edi
        cmp eax, ecx
        jbe objtool_LBB51_7
objtool_LBB51_1:
        xor ebx, ebx
objtool_LBB51_8:
        mov rax, rbx
        pop rbx
        pop r14
        pop rbp
        ret
objtool_LBB51_7:
        mov r14, qword[name_buffer]
        add rdi, r14
        mov edx, eax
        mov rsi, rbx
        call memcpy
        mov rbx, r14
        jmp objtool_LBB51_8
reserve_name:
        push 1
        pop rax
        cmp byte[renaming], 1
        jne objtool_LBB52_14
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov rbx, rdi
        cmp byte[rdi], 0
        je objtool_LBB52_13
        push 6
        pop rdi
        mov rsi, rbx
        call find_rule
        test rax, rax
        je objtool_LBB52_4
        mov byte[rax + 44], 1
        movzx ecx, byte[rax + 45]
objtool_LBB52_11:
        mov dword[name_conflict], ecx
        jmp objtool_LBB52_12
objtool_LBB52_4:
        mov eax, dword[rule_count]
        xor r14d, r14d
        test eax, eax
        cmovle eax, r14d
        imul r12, rax, 48
        lea r15, [rules]
objtool_LBB52_5:
        cmp r12, r14
        je objtool_LBB52_9
        cmp dword[r14 + r15], 6
        jne objtool_LBB52_8
        mov rdi, qword[r14 + r15 + 16]
        mov rsi, rbx
        call same
        test eax, eax
        jne objtool_LBB52_10
objtool_LBB52_8:
        add r14, 48
        jmp objtool_LBB52_5
objtool_LBB52_9:
        mov ecx, dword[name_conflict]
objtool_LBB52_12:
        xor eax, eax
        test ecx, ecx
        sete al
objtool_LBB52_13:
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
objtool_LBB52_14:
        ret
objtool_LBB52_10:
        mov byte[r14 + r15 + 45], 1
        movzx ecx, byte[r14 + r15 + 44]
        jmp objtool_LBB52_11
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
        je objtool_LBB53_1
        mov rdi, r13
        call length
        mov r15d, eax
        jmp objtool_LBB53_3
objtool_LBB53_1:
        xor r15d, r15d
objtool_LBB53_3:
        mov rdi, r14
        call length
        mov r12d, eax
        xor eax, eax
objtool_LBB53_4:
        cmp rax, 8
        je objtool_LBB53_6
        mov byte[rbx + rax], 0
        inc rax
        jmp objtool_LBB53_4
objtool_LBB53_6:
        lea eax, [r12 + r15]
        cmp eax, 8
        ja objtool_LBB53_13
        cmp dword[rbp - 44], 0
        je objtool_LBB53_9
        test r15d, r15d
        mov rax, r13
        cmove rax, r14
        cmp byte[rax], 47
        jne objtool_LBB53_9
objtool_LBB53_13:
        mov rdi, r13
        mov rsi, r14
        call add_prefixed
        test eax, eax
        js objtool_LBB53_14
        mov ecx, eax
        sub ecx, dword[rbp - 48]
        cmp dword[rbp - 44], 0
        je objtool_LBB53_22
        push 1
        pop r8
        push 10
        pop rdi
        mov eax, ecx
objtool_LBB53_17:
        cmp eax, 9
        jbe objtool_LBB53_18
        inc r8d
        xor edx, edx
        div edi
        jmp objtool_LBB53_17
objtool_LBB53_9:
        test r15d, r15d
        je objtool_LBB53_10
        mov r15d, r15d
        mov rdi, rbx
        mov rsi, r13
        mov rdx, r15
        call memcpy
        jmp objtool_LBB53_12
objtool_LBB53_18:
        xor esi, esi
        cmp r8d, 8
        jae objtool_LBB53_24
        mov byte[rbx], 47
        mov r8d, r8d
        push 1
        pop rsi
        mov r9, r8
objtool_LBB53_20:
        sub r9, 1
        jb objtool_LBB53_24
        mov eax, ecx
        xor edx, edx
        div edi
        or dl, 48
        mov byte[rbx + r8], dl
        mov r8, r9
        mov ecx, eax
        jmp objtool_LBB53_20
objtool_LBB53_14:
        xor esi, esi
        jmp objtool_LBB53_24
objtool_LBB53_22:
        mov dword[rbx + 4], ecx
        jmp objtool_LBB53_23
objtool_LBB53_10:
        xor r15d, r15d
objtool_LBB53_12:
        add rbx, r15
        mov edx, r12d
        mov rdi, rbx
        mov rsi, r14
        call memcpy
objtool_LBB53_23:
        push 1
        pop rsi
objtool_LBB53_24:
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
        jbe objtool_LBB54_9
        cmp dword[shstrings], edi
        je objtool_LBB54_9
        cmp dword[symtab], edi
        je objtool_LBB54_9
        cmp dword[strtab], edi
        je objtool_LBB54_9
        cmp dword[shndx], edi
        je objtool_LBB54_9
        push rbp
        mov rbp, rsp
        mov rax, qword[alloc_prefix]
        test rax, rax
        je objtool_LBB54_7
        mov rcx, qword[sections]
        mov edx, edi
        shl rdx, 6
        test byte[rcx + rdx + 8], 2
        jne objtool_LBB54_8
objtool_LBB54_7:
        mov rax, qword[section_prefix]
objtool_LBB54_8:
        pop rbp
objtool_LBB54_9:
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
        je objtool_LBB55_6
        mov rbx, rdi
        cmp byte[rdi], 0
        je objtool_LBB55_6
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
        js objtool_LBB55_5
        mov r12d, eax
        mov rdi, r15
        call add_string
        test eax, eax
        js objtool_LBB55_5
        mov edi, r12d
        add rdi, qword[result_bytes]
        mov rsi, rbx
        mov rdx, r14
        call memcpy
        mov r13d, r12d
objtool_LBB55_5:
        mov eax, r13d
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
objtool_LBB55_6:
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
        js objtool_LBB56_2
        mov edi, r15d
        add rdi, qword[result_bytes]
        mov rsi, rbx
        mov rdx, r14
        call memcpy
objtool_LBB56_2:
        mov eax, r15d
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
symbol_name:
        cmp dword[input_format], 1
        jne objtool_LBB57_3
        mov eax, esi
        lea rcx, [resource_name]
        mov rax, qword[rcx + 8*rax]
        ret
objtool_LBB57_3:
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
        db 111,98,106,99,111,112,121,32,91,45,73,32,98,105,110,97,114,121,93,32,91,45,79,32,98,105,110,97,114,121,124,101,108,102,54,52,45,120,56,54,45,54,52,93,32,105,110,112,117,116,32,91,111,117,116,112,117,116,93,13,10,32,32,45,45,114,101,118,101,114,115,101,45,98,121,116,101,115,32,99,111,117,110,116,32,32,32,45,105,32,115,116,114,105,100,101,32,45,98,32,98,121,116,101,32,91,45,45,105,110,116,101,114,108,101,97,118,101,45,119,105,100,116,104,32,119,105,100,116,104,93,13,10,32,32,45,106,32,115,101,99,116,105,111,110,32,32,32,45,45,114,101,110,97,109,101,45,115,101,99,116,105,111,110,32,111,108,100,61,110,101,119,91,44,102,108,97,103,115,93,32,32,32,45,45,114,101,100,101,102,105,110,101,45,115,121,109,32,111,108,100,61,110,101,119,13,10,32,32,45,45,114,101,100,101,102,105,110,101,45,115,121,109,115,32,102,105,108,101,32,32,32,45,45,112,114,101,102,105,120,45,115,121,109,98,111,108,115,32,112,114,101,102,105,120,13,10,32,32,45,45,97,100,100,45,115,121,109,98,111,108,32,110,97,109,101,61,91,115,101,99,116,105,111,110,58,93,118,97,108,117,101,91,44,108,111,99,97,108,124,103,108,111,98,97,108,124,119,101,97,107,93,91,44,102,117,110,99,116,105,111,110,124,111,98,106,101,99,116,93,91,44,98,101,102,111,114,101,61,110,97,109,101,93,13,10,32,32,45,45,112,114,101,102,105,120,45,115,101,99,116,105,111,110,115,32,112,114,101,102,105,120,32,32,32,45,45,112,114,101,102,105,120,45,97,108,108,111,99,45,115,101,99,116,105,111,110,115,32,112,114,101,102,105,120,13,10,32,32,45,76,32,45,45,108,111,99,97,108,105,122,101,45,115,121,109,98,111,108,32,110,97,109,101,32,32,32,45,45,103,108,111,98,97,108,105,122,101,45,115,121,109,98,111,108,32,110,97,109,101,32,32,32,45,45,108,111,99,97,108,105,122,101,45,104,105,100,100,101,110,13,10,32,32,45,71,32,45,45,107,101,101,112,45,103,108,111,98,97,108,45,115,121,109,98,111,108,32,110,97,109,101,32,32,32,45,87,32,45,45,119,101,97,107,101,110,45,115,121,109,98,111,108,32,110,97,109,101,32,32,32,45,45,119,101,97,107,101,110,13,10,32,32,45,45,115,116,114,105,112,45,117,110,110,101,101,100,101,100,45,115,121,109,98,111,108,32,110,97,109,101,13,10,32,32,45,45,115,116,114,105,112,45,115,121,109,98,111,108,115,124,45,45,107,101,101,112,45,115,121,109,98,111,108,115,124,45,45,115,116,114,105,112,45,117,110,110,101,101,100,101,100,45,115,121,109,98,111,108,115,32,102,105,108,101,13,10,32,32,45,45,108,111,99,97,108,105,122,101,45,115,121,109,98,111,108,115,124,45,45,103,108,111,98,97,108,105,122,101,45,115,121,109,98,111,108,115,124,45,45,107,101,101,112,45,103,108,111,98,97,108,45,115,121,109,98,111,108,115,124,45,45,119,101,97,107,101,110,45,115,121,109,98,111,108,115,32,102,105,108,101,13,10,32,32,45,45,97,100,100,45,115,101,99,116,105,111,110,32,110,97,109,101,61,102,105,108,101,32,32,32,45,45,117,112,100,97,116,101,45,115,101,99,116,105,111,110,32,110,97,109,101,61,102,105,108,101,13,10,32,32,45,45,101,120,116,114,97,99,116,45,100,119,111,32,32,40,114,101,116,97,105,110,32,115,112,108,105,116,32,68,87,65,82,70,32,115,101,99,116,105,111,110,115,32,111,110,108,121,41,13,10,32,32,45,45,97,100,100,45,103,110,117,45,100,101,98,117,103,108,105,110,107,32,102,105,108,101,13,10,32,32,45,45,100,117,109,112,45,115,101,99,116,105,111,110,32,110,97,109,101,61,102,105,108,101,32,32,32,45,45,115,101,116,45,115,101,99,116,105,111,110,45,102,108,97,103,115,32,110,97,109,101,61,102,108,97,103,115,13,10,0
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
        db 45,45,114,101,118,101,114,115,101,45,98,121,116,101,115,0
objtool_L_str_38:
        db 45,45,98,121,116,101,0
objtool_L_str_39:
        db 45,45,105,110,116,101,114,108,101,97,118,101,45,119,105,100,116,104,0
objtool_L_str_40:
        db 45,45,105,110,116,101,114,108,101,97,118,101,0
objtool_L_str_41:
        db 52,0
objtool_L_str_42:
        db 45,45,114,101,110,97,109,101,45,115,101,99,116,105,111,110,0
objtool_L_str_43:
        db 45,45,115,101,116,45,115,101,99,116,105,111,110,45,102,108,97,103,115,0
objtool_L_str_44:
        db 45,45,114,101,100,101,102,105,110,101,45,115,121,109,0
objtool_L_str_45:
        db 45,45,114,101,100,101,102,105,110,101,45,115,121,109,115,0
objtool_L_str_46:
        db 45,45,115,116,114,105,112,45,115,121,109,98,111,108,115,0
objtool_L_str_47:
        db 45,45,107,101,101,112,45,115,121,109,98,111,108,115,0
objtool_L_str_48:
        db 45,45,115,116,114,105,112,45,117,110,110,101,101,100,101,100,45,115,121,109,98,111,108,115,0
objtool_L_str_49:
        db 45,45,108,111,99,97,108,105,122,101,45,115,121,109,98,111,108,115,0
objtool_L_str_50:
        db 45,45,103,108,111,98,97,108,105,122,101,45,115,121,109,98,111,108,115,0
objtool_L_str_51:
        db 45,45,107,101,101,112,45,103,108,111,98,97,108,45,115,121,109,98,111,108,115,0
objtool_L_str_52:
        db 45,45,119,101,97,107,101,110,45,115,121,109,98,111,108,115,0
objtool_L_str_53:
        db 45,45,112,114,101,102,105,120,45,115,121,109,98,111,108,115,0
objtool_L_str_54:
        db 45,45,112,114,101,102,105,120,45,115,101,99,116,105,111,110,115,0
objtool_L_str_55:
        db 45,45,112,114,101,102,105,120,45,97,108,108,111,99,45,115,101,99,116,105,111,110,115,0
objtool_L_str_56:
        db 45,45,108,111,99,97,108,105,122,101,45,115,121,109,98,111,108,0
objtool_L_str_57:
        db 45,45,103,108,111,98,97,108,105,122,101,45,115,121,109,98,111,108,0
objtool_L_str_58:
        db 45,45,107,101,101,112,45,103,108,111,98,97,108,45,115,121,109,98,111,108,0
objtool_L_str_59:
        db 45,45,119,101,97,107,101,110,45,115,121,109,98,111,108,0
objtool_L_str_60:
        db 45,45,115,116,114,105,112,45,117,110,110,101,101,100,101,100,45,115,121,109,98,111,108,0
objtool_L_str_61:
        db 45,45,97,100,100,45,115,101,99,116,105,111,110,0
objtool_L_str_62:
        db 45,45,97,100,100,45,115,121,109,98,111,108,0
objtool_L_str_63:
        db 45,45,97,100,100,45,103,110,117,45,100,101,98,117,103,108,105,110,107,0
objtool_L_str_64:
        db 45,45,117,112,100,97,116,101,45,115,101,99,116,105,111,110,0
objtool_L_str_65:
        db 45,45,100,117,109,112,45,115,101,99,116,105,111,110,0
objtool_L_str_66:
        db 45,45,114,101,118,101,114,115,101,45,98,121,116,101,115,32,114,101,113,117,105,114,101,115,32,97,32,112,111,115,105,116,105,118,101,32,101,118,101,110,32,110,117,109,98,101,114,0
objtool_L_str_67:
        db 105,110,118,97,108,105,100,32,105,110,116,101,114,108,101,97,118,101,32,112,97,114,97,109,101,116,101,114,0
objtool_L_str_68:
        db 98,97,100,32,45,45,97,100,100,45,115,121,109,98,111,108,32,110,97,109,101,61,91,115,101,99,116,105,111,110,58,93,118,97,108,117,101,91,44,102,108,97,103,115,93,0
objtool_L_str_69:
        db 46,103,110,117,95,100,101,98,117,103,108,105,110,107,0
objtool_L_str_70:
        db 105,51,56,54,58,120,56,54,45,54,52,0
objtool_L_str_71:
        db 120,56,54,45,54,52,0
objtool_L_str_72:
        db 45,45,105,110,116,101,114,108,101,97,118,101,32,114,101,113,117,105,114,101,115,32,45,45,98,121,116,101,32,97,110,100,32,97,32,114,97,110,103,101,32,119,105,116,104,105,110,32,116,104,101,32,115,116,114,105,100,101,0
objtool_L_str_73:
        db 98,105,110,97,114,121,0
objtool_L_str_74:
        db 101,108,102,54,52,45,120,56,54,45,54,52,0
objtool_L_str_75:
        db 112,101,45,120,56,54,45,54,52,0
objtool_L_str_76:
        db 112,101,105,45,120,56,54,45,54,52,0
objtool_L_str_77:
        db 99,97,110,110,111,116,32,114,101,97,100,32,114,101,110,97,109,101,32,102,105,108,101,32,111,114,32,109,97,112,32,116,111,111,32,108,97,114,103,101,0
objtool_L_str_78:
        db 101,109,112,116,121,44,32,111,118,101,114,115,105,122,101,100,32,111,114,32,117,110,114,101,97,100,97,98,108,101,32,115,121,109,98,111,108,32,108,105,115,116,0
objtool_L_str_79:
        db 101,120,112,101,99,116,101,100,32,116,119,111,32,110,97,109,101,115,32,112,101,114,32,114,101,110,97,109,101,32,108,105,110,101,0
objtool_L_str_80:
        db 105,110,118,97,108,105,100,32,115,121,109,98,111,108,32,108,105,115,116,0
objtool_L_str_81:
        db 239,187,191,0
objtool_L_str_82:
        db 111,98,106,99,111,112,121,58,32,0
objtool_L_str_83:
        db 58,0
objtool_L_str_84:
        db 58,32,105,103,110,111,114,105,110,103,32,101,120,116,114,97,32,116,101,120,116,32,105,110,32,115,121,109,98,111,108,32,108,105,115,116,13,10,0
objtool_L_str_85:
        db 116,111,111,32,109,97,110,121,32,115,121,109,98,111,108,32,114,117,108,101,115,0
objtool_L_str_86:
        db 109,117,108,116,105,112,108,101,32,114,101,100,101,102,105,110,105,116,105,111,110,115,32,111,102,32,111,110,101,32,115,121,109,98,111,108,0
objtool_L_str_87:
        db 100,117,112,108,105,99,97,116,101,32,115,121,109,98,111,108,32,114,101,110,97,109,101,32,116,97,114,103,101,116,0
objtool_L_str_88:
        db 100,117,112,108,105,99,97,116,101,32,97,100,100,101,100,32,115,121,109,98,111,108,0
objtool_L_str_89:
        db 108,111,99,97,108,0
objtool_L_str_90:
        db 103,108,111,98,97,108,0
objtool_L_str_91:
        db 101,120,112,111,114,116,0
objtool_L_str_92:
        db 119,101,97,107,0
objtool_L_str_93:
        db 102,117,110,99,116,105,111,110,0
objtool_L_str_94:
        db 111,98,106,101,99,116,0
objtool_L_str_95:
        db 98,101,102,111,114,101,61,0
objtool_L_str_96:
        db 115,101,99,116,105,111,110,32,98,111,116,104,32,99,111,112,105,101,100,32,97,110,100,32,114,101,109,111,118,101,100,0
objtool_L_str_97:
        db 97,108,108,111,99,0
objtool_L_str_98:
        db 99,111,100,101,0
objtool_L_str_99:
        db 100,97,116,97,0
objtool_L_str_100:
        db 114,101,97,100,111,110,108,121,0
objtool_L_str_101:
        db 99,111,110,116,101,110,116,115,0
objtool_L_str_102:
        db 108,111,97,100,0
objtool_L_str_103:
        db 99,97,110,110,111,116,32,114,101,97,100,32,105,110,112,117,116,32,111,114,32,102,105,108,101,32,116,111,111,32,108,97,114,103,101,0
objtool_L_str_104:
        db 99,111,110,102,108,105,99,116,105,110,103,32,111,114,32,112,114,111,116,101,99,116,101,100,32,111,117,116,112,117,116,32,112,97,116,104,0
objtool_L_str_105:
        db 99,97,110,110,111,116,32,114,101,97,100,32,115,101,99,116,105,111,110,32,102,105,108,101,32,111,114,32,112,97,121,108,111,97,100,32,116,111,111,32,108,97,114,103,101,0
objtool_L_str_106:
        db 99,111,112,121,32,0
objtool_L_str_107:
        db 32,45,62,32,0
objtool_L_str_108:
        db 33,60,97,114,99,104,62,10,0
objtool_L_str_109:
        db 99,97,110,110,111,116,32,115,97,118,101,32,115,101,99,116,105,111,110,32,100,117,109,112,0
objtool_L_str_110:
        db 99,97,110,110,111,116,32,115,97,118,101,32,111,117,116,112,117,116,0
objtool_L_str_111:
        db 48,58,0
objtool_L_str_112:
        db 99,97,110,110,111,116,32,100,117,109,112,32,97,32,115,101,99,116,105,111,110,32,102,114,111,109,32,97,110,32,97,114,99,104,105,118,101,0
objtool_L_str_113:
        db 99,97,110,110,111,116,32,102,108,97,116,116,101,110,32,97,110,32,97,114,99,104,105,118,101,0
objtool_L_str_114:
        db 105,110,118,97,108,105,100,32,83,121,115,116,101,109,32,86,32,111,114,32,66,83,68,32,97,114,99,104,105,118,101,0
objtool_L_str_115:
        db 110,111,116,32,101,110,111,117,103,104,32,109,101,109,111,114,121,32,102,111,114,32,97,114,99,104,105,118,101,0
objtool_L_str_116:
        db 117,110,101,120,112,101,99,116,101,100,32,97,114,99,104,105,118,101,32,109,101,109,98,101,114,32,102,111,114,109,97,116,0
objtool_L_str_117:
        db 117,110,114,101,99,111,103,110,105,122,101,100,32,105,110,100,101,120,101,100,32,97,114,99,104,105,118,101,32,109,101,109,98,101,114,0
objtool_L_str_118:
        db 97,114,99,104,105,118,101,32,116,111,111,32,108,97,114,103,101,0
objtool_L_str_119:
        db 35,49,47,0
objtool_L_str_120:
        db 97,114,99,104,105,118,101,32,111,114,32,115,121,109,98,111,108,32,105,110,100,101,120,32,116,111,111,32,108,97,114,103,101,0
objtool_L_str_121:
        db 47,83,89,77,54,52,47,0
objtool_L_str_122:
        db 95,95,46,83,89,77,68,69,70,32,83,79,82,84,69,68,0
objtool_L_str_123:
        db 95,95,46,83,89,77,68,69,70,95,54,52,32,83,79,82,84,69,68,0
objtool_L_str_124:
        db 95,95,46,83,89,77,68,69,70,95,54,52,0
objtool_L_str_125:
        db 95,95,46,83,89,77,68,69,70,0
objtool_L_str_126:
        db 49,48,48,54,52,52,0
objtool_L_str_127:
        db 105,110,118,97,108,105,100,32,65,77,68,54,52,32,115,104,111,114,116,32,105,109,112,111,114,116,32,104,101,97,100,101,114,0
objtool_L_str_128:
        db 98,97,100,32,105,109,112,111,114,116,32,115,105,122,101,0
objtool_L_str_129:
        db 98,97,100,32,105,109,112,111,114,116,32,112,97,100,100,105,110,103,0
objtool_L_str_130:
        db 98,97,100,32,105,109,112,111,114,116,32,116,121,112,101,32,111,114,32,111,114,100,105,110,97,108,0
objtool_L_str_131:
        db 105,110,118,97,108,105,100,32,115,104,111,114,116,32,105,109,112,111,114,116,32,110,97,109,101,0
objtool_L_str_132:
        db 117,110,101,120,112,101,99,116,101,100,32,115,104,111,114,116,32,105,109,112,111,114,116,32,100,97,116,97,0
objtool_L_str_133:
        db 99,97,110,110,111,116,32,116,114,97,110,115,102,111,114,109,32,98,121,116,101,115,32,105,110,32,97,32,67,79,70,70,32,105,109,112,111,114,116,0
objtool_L_str_134:
        db 69,76,70,32,111,112,101,114,97,116,105,111,110,32,111,110,32,97,32,67,79,70,70,32,105,109,112,111,114,116,0
objtool_L_str_135:
        db 95,95,105,109,112,95,0
objtool_L_str_136:
        db 99,97,110,110,111,116,32,115,116,114,105,112,32,97,32,67,79,70,70,32,105,109,112,111,114,116,32,110,97,109,101,0
objtool_L_str_137:
        db 99,97,110,110,111,116,32,114,101,110,97,109,101,32,111,114,32,115,104,97,100,111,119,32,97,32,67,79,70,70,32,105,109,112,111,114,116,0
objtool_L_str_138:
        db 35,49,47,50,48,32,32,32,32,32,32,32,32,32,32,32,0
objtool_L_str_139:
        db 99,97,110,110,111,116,32,99,111,109,98,105,110,101,32,98,121,116,101,32,116,114,97,110,115,102,111,114,109,115,32,119,105,116,104,32,115,101,99,116,105,111,110,32,102,105,108,101,115,32,111,114,32,100,101,98,117,103,32,115,112,108,105,116,116,105,110,103,0
objtool_L_str_140:
        db 110,111,116,32,101,110,111,117,103,104,32,109,101,109,111,114,121,0
objtool_L_str_141:
        db 105,110,118,97,108,105,100,32,111,114,32,117,110,115,117,112,112,111,114,116,101,100,32,69,76,70,54,52,32,105,110,112,117,116,0
objtool_L_str_142:
        db 117,110,115,117,112,112,111,114,116,101,100,32,105,110,112,117,116,32,102,111,114,109,97,116,0
objtool_L_str_143:
        db 115,121,109,98,111,108,32,98,105,110,100,105,110,103,32,114,101,113,117,105,114,101,115,32,69,76,70,54,52,32,111,117,116,112,117,116,0
objtool_L_str_144:
        db 115,112,108,105,116,32,68,87,65,82,70,32,114,101,113,117,105,114,101,115,32,69,76,70,54,52,32,105,110,112,117,116,32,97,110,100,32,111,117,116,112,117,116,0
objtool_L_str_145:
        db 115,101,112,97,114,97,116,101,32,100,101,98,117,103,32,105,110,102,111,114,109,97,116,105,111,110,32,114,101,113,117,105,114,101,115,32,69,76,70,54,52,32,111,117,116,112,117,116,0
objtool_L_str_146:
        db 115,101,99,116,105,111,110,32,109,97,116,99,104,101,115,32,98,111,116,104,32,114,101,109,111,118,101,32,97,110,100,32,99,111,112,121,32,111,112,116,105,111,110,115,0
objtool_L_str_147:
        db 115,101,99,116,105,111,110,32,102,105,108,101,115,32,114,101,113,117,105,114,101,32,69,76,70,54,52,32,111,98,106,101,99,116,115,0
objtool_L_str_148:
        db 99,97,110,110,111,116,32,101,120,116,114,97,99,116,32,115,101,108,101,99,116,101,100,32,115,101,99,116,105,111,110,115,0
objtool_L_str_149:
        db 117,115,101,32,111,98,106,99,111,110,118,32,102,111,114,32,67,79,70,70,32,116,111,32,69,76,70,32,99,111,110,118,101,114,115,105,111,110,0
objtool_L_str_150:
        db 105,110,118,97,108,105,100,32,111,114,32,117,110,115,117,112,112,111,114,116,101,100,32,67,79,70,70,32,111,98,106,101,99,116,0
objtool_L_str_151:
        db 117,115,101,32,111,98,106,99,111,110,118,32,102,111,114,32,69,76,70,32,116,111,32,67,79,70,70,32,99,111,110,118,101,114,115,105,111,110,0
objtool_L_str_152:
        db 99,97,110,110,111,116,32,97,100,100,32,115,121,109,98,111,108,115,32,116,111,32,116,104,105,115,32,111,98,106,101,99,116,0
objtool_L_str_153:
        db 105,110,118,97,108,105,100,32,115,101,99,116,105,111,110,44,32,114,101,113,117,105,114,101,100,32,115,121,109,98,111,108,32,111,114,32,111,117,116,112,117,116,32,116,111,111,32,108,97,114,103,101,0
objtool_L_str_154:
        db 127,69,76,70,2,1,1,0
objtool_L_str_155:
        db 46,100,97,116,97,0
objtool_L_str_156:
        db 46,115,121,109,116,97,98,0
objtool_L_str_157:
        db 46,115,116,114,116,97,98,0
objtool_L_str_158:
        db 46,115,104,115,116,114,116,97,98,0
objtool_L_str_159:
        db 1 dup 0
objtool_L_str_160:
        db 95,98,105,110,97,114,121,95,0
objtool_L_str_161:
        db 95,115,116,97,114,116,0
objtool_L_str_162:
        db 95,101,110,100,0
objtool_L_str_163:
        db 95,115,105,122,101,0
objtool_L_str_164:
        db 46,101,104,95,102,114,97,109,101,0
objtool_L_str_165:
        db 46,108,108,118,109,95,97,100,100,114,115,105,103,0
        align 16
coff_read.uuid:
        db 199,161,186,209,238,186,169,75,175,32,250,246,106,164,220,184
objtool_L_str_166:
        db 46,100,101,98,117,103,0
objtool_L_str_167:
        db 46,122,100,101,98,117,103,0
objtool_L_str_168:
        db 46,115,116,97,98,0
objtool_L_str_169:
        db 46,103,110,117,46,108,105,110,107,111,110,99,101,46,119,105,46,0
objtool_L_str_170:
        db 46,103,110,117,46,108,105,110,107,111,110,99,101,46,119,116,46,0
objtool_L_str_171:
        db 97,109,98,105,103,117,111,117,115,32,115,101,99,116,105,111,110,32,110,97,109,101,0
objtool_L_str_172:
        db 115,101,99,116,105,111,110,32,110,111,116,32,102,111,117,110,100,0
objtool_L_str_173:
        db 115,101,99,116,105,111,110,32,104,97,115,32,110,111,32,101,100,105,116,97,98,108,101,32,99,111,110,116,101,110,116,115,0
objtool_L_str_174:
        db 99,97,110,110,111,116,32,100,117,109,112,32,97,110,32,101,109,112,116,121,32,115,101,99,116,105,111,110,0
objtool_L_str_175:
        db 99,97,110,110,111,116,32,117,112,100,97,116,101,32,97,110,32,101,120,99,108,117,100,101,100,32,115,101,99,116,105,111,110,0
objtool_L_str_176:
        db 116,111,111,32,109,97,110,121,32,115,101,99,116,105,111,110,115,0
objtool_L_str_177:
        db 112,97,114,116,105,97,108,32,115,101,99,116,105,111,110,32,101,110,116,114,121,0
objtool_L_str_178:
        db 46,103,100,98,95,105,110,100,101,120,0
objtool_L_str_179:
        db 46,108,105,110,101,0
objtool_L_str_180:
        db 46,100,119,111,0
objtool_L_str_181:
        db 111,118,101,114,108,97,112,112,105,110,103,32,105,110,116,101,114,108,101,97,118,101,100,32,111,117,116,112,117,116,32,115,101,99,116,105,111,110,115,0
objtool_L_str_182:
        db 115,101,99,116,105,111,110,32,108,101,110,103,116,104,32,109,117,115,116,32,98,101,32,100,105,118,105,115,105,98,108,101,32,98,121,32,45,45,114,101,118,101,114,115,101,45,98,121,116,101,115,0
objtool_L_str_183:
        db 99,97,110,110,111,116,32,116,114,97,110,115,102,111,114,109,32,98,121,116,101,115,32,119,105,116,104,32,114,101,116,97,105,110,101,100,32,114,101,108,111,99,97,116,105,111,110,115,0
objtool_L_str_184:
        db 46,76,0
objtool_L_str_185:
        db 99,97,110,110,111,116,32,105,110,116,101,114,108,101,97,118,101,32,119,105,116,104,32,114,101,116,97,105,110,101,100,32,115,121,109,98,111,108,115,0
        align 8
prepare_additions.zero:
        db 24 dup 0
objtool_L_str_186:
        db 46,115,121,109,116,97,98,95,115,104,110,100,120,0
objtool_L_str_187:
        db 46,114,101,108,97,0
objtool_L_str_188:
        db 76,36,0
objtool_L_str_189:
        db 46,107,54,52,46,108,105,110,101,46,0
objtool_L_str_190:
        db 97,100,100,101,100,32,115,121,109,98,111,108,32,97,108,114,101,97,100,121,32,100,101,102,105,110,101,100,0
objtool_L_str_191:
        db 98,101,102,111,114,101,32,115,121,109,98,111,108,32,110,111,116,32,102,111,117,110,100,0
objtool_L_str_192:
        db 97,109,98,105,103,117,111,117,115,32,111,114,32,105,110,118,97,108,105,100,32,97,100,100,101,100,32,115,121,109,98,111,108,32,115,101,99,116,105,111,110,32,111,114,32,111,102,102,115,101,116,0
objtool_L_str_193:
        db 97,100,100,101,100,32,115,121,109,98,111,108,32,115,101,99,116,105,111,110,32,110,111,116,32,102,111,117,110,100,0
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
lane_width:
        rb 4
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
reverse_group:
        rb 4
        align 4
stride:
        rb 4
        align 4
lane:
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
add_count:
        rb 4
        align 16
additions:
        rb 6144
        align 4
dumps:
        rb 4
        align 4
only:
        rb 1
        align 4
keep_global:
        rb 1
        align 8
transform_error:
        rb 8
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
        rb 147536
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
add_error:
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
