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
        mov dword[rbp - 64], esi
        push 1
        pop r13
        mov r14d, 0
        test rdi, rdi
        je objtool_LBB2_24
        push -1
        pop rax
        xor r14d, r14d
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
        movzx ebx, r10b
        cmp ebx, 9
        je objtool_LBB2_20
        cmp ebx, 32
        je objtool_LBB2_20
objtool_LBB2_15:
        xor r15d, r15d
        mov bl, 1
        cmp r10b, 32
        jb objtool_LBB2_328
        cmp r9, 4094
        jg objtool_LBB2_328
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
        xor r15d, r15d
        mov bl, 1
        test r11d, r11d
        jne objtool_LBB2_328
        cmp r9, rsi
        je objtool_LBB2_328
        mov byte[r9 + rcx], 0
        inc r9
        mov qword[rdx + 8*r14], r8
        inc r14
        mov rsi, r9
        jmp objtool_LBB2_2
objtool_LBB2_23:
        test r14d, r14d
        js objtool_LBB2_323
objtool_LBB2_24:
        mov dword[lane_width], 1
        lea rdx, [paths]
        lea rax, [objtool_L_str_70]
        mov qword[rbp - 240], rax
        lea rsi, [files]
        xor r13d, r13d
        mov dword[rbp - 160], 0
        mov dword[rbp - 208], 0
        xor r15d, r15d
objtool_LBB2_25:
        cmp r13d, r14d
        jge objtool_LBB2_300
        movsxd rax, r13d
        mov r12, qword[rdx + 8*rax]
        test r15d, r15d
        jne objtool_LBB2_30
        cmp byte[r12], 45
        jne objtool_LBB2_30
        mov rdi, r12
        lea rsi, [objtool_L_str_10]
        call same
        test eax, eax
        je objtool_LBB2_32
        push 1
        pop r15
        jmp objtool_LBB2_45
objtool_LBB2_30:
        movsxd rax, dword[file_count]
        lea ecx, [rax + 1]
        mov dword[file_count], ecx
        mov qword[rsi + 8*rax], r12
objtool_LBB2_31:
        inc r13d
        jmp objtool_LBB2_25
objtool_LBB2_32:
        mov rdi, r12
        lea rsi, [objtool_L_str_11]
        call same
        test eax, eax
        jne objtool_LBB2_329
        mov rdi, r12
        lea rsi, [objtool_L_str_12]
        call same
        test eax, eax
        jne objtool_LBB2_329
        mov rdi, r12
        lea rsi, [objtool_L_str_13]
        call same
        mov bl, 1
        test eax, eax
        jne objtool_LBB2_330
        mov rdi, r12
        lea rsi, [objtool_L_str_14]
        call same
        test eax, eax
        jne objtool_LBB2_330
        mov rdi, r12
        lea rsi, [objtool_L_str_15]
        call same
        test eax, eax
        je objtool_LBB2_38
        mov byte[wildcard], 1
        jmp objtool_LBB2_44
objtool_LBB2_38:
        mov rdi, r12
        lea rsi, [objtool_L_str_16]
        call same
        test eax, eax
        je objtool_LBB2_40
        mov byte[verbose], 1
        jmp objtool_LBB2_44
objtool_LBB2_40:
        mov rdi, r12
        lea rsi, [objtool_L_str_17]
        call same
        test eax, eax
        je objtool_LBB2_42
        mov byte[deterministic], 1
        jmp objtool_LBB2_44
objtool_LBB2_42:
        mov rdi, r12
        lea rsi, [objtool_L_str_18]
        call same
        test eax, eax
        je objtool_LBB2_46
        mov byte[deterministic], 0
objtool_LBB2_44:
        xor r15d, r15d
objtool_LBB2_45:
        lea rdx, [paths]
        lea rsi, [files]
        jmp objtool_LBB2_31
objtool_LBB2_46:
        mov rdi, r12
        lea rsi, [objtool_L_str_19]
        call same
        push 1
        pop rcx
        test eax, eax
        je objtool_LBB2_48
objtool_LBB2_47:
        mov dword[dwo], ecx
        xor r15d, r15d
        mov byte[unused], r15b
        mov byte[debug], r15b
        mov byte[all], r15b
        mov byte[debug_only], r15b
        jmp objtool_LBB2_45
objtool_LBB2_48:
        cmp dword[rbp - 64], 0
        je objtool_LBB2_51
objtool_LBB2_49:
        mov rdi, r12
        lea rsi, [objtool_L_str_21]
        call same
        test eax, eax
        je objtool_LBB2_52
        and dword[dwo], 0
        mov byte[debug_only], 1
        xor r15d, r15d
        mov byte[unused], r15b
        mov byte[debug], r15b
        mov byte[all], r15b
        jmp objtool_LBB2_45
objtool_LBB2_51:
        mov rdi, r12
        lea rsi, [objtool_L_str_20]
        call same
        push 2
        pop rcx
        test eax, eax
        jne objtool_LBB2_47
        jmp objtool_LBB2_49
objtool_LBB2_52:
        mov rdi, r12
        lea rsi, [objtool_L_str_22]
        call same
        test eax, eax
        je objtool_LBB2_54
        mov byte[all], 1
        jmp objtool_LBB2_58
objtool_LBB2_54:
        mov rdi, r12
        lea rsi, [objtool_L_str_23]
        call same
        test eax, eax
        je objtool_LBB2_56
        mov byte[debug], 1
        jmp objtool_LBB2_58
objtool_LBB2_56:
        mov rdi, r12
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
        mov rdi, r12
        lea rsi, [objtool_L_str_25]
        call same
        test eax, eax
        je objtool_LBB2_61
        mov al, 1
        mov byte[keep], al
        mov byte[keep_files], al
        jmp objtool_LBB2_44
objtool_LBB2_61:
        cmp dword[rbp - 64], 0
        je objtool_LBB2_64
objtool_LBB2_62:
        mov rdi, r12
        lea rsi, [objtool_L_str_28]
        call same
        test eax, eax
        je objtool_LBB2_66
        mov byte[locals], 1
        jmp objtool_LBB2_44
objtool_LBB2_64:
        mov rdi, r12
        lea rsi, [objtool_L_str_26]
        call same
        test eax, eax
        je objtool_LBB2_68
        mov al, 1
        mov byte[elf_rules], al
        mov byte[weaken_all], al
        jmp objtool_LBB2_44
objtool_LBB2_66:
        mov rdi, r12
        lea rsi, [objtool_L_str_29]
        call same
        test eax, eax
        je objtool_LBB2_70
        mov byte[temporary], 1
        jmp objtool_LBB2_44
objtool_LBB2_68:
        mov rdi, r12
        lea rsi, [objtool_L_str_27]
        call same
        test eax, eax
        je objtool_LBB2_62
        mov al, 1
        mov byte[elf_rules], al
        mov byte[localize_hidden], al
        jmp objtool_LBB2_44
objtool_LBB2_70:
        movzx r15d, byte[r12 + 1]
        cmp r15d, 45
        je objtool_LBB2_99
        test r15d, r15d
        je objtool_LBB2_332
        add r12, 2
objtool_LBB2_73:
        cmp r15b, 68
        je objtool_LBB2_87
        movzx eax, r15b
        cmp eax, 83
        je objtool_LBB2_89
        cmp eax, 85
        je objtool_LBB2_91
        cmp eax, 88
        je objtool_LBB2_84
        mov qword[rbp - 72], r12
        cmp eax, 118
        je objtool_LBB2_85
        mov qword[rbp - 48], rax
        cmp eax, 119
        je objtool_LBB2_86
        cmp dword[rbp - 48], 120
        je objtool_LBB2_88
        cmp dword[rbp - 48], 0
        je objtool_LBB2_44
        cmp dword[rbp - 64], 0
        je objtool_LBB2_92
        cmp r15b, 115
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
        mov byte[locals], 1
        jmp objtool_LBB2_96
objtool_LBB2_89:
        and dword[dwo], 0
        mov byte[debug_only], 0
        cmp dword[rbp - 64], 0
        je objtool_LBB2_98
        mov byte[debug], 1
        jmp objtool_LBB2_97
objtool_LBB2_91:
        mov byte[deterministic], 0
        jmp objtool_LBB2_97
objtool_LBB2_92:
        mov rax, qword[rbp - 48]
        add eax, -66
        cmp eax, 45
        ja objtool_LBB2_138
        mov rcx, 154618822656
        bt rcx, rax
        jae objtool_LBB2_107
        mov byte[debug], 1
objtool_LBB2_95:
        mov byte[debug_only], 0
        and dword[dwo], 0
objtool_LBB2_96:
        mov r12, qword[rbp - 72]
objtool_LBB2_97:
        mov r15b, byte[r12]
        inc r12
        jmp objtool_LBB2_73
objtool_LBB2_98:
        mov byte[all], 1
        jmp objtool_LBB2_97
objtool_LBB2_99:
        mov rdi, r12
        push 61
        pop rsi
        call split
        mov qword[rbp - 72], rax
        mov rdi, r12
        lea rsi, [objtool_L_str_30]
        call same
        push 82
        pop rcx
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB2_106
        mov rdi, r12
        lea rsi, [objtool_L_str_31]
        call same
        push 78
        pop rcx
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB2_106
        mov rdi, r12
        lea rsi, [objtool_L_str_32]
        call same
        push 75
        pop rcx
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB2_106
        mov rdi, r12
        lea rsi, [objtool_L_str_33]
        call same
        push 106
        pop rcx
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB2_106
        mov rdi, r12
        lea rsi, [objtool_L_str_34]
        call same
        push 73
        pop rcx
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB2_106
        mov rdi, r12
        lea rsi, [objtool_L_str_35]
        call same
        push 79
        pop rcx
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB2_106
        mov rdi, r12
        lea rsi, [objtool_L_str_36]
        call same
        push 66
        pop rcx
        mov qword[rbp - 48], rcx
        test eax, eax
        je objtool_LBB2_241
objtool_LBB2_106:
        cmp qword[rbp - 72], 0
        jne objtool_LBB2_111
        jmp objtool_LBB2_109
objtool_LBB2_107:
        mov rcx, 36283883795073
        bt rcx, rax
        jae objtool_LBB2_138
objtool_LBB2_108:
        mov rax, qword[rbp - 72]
        mov al, byte[rax]
        test al, al
        jne objtool_LBB2_112
objtool_LBB2_109:
        inc r13d
        xor r15d, r15d
        cmp r13d, r14d
        jge objtool_LBB2_332
        movsxd rax, r13d
        lea rcx, [paths]
        mov rax, qword[rcx + 8*rax]
        mov qword[rbp - 72], rax
        test rax, rax
        je objtool_LBB2_332
objtool_LBB2_111:
        mov rax, qword[rbp - 72]
        mov al, byte[rax]
objtool_LBB2_112:
        xor r15d, r15d
        test al, al
        jne objtool_LBB2_114
        mov rcx, qword[rbp - 48]
        add ecx, -261
        cmp ecx, -2
        jb objtool_LBB2_332
objtool_LBB2_114:
        cmp dword[rbp - 48], 79
        je objtool_LBB2_117
        cmp dword[rbp - 48], 73
        jne objtool_LBB2_120
        mov rdi, qword[rbp - 72]
        call format_code
        mov dword[input_format], eax
        jmp objtool_LBB2_118
objtool_LBB2_117:
        mov rdi, qword[rbp - 72]
        call format_code
        mov dword[output_format], eax
objtool_LBB2_118:
        xor r15d, r15d
        cmp dword[input_format], 0
        js objtool_LBB2_332
        cmp dword[output_format], 0
        lea rdx, [paths]
        lea rsi, [files]
        jns objtool_LBB2_31
        jmp objtool_LBB2_332
objtool_LBB2_120:
        mov rcx, qword[rbp - 48]
        add ecx, -265
        cmp ecx, 1
        ja objtool_LBB2_126
        cmp al, 45
        jne objtool_LBB2_123
        cmp dword[rbp - 48], 266
        je objtool_LBB2_780
objtool_LBB2_123:
        mov rdi, qword[rbp - 72]
        lea rsi, [rbp - 336]
        call symbol_value
        test eax, eax
        je objtool_LBB2_780
        mov byte[padding], 1
        mov r15, qword[rbp - 336]
        cmp dword[rbp - 48], 266
        jne objtool_LBB2_135
        mov qword[pad_to], r15
        jmp objtool_LBB2_118
objtool_LBB2_126:
        mov rcx, qword[rbp - 48]
        add ecx, -263
        cmp ecx, 2
        jb objtool_LBB2_129
        cmp dword[rbp - 48], 105
        je objtool_LBB2_129
        cmp dword[rbp - 48], 98
        jne objtool_LBB2_149
objtool_LBB2_129:
        xor ecx, ecx
        cmp al, 43
        sete cl
        mov rax, qword[rbp - 72]
        mov al, byte[rax + rcx]
        test al, al
        je objtool_LBB2_778
        mov rdx, qword[rbp - 72]
        lea rsi, [rdx + rcx]
        inc rsi
        xor ecx, ecx
objtool_LBB2_131:
        test al, al
        je objtool_LBB2_141
        movsx edx, al
        lea edi, [rdx - 48]
        cmp edi, 9
        ja objtool_LBB2_778
        mov eax, -2147483601
        sub eax, edx
        xor edx, edx
        push 10
        pop r8
        div r8d
        cmp ecx, eax
        ja objtool_LBB2_778
        imul ecx, ecx, 10
        add ecx, edi
        mov al, byte[rsi]
        inc rsi
        jmp objtool_LBB2_131
objtool_LBB2_135:
        cmp r15, 256
        jb objtool_LBB2_137
        lea rdi, [objtool_L_str_69]
        call print
objtool_LBB2_137:
        mov byte[gap_byte], r15b
        jmp objtool_LBB2_118
objtool_LBB2_138:
        cmp dword[rbp - 64], 0
        jne objtool_LBB2_781
        movzx eax, r15b
        add eax, -71
        cmp eax, 34
        ja objtool_LBB2_781
        mov rcx, 17314152481
        bt rcx, rax
        jb objtool_LBB2_108
        jmp objtool_LBB2_781
objtool_LBB2_141:
        cmp dword[rbp - 48], 98
        je objtool_LBB2_143
        test ecx, ecx
        je objtool_LBB2_778
objtool_LBB2_143:
        cmp dword[rbp - 48], 263
        jne objtool_LBB2_145
        mov eax, ecx
        and eax, 1
        jne objtool_LBB2_779
objtool_LBB2_145:
        cmp dword[rbp - 48], 263
        je objtool_LBB2_157
        cmp dword[rbp - 48], 98
        je objtool_LBB2_203
        cmp dword[rbp - 48], 105
        jne objtool_LBB2_204
        mov dword[stride], ecx
        jmp objtool_LBB2_118
objtool_LBB2_149:
        cmp dword[rbp - 48], 267
        jb objtool_LBB2_158
        mov eax, dword[map_count]
        cmp rax, 128
        je objtool_LBB2_332
        mov rcx, qword[rbp - 48]
        add ecx, -267
        mov qword[rbp - 48], rcx
        mov ecx, dword[map_size]
        mov edx, 65536
        sub edx, ecx
        mov rsi, rcx
        lea rcx, [map_text]
        add rsi, rcx
        add rsi, rax
        mov rdi, qword[rbp - 72]
        mov qword[rbp - 56], rsi
        call load_bounded
        test rax, rax
        js objtool_LBB2_783
        cmp dword[rbp - 48], 6
        je objtool_LBB2_154
        test rax, rax
        je objtool_LBB2_783
objtool_LBB2_154:
        mov ecx, dword[map_count]
        lea edx, [rcx + 1]
        mov dword[map_count], edx
        lea rdx, [map_files]
        mov rsi, qword[rbp - 72]
        mov qword[rdx + 8*rcx], rsi
        add dword[map_size], eax
        mov rsi, qword[rbp - 56]
        lea rcx, [rsi + rax]
        mov qword[rbp - 88], rcx
        mov byte[rsi + rax], 0
        cmp dword[rbp - 48], 6
        lea rcx, [objtool_L_str_85]
        lea rdx, [objtool_L_str_84]
        cmove rcx, rdx
        mov qword[option_error], rcx
        mov rcx, rsi
objtool_LBB2_155:
        cmp rcx, qword[rbp - 88]
        jae objtool_LBB2_181
        cmp byte[rcx], 0
        lea rcx, [rcx + 1]
        jne objtool_LBB2_155
        jmp objtool_LBB2_332
objtool_LBB2_157:
        mov dword[reverse_group], ecx
        jmp objtool_LBB2_118
objtool_LBB2_158:
        cmp dword[rbp - 48], 66
        je objtool_LBB2_206
        cmp dword[rbp - 48], 71
        je objtool_LBB2_208
        cmp dword[rbp - 48], 75
        je objtool_LBB2_209
        cmp dword[rbp - 48], 76
        je objtool_LBB2_210
        cmp dword[rbp - 48], 78
        je objtool_LBB2_211
        push 1
        pop rdi
        cmp dword[rbp - 48], 82
        je objtool_LBB2_226
        cmp dword[rbp - 48], 87
        je objtool_LBB2_212
        cmp dword[rbp - 48], 97
        je objtool_LBB2_213
        cmp dword[rbp - 48], 102
        je objtool_LBB2_214
        cmp dword[rbp - 48], 106
        je objtool_LBB2_215
        cmp dword[rbp - 48], 110
        je objtool_LBB2_216
        cmp dword[rbp - 48], 111
        je objtool_LBB2_217
        cmp dword[rbp - 48], 112
        je objtool_LBB2_220
        cmp dword[rbp - 48], 114
        je objtool_LBB2_221
        cmp dword[rbp - 48], 117
        je objtool_LBB2_222
        cmp dword[rbp - 48], 256
        je objtool_LBB2_223
        cmp dword[rbp - 48], 257
        je objtool_LBB2_224
        cmp dword[rbp - 48], 262
        je objtool_LBB2_228
        cmp dword[rbp - 48], 259
        je objtool_LBB2_235
        cmp dword[rbp - 48], 260
        je objtool_LBB2_236
        cmp dword[rbp - 48], 261
        je objtool_LBB2_237
        cmp dword[rbp - 48], 258
        jne objtool_LBB2_332
        mov rdi, qword[rbp - 72]
        mov qword[symbol_prefix], rdi
        call length
        mov dword[prefix_len], eax
        jmp objtool_LBB2_118
objtool_LBB2_181:
        cmp rax, 3
        jl objtool_LBB2_183
        mov r12, qword[rbp - 56]
        mov rdi, r12
        lea rsi, [objtool_L_str_86]
        call starts
        xor ecx, ecx
        test eax, eax
        setne cl
        lea rax, [rcx + 2*rcx]
        add r12, rax
        mov qword[rbp - 56], r12
objtool_LBB2_183:
        push 1
        pop rax
        mov dword[rbp - 80], eax
objtool_LBB2_184:
        mov rax, qword[rbp - 88]
        cmp qword[rbp - 56], rax
        jae objtool_LBB2_205
        mov rax, qword[rbp - 56]
        mov qword[rbp - 224], rax
objtool_LBB2_186:
        mov rax, qword[rbp - 88]
        cmp qword[rbp - 56], rax
        jae objtool_LBB2_193
        mov rax, qword[rbp - 56]
        movzx ecx, byte[rax]
        cmp ecx, 10
        je objtool_LBB2_190
        cmp ecx, 13
        je objtool_LBB2_190
        inc qword[rbp - 56]
        jmp objtool_LBB2_186
objtool_LBB2_190:
        mov rdx, qword[rbp - 56]
        lea rax, [rdx + 1]
        mov byte[rdx], 0
        cmp rax, qword[rbp - 88]
        jae objtool_LBB2_192
        mov rdi, qword[rbp - 56]
        movsx edx, byte[rdi + 1]
        xor esi, esi
        cmp cl, 13
        setne sil
        lea ecx, [rsi + 2*rsi]
        add ecx, 10
        add rdi, 2
        cmp ecx, edx
        cmovne rdi, rax
        mov qword[rbp - 56], rdi
        jmp objtool_LBB2_193
objtool_LBB2_192:
        mov qword[rbp - 56], rax
objtool_LBB2_193:
        mov rdi, qword[rbp - 224]
        push 35
        pop rsi
        call split
        lea rdi, [rbp - 224]
        call map_field
        mov qword[rbp - 104], rax
        cmp byte[rax], 0
        je objtool_LBB2_202
        lea rdi, [rbp - 224]
        call map_field
        mov r12, rax
        cmp dword[rbp - 48], 6
        jne objtool_LBB2_197
        lea rdi, [rbp - 224]
        call map_field
        cmp byte[rax], 0
        jne objtool_LBB2_332
        mov rdi, qword[rbp - 104]
        mov rsi, r12
        call rename_pair
        test eax, eax
        jne objtool_LBB2_202
        jmp objtool_LBB2_332
objtool_LBB2_197:
        cmp byte[r12], 0
        je objtool_LBB2_201
        mov byte[rbp - 325], 0
        lea r12, [rbp - 325]
        mov ecx, dword[rbp - 80]
objtool_LBB2_199:
        mov eax, ecx
        xor edx, edx
        push 10
        pop rsi
        div esi
        or dl, 48
        mov byte[r12 - 1], dl
        dec r12
        cmp ecx, 9
        mov ecx, eax
        ja objtool_LBB2_199
        lea rdi, [objtool_L_str_87]
        call print
        mov rdi, qword[rbp - 72]
        call print
        lea rdi, [objtool_L_str_88]
        call print
        mov rdi, r12
        call print
        lea rdi, [objtool_L_str_89]
        call print
objtool_LBB2_201:
        mov rdi, qword[rbp - 48]
        mov rsi, qword[rbp - 104]
        call rule
        test eax, eax
        je objtool_LBB2_782
objtool_LBB2_202:
        inc dword[rbp - 80]
        jmp objtool_LBB2_184
objtool_LBB2_203:
        mov dword[lane], ecx
        push 1
        pop rax
        mov dword[rbp - 208], eax
        jmp objtool_LBB2_118
objtool_LBB2_204:
        mov dword[lane_width], ecx
        push 1
        pop rax
        mov dword[rbp - 160], eax
        jmp objtool_LBB2_118
objtool_LBB2_205:
        and qword[option_error], 0
        jmp objtool_LBB2_118
objtool_LBB2_206:
        mov rdi, qword[rbp - 72]
        lea rsi, [objtool_L_str_74]
        call same
        test eax, eax
        jne objtool_LBB2_118
        mov rdi, qword[rbp - 72]
        lea rsi, [objtool_L_str_75]
        call same
        jmp objtool_LBB2_227
objtool_LBB2_208:
        push 9
        jmp objtool_LBB2_225
objtool_LBB2_209:
        push 5
        jmp objtool_LBB2_225
objtool_LBB2_210:
        push 7
        jmp objtool_LBB2_225
objtool_LBB2_211:
        push 4
        jmp objtool_LBB2_225
objtool_LBB2_212:
        push 10
        jmp objtool_LBB2_225
objtool_LBB2_213:
        push 12
        jmp objtool_LBB2_225
objtool_LBB2_214:
        push 3
        jmp objtool_LBB2_225
objtool_LBB2_215:
        xor edi, edi
        jmp objtool_LBB2_226
objtool_LBB2_216:
        push 6
        jmp objtool_LBB2_225
objtool_LBB2_217:
        cmp dword[rbp - 64], 0
        je objtool_LBB2_332
        cmp qword[output_path], 0
        jne objtool_LBB2_332
        mov rax, qword[rbp - 72]
        mov qword[output_path], rax
        jmp objtool_LBB2_118
objtool_LBB2_220:
        push 14
        jmp objtool_LBB2_225
objtool_LBB2_221:
        push 2
        jmp objtool_LBB2_225
objtool_LBB2_222:
        push 13
        jmp objtool_LBB2_225
objtool_LBB2_223:
        push 8
        jmp objtool_LBB2_225
objtool_LBB2_224:
        push 11
objtool_LBB2_225:
        pop rdi
objtool_LBB2_226:
        mov rsi, qword[rbp - 72]
        call rule
objtool_LBB2_227:
        test eax, eax
        jne objtool_LBB2_118
        jmp objtool_LBB2_332
objtool_LBB2_228:
        mov rdi, qword[rbp - 72]
        push 61
        pop rsi
        call split
        mov qword[rbp - 56], rax
        test rax, rax
        je objtool_LBB2_785
        mov rax, qword[rbp - 72]
        cmp byte[rax], 0
        je objtool_LBB2_785
        mov rax, qword[rbp - 56]
        cmp byte[rax], 0
        je objtool_LBB2_785
        mov eax, dword[add_count]
        cmp eax, 128
        je objtool_LBB2_785
        imul r15, rax, 48
        add r15, 48
        xor ecx, ecx
objtool_LBB2_233:
        lea r12, [rcx + 48]
        cmp r15, r12
        je objtool_LBB2_267
        lea rax, [additions]
        mov rsi, qword[rcx + rax]
        mov rdi, qword[rbp - 72]
        call same
        mov rcx, r12
        test eax, eax
        je objtool_LBB2_233
        jmp objtool_LBB2_784
objtool_LBB2_235:
        mov rax, qword[rbp - 72]
        mov qword[section_prefix], rax
        jmp objtool_LBB2_118
objtool_LBB2_236:
        mov rax, qword[rbp - 72]
        mov qword[alloc_prefix], rax
        jmp objtool_LBB2_118
objtool_LBB2_237:
        movsxd r12, dword[rule_count]
        cmp r12, 128
        je objtool_LBB2_332
        push 12
        pop rdi
        lea rsi, [objtool_L_str_73]
        call find_rule
        test rax, rax
        jne objtool_LBB2_332
        push 13
        pop rdi
        lea rsi, [objtool_L_str_73]
        call find_rule
        test rax, rax
        jne objtool_LBB2_332
        imul rax, r12, 48
        lea rdx, [rules]
        mov dword[rax + rdx], 12
        lea rcx, [objtool_L_str_73]
        mov qword[rax + rdx + 8], rcx
        mov rcx, qword[rbp - 72]
        mov qword[rax + rdx + 16], rcx
        or dword[rax + rdx + 24], -1
        and qword[rax + rdx + 32], 0
        and dword[rax + rdx + 40], 0
        and word[rax + rdx + 44], 0
        lea ecx, [r12 + 1]
        mov dword[rule_count], ecx
        mov cl, 1
        mov byte[rax + rdx + 46], cl
        mov byte[editing], cl
        jmp objtool_LBB2_118
objtool_LBB2_241:
        cmp dword[rbp - 64], 0
        je objtool_LBB2_292
objtool_LBB2_242:
        mov rdi, r12
        lea rsi, [objtool_L_str_44]
        call same
        push 114
        pop rcx
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB2_106
        mov rdi, r12
        lea rsi, [objtool_L_str_45]
        call same
        push 102
        pop rcx
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB2_106
        mov rdi, r12
        lea rsi, [objtool_L_str_46]
        call same
        push 110
        pop rcx
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB2_106
        xor r15d, r15d
        cmp dword[rbp - 64], 0
        jne objtool_LBB2_332
        mov rdi, r12
        lea rsi, [objtool_L_str_47]
        call same
        mov ecx, 273
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB2_106
        mov rdi, r12
        lea rsi, [objtool_L_str_48]
        call same
        mov ecx, 271
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB2_106
        mov rdi, r12
        lea rsi, [objtool_L_str_49]
        call same
        mov ecx, 272
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB2_106
        mov rdi, r12
        lea rsi, [objtool_L_str_50]
        call same
        mov ecx, 278
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB2_106
        mov rdi, r12
        lea rsi, [objtool_L_str_51]
        call same
        mov ecx, 274
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB2_106
        mov rdi, r12
        lea rsi, [objtool_L_str_52]
        call same
        mov ecx, 275
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB2_106
        mov rdi, r12
        lea rsi, [objtool_L_str_53]
        call same
        mov ecx, 276
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB2_106
        mov rdi, r12
        lea rsi, [objtool_L_str_54]
        call same
        mov ecx, 277
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB2_106
        mov rdi, r12
        lea rsi, [objtool_L_str_55]
        call same
        mov ecx, 258
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB2_106
        mov rdi, r12
        lea rsi, [objtool_L_str_56]
        call same
        mov ecx, 259
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB2_106
        mov rdi, r12
        lea rsi, [objtool_L_str_57]
        call same
        mov ecx, 260
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB2_106
        mov rdi, r12
        lea rsi, [objtool_L_str_58]
        call same
        push 76
        pop rcx
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB2_106
        mov rdi, r12
        lea rsi, [objtool_L_str_59]
        call same
        mov ecx, 256
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB2_106
        mov rdi, r12
        lea rsi, [objtool_L_str_60]
        call same
        push 71
        pop rcx
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB2_106
        mov rdi, r12
        lea rsi, [objtool_L_str_61]
        call same
        push 87
        pop rcx
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB2_106
        mov rdi, r12
        lea rsi, [objtool_L_str_62]
        call same
        mov ecx, 257
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB2_106
        mov rdi, r12
        lea rsi, [objtool_L_str_63]
        call same
        push 97
        pop rcx
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB2_106
        mov rdi, r12
        lea rsi, [objtool_L_str_64]
        call same
        mov ecx, 262
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB2_106
        mov rdi, r12
        lea rsi, [objtool_L_str_65]
        call same
        mov ecx, 261
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB2_106
        mov rdi, r12
        lea rsi, [objtool_L_str_66]
        call same
        push 117
        pop rcx
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB2_106
        mov rdi, r12
        lea rsi, [objtool_L_str_67]
        call same
        push 112
        pop rcx
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB2_106
        jmp objtool_LBB2_332
objtool_LBB2_267:
        mov r15, qword[rbp - 56]
        mov rdi, r15
        push 44
        pop rsi
        call split
        mov qword[rbp - 48], rax
        mov rdi, r15
        push 58
        pop rsi
        call split
        lea rcx, [rbp - 328]
        and qword[rcx + 32], 0
        xorps xmm0, xmm0
        movups dqword[rcx + 16], xmm0
        movups dqword[rcx], xmm0
        mov rcx, qword[rbp - 72]
        mov qword[rbp - 336], rcx
        test rax, rax
        je objtool_LBB2_270
        mov rcx, qword[rbp - 56]
        cmp byte[rcx], 0
        je objtool_LBB2_785
        mov rcx, qword[rbp - 56]
        mov qword[rbp - 328], rcx
        mov qword[rbp - 56], rax
objtool_LBB2_270:
        mov rdi, qword[rbp - 56]
        lea rsi, [rbp - 312]
        call symbol_value
        test eax, eax
        je objtool_LBB2_785
        xor r15d, r15d
        mov rax, qword[rbp - 48]
        neg rax
        mov eax, 0
        sbb eax, eax
        or eax, 1
        mov dword[rbp - 72], eax
        mov rax, qword[rbp - 320]
        mov qword[rbp - 56], rax
objtool_LBB2_272:
        mov eax, dword[rbp - 72]
objtool_LBB2_273:
        mov dword[rbp - 72], eax
        mov r12, qword[rbp - 48]
        mov ecx, r15d
objtool_LBB2_274:
        mov r15d, ecx
        test r12, r12
        je objtool_LBB2_299
        mov rdi, r12
        push 44
        pop rsi
        call split
        mov qword[rbp - 48], rax
        mov rdi, r12
        lea rsi, [objtool_L_str_94]
        call same
        test eax, eax
        jne objtool_LBB2_284
        mov rdi, r12
        lea rsi, [objtool_L_str_95]
        call same
        test eax, eax
        jne objtool_LBB2_283
        mov rdi, r12
        lea rsi, [objtool_L_str_96]
        call same
        test eax, eax
        jne objtool_LBB2_283
        mov rdi, r12
        lea rsi, [objtool_L_str_97]
        call same
        test eax, eax
        jne objtool_LBB2_285
        mov rdi, r12
        lea rsi, [objtool_L_str_98]
        call same
        push 2
        pop rcx
        test eax, eax
        jne objtool_LBB2_281
        mov rdi, r12
        lea rsi, [objtool_L_str_99]
        call same
        push 1
        pop rcx
        test eax, eax
        je objtool_LBB2_289
objtool_LBB2_281:
        mov r12, qword[rbp - 48]
        test r15d, r15d
        je objtool_LBB2_274
        mov r12, qword[rbp - 48]
        cmp r15d, ecx
        je objtool_LBB2_274
        jmp objtool_LBB2_785
objtool_LBB2_283:
        push 1
        jmp objtool_LBB2_286
objtool_LBB2_284:
        xor eax, eax
        jmp objtool_LBB2_287
objtool_LBB2_285:
        push 2
objtool_LBB2_286:
        pop rax
objtool_LBB2_287:
        cmp dword[rbp - 72], 0
        js objtool_LBB2_273
        cmp dword[rbp - 72], eax
        je objtool_LBB2_273
        jmp objtool_LBB2_785
objtool_LBB2_289:
        mov rdi, r12
        lea rsi, [objtool_L_str_100]
        call starts
        test eax, eax
        je objtool_LBB2_785
        cmp byte[r12 + 7], 0
        je objtool_LBB2_785
        add r12, 7
        cmp qword[rbp - 56], 0
        mov qword[rbp - 56], r12
        je objtool_LBB2_272
        jmp objtool_LBB2_785
objtool_LBB2_292:
        mov rdi, r12
        lea rsi, [objtool_L_str_37]
        call same
        mov ecx, 265
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB2_106
        mov rdi, r12
        lea rsi, [objtool_L_str_38]
        call same
        mov ecx, 266
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB2_106
        mov rdi, r12
        lea rsi, [objtool_L_str_39]
        call same
        mov ecx, 263
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB2_106
        mov rdi, r12
        lea rsi, [objtool_L_str_40]
        call same
        push 98
        pop rcx
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB2_106
        mov rdi, r12
        lea rsi, [objtool_L_str_41]
        call same
        mov ecx, 264
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB2_106
        mov rdi, r12
        lea rsi, [objtool_L_str_42]
        call same
        test eax, eax
        je objtool_LBB2_242
        mov rcx, qword[rbp - 72]
        test rcx, rcx
        lea rax, [objtool_L_str_43]
        cmove rcx, rax
        mov qword[rbp - 72], rcx
        push 105
        pop rax
        mov qword[rbp - 48], rax
        jmp objtool_LBB2_111
objtool_LBB2_299:
        mov rax, qword[rbp - 56]
        mov qword[rbp - 320], rax
        mov ecx, dword[rbp - 72]
        test ecx, ecx
        mov eax, 0
        cmovle ecx, eax
        shl ecx, 4
        or ecx, r15d
        mov dword[rbp - 304], ecx
        mov eax, dword[add_count]
        lea ecx, [rax + 1]
        mov dword[add_count], ecx
        imul rax, rax, 48
        movups xmm0, dqword[rbp - 320]
        lea rcx, [additions]
        movups dqword[rax + rcx + 16], xmm0
        movups xmm0, dqword[rbp - 336]
        movups dqword[rax + rcx], xmm0
        movups xmm0, dqword[rbp - 304]
        movups dqword[rax + rcx + 32], xmm0
        mov byte[elf_rules], 1
        jmp objtool_LBB2_118
objtool_LBB2_300:
        cmp byte[padding], 1
        jne objtool_LBB2_307
        mov eax, dword[output_format]
        cmp eax, 1
        je objtool_LBB2_307
        cmp dword[input_format], 1
        jne objtool_LBB2_324
        cmp eax, 3
        je objtool_LBB2_324
        test byte[editing], 1
        jne objtool_LBB2_324
        cmp dword[dwo], 0
        jne objtool_LBB2_324
        test byte[debug_only], 1
        jne objtool_LBB2_324
objtool_LBB2_307:
        mov eax, dword[stride]
        test eax, eax
        push 1
        pop r13
        mov r8d, dword[rbp - 64]
        mov ecx, dword[rbp - 208]
        jne objtool_LBB2_318
        test ecx, ecx
        jne objtool_LBB2_318
        cmp dword[rbp - 160], 0
        jne objtool_LBB2_318
objtool_LBB2_310:
        mov eax, dword[file_count]
        xor r15d, r15d
        mov bl, 1
        test eax, eax
        je objtool_LBB2_334
        cmp eax, 2
        jl objtool_LBB2_314
        test r8d, r8d
        je objtool_LBB2_314
        cmp qword[output_path], 0
        jne objtool_LBB2_334
objtool_LBB2_314:
        test r8d, r8d
        je objtool_LBB2_772
        mov eax, dword[rule_count]
        xor ecx, ecx
        test eax, eax
        cmovle eax, ecx
        imul rdx, rax, 48
        push 1
        pop rsi
        xor eax, eax
        lea rdi, [rules]
objtool_LBB2_316:
        cmp rdx, rcx
        je objtool_LBB2_763
        cmp dword[rcx + rdi], 4
        cmove eax, esi
        add rcx, 48
        jmp objtool_LBB2_316
objtool_LBB2_318:
        test ecx, ecx
        je objtool_LBB2_321
        sub eax, dword[lane]
        jbe objtool_LBB2_321
        cmp dword[lane_width], eax
        jbe objtool_LBB2_310
objtool_LBB2_321:
        lea rax, [objtool_L_str_77]
objtool_LBB2_322:
        mov qword[option_error], rax
        jmp objtool_LBB2_327
objtool_LBB2_323:
        xor r15d, r15d
        mov bl, 1
        jmp objtool_LBB2_333
objtool_LBB2_324:
        lea rax, [objtool_L_str_76]
objtool_LBB2_325:
        mov qword[option_error], rax
objtool_LBB2_326:
        push 1
        pop r13
        mov r8d, dword[rbp - 64]
objtool_LBB2_327:
        test r8d, r8d
        lea rax, [objtool_L_str_1]
        lea rdi, [objtool_L_str]
        cmove rdi, rax
        jmp objtool_LBB2_335
objtool_LBB2_328:
        mov r14d, eax
        jmp objtool_LBB2_333
objtool_LBB2_329:
        xor ebx, ebx
        push 2
        jmp objtool_LBB2_331
objtool_LBB2_330:
        push 3
objtool_LBB2_331:
        pop r15
objtool_LBB2_332:
        push 1
        pop r13
objtool_LBB2_333:
        mov r8d, dword[rbp - 64]
objtool_LBB2_334:
        test r8d, r8d
        lea rax, [objtool_L_str_1]
        lea rdi, [objtool_L_str]
        cmove rdi, rax
        cmp qword[option_error], 0
        je objtool_LBB2_338
objtool_LBB2_335:
        call print
        lea rdi, [objtool_L_str_2]
        call print
        mov rdi, qword[option_error]
        call print
        lea rdi, [objtool_L_str_3]
objtool_LBB2_336:
        call print
objtool_LBB2_337:
        mov eax, r13d
        add rsp, 344
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
objtool_LBB2_338:
        cmp r15d, 1
        je objtool_LBB2_341
        cmp r15d, 3
        jne objtool_LBB2_762
        call print
        lea rdi, [objtool_L_str_4]
        call print
        xor r13d, r13d
        jmp objtool_LBB2_337
objtool_LBB2_341:
        mov qword[rbp - 240], rdi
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
        je objtool_LBB2_771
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
        je objtool_LBB2_344
        movzx ecx, byte[editing]
        shl ecx, 26
        add rax, rcx
        mov qword[name_buffer], rax
        mov edx, dword[prefix_len]
        mov rdi, rax
        call memcpy
objtool_LBB2_344:
        lea r15, [rules]
        xor r12d, r12d
        xor r13d, r13d
objtool_LBB2_345:
        movsxd rax, dword[file_count]
        cmp r12, rax
        jge objtool_LBB2_337
        lea rax, [files]
        mov qword[rbp - 64], r12
        mov r12, qword[rax + 8*r12]
        mov rax, qword[output_path]
        test rax, rax
        cmove rax, r12
        mov qword[rbp - 208], rax
        and dword[name_conflict], 0
        and qword[transform_error], 0
        mov rsi, qword[source_bytes]
        mov rdi, r12
        mov edx, 67108864
        call snapshot
        lea r14, [objtool_L_str_108]
        test rax, rax
        js objtool_LBB2_677
        mov dword[input_size], eax
        call dump_only
        test eax, eax
        setne al
        cmp qword[output_path], 0
        sete cl
        and cl, al
        mov byte[rbp - 160], cl
        cmp byte[editing], 0
        jne objtool_LBB2_451
        cmp dword[dumps], 0
        jne objtool_LBB2_451
        cmp dword[map_count], 0
        jne objtool_LBB2_451
objtool_LBB2_350:
        cmp byte[verbose], 1
        jne objtool_LBB2_352
        lea rdi, [objtool_L_str_111]
        call print
        mov rdi, r12
        call print
        lea rdi, [objtool_L_str_112]
        call print
        mov rdi, qword[rbp - 208]
        call print
        lea rdi, [objtool_L_str_3]
        call print
objtool_LBB2_352:
        cmp dword[input_format], 1
        je objtool_LBB2_473
        mov r14d, dword[input_size]
        cmp r14d, 8
        jb objtool_LBB2_473
        mov rbx, qword[source_bytes]
        mov rdi, rbx
        lea rsi, [objtool_L_str_113]
        call starts
        test eax, eax
        je objtool_LBB2_473
        mov qword[rbp - 48], rbx
        mov dword[rbp - 72], r13d
        cmp dword[dumps], 0
        lea rax, [objtool_L_str_117]
        jne objtool_LBB2_664
        cmp dword[output_format], 1
        lea rax, [objtool_L_str_118]
        je objtool_LBB2_664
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
        mov qword[rbp - 128], rax
        mov dword[rbp - 176], 0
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
        mov edx, eax
objtool_LBB2_358:
        mov ebx, r14d
        sub ebx, edx
        mov qword[rbp - 88], rcx
        jbe objtool_LBB2_511
        mov qword[rbp - 56], rdx
        cmp ebx, 60
        jb objtool_LBB2_662
        mov r12d, dword[rbp - 56]
        add r12, qword[rbp - 48]
        cmp byte[r12 + 58], 96
        jne objtool_LBB2_662
        cmp byte[r12 + 59], 10
        jne objtool_LBB2_662
        lea rdi, [r12 + 16]
        push 12
        pop rsi
        push 10
        pop rdx
        xor ecx, ecx
        call ar_number
        test eax, eax
        je objtool_LBB2_662
        lea rdi, [r12 + 28]
        push 6
        pop rsi
        push 10
        pop rdx
        xor ecx, ecx
        call ar_number
        test eax, eax
        je objtool_LBB2_662
        lea rdi, [r12 + 34]
        push 6
        pop rsi
        push 10
        pop rdx
        xor ecx, ecx
        call ar_number
        test eax, eax
        je objtool_LBB2_662
        lea rdi, [r12 + 40]
        push 8
        pop rdx
        mov esi, edx
        xor ecx, ecx
        call ar_number
        test eax, eax
        je objtool_LBB2_662
        lea rdi, [r12 + 48]
        push 10
        pop rdx
        mov esi, edx
        lea rcx, [rbp - 156]
        call ar_number
        test eax, eax
        je objtool_LBB2_662
        mov edi, dword[rbp - 156]
        mov eax, edi
        and eax, 1
        lea esi, [rax + rdi]
        add ebx, -60
        cmp esi, ebx
        ja objtool_LBB2_662
        lea r8, [r12 + 60]
        test eax, eax
        je objtool_LBB2_370
        cmp byte[r8 + rdi], 10
        jne objtool_LBB2_662
objtool_LBB2_370:
        lea rcx, [r12 + 59]
        push 15
        pop rax
        xor r15d, r15d
objtool_LBB2_371:
        cmp r15, 16
        je objtool_LBB2_662
        mov r13d, eax
        inc r15
        dec rax
        cmp byte[r12 + r13], 32
        je objtool_LBB2_371
        cmp r15d, 16
        jne objtool_LBB2_376
        cmp byte[r12], 47
        jne objtool_LBB2_376
        mov rdx, qword[rbp - 56]
        cmp edx, 8
        je objtool_LBB2_380
        jmp objtool_LBB2_381
objtool_LBB2_376:
        mov qword[rbp - 200], rcx
        mov qword[rbp - 144], r8
        mov qword[rbp - 120], rdi
        mov qword[rbp - 168], rsi
        push 17
        pop rbx
        sub rbx, r15
        mov rdi, r12
        mov esi, ebx
        lea rdx, [objtool_L_str_126]
        call ar_label
        test eax, eax
        je objtool_LBB2_389
        mov rdx, qword[rbp - 56]
        cmp edx, 8
        mov rsi, qword[rbp - 168]
        mov rdi, qword[rbp - 120]
        mov r8, qword[rbp - 144]
        jne objtool_LBB2_381
        cmp r15d, 16
        je objtool_LBB2_380
        mov dword[archive+48], 8
        push 8
        pop rax
        mov dword[rbp - 96], eax
objtool_LBB2_380:
        mov qword[archive], r8
        mov dword[archive+24], edi
        mov rax, r8
        mov qword[rbp - 104], r8
        lea r15, [rules]
        jmp objtool_LBB2_430
objtool_LBB2_381:
        cmp qword[rbp - 104], 0
        je objtool_LBB2_662
        cmp dword[rbp - 80], 0
        jne objtool_LBB2_662
        cmp dword[rbp - 96], 4
        jne objtool_LBB2_662
        cmp qword[rbp - 112], 0
        jne objtool_LBB2_662
        cmp r15d, 16
        jne objtool_LBB2_662
        mov rcx, qword[rbp - 88]
        mov eax, ecx
        and eax, 1
        add eax, ecx
        add eax, 68
        cmp dword[rbp - 56], eax
        jne objtool_LBB2_662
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
objtool_LBB2_388:
        lea r15, [rules]
        mov rdx, qword[rbp - 56]
        jmp objtool_LBB2_430
objtool_LBB2_389:
        cmp r15d, 15
        mov rsi, qword[rbp - 168]
        mov rdx, qword[rbp - 120]
        mov r8, qword[rbp - 144]
        jne objtool_LBB2_400
        cmp byte[r12], 47
        jne objtool_LBB2_412
        cmp byte[r12 + 1], 47
        jne objtool_LBB2_412
        cmp qword[rbp - 136], 0
        jne objtool_LBB2_662
        cmp dword[rbp - 128], 0
        jne objtool_LBB2_662
        cmp dword[rbp - 80], 0
        jne objtool_LBB2_662
        mov qword[archive+16], r8
        mov dword[archive+32], edx
        xor eax, eax
objtool_LBB2_396:
        cmp rdx, rax
        je objtool_LBB2_435
        movzx ecx, byte[r8 + rax]
        cmp ecx, 10
        je objtool_LBB2_435
        test ecx, ecx
        je objtool_LBB2_434
        inc rax
        jmp objtool_LBB2_396
objtool_LBB2_400:
        and dword[rbp - 336], 0
        cmp ebx, 3
        jb objtool_LBB2_413
        mov rdi, r12
        lea rsi, [objtool_L_str_124]
        call starts
        test eax, eax
        je objtool_LBB2_413
        cmp qword[rbp - 136], 0
        jne objtool_LBB2_662
        cmp qword[rbp - 104], 0
        je objtool_LBB2_405
        cmp dword[rbp - 80], 0
        je objtool_LBB2_662
objtool_LBB2_405:
        lea rdi, [r12 + 3]
        push 14
        pop rsi
        sub esi, r15d
        push 10
        pop rdx
        lea rcx, [rbp - 336]
        call ar_number
        test eax, eax
        je objtool_LBB2_662
        mov eax, dword[rbp - 336]
        mov qword[rbp - 184], rax
        test eax, eax
        je objtool_LBB2_662
        mov rax, qword[rbp - 184]
        cmp eax, dword[rbp - 120]
        ja objtool_LBB2_662
        cmp dword[rbp - 184], 272
        ja objtool_LBB2_662
        mov rax, qword[rbp - 184]
        mov rdx, qword[rbp - 120]
        mov rcx, qword[rbp - 200]
objtool_LBB2_410:
        mov r15, rax
        sub rax, 1
        jb objtool_LBB2_431
        cmp byte[rcx + r15], 0
        je objtool_LBB2_410
        jmp objtool_LBB2_432
objtool_LBB2_412:
        and dword[rbp - 336], 0
objtool_LBB2_413:
        and dword[archive+60], 0
        push 16
        pop rax
        sub rax, r15
        mov r15, rax
        cmp byte[r12 + r13], 47
        cmovne r15d, ebx
        xor eax, eax
        mov qword[rbp - 184], rax
        mov rbx, r12
objtool_LBB2_414:
        cmp byte[r12], 47
        jne objtool_LBB2_423
        inc r12
        lea esi, [r15 - 1]
        mov rdi, r12
        push 10
        pop rdx
        lea rcx, [rbp - 224]
        call ar_number
        test eax, eax
        je objtool_LBB2_662
        mov eax, dword[rbp - 224]
        cmp eax, dword[rbp - 176]
        jae objtool_LBB2_662
        test rax, rax
        je objtool_LBB2_419
        lea ecx, [rax - 1]
        cmp dword[rbp - 152], 0
        mov rdx, qword[rbp - 136]
        movzx ecx, byte[rdx + rcx]
        mov edx, 0
        push 10
        pop rsi
        cmove edx, esi
        cmp edx, ecx
        jne objtool_LBB2_662
objtool_LBB2_419:
        mov rcx, qword[rbp - 136]
        cmp byte[rcx + rax], 32
        jb objtool_LBB2_662
        mov r13, r15
objtool_LBB2_421:
        cmp dword[rbp - 128], 4096
        je objtool_LBB2_662
        mov rcx, qword[rbp - 128]
        mov eax, ecx
        inc ecx
        mov dword[archive+36], ecx
        imul rax, rax, 36
        mov rsi, qword[rbp - 120]
        mov rdi, qword[rbp - 184]
        sub esi, edi
        mov rdx, qword[rbp - 56]
        lea r8, [archive]
        mov dword[rax + r8 + 76], edx
        mov dword[rax + r8 + 80], esi
        and dword[rax + r8 + 84], 0
        mov dword[rax + r8 + 88], edi
        mov dword[rax + r8 + 92], r13d
        and qword[rax + r8 + 96], 0
        and dword[rax + r8 + 104], 0
        and word[rax + r8 + 108], 0
        mov byte[rax + r8 + 110], 0
        mov eax, ecx
        mov qword[rbp - 128], rax
        mov rcx, qword[rbp - 88]
        jmp objtool_LBB2_429
objtool_LBB2_423:
        mov rdi, rbx
        mov esi, r15d
        call ar_name
        test eax, eax
        je objtool_LBB2_662
        mov rdi, rbx
        mov esi, r15d
        lea rdx, [objtool_L_str_127]
        call ar_label
        mov dword[rbp - 200], eax
        mov rdi, rbx
        mov r13, r15
        mov esi, r15d
        lea rdx, [objtool_L_str_128]
        call ar_label
        mov r12d, eax
        mov r15b, 1
        test eax, eax
        jne objtool_LBB2_427
        mov rdi, rbx
        mov rsi, r13
        mov qword[rbp - 256], r13
        lea rdx, [objtool_L_str_129]
        call ar_label
        test eax, eax
        setne r15b
        or eax, dword[rbp - 200]
        jne objtool_LBB2_427
        mov rdi, rbx
        mov rsi, qword[rbp - 256]
        lea rdx, [objtool_L_str_130]
        call ar_label
        test eax, eax
        je objtool_LBB2_421
objtool_LBB2_427:
        cmp dword[rbp - 56], 8
        jne objtool_LBB2_662
        mov rsi, qword[rbp - 184]
        mov eax, esi
        mov rdx, qword[rbp - 144]
        add rdx, rax
        mov qword[archive], rdx
        mov rcx, qword[rbp - 120]
        sub ecx, esi
        mov dword[archive+24], ecx
        movzx eax, r15b
        lea eax, [4*rax + 4]
        mov dword[rbp - 80], eax
        mov dword[archive+40], eax
        mov dword[archive+56], 1
        mov dword[archive+44], esi
        or r12d, dword[rbp - 200]
        mov dword[archive+52], r12d
        mov rax, rdx
        mov qword[rbp - 104], rdx
        mov rdx, qword[rbp - 56]
objtool_LBB2_429:
        mov edi, ecx
        lea r15, [rules]
        mov rsi, qword[rbp - 168]
objtool_LBB2_430:
        add edx, esi
        add edx, 60
        mov ecx, edi
        jmp objtool_LBB2_358
objtool_LBB2_431:
        xor r15d, r15d
objtool_LBB2_432:
        mov rbx, qword[rbp - 144]
        mov dword[archive+56], 1
        mov rcx, qword[rbp - 56]
        mov rax, qword[rbp - 184]
        add eax, ecx
        add eax, 60
        add ecx, edx
        add ecx, 60
        or ecx, eax
        test cl, 7
        je objtool_LBB2_414
        and dword[archive+60], 0
        jmp objtool_LBB2_414
objtool_LBB2_434:
        mov dword[archive+68], 1
        push 1
        pop rax
        mov dword[rbp - 152], eax
objtool_LBB2_435:
        xor eax, eax
        mov qword[rbp - 128], rax
        xor ebx, ebx
        cmp dword[rbp - 152], 0
        sete bl
        mov r15d, 0
        push 10
        pop rax
        cmove r15d, eax
        neg ebx
        xor ecx, ecx
objtool_LBB2_436:
        cmp ecx, edx
        jae objtool_LBB2_450
        lea eax, [rcx + 1]
        mov edi, ecx
        cmp eax, edx
        jne objtool_LBB2_440
        mov al, byte[r8 + rdi]
        cmp al, r15b
        je objtool_LBB2_450
        cmp al, 10
        je objtool_LBB2_450
objtool_LBB2_440:
        cmp ecx, edx
        mov r12d, edx
        cmova r12d, ecx
        mov rax, rdi
objtool_LBB2_441:
        cmp rax, rdx
        jae objtool_LBB2_445
        cmp byte[r8 + rax], r15b
        je objtool_LBB2_444
        inc rax
        jmp objtool_LBB2_441
objtool_LBB2_444:
        mov r12d, eax
objtool_LBB2_445:
        cmp r12d, edx
        je objtool_LBB2_662
        cmp r12d, ecx
        je objtool_LBB2_662
        cmp dword[rbp - 152], 0
        jne objtool_LBB2_449
        lea eax, [r12 - 1]
        cmp byte[r8 + rax], 47
        jne objtool_LBB2_662
objtool_LBB2_449:
        add rdi, r8
        mov esi, ebx
        sub esi, ecx
        add esi, r12d
        call ar_name
        mov r8, qword[rbp - 144]
        mov rdx, qword[rbp - 120]
        mov rsi, qword[rbp - 168]
        add r12d, eax
        mov ecx, r12d
        test eax, eax
        jne objtool_LBB2_436
        jmp objtool_LBB2_662
objtool_LBB2_450:
        mov eax, edx
        mov dword[rbp - 176], edx
        mov rax, qword[rbp - 88]
        mov edi, eax
        mov dword[rbp - 80], 0
        mov rax, r8
        mov qword[rbp - 136], r8
        jmp objtool_LBB2_388
objtool_LBB2_451:
        cmp byte[rbp - 160], 0
        je objtool_LBB2_474
objtool_LBB2_452:
        xor ebx, ebx
objtool_LBB2_453:
        movsxd rax, dword[rule_count]
        cmp rbx, rax
        jge objtool_LBB2_482
        imul r14, rbx, 48
        cmp dword[r14 + r15], 12
        jl objtool_LBB2_472
        lea r15, [rules]
        mov rdi, qword[r14 + r15 + 16]
        lea rsi, [path_a]
        call normalize
        test eax, eax
        je objtool_LBB2_480
        cmp byte[rbp - 160], 0
        jne objtool_LBB2_458
        mov rdi, qword[rbp - 208]
        call distinct
        test eax, eax
        je objtool_LBB2_480
objtool_LBB2_458:
        lea rax, [r15 + r14]
        cmp dword[rax], 14
        jne objtool_LBB2_472
        mov rdi, r12
        call distinct
        test eax, eax
        je objtool_LBB2_481
        lea r15, [rules]
        lea rax, [r14 + r15]
        add rax, 16
        mov rdi, qword[rax]
        call writable
        test eax, eax
        je objtool_LBB2_480
        lea r14, [map_files]
        xor r15d, r15d
objtool_LBB2_462:
        mov eax, dword[map_count]
        cmp r15, rax
        jae objtool_LBB2_464
        mov rdi, qword[r14]
        call distinct
        inc r15
        add r14, 8
        test eax, eax
        jne objtool_LBB2_462
        jmp objtool_LBB2_481
objtool_LBB2_464:
        mov eax, dword[rule_count]
        lea r14, [rules+16]
        xor r15d, r15d
objtool_LBB2_465:
        movsxd rcx, eax
        cmp r15, rcx
        jge objtool_LBB2_472
        mov ecx, dword[r14 - 16]
        lea edx, [rcx - 12]
        cmp edx, 2
        jae objtool_LBB2_469
objtool_LBB2_467:
        mov rdi, qword[r14]
        call distinct
        test eax, eax
        je objtool_LBB2_481
        mov eax, dword[rule_count]
        jmp objtool_LBB2_471
objtool_LBB2_469:
        cmp ecx, 14
        jne objtool_LBB2_471
        cmp r15, rbx
        jb objtool_LBB2_467
objtool_LBB2_471:
        inc r15
        add r14, 48
        jmp objtool_LBB2_465
objtool_LBB2_472:
        inc rbx
        lea r15, [rules]
        jmp objtool_LBB2_453
objtool_LBB2_473:
        mov rdi, r12
        call rewrite_object
        jmp objtool_LBB2_665
objtool_LBB2_474:
        mov rdi, qword[rbp - 208]
        call writable
        lea r14, [objtool_L_str_109]
        test eax, eax
        je objtool_LBB2_677
        cmp dword[map_count], 0
        je objtool_LBB2_452
        mov rdi, qword[rbp - 208]
        lea rsi, [path_a]
        call normalize
        lea r14, [objtool_L_str_109]
        test eax, eax
        je objtool_LBB2_677
        lea rbx, [map_files]
        xor r14d, r14d
objtool_LBB2_478:
        mov eax, dword[map_count]
        cmp r14, rax
        jae objtool_LBB2_452
        mov rdi, qword[rbx]
        call distinct
        inc r14
        add rbx, 8
        test eax, eax
        jne objtool_LBB2_478
objtool_LBB2_480:
        lea r14, [objtool_L_str_109]
        jmp objtool_LBB2_677
objtool_LBB2_481:
        lea r14, [objtool_L_str_109]
objtool_LBB2_676:
        lea r15, [rules]
        jmp objtool_LBB2_677
objtool_LBB2_482:
        cmp byte[editing], 1
        jne objtool_LBB2_350
        xor r14d, r14d
        xor esi, esi
        mov dword[rbp - 72], r13d
objtool_LBB2_484:
        movsxd rcx, eax
        cmp r14, rcx
        jge objtool_LBB2_350
        imul rdx, r14, 48
        mov ecx, dword[rdx + r15]
        and ecx, -2
        cmp ecx, 12
        jne objtool_LBB2_508
        mov eax, esi
        mov r8, qword[section_bytes]
        mov qword[rbp - 88], rax
        add r8, rax
        cmp byte[rdx + r15 + 46], 0
        mov qword[rbp - 56], rdx
        mov rbx, qword[rdx + r15 + 16]
        mov dword[rbp - 48], esi
        je objtool_LBB2_506
        mov qword[rbp - 96], r14
        lea rax, [rbx + 1]
        mov r14, rbx
        mov rsi, 35184372090881
objtool_LBB2_488:
        movzx ecx, byte[rax - 1]
        lea edx, [rcx - 47]
        cmp edx, 45
        ja objtool_LBB2_491
        bt rsi, rdx
        jae objtool_LBB2_491
        mov r14, rax
        jmp objtool_LBB2_492
objtool_LBB2_491:
        test ecx, ecx
        je objtool_LBB2_493
objtool_LBB2_492:
        inc rax
        jmp objtool_LBB2_488
objtool_LBB2_493:
        mov qword[rbp - 104], r8
        mov rdi, r14
        call length
        test eax, eax
        je objtool_LBB2_510
        mov r13d, eax
        and r13d, -4
        mov edx, 67108864
        sub edx, dword[rbp - 48]
        lea ecx, [r13 + 8]
        cmp ecx, edx
        ja objtool_LBB2_509
        mov dword[rbp - 80], eax
        mov dword[rbp - 112], ecx
        mov rsi, qword[result_bytes]
        mov rdi, rbx
        mov edx, 67108864
        call snapshot
        test rax, rax
        js objtool_LBB2_509
        add r13d, 4
        mov rcx, qword[result_bytes]
        push -1
        pop r15
        xor edx, edx
        mov rdi, qword[rbp - 104]
objtool_LBB2_497:
        cmp rdx, rax
        je objtool_LBB2_502
        movzx esi, byte[rcx + rdx]
        xor r15d, esi
        push 8
        pop rsi
objtool_LBB2_499:
        sub esi, 1
        jb objtool_LBB2_501
        mov r8d, r15d
        shr r8d, 1
        and r15d, 1
        neg r15d
        and r15d, -306674912
        xor r15d, r8d
        jmp objtool_LBB2_499
objtool_LBB2_501:
        inc rdx
        jmp objtool_LBB2_497
objtool_LBB2_502:
        mov ebx, dword[rbp - 80]
        mov rsi, r14
        mov rdx, rbx
        call memcpy
        mov rdx, qword[rbp - 104]
        add rbx, rdx
        mov eax, r13d
        sub eax, dword[rbp - 80]
        xor ecx, ecx
        mov r14, qword[rbp - 96]
        mov esi, dword[rbp - 48]
objtool_LBB2_503:
        cmp rax, rcx
        je objtool_LBB2_505
        mov byte[rbx + rcx], 0
        inc rcx
        jmp objtool_LBB2_503
objtool_LBB2_505:
        mov eax, r13d
        not r15d
        mov dword[rdx + rax], r15d
        mov eax, dword[rbp - 112]
        mov r13d, dword[rbp - 72]
        lea r15, [rules]
        jmp objtool_LBB2_507
objtool_LBB2_506:
        mov edx, 67108864
        sub edx, esi
        mov rdi, rbx
        mov rsi, r8
        call snapshot
        mov esi, dword[rbp - 48]
        test rax, rax
        js objtool_LBB2_510
objtool_LBB2_507:
        mov rdx, qword[rbp - 88]
        add rdx, qword[section_bytes]
        mov rcx, qword[rbp - 56]
        mov qword[rcx + r15 + 32], rdx
        mov dword[rcx + r15 + 40], eax
        add esi, eax
        mov eax, dword[rule_count]
objtool_LBB2_508:
        inc r14
        jmp objtool_LBB2_484
objtool_LBB2_509:
        lea r14, [objtool_L_str_110]
        mov r13d, dword[rbp - 72]
        jmp objtool_LBB2_677
objtool_LBB2_510:
        lea r14, [objtool_L_str_110]
        jmp objtool_LBB2_677
objtool_LBB2_511:
        cmp qword[rbp - 104], 0
        je objtool_LBB2_534
        cmp dword[rbp - 80], 0
        je objtool_LBB2_515
        push 1
        pop rdi
        call bsd_check_map
        test eax, eax
        je objtool_LBB2_529
        mov dword[archive+64], 1
        jmp objtool_LBB2_534
objtool_LBB2_515:
        mov ebx, ecx
        lea rax, [objtool_L_str_119]
        sub ebx, dword[rbp - 96]
        jb objtool_LBB2_664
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
        lea rax, [objtool_L_str_119]
        cmp esi, ecx
        mov rcx, qword[rbp - 88]
        ja objtool_LBB2_664
        mov r15d, ecx
        lea ebx, [rsi + 1]
        mov eax, dword[rbp - 96]
        imul ebx, eax
        mov r13d, eax
        mov rax, qword[rbp - 104]
        add r13, rax
        mov rdx, rsi
        mov qword[rbp - 80], rsi
        mov edx, esi
        mov qword[rbp - 56], rdx
        xor r12d, r12d
objtool_LBB2_518:
        mov r14d, ebx
        cmp r12, qword[rbp - 56]
        jae objtool_LBB2_651
        cmp ebx, ecx
        jae objtool_LBB2_651
        cmp byte[rax + r14], 0
        je objtool_LBB2_662
        mov esi, dword[rbp - 96]
        mov edi, esi
        imul edi, r12d
        add rdi, r13
        xor edx, edx
        call ar_read
        mov edi, eax
        call ar_target
        test eax, eax
        je objtool_LBB2_662
        mov rcx, qword[rbp - 88]
        cmp ebx, ecx
        cmovbe ebx, ecx
        mov rax, qword[rbp - 104]
objtool_LBB2_523:
        cmp r15, r14
        je objtool_LBB2_527
        cmp byte[rax + r14], 0
        je objtool_LBB2_526
        inc r14
        jmp objtool_LBB2_523
objtool_LBB2_526:
        mov ebx, r14d
objtool_LBB2_527:
        cmp ebx, r15d
        je objtool_LBB2_662
        inc ebx
        inc r12
        jmp objtool_LBB2_518
objtool_LBB2_529:
        mov eax, dword[archive+36]
        imul rax, rax, 36
        xor ecx, ecx
        lea rdx, [archive]
objtool_LBB2_530:
        cmp rax, rcx
        je objtool_LBB2_532
        mov byte[rcx + rdx + 109], 0
        add rcx, 36
        jmp objtool_LBB2_530
objtool_LBB2_532:
        xor edi, edi
        call bsd_check_map
        mov ecx, eax
objtool_LBB2_533:
        lea rax, [objtool_L_str_119]
        test ecx, ecx
        je objtool_LBB2_664
objtool_LBB2_534:
        mov r14, qword[ar_stage]
        test r14, r14
        jne objtool_LBB2_536
        mov edi, 67108864
        call workspace
        mov r14, rax
        mov qword[ar_stage], rax
        lea rax, [objtool_L_str_120]
        test r14, r14
        je objtool_LBB2_664
objtool_LBB2_536:
        mov rsi, qword[archive+16]
        test rsi, rsi
        mov qword[rbp - 152], r14
        je objtool_LBB2_538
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
        jmp objtool_LBB2_539
objtool_LBB2_538:
        xor ebx, ebx
objtool_LBB2_539:
        lea r13, [archive]
        xor r14d, r14d
        mov rsi, qword[rbp - 48]
objtool_LBB2_540:
        mov eax, dword[archive+36]
        mov ecx, ebx
        mov qword[rbp - 56], rcx
        cmp r14, rax
        mov qword[rbp - 104], rbx
        jae objtool_LBB2_626
        imul rcx, r14, 36
        mov qword[rbp - 88], rcx
        mov edx, dword[rcx + r13 + 76]
        mov eax, dword[rcx + r13 + 88]
        mov qword[rbp - 96], rdx
        add rdx, rsi
        mov qword[rbp - 80], rdx
        lea r12, [rax + rdx + 60]
        mov qword[source_bytes], r12
        mov ecx, dword[rcx + r13 + 80]
        mov dword[input_size], ecx
        cmp rcx, 4
        jb objtool_LBB2_543
        mov eax, dword[r12]
        cmp eax, 1179403647
        sete dl
        jmp objtool_LBB2_545
objtool_LBB2_543:
        cmp ecx, 2
        jb objtool_LBB2_546
        movzx eax, word[r12]
        xor edx, edx
objtool_LBB2_545:
        mov bl, 1
        cmp ax, -31132
        jne objtool_LBB2_547
        jmp objtool_LBB2_568
objtool_LBB2_546:
        xor edx, edx
objtool_LBB2_547:
        mov dword[rbp - 136], edx
        mov qword[rbp - 152], rcx
        call big_object
        mov r11, qword[rbp - 152]
        test eax, eax
        setne bl
        cmp r11d, 4
        jb objtool_LBB2_567
        test eax, eax
        jne objtool_LBB2_567
        cmp dword[r12], -65536
        jne objtool_LBB2_567
        cmp r11d, 20
        jb objtool_LBB2_648
        cmp word[r12 + 4], 0
        jne objtool_LBB2_648
        cmp word[r12 + 6], -31132
        jne objtool_LBB2_648
        mov eax, dword[r12 + 12]
        lea ecx, [r11 - 20]
        cmp eax, ecx
        ja objtool_LBB2_648
        add rax, 20
        mov ecx, r11d
        sub ecx, eax
        jne objtool_LBB2_597
objtool_LBB2_555:
        movzx edx, word[r12 + 18]
        cmp edx, 19
        ja objtool_LBB2_680
        mov r10d, edx
        and r10d, 3
        cmp r10d, 3
        je objtool_LBB2_680
        cmp dx, 3
        ja objtool_LBB2_559
        cmp word[r12 + 16], 0
        je objtool_LBB2_680
objtool_LBB2_559:
        and edx, -4
        xor ecx, ecx
        cmp edx, 16
        sete cl
        or ecx, 2
        mov edx, eax
        xor esi, esi
        push 20
        pop rdi
objtool_LBB2_560:
        cmp esi, ecx
        je objtool_LBB2_603
        mov r9d, edi
        cmp edi, eax
        mov r8d, eax
        cmova r8d, edi
objtool_LBB2_562:
        cmp r9, rdx
        jae objtool_LBB2_566
        cmp byte[r12 + r9], 0
        je objtool_LBB2_565
        inc r9
        jmp objtool_LBB2_562
objtool_LBB2_565:
        mov r8d, r9d
objtool_LBB2_566:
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
        jne objtool_LBB2_560
        jmp objtool_LBB2_624
objtool_LBB2_567:
        test eax, eax
        sete al
        mov edx, dword[rbp - 136]
        mov ecx, edx
        not cl
        test cl, al
        mov r8, qword[rbp - 88]
        jne objtool_LBB2_576
objtool_LBB2_568:
        mov eax, dword[input_format]
        cmp eax, 3
        sete cl
        cmp eax, 2
        sete al
        test dl, cl
        jne objtool_LBB2_647
        and al, bl
        jne objtool_LBB2_647
        mov r12d, edx
        xor edi, edi
        call rewrite_object
        test rax, rax
        jne objtool_LBB2_664
        mov rdx, qword[result_bytes]
        mov r11d, dword[used]
        test bl, bl
        mov r8, qword[rbp - 88]
        mov edi, r12d
        mov qword[rbp - 128], r14
        mov qword[rbp - 112], rdx
        je objtool_LBB2_573
        mov eax, dword[coff_width]
        mov byte[r8 + r13 + 108], al
        lea rcx, [rdx + 8]
        add rdx, 48
        cmp eax, 20
        cmove rcx, rdx
        mov edx, dword[rcx]
        mov dword[r8 + r13 + 96], edx
        mov ecx, dword[rcx + 4]
        mov dword[r8 + r13 + 100], ecx
        imul ecx, eax
        add ecx, edx
        mov dword[r8 + r13 + 104], ecx
        mov cl, 1
        mov r9, qword[rbp - 48]
        mov r10, qword[rbp - 104]
        jmp objtool_LBB2_578
objtool_LBB2_573:
        mov eax, dword[symtab]
        test rax, rax
        mov r9, qword[rbp - 48]
        mov r10, qword[rbp - 104]
        mov rbx, qword[rbp - 56]
        je objtool_LBB2_579
        mov rcx, qword[new_index]
        mov esi, dword[rcx + 4*rax]
        test rsi, rsi
        je objtool_LBB2_579
        mov rdi, qword[new_sections]
        shl rsi, 6
        mov eax, dword[rdi + rsi + 24]
        mov dword[r8 + r13 + 96], eax
        mov rax, qword[rdi + rsi + 32]
        xor ecx, ecx
        xor edx, edx
        push 24
        pop r8
        div r8
        mov r8, qword[rbp - 88]
        mov dword[r8 + r13 + 100], eax
        mov eax, dword[rdi + rsi + 40]
        shl rax, 6
        mov eax, dword[rdi + rax + 24]
        mov edi, r12d
        mov dword[r8 + r13 + 104], eax
        jmp objtool_LBB2_580
objtool_LBB2_576:
        mov qword[rbp - 112], r12
        cmp byte[r8 + r13 + 109], 0
        mov r9, qword[rbp - 48]
        mov r10, qword[rbp - 104]
        jne objtool_LBB2_650
        mov qword[rbp - 128], r14
        xor ecx, ecx
        xor edi, edi
objtool_LBB2_578:
        mov rbx, qword[rbp - 56]
        jmp objtool_LBB2_580
objtool_LBB2_579:
        xor ecx, ecx
objtool_LBB2_580:
        mov rax, qword[rbp - 96]
objtool_LBB2_581:
        lea rsi, [r9 + rax]
        add rsi, 60
        lea r15, [r8 + r13]
        add r15, 88
        mov eax, dword[archive+60]
        mov edx, r11d
        neg edx
        and edx, 7
        test dil, dil
        mov r12d, 0
        cmovne r12d, edx
        test cl, cl
        cmovne r12d, edx
        test eax, eax
        cmove r12d, eax
        mov edx, dword[r15]
        test edx, edx
        cmove rsi, qword[rbp - 80]
        mov qword[rbp - 96], rsi
        cmp dword[archive+56], 0
        je objtool_LBB2_583
        mov eax, dword[r8 + r13 + 92]
        push 4
        pop rdx
        sub edx, r10d
        sub edx, eax
        and edx, 7
        add edx, eax
        mov dword[r15], edx
objtool_LBB2_583:
        add edx, r12d
        add edx, r11d
        mov eax, edx
        and eax, 1
        lea r13d, [rax + rdx]
        add r13d, 60
        mov eax, 67108864
        sub eax, r10d
        cmp r13d, eax
        ja objtool_LBB2_646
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
        je objtool_LBB2_592
        mov rdi, rbx
        lea rsi, [objtool_L_str_124]
        mov qword[rbp - 56], rbx
        push 3
        pop rbx
        mov rdx, rbx
        call memcpy
        mov rax, qword[rbp - 56]
        lea rdi, [rax + 3]
        mov rax, rbx
        mov rbx, qword[rbp - 56]
objtool_LBB2_586:
        cmp rax, 16
        je objtool_LBB2_588
        mov byte[rbx + rax], 32
        inc rax
        jmp objtool_LBB2_586
objtool_LBB2_588:
        mov esi, dword[r15]
        call ar_decimal
        lea rdi, [rbx + 60]
        lea rax, [archive]
        mov rcx, qword[rbp - 88]
        mov ebx, dword[rcx + rax + 92]
        mov rsi, qword[rbp - 96]
        mov rdx, rbx
        call memcpy
        mov rax, qword[rbp - 56]
        add rax, rbx
        add rax, 60
        mov ecx, dword[r15]
        sub ecx, ebx
        xor edx, edx
        mov rsi, r14
objtool_LBB2_589:
        cmp rcx, rdx
        je objtool_LBB2_591
        mov byte[rax + rdx], 0
        inc rdx
        jmp objtool_LBB2_589
objtool_LBB2_591:
        mov eax, dword[r15]
        mov rbx, qword[rbp - 56]
        jmp objtool_LBB2_593
objtool_LBB2_592:
        xor eax, eax
        mov rsi, r14
objtool_LBB2_593:
        mov eax, eax
        lea rdi, [rbx + rax]
        add rdi, 60
        mov r14, rbx
        mov ebx, esi
        mov rsi, qword[rbp - 112]
        mov rdx, rbx
        call memcpy
        mov eax, dword[r15]
        add rax, r14
        add rax, 60
        add rax, rbx
        mov ecx, r12d
        xor edx, edx
        lea r15, [rules]
        mov rsi, qword[rbp - 48]
        mov rdi, qword[rbp - 104]
        mov r14, qword[rbp - 128]
objtool_LBB2_594:
        cmp rcx, rdx
        je objtool_LBB2_596
        mov byte[rax + rdx], 10
        inc rdx
        jmp objtool_LBB2_594
objtool_LBB2_596:
        add r13d, edi
        inc r14
        mov ebx, r13d
        lea r13, [archive]
        jmp objtool_LBB2_540
objtool_LBB2_597:
        test r11b, 7
        jne objtool_LBB2_710
        cmp ecx, 7
        ja objtool_LBB2_710
        cmp dword[archive+60], 0
        je objtool_LBB2_710
        mov rcx, rax
objtool_LBB2_601:
        cmp rcx, r11
        jae objtool_LBB2_555
        cmp byte[r12 + rcx], 10
        lea rcx, [rcx + 1]
        je objtool_LBB2_601
        jmp objtool_LBB2_625
objtool_LBB2_603:
        cmp edi, eax
        jne objtool_LBB2_713
        mov eax, dword[reverse_group]
        or eax, dword[stride]
        jne objtool_LBB2_714
        cmp dword[input_format], 2
        je objtool_LBB2_717
        cmp dword[output_format], 2
        je objtool_LBB2_717
        test byte[elf_rules], 1
        jne objtool_LBB2_717
        test byte[debug_only], 1
        jne objtool_LBB2_717
        cmp dword[dwo], 0
        jne objtool_LBB2_717
        mov dword[rbp - 168], r10d
        test byte[editing], 1
        jne objtool_LBB2_717
        lea rax, [r12 + 20]
        mov qword[rbp - 120], rax
        mov rbx, qword[result_bytes]
        mov rdi, rbx
        lea rsi, [objtool_L_str_140]
        push 6
        pop rdx
        call memcpy
        mov qword[rbp - 176], rbx
        lea rax, [rbx + 6]
        mov qword[rbp - 112], rax
        mov rbx, qword[rbp - 120]
        mov rdi, rbx
        call length
        lea edx, [rax + 1]
        mov rdi, qword[rbp - 112]
        mov rsi, rbx
        call memcpy
        cmp dword[prefix_len], 0
        jne objtool_LBB2_709
        push 4
        pop rbx
        mov edi, ebx
        mov rsi, qword[rbp - 120]
        call find_rule
        test rax, rax
        jne objtool_LBB2_709
        mov qword[rbp - 112], r12
        mov qword[rbp - 128], r14
        mov edi, ebx
        mov rsi, qword[rbp - 176]
        call find_rule
        test rax, rax
        jne objtool_LBB2_718
        mov eax, dword[rule_count]
        test eax, eax
        mov ecx, 0
        cmovle eax, ecx
        imul r15, rax, 48
        xor r12d, r12d
objtool_LBB2_615:
        cmp r15, r12
        je objtool_LBB2_623
        lea rax, [rules]
        cmp dword[r12 + rax], 6
        jne objtool_LBB2_622
        lea rax, [rules]
        mov r14, qword[r12 + rax + 8]
        mov rbx, qword[r12 + rax + 16]
        mov rdi, r14
        mov rsi, rbx
        call same
        mov rdi, qword[rbp - 120]
        test eax, eax
        jne objtool_LBB2_622
        mov rsi, r14
        call same
        test eax, eax
        jne objtool_LBB2_649
        mov rdi, qword[rbp - 176]
        mov rsi, r14
        call same
        test eax, eax
        jne objtool_LBB2_649
        mov rdi, qword[rbp - 120]
        mov rsi, rbx
        call same
        test eax, eax
        jne objtool_LBB2_649
        mov rdi, qword[rbp - 176]
        mov rsi, rbx
        call same
        test eax, eax
        jne objtool_LBB2_649
objtool_LBB2_622:
        add r12, 48
        jmp objtool_LBB2_615
objtool_LBB2_623:
        mov eax, dword[rbp - 168]
        inc al
        mov r8, qword[rbp - 88]
        mov byte[r8 + r13 + 110], al
        mov dword[archive+72], 1
        xor ecx, ecx
        mov r9, qword[rbp - 48]
        mov r10, qword[rbp - 104]
        mov rbx, qword[rbp - 56]
        mov r11, qword[rbp - 152]
        mov rax, qword[rbp - 96]
        mov edi, dword[rbp - 136]
        jmp objtool_LBB2_581
objtool_LBB2_624:
        lea rax, [objtool_L_str_136]
        jmp objtool_LBB2_664
objtool_LBB2_625:
        lea rax, [objtool_L_str_134]
        jmp objtool_LBB2_664
objtool_LBB2_626:
        mov r14, qword[result_bytes]
        mov rdi, r14
        lea rsi, [objtool_L_str_113]
        push 8
        pop rdx
        call memcpy
        cmp qword[archive], 0
        push 8
        pop r12
        je objtool_LBB2_746
        cmp byte[all], 1
        jne objtool_LBB2_631
        cmp dword[add_count], 0
        jne objtool_LBB2_631
        cmp dword[archive+72], 0
        jne objtool_LBB2_631
        cmp qword[archive+8], 0
        je objtool_LBB2_746
objtool_LBB2_631:
        cmp dword[dwo], 2
        je objtool_LBB2_746
        mov ecx, dword[archive+40]
        mov qword[rbp - 200], r14
        lea rax, [r14 + 8]
        mov qword[rbp - 144], rax
        mov eax, dword[archive+48]
        mov qword[rbp - 120], rax
        mov rax, rcx
        mov qword[rbp - 96], rcx
        test rcx, rcx
        je objtool_LBB2_634
        mov rax, qword[rbp - 48]
        lea rsi, [rax + 8]
        mov edx, dword[archive+44]
        add edx, 60
        mov rdi, qword[rbp - 144]
        call memcpy
objtool_LBB2_634:
        cmp qword[archive+8], 0
        je objtool_LBB2_636
        mov rsi, qword[archive]
        add rsi, -60
        mov rdi, qword[rbp - 144]
        push 60
        pop rbx
        mov rdx, rbx
        call memcpy
        mov rsi, qword[archive+8]
        add rsi, -60
        lea rdi, [rbp - 336]
        mov rdx, rbx
        call memcpy
objtool_LBB2_636:
        mov eax, dword[archive+44]
        cmp qword[rbp - 96], 0
        je objtool_LBB2_682
        mov ecx, eax
        and ecx, 7
        cmp ecx, 4
        je objtool_LBB2_682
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
objtool_LBB2_639:
        mov rcx, rax
        sub rax, 1
        jb objtool_LBB2_643
        movzx edi, byte[rdx + rcx]
        cmp rdi, 47
        ja objtool_LBB2_642
        bt r8, rdi
        jb objtool_LBB2_639
objtool_LBB2_642:
        cmp ecx, 21
        jae objtool_LBB2_708
objtool_LBB2_643:
        mov dword[archive+44], 20
        mov rax, qword[rbp - 200]
        lea rdi, [rax + 68]
        xor eax, eax
objtool_LBB2_644:
        cmp rax, 20
        je objtool_LBB2_681
        mov byte[rdi + rax], 0
        inc rax
        jmp objtool_LBB2_644
objtool_LBB2_646:
        lea rax, [objtool_L_str_123]
        jmp objtool_LBB2_663
objtool_LBB2_647:
        lea rax, [objtool_L_str_121]
        jmp objtool_LBB2_664
objtool_LBB2_648:
        lea rax, [objtool_L_str_132]
        jmp objtool_LBB2_664
objtool_LBB2_649:
        lea rax, [objtool_L_str_142]
        jmp objtool_LBB2_663
objtool_LBB2_650:
        lea rax, [objtool_L_str_122]
        jmp objtool_LBB2_663
objtool_LBB2_651:
        lea rax, [objtool_L_str_119]
        cmp r12, qword[rbp - 56]
        lea r15, [rules]
        mov rsi, qword[rbp - 80]
        jb objtool_LBB2_664
        cmp ebx, ecx
        jne objtool_LBB2_715
objtool_LBB2_653:
        mov r13, qword[archive+8]
        test r13, r13
        je objtool_LBB2_534
        mov ecx, dword[archive+28]
        mov eax, dword[archive+36]
        mov qword[rbp - 88], rax
        lea edx, [4*rax + 8]
        lea rax, [objtool_L_str_119]
        mov dword[rbp - 96], ecx
        mov qword[rbp - 112], rdx
        cmp ecx, edx
        jb objtool_LBB2_664
        lea rax, [objtool_L_str_119]
        mov rcx, qword[rbp - 88]
        cmp dword[r13], ecx
        jne objtool_LBB2_664
        mov rax, qword[rbp - 88]
        lea ecx, [4*rax]
        mov edx, ecx
        lea rax, [objtool_L_str_119]
        mov qword[rbp - 152], rdx
        cmp dword[r13 + rdx + 4], esi
        jne objtool_LBB2_664
        lea rax, [objtool_L_str_119]
        cmp esi, 8388608
        ja objtool_LBB2_664
        mov edx, dword[rbp - 96]
        sub edx, ecx
        add edx, -8
        shr edx, 1
        lea rax, [objtool_L_str_119]
        cmp edx, esi
        jb objtool_LBB2_664
        mov rax, qword[rbp - 88]
        lea rax, [4*rax + 4]
        xor ecx, ecx
        lea rdx, [archive+76]
objtool_LBB2_660:
        lea rsi, [rcx + 4]
        cmp rax, rsi
        je objtool_LBB2_748
        lea rdi, [rdx + 36]
        and ecx, -4
        mov r8d, dword[r13 + rcx + 4]
        mov rcx, rsi
        cmp r8d, dword[rdx]
        mov rdx, rdi
        je objtool_LBB2_660
objtool_LBB2_662:
        lea rax, [objtool_L_str_119]
objtool_LBB2_663:
        lea r15, [rules]
objtool_LBB2_664:
        mov rcx, qword[rbp - 48]
        mov qword[source_bytes], rcx
        mov r13d, dword[rbp - 72]
objtool_LBB2_665:
        mov r14, qword[transform_error]
        test r14, r14
        jne objtool_LBB2_677
        mov r14, rax
        test rax, rax
        jne objtool_LBB2_677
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
objtool_LBB2_668:
        movsxd rax, dword[rule_count]
        cmp r15, rax
        jge objtool_LBB2_672
        cmp dword[r14 - 40], 14
        jne objtool_LBB2_671
        mov rdi, qword[r14 - 24]
        mov rsi, qword[r14 - 8]
        mov edx, dword[r14]
        call publish
        test eax, eax
        je objtool_LBB2_675
objtool_LBB2_671:
        inc r15
        add r14, 48
        jmp objtool_LBB2_668
objtool_LBB2_672:
        cmp byte[rbp - 160], 0
        lea r15, [rules]
        jne objtool_LBB2_674
        mov edx, dword[used]
        mov rdi, qword[rbp - 208]
        mov rsi, rbx
        call publish
        lea r14, [objtool_L_str_115]
        test eax, eax
        je objtool_LBB2_677
objtool_LBB2_674:
        xor r14d, r14d
objtool_LBB2_677:
        cmp dword[name_conflict], 0
        lea rax, [objtool_L_str_9]
        cmovne r14, rax
        test r14, r14
        mov r12, qword[rbp - 64]
        je objtool_LBB2_679
        mov rdi, qword[rbp - 240]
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
        pop r13
objtool_LBB2_679:
        inc r12
        jmp objtool_LBB2_345
objtool_LBB2_675:
        lea r14, [objtool_L_str_114]
        jmp objtool_LBB2_676
objtool_LBB2_680:
        lea rax, [objtool_L_str_135]
        jmp objtool_LBB2_664
objtool_LBB2_681:
        mov edx, ecx
        call memcpy
        mov rdi, qword[rbp - 144]
        lea rsi, [objtool_L_str_143]
        push 16
        pop rdx
        call memcpy
        mov eax, dword[archive+44]
objtool_LBB2_682:
        mov rcx, qword[rbp - 200]
        lea rdx, [rcx + 68]
        mov qword[rbp - 368], rdx
        mov eax, eax
        and dword[rbp - 156], 0
        add rax, rcx
        add rax, 68
        mov qword[rbp - 232], rax
        and dword[rbp - 188], 0
        mov rax, qword[new_symbols]
        mov qword[rbp - 88], rax
        mov rax, qword[rbp - 152]
        add rax, 60
        mov qword[rbp - 128], rax
        mov eax, dword[archive+36]
        mov qword[rbp - 112], rax
        xor r8d, r8d
objtool_LBB2_683:
        cmp r8, qword[rbp - 112]
        lea rcx, [archive]
        jae objtool_LBB2_711
        imul r14, r8, 36
        mov eax, dword[r14 + rcx + 84]
        mov ebx, dword[r14 + rcx + 88]
        add rax, qword[rbp - 128]
        add rbx, rax
        cmp byte[r14 + rcx + 110], 0
        mov qword[rbp - 80], r8
        je objtool_LBB2_689
        add rbx, 20
        mov dword[rsp], 1
        mov rdi, qword[rbp - 88]
        mov rsi, qword[rbp - 48]
        lea rdx, [rbp - 156]
        lea rcx, [rbp - 188]
        mov r9, rbx
        call ar_export
        test eax, eax
        je objtool_LBB2_708
        lea rax, [archive]
        add rax, r14
        add rax, 110
        cmp byte[rax], 2
        je objtool_LBB2_688
        and dword[rsp], 0
        mov rdi, qword[rbp - 88]
        mov rsi, qword[rbp - 48]
        lea rdx, [rbp - 156]
        lea rcx, [rbp - 188]
        mov r8, qword[rbp - 80]
        mov r9, rbx
        call ar_export
        test eax, eax
        je objtool_LBB2_708
objtool_LBB2_688:
        mov r8, qword[rbp - 80]
        inc r8
        jmp objtool_LBB2_683
objtool_LBB2_689:
        lea r13, [r14 + rcx]
        add r13, 108
        mov r14d, dword[r13 - 12]
        mov r15d, dword[r13 - 8]
        add r14, rbx
        mov r12d, dword[r13 - 4]
        add r12, rbx
        xor ebx, ebx
objtool_LBB2_690:
        cmp ebx, r15d
        jae objtool_LBB2_688
        movzx eax, byte[r13]
        test eax, eax
        je objtool_LBB2_694
        mov edi, ebx
        imul edi, eax
        add rdi, r14
        cmp eax, 20
        jne objtool_LBB2_700
        mov ecx, dword[rdi + 12]
        push -2
        pop rdx
        jmp objtool_LBB2_701
objtool_LBB2_694:
        mov eax, ebx
        inc ebx
        imul rax, rax, 24
        cmp word[r14 + rax + 6], 0
        je objtool_LBB2_690
        movzx ecx, byte[r14 + rax + 4]
        mov edx, ecx
        and edx, 15
        cmp edx, 3
        je objtool_LBB2_690
        cmp edx, 4
        je objtool_LBB2_690
        shr ecx, 4
        cmp ecx, 10
        ja objtool_LBB2_690
        mov edx, 1030
        bt edx, ecx
        jae objtool_LBB2_690
        add rax, r14
        mov eax, dword[rax]
        add rax, r12
        jmp objtool_LBB2_706
objtool_LBB2_700:
        movzx ecx, word[rdi + 12]
        mov edx, 65534
objtool_LBB2_701:
        movzx esi, byte[rax + rdi - 1]
        add ebx, esi
        inc ebx
        add eax, -2
        cmp byte[rdi + rax], 2
        jne objtool_LBB2_690
        cmp ecx, edx
        je objtool_LBB2_690
        test ecx, ecx
        jne objtool_LBB2_705
        cmp dword[rdi + 8], 0
        je objtool_LBB2_690
objtool_LBB2_705:
        mov edx, dword[r12]
        mov rsi, r12
        lea rcx, [rbp - 224]
        call coff_symbol
        test rax, rax
        je objtool_LBB2_708
objtool_LBB2_706:
        cmp byte[rax], 0
        je objtool_LBB2_690
        and dword[rsp], 0
        mov rdi, qword[rbp - 88]
        mov rsi, qword[rbp - 48]
        lea rdx, [rbp - 156]
        lea rcx, [rbp - 188]
        mov r8, qword[rbp - 80]
        mov r9, rax
        call ar_export
        test eax, eax
        jne objtool_LBB2_690
objtool_LBB2_708:
        lea rax, [objtool_L_str_125]
        jmp objtool_LBB2_663
objtool_LBB2_709:
        lea rax, [objtool_L_str_141]
        jmp objtool_LBB2_664
objtool_LBB2_710:
        lea rax, [objtool_L_str_133]
        jmp objtool_LBB2_664
objtool_LBB2_711:
        cmp qword[rbp - 96], 0
        je objtool_LBB2_719
        mov rax, qword[rbp - 96]
        lea ecx, [rax + rax]
        mov eax, dword[rbp - 156]
        lea r14d, [rax + 1]
        jmp objtool_LBB2_720
objtool_LBB2_713:
        lea rax, [objtool_L_str_137]
        jmp objtool_LBB2_664
objtool_LBB2_714:
        lea rax, [objtool_L_str_138]
        jmp objtool_LBB2_664
objtool_LBB2_715:
        inc ebx
        lea rax, [objtool_L_str_119]
        cmp ebx, ecx
        jne objtool_LBB2_664
        mov rax, qword[rbp - 104]
        cmp byte[rax + r14], 0
        lea rax, [objtool_L_str_119]
        jne objtool_LBB2_664
        jmp objtool_LBB2_653
objtool_LBB2_717:
        lea rax, [objtool_L_str_139]
        jmp objtool_LBB2_664
objtool_LBB2_718:
        lea rax, [objtool_L_str_141]
        jmp objtool_LBB2_663
objtool_LBB2_719:
        mov eax, dword[rbp - 156]
        lea ecx, [rax + 1]
        mov rdx, qword[rbp - 120]
        mov r14d, edx
objtool_LBB2_720:
        imul r14d, ecx
        mov ecx, dword[archive+44]
        mov edi, dword[rbp - 188]
        mov qword[rbp - 352], rcx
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
        mov qword[rbp - 360], rsi
        add edx, esi
        mov r8d, edx
        and r8d, 1
        add r8d, edx
        lea ecx, [rax + rax]
        mov qword[rbp - 344], rcx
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
        mov dword[rbp - 176], edi
        sub ecx, edi
        jb objtool_LBB2_708
        cmp ecx, dword[rbp - 104]
        jb objtool_LBB2_708
        test rsi, rsi
        mov rdi, qword[rbp - 144]
        cmovne rsi, rdi
        mov eax, eax
        mov qword[rbp - 168], rax
        cmp qword[rbp - 96], 0
        cmovne rsi, rdi
        call ar_header
        cmp dword[archive+52], 0
        je objtool_LBB2_724
        mov rdi, qword[rbp - 88]
        mov rsi, qword[rbp - 168]
        mov rdx, qword[rbp - 48]
        call ar_sort
objtool_LBB2_724:
        mov eax, r14d
        mov qword[rbp - 136], rax
        cmp qword[rbp - 96], 0
        je objtool_LBB2_726
        mov edx, dword[archive+64]
        mov r14, qword[rbp - 96]
        lea esi, [r14 + r14]
        mov rax, qword[rbp - 168]
        mov ecx, eax
        mov qword[rbp - 144], rsi
        imul ecx, esi
        mov r15, qword[rbp - 232]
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
        mov qword[rbp - 184], r14
        jmp objtool_LBB2_729
objtool_LBB2_726:
        cmp dword[rbp - 120], 8
        jne objtool_LBB2_728
        mov rdi, qword[rbp - 144]
        lea rsi, [objtool_L_str_126]
        push 7
        pop rdx
        call memcpy
objtool_LBB2_728:
        xor eax, eax
        mov qword[rbp - 144], rax
        mov rdi, qword[rbp - 232]
        mov rsi, qword[rbp - 120]
        xor edx, edx
        mov rcx, qword[rbp - 168]
        call ar_store
        xor eax, eax
        mov qword[rbp - 184], rax
objtool_LBB2_729:
        mov rax, qword[rbp - 248]
        add eax, ebx
        add eax, 8
        mov dword[rbp - 260], eax
        mov rcx, qword[rbp - 232]
        mov rax, qword[rbp - 184]
        add rax, rcx
        mov qword[rbp - 256], rax
        mov rax, qword[rbp - 120]
        add rax, rcx
        mov qword[rbp - 376], rax
        add qword[rbp - 136], rcx
        xor eax, eax
        mov qword[rbp - 80], rax
        mov eax, dword[archive+64]
        mov dword[rbp - 232], eax
        mov dword[rbp - 128], 0
        xor r15d, r15d
        xor eax, eax
        mov qword[rbp - 112], rax
objtool_LBB2_730:
        cmp qword[rbp - 168], r15
        je objtool_LBB2_735
        mov rax, qword[rbp - 88]
        mov eax, dword[rax + 8*r15 + 4]
        imul rax, rax, 36
        lea rcx, [archive]
        mov ebx, dword[rax + rcx + 84]
        add ebx, dword[rbp - 176]
        cmp qword[rbp - 96], 0
        je objtool_LBB2_733
        mov r12d, dword[rbp - 80]
        add r12, qword[rbp - 256]
        mov rdi, r12
        mov r14, qword[rbp - 96]
        mov esi, r14d
        mov r13d, dword[rbp - 232]
        mov edx, r13d
        mov rcx, qword[rbp - 112]
        call ar_store
        add r12, qword[rbp - 184]
        mov rdi, r12
        mov esi, r14d
        mov edx, r13d
        jmp objtool_LBB2_734
objtool_LBB2_733:
        mov edi, dword[rbp - 128]
        add rdi, qword[rbp - 376]
        mov rsi, qword[rbp - 120]
        xor edx, edx
objtool_LBB2_734:
        mov ecx, ebx
        call ar_store
        mov rax, qword[rbp - 88]
        mov ebx, dword[rax + 8*r15]
        add rbx, qword[rbp - 48]
        mov rdi, rbx
        call length
        mov r12d, eax
        lea edx, [r12 + 1]
        mov r14, qword[rbp - 112]
        mov edi, r14d
        add rdi, qword[rbp - 136]
        mov rsi, rbx
        call memcpy
        add r14d, r12d
        inc r14d
        mov qword[rbp - 112], r14
        inc r15
        mov eax, dword[rbp - 128]
        add eax, dword[rbp - 120]
        mov dword[rbp - 128], eax
        mov rax, qword[rbp - 80]
        add eax, dword[rbp - 144]
        mov qword[rbp - 80], rax
        jmp objtool_LBB2_730
objtool_LBB2_735:
        mov rax, qword[rbp - 136]
        add rax, qword[rbp - 248]
        mov qword[rbp - 136], rax
        mov rcx, qword[rbp - 360]
        add ecx, dword[rbp - 352]
        sub ecx, dword[archive+44]
        xor eax, eax
objtool_LBB2_736:
        cmp rcx, rax
        je objtool_LBB2_738
        mov rdx, qword[rbp - 136]
        mov byte[rdx + rax], 0
        inc rax
        jmp objtool_LBB2_736
objtool_LBB2_738:
        cmp qword[archive+8], 0
        je objtool_LBB2_745
        mov ebx, dword[rbp - 264]
        mov r14, qword[rbp - 368]
        lea rdi, [r14 + rbx]
        lea rsi, [rbp - 336]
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
objtool_LBB2_740:
        cmp rdi, rcx
        jae objtool_LBB2_742
        mov r8d, edx
        and r8d, -4
        mov r9d, dword[rsi]
        add r9d, dword[rbp - 176]
        mov dword[rax + r8 + 4], r9d
        inc rdi
        add rsi, 36
        add rdx, 4
        jmp objtool_LBB2_740
objtool_LBB2_742:
        shl ecx, 2
        mov r14, qword[rbp - 168]
        mov dword[rax + rcx + 4], r14d
        mov ecx, dword[archive+36]
        lea r15d, [4*rcx + 8]
        add r15, rax
        mov rdi, qword[rbp - 88]
        mov esi, r14d
        mov rdx, qword[rbp - 48]
        call ar_sort
        mov ebx, dword[rbp - 344]
        mov qword[rbp - 80], r15
        add rbx, r15
        add r14, r14
        mov r15, r14
        xor r13d, r13d
objtool_LBB2_743:
        cmp r15, r13
        je objtool_LBB2_745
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
        mov r12d, eax
        inc r12d
        mov rdi, rbx
        mov rsi, r14
        mov rdx, r12
        call memcpy
        add rbx, r12
        add r13, 2
        jmp objtool_LBB2_743
objtool_LBB2_745:
        lea r15, [rules]
        mov rbx, qword[rbp - 104]
        mov r14, qword[rbp - 200]
        mov r12d, dword[rbp - 176]
objtool_LBB2_746:
        mov ecx, 67108864
        sub ecx, r12d
        lea rax, [objtool_L_str_125]
        cmp ecx, ebx
        mov rsi, qword[rbp - 152]
        jb objtool_LBB2_664
        mov eax, r12d
        add r14, rax
        mov rdi, r14
        mov rdx, qword[rbp - 56]
        call memcpy
        add ebx, r12d
        mov dword[used], ebx
        xor eax, eax
        jmp objtool_LBB2_664
objtool_LBB2_748:
        mov rax, qword[new_symbols]
        mov qword[rbp - 104], rax
        mov rax, qword[rbp - 80]
        lea r14d, [4*rax + 4]
        mov r12, qword[archive]
        lea rax, [r12 + 4]
        mov qword[rbp - 128], rax
        mov rax, qword[rbp - 56]
        lea rbx, [4*rax]
        xor r15d, r15d
objtool_LBB2_749:
        cmp rbx, r15
        je objtool_LBB2_751
        mov rax, qword[rbp - 128]
        lea rdi, [rax + r15]
        call ar_word
        mov rcx, qword[rbp - 104]
        mov dword[rcx + 2*r15], r14d
        mov dword[rcx + 2*r15 + 4], eax
        mov edi, r14d
        add rdi, r12
        call length
        add r14d, eax
        inc r14d
        add r15, 4
        jmp objtool_LBB2_749
objtool_LBB2_751:
        mov rdx, qword[archive]
        mov rdi, qword[rbp - 104]
        mov rbx, qword[rbp - 80]
        mov esi, ebx
        mov qword[rbp - 128], rdx
        call ar_sort
        mov rax, qword[rbp - 112]
        lea eax, [rax + 2*rbx]
        mov dword[rbp - 112], eax
        mov rax, qword[rbp - 152]
        add rax, r13
        add rax, 8
        mov qword[rbp - 152], rax
        xor eax, eax
        mov qword[rbp - 80], rax
objtool_LBB2_752:
        mov ebx, dword[rbp - 112]
        mov rax, qword[rbp - 80]
        cmp qword[rbp - 56], rax
        je objtool_LBB2_759
        mov rax, qword[rbp - 152]
        mov rcx, qword[rbp - 80]
        movzx r14d, word[rax + 2*rcx]
        mov rax, qword[rbp - 104]
        mov r12d, dword[rax + 8*rcx]
        add r12, qword[rbp - 128]
        mov rdi, r12
        call length
        test r14d, r14d
        je objtool_LBB2_662
        cmp dword[rbp - 88], r14d
        jb objtool_LBB2_662
        mov r15d, eax
        dec r14d
        imul rax, r14, 36
        lea rcx, [archive]
        mov eax, dword[rax + rcx + 76]
        mov rcx, qword[rbp - 104]
        mov rdx, qword[rbp - 80]
        cmp eax, dword[rcx + 8*rdx + 4]
        jne objtool_LBB2_662
        inc r15d
        mov eax, dword[rbp - 96]
        sub eax, dword[rbp - 112]
        cmp r15d, eax
        ja objtool_LBB2_662
        add rbx, r13
        mov rdi, r12
        mov rsi, rbx
        call same
        test eax, eax
        je objtool_LBB2_662
        add dword[rbp - 112], r15d
        inc qword[rbp - 80]
        jmp objtool_LBB2_752
objtool_LBB2_759:
        mov eax, dword[rbp - 112]
        cmp dword[rbp - 96], eax
        lea r15, [rules]
        je objtool_LBB2_534
        mov ecx, dword[rbp - 112]
        inc ecx
        lea rax, [objtool_L_str_119]
        cmp ecx, dword[rbp - 96]
        jne objtool_LBB2_664
        xor ecx, ecx
        cmp byte[r13 + rbx], 0
        sete cl
        jmp objtool_LBB2_533
objtool_LBB2_762:
        test r8d, r8d
        lea rax, [objtool_L_str_6]
        lea rdi, [objtool_L_str_5]
        cmove rdi, rax
        call print
        lea rdi, [objtool_L_str_7]
        call print
        test r14d, r14d
        setne al
        and bl, al
        movzx r13d, bl
        jmp objtool_LBB2_337
objtool_LBB2_763:
        cmp dword[dwo], 0
        jne objtool_LBB2_775
        test byte[debug_only], 1
        jne objtool_LBB2_775
        test byte[debug], 1
        jne objtool_LBB2_775
        test byte[unused], 1
        jne objtool_LBB2_775
        test byte[locals], 1
        jne objtool_LBB2_775
        test byte[temporary], 1
        jne objtool_LBB2_775
        test eax, eax
        jne objtool_LBB2_775
        mov byte[all], 1
        jmp objtool_LBB2_775
objtool_LBB2_771:
        lea rdi, [objtool_L_str_8]
        jmp objtool_LBB2_336
objtool_LBB2_772:
        cmp eax, 2
        jne objtool_LBB2_774
        mov dword[file_count], 1
        mov rax, qword[files+8]
        mov qword[output_path], rax
        jmp objtool_LBB2_775
objtool_LBB2_774:
        jg objtool_LBB2_334
objtool_LBB2_775:
        push 1
        pop r15
        cmp byte[all], 0
        jne objtool_LBB2_777
        test byte[unused], 1
        je objtool_LBB2_334
objtool_LBB2_777:
        mov byte[debug], 1
        jmp objtool_LBB2_334
objtool_LBB2_778:
        cmp dword[rbp - 48], 263
        lea rax, [objtool_L_str_71]
        lea rcx, [objtool_L_str_70]
        cmovne rcx, rax
        mov qword[rbp - 240], rcx
objtool_LBB2_779:
        mov rax, qword[rbp - 240]
        jmp objtool_LBB2_325
objtool_LBB2_780:
        lea rax, [objtool_L_str_68]
        jmp objtool_LBB2_325
objtool_LBB2_781:
        xor r15d, r15d
        jmp objtool_LBB2_332
objtool_LBB2_782:
        lea rax, [objtool_L_str_90]
        mov qword[option_error], rax
        jmp objtool_LBB2_332
objtool_LBB2_783:
        cmp dword[rbp - 48], 6
        lea rax, [objtool_L_str_82]
        lea rcx, [objtool_L_str_83]
        cmove rcx, rax
        mov qword[option_error], rcx
        jmp objtool_LBB2_326
objtool_LBB2_784:
        lea rax, [objtool_L_str_93]
        jmp objtool_LBB2_325
objtool_LBB2_785:
        cmp qword[option_error], 0
        push 1
        pop r13
        mov r8d, dword[rbp - 64]
        jne objtool_LBB2_327
        lea rax, [objtool_L_str_72]
        jmp objtool_LBB2_322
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
        lea rsi, [objtool_L_str_78]
        call same
        test eax, eax
        je objtool_LBB7_3
        push 1
        jmp objtool_LBB7_2
objtool_LBB7_3:
        lea rsi, [objtool_L_str_79]
        mov rdi, rbx
        call same
        test eax, eax
        je objtool_LBB7_5
        push 2
        jmp objtool_LBB7_2
objtool_LBB7_5:
        lea rsi, [objtool_L_str_80]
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
        lea rsi, [objtool_L_str_81]
        mov rdi, rbx
        call same
        mov ecx, eax
        xor eax, eax
        cmp ecx, 1
        sbb eax, eax
        or eax, 3
        jmp objtool_LBB7_8
symbol_value:
        mov r8b, byte[rdi]
        lea eax, [r8 - 43]
        and al, -3
        cmp al, 1
        adc rdi, 0
        mov al, byte[rdi]
        cmp al, 48
        jne objtool_LBB8_3
        movzx eax, byte[rdi + 1]
        or eax, 32
        cmp eax, 120
        jne objtool_LBB8_7
        mov al, byte[rdi + 2]
        add rdi, 2
        push 16
        jmp objtool_LBB8_4
objtool_LBB8_3:
        push 10
objtool_LBB8_4:
        pop rcx
        test al, al
        jne objtool_LBB8_8
        xor ecx, ecx
        jmp objtool_LBB8_24
objtool_LBB8_7:
        mov al, 48
        push 8
        pop rcx
objtool_LBB8_8:
        push rbp
        mov rbp, rsp
        mov r10d, ecx
        inc rdi
        xor r9d, r9d
objtool_LBB8_9:
        test al, al
        je objtool_LBB8_20
        lea ecx, [rax - 48]
        cmp cl, 9
        ja objtool_LBB8_12
        movzx ecx, cl
        jmp objtool_LBB8_16
objtool_LBB8_12:
        lea edx, [rax - 97]
        movzx ecx, al
        cmp dl, 5
        ja objtool_LBB8_14
        add ecx, -87
        jmp objtool_LBB8_16
objtool_LBB8_14:
        add al, -65
        cmp al, 5
        ja objtool_LBB8_19
        add ecx, -55
objtool_LBB8_16:
        cmp ecx, r10d
        jae objtool_LBB8_19
        mov r11d, ecx
        mov rax, r11
        not rax
        xor ecx, ecx
        xor edx, edx
        div r10
        cmp r9, rax
        ja objtool_LBB8_23
        imul r9, r10
        add r9, r11
        mov al, byte[rdi]
        inc rdi
        jmp objtool_LBB8_9
objtool_LBB8_19:
        xor ecx, ecx
        jmp objtool_LBB8_23
objtool_LBB8_20:
        cmp r8b, 45
        jne objtool_LBB8_22
        xor ecx, ecx
        mov rax, -9223372036854775808
        cmp r9, rax
        ja objtool_LBB8_23
objtool_LBB8_22:
        mov rax, r9
        neg rax
        cmp r8b, 45
        cmovne rax, r9
        mov qword[rsi], rax
        push 1
        pop rcx
objtool_LBB8_23:
        pop rbp
objtool_LBB8_24:
        mov eax, ecx
        ret
length:
        push rbp
        mov rbp, rsp
        push -1
        pop rax
objtool_LBB9_1:
        inc eax
        cmp byte[rdi + rax], 0
        jne objtool_LBB9_1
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
        jne objtool_LBB10_1
        mov eax, r14d
        and eax, -2
        cmp eax, 4
        sete al
        lea ecx, [r14 - 7]
        cmp ecx, 5
        setb r12b
        or r12b, al
        jmp objtool_LBB10_3
objtool_LBB10_1:
        xor r12d, r12d
objtool_LBB10_3:
        mov ebx, dword[rule_count]
        lea rcx, [rules]
        xor eax, eax
        mov qword[rbp - 48], rax
objtool_LBB10_4:
        mov r13, rbx
        dec rbx
        imul rax, r13, 48
        lea r15, [rax + rcx]
        add r15, -48
objtool_LBB10_5:
        test r13d, r13d
        jle objtool_LBB10_20
        dec r13
        cmp dword[r15], r14d
        jne objtool_LBB10_12
        mov rdi, qword[r15 + 8]
        test r12b, r12b
        je objtool_LBB10_14
        cmp byte[rdi], 33
        jne objtool_LBB10_11
        inc rdi
        mov rsi, qword[rbp - 56]
        call pattern_match
        test eax, eax
        je objtool_LBB10_12
        jmp objtool_LBB10_10
objtool_LBB10_14:
        cmp r14d, 3
        ja objtool_LBB10_18
        cmp r14d, 2
        je objtool_LBB10_18
        mov rsi, qword[rbp - 56]
        call pattern_match
        test eax, eax
        je objtool_LBB10_12
        jmp objtool_LBB10_17
objtool_LBB10_11:
        cmp qword[rbp - 48], 0
        jne objtool_LBB10_12
        jmp objtool_LBB10_13
objtool_LBB10_18:
        mov rsi, qword[rbp - 56]
        call same
        test eax, eax
        jne objtool_LBB10_19
objtool_LBB10_12:
        dec rbx
        add r15, -48
        jmp objtool_LBB10_5
objtool_LBB10_13:
        mov rsi, qword[rbp - 56]
        call pattern_match
        test eax, eax
        mov eax, 0
        cmove r15, rax
        mov qword[rbp - 48], r15
        lea rcx, [rules]
        jmp objtool_LBB10_4
objtool_LBB10_17:
        mov qword[rbp - 48], r15
        jmp objtool_LBB10_20
objtool_LBB10_10:
        xor eax, eax
        mov qword[rbp - 48], rax
        jmp objtool_LBB10_20
objtool_LBB10_19:
        imul rax, r13, 48
        lea rcx, [rules]
        add rcx, rax
        mov qword[rbp - 48], rcx
objtool_LBB10_20:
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
        je objtool_LBB11_62
        mov r14, rsi
        cmp byte[rsi], 0
        je objtool_LBB11_62
        mov ebx, edi
        cmp edi, 1
        ja objtool_LBB11_9
        mov eax, dword[rule_count]
        xor r12d, r12d
        test eax, eax
        cmovle eax, r12d
        imul r13, rax, 48
        lea r15, [rules]
objtool_LBB11_4:
        cmp r13, r12
        je objtool_LBB11_9
        mov eax, dword[r12 + r15]
        xor eax, ebx
        cmp eax, 1
        jne objtool_LBB11_7
        mov rsi, qword[r12 + r15 + 8]
        mov rdi, r14
        call same
        test eax, eax
        jne objtool_LBB11_8
objtool_LBB11_7:
        add r12, 48
        jmp objtool_LBB11_4
objtool_LBB11_9:
        cmp ebx, 11
        ja objtool_LBB11_17
        mov eax, 4016
        bt eax, ebx
        jae objtool_LBB11_17
        mov ecx, dword[rule_count]
        xor r13d, r13d
        test ecx, ecx
        mov eax, 0
        mov qword[rbp - 48], rcx
        cmovg eax, ecx
        imul r15, rax, 48
        lea r12, [rules]
objtool_LBB11_12:
        cmp r15, r13
        je objtool_LBB11_13
        cmp dword[r13 + r12], ebx
        jne objtool_LBB11_16
        mov rsi, qword[r13 + r12 + 8]
        mov rdi, r14
        call same
        test eax, eax
        jne objtool_LBB11_61
objtool_LBB11_16:
        add r13, 48
        jmp objtool_LBB11_12
objtool_LBB11_13:
        mov rcx, qword[rbp - 48]
objtool_LBB11_18:
        cmp ecx, 128
        mov r15d, 0
        je objtool_LBB11_62
        cmp ebx, 6
        jne objtool_LBB11_20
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
objtool_LBB11_8:
        lea rax, [objtool_L_str_101]
        mov qword[option_error], rax
objtool_LBB11_51:
        xor r15d, r15d
        jmp objtool_LBB11_62
objtool_LBB11_20:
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
        jg objtool_LBB11_22
        cmp r13d, 2
        je objtool_LBB11_22
objtool_LBB11_46:
        cmp r13d, 12
        jne objtool_LBB11_53
        mov eax, dword[rule_count]
        cmp eax, 2
        push 1
        pop rcx
        cmovge ecx, eax
        mov byte[editing], 1
        dec ecx
        imul r15, rcx, 48
        xor r12d, r12d
objtool_LBB11_48:
        cmp r15, r12
        je objtool_LBB11_53
        mov eax, dword[r12 + rdx]
        and eax, -2
        cmp eax, 12
        jne objtool_LBB11_52
        mov rsi, qword[r12 + rdx + 8]
        mov rdi, r14
        call same
        lea rdx, [rules]
        test eax, eax
        jne objtool_LBB11_51
objtool_LBB11_52:
        add r12, 48
        jmp objtool_LBB11_48
objtool_LBB11_17:
        mov ecx, dword[rule_count]
        jmp objtool_LBB11_18
objtool_LBB11_22:
        push 61
        pop rsi
        mov rdi, r14
        call split
        cmp byte[r14], 0
        je objtool_LBB11_62
        test rax, rax
        je objtool_LBB11_62
        cmp byte[rax], 0
        je objtool_LBB11_62
        mov dword[rbp - 52], r13d
        lea rdx, [rules]
        mov qword[r12 + rdx + 16], rax
        mov r13, rax
        cmp ebx, 3
        je objtool_LBB11_28
        cmp ebx, 2
        jne objtool_LBB11_64
        push 44
        pop rsi
        mov rdi, rax
        mov qword[rbp - 48], rax
        call split
        lea rdx, [rules]
        mov r13, rax
        mov rax, qword[rbp - 48]
objtool_LBB11_28:
        cmp byte[rax], 0
        je objtool_LBB11_62
        test r13, r13
        je objtool_LBB11_53
        lea rax, [r12 + rdx]
        add rax, 24
        mov qword[rbp - 64], rax
        xor r12d, r12d
        mov dword[rbp - 48], 0
objtool_LBB11_31:
        mov rdi, r13
        push 44
        pop rsi
        call split
        mov r15, rax
        mov rdi, r13
        lea rsi, [objtool_L_str_102]
        call same
        test eax, eax
        je objtool_LBB11_37
        or r12d, 2
        jmp objtool_LBB11_33
objtool_LBB11_37:
        mov rdi, r13
        lea rsi, [objtool_L_str_103]
        call same
        test eax, eax
        je objtool_LBB11_39
        or r12d, 4
        jmp objtool_LBB11_33
objtool_LBB11_39:
        mov rdi, r13
        lea rsi, [objtool_L_str_104]
        call same
        test eax, eax
        je objtool_LBB11_41
        or dword[rbp - 48], 1
        jmp objtool_LBB11_33
objtool_LBB11_41:
        mov rdi, r13
        lea rsi, [objtool_L_str_105]
        call same
        test eax, eax
        je objtool_LBB11_43
        or dword[rbp - 48], 2
        jmp objtool_LBB11_33
objtool_LBB11_43:
        mov rdi, r13
        lea rsi, [objtool_L_str_106]
        call same
        test eax, eax
        jne objtool_LBB11_33
        mov rdi, r13
        lea rsi, [objtool_L_str_107]
        call same
        test eax, eax
        je objtool_LBB11_45
objtool_LBB11_33:
        mov r13, r15
        test r15, r15
        jne objtool_LBB11_31
        xor eax, eax
        cmp dword[rbp - 48], 1
        sete al
        or r12d, eax
        mov rax, qword[rbp - 64]
        mov dword[rax], r12d
        lea rdx, [rules]
        jmp objtool_LBB11_35
objtool_LBB11_53:
        cmp ebx, 9
        je objtool_LBB11_59
        cmp ebx, 5
        je objtool_LBB11_57
        test ebx, ebx
        jne objtool_LBB11_58
        mov byte[only], 1
        jmp objtool_LBB11_61
objtool_LBB11_57:
        mov byte[keep], 1
        jmp objtool_LBB11_61
objtool_LBB11_59:
        mov byte[keep_global], 1
        jmp objtool_LBB11_60
objtool_LBB11_58:
        add ebx, -12
        cmp ebx, -5
        jb objtool_LBB11_61
objtool_LBB11_60:
        mov byte[elf_rules], 1
objtool_LBB11_61:
        push 1
        pop r15
objtool_LBB11_62:
        mov eax, r15d
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
objtool_LBB11_64:
        cmp byte[rax], 0
        je objtool_LBB11_62
objtool_LBB11_35:
        cmp ebx, 14
        mov r13d, dword[rbp - 52]
        jne objtool_LBB11_46
        inc dword[dumps]
        jmp objtool_LBB11_61
objtool_LBB11_45:
        mov rax, qword[rbp - 64]
        or dword[rax], -1
        jmp objtool_LBB11_51
starts:
        push rbp
        mov rbp, rsp
        xor eax, eax
objtool_LBB12_1:
        mov cl, byte[rsi + rax]
        test cl, cl
        je objtool_LBB12_4
        cmp byte[rdi + rax], cl
        jne objtool_LBB12_4
        inc rax
        jmp objtool_LBB12_1
objtool_LBB12_4:
        xor eax, eax
        test cl, cl
        sete al
        pop rbp
        ret
map_field:
        push rbp
        mov rbp, rsp
        mov rcx, qword[rdi]
objtool_LBB13_1:
        mov dl, byte[rcx]
        lea eax, [rdx - 1]
        inc rcx
        cmp al, 32
        jb objtool_LBB13_1
        lea rax, [rcx - 1]
objtool_LBB13_3:
        cmp dl, 33
        jb objtool_LBB13_5
        mov dl, byte[rcx]
        inc rcx
        jmp objtool_LBB13_3
objtool_LBB13_5:
        lea rsi, [rcx - 1]
        test dl, dl
        je objtool_LBB13_6
        mov byte[rsi], 0
        jmp objtool_LBB13_8
objtool_LBB13_6:
        mov rcx, rsi
objtool_LBB13_8:
        mov qword[rdi], rcx
        pop rbp
        ret
rename_pair:
        xor eax, eax
        test rdi, rdi
        je objtool_LBB14_16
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
        je objtool_LBB14_15
        mov r14, rdi
        cmp byte[rdi], 0
        je objtool_LBB14_15
        cmp byte[rbx], 0
        je objtool_LBB14_15
        movsxd rcx, dword[rule_count]
        cmp rcx, 128
        jne objtool_LBB14_5
        lea rcx, [objtool_L_str_90]
        mov qword[option_error], rcx
        jmp objtool_LBB14_15
objtool_LBB14_5:
        xor r13d, r13d
        test ecx, ecx
        mov eax, 0
        mov qword[rbp - 48], rcx
        cmovg eax, ecx
        imul r15, rax, 48
        lea r12, [rules]
objtool_LBB14_6:
        cmp r15, r13
        je objtool_LBB14_13
        cmp dword[r13 + r12], 6
        jne objtool_LBB14_17
        mov rsi, qword[r13 + r12 + 8]
        mov rdi, r14
        call same
        test eax, eax
        jne objtool_LBB14_9
        mov rsi, qword[r13 + r12 + 16]
        mov rdi, rbx
        call same
        test eax, eax
        jne objtool_LBB14_11
objtool_LBB14_17:
        add r13, 48
        jmp objtool_LBB14_6
objtool_LBB14_13:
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
        jmp objtool_LBB14_15
objtool_LBB14_9:
        lea rax, [objtool_L_str_91]
        jmp objtool_LBB14_12
objtool_LBB14_11:
        lea rax, [objtool_L_str_92]
objtool_LBB14_12:
        mov qword[option_error], rax
        xor eax, eax
objtool_LBB14_15:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
objtool_LBB14_16:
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
objtool_LBB15_1:
        mov r10b, byte[rsi]
objtool_LBB15_3:
        test r10b, r10b
        je objtool_LBB15_32
        movzx r11d, byte[rdi]
        cmp r11d, 42
        jne objtool_LBB15_5
objtool_LBB15_13:
        movzx r8d, byte[rdi + 1]
        inc rdi
        cmp r8d, 42
        je objtool_LBB15_13
        test r8d, r8d
        je objtool_LBB15_15
        mov r8, rdi
        mov r9, rsi
        jmp objtool_LBB15_3
objtool_LBB15_5:
        test r11d, r11d
        je objtool_LBB15_11
        cmp r11d, 63
        je objtool_LBB15_30
        cmp r11d, 91
        je objtool_LBB15_16
        cmp r11d, 92
        jne objtool_LBB15_10
        mov r11b, byte[rdi + 1]
        inc rdi
objtool_LBB15_10:
        cmp r11b, r10b
        jne objtool_LBB15_11
objtool_LBB15_30:
        inc rdi
        inc rsi
        jmp objtool_LBB15_1
objtool_LBB15_16:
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
objtool_LBB15_17:
        xor r12d, r12d
        cmp r15b, 92
        sete r12b
        mov r14b, byte[rdi + r12]
        test r14b, r14b
        je objtool_LBB15_11
        add rdi, r12
        lea r13, [rdi + 1]
        mov r15b, byte[rdi + 1]
        cmp r15b, 45
        jne objtool_LBB15_19
        movzx r12d, byte[rdi + 2]
        cmp r12d, 93
        je objtool_LBB15_21
        mov r15, rax
        cmp r12d, 92
        jne objtool_LBB15_24
        mov r12b, byte[rdi + 3]
        mov r15, rcx
objtool_LBB15_24:
        test r12b, r12b
        je objtool_LBB15_11
        add rdi, r15
        inc rdi
        mov r15b, byte[rdi]
        jmp objtool_LBB15_26
objtool_LBB15_21:
        mov r15b, 45
objtool_LBB15_19:
        mov rdi, r13
        mov r12d, r14d
objtool_LBB15_26:
        mov r13d, ebx
        cmp r12b, r10b
        jb objtool_LBB15_28
        mov r13d, edx
objtool_LBB15_28:
        cmp r14b, r10b
        cmovbe ebx, r13d
        cmp r15b, 93
        jne objtool_LBB15_17
        cmp ebx, r11d
        jne objtool_LBB15_30
objtool_LBB15_11:
        test r8, r8
        je objtool_LBB15_12
        inc r9
        mov rdi, r8
        mov rsi, r9
        jmp objtool_LBB15_1
objtool_LBB15_32:
        mov cl, byte[rdi]
        inc rdi
        cmp cl, 42
        je objtool_LBB15_32
        xor eax, eax
        test cl, cl
        sete al
        jmp objtool_LBB15_34
objtool_LBB15_15:
        push 1
        pop rax
objtool_LBB15_34:
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
objtool_LBB15_12:
        xor eax, eax
        jmp objtool_LBB15_34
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
        jne objtool_LBB16_4
        test byte[rbp - 80], 16
        jne objtool_LBB16_4
        mov r12, qword[rbp - 48]
        mov ecx, r15d
        cmp r12, rcx
        ja objtool_LBB16_4
        mov rdi, r14
        mov rsi, rbx
        mov rdx, r12
        call load_bounded
        cmp rax, r12
        push -1
        pop rax
        cmove rax, r12
objtool_LBB16_4:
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
        je objtool_LBB17_18
        cmp ecx, dword[rule_count]
        jne objtool_LBB17_18
        test byte[elf_rules], 1
        jne objtool_LBB17_18
        cmp qword[symbol_prefix], 0
        jne objtool_LBB17_18
        cmp qword[section_prefix], 0
        jne objtool_LBB17_18
        cmp qword[alloc_prefix], 0
        jne objtool_LBB17_18
        test byte[all], 1
        jne objtool_LBB17_18
        test byte[debug], 1
        jne objtool_LBB17_18
        test byte[unused], 1
        jne objtool_LBB17_18
        test byte[locals], 1
        jne objtool_LBB17_18
        test byte[temporary], 1
        jne objtool_LBB17_18
        cmp dword[dwo], 0
        jne objtool_LBB17_18
        test byte[debug_only], 1
        jne objtool_LBB17_18
        cmp dword[reverse_group], 0
        jne objtool_LBB17_18
        cmp dword[stride], 0
        jne objtool_LBB17_18
        test byte[padding], 1
        jne objtool_LBB17_18
        mov ecx, dword[output_format]
        cmp ecx, 1
        je objtool_LBB17_18
        xor eax, eax
        cmp ecx, 3
        setne al
objtool_LBB17_18:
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
objtool_LBB18_1:
        cmp rcx, rax
        je objtool_LBB18_3
        and word[rax + rdx + 44], 0
        add rax, 48
        jmp objtool_LBB18_1
objtool_LBB18_3:
        mov eax, dword[reverse_group]
        or eax, dword[stride]
        je objtool_LBB18_7
        lea r14, [objtool_L_str_144]
        cmp byte[debug_only], 0
        jne objtool_LBB18_301
        test byte[editing], 1
        jne objtool_LBB18_301
        cmp dword[dwo], 0
        jne objtool_LBB18_301
objtool_LBB18_7:
        and dword[sec_count], 0
        and dword[shstrings], 0
        and dword[shndx], 0
        and dword[strtab], 0
        and dword[symtab], 0
        and dword[symcount], 0
        and dword[used], 0
        mov r13d, dword[input_size]
        cmp r13, 4
        jae objtool_LBB18_9
        xor eax, eax
        jmp objtool_LBB18_10
objtool_LBB18_9:
        mov rax, qword[source_bytes]
        cmp dword[rax], 1179403647
        sete al
objtool_LBB18_10:
        mov ecx, dword[input_format]
        mov r14, 8589934592
        mov rbx, 12884901888
        cmp ecx, 2
        je objtool_LBB18_23
        cmp ecx, 1
        jne objtool_LBB18_22
        xor eax, eax
        lea rcx, [hdr]
objtool_LBB18_13:
        cmp rax, 64
        je objtool_LBB18_15
        mov byte[rax + rcx], 0
        inc rax
        jmp objtool_LBB18_13
objtool_LBB18_15:
        lea rdi, [hdr]
        lea rsi, [objtool_L_str_160]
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
        je objtool_LBB18_50
        mov dword[symtab], 2
        mov dword[strtab], 3
        mov dword[symcount], 4
        mov rdx, qword[sections]
        mov ecx, dword[input_size]
        mov rax, 4294967296
        mov qword[rdx + 64], rax
        mov qword[rdx + 72], 3
        xorps xmm0, xmm0
        movups dqword[rdx + 80], xmm0
        mov qword[rbp - 96], rcx
        mov qword[rdx + 96], rcx
        and qword[rdx + 104], 0
        push 1
        pop rax
        mov qword[rdx + 112], rax
        and qword[rdx + 120], 0
        mov qword[rdx + 128], r14
        movups dqword[rdx + 136], xmm0
        and qword[rdx + 152], 0
        mov qword[rdx + 160], 96
        mov rcx, 4294967299
        mov qword[rdx + 168], rcx
        mov qword[rdx + 176], 8
        mov qword[rdx + 184], 24
        mov qword[rdx + 256], rbx
        movups dqword[rdx + 264], xmm0
        movups dqword[rdx + 280], xmm0
        and qword[rdx + 296], 0
        mov qword[rdx + 304], rax
        and qword[rdx + 312], 0
        mov rax, qword[rdx + 256]
        mov qword[rdx + 192], rax
        mov rax, qword[rdx + 264]
        mov qword[rdx + 200], rax
        movups xmm0, dqword[rdx + 272]
        movups xmm1, dqword[rdx + 288]
        movups dqword[rdx + 208], xmm0
        movups dqword[rdx + 224], xmm1
        mov rax, qword[rdx + 304]
        mov qword[rdx + 240], rax
        mov rax, qword[rdx + 312]
        mov qword[rbp - 64], rdx
        mov qword[rdx + 248], rax
        mov rcx, qword[names]
        lea rax, [objtool_L_str_161]
        mov qword[rcx + 8], rax
        lea rax, [objtool_L_str_162]
        mov qword[rcx + 16], rax
        lea rax, [objtool_L_str_163]
        mov qword[rcx + 24], rax
        lea rax, [objtool_L_str_164]
        mov qword[rbp - 80], rcx
        mov qword[rcx + 32], rax
        mov rcx, qword[source_bytes]
        mov rax, qword[payload]
        mov qword[rbp - 144], rcx
        mov qword[rax + 8], rcx
        lea rcx, [resource_sym]
        mov qword[rbp - 72], rax
        mov qword[rax + 16], rcx
        lea rax, [objtool_L_str_165]
        mov qword[resource_name], rax
        xor r13d, r13d
        push 95
        pop r14
objtool_LBB18_17:
        cmp r13, 3
        je objtool_LBB18_219
        imul rbx, r13, 4120
        lea r15, [resource_keys]
        lea rdi, [r15 + rbx]
        mov qword[rbp - 56], rdi
        lea rsi, [objtool_L_str_166]
        push 8
        pop rdx
        call memcpy
        add r15, rbx
        add r15, 8
        mov rax, qword[rbp - 48]
objtool_LBB18_19:
        mov cl, byte[rax]
        test cl, cl
        je objtool_LBB18_21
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
        jmp objtool_LBB18_19
objtool_LBB18_21:
        cmp r13, 1
        lea r12, [objtool_L_str_169]
        lea rax, [objtool_L_str_168]
        cmove r12, rax
        test r13, r13
        lea rax, [objtool_L_str_167]
        cmove r12, rax
        mov rbx, qword[rbp - 96]
        cmove rbx, r13
        mov rdi, r12
        call length
        lea edx, [rax + 1]
        mov rdi, r15
        mov rsi, r12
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
        mov qword[rcx + rsi + 8], rbx
        and qword[rcx + rsi + 16], 0
        mov r13, rax
        jmp objtool_LBB18_17
objtool_LBB18_22:
        test ecx, ecx
        sete cl
        and cl, al
        cmp cl, 1
        jne objtool_LBB18_39
objtool_LBB18_23:
        lea r14, [objtool_L_str_146]
        cmp r13d, 64
        jb objtool_LBB18_301
        mov r15, qword[source_bytes]
        lea rbx, [hdr]
        push 64
        pop rdx
        mov rdi, rbx
        mov rsi, r15
        call memcpy
        lea rsi, [objtool_L_str_160]
        mov rdi, rbx
        call starts
        test eax, eax
        je objtool_LBB18_301
        cmp word[hdr+18], 62
        jne objtool_LBB18_301
        cmp dword[hdr+20], 1
        jne objtool_LBB18_301
        cmp word[hdr+52], 64
        jne objtool_LBB18_301
        cmp word[hdr+58], 64
        jne objtool_LBB18_301
        movzx r14d, word[hdr+60]
        cmp r14w, -257
        ja objtool_LBB18_38
        mov rbx, qword[hdr+40]
        cmp rbx, 64
        jb objtool_LBB18_38
        mov eax, ebx
        and eax, 7
        jne objtool_LBB18_38
        sub r13, rbx
        jb objtool_LBB18_38
        cmp r13, 64
        jb objtool_LBB18_38
        movzx r12d, word[hdr+16]
        cmp r12w, 1
        je objtool_LBB18_37
        call dump_only
        test eax, eax
        sete al
        cmp dword[output_format], 1
        setne cl
        add r12d, -4
        cmp r12w, -2
        jb objtool_LBB18_38
        and al, cl
        jne objtool_LBB18_38
objtool_LBB18_37:
        add r15, rbx
        lea rbx, [rbp - 320]
        push 64
        pop rdx
        mov rdi, rbx
        mov rsi, r15
        call memcpy
        cmp dword[rbx + 4], 0
        je objtool_LBB18_58
objtool_LBB18_38:
        lea r14, [objtool_L_str_146]
        jmp objtool_LBB18_301
objtool_LBB18_39:
        xor ebx, ebx
        mov r15d, 0
        cmp r13d, 64
        jb objtool_LBB18_41
        mov rax, qword[source_bytes]
        cmp word[rax], 23117
        sete r15b
objtool_LBB18_41:
        call big_object
        mov r12d, eax
        test r15b, r15b
        je objtool_LBB18_46
        mov rax, qword[source_bytes]
        mov ebx, dword[rax + 60]
        lea r14, [objtool_L_str_147]
        cmp r13d, ebx
        jb objtool_LBB18_301
        mov rcx, r13
        sub rcx, rbx
        cmp rcx, 24
        jb objtool_LBB18_301
        cmp dword[rax + rbx], 17744
        jne objtool_LBB18_301
        add ebx, 4
objtool_LBB18_46:
        xor eax, eax
        test r12d, r12d
        setne al
        push 20
        pop rdx
        push 56
        pop rcx
        cmove ecx, edx
        mov dword[coff_header], ecx
        lea eax, [2*rax + 18]
        mov dword[coff_width], eax
        lea r14, [objtool_L_str_147]
        cmp r13d, ebx
        jb objtool_LBB18_301
        mov r9d, ebx
        mov rax, r13
        sub rax, r9
        cmp rax, rcx
        jb objtool_LBB18_301
        mov rax, qword[source_bytes]
        lea rbx, [rax + r9]
        add rax, r9
        add rax, 6
        test r12d, r12d
        cmove rax, rbx
        movzx r11d, word[rax]
        je objtool_LBB18_51
        mov r10d, dword[rbx + 44]
        xor eax, eax
        jmp objtool_LBB18_52
objtool_LBB18_50:
        lea r14, [objtool_L_str_145]
        jmp objtool_LBB18_301
objtool_LBB18_51:
        movzx r10d, word[rbx + 2]
        movzx eax, word[rbx + 16]
objtool_LBB18_52:
        cmp r11w, -31132
        setne dl
        cmp r11w, 332
        setne sil
        test dl, sil
        jne objtool_LBB18_301
        test r10d, r10d
        je objtool_LBB18_301
        test r12d, r12d
        je objtool_LBB18_60
        xor edx, edx
        lea rsi, [coff_read.uuid]
objtool_LBB18_56:
        cmp rdx, 16
        je objtool_LBB18_71
        mov dil, byte[rbx + rdx + 12]
        lea r8, [rdx + 1]
        cmp dil, byte[rdx + rsi]
        mov rdx, r8
        je objtool_LBB18_56
        jmp objtool_LBB18_301
objtool_LBB18_58:
        movzx eax, r14w
        mov dword[sec_count], eax
        mov rcx, qword[rbp - 288]
        test eax, eax
        je objtool_LBB18_75
        test rcx, rcx
        jne objtool_LBB18_38
        jmp objtool_LBB18_77
objtool_LBB18_60:
        cmp r10d, 65280
        setb dl
        or dl, r15b
        cmp dl, 1
        jne objtool_LBB18_301
objtool_LBB18_61:
        add r9d, ecx
        add r9d, eax
        cmp r13d, r9d
        jb objtool_LBB18_301
        mov ecx, r10d
        imul rcx, rcx, 40
        sub r13, r9
        cmp r13, rcx
        jb objtool_LBB18_301
        test r15b, r15b
        mov qword[rbp - 104], r10
        je objtool_LBB18_97
        cmp eax, 2
        jb objtool_LBB18_301
        xor ecx, ecx
        cmp r11w, -31132
        sete cl
        movzx edx, word[rbx + 20]
        shl ecx, 8
        add ecx, 267
        cmp ecx, edx
        jne objtool_LBB18_301
        mov qword[rbp - 56], r9
        cmp byte[padding], 1
        jne objtool_LBB18_191
        cmp eax, 32
        jb objtool_LBB18_301
        mov eax, dword[rbx + 48]
        mov qword[rbp - 112], rax
        mov r13d, r11d
        cmp r11w, -31132
        jne objtool_LBB18_70
        mov rcx, qword[rbp - 112]
        shl rcx, 32
        mov eax, dword[rbx + 44]
        or rcx, rax
        mov qword[rbp - 112], rcx
objtool_LBB18_70:
        mov r10, qword[rbp - 104]
        jmp objtool_LBB18_99
objtool_LBB18_71:
        cmp dword[rbx + 28], 0
        jne objtool_LBB18_301
        cmp dword[rbx + 32], 0
        jne objtool_LBB18_301
        cmp dword[rbx + 36], 0
        jne objtool_LBB18_301
        cmp dword[rbx + 40], 0
        jne objtool_LBB18_301
        jmp objtool_LBB18_61
objtool_LBB18_75:
        lea rax, [rcx - 1048577]
        cmp rax, -983297
        jb objtool_LBB18_38
        mov dword[sec_count], ecx
        mov eax, ecx
objtool_LBB18_77:
        movzx ecx, word[hdr+62]
        mov dword[shstrings], ecx
        cmp ecx, 65535
        je objtool_LBB18_80
        cmp cx, -257
        ja objtool_LBB18_38
        cmp dword[rbp - 280], 0
        je objtool_LBB18_82
        jmp objtool_LBB18_38
objtool_LBB18_80:
        mov ecx, dword[rbp - 280]
        cmp ecx, 65280
        jb objtool_LBB18_38
        mov dword[shstrings], ecx
objtool_LBB18_82:
        cmp ecx, eax
        jae objtool_LBB18_38
        cmp eax, 2
        jb objtool_LBB18_38
        test ecx, ecx
        je objtool_LBB18_38
        mov eax, eax
        shl rax, 6
        cmp r13, rax
        jb objtool_LBB18_38
        call section_tables
        test eax, eax
        je objtool_LBB18_38
        mov rbx, qword[sections]
        mov rax, qword[source_bytes]
        mov rsi, qword[hdr+40]
        mov qword[rbp - 144], rax
        add rsi, rax
        mov r15d, dword[sec_count]
        mov edx, r15d
        shl edx, 6
        mov rdi, rbx
        call memcpy
        mov eax, dword[input_size]
        mov rcx, qword[payload]
        mov qword[rbp - 72], rcx
        lea rcx, [rbx + 112]
        push 1
        pop rdx
        mov qword[rbp - 64], rbx
objtool_LBB18_88:
        cmp rdx, r15
        jae objtool_LBB18_143
        cmp dword[rcx - 8], r15d
        jae objtool_LBB18_38
        mov rsi, qword[rcx]
        lea rdi, [rsi - 1]
        test rsi, rdi
        jne objtool_LBB18_38
        cmp dword[rcx - 44], 8
        jne objtool_LBB18_93
        xor esi, esi
        jmp objtool_LBB18_96
objtool_LBB18_93:
        mov rsi, qword[rcx - 24]
        mov rdi, rax
        sub rdi, rsi
        jb objtool_LBB18_38
        cmp rdi, qword[rcx - 16]
        jb objtool_LBB18_38
        add rsi, qword[rbp - 144]
objtool_LBB18_96:
        mov rdi, qword[rbp - 72]
        mov qword[rdi + 8*rdx], rsi
        inc rdx
        add rcx, 64
        jmp objtool_LBB18_88
objtool_LBB18_97:
        mov r13d, r11d
        mov qword[rbp - 56], r9
objtool_LBB18_98:
        xor eax, eax
        mov qword[rbp - 112], rax
objtool_LBB18_99:
        lea r14d, [r10 + 1]
        mov dword[original_count], r14d
        imul edi, r14d, 101
        call section_workspace
        test eax, eax
        je objtool_LBB18_142
        mov rdi, qword[sections]
        mov eax, r14d
        mov rcx, rax
        shl rcx, 6
        add rcx, rdi
        mov qword[names], rcx
        mov qword[rbp - 80], rcx
        lea rcx, [rcx + 8*rax]
        mov qword[payload], rcx
        mov qword[rbp - 72], rcx
        lea rcx, [rcx + 8*rax]
        mov qword[coff_original], rcx
        mov qword[rbp - 232], rcx
        lea rcx, [rcx + 8*rax]
        mov qword[coff_index], rcx
        lea rdx, [rcx + 4*rax]
        mov qword[rbp - 216], rdx
        mov qword[coff_names], rdx
        shl rax, 2
        xor edx, edx
        push -1
        pop rsi
        mov r9, qword[rbp - 56]
        mov r10, qword[rbp - 104]
objtool_LBB18_101:
        cmp rax, rdx
        je objtool_LBB18_103
        mov byte[rcx + rdx], 0
        inc rdx
        jmp objtool_LBB18_101
objtool_LBB18_103:
        mov eax, r9d
        movzx ecx, r15b
        inc ecx
        lea rdx, [rbx + 48]
        add rbx, 8
        test r12d, r12d
        xorps xmm0, xmm0
        movups dqword[hdr], xmm0
        mov word[hdr+16], cx
        mov word[hdr+18], r13w
        movups dqword[hdr+20], xmm0
        movups dqword[hdr+36], xmm0
        cmovne rbx, rdx
        movups dqword[hdr+48], xmm0
        mov ecx, dword[rbx]
        mov r8d, dword[rbx + 4]
        mov edx, dword[coff_width]
        imul r8, rdx
        add r8, rcx
        mov rcx, qword[source_bytes]
        add r9, rcx
        mov edx, dword[input_size]
        imul r11d, r10d, 40
        add r11d, eax
        mov dword[rbp - 224], r11d
        mov r11, rdx
        sub r11, r8
        setae al
        mov qword[rbp - 192], r11
        cmp r11, 4
        setae r11b
        and r11b, al
        mov byte[rbp - 168], r11b
        mov qword[rbp - 144], rcx
        add r8, rcx
        mov qword[rbp - 248], r8
        cmp qword[alloc_prefix], 0
        setne al
        cmp dword[output_format], 1
        setne cl
        and cl, al
        mov byte[rbp - 176], cl
        mov eax, 4294967256
        or rax, 39
        cmp r13w, -31132
        cmove rax, rsi
        sub rax, qword[rbp - 112]
        mov qword[rbp - 200], rax
        xor ebx, ebx
        push 1
        pop r8
        lea r14, [objtool_L_str_147]
        mov qword[rbp - 64], rdi
        mov qword[rbp - 56], r9
        mov qword[rbp - 208], rdx
objtool_LBB18_104:
        cmp r8d, r10d
        ja objtool_LBB18_192
        imul esi, r8d, 40
        add esi, -40
        mov r10d, dword[r9 + rsi + 16]
        mov ecx, dword[r9 + rsi + 20]
        mov edi, dword[r9 + rsi + 36]
        test rcx, rcx
        je objtool_LBB18_110
        cmp edx, ecx
        jb objtool_LBB18_301
        mov rax, rdx
        sub rax, rcx
        cmp rax, r10
        jb objtool_LBB18_301
        test r10d, r10d
        je objtool_LBB18_110
        cmp ecx, dword[rbp - 224]
        jb objtool_LBB18_301
objtool_LBB18_110:
        test r10d, r10d
        je objtool_LBB18_113
        test ecx, ecx
        jne objtool_LBB18_113
        mov eax, edi
        and eax, 128
        je objtool_LBB18_301
objtool_LBB18_113:
        add rsi, r9
        test r15b, r15b
        mov qword[rbp - 88], rbx
        mov qword[rbp - 152], rcx
        mov dword[rbp - 48], edi
        je objtool_LBB18_115
        mov eax, dword[rsi + 8]
        cmp eax, r10d
        mov ecx, r10d
        cmovb ecx, eax
        test eax, eax
        cmove ecx, r10d
        mov eax, ecx
        mov qword[rbp - 136], rax
        jmp objtool_LBB18_116
objtool_LBB18_115:
        mov qword[rbp - 136], r10
objtool_LBB18_116:
        mov dword[rbp - 128], r8d
        mov r12d, r8d
        lea r14, [r12 + 8*r12]
        mov rbx, qword[rbp - 216]
        lea r13, [rbx + r14]
        mov rdi, r13
        push 8
        pop rdx
        mov qword[rbp - 96], rsi
        call memcpy
        mov r11, qword[rbp - 96]
        mov byte[rbx + r14 + 8], 0
        mov rax, qword[rbp - 80]
        mov qword[rax + 8*r12], r13
        cmp byte[r11], 47
        lea r14, [objtool_L_str_147]
        mov r9, qword[rbp - 56]
        mov rbx, qword[rbp - 88]
        mov r8d, dword[rbp - 48]
        jne objtool_LBB18_128
        mov ecx, ebx
        add rcx, r9
        xor eax, eax
        push 1
        pop rdx
objtool_LBB18_118:
        cmp rdx, 8
        je objtool_LBB18_122
        movzx esi, byte[rcx + rdx]
        test esi, esi
        je objtool_LBB18_122
        lea edi, [rsi - 58]
        cmp dil, -10
        jb objtool_LBB18_301
        imul eax, eax, 10
        add eax, esi
        add eax, -48
        inc rdx
        jmp objtool_LBB18_118
objtool_LBB18_122:
        cmp byte[rbp - 168], 0
        je objtool_LBB18_301
        cmp eax, 4
        mov rdx, qword[rbp - 248]
        jb objtool_LBB18_301
        mov ecx, dword[rdx]
        cmp eax, ecx
        jae objtool_LBB18_301
        cmp qword[rbp - 192], rcx
        jb objtool_LBB18_301
        cmp byte[rdx + rcx - 1], 0
        jne objtool_LBB18_301
        mov r13d, eax
        add r13, rdx
        mov rax, qword[rbp - 80]
        mov qword[rax + 8*r12], r13
objtool_LBB18_128:
        mov rax, qword[rbp - 232]
        mov qword[rax + 8*r12], r13
        test r8b, 96
        setne r13b
        test r8w, 2560
        sete al
        cmp byte[rbp - 176], 0
        mov qword[rbp - 160], r12
        je objtool_LBB18_136
        mov rax, qword[rbp - 80]
        mov rdi, qword[rax + 8*r12]
        mov qword[rbp - 184], rdi
        lea rsi, [objtool_L_str_172]
        call starts
        mov r13b, 1
        mov cl, 1
        test eax, eax
        mov r12, qword[rbp - 136]
        jne objtool_LBB18_134
        mov rdi, qword[rbp - 184]
        lea rsi, [objtool_L_str_173]
        call starts
        mov cl, 1
        test eax, eax
        jne objtool_LBB18_134
        mov rdi, qword[rbp - 184]
        lea rsi, [objtool_L_str_174]
        call starts
        mov cl, 1
        test eax, eax
        jne objtool_LBB18_134
        mov rdi, qword[rbp - 184]
        lea rsi, [objtool_L_str_175]
        call starts
        mov cl, 1
        test eax, eax
        jne objtool_LBB18_134
        mov rdi, qword[rbp - 184]
        lea rsi, [objtool_L_str_176]
        call starts
        test eax, eax
        setne cl
objtool_LBB18_134:
        mov r8d, dword[rbp - 48]
        test r8b, -96
        mov r9, qword[rbp - 56]
        mov r11, qword[rbp - 96]
        jne objtool_LBB18_137
        mov eax, r8d
        shr al, 6
        xor cl, 1
        and cl, al
        mov r13d, ecx
        jmp objtool_LBB18_137
objtool_LBB18_136:
        and r13b, al
        mov r12, qword[rbp - 136]
objtool_LBB18_137:
        mov edx, dword[r11 + 12]
        mov eax, r12d
        cmp qword[rbp - 112], 0
        mov r10, qword[rbp - 104]
        je objtool_LBB18_141
        test edx, edx
        je objtool_LBB18_141
        mov rcx, qword[rbp - 200]
        sub rcx, rdx
        setae sil
        cmp rcx, rax
        setae dil
        and dil, sil
        mov ecx, 0
        cmovne rcx, qword[rbp - 112]
        cmp dil, 1
        jne objtool_LBB18_301
        add rdx, rcx
objtool_LBB18_141:
        shr r8d, 20
        and r8d, 15
        mov ecx, r8d
        push 1
        pop rdi
        sub ecx, edi
        mov esi, edi
        shl esi, cl
        cmp r8d, edi
        cmovb esi, edi
        mov r12, qword[rbp - 160]
        mov rcx, r12
        shl rcx, 6
        mov r11, qword[rbp - 152]
        test r11, r11
        push 8
        pop r8
        cmove edi, r8d
        mov r8, qword[rbp - 64]
        and dword[r8 + rcx], 0
        mov dword[r8 + rcx + 4], edi
        movzx edi, r13b
        add edi, edi
        mov qword[r8 + rcx + 8], rdi
        mov qword[r8 + rcx + 16], rdx
        and qword[r8 + rcx + 24], 0
        mov qword[r8 + rcx + 32], rax
        and qword[r8 + rcx + 40], 0
        mov qword[r8 + rcx + 48], rsi
        and qword[r8 + rcx + 56], 0
        add r11, qword[rbp - 144]
        mov rax, qword[rbp - 72]
        mov qword[rax + 8*r12], r11
        mov r8d, dword[rbp - 128]
        inc r8d
        add ebx, 40
        mov rdx, qword[rbp - 208]
        jmp objtool_LBB18_104
objtool_LBB18_142:
        lea r14, [objtool_L_str_147]
        jmp objtool_LBB18_301
objtool_LBB18_143:
        mov r12d, dword[shstrings]
        mov edi, r12d
        call strings
        test eax, eax
        je objtool_LBB18_38
        mov edx, dword[symtab]
        mov esi, dword[shndx]
        mov rax, r12
        shl rax, 6
        mov rcx, qword[rbp - 64]
        add rax, rcx
        add rax, 32
        mov qword[rbp - 48], rax
        mov rax, qword[names]
        mov qword[rbp - 80], rax
        movzx eax, word[hdr+16]
        mov word[rbp - 56], ax
        mov eax, dword[output_format]
        mov dword[rbp - 112], eax
        lea r13, [rcx + 120]
        push 1
        pop rbx
        mov dword[rbp - 104], esi
        mov dword[rbp - 96], esi
        mov dword[rbp - 88], edx
        mov dword[rbp - 136], edx
objtool_LBB18_145:
        cmp rbx, r15
        jae objtool_LBB18_193
        mov edi, dword[r13 - 56]
        mov rax, qword[rbp - 48]
        cmp qword[rax], rdi
        jbe objtool_LBB18_38
        mov rax, qword[rbp - 72]
        add rdi, qword[rax + 8*r12]
        mov rax, qword[rbp - 80]
        mov qword[rax + 8*rbx], rdi
        cmp word[rbp - 56], 1
        jne objtool_LBB18_190
        mov ecx, dword[r13 - 52]
        cmp ecx, 18
        jne objtool_LBB18_155
        cmp dword[rbp - 96], 0
        jne objtool_LBB18_38
        cmp qword[r13 - 48], 0
        jne objtool_LBB18_38
        cmp dword[r13 - 12], 0
        jne objtool_LBB18_38
        cmp qword[r13], 4
        jne objtool_LBB18_38
        test byte[r13 - 32], 3
        jne objtool_LBB18_38
        mov dword[shndx], ebx
        mov eax, ebx
        mov dword[rbp - 104], ebx
        mov dword[rbp - 96], ebx
        jmp objtool_LBB18_190
objtool_LBB18_155:
        cmp dword[rbp - 112], 1
        jne objtool_LBB18_157
        cmp ecx, 2
        jne objtool_LBB18_190
objtool_LBB18_157:
        mov r14, qword[r13 - 48]
        test r14b, 16
        je objtool_LBB18_160
        mov rsi, qword[r13]
        test rsi, rsi
        je objtool_LBB18_38
        mov rax, qword[r13 - 24]
        xor edx, edx
        div rsi
        test rdx, rdx
        jne objtool_LBB18_38
objtool_LBB18_160:
        cmp ecx, 17
        ja objtool_LBB18_171
        mov eax, 131464
        bt eax, ecx
        jb objtool_LBB18_190
        mov eax, 114688
        bt eax, ecx
        jae objtool_LBB18_165
        test byte[r13 - 24], 7
        jne objtool_LBB18_38
        test qword[r13], -9
        je objtool_LBB18_190
        jmp objtool_LBB18_38
objtool_LBB18_165:
        cmp ecx, 4
        jne objtool_LBB18_171
        mov eax, dword[r13 - 12]
        test eax, eax
        je objtool_LBB18_38
        cmp eax, r15d
        jae objtool_LBB18_38
        cmp qword[r13], 24
        jne objtool_LBB18_38
        mov rax, qword[r13 - 24]
        xor edx, edx
        push 24
        pop rcx
        div rcx
        test rdx, rdx
        jne objtool_LBB18_38
        test byte[r13 - 32], 7
        je objtool_LBB18_190
        jmp objtool_LBB18_38
objtool_LBB18_171:
        cmp ecx, 1
        je objtool_LBB18_190
        cmp ecx, 1879048193
        je objtool_LBB18_183
        cmp ecx, 1879002115
        je objtool_LBB18_187
        cmp ecx, 2
        jne objtool_LBB18_38
        cmp dword[rbp - 136], 0
        jne objtool_LBB18_38
        mov r14d, dword[r13 - 16]
        mov edi, r14d
        call strings
        test eax, eax
        je objtool_LBB18_38
        mov rax, qword[r13 - 24]
        test rax, rax
        je objtool_LBB18_38
        xor edx, edx
        push 24
        pop rcx
        div rcx
        test rdx, rdx
        jne objtool_LBB18_38
        cmp qword[r13], 24
        jne objtool_LBB18_38
        mov ecx, dword[r13 - 12]
        cmp rax, rcx
        jb objtool_LBB18_38
        test byte[r13 - 32], 7
        jne objtool_LBB18_38
        mov dword[symtab], ebx
        mov dword[symcount], eax
        mov dword[strtab], r14d
        mov eax, ebx
        mov dword[rbp - 88], ebx
        mov dword[rbp - 136], ebx
        jmp objtool_LBB18_190
objtool_LBB18_183:
        lea rsi, [objtool_L_str_170]
        call ends
        test eax, eax
        je objtool_LBB18_38
        cmp dword[r13 - 16], 0
        jne objtool_LBB18_38
        test r14b, 5
        jne objtool_LBB18_38
        cmp dword[r13 - 12], 0
        je objtool_LBB18_190
        jmp objtool_LBB18_38
objtool_LBB18_187:
        lea rsi, [objtool_L_str_171]
        call ends
        test eax, eax
        je objtool_LBB18_38
        cmp dword[r13 - 12], 0
        jne objtool_LBB18_38
        and r14d, 7
        or r14, qword[r13]
        jne objtool_LBB18_38
objtool_LBB18_190:
        inc rbx
        add r13, 64
        jmp objtool_LBB18_145
objtool_LBB18_191:
        mov r13d, r11d
        jmp objtool_LBB18_98
objtool_LBB18_192:
        mov dl, 1
        cmp byte[elf_rules], 0
        jne objtool_LBB18_221
        jmp objtool_LBB18_223
objtool_LBB18_193:
        cmp word[rbp - 56], 1
        jne objtool_LBB18_219
        cmp word[hdr+56], 0
        jne objtool_LBB18_38
        cmp qword[hdr+32], 0
        jne objtool_LBB18_38
        mov eax, dword[rbp - 88]
        mov qword[rbp - 56], rax
        cmp dword[rbp - 104], 0
        je objtool_LBB18_200
        cmp dword[rbp - 88], 0
        je objtool_LBB18_38
        mov eax, dword[rbp - 104]
        mov rdx, rax
        shl rdx, 6
        mov rcx, qword[rbp - 64]
        mov esi, dword[rbp - 88]
        cmp dword[rcx + rdx + 40], esi
        jne objtool_LBB18_38
        mov ecx, dword[symcount]
        mov rsi, rcx
        shl rsi, 2
        mov rdi, qword[rbp - 64]
        cmp qword[rdi + rdx + 32], rsi
        jne objtool_LBB18_38
        jmp objtool_LBB18_202
objtool_LBB18_200:
        cmp dword[rbp - 88], 0
        je objtool_LBB18_217
        mov ecx, dword[symcount]
        xor eax, eax
objtool_LBB18_202:
        mov rdx, qword[rbp - 72]
        mov rsi, qword[rbp - 56]
        mov rdx, qword[rdx + 8*rsi]
        mov esi, dword[strtab]
        shl rsi, 6
        mov rdi, qword[rbp - 64]
        add rsi, rdi
        add rsi, 32
        xor edi, edi
        xor r8d, r8d
objtool_LBB18_203:
        xor r12d, r12d
        cmp ecx, r8d
        je objtool_LBB18_218
        cmp dword[rbp - 104], 0
        je objtool_LBB18_206
        mov r9, qword[rbp - 72]
        mov r9, qword[r9 + 8*rax]
        mov r10d, edi
        mov r12d, dword[r9 + r10]
objtool_LBB18_206:
        mov r9d, r8d
        imul r9, r9, 24
        lea r10, [rdx + r9]
        mov r10d, dword[r10]
        cmp qword[rsi], r10
        jbe objtool_LBB18_38
        movzx r9d, word[rdx + r9 + 6]
        test r8d, r8d
        jne objtool_LBB18_209
        test r9w, r9w
        jne objtool_LBB18_38
objtool_LBB18_209:
        cmp r9d, 65535
        je objtool_LBB18_214
        test r12d, r12d
        jne objtool_LBB18_38
        lea r10d, [r9 + 13]
        cmp r10w, -3
        ja objtool_LBB18_216
        cmp r9w, -257
        ja objtool_LBB18_38
        cmp r15d, r9d
        ja objtool_LBB18_216
        jmp objtool_LBB18_38
objtool_LBB18_214:
        cmp r12d, 65280
        jb objtool_LBB18_38
        cmp r12d, r15d
        jae objtool_LBB18_38
objtool_LBB18_216:
        inc r8d
        add edi, 4
        jmp objtool_LBB18_203
objtool_LBB18_217:
        mov r12b, 1
objtool_LBB18_218:
        cmp dword[rbp - 112], 1
        jne objtool_LBB18_676
objtool_LBB18_219:
        cmp byte[elf_rules], 0
        je objtool_LBB18_222
        mov eax, dword[output_format]
        or eax, 2
        cmp eax, 3
        jne objtool_LBB18_222
objtool_LBB18_221:
        lea r14, [objtool_L_str_148]
        jmp objtool_LBB18_301
objtool_LBB18_222:
        xor edx, edx
objtool_LBB18_223:
        mov ecx, dword[dwo]
        test ecx, ecx
        je objtool_LBB18_227
        cmp dword[input_format], 1
        sete al
        or al, dl
        lea r14, [objtool_L_str_149]
        jne objtool_LBB18_301
        mov eax, dword[output_format]
        cmp eax, 1
        je objtool_LBB18_301
        cmp eax, 3
        je objtool_LBB18_301
objtool_LBB18_227:
        cmp byte[debug_only], 1
        jne objtool_LBB18_230
        lea r14, [objtool_L_str_150]
        test dl, dl
        jne objtool_LBB18_301
        mov eax, dword[output_format]
        or eax, 2
        cmp eax, 3
        je objtool_LBB18_301
        jmp objtool_LBB18_231
objtool_LBB18_230:
        test dl, dl
        jne objtool_LBB18_232
objtool_LBB18_231:
        mov eax, dword[sec_count]
        mov dword[original_count], eax
objtool_LBB18_232:
        mov dword[rbp - 56], edx
        mov dword[rbp - 48], ecx
        mov al, byte[only]
        mov byte[rbp - 96], al
        cmp al, 1
        jne objtool_LBB18_238
        mov r14d, dword[original_count]
        push 1
        pop r12
        push 1
        pop rbx
        lea r13, [objtool_L_str_151]
objtool_LBB18_234:
        cmp r12, r14
        jae objtool_LBB18_238
        mov rax, qword[rbp - 80]
        mov r15, qword[rax + 8*r12]
        xor edi, edi
        mov rsi, r15
        call find_rule
        test rax, rax
        je objtool_LBB18_237
        mov edi, ebx
        mov rsi, r15
        call find_rule
        test rax, rax
        jne objtool_LBB18_299
objtool_LBB18_237:
        inc r12
        jmp objtool_LBB18_234
objtool_LBB18_238:
        mov al, byte[editing]
        test al, al
        jne objtool_LBB18_244
        cmp dword[dumps], 0
        jne objtool_LBB18_244
objtool_LBB18_240:
        call dump_only
        test eax, eax
        je objtool_LBB18_274
        cmp dword[input_format], 1
        je objtool_LBB18_274
        mov eax, dword[input_size]
        mov dword[used], eax
objtool_LBB18_243:
        xor r14d, r14d
        jmp objtool_LBB18_301
objtool_LBB18_244:
        mov ecx, dword[output_format]
        cmp ecx, 3
        sete dl
        or dl, byte[rbp - 56]
        cmp ecx, 1
        sete cl
        lea r14, [objtool_L_str_152]
        test dl, dl
        jne objtool_LBB18_301
        and al, cl
        jne objtool_LBB18_301
        mov r9d, dword[rule_count]
        mov r14d, dword[sec_count]
        mov r15d, dword[original_count]
        mov r10, qword[updated]
        mov rax, qword[prior_size]
        mov qword[rbp - 160], rax
        xor r11d, r11d
        test r9d, r9d
        cmovle r9d, r11d
        lea rbx, [rules]
        mov qword[rbp - 128], r9
        mov qword[rbp - 152], r10
objtool_LBB18_247:
        cmp r11, r9
        je objtool_LBB18_240
        imul r12, r11, 48
        mov r13d, dword[r12 + rbx]
        cmp r13d, 12
        jl objtool_LBB18_271
        jne objtool_LBB18_252
        cmp r14d, 1048576
        je objtool_LBB18_316
        mov r13d, r14d
        lea eax, [r14 + 1]
        mov dword[sec_count], eax
        mov rcx, qword[r12 + rbx + 8]
        mov rdx, qword[rbp - 80]
        mov qword[rdx + 8*r13], rcx
        mov rcx, r13
        shl rcx, 6
        xor edx, edx
        cmp byte[r12 + rbx + 46], 0
        setne dl
        lea rdx, [rdx + 2*rdx + 1]
        mov rsi, 4294967296
        mov r8, qword[rbp - 64]
        mov qword[r8 + rcx], rsi
        xorps xmm0, xmm0
        movups dqword[r8 + rcx + 8], xmm0
        movups dqword[r8 + rcx + 24], xmm0
        and qword[r8 + rcx + 40], 0
        mov qword[r8 + rcx + 48], rdx
        and qword[r8 + rcx + 56], 0
        mov r14d, eax
        jmp objtool_LBB18_268
objtool_LBB18_252:
        mov qword[rbp - 88], r14
        mov qword[rbp - 104], r11
        mov qword[rbp - 112], r12
        lea r14, [r12 + rbx]
        add r14, 8
        xor r12d, r12d
        push 1
        pop rbx
objtool_LBB18_253:
        cmp rbx, r15
        jae objtool_LBB18_258
        mov rax, qword[rbp - 80]
        mov rdi, qword[rax + 8*rbx]
        mov rsi, qword[r14]
        call same
        test eax, eax
        je objtool_LBB18_257
        test r12d, r12d
        jne objtool_LBB18_300
        mov r12d, ebx
objtool_LBB18_257:
        inc rbx
        jmp objtool_LBB18_253
objtool_LBB18_258:
        test r12d, r12d
        je objtool_LBB18_334
        mov eax, r12d
        mov qword[rbp - 136], rax
        mov rdi, rax
        shl rdi, 6
        mov rax, qword[rbp - 64]
        mov eax, dword[rax + rdi + 4]
        cmp eax, 1
        je objtool_LBB18_262
        cmp eax, 1879048193
        je objtool_LBB18_262
        cmp eax, 7
        jne objtool_LBB18_406
objtool_LBB18_262:
        cmp r13d, 14
        lea rbx, [rules]
        mov r12, qword[rbp - 112]
        jne objtool_LBB18_266
        mov r10, qword[rbp - 152]
        mov rsi, qword[rbp - 136]
        cmp byte[r10 + rsi], 0
        mov rax, qword[rbp - 160]
        lea rax, [rax + 8*rsi]
        mov rdx, qword[rbp - 64]
        lea rcx, [rdx + rdi + 32]
        cmovne rcx, rax
        mov eax, dword[rcx]
        mov dword[r12 + rbx + 40], eax
        test eax, eax
        mov r9, qword[rbp - 128]
        mov r11, qword[rbp - 104]
        je objtool_LBB18_338
        cmp byte[r10 + rsi], 0
        je objtool_LBB18_272
        mov rax, qword[rdx + rdi + 24]
        add rax, qword[rbp - 144]
        jmp objtool_LBB18_273
objtool_LBB18_266:
        mov qword[rbp - 216], rdi
        mov rdi, qword[r14]
        call selected
        test eax, eax
        mov r8, qword[rbp - 64]
        mov r13, qword[rbp - 136]
        je objtool_LBB18_337
        mov r10, qword[rbp - 152]
        mov byte[r10 + r13], 1
        mov rax, qword[rbp - 216]
        mov rax, qword[r8 + rax + 32]
        mov rcx, qword[rbp - 160]
        mov qword[rcx + 8*r13], rax
        mov r9, qword[rbp - 128]
        mov r11, qword[rbp - 104]
        mov r14, qword[rbp - 88]
objtool_LBB18_268:
        mov rsi, r13
        shl rsi, 6
        mov rdi, qword[r8 + rsi + 56]
        mov ecx, dword[r12 + rbx + 40]
        test rdi, rdi
        je objtool_LBB18_270
        mov rax, rcx
        xor edx, edx
        div rdi
        test rdx, rdx
        jne objtool_LBB18_317
objtool_LBB18_270:
        mov qword[r8 + rsi + 32], rcx
        mov rax, qword[r12 + rbx + 32]
        mov rcx, qword[rbp - 72]
        mov qword[rcx + 8*r13], rax
objtool_LBB18_271:
        inc r11
        jmp objtool_LBB18_247
objtool_LBB18_272:
        mov rax, qword[rbp - 72]
        mov rax, qword[rax + 8*rsi]
objtool_LBB18_273:
        mov r14, qword[rbp - 88]
        mov qword[r12 + rbx + 32], rax
        jmp objtool_LBB18_271
objtool_LBB18_274:
        mov eax, dword[output_format]
        cmp eax, 1
        jne objtool_LBB18_302
        cmp byte[padding], 1
        push -1
        pop r9
        mov eax, dword[rbp - 56]
        jne objtool_LBB18_357
        xor al, 1
        je objtool_LBB18_357
        cmp word[hdr+16], 1
        je objtool_LBB18_357
        movzx eax, word[hdr+56]
        test eax, eax
        je objtool_LBB18_357
        cmp eax, 65535
        jne objtool_LBB18_281
        mov rax, qword[sections]
        mov eax, dword[rax + 44]
objtool_LBB18_281:
        lea r14, [objtool_L_str_153]
        test eax, eax
        je objtool_LBB18_301
        mov rcx, qword[hdr+32]
        cmp rcx, 64
        jb objtool_LBB18_301
        cmp word[hdr+54], 56
        jne objtool_LBB18_301
        mov edx, dword[input_size]
        mov qword[rbp - 56], rdx
        sub rdx, rcx
        jb objtool_LBB18_301
        mov r15d, eax
        imul rax, r15, 56
        cmp rdx, rax
        jb objtool_LBB18_301
        mov r12, qword[new_symbols]
        mov dword[rbp - 48], 0
        mov rbx, qword[source_bytes]
        xor r13d, r13d
objtool_LBB18_287:
        sub r15, 1
        jb objtool_LBB18_339
        mov rsi, qword[hdr+32]
        add rsi, rbx
        lea rdi, [rbp - 320]
        push 56
        pop rdx
        call memcpy
        cmp dword[rbp - 320], 1
        jne objtool_LBB18_298
        mov rsi, qword[rbp - 288]
        mov rcx, qword[rbp - 280]
        cmp rsi, rcx
        ja objtool_LBB18_301
        mov rax, qword[rbp - 56]
        sub rax, qword[rbp - 312]
        jb objtool_LBB18_301
        cmp rax, rsi
        jb objtool_LBB18_301
        mov rdx, qword[rbp - 304]
        mov rax, rdx
        add rax, rcx
        jb objtool_LBB18_301
        mov rax, qword[rbp - 296]
        add rsi, rax
        jb objtool_LBB18_301
        test rcx, rcx
        je objtool_LBB18_298
        test r13d, r13d
        je objtool_LBB18_297
        lea ecx, [r13 - 1]
        imul rcx, rcx, 56
        mov rsi, qword[r12 + rcx + 40]
        add rsi, qword[r12 + rcx + 16]
        cmp rdx, rsi
        jb objtool_LBB18_301
objtool_LBB18_297:
        mov ecx, r13d
        inc r13d
        imul rcx, rcx, 56
        mov rdx, qword[rbp - 272]
        mov qword[r12 + rcx + 48], rdx
        movups xmm0, dqword[rbp - 320]
        movups xmm1, dqword[rbp - 304]
        movups xmm2, dqword[rbp - 288]
        movups dqword[r12 + rcx + 32], xmm2
        movups dqword[r12 + rcx + 16], xmm1
        movups dqword[r12 + rcx], xmm0
        test rax, rax
        mov eax, dword[rbp - 48]
        push 1
        pop rcx
        cmovne eax, ecx
        mov dword[rbp - 48], eax
objtool_LBB18_298:
        add rbx, 56
        jmp objtool_LBB18_287
objtool_LBB18_299:
        mov r14, r13
        jmp objtool_LBB18_301
objtool_LBB18_300:
        lea r14, [objtool_L_str_177]
objtool_LBB18_301:
        mov rax, r14
        add rsp, 280
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
objtool_LBB18_302:
        cmp byte[rbp - 56], 0
        je objtool_LBB18_305
        cmp eax, 2
        jne objtool_LBB18_307
        lea r14, [objtool_L_str_155]
        jmp objtool_LBB18_301
objtool_LBB18_305:
        cmp eax, 3
        jne objtool_LBB18_311
        lea r14, [objtool_L_str_157]
        jmp objtool_LBB18_301
objtool_LBB18_307:
        cmp word[hdr+16], 1
        lea r14, [objtool_L_str_156]
        jne objtool_LBB18_301
        cmp word[hdr+18], -31132
        jne objtool_LBB18_301
        mov esi, dword[coff_width]
        mov rcx, qword[source_bytes]
        cmp esi, 20
        jne objtool_LBB18_318
        push 48
        jmp objtool_LBB18_320
objtool_LBB18_311:
        mov r12d, dword[add_count]
        push 4
        pop rdi
        mov r13, 77309411328
        test r12d, r12d
        je objtool_LBB18_315
        lea r14, [objtool_L_str_158]
        mov r8d, dword[rbp - 48]
        cmp r8d, 2
        je objtool_LBB18_301
        mov ecx, dword[symtab]
        test ecx, ecx
        je objtool_LBB18_335
        mov edx, dword[sec_count]
        jmp objtool_LBB18_416
objtool_LBB18_315:
        mov rdx, r12
        mov eax, dword[symcount]
        mov r8d, dword[rbp - 48]
        jmp objtool_LBB18_421
objtool_LBB18_316:
        lea r14, [objtool_L_str_182]
        jmp objtool_LBB18_301
objtool_LBB18_317:
        lea r14, [objtool_L_str_183]
        jmp objtool_LBB18_301
objtool_LBB18_318:
        cmp word[rcx + 16], 0
        jne objtool_LBB18_301
        push 8
objtool_LBB18_320:
        pop r8
        mov edi, dword[rcx + r8 + 4]
        mov eax, 67108864
        xor edx, edx
        div esi
        cmp edi, eax
        ja objtool_LBB18_301
        mov edx, dword[coff_header]
        mov r15d, dword[original_count]
        mov eax, dword[rcx + r8]
        test rax, rax
        jne objtool_LBB18_324
        test edi, edi
        jne objtool_LBB18_301
objtool_LBB18_324:
        mov qword[rbp - 48], rdx
        mov qword[rbp - 80], r8
        mov r8, rcx
        mov ecx, dword[input_size]
        cmp ecx, eax
        jb objtool_LBB18_301
        mov qword[rbp - 96], rdi
        mov edx, edi
        mov rdi, rsi
        mov qword[rbp - 72], rsi
        imul edx, esi
        mov rsi, rcx
        sub rsi, rax
        cmp rsi, rdx
        jb objtool_LBB18_675
        imul edi, r15d, 40
        mov r9, qword[rbp - 48]
        add edi, r9d
        add edi, -40
        mov dword[rbp - 64], edi
        add r8, rax
        mov qword[rbp - 112], r8
        lea rdi, [r8 + rdx]
        mov qword[rbp - 144], rdi
        test rax, rax
        je objtool_LBB18_554
        cmp eax, dword[rbp - 64]
        jb objtool_LBB18_675
        lea edi, [rdx + 4]
        cmp rsi, rdi
        jb objtool_LBB18_675
        mov rsi, qword[rbp - 144]
        mov esi, dword[rsi]
        mov qword[rbp - 104], rsi
        cmp rsi, 4
        jb objtool_LBB18_675
        add eax, edx
        cmp ecx, eax
        jb objtool_LBB18_675
        sub rcx, rax
        cmp rcx, qword[rbp - 104]
        jb objtool_LBB18_675
        cmp dword[rbp - 104], 4
        jne objtool_LBB18_674
        push 4
        pop rax
        jmp objtool_LBB18_555
objtool_LBB18_334:
        lea r14, [objtool_L_str_178]
        jmp objtool_LBB18_301
objtool_LBB18_335:
        mov rbx, qword[names]
        mov r14d, dword[shstrings]
        mov rdi, qword[rbx + 8*r14]
        lea r15, [objtool_L_str_163]
        mov rsi, r15
        call same
        mov ecx, dword[sec_count]
        cmp eax, 1
        mov edx, 1048575
        sbb edx, 0
        cmp ecx, edx
        jbe objtool_LBB18_407
        lea r14, [objtool_L_str_158]
        jmp objtool_LBB18_301
objtool_LBB18_337:
        lea r14, [objtool_L_str_181]
        jmp objtool_LBB18_301
objtool_LBB18_338:
        lea r14, [objtool_L_str_180]
        jmp objtool_LBB18_301
objtool_LBB18_339:
        test r13d, r13d
        push -1
        pop r9
        je objtool_LBB18_357
        mov r15d, dword[original_count]
        mov r11, qword[sections]
        cmp dword[rbp - 48], 0
        setne al
        cmp r13d, 1
        sete cl
        or cl, al
        mov byte[rbp - 48], cl
        push 1
        pop rdi
objtool_LBB18_341:
        cmp rdi, r15
        jae objtool_LBB18_357
        mov r14, rdi
        shl r14, 6
        test byte[r11 + r14 + 8], 2
        je objtool_LBB18_356
        mov qword[rbp - 56], rdi
        mov rbx, r13
        mov r13, r11
        call raw_part
        mov r11, r13
        mov r13, rbx
        mov rdi, qword[rbp - 56]
        push -1
        pop r9
        test eax, eax
        je objtool_LBB18_356
        lea rax, [r11 + r14]
        add rax, 16
        xor ecx, ecx
        mov edx, r13d
objtool_LBB18_345:
        cmp ecx, edx
        jae objtool_LBB18_349
        lea esi, [rdx + rcx]
        shr esi, 1
        imul r8, rsi, 56
        mov r8, qword[r12 + r8 + 16]
        cmp r8, qword[rax]
        ja objtool_LBB18_348
        inc esi
        mov ecx, esi
        jmp objtool_LBB18_345
objtool_LBB18_348:
        mov edx, esi
        jmp objtool_LBB18_345
objtool_LBB18_349:
        test ecx, ecx
        je objtool_LBB18_409
        mov ecx, ecx
        imul rcx, rcx, 56
        mov rsi, qword[r11 + r14 + 24]
        mov rbx, qword[r12 + rcx - 48]
        mov rdx, rsi
        sub rdx, rbx
        jb objtool_LBB18_409
        add rcx, r12
        mov r8, qword[r11 + r14 + 32]
        add rsi, r8
        add rbx, qword[rcx - 24]
        cmp rsi, rbx
        ja objtool_LBB18_409
        mov rsi, qword[rcx - 16]
        sub rsi, r8
        jb objtool_LBB18_409
        mov r8, qword[rax]
        sub r8, qword[rcx - 40]
        cmp r8, rsi
        ja objtool_LBB18_409
        cmp byte[rbp - 48], 0
        je objtool_LBB18_356
        add rdx, qword[rcx - 32]
        mov qword[rax], rdx
objtool_LBB18_356:
        inc rdi
        jmp objtool_LBB18_341
objtool_LBB18_357:
        mov eax, dword[stride]
        cmp eax, 1
        adc eax, 0
        mov qword[rbp - 48], rax
        xor eax, eax
        cmp word[hdr+16], 1
        mov rcx, qword[new_symbols]
        mov qword[rbp - 80], rcx
        setne al
        mov dword[rbp - 56], eax
        xor r12d, r12d
        push 1
        pop rbx
        mov r15d, dword[original_count]
        xor r14d, r14d
objtool_LBB18_358:
        mov eax, r15d
        cmp rbx, rax
        jae objtool_LBB18_367
        mov r13, r9
        mov edi, ebx
        call raw_part
        test eax, eax
        je objtool_LBB18_362
        mov rax, qword[sections]
        cmp byte[padding], 0
        je objtool_LBB18_363
        mov rcx, qword[rax + r12 + 80]
        mov rdi, qword[rax + r12 + 96]
        test rcx, rcx
        mov eax, dword[rbp - 56]
        push 1
        pop rdx
        cmovne eax, edx
        mov dword[rbp - 56], eax
        add rcx, rdi
        lea r14, [objtool_L_str_154]
        jae objtool_LBB18_364
        jmp objtool_LBB18_301
objtool_LBB18_362:
        mov r9, r13
        jmp objtool_LBB18_366
objtool_LBB18_363:
        mov rdi, qword[rax + r12 + 96]
        lea r14, [objtool_L_str_154]
objtool_LBB18_364:
        call byte_size
        cmp eax, 67108864
        ja objtool_LBB18_301
        mov ecx, eax
        mov r15d, dword[original_count]
        mov rax, qword[sections]
        mov rax, qword[rax + r12 + 80]
        xor edx, edx
        div qword[rbp - 48]
        mov r9, r13
        cmp rax, r13
        cmovae rax, r13
        test ecx, ecx
        cmovne r9, rax
        push 1
        pop r14
objtool_LBB18_366:
        inc rbx
        add r12, 64
        jmp objtool_LBB18_358
objtool_LBB18_367:
        test r14d, r14d
        lea r14, [objtool_L_str_154]
        je objtool_LBB18_396
objtool_LBB18_368:
        xor eax, eax
        cmp dword[rbp - 56], 0
        cmove r9, rax
        push 1
        pop rbx
        mov qword[rbp - 96], r9
objtool_LBB18_369:
        mov eax, r15d
        cmp rbx, rax
        jae objtool_LBB18_400
        mov r15, qword[sections]
        mov edi, ebx
        call raw_part
        test eax, eax
        je objtool_LBB18_394
        mov r12, rbx
        shl r12, 6
        mov edi, dword[r15 + r12 + 32]
        call byte_size
        test eax, eax
        je objtool_LBB18_394
        mov ecx, eax
        mov rax, qword[r15 + r12 + 16]
        xor edx, edx
        div qword[rbp - 48]
        mov rdx, r15
        cmp dword[rbp - 56], 0
        je objtool_LBB18_374
        mov r15, rax
        mov r11, rdx
        sub r15, qword[rbp - 96]
        mov r9, qword[rbp - 80]
        jmp objtool_LBB18_376
objtool_LBB18_374:
        mov r15, qword[rdx + r12 + 48]
        cmp r15, 67108864
        mov r9, qword[rbp - 80]
        ja objtool_LBB18_301
        mov r11, rdx
        cmp r15, 1
        adc r15, 0
        mov eax, dword[used]
        add rax, r15
        dec rax
        neg r15
        and r15, rax
objtool_LBB18_376:
        cmp r15, 67108864
        ja objtool_LBB18_301
        mov ecx, ecx
        mov eax, 67108864
        sub rax, r15
        cmp rax, rcx
        jb objtool_LBB18_301
        mov r13, rcx
        cmp dword[stride], 0
        setne cl
        mov eax, dword[used]
        cmp dword[rbp - 56], 0
        je objtool_LBB18_388
        or cl, byte[padding]
        test cl, 1
        je objtool_LBB18_388
        lea ecx, [rax + 7]
        shr ecx, 3
        lea rdx, [r15 + r13]
        add rdx, 7
        shr rdx, 3
        sub edx, ecx
        jbe objtool_LBB18_384
        add rcx, r9
        xor esi, esi
objtool_LBB18_382:
        cmp rdx, rsi
        je objtool_LBB18_384
        mov byte[rcx + rsi], 0
        inc rsi
        jmp objtool_LBB18_382
objtool_LBB18_384:
        lea rdx, [r15 + r13]
        mov esi, r15d
objtool_LBB18_385:
        mov ecx, esi
        cmp rdx, rcx
        jbe objtool_LBB18_388
        mov ecx, esi
        and cl, 7
        push 1
        pop rdi
        shl edi, cl
        mov ecx, esi
        shr ecx, 3
        movzx r8d, byte[r9 + rcx]
        mov r10, r9
        mov r9d, esi
        and r9d, 7
        bt r8d, r9d
        jb objtool_LBB18_395
        or dil, r8b
        mov byte[r10 + rcx], dil
        inc esi
        mov r9, r10
        jmp objtool_LBB18_385
objtool_LBB18_388:
        mov rdi, qword[result_bytes]
        cmp r15, rax
        jbe objtool_LBB18_392
        mov cl, byte[gap_byte]
objtool_LBB18_390:
        cmp r15, rax
        je objtool_LBB18_392
        mov byte[rdi + rax], cl
        inc rax
        jmp objtool_LBB18_390
objtool_LBB18_392:
        lea rax, [r11 + r12]
        add rax, 32
        add rdi, r15
        mov rcx, qword[payload]
        mov rsi, qword[rcx + 8*rbx]
        mov edx, dword[rax]
        call copy_bytes
        add r13, r15
        mov eax, dword[used]
        cmp r13, rax
        jbe objtool_LBB18_394
        mov dword[used], r13d
objtool_LBB18_394:
        inc rbx
        mov r15d, dword[original_count]
        mov r9, qword[rbp - 96]
        jmp objtool_LBB18_369
objtool_LBB18_395:
        lea rax, [objtool_L_str_187]
        mov qword[transform_error], rax
        jmp objtool_LBB18_301
objtool_LBB18_396:
        cmp byte[padding], 1
        jne objtool_LBB18_301
        cmp dword[input_format], 1
        jne objtool_LBB18_301
        cmp dword[input_size], 0
        jne objtool_LBB18_301
        lea rdi, [objtool_L_str_161]
        mov rbx, r9
        call selected
        mov r9, rbx
        test eax, eax
        jne objtool_LBB18_368
        jmp objtool_LBB18_301
objtool_LBB18_400:
        mov rax, qword[pad_to]
        sub rax, r9
        jbe objtool_LBB18_243
        mov ecx, dword[used]
        cmp rax, rcx
        jbe objtool_LBB18_243
        cmp rax, 67108865
        jae objtool_LBB18_410
        mov rdx, qword[result_bytes]
        mov sil, byte[gap_byte]
objtool_LBB18_404:
        cmp rax, rcx
        je objtool_LBB18_411
        mov byte[rdx + rcx], sil
        inc rcx
        jmp objtool_LBB18_404
objtool_LBB18_406:
        lea r14, [objtool_L_str_179]
        jmp objtool_LBB18_301
objtool_LBB18_407:
        lea esi, [rcx + 1]
        mov dword[sec_count], esi
        mov dword[symtab], ecx
        test eax, eax
        je objtool_LBB18_412
        mov edx, esi
        mov esi, r14d
        jmp objtool_LBB18_413
objtool_LBB18_409:
        lea r14, [objtool_L_str_153]
        jmp objtool_LBB18_301
objtool_LBB18_410:
        lea rax, [objtool_L_str_188]
        mov qword[transform_error], rax
        lea r14, [objtool_L_str_154]
        jmp objtool_LBB18_301
objtool_LBB18_411:
        mov dword[used], eax
        jmp objtool_LBB18_243
objtool_LBB18_412:
        lea edx, [rcx + 2]
        mov dword[sec_count], edx
objtool_LBB18_413:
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
        lea r8, [objtool_L_str_162]
        mov qword[rbx + 8*rcx], r8
        mov r8, qword[payload]
        lea r9, [prepare_additions.zero]
        mov qword[r8 + 8*rcx], r9
        test eax, eax
        jne objtool_LBB18_415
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
        lea rsi, [objtool_L_str_165]
        mov qword[r8 + 8*rax], rsi
objtool_LBB18_415:
        lea r14, [objtool_L_str_158]
        push 4
        pop rdi
        mov r8d, dword[rbp - 48]
objtool_LBB18_416:
        cmp dword[shndx], 0
        jne objtool_LBB18_420
        cmp edx, 65281
        jb objtool_LBB18_420
        cmp edx, 1048576
        je objtool_LBB18_301
        lea eax, [rdx + 1]
        mov dword[sec_count], eax
        mov dword[shndx], edx
        mov rax, qword[names]
        mov edx, edx
        lea rsi, [objtool_L_str_193]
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
objtool_LBB18_420:
        mov eax, dword[symcount]
        mov rdx, r12
        lea ecx, [rax + r12]
        cmp ecx, 2796202
        ja objtool_LBB18_301
objtool_LBB18_421:
        mov r14, qword[required]
        mov eax, eax
        xor ecx, ecx
objtool_LBB18_422:
        cmp rax, rcx
        je objtool_LBB18_424
        mov byte[r14 + rcx], 0
        inc rcx
        jmp objtool_LBB18_422
objtool_LBB18_424:
        mov esi, dword[sec_count]
        mov r12d, dword[shndx]
        mov rdi, qword[sections]
        mov cl, byte[all]
        mov r9d, dword[shstrings]
        mov eax, dword[symtab]
        mov qword[rbp - 112], rax
        mov r10d, dword[strtab]
        mov eax, dword[original_count]
        mov qword[rbp - 144], rax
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
        mov qword[rbp - 64], rdi
        lea rbx, [rdi + 68]
        xor esi, esi
        push 1
        pop r15
        push 1
        pop rdi
        mov rax, rcx
        mov qword[rbp - 80], rcx
objtool_LBB18_425:
        cmp r15, rcx
        jae objtool_LBB18_439
        cmp r12, r15
        je objtool_LBB18_438
        mov eax, dword[rbx]
        cmp eax, 4
        je objtool_LBB18_438
        cmp eax, 17
        je objtool_LBB18_438
        cmp eax, 1879002115
        sete al
        test byte[rbp - 56], al
        jne objtool_LBB18_438
        cmp r9, r15
        jne objtool_LBB18_432
        mov dword[r13 + 4*r9], 1
        jmp objtool_LBB18_438
objtool_LBB18_432:
        cmp qword[rbp - 112], r15
        je objtool_LBB18_437
        cmp r10, r15
        je objtool_LBB18_437
        cmp r15, qword[rbp - 144]
        jae objtool_LBB18_436
        mov rax, qword[rbp - 72]
        mov rdi, qword[rax + 8*r15]
        mov qword[rbp - 104], r9
        mov qword[rbp - 88], r10
        mov dword[rbp - 136], edx
        mov dword[rbp - 128], esi
        call selected
        push 1
        pop rdi
        mov esi, dword[rbp - 128]
        mov edx, dword[rbp - 136]
        mov r10, qword[rbp - 88]
        mov r9, qword[rbp - 104]
        mov rcx, qword[rbp - 80]
        test eax, eax
        je objtool_LBB18_438
objtool_LBB18_436:
        mov dword[r13 + 4*r15], 1
        mov esi, edi
        jmp objtool_LBB18_438
objtool_LBB18_437:
        mov dword[r13 + 4*r15], edx
objtool_LBB18_438:
        inc r15
        add rbx, 64
        jmp objtool_LBB18_425
objtool_LBB18_439:
        test esi, esi
        sete al
        test byte[rbp - 96], al
        je objtool_LBB18_441
objtool_LBB18_440:
        mov rax, qword[add_error]
        test rax, rax
        lea r14, [objtool_L_str_159]
        cmovne r14, rax
        jmp objtool_LBB18_301
objtool_LBB18_441:
        mov rax, qword[rbp - 64]
        lea rbx, [rax + 68]
        push 1
        pop r15
        push 1
        pop r12
        mov rdx, qword[rbp - 80]
objtool_LBB18_442:
        cmp r15, rdx
        jae objtool_LBB18_448
        cmp dword[rbp - 48], 2
        sete al
        cmp dword[rbx], 4
        setne cl
        or al, byte[rbp - 56]
        or al, cl
        test al, 1
        jne objtool_LBB18_447
        mov eax, dword[rbx + 40]
        cmp dword[r13 + 4*rax], 0
        je objtool_LBB18_447
        mov rax, qword[rbp - 72]
        mov rsi, qword[rax + 8*r15]
        mov edi, r12d
        call find_rule
        mov rdx, qword[rbp - 80]
        test rax, rax
        jne objtool_LBB18_447
        mov dword[r13 + 4*r15], 1
objtool_LBB18_447:
        inc r15
        add rbx, 64
        jmp objtool_LBB18_442
objtool_LBB18_448:
        cmp dword[rbp - 48], 2
        jne objtool_LBB18_513
objtool_LBB18_449:
        push 1
        pop rax
        push 1
        pop rbx
        mov rdx, qword[rbp - 80]
objtool_LBB18_450:
        cmp rax, rdx
        jae objtool_LBB18_454
        cmp dword[r13 + 4*rax], 0
        je objtool_LBB18_453
        mov dword[r13 + 4*rax], ebx
        inc ebx
objtool_LBB18_453:
        inc rax
        jmp objtool_LBB18_450
objtool_LBB18_454:
        push 1
        pop r9
        mov qword[rbp - 152], rbx
objtool_LBB18_455:
        mov eax, edx
        cmp r9, rax
        jae objtool_LBB18_530
        mov r15, qword[new_index]
        mov ecx, dword[r15 + 4*r9]
        test rcx, rcx
        je objtool_LBB18_512
        mov qword[rbp - 80], rdx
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
        mov qword[rbp - 48], rcx
        mov qword[rbp - 56], rsi
        mov ecx, dword[rsi + rcx + 40]
        test rcx, rcx
        je objtool_LBB18_459
        mov rsi, qword[rbp - 48]
        mov rdi, qword[rbp - 56]
        add rsi, rdi
        add rsi, 40
        mov ecx, dword[r15 + 4*rcx]
        mov dword[rsi], ecx
        test ecx, ecx
        je objtool_LBB18_440
objtool_LBB18_459:
        mov rsi, qword[rbp - 48]
        mov rcx, qword[rbp - 56]
        mov ecx, dword[rcx + rsi + 4]
        cmp ecx, 4
        mov qword[rbp - 96], r9
        je objtool_LBB18_466
        cmp ecx, 17
        jne objtool_LBB18_477
        mov rcx, qword[rbp - 48]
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
objtool_LBB18_462:
        mov edi, edi
        cmp qword[rax], rdi
        jbe objtool_LBB18_477
        mov r8, qword[rdx + 8*r9]
        mov r8d, dword[r8 + rdi]
        cmp dword[r15 + 4*r8], 0
        je objtool_LBB18_465
        add rsi, 4
        mov qword[rcx], rsi
objtool_LBB18_465:
        add edi, 4
        jmp objtool_LBB18_462
objtool_LBB18_466:
        mov ecx, dword[reverse_group]
        or ecx, dword[stride]
        je objtool_LBB18_468
        mov rcx, qword[rbp - 56]
        cmp qword[rcx + rsi + 32], 0
        jne objtool_LBB18_575
objtool_LBB18_468:
        mov rcx, qword[rbp - 56]
        lea rdx, [rcx + rsi]
        add rdx, 32
        mov esi, dword[rdx + 12]
        mov rcx, rsi
        shl rcx, 6
        mov rax, qword[rax + rcx + 32]
        mov qword[rbp - 144], rax
        mov eax, dword[r15 + 4*rsi]
        mov qword[rbp - 64], rdx
        mov dword[rdx + 12], eax
        mov rax, qword[payload]
        mov r8, qword[rax + 8*r9]
        mov eax, dword[symcount]
        mov qword[rbp - 72], rax
        mov rax, qword[updated]
        mov qword[rbp - 112], rax
        mov rax, qword[prior_size]
        mov qword[rbp - 88], rax
        xor r14d, r14d
        mov rax, qword[required]
        mov qword[rbp - 104], rax
        mov qword[rbp - 136], rsi
        mov qword[rbp - 128], r8
objtool_LBB18_469:
        mov r14d, r14d
        mov rax, qword[rbp - 64]
        mov rax, qword[rax]
        xor edx, edx
        push 24
        pop rcx
        div rcx
        cmp rax, r14
        jbe objtool_LBB18_477
        imul rax, r14, 24
        mov rdi, qword[r8 + rax + 8]
        mov r12, rdi
        shr r12, 32
        cmp r12, qword[rbp - 72]
        jae objtool_LBB18_440
        mov rax, qword[r8 + rax]
        mov rbx, qword[rbp - 144]
        sub rbx, rax
        jbe objtool_LBB18_440
        mov rcx, qword[rbp - 112]
        cmp byte[rcx + rsi], 0
        je objtool_LBB18_476
        mov rcx, qword[rbp - 88]
        mov r13, qword[rcx + 8*rsi]
        sub r13, rax
        jbe objtool_LBB18_440
        call reloc_width
        mov r8, qword[rbp - 128]
        mov rsi, qword[rbp - 136]
        mov r9, qword[rbp - 96]
        mov eax, eax
        cmp rbx, rax
        jb objtool_LBB18_440
        cmp r13, rax
        jb objtool_LBB18_440
objtool_LBB18_476:
        mov rax, qword[rbp - 104]
        mov byte[rax + r12], 1
        inc r14d
        jmp objtool_LBB18_469
objtool_LBB18_477:
        mov r12, r15
        mov eax, dword[original_count]
        mov rcx, qword[names]
        mov qword[rbp - 144], rcx
        mov r13, qword[rcx + 8*r9]
        mov qword[rbp - 72], rax
        cmp r9, rax
        jae objtool_LBB18_479
        push 2
        pop rdi
        mov rsi, r13
        call find_rule
        mov r14, rax
        jmp objtool_LBB18_480
objtool_LBB18_479:
        xor r14d, r14d
objtool_LBB18_480:
        mov rbx, qword[rbp - 152]
        mov r15, qword[rbp - 48]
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
        mov rdx, qword[rbp - 80]
        mov r9, qword[rbp - 96]
        mov rdi, r12
        je objtool_LBB18_492
        mov rcx, qword[rbp - 64]
        mov ecx, dword[rcx]
        cmp ecx, 1
        je objtool_LBB18_483
        cmp ecx, 8
        jne objtool_LBB18_488
objtool_LBB18_483:
        test r14, r14
        je objtool_LBB18_486
        mov ecx, dword[r14 + 24]
        mov rdx, qword[r14 + 16]
        mov rsi, qword[rbp - 144]
        mov qword[rsi + 8*r9], rdx
        mov rdx, qword[rbp - 80]
        test ecx, ecx
        js objtool_LBB18_486
        mov rsi, qword[rbp - 56]
        mov qword[rsi + r15 + 8], rcx
objtool_LBB18_486:
        test rax, rax
        je objtool_LBB18_492
        movsxd rcx, dword[rax + 24]
        mov rsi, qword[rbp - 56]
        mov qword[rsi + r15 + 8], rcx
        jmp objtool_LBB18_492
objtool_LBB18_488:
        cmp ecx, 17
        jne objtool_LBB18_440
        test rax, rax
        jne objtool_LBB18_440
        cmp dword[r14 + 24], 0
        jns objtool_LBB18_440
        mov rcx, qword[r14 + 16]
        mov rdx, qword[rbp - 144]
        mov qword[rdx + 8*r9], rcx
        mov rbx, qword[rbp - 152]
        mov rdx, qword[rbp - 80]
        mov r15, qword[rbp - 48]
objtool_LBB18_492:
        mov rcx, qword[group_of]
        mov ecx, dword[rcx + 4*r9]
        test rcx, rcx
        je objtool_LBB18_494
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
        mov rdx, qword[rbp - 80]
objtool_LBB18_494:
        cmp byte[debug_only], 1
        jne objtool_LBB18_501
        test rax, rax
        jne objtool_LBB18_501
        mov rax, qword[rbp - 56]
        test byte[rax + r15 + 8], 2
        je objtool_LBB18_501
        mov rax, qword[rbp - 64]
        mov eax, dword[rax]
        cmp eax, 16
        ja objtool_LBB18_499
        mov ecx, 114690
        bt ecx, eax
        jb objtool_LBB18_500
objtool_LBB18_499:
        cmp eax, 1879048193
        jne objtool_LBB18_501
objtool_LBB18_500:
        mov rax, qword[rbp - 64]
        mov dword[rax], 8
objtool_LBB18_501:
        cmp dword[reverse_group], 0
        jne objtool_LBB18_504
        cmp dword[stride], 0
        jne objtool_LBB18_504
        test byte[padding], 1
        je objtool_LBB18_512
objtool_LBB18_504:
        cmp r9, qword[rbp - 72]
        jae objtool_LBB18_512
        mov rax, qword[rbp - 64]
        cmp dword[rax], 1
        jne objtool_LBB18_512
        mov rbx, qword[rbp - 56]
        mov edi, dword[rbx + r15 + 32]
        call byte_size
        mov r9, qword[rbp - 96]
        mov ecx, eax
        mov rax, qword[pad_to]
        cmp rax, rcx
        cmova rcx, rax
        mov qword[rbx + r15 + 32], rcx
        cmp rcx, 67108864
        ja objtool_LBB18_440
        mov edi, dword[sec_count]
        mov rax, qword[rbp - 48]
        mov rdx, qword[rbp - 56]
        mov rsi, qword[rdx + rax + 56]
        test rsi, rsi
        je objtool_LBB18_509
        mov rax, rcx
        xor edx, edx
        div rsi
        test rdx, rdx
        jne objtool_LBB18_440
objtool_LBB18_509:
        cmp dword[input_format], 1
        jne objtool_LBB18_511
        mov qword[resource_sym+80], rcx
        mov qword[resource_sym+56], rcx
objtool_LBB18_511:
        mov rbx, qword[rbp - 152]
        mov rdx, rdi
objtool_LBB18_512:
        inc r9
        jmp objtool_LBB18_455
objtool_LBB18_513:
        mov rcx, qword[payload]
        mov rax, qword[rbp - 112]
        mov qword[rbp - 48], rcx
        mov rax, qword[rcx + 8*rax]
        mov qword[rbp - 96], rax
        push 1
        pop r12
objtool_LBB18_514:
        cmp r12, qword[rbp - 144]
        jae objtool_LBB18_449
        mov r15, r12
        shl r15, 6
        mov rax, qword[rbp - 64]
        cmp dword[rax + r15 + 4], 17
        jne objtool_LBB18_523
        mov rax, qword[rbp - 72]
        mov rdi, qword[rax + 8*r12]
        call selected
        test eax, eax
        je objtool_LBB18_523
        mov rax, qword[rbp - 64]
        mov ebx, dword[rax + r15 + 44]
        mov rdi, qword[rbp - 96]
        mov esi, ebx
        call symbol_section
        mov ecx, eax
        cmp r12, rcx
        je objtool_LBB18_521
        test eax, eax
        je objtool_LBB18_521
        cmp eax, dword[rbp - 80]
        jae objtool_LBB18_521
        cmp dword[r13 + 4*rcx], 0
        je objtool_LBB18_523
objtool_LBB18_521:
        mov rdi, qword[rbp - 96]
        mov esi, ebx
        call symbol_name
        mov rdi, rax
        call output_name
        test rax, rax
        je objtool_LBB18_440
        mov rbx, rax
        push 4
        pop rdi
        mov rsi, rax
        call find_rule
        test rax, rax
        je objtool_LBB18_524
objtool_LBB18_523:
        inc r12
        jmp objtool_LBB18_514
objtool_LBB18_524:
        test byte[rbp - 56], 1
        je objtool_LBB18_526
        push 5
        pop rdi
        mov rsi, rbx
        call find_rule
        test rax, rax
        je objtool_LBB18_523
objtool_LBB18_526:
        mov rax, qword[rbp - 64]
        add rax, r15
        add rax, 44
        mov rcx, qword[rax - 12]
        push 4
        pop rdx
objtool_LBB18_527:
        mov edx, edx
        cmp rcx, rdx
        jbe objtool_LBB18_523
        mov rsi, qword[rbp - 48]
        mov rsi, qword[rsi + 8*r12]
        mov esi, dword[rsi + rdx]
        add edx, 4
        cmp dword[r13 + 4*rsi], 0
        je objtool_LBB18_527
        mov dword[r13 + 4*r12], 1
        mov eax, dword[rax]
        mov byte[r14 + rax], 1
        jmp objtool_LBB18_523
objtool_LBB18_530:
        test ebx, ebx
        je objtool_LBB18_440
        push 64
        pop rdi
        push 1
        pop rsi
        call reserve
        test eax, eax
        js objtool_LBB18_440
        mov ecx, dword[symtab]
        mov rax, rcx
        mov qword[rbp - 144], rcx
        test rcx, rcx
        je objtool_LBB18_847
        mov rcx, qword[new_index]
        mov rax, qword[rbp - 144]
        mov qword[rbp - 56], rcx
        mov eax, dword[rcx + 4*rax]
        mov qword[rbp - 136], rax
        test rax, rax
        je objtool_LBB18_847
        mov ecx, dword[add_count]
        mov rax, qword[new_sections]
        mov qword[rbp - 96], rax
        mov qword[rbp - 112], rcx
        test rcx, rcx
        je objtool_LBB18_579
        mov eax, dword[symcount]
        mov dword[rbp - 104], eax
        mov r15d, dword[sec_count]
        mov rax, qword[names]
        mov qword[rbp - 64], rax
        xor eax, eax
        mov qword[rbp - 72], rax
        lea rax, [objtool_L_str_200]
        mov qword[rbp - 88], rax
objtool_LBB18_536:
        mov rax, qword[rbp - 72]
        cmp rax, qword[rbp - 112]
        je objtool_LBB18_579
        imul rax, qword[rbp - 72], 48
        lea rdx, [additions]
        cmp qword[rax + rdx + 16], 0
        mov ecx, 0
        cmove ecx, dword[rbp - 104]
        mov dword[rax + rdx + 40], ecx
        and dword[rax + rdx + 36], 0
        mov r13, qword[rax + rdx + 8]
        test r13, r13
        je objtool_LBB18_553
        lea rcx, [additions]
        add rax, rcx
        add rax, 36
        mov qword[rbp - 80], rax
        mov dword[rbp - 48], 0
        push 1
        pop r12
objtool_LBB18_539:
        cmp r12, r15
        jae objtool_LBB18_552
        mov rax, qword[rbp - 56]
        mov r14d, dword[rax + 4*r12]
        test r14, r14
        je objtool_LBB18_550
        mov edi, r12d
        call prefix_for
        mov rsi, r13
        test rax, rax
        je objtool_LBB18_544
        mov rbx, rax
        mov rdi, r13
        mov rsi, rax
        call starts
        test eax, eax
        je objtool_LBB18_550
        mov rdi, rbx
        call length
        mov esi, eax
        add rsi, r13
objtool_LBB18_544:
        mov rax, qword[rbp - 64]
        mov rdi, qword[rax + 8*r12]
        call same
        test eax, eax
        je objtool_LBB18_550
        cmp dword[rbp - 48], 0
        jne objtool_LBB18_577
        mov rax, r14
        shl rax, 6
        mov rcx, qword[rbp - 96]
        mov ecx, dword[rcx + rax + 4]
        cmp ecx, 16
        ja objtool_LBB18_551
        mov edx, 115074
        bt edx, ecx
        jae objtool_LBB18_551
objtool_LBB18_548:
        mov rcx, qword[rbp - 80]
        mov rcx, qword[rcx - 12]
        mov rdx, qword[rbp - 96]
        cmp rcx, qword[rdx + rax + 32]
        ja objtool_LBB18_577
        mov rax, qword[rbp - 80]
        mov dword[rax], r14d
        mov eax, r14d
        mov dword[rbp - 48], r14d
objtool_LBB18_550:
        inc r12
        jmp objtool_LBB18_539
objtool_LBB18_551:
        cmp ecx, 1879048193
        je objtool_LBB18_548
        jmp objtool_LBB18_577
objtool_LBB18_552:
        cmp dword[rbp - 48], 0
        je objtool_LBB18_578
objtool_LBB18_553:
        inc qword[rbp - 72]
        jmp objtool_LBB18_536
objtool_LBB18_554:
        xor eax, eax
objtool_LBB18_555:
        mov qword[rbp - 104], rax
objtool_LBB18_556:
        mov rax, qword[required]
        xor ecx, ecx
        mov rdx, qword[rbp - 96]
objtool_LBB18_557:
        cmp rdx, rcx
        je objtool_LBB18_559
        mov byte[rax + rcx], 0
        inc rcx
        jmp objtool_LBB18_557
objtool_LBB18_559:
        mov rax, qword[sym_index]
        lea rcx, [4*rdx]
        xor edx, edx
objtool_LBB18_560:
        cmp rcx, rdx
        je objtool_LBB18_562
        mov byte[rax + rdx], -1
        inc rdx
        jmp objtool_LBB18_560
objtool_LBB18_562:
        mov r14, qword[names]
        xor r13d, r13d
        push 1
        pop rbx
        mov rax, qword[coff_index]
        mov qword[rbp - 56], rax
objtool_LBB18_563:
        cmp rbx, r15
        jae objtool_LBB18_571
        mov r12, qword[r14 + 8*rbx]
        mov rdi, r12
        call selected
        test eax, eax
        je objtool_LBB18_570
        push 3
        pop rdi
        mov rsi, r12
        call find_rule
        test rax, rax
        jne objtool_LBB18_675
        push 2
        pop rdi
        mov rsi, r12
        call find_rule
        test rax, rax
        je objtool_LBB18_569
        cmp dword[rax + 24], 0
        jns objtool_LBB18_675
        mov rax, qword[rax + 16]
        mov qword[r14 + 8*rbx], rax
objtool_LBB18_569:
        inc r13d
        mov rax, qword[rbp - 56]
        mov dword[rax + 4*rbx], r13d
objtool_LBB18_570:
        inc rbx
        jmp objtool_LBB18_563
objtool_LBB18_571:
        test r13d, r13d
        je objtool_LBB18_675
        imul eax, r13d, 40
        mov dword[rbp - 136], eax
        mov rdi, qword[rbp - 48]
        add edi, eax
        push 1
        pop rsi
        mov qword[rbp - 56], rsi
        call reserve
        test eax, eax
        js objtool_LBB18_675
        mov rbx, qword[result_bytes]
        mov rsi, qword[source_bytes]
        mov edx, dword[coff_header]
        mov rdi, rbx
        call memcpy
        mov eax, r13d
        shr eax, 8
        cmp dword[rbp - 72], 20
        jne objtool_LBB18_636
        mov byte[rbx + 44], r13b
        mov byte[rbx + 45], al
        mov eax, r13d
        shr eax, 16
        mov byte[rbx + 46], al
        shr r13d, 24
        push 47
        pop rcx
        mov eax, r13d
        jmp objtool_LBB18_637
objtool_LBB18_575:
        lea rax, [objtool_L_str_190]
        jmp objtool_LBB18_576
objtool_LBB18_577:
        lea rax, [objtool_L_str_199]
        mov qword[rbp - 88], rax
objtool_LBB18_578:
        mov rax, qword[rbp - 88]
        jmp objtool_LBB18_711
objtool_LBB18_579:
        mov eax, dword[strtab]
        mov rcx, qword[rbp - 56]
        mov edx, dword[rcx + 4*rax]
        mov rax, qword[payload]
        mov rcx, qword[rbp - 144]
        mov rax, qword[rax + 8*rcx]
        mov qword[rbp - 64], rax
        mov rax, qword[sym_index]
        mov qword[rbp - 176], rax
        and dword[rax], 0
        xor eax, eax
        mov rbx, qword[new_symbols]
objtool_LBB18_580:
        cmp rax, 24
        je objtool_LBB18_582
        mov byte[rbx + rax], 0
        inc rax
        jmp objtool_LBB18_580
objtool_LBB18_582:
        mov eax, dword[used]
        shl rdx, 6
        mov rcx, qword[rbp - 96]
        mov qword[rbp - 224], rdx
        mov qword[rcx + rdx + 24], rax
        lea rdi, [objtool_L_str_165]
        call add_string
        test eax, eax
        js objtool_LBB18_440
        mov rax, qword[rbp - 96]
        mov rcx, qword[rbp - 224]
        add rax, rcx
        add rax, 24
        mov qword[rbp - 192], rax
        mov eax, dword[symcount]
        mov dword[rbp - 88], eax
        mov al, byte[all]
        mov byte[rbp - 128], al
        mov al, byte[locals]
        mov byte[rbp - 160], al
        mov al, byte[unused]
        mov byte[rbp - 248], al
        mov al, byte[temporary]
        mov byte[rbp - 184], al
        mov al, byte[debug]
        mov byte[rbp - 256], al
        mov rax, qword[required]
        mov qword[rbp - 216], rax
        mov al, byte[keep_files]
        mov byte[rbp - 232], al
        mov al, byte[keep_global]
        mov byte[rbp - 115], al
        mov al, byte[localize_hidden]
        mov byte[rbp - 114], al
        mov al, byte[weaken_all]
        mov byte[rbp - 113], al
        imul rax, qword[rbp - 112], 48
        mov qword[rbp - 48], rax
        push 1
        pop rax
        mov dword[rbp - 80], eax
        mov dword[rbp - 200], eax
objtool_LBB18_584:
        mov eax, dword[rbp - 80]
        cmp eax, dword[rbp - 88]
        jae objtool_LBB18_774
        mov rdi, qword[rbp - 64]
        mov esi, dword[rbp - 80]
        call symbol_name
        mov r13, rax
        mov rdi, rax
        call output_name
        test rax, rax
        je objtool_LBB18_440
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
        mov byte[rbp - 104], cl
        and al, byte[rbp - 160]
        or al, byte[rbp - 128]
        mov byte[rbp - 208], 1
        test al, 1
        jne objtool_LBB18_598
        test byte[rbp - 248], 1
        je objtool_LBB18_590
        cmp r14b, 16
        jb objtool_LBB18_598
        mov rax, qword[rbp - 64]
        mov rcx, qword[rbp - 112]
        cmp word[rax + rcx + 6], 0
        jne objtool_LBB18_593
        jmp objtool_LBB18_598
objtool_LBB18_590:
        cmp r14b, 16
        setb al
        and al, byte[rbp - 184]
        cmp al, 1
        jne objtool_LBB18_593
        mov rdi, r12
        lea rsi, [objtool_L_str_191]
        call starts
        test eax, eax
        jne objtool_LBB18_598
        mov rdi, r12
        lea rsi, [objtool_L_str_195]
        call starts
        test eax, eax
        jne objtool_LBB18_598
objtool_LBB18_593:
        test byte[rbp - 256], 1
        je objtool_LBB18_597
        cmp byte[rbp - 104], 4
        je objtool_LBB18_598
        cmp r14b, 15
        ja objtool_LBB18_597
        mov rdi, r12
        lea rsi, [objtool_L_str_196]
        call starts
        test eax, eax
        jne objtool_LBB18_598
objtool_LBB18_597:
        push 11
        pop rdi
        mov rsi, r12
        call find_rule
        test rax, rax
        setne byte[rbp - 208]
objtool_LBB18_598:
        mov rax, qword[rbp - 216]
        mov rcx, qword[rbp - 72]
        mov r14b, byte[rax + rcx]
        test r14b, r14b
        sete byte[rbp - 168]
        push 4
        pop rdi
        mov rsi, r12
        call find_rule
        test rax, rax
        setne r15b
        je objtool_LBB18_600
        test r14b, r14b
        jne objtool_LBB18_440
objtool_LBB18_600:
        cmp byte[rbp - 104], 4
        sete al
        test byte[rbp - 232], al
        jne objtool_LBB18_602
        push 5
        pop rdi
        mov rsi, r12
        call find_rule
        test rax, rax
        je objtool_LBB18_625
objtool_LBB18_602:
        xor r15d, r15d
objtool_LBB18_603:
        mov rdi, qword[rbp - 64]
        mov esi, dword[rbp - 80]
        call symbol_section
        test eax, eax
        je objtool_LBB18_605
        mov eax, eax
        mov rcx, qword[rbp - 56]
        cmp dword[rcx + 4*rax], 0
        je objtool_LBB18_607
objtool_LBB18_605:
        test r15d, r15d
        jne objtool_LBB18_607
        mov rdi, r13
        call reserve_name
        mov r14b, 1
        test eax, eax
        jne objtool_LBB18_609
        jmp objtool_LBB18_440
objtool_LBB18_607:
        test r14b, r14b
        jne objtool_LBB18_440
        xor r14d, r14d
objtool_LBB18_609:
        mov rax, qword[rbp - 64]
        mov rcx, qword[rbp - 112]
        add rax, rcx
        add rax, 4
        mov qword[rbp - 104], rax
        xor r15d, r15d
objtool_LBB18_610:
        cmp qword[rbp - 48], r15
        je objtool_LBB18_617
        test r14b, r14b
        je objtool_LBB18_613
        lea rax, [additions]
        mov rsi, qword[r15 + rax]
        mov rdi, r12
        call same
        test eax, eax
        jne objtool_LBB18_710
objtool_LBB18_613:
        lea rax, [additions]
        cmp dword[r15 + rax + 40], 0
        jne objtool_LBB18_616
        lea rax, [additions]
        mov rsi, qword[r15 + rax + 16]
        mov rdi, r13
        call same
        test eax, eax
        je objtool_LBB18_616
        lea rax, [additions]
        mov ecx, dword[rbp - 80]
        mov dword[r15 + rax + 40], ecx
objtool_LBB18_616:
        add r15, 48
        jmp objtool_LBB18_610
objtool_LBB18_617:
        test r14b, r14b
        je objtool_LBB18_624
        mov rax, qword[rbp - 104]
        movzx eax, byte[rax]
        mov r14d, eax
        shr r14d, 4
        mov rcx, qword[rbp - 64]
        mov rdx, qword[rbp - 112]
        movzx ecx, word[rcx + rdx + 6]
        test cx, cx
        je objtool_LBB18_633
        cmp cx, -14
        je objtool_LBB18_633
        mov ecx, eax
        and ecx, 15
        cmp ecx, 4
        je objtool_LBB18_633
        cmp ecx, 3
        je objtool_LBB18_633
        cmp al, 15
        ja objtool_LBB18_626
        push 8
        pop rdi
        mov rsi, r12
        call find_rule
        xor r13d, r13d
        test rax, rax
        setne r13b
        jmp objtool_LBB18_634
objtool_LBB18_624:
        mov rax, qword[rbp - 176]
        mov rcx, qword[rbp - 72]
        and dword[rax + 4*rcx], 0
        jmp objtool_LBB18_635
objtool_LBB18_625:
        mov al, byte[rbp - 168]
        and al, byte[rbp - 208]
        or r15b, al
        movzx r15d, r15b
        jmp objtool_LBB18_603
objtool_LBB18_626:
        lea eax, [r14 - 1]
        cmp eax, 1
        ja objtool_LBB18_633
        mov rax, qword[rbp - 64]
        mov rcx, qword[rbp - 112]
        mov r15b, byte[rax + rcx + 5]
        push 7
        pop rdi
        mov rsi, r12
        call find_rule
        xor r13d, r13d
        test rax, rax
        jne objtool_LBB18_634
        test byte[rbp - 115], 1
        je objtool_LBB18_630
        push 9
        pop rdi
        mov rsi, r12
        call find_rule
        test rax, rax
        je objtool_LBB18_634
objtool_LBB18_630:
        and r15b, 3
        dec r15b
        cmp r15b, 2
        setb al
        and al, byte[rbp - 114]
        mov ecx, eax
        or cl, byte[rbp - 113]
        test cl, 1
        je objtool_LBB18_632
        xor al, 1
        movzx r13d, al
        add r13d, r13d
        jmp objtool_LBB18_634
objtool_LBB18_632:
        push 10
        pop rdi
        mov rsi, r12
        call find_rule
        push 2
        pop rcx
        mov r13d, ecx
        test rax, rax
        jne objtool_LBB18_634
objtool_LBB18_633:
        mov r13d, r14d
objtool_LBB18_634:
        lea eax, [r13 + 1]
        mov rcx, qword[rbp - 176]
        mov rdx, qword[rbp - 72]
        mov dword[rcx + 4*rdx], eax
        cmp r13d, 1
        adc dword[rbp - 200], 0
objtool_LBB18_635:
        inc dword[rbp - 80]
        jmp objtool_LBB18_584
objtool_LBB18_636:
        mov byte[rbx + 2], r13b
        push 3
        pop rcx
objtool_LBB18_637:
        mov byte[rbx + rcx], al
objtool_LBB18_638:
        mov ebx, dword[original_count]
        cmp qword[rbp - 56], rbx
        jae objtool_LBB18_712
        mov rax, qword[coff_index]
        mov rcx, qword[rbp - 56]
        mov ebx, dword[rax + 4*rcx]
        test ebx, ebx
        je objtool_LBB18_673
        mov rdi, qword[source_bytes]
        mov r14d, dword[coff_header]
        lea rax, [rdi + r14]
        imul ecx, dword[rbp - 56], 40
        mov edx, 4294967256
        add ecx, edx
        and ecx, -8
        cmp word[rcx + rax + 34], 0
        jne objtool_LBB18_675
        lea rdx, [rax + rcx]
        mov r15d, dword[rcx + rax + 36]
        mov esi, dword[input_size]
        mov qword[rbp - 48], rdx
        mov ecx, dword[rbp - 64]
        lea r8, [rbp - 240]
        lea r9, [rbp - 320]
        call relocation_table
        test eax, eax
        je objtool_LBB18_675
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
objtool_LBB18_643:
        cmp rax, 16
        je objtool_LBB18_645
        mov byte[rbx + rax + 20], 0
        inc rax
        jmp objtool_LBB18_643
objtool_LBB18_645:
        mov rax, r15
        test al, al
        js objtool_LBB18_652
        mov rax, qword[sections]
        mov r14, qword[rbp - 56]
        shl r14, 6
        mov rdi, qword[rax + r14 + 32]
        test rdi, rdi
        je objtool_LBB18_652
        mov eax, dword[rbp - 64]
        mov rcx, qword[rbp - 48]
        cmp dword[rcx + 20], eax
        jb objtool_LBB18_675
        call byte_size
        mov r12d, eax
        mov edi, eax
        push 4
        pop rsi
        call reserve
        test eax, eax
        js objtool_LBB18_675
        mov dword[rbx + 16], r12d
        test r12d, r12d
        je objtool_LBB18_651
        mov dword[rbx + 20], eax
objtool_LBB18_651:
        mov edi, eax
        add rdi, qword[result_bytes]
        mov rax, qword[payload]
        mov rcx, qword[rbp - 56]
        mov rsi, qword[rax + 8*rcx]
        mov rax, qword[sections]
        mov edx, dword[rax + r14 + 32]
        call copy_bytes
objtool_LBB18_652:
        cmp byte[all], 0
        jne objtool_LBB18_672
        mov eax, dword[rbp - 320]
        mov qword[rbp - 88], rax
        test eax, eax
        je objtool_LBB18_672
        mov eax, dword[reverse_group]
        or eax, dword[stride]
        jne objtool_LBB18_772
        mov rax, r15
        test al, al
        js objtool_LBB18_675
        shr r15d, 24
        and r15d, 1
        mov r13, r15
        mov rax, qword[rbp - 88]
        lea r14d, [rax + r15]
        imul rdi, r14, 10
        push 2
        pop rsi
        call reserve
        test eax, eax
        js objtool_LBB18_675
        mov r12d, eax
        mov edi, eax
        add rdi, qword[result_bytes]
        mov r15d, dword[rbp - 240]
        add r15, qword[source_bytes]
        imul rax, r13, 10
        mov rsi, r15
        sub rsi, rax
        imul edx, r14d, 10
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
        imul rdx, qword[rbp - 88], 10
        xor esi, esi
objtool_LBB18_658:
        cmp rdx, rsi
        je objtool_LBB18_673
        mov edi, esi
        and edi, -2
        movzx r9d, word[r15 + rdi + 8]
        test r9d, r9d
        je objtool_LBB18_671
        mov r8d, dword[r15 + rdi + 4]
        push 8
        pop r10
        cmp r9d, 1
        je objtool_LBB18_667
        cmp r9d, 10
        je objtool_LBB18_665
        cmp r9d, 15
        jne objtool_LBB18_666
        test rsi, rsi
        je objtool_LBB18_675
        cmp word[r15 + rdi - 2], 14
        je objtool_LBB18_671
        jmp objtool_LBB18_675
objtool_LBB18_665:
        push 2
        pop r10
        jmp objtool_LBB18_667
objtool_LBB18_666:
        xor r10d, r10d
        cmp r9w, 12
        setne r10b
        lea r10, [r10 + 2*r10]
        inc r10
objtool_LBB18_667:
        cmp r8d, dword[rbp - 96]
        jae objtool_LBB18_675
        cmp r9w, 16
        ja objtool_LBB18_675
        mov edi, dword[r15 + rdi]
        add r10, rdi
        cmp r10, qword[rax]
        ja objtool_LBB18_675
        mov byte[rcx + r8], 1
objtool_LBB18_671:
        add rsi, 10
        jmp objtool_LBB18_658
objtool_LBB18_672:
        mov rcx, r15
        mov byte[rbx + 36], cl
        mov byte[rbx + 37], ch
        mov eax, ecx
        shr eax, 16
        mov byte[rbx + 38], al
        shr ecx, 24
        and cl, -2
        mov byte[rbx + 39], cl
objtool_LBB18_673:
        inc qword[rbp - 56]
        jmp objtool_LBB18_638
objtool_LBB18_674:
        mov rax, qword[rbp - 104]
        dec eax
        mov rcx, qword[rbp - 144]
        cmp byte[rcx + rax], 0
        je objtool_LBB18_556
objtool_LBB18_675:
        lea r14, [objtool_L_str_156]
        jmp objtool_LBB18_301
objtool_LBB18_676:
        mov eax, dword[symcount]
        mov qword[rbp - 104], rax
        lea eax, [4*r15]
        mov qword[rbp - 136], rax
        mov eax, dword[strtab]
        mov qword[rbp - 128], rax
        push 1
        pop r13
        mov rax, qword[group_of]
        mov qword[rbp - 48], rax
objtool_LBB18_677:
        cmp r13, r15
        jae objtool_LBB18_778
        mov rax, r13
        shl rax, 6
        mov rcx, qword[rbp - 64]
        cmp dword[rcx + rax + 4], 17
        jne objtool_LBB18_709
        test r12b, r12b
        jne objtool_LBB18_38
        mov rcx, qword[rbp - 64]
        mov edx, dword[rbp - 88]
        cmp dword[rcx + rax + 40], edx
        jne objtool_LBB18_38
        mov rcx, qword[rbp - 64]
        mov esi, dword[rcx + rax + 44]
        test rsi, rsi
        je objtool_LBB18_38
        cmp esi, dword[rbp - 104]
        jae objtool_LBB18_38
        mov rcx, qword[rbp - 64]
        mov rcx, qword[rcx + rax + 32]
        mov qword[rbp - 96], rcx
        cmp rcx, 8
        jb objtool_LBB18_38
        mov rcx, qword[rbp - 96]
        cmp rcx, qword[rbp - 136]
        ja objtool_LBB18_38
        mov rcx, qword[rbp - 96]
        and ecx, 3
        jne objtool_LBB18_38
        mov rcx, qword[rbp - 64]
        cmp qword[rcx + rax + 56], 4
        jne objtool_LBB18_38
        mov rcx, qword[rbp - 64]
        cmp qword[rcx + rax + 48], 4
        jne objtool_LBB18_38
        mov rcx, qword[rbp - 64]
        test byte[rcx + rax + 24], 3
        jne objtool_LBB18_38
        mov rcx, qword[rbp - 64]
        cmp qword[rcx + rax + 8], 0
        jne objtool_LBB18_38
        mov rax, qword[rbp - 72]
        mov rax, qword[rax + 8*r13]
        mov qword[rbp - 112], rax
        cmp dword[rax], 1
        ja objtool_LBB18_38
        mov rax, qword[rbp - 72]
        mov rcx, qword[rbp - 56]
        mov rbx, qword[rax + 8*rcx]
        imul r14, rsi, 24
        mov rdi, rbx
        call symbol_section
        mov dl, byte[rbx + r14 + 4]
        and dl, 15
        cmp dl, 4
        je objtool_LBB18_38
        mov ecx, eax
        cmp eax, r15d
        jae objtool_LBB18_695
        cmp r13, rcx
        je objtool_LBB18_695
        mov rsi, rcx
        shl rsi, 6
        mov rdi, qword[rbp - 64]
        cmp dword[rdi + rsi + 4], 17
        je objtool_LBB18_38
objtool_LBB18_695:
        add rbx, r14
        mov rsi, qword[rbp - 72]
        mov rdi, qword[rbp - 128]
        mov rsi, qword[rsi + 8*rdi]
        mov edi, dword[rbx]
        cmp byte[rsi + rdi], 0
        jne objtool_LBB18_700
        cmp dl, 3
        jne objtool_LBB18_38
        test eax, eax
        je objtool_LBB18_38
        cmp eax, r15d
        jae objtool_LBB18_38
        mov rax, qword[rbp - 80]
        mov rax, qword[rax + 8*rcx]
        cmp byte[rax], 0
        je objtool_LBB18_38
objtool_LBB18_700:
        push 4
        pop rax
objtool_LBB18_701:
        mov eax, eax
        cmp qword[rbp - 96], rax
        jbe objtool_LBB18_709
        mov rcx, qword[rbp - 112]
        mov ecx, dword[rcx + rax]
        cmp ecx, r15d
        jae objtool_LBB18_38
        cmp r13, rcx
        jae objtool_LBB18_38
        mov rdx, qword[rbp - 48]
        cmp dword[rdx + 4*rcx], 0
        jne objtool_LBB18_38
        mov rdx, rcx
        shl rdx, 6
        mov rsi, qword[rbp - 64]
        mov edx, dword[rsi + rdx + 4]
        cmp edx, 18
        ja objtool_LBB18_707
        mov esi, 393228
        bt esi, edx
        jb objtool_LBB18_38
objtool_LBB18_707:
        cmp edx, 1879002115
        je objtool_LBB18_38
        mov rdx, qword[rbp - 48]
        mov dword[rdx + 4*rcx], r13d
        add eax, 4
        jmp objtool_LBB18_701
objtool_LBB18_709:
        inc r13
        jmp objtool_LBB18_677
objtool_LBB18_710:
        lea rax, [objtool_L_str_197]
objtool_LBB18_711:
        mov qword[add_error], rax
        jmp objtool_LBB18_440
objtool_LBB18_712:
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
        mov qword[rbp - 48], rax
        mov al, byte[all]
        mov byte[rbp - 232], al
        xor eax, eax
        mov rcx, qword[required]
        mov qword[rbp - 176], rcx
objtool_LBB18_713:
        cmp dword[rbp - 96], eax
        jbe objtool_LBB18_730
        mov ecx, eax
        mov rdx, qword[rbp - 72]
        imul ecx, edx
        add rcx, qword[rbp - 112]
        cmp rdx, 20
        jne objtool_LBB18_716
        mov esi, dword[rcx + 12]
        jmp objtool_LBB18_717
objtool_LBB18_716:
        movzx esi, word[rcx + 12]
objtool_LBB18_717:
        mov rdx, qword[rbp - 56]
        movzx edx, byte[rcx + rdx]
        mov rdi, qword[rbp - 96]
        sub edi, eax
        cmp edi, edx
        jbe objtool_LBB18_675
        cmp esi, ebx
        jb objtool_LBB18_720
        cmp esi, dword[rbp - 152]
        jb objtool_LBB18_675
objtool_LBB18_720:
        mov rdi, qword[rbp - 48]
        cmp byte[rcx + rdi], 105
        jne objtool_LBB18_729
        test esi, esi
        jne objtool_LBB18_729
        cmp dword[rcx + 8], 0
        jne objtool_LBB18_729
        cmp edx, 1
        jne objtool_LBB18_675
        mov rsi, qword[rbp - 72]
        mov esi, dword[rcx + rsi]
        cmp esi, dword[rbp - 96]
        jae objtool_LBB18_675
        cmp esi, eax
        je objtool_LBB18_675
        mov rdi, qword[rbp - 72]
        mov ecx, dword[rcx + rdi + 4]
        add ecx, -5
        cmp ecx, -4
        jb objtool_LBB18_675
        test byte[rbp - 232], 1
        jne objtool_LBB18_729
        mov rcx, qword[rbp - 176]
        mov byte[rcx + rsi], 1
objtool_LBB18_729:
        add eax, edx
        inc eax
        jmp objtool_LBB18_713
objtool_LBB18_730:
        mov al, byte[debug]
        mov byte[rbp - 192], al
        mov al, byte[unused]
        mov cl, byte[locals]
        mov byte[rbp - 115], al
        or cl, al
        mov byte[rbp - 114], cl
        mov al, byte[temporary]
        mov byte[rbp - 113], al
        mov al, byte[keep_files]
        mov byte[rbp - 248], al
        mov rax, qword[coff_index]
        mov qword[rbp - 184], rax
        xor eax, eax
        mov qword[rbp - 64], rax
        mov rax, qword[sym_index]
        mov qword[rbp - 256], rax
        xor eax, eax
        mov qword[rbp - 168], rax
objtool_LBB18_731:
        mov rax, qword[rbp - 64]
        cmp eax, dword[rbp - 96]
        jae objtool_LBB18_826
        mov r13, qword[rbp - 64]
        mov rax, qword[rbp - 72]
        imul r13d, eax
        add r13, qword[rbp - 112]
        cmp rax, 20
        jne objtool_LBB18_734
        mov eax, dword[r13 + 12]
        jmp objtool_LBB18_735
objtool_LBB18_734:
        movzx eax, word[r13 + 12]
objtool_LBB18_735:
        mov dword[rbp - 88], eax
        mov rax, qword[rbp - 48]
        movzx eax, byte[r13 + rax]
        mov dword[rbp - 128], eax
        mov rax, qword[rbp - 56]
        movzx eax, byte[r13 + rax]
        mov qword[rbp - 160], rax
        mov rdi, r13
        mov rsi, qword[rbp - 144]
        mov rdx, qword[rbp - 104]
        lea rcx, [rbp - 320]
        call coff_symbol
        mov qword[rbp - 216], rax
        test rax, rax
        je objtool_LBB18_675
        mov rdi, qword[rbp - 216]
        call output_name
        test rax, rax
        je objtool_LBB18_675
        mov r12, rax
        mov al, 1
        mov dword[rbp - 208], eax
        test byte[rbp - 232], 1
        jne objtool_LBB18_749
        test byte[rbp - 192], 1
        je objtool_LBB18_741
        cmp dword[rbp - 128], 103
        je objtool_LBB18_749
        mov eax, dword[rbp - 88]
        cmp eax, dword[rbp - 152]
        je objtool_LBB18_749
objtool_LBB18_741:
        cmp dword[rbp - 128], 2
        je objtool_LBB18_746
        cmp dword[rbp - 128], 105
        je objtool_LBB18_746
        test byte[rbp - 114], 1
        jne objtool_LBB18_749
        test byte[rbp - 113], 1
        je objtool_LBB18_746
        mov rdi, r12
        lea rsi, [objtool_L_str_191]
        call starts
        test eax, eax
        jne objtool_LBB18_749
objtool_LBB18_746:
        cmp dword[rbp - 88], 0
        sete al
        and al, byte[rbp - 115]
        cmp al, 1
        jne objtool_LBB18_748
        cmp dword[r13 + 8], 0
        sete al
        mov dword[rbp - 208], eax
        jmp objtool_LBB18_749
objtool_LBB18_748:
        mov dword[rbp - 208], 0
objtool_LBB18_749:
        mov ecx, dword[rbp - 64]
        mov rax, qword[rbp - 176]
        mov qword[rbp - 200], rcx
        mov r14b, byte[rax + rcx]
        test r14b, r14b
        sete byte[rbp - 224]
        push 4
        pop rdi
        mov rsi, r12
        call find_rule
        test rax, rax
        setne r15b
        je objtool_LBB18_751
        test r14b, r14b
        jne objtool_LBB18_675
objtool_LBB18_751:
        cmp dword[rbp - 128], 103
        sete al
        test byte[rbp - 248], al
        jne objtool_LBB18_753
        push 5
        pop rdi
        mov rsi, r12
        call find_rule
        test rax, rax
        je objtool_LBB18_771
objtool_LBB18_753:
        xor eax, eax
objtool_LBB18_754:
        cmp dword[rbp - 88], 0
        je objtool_LBB18_757
        cmp dword[rbp - 88], ebx
        jae objtool_LBB18_757
        mov ecx, dword[rbp - 88]
        mov rdx, qword[rbp - 184]
        cmp dword[rdx + 4*rcx], 0
        je objtool_LBB18_769
objtool_LBB18_757:
        test eax, eax
        jne objtool_LBB18_769
        mov rdi, qword[rbp - 216]
        call reserve_name
        test eax, eax
        je objtool_LBB18_675
        cmp dword[rbp - 160], 0
        je objtool_LBB18_768
        cmp byte[rbp - 128], 103
        je objtool_LBB18_768
        cmp dword[rbp - 88], ebx
        jae objtool_LBB18_765
        cmp dword[rbp - 88], 0
        je objtool_LBB18_765
        cmp byte[rbp - 128], 3
        jne objtool_LBB18_765
        cmp byte[rbp - 160], 1
        je objtool_LBB18_768
objtool_LBB18_765:
        cmp dword[rbp - 88], 0
        jne objtool_LBB18_675
        cmp byte[rbp - 128], 105
        jne objtool_LBB18_675
        cmp dword[r13 + 8], 0
        jne objtool_LBB18_675
objtool_LBB18_768:
        mov rax, qword[rbp - 168]
        mov rcx, qword[rbp - 256]
        mov rdx, qword[rbp - 200]
        mov dword[rcx + 4*rdx], eax
        mov rcx, qword[rbp - 160]
        add eax, ecx
        inc eax
        mov qword[rbp - 168], rax
        jmp objtool_LBB18_770
objtool_LBB18_769:
        test r14b, r14b
        jne objtool_LBB18_675
objtool_LBB18_770:
        mov rax, qword[rbp - 64]
        mov rcx, qword[rbp - 160]
        add eax, ecx
        inc eax
        mov qword[rbp - 64], rax
        jmp objtool_LBB18_731
objtool_LBB18_771:
        mov al, byte[rbp - 224]
        and al, byte[rbp - 208]
        or r15b, al
        movzx eax, r15b
        jmp objtool_LBB18_754
objtool_LBB18_772:
        lea rax, [objtool_L_str_190]
objtool_LBB18_773:
        mov qword[transform_error], rax
        jmp objtool_LBB18_675
objtool_LBB18_774:
        xor eax, eax
objtool_LBB18_775:
        cmp qword[rbp - 48], rax
        je objtool_LBB18_784
        lea rcx, [additions]
        cmp dword[rax + rcx + 40], 0
        je objtool_LBB18_803
        lea rcx, [additions]
        cmp dword[rax + rcx + 32], 16
        adc dword[rbp - 200], 0
        add rax, 48
        jmp objtool_LBB18_775
objtool_LBB18_778:
        mov rax, qword[rbp - 64]
        add rax, 68
        push 1
        pop rcx
objtool_LBB18_779:
        cmp rcx, r15
        jae objtool_LBB18_804
        mov rdx, qword[rbp - 48]
        mov edx, dword[rdx + 4*rcx]
        test edx, edx
        setne sil
        test byte[rax + 5], 2
        sete dil
        cmp dil, sil
        je objtool_LBB18_38
        cmp dword[rax], 4
        jne objtool_LBB18_783
        mov esi, dword[rax + 40]
        mov rdi, qword[rbp - 48]
        cmp edx, dword[rdi + 4*rsi]
        jne objtool_LBB18_38
objtool_LBB18_783:
        inc rcx
        add rax, 64
        jmp objtool_LBB18_779
objtool_LBB18_784:
        xor r15d, r15d
        push 1
        pop rax
        mov dword[rbp - 80], eax
        mov r13d, dword[rbp - 200]
        mov r14d, eax
objtool_LBB18_785:
        mov eax, dword[rbp - 80]
        cmp eax, dword[rbp - 88]
        ja objtool_LBB18_843
        xor r12d, r12d
objtool_LBB18_787:
        cmp qword[rbp - 48], r12
        je objtool_LBB18_792
        lea rax, [additions]
        mov ecx, dword[rbp - 80]
        cmp dword[r12 + rax + 40], ecx
        jne objtool_LBB18_791
        lea rax, [additions]
        mov rdi, qword[r12 + rax]
        call add_string
        test eax, eax
        js objtool_LBB18_440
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
        mov r9, qword[rbp - 192]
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
objtool_LBB18_791:
        add r12, 48
        jmp objtool_LBB18_787
objtool_LBB18_792:
        mov eax, dword[rbp - 80]
        cmp eax, dword[rbp - 88]
        je objtool_LBB18_802
        mov ecx, dword[rbp - 80]
        mov rax, qword[rbp - 176]
        mov qword[rbp - 72], rcx
        mov eax, dword[rax + 4*rcx]
        mov dword[rbp - 104], eax
        test eax, eax
        je objtool_LBB18_802
        imul rax, qword[rbp - 72], 24
        mov rdi, qword[rbp - 64]
        mov r12b, byte[rdi + rax + 4]
        mov cl, byte[rdi + rax + 5]
        mov byte[rbp - 128], cl
        movzx ecx, word[rdi + rax + 6]
        mov dword[rbp - 112], ecx
        movups xmm0, dqword[rdi + rax + 8]
        movaps dqword[rbp - 320], xmm0
        mov esi, dword[rbp - 80]
        call symbol_section
        test eax, eax
        je objtool_LBB18_796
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
objtool_LBB18_796:
        mov rdi, qword[rbp - 64]
        mov esi, dword[rbp - 80]
        call symbol_name
        mov rdi, rax
        call output_name
        test rax, rax
        je objtool_LBB18_440
        cmp byte[rax], 0
        je objtool_LBB18_799
        mov rdi, rax
        call add_string
        jmp objtool_LBB18_800
objtool_LBB18_799:
        mov rax, qword[rbp - 192]
        mov eax, dword[rax]
objtool_LBB18_800:
        test eax, eax
        js objtool_LBB18_440
        mov edi, dword[rbp - 104]
        dec edi
        and r12b, 15
        mov ecx, edi
        shl cl, 4
        mov rdx, qword[rbp - 192]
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
        mov al, byte[rbp - 128]
        mov byte[rbx + rsi + 5], al
        mov eax, dword[rbp - 112]
        mov word[rbx + rsi + 6], ax
        movaps xmm0, dqword[rbp - 320]
        movups dqword[rbx + rsi + 8], xmm0
        mov rax, qword[rbp - 176]
        mov rcx, qword[rbp - 72]
        mov dword[rax + 4*rcx], edi
        mov r14d, edx
objtool_LBB18_802:
        inc dword[rbp - 80]
        jmp objtool_LBB18_785
objtool_LBB18_803:
        lea rax, [objtool_L_str_198]
        jmp objtool_LBB18_711
objtool_LBB18_804:
        push 1
        pop rax
        mov qword[rbp - 48], rax
objtool_LBB18_805:
        cmp qword[rbp - 48], r15
        jae objtool_LBB18_219
        mov rax, qword[rbp - 48]
        shl rax, 6
        mov rcx, qword[rbp - 64]
        mov ecx, dword[rcx + rax + 4]
        cmp ecx, 4
        je objtool_LBB18_814
        cmp ecx, 1879002115
        jne objtool_LBB18_824
        test r12b, r12b
        jne objtool_LBB18_38
        mov rcx, qword[rbp - 64]
        mov edx, dword[rbp - 88]
        cmp dword[rcx + rax + 40], edx
        jne objtool_LBB18_38
        mov rcx, qword[rbp - 72]
        mov rdx, qword[rbp - 48]
        mov rbx, qword[rcx + 8*rdx]
        mov qword[rbp - 240], rbx
        mov rcx, qword[rbp - 64]
        add rbx, qword[rcx + rax + 32]
objtool_LBB18_811:
        cmp qword[rbp - 240], rbx
        jae objtool_LBB18_824
        lea rdi, [rbp - 240]
        mov rsi, rbx
        call addrsig_next
        test eax, eax
        je objtool_LBB18_38
        cmp eax, dword[rbp - 104]
        jb objtool_LBB18_811
        jmp objtool_LBB18_38
objtool_LBB18_814:
        test r12b, r12b
        jne objtool_LBB18_38
        mov rcx, qword[rbp - 64]
        mov edx, dword[rbp - 88]
        cmp dword[rcx + rax + 40], edx
        jne objtool_LBB18_38
        mov rdx, qword[rbp - 64]
        mov ecx, dword[rdx + rax + 44]
        shl rcx, 6
        mov edx, dword[rdx + rcx + 4]
        cmp edx, 16
        ja objtool_LBB18_825
        mov esi, 114946
        bt esi, edx
        jae objtool_LBB18_825
objtool_LBB18_818:
        mov rdx, qword[rbp - 64]
        mov rcx, qword[rdx + rcx + 32]
        mov qword[rbp - 112], rcx
        mov rcx, qword[rbp - 72]
        mov rsi, qword[rbp - 48]
        mov rcx, qword[rcx + 8*rsi]
        mov qword[rbp - 56], rcx
        mov rax, qword[rdx + rax + 32]
        xor ebx, ebx
        xor edx, edx
        push 24
        pop rcx
        div rcx
        mov qword[rbp - 96], rax
objtool_LBB18_819:
        mov ebx, ebx
        cmp qword[rbp - 96], rbx
        jbe objtool_LBB18_824
        imul r14, rbx, 24
        mov rax, qword[rbp - 56]
        mov r13, qword[rax + r14 + 8]
        mov edi, r13d
        call reloc_width
        shr r13, 32
        cmp r13, qword[rbp - 104]
        jae objtool_LBB18_38
        mov rcx, qword[rbp - 112]
        mov rdx, qword[rbp - 56]
        sub rcx, qword[rdx + r14]
        jb objtool_LBB18_38
        inc ebx
        cmp eax, 67108864
        ja objtool_LBB18_819
        mov eax, eax
        cmp rcx, rax
        jae objtool_LBB18_819
        jmp objtool_LBB18_38
objtool_LBB18_824:
        inc qword[rbp - 48]
        jmp objtool_LBB18_805
objtool_LBB18_825:
        cmp edx, 1879048193
        je objtool_LBB18_818
        jmp objtool_LBB18_38
objtool_LBB18_826:
        cmp dword[stride], 0
        je objtool_LBB18_829
        cmp dword[rbp - 168], 0
        je objtool_LBB18_829
        lea rax, [objtool_L_str_192]
        jmp objtool_LBB18_773
objtool_LBB18_829:
        mov rax, qword[rbp - 168]
        imul eax, dword[rbp - 72]
        mov qword[rbp - 64], rax
        lea edi, [rax + 4]
        push 4
        pop rsi
        call reserve
        mov dword[rbp - 88], eax
        test eax, eax
        js objtool_LBB18_675
        mov rbx, qword[result_bytes]
        mov rcx, qword[rbp - 80]
        mov edx, dword[rbp - 88]
        mov byte[rbx + rcx], dl
        mov byte[rbx + rcx + 1], dh
        mov eax, edx
        shr eax, 16
        mov byte[rbx + rcx + 2], al
        mov eax, edx
        mov esi, edx
        shr eax, 24
        mov byte[rbx + rcx + 3], al
        mov rdx, qword[rbp - 168]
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
        mov r15d, dword[original_count]
objtool_LBB18_831:
        mov eax, r15d
        cmp r12, rax
        jae objtool_LBB18_946
        mov rax, qword[coff_index]
        mov eax, dword[rax + 4*r12]
        test eax, eax
        je objtool_LBB18_842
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
        je objtool_LBB18_675
        mov r15d, dword[original_count]
        mov rbx, qword[result_bytes]
        mov esi, dword[used]
        mov ecx, dword[coff_header]
        add ecx, dword[rbp - 136]
        mov rdi, rbx
        mov rdx, r13
        lea r8, [rbp - 320]
        lea r9, [rbp - 240]
        call relocation_table
        test eax, eax
        je objtool_LBB18_675
        mov edx, dword[rbp - 240]
        mov eax, dword[rbp - 320]
        add rax, rbx
        mov rcx, qword[sym_index]
        imul rdx, rdx, 10
        xor esi, esi
objtool_LBB18_836:
        cmp rdx, rsi
        je objtool_LBB18_842
        mov edi, esi
        and edi, -2
        movzx r8d, word[rax + rdi + 8]
        test r8d, r8d
        je objtool_LBB18_841
        cmp r8d, 15
        je objtool_LBB18_841
        mov r8d, dword[rax + rdi + 4]
        mov r8d, dword[rcx + 4*r8]
        cmp r8d, dword[rbp - 168]
        jae objtool_LBB18_675
        mov dword[rax + rdi + 4], r8d
objtool_LBB18_841:
        add rsi, 10
        jmp objtool_LBB18_836
objtool_LBB18_842:
        inc r12
        jmp objtool_LBB18_831
objtool_LBB18_843:
        mov eax, dword[used]
        mov rcx, qword[rbp - 192]
        sub rax, qword[rcx]
        mov rcx, qword[rbp - 96]
        mov rdx, qword[rbp - 224]
        mov qword[rcx + rdx + 32], rax
        imul eax, r13d, 24
        mov rdx, qword[rbp - 136]
        shl rdx, 6
        mov qword[rcx + rdx + 32], rax
        mov eax, dword[rbp - 200]
        mov dword[rcx + rdx + 44], eax
        test r15d, r15d
        je objtool_LBB18_847
        mov eax, dword[shndx]
        test rax, rax
        je objtool_LBB18_440
        mov rcx, qword[rbp - 152]
        cmp ecx, dword[sec_count]
        jae objtool_LBB18_440
        mov rcx, qword[rbp - 152]
        mov rdi, qword[rbp - 56]
        mov dword[rdi + 4*rax], ecx
        mov eax, ecx
        inc ecx
        shl rax, 6
        mov edx, r13d
        shl rdx, 2
        mov rsi, qword[rbp - 144]
        mov esi, dword[rdi + 4*rsi]
        mov rdi, 77309411328
        mov r8, qword[rbp - 96]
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
        mov qword[rbp - 152], rax
objtool_LBB18_847:
        cmp dword[stride], 0
        je objtool_LBB18_852
        cmp dword[input_format], 1
        je objtool_LBB18_852
        mov rax, qword[new_index]
        mov rcx, qword[rbp - 144]
        mov ecx, dword[rax + 4*rcx]
        mov rdx, qword[new_sections]
        mov qword[rbp - 72], rdx
        test rcx, rcx
        je objtool_LBB18_853
        shl rcx, 6
        mov rdx, qword[rbp - 72]
        cmp qword[rdx + rcx + 32], 25
        jb objtool_LBB18_853
        lea rax, [objtool_L_str_192]
objtool_LBB18_576:
        mov qword[transform_error], rax
        jmp objtool_LBB18_440
objtool_LBB18_852:
        mov rax, qword[new_sections]
        mov qword[rbp - 72], rax
        mov rax, qword[new_index]
objtool_LBB18_853:
        mov ecx, dword[shstrings]
        mov ebx, dword[rax + 4*rcx]
        cmp ecx, dword[strtab]
        jne objtool_LBB18_855
        mov rcx, qword[rbp - 144]
        cmp dword[rax + 4*rcx], 0
        jne objtool_LBB18_856
objtool_LBB18_855:
        mov eax, dword[used]
        mov rcx, rbx
        shl rcx, 6
        mov rdx, qword[rbp - 72]
        mov qword[rdx + rcx + 24], rax
        lea rdi, [objtool_L_str_165]
        call add_string
        test eax, eax
        js objtool_LBB18_440
objtool_LBB18_856:
        shl rbx, 6
        mov rax, qword[rbp - 72]
        mov qword[rbp - 144], rbx
        add rax, rbx
        add rax, 24
        mov qword[rbp - 48], rax
        push 1
        pop r15
        mov eax, dword[sec_count]
        mov dword[rbp - 96], eax
objtool_LBB18_857:
        mov eax, dword[rbp - 96]
        cmp r15, rax
        jae objtool_LBB18_879
        mov rax, qword[new_index]
        mov eax, dword[rax + 4*r15]
        mov qword[rbp - 56], rax
        test rax, rax
        je objtool_LBB18_872
        mov rbx, qword[sections]
        mov rax, r15
        shl rax, 6
        cmp dword[rbx + rax + 4], 4
        mov r12d, r15d
        jne objtool_LBB18_861
        mov r12d, dword[rbx + rax + 44]
objtool_LBB18_861:
        mov edi, r12d
        call prefix_for
        mov r14, rax
        mov r12d, r12d
        cmp r15, r12
        jne objtool_LBB18_863
objtool_LBB18_862:
        mov rbx, qword[names]
        mov rsi, qword[rbx + 8*r15]
        mov rdi, r14
        call add_prefixed
        mov dword[rbp - 80], eax
        jmp objtool_LBB18_868
objtool_LBB18_863:
        test r14, r14
        je objtool_LBB18_865
        cmp byte[r14], 0
        jne objtool_LBB18_866
objtool_LBB18_865:
        mov rax, qword[payload]
        mov ecx, dword[shstrings]
        mov rdx, r12
        shl rdx, 6
        mov esi, dword[rbx + rdx]
        add rsi, qword[rax + 8*rcx]
        push 2
        pop rdi
        call find_rule
        test rax, rax
        je objtool_LBB18_862
objtool_LBB18_866:
        push 5
        pop rdi
        push 1
        pop rsi
        call reserve
        mov dword[rbp - 80], eax
        test eax, eax
        js objtool_LBB18_440
        mov eax, dword[sec_count]
        mov dword[rbp - 96], eax
        mov edi, dword[rbp - 80]
        add rdi, qword[result_bytes]
        lea rsi, [objtool_L_str_194]
        push 5
        pop rdx
        call memcpy
        mov rbx, qword[names]
        mov rsi, qword[rbx + 8*r12]
        mov rdi, r14
        call add_prefixed
objtool_LBB18_868:
        test eax, eax
        js objtool_LBB18_440
        mov eax, dword[original_count]
        cmp r15, rax
        jae objtool_LBB18_873
        mov rax, qword[new_sections]
        mov qword[rbp - 64], rax
objtool_LBB18_871:
        mov rax, qword[rbp - 48]
        mov ecx, dword[rbp - 80]
        sub ecx, dword[rax]
        mov rax, qword[rbp - 56]
        shl rax, 6
        mov rdx, qword[rbp - 64]
        mov dword[rdx + rax], ecx
objtool_LBB18_872:
        inc r15
        jmp objtool_LBB18_857
objtool_LBB18_873:
        mov eax, dword[shndx]
        cmp r15, rax
        je objtool_LBB18_876
        mov rcx, qword[new_index]
        cmp dword[rcx + 4*rax], 0
        je objtool_LBB18_876
        mov rdi, qword[rbx + 8*r15]
        mov rsi, qword[rbx + 8*rax]
        call same
        test eax, eax
        jne objtool_LBB18_440
objtool_LBB18_876:
        mov r14, qword[result_bytes]
        mov rax, qword[new_sections]
        mov qword[rbp - 64], rax
        lea r12, [rax + 64]
        xor r13d, r13d
objtool_LBB18_877:
        inc r13
        cmp r13, qword[rbp - 56]
        jae objtool_LBB18_871
        mov rdi, qword[rbx + 8*r15]
        mov rax, qword[rbp - 48]
        mov rax, qword[rax]
        add rax, r14
        mov esi, dword[r12]
        add r12, 64
        add rsi, rax
        call same
        test eax, eax
        je objtool_LBB18_877
        jmp objtool_LBB18_440
objtool_LBB18_879:
        mov eax, dword[used]
        mov rcx, qword[rbp - 48]
        sub rax, qword[rcx]
        mov rcx, qword[rbp - 72]
        mov rdx, qword[rbp - 144]
        mov qword[rcx + rdx + 32], rax
        push 1
        pop rax
        mov qword[rbp - 48], rax
objtool_LBB18_880:
        mov eax, dword[rbp - 96]
        cmp qword[rbp - 48], rax
        jae objtool_LBB18_940
        mov rax, qword[new_index]
        mov rcx, qword[rbp - 48]
        mov ebx, dword[rax + 4*rcx]
        test rbx, rbx
        je objtool_LBB18_892
        mov eax, dword[strtab]
        cmp qword[rbp - 48], rax
        je objtool_LBB18_892
        mov eax, dword[shstrings]
        cmp qword[rbp - 48], rax
        je objtool_LBB18_892
        mov r14, qword[new_sections]
        shl rbx, 6
        mov eax, dword[r14 + rbx + 4]
        cmp eax, 8
        je objtool_LBB18_887
        mov edi, 0
        cmp eax, 1879002115
        je objtool_LBB18_888
        mov rdi, qword[r14 + rbx + 32]
        jmp objtool_LBB18_888
objtool_LBB18_887:
        xor edi, edi
objtool_LBB18_888:
        mov rsi, qword[r14 + rbx + 48]
        call reserve
        test eax, eax
        js objtool_LBB18_440
        mov r12d, eax
        mov eax, eax
        mov qword[r14 + rbx + 24], rax
        add rax, qword[result_bytes]
        mov qword[rbp - 56], rax
        mov eax, dword[symtab]
        cmp qword[rbp - 48], rax
        jne objtool_LBB18_893
        mov rsi, qword[new_symbols]
objtool_LBB18_891:
        mov rdx, qword[r14 + rbx + 32]
        mov rdi, qword[rbp - 56]
        call memcpy
objtool_LBB18_892:
        inc qword[rbp - 48]
        mov eax, dword[sec_count]
        mov dword[rbp - 96], eax
        jmp objtool_LBB18_880
objtool_LBB18_893:
        mov ecx, dword[shndx]
        cmp qword[rbp - 48], rcx
        jne objtool_LBB18_897
        mov rcx, qword[r14 + rbx + 32]
        xor edx, edx
objtool_LBB18_895:
        cmp rcx, rdx
        je objtool_LBB18_903
        mov rsi, qword[rbp - 56]
        mov byte[rsi + rdx], 0
        inc rdx
        jmp objtool_LBB18_895
objtool_LBB18_897:
        lea rax, [r14 + rbx]
        add rax, 4
        mov eax, dword[rax]
        cmp eax, 1879002115
        je objtool_LBB18_914
        cmp eax, 17
        je objtool_LBB18_921
        cmp eax, 4
        jne objtool_LBB18_927
        mov rax, qword[payload]
        mov rcx, qword[rbp - 48]
        mov r12, qword[rax + 8*rcx]
        add rbx, r14
        add rbx, 32
        xor r14d, r14d
        mov r13, qword[sym_index]
        xor eax, eax
objtool_LBB18_901:
        mov r15d, eax
        mov rax, qword[rbx]
        xor edx, edx
        push 24
        pop rcx
        div rcx
        cmp rax, r15
        jbe objtool_LBB18_892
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
        jmp objtool_LBB18_901
objtool_LBB18_903:
        mov rcx, qword[payload]
        mov rax, qword[rcx + 8*rax]
        mov qword[rbp - 96], rax
        mov r14d, dword[symcount]
        mov rbx, qword[sym_index]
        mov r15, qword[new_symbols]
        mov rax, qword[new_index]
        mov qword[rbp - 80], rax
        push 1
        pop r12
objtool_LBB18_904:
        cmp r12, r14
        jae objtool_LBB18_909
        mov r13d, dword[rbx + 4*r12]
        test r13, r13
        je objtool_LBB18_908
        imul rax, r13, 24
        cmp word[r15 + rax + 6], -1
        jne objtool_LBB18_908
        shl r13d, 2
        mov rdi, qword[rbp - 96]
        mov esi, r12d
        call symbol_section
        mov eax, eax
        mov rcx, qword[rbp - 80]
        mov eax, dword[rcx + 4*rax]
        mov rcx, qword[rbp - 56]
        mov dword[rcx + r13], eax
objtool_LBB18_908:
        inc r12
        jmp objtool_LBB18_904
objtool_LBB18_909:
        mov eax, dword[add_count]
        imul rax, rax, 48
        xor ecx, ecx
objtool_LBB18_910:
        cmp rax, rcx
        je objtool_LBB18_892
        lea rdx, [additions]
        mov edx, dword[rcx + rdx + 36]
        cmp edx, 65280
        jb objtool_LBB18_913
        lea rsi, [additions]
        mov esi, dword[rcx + rsi + 44]
        shl esi, 2
        mov rdi, qword[rbp - 56]
        mov dword[rdi + rsi], edx
objtool_LBB18_913:
        add rcx, 48
        jmp objtool_LBB18_910
objtool_LBB18_914:
        mov rax, qword[payload]
        mov rcx, qword[rbp - 48]
        mov rax, qword[rax + 8*rcx]
        mov qword[rbp - 320], rax
        add r14, rbx
        add r14, 32
        mov rbx, qword[r14]
        add rbx, rax
objtool_LBB18_915:
        cmp rax, rbx
        jae objtool_LBB18_939
        mov r15, qword[sym_index]
        lea rdi, [rbp - 320]
        mov rsi, rbx
        call addrsig_next
        mov eax, eax
        mov r15d, dword[r15 + 4*rax]
objtool_LBB18_917:
        test r15d, r15d
        je objtool_LBB18_920
        push 1
        pop rdi
        mov rsi, rdi
        call reserve
        test eax, eax
        js objtool_LBB18_440
        mov ecx, r15d
        and ecx, 127
        xor edx, edx
        cmp r15d, 127
        seta dl
        shl edx, 7
        or edx, ecx
        mov rcx, qword[result_bytes]
        mov eax, eax
        mov byte[rcx + rax], dl
        shr r15d, 7
        jmp objtool_LBB18_917
objtool_LBB18_920:
        mov rax, qword[rbp - 320]
        jmp objtool_LBB18_915
objtool_LBB18_921:
        mov rax, qword[sym_index]
        mov ecx, dword[r14 + rbx + 44]
        mov eax, dword[rax + 4*rcx]
        mov dword[r14 + rbx + 44], eax
        test eax, eax
        je objtool_LBB18_440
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
objtool_LBB18_923:
        mov esi, esi
        mov edi, edx
        cmp qword[rax], rsi
        jbe objtool_LBB18_936
        mov r8, qword[rbp - 48]
        mov r8, qword[r12 + 8*r8]
        mov r8d, dword[r8 + rsi]
        mov r8d, dword[rcx + 4*r8]
        test r8d, r8d
        je objtool_LBB18_926
        mov r9, qword[rbp - 56]
        mov dword[r9 + rdi], r8d
        add edx, 4
objtool_LBB18_926:
        add esi, 4
        jmp objtool_LBB18_923
objtool_LBB18_927:
        cmp dword[reverse_group], 0
        jne objtool_LBB18_930
        cmp dword[stride], 0
        jne objtool_LBB18_930
        test byte[padding], 1
        je objtool_LBB18_937
objtool_LBB18_930:
        cmp eax, 1
        jne objtool_LBB18_937
        mov ecx, dword[original_count]
        cmp qword[rbp - 48], rcx
        jae objtool_LBB18_937
        mov rax, qword[payload]
        mov r15, qword[rbp - 48]
        mov rsi, qword[rax + 8*r15]
        mov rax, qword[sections]
        shl r15, 6
        mov edx, dword[rax + r15 + 32]
        mov rdi, qword[rbp - 56]
        call copy_bytes
        mov rax, qword[sections]
        mov edi, dword[rax + r15 + 32]
        call byte_size
        mov eax, eax
        mov rcx, qword[r14 + rbx + 32]
        cmp rcx, rax
        jbe objtool_LBB18_892
        mov dl, byte[gap_byte]
objtool_LBB18_934:
        cmp rcx, rax
        je objtool_LBB18_892
        mov rsi, qword[rbp - 56]
        mov byte[rsi + rax], dl
        inc rax
        jmp objtool_LBB18_934
objtool_LBB18_936:
        cmp qword[r14 + rbx + 32], rdi
        je objtool_LBB18_892
        jmp objtool_LBB18_440
objtool_LBB18_937:
        cmp eax, 8
        je objtool_LBB18_892
        mov rax, qword[payload]
        mov rcx, qword[rbp - 48]
        mov rsi, qword[rax + 8*rcx]
        jmp objtool_LBB18_891
objtool_LBB18_939:
        mov eax, dword[used]
        sub eax, r12d
        mov qword[r14], rax
        jmp objtool_LBB18_892
objtool_LBB18_940:
        mov rbx, qword[rbp - 152]
        shl ebx, 6
        push 8
        pop rsi
        mov rdi, rbx
        call reserve
        test eax, eax
        js objtool_LBB18_440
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
        jne objtool_LBB18_943
        mov dword[r12 + 40], eax
objtool_LBB18_943:
        xor eax, eax
        mov rcx, qword[rbp - 152]
        cmp ecx, 65280
        cmovb eax, ecx
        mov word[hdr+60], ax
        test ax, ax
        jne objtool_LBB18_945
        mov eax, dword[rbp - 152]
        mov qword[r12 + 32], rax
objtool_LBB18_945:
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
        jmp objtool_LBB18_243
objtool_LBB18_946:
        mov eax, dword[rbp - 88]
        mov qword[rbp - 160], rax
        xor eax, eax
objtool_LBB18_947:
        mov qword[rbp - 80], rax
        mov rax, qword[rbp - 80]
        cmp eax, dword[rbp - 96]
        jae objtool_LBB18_980
        mov rbx, qword[rbp - 80]
        mov rax, qword[rbp - 72]
        imul ebx, eax
        add rbx, qword[rbp - 112]
        cmp rax, 20
        jne objtool_LBB18_950
        mov eax, dword[rbx + 12]
        jmp objtool_LBB18_951
objtool_LBB18_950:
        movzx eax, word[rbx + 12]
objtool_LBB18_951:
        mov dword[rbp - 136], eax
        mov rax, qword[rbp - 56]
        movzx eax, byte[rbx + rax]
        mov qword[rbp - 88], rax
        mov rax, qword[sym_index]
        mov ecx, dword[rbp - 80]
        mov r13d, dword[rax + 4*rcx]
        cmp r13d, dword[rbp - 168]
        jae objtool_LBB18_977
        mov rax, qword[rbp - 48]
        mov r14b, byte[rbx + rax]
        mov rax, qword[result_bytes]
        add rax, qword[rbp - 160]
        mov rcx, qword[rbp - 72]
        imul r13d, ecx
        add r13, rax
        mov r15, qword[rbp - 88]
        lea edx, [r15 + 1]
        imul edx, ecx
        mov rdi, r13
        mov rsi, rbx
        call memcpy
        mov rdi, rbx
        mov rsi, qword[rbp - 144]
        mov rdx, qword[rbp - 104]
        lea rcx, [rbp - 320]
        call coff_symbol
        mov r12, rax
        mov rdi, rax
        call output_name
        mov rbx, rax
        test r15d, r15d
        setne al
        mov byte[rbp - 152], r14b
        cmp r14b, 3
        sete r15b
        and r15b, al
        mov eax, dword[rbp - 136]
        mov qword[rbp - 128], rax
        cmp r15b, 1
        jne objtool_LBB18_955
        cmp qword[symbol_prefix], 0
        jne objtool_LBB18_955
        push 6
        pop rdi
        mov rsi, r12
        call find_rule
        test rax, rax
        je objtool_LBB18_978
objtool_LBB18_955:
        xor esi, esi
objtool_LBB18_956:
        test rbx, rbx
        je objtool_LBB18_675
        mov rdi, r13
        mov rdx, rbx
        mov rcx, qword[rbp - 64]
        xor r8d, r8d
        call coff_put_name
        test eax, eax
        je objtool_LBB18_675
        cmp byte[rbp - 88], 0
        je objtool_LBB18_962
        cmp byte[rbp - 152], 105
        jne objtool_LBB18_962
        mov rax, qword[sym_index]
        mov rcx, qword[rbp - 72]
        mov ecx, dword[r13 + rcx]
        mov eax, dword[rax + 4*rcx]
        cmp eax, dword[rbp - 168]
        jae objtool_LBB18_675
        mov rcx, qword[rbp - 72]
        mov dword[r13 + rcx], eax
objtool_LBB18_962:
        cmp dword[rbp - 136], 0
        je objtool_LBB18_977
        mov ecx, dword[original_count]
        cmp dword[rbp - 136], ecx
        jae objtool_LBB18_977
        mov rax, qword[coff_index]
        mov rdx, qword[rbp - 128]
        mov edx, dword[rax + 4*rdx]
        cmp dword[rbp - 72], 20
        jne objtool_LBB18_966
        mov esi, edx
        shr esi, 16
        mov byte[r13 + 14], sil
        mov esi, edx
        shr esi, 24
        mov byte[r13 + 15], sil
objtool_LBB18_966:
        mov word[r13 + 12], dx
        test r15b, r15b
        je objtool_LBB18_977
        mov edx, dword[coff_header]
        add rdx, qword[result_bytes]
        mov rsi, qword[rbp - 128]
        imul esi, dword[rax + 4*rsi], 40
        add esi, -40
        movzx edx, word[rsi + rdx + 32]
        mov rsi, qword[rbp - 72]
        mov word[r13 + rsi + 4], dx
        movzx edx, word[r13 + rsi + 12]
        cmp rsi, 20
        jne objtool_LBB18_969
        mov rsi, qword[rbp - 72]
        movzx esi, word[r13 + rsi + 16]
        shl esi, 16
        or edx, esi
objtool_LBB18_969:
        mov rsi, qword[rbp - 72]
        mov sil, byte[r13 + rsi + 14]
        cmp sil, 5
        je objtool_LBB18_971
        cmp edx, dword[rbp - 136]
        jne objtool_LBB18_977
objtool_LBB18_971:
        test edx, edx
        je objtool_LBB18_675
        cmp edx, ecx
        jae objtool_LBB18_675
        cmp edx, dword[rbp - 136]
        sete dil
        cmp sil, 5
        sete sil
        mov ecx, edx
        mov edx, dword[rax + 4*rcx]
        test edx, edx
        je objtool_LBB18_675
        and sil, dil
        jne objtool_LBB18_675
        mov rsi, qword[rbp - 72]
        mov word[r13 + rsi + 12], dx
        cmp rsi, 20
        jne objtool_LBB18_977
        movzx eax, word[rax + 4*rcx + 2]
        mov rcx, qword[rbp - 72]
        mov word[r13 + rcx + 16], ax
objtool_LBB18_977:
        mov rax, qword[rbp - 80]
        mov rcx, qword[rbp - 88]
        add eax, ecx
        inc eax
        jmp objtool_LBB18_947
objtool_LBB18_978:
        mov rax, qword[coff_original]
        mov rcx, qword[rbp - 128]
        mov rsi, qword[rax + 8*rcx]
        mov rdi, r12
        call same
        test eax, eax
        je objtool_LBB18_955
        mov rax, qword[names]
        mov rcx, qword[rbp - 128]
        mov rbx, qword[rax + 8*rcx]
        mov edi, dword[rbp - 136]
        call prefix_for
        mov rsi, rax
        jmp objtool_LBB18_956
objtool_LBB18_980:
        mov rax, qword[result_bytes]
        mov rsi, qword[rbp - 64]
        mov ecx, esi
        mov edx, dword[used]
        sub edx, esi
        mov dword[rax + rcx], edx
        jmp objtool_LBB18_243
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
        jne objtool_LBB19_7
        xor r12d, r12d
        mov r15d, 16384
objtool_LBB19_2:
        mov r13d, ebx
        sub r13d, r12d
        jbe objtool_LBB19_5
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
        je objtool_LBB19_2
        jmp objtool_LBB19_4
objtool_LBB19_5:
        push 11
        pop rdi
        push 8
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call object_call
        test rax, rax
        je objtool_LBB19_6
objtool_LBB19_4:
        xor r15d, r15d
        push 11
        pop rdi
        push 9
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call object_call
objtool_LBB19_7:
        mov eax, r15d
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
objtool_LBB19_6:
        push 1
        pop r15
        jmp objtool_LBB19_7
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
        jne objtool_LBB20_2
        push 1
        pop rax
        jmp objtool_LBB20_3
objtool_LBB20_2:
        mov rcx, rax
        mov rdx, qword[rbp - 56]
        and edx, 17
        xor eax, eax
        or rcx, rdx
        sete al
objtool_LBB20_3:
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
        je objtool_LBB21_6
        cmp byte[r14 + 1], 58
        jne objtool_LBB21_5
        xor r15d, r15d
        cmp al, 48
        je objtool_LBB21_4
        mov byte[rbx], al
        mov byte[rbx + 1], 58
        push 2
        pop r15
objtool_LBB21_4:
        add r14, 2
        jmp objtool_LBB21_12
objtool_LBB21_5:
        xor r15d, r15d
        cmp al, 47
        je objtool_LBB21_12
objtool_LBB21_6:
        cmp byte[obj_cwd], 0
        jne objtool_LBB21_8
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
        jle objtool_LBB21_37
objtool_LBB21_8:
        lea r15, [obj_cwd]
        lea rsi, [objtool_L_str_116]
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
objtool_LBB21_9:
        sub rax, 1
        jb objtool_LBB21_10
        dec r15d
        cmp byte[rbx + r12 - 1], 47
        mov r12, rax
        je objtool_LBB21_9
        jmp objtool_LBB21_12
objtool_LBB21_10:
        xor r15d, r15d
objtool_LBB21_12:
        mov rdx, r14
objtool_LBB21_13:
        mov r14, rdx
objtool_LBB21_14:
        movzx ecx, byte[r14]
        cmp ecx, 47
        jne objtool_LBB21_15
        inc r14
        jmp objtool_LBB21_14
objtool_LBB21_15:
        mov eax, r15d
        test ecx, ecx
        je objtool_LBB21_34
        xor r12d, r12d
        mov edx, ecx
objtool_LBB21_17:
        test dl, dl
        je objtool_LBB21_20
        movzx edx, dl
        cmp edx, 47
        je objtool_LBB21_20
        mov dl, byte[r14 + r12 + 1]
        inc r12
        jmp objtool_LBB21_17
objtool_LBB21_20:
        cmp r12d, 1
        jne objtool_LBB21_21
        lea rdx, [r14 + r12]
        cmp cl, 46
        je objtool_LBB21_13
        jmp objtool_LBB21_30
objtool_LBB21_21:
        cmp r12d, 2
        jne objtool_LBB21_30
        cmp cl, 46
        jne objtool_LBB21_30
        cmp byte[r14 + 1], 46
        jne objtool_LBB21_30
objtool_LBB21_24:
        test rax, rax
        je objtool_LBB21_25
        dec rax
        mov ecx, eax
        movzx ecx, byte[rbx + rcx]
        cmp ecx, 58
        je objtool_LBB21_28
        cmp ecx, 47
        jne objtool_LBB21_24
objtool_LBB21_28:
        lea r15d, [rax + 1]
        cmp cl, 47
        cmove r15d, eax
        jmp objtool_LBB21_33
objtool_LBB21_30:
        lea ecx, [r15 + r12]
        add ecx, -4095
        cmp ecx, -4096
        jb objtool_LBB21_31
        lea edi, [r15 + 1]
        mov byte[rbx + rax], 47
        add rdi, rbx
        mov edx, r12d
        mov rsi, r14
        call memcpy
        add r15d, r12d
        inc r15d
objtool_LBB21_33:
        add r14, r12
        jmp objtool_LBB21_12
objtool_LBB21_25:
        xor r15d, r15d
        jmp objtool_LBB21_33
objtool_LBB21_34:
        xor ecx, ecx
objtool_LBB21_35:
        cmp rax, rcx
        je objtool_LBB21_36
        mov dl, byte[rbx + rcx]
        lea esi, [rdx - 97]
        cmp sil, 25
        ja objtool_LBB21_40
        add dl, -32
        mov byte[rbx + rcx], dl
objtool_LBB21_40:
        inc rcx
        jmp objtool_LBB21_35
objtool_LBB21_36:
        mov byte[rbx + rax], 0
        xor r12d, r12d
        test r15d, r15d
        setne r12b
objtool_LBB21_37:
        mov eax, r12d
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
objtool_LBB21_31:
        xor r12d, r12d
        jmp objtool_LBB21_37
distinct:
        push rbp
        mov rbp, rsp
        lea rsi, [path_b]
        call normalize
        test eax, eax
        je objtool_LBB22_1
        lea rdi, [path_a]
        lea rsi, [path_b]
        call same
        xor eax, 1
        jmp objtool_LBB22_3
objtool_LBB22_1:
        xor eax, eax
objtool_LBB22_3:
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
        je objtool_LBB23_1
        cmp r14, r15
        je objtool_LBB23_7
        push 48
        pop rdx
        mov rdi, r14
        mov rsi, r15
        call memcpy
        jmp objtool_LBB23_7
objtool_LBB23_1:
        xor eax, eax
objtool_LBB23_2:
        cmp rax, 48
        je objtool_LBB23_4
        mov byte[r14 + rax], 32
        inc rax
        jmp objtool_LBB23_2
objtool_LBB23_4:
        mov byte[r14], 47
objtool_LBB23_7:
        test r15, r15
        je objtool_LBB23_9
        test byte[deterministic], 1
        je objtool_LBB23_13
objtool_LBB23_9:
        xor eax, eax
objtool_LBB23_10:
        cmp rax, 32
        je objtool_LBB23_12
        mov byte[r14 + rax + 16], 32
        inc rax
        jmp objtool_LBB23_10
objtool_LBB23_12:
        mov al, 48
        mov byte[r14 + 34], al
        mov byte[r14 + 28], al
        mov byte[r14 + 16], al
        lea rdi, [r14 + 40]
        lea rsi, [objtool_L_str_131]
        push 6
        pop rdx
        call memcpy
objtool_LBB23_13:
        lea rdi, [r14 + 48]
        xor eax, eax
objtool_LBB23_14:
        cmp rax, 10
        je objtool_LBB23_16
        mov byte[rdi + rax], 32
        inc rax
        jmp objtool_LBB23_14
objtool_LBB23_16:
        mov word[r14 + 58], 2656
        test bl, 1
        je objtool_LBB23_18
        lea eax, [rbx + 60]
        mov byte[r14 + rax], 10
objtool_LBB23_18:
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
        jb objtool_LBB24_4
        push rbp
        mov rbp, rsp
        mov rcx, qword[source_bytes]
        cmp dword[rcx], -65536
        jne objtool_LBB24_3
        xor eax, eax
        cmp word[rcx + 4], 2
        setae al
objtool_LBB24_3:
        pop rbp
objtool_LBB24_4:
        ret
ar_decimal:
        push rbp
        mov rbp, rsp
        push 1
        pop r8
        push 10
        pop rcx
        mov eax, esi
objtool_LBB25_1:
        cmp eax, 9
        jbe objtool_LBB25_2
        inc r8d
        xor edx, edx
        div ecx
        jmp objtool_LBB25_1
objtool_LBB25_2:
        mov r8d, r8d
        mov r9, r8
objtool_LBB25_3:
        sub r9, 1
        jb objtool_LBB25_5
        mov eax, esi
        xor edx, edx
        div ecx
        or dl, 48
        mov byte[rdi + r8 - 1], dl
        mov r8, r9
        mov esi, eax
        jmp objtool_LBB25_3
objtool_LBB25_5:
        pop rbp
        ret
ar_number:
        push rbp
        mov rbp, rsp
        mov eax, edx
        mov esi, esi
        xor r8d, r8d
        xor r9d, r9d
objtool_LBB26_1:
        cmp rsi, r8
        je objtool_LBB26_4
        movzx r10d, byte[rdi + r8]
        lea r11d, [r10 - 48]
        cmp r11d, edx
        jae objtool_LBB26_5
        imul r9, rax
        inc r8
        add r9, r10
        add r9, -48
        jmp objtool_LBB26_1
objtool_LBB26_4:
        mov r8d, esi
objtool_LBB26_5:
        test rcx, rcx
        je objtool_LBB26_9
        xor eax, eax
        test r8d, r8d
        je objtool_LBB26_13
        cmp r9, 67108864
        ja objtool_LBB26_13
        mov dword[rcx], r9d
objtool_LBB26_9:
        mov ecx, r8d
        push 1
        pop rax
objtool_LBB26_10:
        cmp rcx, rsi
        jae objtool_LBB26_13
        cmp byte[rdi + rcx], 32
        lea rcx, [rcx + 1]
        je objtool_LBB26_10
        xor eax, eax
objtool_LBB26_13:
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
        jne objtool_LBB27_1
        mov rdi, r14
        mov rsi, rbx
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        jmp starts
objtool_LBB27_1:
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
        jb objtool_LBB28_11
        mov ecx, esi
        movzx edx, byte[rdi + rcx - 1]
        cmp edx, 32
        je objtool_LBB28_11
        cmp edx, 46
        je objtool_LBB28_11
        xor edx, edx
        mov rax, 35184372090881
objtool_LBB28_4:
        cmp rcx, rdx
        je objtool_LBB28_10
        mov sil, byte[rdi + rdx]
        cmp sil, 32
        jb objtool_LBB28_10
        movzx esi, sil
        lea r8d, [rsi - 47]
        cmp r8d, 45
        ja objtool_LBB28_7
        bt rax, r8
        jb objtool_LBB28_10
objtool_LBB28_7:
        cmp esi, 127
        je objtool_LBB28_10
        inc rdx
        jmp objtool_LBB28_4
objtool_LBB28_10:
        xor eax, eax
        cmp rdx, rcx
        setae al
objtool_LBB28_11:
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
        jb objtool_LBB29_18
        mov ebx, edi
        mov rdi, qword[archive]
        mov qword[rbp - 64], rdi
        mov esi, r14d
        mov edx, ebx
        call ar_read
        sub r12d, eax
        jb objtool_LBB29_18
        mov ecx, eax
        xor r13d, r13d
        xor edx, edx
        div r15d
        test edx, edx
        je objtool_LBB29_3
objtool_LBB29_18:
        mov eax, r13d
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
objtool_LBB29_3:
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
        jb objtool_LBB29_18
        cmp eax, 7
        ja objtool_LBB29_18
        mov eax, r15d
        mov rcx, qword[rbp - 64]
        add rcx, rax
        mov qword[rbp - 64], rcx
        mov rdx, qword[rbp - 56]
        add rdx, rcx
        test esi, esi
        je objtool_LBB29_7
        lea eax, [rsi - 1]
        cmp byte[rdx + rax], 0
        jne objtool_LBB29_18
objtool_LBB29_7:
        mov eax, esi
        mov ecx, r12d
objtool_LBB29_8:
        cmp rax, rcx
        jae objtool_LBB29_9
        cmp byte[rdx + rax], 0
        lea rax, [rax + 1]
        je objtool_LBB29_8
        jmp objtool_LBB29_18
objtool_LBB29_9:
        mov qword[rbp - 72], rsi
        mov qword[rbp - 56], rdx
        xor ecx, ecx
objtool_LBB29_10:
        mov r12d, ecx
        cmp ecx, dword[rbp - 44]
        jae objtool_LBB29_16
        mov r13d, r12d
        mov rax, qword[rbp - 80]
        lea rdi, [rax + r13]
        mov esi, r14d
        mov edx, ebx
        call ar_read
        cmp eax, dword[rbp - 72]
        jae objtool_LBB29_16
        mov ecx, eax
        mov rdx, qword[rbp - 56]
        cmp byte[rdx + rcx], 0
        je objtool_LBB29_16
        test eax, eax
        je objtool_LBB29_15
        dec eax
        mov rcx, qword[rbp - 56]
        cmp byte[rcx + rax], 0
        jne objtool_LBB29_16
objtool_LBB29_15:
        add r13, qword[rbp - 64]
        mov rdi, r13
        mov esi, r14d
        mov edx, ebx
        call ar_read
        mov edi, eax
        call ar_target
        lea ecx, [r12 + r15]
        test eax, eax
        jne objtool_LBB29_10
objtool_LBB29_16:
        xor r13d, r13d
        cmp r12d, dword[rbp - 44]
        setae r13b
        jmp objtool_LBB29_18
ar_read:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov r14d, esi
        mov rbx, rdi
        test edx, edx
        je objtool_LBB30_4
        cmp r14d, 8
        jne objtool_LBB30_7
        cmp dword[rbx + 4], 0
        jne objtool_LBB30_3
objtool_LBB30_7:
        mov eax, dword[rbx]
        jmp objtool_LBB30_8
objtool_LBB30_4:
        cmp r14d, 8
        jne objtool_LBB30_6
        mov rdi, rbx
        call ar_word
        test eax, eax
        je objtool_LBB30_6
objtool_LBB30_3:
        push -1
        pop rax
objtool_LBB30_8:
        pop rbx
        pop r14
        pop rbp
        ret
objtool_LBB30_6:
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
objtool_LBB31_1:
        cmp edx, eax
        jae objtool_LBB31_5
        lea r8d, [rax + rdx]
        shr r8d, 1
        imul r9, r8, 36
        cmp dword[r9 + rcx + 76], edi
        jb objtool_LBB31_3
        mov eax, r8d
        jmp objtool_LBB31_1
objtool_LBB31_3:
        inc r8d
        mov edx, r8d
        jmp objtool_LBB31_1
objtool_LBB31_5:
        xor eax, eax
        cmp edx, esi
        je objtool_LBB31_8
        mov edx, edx
        imul rdx, rdx, 36
        cmp dword[rdx + rcx + 76], edi
        jne objtool_LBB31_8
        mov byte[rdx + rcx + 109], 1
        push 1
        pop rax
objtool_LBB31_8:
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
objtool_LBB33_1:
        dec r12d
        cmp r12d, -1
        je objtool_LBB33_2
        mov rdi, r14
        mov esi, r12d
        mov edx, r15d
        mov rcx, rbx
        call ar_sift
        jmp objtool_LBB33_1
objtool_LBB33_2:
        mov r15d, r15d
objtool_LBB33_3:
        cmp r15, 2
        jb objtool_LBB33_5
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
        jmp objtool_LBB33_3
objtool_LBB33_5:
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
        ja objtool_LBB36_5
        mov ecx, dword[r15]
        cmp rcx, 8388608
        je objtool_LBB36_5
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
        je objtool_LBB36_4
        mov edi, dword[rbx]
        add rdi, r15
        lea rsi, [objtool_L_str_140]
        push 6
        pop rdx
        call memcpy
objtool_LBB36_4:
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
objtool_LBB36_5:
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
        je objtool_LBB37_2
        mov rbx, rcx
        push 8
        pop rdx
        mov rdi, rcx
        mov rsi, rax
        call memcpy
        mov byte[rbx + 8], 0
        jmp objtool_LBB37_3
objtool_LBB37_2:
        mov eax, dword[rax + 4]
        add rsi, rax
        xor ecx, ecx
        cmp eax, edx
        cmovae rsi, rcx
        cmp eax, 4
        cmovb rsi, rcx
        mov rbx, rsi
objtool_LBB37_3:
        mov rax, rbx
        add rsp, 8
        pop rbx
        pop rbp
        ret
ar_store:
        push rbp
        mov rbp, rsp
        test edx, edx
        je objtool_LBB38_3
        mov dword[rdi], ecx
        cmp esi, 8
        jne objtool_LBB38_6
        and dword[rdi + 4], 0
        jmp objtool_LBB38_6
objtool_LBB38_3:
        cmp esi, 8
        jne objtool_LBB38_5
        and dword[rdi], 0
objtool_LBB38_5:
        mov eax, esi
        bswap ecx
        mov dword[rdi + rax - 4], ecx
objtool_LBB38_6:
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
        jne objtool_LBB39_2
        test eax, eax
        je objtool_LBB39_3
objtool_LBB39_2:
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
objtool_LBB39_3:
        imul edi, ebx, 161
        call section_workspace
        test eax, eax
        je objtool_LBB39_4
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
objtool_LBB39_6:
        cmp rdi, 64
        je objtool_LBB39_8
        mov byte[rsi + rdi], 0
        inc rdi
        jmp objtool_LBB39_6
objtool_LBB39_8:
        lea rcx, [rcx + 8*rcx]
        xor esi, esi
objtool_LBB39_9:
        cmp rcx, rsi
        je objtool_LBB39_11
        mov byte[rdx + rsi], 0
        inc rsi
        jmp objtool_LBB39_9
objtool_LBB39_11:
        and qword[rax], 0
        push 1
        pop rax
        jmp objtool_LBB39_12
objtool_LBB39_4:
        xor eax, eax
objtool_LBB39_12:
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
        jb objtool_LBB40_5
        xor ebx, ebx
        cmp edi, 169449922
        ja objtool_LBB40_6
        mov rax, qword[section_workspace.large]
        test rax, rax
        jne objtool_LBB40_4
        mov edi, 169449922
        call workspace
        mov qword[section_workspace.large], rax
        test rax, rax
        je objtool_LBB40_6
objtool_LBB40_4:
        mov qword[sections], rax
objtool_LBB40_5:
        mov ebx, r14d
objtool_LBB40_6:
        mov eax, ebx
        pop rbx
        pop r14
        pop rbp
        ret
strings:
        xor eax, eax
        cmp dword[sec_count], edi
        jbe objtool_LBB41_6
        push rbp
        mov rbp, rsp
        mov rdx, qword[sections]
        mov ecx, edi
        mov rsi, rcx
        shl rsi, 6
        cmp dword[rdx + rsi + 4], 3
        jne objtool_LBB41_5
        mov rdx, qword[rdx + rsi + 32]
        test rdx, rdx
        je objtool_LBB41_5
        mov rsi, qword[payload]
        mov rcx, qword[rsi + 8*rcx]
        cmp byte[rcx], 0
        jne objtool_LBB41_5
        xor eax, eax
        cmp byte[rcx + rdx - 1], 0
        sete al
objtool_LBB41_5:
        pop rbp
objtool_LBB41_6:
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
        jae objtool_LBB42_2
        xor eax, eax
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
objtool_LBB42_2:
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
objtool_LBB43_1:
        cmp ecx, 21
        ja objtool_LBB43_2
        mov rdx, qword[rdi]
        cmp rdx, rsi
        jae objtool_LBB43_2
        lea r8, [rdx + 1]
        mov qword[rdi], r8
        movzx edx, byte[rdx]
        mov r8d, edx
        and r8d, 127
        shl r8d, cl
        or eax, r8d
        add ecx, 7
        test dl, dl
        js objtool_LBB43_1
        jmp objtool_LBB43_5
objtool_LBB43_2:
        xor eax, eax
objtool_LBB43_5:
        pop rbp
        ret
reloc_width:
        push rbp
        mov rbp, rsp
        lea eax, [rdi - 19]
        cmp eax, 5
        jb objtool_LBB44_21
        lea eax, [rdi - 27]
        cmp eax, 5
        jb objtool_LBB44_20
        lea eax, [rdi - 2]
        cmp eax, 3
        jb objtool_LBB44_21
        lea eax, [rdi - 6]
        cmp eax, 3
        jb objtool_LBB44_20
        lea eax, [rdi - 9]
        cmp eax, 3
        jb objtool_LBB44_21
        lea eax, [rdi - 16]
        cmp eax, 3
        jb objtool_LBB44_20
        lea eax, [rdi - 41]
        cmp eax, 3
        jb objtool_LBB44_21
        lea eax, [rdi - 12]
        cmp eax, 2
        jb objtool_LBB44_25
        lea eax, [rdi - 14]
        cmp eax, 2
        jb objtool_LBB44_24
        lea eax, [rdi - 24]
        cmp eax, 2
        jb objtool_LBB44_20
        lea eax, [rdi - 37]
        cmp eax, 2
        jb objtool_LBB44_20
        xor eax, eax
        test edi, edi
        je objtool_LBB44_23
        cmp edi, 1
        je objtool_LBB44_20
        cmp edi, 26
        je objtool_LBB44_21
        cmp edi, 32
        je objtool_LBB44_21
        cmp edi, 33
        je objtool_LBB44_20
        cmp edi, 34
        je objtool_LBB44_21
        cmp edi, 35
        je objtool_LBB44_23
        cmp edi, 36
        jne objtool_LBB44_26
        push 16
        jmp objtool_LBB44_22
objtool_LBB44_20:
        push 8
        jmp objtool_LBB44_22
objtool_LBB44_21:
        push 4
objtool_LBB44_22:
        pop rax
objtool_LBB44_23:
        pop rbp
        ret
objtool_LBB44_24:
        push 1
        jmp objtool_LBB44_22
objtool_LBB44_25:
        push 2
        jmp objtool_LBB44_22
objtool_LBB44_26:
        mov eax, 67108865
        jmp objtool_LBB44_23
symbol_section:
        mov eax, esi
        imul rax, rax, 24
        movzx eax, word[rdi + rax + 6]
        cmp ax, -1
        je objtool_LBB45_1
        xor ecx, ecx
        cmp ax, -256
        cmovae eax, ecx
        movzx eax, ax
        ret
objtool_LBB45_1:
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
        jne objtool_LBB46_11
        cmp byte[only], 1
        jne objtool_LBB46_3
        xor r14d, r14d
        xor edi, edi
        mov rsi, rbx
        call find_rule
        test rax, rax
        je objtool_LBB46_11
objtool_LBB46_3:
        lea rsi, [objtool_L_str_172]
        mov rdi, rbx
        call starts
        mov r14b, 1
        test eax, eax
        jne objtool_LBB46_8
        lea rsi, [objtool_L_str_173]
        mov rdi, rbx
        call starts
        test eax, eax
        jne objtool_LBB46_8
        lea rsi, [objtool_L_str_174]
        mov rdi, rbx
        call starts
        test eax, eax
        jne objtool_LBB46_8
        lea rsi, [objtool_L_str_184]
        mov rdi, rbx
        call same
        test eax, eax
        jne objtool_LBB46_8
        lea rsi, [objtool_L_str_185]
        mov rdi, rbx
        call same
        test eax, eax
        setne r14b
objtool_LBB46_8:
        mov r15d, dword[dwo]
        test r15d, r15d
        je objtool_LBB46_10
        lea rsi, [objtool_L_str_186]
        mov rdi, rbx
        call ends
        test eax, eax
        sete cl
        xor r14b, 1
        or r14b, cl
        cmp r15d, 2
        movzx r14d, r14b
        cmove r14d, eax
        jmp objtool_LBB46_11
objtool_LBB46_10:
        and r14b, byte[debug]
        xor r14b, 1
        movzx r14d, r14b
objtool_LBB46_11:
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
        je objtool_LBB47_8
        cmp qword[rcx + rdx + 32], 0
        je objtool_LBB47_8
        cmp byte[only], 0
        jne objtool_LBB47_4
        test byte[rcx + rdx + 8], 2
        je objtool_LBB47_8
objtool_LBB47_4:
        cmp dword[shstrings], edi
        je objtool_LBB47_8
        cmp dword[symtab], edi
        je objtool_LBB47_8
        cmp dword[strtab], edi
        je objtool_LBB47_8
        cmp dword[shndx], edi
        je objtool_LBB47_8
        mov rcx, qword[names]
        mov rdi, qword[rcx + 8*rax]
        pop rbp
        jmp selected
objtool_LBB47_8:
        xor eax, eax
        pop rbp
        ret
byte_size:
        push rbp
        mov rbp, rsp
        mov ecx, dword[reverse_group]
        test ecx, ecx
        je objtool_LBB48_3
        mov eax, edi
        xor edx, edx
        div ecx
        test edx, edx
        je objtool_LBB48_3
        lea rax, [objtool_L_str_189]
        mov qword[transform_error], rax
        mov edi, 67108865
        jmp objtool_LBB48_5
objtool_LBB48_3:
        mov ecx, dword[stride]
        test ecx, ecx
        je objtool_LBB48_5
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
objtool_LBB48_5:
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
        je objtool_LBB49_1
        mov r10d, dword[lane]
        mov r11d, dword[lane_width]
        mov ebx, dword[reverse_group]
objtool_LBB49_9:
        mov r14d, ecx
        sub r14d, r10d
        jbe objtool_LBB49_16
        cmp r11d, r14d
        cmovb r14d, r11d
        add r14d, r10d
        mov r8d, r10d
objtool_LBB49_11:
        cmp r8d, r14d
        jae objtool_LBB49_12
        mov edx, r8d
        test ebx, ebx
        je objtool_LBB49_15
        mov eax, r8d
        xor edx, edx
        div ebx
        lea eax, [rbx + r8]
        sub eax, edx
        not edx
        add edx, eax
objtool_LBB49_15:
        mov eax, edx
        mov al, byte[rsi + rax]
        mov byte[rdi], al
        inc rdi
        inc r8d
        jmp objtool_LBB49_11
objtool_LBB49_12:
        add r10d, r9d
        jmp objtool_LBB49_9
objtool_LBB49_1:
        mov eax, dword[reverse_group]
        test rax, rax
        je objtool_LBB49_17
        xor edx, edx
        push -1
        pop r8
objtool_LBB49_3:
        cmp edx, ecx
        jae objtool_LBB49_16
        mov r10, rax
        mov r9, rax
objtool_LBB49_5:
        sub r9, 1
        jb objtool_LBB49_6
        add r10d, r8d
        mov r10b, byte[rsi + r10]
        mov byte[rdi], r10b
        inc rdi
        mov r10, r9
        jmp objtool_LBB49_5
objtool_LBB49_6:
        add edx, eax
        add r8, rax
        jmp objtool_LBB49_3
objtool_LBB49_16:
        pop rbx
        pop r14
        pop rbp
        ret
objtool_LBB49_17:
        mov edx, ecx
        pop rbx
        pop r14
        pop rbp
        jmp memcpy
reserve:
        push -1
        pop rax
        cmp rsi, 67108864
        ja objtool_LBB50_7
        cmp rsi, 1
        adc rsi, 0
        mov ecx, dword[used]
        mov edx, 4294967295
        add rdx, rsi
        add rdx, rcx
        neg rsi
        and rsi, rdx
        cmp esi, 67108864
        ja objtool_LBB50_7
        mov edx, 67108864
        sub edx, esi
        cmp rdx, rdi
        jb objtool_LBB50_7
        push rbp
        mov rbp, rsp
        mov edx, ecx
        add rcx, qword[result_bytes]
        mov eax, esi
        sub eax, edx
        xor edx, edx
objtool_LBB50_4:
        cmp rax, rdx
        je objtool_LBB50_6
        mov byte[rcx + rdx], 0
        inc rdx
        jmp objtool_LBB50_4
objtool_LBB50_6:
        mov eax, esi
        add eax, edi
        mov dword[used], eax
        mov eax, esi
        pop rbp
objtool_LBB50_7:
        ret
relocation_table:
        push rbp
        mov rbp, rsp
        push rbx
        mov r11d, dword[rdx + 24]
        movzx ebx, word[rdx + 32]
        test byte[rdx + 39], 1
        jne objtool_LBB51_1
        test ebx, ebx
        je objtool_LBB51_13
objtool_LBB51_9:
        xor r10d, r10d
        cmp r11d, ecx
        jb objtool_LBB51_15
        sub esi, r11d
        jb objtool_LBB51_15
        xor r10d, r10d
        push 10
        pop rcx
        mov eax, esi
        xor edx, edx
        div ecx
        cmp ebx, eax
        jbe objtool_LBB51_14
        jmp objtool_LBB51_15
objtool_LBB51_1:
        mov eax, esi
        sub eax, r11d
        setb dl
        xor r10d, r10d
        cmp ebx, 65535
        jne objtool_LBB51_15
        cmp r11d, ecx
        jb objtool_LBB51_15
        test dl, dl
        jne objtool_LBB51_15
        cmp eax, 10
        jb objtool_LBB51_15
        mov ebx, dword[rdi + r11]
        cmp ebx, 65536
        jb objtool_LBB51_15
        cmp dword[rdi + r11 + 4], 0
        jne objtool_LBB51_15
        cmp word[rdi + r11 + 8], 0
        jne objtool_LBB51_15
        dec ebx
        add r11d, 10
        jmp objtool_LBB51_9
objtool_LBB51_13:
        xor ebx, ebx
objtool_LBB51_14:
        mov dword[r8], r11d
        mov dword[r9], ebx
        push 1
        pop r10
objtool_LBB51_15:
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
        je objtool_LBB52_1
        mov rbx, rdi
        cmp byte[rdi], 0
        je objtool_LBB52_8
        push 6
        pop rdi
        mov rsi, rbx
        call find_rule
        test rax, rax
        je objtool_LBB52_5
        mov rbx, qword[rax + 16]
objtool_LBB52_5:
        cmp qword[symbol_prefix], 0
        je objtool_LBB52_8
        mov rdi, rbx
        call length
        inc eax
        mov edi, dword[prefix_len]
        mov ecx, 67108864
        sub ecx, edi
        cmp eax, ecx
        jbe objtool_LBB52_7
objtool_LBB52_1:
        xor ebx, ebx
objtool_LBB52_8:
        mov rax, rbx
        pop rbx
        pop r14
        pop rbp
        ret
objtool_LBB52_7:
        mov r14, qword[name_buffer]
        add rdi, r14
        mov edx, eax
        mov rsi, rbx
        call memcpy
        mov rbx, r14
        jmp objtool_LBB52_8
reserve_name:
        push 1
        pop rax
        cmp byte[renaming], 1
        jne objtool_LBB53_14
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov rbx, rdi
        cmp byte[rdi], 0
        je objtool_LBB53_13
        push 6
        pop rdi
        mov rsi, rbx
        call find_rule
        test rax, rax
        je objtool_LBB53_4
        mov byte[rax + 44], 1
        movzx ecx, byte[rax + 45]
objtool_LBB53_11:
        mov dword[name_conflict], ecx
        jmp objtool_LBB53_12
objtool_LBB53_4:
        mov eax, dword[rule_count]
        xor r14d, r14d
        test eax, eax
        cmovle eax, r14d
        imul r12, rax, 48
        lea r15, [rules]
objtool_LBB53_5:
        cmp r12, r14
        je objtool_LBB53_9
        cmp dword[r14 + r15], 6
        jne objtool_LBB53_8
        mov rdi, qword[r14 + r15 + 16]
        mov rsi, rbx
        call same
        test eax, eax
        jne objtool_LBB53_10
objtool_LBB53_8:
        add r14, 48
        jmp objtool_LBB53_5
objtool_LBB53_9:
        mov ecx, dword[name_conflict]
objtool_LBB53_12:
        xor eax, eax
        test ecx, ecx
        sete al
objtool_LBB53_13:
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
objtool_LBB53_14:
        ret
objtool_LBB53_10:
        mov byte[r14 + r15 + 45], 1
        movzx ecx, byte[r14 + r15 + 44]
        jmp objtool_LBB53_11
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
        je objtool_LBB54_1
        mov rdi, r13
        call length
        mov r15d, eax
        jmp objtool_LBB54_3
objtool_LBB54_1:
        xor r15d, r15d
objtool_LBB54_3:
        mov rdi, r14
        call length
        mov r12d, eax
        xor eax, eax
objtool_LBB54_4:
        cmp rax, 8
        je objtool_LBB54_6
        mov byte[rbx + rax], 0
        inc rax
        jmp objtool_LBB54_4
objtool_LBB54_6:
        lea eax, [r12 + r15]
        cmp eax, 8
        ja objtool_LBB54_13
        cmp dword[rbp - 44], 0
        je objtool_LBB54_9
        test r15d, r15d
        mov rax, r13
        cmove rax, r14
        cmp byte[rax], 47
        jne objtool_LBB54_9
objtool_LBB54_13:
        mov rdi, r13
        mov rsi, r14
        call add_prefixed
        test eax, eax
        js objtool_LBB54_14
        mov ecx, eax
        sub ecx, dword[rbp - 48]
        cmp dword[rbp - 44], 0
        je objtool_LBB54_22
        push 1
        pop r8
        push 10
        pop rdi
        mov eax, ecx
objtool_LBB54_17:
        cmp eax, 9
        jbe objtool_LBB54_18
        inc r8d
        xor edx, edx
        div edi
        jmp objtool_LBB54_17
objtool_LBB54_9:
        test r15d, r15d
        je objtool_LBB54_10
        mov r15d, r15d
        mov rdi, rbx
        mov rsi, r13
        mov rdx, r15
        call memcpy
        jmp objtool_LBB54_12
objtool_LBB54_18:
        xor esi, esi
        cmp r8d, 8
        jae objtool_LBB54_24
        mov byte[rbx], 47
        mov r8d, r8d
        push 1
        pop rsi
        mov r9, r8
objtool_LBB54_20:
        sub r9, 1
        jb objtool_LBB54_24
        mov eax, ecx
        xor edx, edx
        div edi
        or dl, 48
        mov byte[rbx + r8], dl
        mov r8, r9
        mov ecx, eax
        jmp objtool_LBB54_20
objtool_LBB54_14:
        xor esi, esi
        jmp objtool_LBB54_24
objtool_LBB54_22:
        mov dword[rbx + 4], ecx
        jmp objtool_LBB54_23
objtool_LBB54_10:
        xor r15d, r15d
objtool_LBB54_12:
        add rbx, r15
        mov edx, r12d
        mov rdi, rbx
        mov rsi, r14
        call memcpy
objtool_LBB54_23:
        push 1
        pop rsi
objtool_LBB54_24:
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
        jbe objtool_LBB55_9
        cmp dword[shstrings], edi
        je objtool_LBB55_9
        cmp dword[symtab], edi
        je objtool_LBB55_9
        cmp dword[strtab], edi
        je objtool_LBB55_9
        cmp dword[shndx], edi
        je objtool_LBB55_9
        push rbp
        mov rbp, rsp
        mov rax, qword[alloc_prefix]
        test rax, rax
        je objtool_LBB55_7
        mov rcx, qword[sections]
        mov edx, edi
        shl rdx, 6
        test byte[rcx + rdx + 8], 2
        jne objtool_LBB55_8
objtool_LBB55_7:
        mov rax, qword[section_prefix]
objtool_LBB55_8:
        pop rbp
objtool_LBB55_9:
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
        je objtool_LBB56_6
        mov rbx, rdi
        cmp byte[rdi], 0
        je objtool_LBB56_6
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
        js objtool_LBB56_5
        mov r12d, eax
        mov rdi, r15
        call add_string
        test eax, eax
        js objtool_LBB56_5
        mov edi, r12d
        add rdi, qword[result_bytes]
        mov rsi, rbx
        mov rdx, r14
        call memcpy
        mov r13d, r12d
objtool_LBB56_5:
        mov eax, r13d
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
objtool_LBB56_6:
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
        js objtool_LBB57_2
        mov edi, r15d
        add rdi, qword[result_bytes]
        mov rsi, rbx
        mov rdx, r14
        call memcpy
objtool_LBB57_2:
        mov eax, r15d
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
symbol_name:
        cmp dword[input_format], 1
        jne objtool_LBB58_3
        mov eax, esi
        lea rcx, [resource_name]
        mov rax, qword[rcx + 8*rax]
        ret
objtool_LBB58_3:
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
        db 111,98,106,99,111,112,121,32,91,45,73,32,98,105,110,97,114,121,93,32,91,45,79,32,98,105,110,97,114,121,124,101,108,102,54,52,45,120,56,54,45,54,52,93,32,105,110,112,117,116,32,91,111,117,116,112,117,116,93,13,10,32,32,45,45,114,101,118,101,114,115,101,45,98,121,116,101,115,32,99,111,117,110,116,32,32,32,45,105,32,115,116,114,105,100,101,32,45,98,32,98,121,116,101,32,91,45,45,105,110,116,101,114,108,101,97,118,101,45,119,105,100,116,104,32,119,105,100,116,104,93,13,10,32,32,45,45,103,97,112,45,102,105,108,108,32,98,121,116,101,32,32,32,45,45,112,97,100,45,116,111,32,101,110,100,45,97,100,100,114,101,115,115,13,10,32,32,45,106,32,115,101,99,116,105,111,110,32,32,32,45,45,114,101,110,97,109,101,45,115,101,99,116,105,111,110,32,111,108,100,61,110,101,119,91,44,102,108,97,103,115,93,32,32,32,45,45,114,101,100,101,102,105,110,101,45,115,121,109,32,111,108,100,61,110,101,119,13,10,32,32,45,45,114,101,100,101,102,105,110,101,45,115,121,109,115,32,102,105,108,101,32,32,32,45,45,112,114,101,102,105,120,45,115,121,109,98,111,108,115,32,112,114,101,102,105,120,13,10,32,32,45,45,97,100,100,45,115,121,109,98,111,108,32,110,97,109,101,61,91,115,101,99,116,105,111,110,58,93,118,97,108,117,101,91,44,108,111,99,97,108,124,103,108,111,98,97,108,124,119,101,97,107,93,91,44,102,117,110,99,116,105,111,110,124,111,98,106,101,99,116,93,91,44,98,101,102,111,114,101,61,110,97,109,101,93,13,10,32,32,45,45,112,114,101,102,105,120,45,115,101,99,116,105,111,110,115,32,112,114,101,102,105,120,32,32,32,45,45,112,114,101,102,105,120,45,97,108,108,111,99,45,115,101,99,116,105,111,110,115,32,112,114,101,102,105,120,13,10,32,32,45,76,32,45,45,108,111,99,97,108,105,122,101,45,115,121,109,98,111,108,32,110,97,109,101,32,32,32,45,45,103,108,111,98,97,108,105,122,101,45,115,121,109,98,111,108,32,110,97,109,101,32,32,32,45,45,108,111,99,97,108,105,122,101,45,104,105,100,100,101,110,13,10,32,32,45,71,32,45,45,107,101,101,112,45,103,108,111,98,97,108,45,115,121,109,98,111,108,32,110,97,109,101,32,32,32,45,87,32,45,45,119,101,97,107,101,110,45,115,121,109,98,111,108,32,110,97,109,101,32,32,32,45,45,119,101,97,107,101,110,13,10,32,32,45,45,115,116,114,105,112,45,117,110,110,101,101,100,101,100,45,115,121,109,98,111,108,32,110,97,109,101,13,10,32,32,45,45,115,116,114,105,112,45,115,121,109,98,111,108,115,124,45,45,107,101,101,112,45,115,121,109,98,111,108,115,124,45,45,115,116,114,105,112,45,117,110,110,101,101,100,101,100,45,115,121,109,98,111,108,115,32,102,105,108,101,13,10,32,32,45,45,108,111,99,97,108,105,122,101,45,115,121,109,98,111,108,115,124,45,45,103,108,111,98,97,108,105,122,101,45,115,121,109,98,111,108,115,124,45,45,107,101,101,112,45,103,108,111,98,97,108,45,115,121,109,98,111,108,115,124,45,45,119,101,97,107,101,110,45,115,121,109,98,111,108,115,32,102,105,108,101,13,10,32,32,45,45,97,100,100,45,115,101,99,116,105,111,110,32,110,97,109,101,61,102,105,108,101,32,32,32,45,45,117,112,100,97,116,101,45,115,101,99,116,105,111,110,32,110,97,109,101,61,102,105,108,101,13,10,32,32,45,45,101,120,116,114,97,99,116,45,100,119,111,32,32,40,114,101,116,97,105,110,32,115,112,108,105,116,32,68,87,65,82,70,32,115,101,99,116,105,111,110,115,32,111,110,108,121,41,13,10,32,32,45,45,97,100,100,45,103,110,117,45,100,101,98,117,103,108,105,110,107,32,102,105,108,101,13,10,32,32,45,45,100,117,109,112,45,115,101,99,116,105,111,110,32,110,97,109,101,61,102,105,108,101,32,32,32,45,45,115,101,116,45,115,101,99,116,105,111,110,45,102,108,97,103,115,32,110,97,109,101,61,102,108,97,103,115,13,10,0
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
        db 45,45,103,97,112,45,102,105,108,108,0
objtool_L_str_38:
        db 45,45,112,97,100,45,116,111,0
objtool_L_str_39:
        db 45,45,114,101,118,101,114,115,101,45,98,121,116,101,115,0
objtool_L_str_40:
        db 45,45,98,121,116,101,0
objtool_L_str_41:
        db 45,45,105,110,116,101,114,108,101,97,118,101,45,119,105,100,116,104,0
objtool_L_str_42:
        db 45,45,105,110,116,101,114,108,101,97,118,101,0
objtool_L_str_43:
        db 52,0
objtool_L_str_44:
        db 45,45,114,101,110,97,109,101,45,115,101,99,116,105,111,110,0
objtool_L_str_45:
        db 45,45,115,101,116,45,115,101,99,116,105,111,110,45,102,108,97,103,115,0
objtool_L_str_46:
        db 45,45,114,101,100,101,102,105,110,101,45,115,121,109,0
objtool_L_str_47:
        db 45,45,114,101,100,101,102,105,110,101,45,115,121,109,115,0
objtool_L_str_48:
        db 45,45,115,116,114,105,112,45,115,121,109,98,111,108,115,0
objtool_L_str_49:
        db 45,45,107,101,101,112,45,115,121,109,98,111,108,115,0
objtool_L_str_50:
        db 45,45,115,116,114,105,112,45,117,110,110,101,101,100,101,100,45,115,121,109,98,111,108,115,0
objtool_L_str_51:
        db 45,45,108,111,99,97,108,105,122,101,45,115,121,109,98,111,108,115,0
objtool_L_str_52:
        db 45,45,103,108,111,98,97,108,105,122,101,45,115,121,109,98,111,108,115,0
objtool_L_str_53:
        db 45,45,107,101,101,112,45,103,108,111,98,97,108,45,115,121,109,98,111,108,115,0
objtool_L_str_54:
        db 45,45,119,101,97,107,101,110,45,115,121,109,98,111,108,115,0
objtool_L_str_55:
        db 45,45,112,114,101,102,105,120,45,115,121,109,98,111,108,115,0
objtool_L_str_56:
        db 45,45,112,114,101,102,105,120,45,115,101,99,116,105,111,110,115,0
objtool_L_str_57:
        db 45,45,112,114,101,102,105,120,45,97,108,108,111,99,45,115,101,99,116,105,111,110,115,0
objtool_L_str_58:
        db 45,45,108,111,99,97,108,105,122,101,45,115,121,109,98,111,108,0
objtool_L_str_59:
        db 45,45,103,108,111,98,97,108,105,122,101,45,115,121,109,98,111,108,0
objtool_L_str_60:
        db 45,45,107,101,101,112,45,103,108,111,98,97,108,45,115,121,109,98,111,108,0
objtool_L_str_61:
        db 45,45,119,101,97,107,101,110,45,115,121,109,98,111,108,0
objtool_L_str_62:
        db 45,45,115,116,114,105,112,45,117,110,110,101,101,100,101,100,45,115,121,109,98,111,108,0
objtool_L_str_63:
        db 45,45,97,100,100,45,115,101,99,116,105,111,110,0
objtool_L_str_64:
        db 45,45,97,100,100,45,115,121,109,98,111,108,0
objtool_L_str_65:
        db 45,45,97,100,100,45,103,110,117,45,100,101,98,117,103,108,105,110,107,0
objtool_L_str_66:
        db 45,45,117,112,100,97,116,101,45,115,101,99,116,105,111,110,0
objtool_L_str_67:
        db 45,45,100,117,109,112,45,115,101,99,116,105,111,110,0
objtool_L_str_68:
        db 105,110,118,97,108,105,100,32,102,105,108,108,32,118,97,108,117,101,32,111,114,32,112,97,100,100,105,110,103,32,97,100,100,114,101,115,115,0
objtool_L_str_69:
        db 111,98,106,99,111,112,121,58,32,119,97,114,110,105,110,103,58,32,116,114,117,110,99,97,116,105,110,103,32,45,45,103,97,112,45,102,105,108,108,32,116,111,32,111,110,101,32,98,121,116,101,13,10,0
objtool_L_str_70:
        db 45,45,114,101,118,101,114,115,101,45,98,121,116,101,115,32,114,101,113,117,105,114,101,115,32,97,32,112,111,115,105,116,105,118,101,32,101,118,101,110,32,110,117,109,98,101,114,0
objtool_L_str_71:
        db 105,110,118,97,108,105,100,32,105,110,116,101,114,108,101,97,118,101,32,112,97,114,97,109,101,116,101,114,0
objtool_L_str_72:
        db 98,97,100,32,45,45,97,100,100,45,115,121,109,98,111,108,32,110,97,109,101,61,91,115,101,99,116,105,111,110,58,93,118,97,108,117,101,91,44,102,108,97,103,115,93,0
objtool_L_str_73:
        db 46,103,110,117,95,100,101,98,117,103,108,105,110,107,0
objtool_L_str_74:
        db 105,51,56,54,58,120,56,54,45,54,52,0
objtool_L_str_75:
        db 120,56,54,45,54,52,0
objtool_L_str_76:
        db 112,97,100,100,105,110,103,32,114,101,113,117,105,114,101,115,32,98,105,110,97,114,121,32,111,117,116,112,117,116,32,111,114,32,97,32,98,105,110,97,114,121,32,114,101,115,111,117,114,99,101,0
objtool_L_str_77:
        db 45,45,105,110,116,101,114,108,101,97,118,101,32,114,101,113,117,105,114,101,115,32,45,45,98,121,116,101,32,97,110,100,32,97,32,114,97,110,103,101,32,119,105,116,104,105,110,32,116,104,101,32,115,116,114,105,100,101,0
objtool_L_str_78:
        db 98,105,110,97,114,121,0
objtool_L_str_79:
        db 101,108,102,54,52,45,120,56,54,45,54,52,0
objtool_L_str_80:
        db 112,101,45,120,56,54,45,54,52,0
objtool_L_str_81:
        db 112,101,105,45,120,56,54,45,54,52,0
objtool_L_str_82:
        db 99,97,110,110,111,116,32,114,101,97,100,32,114,101,110,97,109,101,32,102,105,108,101,32,111,114,32,109,97,112,32,116,111,111,32,108,97,114,103,101,0
objtool_L_str_83:
        db 101,109,112,116,121,44,32,111,118,101,114,115,105,122,101,100,32,111,114,32,117,110,114,101,97,100,97,98,108,101,32,115,121,109,98,111,108,32,108,105,115,116,0
objtool_L_str_84:
        db 101,120,112,101,99,116,101,100,32,116,119,111,32,110,97,109,101,115,32,112,101,114,32,114,101,110,97,109,101,32,108,105,110,101,0
objtool_L_str_85:
        db 105,110,118,97,108,105,100,32,115,121,109,98,111,108,32,108,105,115,116,0
objtool_L_str_86:
        db 239,187,191,0
objtool_L_str_87:
        db 111,98,106,99,111,112,121,58,32,0
objtool_L_str_88:
        db 58,0
objtool_L_str_89:
        db 58,32,105,103,110,111,114,105,110,103,32,101,120,116,114,97,32,116,101,120,116,32,105,110,32,115,121,109,98,111,108,32,108,105,115,116,13,10,0
objtool_L_str_90:
        db 116,111,111,32,109,97,110,121,32,115,121,109,98,111,108,32,114,117,108,101,115,0
objtool_L_str_91:
        db 109,117,108,116,105,112,108,101,32,114,101,100,101,102,105,110,105,116,105,111,110,115,32,111,102,32,111,110,101,32,115,121,109,98,111,108,0
objtool_L_str_92:
        db 100,117,112,108,105,99,97,116,101,32,115,121,109,98,111,108,32,114,101,110,97,109,101,32,116,97,114,103,101,116,0
objtool_L_str_93:
        db 100,117,112,108,105,99,97,116,101,32,97,100,100,101,100,32,115,121,109,98,111,108,0
objtool_L_str_94:
        db 108,111,99,97,108,0
objtool_L_str_95:
        db 103,108,111,98,97,108,0
objtool_L_str_96:
        db 101,120,112,111,114,116,0
objtool_L_str_97:
        db 119,101,97,107,0
objtool_L_str_98:
        db 102,117,110,99,116,105,111,110,0
objtool_L_str_99:
        db 111,98,106,101,99,116,0
objtool_L_str_100:
        db 98,101,102,111,114,101,61,0
objtool_L_str_101:
        db 115,101,99,116,105,111,110,32,98,111,116,104,32,99,111,112,105,101,100,32,97,110,100,32,114,101,109,111,118,101,100,0
objtool_L_str_102:
        db 97,108,108,111,99,0
objtool_L_str_103:
        db 99,111,100,101,0
objtool_L_str_104:
        db 100,97,116,97,0
objtool_L_str_105:
        db 114,101,97,100,111,110,108,121,0
objtool_L_str_106:
        db 99,111,110,116,101,110,116,115,0
objtool_L_str_107:
        db 108,111,97,100,0
objtool_L_str_108:
        db 99,97,110,110,111,116,32,114,101,97,100,32,105,110,112,117,116,32,111,114,32,102,105,108,101,32,116,111,111,32,108,97,114,103,101,0
objtool_L_str_109:
        db 99,111,110,102,108,105,99,116,105,110,103,32,111,114,32,112,114,111,116,101,99,116,101,100,32,111,117,116,112,117,116,32,112,97,116,104,0
objtool_L_str_110:
        db 99,97,110,110,111,116,32,114,101,97,100,32,115,101,99,116,105,111,110,32,102,105,108,101,32,111,114,32,112,97,121,108,111,97,100,32,116,111,111,32,108,97,114,103,101,0
objtool_L_str_111:
        db 99,111,112,121,32,0
objtool_L_str_112:
        db 32,45,62,32,0
objtool_L_str_113:
        db 33,60,97,114,99,104,62,10,0
objtool_L_str_114:
        db 99,97,110,110,111,116,32,115,97,118,101,32,115,101,99,116,105,111,110,32,100,117,109,112,0
objtool_L_str_115:
        db 99,97,110,110,111,116,32,115,97,118,101,32,111,117,116,112,117,116,0
objtool_L_str_116:
        db 48,58,0
objtool_L_str_117:
        db 99,97,110,110,111,116,32,100,117,109,112,32,97,32,115,101,99,116,105,111,110,32,102,114,111,109,32,97,110,32,97,114,99,104,105,118,101,0
objtool_L_str_118:
        db 99,97,110,110,111,116,32,102,108,97,116,116,101,110,32,97,110,32,97,114,99,104,105,118,101,0
objtool_L_str_119:
        db 105,110,118,97,108,105,100,32,83,121,115,116,101,109,32,86,32,111,114,32,66,83,68,32,97,114,99,104,105,118,101,0
objtool_L_str_120:
        db 110,111,116,32,101,110,111,117,103,104,32,109,101,109,111,114,121,32,102,111,114,32,97,114,99,104,105,118,101,0
objtool_L_str_121:
        db 117,110,101,120,112,101,99,116,101,100,32,97,114,99,104,105,118,101,32,109,101,109,98,101,114,32,102,111,114,109,97,116,0
objtool_L_str_122:
        db 117,110,114,101,99,111,103,110,105,122,101,100,32,105,110,100,101,120,101,100,32,97,114,99,104,105,118,101,32,109,101,109,98,101,114,0
objtool_L_str_123:
        db 97,114,99,104,105,118,101,32,116,111,111,32,108,97,114,103,101,0
objtool_L_str_124:
        db 35,49,47,0
objtool_L_str_125:
        db 97,114,99,104,105,118,101,32,111,114,32,115,121,109,98,111,108,32,105,110,100,101,120,32,116,111,111,32,108,97,114,103,101,0
objtool_L_str_126:
        db 47,83,89,77,54,52,47,0
objtool_L_str_127:
        db 95,95,46,83,89,77,68,69,70,32,83,79,82,84,69,68,0
objtool_L_str_128:
        db 95,95,46,83,89,77,68,69,70,95,54,52,32,83,79,82,84,69,68,0
objtool_L_str_129:
        db 95,95,46,83,89,77,68,69,70,95,54,52,0
objtool_L_str_130:
        db 95,95,46,83,89,77,68,69,70,0
objtool_L_str_131:
        db 49,48,48,54,52,52,0
objtool_L_str_132:
        db 105,110,118,97,108,105,100,32,65,77,68,54,52,32,115,104,111,114,116,32,105,109,112,111,114,116,32,104,101,97,100,101,114,0
objtool_L_str_133:
        db 98,97,100,32,105,109,112,111,114,116,32,115,105,122,101,0
objtool_L_str_134:
        db 98,97,100,32,105,109,112,111,114,116,32,112,97,100,100,105,110,103,0
objtool_L_str_135:
        db 98,97,100,32,105,109,112,111,114,116,32,116,121,112,101,32,111,114,32,111,114,100,105,110,97,108,0
objtool_L_str_136:
        db 105,110,118,97,108,105,100,32,115,104,111,114,116,32,105,109,112,111,114,116,32,110,97,109,101,0
objtool_L_str_137:
        db 117,110,101,120,112,101,99,116,101,100,32,115,104,111,114,116,32,105,109,112,111,114,116,32,100,97,116,97,0
objtool_L_str_138:
        db 99,97,110,110,111,116,32,116,114,97,110,115,102,111,114,109,32,98,121,116,101,115,32,105,110,32,97,32,67,79,70,70,32,105,109,112,111,114,116,0
objtool_L_str_139:
        db 69,76,70,32,111,112,101,114,97,116,105,111,110,32,111,110,32,97,32,67,79,70,70,32,105,109,112,111,114,116,0
objtool_L_str_140:
        db 95,95,105,109,112,95,0
objtool_L_str_141:
        db 99,97,110,110,111,116,32,115,116,114,105,112,32,97,32,67,79,70,70,32,105,109,112,111,114,116,32,110,97,109,101,0
objtool_L_str_142:
        db 99,97,110,110,111,116,32,114,101,110,97,109,101,32,111,114,32,115,104,97,100,111,119,32,97,32,67,79,70,70,32,105,109,112,111,114,116,0
objtool_L_str_143:
        db 35,49,47,50,48,32,32,32,32,32,32,32,32,32,32,32,0
objtool_L_str_144:
        db 99,97,110,110,111,116,32,99,111,109,98,105,110,101,32,98,121,116,101,32,116,114,97,110,115,102,111,114,109,115,32,119,105,116,104,32,115,101,99,116,105,111,110,32,102,105,108,101,115,32,111,114,32,100,101,98,117,103,32,115,112,108,105,116,116,105,110,103,0
objtool_L_str_145:
        db 110,111,116,32,101,110,111,117,103,104,32,109,101,109,111,114,121,0
objtool_L_str_146:
        db 105,110,118,97,108,105,100,32,111,114,32,117,110,115,117,112,112,111,114,116,101,100,32,69,76,70,54,52,32,105,110,112,117,116,0
objtool_L_str_147:
        db 117,110,115,117,112,112,111,114,116,101,100,32,105,110,112,117,116,32,102,111,114,109,97,116,0
objtool_L_str_148:
        db 115,121,109,98,111,108,32,98,105,110,100,105,110,103,32,114,101,113,117,105,114,101,115,32,69,76,70,54,52,32,111,117,116,112,117,116,0
objtool_L_str_149:
        db 115,112,108,105,116,32,68,87,65,82,70,32,114,101,113,117,105,114,101,115,32,69,76,70,54,52,32,105,110,112,117,116,32,97,110,100,32,111,117,116,112,117,116,0
objtool_L_str_150:
        db 115,101,112,97,114,97,116,101,32,100,101,98,117,103,32,105,110,102,111,114,109,97,116,105,111,110,32,114,101,113,117,105,114,101,115,32,69,76,70,54,52,32,111,117,116,112,117,116,0
objtool_L_str_151:
        db 115,101,99,116,105,111,110,32,109,97,116,99,104,101,115,32,98,111,116,104,32,114,101,109,111,118,101,32,97,110,100,32,99,111,112,121,32,111,112,116,105,111,110,115,0
objtool_L_str_152:
        db 115,101,99,116,105,111,110,32,102,105,108,101,115,32,114,101,113,117,105,114,101,32,69,76,70,54,52,32,111,98,106,101,99,116,115,0
objtool_L_str_153:
        db 105,110,118,97,108,105,100,32,111,114,32,97,109,98,105,103,117,111,117,115,32,69,76,70,32,108,111,97,100,32,115,101,103,109,101,110,116,115,0
objtool_L_str_154:
        db 99,97,110,110,111,116,32,101,120,116,114,97,99,116,32,115,101,108,101,99,116,101,100,32,115,101,99,116,105,111,110,115,0
objtool_L_str_155:
        db 117,115,101,32,111,98,106,99,111,110,118,32,102,111,114,32,67,79,70,70,32,116,111,32,69,76,70,32,99,111,110,118,101,114,115,105,111,110,0
objtool_L_str_156:
        db 105,110,118,97,108,105,100,32,111,114,32,117,110,115,117,112,112,111,114,116,101,100,32,67,79,70,70,32,111,98,106,101,99,116,0
objtool_L_str_157:
        db 117,115,101,32,111,98,106,99,111,110,118,32,102,111,114,32,69,76,70,32,116,111,32,67,79,70,70,32,99,111,110,118,101,114,115,105,111,110,0
objtool_L_str_158:
        db 99,97,110,110,111,116,32,97,100,100,32,115,121,109,98,111,108,115,32,116,111,32,116,104,105,115,32,111,98,106,101,99,116,0
objtool_L_str_159:
        db 105,110,118,97,108,105,100,32,115,101,99,116,105,111,110,44,32,114,101,113,117,105,114,101,100,32,115,121,109,98,111,108,32,111,114,32,111,117,116,112,117,116,32,116,111,111,32,108,97,114,103,101,0
objtool_L_str_160:
        db 127,69,76,70,2,1,1,0
objtool_L_str_161:
        db 46,100,97,116,97,0
objtool_L_str_162:
        db 46,115,121,109,116,97,98,0
objtool_L_str_163:
        db 46,115,116,114,116,97,98,0
objtool_L_str_164:
        db 46,115,104,115,116,114,116,97,98,0
objtool_L_str_165:
        db 1 dup 0
objtool_L_str_166:
        db 95,98,105,110,97,114,121,95,0
objtool_L_str_167:
        db 95,115,116,97,114,116,0
objtool_L_str_168:
        db 95,101,110,100,0
objtool_L_str_169:
        db 95,115,105,122,101,0
objtool_L_str_170:
        db 46,101,104,95,102,114,97,109,101,0
objtool_L_str_171:
        db 46,108,108,118,109,95,97,100,100,114,115,105,103,0
        align 16
coff_read.uuid:
        db 199,161,186,209,238,186,169,75,175,32,250,246,106,164,220,184
objtool_L_str_172:
        db 46,100,101,98,117,103,0
objtool_L_str_173:
        db 46,122,100,101,98,117,103,0
objtool_L_str_174:
        db 46,115,116,97,98,0
objtool_L_str_175:
        db 46,103,110,117,46,108,105,110,107,111,110,99,101,46,119,105,46,0
objtool_L_str_176:
        db 46,103,110,117,46,108,105,110,107,111,110,99,101,46,119,116,46,0
objtool_L_str_177:
        db 97,109,98,105,103,117,111,117,115,32,115,101,99,116,105,111,110,32,110,97,109,101,0
objtool_L_str_178:
        db 115,101,99,116,105,111,110,32,110,111,116,32,102,111,117,110,100,0
objtool_L_str_179:
        db 115,101,99,116,105,111,110,32,104,97,115,32,110,111,32,101,100,105,116,97,98,108,101,32,99,111,110,116,101,110,116,115,0
objtool_L_str_180:
        db 99,97,110,110,111,116,32,100,117,109,112,32,97,110,32,101,109,112,116,121,32,115,101,99,116,105,111,110,0
objtool_L_str_181:
        db 99,97,110,110,111,116,32,117,112,100,97,116,101,32,97,110,32,101,120,99,108,117,100,101,100,32,115,101,99,116,105,111,110,0
objtool_L_str_182:
        db 116,111,111,32,109,97,110,121,32,115,101,99,116,105,111,110,115,0
objtool_L_str_183:
        db 112,97,114,116,105,97,108,32,115,101,99,116,105,111,110,32,101,110,116,114,121,0
objtool_L_str_184:
        db 46,103,100,98,95,105,110,100,101,120,0
objtool_L_str_185:
        db 46,108,105,110,101,0
objtool_L_str_186:
        db 46,100,119,111,0
objtool_L_str_187:
        db 111,118,101,114,108,97,112,112,105,110,103,32,98,105,110,97,114,121,32,111,117,116,112,117,116,32,115,101,99,116,105,111,110,115,0
objtool_L_str_188:
        db 112,97,100,100,101,100,32,98,105,110,97,114,121,32,101,120,99,101,101,100,115,32,102,105,108,101,32,108,105,109,105,116,0
objtool_L_str_189:
        db 115,101,99,116,105,111,110,32,108,101,110,103,116,104,32,109,117,115,116,32,98,101,32,100,105,118,105,115,105,98,108,101,32,98,121,32,45,45,114,101,118,101,114,115,101,45,98,121,116,101,115,0
objtool_L_str_190:
        db 99,97,110,110,111,116,32,116,114,97,110,115,102,111,114,109,32,98,121,116,101,115,32,119,105,116,104,32,114,101,116,97,105,110,101,100,32,114,101,108,111,99,97,116,105,111,110,115,0
objtool_L_str_191:
        db 46,76,0
objtool_L_str_192:
        db 99,97,110,110,111,116,32,105,110,116,101,114,108,101,97,118,101,32,119,105,116,104,32,114,101,116,97,105,110,101,100,32,115,121,109,98,111,108,115,0
        align 8
prepare_additions.zero:
        db 24 dup 0
objtool_L_str_193:
        db 46,115,121,109,116,97,98,95,115,104,110,100,120,0
objtool_L_str_194:
        db 46,114,101,108,97,0
objtool_L_str_195:
        db 76,36,0
objtool_L_str_196:
        db 46,107,54,52,46,108,105,110,101,46,0
objtool_L_str_197:
        db 97,100,100,101,100,32,115,121,109,98,111,108,32,97,108,114,101,97,100,121,32,100,101,102,105,110,101,100,0
objtool_L_str_198:
        db 98,101,102,111,114,101,32,115,121,109,98,111,108,32,110,111,116,32,102,111,117,110,100,0
objtool_L_str_199:
        db 97,109,98,105,103,117,111,117,115,32,111,114,32,105,110,118,97,108,105,100,32,97,100,100,101,100,32,115,121,109,98,111,108,32,115,101,99,116,105,111,110,32,111,114,32,111,102,102,115,101,116,0
objtool_L_str_200:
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
padding:
        rb 1
        align 8
pad_to:
        rb 8
        align 1
gap_byte:
        rb 1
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
hdr:
        rb 64
        align 8
add_error:
        rb 8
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
